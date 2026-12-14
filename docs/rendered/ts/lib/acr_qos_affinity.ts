// [Alien pure view (ts) | 37 fns, 0 structs | 13 effectful]
// effects: sys-exec=1
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as res from "./result";

import * as _cu from "./common_util";

export namespace acr_qos_affinity {
  // export: qos-parse-uint, qos-environ-get, qos-read-proc, qos-parse-cpu-list, qos-format-cpu-list, qos-affinity-syscall-nr, qos-get-affinity, qos-thread-affinity, qos-cpu-count, qos-threads, qos-thread-cpu, qos-set-thread-affinity, qos-pin-worker, qos-pin-workers, qos-pin-tool

  /**
   * Parse a non-negative decimal integer at [i, n) of s, returning -1 on an empty, non-digit, or
   * oversized (> 12 digits) field; the bound is checked before multiplying, so it never wraps.
   */
  // local
  function qosParseUintLoop(s: string, i: bigint, n: bigint, acc: bigint): bigint {
    if ((i >= n)) {
      return acc;
    } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n) && (acc < 100000000000n))) {
      return qosParseUintLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((((acc < 0n) ? 0n : acc) * 10n)) + al_wrap((al_at(s, i) - 48n)))));
    } else {
      return -1n;
    }
  }

  /** Parse a whole string as a non-negative decimal integer, or -1 when it is malformed or empty. */
  export function qosParseUint(s: string | null): bigint {
    if (((s === null) || (al_len(s) === 0n))) {
      return -1n;
    } else {
      return qosParseUintLoop(s, 0n, al_len(s), -1n);
    }
  }

  /** Index of the first NUL byte at or after i in s, or n when none remains. */
  // local
  function qosNulAt(s: string, i: bigint, n: bigint): bigint {
    if ((i >= n)) {
      return n;
    } else if ((al_at(s, i) === 0n)) {
      return i;
    } else {
      return qosNulAt(s, al_wrap((i + 1n)), n);
    }
  }

  /** Scan NUL-separated KEY=VALUE records from i for the exact prefix pfx. */
  // local
  function qosEnvironScan(env: string, pfx: string, i: bigint, n: bigint): string | null {
    if ((i >= n)) {
      return null;
    } else {
      const e = qosNulAt(env, i, n);
      if (al_truthy(stringEqAt(env, i, pfx))) {
        return al_sub(env, al_wrap((i + al_len(pfx))), e);
      } else {
        return qosEnvironScan(env, pfx, al_wrap((e + 1n)), n);
      }
    }
  }

  /** Look up one variable in a raw /proc/self/environ image (exact name match), or nil. */
  export function qosEnvironGet(env: string, name: string): string | null {
    return qosEnvironScan(env, (name + "="), 0n, al_len(env));
  }

  /** Largest CPU id and largest CPU count a cpulist may name (Linux NR_CPUS tops out far below). */
  // local
  function qosCpuIdMax(): bigint {
    return 65535n;
  }

  /** Push lo..hi (inclusive, ascending) onto a reversed accumulator. */
  // local
  function qosAddRange(lo: bigint, hi: bigint, acc: readonly bigint[]): readonly bigint[] {
    if ((lo > hi)) {
      return acc;
    } else {
      return qosAddRange(al_wrap((lo + 1n)), hi, cons(lo, acc));
    }
  }

  /**
   * Parse one decimal CPU id at [i, n) as (pair value end); value -1 when there is no digit or the id
   * exceeds qos-cpu-id-max (checked before each multiply, so accumulation never wraps).
   */
  // local
  function qosCpuNum(s: string, i: bigint, n: bigint, acc: bigint, any: boolean): [bigint, bigint] {
    if (((i < n) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
      const v = al_wrap((al_wrap((acc * 10n)) + al_wrap((al_at(s, i) - 48n))));
      if ((v > qosCpuIdMax())) {
        return cons(-1n, i);
      } else {
        return qosCpuNum(s, al_wrap((i + 1n)), n, v, true);
      }
    } else {
      return cons((al_truthy(any) ? acc : -1n), i);
    }
  }

  /**
   * Parse comma-separated `a` / `a-b` tokens strictly from i; nil on any malformed token (signs,
   * stray bytes, empty fields, reversed ranges) or once more than qos-cpu-id-max + 1 ids accumulate.
   */
  // local
  function qosCpuTokens(s: string, i: bigint, n: bigint, acc: readonly bigint[], cnt: bigint): readonly bigint[] | null {
    const a = qosCpuNum(s, i, n, 0n, null);
    const lo = a[0];
    const j = a[1];
    if ((lo < 0n)) {
      return null;
    } else {
      const rng = (al_bool((j < n)) && al_bool((al_at(s, j) === 45n)));
      const b = (al_truthy(rng) ? qosCpuNum(s, al_wrap((j + 1n)), n, 0n, null) : cons(lo, j));
      const hi = b[0];
      const k = b[1];
      const cnt1 = al_wrap((cnt + al_wrap((al_wrap((hi - lo)) + 1n))));
      if (((hi < 0n) || (lo > hi) || (cnt1 > al_wrap((qosCpuIdMax() + 1n))))) {
        return null;
      } else if ((k === n)) {
        return qosAddRange(lo, hi, acc);
      } else if (((al_at(s, k) === 44n) && (al_wrap((k + 1n)) < n))) {
        return qosCpuTokens(s, al_wrap((k + 1n)), n, qosAddRange(lo, hi, acc), cnt1);
      } else {
        return null;
      }
    }
  }

  /** End of s with trailing newline, carriage return, space, and tab bytes trimmed. */
  // local
  function qosTrimEnd(s: string, n: bigint): bigint {
    if (((n > 0n) &&
      ((al_at(s, al_wrap((n - 1n))) === 10n) ||
        (al_at(s, al_wrap((n - 1n))) === 13n) ||
        (al_at(s, al_wrap((n - 1n))) === 32n) ||
        (al_at(s, al_wrap((n - 1n))) === 9n)))) {
      return qosTrimEnd(s, al_wrap((n - 1n)));
    } else {
      return n;
    }
  }

  /** Deal a list alternately into two halves. */
  // local
  function qosSplit(xs: readonly bigint[], a: readonly bigint[], b: readonly bigint[]): [readonly bigint[], readonly bigint[]] {
    if ((xs === null)) {
      return cons(a, b);
    } else {
      return qosSplit(tail(xs), cons(head(xs), b), a);
    }
  }

  /** O(n log n) merge sort of an id list (recursion depth is log2 n). */
  // local
  function qosMsort(xs: readonly bigint[]): readonly bigint[] {
    if (((xs === null) || (tail(xs) === null))) {
      return xs;
    } else {
      const p = qosSplit(xs, null, null);
      return _cu.qosMerge(qosMsort(p[0]), qosMsort(p[1]), null);
    }
  }

  /** Drop adjacent duplicates of an ascending list. */
  // local
  function qosDedup(xs: readonly bigint[], acc: readonly bigint[]): readonly bigint[] {
    if ((xs === null)) {
      return reverse(acc);
    } else if (((!(acc === null)) && (head(xs) === head(acc)))) {
      return qosDedup(tail(xs), acc);
    } else {
      return qosDedup(tail(xs), cons(head(xs), acc));
    }
  }

  /** Canonical CPU set: ascending with duplicates removed, so procfs readback compares exactly. */
  // local
  function qosCpuSet(xs: readonly bigint[]): readonly bigint[] {
    return qosDedup(qosMsort(xs), null);
  }

  /**
   * Parse a Linux cpulist (`0-3,8,10-11`, trailing newline allowed) into an ascending, duplicate-free
   * CPU id list; a malformed list (`-1`, `2x3`, `1--4`, empty fields, reversed ranges) yields nil.
   */
  export function qosParseCpuList(s: string): readonly bigint[] {
    const n = qosTrimEnd(s, al_len(s));
    if ((n === 0n)) {
      return null;
    } else {
      const r = qosCpuTokens(s, 0n, n, null, 0n);
      if ((r === null)) {
        return null;
      } else {
        return qosCpuSet(r);
      }
    }
  }

  /** Render a CPU id list as a comma-separated cpulist accepted by taskset -c. */
  export function qosFormatCpuList(cpus: readonly bigint[]): string {
    return stringJoin(_cu.joinIntsLoop(cpus, null), ",");
  }

  /**
   * Verified Linux syscall numbers for affinity work: x86-64 203/204/309, AArch64 122/123/168
   * (asm-generic); -1 for unknown names or targets. Mirrors xa-acr-rt-qos-syscall-nr in the driver.
   */
  export function qosAffinitySyscallNr(target: string, name: string): bigint {
    if (al_eq(target, sym(":x86-64"))) {
      if (al_eq(name, sym(":sched_setaffinity"))) {
        return 203n;
      } else if (al_eq(name, sym(":sched_getaffinity"))) {
        return 204n;
      } else if (al_eq(name, sym(":getcpu"))) {
        return 309n;
      } else {
        return -1n;
      }
    } else if (al_eq(target, sym(":aarch64"))) {
      if (al_eq(name, sym(":sched_setaffinity"))) {
        return 122n;
      } else if (al_eq(name, sym(":sched_getaffinity"))) {
        return 123n;
      } else if (al_eq(name, sym(":getcpu"))) {
        return 168n;
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  }

  /** Value of a `Key:\tvalue` line in a /proc status image, or nil when the key is absent. */
  // local
  function qosStatusField(text: string, key: string): string | null {
    const pfx = (key + ":");
    const p0 = (al_truthy(stringEqAt(text, 0n, pfx)) ? 0n : stringFind(text, ("\n" + pfx), 0n));
    const start = ((p0 < 0n) ? -1n : ((p0 === 0n) ? al_len(pfx) : al_wrap((p0 + al_wrap((1n + al_len(pfx)))))));
    if ((start < 0n)) {
      return null;
    } else {
      const n = al_len(text);
      const v0 = _cu.mdLeft(text, start, n);
      const nl = stringFind(text, "\n", v0);
      return al_sub(text, v0, ((nl < 0n) ? n : nl));
    }
  }

  /**
   * Read a procfs file, or nil when it is missing or vanishes between lookup and read (a thread that
   * exited, a missing mount): the read is trapped, so no I/O error escapes the Result API.
   */
  /** @caps (!fs-ro !try) */
  export function qosReadProc(path: string): string | null {
    const r = xaTry(
      ((): string => {
        return readFile(path);
      })
    );
    if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n)))) {
      return al_at(r, 1n);
    } else {
      return null;
    }
  }

  /** Parse Cpus_allowed_list from a status image into an Ok CPU list, or Err :affinity_unavailable. */
  // local
  function qosAffinityOf(text: string | null): res.Result<readonly bigint[], string> {
    const v = ((text === null) ? null : qosStatusField(text, "Cpus_allowed_list"));
    if ((v === null)) {
      return res.err(sym(":affinity_unavailable"));
    } else {
      const cpus = qosParseCpuList(v);
      if ((cpus === null)) {
        return res.err(sym(":affinity_unavailable"));
      } else {
        return res.ok(cpus);
      }
    }
  }

  /** CPUs this process may run on (sched_getaffinity view honoring cgroup cpusets). */
  /** @caps (!fs-ro !try) */
  export function qosGetAffinity(): res.Result<readonly bigint[], string> {
    return qosAffinityOf(qosReadProc("/proc/self/status"));
  }

  /** CPUs one OS thread of this process may run on, or Err :no_such_thread. */
  /** @caps (!fs-ro !try) */
  export function qosThreadAffinity(tid: bigint): res.Result<readonly bigint[], string> {
    const text = qosReadProc(("/proc/self/task/" + al_str(tid) + "/status"));
    if ((text === null)) {
      return res.err(sym(":no_such_thread"));
    } else {
      return qosAffinityOf(text);
    }
  }

  /** Number of CPUs usable by this process (affinity mask, then sysfs online list, then 1). */
  /** @caps (!fs-ro !try) */
  export function qosCpuCount(): bigint {
    const __xar_m = qosGetAffinity();
    if (false) {
      return al_len(cpus);
    }
    if (false) {
      const on = qosReadProc("/sys/devices/system/cpu/online");
      const n = ((on === null) ? 0n : al_len(qosParseCpuList(on)));
      if ((n > 0n)) {
        return n;
      } else {
        return 1n;
      }
    }
    return null;
  }

  /** Parse decimal directory names into thread ids, ignoring anything else. */
  // local
  function qosTidsOf(names: readonly string[], acc: readonly bigint[]): readonly bigint[] {
    if ((names === null)) {
      return acc;
    } else {
      const v = qosParseUint(head(names));
      return qosTidsOf(tail(names), ((v > 0n) ? cons(v, acc) : acc));
    }
  }

  /** Ascending OS thread ids of this process (main thread, ACR workers, dirty I/O, reactor). */
  /** @caps (!fs-ro !try) */
  export function qosThreads(): readonly bigint[] {
    const r = xaTry(
      ((): readonly string[] => {
        return sysReaddir("/proc/self/task");
      })
    );
    if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")))) {
      return qosCpuSet(qosTidsOf(al_at(r, 1n), null));
    } else {
      return null;
    }
  }

  /** Index of the last ')' in s (end of the comm field of a stat line), or -1. */
  // local
  function qosLastParen(s: string, i: bigint): bigint {
    if ((i < 0n)) {
      return -1n;
    } else if ((al_at(s, i) === 41n)) {
      return i;
    } else {
      return qosLastParen(s, al_wrap((i - 1n)));
    }
  }

  /** Return the k-th space-separated field of s starting at i, or nil. */
  // local
  function qosNthField(s: string, i: bigint, n: bigint, k: bigint): string | null {
    const b = _cu.mdLeft(s, i, n);
    const e = stringFind(s, " ", b);
    const e1 = ((e < 0n) ? n : e);
    if ((b >= n)) {
      return null;
    } else if ((k === 0n)) {
      return al_sub(s, b, e1);
    } else {
      return qosNthField(s, e1, n, al_wrap((k - 1n)));
    }
  }

  /** CPU a thread last ran on (`/proc/self/task/<tid>/stat` field 39, the getcpu view), or -1. */
  /** @caps (!fs-ro !try) */
  export function qosThreadCpu(tid: bigint): bigint {
    const st = qosReadProc(("/proc/self/task/" + al_str(tid) + "/stat"));
    if ((st === null)) {
      return -1n;
    } else {
      const rp = qosLastParen(st, al_wrap((al_len(st) - 1n)));
      if ((rp < 0n)) {
        return -1n;
      } else {
        const f = qosNthField(st, al_wrap((rp + 1n)), al_len(st), 36n);
        return qosParseUint(f);
      }
    }
  }

  /** True when path is a regular file with at least one execute bit (directories never qualify). */
  // local
  /** @caps (!fs-ro !try) */
  function qosExecFileP(path: string): boolean {
    const r = xaTry(
      (() => {
        return sysStat(path);
      })
    );
    if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))) {
      const mode = nth(2n, al_at(r, 1n));
      return (numberp(mode) && (al_bool(((mode & 61440n) === 32768n)) && al_bool((!((mode & 73n) === 0n)))));
    } else {
      return null;
    }
  }

  /** First executable regular taskset among the trusted system bin directories, or nil. */
  /** @caps (!fs-ro !try) */
  export function qosPinTool(): string | null {
    if (al_truthy(qosExecFileP("/usr/bin/taskset"))) {
      return "/usr/bin/taskset";
    } else if (al_truthy(qosExecFileP("/bin/taskset"))) {
      return "/bin/taskset";
    } else if (al_truthy(qosExecFileP("/usr/local/bin/taskset"))) {
      return "/usr/local/bin/taskset";
    } else {
      return null;
    }
  }

  /** True when every element of xs is a member of allowed. */
  // local
  function qosAllMember(xs: readonly bigint[], allowed: readonly bigint[]): boolean {
    if ((xs === null)) {
      return true;
    } else if ((member(head(xs), allowed) === null)) {
      return null;
    } else {
      return qosAllMember(tail(xs), allowed);
    }
  }

  /**
   * Restrict one OS thread to cpus (sched_setaffinity via taskset), verifying the canonical (sorted,
   * deduplicated) set through procfs. Errors: :empty_cpu_set, :affinity_unavailable,
   * :cpu_not_allowed (outside the container cpuset), :no_such_thread, :pin_tool_missing,
   * :pin_denied, :pin_unverified.
   */
  /** @caps (!fs-ro !exec !try) */
  export function qosSetThreadAffinity(tid: bigint, cpus0: readonly bigint[]): res.Result<readonly bigint[], string> {
    const cpus = qosCpuSet(cpus0);
    if ((cpus === null)) {
      return res.err(sym(":empty_cpu_set"));
    } else {
      const __xar_m = qosGetAffinity();
      if (false) {
        return res.err(e);
      }
      if (false) {
        if ((!(al_truthy(qosAllMember(cpus, allowed))))) {
          return res.err(sym(":cpu_not_allowed"));
        } else if (al_truthy(res.errP(qosThreadAffinity(tid)))) {
          return res.err(sym(":no_such_thread"));
        } else {
          const tool = qosPinTool();
          if ((tool === null)) {
            return res.err(sym(":pin_tool_missing"));
          } else {
            const ex = sysExec([tool, "-p", "-c", qosFormatCpuList(cpus), al_str(tid)], "");
            if ((!(nth(0n, ex) === 0n))) {
              if (al_truthy(res.errP(qosThreadAffinity(tid)))) {
                return res.err(sym(":no_such_thread"));
              } else {
                return res.err(sym(":pin_denied"));
              }
            } else {
              const __xar_m_2 = qosThreadAffinity(tid);
              if (false) {
                if (al_equal(now, cpus)) {
                  return res.ok(now);
                } else {
                  return res.err(sym(":pin_unverified"));
                }
              }
              if (false) {
                return res.err(e);
              }
              return null;
            }
          }
        }
      }
      return null;
    }
  }

  /** Pin one OS thread (an ACR worker) to a single CPU. */
  /** @caps (!fs-ro !exec !try) */
  export function qosPinWorker(tid: bigint, cpu: bigint): res.Result<bigint, string> {
    const __xar_m = qosSetThreadAffinity(tid, [cpu]);
    if (false) {
      return res.ok(cpu);
    }
    if (false) {
      return res.err(e);
    }
    return null;
  }

  /** Best-effort restore of saved (tid . original-cpus) affinities after a partial pin failure. */
  // local
  /** @caps (!fs-ro !exec !try) */
  function qosPinRollback(saved: readonly [bigint, readonly bigint[]][]): boolean {
    if ((saved === null)) {
      return true;
    } else {
      qosSetThreadAffinity(head(saved)[0], head(saved)[1]);
      return qosPinRollback(tail(saved));
    }
  }

  /**
   * Pin each thread in tids round-robin over allowed CPUs. A thread that exits meanwhile is skipped;
   * any other error restores every thread already pinned to its original mask and is returned.
   */
  // local
  /** @caps (!fs-ro !exec !try) */
  function qosPinLoop(tids: readonly bigint[], cpus: readonly bigint[], all: readonly bigint[], acc: readonly [bigint, bigint][], saved: readonly [bigint, readonly bigint[]][]): res.Result<readonly [bigint, bigint][], string> {
    if ((tids === null)) {
      return res.ok(reverse(acc));
    } else {
      const tid = head(tids);
      const cpu = ((cpus === null) ? head(all) : head(cpus));
      const rest = ((cpus === null) ? tail(all) : tail(cpus));
      const __xar_m = qosThreadAffinity(tid);
      if (false) {
        return qosPinLoop(tail(tids), cpus, all, acc, saved);
      }
      if (false) {
        const __xar_m_2 = qosPinWorker(tid, cpu);
        if (false) {
          return qosPinLoop(tail(tids), rest, all, cons(cons(tid, cpu), acc), cons(cons(tid, orig), saved));
        }
        if (false) {
          if (al_eq(e, sym(":no_such_thread"))) {
            return qosPinLoop(tail(tids), cpus, all, acc, saved);
          } else {
            qosPinRollback(cons(cons(tid, orig), saved));
            return res.err(e);
          }
        }
        return null;
      }
      return null;
    }
  }

  /** Remove one id from an ascending id list. */
  // local
  function qosDropId(xs: readonly bigint[], id: bigint, acc: readonly bigint[]): readonly bigint[] {
    if ((xs === null)) {
      return reverse(acc);
    } else if ((head(xs) === id)) {
      return qosDropId(tail(xs), id, acc);
    } else {
      return qosDropId(tail(xs), id, cons(head(xs), acc));
    }
  }

  /**
   * Pin every non-main OS thread (ACR scheduler workers plus I/O helpers) to its own allowed CPU,
   * returning (tid . cpu) pairs; a failure leaves no thread partially pinned (see qos-pin-loop).
   */
  /** @caps (!fs-ro !exec !try) */
  export function qosPinWorkers(): res.Result<readonly [bigint, bigint][], string> {
    const __xar_m = qosGetAffinity();
    if (false) {
      return res.err(e);
    }
    if (false) {
      const selfLink = sysReadlink("/proc/self");
      const mainTid = ((selfLink === null) ? -1n : qosParseUint(selfLink));
      const all = qosThreads();
      const tids = ((mainTid > 0n) ? qosDropId(all, mainTid, null) : ((all === null) ? null : tail(all)));
      if ((all === null)) {
        return res.err(sym(":no_such_thread"));
      } else {
        return qosPinLoop(tids, allowed, allowed, null, null);
      }
    }
    return null;
  }

}

