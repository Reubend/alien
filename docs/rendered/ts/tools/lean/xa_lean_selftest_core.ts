// [Alien pure view (ts) | 83 fns, 0 structs | 39 effectful]
// effects: spawn=1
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_int(x: any): any { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Returns a precomputed Lean kernel result from the parallel pool map, or runs Lean serially with optional precompiled prelude. */
/** @caps !exec */
export function xalStGetLeanRes(leanBin: unknown, tmpDir: unknown, resMap: unknown, key: unknown, path: unknown, usePre: unknown): unknown {
  if ((resMap === null)) {
    return xalStRunLeanOpts(leanBin, tmpDir, path, 1n, usePre, null);
  } else {
    return al_map_get_or(resMap, key, [-1n, "", ("missing Lean worker result for " + key)]);
  }
}

/** Actor worker loop executing queued Lean kernel verification jobs under `xa-try` and replying to the pool coordinator. */
/** @caps (!actors !exec !try) */
export function xalStLeanWorker(parent: unknown, leanBin: unknown, tmpDir: unknown, threads: unknown, usePre: unknown): unknown {
  const cont = (() => {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg === null)) {
      return null;
    }
    const job = __xar_msg;
    const key = head(job);
    const path = head(tail(job));
    const obj = (pairp(tail(tail(job))) ? nth(2n, job) : null);
    const tr = xaTry(
      (() => {
        return xalStRunLeanOpts(leanBin, tmpDir, path, threads, usePre, obj);
      })
    );
    const ex = (
      (vecp(tr) && al_eq(al_at(tr, 0n), sym("ok")))
        ? al_at(tr, 1n)
        : [-1n, "", ("lean worker exception: " + al_str(al_at(tr, 1n)))]
    );
    send(parent, [self(), key, ex]);
    return true;
  })();
  if (al_truthy(cont)) {
    return xalStLeanWorker(parent, leanBin, tmpDir, threads, usePre);
  } else {
    return null;
  }
}

/** Spawns and monitors a fixed pool of Lean kernel worker actors for parallel `--self-test` execution. */
/** @caps (!actors !exec !try) */
export function xalStSpawnLeanWorkers(parent: unknown, leanBin: unknown, tmpDir: unknown, threads: unknown, usePre: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    const pid = spawn(xalStLeanWorker, [parent, leanBin, tmpDir, threads, usePre]);
    monitor(pid);
    return xalStSpawnLeanWorkers(parent, leanBin, tmpDir, threads, usePre, al_wrap((n - 1n)), cons(pid, acc));
  }
}

/** Deals the initial wave of Lean self-test jobs to worker actors, shutting down excess idle workers. */
/** @caps !actors */
export function xalStDispatchInit(pids: unknown, jobs: unknown, pending: unknown, active: unknown): unknown {
  if ((pids === null)) {
    return [jobs, pending, active];
  } else if ((jobs === null)) {
    send(head(pids), null);
    return xalStDispatchInit(tail(pids), null, pending, active);
  } else {
    const wpid = head(pids);
    const job = head(jobs);
    const jkey = head(job);
    send(wpid, job);
    return xalStDispatchInit(tail(pids), tail(jobs), al_wrap((pending + 1n)), mapPut(active, wpid, jkey));
  }
}

/** Marks remaining queued jobs as failed if all worker actors crash before the queue drains. */
export function xalStFailQueued(remJobs: unknown, reason: unknown, resMap: unknown): unknown {
  if ((remJobs === null)) {
    return resMap;
  } else {
    const jkey = head(head(remJobs));
    return xalStFailQueued(tail(remJobs), reason, mapPut(resMap, jkey, [-1n, "", ("lean worker crashed: " + al_str(reason))]));
  }
}

/** Builds the live-worker PID membership set used to filter monitor `down` notices in xal-st-pool-loop. */
export function xalStInitLive(pids: unknown, m: unknown): unknown {
  if ((pids === null)) {
    return m;
  } else {
    return xalStInitLive(tail(pids), mapPut(m, head(pids), true));
  }
}

/** Coordinator loop collecting Lean worker results, dispatching queued jobs, and draining monitored actor `down` notices before exit. */
/** @caps !actors */
export function xalStPoolLoop(remJobs: unknown, pending: unknown, alive: unknown, resMap: unknown, active: unknown, live: unknown): unknown {
  if (((pending <= 0n) && (alive <= 0n))) {
    return resMap;
  } else {
    const msg = recv();
    if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
      const wpid = nth(1n, msg);
      if ((!live.has(wpid))) {
        return xalStPoolLoop(remJobs, pending, alive, resMap, active, live);
      } else {
        const reason = nth(2n, msg);
        const jkey = (active.get(wpid) ?? null);
        const nlive = mapDel(live, wpid);
        const nalive = al_wrap((alive - 1n));
        if ((jkey === null)) {
          return xalStPoolLoop(remJobs, pending, nalive, resMap, active, nlive);
        } else {
          const nactive = (active.has(wpid) ? mapDel(active, wpid) : active);
          const nrmap = mapPut(resMap, jkey, [-1n, "", ("lean worker crashed: " + al_str(reason))]);
          const npend = al_wrap((pending - 1n));
          if (((npend <= 0n) && pairp(remJobs))) {
            return xalStPoolLoop(null, 0n, nalive, xalStFailQueued(remJobs, reason, nrmap), nactive, nlive);
          } else {
            return xalStPoolLoop(remJobs, npend, nalive, nrmap, nactive, nlive);
          }
        }
      }
    } else if ((pairp(msg) && live.has(nth(0n, msg)))) {
      const wpid = nth(0n, msg);
      const jkey = nth(1n, msg);
      const ex = nth(2n, msg);
      const nactive = (active.has(wpid) ? mapDel(active, wpid) : active);
      const nrmap = mapPut(resMap, jkey, ex);
      if ((remJobs === null)) {
        send(wpid, null);
        return xalStPoolLoop(null, al_wrap((pending - 1n)), alive, nrmap, nactive, live);
      } else {
        const njob = head(remJobs);
        const njkey = head(njob);
        send(wpid, njob);
        return xalStPoolLoop(tail(remJobs), pending, alive, nrmap, mapPut(nactive, wpid, njkey), live);
      }
    } else {
      return xalStPoolLoop(remJobs, pending, alive, resMap, active, live);
    }
  }
}

/** Runs a batch of Lean kernel check files in parallel across up to `max-jobs` monitored worker actors. */
/** @caps (!actors !exec !try) */
export function xalStRunLeanPool(leanBin: unknown, tmpDir: unknown, jobs: unknown, maxJobs: unknown, threads: unknown, usePre: unknown): unknown {
  if ((jobs === null)) {
    return new Map();
  } else {
    const nw = xalMin2(maxJobs, xalProperListLen(jobs));
    const pids = xalStSpawnLeanWorkers(self(), leanBin, tmpDir, threads, usePre, nw, null);
    const live0 = xalStInitLive(pids, new Map());
    const [rem, pend, active] = xalStDispatchInit(pids, jobs, 0n, new Map());
    return xalStPoolLoop(rem, pend, nw, new Map(), active, live0);
  }
}

/** Gathers all `(key path)` Lean execution jobs from prepared self-test suites tagged `'run`. */
export function xalStCollectJobs(preps: unknown, acc: unknown): unknown {
  if ((preps === null)) {
    return reverse(acc);
  } else {
    const p = head(preps);
    if (al_eq(al_at(p, 0n), sym("run"))) {
      return xalStCollectJobs(tail(preps), xalRevAppend(al_at(p, 1n), acc));
    } else {
      return xalStCollectJobs(tail(preps), acc);
    }
  }
}

/**
 * Places handwritten kernel checks under the same arbitrary interpretation as the extracted program; a local
 * coercion lets them write UTF-8 string literals `.str "abc"` for the byte lists the model carries.
 */
// local
function xalStLeanModelScope(modName: string): string {
  return ("\nset_option linter.unusedSectionVars false\n" + "local instance : Coe String (List UInt8) := ⟨" + modName + ".aUtf8⟩\n" + "variable [" + modName + ".AValModel]\n" + "local macro \"model_decide\" : tactic =>\n" + "  `(tactic| first | rfl | decide +kernel | (apply of_decide_eq_true; with_unfolding_all rfl))\n");
}

/** Prepares the core live-kernel self-test covering maps, pure-Int companions, mutual recursion, and algebraic laws. */
/** @caps !fs */
export function xalStPrepLive(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = ("(defun env-put (env k v) (if (symbolp k) (map-put env k v) env))\n" + "(defun env-get (env k) (if (symbolp k) (map-get env k) nil))\n" + "(defun poly-factored (a b c) (* a (+ b c)))\n" + "(defun poly-expanded (a b c) (+ (* a b) (* a c)))\n" + "(defun list-rev-acc (xs acc)\n" + "  (if (null xs) acc (list-rev-acc (cdr xs) (cons (car xs) acc))))\n" + "(defun list-rev (xs) (list-rev-acc xs nil))\n" + "(defun even-p (n) (if (<= n 0) t (odd-p (- n 1))))\n" + "(defun odd-p (n) (if (<= n 0) nil (even-p (- n 1))))\n" + "(bidi-law mul-distrib (x y z) (* x (+ y z)) (+ (* x y) (* x z)))\n" + "(law sub-add-cancel (x y) (- (+ x y) y) x)\n" + "(law car-cons (a b) (car (cons a b)) a)\n" + "(law cdr-cons (a b) (cdr (cons a b)) b)\n" + "(law append-nil-l (xs) (append nil xs) xs)\n" + "(law if-true (a b) (if t a b) a)\n");
    const pres = xalParseLisp(src);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, dcnt, lcnt] = xalTranslateProgramOpts(tail(pres), "SelfTest", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const lpath = (tmpDir + "/live.lean");
        const extraChecks = ("\n-- Live kernel theorem checks on extracted defs\n" + "theorem st_poly_eq (a b c : Int) : SelfTest.poly_expanded_int a b c = SelfTest.poly_factored_int a b c := by\n" + "  simp [SelfTest.poly_expanded_int, SelfTest.poly_factored_int, Int.mul_add]\n" + "theorem st_env_same (env v : SelfTest.AVal) (s : String) : SelfTest.env_get (SelfTest.env_put env (.sym s) v) (.sym s) = v := by\n" + "  cases env <;> simp [SelfTest.env_get, SelfTest.env_put]\n" + "theorem st_even_4 : SelfTest.even_p 10 (.int 4) = SelfTest.aTrue := by rfl\n" + "theorem st_rev_123 : SelfTest.list_rev 10 (SelfTest.aList [.int 1, .int 2, .int 3]) = SelfTest.aList [.int 3, .int 2, .int 1] := by rfl\n" + "#print axioms SelfTest.law_mul_distrib\n" + "#print axioms SelfTest.law_sub_add_cancel\n" + "#print axioms SelfTest.law_car_cons\n" + "#print axioms st_poly_eq\n" + "#print axioms st_env_same\n");
        const fullLean = (leanCode + xalStLeanModelScope("SelfTest") + extraChecks);
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
        writeFile(lpath, fullLean);
        return [sym("run"), [["live", lpath]], [lpath, dcnt, lcnt, noSorrySrc]];
      }
    }
  }
}

/** Evaluates the Lean kernel output of the core live self-test and reports zero-sorry verification status. */
/** @caps (!io !exec) */
export function xalStFinishLive(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("live-lean4-kernel");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("live-lean4-kernel", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const lcnt = al_at(st, 2n);
    const noSorrySrc = al_at(st, 3n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "live", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const pass = ((rc === 0n) ? (al_truthy(noSorrySrc) ? noSorryAx : null) : null);
    return xalStReport(
      "live-lean4-kernel",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 defuns=" + al_str(dcnt) + " lean_lines=" + al_str(lcnt) + " bin=" + leanBin)
          : ("rc=" + al_str(rc) + " err=" + err + " out=" + out)
      )
    );
  }
}

/** Prepares the typed self-test covering structs, `fdiv`/`fmod`, fixnum wrapping, UTF-8 indexing, and map equality. */
/** @caps !fs */
export function xalStPrepTyped(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = ("(defstruct tseg (a tfpt) (b tfpt))\n" + "(defstruct tfpt (x f64) (y f64))\n" + "(defstruct tpoint (x i64) (y i64))\n" + "(defstruct tbox (val i64))\n" + "(struct tpair (fst i64) (snd i64))\n" + "(def nested-keys ()\n" + "  (let* ((k (map 'a 1 'b 2)) (other (map 'b 2 'a 1))\n" + "         (m (map k 7)) (updated (put m other 8)))\n" + "    (list (get m other) (has m other) (len updated) (get updated k)\n" + "          (len (del m other)) (length (member other (list k)))\n" + "          (cdr (assoc other (list (cons k 7)))))))\n" + "(defun tadd ((x i64) (y i64)) -> i64 (+ x y))\n" + "(defun tdiv ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (/ a b))\n" + "(defun tmod ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (mod a b))\n" + "(defun safe-div ((a i64) (b i64)) -> i64 (if (= b 0) 0 (/ a b)))\n" + "(defun tfxadd ((x i64) (y i64)) -> i64 (fx+ x y))\n" + "(defun tplet (x) (let ((x 1) (y x)) (+ x y)))\n" + "(defun tfpt-swap ((p tfpt)) -> tfpt (make-tfpt (tfpt-y p) (tfpt-x p)))\n" + "(defun tclamp ((x i64) (lo i64) (hi i64)) -> i64 (if (< x lo) lo (if (> x hi) hi x)))\n" + "(defun tin-range ((x i64) (lo i64) (hi i64)) -> bool (and (<= lo x) (<= x hi)))\n" + "(defun-local tpt-sum ((p tpoint)) -> i64 (tadd (tpoint-x p) (tpoint-y p)))\n" + "(def tpair-sum ((p tpair)) -> i64 (tadd (tpair-fst p) (tpair-snd p)))\n" + "(def- short-demo (s xs)\n" + "  (bind (a b) (values (len s) (byte s 0))\n" + "    (let* ((m0 (map \"k\" a))\n" + "           (m1 (put m0 \"b\" b))\n" + "           (m2 (del m1 \"b\"))\n" + "           (s1 (cat (sub s 0 2) (str (+ a (int 3))))))\n" + "      (if (has m2 \"k\")\n" + "        (list (get m2 \"k\") (at xs 0) (sym s1) (len (map)) (put xs 0 99))\n" + "        nil))))\n");
    const pres = xalParseLisp(src);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, dcnt, lcnt] = xalTranslateProgramOpts(tail(pres), "TypedTest", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const lpath = (tmpDir + "/typed.lean");
        const hasDoc = xalStrContainsP(leanCode, "/-- Alien type: (x : Int) -> (y : Int) -> Int -/");
        const hasStruct = xalStrContainsP(leanCode, "structure Tpoint where");
        const hasBox = xalStrContainsP(leanCode, "structure Tbox where");
        const hasPair = xalStrContainsP(leanCode, "structure Tpair where");
        const extraChecks = ("\n-- Typed native Lean 4 kernel checks\n" + "example : TypedTest.Tpoint := { x := 3, y := 4 }\n" + "example : TypedTest.Tbox := { val := 42 }\n" + "example : TypedTest.Tpair := { fst := 1, snd := 2 }\n" + "theorem st_tadd_comm (x y : Int) : TypedTest.tadd_typed x y = TypedTest.tadd_typed y x := by\n" + "  simp [TypedTest.tadd_typed]; omega\n" + "theorem st_tclamp_bounds (x lo hi : Int) (h : lo <= hi) :\n" + "    lo <= TypedTest.tclamp_typed x lo hi ∧ TypedTest.tclamp_typed x lo hi <= hi := by\n" + "  simp [TypedTest.tclamp_typed]; split <;> (try split) <;> omega\n" + "theorem st_tin_range (x lo hi : Int) : TypedTest.tin_range_typed x lo hi = true <-> (lo <= x ∧ x <= hi) := by\n" + "  simp [TypedTest.tin_range_typed]\n" + "theorem st_tpoint_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n" + "    TypedTest.tpt_sum (TypedTest.make_tpoint (.int a) (.int b)) = .int (a + b) := by\n" + "  have h1 : -9223372036854775808 ≤ a := by omega\n" + "  have h2 : a ≤ 9223372036854775807 := by omega\n" + "  have h3 : -9223372036854775808 ≤ b := by omega\n" + "  have h4 : b ≤ 9223372036854775807 := by omega\n" + "  simp [TypedTest.tpt_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n" + "theorem st_tpair_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n" + "    TypedTest.tpair_sum (TypedTest.make_tpair (.int a) (.int b)) = .int (a + b) := by\n" + "  have h1 : -9223372036854775808 ≤ a := by omega\n" + "  have h2 : a ≤ 9223372036854775807 := by omega\n" + "  have h3 : -9223372036854775808 ≤ b := by omega\n" + "  have h4 : b ≤ 9223372036854775807 := by omega\n" + "  simp [TypedTest.tpair_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n" + "theorem st_short_demo :\n" + "    TypedTest.short_demo (.str \"ABC\") (.vec [.int 7]) =\n" + "      TypedTest.aList [.int 3, .int 7, .sym \"ab6\", .int 0, .vec [.int 99]] := by\n" + "  model_decide\n" + "theorem st_fdiv_neg : TypedTest.tdiv_typed 7 (-2) = -4 ∧ TypedTest.tmod_typed 7 (-2) = -1 := by model_decide\n" + "theorem st_safe_div : TypedTest.safe_div_typed 7 (-2) = -4 ∧ TypedTest.safe_div_typed 7 0 = 0 := by model_decide\n" + "theorem st_div0_err : TypedTest.aDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aMod (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxMod (.int 7) (.int 0) = .err \"div0\" := by model_decide\n" + "theorem st_i64vec_disjoint : TypedTest.aI64VecP (.vec [.str \"a\"]) = .nil ∧ TypedTest.aVecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = .nil ∧ TypedTest.aI64VecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = TypedTest.aTrue := by model_decide\n" + "theorem st_neg_idx_set : TypedTest.aVecSet (.vec [.int 1, .int 2]) (.int (-1)) (.int 9) = .vec [.int 1, .int 9] ∧ TypedTest.aI64VecRef (TypedTest.aI64VecSet (TypedTest.aI64VecMake (.int 3) (.int 1)) (.int (-1)) (.int 7)) (.int (-1)) = .int 7 := by model_decide\n" + "theorem st_i64vec_sum_exact : TypedTest.aI64VecSum (TypedTest.aI64VecFromList (TypedTest.aList [.int 1152921504606846975, .int 1])) = .int 1152921504606846976 := by model_decide\n" + "open TypedTest in\n" + "theorem st_f32_int_single_round :\n" + "    aValToF32Bits (.int 9007199791611904) = 1509949440 ∧\n" + "    aValToF32Bits (.int (-9007199791611905)) = 3657433089 ∧\n" + "    aPut (aF32VecMake (.int 1) (.int 0)) (.int 0) (.int 9007199791611905) = .f32vec [1509949441] := by model_decide\n" + "theorem st_utf8_bytes : TypedTest.aLen (.str \"\\u00e9\") = .int 2 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 0) = .int 195 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 1) = .int 169 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int (-1)) = .int 169 ∧ TypedTest.aSubstring (.str \"\\u00e9a\") (.int 0) (.int 2) = .str \"\\u00e9\" := by model_decide\n" + "theorem st_eq_heap_err : TypedTest.aEq (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = .err \"eq-heap\" ∧ TypedTest.aEq (.int 1152921504606846976) (.int 1152921504606846976) = .err \"eq-bigint\" ∧ TypedTest.aEqual (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = TypedTest.aTrue := by simp\n" + "theorem st_map_eq_order : TypedTest.aEqual (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"a\") (.int 1)) (.sym \"b\") (.int 2)) (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"b\") (.int 2)) (.sym \"a\") (.int 1)) = TypedTest.aTrue := by simp\n" + "open TypedTest in\n" + "theorem st_extracted_nested_keys : nested_keys = aList [.int 7, aTrue, .int 1, .int 8, .int 0, .int 1, .int 7] := by simp [nested_keys]\n" + "#print axioms st_extracted_nested_keys\n" + "theorem st_fx_bigint_err : TypedTest.aFxAdd (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" ∧ TypedTest.aFxLt (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" := by model_decide\n" + "theorem st_fx_wrap : TypedTest.tfxadd_typed 1152921504606846975 1 = -1152921504606846976 := by model_decide\n" + "theorem st_plet_par : TypedTest.tplet_int 10 = 11 := by rfl\n" + "theorem st_at_str_byte : TypedTest.aAt (.str \"ABC\") (.int 0) = .int 65 ∧ TypedTest.aAt (.str \"ABC\") (.int (-1)) = .int 67 := by model_decide\n" + "theorem st_map_overwrite_len : TypedTest.aMapLen (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.str \"k\") (.int 1)) (.str \"k\") (.int 2)) = .int 1 := by model_decide\n" + "#print axioms st_tadd_comm\n" + "#print axioms st_tclamp_bounds\n" + "#print axioms st_tpoint_sum\n" + "#print axioms st_tpair_sum\n" + "#print axioms st_short_demo\n" + "#print axioms st_fdiv_neg\n" + "#print axioms st_safe_div\n" + "#print axioms st_div0_err\n" + "#print axioms st_i64vec_disjoint\n" + "#print axioms st_neg_idx_set\n" + "#print axioms st_i64vec_sum_exact\n" + "#print axioms st_f32_int_single_round\n" + "#print axioms st_utf8_bytes\n" + "#print axioms st_eq_heap_err\n" + "#print axioms st_map_eq_order\n" + "#print axioms st_fx_bigint_err\n" + "#print axioms st_fx_wrap\n" + "#print axioms st_plet_par\n" + "#print axioms st_at_str_byte\n" + "#print axioms st_map_overwrite_len\n");
        const fullLean = (leanCode + xalStLeanModelScope("TypedTest") + extraChecks);
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
        writeFile(lpath, fullLean);
        return [
          sym("run"),
          [["typed", lpath]],
          [lpath, dcnt, lcnt, hasDoc, hasStruct, hasBox, hasPair, noSorrySrc]
        ];
      }
    }
  }
}

