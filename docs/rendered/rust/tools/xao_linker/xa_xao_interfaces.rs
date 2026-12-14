// [Alien pure view (rust) | 128 fns, 0 structs | 41 effectful]
// effects: sys-exec=5, spawn=3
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Send one initial job to each spawned actor worker and return remaining queued jobs plus active count.
// !caps: !actors
pub fn xal_dispatch_init<A>(pids: Vec<Pid>, jobs: Vec<A>, pending: i64) -> Val {
    if (pids.is_none() || jobs.is_none()) {
        (jobs, pending)
    } else {
        send(head(pids), head(jobs));
        xal_dispatch_init(tail(pids), tail(jobs), al_wrap((pending + 1)))
    }
}

/// 8a. Parallel Source Content Hashing (keeps 3.5MB+ source strings OFF main thread GC heap!)
/// Read a regular source file under xa-try, returning nil on missing, non-regular (dir/FIFO/device), or I/O error.
// !caps: (!fs-ro !try)
pub fn xal_read_input(path: String) -> Val {
    if (!al_truthy(&(xal_reg_stat_p(xal_stat_quiet(path))))) {
        None
    } else {
        let result = xa_try(
            (|| {
                read_file(path)
            })
        );
        if al_eq(al_at(result, 0), sym("ok")) {
            al_at(result, 1)
        } else {
            None
        }
    }
}

/// Stat and read a regular file without !try for worker actor contexts (rejecting directories, FIFOs, and devices).
// !caps: !fs-ro
pub fn xal_read_input_notry(path: String) -> Val {
    let st = sys_stat(path);
    if (!al_truthy(&(xal_reg_stat_p(st)))) {
        None
    } else {
        read_file(path)
    }
}

/// Stat, read, and SHA-256 hash a worker's assigned batch of source files off the main heap.
// !caps: (!fs-ro !try)
pub fn xal_hash_batch_loop(items: Vec<XalIntstrpair>, acc: XalVeclist) -> Vec<Val> {
    if items.is_none() {
        vec![sym("ok"), reverse(acc)]
    } else {
        let it = head(items);
        let idx = head(it);
        let p = tail(it);
        let st = xal_stat_quiet(p);
        if (!al_truthy(&(xal_reg_stat_p(st)))) {
            vec![sym("err"), idx, concat("Source file not found or not a regular file: ", p)]
        } else {
            let sz = head(st);
            let mt = head(tail(st));
            let src = xal_read_input(p);
            if src.is_none() {
                vec![sym("err"), idx, concat("Cannot read source file: ", p)]
            } else {
                xal_hash_batch_loop(tail(items), cons(vec![idx, p, sz, mt, xal_hash16(src)], acc))
            }
        }
    }
}

/// Actor worker entrypoint that hashes a batch of source files and replies to the coordinator.
// !caps: (!fs-ro !actors !try)
pub fn xal_hash_worker_fn(parent: Pid, batch: Vec<XalIntstrpair>) -> Val {
    send(parent, xal_hash_batch_loop(batch, None))
}

/// Prepend an item into bucket bi of a round-robin worker batch vector.
pub fn xal_bucket_add<A>(bvec: Vec<Vec<A>>, bi: i64, item: A) -> Vec<Vec<A>> {
    map_put(bvec, bi, cons(item, al_at(bvec, bi)))
}

/// Partition manifest paths round-robin across nw worker buckets for parallel content hashing.
pub fn xal_split_batches_loop(paths: XalStrlist, idx: i64, nw: i64, bvec: Vec<Vec<XalIntstrpair>>) -> Vec<Val> {
    let result = if paths.is_none() {
        bvec
    } else {
        {
            let bi = al_mod(idx, nw);
            xal_split_batches_loop(tail(paths), al_wrap((idx + 1)), nw, xal_bucket_add(bvec, bi, cons(idx, head(paths))))
        }
    };
    debug_assert!(al_truthy(&(vec![xal_intstrpair])));
    result
}

/// Allocate a vector of n nil slots to hold worker job buckets.
pub fn xal_make_nil_vec_loop(n: i64, acc: Vec<Vec<XalIntstrpair>>) -> Vec<Val> {
    let result = if (n <= 0) {
        apply(vec, acc)
    } else {
        xal_make_nil_vec_loop(al_wrap((n - 1)), cons(None, acc))
    };
    debug_assert!(al_truthy(&(vec![xal_intstrpair])));
    result
}

/// Spawn one content-hashing actor per populated bucket.
// !caps: (!fs-ro !actors !try)
pub fn xal_spawn_hash_batches(bvec: Vec<Vec<XalIntstrpair>>, i: i64, nw: i64, parent: Pid) -> Val {
    if (i >= nw) {
        None
    } else {
        spawn(xal_hash_worker_fn, vec![parent, reverse(al_at(bvec, i))]);
        xal_spawn_hash_batches(bvec, al_wrap((i + 1)), nw, parent)
    }
}

/// Merge a worker's returned (idx, path, size, mtime, hash16) records into the index map.
pub fn xal_insert_hash_batch(ents: XalVeclist, hmap: XalIdxvecmap) -> XalIdxvecmap {
    if ents.is_none() {
        hmap
    } else {
        let e = head(ents);
        xal_insert_hash_batch(tail(ents), map_put(hmap, al_at(e, 0), e))
    }
}

/// Collect results from all spawned hashing workers, preserving the lowest-index I/O error if any.
// !caps: !actors
pub fn xal_recv_hash_batches(rem: i64, hmap: XalIdxvecmap, best_idx: i64, first_err: Val) -> Val {
    if (rem <= 0) {
        (hmap, first_err)
    } else {
        let res = {
            let __xar_msg = recv(); // recv-match
            if (is_vec(__xar_msg) && __xar_msg.len() == 3 && (__xar_msg[0] == sym("err"))) {
                let idx = __xar_msg[1];
                let msg = __xar_msg[2];
                vec![None, idx, msg]
            } else if (is_vec(__xar_msg) && __xar_msg.len() == 2 && (__xar_msg[0] == sym("ok"))) {
                let items = __xar_msg[1];
                vec![true, -1, items]
            } else {
                None
            }
        };
        if al_truthy(&(al_at(res, 0))) {
            xal_recv_hash_batches(al_wrap((rem - 1)), xal_insert_hash_batch(al_at(res, 2), hmap), best_idx, first_err)
        } else {
            let eidx = al_at(res, 1);
            if ((best_idx < 0) || (eidx < best_idx)) {
                xal_recv_hash_batches(al_wrap((rem - 1)), hmap, eidx, al_at(res, 2))
            } else {
                xal_recv_hash_batches(al_wrap((rem - 1)), hmap, best_idx, first_err)
            }
        }
    }
}

/// Reconstruct the manifest-ordered fstats list from the index-keyed hash result map.
pub fn xal_collect_ordered_fstats(hmap: XalIdxvecmap, i: i64, n: i64, acc: XalVeclist) -> XalVeclist {
    if (i >= n) {
        reverse(acc)
    } else {
        xal_collect_ordered_fstats(hmap, al_wrap((i + 1)), n, cons(hmap.get(i), acc))
    }
}

/// Stat, read, and SHA-256 hash manifest source files sequentially, retaining in-memory sources up to 4 MiB total.
// !caps: (!fs-ro !try)
pub fn xal_hash_seq_fstats_srcs(paths: XalStrlist, idx: i64, acc: XalVeclist, src_map: Val, tot_sz: i64) -> Val {
    if paths.is_none() {
        (reverse(acc), src_map, None)
    } else {
        let p = head(paths);
        let st = xal_stat_quiet(p);
        if (!al_truthy(&(xal_reg_stat_p(st)))) {
            (None, None, concat("Source file not found or not a regular file: ", p))
        } else {
            let sz = head(st);
            let mt = head(tail(st));
            let src = xal_read_input(p);
            if src.is_none() {
                (None, None, concat("Cannot read source file: ", p))
            } else {
                let ntot = al_wrap((tot_sz + src.len()));
                let nsmap = (if ((!src_map.is_none()) && (ntot <= 4194304)) { map_put(src_map, idx, src) } else { None });
                xal_hash_seq_fstats_srcs(tail(paths), al_wrap((idx + 1)), cons(vec![idx, p, sz, mt, xal_hash16(src)], acc), nsmap, ntot)
            }
        }
    }
}

/// Hash manifest sources sequentially reusing already-probed `(path . stat)` tuples (re-statting on any size change).
// local
// !caps: (!fs-ro !try)
fn xal_hash_seq_fstats_pre(psts: Vec<Val>, idx: i64, acc: XalVeclist, src_map: Val, tot_sz: i64) -> Val {
    if psts.is_none() {
        (reverse(acc), src_map, None)
    } else {
        let ps = head(psts);
        let p = head(ps);
        let st0 = tail(ps);
        let src = xal_read_input(p);
        if src.is_none() {
            (None, None, concat("Cannot read source file: ", p))
        } else {
            let st = (if (src.len() == head(st0)) { st0 } else { xal_stat_quiet(p) });
            if (!al_truthy(&(xal_reg_stat_p(st)))) {
                (None, None, concat("Cannot stat source file: ", p))
            } else {
                let sz = head(st);
                let mt = head(tail(st));
                let ntot = al_wrap((tot_sz + src.len()));
                let nsmap = (if ((!src_map.is_none()) && (ntot <= 4194304)) { map_put(src_map, idx, src) } else { None });
                xal_hash_seq_fstats_pre(tail(psts), al_wrap((idx + 1)), cons(vec![idx, p, sz, mt, xal_hash16(src)], acc), nsmap, ntot)
            }
        }
    }
}

/// Collect `(path . stat)` tuples while total size stays below `remaining`; returns reversed list or nil when exceeded/missing.
// local
// !caps: (!fs-ro !try)
fn xal_source_work_collect(paths: XalStrlist, remaining: i64, acc: Val) -> Val {
    if paths.is_none() {
        reverse(acc)
    } else {
        let p = head(paths);
        let st = xal_stat_quiet(p);
        if ((!al_truthy(&(xal_reg_stat_p(st)))) || (head(st) >= remaining)) {
            None
        } else {
            xal_source_work_collect(tail(paths), al_wrap((remaining - head(st))), cons(cons(p, st), acc))
        }
    }
}

/// Keep low-volume sources in RAM to avoid reading and hashing them again after a plan miss.
// !caps: (!fs-ro !actors !try)
pub fn xal_hash_all_sources_with_srcs(paths: XalStrlist, workers: i64) -> Val {
    let n = xal_list_len(paths);
    if ((workers <= 1) || (n < 16)) {
        xal_hash_seq_fstats_srcs(paths, 0, None, HashMap::new(), 0)
    } else if (n <= 64) {
        let psts = xal_source_work_collect(paths, 1048576, None);
        if (!psts.is_none()) {
            xal_hash_seq_fstats_pre(psts, 0, None, HashMap::new(), 0)
        } else {
            let nw = xal_min2(workers, n);
            let bvec = xal_split_batches_loop(paths, 0, nw, xal_make_nil_vec_loop(nw, None));
            xal_spawn_hash_batches(bvec, 0, nw, self_());
            let (hmap, err) = xal_recv_hash_batches(nw, HashMap::new(), -1, None);
            if al_truthy(&(err)) {
                (None, None, err)
            } else {
                (xal_collect_ordered_fstats(hmap, 0, n, None), None, None)
            }
        }
    } else {
        let nw = xal_min2(workers, n);
        let bvec = xal_split_batches_loop(paths, 0, nw, xal_make_nil_vec_loop(nw, None));
        xal_spawn_hash_batches(bvec, 0, nw, self_());
        let (hmap, err) = xal_recv_hash_batches(nw, HashMap::new(), -1, None);
        if al_truthy(&(err)) {
            (None, None, err)
        } else {
            (xal_collect_ordered_fstats(hmap, 0, n, None), None, None)
        }
    }
}

/// 8a2. Parallel Signature Scanning (workers read their own file path, zero main-heap src garbage!)
/// Re-read a source file under xa-try and verify its SHA-256 still matches the pre-hashed expected digest (TOCTOU guard).
// !caps: (!fs-ro !try)
pub fn xal_read_matching_source(path: String, expected: String) -> Val {
    let source = xal_read_input(path);
    if (al_truthy(&(source)) && (xal_hash16(source) == expected)) {
        source
    } else {
        None
    }
}

/// Re-read a source file without !try and verify its SHA-256 matches the expected digest (TOCTOU guard).
// !caps: !fs-ro
pub fn xal_read_matching_source_notry(path: String, expected: String) -> Val {
    let source = xal_read_input_notry(path);
    if (al_truthy(&(source)) && (xal_hash16(source) == expected)) {
        source
    } else {
        None
    }
}

