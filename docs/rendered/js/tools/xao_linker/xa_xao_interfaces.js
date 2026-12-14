// [Alien pure view (js) | 128 fns, 0 structs | 41 effectful]
// effects: sys-exec=5, spawn=3
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v, i, d) { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Send one initial job to each spawned actor worker and return remaining queued jobs plus active count. */
/** @template A @param {readonly Pid[]} pids @param {readonly A[]} jobs @param {bigint} pending @caps !actors */
function xalDispatchInit(pids, jobs, pending) {
  if (((pids === null) || (jobs === null))) {
    return [jobs, pending];
  } else {
    send(head(pids), head(jobs));
    return xalDispatchInit(tail(pids), tail(jobs), al_wrap((pending + 1n)));
  }
}

/**
 * 8a. Parallel Source Content Hashing (keeps 3.5MB+ source strings OFF main thread GC heap!)
 * Read a regular source file under xa-try, returning nil on missing, non-regular (dir/FIFO/device), or I/O error.
 */
/** @param {string} path @caps (!fs-ro !try) */
function xalReadInput(path) {
  if ((!al_truthy(xalRegStatP(xalStatQuiet(path))))) {
    return null;
  } else {
    const result = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if (al_eq(al_at(result, 0n), sym("ok"))) {
      return al_at(result, 1n);
    } else {
      return null;
    }
  }
}

/** Stat and read a regular file without !try for worker actor contexts (rejecting directories, FIFOs, and devices). */
/** @param {string} path @caps !fs-ro */
function xalReadInputNotry(path) {
  const st = sysStat(path);
  if ((!al_truthy(xalRegStatP(st)))) {
    return null;
  } else {
    return readFile(path);
  }
}

/** Stat, read, and SHA-256 hash a worker's assigned batch of source files off the main heap. */
/** @param {readonly XalIntstrpair[]} items @param {XalVeclist} acc @caps (!fs-ro !try) @returns {readonly unknown[]} */
function xalHashBatchLoop(items, acc) {
  if ((items === null)) {
    return [sym("ok"), reverse(acc)];
  } else {
    const it = head(items);
    const idx = head(it);
    const p = tail(it);
    const st = xalStatQuiet(p);
    if ((!al_truthy(xalRegStatP(st)))) {
      return [sym("err"), idx, ("Source file not found or not a regular file: " + p)];
    } else {
      const sz = head(st);
      const mt = head(tail(st));
      const src = xalReadInput(p);
      if ((src === null)) {
        return [sym("err"), idx, ("Cannot read source file: " + p)];
      } else {
        return xalHashBatchLoop(tail(items), cons([idx, p, sz, mt, xalHash16(src)], acc));
      }
    }
  }
}

/** Actor worker entrypoint that hashes a batch of source files and replies to the coordinator. */
/** @param {Pid} parent @param {readonly XalIntstrpair[]} batch @caps (!fs-ro !actors !try) */
function xalHashWorkerFn(parent, batch) {
  return send(parent, xalHashBatchLoop(batch, null));
}

/** Prepend an item into bucket bi of a round-robin worker batch vector. */
/** @template A @param {readonly (readonly A[])[]} bvec @param {bigint} bi @param {A} item @returns {readonly (readonly A[])[]} */
function xalBucketAdd(bvec, bi, item) {
  return mapPut(bvec, bi, cons(item, al_at(bvec, bi)));
}

/** Partition manifest paths round-robin across nw worker buckets for parallel content hashing. */
/** @param {XalStrlist} paths @param {bigint} idx @param {bigint} nw @param {readonly (readonly XalIntstrpair[])[]} bvec @ensures al_truthy([xalIntstrpair]) @returns {readonly unknown[]} */
function xalSplitBatchesLoop(paths, idx, nw, bvec) {
  if ((paths === null)) {
    return bvec;
  } else {
    const bi = al_mod(idx, nw);
    return xalSplitBatchesLoop(tail(paths), al_wrap((idx + 1n)), nw, xalBucketAdd(bvec, bi, cons(idx, head(paths))));
  }
}

/** Allocate a vector of n nil slots to hold worker job buckets. */
/** @param {bigint} n @param {readonly (readonly XalIntstrpair[])[]} acc @ensures al_truthy([xalIntstrpair]) @returns {readonly unknown[]} */
function xalMakeNilVecLoop(n, acc) {
  if ((n <= 0n)) {
    return vec(...acc);
  } else {
    return xalMakeNilVecLoop(al_wrap((n - 1n)), cons(null, acc));
  }
}

/** Spawn one content-hashing actor per populated bucket. */
/** @param {readonly (readonly XalIntstrpair[])[]} bvec @param {bigint} i @param {bigint} nw @param {Pid} parent @caps (!fs-ro !actors !try) */
function xalSpawnHashBatches(bvec, i, nw, parent) {
  if ((i >= nw)) {
    return null;
  } else {
    spawn(xalHashWorkerFn, [parent, reverse(al_at(bvec, i))]);
    return xalSpawnHashBatches(bvec, al_wrap((i + 1n)), nw, parent);
  }
}

/** Merge a worker's returned (idx, path, size, mtime, hash16) records into the index map. */
/** @param {XalVeclist} ents @param {XalIdxvecmap} hmap @returns {XalIdxvecmap} */
function xalInsertHashBatch(ents, hmap) {
  if ((ents === null)) {
    return hmap;
  } else {
    const e = head(ents);
    return xalInsertHashBatch(tail(ents), mapPut(hmap, al_at(e, 0n), e));
  }
}

/** Collect results from all spawned hashing workers, preserving the lowest-index I/O error if any. */
/** @param {bigint} rem @param {XalIdxvecmap} hmap @param {bigint} bestIdx @caps !actors */
function xalRecvHashBatches(rem, hmap, bestIdx, firstErr) {
  if ((rem <= 0n)) {
    return [hmap, firstErr];
  } else {
    const res = (() => {
      const __xar_msg = recv(); // recv-match
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 3 && (__xar_msg[0] === sym("err")) && true && true)) {
        const idx = __xar_msg[1];
        const msg = __xar_msg[2];
        return [null, idx, msg];
      }
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 2 && (__xar_msg[0] === sym("ok")) && true)) {
        const items = __xar_msg[1];
        return [true, -1n, items];
      }
      return null;
    })();
    if (al_truthy(al_at(res, 0n))) {
      return xalRecvHashBatches(al_wrap((rem - 1n)), xalInsertHashBatch(al_at(res, 2n), hmap), bestIdx, firstErr);
    } else {
      const eidx = al_at(res, 1n);
      if (((bestIdx < 0n) || (eidx < bestIdx))) {
        return xalRecvHashBatches(al_wrap((rem - 1n)), hmap, eidx, al_at(res, 2n));
      } else {
        return xalRecvHashBatches(al_wrap((rem - 1n)), hmap, bestIdx, firstErr);
      }
    }
  }
}

/** Reconstruct the manifest-ordered fstats list from the index-keyed hash result map. */
/** @param {XalIdxvecmap} hmap @param {bigint} i @param {bigint} n @param {XalVeclist} acc @returns {XalVeclist} */
function xalCollectOrderedFstats(hmap, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xalCollectOrderedFstats(hmap, al_wrap((i + 1n)), n, cons((hmap.get(i) ?? null), acc));
  }
}

/** Stat, read, and SHA-256 hash manifest source files sequentially, retaining in-memory sources up to 4 MiB total. */
/** @param {XalStrlist} paths @param {bigint} idx @param {XalVeclist} acc @param {bigint} totSz @caps (!fs-ro !try) */
function xalHashSeqFstatsSrcs(paths, idx, acc, srcMap, totSz) {
  if ((paths === null)) {
    return [reverse(acc), srcMap, null];
  } else {
    const p = head(paths);
    const st = xalStatQuiet(p);
    if ((!al_truthy(xalRegStatP(st)))) {
      return [null, null, ("Source file not found or not a regular file: " + p)];
    } else {
      const sz = head(st);
      const mt = head(tail(st));
      const src = xalReadInput(p);
      if ((src === null)) {
        return [null, null, ("Cannot read source file: " + p)];
      } else {
        const ntot = al_wrap((totSz + al_len(src)));
        const nsmap = (((!(srcMap === null)) && (ntot <= 4194304n)) ? mapPut(srcMap, idx, src) : null);
        return xalHashSeqFstatsSrcs(tail(paths), al_wrap((idx + 1n)), cons([idx, p, sz, mt, xalHash16(src)], acc), nsmap, ntot);
      }
    }
  }
}

/** Hash manifest sources sequentially reusing already-probed `(path . stat)` tuples (re-statting on any size change). */
// local
/** @param {readonly unknown[]} psts @param {bigint} idx @param {XalVeclist} acc @param {bigint} totSz @caps (!fs-ro !try) */
function xalHashSeqFstatsPre(psts, idx, acc, srcMap, totSz) {
  if ((psts === null)) {
    return [reverse(acc), srcMap, null];
  } else {
    const ps = head(psts);
    const p = head(ps);
    const st0 = tail(ps);
    const src = xalReadInput(p);
    if ((src === null)) {
      return [null, null, ("Cannot read source file: " + p)];
    } else {
      const st = ((al_len(src) === head(st0)) ? st0 : xalStatQuiet(p));
      if ((!al_truthy(xalRegStatP(st)))) {
        return [null, null, ("Cannot stat source file: " + p)];
      } else {
        const sz = head(st);
        const mt = head(tail(st));
        const ntot = al_wrap((totSz + al_len(src)));
        const nsmap = (((!(srcMap === null)) && (ntot <= 4194304n)) ? mapPut(srcMap, idx, src) : null);
        return xalHashSeqFstatsPre(tail(psts), al_wrap((idx + 1n)), cons([idx, p, sz, mt, xalHash16(src)], acc), nsmap, ntot);
      }
    }
  }
}

/** Collect `(path . stat)` tuples while total size stays below `remaining`; returns reversed list or nil when exceeded/missing. */
// local
/** @param {XalStrlist} paths @param {bigint} remaining @caps (!fs-ro !try) */
function xalSourceWorkCollect(paths, remaining, acc) {
  if ((paths === null)) {
    return reverse(acc);
  } else {
    const p = head(paths);
    const st = xalStatQuiet(p);
    if (((!al_truthy(xalRegStatP(st))) || (head(st) >= remaining))) {
      return null;
    } else {
      return xalSourceWorkCollect(tail(paths), al_wrap((remaining - head(st))), cons(cons(p, st), acc));
    }
  }
}

/** Keep low-volume sources in RAM to avoid reading and hashing them again after a plan miss. */
/** @param {XalStrlist} paths @param {bigint} workers @caps (!fs-ro !actors !try) */
function xalHashAllSourcesWithSrcs(paths, workers) {
  const n = xalListLen(paths);
  if (((workers <= 1n) || (n < 16n))) {
    return xalHashSeqFstatsSrcs(paths, 0n, null, new Map(), 0n);
  } else if ((n <= 64n)) {
    const psts = xalSourceWorkCollect(paths, 1048576n, null);
    if ((!(psts === null))) {
      return xalHashSeqFstatsPre(psts, 0n, null, new Map(), 0n);
    } else {
      const nw = xalMin2(workers, n);
      const bvec = xalSplitBatchesLoop(paths, 0n, nw, xalMakeNilVecLoop(nw, null));
      xalSpawnHashBatches(bvec, 0n, nw, self());
      const [hmap, err] = xalRecvHashBatches(nw, new Map(), -1n, null);
      if (al_truthy(err)) {
        return [null, null, err];
      } else {
        return [xalCollectOrderedFstats(hmap, 0n, n, null), null, null];
      }
    }
  } else {
    const nw = xalMin2(workers, n);
    const bvec = xalSplitBatchesLoop(paths, 0n, nw, xalMakeNilVecLoop(nw, null));
    xalSpawnHashBatches(bvec, 0n, nw, self());
    const [hmap, err] = xalRecvHashBatches(nw, new Map(), -1n, null);
    if (al_truthy(err)) {
      return [null, null, err];
    } else {
      return [xalCollectOrderedFstats(hmap, 0n, n, null), null, null];
    }
  }
}

/**
 * 8a2. Parallel Signature Scanning (workers read their own file path, zero main-heap src garbage!)
 * Re-read a source file under xa-try and verify its SHA-256 still matches the pre-hashed expected digest (TOCTOU guard).
 */
/** @param {string} path @param {string} expected @caps (!fs-ro !try) */
function xalReadMatchingSource(path, expected) {
  const source = xalReadInput(path);
  if ((al_truthy(source) && al_equal(xalHash16(source), expected))) {
    return source;
  } else {
    return null;
  }
}

/** Re-read a source file without !try and verify its SHA-256 matches the expected digest (TOCTOU guard). */
/** @param {string} path @param {string} expected @caps !fs-ro */
function xalReadMatchingSourceNotry(path, expected) {
  const source = xalReadInputNotry(path);
  if ((al_truthy(source) && al_equal(xalHash16(source), expected))) {
    return source;
  } else {
    return null;
  }
}

/** Verify a job's source file has not changed (or reuse pre-verified src-map entry) and run the signature scanner. */
/** @caps (!fs-ro !try) */
function xalScanMatchingSourceWith(job, srcMap) {
  const cached = (al_truthy(srcMap) ? (srcMap.get(al_at(job, 0n)) ?? null) : null);
  const source = (al_truthy(cached) ? cached : xalReadMatchingSource(al_at(job, 1n), al_at(job, 4n)));
  if ((source === null)) {
    return null;
  } else {
    return xalScanSummary(source, al_at(job, 2n), al_at(job, 3n), al_at(job, 4n));
  }
}