/** Verifies Lean kernel acceptance, emitted doc/structure signatures, and zero-sorry status for the typed suite. */
/** @caps (!io !exec) */
export function xalStFinishTyped(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("typed-lean4-kernel");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("typed-lean4-kernel", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const lcnt = al_at(st, 2n);
    const hasDoc = al_at(st, 3n);
    const hasStruct = al_at(st, 4n);
    const hasBox = al_at(st, 5n);
    const hasPair = al_at(st, 6n);
    const noSorrySrc = al_at(st, 7n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "typed", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const pass = (
      (rc === 0n)
        ? (
          al_truthy(hasDoc)
            ? (
              al_truthy(hasStruct)
                ? (
                  al_truthy(hasBox)
                    ? (al_truthy(hasPair) ? (al_truthy(noSorrySrc) ? noSorryAx : null) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xalStReport(
      "typed-lean4-kernel",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 typed_defuns=" + al_str(dcnt) + " lean_lines=" + al_str(lcnt))
          : ("rc=" + al_str(rc) + " has_doc=" + (al_truthy(hasDoc) ? "t" : "nil") + " has_struct=" + (al_truthy(hasStruct) ? "t" : "nil") + " has_box=" + (al_truthy(hasBox) ? "t" : "nil") + " has_pair=" + (al_truthy(hasPair) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/** Prepares the contract auto-proof self-test covering 11 `requires`/`ensures` theorems over ints, lists, and `i64-vec`. */
/** @caps !fs */
export function xalStPrepContracts(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = ("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n" + "  (requires (<= lo hi))\n" + "  (ensures (and (>= result lo) (<= result hi)))\n" + "  (if (< x lo) lo (if (> x hi) hi x)))\n" + "(def abs-val ((x i64)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (< x 0) (- 0 x) x))\n" + "(def max2 ((a i64) (b i64)) -> i64\n" + "  (ensures (and (>= result a) (>= result b)))\n" + "  (if (>= a b) a b))\n" + "(def half-nonneg ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (ensures (>= result 0))\n" + "  (/ n 2))\n" + "(def plet-contract ((x i64)) -> i64\n" + "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n" + "  (let ((x 1) (y x)) (+ x y)))\n" + "(def sum-pos ((v i64-vec)) -> i64\n" + "  (ensures (>= (i64-vec-len v) 0))\n" + "  (i64-vec-sum v))\n" + "(def make-len ((n i64)) -> i64\n" + "  (requires (and (>= n 0) (<= n 33554432)))\n" + "  (ensures (= result n))\n" + "  (i64-vec-len (i64-vec-make n 7)))\n" + "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n" + "  (requires (and (>= i 0) (< i (i64-vec-len v))))\n" + "  (ensures (= result (i64-vec-len v)))\n" + "  (i64-vec-len (i64-vec-set v i x)))\n" + "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n" + "  (requires (> (i64-vec-len v) 0))\n" + "  (ensures (= result x))\n" + "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n" + "(def list-nonneg ((xs (list i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (length xs))\n" + "(def list-empty-len ((xs (list i64))) -> i64\n" + "  (requires (null xs))\n" + "  (ensures (= result 0))\n" + "  (len xs))\n" + "(def vec-smoke ((xs i64-vec) (_fv f64-vec)) -> i64\n" + "  (+ (i64-vec-len xs) (i64-vec-sum xs)))\n" + "(def vec-ops-smoke ()\n" + "  (let* ((v0 (i64-vec-make 3 9223372036854775807))\n" + "         (v1 (i64-vec-set v0 1 -9223372036854775808))\n" + "         (v2 (i64-vec-from-list '(1 -9223372036854775808 9223372036854775807))))\n" + "    (list (i64-vecp v1) (i64-vec-ref v1 1) (i64-vec-sum v2))))\n");
    const pres = xalParseLisp(src);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, dcnt, lcnt] = xalTranslateProgramOpts(tail(pres), "ContractsTest", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const lpath = (tmpDir + "/contracts.lean");
        const hasClamp = xalStrContainsP(leanCode, "theorem clamp_spec");
        const hasAbs = xalStrContainsP(leanCode, "theorem abs_val_spec");
        const hasMax2 = xalStrContainsP(leanCode, "theorem max2_spec");
        const hasHalf = xalStrContainsP(leanCode, "theorem half_nonneg_spec");
        const hasPlet = xalStrContainsP(leanCode, "theorem plet_contract_spec");
        const hasSumpos = xalStrContainsP(leanCode, "theorem sum_pos_spec");
        const hasMakelen = xalStrContainsP(leanCode, "theorem make_len_spec");
        const hasSetlen = xalStrContainsP(leanCode, "theorem set_len_spec");
        const hasRefset = xalStrContainsP(leanCode, "theorem ref_set_same_spec");
        const hasListnn = xalStrContainsP(leanCode, "theorem list_nonneg_spec");
        const hasListemp = xalStrContainsP(leanCode, "theorem list_empty_len_spec");
        const hasAxioms = xalStrContainsP(leanCode, "#print axioms clamp_spec");
        const extraChecks = ("\n-- Contract auto-proof axiom verification\n" + "#print axioms ContractsTest.clamp_spec\n" + "#print axioms ContractsTest.abs_val_spec\n" + "#print axioms ContractsTest.max2_spec\n" + "#print axioms ContractsTest.half_nonneg_spec\n" + "#print axioms ContractsTest.plet_contract_spec\n" + "#print axioms ContractsTest.sum_pos_spec\n" + "#print axioms ContractsTest.make_len_spec\n" + "#print axioms ContractsTest.set_len_spec\n" + "#print axioms ContractsTest.ref_set_same_spec\n" + "#print axioms ContractsTest.list_nonneg_spec\n" + "#print axioms ContractsTest.list_empty_len_spec\n" + "theorem st_vec_smoke : ContractsTest.vec_smoke (ContractsTest.aI64VecFromList (ContractsTest.aList [.int 1, .int 2, .int 3])) (.f64vec []) = .int 9 := by rfl\n");
        const fullLean = (leanCode + xalStLeanModelScope("ContractsTest") + extraChecks);
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
        writeFile(lpath, fullLean);
        return [
          sym("run"),
          [["contracts", lpath]],
          [
            lpath,
            dcnt,
            lcnt,
            hasClamp,
            hasAbs,
            hasMax2,
            hasHalf,
            hasPlet,
            hasSumpos,
            hasMakelen,
            hasSetlen,
            hasRefset,
            hasListnn,
            hasListemp,
            hasAxioms,
            noSorrySrc
          ]
        ];
      }
    }
  }
}

/** Verifies all 11 auto-proved `_spec` theorems pass Lean with zero `sorryAx` and zero warnings. */
/** @caps (!io !exec) */
export function xalStFinishContracts(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("contracts-lean4-auto-proof");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("contracts-lean4-auto-proof", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const lcnt = al_at(st, 2n);
    const hasClamp = al_at(st, 3n);
    const hasAbs = al_at(st, 4n);
    const hasMax2 = al_at(st, 5n);
    const hasHalf = al_at(st, 6n);
    const hasPlet = al_at(st, 7n);
    const hasSumpos = al_at(st, 8n);
    const hasMakelen = al_at(st, 9n);
    const hasSetlen = al_at(st, 10n);
    const hasRefset = al_at(st, 11n);
    const hasListnn = al_at(st, 12n);
    const hasListemp = al_at(st, 13n);
    const hasAxioms = al_at(st, 14n);
    const noSorrySrc = al_at(st, 15n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "contracts", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const noWarn = xalStNoWarnP(out, err);
    const pass = (
      (rc === 0n)
        ? (
          al_truthy(hasClamp)
            ? (
              al_truthy(hasAbs)
                ? (
                  al_truthy(hasMax2)
                    ? (
                      al_truthy(hasHalf)
                        ? (
                          al_truthy(hasPlet)
                            ? (
                              al_truthy(hasSumpos)
                                ? (
                                  al_truthy(hasMakelen)
                                    ? (
                                      al_truthy(hasSetlen)
                                        ? (
                                          al_truthy(hasRefset)
                                            ? (
                                              al_truthy(hasListnn)
                                                ? (
                                                  al_truthy(hasListemp)
                                                    ? (
                                                      al_truthy(hasAxioms)
                                                        ? (al_truthy(noSorrySrc) ? (al_truthy(noSorryAx) ? noWarn : null) : null)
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
            )
            : null
        )
        : null
    );
    return xalStReport(
      "contracts-lean4-auto-proof",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 theorems=11 defuns=" + al_str(dcnt) + " lean_lines=" + al_str(lcnt))
          : ("rc=" + al_str(rc) + " clamp=" + (al_truthy(hasClamp) ? "t" : "nil") + " abs=" + (al_truthy(hasAbs) ? "t" : "nil") + " max2=" + (al_truthy(hasMax2) ? "t" : "nil") + " half=" + (al_truthy(hasHalf) ? "t" : "nil") + " plet=" + (al_truthy(hasPlet) ? "t" : "nil") + " sumpos=" + (al_truthy(hasSumpos) ? "t" : "nil") + " makelen=" + (al_truthy(hasMakelen) ? "t" : "nil") + " setlen=" + (al_truthy(hasSetlen) ? "t" : "nil") + " refset=" + (al_truthy(hasRefset) ? "t" : "nil") + " listnn=" + (al_truthy(hasListnn) ? "t" : "nil") + " listemp=" + (al_truthy(hasListemp) ? "t" : "nil") + " axioms=" + (al_truthy(hasAxioms) ? "t" : "nil") + " no_sorry=" + (al_truthy(noSorrySrc) ? "t" : "nil") + " no_warn=" + (al_truthy(noWarn) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/** Prepares the inductive ADT self-test verifying `Expr` emission, structural recursion, `t`/`else` wildcards, and `_spec`. */
/** @caps !fs */
export function xalStPrepAdt(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = ("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n" + "(def eval-expr ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Lit n) n)\n" + "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n" + "(def size-expr ((e Expr)) -> i64\n" + "  (ensures (>= result 1))\n" + "  (match e\n" + "    ((Lit _) 1)\n" + "    ((Add a b) (+ 1 (+ (size-expr a) (size-expr b))))))\n" + "(def is-lit ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Lit _) 1)\n" + "    (t 0)))\n" + "(def is-add ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Add _ _) 1)\n" + "    (else 0)))\n" + "(def sample-expr () -> Expr\n" + "  (Add (Lit 2) (Lit 3)))\n");
    const pres = xalParseLisp(src);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, dcnt, lcnt] = xalTranslateProgramOpts(tail(pres), "AdtTest", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const lpath = (tmpDir + "/adt.lean");
        const hasInd = xalStrContainsP(leanCode, "inductive Expr");
        const hasEval = xalStrContainsP(leanCode, "def eval_expr_typed");
        const hasSpec = xalStrContainsP(leanCode, "theorem size_expr_spec");
        const extraChecks = ("\n-- Live ADT inductive + structural induction kernel checks\n" + "theorem st_eval_expr_typed : AdtTest.eval_expr_typed AdtTest.sample_expr_typed = 5 := by rfl\n" + "theorem st_eval_expr_aval : AdtTest.eval_expr 10 AdtTest.sample_expr = .int 5 := by rfl\n" + "theorem st_size_expr_typed : AdtTest.size_expr_typed (.add (.lit 1) (.add (.lit 2) (.lit 3))) = 5 := by rfl\n" + "theorem st_wild_t : AdtTest.is_lit_typed AdtTest.sample_expr_typed = 0 ∧ AdtTest.is_lit AdtTest.sample_expr = .int 0 := by model_decide\n" + "theorem st_wild_else : AdtTest.is_add_typed (.lit 9) = 0 ∧ AdtTest.is_add (.vec [.err \"__data_4:expr:lit\", .int 9]) = .int 0 := by model_decide\n" + "#print axioms AdtTest.size_expr_spec\n" + "#print axioms st_eval_expr_typed\n" + "#print axioms st_eval_expr_aval\n" + "#print axioms st_wild_t\n" + "#print axioms st_wild_else\n");
        const fullLean = (leanCode + xalStLeanModelScope("AdtTest") + extraChecks);
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
        writeFile(lpath, fullLean);
        return [sym("run"), [["adt", lpath]], [lpath, dcnt, lcnt, hasInd, hasEval, hasSpec, noSorrySrc]];
      }
    }
  }
}

/** Verifies Lean kernel acceptance and zero-sorry proofs for the inductive ADT self-test. */
/** @caps (!io !exec) */
export function xalStFinishAdt(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("adt-inductive-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("adt-inductive-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const lcnt = al_at(st, 2n);
    const hasInd = al_at(st, 3n);
    const hasEval = al_at(st, 4n);
    const hasSpec = al_at(st, 5n);
    const noSorrySrc = al_at(st, 6n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "adt", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const pass = (
      (rc === 0n)
        ? (
          al_truthy(hasInd)
            ? (
              al_truthy(hasEval)
                ? (al_truthy(hasSpec) ? (al_truthy(noSorrySrc) ? noSorryAx : null) : null)
                : null
            )
            : null
        )
        : null
    );
    return xalStReport(
      "adt-inductive-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 inductive=Expr defuns=" + al_str(dcnt) + " lean_lines=" + al_str(lcnt))
          : ("rc=" + al_str(rc) + " ind=" + (al_truthy(hasInd) ? "t" : "nil") + " eval=" + (al_truthy(hasEval) ? "t" : "nil") + " spec=" + (al_truthy(hasSpec) ? "t" : "nil") + " no_sorry=" + (al_truthy(noSorrySrc) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/** Prepares the `decreases` self-test with valid `termination_by`/`fun_induction` proofs plus a non-terminating negative. */
/** @caps !fs */
export function xalStPrepDecreases(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = ("(def sum-to ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (ensures (>= result 0))\n" + "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n" + "(def double-down ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (ensures (= result (* 2 n)))\n" + "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n" + "(def fact ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (ensures (>= result 1))\n" + "  (if (<= n 0) 1 (* n (fact (- n 1)))))\n");
    const buggySrc = ("(def buggy-rec ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (ensures (>= result 0))\n" + "  (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))\n");
    const pres = xalParseLisp(src);
    const bpres = xalParseLisp(buggySrc);
    if (((head(pres) === null) || (head(bpres) === null))) {
      return [sym("done"), null, ((head(pres) === null) ? tail(pres) : tail(bpres))];
    } else {
      const [ok, leanCode, dcnt, lcnt] = xalTranslateProgramOpts(tail(pres), "DecTest", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const [bok, bleanCode, _bdc, _blc] = xalTranslateProgramOpts(tail(bpres), "BuggyTest", usePre);
        if ((bok === null)) {
          return [sym("done"), null, bleanCode];
        } else {
          const lpath = (tmpDir + "/decreases.lean");
          const bpath = (tmpDir + "/decreases_invalid.lean");
          const hasTerm = xalStrContainsP(leanCode, "termination_by");
          const hasSum = xalStrContainsP(leanCode, "theorem sum_to_spec");
          const hasDbl = xalStrContainsP(leanCode, "theorem double_down_spec");
          const hasFact = xalStrContainsP(leanCode, "theorem fact_spec");
          const extraChecks = ("\n-- Live recursive termination_by + fun_induction kernel checks\n" + "theorem st_sum_to_5 : DecTest.sum_to_typed 5 = 15 := by simp [DecTest.sum_to_typed]\n" + "theorem st_double_down_4 : DecTest.double_down_typed 4 = 8 := by simp [DecTest.double_down_typed]\n" + "theorem st_fact_5 : DecTest.fact_typed 5 = 120 := by simp [DecTest.fact_typed]\n" + "#print axioms DecTest.sum_to_spec\n" + "#print axioms DecTest.double_down_spec\n" + "#print axioms DecTest.fact_spec\n");
          const fullLean = (leanCode + xalStLeanModelScope("DecTest") + extraChecks);
          const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
          writeFile(lpath, fullLean);
          writeFile(bpath, bleanCode);
          return [
            sym("run"),
            [["decreases", lpath], ["decreases_invalid", bpath]],
            [lpath, bpath, dcnt, lcnt, hasTerm, hasSum, hasDbl, hasFact, noSorrySrc]
          ];
        }
      }
    }
  }
}

/** Verifies that valid `decreases` proofs pass Lean and that the non-terminating negative is rejected by the kernel. */
/** @caps (!io !exec) */
export function xalStFinishDecreases(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("recursive-decreases-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("recursive-decreases-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const bpath = al_at(st, 1n);
    const dcnt = al_at(st, 2n);
    const lcnt = al_at(st, 3n);
    const hasTerm = al_at(st, 4n);
    const hasSum = al_at(st, 5n);
    const hasDbl = al_at(st, 6n);
    const hasFact = al_at(st, 7n);
    const noSorrySrc = al_at(st, 8n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "decreases", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const bex = xalStGetLeanRes(leanBin, tmpDir, resMap, "decreases_invalid", bpath, usePre);
    const brc = nth(0n, bex);
    const bdiag = (nth(1n, bex) + "\n" + nth(2n, bex));
    const buggyRejected = (
      (brc === 1n)
        ? (
          al_truthy(xalStrContainsP(bdiag, "could not synthesize default value for parameter '_h_req0'"))
            ? al_bool((!(xalStErrLines(bdiag) === null)))
            : null
        )
        : null
    );
    const noSorryAx = xalStNoSorryAxP(out, err);
    const pass = (
      (rc === 0n)
        ? (
          al_truthy(hasTerm)
            ? (
              al_truthy(hasSum)
                ? (
                  al_truthy(hasDbl)
                    ? (
                      al_truthy(hasFact)
                        ? (al_truthy(noSorrySrc) ? (al_truthy(noSorryAx) ? buggyRejected : null) : null)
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
    return xalStReport(
      "recursive-decreases-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 theorems=3 buggy_rejected=t defuns=" + al_str(dcnt) + " lean_lines=" + al_str(lcnt))
          : ("rc=" + al_str(rc) + " brc=" + al_str(brc) + " term=" + (al_truthy(hasTerm) ? "t" : "nil") + " sum=" + (al_truthy(hasSum) ? "t" : "nil") + " dbl=" + (al_truthy(hasDbl) ? "t" : "nil") + " fact=" + (al_truthy(hasFact) ? "t" : "nil") + " no_sorry=" + (al_truthy(noSorrySrc) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/** Build the positive hardening fixture used for both unboxed and AVal kernel checks. */
// local
function xalStHardeningPositiveSrc(): string {
  return ("(data Option (NoneV) (SomeV (x i64)))\n" + "(def unwrap-or ((o Option) (d i64)) -> i64\n" + "  (match o (NoneV d) ((SomeV v) v)))\n" + "(def nonrec-inc ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (ensures (>= result 1))\n" + "  (+ n 1))\n" + "(def call-nonrec ((x i64)) -> i64\n" + "  (if (>= x 0) (nonrec-inc x) 0))\n" + "(def mb ((x i64)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (match (< x 1) (nil 0) (t 1)))\n" + "(def mb-aval (b)\n" + "  (match b (t 1) (_ 0)))\n" + "(def match-or ((x i64)) -> i64\n" + "  (ensures (or (= result 10) (= result 0)))\n" + "  (match x ((or 1 2) 10) (_ 0)))\n" + "(def match-or-nested (p)\n" + "  (match p ((cons (or 1 2) y) y) (_ 0)))\n" + "(def hy-temp ((__xal_m i64)) -> i64\n" + "  (match __xal_m (1 (+ __xal_m 10)) (_ __xal_m)))\n" + "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n" + "(def cond-else ((else bool)) -> i64\n" + "  (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n" + "(data WrapE (WrapElse (item i64)))\n" + "(def else-pat ((w WrapE)) -> i64\n" + "  (let ((else 1)) (match w ((WrapElse else) else))))\n" + "(def else-pat-id ((n i64)) -> i64\n" + "  (ensures (= result n)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n" + "(def else-top ((n i64)) -> i64\n" + "  (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n" + "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n" + "(data Wr10 (Wr10c (w W10)))\n" + "(def or-nested-bind ((v Wr10)) -> i64\n" + "  (let ((x 1)) (match v ((Wr10c (or (A10 x) (B10 x))) x) (_ 0))))\n" + "(def or-direct-bind ((w W10)) -> i64\n" + "  (let ((x 1)) (match w ((or (A10 x) (B10 x)) x) (C10 0))))\n" + "(def guarded-or-disjoint ((e W10)) -> i64\n" + "  (match e ((or (A10 x) (B10 x)) :when (> x 0) x) (_ 0)))\n" + "(def hy-local ((x-y i64)) -> i64\n" + "  (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n" + "(def hy-contract ((a-b i64)) -> i64\n" + "  (ensures (let ((a_b 16)) (= result a-b))) a-b)\n" + "(def f-kw ((noncomputable i64) (exists i64) (forall i64)) -> i64\n" + "  (ensures (= result (+ noncomputable (+ exists forall))))\n" + "  (+ noncomputable (+ exists forall)))\n" + "(def res-inc ((result i64)) -> i64\n" + "  (requires (>= result 0))\n" + "  (ensures (>= result 1))\n" + "  (+ result 1))\n" + "(def proc-item ((x i64)) -> i64\n" + "  (requires (>= x 0))\n" + "  (ensures (>= result 1))\n" + "  (+ x 1))\n" + "(def call-proc-item ((x i64)) -> i64\n" + "  (if (>= x 0) (proc-item x) 1))\n" + "(def ok-i32-quoted () -> i64\n" + "  (ensures (= result 3)) (i32-vec-len (i32-vec-from-list '(1 2 3))))\n" + "(def ok-u8-quoted () -> i64\n" + "  (ensures (= result 2)) (u8-vec-len (u8-vec-from-list '(7 255))))\n");
}

/** Build the rejected hardening fixtures for contract, vector, shadowing, and naming checks. */
// local
function xalStHardeningNegativeSrcs(): readonly string[] {
  return [
    "(defun bad-ens (x) (ensures (= result x)) x)",
    "(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
    "(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
    "(def bad-req-untyped (x) (requires (> x 0)) x)",
    "(def bad-bool-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
    "(def bad-bool-eqt ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
    "(def bad-bool-eqt2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-g ((x bool)) -> i64 (bad-bool-eqt2 x))",
    "(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
    "(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
    "(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
    "(def bad-bool-and ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
    "(def bad-bool-or ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
    "(struct bcfg (flag bool)) (def bad-bool-structeq ((a bcfg) (b bcfg)) -> bool (ensures (not result)) (equal a b))",
    "(def need-pos ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (>= result 1)) (+ x 1)) (def bad-untyped-caller () (need-pos -5))",
    "(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
    "(def mod0 ((x i64)) -> i64 (mod x 0))",
    "(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
    "(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
    "(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
    "(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
    "(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
    "(def bad-order ((s str)) -> str (requires (<= s s)) s)",
    "(def bad-measure ((s str)) -> str (decreases s) s)",
    "(data bad-data (cons (a i64) (b i64)))",
    "(def bad-truth (t) t)",
    "(def bad-default () (cond (else 0)))",
    "(def + ((x i64) (y i64)) -> i64 x)",
    "(def local-call (+ x) (+ x 1))",
    "(def local-let (x) (let ((+ x)) (+ x 1)))",
    "(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
    "(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
    "(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
    "(defstruct My-Pt (x i64)) (defstruct My_Pt (y i64))",
    "(data Option (NoneV) (SomeV (x i64))) (data Option-Val (Ov))",
    "(data Foo (Var-A)) (data Bar (Var_A))",
    "(defun my-fn (x) x) (defun my_fn (y) y)",
    "(defun dup-p (a-b a_b) (+ a-b a_b))",
    "(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
    "(defun match-san-dup (e) (match e ((cons a-b a_b) a-b) (_ 0)))",
    "(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
    "(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
    "(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
    "(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
    "(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
    "(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
    "(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
    "(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
    "(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
    "(def bad-iv-list () (i64-vec-from-list '(-9223372036854775809)))",
    "(def bad-iv-quoted () (i64-vec-from-list '((+ 1 2))))",
    "(def bad-i32-quoted () -> i64 (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '((+ 1 2)))))",
    "(def bad-u8-quoted () -> i64 (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '((+ 1 2)))))",
    "(def bad-f32-quoted () -> i64 (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '((+ 1 2)))))",
    "(def bad-i32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '(x))))",
    "(def bad-u8-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '(x))))",
    "(def bad-f32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '(x))))",
    "(def proc-wait ((x i64)) -> i64 x) (def use-pw () -> i64 (proc-wait 1))",
    "(def use-pr ((h i64)) (proc-read-line h))",
    "(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
    "(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
    "(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
    "(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
    "(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
    "(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
    "(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
    "(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
    "(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
    "(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
    "(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
    "(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
    "(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
    "(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
    "(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
    "(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
    "(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
    "(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
    "(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
    "(def bad-parlet1b ((v i32-vec) (w i32-vec)) -> i64 (let ((v w) (m (i32-vec-len v))) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
    "(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
    "(def bad-parlet2b ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
    "(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
    "(def bad-parlet1-par ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (par-let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
    "(def bad-parlet-typed ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x str) n)) 0))",
    "(def bad-parlet-unknown ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x BogusTy) n)) 0))",
    "(def bad-parlet-dup ((n i64)) -> i64 (par-let ((x 1) (x 2)) x))",
    "(def bad-let-dup ((n i64)) -> i64 (let ((x 1) (x 2)) x))",
    "(def bad-parlet-bogus-untyped () (par-let (((x BogusTy) 123)) (+ x 1)))",
    "(def bad-parlet-bang-i64 ((n i64)) -> i64 (par-let (((x !i64) n)) x))",
    "(def bad-parlet-bang-i64-c ((n i64)) -> i64 (ensures (= result 1)) (par-let (((y !i64) 1)) y))",
    "(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
    "(data Opt4 (None4) (Some4 (v i64))) (def bad-or-t2 ((x Opt4)) -> i64 (match x ((or None4 t) 1) ((Some4 v) v)))",
    "(data Opt5 (None5) (Some5 (v i64))) (def bad-or-else ((x Opt5)) -> i64 (match x ((or None5 else) 1)))",
    "(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
    "(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
    "(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((x 1)) (match v ((Wr8c (or (A8 x) (B8 y))) x) (_ 1))))",
    "(def bad-or-empty (p) (match p ((cons (or) y) y) (_ 0)))"
  ];
}

/** Prepares the hardening self-test rejecting unsafe contracts/vectors/shadowing/collisions and proving hygiene positives. */
/** @caps !fs */
export function xalStPrepHardening(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const rejectSrcs = xalStHardeningNegativeSrcs();
    const allRej = xalStAllRejectedP(rejectSrcs);
    const rejCnt = xalProperListLen(rejectSrcs);
    const goodSrc = xalStHardeningPositiveSrc();
    const pres = xalParseLisp(goodSrc);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, dcnt, _lcnt] = xalTranslateProgramOpts(tail(pres), "HardTest", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const lpath = (tmpDir + "/hardening.lean");
        const hasOpt = xalStrContainsP(leanCode, "inductive OptionVal");
        const hasBoolTrue = xalStrContainsP(leanCode, "| true => 1");
        const hasResBinder = xalStrContainsP(leanCode, "let __xal_result := res_inc_typed __xal_var_result");
        const extraChecks = ("\n-- Hardening F1/F2/F5/F6/F7 + W4 checks\n" + "theorem st_neg_vec_ref : HardTest.aVecRef (.vec [.int 10, .int 20]) (.int (-1)) = .int 20 ∧ HardTest.aVecRef (.vec [.int 10]) (.int (-2)) = .nil := by model_decide\n" + "theorem st_mb_true : HardTest.mb_typed 0 = 1 ∧ HardTest.mb_typed 5 = 0 := by model_decide\n" + "theorem st_mb_aval_strict : HardTest.mb_aval (.int 5) = .int 0 ∧ HardTest.mb_aval HardTest.aTrue = .int 1 := by model_decide\n" + "theorem st_match_or : HardTest.match_or_typed 1 = 10 ∧ HardTest.match_or_typed 2 = 10 ∧ HardTest.match_or_typed 3 = 0 ∧ HardTest.match_or (.int 2) = .int 10 ∧ HardTest.match_or (.int 3) = .int 0 := by model_decide\n" + "theorem st_match_or_nested : HardTest.match_or_nested (.pair (.int 2) (.int 42)) = .int 42 ∧ HardTest.match_or_nested (.pair (.int 9) (.int 42)) = .int 0 := by model_decide\n" + "theorem st_hy_temp : HardTest.hy_temp_typed 1 = 11 ∧ HardTest.hy_temp (.int 1) = .int 11 := by model_decide\n" + "theorem st_hy_local : HardTest.hy_local_typed 7 = 7 ∧ HardTest.hy_local (.int 7) = .int 7 ∧ HardTest.hy_local_int 7 = 7 := by model_decide\n" + "#print axioms HardTest.hy_contract_spec\n" + "#print axioms HardTest.string_identity_spec\n" + "theorem st_cond_else : HardTest.cond_else_typed false = 0 ∧ HardTest.cond_else .nil = .int 0 := by model_decide\n" + "theorem st_else_pat : HardTest.else_pat_typed (.wrapelse 99) = 99 ∧ HardTest.else_pat (.vec [.err \"__data_5:wrape:wrapelse\", .int 99]) = .int 99 := by model_decide\n" + "#print axioms HardTest.else_pat_id_spec\n" + "#print axioms HardTest.else_top_spec\n" + "theorem st_or_nested_bind : HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:a10\", .int 5]]) = .int 5 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:b10\", .int 6]]) = .int 6 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:c10\"]]) = .int 0 := by model_decide\n" + "theorem st_or_direct_bind : HardTest.or_direct_bind_typed (.a10 5) = 5 ∧ HardTest.or_direct_bind_typed (.b10 6) = 6 ∧ HardTest.or_direct_bind_typed .c10 = 0 := by model_decide\n" + "theorem st_guarded_or_disjoint : HardTest.guarded_or_disjoint_typed (.a10 5) = 5 ∧ HardTest.guarded_or_disjoint_typed (.b10 (-2)) = 0 ∧ HardTest.guarded_or_disjoint_typed (.b10 3) = 3 := by model_decide\n" + "#print axioms HardTest.cond_else_spec\n" + "#print axioms HardTest.nonrec_inc_spec\n" + "#print axioms HardTest.mb_spec\n" + "#print axioms HardTest.match_or_spec\n" + "#print axioms HardTest.f_kw_spec\n" + "#print axioms HardTest.res_inc_spec\n" + "#print axioms HardTest.proc_item_spec\n" + "#print axioms HardTest.ok_i32_quoted_spec\n" + "#print axioms HardTest.ok_u8_quoted_spec\n" + "theorem st_proc_item : HardTest.call_proc_item_typed 4 = 5 ∧ HardTest.call_proc_item_typed (-3) = 1 := by model_decide\n");
        const fullLean = (leanCode + xalStLeanModelScope("HardTest") + extraChecks);
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
        writeFile(lpath, fullLean);
        return [
          sym("run"),
          [["hardening", lpath]],
          [lpath, dcnt, allRej, rejCnt, hasOpt, hasBoolTrue, hasResBinder, noSorrySrc]
        ];
      }
    }
  }
}

/** Evaluates negative rejections and live Lean kernel proofs for the F1–F7/W4 hardening suite. */
/** @caps (!io !exec) */
export function xalStFinishHardening(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("hardening-f1-f7-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("hardening-f1-f7-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const allRej = al_at(st, 2n);
    const rejCnt = al_at(st, 3n);
    const hasOpt = al_at(st, 4n);
    const hasBoolTrue = al_at(st, 5n);
    const hasResBinder = al_at(st, 6n);
    const noSorrySrc = al_at(st, 7n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "hardening", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const pass = (
      al_truthy(allRej)
        ? (
          (rc === 0n)
            ? (
              al_truthy(hasOpt)
                ? (
                  al_truthy(hasBoolTrue)
                    ? (al_truthy(hasResBinder) ? (al_truthy(noSorrySrc) ? noSorryAx : null) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xalStReport(
      "hardening-f1-f7-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 rejected=" + al_str(rejCnt) + " defuns=" + al_str(dcnt))
          : ("rc=" + al_str(rc) + " rej=" + (al_truthy(allRej) ? "t" : "nil") + " opt=" + (al_truthy(hasOpt) ? "t" : "nil") + " btrue=" + (al_truthy(hasBoolTrue) ? "t" : "nil") + " resb=" + (al_truthy(hasResBinder) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/** Build the positive extraction fixture for module, generic, guard, and packed-vector parity. */
// local
function xalStSprint234PositiveSrc(): string {
  return ("(module math\n" + "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n" + "  (data (Option a) (None) (Some (val a)))\n" + "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n" + "  (struct (Box a) (val a))\n" + "  (def add-pos ((a i64 (> a 0)) (b i64 (> b 0))) -> (i64 (> result 0))\n" + "    (+ a b))\n" + "  (def box-id ((b (Box i64))) -> (Box i64)\n" + "    (make-Box (Box-val b)))\n" + "  (law add-zero (x) (+ x 0) x)\n" + "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n" + "(module app\n" + "  (import math :as m :only (add-pos))\n" + "  (export bumped)\n" + "  (def bumped ((x i64 (> x 0))) -> (i64 (>= result 2))\n" + "    (m/add-pos x 1)))\n" + "(import math)\n" + "(import app :only (bumped))\n" + "(def io-logger ((msg str)) -> i64 (!io !fs-ro)\n" + "  (print msg)\n" + "  0)\n" + "(def dyn-wrapper ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n" + "  (funcall f x))\n" + "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n" + "  (match o\n" + "    (None d)\n" + "    ((Some n) :when (> n 0) n)\n" + "    ((Some _) 0)))\n" + "(def nested-res ((flag bool) (x i64)) -> (Option (Box i64))\n" + "  (if flag (Some (make-Box x)) (None)))\n" + "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n" + "  (match x\n" + "    (v :when (> v 10) (* v 2))\n" + "    (v :when (> v 0) v)\n" + "    (_ 0)))\n" + "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n" + "  (match x\n" + "    ((or 1 2) :when (> x 0) (+ x 10))\n" + "    (_ 1)))\n" + "(def arena-uniq-demo ((xs !i64-vec) (ys !i32-vec) (zs !u8-vec)) -> (i64 (>= result 0))\n" + "  (requires (= (i64-vec-len xs) 2) (> (i64-vec-ref xs 0) 0) (> (i64-vec-ref xs 1) 0))\n" + "  (with-arena\n" + "    (let* ((a (i64-vec-ref xs 0))\n" + "           (b (i64-vec-ref xs 1))\n" + "           (d (+ (i32-vec-len ys) (u8-vec-len zs))))\n" + "      (+ (+ a b) d))))\n" + "(def str-len-ok ((s str)) -> (i64 (>= result 0)) (len s))\n" + "(def box-str-len ((b (Box str))) -> (i64 (>= result 0))\n" + "  (str-len-ok (Box-val b)))\n" + "(def packed-aval-smoke (dummy)\n" + "  (let* ((fv0 (f32-vec-make 2 3))\n" + "         (fv1 (f32-vec-set fv0 1 4))\n" + "         (iv0 (i32-vec-make 2 10))\n" + "         (iv1 (i32-vec-add iv0 (i32-vec-from-list (list 5 7))))\n" + "         (uv0 (u8-vec-from-list (list 10 65 20 65))))\n" + "    (list (f32-vec-len fv1) (i32-vec-sum iv1) (u8-vec-find uv0 65 0) (u8-vec-sum uv0))))\n" + "(def uniq-aval-smoke ((xs !vec) (m !map) (f !f32-vec) (i !i32-vec) (u !u8-vec) (iv !i64-vec) (fv !f64-vec))\n" + "  (with-arena\n" + "    (list (vecp xs) (mapp m) (f32-vecp f) (i32-vecp i) (u8-vecp u) (i64-vecp iv) (f64-vecp fv) (len fv))))\n" + "(def f64v-len-nn ((fv f64-vec)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (len fv))\n" + "(def caller-bumped ((n i64 (> n 0))) -> (i64 (>= result 2))\n" + "  (bumped n))\n" + "(struct Point (x i64) (y i64))\n" + "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0))\n" + "  (make-Point x 0))\n" + "(def list-ne ((xs list)) -> (list (not (null result)))\n" + "  (requires (not (null xs)))\n" + "  xs)\n" + "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n" + "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n" + "  (ensures (= result (i32-vec-len a)))\n" + "  (i32-vec-len (i32-vec-add a b)))\n" + "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n" + "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n" + "  (u8-vec-find v 65 s))\n" + "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n" + "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n" + "  (ensures (= result (f32-vec-len a)))\n" + "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n" + "(def req-pos ((x i64)) -> i64\n" + "  (requires (> x 0))\n" + "  (ensures (>= result 2))\n" + "  (+ x 1))\n" + "(def use-req-let ((a i64) (b i64)) -> i64\n" + "  (requires (and (> a 0) (> b 0)))\n" + "  (ensures (>= result 4))\n" + "  (let ((p (req-pos a)) (q (req-pos b)))\n" + "    (+ p q)))\n" + "(def use-req-contract ((a i64)) -> i64\n" + "  (ensures (= result (if (> a 0) (req-pos a) 1)))\n" + "  (if (> a 0) (req-pos a) 1))\n" + "(def par-let-shadow ((x i64) (y i64)) -> i64\n" + "  (ensures (= result (+ (+ x 10) (+ x y))))\n" + "  (par-let (((x i64) (+ x 10))\n" + "            (y (+ x y)))\n" + "    (+ x y)))\n" + "(def par-let-aval (x)\n" + "  (par-let ((x 10) (y x))\n" + "    (list x y)))\n");
}

/** Prepares the Sprint 2–4 parity self-test covering modules, capabilities, generics, `:when` guards, and packed vectors. */
/** @caps !fs */
export function xalStPrepSprint234(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const rejectSrcs = [
      "(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
      "(def bad-dyn-caller ((x i64)) -> i64 (dyn-eff x)) (def dyn-eff ((x i64)) -> i64 !dyn (print x) x)",
      "(def bad-pure ((x i64)) -> i64 !pure x)",
      "(def bad-cap ((x i64)) -> i64 !bogus x)",
      "(def bad-mix ((x i64)) -> i64 (!pure !io) x)",
      "(def bad-when ((x i64)) -> i64 (match x (_ :when (> x 0)) (_ 0)))",
      "(def bad-dup-when ((p)) (match p ((cons x x) :when (> x 0) x) (_ 0)))",
      "(module ../evil (defun f (x) x))",
      "(module a (export ghost) (defun x () 1))",
      "(module a (import a) (defun x () 1))",
      "(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
      "(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
      "(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
      "(module a (export f) (defun f () 1)) (def g () (a/f))",
      "(def bad-i32-oob ((v !i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 99))",
      "(def bad-u8-oob ((v !u8-vec)) -> i64 (u8-vec-ref v 0))",
      "(def bad-i32-add ((a !i32-vec) (b !i32-vec)) -> !i32-vec (i32-vec-add a b))",
      "(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
      "(def bad-u8-find ((v !u8-vec)) -> i64 (u8-vec-find v 65 -1))",
      "(def eff (x) !io (print x)) (def leak-fn () eff)",
      "(def leak-bi () sys-exec)",
      "(def eff (x) !io (print x)) (def leak-let () (let ((eff 1)) eff) eff)",
      "(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
      "(def eff (x) !io (print x)) (def leak-par2 () (par-let ((eff 1) (y eff)) y))",
      "(def bad-fut () (future 1))",
      "(def bad-frc (h) (force h))",
      "(def bad-futp (x) (futurep x))",
      "(def bad-pmv (f v) (pmap-vec f v))",
      "(def bad-pfold (f c i xs) (pfold f c i xs))",
      "(def leak-frc () force)",
      "(def leak-pmv () pmap-vec)"
    ];
    const allRej = xalStAllRejectedP(rejectSrcs);
    const rejCnt = xalProperListLen(rejectSrcs);
    const pureErrOk = (() => {
      const p1 = xalParseLisp("(def bad-pure ((x i64)) -> i64 !pure x)");
      const p2 = xalParseLisp("(def bad-mix ((x i64)) -> i64 (!pure !io) x)");
      return (
        al_truthy(head(p1))
          ? (
            al_truthy(head(p2))
              ? (() => {
                const [ok1, msg1, _dc1, _lc1] = xalTranslateProgram(tail(p1), "RejPure");
                const [ok2, msg2, _dc2, _lc2] = xalTranslateProgram(tail(p2), "RejMix");
                return (
                  (ok1 === null)
                    ? (
                      (ok2 === null)
                        ? (
                          al_truthy(xalStrContainsP(msg1, "!pure is removed"))
                            ? xalStrContainsP(msg2, "!pure is removed")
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
    })();
    const valLeakOk = (() => {
      const p1 = xalParseLisp("(def eff (x) !io (print x)) (def leak-fn () eff)");
      const p2 = xalParseLisp("(def leak-bi () sys-exec)");
      const p3 = xalParseLisp(("(def eff (x) !io (print x))" + " (def ok-q () 'eff)" + " (def ok-vl () (__xa_vec_lit eff sys-exec))" + " (def ok-c (k) (case k (eff 1) (sys-exec 2) (else 0)))" + " (def ok-p (sys-exec) sys-exec)" + " (def ok-l () (let ((eff 1)) eff))" + " (def ok-ls () (let* ((eff 1) (y eff)) y))" + " (def ok-b () (bind (eff) (values 1) eff))" + " (def ok-m (v) (match v ((cons eff _) eff) (_ 0)))"));
      return (
        al_truthy(head(p1))
          ? (
            al_truthy(head(p2))
              ? (
                al_truthy(head(p3))
                  ? (() => {
                    const r1 = xalVerifyPurityLoop(tail(p1));
                    const r2 = xalVerifyPurityLoop(tail(p2));
                    const r3 = xalVerifyPurityLoop(tail(p3));
                    return (
                      (head(r1) === null)
                        ? (
                          (head(r2) === null)
                            ? (
                              (!(head(r3) === null))
                                ? (
                                  al_truthy(xalStrContainsP(tail(r1), "effectful op/function cannot be used as value"))
                                    ? xalStrContainsP(tail(r2), "effectful op/function cannot be used as value")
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
          )
          : null
      );
    })();
    const goodSrc = xalStSprint234PositiveSrc();
    const pres = xalParseLisp(goodSrc);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, dcnt, lcnt] = xalTranslateProgramOpts(tail(pres), "Sprint234Test", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const lpath = (tmpDir + "/sprint234.lean");
        const skippedIo = al_bool((!(al_truthy(xalStrContainsP(leanCode, "io_logger")))));
        const skippedDyn = al_bool((!(al_truthy(xalStrContainsP(leanCode, "dyn_wrapper")))));
        const hasGenOpt = xalStrContainsP(leanCode, "inductive MathOption (a : Type)");
        const hasGenRes = xalStrContainsP(leanCode, "inductive MathResult (o : Type) (e : Type)");
        const hasGenBox = xalStrContainsP(leanCode, "structure MathBox (a : Type)");
        const hasAddSpec = xalStrContainsP(leanCode, "theorem math_add_pos_spec");
        const hasBumpSpec = xalStrContainsP(leanCode, "theorem app_bumped_spec");
        const hasOptSpec = xalStrContainsP(leanCode, "theorem opt_positive_or_spec");
        const hasWhenSpec = xalStrContainsP(leanCode, "theorem when_fallthrough_spec");
        const hasArenaSpec = xalStrContainsP(leanCode, "theorem arena_uniq_demo_spec");
        const extraChecks = ("\n-- Sprint 2-4 Parity Lean 4 Kernel Verification\n" + "#print axioms Sprint234Test.math_add_pos_spec\n" + "#print axioms Sprint234Test.app_bumped_spec\n" + "#print axioms Sprint234Test.caller_bumped_spec\n" + "#print axioms Sprint234Test.opt_positive_or_spec\n" + "#print axioms Sprint234Test.when_fallthrough_spec\n" + "#print axioms Sprint234Test.when_or_test_spec\n" + "#print axioms Sprint234Test.arena_uniq_demo_spec\n" + "#print axioms Sprint234Test.box_str_len_spec\n" + "#print axioms Sprint234Test.pt_pos_spec\n" + "#print axioms Sprint234Test.list_ne_spec\n" + "#print axioms Sprint234Test.i32_safe_add_len_spec\n" + "#print axioms Sprint234Test.f32_safe_add_len_spec\n" + "#print axioms Sprint234Test.req_pos_spec\n" + "#print axioms Sprint234Test.use_req_let_spec\n" + "#print axioms Sprint234Test.use_req_contract_spec\n" + "#print axioms Sprint234Test.par_let_shadow_spec\n" + "#print axioms Sprint234Test.law_math_add_zero\n" + "theorem st_nested_res : Sprint234Test.nested_res_typed true 42 = .math_some ⟨42⟩ ∧ Sprint234Test.nested_res_typed false 42 = .math_none := by model_decide\n" + "theorem st_when_fall : Sprint234Test.when_fallthrough_typed 12 = 24 ∧ Sprint234Test.when_fallthrough_typed 5 = 5 ∧ Sprint234Test.when_fallthrough_typed (-3) = 0 := by model_decide\n" + "theorem st_when_or : Sprint234Test.when_or_test_typed 2 = 12 ∧ Sprint234Test.when_or_test_typed 9 = 1 := by model_decide\n" + "theorem st_packed_smoke : Sprint234Test.packed_aval_smoke .nil = Sprint234Test.aList [.int 2, .int 32, .int 1, .int 160] := by model_decide\n" + "theorem st_box_str : Sprint234Test.box_str_len_typed ⟨\"abcd\"⟩ = 4 := by model_decide\n" + "theorem st_par_let_shadow : Sprint234Test.par_let_shadow_typed 5 3 = 23 ∧ Sprint234Test.par_let_shadow_int 5 3 = 23 := by model_decide\n" + "theorem st_par_let_aval : Sprint234Test.par_let_aval (.int 5) = Sprint234Test.aList [.int 10, .int 5] := by model_decide\n" + "#print axioms st_nested_res\n" + "#print axioms st_when_fall\n" + "#print axioms st_when_or\n" + "#print axioms st_packed_smoke\n" + "#print axioms st_box_str\n" + "#print axioms st_par_let_shadow\n" + "#print axioms st_par_let_aval\n");
        const fullLean = (leanCode + xalStLeanModelScope("Sprint234Test") + extraChecks);
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
        writeFile(lpath, fullLean);
        return [
          sym("run"),
          [["sprint234", lpath]],
          [
            lpath,
            dcnt,
            lcnt,
            rejCnt,
            allRej,
            pureErrOk,
            valLeakOk,
            skippedIo,
            skippedDyn,
            hasGenOpt,
            hasGenRes,
            hasGenBox,
            hasAddSpec,
            hasBumpSpec,
            hasOptSpec,
            hasWhenSpec,
            hasArenaSpec,
            noSorrySrc
          ]
        ];
      }
    }
  }
}

/** Evaluates rejections, capability skipping, generic ADT emission, and zero-warning Lean proofs for Sprint 2–4 parity. */
/** @caps (!io !exec) */
export function xalStFinishSprint234(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("sprint234-parity-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("sprint234-parity-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const lcnt = al_at(st, 2n);
    const rejCnt = al_at(st, 3n);
    const allRej = al_at(st, 4n);
    const pureErrOk = al_at(st, 5n);
    const valLeakOk = al_at(st, 6n);
    const skippedIo = al_at(st, 7n);
    const skippedDyn = al_at(st, 8n);
    const hasGenOpt = al_at(st, 9n);
    const hasGenRes = al_at(st, 10n);
    const hasGenBox = al_at(st, 11n);
    const hasAddSpec = al_at(st, 12n);
    const hasBumpSpec = al_at(st, 13n);
    const hasOptSpec = al_at(st, 14n);
    const hasWhenSpec = al_at(st, 15n);
    const hasArenaSpec = al_at(st, 16n);
    const noSorrySrc = al_at(st, 17n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "sprint234", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const noWarn = xalStNoWarnP(out, err);
    const pass = (
      al_truthy(allRej)
        ? (
          al_truthy(pureErrOk)
            ? (
              al_truthy(valLeakOk)
                ? (
                  (rc === 0n)
                    ? (
                      al_truthy(skippedIo)
                        ? (
                          al_truthy(skippedDyn)
                            ? (
                              al_truthy(hasGenOpt)
                                ? (
                                  al_truthy(hasGenRes)
                                    ? (
                                      al_truthy(hasGenBox)
                                        ? (
                                          al_truthy(hasAddSpec)
                                            ? (
                                              al_truthy(hasBumpSpec)
                                                ? (
                                                  al_truthy(hasOptSpec)
                                                    ? (
                                                      al_truthy(hasWhenSpec)
                                                        ? (
                                                          al_truthy(hasArenaSpec)
                                                            ? (al_truthy(noSorrySrc) ? (al_truthy(noSorryAx) ? noWarn : null) : null)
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
                )
                : null
            )
            : null
        )
        : null
    );
    return xalStReport(
      "sprint234-parity-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 warns=0 rejected=" + al_str(rejCnt) + " defuns=" + al_str(dcnt) + " lean_lines=" + al_str(lcnt))
          : ("rc=" + al_str(rc) + " rej=" + (al_truthy(allRej) ? "t" : "nil") + " pure_err=" + (al_truthy(pureErrOk) ? "t" : "nil") + " val_leak=" + (al_truthy(valLeakOk) ? "t" : "nil") + " skip_io=" + (al_truthy(skippedIo) ? "t" : "nil") + " skip_dyn=" + (al_truthy(skippedDyn) ? "t" : "nil") + " gen_opt=" + (al_truthy(hasGenOpt) ? "t" : "nil") + " gen_res=" + (al_truthy(hasGenRes) ? "t" : "nil") + " gen_box=" + (al_truthy(hasGenBox) ? "t" : "nil") + " add_spec=" + (al_truthy(hasAddSpec) ? "t" : "nil") + " bump_spec=" + (al_truthy(hasBumpSpec) ? "t" : "nil") + " opt_spec=" + (al_truthy(hasOptSpec) ? "t" : "nil") + " when_spec=" + (al_truthy(hasWhenSpec) ? "t" : "nil") + " arena_spec=" + (al_truthy(hasArenaSpec) ? "t" : "nil") + " no_warn=" + (al_truthy(noWarn) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/**
 * Model-fidelity regression: every expected value below was observed from the COMPILED runtime
 * (build/alien --run), then proven here by the kernel. The negative file asserts the OLD wrong model
 * values; the kernel must reject every one of them (and the opaque non-UTF-8 sub result).
 * Returns Lean kernel theorems pinning runtime-observed `sym`, `int`, `str`, UTF-8 `sub`, and compound map-key semantics.
 */
export function xalStFidPosChecks(): unknown {
  return ("\n-- Model-fidelity theorems (values observed from the compiled runtime)\n" + "theorem st_fid_sym_fold : FidTest.aSym (.str \"Hello World\") = .sym \"hello world\" ∧ FidTest.aEqual (FidTest.aSym (.str \"ABC\")) (.sym \"abc\") = FidTest.aTrue ∧ FidTest.aSymToStr (FidTest.aSym (.str \"ABC\")) = .str \"abc\" ∧ FidTest.aStrToSym (.str \"Zz@[`{\") = .sym \"zz@[`{\" ∧ FidTest.aSym (.str \"\\u00c9\") = .sym \"\\u00c9\" ∧ FidTest.aSymToStr .nil = .str \"nil\" ∧ FidTest.aSymToStr FidTest.aTrue = .str \"t\" := by simp <;> model_decide\n" + "theorem st_fid_int_parse : FidTest.aInt (.str \"abc\") = .int 0 ∧ FidTest.aInt (.str \"\") = .int 0 ∧ FidTest.aInt (.str \"12abc\") = .int 12 ∧ FidTest.aInt (.str \" 12\") = .int 12 ∧ FidTest.aInt (.str \"-\") = .int 0 ∧ FidTest.aInt (.str \"1.5\") = .int 1 ∧ FidTest.aInt (.str \"+5\") = .int 5 ∧ FidTest.aInt (.str \"1e3\") = .int 1 ∧ FidTest.aInt (.str \"-007\") = .int (-7) ∧ FidTest.aInt (.str \"\\t\\n\\r  9\") = .int 9 ∧ FidTest.aInt (.str \"\\x0b5\") = .int 0 ∧ FidTest.aInt (.str \"- 5\") = .int 0 ∧ FidTest.aInt (.str \"--5\") = .int 0 ∧ FidTest.aInt (.str \"5-\") = .int 5 ∧ FidTest.aInt (.str \"99999999999999999999999\") = .int 99999999999999999999999 ∧ FidTest.aInt (.str \"-99999999999999999999999\") = .int (-99999999999999999999999) ∧ FidTest.aInt (.str \"0x10\") = .int 0 := by model_decide\n" + "theorem st_fid_str_print : FidTest.aStr (FidTest.aList [.int 1, .int 2]) = .str \"(1 2)\" ∧ FidTest.aStr (.pair (.int 1) (.int 2)) = .str \"(1 . 2)\" ∧ FidTest.aStr (.pair (.int 1) (.pair (.int 2) (.int 3))) = .str \"(1 2 . 3)\" ∧ FidTest.aStr (FidTest.aList [.int 1, FidTest.aList [.int 2, .int 3], .nil]) = .str \"(1 (2 3) nil)\" ∧ FidTest.aStr (FidTest.aList [.str \"a\\nb\\\"c\\\\\", .sym \"q\", .int (-5)]) = .str \"(\\\"a\\\\nb\\\\\\\"c\\\\\\\\\\\" q -5)\" ∧ FidTest.aStr (.vec [.int 1, .str \"a\", .sym \"b\", .vec []]) = .str \"#(1 \\\"a\\\" b #())\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .sym \"a\"]) = .str \"'a\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .int 1, .int 2]) = .str \"(quote 1 2)\" ∧ FidTest.aStr (.map []) = .str \"#<map:0>\" ∧ FidTest.aStr (FidTest.aI64VecMake (.int 3) (.int 0)) = .str \"#<i64-vec:3>\" ∧ FidTest.aStr (FidTest.aList [FidTest.aTrue, .nil, .int 100000000000000000000]) = .str \"(t nil 100000000000000000000)\" ∧ FidTest.aStr (.str \"raw\") = .str \"raw\" ∧ FidTest.aNumToStr (.int (-12)) = .str \"-12\" := by first | model_decide | (simp <;> model_decide)\n" + "theorem st_fid_sub_valid : FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 3) = .str \"h\\u00e9\" ∧ FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 1) (.int 3) = .str \"\\u00e9\" := by model_decide\n" + "theorem st_fid_sym_bar : FidTest.aStr (FidTest.aList [.sym \"a b\", .sym \"nil\", .sym \"12\", .sym \"\", .sym \"x|y\", .sym \"plain\"]) = .str \"(|a b| |nil| |12| || |x\\\\|y| plain)\" ∧ FidTest.aStr (FidTest.aList [.sym \"-3\", .sym \"-\", .sym \"#t\", .sym \"a.b\", .sym \"1.5\", .sym \"q)\"]) = .str \"(|-3| - |#t| a.b |1.5| |q)|)\" ∧ FidTest.aStr (.sym \"a b\") = .str \"a b\" := by first | model_decide | (simp <;> model_decide)\n" + "theorem st_fid_sym_float : FidTest.aStr (FidTest.aList [.sym \"1.5\", .sym \"-0.0\", .sym \"1e5\", .sym \"2E-3\", .sym \"+1.25\", .sym \"1.0e+22\", .sym \"1.\", .sym \".5\", .sym \"1e\", .sym \"e5\", .sym \"1e+\", .sym \"1.2.3\", .sym \"0x1f\", .sym \"1/2\", .sym \"inf\", .sym \"nan\"]) = .str \"(|1.5| |-0.0| |1e5| |2E-3| |+1.25| |1.0e+22| 1. .5 1e e5 1e+ 1.2.3 0x1f 1/2 inf nan)\" := by first | model_decide | (simp <;> model_decide)\n" + "#print axioms st_fid_sym_fold\n" + "#print axioms st_fid_sym_float\n" + "#print axioms st_fid_sym_bar\n" + "#print axioms st_fid_int_parse\n" + "#print axioms st_fid_str_print\n" + "theorem st_fid_map_key_get : FidTest.mkey = .sym \"found\" := by simp [FidTest.mkey]\n" + "theorem st_fid_map_key_len : FidTest.mlen = .int 1 := by simp [FidTest.mlen]\n" + "theorem st_fid_map_key_assoc : FidTest.masc = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.sym \"v\") := by simp [FidTest.masc]\n" + "theorem st_fid_map_key_has : FidTest.mhas = .sym \"yes\" := by simp [FidTest.mhas]\n" + "theorem st_fid_map_key_member : FidTest.mmem = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.pair (.int 9) .nil) := by simp [FidTest.mmem]\n" + "theorem st_fid_map_key_del : FidTest.mdel = .int 0 := by simp [FidTest.mdel]\n" + "#print axioms st_fid_sub_valid\n" + "#print axioms st_fid_map_key_get\n" + "#print axioms st_fid_map_key_len\n" + "#print axioms st_fid_map_key_assoc\n" + "#print axioms st_fid_map_key_has\n" + "#print axioms st_fid_map_key_member\n" + "#print axioms st_fid_map_key_del\n");
}

/**
 * (The old `neg_f32_neg0_diff` -- aEqual of two f32 vectors = nil -- is intentionally NOT in the table: it needs Float.beq, which the
 * kernel cannot evaluate, so neither it nor its true counterpart can be decided; a negative that cannot be paired with a
 * provable counterpart would be vacuous.)
 * Negative fidelity table: one entry per OLD (wrong) model value.  Each entry is
 *   #(name lhs wrong-rhs right-rhs tactic)
 * and yields two theorems proved/refuted with the SAME tactic: `neg_<name>` (lhs = wrong) which the kernel must REFUSE
 * and `pos_<name>` (lhs = right) which it must ACCEPT.  The pair makes each negative non-vacuous: it can fail only
 * because the statement is false, not because the tactic is too weak for the term.
 * Shared Lean decision tactic used identically on paired positive and negative model-fidelity theorems.
 */
export function xalStFidTacDecide(): unknown {
  return "first | model_decide | (try simp; try model_decide)";
}

/** Constructs a paired positive/negative model-fidelity test entry comparing an old wrong value against the true value. */
export function xalStFidEntry(nm: unknown, lhs: unknown, wrong: unknown, right: unknown, tac: unknown): unknown {
  return [nm, lhs, wrong, right, tac, null];
}

/**
 * Entry whose TRUE counterpart is a custom proposition (`posfull`, text after "theorem pos_<name> : ") because the exact
 * right-hand value is not kernel-evaluable (Lean's Float arithmetic is irreducible): the counterpart states the
 * constructor shape instead, which is what refutes the old wrong value.
 */
export function xalStFidEntryShape(nm: unknown, lhs: unknown, wrong: unknown, posfull: unknown, tac: unknown): unknown {
  return [nm, lhs, wrong, null, tac, posfull];
}

/** Table of paired runtime-fidelity assertions proving current semantics and refuting old erroneous model outputs. */
export function xalStFidTable(): unknown {
  const td = xalStFidTacDecide();
  const subOk = ".str [104, 195]";
  const subLhs = "FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 2)";
  const mp = "(.map [(.int 3, .int 4), (.int 1, .int 2)])";
  return [
    xalStFidEntry("sym_nofold", "FidTest.aSym (.str \"ABC\")", ".sym \"ABC\"", ".sym \"abc\"", td),
    xalStFidEntry("int_nil", "FidTest.aInt (.str \"abc\")", ".nil", ".int 0", td),
    xalStFidEntry("int_lenient", "FidTest.aInt (.str \"12abc\")", ".nil", ".int 12", td),
    xalStFidEntry("sym_bar_raw", "FidTest.aStr (FidTest.aList [.sym \"a b\"])", ".str \"(a b)\"", ".str \"(|a b|)\"", td),
    xalStFidEntry("str_empty", "FidTest.aStr (FidTest.aList [.int 1, .int 2])", ".str \"\"", ".str \"(1 2)\"", td),
    xalStFidEntry("sub_err", subLhs, "FidTest.aUnmodelled \"non-utf8-sub\" (.pair (.str \"h\\u00e9llo\") (.pair (.int 0) (.int 2)))", subOk, td),
    xalStFidEntry("sub_str", subLhs, ".str \"h\"", subOk, td),
    xalStFidEntry("symstr_nil", "FidTest.aSymToStr .nil", ".nil", ".str \"nil\"", td),
    xalStFidEntryShape("f32_add_nil", "FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0))", ".nil", "∃ b, FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0)) = FidTest.AVal.float b := ⟨_, rfl⟩", td),
    xalStFidEntry("map_key_get", "FidTest.mkey", ".nil", ".sym \"found\"", "simp [FidTest.mkey]"),
    xalStFidEntry("map_key_len", "FidTest.mlen", ".int 2", ".int 1", "simp [FidTest.mlen]"),
    xalStFidEntry("map_key_assoc", "FidTest.masc", ".nil", (".pair " + mp + " (.sym \"v\")"), "simp [FidTest.masc]"),
    xalStFidEntry("map_key_has", "FidTest.mhas", ".sym \"no\"", ".sym \"yes\"", "simp [FidTest.mhas]"),
    xalStFidEntry("map_key_member", "FidTest.mmem", ".nil", (".pair " + mp + " (.pair (.int 9) .nil)"), "simp [FidTest.mmem]"),
    xalStFidEntry("map_key_del", "FidTest.mdel", ".int 1", ".int 0", "simp [FidTest.mdel]")
  ];
}

/** Renders positive `theorem pos_<name>` lines from a fidelity table to confirm tactics prove the true values. */
export function xalStFidPosLines(tab: unknown): unknown {
  if ((tab === null)) {
    return null;
  } else {
    const e = head(tab);
    return cons(
      (
        (al_at(e, 5n) === null)
          ? ("theorem pos_" + al_at(e, 0n) + " : " + al_at(e, 1n) + " = " + al_at(e, 3n) + " := by " + al_at(e, 4n))
          : ("theorem pos_" + al_at(e, 0n) + " : " + al_at(e, 5n))
      ),
      xalStFidPosLines(tail(tab))
    );
  }
}

/** Renders negative `theorem neg_<name>` lines from a fidelity table that the Lean kernel must refute. */
export function xalStFidNegLines(tab: unknown): unknown {
  if ((tab === null)) {
    return null;
  } else {
    const e = head(tab);
    return cons(
      ("theorem neg_" + al_at(e, 0n) + " : " + al_at(e, 1n) + " = " + al_at(e, 2n) + " := by " + al_at(e, 4n)),
      xalStFidNegLines(tail(tab))
    );
  }
}

/** Counts newline bytes in a string prefix to compute exact 1-based line numbers for negative theorem files. */
export function xalStCountNl(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  const j = bytesFindByte(s, i, 10n);
  if (((j < 0n) || (j >= n))) {
    return acc;
  } else {
    return xalStCountNl(s, al_wrap((j + 1n)), n, al_wrap((acc + 1n)));
  }
}

/**
 * Line numbers (1-based) of every Lean ": error" diagnostic in `out` ("<file>:<line>:<col>: error: ...").
 * Tests whether a byte is an ASCII decimal digit (`0`..`9`) while parsing Lean diagnostic line numbers.
 */
export function xalStDigitP(c: unknown): unknown {
  return (al_bool((c >= 48n)) && al_bool((c <= 57n)));
}

/** Scans backwards over contiguous ASCII digits to locate the start of a line or column number in Lean diagnostics. */
export function xalStDigitsBack(s: unknown, j: unknown): unknown {
  if (((j >= 0n) && al_truthy(xalStDigitP(al_at(s, j))))) {
    return xalStDigitsBack(s, al_wrap((j - 1n)));
  } else {
    return j;
  }
}

/** Parses every `<file>:<line>:<col>: error` diagnostic in Lean output into a list of 1-based error line numbers. */
export function xalStErrLinesLoop(out: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  const j = stringFind(out, ": error", i);
  if ((j < 0n)) {
    return reverse(acc);
  } else {
    const cend = al_wrap((j - 1n));
    const cstart = xalStDigitsBack(out, cend);
    const lend = al_wrap((cstart - 1n));
    const lstart = xalStDigitsBack(out, lend);
    const ok = (
      al_bool((cstart < cend)) &&
      (
        al_bool((cstart >= 0n)) &&
        (
          al_bool((al_at(out, cstart) === 58n)) &&
          (al_bool((lstart < lend)) && (al_bool((lstart >= 0n)) && al_bool((al_at(out, lstart) === 58n))))
        )
      )
    );
    return xalStErrLinesLoop(out, al_wrap((j + 7n)), n, cons((al_truthy(ok) ? al_int(al_sub(out, al_wrap((lstart + 1n)), al_wrap((lend + 1n)))) : -1n), acc));
  }
}

/** Extracts all 1-based line numbers carrying `: error` diagnostics from Lean kernel output. */
export function xalStErrLines(out: unknown): unknown {
  return xalStErrLinesLoop(out, 0n, al_len(out), null);
}

/** Checks whether every element of `xs` occurs in `ys` (used to verify exact line-set equality on negative tests). */
export function xalStSublistP(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(member(head(xs), ys))) {
    return xalStSublistP(tail(xs), ys);
  } else {
    return null;
  }
}

/** Builds the consecutive list of expected 1-based line numbers for a block of one-line negative theorems. */
export function xalStSeqLines(start: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    return xalStSeqLines(al_wrap((start + 1n)), al_wrap((n - 1n)), cons(start, acc));
  }
}

/**
 * LOW-3: a negative theorem only counts as REFUTED when Lean reports a refutation-kind error (decide proved the
 * proposition false / rfl failed / simp left an unsolved goal), never an elaboration error (unknown identifier or
 * constructor, parse error, failed instance, ill-typed statement) -- those would "refute" the old value vacuously.
 * Finds the byte offset of the next `: error` marker in Lean output to slice per-diagnostic chunks.
 */
export function xalStNextErr(out: unknown, i: unknown, n: unknown): unknown {
  const j = stringFind(out, ": error", i);
  if ((j < 0n)) {
    return n;
  } else {
    return j;
  }
}

/** Reports whether a diagnostic chunk contains any substring from a list of error-pattern markers. */
export function xalStAnyContainsP(hay: unknown, needles: unknown): unknown {
  if ((needles === null)) {
    return null;
  } else if (al_truthy(xalStrContainsP(hay, head(needles)))) {
    return true;
  } else {
    return xalStAnyContainsP(hay, tail(needles));
  }
}

/**
 * Ensures a Lean error is a genuine proof refutation rather than a vacuous parse, name, or type-elaboration failure.
 * A failed `_h_reqN` auto-parameter counts: Lean only reports it after the whole `first | ...` tactic block failed
 * to discharge a real precondition at a call site, and its companion diagnostic is the losing tactic's own
 * "could not prove the goal". Neither can be produced by an unknown name, a parse error or an ill-typed statement.
 */
export function xalStRefutationKindP(chunk: unknown): unknown {
  return (
    (!(al_truthy(xalStAnyContainsP(chunk, [
      "nknown identifier",
      "nknown constant",
      "nknown constructor",
      "nknown namespace",
      "lean.unknown",
      "lean.invalid",
      "nexpected token",
      "failed to synthesize",
      "Invalid dotted",
      "Type mismatch",
      "application type mismatch"
    ]))))
      ? xalStAnyContainsP(chunk, [
        "proved that the proposition",
        "made no progress",
        "unsolved goals",
        "`rfl` failed",
        "rfl' failed",
        "decide` failed",
        "failed to reduce",
        "could not synthesize default value for parameter",
        "could not prove the goal"
      ])
      : null
  );
}

/** Validates that every `: error` diagnostic chunk in Lean output satisfies `xal-st-refutation-kind-p`. */
export function xalStKindsLoop(out: unknown, i: unknown, n: unknown): unknown {
  const j = xalStNextErr(out, i, n);
  if ((j >= n)) {
    return true;
  } else {
    const k = xalStNextErr(out, al_wrap((j + 7n)), n);
    return (
      al_truthy(xalStRefutationKindP(al_sub(out, j, k)))
        ? xalStKindsLoop(out, al_wrap((j + 7n)), n)
        : null
    );
  }
}

/** Verifies that all errors reported on a negative fidelity file are genuine proof refutations. */
export function xalStErrKindsOk(out: unknown): unknown {
  return xalStKindsLoop(out, 0n, al_len(out));
}

/**
 * Prepares and writes the generated negative theorems (one per line, each starting at a known line)
 * and returns (vec neg-path want).
 */
/** @caps !fs */
export function xalStFidPrepNeg(tmpDir: unknown, name: unknown, leanCode: unknown, negLines: unknown): unknown {
  const prefix = (leanCode + "\n-- Old (wrong) model values: the kernel must refuse every one of these\n");
  const base = xalStCountNl(prefix, 0n, al_len(prefix), 0n);
  const negPath = (tmpDir + "/" + name + "_neg.lean");
  const txt = (prefix + xalJoin(negLines, "\n") + "\n");
  const want = xalStSeqLines(al_wrap((base + 1n)), xalProperListLen(negLines), null);
  writeFile(negPath, txt);
  return [negPath, want];
}

/**
 * Evaluates a negative theorem run result `nx` against expected error lines `want`,
 * returning (vec ok detail): ok iff the kernel reports an error on EVERY negative line and on NO other line.
 */
export function xalStFidEvalNeg(nx: unknown, want: unknown): unknown {
  const nout = (nth(1n, nx) + nth(2n, nx));
  const got = xalStErrLines(nout);
  const ok = (
    (!(head(nx) === 0n))
      ? (
        al_truthy(xalStSublistP(want, got))
          ? (al_truthy(xalStSublistP(got, want)) ? xalStErrKindsOk(nout) : null)
          : null
      )
      : null
  );
  return [
    ok,
    (
      al_truthy(ok)
        ? ("refused=" + al_str(xalProperListLen(want)))
        : ("neg_rc=" + al_str(head(nx)) + " expected_error_lines=" + al_str(want) + " got=" + al_str(got) + " neg_out=" + nout)
    )
  ];
}

/** Prepares the positive and paired-negative Lean files testing runtime-observed `sym`, `int`, `str`, `sub`, and map-key fidelity. */
/** @caps !fs */
export function xalStPrepModelFidelity(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = ("(defun f-sym (s) (sym s))\n" + "(defun f-int (s) (int s))\n" + "(defun f-ston (s) (string-to-number s))\n" + "(defun f-str (x) (str x))\n" + "(defun f-sub (s i j) (sub s i j))\n" + "(defun f-sym-eq () (equal (sym \"ABC\") 'abc))\n" + "(defun f-symstr () (symbol-to-string (sym \"ABC\")))\n" + "(defun f-pr () (str (list 1 2)))\n" + "(def mkey () (map-get (map (map 1 2 3 4) 'found) (map 3 4 1 2)))\n" + "(def mlen () (map-len (map-put (map-put (map) (map 1 2 3 4) 'a) (map 3 4 1 2) 'b)))\n" + "(def masc () (assoc (map 3 4 1 2) (list (cons (map 1 2 3 4) 'v))))\n" + "(def mhas () (if (map-has (map (map 1 2 3 4) 1) (map 3 4 1 2)) 'yes 'no))\n" + "(def mmem () (member (map 3 4 1 2) (list 7 (map 1 2 3 4) 9)))\n" + "(def mdel () (map-len (map-del (map (map 1 2 3 4) 'a) (map 3 4 1 2))))\n");
    const pres = xalParseLisp(src);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, _dcnt, _lcnt] = xalTranslateProgramOpts(tail(pres), "FidTest", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const scoped = (leanCode + xalStLeanModelScope("FidTest"));
        const tab = xalStFidTable();
        const posPath = (tmpDir + "/fid_pos.lean");
        const posLean = (scoped + "\ntheorem st_fid_ext : FidTest.f_sym_eq = FidTest.aTrue ∧ FidTest.f_symstr = .str \"abc\" ∧ FidTest.f_pr = .str \"(1 2)\" := by first | model_decide | (simp [FidTest.f_sym_eq, FidTest.f_symstr, FidTest.f_pr] <;> model_decide)\n" + xalStFidPosChecks() + "\n-- TRUE counterparts of every negative below (same tactic): the negatives fail only because they are false\n" + xalJoin(xalStFidPosLines(tab), "\n") + "\n");
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(posLean, "sorry")))));
        const negPrep = xalStFidPrepNeg(tmpDir, "fid", scoped, xalStFidNegLines(tab));
        const negPath = al_at(negPrep, 0n);
        const want = al_at(negPrep, 1n);
        writeFile(posPath, posLean);
        return [sym("run"), [["fid_pos", posPath], ["fid_neg", negPath]], [posPath, negPath, want, noSorrySrc]];
      }
    }
  }
}

/** Verifies positive fidelity proofs pass Lean and every old wrong assertion is refuted on its exact line. */
/** @caps (!io !exec) */
export function xalStFinishModelFidelity(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("model-fidelity-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("model-fidelity-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const posPath = al_at(st, 0n);
    const negPath = al_at(st, 1n);
    const want = al_at(st, 2n);
    const noSorrySrc = al_at(st, 3n);
    const px = xalStGetLeanRes(leanBin, tmpDir, resMap, "fid_pos", posPath, usePre);
    const nx = xalStGetLeanRes(leanBin, tmpDir, resMap, "fid_neg", negPath, usePre);
    const nr = xalStFidEvalNeg(nx, want);
    const prc = nth(0n, px);
    const pout = nth(1n, px);
    const perr = nth(2n, px);
    const noSorryAx = xalStNoSorryAxP(pout, perr);
    const noWarn = xalStNoWarnP(pout, perr);
    const pass = (
      (prc === 0n)
        ? (
          al_truthy(al_at(nr, 0n))
            ? (al_truthy(noSorrySrc) ? (al_truthy(noSorryAx) ? noWarn : null) : null)
            : null
        )
        : null
    );
    return xalStReport(
      "model-fidelity-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 old_wrong_values_each_refused (true counterparts proved) " + al_at(nr, 1n))
          : ("pos_rc=" + al_str(prc) + " pos_err=" + perr + " pos_out=" + pout + " " + al_at(nr, 1n))
      )
    );
  }
}

/** t iff the program translates and the emitted Lean contains `needle` ("" = any). */
export function xalStTranslatesWithP(forms: unknown, mod: unknown, needle: unknown): unknown {
  const [ok, leanCode, dcnt, lcnt] = xalTranslateProgram(forms, mod);
  if ((ok === null)) {
    return null;
  } else {
    return xalStrContainsP(leanCode, needle);
  }
}

/**
 * Reader parity + fail-closed constructor forms (no lean needed).
 * Corpus of tricky Alien syntax (bar-escaped symbols, strings, dotted pairs, vectors, comments) for reader parity checks.
 */
export function xalStReaderCorpus(): unknown {
  return [
    "(eq (quote |\"|) (quote |\"|))",
    "'|a b| '|a\\|b| |Mixed Case|",
    "\"x\\qy\\n\" \"tab\\there\" \"\"",
    "(a . b) (a b . c) (a |.| b)",
    "#(1 2 #(3)) '#(a)",
    "; comment with |bar and \"quote\n (x) ; trailing",
    "ABC aBc 'XyZ",
    "'''x ''(a)",
    "-5 +5 007 - -x 1/2 1e 1. .5 0x1f a.b e5",
    "'|1.5| '|-0.0| '|nil| '|| (quote |t|)"
  ];
}

/** Corpus of float literals (bare, quoted, nested in vectors/pairs) that `xal-parse-lisp` must reject. */
export function xalStReaderFloatBad(): unknown {
  return ["1.5", "-0.0", "'(a 1e5)", "#(1 2.5e3)", "(f (list 2E-3 +1.25 1.0e+22))", "'(a . 1.5)"];
}

/** Verifies `xal-parse-lisp` returns ASTs `equal` to the compiler's builtin `parse-lisp` on every corpus snippet. */
export function xalStReaderAllAgreeP(srcs: XalStrlist): boolean {
  return xalListAllP(
    ((s) => {
      const r = xalParseLisp(s);
      return (al_truthy(head(r)) ? al_equal(tail(r), parseLisp(s)) : null);
    }),
    srcs
  );
}

/** Offline self-test verifying reader parity with `parse-lisp`, bar-escaped symbol extraction, and f64 literal rejection. */
/** @caps !io */
export function xalStReaderParity(): unknown {
  const agree = xalStReaderAllAgreeP(xalStReaderCorpus());
  const badRej = xalStAllParseFailP(xalStReaderFloatBad());
  const r1 = xalParseLisp("(eq (quote |\"|) (quote |\"|))");
  const eqForm = head(tail(r1));
  const twoArgs = al_bool((xalProperListLen(tail(eqForm)) === 2n));
  const qsym = head(tail(head(tail(eqForm))));
  const symOk = al_equal(al_str(qsym), "\"");
  const r2 = xalParseLisp("'|a\\|b|");
  const escOk = al_equal(al_str(head(tail(head(tail(r2))))), "a|b");
  const r3 = xalParseLisp("(def f (x) (if (eq (quote |\"|) (quote |\"|)) 111 222))");
  const leanOk = (
    al_truthy(head(r3))
      ? xalStTranslatesWithP(tail(r3), "RdrTest", "(aEq (AVal.sym \"\\\"\") (AVal.sym \"\\\"\"))")
      : null
  );
  const pass = (
    al_truthy(agree)
      ? (
        al_truthy(badRej)
          ? (al_truthy(twoArgs) ? (al_truthy(symOk) ? (al_truthy(escOk) ? leanOk : null) : null) : null)
          : null
      )
      : null
  );
  return xalStReport(
    "reader-parity-parse-lisp",
    pass,
    (
      al_truthy(pass)
        ? ("corpus=" + al_str(xalProperListLen(xalStReaderCorpus())) + " agrees with builtin parse-lisp; |\"| and |a\\|b| symbols; float literals rejected")
        : ("agree=" + (al_truthy(agree) ? "t" : "nil") + " bad_rej=" + (al_truthy(badRej) ? "t" : "nil") + " two_args=" + (al_truthy(twoArgs) ? "t" : "nil") + " sym=" + (al_truthy(symOk) ? "t" : "nil") + " esc=" + (al_truthy(escOk) ? "t" : "nil") + " lean=" + (al_truthy(leanOk) ? "t" : "nil"))
    )
  );
}

/** Offline self-test confirming the Lean kernel-output gate rejects every compiler-trust escape hatch, not only sorry. */
/** @caps !io */
export function xalStKernelTrustReject(): unknown {
  const clean = xalStNoSorryAxP("'st_ok' does not depend on any axioms\n", "");
  const sorryRej = al_bool((!(al_truthy(xalStNoSorryAxP("'st_bad' depends on axioms: [sorryAx]\n", "")))));
  const natRej = al_bool((!(al_truthy(xalStNoSorryAxP("'st_bad' depends on axioms: [st_bad._native.decide.ax_1_1]\n", "")))));
  const ndRej = al_bool((!(al_truthy(xalStNoSorryAxP("", "'st_bad' depends on axioms: [st_bad._native.native_decide.ax_1_1]\n")))));
  const orbRej = al_bool((!(al_truthy(xalStNoSorryAxP("'st_bad' depends on axioms: [Lean.ofReduceBool]\n", "")))));
  const tcRej = al_bool((!(al_truthy(xalStNoSorryAxP("'st_bad' depends on axioms: [Lean.trustCompiler]\n", "")))));
  const allowOk = xalStNoSorryAxP("'st_ok' depends on axioms: [propext,\n Classical.choice,\n Quot.sound]\n", "");
  const otherRej = al_bool((!(al_truthy(xalStNoSorryAxP("'st_bad' depends on axioms: [propext, Evil.ax]\n", "")))));
  const pass = (
    al_truthy(clean)
      ? (
        al_truthy(sorryRej)
          ? (
            al_truthy(natRej)
              ? (
                al_truthy(ndRej)
                  ? (al_truthy(orbRej) ? (al_truthy(tcRej) ? (al_truthy(allowOk) ? otherRej : null) : null) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  return xalStReport(
    "kernel-trust-axioms-rejected",
    pass,
    (
      al_truthy(pass)
        ? "sorryAx, _native.decide, native_decide, ofReduceBool and trustCompiler rejected; only propext/Classical.choice/Quot.sound allowed"
        : ("clean=" + (al_truthy(clean) ? "t" : "nil") + " sorry=" + (al_truthy(sorryRej) ? "t" : "nil") + " native=" + (al_truthy(natRej) ? "t" : "nil") + " native_decide=" + (al_truthy(ndRej) ? "t" : "nil") + " ofReduceBool=" + (al_truthy(orbRej) ? "t" : "nil") + " trustCompiler=" + (al_truthy(tcRej) ? "t" : "nil") + " allowlist=" + (al_truthy(allowOk) ? "t" : "nil") + " other_axiom=" + (al_truthy(otherRej) ? "t" : "nil"))
    )
  );
}

/** Offline self-test confirming bare nullary ADT constructors fail closed in expression position while `(None)` works. */
/** @caps !io */
export function xalStBareCtorReject(): unknown {
  const bad = [
    "(data Opt (Some (v i64)) None) (def m () (str None))",
    "(data Opt (Some (v i64)) None) (def m () (match None ((Some z) z) (None 0)))",
    "(data Opt (Some (v i64)) None) (def m () (equal None None))",
    "(data Opt (Some (v i64)) None) (def m () (list None (Some 1)))"
  ];
  const good = xalParseLisp("(data Opt (Some (v i64)) None) (def m () (str (None))) (def n () (match (None) ((Some z) z) (None 0)))");
  const goodOk = (al_truthy(head(good)) ? xalStTranslatesWithP(tail(good), "BareTest", "") : null);
  const rej = xalStAllRejectedP(bad);
  const pass = (al_truthy(rej) ? goodOk : null);
  return xalStReport(
    "bare-nullary-ctor-fail-closed",
    pass,
    (
      al_truthy(pass)
        ? "bare nullary constructor in expression position rejected (function value at runtime); (None) and the pattern None accepted"
        : ("rejected=" + (al_truthy(rej) ? "t" : "nil") + " good=" + (al_truthy(goodOk) ? "t" : "nil"))
    )
  );
}

/**
 * One negative source per primitive name: a call with the parameter list `params` (also the argument list) when
 * `call` is true, else a bare reference as a value.
 */
// local
function xalStNativePrimSrcs(ops: readonly string[], call: boolean, params: string, acc: readonly string[]): readonly string[] {
  if ((ops === null)) {
    return acc;
  } else {
    return xalStNativePrimSrcs(tail(ops), call, params, cons(
      (
        al_truthy(call)
          ? ("(def f (" + params + ") (" + head(ops) + " " + params + "))")
          : ("(def g () " + head(ops) + ")")
      ),
      acc
    ));
  }
}

/**
 * Offline self-test confirming every native byte/word primitive without a Lean model fails closed in call and in value
 * position (a first-class reference would otherwise extract to an unbound or user-aliased Lean name), while a local
 * binding that reuses a primitive's name is still an ordinary variable. A constrained generic returning a native byte
 * scan's i64 as its type variable fails in the T9C audit itself, with the trait error.
 */
/** @caps !io */
export function xalStNativePrimReject(): unknown {
  const ops = [
    "bytes-find-non-ascii",
    "bytes-find-html-special",
    "u8-vec-copy-str",
    "u8-vec-copy-str-2d",
    "u8-vec-blit-2d",
    "strbuf-push-backref!",
    "bytes-f64-at",
    "bytes-f32-at",
    "bytes-f64be-at",
    "bytes-ascii-upcase",
    "bytes-ascii-downcase",
    "strbuf-push-f64!",
    "strbuf-push-f32!"
  ];
  const ops4 = ["bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low"];
  const ops1 = ["f64->bits", "bits->f64"];
  const calls = xalStNativePrimSrcs(ops, true, "a b", xalStNativePrimSrcs(ops4, true, "s a b k", xalStNativePrimSrcs(ops1, true, "a", null)));
  const values = xalStNativePrimSrcs(ops, null, "", xalStNativePrimSrcs(ops4, null, "", xalStNativePrimSrcs(ops1, null, "", null)));
  const alias = [
    "(def bytes_ascii_upcase () 42) (def h () bytes-ascii-upcase)",
    "(def h ((xs (list i64))) -> (list i64) (cons bytes-f64-at xs))"
  ];
  const good = xalParseLisp("(def ok-p (bytes-f64-at) bytes-f64-at) (def ok-l () (let ((fxmulhi 3)) (+ fxmulhi 1)))");
  const goodOk = (al_truthy(head(good)) ? xalStTranslatesWithP(tail(good), "NativeOk", "") : null);
  const needle = "No Lean model for native primitive ";
  const callRej = xalStAllRejectedWithP(calls, needle);
  const valRej = xalStAllRejectedWithP(append(values, alias), needle);
  const sh = "(trait (Sh a) (shw ((x a)) -> str)) (impl (Sh i64) (def shw ((x i64)) -> str \"i\")) (def (bad (a Sh)) ((x a) (s str)) -> a ";
  const t9cRej = (
    al_truthy(xalStAllRejectedWithP([
      (sh + "(bytes-find-byte s 0 60))"),
      (sh + "(bytes-find-html-special s 0))"),
      (sh + "(crc32-ieee-str 0 s 0 0))"),
      (sh + "(crc32-ieee-u8-vec 0 (u8-vec-make 0 0) 0 0))"),
      (sh + "(adler32-update 1 s 0 0))"),
      (sh + "(adler32-combine 1 1 0))"),
      (sh + "(u8-vec-u16-at (u8-vec-make 8 0) 0))"),
      (sh + "(u8-vec-u32-at (u8-vec-make 8 0) 0))"),
      (sh + "(u8-vec-u56-at (u8-vec-make 8 0) 0))")
    ], "Trait error: return in constrained generic bad expected a, got i64"))
      ? xalStAllRejectedWithP([
        (sh + "(u8-vec-set-u16 (u8-vec-make 8 0) 0 1))"),
        (sh + "(u8-vec-set-u32 (u8-vec-make 8 0) 0 1))"),
        (sh + "(u8-vec-set-u56 (u8-vec-make 8 0) 0 1))"),
        (sh + "(u8-vec-copy (u8-vec-make 8 0) 0 (u8-vec-make 8 0) 0 0))"),
        (sh + "(u8-vec-fill (u8-vec-make 8 0) 0 0 0))")
      ], "Trait error: return in constrained generic bad expected a, got u8-vec")
      : null
  );
  const pass = (al_truthy(callRej) ? (al_truthy(valRej) ? (al_truthy(goodOk) ? t9cRej : null) : null) : null);
  return xalStReport(
    "native-primitive-fail-closed",
    pass,
    (
      al_truthy(pass)
        ? ("15 unmodeled native primitives rejected in call and value position; bound locals with their names accepted; " + "i64 byte-scan results returned as a type variable fail the T9C audit")
        : ("calls=" + (al_truthy(callRej) ? "t" : "nil") + " values=" + (al_truthy(valRej) ? "t" : "nil") + " good=" + (al_truthy(goodOk) ? "t" : "nil") + " t9c=" + (al_truthy(t9cRej) ? "t" : "nil"))
    )
  );
}

/**
 * Findings HIGH-1 (data-constructor representation), HIGH-2 (typed i64 range), LOW (bare nullary constructor).
 * Every expected value was observed from the COMPILED runtime (build/alien --run); the runtime's numeric ADT tag ids
 * (printed as numbers, compilation dependent) are unmodelled, and out-of-range typed i64 values trap (-> AVal.err).
 * Paired fidelity table pinning opaque ADT tags, 61/64-bit typed i64 overflow guards, injective tags, and bigint literal shifts.
 */
export function xalStSound2Entries(): unknown {
  const td = xalStFidTacDecide();
  const tagv = "Fid2.AVal.vec [.err \"__data_3:opt:some\", .int 5]";
  const ovf = "Fid2.aUnmodelled \"vec-ref-err\" (.pair (.err \"i64-range\") (.int 1))";
  return [
    xalStFidEntry("data_str", "Fid2.dstr", ".str \"(#(__data_3:opt:some 5) #(__data_3:opt:none) #(__struct_pt 1 2))\"", ("Fid2.aUnmodelled \"str\" (Fid2.aList [" + tagv + ", .vec [.err \"__data_3:opt:none\"], .rawStruct 0 \"__struct_pt\" [.int 1, .int 2]])"), td),
    xalStFidEntry("data_tag", "Fid2.dtag", ".sym \"__data_3:opt:some\"", ("Fid2.aUnmodelled \"vec-ref-err\" (.pair (" + tagv + ") (.int 0))"), td),
    xalStFidEntry("i64_ret_ovf", "Fid2.fovf", ".int 1152921504606846976", ".err \"i64-range\"", td),
    xalStFidEntry("i64_param_ovf", "Fid2.fnegovf", ".int (-1152921504606846977)", ".err \"i64-range\"", td),
    xalStFidEntry("raw_struct_ovf", "Fid2.prawovf", ".int 9223372036854775808", ovf, td),
    xalStFidEntry("mixed_struct_ovf", "Fid2.mixovf", ".int 1152921504606846976", ovf, td),
    xalStFidEntry("struct_with_ovf", "Fid2.mixwith", ".int 1152921504606846976", ovf, td),
    xalStFidEntry("data_ctor_ovf", "Fid2.optovf", ".int 0", ".err \"i64-range\"", td),
    xalStFidEntry("tag_collision_equal", "Fid2.tce", "Fid2.aTrue", ".nil", td),
    xalStFidEntry("tag_collision_match", "Fid2.tcm", ".int 1", ".int 0", td),
    xalStFidEntry("fxshl_big_equal", "Fid2.fsl", ".nil", "Fid2.aTrue", td),
    xalStFidEntry("fxshl_big_val", "Fid2.fsl2", ".err \"not-fixnum\"", ".int 2", td),
    xalStFidEntry("fxshr_big_val", "Fid2.fsr", ".err \"not-fixnum\"", ".int 4", td),
    xalStFidEntry("fxshl_negbig_val", "Fid2.fsn", ".err \"not-fixnum\"", ".int 0", td),
    xalStFidEntry("fxshl_big_if", "Fid2.fsb", ".int 8", ".int 7", td),
    xalStFidEntry("fxshl_big_null", "Fid2.fsnull", "Fid2.aTrue", ".nil", td),
    xalStFidEntry("match_fall_if", "(Fid2.mfall (.int 42))", ".int 100", ".int 200", td),
    xalStFidEntry("match_fall_null", "(Fid2.mfallnull (.int 42))", ".nil", "Fid2.aTrue", td),
    xalStFidEntry("equal_f64_nan", "(Fid2.aEqual (.float 0x7FF8000000000000) (.float 0x7FF8000000000000))", ".nil", "(Fid2.aUnmodelled \"equal-nan\" (.pair (.float 0x7FF8000000000000) (.float 0x7FF8000000000000)))", td),
    xalStFidEntry("equal_f32v_nan", "(Fid2.aEqual (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000]))", ".nil", "(Fid2.aUnmodelled \"equal-nan\" (.pair (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000])))", td),
    xalStFidEntry("map_get_nan", "(Fid2.aMapGet (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))", ".nil", "(Fid2.aUnmodelled \"map-get-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))", td),
    xalStFidEntry("map_has_nan", "(Fid2.aMapHas (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))", ".nil", "(Fid2.aUnmodelled \"map-has-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))", td),
    xalStFidEntry("assoc_nan", "(Fid2.aAssoc (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)]))", ".nil", "(Fid2.aUnmodelled \"assoc-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)])))", td),
    xalStFidEntry("member_nan", "(Fid2.aMember (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000]))", ".nil", "(Fid2.aUnmodelled \"member-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000])))", td),
    xalStFidEntry("vec_lit_quoted", "(Fid2.veclit (.int 5))", ".vec [.int 6, .int 2]", ".vec [Fid2.aList [.sym \"+\", .sym \"x\", .int 1], .int 2]", td),
    xalStFidEntry("member_data_tag", "(Fid2.aMember (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]]))", ".nil", "(Fid2.aUnmodelled \"member-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]])))", td),
    xalStFidEntry("assoc_data_tag", "(Fid2.aAssoc (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)]))", ".nil", "(Fid2.aUnmodelled \"assoc-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)])))", td),
    xalStFidEntry("map_get_data_tag", "(Fid2.aMapGet (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))", ".nil", "(Fid2.aUnmodelled \"map-get-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))", td),
    xalStFidEntry("map_get_or_data_tag", "(Fid2.aMapGetOr (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 99))", ".int 99", "(Fid2.aUnmodelled \"map-get-or-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))", td),
    xalStFidEntry("map_has_data_tag", "(Fid2.aMapHas (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))", ".nil", "(Fid2.aUnmodelled \"map-has-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))", td),
    xalStFidEntry("map_put_data_tag", "(Fid2.aMapPut (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 2))", "(.map [(.vec [.int 402664, .int 5], .int 2), (.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])", "(Fid2.aUnmodelled \"map-put-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.pair (.vec [.int 402664, .int 5]) (.int 2))))", td),
    xalStFidEntry("map_del_data_tag", "(Fid2.aMapDel (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))", "(.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])", "(Fid2.aUnmodelled \"map-del-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))", td),
    xalStFidEntry("adt_guard_corrupt_arity", "(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.err \"__data_3:opt:some\"])))", ".nil", "Fid2.aTrue", td),
    xalStFidEntry("adt_guard_forged_int", "(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.int 402664, .int 5])))", ".nil", "(Fid2.aBool (Fid2.aIsUnmodelledTag \"data:__data_3:opt:some\" (.vec [.int 402664, .int 5])))", td),
    xalStFidEntry("sym_bar_upper", "(Fid2.aStr (Fid2.aList [.sym \"Foo\"]))", ".str \"(Foo)\"", ".str \"(|Foo|)\"", td)
  ];
}

/** Positive-only theorems confirming valid ADT equality/matching, in-range i64 values, raw structs, and `_` identifiers. */
export function xalStSound2Plain(): unknown {
  const td = xalStFidTacDecide();
  return [
    ["data_eq", "Fid2.deq", "Fid2.aTrue", td],
    ["data_ne", "Fid2.dne", ".nil", td],
    ["data_len", "Fid2.dlen", "Fid2.aList [.int 2, .int 1, Fid2.aTrue]", td],
    ["data_match", "Fid2.dmatch", ".int 5", td],
    ["data_match_none", "Fid2.dmatch2", ".int 0", td],
    ["i64_ok", "Fid2.fok", ".int 6", td],
    ["tag_collision_match2", "Fid2.tcm2", ".int 1", td],
    ["underscore_ident", "Fid2.usc", ".int 7", td],
    ["i64_min_ok", "Fid2.fmin", ".int (-1152921504606846975)", td],
    ["no_ret_annot_no_ret_check", "Fid2.gnr", ".int 1152921504606846976", td],
    ["raw_struct_2p60_ok", "Fid2.praw", ".int 1152921504606846976", td],
    ["raw_struct_with_i64max_ok", "Fid2.ptwith", ".int 9223372036854775807", td],
    ["reader_bar_quote", "Fid2.rdr", "Fid2.aTrue", td]
  ];
}

/** Renders `theorem pos2_<name>` lines from the plain soundness2 positive theorem table. */
export function xalStSound2PlainLines(items: unknown): unknown {
  if ((items === null)) {
    return null;
  } else {
    const e = head(items);
    return cons(
      ("theorem pos2_" + al_at(e, 0n) + " : " + al_at(e, 1n) + " = " + al_at(e, 2n) + " := by " + al_at(e, 3n)),
      xalStSound2PlainLines(tail(items))
    );
  }
}

/** Prepares the positive and negative Lean files testing ADT tag opacity, i64 range guards, and literal bigint shifts. */
/** @caps !fs */
export function xalStPrepSoundness2(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = ("(data Opt (Some (v i64)) None)\n" + "(struct pt (x i64) (y i64))\n" + "(struct mix (x i64) (s str))\n" + "(def f ((x i64)) -> i64 (+ x 1))\n" + "(def idf ((x i64)) -> i64 x)\n" + "(def g ((x i64)) (+ x 1))\n" + "(def dstr () (str (list (Some 5) (None) (make-pt 1 2))))\n" + "(def dtag () (vec-ref (Some 5) 0))\n" + "(def deq () (equal (Some 5) (Some 5)))\n" + "(def dne () (equal (Some 5) (None)))\n" + "(def dlen () (list (vec-len (Some 5)) (vec-len (None)) (vecp (Some 5))))\n" + "(def dmatch () (match (Some 5) ((Some z) z) ((None) 0)))\n" + "(def dmatch2 () (match (None) ((Some z) z) ((None) 0)))\n" + "(def fovf () (f 1152921504606846975))\n" + "(def fok () (f 5))\n" + "(def fmin () (f -1152921504606846976))\n" + "(def fnegovf () (idf -1152921504606846977))\n" + "(def gnr () (g 1152921504606846975))\n" + "(def praw () (pt-x (make-pt 1152921504606846976 1)))\n" + "(def prawovf () (pt-x (make-pt 9223372036854775808 1)))\n" + "(def mixovf () (mix-x (make-mix 1152921504606846976 \"a\")))\n" + "(def mixwith () (mix-x (mix-with-x (make-mix 1 \"a\") 1152921504606846976)))\n" + "(def ptwith () (pt-x (pt-with-x (make-pt 1 1) 9223372036854775807)))\n" + "(def optovf () (match (Some 1152921504606846976) ((Some z) z) ((None) 0)))\n" + "(def rdr () (eq (quote |\"|) (quote |\"|)))\n" + "(data a_b (c))\n(data a (b_c))\n" + "(def tce () (equal (c) (b_c)))\n(def isc (x) (match x ((c) 1) (_ 0)))\n(def tcm () (isc (b_c)))\n(def tcm2 () (isc (c)))\n" + "(def fsl () (equal (fxshl 1 1152921504606846977) 2))\n(def fsl2 () (fxshl 1 1152921504606846977))\n" + "(def fsr () (fxshr 8 1152921504606846977))\n(def fsn () (fxshl 1 -1152921504606846977))\n" + "(def fsb () (if (fxshl 1 1152921504606846977) 7 8))\n(def fsnull () (null (fxshl 1 1152921504606846977)))\n" + "(def _ (x) x)\n(def usc () (_ 7))\n" + "(def mfall (x) (if (match x (1 10)) 100 200))\n" + "(def mfallnull (x) (null (match x (1 10))))\n" + "(def veclit (x) #((+ x 1) 2))\n");
    const pres = xalParseLisp(src);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, _dcnt, _lcnt] = xalTranslateProgramOpts(tail(pres), "Fid2", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const scoped = (leanCode + xalStLeanModelScope("Fid2"));
        const tab = xalStSound2Entries();
        const posPath = (tmpDir + "/sound2_pos.lean");
        const posLean = (scoped + "\n-- TRUE statements (runtime-observed values), same tactic as the negatives\n" + xalJoin(xalStSound2PlainLines(xalStSound2Plain()), "\n") + "\n" + xalJoin(xalStFidPosLines(tab), "\n") + "\n" + "-- R29: aPrint has no depth-256 vector truncation (length at depth 257 is 772, matching rt_b_format_sexp).\n" + "def mkNestR29 : Nat -> Fid2.AVal | 0 => .int 0 | n + 1 => .vec [mkNestR29 n]\n" + "theorem pos2_print_nest_len (n : Nat) : (Fid2.aPrint (mkNestR29 n)).utf8ByteSize = 3 * n + 1 := by\n" + "  induction n with\n" + "  | zero => simp [mkNestR29, Fid2.aPrint]; decide\n" + "  | succ k ih =>\n" + "    have h1 : \"#(\".utf8ByteSize = 2 := by decide\n" + "    have h2 : \")\".utf8ByteSize = 1 := by decide\n" + "    simp [mkNestR29, Fid2.aPrint, Fid2.aPrintItems, Fid2.aPrintItemsTail, String.utf8ByteSize_append, ih, h1, h2]; omega\n" + "theorem pos2_print_depth_257 : (Fid2.aPrint (mkNestR29 257)).utf8ByteSize = 772 := by\n" + "  simpa using pos2_print_nest_len 257\n" + "#print axioms pos_data_str\n#print axioms pos_i64_ret_ovf\n#print axioms pos2_data_match\n#print axioms pos2_print_depth_257\n");
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(posLean, "sorry")))));
        const negPrep = xalStFidPrepNeg(tmpDir, "sound2", scoped, xalStFidNegLines(tab));
        const negPath = al_at(negPrep, 0n);
        const want = al_at(negPrep, 1n);
        writeFile(posPath, posLean);
        return [
          sym("run"),
          [["sound2_pos", posPath], ["sound2_neg", negPath]],
          [posPath, negPath, want, noSorrySrc]
        ];
      }
    }
  }
}

/** Evaluates the Lean kernel results for the soundness2 positive proofs and paired negative refutations. */
/** @caps (!io !exec) */
export function xalStFinishSoundness2(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("soundness-data-i64-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("soundness-data-i64-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const posPath = al_at(st, 0n);
    const negPath = al_at(st, 1n);
    const want = al_at(st, 2n);
    const noSorrySrc = al_at(st, 3n);
    const px = xalStGetLeanRes(leanBin, tmpDir, resMap, "sound2_pos", posPath, usePre);
    const nx = xalStGetLeanRes(leanBin, tmpDir, resMap, "sound2_neg", negPath, usePre);
    const nr = xalStFidEvalNeg(nx, want);
    const prc = nth(0n, px);
    const pout = nth(1n, px);
    const perr = nth(2n, px);
    const noSorryAx = xalStNoSorryAxP(pout, perr);
    const noWarn = xalStNoWarnP(pout, perr);
    const pass = (
      (prc === 0n)
        ? (
          al_truthy(al_at(nr, 0n))
            ? (al_truthy(noSorrySrc) ? (al_truthy(noSorryAx) ? noWarn : null) : null)
            : null
        )
        : null
    );
    return xalStReport(
      "soundness-data-i64-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 true runtime values proved; old false statements each refused: " + al_at(nr, 1n))
          : ("pos_rc=" + al_str(prc) + " pos_err=" + perr + " pos_out=" + pout + " " + al_at(nr, 1n))
      )
    );
  }
}

/** Prepares offline `->>` rejection checks and a live Lean kernel test verifying `->>` expansion and `cond` semantics. */
/** @caps !fs */
export function xalStPrepThread(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  const badOk = xalStAllRejectedP(
    [
      "(def b1 () (->>))",
      "(def b2 () (->> 1 42))",
      "(def b3 () (->> 1 quote))",
      "(def b4 () (->> 1 (let ((x 2)) x)))",
      "(def b5 () (->> 1 (->> 2)))",
      "(def b6 () (->> 1 (nil 2)))",
      "(def b7 () (->> 1 (42 2)))",
      "(def b8 () (->> 1 (+ 2) . 3))",
      "(def b9 () (->> 1 t))",
      "(def b10 (x) (case x ((1 . 2) 1) (else 0)))"
    ]
  );
  const impRes = (() => {
    const pr = xalParseLisp("(def b8 () (->> 1 (+ 2) . 3))");
    if (al_truthy(head(pr))) {
      const [ok, msg, _d, _l] = xalTranslateProgram(tail(pr), "ImpTest");
      return ((ok === null) ? xalStrContainsP(msg, "Malformed ->>") : null);
    } else {
      return null;
    }
  })();
  const cqOk = (() => {
    const pr = xalParseLisp("(def cq (x) (case x (quote (->> 1 (+ 2))) (else 0)))");
    if (al_truthy(head(pr))) {
      const [ok, _lc, _d, _l] = xalTranslateProgram(tail(pr), "CaseQuoteThread");
      return al_bool((!(ok === null)));
    } else {
      return null;
    }
  })();
  const src = ("(module mt (export run)\n" + "  (def add1 ((n i64)) -> i64 (+ n 1))\n" + "  (def run ((n i64)) -> i64 (->> n add1 (* 2))))\n" + "(import mt)\n" + "(def sub-from ((a i64) (b i64)) -> i64 (- a b))\n" + "(def pipe-test ((x i64)) -> i64\n" + "  (->> (->> x (+ 2)) (sub-from 20) mt/run))\n" + "(def pipe-id ((x i64)) -> i64 (->> x))\n" + "(def cond-t ((x i64)) -> i64 (cond ((= x 1) 10) (t 20)))\n" + "(def cond-shadow-else () (let ((else nil)) (cond (else 1) (t 2))))\n");
  const pres = xalParseLisp(src);
  if (((badOk === null) || (impRes === null) || (cqOk === null) || (head(pres) === null))) {
    return [
      sym("done"),
      null,
      ((badOk === null) ? "malformed ->> accepted" : ((impRes === null) ? "improper ->> wrong error" : ((cqOk === null) ? "case-quote ->> expansion skipped" : tail(pres))))
    ];
  } else if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const [ok, leanCode, dcnt, _lcnt] = xalTranslateProgramOpts(tail(pres), "ThreadTest", usePre);
    if ((ok === null)) {
      return [sym("done"), null, leanCode];
    } else {
      const p = (tmpDir + "/thread_test.lean");
      const full = (leanCode + xalStLeanModelScope("ThreadTest") + "\ntheorem st_thread_eval : ThreadTest.pipe_test_typed 5 = 28 ∧ ThreadTest.pipe_id_typed 42 = 42 ∧ ThreadTest.mt_run_typed 3 = 8 ∧ ThreadTest.cond_t_typed 2 = 20 ∧ ThreadTest.cond_shadow_else = .int 2 := by model_decide\n" + "#print axioms st_thread_eval\n");
      const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(full, "sorry")))));
      writeFile(p, full);
      return [sym("run"), [["thread_test", p]], [p, dcnt, noSorrySrc]];
    }
  }
}

/** Evaluates the Lean kernel result for the `->>` thread-last expansion self-test. */
/** @caps (!io !exec) */
export function xalStFinishThread(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("thread-last-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("thread-last-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const p = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const noSorrySrc = al_at(st, 2n);
    const rx = xalStGetLeanRes(leanBin, tmpDir, resMap, "thread_test", p, usePre);
    const rc = nth(0n, rx);
    const out = nth(1n, rx);
    const err = nth(2n, rx);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const noWarn = xalStNoWarnP(out, err);
    const pass = ((rc === 0n) ? (al_truthy(noSorrySrc) ? (al_truthy(noSorryAx) ? noWarn : null) : null) : null);
    return xalStReport(
      "thread-last-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 bad_rejected=8 defuns=" + al_str(dcnt))
          : ("rc=" + al_str(rc) + " err=" + err + " out=" + out)
      )
    );
  }
}

/**
 * Prepares the W5 regression self-test covering (1) nested dependent-`if` auto-discharge
 * (`agent-check`, mirroring `tests/regress/w5_lean_dependent_if_spec.aln`) and (2) a
 * `requires`-only helper (`caller`/`helper`) that lives solely in `_h_req*` hypotheses.
 * Guards the W5 `unfold` -> per-callee guarded `(try unfold <c> at *);` fix so a helper
 * absent from the main goal never aborts the Lean 4 `_spec` tactic again.
 */
/** @caps !fs */
export function xalStPrepDepIfReq(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const src = (";; (1) Nested dependent-if (agent-check) auto-discharge.\n" + "(def strict-eq ((x i64)) -> i64\n" + "  (requires (and (>= x -2) (<= x 1)))\n" + "  (ensures (and (>= result 0) (<= result 1)))\n" + "  (if (= x 1) 1 0))\n" + "(def strict-neq ((x i64)) -> i64\n" + "  (requires (and (>= x -2) (<= x 1)))\n" + "  (ensures (and (>= result 0) (<= result 1)))\n" + "  (if (= x 0) 1 0))\n" + "(def agent-check ((fw i64) (mode i64)) -> i64\n" + "  (requires (and (and (>= fw -2) (<= fw 1)) (and (>= mode -2) (<= mode 1))))\n" + "  (ensures (and (>= result 0) (<= result 1)))\n" + "  (if (= (strict-eq fw) 1) (strict-neq mode) 0))\n" + ";; (2) Helper called ONLY inside (requires ...), never in the body/ensures.\n" + ";; With bare `unfold caller_typed helper_typed`, Lean 4 aborts because\n" + ";; `helper_typed` does not occur in the main goal; guarded per-callee\n" + ";; `(try unfold <c> at *);` emission must keep this `_spec` sorry-free.\n" + "(def helper ((x i64)) -> i64 (+ x 1))\n" + "(def caller ((x i64)) -> i64\n" + "  (requires (> (helper x) 0))\n" + "  (ensures (>= result 0))\n" + "  (if (>= x 0) x 0))\n");
    const pres = xalParseLisp(src);
    if ((head(pres) === null)) {
      return [sym("done"), null, tail(pres)];
    } else {
      const [ok, leanCode, dcnt, lcnt] = xalTranslateProgramOpts(tail(pres), "W5DepIfReq", usePre);
      if ((ok === null)) {
        return [sym("done"), null, leanCode];
      } else {
        const lpath = (tmpDir + "/w5_dep_if_req.lean");
        const hasAgent = xalStrContainsP(leanCode, "theorem agent_check_spec");
        const hasCaller = xalStrContainsP(leanCode, "theorem caller_spec");
        const hasTryUnfold = xalStrContainsP(leanCode, "try unfold");
        const extraChecks = ("\n-- W5 dependent-if + requires-only helper axiom verification\n" + "#print axioms W5DepIfReq.strict_eq_spec\n" + "#print axioms W5DepIfReq.strict_neq_spec\n" + "#print axioms W5DepIfReq.agent_check_spec\n" + "#print axioms W5DepIfReq.caller_spec\n");
        const fullLean = (leanCode + xalStLeanModelScope("W5DepIfReq") + extraChecks);
        const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(fullLean, "sorry")))));
        writeFile(lpath, fullLean);
        return [
          sym("run"),
          [["w5_dep_if_req", lpath]],
          [lpath, dcnt, lcnt, hasAgent, hasCaller, hasTryUnfold, noSorrySrc]
        ];
      }
    }
  }
}

/**
 * Verifies the W5 nested-dependent-if and requires-only-helper `_spec` theorems pass Lean
 * with zero `sorryAx` and that the extractor emitted guarded `(try unfold ...);` tactics.
 */
/** @caps (!io !exec) */
export function xalStFinishDepIfReq(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("w5-dep-if-req-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("w5-dep-if-req-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const lpath = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const lcnt = al_at(st, 2n);
    const hasAgent = al_at(st, 3n);
    const hasCaller = al_at(st, 4n);
    const hasTryUnfold = al_at(st, 5n);
    const noSorrySrc = al_at(st, 6n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "w5_dep_if_req", lpath, usePre);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const noWarn = xalStNoWarnP(out, err);
    const pass = (
      (rc === 0n)
        ? (
          al_truthy(hasAgent)
            ? (
              al_truthy(hasCaller)
                ? (
                  al_truthy(hasTryUnfold)
                    ? (al_truthy(noSorrySrc) ? (al_truthy(noSorryAx) ? noWarn : null) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xalStReport(
      "w5-dep-if-req-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 theorems=4 defuns=" + al_str(dcnt) + " lean_lines=" + al_str(lcnt))
          : ("rc=" + al_str(rc) + " agent=" + (al_truthy(hasAgent) ? "t" : "nil") + " caller=" + (al_truthy(hasCaller) ? "t" : "nil") + " try_unfold=" + (al_truthy(hasTryUnfold) ? "t" : "nil") + " no_sorry=" + (al_truthy(noSorrySrc) ? "t" : "nil") + " no_warn=" + (al_truthy(noWarn) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/** Unit self-test for SCC and fuel membership across branching dependencies, cycles, and declaration orders. */
/** @caps !io */
export function xalStCallgraphCycles(): unknown {
  const diamond = [[sym("root")], [sym("left")], [sym("right")], [sym("leaf")]];
  const cg = mapPut(mapPut(mapPut(new Map(), sym("root"), [sym("left"), sym("right")]), sym("left"), [sym("leaf")]), sym("right"), [sym("leaf")]);
  const mixed = xalAppendFast(diamond, [[sym("wrapper")], [sym("first")], [sym("second")], [sym("self")]]);
  const mixedCg = mapPut(mapPut(mapPut(mapPut(cg, sym("wrapper"), [sym("first"), sym("leaf")]), sym("first"), [sym("second")]), sym("second"), [sym("first")]), sym("self"), [sym("self")]);
  const forward = xalFindCycles(mixed, mixedCg);
  const backward = xalFindCycles(reverse(mixed), mixedCg);
  const fuelCg = mapPut(mapPut(mapPut(mixedCg, sym("second"), [sym("first"), sym("helper")]), sym("helper"), [sym("self"), sym("leaf")]), sym("outer"), [sym("wrapper")]);
  const fuelOk = (() => {
    const [nf, mut] = xalFuelClosures(fuelCg, forward);
    return (
      al_bool((al_len(nf) === 6n)) &&
      (
        al_bool((al_len(mut) === 4n)) &&
        (
          al_bool(nf.has(sym("outer"))) &&
          (
            al_bool(nf.has(sym("wrapper"))) &&
            (
              al_bool(mut.has(sym("helper"))) &&
              (
                al_bool((!mut.has(sym("wrapper")))) &&
                (
                  al_bool((!nf.has(sym("leaf")))) &&
                  (
                    al_eq((nf.get(sym("first")) ?? null), sym("mutual")) &&
                    al_eq((mut.get(sym("self")) ?? null), sym("self"))
                  )
                )
              )
            )
          )
        )
      )
    );
  })();
  const pass = (
    al_truthy(fuelOk)
      ? (
        al_bool((al_len(xalFindCycles(diamond, cg)) === 0n)) &&
        (
          al_bool((al_len(xalFindCycles(reverse(diamond), cg)) === 0n)) &&
          (
            al_bool((al_len(forward) === 3n)) &&
            (
              al_eq((forward.get(sym("first")) ?? null), sym("mutual")) &&
              (
                al_eq((forward.get(sym("second")) ?? null), sym("mutual")) &&
                (
                  al_eq((forward.get(sym("self")) ?? null), sym("self")) &&
                  (
                    al_bool(((forward.get(sym("wrapper")) ?? null) === null)) &&
                    (
                      al_bool(((forward.get(sym("leaf")) ?? null) === null)) &&
                      (
                        al_bool((al_len(backward) === 3n)) &&
                        (
                          al_eq((backward.get(sym("first")) ?? null), sym("mutual")) &&
                          (
                            al_eq((backward.get(sym("second")) ?? null), sym("mutual")) &&
                            (
                              al_eq((backward.get(sym("self")) ?? null), sym("self")) &&
                              (
                                al_bool(((backward.get(sym("wrapper")) ?? null) === null)) &&
                                al_bool(((backward.get(sym("leaf")) ?? null) === null))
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
      : null
  );
  return xalStReport(
    "callgraph-cycles",
    pass,
    (
      al_truthy(pass)
        ? "diamond, mutual and self recursion in both declaration orders; fuel closure stays in its partition"
        : "incorrect cycle or fuel membership"
    )
  );
}

/** Regression suite covering R5 soundness fixes (match nil fallthrough, NaN equal/map guards, quoted #(...) vecs, and ->> parity). */
/** @caps !io */
export function xalStR5Soundness(): unknown {
  const src1 = "(def match-fall (x) (if (match x (1 10)) 100 200)) (def match-fall-null (x) (null (match x (1 10))))";
  const p1 = xalParseLisp(src1);
  const r1 = (
    al_truthy(head(p1))
      ? (() => {
        const [ok, lc, _dc, _lc] = xalTranslateProgram(tail(p1), "R5M");
        return (
          al_truthy(ok)
            ? (
              (!(al_truthy(xalStrContainsP(lc, "AVal.err \"match-failure\""))))
                ? xalStrContainsP(lc, "then (AVal.int 10) else AVal.nil")
                : null
            )
            : null
        );
      })()
      : null
  );
  const src2 = ("(def nan-eq-self () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z))) (equal nan nan)))\n" + "(def nan-f32v-eq () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z)) (v (f32-vec-from-list (list nan)))) (equal v v)))\n");
  const p2 = xalParseLisp(src2);
  const r2 = (
    al_truthy(head(p2))
      ? (() => {
        const [ok, lc, _dc, _lc] = xalTranslateProgram(tail(p2), "R5N");
        return (
          al_truthy(ok)
            ? (
              al_truthy(xalStrContainsP(lc, "aF64IsNaN"))
                ? (
                  al_truthy(xalStrContainsP(lc, "aF32IsNaN"))
                    ? (
                      al_truthy(xalStrContainsP(lc, "aHasNaN"))
                        ? (
                          al_truthy(xalStrContainsP(lc, "aUnmodelled \"equal-nan\""))
                            ? (
                              al_truthy(xalStrContainsP(lc, "aUnmodelled \"map-get-nan\""))
                                ? (
                                  al_truthy(xalStrContainsP(lc, "aUnmodelled \"map-put-nan\""))
                                    ? (
                                      al_truthy(xalStrContainsP(lc, "aUnmodelled \"map-has-nan\""))
                                        ? (
                                          al_truthy(xalStrContainsP(lc, "aUnmodelled \"map-del-nan\""))
                                            ? (
                                              al_truthy(xalStrContainsP(lc, "aUnmodelled \"assoc-nan\""))
                                                ? xalStrContainsP(lc, "aUnmodelled \"member-nan\"")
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
  );
  const src3 = "(def vec-eval-test (x) #((+ x 1) 2)) (def vec-div0 () #((/ 1 0))) (def vec-impure () #((print 1)))";
  const p3 = xalParseLisp(src3);
  const r3 = (
    al_truthy(head(p3))
      ? (() => {
        const [ok, lc, _dc, _lc] = xalTranslateProgram(tail(p3), "R5V");
        return (
          al_truthy(ok)
            ? (
              (!(al_truthy(xalStrContainsP(lc, "aAdd __xal_var_x"))))
                ? xalStrContainsP(
                  lc,
                  "(AVal.vec [(AVal.pair (AVal.sym \"+\") (AVal.pair (AVal.sym \"x\") (AVal.pair (AVal.int 1) AVal.nil))), (AVal.int 2)])"
                )
                : null
            )
            : null
        );
      })()
      : null
  );
  const r4 = xalStAllRejectedP(["(def f (x) (->> x t))", "(def f (x) (->> x (defmacro a)))", "(def f (x) (->> x (quasiquote a)))"]);
  const pass = (al_truthy(r1) ? (al_truthy(r2) ? (al_truthy(r3) ? r4 : null) : null) : null);
  return xalStReport(
    "r5-soundness-regression",
    pass,
    (
      al_truthy(pass)
        ? "R5-1 match nil fallthrough, R5-2 NaN equal aUnmodelled, R5-3 quoted #(...) vec, R4-13 ->> parity"
        : ("r1=" + (al_truthy(r1) ? "t" : "nil") + " r2=" + (al_truthy(r2) ? "t" : "nil") + " r3=" + (al_truthy(r3) ? "t" : "nil") + " r4=" + (al_truthy(r4) ? "t" : "nil"))
    )
  );
}

/** Verifies that every negative test snippet parses and fails translation with an error containing `needle`. */
export function xalStAllRejectedWithP(srcs: unknown, needle: unknown): unknown {
  if ((srcs === null)) {
    return true;
  } else {
    return xalLetOkNil(
      p(xalParseLisp(head(srcs)))(),
      (() => {
        const [ok, msg, _dc, _lc] = xalTranslateProgram(p, "RejectTest");
        if (((ok === null) && al_truthy(xalStrContainsP(msg, needle)))) {
          return xalStAllRejectedWithP(tail(srcs), needle);
        } else {
          return null;
        }
      })()
    );
  }
}

/** Build the well-typed Wave 2 fixture for extraction and Lean kernel checking. */
// local
function xalStWave2PositiveSrc(): string {
  return ("(type TopScore i64)\n" + "(module TopRefMod\n" + "  (export WrapTop make-WrapTop WrapTop-v get-top)\n" + "  (struct WrapTop (v TopScore))\n" + "  (def get-top ((w WrapTop)) -> TopScore (WrapTop-v w)))\n" + "(module ResMod\n" + "  (export mod-res-tp)\n" + "  (def (mod-res-tp result) ((xs (list result))) -> (list result) xs))\n" + "(module M\n" + "  (export MScore MTable mswap mbump)\n" + "  (type MScore i64)\n" + "  (type (MTable v) (map str v))\n" + "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n" + "    (cons (cdr p) (car p)))\n" + "  (def mbump ((s MScore (> s 0))) -> (MScore (> result 1))\n" + "    (+ s 1)))\n" + "(module N\n" + "  (import M :as mm)\n" + "  (export use-m MBox make-MBox MBox-v)\n" + "  (struct MBox (v mm/MScore))\n" + "  (def use-m ((s mm/MScore (> s 0))) -> (mm/MScore (> result 1))\n" + "    (mm/mbump s)))\n" + "(import M)\n" + "(import N :only (use-m))\n" + "(import TopRefMod :as tr)\n" + "(import ResMod :as rm)\n" + "(type Score i64)\n" + "(type Env (map str i64))\n" + "(type (Table v) (map str v))\n" + "(type ScoreTable (Table Score))\n" + "(type (Pair2 x) (pair x x))\n" + "(type (Quad x) (Pair2 (Pair2 x)))\n" + "(type Thunk (fn () Score))\n" + "(type BinOp (fn (Score Score) Score))\n" + "(struct Player (name str) (score Score) (bag (Table Score)))\n" + "(struct SingleScore (val Score))\n" + "(struct Hook (run (fn () i64)) (prio Score))\n" + "(struct ShadowT (a i64))\n" + "(data Outcome (Win (pts Score)) (Lose (env Env)))\n" + "(data (WOpt a) (WNone) (WSome (v a)))\n" + "(type (WWrap x) (WOpt x))\n" + "(def (id a) ((x a)) -> a x)\n" + "(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n" + "(def (id-let a) ((x a)) -> a (let (((tmp a) x)) tmp))\n" + "(def- (local-second a b) ((x a) (y b)) -> b y)\n" + "(defun (dup a) ((x a)) -> (pair a a) (cons x x))\n" + "(defun-local (snd-pair a b) ((p (pair a b))) -> b (cdr p))\n" + "(def (quad-id a) ((q (Quad a))) -> (Quad a) q)\n" + "(def (id-res-tp result) ((xs (list result))) -> (list result) xs)\n" + "(def (len-shadow ShadowT) ((xs (list ShadowT))) -> (i64 (>= result 0)) (length xs))\n" + "(def wrap-wopt ((w (WWrap a))) -> (WWrap (WOpt a)) (WSome w))\n" + "(def is-nonempty ((xs list)) -> bool (not (null xs)))\n" + "(def list-ref-pred ((xs list)) -> (list (is-nonempty result))\n" + "  (requires (not (null xs)))\n" + "  xs)\n" + "(def add-scores ((a Score (> a 0)) (b Score (> b 0))) -> (Score (> result 0))\n" + "  (let (((s Score) (+ a b))) s))\n" + "(def outcome-pts ((o Outcome)) -> Score\n" + "  (match o ((Win p) p) ((Lose _) 0)))\n" + "(def env-get ((e Env)) -> Score (get-or e \"hp\" 0))\n" + "(def tbl-get ((tb ScoreTable)) -> Score (get-or tb \"k\" 0))\n" + "(def use-unqual ((s MScore) (tb (MTable MScore))) -> MScore (+ s (get-or tb \"x\" 0)))\n" + "(def keep-thunk ((f (fn () i64))) -> (fn () i64) f)\n" + "(def keep-binop ((f (fn (i64 i64) i64)) (x i64)) -> i64 (+ x 1))\n" + "(def keep-alias-fn ((f Thunk) (g BinOp)) -> (pair Thunk BinOp) (cons f g))\n" + "(def (keep-poly-fn a b) ((f (fn (a b) a))) -> (fn (a b) a) f)\n" + "(def dyn-binop ((f (fn (i64 i64) i64)) (a i64) (b i64)) -> i64 !dyn (funcall f a b))\n" + "(law id-self (x) (id x) x)\n" + "(law swap-involutive (x y) (swap (swap (cons x y))) (cons x y))\n" + "(law id-let-self (x) (id-let x) x)\n" + "(law dup-swap (x) (swap (dup x)) (dup x))\n" + "(law mod-swap-invol (x y) (mswap (mswap (cons x y))) (cons x y))\n");
}

/** Prepares offline Wave 2 negative checks and a live Lean 4.36.0 kernel suite for polymorphic defs, type aliases, and fn types. */
/** @caps !fs */
export function xalStPrepWave2(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  const cycOk = xalStAllRejectedWithP([
    "(type A A) (def f ((x i64)) -> i64 x)",
    "(type A (list A)) (def f ((x i64)) -> i64 x)",
    "(type A B) (type B A) (def f ((x i64)) -> i64 x)",
    "(type (F a) (list (F a))) (def f ((x i64)) -> i64 x)",
    "(type (A x) (B x)) (type (B y) (list (A y))) (def f ((x i64)) -> i64 x)",
    "(type A (fn (A) i64)) (def f ((x i64)) -> i64 x)",
    "(module M (type A B) (type B A) (def f ((x i64)) -> i64 x))"
  ], "Type error: cyclic type alias");
  const dosOk = xalStAllRejectedWithP(["(type (D0 x) (pair x x)) (type (D1 x) (D0 (D0 x))) (type (D2 x) (D1 (D1 x))) (type (D3 x) (D2 (D2 x))) (type (D4 x) (D3 (D3 x))) (type (D5 x) (D4 (D4 x))) (def f ((x (D5 i64))) -> i64 0)"], "Type error: type alias expansion limit exceeded");
  const terrOk = xalStAllRejectedWithP([
    "(type (Table v) (map str v)) (def f ((x Table)) -> i64 0)",
    "(type (Table v) (map str v)) (def f ((x (Table i64 str))) -> i64 0)",
    "(type (Table v) (map str v)) (def f ((x (Table))) -> i64 0)",
    "(type Score i64) (def f ((x (Score i64))) -> i64 0)",
    "(type Score i64) (def f ((x (Score))) -> i64 0)",
    "(type Score) (def f ((x i64)) -> i64 x)",
    "(type Score i64 str) (def f ((x i64)) -> i64 x)",
    "(type (Bad) i64) (def f ((x i64)) -> i64 x)",
    "(type (Bad a a) (pair a a)) (def f ((x i64)) -> i64 x)",
    "(type i64 str) (def f ((x i64)) -> i64 x)",
    "(type Foo i64) (type Foo str) (def f ((x i64)) -> i64 x)",
    "(type Foo i64) (struct Foo (x i64))",
    "(type Bad UnknownType) (def f ((x i64)) -> i64 x)",
    "(type BadNil nil) (def f ((x i64)) -> i64 x)",
    "(type BadT t) (def f ((x i64)) -> i64 x)",
    "(type BadWc _) (def f ((x i64)) -> i64 x)",
    "(def (bad) ((x i64)) -> i64 x)",
    "(def (bad a a) ((x a)) -> a x)",
    "(def (bad i64) ((x i64)) -> i64 x)",
    "(def (bad !io) ((x i64)) -> i64 x)",
    "(def (bad !vec) ((x i64)) -> i64 x)",
    "(type (Bad !io) i64)",
    "(def (bad a/b) ((x i64)) -> i64 x)",
    "(def (bad 123) ((x i64)) -> i64 x)",
    "(def (bad a . b) ((x a)) -> a x)",
    "(module M (def (bad) ((x i64)) -> i64 x))"
  ], "Type error:");
  const leakOk = xalStAllRejectedP(
    [
      "(def (id q) ((x q)) -> q x) (def leaked ((x q)) -> q x)",
      "(def (id q) ((x q)) -> q x) (def leaked-let ((x i64)) -> i64 (let (((y q) x)) y))",
      "(type (Table v) (map str v)) (def leaked-tp ((x v)) -> v x)",
      "(def bad-fn1 ((f (fn i64 i64))) -> i64 0)",
      "(def bad-fn2 ((f (fn (i64)))) -> i64 0)",
      "(module M (export f) (type Secret i64) (def f ((x Secret)) -> Secret x)) (import M :as m) (def leak ((x m/Secret)) -> i64 x)",
      "(def bad-nb1 ((v (!vec (!map str i64)))) -> i64 0)",
      "(def bad-nb2 ((v (vec (!vec i64)))) -> i64 0)",
      "(def bad-nb3 ((v (vec !vec))) -> i64 0)",
      "(def bad-nb4 ((v (map str !map))) -> i64 0)",
      "(def bad-nb5 ((v (!list i64))) -> i64 0)",
      "(def bad-arg-nil ((v (vec nil))) -> i64 0)",
      "(def bad-arg-t ((v (list t))) -> i64 0)",
      "(def bad-arg-wc ((v (pair i64 _))) -> i64 0)",
      "(def bad-fn-nil ((f (fn (nil) i64))) -> i64 0)",
      "(struct BadBang1 (v (!vec i64)))",
      "(struct BadBang2 (m (!map str i64)))",
      "(struct BadBang3 (v !vec))",
      "(type UV (!vec i64)) (struct BadBangAlias (v UV))",
      "(struct Foo (a i64)) (def (id Foo) ((x Foo)) -> Foo (ensures (= (Foo-a result) (Foo-a x))) x)",
      "(data Foo (MkFoo (a i64))) (def (id Foo) ((x Foo)) -> Foo (ensures (equal result x)) x)",
      "(data BadDataBang1 (Mk (v (!vec i64))))",
      "(data BadDataBang2 (Mk (v !vec)))",
      "(type UV (!vec i64)) (data BadDataBangAlias (Mk (v UV)))",
      "(def bad-ret1 () -> (list (Bogus)) nil)",
      "(def bad-ret2 () -> (vec (Bogus)) (vec))",
      "(def bad-ret3 () -> (vec (!vec i64)) (vec))",
      "(def bad-ret4 () -> (map (Bogus)) (map))",
      "(type UV (!vec i64)) (def bad-ret5 () -> (vec UV) (vec))",
      "(module M (def bad-ret-mod () -> (vec (Bogus)) (vec)))",
      "(struct (Box a) (v a)) (def bad-ret6 () -> (Box (Bogus)) (make-Box 1))",
      "(def bad-val0 () -> (values) 0)",
      "(def bad-st1 ((x (struct (list i64)))) -> i64 0)",
      "(module M (def bad-val0-m () -> (values) 0))",
      "(module M (def bad-st1-m ((x (struct (list i64)))) -> i64 0))",
      "(data (Opt a) (OEmpty) (OSome (v a))) (def (f b) ((x a)) -> b x)"
    ]
  );
  const src = xalStWave2PositiveSrc();
  const pres = xalParseLisp(src);
  if (((cycOk === null) ||
    (dosOk === null) ||
    (terrOk === null) ||
    (leakOk === null) ||
    (head(pres) === null))) {
    return [
      sym("done"),
      null,
      ((cycOk === null) ? "cyclic type alias not rejected with expected error" : ((dosOk === null) ? "exponential type alias bomb not rejected with limit error" : ((terrOk === null) ? "arity mismatch or malformed header not rejected with Type error" : ((leakOk === null) ? "leaked type param, nested !, bad data !, bad ret, or malformed fn type not rejected" : tail(pres)))))
    ];
  } else if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const [ok, leanCode, dcnt, _lcnt] = xalTranslateProgramOpts(tail(pres), "Wave2Test", usePre);
    if ((ok === null)) {
      return [sym("done"), null, leanCode];
    } else {
      const p = (tmpDir + "/wave2_test.lean");
      const full = (leanCode + xalStLeanModelScope("Wave2Test") + "\ntheorem st_wave2_eval :\n" + "    Wave2Test.id (.int 7) = .int 7 ∧\n" + "    Wave2Test.swap (.pair (.int 1) (.str \"a\")) = .pair (.str \"a\") (.int 1) ∧\n" + "    Wave2Test.add_scores_typed 3 4 (by omega) (by omega) = 7 ∧\n" + "    Wave2Test.outcome_pts_typed (Wave2Test.Outcome.win 99) = 99 ∧\n" + "    Wave2Test.m_mbump_typed 41 (by omega) = 42 ∧\n" + "    Wave2Test.n_use_m_typed 41 (by omega) = 42 ∧\n" + "    Wave2Test.toprefmod_get_top_typed (Wave2Test.ToprefmodWraptop.mk 77) = 77 ∧\n" + "    Wave2Test.len_shadow_typed [.int 1, .str \"b\"] = 2 ∧\n" + "    Wave2Test.m_mswap (.pair (.int 2) (.int 3)) = .pair (.int 3) (.int 2) := by model_decide\n" + "#print axioms st_wave2_eval\n");
      const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(full, "sorry")))));
      const hasSpecs = (
        al_truthy(xalStrContainsP(leanCode, "theorem add_scores_spec"))
          ? (
            al_truthy(xalStrContainsP(leanCode, "theorem m_mbump_spec"))
              ? (
                al_truthy(xalStrContainsP(leanCode, "theorem n_use_m_spec"))
                  ? (
                    al_truthy(xalStrContainsP(leanCode, "theorem len_shadow_spec"))
                      ? (
                        al_truthy(xalStrContainsP(leanCode, "def len_shadow_typed (__xal_var_xs : List AVal) : Int"))
                          ? (
                            al_truthy(xalStrContainsP(leanCode, "theorem law_swap_involutive"))
                              ? xalStrContainsP(leanCode, "theorem law_mod_swap_invol")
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
      writeFile(p, full);
      return [sym("run"), [["wave2_test", p]], [p, dcnt, noSorrySrc, hasSpecs]];
    }
  }
}

/** Evaluates the Lean 4.36.0 kernel result for the Wave 2 Haskell-style typing parity self-test. */
/** @caps (!io !exec) */
export function xalStFinishWave2(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("wave2-typing-parity-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("wave2-typing-parity-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const p = al_at(st, 0n);
    const dcnt = al_at(st, 1n);
    const noSorrySrc = al_at(st, 2n);
    const hasSpecs = al_at(st, 3n);
    const rx = xalStGetLeanRes(leanBin, tmpDir, resMap, "wave2_test", p, usePre);
    const rc = nth(0n, rx);
    const out = nth(1n, rx);
    const err = nth(2n, rx);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const noWarn = xalStNoWarnP(out, err);
    const pass = (
      (rc === 0n)
        ? (
          al_truthy(noSorrySrc)
            ? (al_truthy(noSorryAx) ? (al_truthy(noWarn) ? hasSpecs : null) : null)
            : null
        )
        : null
    );
    return xalStReport(
      "wave2-typing-parity-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 warns=0 neg_rejected=68 defuns=" + al_str(dcnt))
          : ("rc=" + al_str(rc) + " has_specs=" + (al_truthy(hasSpecs) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

/**
 * Types-audit (V-01..V-10) sound positives: payload/field arithmetic with validated ints, guarded boundaries, bool
 * truthiness, explicit-ctor matches, non-negative decreases, inductive binder capture, double-paren structs.
 */
export function xalStTaPosSrc(): unknown {
  return ("(data (Opt a) (ONone) (OSome (val a)))\n" + "(struct (Bx a) (val a))\n" + "(data Lst (Empty) (Link (h i64) (tl Lst)))\n" + "(data Tk (TNum (n i64)) (TStr (s str)))\n" + "(data (Res ok err) (ROk (val ok)) (RErr (err err)))\n" + "(struct Pt2 ((x i64) (y i64)))\n" + "(type (Wrap a) (list a))\n" + "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n" + "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n" + "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n" + "(def opt-add ((o (Opt i64)) (k i64 (and (>= k 0) (< k 10)))) -> (i64 (>= result 0))\n" + "  (match o ((ONone) k) ((OSome n) (if (< n 0) k (+ n k)))))\n" + "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (Bx-val b))) (if (< x 1) 1 x)))\n" + "(def str-len-ok2 ((s str)) -> (i64 (>= result 0)) (len s))\n" + "(def bx-str-len ((b (Bx str))) -> (i64 (>= result 0)) (str-len-ok2 (Bx-val b)))\n" + "(def b-truth ((b bool) (x i64 (and (>= x 0) (< x 1000)))) -> (i64 (>= result 0)) (if b x (+ x 1)))\n" + "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (+ 1 (lst-len tl)))))\n" + "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n" + "(def res-or ((r (Res i64 str))) -> (i64 (>= result 0)) (match r ((ROk v) (if (< v 0) 0 v)) ((RErr _) 0)))\n" + "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n" + "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n" + "(def pt2-x0 ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0)) (pt2-x p))\n" + "(def wrap-id ((xs (Wrap i64))) -> (Wrap i64) xs)\n" + "(data P2or (Pr2 (a i64) (b i64)))\n" + "(data Qor (QA (x i64) (y i64)) (QC))\n" + "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n" + "(def or-guard-multi () -> (i64 (= result 2))\n" + "  (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n" + "(def or-guard-g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0)))\n" + "(law or-guard-g-59 () (or-guard-g (list 5 9)) 0)\n" + "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n" + "(data T2g (A2g (h i64) (tt T2g)) (B2g (h i64) (tt T2g)) (E2g))\n" + "(def guard-shadow-pick ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" + "  (requires (and (>= n 2000) (< n 3000)))\n" + "  (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))\n" + "(def guard-shadow-ung-first ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" + "  (requires (and (>= n 2000) (< n 3000)))\n" + "  (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))\n" + "(def guard-shadow-scrut () -> (i64 (= result 3))\n" + "  (let ((l (Link 5 (Link 6 (Empty)))))\n" + "    (match l ((Link h l) :when (> h 100) 1) ((Link h l2) :when (> h 5) 2) (_ 3))))\n" + "(def guard-shadow-or () -> (i64 (= result 3))\n" + "  (let ((l (A2g 5 (B2g 6 (E2g)))))\n" + "    (match l ((or (A2g h l) (B2g h l)) :when (> h 100) 1) ((or (A2g h l2) (B2g h l2)) :when (> h 5) 2) (_ 3))))\n" + "(def guard-shadow-irref ((o i64) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" + "  (requires (and (>= n 2000) (< n 3000)))\n" + "  (match o (n :when (> n 1000) 0) (_ n)))\n" + "(def guard-shadow-struct ((p Pt2) (x i64)) -> (i64 (or (= result 0) (= result x)))\n" + "  (requires (and (>= x 2000) (< x 3000)))\n" + "  (match p ((Pt2 x y) :when (> x 1000) 0) (_ x)))\n" + "(def guard-shadow-nested ((a (Opt i64)) (b (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" + "  (requires (and (>= n 2000) (< n 3000)))\n" + "  (match a ((OSome n) :when (match b ((OSome n) :when (> n 1000) t) (_ nil)) 0) ((OSome _) n) ((ONone) 0)))\n" + "(def guard-shadow-aval (o n) (match o (n :when (> n 1000) 0) (_ n)))\n" + "(law guard-shadow-aval-fall () (guard-shadow-aval 7 2500) 2500)\n" + "(law guard-shadow-aval-hit () (guard-shadow-aval 1500 2500) 0)\n" + "(def guard-shadow-aval-or (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n)))\n" + "(law guard-shadow-aval-or-fall () (guard-shadow-aval-or (cons 7 9) 2500) 2500)\n" + "(law guard-shadow-aval-or-hit () (guard-shadow-aval-or (cons 1500 9) 2500) 0)\n" + "(def guard-let-rhs ((x i64)) -> (i64 (>= result 20))\n" + "  (let ((v (match x (a :when (> a 100) 1) (_ 2)))) (if (= v 2) 20 30)))\n" + "(def guard-outer-scrut ((x i64)) -> (i64 (>= result 10))\n" + "  (match (match x (a :when (> a 100) 1) (_ 2)) (1 10) (_ 20)))\n" + "(def guard-take-pos ((xs Lst)) -> (i64 (>= result 0))\n" + "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ 1 (guard-take-pos tl))) ((Link _ _) 0)))\n" + "(def guard-take-pos-rec ((xs Lst)) -> i64\n" + "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ h (guard-take-pos-rec tl))) ((Link _ tl) (guard-take-pos-rec tl))))\n" + "(data Tree3g (Leaf3g) (NodeAg (v i64) (s Tree3g)) (NodeBg (s Tree3g)))\n" + "(def guard-count-a ((tr Tree3g)) -> (i64 (>= result 0))\n" + "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a s))) ((NodeAg _ _) 0) ((NodeBg _) 0)))\n" + "(def guard-count-a-rec ((tr Tree3g)) -> i64\n" + "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a-rec s))) ((NodeAg _ s) (guard-count-a-rec s)) ((NodeBg s) (guard-count-a-rec s))))\n" + "(def guard-cd ((m i64) (n i64)) -> (i64 (= result 0))\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (match m (k :when (> k 100) 0) (_ (if (> n 0) (guard-cd m (- n 1)) 0))))\n" + "(def u8-ref-set ((buf !u8-vec) (b i64)) -> i64 (requires (and (> (u8-vec-len buf) 0) (>= b 0) (<= b 255))) (ensures (= result b)) (u8-vec-ref (u8-vec-set buf 0 b) 0))\n" + "(def i32-ref-set ((buf !i32-vec) (v i64)) -> i64 (requires (and (> (i32-vec-len buf) 0) (>= v -2147483648) (<= v 2147483647))) (ensures (= result v)) (i32-vec-ref (i32-vec-set buf 0 v) 0))\n");
}

/**
 * Types-audit negatives refused at extraction: equal/eq and two-unvalidated arithmetic on payloads/fields/bools,
 * catch-all arms and `len` on unvalidated values, compiler-split refinements mentioning `result` (V-03), literal
 * patterns (F1) and struct patterns (F3) on unvalidated values.
 */
export function xalStTaExtractNegs(): unknown {
  return [
    "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
    "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
    "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
    "(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match v (0 1) (_ 1)))))",
    "(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
    "(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
    "(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
    "(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
    "(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
    "(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
    "(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
    "(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 1)) (if (equal (Bx-val b) (Bx-val b)) 1 0))",
    "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome n) (if (= n n) 1 0))))",
    "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64)) (p (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome a) (match p ((ONone) 1) ((OSome b) (if (= (+ a b) (+ b a)) 1 0))))))",
    "(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
    "(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
    "(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
    "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
    "(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
    "(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
    "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
    "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
    "(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
    "(struct (Bx a) (val a)) (def f ((b (Bx str))) -> (i64 (>= result 0)) (len (Bx-val b)))",
    "(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
    "(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
    "(data (Result o e) (Ok (v o)) (Err (e e))) (data (Opt a) (ONone) (OSome (val a))) (def f ((x i64)) -> (Opt (Result i64 str)) (ONone))",
    "(def boom ((m i64) (n i64)) -> (i64 (= result result)) (match m (n :when (= n 0) 0) (_ (/ 10 n))))",
    "(struct Pt (x i64) (y i64)) (def boom2 ((p Pt) (x i64)) -> (i64 (= result result)) (match p ((Pt x y) :when (= x 0) 0) (_ (/ 10 x))))"
  ];
}

/**
 * Negatives that extract but whose spec theorem the Lean kernel must refute: no fix61 range on payloads or generic
 * fields (V-02/V-05), decreases measures that are not provably non-negative on entry (V-06), a guarded `or` clause
 * retried per alternative (F2, typed and AVal/law models), no integer identity on two unvalidated ints (F1), and
 * shadowed `:when` guard continuations in typed and AVal models (single arm, unguarded-first, irrefutable var/struct,
 * scrutinee shadowing, and guarded `(or ...)` groups).
 */
export function xalStTaKernelNegs(): unknown {
  return [
    "(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
    "(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
    "(def g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0))) (law g-59 () (g (list 5 9)) 9)",
    "(data (Opt a) (ONone) (OSome (val a))) (def pick ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))",
    "(data (Opt a) (ONone) (OSome (val a))) (def pick2 ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))",
    "(data Lst (Nl) (Cns (h i64) (tl Lst))) (def f () -> (i64 (= result 2)) (let ((l (Cns 5 (Cns 6 (Nl))))) (match l ((Cns h l) :when (> h 100) 1) ((Cns h l2) :when (> h 5) 2) (_ 3))))",
    "(data T2 (A2 (h i64) (tt T2)) (B2 (h i64) (tt T2)) (E2)) (def k () -> (i64 (= result 2)) (let ((l (A2 5 (B2 6 (E2))))) (match l ((or (A2 h l) (B2 h l)) :when (> h 100) 1) ((or (A2 h l2) (B2 h l2)) :when (> h 5) 2) (_ 3))))",
    "(def f ((o i64) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o (n :when (> n 1000) 0) (_ n)))",
    "(struct Pt (x i64) (y i64)) (def spick ((p Pt) (x i64)) -> (i64 (<= result 1000)) (requires (and (>= x 2000) (< x 3000))) (match p ((Pt x y) :when (> x 1000) 0) (_ x)))",
    "(def k (o n) (match o (n :when (> n 1000) 0) (_ n))) (law k-capture () (k 7 2500) 7)",
    "(def ko (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n))) (law ko-capture () (ko (cons 7 9) 2500) 7)",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
    "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 0)) (match o ((ONone) 0) ((OSome n) (if (> n 1152921504606846975) 1 0))))",
    "(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 0)) (if (> (Bx-val b) 1152921504606846975) 1 0))",
    "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
    "(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
    "(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
    "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)"
  ];
}

/**
 * Emit a few independently extracted negatives under distinct namespaces with a single prelude import.
 * Record half-open source line spans; a missing extraction invalidates the batch, not a kernel result.
 */
// local
function xalStNegChunk(srcs: readonly string[], prefix: string, idx: bigint, remaining: bigint, line: bigint, texts: readonly string[], spans: readonly [bigint, bigint][]): readonly unknown[] | null {
  if (((srcs === null) || (remaining === 0n))) {
    return [srcs, idx, bytesConcat(reverse(texts)), reverse(spans)];
  } else {
    const pr = xalParseLisp(head(srcs));
    if ((head(pr) === null)) {
      return null;
    } else {
      const [ok, code, _dc, _lc] = xalTranslateProgramOpts(tail(pr), (prefix + al_str(idx)), true);
      const start = (al_truthy(ok) ? stringFind(code, "namespace ", 0n) : -1n);
      if ((start < 0n)) {
        return null;
      } else {
        const text = (al_sub(code, start, al_len(code)) + "\n");
        const next = xalStCountNl(text, 0n, al_len(text), line);
        return xalStNegChunk(tail(srcs), prefix, al_wrap((idx + 1n)), al_wrap((remaining - 1n)), next, cons(text, texts), cons(cons(line, next), spans));
      }
    }
  }
}

/** Build N literal integer match arms `(0 0) ... (N-1 N-1)` tail-recursively for wide-match self-test fixtures. */
// local
function xalStWideMatchArms(i: bigint, n: bigint, acc: readonly string[]): string {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalStWideMatchArms(al_wrap((i + 1n)), n, cons(("(" + al_str(i) + " " + al_str(i) + ") "), acc));
  }
}

/** Build N small typed defs `(def g0 ((x i64)) -> i64 (fx+ x 0)) ...` for O(N) `tsigs`-cache regression testing. */
// local
function xalStManyTypedDefs(i: bigint, n: bigint, acc: readonly string[]): string {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalStManyTypedDefs(al_wrap((i + 1n)), n, cons(("(def g" + al_str(i) + " ((x i64)) -> i64 (fx+ x " + al_str(i) + "))\n"), acc));
  }
}

/** Build a D-deep nested call string `open...open + leaf + close...close` in O(D) for regression tests. */
// local
function xalStNestStr(open: string, d: bigint, leaf: string, close: string, pfxs: readonly string[], sfxs: readonly string[]): string {
  if ((d <= 0n)) {
    return bytesConcat(xalRevAppend(pfxs, cons(leaf, sfxs)));
  } else {
    return xalStNestStr(open, al_wrap((d - 1n)), leaf, close, cons(open, pfxs), cons(close, sfxs));
  }
}

/** Verify wide `match` extraction (1500 arms), 600 typed defs, and 1500-deep arithmetic/fix61 trees run in O(N). */
/** @caps !io */
export function xalStWideMatch(): unknown {
  const arms = xalStWideMatchArms(0n, 1500n, null);
  const s1 = ("(def wm ((x i64)) -> i64 (match x " + arms + "(_ 0)))\n");
  const s2 = ("(def wm ((x i64)) -> i64 (match x " + arms + "(_ 1)))\n");
  const s3 = xalStManyTypedDefs(0n, 600n, null);
  const s4 = ("(def da (x) " + xalStNestStr("(+ 1 ", 1500n, "x", ")", null, null) + ")\n" + "(def dfx ((x i64)) -> i64 " + xalStNestStr("(fx+ 1 ", 1500n, "x", ")", null, null) + ")\n");
  const s5 = "(def bad ((x int)) -> i64 (fx+ (+ x 1) 2))\n";
  const p1 = xalParseLisp(s1);
  const p2 = xalParseLisp(s2);
  const p3 = xalParseLisp(s3);
  const p4 = xalParseLisp(s4);
  const p5 = xalParseLisp(s5);
  const ok = (
    (al_truthy(head(p1)) &&
      al_truthy(head(p2)) &&
      al_truthy(head(p3)) &&
      al_truthy(head(p4)) &&
      al_truthy(head(p5)))
      ? (() => {
        const [ok1, c1, _d1, _l1] = xalTranslateProgramOpts(tail(p1), "WideMatch1", true);
        const [ok2, c2, _d2, _l2] = xalTranslateProgramOpts(tail(p2), "WideMatch2", true);
        const [ok3, c3, d3, _l3] = xalTranslateProgramOpts(tail(p3), "WideTyped", true);
        const [ok4, c4, _d4, _l4] = xalTranslateProgramOpts(tail(p4), "DeepArith", true);
        const [ok5, e5, _d5, _l5] = xalTranslateProgramOpts(tail(p5), "DeepArithNeg", true);
        const i1 = (al_truthy(ok1) ? stringFind(c1, "match:", 0n) : -1n);
        const i2 = (al_truthy(ok2) ? stringFind(c2, "match:", 0n) : -1n);
        return (
          al_truthy(ok1)
            ? (
              al_truthy(ok2)
                ? (
                  al_truthy(ok3)
                    ? (
                      al_truthy(ok4)
                        ? (
                          (!al_truthy(ok5))
                            ? (
                              al_truthy(xalStrContainsP(e5, "fixnum-only operator fx+"))
                                ? (
                                  (d3 === 600n)
                                    ? (
                                      al_truthy(xalStrContainsP(c3, "def g599_typed"))
                                        ? (
                                          al_truthy(xalStrContainsP(c4, "def dfx_typed"))
                                            ? (
                                              al_bool((i1 >= 0n)) &&
                                              (
                                                al_bool((i2 >= 0n)) &&
                                                al_bool((!(al_equal(al_sub(c1, i1, al_wrap((i1 + 48n))), al_sub(c2, i2, al_wrap((i2 + 48n)))))))
                                              )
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
  );
  return xalStReport(
    "wide-match-linear-digest",
    ok,
    (
      al_truthy(ok)
        ? "1500-arm match, 600 typed defs, and 1500-deep arith/fx trees extracted in O(N) with distinct Merkle digests"
        : "wide match, 600-def typed, or deep arith/fx extraction failed"
    )
  );
}

/** Write bounded batches so Lean starts and imports fewer times without serializing all kernel negatives. */
// local
/** @caps !fs */
function xalStPrepNegBatches(srcs: readonly string[], tmpDir: string, prefix: string, idx: bigint, jobs: readonly (readonly string[])[], keys: readonly unknown[]): [readonly unknown[], readonly unknown[]] {
  if ((srcs === null)) {
    return cons(reverse(jobs), reverse(keys));
  } else {
    const chunk = xalStNegChunk(srcs, prefix, idx, 10n, 3n, null, null);
    if ((chunk === null)) {
      return cons(null, [null]);
    } else {
      const key = (prefix + al_str(idx));
      const path = (tmpDir + "/" + key + ".lean");
      writeFile(path, ("import AlienPrelude\n\n" + al_at(chunk, 2n)));
      return xalStPrepNegBatches(al_at(chunk, 0n), tmpDir, prefix, al_at(chunk, 1n), cons([key, path], jobs), cons([key, path, al_at(chunk, 3n)], keys));
    }
  }
}