/// Verify a job's source file has not changed (or reuse pre-verified src-map entry) and run the signature scanner.
// !caps: (!fs-ro !try)
pub fn xal_scan_matching_source_with(job: Val, src_map: Val) -> Val {
    let cached = (if al_truthy(&(src_map)) { src_map.get(al_at(job, 0)) } else { None });
    let source = if al_truthy(&(cached)) {
        cached
    } else {
        xal_read_matching_source(al_at(job, 1), al_at(job, 4))
    };
    if source.is_none() {
        None
    } else {
        xal_scan_summary(source, al_at(job, 2), al_at(job, 3), al_at(job, 4))
    }
}

/// Verify a job's source file has not changed and run the signature scanner to build its XSG8 summary.
// !caps: (!fs-ro !try)
pub fn xal_scan_matching_source(job: Vec<Val>) -> Val {
    xal_scan_matching_source_with(job, None)
}

/// Actor worker loop receiving signature-scan jobs and replying with scanned summaries until nil shutdown.
// !caps: (!fs-ro !actors !try)
pub fn xal_scan_worker_loop(parent: Pid) -> Val {
    let cont = {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            None => {
                None
            }
            job => {
                send(parent, vec![sym("ok"), self_(), al_at(job, 0), xal_scan_matching_source(job)]);
                true
            }
        }
    };
    if al_truthy(&(cont)) {
        xal_scan_worker_loop(parent)
    } else {
        None
    }
}

/// Coordinator loop feeding signature-scan misses to workers and collecting indexed scan results.
// !caps: !actors
pub fn xal_scan_pool_loop(rem_jobs: XalVeclist, pending: i64, res_map: HashMap<i64, Val>) -> HashMap<i64, Val> {
    if (pending <= 0) {
        res_map
    } else {
        let msg = {
            let __xar_msg = recv(); // recv-match
            if (is_vec(__xar_msg) && __xar_msg.len() == 4 && (__xar_msg[0] == sym("ok"))) {
                let wpid = __xar_msg[1];
                let idx = __xar_msg[2];
                let sum_2 = __xar_msg[3];
                vec![wpid, idx, sum_2]
            } else {
                None
            }
        };
        let wpid = al_at(msg, 0);
        let idx = al_at(msg, 1);
        let sum_2 = al_at(msg, 2);
        let nmap = map_put(res_map, idx, sum_2);
        if rem_jobs.is_none() {
            send(wpid, None);
            xal_scan_pool_loop(None, al_wrap((pending - 1)), nmap)
        } else {
            send(wpid, head(rem_jobs));
            xal_scan_pool_loop(tail(rem_jobs), pending, nmap)
        }
    }
}

/// Scan signature-cache misses sequentially, reusing in-memory src-map entries when available.
// !caps: (!fs-ro !try)
pub fn xal_run_scan_seq_with(misses: XalVeclist, src_map: Val, acc: HashMap<i64, Val>) -> HashMap<i64, Val> {
    if misses.is_none() {
        acc
    } else {
        let job = head(misses);
        let sum_2 = xal_scan_matching_source_with(job, src_map);
        xal_run_scan_seq_with(tail(misses), src_map, map_put(acc, al_at(job, 0), sum_2))
    }
}

/// Spawn n actor workers for parallel Lisp signature scanning.
// !caps: (!fs-ro !actors !try)
pub fn xal_spawn_scan_workers(parent: Pid, n: i64, acc: Vec<Pid>) -> Vec<Pid> {
    if (n <= 0) {
        acc
    } else {
        xal_spawn_scan_workers(parent, al_wrap((n - 1)), cons(spawn(xal_scan_worker_loop, vec![parent]), acc))
    }
}

/// Scan all signature-cache misses sequentially (when src-map is available or small) or via an LPT-sorted actor pool.
// !caps: (!fs-ro !actors !try)
pub fn xal_run_scan_misses_with(misses: XalVeclist, workers: i64, src_map: Val) -> HashMap<i64, Val> {
    if misses.is_none() {
        HashMap::new()
    } else if ((!src_map.is_none()) || (workers <= 1) || tail(misses).is_none()) {
        xal_run_scan_seq_with(misses, src_map, HashMap::new())
    } else {
        let sorted = xal_sort_vdesc(misses, 2);
        let nw = xal_min2(workers, xal_list_len(sorted));
        let pids = xal_spawn_scan_workers(self_(), nw, None);
        let (rem, pend) = xal_dispatch_init(pids, sorted, 0);
        xal_scan_pool_loop(rem, pend, HashMap::new())
    }
}