/** Verify a job's source file has not changed and run the signature scanner to build its XSG8 summary. */
/** @param {readonly unknown[]} job @caps (!fs-ro !try) */
function xalScanMatchingSource(job) {
  return xalScanMatchingSourceWith(job, null);
}

/** Actor worker loop receiving signature-scan jobs and replying with scanned summaries until nil shutdown. */
/** @param {Pid} parent @caps (!fs-ro !actors !try) */
function xalScanWorkerLoop(parent) {
  const cont = (() => {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg === null)) {
      return null;
    }
    const job = __xar_msg;
    send(parent, [sym("ok"), self(), al_at(job, 0n), xalScanMatchingSource(job)]);
    return true;
  })();
  if (al_truthy(cont)) {
    return xalScanWorkerLoop(parent);
  } else {
    return null;
  }
}

/** Coordinator loop feeding signature-scan misses to workers and collecting indexed scan results. */
/** @param {XalVeclist} remJobs @param {bigint} pending @param {ReadonlyMap<bigint, unknown>} resMap @caps !actors @returns {ReadonlyMap<bigint, unknown>} */
function xalScanPoolLoop(remJobs, pending, resMap) {
  if ((pending <= 0n)) {
    return resMap;
  } else {
    const msg = (() => {
      const __xar_msg = recv(); // recv-match
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 4 && (__xar_msg[0] === sym("ok")) && true && true && true)) {
        const wpid = __xar_msg[1];
        const idx = __xar_msg[2];
        const sum_2 = __xar_msg[3];
        return [wpid, idx, sum_2];
      }
      return null;
    })();
    const wpid = al_at(msg, 0n);
    const idx = al_at(msg, 1n);
    const sum_2 = al_at(msg, 2n);
    const nmap = mapPut(resMap, idx, sum_2);
    if ((remJobs === null)) {
      send(wpid, null);
      return xalScanPoolLoop(null, al_wrap((pending - 1n)), nmap);
    } else {
      send(wpid, head(remJobs));
      return xalScanPoolLoop(tail(remJobs), pending, nmap);
    }
  }
}

/** Scan signature-cache misses sequentially, reusing in-memory src-map entries when available. */
/** @param {XalVeclist} misses @param {ReadonlyMap<bigint, unknown>} acc @caps (!fs-ro !try) @returns {ReadonlyMap<bigint, unknown>} */
function xalRunScanSeqWith(misses, srcMap, acc) {
  if ((misses === null)) {
    return acc;
  } else {
    const job = head(misses);
    const sum_2 = xalScanMatchingSourceWith(job, srcMap);
    return xalRunScanSeqWith(tail(misses), srcMap, mapPut(acc, al_at(job, 0n), sum_2));
  }
}

/** Spawn n actor workers for parallel Lisp signature scanning. */
/** @param {Pid} parent @param {bigint} n @param {readonly Pid[]} acc @caps (!fs-ro !actors !try) @returns {readonly Pid[]} */
function xalSpawnScanWorkers(parent, n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xalSpawnScanWorkers(parent, al_wrap((n - 1n)), cons(spawn(xalScanWorkerLoop, [parent]), acc));
  }
}

/** Scan all signature-cache misses sequentially (when src-map is available or small) or via an LPT-sorted actor pool. */
/** @param {XalVeclist} misses @param {bigint} workers @caps (!fs-ro !actors !try) @returns {ReadonlyMap<bigint, unknown>} */
function xalRunScanMissesWith(misses, workers, srcMap) {
  if ((misses === null)) {
    return new Map();
  } else if (((!(srcMap === null)) || (workers <= 1n) || (tail(misses) === null))) {
    return xalRunScanSeqWith(misses, srcMap, new Map());
  } else {
    const sorted = xalSortVdesc(misses, 2n);
    const nw = xalMin2(workers, xalListLen(sorted));
    const pids = xalSpawnScanWorkers(self(), nw, null);
    const [rem, pend] = xalDispatchInit(pids, sorted, 0n);
    return xalScanPoolLoop(rem, pend, new Map());
  }
}

/**
 * 8b. Parallel XAO Compilation (sys-exec -> parse XAO1 -> encode XAO7 -> atomic write)
 * Return the last maxn bytes of compiler stdout/stderr for concise error diagnostics.
 */
/** @param {string} s @param {bigint} maxn @returns {string} */
function xalTailStr(s, maxn) {
  const n = al_len(s);
  if ((n <= maxn)) {
    return s;
  } else {
    return al_sub(s, al_wrap((n - maxn)), n);
  }
}

/** Map an XAO1 text compiler entrypoint name to its direct binary XAO7 counterpart. */
/** @param {string} fn */
function xalXao6EntryName(fn) {
  if (al_equal(fn, "xa-compile-xao-a64")) {
    return "xa-compile-xao7-a64";
  } else if (al_equal(fn, "xa-compile-xao-air-x64")) {
    return "xa-compile-xao7-air-x64";
  } else if (al_equal(fn, "xa-compile-xao-a64-xme")) {
    return "xa-compile-xao7-a64-xme";
  } else if (al_equal(fn, "xa-compile-xao-air-x64-xme")) {
    return "xa-compile-xao7-air-x64-xme";
  } else if (al_equal(fn, "xa-compile-stdlib-xao-a64")) {
    return "xa-compile-stdlib-xao7-a64";
  } else if (al_equal(fn, "xa-compile-stdlib-xao-air-x64")) {
    return "xa-compile-stdlib-xao7-air-x64";
  } else if (al_equal(fn, "xa-compile-rt-xao-a64")) {
    return "xa-compile-rt-xao7-a64";
  } else if (al_equal(fn, "xa-compile-rt-xao-air-x64")) {
    return "xa-compile-rt-xao7-air-x64";
  } else if (al_equal(fn, "xa-compile-rt-acr-xao-air-x64")) {
    return "xa-compile-rt-acr-xao7-air-x64";
  } else {
    return null;
  }
}

