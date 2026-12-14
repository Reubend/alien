// [Alien pure view (rust) | 37 fns, 0 structs | 13 effectful]
// effects: sys-exec=1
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_qos_affinity {
    // export: qos-parse-uint, qos-environ-get, qos-read-proc, qos-parse-cpu-list, qos-format-cpu-list, qos-affinity-syscall-nr, qos-get-affinity, qos-thread-affinity, qos-cpu-count, qos-threads, qos-thread-cpu, qos-set-thread-affinity, qos-pin-worker, qos-pin-workers, qos-pin-tool

    use result as res;

    use common_util as _cu;

    /// Parse a non-negative decimal integer at [i, n) of s, returning -1 on an empty, non-digit, or
    /// oversized (> 12 digits) field; the bound is checked before multiplying, so it never wraps.
    // local
    fn qos_parse_uint_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
        if (i >= n) {
            acc
        } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57) && (acc < 100000000000)) {
            qos_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap(((if (acc < 0) { 0 } else { acc }) * 10)) + al_wrap((al_at(s, i) - 48)))))
        } else {
            -1
        }
    }

    /// Parse a whole string as a non-negative decimal integer, or -1 when it is malformed or empty.
    pub fn qos_parse_uint(s: Option<String>) -> i64 {
        if (s.is_none() || (s.len() == 0)) {
            -1
        } else {
            qos_parse_uint_loop(s, 0, s.len(), -1)
        }
    }

    /// Index of the first NUL byte at or after i in s, or n when none remains.
    // local
    fn qos_nul_at(s: String, i: i64, n: i64) -> i64 {
        if (i >= n) {
            n
        } else if (al_at(s, i) == 0) {
            i
        } else {
            qos_nul_at(s, al_wrap((i + 1)), n)
        }
    }

    /// Scan NUL-separated KEY=VALUE records from i for the exact prefix pfx.
    // local
    fn qos_environ_scan(env: String, pfx: String, i: i64, n: i64) -> Option<String> {
        if (i >= n) {
            None
        } else {
            let e = qos_nul_at(env, i, n);
            if al_truthy(&(string_eq_at(env, i, pfx))) {
                (&env[al_wrap((i + pfx.len()))..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                qos_environ_scan(env, pfx, al_wrap((e + 1)), n)
            }
        }
    }

    /// Look up one variable in a raw /proc/self/environ image (exact name match), or nil.
    pub fn qos_environ_get(env: String, name: String) -> Option<String> {
        qos_environ_scan(env, concat(name, "="), 0, env.len())
    }

    /// Largest CPU id and largest CPU count a cpulist may name (Linux NR_CPUS tops out far below).
    // local
    fn qos_cpu_id_max() -> i64 {
        65535
    }

    /// Push lo..hi (inclusive, ascending) onto a reversed accumulator.
    // local
    fn qos_add_range(lo: i64, hi: i64, acc: Vec<i64>) -> Vec<i64> {
        if (lo > hi) {
            acc
        } else {
            qos_add_range(al_wrap((lo + 1)), hi, cons(lo, acc))
        }
    }

    /// Parse one decimal CPU id at [i, n) as (pair value end); value -1 when there is no digit or the id
    /// exceeds qos-cpu-id-max (checked before each multiply, so accumulation never wraps).
    // local
    fn qos_cpu_num(s: String, i: i64, n: i64, acc: i64, any: bool) -> (i64, i64) {
        if ((i < n) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
            let v = al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48))));
            if (v > qos_cpu_id_max()) {
                cons(-1, i)
            } else {
                qos_cpu_num(s, al_wrap((i + 1)), n, v, true)
            }
        } else {
            cons((if al_truthy(&(any)) { acc } else { -1 }), i)
        }
    }

    /// Parse comma-separated `a` / `a-b` tokens strictly from i; nil on any malformed token (signs,
    /// stray bytes, empty fields, reversed ranges) or once more than qos-cpu-id-max + 1 ids accumulate.
    // local
    fn qos_cpu_tokens(s: String, i: i64, n: i64, acc: Vec<i64>, cnt: i64) -> Option<Vec<i64>> {
        let a = qos_cpu_num(s, i, n, 0, None);
        let lo = head(a);
        let j = tail(a);
        if (lo < 0) {
            None
        } else {
            let rng = ((j < n) && (al_at(s, j) == 45));
            let b = (if al_truthy(&(rng)) { qos_cpu_num(s, al_wrap((j + 1)), n, 0, None) } else { cons(lo, j) });
            let hi = head(b);
            let k = tail(b);
            let cnt1 = al_wrap((cnt + al_wrap((al_wrap((hi - lo)) + 1))));
            if ((hi < 0) || (lo > hi) || (cnt1 > al_wrap((qos_cpu_id_max() + 1)))) {
                None
            } else if (k == n) {
                qos_add_range(lo, hi, acc)
            } else if ((al_at(s, k) == 44) && (al_wrap((k + 1)) < n)) {
                qos_cpu_tokens(s, al_wrap((k + 1)), n, qos_add_range(lo, hi, acc), cnt1)
            } else {
                None
            }
        }
    }

    /// End of s with trailing newline, carriage return, space, and tab bytes trimmed.
    // local
    fn qos_trim_end(s: String, n: i64) -> i64 {
        if ((n > 0) &&
            ((al_at(s, al_wrap((n - 1))) == 10) ||
                (al_at(s, al_wrap((n - 1))) == 13) ||
                (al_at(s, al_wrap((n - 1))) == 32) ||
                (al_at(s, al_wrap((n - 1))) == 9))) {
            qos_trim_end(s, al_wrap((n - 1)))
        } else {
            n
        }
    }

    /// Deal a list alternately into two halves.
    // local
    fn qos_split(xs: Vec<i64>, a: Vec<i64>, b: Vec<i64>) -> (Vec<i64>, Vec<i64>) {
        if xs.is_none() {
            cons(a, b)
        } else {
            qos_split(tail(xs), cons(head(xs), b), a)
        }
    }

    /// O(n log n) merge sort of an id list (recursion depth is log2 n).
    // local
    fn qos_msort(xs: Vec<i64>) -> Vec<i64> {
        if (xs.is_none() || tail(xs).is_none()) {
            xs
        } else {
            let p = qos_split(xs, None, None);
            _cu::qos_merge(qos_msort(head(p)), qos_msort(tail(p)), None)
        }
    }

    /// Drop adjacent duplicates of an ascending list.
    // local
    fn qos_dedup(xs: Vec<i64>, acc: Vec<i64>) -> Vec<i64> {
        if xs.is_none() {
            reverse(acc)
        } else if ((!acc.is_none()) && (head(xs) == head(acc))) {
            qos_dedup(tail(xs), acc)
        } else {
            qos_dedup(tail(xs), cons(head(xs), acc))
        }
    }

    /// Canonical CPU set: ascending with duplicates removed, so procfs readback compares exactly.
    // local
    fn qos_cpu_set(xs: Vec<i64>) -> Vec<i64> {
        qos_dedup(qos_msort(xs), None)
    }

    /// Parse a Linux cpulist (`0-3,8,10-11`, trailing newline allowed) into an ascending, duplicate-free
    /// CPU id list; a malformed list (`-1`, `2x3`, `1--4`, empty fields, reversed ranges) yields nil.
    pub fn qos_parse_cpu_list(s: String) -> Vec<i64> {
        let n = qos_trim_end(s, s.len());
        if (n == 0) {
            None
        } else {
            let r = qos_cpu_tokens(s, 0, n, None, 0);
            if r.is_none() {
                None
            } else {
                qos_cpu_set(r)
            }
        }
    }

    /// Render a CPU id list as a comma-separated cpulist accepted by taskset -c.
    pub fn qos_format_cpu_list(cpus: Vec<i64>) -> String {
        string_join(_cu::join_ints_loop(cpus, None), ",")
    }

    /// Verified Linux syscall numbers for affinity work: x86-64 203/204/309, AArch64 122/123/168
    /// (asm-generic); -1 for unknown names or targets. Mirrors xa-acr-rt-qos-syscall-nr in the driver.
    pub fn qos_affinity_syscall_nr(target: Symbol, name: Symbol) -> i64 {
        if al_eq(target, sym(":x86-64")) {
            if al_eq(name, sym(":sched_setaffinity")) {
                203
            } else if al_eq(name, sym(":sched_getaffinity")) {
                204
            } else if al_eq(name, sym(":getcpu")) {
                309
            } else {
                -1
            }
        } else if al_eq(target, sym(":aarch64")) {
            if al_eq(name, sym(":sched_setaffinity")) {
                122
            } else if al_eq(name, sym(":sched_getaffinity")) {
                123
            } else if al_eq(name, sym(":getcpu")) {
                168
            } else {
                -1
            }
        } else {
            -1
        }
    }

    /// Value of a `Key:\tvalue` line in a /proc status image, or nil when the key is absent.
    // local
    fn qos_status_field(text: String, key: String) -> Option<String> {
        let pfx = concat(key, ":");
        let p0 = if al_truthy(&(string_eq_at(text, 0, pfx))) {
            0
        } else {
            string_find(text, concat("\n", pfx), 0)
        };
        let start = (if (p0 < 0) { -1 } else { (if (p0 == 0) { pfx.len() } else { al_wrap((p0 + al_wrap((1 + pfx.len())))) }) });
        if (start < 0) {
            None
        } else {
            let n = text.len();
            let v0 = _cu::md_left(text, start, n);
            let nl = string_find(text, "\n", v0);
            (&text[v0..(if (nl < 0) { n } else { nl })] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Read a procfs file, or nil when it is missing or vanishes between lookup and read (a thread that
    /// exited, a missing mount): the read is trapped, so no I/O error escapes the Result API.
    // !caps: (!fs-ro !try)
    pub fn qos_read_proc(path: String) -> Option<String> {
        let r = xa_try(
            (|| -> String {
                read_file(path)
            })
        );
        if (vecp(r) && al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1))) {
            al_at(r, 1)
        } else {
            None
        }
    }

    /// Parse Cpus_allowed_list from a status image into an Ok CPU list, or Err :affinity_unavailable.
    // local
    fn qos_affinity_of(text: Option<String>) -> res::Result<Vec<i64>, Symbol> {
        let v = (if text.is_none() { None } else { qos_status_field(text, "Cpus_allowed_list") });
        if v.is_none() {
            res::err(sym(":affinity_unavailable"))
        } else {
            let cpus = qos_parse_cpu_list(v);
            if cpus.is_none() {
                res::err(sym(":affinity_unavailable"))
            } else {
                res::ok(cpus)
            }
        }
    }

    /// CPUs this process may run on (sched_getaffinity view honoring cgroup cpusets).
    // !caps: (!fs-ro !try)
    pub fn qos_get_affinity() -> res::Result<Vec<i64>, Symbol> {
        qos_affinity_of(qos_read_proc("/proc/self/status"))
    }

    /// CPUs one OS thread of this process may run on, or Err :no_such_thread.
    // !caps: (!fs-ro !try)
    pub fn qos_thread_affinity(tid: i64) -> res::Result<Vec<i64>, Symbol> {
        let text = qos_read_proc(concat("/proc/self/task/", tid.to_string(), "/status"));
        if text.is_none() {
            res::err(sym(":no_such_thread"))
        } else {
            qos_affinity_of(text)
        }
    }

    /// Number of CPUs usable by this process (affinity mask, then sysfs online list, then 1).
    // !caps: (!fs-ro !try)
    pub fn qos_cpu_count() -> i64 {
        let __xar_m = qos_get_affinity();
        if false {
            cpus.len()
        } else if false {
            let on = qos_read_proc("/sys/devices/system/cpu/online");
            let n = (if on.is_none() { 0 } else { qos_parse_cpu_list(on).len() });
            if (n > 0) {
                n
            } else {
                1
            }
        } else {
            None
        }
    }

    /// Parse decimal directory names into thread ids, ignoring anything else.
    // local
    fn qos_tids_of(names: Vec<String>, acc: Vec<i64>) -> Vec<i64> {
        if names.is_none() {
            acc
        } else {
            let v = qos_parse_uint(head(names));
            qos_tids_of(tail(names), (if (v > 0) { cons(v, acc) } else { acc }))
        }
    }

    /// Ascending OS thread ids of this process (main thread, ACR workers, dirty I/O, reactor).
    // !caps: (!fs-ro !try)
    pub fn qos_threads() -> Vec<i64> {
        let r = xa_try(
            (|| -> Vec<String> {
                sys_readdir("/proc/self/task")
            })
        );
        if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) {
            qos_cpu_set(qos_tids_of(al_at(r, 1), None))
        } else {
            None
        }
    }

    /// Index of the last ')' in s (end of the comm field of a stat line), or -1.
    // local
    fn qos_last_paren(s: String, i: i64) -> i64 {
        if (i < 0) {
            -1
        } else if (al_at(s, i) == 41) {
            i
        } else {
            qos_last_paren(s, al_wrap((i - 1)))
        }
    }

    /// Return the k-th space-separated field of s starting at i, or nil.
    // local
    fn qos_nth_field(s: String, i: i64, n: i64, k: i64) -> Option<String> {
        let b = _cu::md_left(s, i, n);
        let e = string_find(s, " ", b);
        let e1 = (if (e < 0) { n } else { e });
        if (b >= n) {
            None
        } else if (k == 0) {
            (&s[b..e1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            qos_nth_field(s, e1, n, al_wrap((k - 1)))
        }
    }

    /// CPU a thread last ran on (`/proc/self/task/<tid>/stat` field 39, the getcpu view), or -1.
    // !caps: (!fs-ro !try)
    pub fn qos_thread_cpu(tid: i64) -> i64 {
        let st = qos_read_proc(concat("/proc/self/task/", tid.to_string(), "/stat"));
        if st.is_none() {
            -1
        } else {
            let rp = qos_last_paren(st, al_wrap((st.len() - 1)));
            if (rp < 0) {
                -1
            } else {
                let f = qos_nth_field(st, al_wrap((rp + 1)), st.len(), 36);
                qos_parse_uint(f)
            }
        }
    }

    /// True when path is a regular file with at least one execute bit (directories never qualify).
    // local
    // !caps: (!fs-ro !try)
    fn qos_exec_file_p(path: String) -> bool {
        let r = xa_try(
            (|| {
                sys_stat(path)
            })
        );
        if (vecp(r) && al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
            let mode = nth(2, al_at(r, 1));
            (numberp(mode) && (((mode & 61440) == 32768) && (!((mode & 73) == 0))))
        } else {
            None
        }
    }

    /// First executable regular taskset among the trusted system bin directories, or nil.
    // !caps: (!fs-ro !try)
    pub fn qos_pin_tool() -> Option<String> {
        if al_truthy(&(qos_exec_file_p("/usr/bin/taskset"))) {
            "/usr/bin/taskset"
        } else if al_truthy(&(qos_exec_file_p("/bin/taskset"))) {
            "/bin/taskset"
        } else if al_truthy(&(qos_exec_file_p("/usr/local/bin/taskset"))) {
            "/usr/local/bin/taskset"
        } else {
            None
        }
    }

    /// True when every element of xs is a member of allowed.
    // local
    fn qos_all_member(xs: Vec<i64>, allowed: Vec<i64>) -> bool {
        if xs.is_none() {
            true
        } else if (member(head(xs), allowed)).is_none() {
            None
        } else {
            qos_all_member(tail(xs), allowed)
        }
    }

    /// Restrict one OS thread to cpus (sched_setaffinity via taskset), verifying the canonical (sorted,
    /// deduplicated) set through procfs. Errors: :empty_cpu_set, :affinity_unavailable,
    /// :cpu_not_allowed (outside the container cpuset), :no_such_thread, :pin_tool_missing,
    /// :pin_denied, :pin_unverified.
    // !caps: (!fs-ro !exec !try)
    pub fn qos_set_thread_affinity(tid: i64, cpus0: Vec<i64>) -> res::Result<Vec<i64>, Symbol> {
        let cpus = qos_cpu_set(cpus0);
        if cpus.is_none() {
            res::err(sym(":empty_cpu_set"))
        } else {
            let __xar_m = qos_get_affinity();
            if false {
                res::err(e)
            } else if false {
                if (!(al_truthy(&(qos_all_member(cpus, allowed))))) {
                    res::err(sym(":cpu_not_allowed"))
                } else if al_truthy(&(res::err_p(qos_thread_affinity(tid)))) {
                    res::err(sym(":no_such_thread"))
                } else {
                    let tool = qos_pin_tool();
                    if tool.is_none() {
                        res::err(sym(":pin_tool_missing"))
                    } else {
                        let ex = sys_exec(vec![tool, "-p", "-c", qos_format_cpu_list(cpus), tid.to_string()], "");
                        if (!(nth(0, ex) == 0)) {
                            if al_truthy(&(res::err_p(qos_thread_affinity(tid)))) {
                                res::err(sym(":no_such_thread"))
                            } else {
                                res::err(sym(":pin_denied"))
                            }
                        } else {
                            let __xar_m_2 = qos_thread_affinity(tid);
                            if false {
                                if (now == cpus) {
                                    res::ok(now)
                                } else {
                                    res::err(sym(":pin_unverified"))
                                }
                            } else if false {
                                res::err(e)
                            } else {
                                None
                            }
                        }
                    }
                }
            } else {
                None
            }
        }
    }

    /// Pin one OS thread (an ACR worker) to a single CPU.
    // !caps: (!fs-ro !exec !try)
    pub fn qos_pin_worker(tid: i64, cpu: i64) -> res::Result<i64, Symbol> {
        let __xar_m = qos_set_thread_affinity(tid, vec![cpu]);
        if false {
            res::ok(cpu)
        } else if false {
            res::err(e)
        } else {
            None
        }
    }

    /// Best-effort restore of saved (tid . original-cpus) affinities after a partial pin failure.
    // local
    // !caps: (!fs-ro !exec !try)
    fn qos_pin_rollback(saved: Vec<(i64, Vec<i64>)>) -> bool {
        if saved.is_none() {
            true
        } else {
            qos_set_thread_affinity(head(head(saved)), tail(head(saved)));
            qos_pin_rollback(tail(saved))
        }
    }

    /// Pin each thread in tids round-robin over allowed CPUs. A thread that exits meanwhile is skipped;
    /// any other error restores every thread already pinned to its original mask and is returned.
    // local
    // !caps: (!fs-ro !exec !try)
    fn qos_pin_loop(tids: Vec<i64>, cpus: Vec<i64>, all: Vec<i64>, acc: Vec<(i64, i64)>, saved: Vec<(i64, Vec<i64>)>) -> res::Result<Vec<(i64, i64)>, Symbol> {
        if tids.is_none() {
            res::ok(reverse(acc))
        } else {
            let tid = head(tids);
            let cpu = (if cpus.is_none() { head(all) } else { head(cpus) });
            let rest = (if cpus.is_none() { tail(all) } else { tail(cpus) });
            let __xar_m = qos_thread_affinity(tid);
            if false {
                qos_pin_loop(tail(tids), cpus, all, acc, saved)
            } else if false {
                let __xar_m_2 = qos_pin_worker(tid, cpu);
                if false {
                    qos_pin_loop(tail(tids), rest, all, cons(cons(tid, cpu), acc), cons(cons(tid, orig), saved))
                } else if false {
                    if al_eq(e, sym(":no_such_thread")) {
                        qos_pin_loop(tail(tids), cpus, all, acc, saved)
                    } else {
                        qos_pin_rollback(cons(cons(tid, orig), saved));
                        res::err(e)
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    }

    /// Remove one id from an ascending id list.
    // local
    fn qos_drop_id(xs: Vec<i64>, id: i64, acc: Vec<i64>) -> Vec<i64> {
        if xs.is_none() {
            reverse(acc)
        } else if (head(xs) == id) {
            qos_drop_id(tail(xs), id, acc)
        } else {
            qos_drop_id(tail(xs), id, cons(head(xs), acc))
        }
    }

    /// Pin every non-main OS thread (ACR scheduler workers plus I/O helpers) to its own allowed CPU,
    /// returning (tid . cpu) pairs; a failure leaves no thread partially pinned (see qos-pin-loop).
    // !caps: (!fs-ro !exec !try)
    pub fn qos_pin_workers() -> res::Result<Vec<(i64, i64)>, Symbol> {
        let __xar_m = qos_get_affinity();
        if false {
            res::err(e)
        } else if false {
            let self_link = sys_readlink("/proc/self");
            let main_tid = (if self_link.is_none() { -1 } else { qos_parse_uint(self_link) });
            let all = qos_threads();
            let tids = (if (main_tid > 0) { qos_drop_id(all, main_tid, None) } else { (if all.is_none() { None } else { tail(all) }) });
            if all.is_none() {
                res::err(sym(":no_such_thread"))
            } else {
                qos_pin_loop(tids, allowed, allowed, None, None)
            }
        } else {
            None
        }
    }

}