/// 8b. Parallel XAO Compilation (sys-exec -> parse XAO1 -> encode XAO7 -> atomic write)
/// Return the last maxn bytes of compiler stdout/stderr for concise error diagnostics.
pub fn xal_tail_str(s: String, maxn: i64) -> String {
    let n = s.len();
    if (n <= maxn) {
        s
    } else {
        (&s[al_wrap((n - maxn))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Map an XAO1 text compiler entrypoint name to its direct binary XAO7 counterpart.
pub fn xal_xao6_entry_name(fn_: String) -> Val {
    if (fn_ == "xa-compile-xao-a64") {
        "xa-compile-xao7-a64"
    } else if (fn_ == "xa-compile-xao-air-x64") {
        "xa-compile-xao7-air-x64"
    } else if (fn_ == "xa-compile-xao-a64-xme") {
        "xa-compile-xao7-a64-xme"
    } else if (fn_ == "xa-compile-xao-air-x64-xme") {
        "xa-compile-xao7-air-x64-xme"
    } else if (fn_ == "xa-compile-stdlib-xao-a64") {
        "xa-compile-stdlib-xao7-a64"
    } else if (fn_ == "xa-compile-stdlib-xao-air-x64") {
        "xa-compile-stdlib-xao7-air-x64"
    } else if (fn_ == "xa-compile-rt-xao-a64") {
        "xa-compile-rt-xao7-a64"
    } else if (fn_ == "xa-compile-rt-xao-air-x64") {
        "xa-compile-rt-xao7-air-x64"
    } else if (fn_ == "xa-compile-rt-acr-xao-air-x64") {
        "xa-compile-rt-acr-xao7-air-x64"
    } else {
        None
    }
}

/// Return whether a compiler argv token consumes the following argument as its value.
// local
fn xal_xao6_val_flag_p(a: String) -> bool {
    (
        (a == "--arg") ||
        (
            (a == "--args") ||
            (
                (a == "--int-arg") ||
                (
                    (a == "--file-arg") ||
                    (
                        (a == "--file-arg2") ||
                        (
                            (a == "--aln-file-arg") ||
                            (
                                (a == "--aln-manifest") ||
                                (
                                    (a == "--out") ||
                                    (
                                        (a == "--out-elf") ||
                                        (
                                            (a == "--out-elf-hex") ||
                                            (
                                                (a == "--out-elf-raw") ||
                                                (
                                                    (a == "--jit-aln") ||
                                                    ((a == "--gc-size") || ((a == "--gc-thresh") || ((a == "-s") || (a == "--bench"))))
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
}

/// Scan compiler argv tokens after argv[0] for `--call <fn>` and rewrite `<fn>` to its direct XAO7 entrypoint.
// local
fn xal_xao6_cmd_loop(args: XalStrlist, rev_pfx: XalStrlist) -> XalStrlist {
    if args.is_none() {
        None
    } else {
        let a = head(args);
        let rest = tail(args);
        if (a == "--") {
            None
        } else if ((a == "--call") && pairp(rest)) {
            let x6 = xal_xao6_entry_name(head(rest));
            if al_truthy(&(x6)) {
                append(reverse(rev_pfx), cons("--call", cons(x6, tail(rest))))
            } else {
                None
            }
        } else if (al_truthy(&(xal_xao6_val_flag_p(a))) && pairp(rest)) {
            xal_xao6_cmd_loop(tail(rest), cons(head(rest), cons(a, rev_pfx)))
        } else {
            xal_xao6_cmd_loop(rest, cons(a, rev_pfx))
        }
    }
}

/// Rewrite a compiler argv list to try the direct binary XAO7 entrypoint when available.
pub fn xal_xao6_cmd(cmd: XalStrlist) -> XalStrlist {
    if pairp(cmd).is_none() {
        None
    } else {
        let tail_2 = xal_xao6_cmd_loop(tail(cmd), None);
        if al_truthy(&(tail_2)) {
            cons(head(cmd), tail_2)
        } else {
            None
        }
    }
}

/// Detect an 'Unknown exported/--call function' error indicating an older compiler lacking direct XAO7 entrypoints.
pub fn xal_xao6_missing_err_p(out_s: String, err_s: String) -> bool {
    (
        (string_find(err_s, "Unknown exported function", 0) >= 0) ||
        (
            (string_find(out_s, "Unknown exported function", 0) >= 0) ||
            (
                (string_find(err_s, "Unknown --call function", 0) >= 0) ||
                (string_find(out_s, "Unknown --call function", 0) >= 0)
            )
        )
    )
}

/// Execute the compiler to emit an object file, preferring direct XAO7 with automatic fallback to XAO1.
/// `dd` lists the compiler flags passed after `--` (`--verify-ir`, `--fp-contract=fast`).
// !caps: (!io !fs !exec)
pub fn xal_compile_one_xao_exec(cmd: XalStrlist, tmp_xao1: String, dd: XalStrlist) -> Val {
    let tail_2 = append(vec!["--raw", "--out", tmp_xao1], (if dd.is_none() { None } else { cons("--", dd) }));
    let x6_cmd = xal_xao6_cmd(cmd);
    if x6_cmd.is_none() {
        sys_exec(append(cmd, tail_2), "")
    } else {
        let r6 = sys_exec(append(x6_cmd, tail_2), "");
        let rc6 = head(r6);
        if (rc6 == 0) {
            r6
        } else if al_truthy(&(xal_xao6_missing_err_p(head(tail(r6)), nth(2, r6)))) {
            sys_unlink(tmp_xao1);
            sys_exec(append(cmd, tail_2), "")
        } else {
            r6
        }
    }
}

/// Invoke the compiler into a temp file, convert XAO1 to XAO7 if needed, and atomically write an HMAC-signed .xao2.
// !caps: (!io !fs !exec)
pub fn xal_compile_one_xao_nt(cmd: XalStrlist, out_xao2: String, label: String, cache_dir: String, tag: String, key: String, ts: String) -> Val {
    xal_compile_one_xao_mode(cmd, out_xao2, label, cache_dir, tag, key, ts, None)
}

/// Compile and authenticate a cache object under the job's explicit compiler flags `dd` (passed after `--`).
// local
// !caps: (!io !fs !exec)
fn xal_compile_one_xao_mode(cmd: XalStrlist, out_xao2: String, label: String, cache_dir: String, tag: String, key: String, ts: String, dd: XalStrlist) -> Val {
    let tmp_xao1 = xal_path_join(cache_dir, concat(".tmp_x1_", tag, "_", ts, ".xao"));
    let res = xal_compile_one_xao_exec(cmd, tmp_xao1, dd);
    let rc = head(res);
    let out_s = head(tail(res));
    let err_s = nth(2, res);
    if (!(rc == 0)) {
        sys_unlink(tmp_xao1);
        bytes_concat(
            vec![
                "Compiler failed for ",
                label,
                " (rc=",
                rc.to_string(),
                "):\nstdout: ",
                xal_tail_str(out_s, 800),
                "\nstderr: ",
                xal_tail_str(err_s, 800)
            ]
        )
    } else {
        let st = sys_stat(tmp_xao1);
        if (st.is_none() || (head(st) <= 0)) {
            sys_unlink(tmp_xao1);
            concat("Compiler produced empty .xao for ", label)
        } else {
            let raw = read_file(tmp_xao1);
            if (((raw.len() >= 92) && al_truthy(&(string_eq_at(raw, 0, "XAO7")))) ||
                al_truthy(&(xal_t18c_xao8_p(raw)))) {
                xal_decode_xao2(raw);
                if (al_truthy(&(sys_rename(tmp_xao1, out_xao2))) &&
                    al_truthy(&(xal_atomic_write_ts(
                        hmac_sha256(key, xal_mac_msg(out_xao2, raw)),
                        xal_mac_path(out_xao2),
                        384,
                        concat(tag, "m"),
                        ts
                    )))) {
                    None
                } else {
                    sys_unlink(tmp_xao1);
                    concat("Failed writing XAO2 for ", label)
                }
            } else {
                sys_unlink(tmp_xao1);
                let (obj, perr) = xal_parse_xao1(raw);
                if al_truthy(&(perr)) {
                    concat("Failed parsing XAO1 for ", label, ": ", perr)
                } else {
                    let x2 = xal_encode_xao2(obj);
                    if al_truthy(&(xal_atomic_write_auth_ts(key, x2, out_xao2, 420, tag, ts))) {
                        None
                    } else {
                        concat("Failed writing XAO2 for ", label)
                    }
                }
            }
        }
    }
}

/// Compile job vec (7 slots): #(kind arg1 arg2 arg3 arg4 out-xao2 sort-size)
/// Execute an 'iface' job: TOCTOU-verify source, run xa-xao-iface (or, when slot 3 carries phase-2 sibling
/// `(xif-meta ...)` items, xa-xao-iface-with), and atomically write an HMAC-signed .xif file.
// !caps: (!io !fs !exec)
pub fn xal_exec_iface_job_nt(job: Vec<Val>, ts: String) -> Val {
    let comp = al_at(job, 1);
    let src_path = al_at(job, 2);
    let items = al_at(job, 3);
    let meta = al_at(job, 4);
    let out = al_at(job, 5);
    let cdir = al_at(meta, 0);
    let idx = al_at(meta, 1);
    let orig_path = al_vec_get_or(meta, 3, src_path);
    let source = xal_read_matching_source_notry(src_path, al_at(meta, 2));
    let suffix = concat("i", idx.to_string(), "_", ts, ".aln");
    let src_tmp = xal_path_join(cdir, concat(".tmp_isrc_", suffix));
    let itm_tmp = xal_path_join(cdir, concat(".tmp_iitm_", suffix));
    let out_tmp = xal_path_join(cdir, concat(".tmp_xif_", suffix));
    if source.is_none() {
        concat("Source changed during XAO build: ", orig_path)
    } else {
        bytes_write_file(source, src_tmp, 420);
        if al_truthy(&(items)) {
            bytes_write_file(items, itm_tmp, 420);
        }
        let argv = if al_truthy(&(items)) {
            vec![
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
        } else {
            vec![
                comp,
                "--call",
                xal_xme_call_fn("xa-xao-iface", src_path),
                "--aln-file-arg",
                src_tmp,
                "--raw",
                "--out",
                out_tmp
            ]
        };
        let res = sys_exec(argv, "");
        let rc = head(res);
        sys_unlink(src_tmp);
        if al_truthy(&(items)) {
            sys_unlink(itm_tmp);
        }
        if (!(rc == 0)) {
            sys_unlink(out_tmp);
            bytes_concat(
                vec![
                    "Compiler failed for ",
                    orig_path,
                    " (interface, rc=",
                    rc.to_string(),
                    "):\nstdout: ",
                    xal_tail_str(head(tail(res)), 800),
                    "\nstderr: ",
                    xal_tail_str(nth(2, res), 800)
                ]
            )
        } else {
            let st = sys_stat(out_tmp);
            if (st.is_none() || (head(st) <= 0)) {
                sys_unlink(out_tmp);
                concat("Compiler produced empty interface for ", orig_path)
            } else {
                let txt = read_file(out_tmp);
                sys_unlink(out_tmp);
                let (_rec, perr) = xal_xif_parse(txt);
                if al_truthy(&(perr)) {
                    concat("Compiler produced malformed interface for ", orig_path, ": ", perr)
                } else if al_truthy(&(xal_atomic_write_auth_ts(al_at(job, 7), txt, out, 420, concat("xif", idx.to_string()), ts))) {
                    None
                } else {
                    concat("Failed writing interface for ", orig_path)
                }
            }
        }
    }
}

/// Execute an 'mexp' job: verify source and HMAC-authenticated macro prelude, run xa-xao-expand-unit, and cache .xme.
// !caps: (!io !fs !exec)
pub fn xal_exec_mexp_job_nt(job: Vec<Val>, ts: String) -> Val {
    let comp = al_at(job, 1);
    let src_path = al_at(job, 2);
    let pre_path = al_at(job, 3);
    let meta = al_at(job, 4);
    let out = al_at(job, 5);
    let secret = al_at(job, 7);
    let cdir = al_at(meta, 0);
    let idx = al_at(meta, 1);
    let src_h16 = al_at(meta, 2);
    let src_sha = al_at(meta, 3);
    let pre_sha = al_at(meta, 4);
    let comp_key = al_at(meta, 5);
    let source = xal_read_matching_source_notry(src_path, src_h16);
    let pre_src = xal_read_authentic_notry(secret, pre_path);
    let suffix = concat("m", idx.to_string(), "_", ts, ".aln");
    let src_tmp = xal_path_join(cdir, concat(".tmp_msrc_", suffix));
    let pre_tmp = xal_path_join(cdir, concat(".tmp_mpre_", suffix));
    let out_tmp = xal_path_join(cdir, concat(".tmp_xme_", suffix));
    if (source.is_none() || (!(xal_sha256_hex(source) == src_sha))) {
        concat("Source changed during XAO build: ", src_path)
    } else if (pre_src.is_none() || (!(xal_sha256_multi_hex(vec![comp_key, "xmac2", pre_src]) == pre_sha))) {
        concat("Macro prelude authentication failed: ", pre_path)
    } else {
        bytes_write_file(source, src_tmp, 420);
        bytes_write_file(pre_src, pre_tmp, 420);
        let res = sys_exec(
            vec![
                comp,
                "--call",
                "xa-xao-expand-unit-xme",
                "--aln-file-arg",
                src_tmp,
                "--aln-file-arg",
                pre_tmp,
                "--arg",
                idx.to_string(),
                "--raw",
                "--out",
                out_tmp
            ],
            ""
        );
        let rc = head(res);
        sys_unlink(src_tmp);
        sys_unlink(pre_tmp);
        if (!(rc == 0)) {
            sys_unlink(out_tmp);
            bytes_concat(
                vec![
                    "Compiler failed for ",
                    src_path,
                    " (macro expansion, rc=",
                    rc.to_string(),
                    "):\nstdout: ",
                    xal_tail_str(head(tail(res)), 800),
                    "\nstderr: ",
                    xal_tail_str(nth(2, res), 800)
                ]
            )
        } else {
            let st = sys_stat(out_tmp);
            if (st.is_none() || (head(st) < 0)) {
                sys_unlink(out_tmp);
                concat("Compiler produced no macro expansion output for ", src_path)
            } else {
                let txt = (if (head(st) == 0) { "" } else { read_file(out_tmp) });
                sys_unlink(out_tmp);
                if (xal_parse_xme_meta(txt).is_none() || (!(al_eq(al_at(try_parse_lisp(txt), 0), sym("ok"))))) {
                    concat("Compiler produced malformed macro expansion for ", src_path)
                } else if al_truthy(&(xal_atomic_write_auth_ts(secret, txt, out, 420, concat("xme", idx.to_string()), ts))) {
                    None
                } else {
                    concat("Failed writing macro expansion for ", src_path)
                }
            }
        }
    }
}

/// Encode verification and float contraction in the compiler build mode used by both cache keys and worker jobs; the
/// `+fp-contract=fast` suffix mirrors the compiler's xa-xao-fp-contract-key and is absent for the default (off).
pub fn xal_compiler_build_mode(tc_mode: String, verify_ir: bool, fpc: String) -> String {
    let m = (if al_truthy(&(verify_ir)) { concat(tc_mode, "+verify-ir") } else { tc_mode });
    if (fpc == "fast") {
        concat(m, "+fp-contract=fast")
    } else {
        m
    }
}

/// Append `+a64-lse` or `+no-a64-lse` onto a compiler build mode when an AArch64 LSE override is active.
pub fn xal_compiler_build_mode_lse(mode: String, lse: String) -> String {
    if (lse == "on") {
        concat(mode, "+a64-lse")
    } else if (lse == "off") {
        concat(mode, "+no-a64-lse")
    } else {
        mode
    }
}

/// Append `+a64-dotprod` or `+no-a64-dotprod` onto a compiler build mode when an AArch64 dotprod override is active.
pub fn xal_compiler_build_mode_dp(mode: String, dp: String) -> String {
    if (dp == "on") {
        concat(mode, "+a64-dotprod")
    } else if (dp == "off") {
        concat(mode, "+no-a64-dotprod")
    } else {
        mode
    }
}

/// Detect the verification suffix in an internally constructed compiler build mode.
pub fn xal_verify_ir_mode_p(mode: String) -> bool {
    (string_find(mode, "+verify-ir", 0) >= 0)
}

/// Recover the typecheck mode (the text before the first `+` suffix) from an internally constructed build mode.
// local
fn xal_build_tc_mode(mode: String) -> String {
    let i = string_find(mode, "+", 0);
    if (i < 0) {
        mode
    } else {
        (&mode[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Compiler flags after `--` that a user-unit or stdlib job of build mode `mode` forwards (`--verify-ir`, `--fp-contract=fast`, `-O2`, `--acr`/`--acr-coop`).
// local
fn xal_build_dd_flags(mode: String) -> XalStrlist {
    xal_build_dd_flags_ext(mode)
}

/// Execute a base (_runtime/_stdlib) or user-unit XAO compilation job with TOCTOU-checked temp inputs.
// !caps: (!io !fs !exec)
pub fn xal_exec_compile_job_xao_nt(job: Vec<Val>, ts: String) -> Val {
    let kind = al_at(job, 0);
    let comp = al_at(job, 1);
    let out_xao2 = al_at(job, 5);
    if al_eq(kind, sym("base")) {
        let call_fn = al_at(job, 2);
        let label = al_at(job, 3);
        let cdir = al_at(job, 4);
        let bmode = al_vec_get_or(job, 8, None);
        let dd = (if stringp(bmode) { xal_build_dd_flags_ext(bmode) } else { (if al_truthy(&(bmode)) { vec!["--verify-ir"] } else { None }) });
        xal_compile_one_xao_mode(vec![comp, "--call", call_fn], out_xao2, label, cdir, label, al_at(job, 7), ts, dd)
    } else {
        let src_path = al_at(job, 2);
        let obj_id = al_at(job, 3);
        let meta = al_at(job, 4);
        let stem = al_at(meta, 0);
        let ext_b = al_at(meta, 1);
        let cdir = al_at(meta, 2);
        let idx = al_at(meta, 3);
        let orig_path = al_vec_get_or(meta, 5, src_path);
        let mode_tag = al_vec_get_or(meta, 6, None);
        let mode = al_vec_get_or(meta, 7, "");
        let tc_mode = xal_build_tc_mode(mode);
        let call_fn = xal_xme_call_fn(
            (if (al_eq(mode_tag, true) || (mode_tag == "aarch64-linux")) { "xa-compile-xao-a64" } else { "xa-compile-xao-air-x64" }),
            src_path
        );
        let source = xal_read_matching_source_notry(src_path, al_at(meta, 4));
        let tag = concat("u", idx.to_string());
        let suffix = concat(tag, "_", ts, "_", obj_id, stem, ".aln");
        let ext_tmp = xal_path_join(cdir, concat(".tmp_ext_", suffix));
        let src_tmp = xal_path_join(cdir, concat(".tmp_source_", suffix));
        let tc_argv = (if (tc_mode == "strict") { vec![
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
        ] } else { (if (tc_mode == "notc") { vec![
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
        ] } else { vec![comp, "--call", call_fn, "--aln-file-arg", src_tmp, "--arg", obj_id, "--aln-file-arg", ext_tmp] }) });
        if source.is_none() {
            concat("Source changed during XAO build: ", orig_path)
        } else {
            bytes_write_file(ext_b, ext_tmp, 420);
            bytes_write_file(source, src_tmp, 420);
            let err = xal_compile_one_xao_mode(tc_argv, out_xao2, concat(stem, " (", orig_path, ")"), cdir, tag, al_at(job, 7), ts, xal_build_dd_flags(mode));
            sys_unlink(ext_tmp);
            sys_unlink(src_tmp);
            err
        }
    }
}

/// Unlink any leftover temporary data or .mac sidecar files from an aborted atomic cache write.
// !caps: !fs
pub fn xal_cleanup_atomic_tmps(out_path: String, tag: String, ts: String) -> Val {
    let dir = xal_path_dirname(out_path);
    let base = xal_path_basename(out_path);
    let mpath = xal_mac_path(out_path);
    let mdir = xal_path_dirname(mpath);
    let mbase = xal_path_basename(mpath);
    sys_unlink(xal_path_join(dir, concat(".tmp_", tag, "_", ts, "_", base)));
    sys_unlink(xal_path_join(mdir, concat(".tmp_", tag, "m_", ts, "_", mbase)));
    None
}

/// Clean up all temporary input/output/atomic files created by a failed or aborted compile/iface/mexp job.
// !caps: !fs
pub fn xal_cleanup_job_tmps(job: Vec<Val>, ts: String) -> Val {
    let kind = al_at(job, 0);
    let out = al_at(job, 5);
    if al_eq(kind, sym("iface")) {
        let meta = al_at(job, 4);
        let cdir = al_at(meta, 0);
        let idx = al_at(meta, 1);
        let suffix = concat("i", idx.to_string(), "_", ts, ".aln");
        sys_unlink(xal_path_join(cdir, concat(".tmp_isrc_", suffix)));
        sys_unlink(xal_path_join(cdir, concat(".tmp_iitm_", suffix)));
        sys_unlink(xal_path_join(cdir, concat(".tmp_xif_", suffix)));
        xal_cleanup_atomic_tmps(out, concat("xif", idx.to_string()), ts)
    } else if al_eq(kind, sym("mexp")) {
        let meta = al_at(job, 4);
        let cdir = al_at(meta, 0);
        let idx = al_at(meta, 1);
        let suffix = concat("m", idx.to_string(), "_", ts, ".aln");
        sys_unlink(xal_path_join(cdir, concat(".tmp_msrc_", suffix)));
        sys_unlink(xal_path_join(cdir, concat(".tmp_mpre_", suffix)));
        sys_unlink(xal_path_join(cdir, concat(".tmp_xme_", suffix)));
        xal_cleanup_atomic_tmps(out, concat("xme", idx.to_string()), ts)
    } else if al_eq(kind, sym("upre")) {
        xal_cleanup_upre_tmps(job, ts)
    } else if al_eq(kind, sym("base")) {
        let label = al_at(job, 3);
        let cdir = al_at(job, 4);
        sys_unlink(xal_path_join(cdir, concat(".tmp_x1_", label, "_", ts, ".xao")));
        xal_cleanup_atomic_tmps(out, label, ts)
    } else {
        let obj_id = al_at(job, 3);
        let meta = al_at(job, 4);
        let stem = al_at(meta, 0);
        let cdir = al_at(meta, 2);
        let idx = al_at(meta, 3);
        let tag = concat("u", idx.to_string());
        let suffix = concat(tag, "_", ts, "_", obj_id, stem, ".aln");
        sys_unlink(xal_path_join(cdir, concat(".tmp_ext_", suffix)));
        sys_unlink(xal_path_join(cdir, concat(".tmp_source_", suffix)));
        sys_unlink(xal_path_join(cdir, concat(".tmp_x1_", tag, "_", ts, ".xao")));
        xal_cleanup_atomic_tmps(out, tag, ts)
    }
}

/// Dispatch a tagged compile job ('iface, 'mexp, 'upre, 'base, or 'user) without !try.
// !caps: (!io !fs !exec)
pub fn xal_exec_compile_job_nt(job: Vec<Val>, ts: String) -> Val {
    if al_eq(al_at(job, 0), sym("iface")) {
        xal_exec_iface_job_nt(job, ts)
    } else if al_eq(al_at(job, 0), sym("mexp")) {
        xal_exec_mexp_job_nt(job, ts)
    } else if al_eq(al_at(job, 0), sym("upre")) {
        xal_exec_upre_job_nt(job, ts)
    } else {
        xal_exec_compile_job_xao_nt(job, ts)
    }
}

/// Run a compile job under xa-try, cleaning up all temporary files if an exception occurs.
// !caps: (!io !fs !exec !try)
pub fn xal_exec_compile_job(job: Vec<Val>) -> Val {
    let ts = sys_time_ns().to_string();
    let tr = xa_try(
        (|| {
            xal_exec_compile_job_nt(job, ts)
        })
    );
    if al_eq(al_at(tr, 0), sym("ok")) {
        al_at(tr, 1)
    } else {
        xal_cleanup_job_tmps(job, ts);
        al_at(tr, 1)
    }
}

/// Tag each compile job with its manifest-order index and size for LPT scheduling with deterministic error reporting.
pub fn xal_tag_comp_jobs(jobs: XalVeclist, idx: i64, acc: XalVeclist) -> XalVeclist {
    if jobs.is_none() {
        reverse(acc)
    } else {
        let j = head(jobs);
        xal_tag_comp_jobs(tail(jobs), al_wrap((idx + 1)), cons(vec![idx, j, al_at(j, 6)], acc))
    }
}

/// Extract the lowest-index queued job strictly before `limit`, dropping all queued jobs at or after `limit`.
pub fn xal_comp_take_earliest(xs: XalVeclist, limit: i64, best: Val, rest_rev: XalVeclist) -> (Option<Vec<Val>>, XalVeclist) {
    if xs.is_none() {
        cons(best, reverse(rest_rev))
    } else {
        let it = head(xs);
        let idx = al_at(it, 0);
        if (idx >= limit) {
            xal_comp_take_earliest(tail(xs), limit, best, rest_rev)
        } else if (best.is_none() || (idx < al_at(best, 0))) {
            xal_comp_take_earliest(tail(xs), limit, it, (if best.is_none() { rest_rev } else { cons(best, rest_rev) }))
        } else {
            xal_comp_take_earliest(tail(xs), limit, best, cons(it, rest_rev))
        }
    }
}

/// Actor worker loop executing indexed compile/iface/mexp jobs under xa-try and reporting ok/err with job index until nil shutdown.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_comp_worker_loop(parent: Pid) -> Val {
    let cont = {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            None => {
                None
            }
            item => {
                let idx = al_at(item, 0);
                let job = al_at(item, 1);
                let ts = sys_time_ns().to_string();
                let tr = xa_try(
                    (|| {
                        xal_exec_compile_job_nt(job, ts)
                    })
                );
                let err = if al_eq(al_at(tr, 0), sym("ok")) {
                    al_at(tr, 1)
                } else {
                    {
                        xal_cleanup_job_tmps(job, ts);
                        al_at(tr, 1)
                    }
                };
                if al_truthy(&(err)) {
                    send(parent, vec![sym("err"), self_(), idx, err]);
                } else {
                    send(parent, vec![sym("ok"), self_(), idx]);
                }
                true
            }
        }
    };
    if al_truthy(&(cont)) {
        xal_comp_worker_loop(parent)
    } else {
        None
    }
}

/// Coordinator loop feeding indexed compile jobs to workers and reporting the lowest-index failing job deterministically.
// !caps: !actors
pub fn xal_comp_pool_loop(rem_jobs: XalVeclist, pending: i64, best_idx: i64, best_err: Val) -> Val {
    if (pending <= 0) {
        best_err
    } else {
        let msg = {
            let __xar_msg = recv(); // recv-match
            if (is_vec(__xar_msg) && __xar_msg.len() == 4 && (__xar_msg[0] == sym("err"))) {
                let wpid = __xar_msg[1];
                let idx = __xar_msg[2];
                let err = __xar_msg[3];
                vec![wpid, idx, err]
            } else if (is_vec(__xar_msg) && __xar_msg.len() == 3 && (__xar_msg[0] == sym("ok"))) {
                let wpid = __xar_msg[1];
                let idx = __xar_msg[2];
                vec![wpid, idx, None]
            } else {
                None
            }
        };
        let wpid = al_at(msg, 0);
        let idx = al_at(msg, 1);
        let err = al_at(msg, 2);
        let better = ((!err.is_none()) && ((best_idx < 0) || (idx < best_idx)));
        let nbest_idx = (if al_truthy(&(better)) { idx } else { best_idx });
        let nbest_err = (if al_truthy(&(better)) { err } else { best_err });
        if (rem_jobs.is_none() || (nbest_idx == 0)) {
            send(wpid, None);
            xal_comp_pool_loop(None, al_wrap((pending - 1)), nbest_idx, nbest_err)
        } else if (nbest_idx < 0) {
            send(wpid, head(rem_jobs));
            xal_comp_pool_loop(tail(rem_jobs), pending, nbest_idx, nbest_err)
        } else {
            let pick = xal_comp_take_earliest(rem_jobs, nbest_idx, None, None);
            let nxt = head(pick);
            let nrem = tail(pick);
            if nxt.is_none() {
                send(wpid, None);
                xal_comp_pool_loop(None, al_wrap((pending - 1)), nbest_idx, nbest_err)
            } else {
                send(wpid, nxt);
                xal_comp_pool_loop(nrem, pending, nbest_idx, nbest_err)
            }
        }
    }
}

/// Execute compile jobs sequentially, stopping on the first error.
// !caps: (!io !fs !exec !try)
pub fn xal_run_compile_seq(jobs: XalVeclist) -> Val {
    if jobs.is_none() {
        None
    } else {
        let err = xal_exec_compile_job(head(jobs));
        if al_truthy(&(err)) {
            err
        } else {
            xal_run_compile_seq(tail(jobs))
        }
    }
}

/// Spawn n actor workers for parallel XAO/interface/macro-expansion compilation.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_spawn_comp_workers(parent: Pid, n: i64, acc: Vec<Pid>) -> Vec<Pid> {
    if (n <= 0) {
        acc
    } else {
        xal_spawn_comp_workers(parent, al_wrap((n - 1)), cons(spawn(xal_comp_worker_loop, vec![parent]), acc))
    }
}

/// Run compile jobs sequentially or across an LPT-sorted multicore actor pool, reporting the lowest-index error deterministically.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_run_compile_jobs(jobs: XalVeclist, workers: i64) -> Val {
    if jobs.is_none() {
        None
    } else if ((workers <= 1) || tail(jobs).is_none()) {
        xal_run_compile_seq(jobs)
    } else {
        let sorted = xal_sort_vdesc(xal_tag_comp_jobs(jobs, 0, None), 2);
        let nw = xal_min2(workers, xal_list_len(sorted));
        let pids = xal_spawn_comp_workers(self_(), nw, None);
        let (rem, pend) = xal_dispatch_init(pids, sorted, 0);
        xal_comp_pool_loop(rem, pend, -1, None)
    }
}

/// 8c. Fast Zero-Copy Direct XAO2 Loading (O(1) per file, zero actor msg copy overhead!)
/// Decode cached objects in manifest order, reusing authenticated bytes from a plan-hit list or an incremental path->bytes map.
// !caps: (!fs-ro !try)
pub fn xal_load_xao2_seq_map(key: String, paths: XalStrlist, verified_raws: XalStrlist, raws_map: Val, acc: XalVeclist) -> Val {
    if paths.is_none() {
        (reverse(acc), None)
    } else {
        let p = head(paths);
        let raw = (if al_truthy(&(verified_raws)) { head(verified_raws) } else { (if al_truthy(&(raws_map)) { raws_map.get(p) } else { None }) });
        let (obj, err) = (if al_truthy(&(raw)) { xal_decode_xao2_safe(raw) } else { xal_load_xao2_file(key, p) });
        if al_truthy(&(err)) {
            (None, err)
        } else {
            xal_load_xao2_seq_map(key, tail(paths), (if al_truthy(&(verified_raws)) { tail(verified_raws) } else { None }), raws_map, cons(obj, acc))
        }
    }
}

/// Manifest-level content-verified plan key: hashes comp-key + every (path, src-hash16)
/// Return the default x86-64 binary plan cache filename (_plan_v2.bin).
pub fn xal_plan_file_name() -> String {
    "_plan_v2.bin"
}

/// Return the default x86-64 binary signature cache filename (_sigs_v8.bin).
pub fn xal_sig_file_name() -> String {
    "_sigs_v8.bin"
}

/// Return the target-qualified binary plan cache filename so x86-64 and AArch64 caches stay isolated.
pub fn xal_plan_file_name_for(target: Val) -> String {
    if (target.is_none() || (target == "x86_64-linux")) {
        "_plan_v2.bin"
    } else {
        concat("_plan_v2_", target, ".bin")
    }
}

/// Return the target-qualified binary signature cache filename for the active target architecture.
pub fn xal_sig_file_name_for(target: Val) -> String {
    if (target.is_none() || (target == "x86_64-linux")) {
        "_sigs_v8.bin"
    } else {
        concat("_sigs_v8_", target, ".bin")
    }
}

/// Single source of truth for the .xao2 cache format version; bump whenever cached object metadata changes
/// meaning (CAP_CHECKED bit 9 !ffi and bit 16 did), so every pre-existing cached object and plan misses instead of being reused.
pub fn xal_cache_format_ver() -> String {
    "private-xao-v9"
}

/// Derive the compiler coherence key by SHA-256 hashing the format tag, target, and SHA-256 of compiler binary bytes (zero 16 MiB copy).
pub fn xal_compiler_cache_key(target: String, comp_bytes: String) -> String {
    xal_hash16_multi(vec![xal_cache_format_ver(), target, sha256(comp_bytes)])
}

/// Derive the compiler coherence key with optional typecheck mode isolation (`""`, `"strict"`, `"notc"`).
pub fn xal_compiler_cache_key_tc(target: String, tc_mode: String, comp_bytes: String) -> String {
    if (tc_mode.is_none() || (tc_mode == "")) {
        xal_compiler_cache_key(target, comp_bytes)
    } else {
        xal_hash16_multi(vec![xal_cache_format_ver(), target, concat("tc:", tc_mode), sha256(comp_bytes)])
    }
}

/// Accumulate (path, src-hash16) pairs from fstats into a multi-part manifest content hash.
pub fn xal_manifest_key_loop(fstats: XalVeclist, acc: XalStrlist) -> String {
    if fstats.is_none() {
        xal_hash16_multi(reverse(acc))
    } else {
        let fs = head(fstats);
        xal_manifest_key_loop(tail(fstats), cons(al_at(fs, 4), cons(al_at(fs, 1), acc)))
    }
}

/// Compute the XPL2 manifest-level cache key over the scanner version, compiler key, and every source path and content hash.
pub fn xal_manifest_key(comp_key: String, fstats: XalVeclist) -> String {
    xal_manifest_key_loop(fstats, vec!["xpl2", xal_sig_scanner_ver(), comp_key])
}

/// Binary Plan Cache (_plan_v2.bin, magic "XPL2")
/// Atomically write and HMAC-sign the XPL2 manifest plan cache (_plan_v2*.bin).
// !caps: (!io !fs)
pub fn xal_save_plan(key: String, plan_path: String, mkey: String, include_stdlib: bool, all_x2_paths: XalStrlist) -> bool {
    let hdr = vec![
        bytes_u32(xal_list_len(all_x2_paths)),
        bytes_u32((if al_truthy(&(include_stdlib)) { 1 } else { 0 })),
        mkey,
        "XPL2"
    ];
    let blob = xal_pack_syms_loop(all_x2_paths, hdr);
    xal_atomic_write_auth(key, blob, plan_path, 420, "plan")
}

/// Check whether a decoded cache path string contains an embedded NUL byte.
pub fn xal_has_nul_p(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if (al_at(s, i) == 0) {
        true
    } else {
        xal_has_nul_p(s, al_wrap((i + 1)), n)
    }
}

/// Compare a segment by length and bytes so validation never copies the path.
// local
fn xal_bad_plan_segment_p(s: String, start: i64, end: i64) -> bool {
    let width = al_wrap((end - start));
    (
        (width == 0) ||
        (
            (width <= 2) &&
            ((al_at(s, start) == 46) && ((width == 1) || (al_at(s, al_wrap((start + 1))) == 46)))
        )
    )
}

/// Reject empty, '.', or '..' path segments by jumping from separator to separator.
// local
fn xal_bad_rel_segs_p(s: String, n: i64, start: i64) -> bool {
    let slash = bytes_find_byte(s, start, 47);
    if (slash < 0) {
        xal_bad_plan_segment_p(s, start, n)
    } else {
        al_or(
            xal_bad_plan_segment_p(s, start, slash),
            || xal_bad_rel_segs_p(s, n, al_wrap((slash + 1)))
        )
    }
}

/// Validate plan paths without building a prefix or copying the basename out of the packed path.
// local
fn xal_valid_plan_path_p(p: String, cache_dir: String) -> bool {
    let pn = p.len();
    let cn = cache_dir.len();
    if ((pn == 0) || (bytes_find_byte(p, 0, 0) >= 0)) {
        None
    } else if ((cn == 0) || (cache_dir == ".")) {
        (!(al_truthy(&(xal_bad_rel_segs_p(p, pn, 0)))))
    } else {
        let start = (if (al_at(cache_dir, al_wrap((cn - 1))) == 47) { cn } else { al_wrap((cn + 1)) });
        if (start < pn) {
            if al_truthy(&(string_eq_at(p, 0, cache_dir))) {
                (
                    (al_at(p, al_wrap((start - 1))) == 47) &&
                    ((bytes_find_byte(p, start, 47) < 0) && (!(al_truthy(&(xal_bad_plan_segment_p(p, start, pn))))))
                )
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Decode and validate each object path, rejecting plans copied outside their original cache directory.
/// Stat only while estimating parallel work; the authenticated reader handles absence on either path.
// local
// !caps: (!fs-ro !try)
fn xal_dec_plan_paths(buf: String, pos: i64, n: i64, rem: i64, cache_dir: String, acc: XalStrlist, bytes_left: i64) -> Val {
    if (rem <= 0) {
        if (pos == n) {
            (reverse(acc), true, (bytes_left == 0))
        } else {
            (None, None, None)
        }
    } else if (pos >= n) {
        (None, None, None)
    } else {
        let (p, np) = xal_read_str_at(buf, pos);
        if (!(al_truthy(&(xal_valid_plan_path_p(p, cache_dir))))) {
            (None, None, None)
        } else if (bytes_left == 0) {
            xal_dec_plan_paths(buf, np, n, al_wrap((rem - 1)), cache_dir, cons(p, acc), 0)
        } else {
            let st = xal_stat_quiet(p);
            if st.is_none() {
                (None, None, None)
            } else {
                let size = head(st);
                let left = (if (size >= bytes_left) { 0 } else { al_wrap((bytes_left - size)) });
                xal_dec_plan_paths(buf, np, n, al_wrap((rem - 1)), cache_dir, cons(p, acc), left)
            }
        }
    }
}

/// Validate an authenticated _plan_v2.bin header and decode its object paths: (values ok inc-std paths parallel-work).
/// A manifest-key mismatch or rejected path is a quiet miss (ok nil); a malformed header or count raises an error.
// local
// !caps: (!fs-ro !try)
fn xal_plan_paths(buf: String, mkey: String, cache_dir: String, workers: i64) -> Val {
    if (buf.len() < 76) {
        panic!("{}", "Truncated _plan_v2.bin header");
    } else if (!(al_truthy(&(string_eq_at(buf, 0, "XPL2"))))) {
        panic!("{}", "Invalid _plan_v2.bin header");
    } else if (!(al_truthy(&(string_eq_at(buf, 4, mkey))))) {
        (None, None, None, None)
    } else {
        let inc_std = (!(xal_read_u32_at(buf, 68) == 0));
        let cnt = xal_read_u32_at(buf, 72);
        if ((cnt < 0) || (cnt > 1000000)) {
            panic!("{}", "Invalid _plan_v2.bin entry count");
        } else {
            let (paths, ok, parallel_work) = xal_dec_plan_paths(buf, 76, buf.len(), cnt, cache_dir, None, (if ((workers > 1) && (cnt >= 16)) { 4194304 } else { 0 }));
            (ok, inc_std, paths, parallel_work)
        }
    }
}

/// Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification in parallel.
// !caps: (!fs-ro !actors !try)
pub fn xal_try_load_plan_par(key: Val, plan_path: Val, mkey: Val, cache_dir: Val, workers: Val) -> Val {
    let buf = xal_read_authentic(key, plan_path);
    if buf.is_none() {
        (None, None, None, None)
    } else {
        let (ok, inc_std, paths, parallel_work) = xal_plan_paths(buf, mkey, cache_dir, workers);
        if (!al_truthy(&(ok))) {
            (None, None, None, None)
        } else {
            let (raws, authentic) = xal_read_plan_objects_par(key, paths, workers, parallel_work);
            if al_truthy(&(authentic)) {
                (true, inc_std, paths, raws)
            } else {
                (None, None, None, None)
            }
        }
    }
}

/// Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification.
// !caps: (!fs-ro !try)
pub fn xal_try_load_plan(key: String, plan_path: String, mkey: String, cache_dir: String) -> Val {
    let buf = xal_read_authentic(key, plan_path);
    if buf.is_none() {
        (None, None, None, None)
    } else {
        let (ok, inc_std, paths, _parallel_work) = xal_plan_paths(buf, mkey, cache_dir, 1);
        if (!al_truthy(&(ok))) {
            (None, None, None, None)
        } else {
            let (raws, authentic) = xal_read_plan_objects(key, paths, None);
            if al_truthy(&(authentic)) {
                (true, inc_std, paths, raws)
            } else {
                (None, None, None, None)
            }
        }
    }
}

/// Stage 1 helper: check precomputed (idx, read-path, sz, mt, h16) against sig cache keyed by orig-path
pub fn xal_prep_sources(orig_paths: XalStrlist, fstats: XalVeclist, sig_cache: XalVecmap, hashes_rev: XalStrlist, sizes_rev: XalIntlist, hits_map: XalIdxvecmap, misses_rev: XalVeclist) -> Vec<Val> {
    if fstats.is_none() {
        vec![reverse(hashes_rev), reverse(sizes_rev), hits_map, reverse(misses_rev)]
    } else {
        let orig_p = head(orig_paths);
        let fs = head(fstats);
        let idx = al_at(fs, 0);
        let read_p = al_at(fs, 1);
        let sz = al_at(fs, 2);
        let mt = al_at(fs, 3);
        let h16 = al_at(fs, 4);
        let sig_h16 = xal_sig_entry_hash(h16);
        let ent = sig_cache.get(orig_p);
        if (al_truthy(&(ent)) &&
            (al_at(ent, 0) == sz) &&
            (al_at(ent, 1) == mt) &&
            (al_at(ent, 2) == sig_h16)) {
            xal_prep_sources(tail(orig_paths), tail(fstats), sig_cache, cons(h16, hashes_rev), cons(sz, sizes_rev), map_put(hits_map, idx, ent), misses_rev)
        } else {
            xal_prep_sources(tail(orig_paths), tail(fstats), sig_cache, cons(h16, hashes_rev), cons(sz, sizes_rev), hits_map, cons(vec![idx, read_p, sz, mt, h16, orig_p], misses_rev))
        }
    }
}

/// Split manifest sources into signature-cache hits and scan misses using size, mtime, and SHA-256 hash16.
pub fn xal_prep_all_sources(orig_paths: XalStrlist, fstats: XalVeclist, sig_cache: XalVecmap) -> Val {
    let r = xal_prep_sources(orig_paths, fstats, sig_cache, None, None, HashMap::new(), None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Combine signature-cache hits and newly scanned summaries in manifest order, updating the sig cache and stdlib flag.
pub fn xal_merge_summaries(paths: XalStrlist, idx: i64, hit_map: XalIdxvecmap, miss_map: HashMap<i64, Val>, sig_cache: XalVecmap, sums_rev: XalVeclist, has_std: bool) -> Vec<Val> {
    if paths.is_none() {
        vec![reverse(sums_rev), sig_cache, has_std]
    } else {
        let p = head(paths);
        let h = hit_map.get(idx);
        let sum_2 = (if al_truthy(&(h)) { h } else { miss_map.get(idx) });
        let ncache = (if al_truthy(&(h)) { sig_cache } else { map_put(sig_cache, p, sum_2) });
        let nhstd = (if al_truthy(&(has_std)) { has_std } else { al_at(sum_2, 3) });
        xal_merge_summaries(tail(paths), al_wrap((idx + 1)), hit_map, miss_map, ncache, cons(sum_2, sums_rev), nhstd)
    }
}

/// Merge all unit signature summaries and detect whether any user file defines xa-std-parse-lisp.
pub fn xal_merge_all_summaries(paths: XalStrlist, hit_map: XalIdxvecmap, miss_map: HashMap<i64, Val>, sig_cache: XalVecmap) -> Val {
    let r = xal_merge_summaries(paths, 0, hit_map, miss_map, sig_cache, None, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2))
}

/// Return the first source path whose parallel signature scan failed (e.g., source modified mid-build), or nil.
pub fn xal_first_missing_scan(jobs: XalVeclist, scans: HashMap<i64, Val>) -> Val {
    if jobs.is_none() {
        None
    } else {
        let job = head(jobs);
        if al_truthy(&(scans.get(al_at(job, 0)))) {
            xal_first_missing_scan(tail(jobs), scans)
        } else {
            al_vec_get_or(job, 5, al_at(job, 1))
        }
    }
}

/// Advance past one packed EXPORT closure or cstring field (either local u32 offset or length-prefixed symbol).
pub fn xal_skip_exp_field(ebin: String, pos: i64) -> i64 {
    let off = xal_read_u32_at(ebin, pos);
    if (off == 4294967295) {
        let slen = xal_read_u32_at(ebin, al_wrap((pos + 4)));
        xal_check_range(ebin, al_wrap((pos + 8)), slen, "export field");
        al_wrap((pos + al_wrap((8 + slen))))
    } else {
        al_wrap((pos + 4))
    }
}

/// Seed the global function-arity map from the compiled _stdlib .xao2 object's packed EXPORT table.
pub fn xal_seed_stdlib_sigs(ebin: String, pos: i64, n: i64, gmap: XalUniqintmap) -> XalUniqintmap {
    if (pos >= n) {
        gmap
    } else {
        let (fn_, p1) = xal_read_str_at(ebin, pos);
        let p2 = xal_skip_exp_field(ebin, p1);
        let p3 = xal_skip_exp_field(ebin, p2);
        let ar = xal_u32_to_i32(xal_read_u32_at(ebin, p3));
        xal_seed_stdlib_sigs(ebin, al_wrap((p3 + 4)), n, map_put(gmap, string_downcase(fn_), ar))
    }
}

/// Merge one unit's ordered public definitions into global arity, uniqueness, and capability maps (last-def-wins).
pub fn xal_merge_top_ord_bin(tbin: String, pos: i64, n: i64, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap) -> Val {
    if (pos >= n) {
        (gmap, umap, cmap)
    } else {
        let (nm, p1) = xal_read_str_at(tbin, pos);
        let ar = xal_u32_to_i32(xal_read_u32_at(tbin, p1));
        xal_merge_top_ord_bin(tbin, al_wrap((p1 + 4)), n, map_put(gmap, nm, ar), (if umap.contains_key(nm) { map_del(umap, nm) } else { umap }), xal_t18c_del_bor((if cmap.contains_key(nm) { map_del(cmap, nm) } else { cmap }), nm))
    }
}

/// Fold every unit's packed public definitions, !unique masks, and capability masks into the global signature maps. A
/// unit's Wave-T18 borrow masks ride in the capability map under the reserved `" ?b <name>"` keys (no symbol starts
/// with a space), so the extern channel needs no fourth map.
pub fn xal_merge_all_sigs_loop(sums: XalVeclist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap) -> Val {
    if sums.is_none() {
        (gmap, umap, cmap)
    } else {
        let sum_2 = head(sums);
        let tbin = al_at(sum_2, 4);
        let ubin = al_at(sum_2, 8);
        let cpbin = al_at(sum_2, 9);
        let (gm1, um1, cm1) = xal_merge_top_ord_bin(tbin, 0, tbin.len(), gmap, umap, cmap);
        let um2 = (if (ubin.len() == 0) { um1 } else { xal_unpack_u64_map_loop(ubin, 0, ubin.len(), um1) });
        let __th_1 = (if (cpbin.len() == 0) { cm1 } else { xal_unpack_u64_map_loop(cpbin, 0, cpbin.len(), cm1) });
        let __th_2 = xal_t18c_merge_bor(xal_t18c_sum_bor(sum_2), __th_1);
        xal_merge_all_sigs_loop(tail(sums), gm1, um2, __th_2)
    }
}

/// Build the merged cross-unit global arity, uniqueness, and capability maps from all unit summaries.
pub fn xal_merge_all_sigs(sums: XalVeclist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap) -> Val {
    xal_merge_all_sigs_loop(sums, gmap, umap, cmap)
}

/// Encode an extern signature entry as arity, (arity . umask), (arity umask . cmask) or, with a Wave-T18 borrow mask,
/// (arity umask cmask . bmask) depending on nonzero masks.
pub fn xal_ext_sig_val(sym_2: String, ar: i64, umap: XalIntmap, cmap: XalIntmap) -> Val {
    let um = {
        let u = al_map_get_or(umap, sym_2, 0);
        if (u > 0) {
            u
        } else {
            0
        }
    };
    let cm = {
        let c = al_map_get_or(cmap, sym_2, 0);
        if (c > 0) {
            c
        } else {
            0
        }
    };
    let bm = xal_t18c_bor_of(cmap, sym_2);
    if (bm > 0) {
        cons(ar, cons(um, cons(cm, bm)))
    } else if (cm > 0) {
        cons(ar, cons(um, cm))
    } else if (um > 0) {
        cons(ar, um)
    } else {
        ar
    }
}

/// Resolve a unit's external candidate symbols against global signature maps into an externs alist.
pub fn xal_collect_externs_bin(cbin: String, pos: i64, n: i64, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap, acc: Vec<XalStranypair>) -> Vec<XalStranypair> {
    if (pos >= n) {
        acc
    } else {
        let (sym_2, npos) = xal_read_str_at(cbin, pos);
        let v = gmap.get(sym_2);
        if al_truthy(&(v)) {
            xal_collect_externs_bin(cbin, npos, n, gmap, umap, cmap, cons(cons(sym_2, xal_ext_sig_val(sym_2, v, umap, cmap)), acc))
        } else {
            xal_collect_externs_bin(cbin, npos, n, gmap, umap, cmap, acc)
        }
    }
}

/// Check whether any manifest unit declares external (import ...) dependencies.
pub fn xal_any_imports_p(sums: XalVeclist) -> bool {
    if sums.is_none() {
        None
    } else if ((al_at(head(sums), 6)).len() > 0) {
        true
    } else {
        xal_any_imports_p(tail(sums))
    }
}

/// Index '<module>/<fn>' global definitions by module prefix (supporting hierarchical modules a/b/fn) for fast import extern expansion.
pub fn xal_build_mod_sig_map_loop(keys: XalStrlist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap, msm: HashMap<String, Vec<XalStranypair>>) -> HashMap<String, Vec<XalStranypair>> {
    if keys.is_none() {
        msm
    } else {
        let k = head(keys);
        let sl = xal_xif_last_slash(k, 0, k.len(), -1);
        if (sl <= 0) {
            xal_build_mod_sig_map_loop(tail(keys), gmap, umap, cmap, msm)
        } else {
            let mname = (&k[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let ent = cons(k, xal_ext_sig_val(k, al_map_get_or(gmap, k, 0), umap, cmap));
            let cur = al_map_get_or(msm, mname, None);
            xal_build_mod_sig_map_loop(tail(keys), gmap, umap, cmap, map_put(msm, mname, cons(ent, cur)))
        }
    }
}

/// Build the module->signatures index when at least one unit uses (import ...).
pub fn xal_build_mod_sig_map(sums: XalVeclist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap) -> HashMap<String, Vec<XalStranypair>> {
    if al_truthy(&(xal_any_imports_p(sums))) {
        xal_build_mod_sig_map_loop(map_keys(gmap), gmap, umap, cmap, HashMap::new())
    } else {
        HashMap::new()
    }
}

/// Build a set of a unit's own public definition names so imported module signatures never shadow self definitions.
pub fn xal_collect_tbin_set(tbin: String, pos: i64, n: i64, acc: XalUniqstrset) -> XalUniqstrset {
    if (pos >= n) {
        acc
    } else {
        let (nm, p1) = xal_read_str_at(tbin, pos);
        xal_collect_tbin_set(tbin, al_wrap((p1 + 4)), n, map_put(acc, nm, true))
    }
}

/// Resolve a unit's candidate symbol references into a deduplicated externs HAMT map.
pub fn xal_collect_externs_map(cbin: String, pos: i64, n: i64, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap, acc: XalUniqanymap) -> XalUniqanymap {
    if (pos >= n) {
        acc
    } else {
        let (sym_2, npos) = xal_read_str_at(cbin, pos);
        let v = gmap.get(sym_2);
        if al_truthy(&(v)) {
            xal_collect_externs_map(cbin, npos, n, gmap, umap, cmap, map_put(acc, sym_2, xal_ext_sig_val(sym_2, v, umap, cmap)))
        } else {
            xal_collect_externs_map(cbin, npos, n, gmap, umap, cmap, acc)
        }
    }
}

/// Add an imported module's exported signatures to a unit's externs map, skipping names defined by the unit itself.
pub fn xal_add_mod_sigs(ents: Vec<XalStranypair>, self_sigs: XalStrset, acc: XalUniqanymap) -> XalUniqanymap {
    if ents.is_none() {
        acc
    } else {
        let e = head(ents);
        let k = head(e);
        if self_sigs.contains_key(k) {
            xal_add_mod_sigs(tail(ents), self_sigs, acc)
        } else {
            xal_add_mod_sigs(tail(ents), self_sigs, map_put(acc, k, tail(e)))
        }
    }
}

/// Expand all (import <mod>) declarations in a unit into its externs map.
pub fn xal_collect_import_externs(ibin: String, pos: i64, n: i64, mod_sig_map: HashMap<String, Vec<XalStranypair>>, self_sigs: XalStrset, acc: XalUniqanymap) -> XalUniqanymap {
    if (pos >= n) {
        acc
    } else {
        let (imp_mod, npos) = xal_read_str_at(ibin, pos);
        let ents = al_map_get_or(mod_sig_map, imp_mod, None);
        xal_collect_import_externs(ibin, npos, n, mod_sig_map, self_sigs, xal_add_mod_sigs(ents, self_sigs, acc))
    }
}

/// Convert a HAMT map into an association list over the given key list.
pub fn xal_map_to_alist<K, V>(keys: Vec<K>, mp: HashMap<K, V>, acc: Vec<(K, V)>) -> Vec<(K, V)> {
    if keys.is_none() {
        acc
    } else {
        let key = head(keys);
        xal_map_to_alist(tail(keys), mp, cons(cons(key, mp.get(key)), acc))
    }
}

/// The compiler itself derives each module's interface (`xa-xao-iface`, run once
/// per distinct source+compiler and cached as an authenticated xif_<key>.xif
/// file). Line protocol: "XIF1" / "T trig..." / "M <meta>" / "S <name> <ar> <stub>".
/// A dependent module receives (xif-meta ..)/(xif-sig ..) items for exactly the
/// sibling names it references; they are part of its object cache key, so a
/// changed interface recompiles precisely the dependents that use it.
/// Find the offset of the next LF byte or end-of-text in an XIF1 interface buffer.
pub fn xal_xif_line_end(text: String, pos: i64, n: i64) -> i64 {
    let nl = string_find(text, "\n", pos);
    if (nl < 0) {
        n
    } else {
        nl
    }
}

/// Split an XIF1 'T' trigger line on ASCII spaces and unescape each token, failing closed on malformed escapes.
pub fn xal_xif_split_sp(s: String, i: i64, n: i64, start: i64, acc: XalStrlist) -> Val {
    if (i >= n) {
        if (start < n) {
            let u = xal_unesc_slice(s, start, n);
            if u.is_none() {
                (None, "Malformed interface trigger line")
            } else {
                (reverse(cons(u, acc)), None)
            }
        } else {
            (reverse(acc), None)
        }
    } else if (al_at(s, i) == 32) {
        if (start < i) {
            let u = xal_unesc_slice(s, start, i);
            if u.is_none() {
                (None, "Malformed interface trigger line")
            } else {
                xal_xif_split_sp(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(u, acc))
            }
        } else {
            xal_xif_split_sp(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc)
        }
    } else {
        xal_xif_split_sp(s, al_wrap((i + 1)), n, start, acc)
    }
}

/// Reverse single-line XIF1 payload escapes (\\, \n, \r) on s[a,b), returning nil on malformed escapes or raw CR/LF.
pub fn xal_xif_unesc_line_loop(s: String, i: i64, b: i64, start: i64, acc: XalStrlist) -> Val {
    if (i >= b) {
        bytes_concat(reverse(cons((&s[start..b] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    } else if ((al_at(s, i) == 10) || (al_at(s, i) == 13)) {
        None
    } else if (!(al_at(s, i) == 92)) {
        xal_xif_unesc_line_loop(s, al_wrap((i + 1)), b, start, acc)
    } else if (al_wrap((i + 1)) >= b) {
        None
    } else {
        let c = al_at(s, al_wrap((i + 1)));
        let rep = (if (c == 92) { "\\" } else { (if (c == 110) { "\n" } else { (if (c == 114) { "\r" } else { None }) }) });
        if rep.is_none() {
            None
        } else {
            xal_xif_unesc_line_loop(s, al_wrap((i + 2)), b, al_wrap((i + 2)), cons(rep, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    }
}

/// Decode an escaped XIF1 'M' or 'S' payload slice, returning nil if framing escapes are malformed.
pub fn xal_xif_unesc_line(s: String, a: i64, b: i64) -> Val {
    if (a >= b) {
        None
    } else {
        xal_xif_unesc_line_loop(s, a, b, a, None)
    }
}

/// Check that xs is a proper list of non-empty strings (for validating __xa_mod_meta export/nullary/macro lists).
pub fn xal_xif_str_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && stringp(head(xs)) && (head(xs).len() > 0)) {
        xal_xif_str_list_p(tail(xs))
    } else {
        None
    }
}

/// Check that xs is a proper list of (non-empty-string . non-neg-int) pairs (for validating __xa_mod_meta type lists).
pub fn xal_xif_typ_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        let e = head(xs);
        if (pairp(e) && stringp(head(e)) && (head(e).len() > 0) && numberp(tail(e)) && (tail(e) >= 0)) {
            xal_xif_typ_list_p(tail(xs))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check the parameter list of one Wave-T9C trait method: `(("<param>" <type>) ...)`, never dotted pairs, so a
/// record stays readable by the one reader every tool shares.
pub fn xal_xif_trait_params_p(ps: Val) -> bool {
    if ps.is_none() {
        true
    } else if pairp(ps) {
        let p = head(ps);
        if (pairp(p) &&
            al_truthy(&(xal_xif_proper_list_p(p))) &&
            (xal_list_len(p) == 2) &&
            stringp(head(p)) &&
            (head(p).len() > 0)) {
            xal_xif_trait_params_p(tail(ps))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check the optional contract slot of a trait method: a non-empty proper list of `(requires e ...)` /
/// `(ensures e ...)` / `(decreases e ...)` clauses, mirroring the compiler's `xa-tr-valid-ctrs-p`.
pub fn xal_xif_trait_ctrs_p(cs: Val) -> bool {
    if cs.is_none() {
        true
    } else if pairp(cs) {
        let c = head(cs);
        if (pairp(c) &&
            al_truthy(&(xal_xif_proper_list_p(c))) &&
            symbolp(head(c)) &&
            (!head(c).is_none()) &&
            pairp(tail(c)) &&
            al_truthy(&({
                let h = string_downcase(head(c).to_string());
                ((h == "requires") || ((h == "ensures") || (h == "decreases")))
            }))) {
            xal_xif_trait_ctrs_p(tail(cs))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check the method list of a __xa_trait_meta record: each entry is
/// `("<Method>" (("<param>" <type>) ...) <ret> ("<eff>" ...) [((requires ...) (ensures ...) ...)] [<default-p>])`
/// with a declared return type; the fifth slot carries the method's contracts to impls in sibling units and the
/// optional Wave-T11 sixth slot marks a method the trait declares a default body for.
pub fn xal_xif_trait_methods_p(ms: Val) -> bool {
    if ms.is_none() {
        true
    } else if pairp(ms) {
        let m = head(ms);
        if (pairp(m) &&
            al_truthy(&(xal_xif_proper_list_p(m))) &&
            al_truthy(&(xal_xif_trait_method_shape_p(m))) &&
            stringp(nth(0, m)) &&
            ((nth(0, m)).len() > 0) &&
            al_truthy(&(xal_xif_trait_params_p(nth(1, m)))) &&
            (!((nth(2, m)).is_none())) &&
            al_truthy(&(xal_xif_str_list_p(nth(3, m))))) {
            xal_xif_trait_methods_p(tail(ms))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check the slot count and optional tail slots of one trait method entry: 4 bare slots, a 5th carrying the
/// method's contract clauses, or a Wave-T11 6th marking a method the trait declares a default body for (whose
/// contract slot may be empty).
pub fn xal_xif_trait_method_shape_p(m: Val) -> bool {
    let n = xal_list_len(m);
    if (n == 4) {
        true
    } else if (n == 5) {
        (if pairp(nth(4, m)) { xal_xif_trait_ctrs_p(nth(4, m)) } else { None })
    } else if (n == 6) {
        if al_truthy(&(if (nth(4, m)).is_none() {
                true
            } else {
                (if pairp(nth(4, m)) { xal_xif_trait_ctrs_p(nth(4, m)) } else { None })
            })) {
            ((nth(5, m)).is_none() || (nth(5, m) == true))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check the optional Wave-T11 supertrait slot of a __xa_trait_meta record: a proper list of non-empty lowercased
/// trait names, so `(trait (Ord a) :super (Eq a) ...)` publishes the supertraits an impl of `Ord` also owes.
pub fn xal_xif_trait_supers_p(ss: Val) -> bool {
    if ss.is_none() {
        true
    } else if pairp(ss) {
        if (stringp(head(ss)) && (head(ss).len() > 0)) {
            xal_xif_trait_supers_p(tail(ss))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check the optional Wave-T11 constraint slot of a __xa_impl_meta record: a proper list of
/// `("<tparam>" "<trait>" ...)` entries, the obligations a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`
/// places on its type arguments.
pub fn xal_xif_impl_constraints_p(cs: Val) -> bool {
    if cs.is_none() {
        true
    } else if pairp(cs) {
        let c = head(cs);
        if (pairp(c) &&
            al_truthy(&(xal_xif_proper_list_p(c))) &&
            (xal_list_len(c) >= 2) &&
            al_truthy(&(xal_xif_str_list_p(c)))) {
            xal_xif_impl_constraints_p(tail(cs))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check the method list of a __xa_impl_meta record: each entry is `("<method>" "<mangled>")`, pairing a trait
/// method with the impl helper name the shared mangling contract gives it.
pub fn xal_xif_impl_methods_p(ms: Val) -> bool {
    if ms.is_none() {
        true
    } else if pairp(ms) {
        let m = head(ms);
        if (pairp(m) &&
            al_truthy(&(xal_xif_proper_list_p(m))) &&
            (xal_list_len(m) == 2) &&
            stringp(nth(0, m)) &&
            ((nth(0, m)).len() > 0) &&
            stringp(nth(1, m)) &&
            ((nth(1, m)).len() > 0)) {
            xal_xif_impl_methods_p(tail(ms))
        } else {
            None
        }
    } else {
        None
    }
}

/// Validate that an unescaped XIF1 'M' payload parses as one well-formed __xa_struct_meta, __xa_data_meta, __xa_data_base, __xa_type_meta, __xa_mod_meta,
/// Wave-T9C trait/impl, or Wave-T14 __xa_tgen_meta (`xal-tgen-valid-p`) / __xa_tgen_none / __xa_tgen_retry form.
/// A __xa_type_meta record must carry its type-parameter list (effect parameters included, as "!e") in slot
/// 3 with exactly `arity` entries, so a record with tparams and target swapped is rejected here rather than
/// reaching the compiler's own interface validation.
pub fn xal_xif_valid_meta_p(m: String) -> bool {
    let r = try_parse_lisp(m);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else {
        let fs = al_at(r, 1);
        if pairp(fs) {
            if tail(fs).is_none() {
                {
                    let f = head(fs);
                    if pairp(f) {
                        if al_truthy(&(xal_xif_proper_list_p(f))) {
                            if symbolp(head(f)) {
                                {
                                    let h = string_downcase(head(f).to_string());
                                    if (h == "__xa_struct_meta") {
                                        if (xal_list_len(f) >= 4) {
                                            if stringp(nth(1, f)) {
                                                if ((nth(1, f)).len() > 0) {
                                                    if numberp(nth(2, f)) {
                                                        if (!(f64p(nth(2, f)))) {
                                                            (if (nth(2, f) >= 0) { xal_xif_proper_list_p(nth(3, f)) } else { None })
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else if (h == "__xa_data_meta") {
                                        if (xal_list_len(f) >= 4) {
                                            if stringp(nth(1, f)) {
                                                if ((nth(1, f)).len() > 0) {
                                                    if numberp(nth(2, f)) {
                                                        (if (!(f64p(nth(2, f)))) { xal_xif_proper_list_p(nth(3, f)) } else { None })
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else if (h == "__xa_data_base") {
                                        (
                                            (xal_list_len(f) == 3) &&
                                            (
                                                stringp(nth(1, f)) &&
                                                (
                                                    ((nth(1, f)).len() > 0) &&
                                                    (
                                                        numberp(nth(2, f)) &&
                                                        (
                                                            (!(f64p(nth(2, f)))) &&
                                                            (
                                                                (nth(2, f) >= 1000) &&
                                                                ((nth(2, f) < 6401000) && (al_mod(al_wrap((nth(2, f) - 1000)), 64) == 0))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    } else if (h == "__xa_type_meta") {
                                        if al_truthy(&(if (xal_list_len(f) == 5) {
                                                true
                                            } else {
                                                if (xal_list_len(f) == 6) {
                                                    (if al_eq(nth(5, f), true) { true } else { xal_xif_ref_mark_p(nth(5, f)) })
                                                } else {
                                                    None
                                                }
                                            })) {
                                            if stringp(nth(1, f)) {
                                                if ((nth(1, f)).len() > 0) {
                                                    if numberp(nth(2, f)) {
                                                        if (!(f64p(nth(2, f)))) {
                                                            if (nth(2, f) >= 0) {
                                                                if al_truthy(&(xal_xif_str_list_p(nth(3, f)))) {
                                                                    (xal_list_len(nth(3, f)) == nth(2, f))
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else if (h == "__xa_trait_meta") {
                                        if (xal_list_len(f) >= 5) {
                                            if (xal_list_len(f) <= 6) {
                                                if stringp(nth(1, f)) {
                                                    if ((nth(1, f)).len() > 0) {
                                                        if stringp(nth(2, f)) {
                                                            if ((nth(2, f)).len() > 0) {
                                                                if stringp(nth(3, f)) {
                                                                    if ((nth(3, f)).len() > 0) {
                                                                        if al_truthy(&(xal_xif_proper_list_p(nth(4, f)))) {
                                                                            if pairp(nth(4, f)) {
                                                                                if al_truthy(&(xal_xif_trait_methods_p(nth(4, f)))) {
                                                                                    if (xal_list_len(f) == 5) {
                                                                                        true
                                                                                    } else {
                                                                                        if al_truthy(&(xal_xif_proper_list_p(nth(5, f)))) {
                                                                                            xal_xif_trait_supers_p(nth(5, f))
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else if (h == "__xa_impl_meta") {
                                        if (xal_list_len(f) >= 4) {
                                            if (xal_list_len(f) <= 5) {
                                                if stringp(nth(1, f)) {
                                                    if ((nth(1, f)).len() > 0) {
                                                        if stringp(nth(2, f)) {
                                                            if ((nth(2, f)).len() > 0) {
                                                                if al_truthy(&(xal_xif_proper_list_p(nth(3, f)))) {
                                                                    if pairp(nth(3, f)) {
                                                                        if al_truthy(&(xal_xif_impl_methods_p(nth(3, f)))) {
                                                                            if (xal_list_len(f) == 4) {
                                                                                true
                                                                            } else {
                                                                                if al_truthy(&(xal_xif_proper_list_p(nth(4, f)))) {
                                                                                    xal_xif_impl_constraints_p(nth(4, f))
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else if (h == "__xa_tgen_meta") {
                                        (if al_truthy(&(string_eq_at(m, 0, "(__xa_tgen_meta "))) { xal_tgen_valid_p(f) } else { None })
                                    } else if (h == "__xa_tgen_retry") {
                                        ((m == "(__xa_tgen_retry)") && (xal_list_len(f) == 1))
                                    } else if (h == "__xa_tgen_none") {
                                        if al_truthy(&(string_eq_at(m, 0, "(__xa_tgen_none "))) {
                                            if (xal_list_len(f) == 3) {
                                                if al_truthy(&(xal_tgen_name_p(nth(1, f)))) {
                                                    (stringp(nth(2, f)) && ((nth(2, f)).len() > 0))
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else if (h == "__xa_xif_feat") {
                                        (if al_truthy(&(xal_t18_feat_marker_p(m))) { (xal_list_len(f) == 2) } else { None })
                                    } else if (h == "__xa_mod_meta") {
                                        if (xal_list_len(f) == 6) {
                                            if stringp(nth(1, f)) {
                                                if ((nth(1, f)).len() > 0) {
                                                    if al_truthy(&(xal_xif_str_list_p(nth(2, f)))) {
                                                        if al_truthy(&(xal_xif_typ_list_p(nth(3, f)))) {
                                                            (if al_truthy(&(xal_xif_str_list_p(nth(4, f)))) { xal_xif_str_list_p(nth(5, f)) } else { None })
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else if al_truthy(&(xal_t15_member_p(
                                        h,
                                        vec!["__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat", "__xa_newtype_meta"]
                                    ))) {
                                        xal_xif_valid_meta2_p(h, m, f)
                                    } else if al_truthy(&(xal_xu_head_p(h))) {
                                        xal_xu_valid_p(h, m, f)
                                    } else if (h == "abi-entry") {
                                        xa_xao_abi_entry_form_ok_p(f)
                                    } else {
                                        None
                                    }
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Check that xs is a proper list of non-nil symbols (generic/effect-polymorphic def header params).
pub fn xal_xif_sym_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none())) {
        xal_xif_sym_list_p(tail(xs))
    } else {
        None
    }
}

/// Check one def header type-parameter entry: a bare `a`/`!e` symbol, a `(a Trait ...)` constraint, or a constraint with list effect args like `(Store a (!io !fs))`.
pub fn xal_xif_hdr_tparam_p(x: Val) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        true
    } else {
        if pairp(x) {
            if al_truthy(&(xal_xif_proper_list_p(x))) {
                if pairp(tail(x)) {
                    if symbolp(head(x)) {
                        (if (!head(x).is_none()) { xal_t18_hdr_entry_args_p(tail(x)) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Check a def header's type-parameter list, accepting trait-constrained entries and Wave-T15/T18 `:where` tails beside plain tparams.
pub fn xal_xif_hdr_tparam_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) &&
        symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        (string_downcase(head(xs).to_string()) == ":where")) {
        xal_t15_where_p(tail(xs))
    } else if (pairp(xs) && al_truthy(&(xal_xif_hdr_tparam_p(head(xs))))) {
        xal_xif_hdr_tparam_list_p(tail(xs))
    } else {
        None
    }
}

/// True for a refinement binder symbol, exactly as the compiler's `xa-ref-binder-sym-p`: not nil, `t`, `_`, a keyword,
/// a `!` effect token or a module-qualified `a/b` name (the reserved `__xa_` space is rejected by the clean check).
// local
fn xal_xif_binder_p(b: Val) -> bool {
    if symbolp(b) {
        if (!b.is_none()) {
            if (!(al_eq(b, true))) {
                {
                    let s = string_downcase(b.to_string());
                    (
                        (s.len() > 0) &&
                        (
                            (!(al_at(s, 0) == 58)) &&
                            (
                                (!(al_at(s, 0) == 33)) &&
                                ((!(s == "t")) && ((!(s == "nil")) && ((!(s == "_")) && (string_find(s, "/", 0) < 0))))
                            )
                        )
                    )
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every element of `ps` is a call-shaped predicate `(head ...)` with a symbol head.
// local
fn xal_xif_preds_p(ps: Val) -> bool {
    if ps.is_none() {
        true
    } else if (pairp(ps) && pairp(head(ps)) && symbolp(head(head(ps))) && (!head(head(ps)).is_none())) {
        xal_xif_preds_p(tail(ps))
    } else {
        None
    }
}

/// True when every chain level is `(binder pred ...)` with at least one predicate.
// local
fn xal_xif_levels_p(lvs: Val) -> bool {
    if lvs.is_none() {
        true
    } else if (pairp(lvs) &&
        pairp(head(lvs)) &&
        al_truthy(&(xal_xif_binder_p(head(head(lvs))))) &&
        pairp(tail(head(lvs))) &&
        al_truthy(&(xal_xif_preds_p(tail(head(lvs)))))) {
        xal_xif_levels_p(tail(lvs))
    } else {
        None
    }
}

/// Head of a container type node of a `(ctr T)` mark (`list`, `vec`, `vector`, `pvec`, `map`), or "".
// local
fn xal_xif_ctr_head(x: Val) -> String {
    if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
        let h = string_downcase(head(x).to_string());
        let n = xal_list_len(x);
        if ((n == 2) && ((h == "list") || (h == "vec") || (h == "vector") || (h == "pvec"))) {
            h
        } else if ((n == 3) &&
            ((h == "vec") || (h == "vector")) &&
            (symbolp(nth(2, x)) || (numberp(nth(2, x)) && (!(f64p(nth(2, x))))))) {
            h
        } else if ((n == 3) && (h == "map")) {
            h
        } else {
            ""
        }
    } else {
        ""
    }
}

/// True for a record type node `(record item ...)`.
// local
fn xal_xif_rec_p(x: Val) -> bool {
    (pairp(x) && (symbolp(head(x)) && (string_downcase(head(x).to_string()) == "record")))
}

/// True for a nullable type node `(? T)`.
// local
fn xal_xif_opt_p(x: Val) -> bool {
    (pairp(x) && (symbolp(head(x)) && ((head(x).to_string() == "?") && (xal_list_len(x) == 2))))
}

/// True for the top of a `(ctr T)` mark: a container, a nullable container or alias name `(? Name)`, or a record.
// local
fn xal_xif_ctr_top_p(x: Val) -> bool {
    let t0 = (if al_truthy(&(xal_xif_opt_p(x))) { nth(1, x) } else { x });
    al_or(
        xal_xif_rec_p(t0),
        || if (!(xal_xif_ctr_head(t0) == "")) {
            true
        } else {
            if al_truthy(&(xal_xif_opt_p(x))) {
                (symbolp(t0) && ((!t0.is_none()) && (!(al_eq(t0, true)))))
            } else {
                None
            }
        }
    )
}

/// Field types of a record's items `(:k T)` / `(:k :opt T)` pushed onto `stk`; `&open` and its row stay out.
// local
fn xal_xif_rec_items(items: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(items)) {
        stk
    } else if (pairp(head(items)) && (xal_list_len(head(items)) >= 2)) {
        xal_xif_rec_items(tail(items), cons(head(reverse(head(items))), stk))
    } else {
        xal_xif_rec_items(tail(items), stk)
    }
}

/// Validates every type node of a `(ctr T)` mark: names, length indices, containers, `(? T)`, record forms, and
/// inline refinement specs `(Base binder pred ...)` with a valid binder and call-shaped predicates.
// local
fn xal_xif_ctr_types_p(stk: Vec<Val>, n: i64) -> bool {
    if stk.is_none() {
        true
    } else if (n > 4096) {
        None
    } else if (symbolp(head(stk)) || (numberp(head(stk)) && (!f64p(head(stk))))) {
        xal_xif_ctr_types_p(tail(stk), al_wrap((n + 1)))
    } else if (!(pairp(head(stk)) && al_truthy(&(xal_xif_proper_list_p(head(stk)))))) {
        None
    } else if (!(xal_xif_ctr_head(head(stk)) == "")) {
        xal_xif_ctr_types_p(append(tail(head(stk)), tail(stk)), al_wrap((n + 1)))
    } else if al_truthy(&(xal_xif_opt_p(head(stk)))) {
        xal_xif_ctr_types_p(cons(nth(1, head(stk)), tail(stk)), al_wrap((n + 1)))
    } else if al_truthy(&(xal_xif_rec_p(head(stk)))) {
        xal_xif_ctr_types_p(xal_xif_rec_items(tail(head(stk)), tail(stk)), al_wrap((n + 1)))
    } else if ((xal_list_len(head(stk)) >= 3) &&
        symbolp(head(head(stk))) &&
        al_truthy(&(xal_xif_binder_p(nth(1, head(stk))))) &&
        al_truthy(&(xal_xif_preds_p(tail(tail(head(stk))))))) {
        xal_xif_ctr_types_p(tail(stk), al_wrap((n + 1)))
    } else {
        None
    }
}

/// Strict check of slot 5 of a `__xa_type_meta` record: `(refine (binder pred ...) ...)`, the base-first chain
/// levels of a refined alias, or `(ctr T)`, the raw container, nullable container or record target of an alias that
/// carries a refinement inside.
// local
fn xal_xif_ref_mark_p(m: Val) -> bool {
    if pairp(m) {
        if al_truthy(&(xal_xif_proper_list_p(m))) {
            if symbolp(head(m)) {
                if pairp(tail(m)) {
                    if al_truthy(&(xal_t21a_clean_p(vec![m], 0))) {
                        {
                            let h = string_downcase(head(m).to_string());
                            if (h == "refine") {
                                xal_xif_levels_p(tail(m))
                            } else if (h == "ctr") {
                                if tail(tail(m)).is_none() {
                                    if al_truthy(&(xal_xif_ctr_top_p(nth(1, m)))) {
                                        xal_xif_ctr_types_p(vec![nth(1, m)], 0)
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Check that xs is a proper nil-terminated list (rejecting dotted tails on XIF1 stubs).
pub fn xal_xif_proper_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xal_xif_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Count bound parameters in an XIF1 stub parameter list, excluding the `&rest` variadic marker.
pub fn xal_xif_param_count(ps: Val, acc: i64) -> i64 {
    if ps.is_none() {
        acc
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (string_downcase(head(ps).to_string()) == "&rest")) {
        xal_xif_param_count(tail(ps), acc)
    } else {
        xal_xif_param_count(tail(ps), al_wrap((acc + 1)))
    }
}

/// Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name, with optional expected arity (`< 0` skips arity match).
pub fn xal_xif_valid_stub_ar_p(name: String, ar: i64, stub: String) -> bool {
    let r = try_parse_lisp(stub);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else {
        let fs = al_at(r, 1);
        if pairp(fs) {
            if tail(fs).is_none() {
                {
                    let f = head(fs);
                    if pairp(f) {
                        if al_truthy(&(xal_xif_proper_list_p(f))) {
                            if symbolp(head(f)) {
                                if al_truthy(&({
                                        let h = string_downcase(head(f).to_string());
                                        ((h == "def") || (h == "defun"))
                                    })) {
                                    if pairp(tail(f)) {
                                        if pairp(tail(tail(f))) {
                                            if pairp(tail(tail(tail(f)))) {
                                                if al_truthy(&(xal_xif_proper_list_p(nth(2, f)))) {
                                                    if al_truthy(&(xal_xif_records_ok_p(xal_xif_stub_param_types(nth(2, f), vec![tail(tail(tail(f)))]), 0))) {
                                                        if ((ar < 0) || (xal_xif_param_count(nth(2, f), 0) == ar)) {
                                                            {
                                                                let hdr = nth(1, f);
                                                                if (symbolp(hdr) && (!hdr.is_none())) {
                                                                    (string_downcase(hdr.to_string()) == string_downcase(name))
                                                                } else if (pairp(hdr) &&
                                                                    symbolp(head(hdr)) &&
                                                                    (!head(hdr).is_none()) &&
                                                                    pairp(tail(hdr)) &&
                                                                    al_truthy(&(xal_xif_hdr_tparam_list_p(tail(hdr))))) {
                                                                    (string_downcase(head(hdr).to_string()) == string_downcase(name))
                                                                } else {
                                                                    None
                                                                }
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Wave-T15: every `(record ...)` / `(!record ...)` form inside a stub's parameter list and return spec must follow
/// the record grammar (keyword keys, `(:k T)` or `(:k :opt T)`, no duplicate key, `&open [r]` last), so a hand-edited
/// `(record (:k))` is rejected rather than accepted as a well-formed list. Explicit stack; bounded node count.
pub fn xal_xif_records_ok_p(stk: Val, n: i64) -> bool {
    if stk.is_none() {
        true
    } else if (n > 100000) {
        None
    } else if (!pairp(head(stk))) {
        xal_xif_records_ok_p(tail(stk), al_wrap((n + 1)))
    } else if al_truthy(&(xal_xif_rec_head_p(head(head(stk))))) {
        if al_truthy(&(xal_xif_rec_items_ok_p(tail(head(stk)), None))) {
            if al_truthy(&(xal_t21_rec_fields_ok_p(tail(head(stk))))) {
                xal_xif_records_ok_p(xal_xif_rec_push_types(tail(head(stk)), tail(stk)), al_wrap((n + 1)))
            } else {
                None
            }
        } else {
            None
        }
    } else if al_truthy(&(xal_t18_dyn_head_p(head(head(stk))))) {
        if al_truthy(&(xal_t18_dyn_type_p(head(stk)))) {
            xal_xif_records_ok_p(xal_t18_dyn_push_types(head(stk), tail(stk)), al_wrap((n + 1)))
        } else {
            None
        }
    } else if al_truthy(&(xal_t21_vec_form_p(head(stk)))) {
        if al_truthy(&(xal_t21_vec_type_ok_p(head(stk)))) {
            xal_xif_records_ok_p(xal_t21_vec_push_types(head(stk), tail(stk)), al_wrap((n + 1)))
        } else {
            None
        }
    } else {
        xal_xif_records_ok_p(xal_xif_push_elems(head(stk), tail(stk)), al_wrap((n + 1)))
    }
}

/// Pushes every element of list `xs` (and an improper tail atom) onto the walk stack `rem`.
pub fn xal_xif_push_elems(xs: Val, rem: Val) -> Val {
    if xs.is_none() {
        rem
    } else if (!pairp(xs)) {
        cons(xs, rem)
    } else {
        xal_xif_push_elems(tail(xs), cons(head(xs), rem))
    }
}

/// Type positions of a stub: each typed parameter's annotation (never a binder name, so a parameter called `record`
/// is not read as a type), pushed in front of `acc` (the return spec and capability tail).
pub fn xal_xif_stub_param_types(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        xal_xif_stub_param_types(tail(ps), cons(tail(head(ps)), acc))
    } else {
        xal_xif_stub_param_types(tail(ps), acc)
    }
}

/// True for the `record` / `!record` type heads.
pub fn xal_xif_rec_head_p(h: Val) -> bool {
    (
        symbolp(h) &&
        (
            (!h.is_none()) &&
            ((string_downcase(h.to_string()) == "record") || (string_downcase(h.to_string()) == "!record"))
        )
    )
}

/// True for a keyword record key symbol (`:k`, at least one byte after the colon).
pub fn xal_xif_rec_kw_p(k: Val) -> bool {
    (
        symbolp(k) &&
        ((!k.is_none()) && ((k.to_string().len() >= 2) && (al_at(k.to_string(), 0) == 58)))
    )
}