/** Return whether a compiler argv token consumes the following argument as its value. */
// local
/** @param {string} a @returns {boolean} */
function xalXao6ValFlagP(a) {
  return (
    al_equal(a, "--arg") ||
    (
      al_equal(a, "--args") ||
      (
        al_equal(a, "--int-arg") ||
        (
          al_equal(a, "--file-arg") ||
          (
            al_equal(a, "--file-arg2") ||
            (
              al_equal(a, "--aln-file-arg") ||
              (
                al_equal(a, "--aln-manifest") ||
                (
                  al_equal(a, "--out") ||
                  (
                    al_equal(a, "--out-elf") ||
                    (
                      al_equal(a, "--out-elf-hex") ||
                      (
                        al_equal(a, "--out-elf-raw") ||
                        (
                          al_equal(a, "--jit-aln") ||
                          (
                            al_equal(a, "--gc-size") ||
                            (al_equal(a, "--gc-thresh") || (al_equal(a, "-s") || al_equal(a, "--bench")))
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
  );
}

/** Scan compiler argv tokens after argv[0] for `--call <fn>` and rewrite `<fn>` to its direct XAO7 entrypoint. */
// local
/** @param {XalStrlist} args @param {XalStrlist} revPfx @returns {XalStrlist} */
function xalXao6CmdLoop(args, revPfx) {
  if ((args === null)) {
    return null;
  } else {
    const a = head(args);
    const rest = tail(args);
    if (al_equal(a, "--")) {
      return null;
    } else if ((al_equal(a, "--call") && pairp(rest))) {
      const x6 = xalXao6EntryName(head(rest));
      if (al_truthy(x6)) {
        return append(reverse(revPfx), cons("--call", cons(x6, tail(rest))));
      } else {
        return null;
      }
    } else if ((al_truthy(xalXao6ValFlagP(a)) && pairp(rest))) {
      return xalXao6CmdLoop(tail(rest), cons(head(rest), cons(a, revPfx)));
    } else {
      return xalXao6CmdLoop(rest, cons(a, revPfx));
    }
  }
}

/** Rewrite a compiler argv list to try the direct binary XAO7 entrypoint when available. */
/** @param {XalStrlist} cmd @returns {XalStrlist} */
function xalXao6Cmd(cmd) {
  if ((pairp(cmd) === null)) {
    return null;
  } else {
    const tail_2 = xalXao6CmdLoop(tail(cmd), null);
    if (al_truthy(tail_2)) {
      return cons(head(cmd), tail_2);
    } else {
      return null;
    }
  }
}

/** Detect an 'Unknown exported/--call function' error indicating an older compiler lacking direct XAO7 entrypoints. */
/** @param {string} outS @param {string} errS @returns {boolean} */
function xalXao6MissingErrP(outS, errS) {
  return (
    al_bool((stringFind(errS, "Unknown exported function", 0n) >= 0n)) ||
    (
      al_bool((stringFind(outS, "Unknown exported function", 0n) >= 0n)) ||
      (
        al_bool((stringFind(errS, "Unknown --call function", 0n) >= 0n)) ||
        al_bool((stringFind(outS, "Unknown --call function", 0n) >= 0n))
      )
    )
  );
}

/**
 * Execute the compiler to emit an object file, preferring direct XAO7 with automatic fallback to XAO1.
 * `dd` lists the compiler flags passed after `--` (`--verify-ir`, `--fp-contract=fast`).
 */
/** @param {XalStrlist} cmd @param {string} tmpXao1 @param {XalStrlist} dd @caps (!io !fs !exec) */
function xalCompileOneXaoExec(cmd, tmpXao1, dd) {
  const tail_2 = append(["--raw", "--out", tmpXao1], ((dd === null) ? null : cons("--", dd)));
  const x6Cmd = xalXao6Cmd(cmd);
  if ((x6Cmd === null)) {
    return sysExec(append(cmd, tail_2), "");
  } else {
    const r6 = sysExec(append(x6Cmd, tail_2), "");
    const rc6 = head(r6);
    if ((rc6 === 0n)) {
      return r6;
    } else if (al_truthy(xalXao6MissingErrP(head(tail(r6)), nth(2n, r6)))) {
      sysUnlink(tmpXao1);
      return sysExec(append(cmd, tail_2), "");
    } else {
      return r6;
    }
  }
}

/** Invoke the compiler into a temp file, convert XAO1 to XAO7 if needed, and atomically write an HMAC-signed .xao2. */
/** @param {XalStrlist} cmd @param {string} outXao2 @param {string} label @param {string} cacheDir @param {string} tag @param {string} key @param {string} ts @caps (!io !fs !exec) */
function xalCompileOneXaoNt(cmd, outXao2, label, cacheDir, tag, key, ts) {
  return xalCompileOneXaoMode(cmd, outXao2, label, cacheDir, tag, key, ts, null);
}

/** Compile and authenticate a cache object under the job's explicit compiler flags `dd` (passed after `--`). */
// local
/** @param {XalStrlist} cmd @param {string} outXao2 @param {string} label @param {string} cacheDir @param {string} tag @param {string} key @param {string} ts @param {XalStrlist} dd @caps (!io !fs !exec) */
function xalCompileOneXaoMode(cmd, outXao2, label, cacheDir, tag, key, ts, dd) {
  const tmpXao1 = xalPathJoin(cacheDir, (".tmp_x1_" + tag + "_" + ts + ".xao"));
  const res = xalCompileOneXaoExec(cmd, tmpXao1, dd);
  const rc = head(res);
  const outS = head(tail(res));
  const errS = nth(2n, res);
  if ((!(rc === 0n))) {
    sysUnlink(tmpXao1);
    return bytesConcat(
      [
        "Compiler failed for ",
        label,
        " (rc=",
        al_str(rc),
        "):\nstdout: ",
        xalTailStr(outS, 800n),
        "\nstderr: ",
        xalTailStr(errS, 800n)
      ]
    );
  } else {
    const st = sysStat(tmpXao1);
    if (((st === null) || (head(st) <= 0n))) {
      sysUnlink(tmpXao1);
      return ("Compiler produced empty .xao for " + label);
    } else {
      const raw = readFile(tmpXao1);
      if ((((al_len(raw) >= 92n) && al_truthy(stringEqAt(raw, 0n, "XAO7"))) ||
        al_truthy(xalT18cXao8P(raw)))) {
        xalDecodeXao2(raw);
        if ((al_truthy(sysRename(tmpXao1, outXao2)) &&
          al_truthy(xalAtomicWriteTs(
            hmacSha256(key, xalMacMsg(outXao2, raw)),
            xalMacPath(outXao2),
            384n,
            (tag + "m"),
            ts
          )))) {
          return null;
        } else {
          sysUnlink(tmpXao1);
          return ("Failed writing XAO2 for " + label);
        }
      } else {
        sysUnlink(tmpXao1);
        const [obj, perr] = xalParseXao1(raw);
        if (al_truthy(perr)) {
          return ("Failed parsing XAO1 for " + label + ": " + perr);
        } else {
          const x2 = xalEncodeXao2(obj);
          if (al_truthy(xalAtomicWriteAuthTs(key, x2, outXao2, 420n, tag, ts))) {
            return null;
          } else {
            return ("Failed writing XAO2 for " + label);
          }
        }
      }
    }
  }
}

/**
 * Compile job vec (7 slots): #(kind arg1 arg2 arg3 arg4 out-xao2 sort-size)
 * Execute an 'iface' job: TOCTOU-verify source, run xa-xao-iface (or, when slot 3 carries phase-2 sibling
 * `(xif-meta ...)` items, xa-xao-iface-with), and atomically write an HMAC-signed .xif file.
 */
/** @param {readonly unknown[]} job @param {string} ts @caps (!io !fs !exec) */
function xalExecIfaceJobNt(job, ts) {
  const comp = al_at(job, 1n);
  const srcPath = al_at(job, 2n);
  const items = al_at(job, 3n);
  const meta = al_at(job, 4n);
  const out = al_at(job, 5n);
  const cdir = al_at(meta, 0n);
  const idx = al_at(meta, 1n);
  const origPath = al_vec_get_or(meta, 3n, srcPath);
  const source = xalReadMatchingSourceNotry(srcPath, al_at(meta, 2n));
  const suffix = ("i" + al_str(idx) + "_" + ts + ".aln");
  const srcTmp = xalPathJoin(cdir, (".tmp_isrc_" + suffix));
  const itmTmp = xalPathJoin(cdir, (".tmp_iitm_" + suffix));
  const outTmp = xalPathJoin(cdir, (".tmp_xif_" + suffix));
  if ((source === null)) {
    return ("Source changed during XAO build: " + origPath);
  } else {
    bytesWriteFile(source, srcTmp, 420n);
    if (al_truthy(items)) {
      bytesWriteFile(items, itmTmp, 420n);
    }
    const argv = (
      al_truthy(items)
        ? [
          comp,
          "--call",
          xalXmeCallFn("xa-xao-iface-with", srcPath),
          "--aln-file-arg",
          srcTmp,
          "--aln-file-arg",
          itmTmp,
          "--raw",
          "--out",
          outTmp
        ]
        : [
          comp,
          "--call",
          xalXmeCallFn("xa-xao-iface", srcPath),
          "--aln-file-arg",
          srcTmp,
          "--raw",
          "--out",
          outTmp
        ]
    );
    const res = sysExec(argv, "");
    const rc = head(res);
    sysUnlink(srcTmp);
    if (al_truthy(items)) {
      sysUnlink(itmTmp);
    }
    if ((!(rc === 0n))) {
      sysUnlink(outTmp);
      return bytesConcat(
        [
          "Compiler failed for ",
          origPath,
          " (interface, rc=",
          al_str(rc),
          "):\nstdout: ",
          xalTailStr(head(tail(res)), 800n),
          "\nstderr: ",
          xalTailStr(nth(2n, res), 800n)
        ]
      );
    } else {
      const st = sysStat(outTmp);
      if (((st === null) || (head(st) <= 0n))) {
        sysUnlink(outTmp);
        return ("Compiler produced empty interface for " + origPath);
      } else {
        const txt = readFile(outTmp);
        sysUnlink(outTmp);
        const [_rec, perr] = xalXifParse(txt);
        if (al_truthy(perr)) {
          return ("Compiler produced malformed interface for " + origPath + ": " + perr);
        } else if (al_truthy(xalAtomicWriteAuthTs(al_at(job, 7n), txt, out, 420n, ("xif" + al_str(idx)), ts))) {
          return null;
        } else {
          return ("Failed writing interface for " + origPath);
        }
      }
    }
  }
}

/** Execute an 'mexp' job: verify source and HMAC-authenticated macro prelude, run xa-xao-expand-unit, and cache .xme. */
/** @param {readonly unknown[]} job @param {string} ts @caps (!io !fs !exec) */
function xalExecMexpJobNt(job, ts) {
  const comp = al_at(job, 1n);
  const srcPath = al_at(job, 2n);
  const prePath = al_at(job, 3n);
  const meta = al_at(job, 4n);
  const out = al_at(job, 5n);
  const secret = al_at(job, 7n);
  const cdir = al_at(meta, 0n);
  const idx = al_at(meta, 1n);
  const srcH16 = al_at(meta, 2n);
  const srcSha = al_at(meta, 3n);
  const preSha = al_at(meta, 4n);
  const compKey = al_at(meta, 5n);
  const source = xalReadMatchingSourceNotry(srcPath, srcH16);
  const preSrc = xalReadAuthenticNotry(secret, prePath);
  const suffix = ("m" + al_str(idx) + "_" + ts + ".aln");
  const srcTmp = xalPathJoin(cdir, (".tmp_msrc_" + suffix));
  const preTmp = xalPathJoin(cdir, (".tmp_mpre_" + suffix));
  const outTmp = xalPathJoin(cdir, (".tmp_xme_" + suffix));
  if (((source === null) || (!(al_equal(xalSha256Hex(source), srcSha))))) {
    return ("Source changed during XAO build: " + srcPath);
  } else if (((preSrc === null) || (!(al_equal(xalSha256MultiHex([compKey, "xmac2", preSrc]), preSha))))) {
    return ("Macro prelude authentication failed: " + prePath);
  } else {
    bytesWriteFile(source, srcTmp, 420n);
    bytesWriteFile(preSrc, preTmp, 420n);
    const res = sysExec(
      [
        comp,
        "--call",
        "xa-xao-expand-unit-xme",
        "--aln-file-arg",
        srcTmp,
        "--aln-file-arg",
        preTmp,
        "--arg",
        al_str(idx),
        "--raw",
        "--out",
        outTmp
      ],
      ""
    );
    const rc = head(res);
    sysUnlink(srcTmp);
    sysUnlink(preTmp);
    if ((!(rc === 0n))) {
      sysUnlink(outTmp);
      return bytesConcat(
        [
          "Compiler failed for ",
          srcPath,
          " (macro expansion, rc=",
          al_str(rc),
          "):\nstdout: ",
          xalTailStr(head(tail(res)), 800n),
          "\nstderr: ",
          xalTailStr(nth(2n, res), 800n)
        ]
      );
    } else {
      const st = sysStat(outTmp);
      if (((st === null) || (head(st) < 0n))) {
        sysUnlink(outTmp);
        return ("Compiler produced no macro expansion output for " + srcPath);
      } else {
        const txt = ((head(st) === 0n) ? "" : readFile(outTmp));
        sysUnlink(outTmp);
        if (((xalParseXmeMeta(txt) === null) || (!(al_eq(al_at(tryParseLisp(txt), 0n), sym("ok")))))) {
          return ("Compiler produced malformed macro expansion for " + srcPath);
        } else if (al_truthy(xalAtomicWriteAuthTs(secret, txt, out, 420n, ("xme" + al_str(idx)), ts))) {
          return null;
        } else {
          return ("Failed writing macro expansion for " + srcPath);
        }
      }
    }
  }
}

/**
 * Encode verification and float contraction in the compiler build mode used by both cache keys and worker jobs; the
 * `+fp-contract=fast` suffix mirrors the compiler's xa-xao-fp-contract-key and is absent for the default (off).
 */
/** @param {string} tcMode @param {boolean} verifyIr @param {string} fpc @returns {string} */
function xalCompilerBuildMode(tcMode, verifyIr, fpc) {
  const m = (al_truthy(verifyIr) ? (tcMode + "+verify-ir") : tcMode);
  if (al_equal(fpc, "fast")) {
    return (m + "+fp-contract=fast");
  } else {
    return m;
  }
}

/** Append `+a64-lse` or `+no-a64-lse` onto a compiler build mode when an AArch64 LSE override is active. */
/** @param {string} mode @param {string} lse @returns {string} */
function xalCompilerBuildModeLse(mode, lse) {
  if (al_equal(lse, "on")) {
    return (mode + "+a64-lse");
  } else if (al_equal(lse, "off")) {
    return (mode + "+no-a64-lse");
  } else {
    return mode;
  }
}

/** Append `+a64-dotprod` or `+no-a64-dotprod` onto a compiler build mode when an AArch64 dotprod override is active. */
/** @param {string} mode @param {string} dp @returns {string} */
function xalCompilerBuildModeDp(mode, dp) {
  if (al_equal(dp, "on")) {
    return (mode + "+a64-dotprod");
  } else if (al_equal(dp, "off")) {
    return (mode + "+no-a64-dotprod");
  } else {
    return mode;
  }
}

/** Detect the verification suffix in an internally constructed compiler build mode. */
/** @param {string} mode @returns {boolean} */
function xalVerifyIrModeP(mode) {
  return al_bool((stringFind(mode, "+verify-ir", 0n) >= 0n));
}

/** Recover the typecheck mode (the text before the first `+` suffix) from an internally constructed build mode. */
// local
/** @param {string} mode @returns {string} */
function xalBuildTcMode(mode) {
  const i = stringFind(mode, "+", 0n);
  if ((i < 0n)) {
    return mode;
  } else {
    return al_sub(mode, 0n, i);
  }
}

/** Compiler flags after `--` that a user-unit or stdlib job of build mode `mode` forwards (`--verify-ir`, `--fp-contract=fast`, `-O2`, `--acr`/`--acr-coop`). */
// local
/** @param {string} mode @returns {XalStrlist} */
function xalBuildDdFlags(mode) {
  return xalBuildDdFlagsExt(mode);
}

/** Execute a base (_runtime/_stdlib) or user-unit XAO compilation job with TOCTOU-checked temp inputs. */
/** @param {readonly unknown[]} job @param {string} ts @caps (!io !fs !exec) */
function xalExecCompileJobXaoNt(job, ts) {
  const kind = al_at(job, 0n);
  const comp = al_at(job, 1n);
  const outXao2 = al_at(job, 5n);
  if (al_eq(kind, sym("base"))) {
    const callFn = al_at(job, 2n);
    const label = al_at(job, 3n);
    const cdir = al_at(job, 4n);
    const bmode = al_vec_get_or(job, 8n, null);
    const dd = (stringp(bmode) ? xalBuildDdFlagsExt(bmode) : (al_truthy(bmode) ? ["--verify-ir"] : null));
    return xalCompileOneXaoMode([comp, "--call", callFn], outXao2, label, cdir, label, al_at(job, 7n), ts, dd);
  } else {
    const srcPath = al_at(job, 2n);
    const objId = al_at(job, 3n);
    const meta = al_at(job, 4n);
    const stem = al_at(meta, 0n);
    const extB = al_at(meta, 1n);
    const cdir = al_at(meta, 2n);
    const idx = al_at(meta, 3n);
    const origPath = al_vec_get_or(meta, 5n, srcPath);
    const modeTag = al_vec_get_or(meta, 6n, null);
    const mode = al_vec_get_or(meta, 7n, "");
    const tcMode = xalBuildTcMode(mode);
    const callFn = xalXmeCallFn(
      ((al_eq(modeTag, true) || al_equal(modeTag, "aarch64-linux")) ? "xa-compile-xao-a64" : "xa-compile-xao-air-x64"),
      srcPath
    );
    const source = xalReadMatchingSourceNotry(srcPath, al_at(meta, 4n));
    const tag = ("u" + al_str(idx));
    const suffix = (tag + "_" + ts + "_" + objId + stem + ".aln");
    const extTmp = xalPathJoin(cdir, (".tmp_ext_" + suffix));
    const srcTmp = xalPathJoin(cdir, (".tmp_source_" + suffix));
    const tcArgv = (al_equal(tcMode, "strict") ? [
      comp,
      "--call",
      callFn,
      "--strict-types",
      "--aln-file-arg",
      srcTmp,
      "--arg",
      objId,
      "--aln-file-arg",
      extTmp
    ] : (al_equal(tcMode, "notc") ? [
      comp,
      "--call",
      callFn,
      "--no-typecheck",
      "--aln-file-arg",
      srcTmp,
      "--arg",
      objId,
      "--aln-file-arg",
      extTmp
    ] : [comp, "--call", callFn, "--aln-file-arg", srcTmp, "--arg", objId, "--aln-file-arg", extTmp]));
    if ((source === null)) {
      return ("Source changed during XAO build: " + origPath);
    } else {
      bytesWriteFile(extB, extTmp, 420n);
      bytesWriteFile(source, srcTmp, 420n);
      const err = xalCompileOneXaoMode(tcArgv, outXao2, (stem + " (" + origPath + ")"), cdir, tag, al_at(job, 7n), ts, xalBuildDdFlags(mode));
      sysUnlink(extTmp);
      sysUnlink(srcTmp);
      return err;
    }
  }
}

/** Unlink any leftover temporary data or .mac sidecar files from an aborted atomic cache write. */
/** @param {string} outPath @param {string} tag @param {string} ts @caps !fs */
function xalCleanupAtomicTmps(outPath, tag, ts) {
  const dir = xalPathDirname(outPath);
  const base = xalPathBasename(outPath);
  const mpath = xalMacPath(outPath);
  const mdir = xalPathDirname(mpath);
  const mbase = xalPathBasename(mpath);
  sysUnlink(xalPathJoin(dir, (".tmp_" + tag + "_" + ts + "_" + base)));
  sysUnlink(xalPathJoin(mdir, (".tmp_" + tag + "m_" + ts + "_" + mbase)));
  return null;
}

/** Clean up all temporary input/output/atomic files created by a failed or aborted compile/iface/mexp job. */
/** @param {readonly unknown[]} job @param {string} ts @caps !fs */
function xalCleanupJobTmps(job, ts) {
  const kind = al_at(job, 0n);
  const out = al_at(job, 5n);
  if (al_eq(kind, sym("iface"))) {
    const meta = al_at(job, 4n);
    const cdir = al_at(meta, 0n);
    const idx = al_at(meta, 1n);
    const suffix = ("i" + al_str(idx) + "_" + ts + ".aln");
    sysUnlink(xalPathJoin(cdir, (".tmp_isrc_" + suffix)));
    sysUnlink(xalPathJoin(cdir, (".tmp_iitm_" + suffix)));
    sysUnlink(xalPathJoin(cdir, (".tmp_xif_" + suffix)));
    return xalCleanupAtomicTmps(out, ("xif" + al_str(idx)), ts);
  } else if (al_eq(kind, sym("mexp"))) {
    const meta = al_at(job, 4n);
    const cdir = al_at(meta, 0n);
    const idx = al_at(meta, 1n);
    const suffix = ("m" + al_str(idx) + "_" + ts + ".aln");
    sysUnlink(xalPathJoin(cdir, (".tmp_msrc_" + suffix)));
    sysUnlink(xalPathJoin(cdir, (".tmp_mpre_" + suffix)));
    sysUnlink(xalPathJoin(cdir, (".tmp_xme_" + suffix)));
    return xalCleanupAtomicTmps(out, ("xme" + al_str(idx)), ts);
  } else if (al_eq(kind, sym("upre"))) {
    return xalCleanupUpreTmps(job, ts);
  } else if (al_eq(kind, sym("base"))) {
    const label = al_at(job, 3n);
    const cdir = al_at(job, 4n);
    sysUnlink(xalPathJoin(cdir, (".tmp_x1_" + label + "_" + ts + ".xao")));
    return xalCleanupAtomicTmps(out, label, ts);
  } else {
    const objId = al_at(job, 3n);
    const meta = al_at(job, 4n);
    const stem = al_at(meta, 0n);
    const cdir = al_at(meta, 2n);
    const idx = al_at(meta, 3n);
    const tag = ("u" + al_str(idx));
    const suffix = (tag + "_" + ts + "_" + objId + stem + ".aln");
    sysUnlink(xalPathJoin(cdir, (".tmp_ext_" + suffix)));
    sysUnlink(xalPathJoin(cdir, (".tmp_source_" + suffix)));
    sysUnlink(xalPathJoin(cdir, (".tmp_x1_" + tag + "_" + ts + ".xao")));
    return xalCleanupAtomicTmps(out, tag, ts);
  }
}

/** Dispatch a tagged compile job ('iface, 'mexp, 'upre, 'base, or 'user) without !try. */
/** @param {readonly unknown[]} job @param {string} ts @caps (!io !fs !exec) */
function xalExecCompileJobNt(job, ts) {
  if (al_eq(al_at(job, 0n), sym("iface"))) {
    return xalExecIfaceJobNt(job, ts);
  } else if (al_eq(al_at(job, 0n), sym("mexp"))) {
    return xalExecMexpJobNt(job, ts);
  } else if (al_eq(al_at(job, 0n), sym("upre"))) {
    return xalExecUpreJobNt(job, ts);
  } else {
    return xalExecCompileJobXaoNt(job, ts);
  }
}

/** Run a compile job under xa-try, cleaning up all temporary files if an exception occurs. */
/** @param {readonly unknown[]} job @caps (!io !fs !exec !try) */
function xalExecCompileJob(job) {
  const ts = al_str(sysTimeNs());
  const tr = xaTry(
    (() => {
      return xalExecCompileJobNt(job, ts);
    })
  );
  if (al_eq(al_at(tr, 0n), sym("ok"))) {
    return al_at(tr, 1n);
  } else {
    xalCleanupJobTmps(job, ts);
    return al_at(tr, 1n);
  }
}

/** Tag each compile job with its manifest-order index and size for LPT scheduling with deterministic error reporting. */
/** @param {XalVeclist} jobs @param {bigint} idx @param {XalVeclist} acc @returns {XalVeclist} */
function xalTagCompJobs(jobs, idx, acc) {
  if ((jobs === null)) {
    return reverse(acc);
  } else {
    const j = head(jobs);
    return xalTagCompJobs(tail(jobs), al_wrap((idx + 1n)), cons([idx, j, al_at(j, 6n)], acc));
  }
}

/** Extract the lowest-index queued job strictly before `limit`, dropping all queued jobs at or after `limit`. */
/** @param {XalVeclist} xs @param {bigint} limit @param {XalVeclist} restRev @returns {[(readonly unknown[] | null), XalVeclist]} */
function xalCompTakeEarliest(xs, limit, best, restRev) {
  if ((xs === null)) {
    return cons(best, reverse(restRev));
  } else {
    const it = head(xs);
    const idx = al_at(it, 0n);
    if ((idx >= limit)) {
      return xalCompTakeEarliest(tail(xs), limit, best, restRev);
    } else if (((best === null) || (idx < al_at(best, 0n)))) {
      return xalCompTakeEarliest(tail(xs), limit, it, ((best === null) ? restRev : cons(best, restRev)));
    } else {
      return xalCompTakeEarliest(tail(xs), limit, best, cons(it, restRev));
    }
  }
}

/** Actor worker loop executing indexed compile/iface/mexp jobs under xa-try and reporting ok/err with job index until nil shutdown. */
/** @param {Pid} parent @caps (!io !fs !exec !actors !try) */
function xalCompWorkerLoop(parent) {
  const cont = (() => {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg === null)) {
      return null;
    }
    const item = __xar_msg;
    const idx = al_at(item, 0n);
    const job = al_at(item, 1n);
    const ts = al_str(sysTimeNs());
    const tr = xaTry(
      (() => {
        return xalExecCompileJobNt(job, ts);
      })
    );
    const err = (
      al_eq(al_at(tr, 0n), sym("ok"))
        ? al_at(tr, 1n)
        : (() => {
          xalCleanupJobTmps(job, ts);
          return al_at(tr, 1n);
        })()
    );
    if (al_truthy(err)) {
      send(parent, [sym("err"), self(), idx, err]);
    } else {
      send(parent, [sym("ok"), self(), idx]);
    }
    return true;
  })();
  if (al_truthy(cont)) {
    return xalCompWorkerLoop(parent);
  } else {
    return null;
  }
}

/** Coordinator loop feeding indexed compile jobs to workers and reporting the lowest-index failing job deterministically. */
/** @param {XalVeclist} remJobs @param {bigint} pending @param {bigint} bestIdx @caps !actors */
function xalCompPoolLoop(remJobs, pending, bestIdx, bestErr) {
  if ((pending <= 0n)) {
    return bestErr;
  } else {
    const msg = (() => {
      const __xar_msg = recv(); // recv-match
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 4 && (__xar_msg[0] === sym("err")) && true && true && true)) {
        const wpid = __xar_msg[1];
        const idx = __xar_msg[2];
        const err = __xar_msg[3];
        return [wpid, idx, err];
      }
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 3 && (__xar_msg[0] === sym("ok")) && true && true)) {
        const wpid = __xar_msg[1];
        const idx = __xar_msg[2];
        return [wpid, idx, null];
      }
      return null;
    })();
    const wpid = al_at(msg, 0n);
    const idx = al_at(msg, 1n);
    const err = al_at(msg, 2n);
    const better = (al_bool((!(err === null))) && (al_bool((bestIdx < 0n)) || al_bool((idx < bestIdx))));
    const nbestIdx = (al_truthy(better) ? idx : bestIdx);
    const nbestErr = (al_truthy(better) ? err : bestErr);
    if (((remJobs === null) || (nbestIdx === 0n))) {
      send(wpid, null);
      return xalCompPoolLoop(null, al_wrap((pending - 1n)), nbestIdx, nbestErr);
    } else if ((nbestIdx < 0n)) {
      send(wpid, head(remJobs));
      return xalCompPoolLoop(tail(remJobs), pending, nbestIdx, nbestErr);
    } else {
      const pick = xalCompTakeEarliest(remJobs, nbestIdx, null, null);
      const nxt = head(pick);
      const nrem = tail(pick);
      if ((nxt === null)) {
        send(wpid, null);
        return xalCompPoolLoop(null, al_wrap((pending - 1n)), nbestIdx, nbestErr);
      } else {
        send(wpid, nxt);
        return xalCompPoolLoop(nrem, pending, nbestIdx, nbestErr);
      }
    }
  }
}

/** Execute compile jobs sequentially, stopping on the first error. */
/** @param {XalVeclist} jobs @caps (!io !fs !exec !try) */
function xalRunCompileSeq(jobs) {
  if ((jobs === null)) {
    return null;
  } else {
    const err = xalExecCompileJob(head(jobs));
    if (al_truthy(err)) {
      return err;
    } else {
      return xalRunCompileSeq(tail(jobs));
    }
  }
}

/** Spawn n actor workers for parallel XAO/interface/macro-expansion compilation. */
/** @param {Pid} parent @param {bigint} n @param {readonly Pid[]} acc @caps (!io !fs !exec !actors !try) @returns {readonly Pid[]} */
function xalSpawnCompWorkers(parent, n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xalSpawnCompWorkers(parent, al_wrap((n - 1n)), cons(spawn(xalCompWorkerLoop, [parent]), acc));
  }
}

/** Run compile jobs sequentially or across an LPT-sorted multicore actor pool, reporting the lowest-index error deterministically. */
/** @param {XalVeclist} jobs @param {bigint} workers @caps (!io !fs !exec !actors !try) */
function xalRunCompileJobs(jobs, workers) {
  if ((jobs === null)) {
    return null;
  } else if (((workers <= 1n) || (tail(jobs) === null))) {
    return xalRunCompileSeq(jobs);
  } else {
    const sorted = xalSortVdesc(xalTagCompJobs(jobs, 0n, null), 2n);
    const nw = xalMin2(workers, xalListLen(sorted));
    const pids = xalSpawnCompWorkers(self(), nw, null);
    const [rem, pend] = xalDispatchInit(pids, sorted, 0n);
    return xalCompPoolLoop(rem, pend, -1n, null);
  }
}

/**
 * 8c. Fast Zero-Copy Direct XAO2 Loading (O(1) per file, zero actor msg copy overhead!)
 * Decode cached objects in manifest order, reusing authenticated bytes from a plan-hit list or an incremental path->bytes map.
 */
/** @param {string} key @param {XalStrlist} paths @param {XalStrlist} verifiedRaws @param {XalVeclist} acc @caps (!fs-ro !try) */
function xalLoadXao2SeqMap(key, paths, verifiedRaws, rawsMap, acc) {
  if ((paths === null)) {
    return [reverse(acc), null];
  } else {
    const p = head(paths);
    const raw = (al_truthy(verifiedRaws) ? head(verifiedRaws) : (al_truthy(rawsMap) ? (rawsMap.get(p) ?? null) : null));
    const [obj, err] = (al_truthy(raw) ? xalDecodeXao2Safe(raw) : xalLoadXao2File(key, p));
    if (al_truthy(err)) {
      return [null, err];
    } else {
      return xalLoadXao2SeqMap(key, tail(paths), (al_truthy(verifiedRaws) ? tail(verifiedRaws) : null), rawsMap, cons(obj, acc));
    }
  }
}

/**
 * Manifest-level content-verified plan key: hashes comp-key + every (path, src-hash16)
 * Return the default x86-64 binary plan cache filename (_plan_v2.bin).
 */
/** @returns {string} */
function xalPlanFileName() {
  return "_plan_v2.bin";
}

/** Return the default x86-64 binary signature cache filename (_sigs_v8.bin). */
/** @returns {string} */
function xalSigFileName() {
  return "_sigs_v8.bin";
}

/** Return the target-qualified binary plan cache filename so x86-64 and AArch64 caches stay isolated. */
/** @returns {string} */
function xalPlanFileNameFor(target) {
  if (((target === null) || al_equal(target, "x86_64-linux"))) {
    return "_plan_v2.bin";
  } else {
    return ("_plan_v2_" + target + ".bin");
  }
}

/** Return the target-qualified binary signature cache filename for the active target architecture. */
/** @returns {string} */
function xalSigFileNameFor(target) {
  if (((target === null) || al_equal(target, "x86_64-linux"))) {
    return "_sigs_v8.bin";
  } else {
    return ("_sigs_v8_" + target + ".bin");
  }
}

/**
 * Single source of truth for the .xao2 cache format version; bump whenever cached object metadata changes
 * meaning (CAP_CHECKED bit 9 !ffi and bit 16 did), so every pre-existing cached object and plan misses instead of being reused.
 */
/** @returns {string} */
function xalCacheFormatVer() {
  return "private-xao-v9";
}

/** Derive the compiler coherence key by SHA-256 hashing the format tag, target, and SHA-256 of compiler binary bytes (zero 16 MiB copy). */
/** @param {string} target @param {string} compBytes @returns {string} */
function xalCompilerCacheKey(target, compBytes) {
  return xalHash16Multi([xalCacheFormatVer(), target, sha256(compBytes)]);
}

/** Derive the compiler coherence key with optional typecheck mode isolation (`""`, `"strict"`, `"notc"`). */
/** @param {string} target @param {string} tcMode @param {string} compBytes @returns {string} */
function xalCompilerCacheKeyTc(target, tcMode, compBytes) {
  if (((tcMode === null) || al_equal(tcMode, ""))) {
    return xalCompilerCacheKey(target, compBytes);
  } else {
    return xalHash16Multi([xalCacheFormatVer(), target, ("tc:" + tcMode), sha256(compBytes)]);
  }
}

/** Accumulate (path, src-hash16) pairs from fstats into a multi-part manifest content hash. */
/** @param {XalVeclist} fstats @param {XalStrlist} acc @returns {string} */
function xalManifestKeyLoop(fstats, acc) {
  if ((fstats === null)) {
    return xalHash16Multi(reverse(acc));
  } else {
    const fs = head(fstats);
    return xalManifestKeyLoop(tail(fstats), cons(al_at(fs, 4n), cons(al_at(fs, 1n), acc)));
  }
}

/** Compute the XPL2 manifest-level cache key over the scanner version, compiler key, and every source path and content hash. */
/** @param {string} compKey @param {XalVeclist} fstats @returns {string} */
function xalManifestKey(compKey, fstats) {
  return xalManifestKeyLoop(fstats, ["xpl2", xalSigScannerVer(), compKey]);
}

/**
 * Binary Plan Cache (_plan_v2.bin, magic "XPL2")
 * Atomically write and HMAC-sign the XPL2 manifest plan cache (_plan_v2*.bin).
 */
/** @param {string} key @param {string} planPath @param {string} mkey @param {boolean} includeStdlib @param {XalStrlist} allX2Paths @caps (!io !fs) @returns {boolean} */
function xalSavePlan(key, planPath, mkey, includeStdlib, allX2Paths) {
  const hdr = [bytesU32(xalListLen(allX2Paths)), bytesU32((al_truthy(includeStdlib) ? 1n : 0n)), mkey, "XPL2"];
  const blob = xalPackSymsLoop(allX2Paths, hdr);
  return xalAtomicWriteAuth(key, blob, planPath, 420n, "plan");
}

/** Check whether a decoded cache path string contains an embedded NUL byte. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xalHasNulP(s, i, n) {
  if ((i >= n)) {
    return null;
  } else if ((al_at(s, i) === 0n)) {
    return true;
  } else {
    return xalHasNulP(s, al_wrap((i + 1n)), n);
  }
}

/** Compare a segment by length and bytes so validation never copies the path. */
// local
/** @param {string} s @param {bigint} start @param {bigint} end @returns {boolean} */
function xalBadPlanSegmentP(s, start, end) {
  const width = al_wrap((end - start));
  return (
    al_bool((width === 0n)) ||
    (
      al_bool((width <= 2n)) &&
      (
        al_bool((al_at(s, start) === 46n)) &&
        (al_bool((width === 1n)) || al_bool((al_at(s, al_wrap((start + 1n))) === 46n)))
      )
    )
  );
}

/** Reject empty, '.', or '..' path segments by jumping from separator to separator. */
// local
/** @param {string} s @param {bigint} n @param {bigint} start @returns {boolean} */
function xalBadRelSegsP(s, n, start) {
  const slash = bytesFindByte(s, start, 47n);
  if ((slash < 0n)) {
    return xalBadPlanSegmentP(s, start, n);
  } else {
    return al_or(xalBadPlanSegmentP(s, start, slash), () => xalBadRelSegsP(s, n, al_wrap((slash + 1n))));
  }
}

/** Validate plan paths without building a prefix or copying the basename out of the packed path. */
// local
/** @param {string} p @param {string} cacheDir @returns {boolean} */
function xalValidPlanPathP(p, cacheDir) {
  const pn = al_len(p);
  const cn = al_len(cacheDir);
  if (((pn === 0n) || (bytesFindByte(p, 0n, 0n) >= 0n))) {
    return null;
  } else if (((cn === 0n) || al_equal(cacheDir, "."))) {
    return al_bool((!(al_truthy(xalBadRelSegsP(p, pn, 0n)))));
  } else {
    const start = ((al_at(cacheDir, al_wrap((cn - 1n))) === 47n) ? cn : al_wrap((cn + 1n)));
    return (
      (start < pn)
        ? (
          al_truthy(stringEqAt(p, 0n, cacheDir))
            ? (
              al_bool((al_at(p, al_wrap((start - 1n))) === 47n)) &&
              (
                al_bool((bytesFindByte(p, start, 47n) < 0n)) &&
                al_bool((!(al_truthy(xalBadPlanSegmentP(p, start, pn)))))
              )
            )
            : null
        )
        : null
    );
  }
}

/**
 * Decode and validate each object path, rejecting plans copied outside their original cache directory.
 * Stat only while estimating parallel work; the authenticated reader handles absence on either path.
 */
// local
/** @param {string} buf @param {bigint} pos @param {bigint} n @param {bigint} rem @param {string} cacheDir @param {XalStrlist} acc @param {bigint} bytesLeft @caps (!fs-ro !try) */
function xalDecPlanPaths(buf, pos, n, rem, cacheDir, acc, bytesLeft) {
  if ((rem <= 0n)) {
    if ((pos === n)) {
      return [reverse(acc), true, al_bool((bytesLeft === 0n))];
    } else {
      return [null, null, null];
    }
  } else if ((pos >= n)) {
    return [null, null, null];
  } else {
    const [p, np] = xalReadStrAt(buf, pos);
    if ((!(al_truthy(xalValidPlanPathP(p, cacheDir))))) {
      return [null, null, null];
    } else if ((bytesLeft === 0n)) {
      return xalDecPlanPaths(buf, np, n, al_wrap((rem - 1n)), cacheDir, cons(p, acc), 0n);
    } else {
      const st = xalStatQuiet(p);
      if ((st === null)) {
        return [null, null, null];
      } else {
        const size = head(st);
        const left = ((size >= bytesLeft) ? 0n : al_wrap((bytesLeft - size)));
        return xalDecPlanPaths(buf, np, n, al_wrap((rem - 1n)), cacheDir, cons(p, acc), left);
      }
    }
  }
}

/**
 * Validate an authenticated _plan_v2.bin header and decode its object paths: (values ok inc-std paths parallel-work).
 * A manifest-key mismatch or rejected path is a quiet miss (ok nil); a malformed header or count raises an error.
 */
// local
/** @param {string} buf @param {string} mkey @param {string} cacheDir @param {bigint} workers @caps (!fs-ro !try) */
function xalPlanPaths(buf, mkey, cacheDir, workers) {
  if ((al_len(buf) < 76n)) {
    throw new Error("Truncated _plan_v2.bin header");
  } else if ((!(al_truthy(stringEqAt(buf, 0n, "XPL2"))))) {
    throw new Error("Invalid _plan_v2.bin header");
  } else if ((!(al_truthy(stringEqAt(buf, 4n, mkey))))) {
    return [null, null, null, null];
  } else {
    const incStd = al_bool((!(xalReadU32At(buf, 68n) === 0n)));
    const cnt = xalReadU32At(buf, 72n);
    if (((cnt < 0n) || (cnt > 1000000n))) {
      throw new Error("Invalid _plan_v2.bin entry count");
    } else {
      const [paths, ok, parallelWork] = xalDecPlanPaths(buf, 76n, al_len(buf), cnt, cacheDir, null, (((workers > 1n) && (cnt >= 16n)) ? 4194304n : 0n));
      return [ok, incStd, paths, parallelWork];
    }
  }
}

/** Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification in parallel. */
/** @caps (!fs-ro !actors !try) */
function xalTryLoadPlanPar(key, planPath, mkey, cacheDir, workers) {
  const buf = xalReadAuthentic(key, planPath);
  if ((buf === null)) {
    return [null, null, null, null];
  } else {
    const [ok, incStd, paths, parallelWork] = xalPlanPaths(buf, mkey, cacheDir, workers);
    if ((!al_truthy(ok))) {
      return [null, null, null, null];
    } else {
      const [raws, authentic] = xalReadPlanObjectsPar(key, paths, workers, parallelWork);
      if (al_truthy(authentic)) {
        return [true, incStd, paths, raws];
      } else {
        return [null, null, null, null];
      }
    }
  }
}

/** Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification. */
/** @param {string} key @param {string} planPath @param {string} mkey @param {string} cacheDir @caps (!fs-ro !try) */
function xalTryLoadPlan(key, planPath, mkey, cacheDir) {
  const buf = xalReadAuthentic(key, planPath);
  if ((buf === null)) {
    return [null, null, null, null];
  } else {
    const [ok, incStd, paths, _parallelWork] = xalPlanPaths(buf, mkey, cacheDir, 1n);
    if ((!al_truthy(ok))) {
      return [null, null, null, null];
    } else {
      const [raws, authentic] = xalReadPlanObjects(key, paths, null);
      if (al_truthy(authentic)) {
        return [true, incStd, paths, raws];
      } else {
        return [null, null, null, null];
      }
    }
  }
}

/** Stage 1 helper: check precomputed (idx, read-path, sz, mt, h16) against sig cache keyed by orig-path */
/** @param {XalStrlist} origPaths @param {XalVeclist} fstats @param {XalVecmap} sigCache @param {XalStrlist} hashesRev @param {XalIntlist} sizesRev @param {XalIdxvecmap} hitsMap @param {XalVeclist} missesRev @returns {readonly unknown[]} */
function xalPrepSources(origPaths, fstats, sigCache, hashesRev, sizesRev, hitsMap, missesRev) {
  if ((fstats === null)) {
    return [reverse(hashesRev), reverse(sizesRev), hitsMap, reverse(missesRev)];
  } else {
    const origP = head(origPaths);
    const fs = head(fstats);
    const idx = al_at(fs, 0n);
    const readP = al_at(fs, 1n);
    const sz = al_at(fs, 2n);
    const mt = al_at(fs, 3n);
    const h16 = al_at(fs, 4n);
    const sigH16 = xalSigEntryHash(h16);
    const ent = (sigCache.get(origP) ?? null);
    if ((al_truthy(ent) &&
      al_equal(al_at(ent, 0n), sz) &&
      al_equal(al_at(ent, 1n), mt) &&
      al_equal(al_at(ent, 2n), sigH16))) {
      return xalPrepSources(tail(origPaths), tail(fstats), sigCache, cons(h16, hashesRev), cons(sz, sizesRev), mapPut(hitsMap, idx, ent), missesRev);
    } else {
      return xalPrepSources(tail(origPaths), tail(fstats), sigCache, cons(h16, hashesRev), cons(sz, sizesRev), hitsMap, cons([idx, readP, sz, mt, h16, origP], missesRev));
    }
  }
}

/** Split manifest sources into signature-cache hits and scan misses using size, mtime, and SHA-256 hash16. */
/** @param {XalStrlist} origPaths @param {XalVeclist} fstats @param {XalVecmap} sigCache */
function xalPrepAllSources(origPaths, fstats, sigCache) {
  const r = xalPrepSources(origPaths, fstats, sigCache, null, null, new Map(), null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Combine signature-cache hits and newly scanned summaries in manifest order, updating the sig cache and stdlib flag. */
/** @param {XalStrlist} paths @param {bigint} idx @param {XalIdxvecmap} hitMap @param {ReadonlyMap<bigint, unknown>} missMap @param {XalVecmap} sigCache @param {XalVeclist} sumsRev @param {boolean} hasStd @returns {readonly unknown[]} */
function xalMergeSummaries(paths, idx, hitMap, missMap, sigCache, sumsRev, hasStd) {
  if ((paths === null)) {
    return [reverse(sumsRev), sigCache, hasStd];
  } else {
    const p = head(paths);
    const h = (hitMap.get(idx) ?? null);
    const sum_2 = (al_truthy(h) ? h : (missMap.get(idx) ?? null));
    const ncache = (al_truthy(h) ? sigCache : mapPut(sigCache, p, sum_2));
    const nhstd = (al_truthy(hasStd) ? hasStd : al_at(sum_2, 3n));
    return xalMergeSummaries(tail(paths), al_wrap((idx + 1n)), hitMap, missMap, ncache, cons(sum_2, sumsRev), nhstd);
  }
}

/** Merge all unit signature summaries and detect whether any user file defines xa-std-parse-lisp. */
/** @param {XalStrlist} paths @param {XalIdxvecmap} hitMap @param {ReadonlyMap<bigint, unknown>} missMap @param {XalVecmap} sigCache */
function xalMergeAllSummaries(paths, hitMap, missMap, sigCache) {
  const r = xalMergeSummaries(paths, 0n, hitMap, missMap, sigCache, null, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n)];
}

/** Return the first source path whose parallel signature scan failed (e.g., source modified mid-build), or nil. */
/** @param {XalVeclist} jobs @param {ReadonlyMap<bigint, unknown>} scans */
function xalFirstMissingScan(jobs, scans) {
  if ((jobs === null)) {
    return null;
  } else {
    const job = head(jobs);
    if (al_truthy((scans.get(al_at(job, 0n)) ?? null))) {
      return xalFirstMissingScan(tail(jobs), scans);
    } else {
      return al_vec_get_or(job, 5n, al_at(job, 1n));
    }
  }
}

/** Advance past one packed EXPORT closure or cstring field (either local u32 offset or length-prefixed symbol). */
/** @param {string} ebin @param {bigint} pos @returns {bigint} */
function xalSkipExpField(ebin, pos) {
  const off = xalReadU32At(ebin, pos);
  if ((off === 4294967295n)) {
    const slen = xalReadU32At(ebin, al_wrap((pos + 4n)));
    xalCheckRange(ebin, al_wrap((pos + 8n)), slen, "export field");
    return al_wrap((pos + al_wrap((8n + slen))));
  } else {
    return al_wrap((pos + 4n));
  }
}

/** Seed the global function-arity map from the compiled _stdlib .xao2 object's packed EXPORT table. */
/** @param {string} ebin @param {bigint} pos @param {bigint} n @param {XalUniqintmap} gmap @returns {XalUniqintmap} */
function xalSeedStdlibSigs(ebin, pos, n, gmap) {
  if ((pos >= n)) {
    return gmap;
  } else {
    const [fn, p1] = xalReadStrAt(ebin, pos);
    const p2 = xalSkipExpField(ebin, p1);
    const p3 = xalSkipExpField(ebin, p2);
    const ar = xalU32ToI32(xalReadU32At(ebin, p3));
    return xalSeedStdlibSigs(ebin, al_wrap((p3 + 4n)), n, mapPut(gmap, stringDowncase(fn), ar));
  }
}

/** Merge one unit's ordered public definitions into global arity, uniqueness, and capability maps (last-def-wins). */
/** @param {string} tbin @param {bigint} pos @param {bigint} n @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap */
function xalMergeTopOrdBin(tbin, pos, n, gmap, umap, cmap) {
  if ((pos >= n)) {
    return [gmap, umap, cmap];
  } else {
    const [nm, p1] = xalReadStrAt(tbin, pos);
    const ar = xalU32ToI32(xalReadU32At(tbin, p1));
    return xalMergeTopOrdBin(tbin, al_wrap((p1 + 4n)), n, mapPut(gmap, nm, ar), (umap.has(nm) ? mapDel(umap, nm) : umap), xalT18cDelBor((cmap.has(nm) ? mapDel(cmap, nm) : cmap), nm));
  }
}

/**
 * Fold every unit's packed public definitions, !unique masks, and capability masks into the global signature maps. A
 * unit's Wave-T18 borrow masks ride in the capability map under the reserved `" ?b <name>"` keys (no symbol starts
 * with a space), so the extern channel needs no fourth map.
 */
/** @param {XalVeclist} sums @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap */
function xalMergeAllSigsLoop(sums, gmap, umap, cmap) {
  if ((sums === null)) {
    return [gmap, umap, cmap];
  } else {
    const sum_2 = head(sums);
    const tbin = al_at(sum_2, 4n);
    const ubin = al_at(sum_2, 8n);
    const cpbin = al_at(sum_2, 9n);
    const [gm1, um1, cm1] = xalMergeTopOrdBin(tbin, 0n, al_len(tbin), gmap, umap, cmap);
    const um2 = ((al_len(ubin) === 0n) ? um1 : xalUnpackU64MapLoop(ubin, 0n, al_len(ubin), um1));
    const __th_1 = ((al_len(cpbin) === 0n) ? cm1 : xalUnpackU64MapLoop(cpbin, 0n, al_len(cpbin), cm1));
    const __th_2 = xalT18cMergeBor(xalT18cSumBor(sum_2), __th_1);
    return xalMergeAllSigsLoop(tail(sums), gm1, um2, __th_2);
  }
}

/** Build the merged cross-unit global arity, uniqueness, and capability maps from all unit summaries. */
/** @param {XalVeclist} sums @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap */
function xalMergeAllSigs(sums, gmap, umap, cmap) {
  return xalMergeAllSigsLoop(sums, gmap, umap, cmap);
}

/**
 * Encode an extern signature entry as arity, (arity . umask), (arity umask . cmask) or, with a Wave-T18 borrow mask,
 * (arity umask cmask . bmask) depending on nonzero masks.
 */
/** @param {string} sym_2 @param {bigint} ar @param {XalIntmap} umap @param {XalIntmap} cmap */
function xalExtSigVal(sym_2, ar, umap, cmap) {
  const um = (() => {
    const u = al_map_get_or(umap, sym_2, 0n);
    if ((u > 0n)) {
      return u;
    } else {
      return 0n;
    }
  })();
  const cm = (() => {
    const c = al_map_get_or(cmap, sym_2, 0n);
    if ((c > 0n)) {
      return c;
    } else {
      return 0n;
    }
  })();
  const bm = xalT18cBorOf(cmap, sym_2);
  if ((bm > 0n)) {
    return cons(ar, cons(um, cons(cm, bm)));
  } else if ((cm > 0n)) {
    return cons(ar, cons(um, cm));
  } else if ((um > 0n)) {
    return cons(ar, um);
  } else {
    return ar;
  }
}

/** Resolve a unit's external candidate symbols against global signature maps into an externs alist. */
/** @param {string} cbin @param {bigint} pos @param {bigint} n @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap @param {readonly XalStranypair[]} acc @returns {readonly XalStranypair[]} */
function xalCollectExternsBin(cbin, pos, n, gmap, umap, cmap, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const [sym_2, npos] = xalReadStrAt(cbin, pos);
    const v = (gmap.get(sym_2) ?? null);
    if (al_truthy(v)) {
      return xalCollectExternsBin(cbin, npos, n, gmap, umap, cmap, cons(cons(sym_2, xalExtSigVal(sym_2, v, umap, cmap)), acc));
    } else {
      return xalCollectExternsBin(cbin, npos, n, gmap, umap, cmap, acc);
    }
  }
}

/** Check whether any manifest unit declares external (import ...) dependencies. */
/** @param {XalVeclist} sums @returns {boolean} */
function xalAnyImportsP(sums) {
  if ((sums === null)) {
    return null;
  } else if ((al_len(al_at(head(sums), 6n)) > 0n)) {
    return true;
  } else {
    return xalAnyImportsP(tail(sums));
  }
}

/** Index '<module>/<fn>' global definitions by module prefix (supporting hierarchical modules a/b/fn) for fast import extern expansion. */
/** @param {XalStrlist} keys @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap @param {ReadonlyMap<string, readonly XalStranypair[]>} msm @returns {ReadonlyMap<string, readonly XalStranypair[]>} */
function xalBuildModSigMapLoop(keys, gmap, umap, cmap, msm) {
  if ((keys === null)) {
    return msm;
  } else {
    const k = head(keys);
    const sl = xalXifLastSlash(k, 0n, al_len(k), -1n);
    if ((sl <= 0n)) {
      return xalBuildModSigMapLoop(tail(keys), gmap, umap, cmap, msm);
    } else {
      const mname = al_sub(k, 0n, sl);
      const ent = cons(k, xalExtSigVal(k, al_map_get_or(gmap, k, 0n), umap, cmap));
      const cur = al_map_get_or(msm, mname, null);
      return xalBuildModSigMapLoop(tail(keys), gmap, umap, cmap, mapPut(msm, mname, cons(ent, cur)));
    }
  }
}

/** Build the module->signatures index when at least one unit uses (import ...). */
/** @param {XalVeclist} sums @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap @returns {ReadonlyMap<string, readonly XalStranypair[]>} */
function xalBuildModSigMap(sums, gmap, umap, cmap) {
  if (al_truthy(xalAnyImportsP(sums))) {
    return xalBuildModSigMapLoop(mapKeys(gmap), gmap, umap, cmap, new Map());
  } else {
    return new Map();
  }
}

/** Build a set of a unit's own public definition names so imported module signatures never shadow self definitions. */
/** @param {string} tbin @param {bigint} pos @param {bigint} n @param {XalUniqstrset} acc @returns {XalUniqstrset} */
function xalCollectTbinSet(tbin, pos, n, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const [nm, p1] = xalReadStrAt(tbin, pos);
    return xalCollectTbinSet(tbin, al_wrap((p1 + 4n)), n, mapPut(acc, nm, true));
  }
}

/** Resolve a unit's candidate symbol references into a deduplicated externs HAMT map. */
/** @param {string} cbin @param {bigint} pos @param {bigint} n @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap @param {XalUniqanymap} acc @returns {XalUniqanymap} */
function xalCollectExternsMap(cbin, pos, n, gmap, umap, cmap, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const [sym_2, npos] = xalReadStrAt(cbin, pos);
    const v = (gmap.get(sym_2) ?? null);
    if (al_truthy(v)) {
      return xalCollectExternsMap(cbin, npos, n, gmap, umap, cmap, mapPut(acc, sym_2, xalExtSigVal(sym_2, v, umap, cmap)));
    } else {
      return xalCollectExternsMap(cbin, npos, n, gmap, umap, cmap, acc);
    }
  }
}

/** Add an imported module's exported signatures to a unit's externs map, skipping names defined by the unit itself. */
/** @param {readonly XalStranypair[]} ents @param {XalStrset} selfSigs @param {XalUniqanymap} acc @returns {XalUniqanymap} */
function xalAddModSigs(ents, selfSigs, acc) {
  if ((ents === null)) {
    return acc;
  } else {
    const e = head(ents);
    const k = head(e);
    if (selfSigs.has(k)) {
      return xalAddModSigs(tail(ents), selfSigs, acc);
    } else {
      return xalAddModSigs(tail(ents), selfSigs, mapPut(acc, k, tail(e)));
    }
  }
}

/** Expand all (import <mod>) declarations in a unit into its externs map. */
/** @param {string} ibin @param {bigint} pos @param {bigint} n @param {ReadonlyMap<string, readonly XalStranypair[]>} modSigMap @param {XalStrset} selfSigs @param {XalUniqanymap} acc @returns {XalUniqanymap} */
function xalCollectImportExterns(ibin, pos, n, modSigMap, selfSigs, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const [impMod, npos] = xalReadStrAt(ibin, pos);
    const ents = al_map_get_or(modSigMap, impMod, null);
    return xalCollectImportExterns(ibin, npos, n, modSigMap, selfSigs, xalAddModSigs(ents, selfSigs, acc));
  }
}

/** Convert a HAMT map into an association list over the given key list. */
/** @template K, V @param {readonly K[]} keys @param {ReadonlyMap<K, V>} mp @param {readonly [K, V][]} acc @returns {readonly [K, V][]} */
function xalMapToAlist(keys, mp, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const key = head(keys);
    return xalMapToAlist(tail(keys), mp, cons(cons(key, (mp.get(key) ?? null)), acc));
  }
}

/**
 * The compiler itself derives each module's interface (`xa-xao-iface`, run once
 * per distinct source+compiler and cached as an authenticated xif_<key>.xif
 * file). Line protocol: "XIF1" / "T trig..." / "M <meta>" / "S <name> <ar> <stub>".
 * A dependent module receives (xif-meta ..)/(xif-sig ..) items for exactly the
 * sibling names it references; they are part of its object cache key, so a
 * changed interface recompiles precisely the dependents that use it.
 * Find the offset of the next LF byte or end-of-text in an XIF1 interface buffer.
 */
/** @param {string} text @param {bigint} pos @param {bigint} n @returns {bigint} */
function xalXifLineEnd(text, pos, n) {
  const nl = stringFind(text, "\n", pos);
  if ((nl < 0n)) {
    return n;
  } else {
    return nl;
  }
}

/** Split an XIF1 'T' trigger line on ASCII spaces and unescape each token, failing closed on malformed escapes. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} start @param {XalStrlist} acc */
function xalXifSplitSp(s, i, n, start, acc) {
  if ((i >= n)) {
    if ((start < n)) {
      const u = xalUnescSlice(s, start, n);
      if ((u === null)) {
        return [null, "Malformed interface trigger line"];
      } else {
        return [reverse(cons(u, acc)), null];
      }
    } else {
      return [reverse(acc), null];
    }
  } else if ((al_at(s, i) === 32n)) {
    if ((start < i)) {
      const u = xalUnescSlice(s, start, i);
      if ((u === null)) {
        return [null, "Malformed interface trigger line"];
      } else {
        return xalXifSplitSp(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(u, acc));
      }
    } else {
      return xalXifSplitSp(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), acc);
    }
  } else {
    return xalXifSplitSp(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Reverse single-line XIF1 payload escapes (\\, \n, \r) on s[a,b), returning nil on malformed escapes or raw CR/LF. */
/** @param {string} s @param {bigint} i @param {bigint} b @param {bigint} start @param {XalStrlist} acc */
function xalXifUnescLineLoop(s, i, b, start, acc) {
  if ((i >= b)) {
    return bytesConcat(reverse(cons(al_sub(s, start, b), acc)));
  } else if (((al_at(s, i) === 10n) || (al_at(s, i) === 13n))) {
    return null;
  } else if ((!(al_at(s, i) === 92n))) {
    return xalXifUnescLineLoop(s, al_wrap((i + 1n)), b, start, acc);
  } else if ((al_wrap((i + 1n)) >= b)) {
    return null;
  } else {
    const c = al_at(s, al_wrap((i + 1n)));
    const rep = ((c === 92n) ? "\\" : ((c === 110n) ? "\n" : ((c === 114n) ? "\r" : null)));
    if ((rep === null)) {
      return null;
    } else {
      return xalXifUnescLineLoop(s, al_wrap((i + 2n)), b, al_wrap((i + 2n)), cons(rep, cons(al_sub(s, start, i), acc)));
    }
  }
}

/** Decode an escaped XIF1 'M' or 'S' payload slice, returning nil if framing escapes are malformed. */
/** @param {string} s @param {bigint} a @param {bigint} b */
function xalXifUnescLine(s, a, b) {
  if ((a >= b)) {
    return null;
  } else {
    return xalXifUnescLineLoop(s, a, b, a, null);
  }
}

/** Check that xs is a proper list of non-empty strings (for validating __xa_mod_meta export/nullary/macro lists). */
/** @returns {boolean} */
function xalXifStrListP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && stringp(head(xs)) && (al_len(head(xs)) > 0n))) {
    return xalXifStrListP(tail(xs));
  } else {
    return null;
  }
}

/** Check that xs is a proper list of (non-empty-string . non-neg-int) pairs (for validating __xa_mod_meta type lists). */
/** @returns {boolean} */
function xalXifTypListP(xs) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    const e = head(xs);
    if ((pairp(e) && stringp(head(e)) && (al_len(head(e)) > 0n) && numberp(tail(e)) && (tail(e) >= 0n))) {
      return xalXifTypListP(tail(xs));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Check the parameter list of one Wave-T9C trait method: `(("<param>" <type>) ...)`, never dotted pairs, so a
 * record stays readable by the one reader every tool shares.
 */
/** @returns {boolean} */
function xalXifTraitParamsP(ps) {
  if ((ps === null)) {
    return true;
  } else if (pairp(ps)) {
    const p = head(ps);
    if ((pairp(p) &&
      al_truthy(xalXifProperListP(p)) &&
      (xalListLen(p) === 2n) &&
      stringp(head(p)) &&
      (al_len(head(p)) > 0n))) {
      return xalXifTraitParamsP(tail(ps));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Check the optional contract slot of a trait method: a non-empty proper list of `(requires e ...)` /
 * `(ensures e ...)` / `(decreases e ...)` clauses, mirroring the compiler's `xa-tr-valid-ctrs-p`.
 */
/** @returns {boolean} */
function xalXifTraitCtrsP(cs) {
  if ((cs === null)) {
    return true;
  } else if (pairp(cs)) {
    const c = head(cs);
    if ((pairp(c) &&
      al_truthy(xalXifProperListP(c)) &&
      symbolp(head(c)) &&
      (!(head(c) === null)) &&
      pairp(tail(c)) &&
      al_truthy((() => {
        const h = stringDowncase(al_str(head(c)));
        return (al_equal(h, "requires") || (al_equal(h, "ensures") || al_equal(h, "decreases")));
      })()))) {
      return xalXifTraitCtrsP(tail(cs));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Check the method list of a __xa_trait_meta record: each entry is
 * `("<Method>" (("<param>" <type>) ...) <ret> ("<eff>" ...) [((requires ...) (ensures ...) ...)] [<default-p>])`
 * with a declared return type; the fifth slot carries the method's contracts to impls in sibling units and the
 * optional Wave-T11 sixth slot marks a method the trait declares a default body for.
 */
/** @returns {boolean} */
function xalXifTraitMethodsP(ms) {
  if ((ms === null)) {
    return true;
  } else if (pairp(ms)) {
    const m = head(ms);
    if ((pairp(m) &&
      al_truthy(xalXifProperListP(m)) &&
      al_truthy(xalXifTraitMethodShapeP(m)) &&
      stringp(nth(0n, m)) &&
      (al_len(nth(0n, m)) > 0n) &&
      al_truthy(xalXifTraitParamsP(nth(1n, m))) &&
      (!(nth(2n, m) === null)) &&
      al_truthy(xalXifStrListP(nth(3n, m))))) {
      return xalXifTraitMethodsP(tail(ms));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Check the slot count and optional tail slots of one trait method entry: 4 bare slots, a 5th carrying the
 * method's contract clauses, or a Wave-T11 6th marking a method the trait declares a default body for (whose
 * contract slot may be empty).
 */
/** @returns {boolean} */
function xalXifTraitMethodShapeP(m) {
  const n = xalListLen(m);
  if ((n === 4n)) {
    return true;
  } else if ((n === 5n)) {
    return (pairp(nth(4n, m)) ? xalXifTraitCtrsP(nth(4n, m)) : null);
  } else if ((n === 6n)) {
    return (
      al_truthy(((nth(4n, m) === null) ? true : (pairp(nth(4n, m)) ? xalXifTraitCtrsP(nth(4n, m)) : null)))
        ? (al_bool((nth(5n, m) === null)) || al_equal(nth(5n, m), true))
        : null
    );
  } else {
    return null;
  }
}

/**
 * Check the optional Wave-T11 supertrait slot of a __xa_trait_meta record: a proper list of non-empty lowercased
 * trait names, so `(trait (Ord a) :super (Eq a) ...)` publishes the supertraits an impl of `Ord` also owes.
 */
/** @returns {boolean} */
function xalXifTraitSupersP(ss) {
  if ((ss === null)) {
    return true;
  } else if (pairp(ss)) {
    if ((stringp(head(ss)) && (al_len(head(ss)) > 0n))) {
      return xalXifTraitSupersP(tail(ss));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Check the optional Wave-T11 constraint slot of a __xa_impl_meta record: a proper list of
 * `("<tparam>" "<trait>" ...)` entries, the obligations a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`
 * places on its type arguments.
 */
/** @returns {boolean} */
function xalXifImplConstraintsP(cs) {
  if ((cs === null)) {
    return true;
  } else if (pairp(cs)) {
    const c = head(cs);
    if ((pairp(c) &&
      al_truthy(xalXifProperListP(c)) &&
      (xalListLen(c) >= 2n) &&
      al_truthy(xalXifStrListP(c)))) {
      return xalXifImplConstraintsP(tail(cs));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Check the method list of a __xa_impl_meta record: each entry is `("<method>" "<mangled>")`, pairing a trait
 * method with the impl helper name the shared mangling contract gives it.
 */
/** @returns {boolean} */
function xalXifImplMethodsP(ms) {
  if ((ms === null)) {
    return true;
  } else if (pairp(ms)) {
    const m = head(ms);
    if ((pairp(m) &&
      al_truthy(xalXifProperListP(m)) &&
      (xalListLen(m) === 2n) &&
      stringp(nth(0n, m)) &&
      (al_len(nth(0n, m)) > 0n) &&
      stringp(nth(1n, m)) &&
      (al_len(nth(1n, m)) > 0n))) {
      return xalXifImplMethodsP(tail(ms));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Validate that an unescaped XIF1 'M' payload parses as one well-formed __xa_struct_meta, __xa_data_meta, __xa_data_base, __xa_type_meta, __xa_mod_meta,
 * Wave-T9C trait/impl, or Wave-T14 __xa_tgen_meta (`xal-tgen-valid-p`) / __xa_tgen_none / __xa_tgen_retry form.
 * A __xa_type_meta record must carry its type-parameter list (effect parameters included, as "!e") in slot
 * 3 with exactly `arity` entries, so a record with tparams and target swapped is rejected here rather than
 * reaching the compiler's own interface validation.
 */
/** @param {string} m @returns {boolean} */
function xalXifValidMetaP(m) {
  const r = tryParseLisp(m);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return null;
  } else {
    const fs = al_at(r, 1n);
    return (
      pairp(fs)
        ? (
          (tail(fs) === null)
            ? (() => {
              const f = head(fs);
              return (
                pairp(f)
                  ? (
                    al_truthy(xalXifProperListP(f))
                      ? (
                        symbolp(head(f))
                          ? (() => {
                            const h = stringDowncase(al_str(head(f)));
                            if (al_equal(h, "__xa_struct_meta")) {
                              return (
                                (xalListLen(f) >= 4n)
                                  ? (
                                    stringp(nth(1n, f))
                                      ? (
                                        (al_len(nth(1n, f)) > 0n)
                                          ? (
                                            numberp(nth(2n, f))
                                              ? ((!(f64p(nth(2n, f)))) ? ((nth(2n, f) >= 0n) ? xalXifProperListP(nth(3n, f)) : null) : null)
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            } else if (al_equal(h, "__xa_data_meta")) {
                              return (
                                (xalListLen(f) >= 4n)
                                  ? (
                                    stringp(nth(1n, f))
                                      ? (
                                        (al_len(nth(1n, f)) > 0n)
                                          ? (numberp(nth(2n, f)) ? ((!(f64p(nth(2n, f)))) ? xalXifProperListP(nth(3n, f)) : null) : null)
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            } else if (al_equal(h, "__xa_data_base")) {
                              return (
                                al_bool((xalListLen(f) === 3n)) &&
                                (
                                  stringp(nth(1n, f)) &&
                                  (
                                    al_bool((al_len(nth(1n, f)) > 0n)) &&
                                    (
                                      numberp(nth(2n, f)) &&
                                      (
                                        al_bool((!(f64p(nth(2n, f))))) &&
                                        (
                                          al_bool((nth(2n, f) >= 1000n)) &&
                                          (
                                            al_bool((nth(2n, f) < 6401000n)) &&
                                            al_bool((al_mod(al_wrap((nth(2n, f) - 1000n)), 64n) === 0n))
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              );
                            } else if (al_equal(h, "__xa_type_meta")) {
                              return (
                                al_truthy((
                                  (xalListLen(f) === 5n)
                                    ? true
                                    : ((xalListLen(f) === 6n) ? (al_eq(nth(5n, f), true) ? true : xalXifRefMarkP(nth(5n, f))) : null)
                                ))
                                  ? (
                                    stringp(nth(1n, f))
                                      ? (
                                        (al_len(nth(1n, f)) > 0n)
                                          ? (
                                            numberp(nth(2n, f))
                                              ? (
                                                (!(f64p(nth(2n, f))))
                                                  ? (
                                                    (nth(2n, f) >= 0n)
                                                      ? (
                                                        al_truthy(xalXifStrListP(nth(3n, f)))
                                                          ? al_bool((xalListLen(nth(3n, f)) === nth(2n, f)))
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            } else if (al_equal(h, "__xa_trait_meta")) {
                              return (
                                (xalListLen(f) >= 5n)
                                  ? (
                                    (xalListLen(f) <= 6n)
                                      ? (
                                        stringp(nth(1n, f))
                                          ? (
                                            (al_len(nth(1n, f)) > 0n)
                                              ? (
                                                stringp(nth(2n, f))
                                                  ? (
                                                    (al_len(nth(2n, f)) > 0n)
                                                      ? (
                                                        stringp(nth(3n, f))
                                                          ? (
                                                            (al_len(nth(3n, f)) > 0n)
                                                              ? (
                                                                al_truthy(xalXifProperListP(nth(4n, f)))
                                                                  ? (
                                                                    pairp(nth(4n, f))
                                                                      ? (
                                                                        al_truthy(xalXifTraitMethodsP(nth(4n, f)))
                                                                          ? (
                                                                            (xalListLen(f) === 5n)
                                                                              ? true
                                                                              : (al_truthy(xalXifProperListP(nth(5n, f))) ? xalXifTraitSupersP(nth(5n, f)) : null)
                                                                          )
                                                                          : null
                                                                      )
                                                                      : null
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          )
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            } else if (al_equal(h, "__xa_impl_meta")) {
                              return (
                                (xalListLen(f) >= 4n)
                                  ? (
                                    (xalListLen(f) <= 5n)
                                      ? (
                                        stringp(nth(1n, f))
                                          ? (
                                            (al_len(nth(1n, f)) > 0n)
                                              ? (
                                                stringp(nth(2n, f))
                                                  ? (
                                                    (al_len(nth(2n, f)) > 0n)
                                                      ? (
                                                        al_truthy(xalXifProperListP(nth(3n, f)))
                                                          ? (
                                                            pairp(nth(3n, f))
                                                              ? (
                                                                al_truthy(xalXifImplMethodsP(nth(3n, f)))
                                                                  ? (
                                                                    (xalListLen(f) === 4n)
                                                                      ? true
                                                                      : (al_truthy(xalXifProperListP(nth(4n, f))) ? xalXifImplConstraintsP(nth(4n, f)) : null)
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          )
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            } else if (al_equal(h, "__xa_tgen_meta")) {
                              return (al_truthy(stringEqAt(m, 0n, "(__xa_tgen_meta ")) ? xalTgenValidP(f) : null);
                            } else if (al_equal(h, "__xa_tgen_retry")) {
                              return (al_equal(m, "(__xa_tgen_retry)") && al_bool((xalListLen(f) === 1n)));
                            } else if (al_equal(h, "__xa_tgen_none")) {
                              return (
                                al_truthy(stringEqAt(m, 0n, "(__xa_tgen_none "))
                                  ? (
                                    (xalListLen(f) === 3n)
                                      ? (
                                        al_truthy(xalTgenNameP(nth(1n, f)))
                                          ? (stringp(nth(2n, f)) && al_bool((al_len(nth(2n, f)) > 0n)))
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            } else if (al_equal(h, "__xa_xif_feat")) {
                              return (al_truthy(xalT18FeatMarkerP(m)) ? al_bool((xalListLen(f) === 2n)) : null);
                            } else if (al_equal(h, "__xa_mod_meta")) {
                              return (
                                (xalListLen(f) === 6n)
                                  ? (
                                    stringp(nth(1n, f))
                                      ? (
                                        (al_len(nth(1n, f)) > 0n)
                                          ? (
                                            al_truthy(xalXifStrListP(nth(2n, f)))
                                              ? (
                                                al_truthy(xalXifTypListP(nth(3n, f)))
                                                  ? (al_truthy(xalXifStrListP(nth(4n, f))) ? xalXifStrListP(nth(5n, f)) : null)
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            } else if (al_truthy(xalT15MemberP(h, ["__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat", "__xa_newtype_meta"]))) {
                              return xalXifValidMeta2P(h, m, f);
                            } else if (al_truthy(xalXuHeadP(h))) {
                              return xalXuValidP(h, m, f);
                            } else if (al_equal(h, "abi-entry")) {
                              return xaXaoAbiEntryFormOkP(f);
                            } else {
                              return null;
                            }
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              );
            })()
            : null
        )
        : null
    );
  }
}

/** Check that xs is a proper list of non-nil symbols (generic/effect-polymorphic def header params). */
/** @returns {boolean} */
function xalXifSymListP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xalXifSymListP(tail(xs));
  } else {
    return null;
  }
}

/** Check one def header type-parameter entry: a bare `a`/`!e` symbol, a `(a Trait ...)` constraint, or a constraint with list effect args like `(Store a (!io !fs))`. */
/** @returns {boolean} */
function xalXifHdrTparamP(x) {
  return (
    (symbolp(x) && (!(x === null)))
      ? true
      : (
        pairp(x)
          ? (
            al_truthy(xalXifProperListP(x))
              ? (
                pairp(tail(x))
                  ? (symbolp(head(x)) ? ((!(head(x) === null)) ? xalT18HdrEntryArgsP(tail(x)) : null) : null)
                  : null
              )
              : null
          )
          : null
      )
  );
}

/** Check a def header's type-parameter list, accepting trait-constrained entries and Wave-T15/T18 `:where` tails beside plain tparams. */
/** @returns {boolean} */
function xalXifHdrTparamListP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) &&
    symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    al_equal(stringDowncase(al_str(head(xs))), ":where"))) {
    return xalT15WhereP(tail(xs));
  } else if ((pairp(xs) && al_truthy(xalXifHdrTparamP(head(xs))))) {
    return xalXifHdrTparamListP(tail(xs));
  } else {
    return null;
  }
}

/**
 * True for a refinement binder symbol, exactly as the compiler's `xa-ref-binder-sym-p`: not nil, `t`, `_`, a keyword,
 * a `!` effect token or a module-qualified `a/b` name (the reserved `__xa_` space is rejected by the clean check).
 */
// local
/** @returns {boolean} */
function xalXifBinderP(b) {
  return (
    symbolp(b)
      ? (
        (!(b === null))
          ? (
            (!(al_eq(b, true)))
              ? (() => {
                const s = stringDowncase(al_str(b));
                return (
                  al_bool((al_len(s) > 0n)) &&
                  (
                    al_bool((!(al_at(s, 0n) === 58n))) &&
                    (
                      al_bool((!(al_at(s, 0n) === 33n))) &&
                      (
                        al_bool((!(al_equal(s, "t")))) &&
                        (
                          al_bool((!(al_equal(s, "nil")))) &&
                          (al_bool((!(al_equal(s, "_")))) && al_bool((stringFind(s, "/", 0n) < 0n)))
                        )
                      )
                    )
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** True when every element of `ps` is a call-shaped predicate `(head ...)` with a symbol head. */
// local
/** @returns {boolean} */
function xalXifPredsP(ps) {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) && pairp(head(ps)) && symbolp(head(head(ps))) && (!(head(head(ps)) === null)))) {
    return xalXifPredsP(tail(ps));
  } else {
    return null;
  }
}

/** True when every chain level is `(binder pred ...)` with at least one predicate. */
// local
/** @returns {boolean} */
function xalXifLevelsP(lvs) {
  if ((lvs === null)) {
    return true;
  } else if ((pairp(lvs) &&
    pairp(head(lvs)) &&
    al_truthy(xalXifBinderP(head(head(lvs)))) &&
    pairp(tail(head(lvs))) &&
    al_truthy(xalXifPredsP(tail(head(lvs)))))) {
    return xalXifLevelsP(tail(lvs));
  } else {
    return null;
  }
}

/** Head of a container type node of a `(ctr T)` mark (`list`, `vec`, `vector`, `pvec`, `map`), or "". */
// local
/** @returns {string} */
function xalXifCtrHead(x) {
  if ((pairp(x) && symbolp(head(x)) && (!(head(x) === null)))) {
    const h = stringDowncase(al_str(head(x)));
    const n = xalListLen(x);
    if (((n === 2n) &&
      (al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "vector") || al_equal(h, "pvec")))) {
      return h;
    } else if (((n === 3n) &&
      (al_equal(h, "vec") || al_equal(h, "vector")) &&
      (symbolp(nth(2n, x)) || (numberp(nth(2n, x)) && (!(f64p(nth(2n, x)))))))) {
      return h;
    } else if (((n === 3n) && al_equal(h, "map"))) {
      return h;
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/** True for a record type node `(record item ...)`. */
// local
/** @returns {boolean} */
function xalXifRecP(x) {
  return (pairp(x) && (symbolp(head(x)) && al_equal(stringDowncase(al_str(head(x))), "record")));
}

/** True for a nullable type node `(? T)`. */
// local
/** @returns {boolean} */
function xalXifOptP(x) {
  return (
    pairp(x) &&
    (symbolp(head(x)) && (al_equal(al_str(head(x)), "?") && al_bool((xalListLen(x) === 2n))))
  );
}

/** True for the top of a `(ctr T)` mark: a container, a nullable container or alias name `(? Name)`, or a record. */
// local
/** @returns {boolean} */
function xalXifCtrTopP(x) {
  const t0 = (al_truthy(xalXifOptP(x)) ? nth(1n, x) : x);
  return al_or(
    xalXifRecP(t0),
    () => (
      (!(al_equal(xalXifCtrHead(t0), "")))
        ? true
        : (
          al_truthy(xalXifOptP(x))
            ? (symbolp(t0) && (al_bool((!(t0 === null))) && al_bool((!(al_eq(t0, true))))))
            : null
        )
    )
  );
}

/** Field types of a record's items `(:k T)` / `(:k :opt T)` pushed onto `stk`; `&open` and its row stay out. */
// local
/** @param {unknown} items @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalXifRecItems(items, stk) {
  if ((!pairp(items))) {
    return stk;
  } else if ((pairp(head(items)) && (xalListLen(head(items)) >= 2n))) {
    return xalXifRecItems(tail(items), cons(head(reverse(head(items))), stk));
  } else {
    return xalXifRecItems(tail(items), stk);
  }
}

/**
 * Validates every type node of a `(ctr T)` mark: names, length indices, containers, `(? T)`, record forms, and
 * inline refinement specs `(Base binder pred ...)` with a valid binder and call-shaped predicates.
 */
// local
/** @param {readonly unknown[]} stk @param {bigint} n @returns {boolean} */
function xalXifCtrTypesP(stk, n) {
  if ((stk === null)) {
    return true;
  } else if ((n > 4096n)) {
    return null;
  } else if ((symbolp(head(stk)) || (numberp(head(stk)) && (!f64p(head(stk)))))) {
    return xalXifCtrTypesP(tail(stk), al_wrap((n + 1n)));
  } else if ((!(pairp(head(stk)) && al_truthy(xalXifProperListP(head(stk)))))) {
    return null;
  } else if ((!(al_equal(xalXifCtrHead(head(stk)), "")))) {
    return xalXifCtrTypesP(append(tail(head(stk)), tail(stk)), al_wrap((n + 1n)));
  } else if (al_truthy(xalXifOptP(head(stk)))) {
    return xalXifCtrTypesP(cons(nth(1n, head(stk)), tail(stk)), al_wrap((n + 1n)));
  } else if (al_truthy(xalXifRecP(head(stk)))) {
    return xalXifCtrTypesP(xalXifRecItems(tail(head(stk)), tail(stk)), al_wrap((n + 1n)));
  } else if (((xalListLen(head(stk)) >= 3n) &&
    symbolp(head(head(stk))) &&
    al_truthy(xalXifBinderP(nth(1n, head(stk)))) &&
    al_truthy(xalXifPredsP(tail(tail(head(stk))))))) {
    return xalXifCtrTypesP(tail(stk), al_wrap((n + 1n)));
  } else {
    return null;
  }
}

/**
 * Strict check of slot 5 of a `__xa_type_meta` record: `(refine (binder pred ...) ...)`, the base-first chain
 * levels of a refined alias, or `(ctr T)`, the raw container, nullable container or record target of an alias that
 * carries a refinement inside.
 */
// local
/** @returns {boolean} */
function xalXifRefMarkP(m) {
  return (
    pairp(m)
      ? (
        al_truthy(xalXifProperListP(m))
          ? (
            symbolp(head(m))
              ? (
                pairp(tail(m))
                  ? (
                    al_truthy(xalT21aCleanP([m], 0n))
                      ? (() => {
                        const h = stringDowncase(al_str(head(m)));
                        if (al_equal(h, "refine")) {
                          return xalXifLevelsP(tail(m));
                        } else if (al_equal(h, "ctr")) {
                          return (
                            (tail(tail(m)) === null)
                              ? (al_truthy(xalXifCtrTopP(nth(1n, m))) ? xalXifCtrTypesP([nth(1n, m)], 0n) : null)
                              : null
                          );
                        } else {
                          return null;
                        }
                      })()
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Check that xs is a proper nil-terminated list (rejecting dotted tails on XIF1 stubs). */
/** @returns {boolean} */
function xalXifProperListP(xs) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xalXifProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Count bound parameters in an XIF1 stub parameter list, excluding the `&rest` variadic marker. */
/** @param {bigint} acc @returns {bigint} */
function xalXifParamCount(ps, acc) {
  if ((ps === null)) {
    return acc;
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    return xalXifParamCount(tail(ps), acc);
  } else {
    return xalXifParamCount(tail(ps), al_wrap((acc + 1n)));
  }
}

/** Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name, with optional expected arity (`< 0` skips arity match). */
/** @param {string} name @param {bigint} ar @param {string} stub @returns {boolean} */
function xalXifValidStubArP(name, ar, stub) {
  const r = tryParseLisp(stub);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return null;
  } else {
    const fs = al_at(r, 1n);
    return (
      pairp(fs)
        ? (
          (tail(fs) === null)
            ? (() => {
              const f = head(fs);
              return (
                pairp(f)
                  ? (
                    al_truthy(xalXifProperListP(f))
                      ? (
                        symbolp(head(f))
                          ? (
                            al_truthy((() => {
                              const h = stringDowncase(al_str(head(f)));
                              return (al_equal(h, "def") || al_equal(h, "defun"));
                            })())
                              ? (
                                pairp(tail(f))
                                  ? (
                                    pairp(tail(tail(f)))
                                      ? (
                                        pairp(tail(tail(tail(f))))
                                          ? (
                                            al_truthy(xalXifProperListP(nth(2n, f)))
                                              ? (
                                                al_truthy(xalXifRecordsOkP(xalXifStubParamTypes(nth(2n, f), [tail(tail(tail(f)))]), 0n))
                                                  ? (
                                                    ((ar < 0n) || (xalXifParamCount(nth(2n, f), 0n) === ar))
                                                      ? (() => {
                                                        const hdr = nth(1n, f);
                                                        if ((symbolp(hdr) && (!(hdr === null)))) {
                                                          return al_equal(stringDowncase(al_str(hdr)), stringDowncase(name));
                                                        } else if ((pairp(hdr) &&
                                                          symbolp(head(hdr)) &&
                                                          (!(head(hdr) === null)) &&
                                                          pairp(tail(hdr)) &&
                                                          al_truthy(xalXifHdrTparamListP(tail(hdr))))) {
                                                          return al_equal(stringDowncase(al_str(head(hdr))), stringDowncase(name));
                                                        } else {
                                                          return null;
                                                        }
                                                      })()
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              );
            })()
            : null
        )
        : null
    );
  }
}

/**
 * Wave-T15: every `(record ...)` / `(!record ...)` form inside a stub's parameter list and return spec must follow
 * the record grammar (keyword keys, `(:k T)` or `(:k :opt T)`, no duplicate key, `&open [r]` last), so a hand-edited
 * `(record (:k))` is rejected rather than accepted as a well-formed list. Explicit stack; bounded node count.
 */
/** @param {bigint} n @returns {boolean} */
function xalXifRecordsOkP(stk, n) {
  if ((stk === null)) {
    return true;
  } else if ((n > 100000n)) {
    return null;
  } else if ((!pairp(head(stk)))) {
    return xalXifRecordsOkP(tail(stk), al_wrap((n + 1n)));
  } else if (al_truthy(xalXifRecHeadP(head(head(stk))))) {
    return (
      al_truthy(xalXifRecItemsOkP(tail(head(stk)), null))
        ? (
          al_truthy(xalT21RecFieldsOkP(tail(head(stk))))
            ? xalXifRecordsOkP(xalXifRecPushTypes(tail(head(stk)), tail(stk)), al_wrap((n + 1n)))
            : null
        )
        : null
    );
  } else if (al_truthy(xalT18DynHeadP(head(head(stk))))) {
    return (
      al_truthy(xalT18DynTypeP(head(stk)))
        ? xalXifRecordsOkP(xalT18DynPushTypes(head(stk), tail(stk)), al_wrap((n + 1n)))
        : null
    );
  } else if (al_truthy(xalT21VecFormP(head(stk)))) {
    return (
      al_truthy(xalT21VecTypeOkP(head(stk)))
        ? xalXifRecordsOkP(xalT21VecPushTypes(head(stk), tail(stk)), al_wrap((n + 1n)))
        : null
    );
  } else {
    return xalXifRecordsOkP(xalXifPushElems(head(stk), tail(stk)), al_wrap((n + 1n)));
  }
}

/** Pushes every element of list `xs` (and an improper tail atom) onto the walk stack `rem`. */
function xalXifPushElems(xs, rem) {
  if ((xs === null)) {
    return rem;
  } else if ((!pairp(xs))) {
    return cons(xs, rem);
  } else {
    return xalXifPushElems(tail(xs), cons(head(xs), rem));
  }
}

/**
 * Type positions of a stub: each typed parameter's annotation (never a binder name, so a parameter called `record`
 * is not read as a type), pushed in front of `acc` (the return spec and capability tail).
 */
function xalXifStubParamTypes(ps, acc) {
  if ((!pairp(ps))) {
    return acc;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return xalXifStubParamTypes(tail(ps), cons(tail(head(ps)), acc));
  } else {
    return xalXifStubParamTypes(tail(ps), acc);
  }
}

/** True for the `record` / `!record` type heads. */
/** @returns {boolean} */
function xalXifRecHeadP(h) {
  return (
    symbolp(h) &&
    (
      al_bool((!(h === null))) &&
      (
        al_equal(stringDowncase(al_str(h)), "record") ||
        al_equal(stringDowncase(al_str(h)), "!record")
      )
    )
  );
}

/** True for a keyword record key symbol (`:k`, at least one byte after the colon). */
/** @returns {boolean} */
function xalXifRecKwP(k) {
  return (
    symbolp(k) &&
    (
      al_bool((!(k === null))) &&
      (al_bool((al_len(al_str(k)) >= 2n)) && al_bool((al_at(al_str(k), 0n) === 58n)))
    )
  );
}

