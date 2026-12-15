// [Alien pure view (ts) | 63 fns, 0 structs | 55 effectful]
// effects: sys-exec=20, spawn=2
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Self-test review round 3: the declared-return root exception (cancel-demo in plain and Lean-cert mode, no exception
 * without a plain matching return type or below the root), trivial dropped if branches, and the run_verify live module.
 */
/** @caps (!io !fs !exec !try) */
export function xaoStTestR3Root(laws: unknown, tmpDir: unknown, certs: unknown): unknown {
  const cdSrc = "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))";
  const cdExp = [
    [
      sym("def"),
      sym("cancel-demo"),
      [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
      sym("->"),
      sym("i64"),
      sym("x")
    ]
  ];
  const cdP = xaoParseProgram(cdSrc);
  const cdLeanOk = (
    al_truthy(head(cdP))
      ? (() => {
        const [of_, sv, cr] = xaoOptimizeProgramGuarded(tail(cdP), laws, 4n, 250n, true, tmpDir);
        return (
          al_equal(of_, cdExp)
            ? (
              (al_at(sv, 1n) === 1n)
                ? (
                  (al_at(sv, 2n) === 1n)
                    ? xaoStrContainsP(xaoEmitLeanProofText(cr, laws), "theorem opt_cancel_demo_sound")
                    : null
                )
                : null
            )
            : null
        );
      })()
      : null
  );
  const ocLean = xaoStR3LiveCert(laws, tmpDir);
  const ocThmOk = (
    al_truthy(xaoStrContainsP(ocLean, "theorem opt_cert_laws_certified"))
      ? (
        al_truthy(xaoStrContainsP(ocLean, "theorem opt_cert_steps_certified"))
          ? (
            al_truthy(xaoStrContainsP(ocLean, "theorem opt_factor_demo_sound"))
              ? (
                al_truthy(xaoStrContainsP(ocLean, "theorem opt_cancel_demo_sound"))
                  ? (
                    al_truthy(xaoStrContainsP(ocLean, "theorem opt_strength_demo_sound"))
                      ? (
                        al_truthy(xaoStrContainsP(ocLean, "theorem opt_dead_branch_demo_sound"))
                          ? (
                            al_truthy(xaoStrContainsP(ocLean, "theorem opt_let_demo_sound"))
                              ? (
                                al_truthy(xaoStrContainsP(ocLean, "theorem opt_strict_let_demo_sound"))
                                  ? xaoStrContainsP(ocLean, "(by exact isFixRes_evalFxShl _ _)")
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
  const iv = mapPut(mapPut(new Map(), sym("x"), sym("fix")), sym("y"), sym("fix"));
  const lm = xaoBuildLawMap(laws);
  const st1 = [[[sym("-"), [sym("+"), sym("x"), sym("y")], sym("y")], sym("x"), sym("sub-add-cancel"), sym("fwd")]];
  const st2 = [[[sym("list"), [sym("+"), sym("x"), 0n]], [sym("list"), sym("x")], sym("add-zero-r"), sym("fwd")]];
  const vkOk = (
    al_truthy(xaoVerifyChainLoopK(
      [sym("-"), [sym("+"), sym("x"), sym("y")], sym("y")],
      sym("x"),
      st1,
      lm,
      null,
      new Map(),
      iv,
      sym("i64")
    ))
      ? (
        (xaoVerifyChainLoopK(
          [sym("-"), [sym("+"), sym("x"), sym("y")], sym("y")],
          sym("x"),
          st1,
          lm,
          null,
          new Map(),
          iv,
          null
        ) === null)
          ? (
            (xaoVerifyChainLoopK(
              [sym("-"), [sym("+"), sym("x"), sym("y")], sym("y")],
              sym("x"),
              st1,
              lm,
              null,
              new Map(),
              iv,
              sym("str")
            ) === null)
              ? (
                (xaoVerifyChainLoopK(
                  [sym("list"), [sym("+"), sym("x"), 0n]],
                  [sym("list"), sym("x")],
                  st2,
                  lm,
                  null,
                  new Map(),
                  iv,
                  sym("i64")
                ) === null)
                  ? (
                    al_truthy(xaoVerifyChainLoopK(
                      [sym("+"), 1n, 2n],
                      3n,
                      [[[sym("+"), 1n, 2n], 3n, sym("const-fold"), sym("fwd")]],
                      lm,
                      null,
                      new Map(),
                      iv,
                      sym("i64")
                    ))
                      ? al_bool((xaoVerifyChainLoopK(
                        [sym("+"), 1n, 2n],
                        3n,
                        [[[sym("+"), 1n, 2n], 3n, sym("const-fold"), sym("fwd")]],
                        lm,
                        null,
                        new Map(),
                        iv,
                        sym("str")
                      ) === null))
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
  return xaoAllPass(
    xaoStCheckGuarded("r3-root-cancel-demo", cdSrc, cdExp, 1n, tmpDir, laws),
    xaoStReport(
      "r3-root-cancel-demo-lean",
      cdLeanOk,
      "cancel-demo rewritten and certified (opt_cancel_demo_sound) in Lean-cert mode"
    ),
    xaoStKeptGuardedList(
      [
        cons("r3-root-no-return-type", "(def cancel-demo ((x i64) (y i64)) (- (+ x y) y))"),
        cons("r3-root-mismatched-type", "(def cancel-demo ((x i64) (y i64)) -> str (- (+ x y) y))")
      ],
      tmpDir,
      laws
    ),
    xaoStKeptGuarded(
      "r3-root-excluded-defs",
      ("(def f1 ((x i64) (y i64)) -> i64 1 (- (+ x y) y)) (def (f2 a) ((x i64) (y i64) (z a)) -> i64 (- (+ x y) y))" + " (def f3 ((x i64) (y i64)) -> i64 (ensures (> result 0)) (- (+ x y) y))" + " (def f4 ((x i64) (y i64)) -> (i64 (> result 0)) (- (+ x y) y)) (def f5 ((x i64) (y i64)) -> bool (- (+ x y) y))"),
      tmpDir,
      laws
    ),
    xaoStCheckGuarded(
      "r3-root-forms",
      ("(def a () -> i64 (+ 1 2)) (def b ((x i64)) -> i64 (car (cons x 0))) (def c () -> string (and t \"s\"))" + " (def e () -> symbol (car (cons (quote q) 0))) (def g ((x i64)) -> fixnum (* x 1))"),
      [
        [sym("def"), sym("a"), null, sym("->"), sym("i64"), 3n],
        [sym("def"), sym("b"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")],
        [sym("def"), sym("c"), null, sym("->"), sym("string"), "s"],
        [sym("def"), sym("e"), null, sym("->"), sym("symbol"), [sym("quote"), sym("q")]],
        [sym("def"), sym("g"), [[sym("x"), sym("i64")]], sym("->"), sym("fixnum"), sym("x")]
      ],
      5n,
      tmpDir,
      laws
    ),
    xaoStCheckText(
      "r3-root-float",
      "(def d () -> float (or nil 1.5)) (def k () -> f64 (+ 1.5 0))",
      "(def d nil -> float 1.5)\n\n(def k nil -> f64 (+ 1.5 0))\n",
      laws
    ),
    xaoStKeptGuarded(
      "r3-root-kept-cases",
      ("(def a () (+ 1 2)) (def b () -> str (+ 1 2)) (def c ((x i64) (y i64)) -> i64 (car (cons x (fx+ y 1))))" + " (def d ((x i64)) -> i64 (if t x \"s\")) (def e ((x i64) (c bool)) -> i64 (if c (+ x 0) x))" + " (def f ((x i64)) -> i64 (list (+ x 0))) (def g () -> i64 (car (cons 1 undefined-var)))"),
      tmpDir,
      laws
    ),
    xaoStReport(
      "r3-root-verifier",
      vkOk,
      "root narrowing and generic folds verify only on the whole expression with the declared class; nested narrowing never"
    ),
    xaoStKeptGuarded(
      "r3-if-drop-trivial",
      "(def f () (if t 1 (fx+ undefined 1))) (def g ((x i64)) (if nil (fx+ x 1) 5))",
      tmpDir,
      laws
    ),
    xaoStReport(
      "r3-live-module-8-theorems",
      ocThmOk,
      "run_verify live module: rewritten=6 verified=6 with all 8 required theorems and a direct fx closure guard"
    ),
    (
      (al_len(ocLean) === 0n)
        ? xaoStReport("r3-live-module-lean-kernel", null, "no certificate emitted")
        : xaoStDeferKernelCheck("r3-live-module-lean-kernel", ocLean, certs)
    )
  );
}

/**
 * Locate a trusted Lean 4 executable like alien-verify does (PATH hit, else an owner-verified ~/.local or ~/.elan
 * install); nil when absent.
 */
/** @caps (!fs-ro !exec) */
export function xaoStProbeLean(): unknown {
  const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi";
  const ex = sysExec(["/bin/sh", "-c", shCmd], "");
  const out = nth(1n, ex);
  if (((al_len(out) > 0n) && (al_at(out, 0n) === 47n) && al_truthy(xaoExecutableP(out)))) {
    return out;
  } else {
    return null;
  }
}

/** bench/verify/alien_opt_rules.lean of the checkout this binary was built in, or nil. */
/** @caps (!fs-ro !exec) */
export function xaoStRulesFile(): unknown {
  const ex = sysExec(["/bin/sh", "-c", "exec /usr/bin/readlink -n -- \"/proc/$PPID/exe\""], "");
  const path = nth(1n, ex);
  const cand = (
    ((head(ex) === 0n) && (al_len(path) > 0n) && (al_at(path, 0n) === 47n))
      ? xaoPathJoin(xaoDirname(xaoDirname(path)), "bench/verify/alien_opt_rules.lean")
      : null
  );
  if (((!(cand === null)) && al_truthy(xaoRegularFileP(cand)))) {
    return cand;
  } else {
    return null;
  }
}

/**
 * Compile the trusted rule module once in private self-test scratch; never reuse a persistent .olean. The module is
 * the critical path of the self-test, so Lean elaborates its independent declarations on 4 threads.
 */
// local
/** @caps (!fs !exec) */
function xaoStPrepareLean(tmpDir: string): readonly unknown[] {
  const lean = xaoStProbeLean();
  const rules = xaoStRulesFile();
  if ((lean === null)) {
    return [sym("skip"), "lean not found"];
  } else if ((rules === null)) {
    return [sym("skip"), "bench/verify/alien_opt_rules.lean not found"];
  } else {
    const rl = xaoPathJoin(tmpDir, "alien_opt_rules.lean");
    const _w = writeFile(rl, readFile(rules));
    const r = sysExec([lean, "-j", "4", "-R", tmpDir, "-o", xaoPathJoin(tmpDir, "alien_opt_rules.olean"), rl], "");
    const diag = (nth(1n, r) + nth(2n, r));
    if (((head(r) === 0n) && (!(al_truthy(xaoStrContainsP(diag, "sorry")))))) {
      return [sym("ok"), lean];
    } else {
      return [sym("fail"), ("Lean rule module: " + al_str(head(r)) + " " + diag)];
    }
  }
}

/**
 * Lean certificate of the run_verify live module (xao-st-test-r3-root) in Lean-certificate mode, or "" unless all six
 * defs were rewritten and verified.
 */
// local
/** @caps (!fs-ro !try) */
function xaoStR3LiveCert(laws: unknown, tmpDir: string): string {
  const ocP = xaoParseProgram(("(def factor-demo ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n" + "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" + "(def strength-demo ((x i64)) -> i64 (fx* x 8))\n" + "(def dead-branch-demo ((c bool) (x i64) (y i64)) -> i64 (+ (if t x y) (if c y y)))\n" + "(def let-demo ((x i64) (y i64)) -> i64 (let* ((a (+ x 0)) (b (fx* a 4))) (- (+ b y) y)))\n" + "(def strict-let-demo (x) (let ((a (car x))) (if a 1 1)))\n"));
  if (al_truthy(head(ocP))) {
    const [_of, sv, cr] = xaoOptimizeProgramGuarded(tail(ocP), laws, 4n, 250n, true, tmpDir);
    if (((al_at(sv, 1n) === 6n) && (al_at(sv, 2n) === 6n))) {
      return xaoEmitLeanProofText(cr, laws);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/** Lean certificate of the T9B F2 router-let program (xao-st-test-t9b), or "" unless it rewrote exactly as expected. */
// local
function xaoStT9bF2Cert(laws: unknown): string {
  const f2P = xaoParseProgram(("(struct (Router !e) (h (fn (i64) i64 !e)))\n" + "(def (f !e) ((r (Router !e)) (n i64)) -> i64 !e (fx* (let (((w (Router !e)) r)) n) 8))\n"));
  if (al_truthy(head(f2P))) {
    const [of_, sv, cr] = xaoOptimizeProgramCertEx(tail(f2P), laws, 4n, 250n, true);
    if ((al_equal(of_, [
        [
          sym("struct"),
          [sym("router"), sym("!e")],
          [sym("h"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]]
        ],
        [
          sym("def"),
          [sym("f"), sym("!e")],
          [[sym("r"), [sym("router"), sym("!e")]], [sym("n"), sym("i64")]],
          sym("->"),
          sym("i64"),
          sym("!e"),
          [sym("fxshl"), [sym("let"), [[[sym("w"), [sym("router"), sym("!e")]], sym("r")]], sym("n")], 3n]
        ]
      ]) &&
      (al_at(sv, 1n) === 1n) &&
      (al_at(sv, 2n) === 1n))) {
      return xaoEmitLeanProofText(cr, laws);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/** The (name . certificate) list the background Lean chain kernel-checks, in reporting order. */
// local
/** @caps (!fs-ro !try) */
function xaoStKernelCerts(laws: unknown, tmpDir: string): readonly unknown[] {
  return [
    cons("r3-live-module-lean-kernel", xaoStR3LiveCert(laws, tmpDir)),
    cons("opt-e2e-lean-kernel", xaoStOptE2eLeanCert(laws, tmpDir)),
    cons("t9b-f2-lean-kernel-router-let", xaoStT9bF2Cert(laws))
  ];
}

/** Certificate queued under name, or nil. */
// local
function xaoStCertText(name: string, certs: readonly unknown[]): unknown {
  if ((certs === null)) {
    return null;
  } else if (al_equal(head(head(certs)), name)) {
    return tail(head(certs));
  } else {
    return xaoStCertText(name, tail(certs));
  }
}

/**
 * A kernel check runs in the background Lean chain and is reported after the last test; at the test's own position
 * only confirm that the certificate it built is exactly the one queued for checking.
 */
// local
/** @caps !io */
function xaoStDeferKernelCheck(name: string, leanTxt: string, certs: readonly unknown[]): boolean {
  if (al_equal(xaoStCertText(name, certs), leanTxt)) {
    return true;
  } else {
    return xaoStReport(name, null, "certificate differs from the one queued for the kernel check");
  }
}

/**
 * Kernel-check worker actor: write one certificate and check it against the compiled rules (LEAN_PATH = scratch),
 * replying (cert name (rc out err)) to parent; a raised error replies rc -1.
 */
/** @caps (!actors !fs !exec !try) */
export function xaoStCertWorker(parent: unknown, name: string, lean: string, tmpDir: string, txt: string): unknown {
  const cp = xaoPathJoin(tmpDir, (name + ".lean"));
  const r = xaTry(
    (() => {
      writeFile(cp, txt);
      return sysExec(["/bin/sh", "-c", "LEAN_PATH=\"$1\" exec \"$2\" \"$3\"", "sh", tmpDir, lean, cp], "");
    })
  );
  return send(
    parent,
    [
      sym("cert"),
      name,
      (
        al_eq(al_at(r, 0n), sym("ok"))
          ? al_at(r, 1n)
          : [-1n, "", ("kernel check raised: " + al_str(al_at(r, 1n)))]
      )
    ]
  );
}

/** Spawn and monitor one kernel-check worker per nonempty certificate; returns the pid -> name map. */
// local
/** @caps (!actors !fs !exec !try) */
function xaoStSpawnCertWorkers(lean: string, tmpDir: string, certs: readonly unknown[], pids: unknown): unknown {
  if ((certs === null)) {
    return pids;
  } else {
    const c = head(certs);
    if ((al_len(tail(c)) === 0n)) {
      return xaoStSpawnCertWorkers(lean, tmpDir, tail(certs), pids);
    } else {
      const pid = spawn(xaoStCertWorker, [self(), head(c), lean, tmpDir, tail(c)]);
      monitor(pid);
      return xaoStSpawnCertWorkers(lean, tmpDir, tail(certs), mapPut(pids, pid, head(c)));
    }
  }
}

/**
 * Collect n worker replies into a name -> (rc out err) map; a worker that dies first counts as a failed check, and
 * the normal-exit notices are ignored.
 */
// local
/** @caps (!actors) */
function xaoStCollectCerts(pids: unknown, results: unknown, n: bigint): unknown {
  if ((n <= 0n)) {
    return results;
  } else {
    const msg = recv();
    if ((pairp(msg) && al_eq(head(msg), sym("cert")))) {
      return xaoStCollectCerts(pids, mapPut(results, nth(1n, msg), nth(2n, msg)), al_wrap((n - 1n)));
    } else if ((pairp(msg) &&
      al_eq(head(msg), sym("down")) &&
      pids.has(nth(1n, msg)) &&
      (!(al_eq(nth(2n, msg), sym("normal")))) &&
      (!(results.has((pids.get(nth(1n, msg)) ?? null)))))) {
      return xaoStCollectCerts(pids, mapPut(results, (pids.get(nth(1n, msg)) ?? null), [-1n, "", "kernel check worker crashed"]), al_wrap((n - 1n)));
    } else {
      return xaoStCollectCerts(pids, results, n);
    }
  }
}

/**
 * Background half of the self-test, started before the first test: compile the trusted rule module once, then
 * kernel-check every queued certificate concurrently against it. Replies (lean-chain rules-result results) to parent.
 */
/** @caps (!actors !fs !exec !try) */
export function xaoStLeanChain(parent: unknown, tmpDir: string, certs: readonly unknown[]): unknown {
  const rr = xaoStPrepareLean(tmpDir);
  const res = (
    al_eq(al_at(rr, 0n), sym("ok"))
      ? (() => {
        const pids = xaoStSpawnCertWorkers(al_at(rr, 1n), tmpDir, certs, new Map());
        return xaoStCollectCerts(pids, new Map(), al_len(pids));
      })()
      : new Map()
  );
  return send(parent, [sym("lean-chain"), rr, res]);
}

/** Start the background Lean chain under a monitor; returns its pid. */
// local
/** @caps (!actors !fs !exec !try) */
function xaoStStartLeanChain(tmpDir: string, certs: readonly unknown[]): unknown {
  const pid = spawn(xaoStLeanChain, [self(), tmpDir, certs]);
  monitor(pid);
  return pid;
}

/** Wait for the background Lean chain; a chain that dies first is reported as a failed rule-module build. */
// local
/** @caps !actors */
function xaoStAwaitLeanChain(pid: unknown): readonly unknown[] {
  const msg = recv();
  if ((pairp(msg) && al_eq(head(msg), sym("lean-chain")))) {
    return [nth(1n, msg), nth(2n, msg)];
  } else if ((pairp(msg) && al_eq(head(msg), sym("down")) && al_equal(nth(1n, msg), pid))) {
    return [[sym("fail"), ("Lean chain died: " + al_str(nth(2n, msg)))], new Map()];
  } else {
    return xaoStAwaitLeanChain(pid);
  }
}

/**
 * Report the kernel checks in queue order like the inline checks did: SKIP without lean or rules, the build failure
 * for every check when the rule module failed, else exit 0 with no sorry for each nonempty certificate.
 */
// local
/** @caps !io */
function xaoStReportKernelCerts(certs: readonly unknown[], rr: readonly unknown[], results: unknown, acc: boolean): boolean {
  if ((certs === null)) {
    return acc;
  } else {
    const name = head(head(certs));
    const txt = tail(head(certs));
    const status = al_at(rr, 0n);
    const detail = al_at(rr, 1n);
    const ok = (al_eq(status, sym("skip")) ? (() => {
      print(("[SKIP] " + name + ": " + detail));
      return true;
    })() : ((!(al_eq(status, sym("ok")))) ? xaoStReport(name, null, detail) : ((al_len(txt) === 0n) ? xaoStReport(name, null, "no certificate emitted") : (() => {
      const r = al_map_get_or(results, name, [-1n, "", "missing kernel check result"]);
      const diag = (nth(1n, r) + nth(2n, r));
      const pass = (al_bool((head(r) === 0n)) && al_bool((!(al_truthy(xaoStrContainsP(diag, "sorry"))))));
      return xaoStReport(
        name,
        pass,
        (
          al_truthy(pass)
            ? "Lean-mode certificate kernel-checked (exit 0, no sorry)"
            : ("lean exit " + al_str(head(r)) + " " + ((al_len(diag) < 300n) ? diag : al_sub(diag, 0n, 300n)))
        )
      );
    })())));
    return xaoStReportKernelCerts(tail(certs), rr, results, (al_truthy(acc) ? ok : null));
  }
}

/** Join the background Lean chain after the last test and report its kernel checks. */
// local
/** @caps (!io !actors) */
function xaoStFinishLeanChain(pid: unknown, certs: readonly unknown[]): boolean {
  const r = xaoStAwaitLeanChain(pid);
  return xaoStReportKernelCerts(certs, al_at(r, 0n), al_at(r, 1n), true);
}

/**
 * Source of the Lean-certificate-mode e2e parity program (xao-st-test-opt-e2e-lean): four certified rewrites and
 * three type-narrowing cases that must get no theorem.
 */
// local
function xaoStOptE2eLeanSrc(): string {
  return ("(def fold ((x i64)) -> i64 (fx+ (fx* x 8) (fx+ 2 3)))\n" + "(def dead ((x i64) (y i64)) -> i64 (if t (fx+ x 0) y))\n" + "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" + "(def fold3 () -> i64 (+ 1 2))\n" + "(def n1 ((c bool)) (if c (+ (if t t 0) 1) 7))\n" + "(def n2 (c) (if c (string-length (car (cons 5 0))) 7))\n" + "(def n3 (c (y i64)) (if c (string-length (+ y 0)) 7))\n" + "(def main () (list (fold 5) (dead 1 2) (cancel-demo 3 4) (fold3) (n1 nil) (n2 nil) (n3 nil 2)))\n");
}

/** Lean certificate of the e2e parity program in Lean-certificate mode ("" when it does not parse). */
// local
/** @caps (!fs-ro !try) */
function xaoStOptE2eLeanCert(laws: unknown, tmpDir: string): string {
  const pres = xaoParseProgram(xaoStOptE2eLeanSrc());
  if ((head(pres) === null)) {
    return "";
  } else {
    const [_of, _sv, cr] = xaoOptimizeProgramGuarded(tail(pres), laws, 4n, 250n, true, tmpDir);
    return xaoEmitLeanProofText(cr, laws);
  }
}

/**
 * E2E parity in Lean-certificate mode: the cert-mode output compiles and runs like the original, the type-narrowing
 * cases get no theorem, and the certificate kernel-checks with lean when it is installed (in the background chain).
 */
/** @caps (!io !fs !exec !try) */
export function xaoStTestOptE2eLean(laws: unknown, tmpDir: unknown, certs: unknown): unknown {
  const comp = xaoResolveCompiler();
  if ((comp === null)) {
    return xaoStReport("opt-e2e-lean-parity", null, "alien-compiler binary not found");
  } else {
    const src = xaoStOptE2eLeanSrc();
    const pres = xaoParseProgram(src);
    if ((head(pres) === null)) {
      return xaoStReport("opt-e2e-lean-parity", null, tail(pres));
    } else {
      const [oforms, sv, cr] = xaoOptimizeProgramGuarded(tail(pres), laws, 4n, 250n, true, tmpDir);
      const leanTxt = xaoEmitLeanProofText(cr, laws);
      const sp = xaoPathJoin(tmpDir, "lean-e2e-orig.aln");
      const op = xaoPathJoin(tmpDir, "lean-e2e-opt.aln");
      const sb = xaoPathJoin(tmpDir, "lean-e2e-orig.elf");
      const ob = xaoPathJoin(tmpDir, "lean-e2e-opt.elf");
      const _w1 = writeFile(sp, src);
      const _w2 = writeFile(op, xaoFormatOut(oforms));
      const c1 = sysExec(
        [comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", sp, "--out-elf", sb],
        ""
      );
      const c2 = sysExec(
        [comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", op, "--out-elf", ob],
        ""
      );
      const r1 = ((head(c1) === 0n) ? sysExec([sb, "--call", "main"], "") : [1n, ""]);
      const r2 = ((head(c2) === 0n) ? sysExec([ob, "--call", "main"], "") : [1n, ""]);
      const par = (
        al_bool((head(c1) === 0n)) &&
        (
          al_bool((head(c2) === 0n)) &&
          (
            al_bool((head(r1) === 0n)) &&
            (al_bool((head(r2) === 0n)) && al_equal(nth(1n, r1), nth(1n, r2)))
          )
        )
      );
      const thm = (
        al_truthy(xaoStrContainsP(leanTxt, "theorem opt_fold_sound"))
          ? (
            al_truthy(xaoStrContainsP(leanTxt, "theorem opt_dead_sound"))
              ? (
                al_truthy(xaoStrContainsP(leanTxt, "theorem opt_cancel_demo_sound"))
                  ? (
                    al_truthy(xaoStrContainsP(leanTxt, "theorem opt_fold3_sound"))
                      ? (
                        al_bool((!(al_truthy(xaoStrContainsP(leanTxt, "theorem opt_n1_sound"))))) &&
                        (
                          al_bool((!(al_truthy(xaoStrContainsP(leanTxt, "theorem opt_n2_sound"))))) &&
                          al_bool((!(al_truthy(xaoStrContainsP(leanTxt, "theorem opt_n3_sound")))))
                        )
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const ok = (
        al_truthy(par)
          ? (al_truthy(thm) ? (al_bool((al_at(sv, 1n) === 4n)) && al_bool((al_at(sv, 2n) === 4n))) : null)
          : null
      );
      return (
        al_truthy(xaoStReport(
          "opt-e2e-lean-parity",
          ok,
          ("cert-mode rewritten=" + al_str(al_at(sv, 1n)) + " verified=" + al_str(al_at(sv, 2n)) + (al_truthy(par) ? " parity=EXACT" : " parity=MISMATCH") + (al_truthy(thm) ? "" : " theorems=WRONG"))
        ))
          ? xaoStDeferKernelCheck("opt-e2e-lean-kernel", leanTxt, certs)
          : null
      );
    }
  }
}

/** Compile both sides independently and wait for both exit codes before running either binary. */
// local
/** @caps !exec */
function xaoStCompileParity(comp: string, sp: string, op: string, sb: string, ob: string): bigint {
  return head(sysExec(
    [
      "/bin/sh",
      "-c",
      ("\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$2\" --out-elf \"$4\" & orig=$!; " + "\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$3\" --out-elf \"$5\"; opt_rc=$?; " + "wait \"$orig\" || exit 101; [ \"$opt_rc\" = 0 ] || exit 102"),
      "sh",
      comp,
      sp,
      op,
      sb,
      ob
    ],
    ""
  ));
}

/** E2E parity for one program: compile both versions, then require identical run exit codes and output. */
/** @caps (!io !fs !exec !try) */
export function xaoStE2ePair(comp: unknown, tmpDir: unknown, tag: unknown, src: unknown, laws: unknown): unknown {
  const pres = xaoParseProgram(src);
  if ((head(pres) === null)) {
    return cons(null, (tag + ": " + tail(pres)));
  } else {
    const [oforms, sv, _cr] = xaoOptimizeProgramGuarded(tail(pres), laws, 4n, 250n, null, tmpDir);
    const sp = xaoPathJoin(tmpDir, (tag + "-orig.aln"));
    const op = xaoPathJoin(tmpDir, (tag + "-opt.aln"));
    const sb = xaoPathJoin(tmpDir, (tag + "-orig.elf"));
    const ob = xaoPathJoin(tmpDir, (tag + "-opt.elf"));
    const _w1 = writeFile(sp, src);
    const _w2 = writeFile(op, xaoFormatOut(oforms));
    const rc = xaoStCompileParity(comp, sp, op, sb, ob);
    if ((rc === 101n)) {
      return cons(null, (tag + ": original failed to compile"));
    } else if ((!(rc === 0n))) {
      return cons(null, (tag + ": optimized output or compile driver failed (exit " + al_str(rc) + ")"));
    } else {
      const r1 = sysExec([sb, "--call", "main"], "");
      const r2 = sysExec([ob, "--call", "main"], "");
      if (((head(r1) === head(r2)) && al_equal(nth(1n, r1), nth(1n, r2)))) {
        return cons(true, (tag + " rewritten=" + al_str(al_at(sv, 1n))));
      } else {
        return cons(
          null,
          (tag + ": run mismatch " + al_str(head(r1)) + "/" + al_str(head(r2)) + " " + formatSexp(nth(1n, r1)) + " vs " + formatSexp(nth(1n, r2)))
        );
      }
    }
  }
}

/** Run every e2e parity program, stopping at the first mismatch; returns (ok . detail). */
/** @caps (!io !fs !exec !try) */
export function xaoStE2ePairs(comp: unknown, tmpDir: unknown, items: unknown, laws: unknown): unknown {
  if ((items === null)) {
    return cons(true, "");
  } else {
    const r = xaoStE2ePair(comp, tmpDir, head(head(items)), tail(head(items)), laws);
    if (al_truthy(head(r))) {
      return xaoStE2ePairs(comp, tmpDir, tail(items), laws);
    } else {
      return r;
    }
  }
}

/**
 * E2E parity for the OPT-1..9 and review-round reproducers: original and optimized programs behave identically when
 * compiled.
 */
/** @caps (!io !fs !exec !try) */
export function xaoStTestOptE2e(laws: unknown, tmpDir: unknown): unknown {
  const comp = xaoResolveCompiler();
  if ((comp === null)) {
    return xaoStReport("opt-e2e-parity", null, "alien-compiler binary not found");
  } else {
    const mainSrc = ("(defmacro mym (x) (list (quote quote) x))\n" + "(defmacro idm (x) x)\n" + "(defmacro mylist (a . rest) `(list ,a ,@rest))\n" + "(defmacro quote-it (x) (list (quote quote) x))\n" + "(def requires (s) !io (print s) nil)\n" + "(def o1a (and) ((if t and and) 10 20))\n" + "(def o1b (if) ((if t if if) 10 20))\n" + "(def o1c (progn) ((if t progn progn) 10 20))\n" + "(def o1d (or) ((if t or or) 10 20))\n" + "(def o1e (values) ((if t values values) 10 20))\n" + "(def o1f (let) ((if t let let) 10 20))\n" + "(def o1g (c) (if c ((if t (lambda (x) x) 0) 1 2) 7))\n" + "(def o1i (if) ((car (cons if 0)) 10 20))\n" + "(def o1h (c g h) ((if c (car (cons g 0)) h) 10 20))\n" + "(def o2a () !io (if t (requires \"SIDE_EFFECT_RAN\") (requires \"SIDE_EFFECT_RAN\")) 42)\n" + "(def o2b (->) (if t -> ->))\n" + "(def o3a (:when) (match 1 (_ (if t :when :when) nil 42) (_ 99)))\n" + "(def o3b (:when) !actors (progn (send (self) 1) (recv-match (_ (if t :when :when) nil 42) (_ 99))))\n" + "(def o6a (k) (case k (quote (mym (fx+ 1 2))) (else 0)))\n" + "(module A (export f) (def f (x) (idm (+ x 1))))\n" + "(def __xao-kept (n) (+ n 100))\n" + "(module B (export f) (def f (x) (__xao-kept 0)))\n" + "(import B :as b)\n" + "(def o8a (x) `(,x . 1))\n" + "(def main () (!io !actors)\n" + "  (list (o1a (lambda (a b) (+ a b))) (o1b (lambda (a b) (+ a b 30))) (o1c (lambda (a b) (+ a b)))\n" + "        (o1d (lambda (a b) (+ a b))) (o1e (lambda (a b) (+ a b))) (o1f (lambda (a b) (+ a b)))\n" + "        (o1g nil) (o1h t (lambda (a b) (- a b)) nil) (o1i (lambda (a b) (+ a b 30)))\n" + "        (o2a) (o2b 5) (o3a 0) (o3b 0)\n" + "        (o6a (quote quote)) (b/f 5) (o8a 42) (mylist 1 2 3) (quote-it (->>))))\n");
    const items = [
      cons("o-main", mainSrc),
      cons("o-cap", "(def !io () (/ 1 0))\n(def f () (if t (!io) (!io)) 42)\n(def main () (f))\n"),
      cons(
        "o-arrow",
        "(def f (-> i64) (if t -> ->) (i64 (/ 1 0)) 42)\n(def main () (f (lambda (x) x) 5))\n"
      ),
      cons("o-arrow2", "(def f (-> i64 x) (if t -> ->) i64 x)\n(def main () (f 1 2 \"s\"))\n"),
      cons(
        "o-strict",
        "(defmacro gen-fx () (quote (def fx* (a b) 999)))\n(gen-fx)\n(def f ((x i64)) -> i64 (fx* x 8))\n(def main () (f 42))\n"
      ),
      cons("o-type", "(def type ((x i64)) -> i64 (fx* x 8))\n(def main () (type 42))\n"),
      cons(
        "o-modens",
        ("(def ensures (x) (+ x 1000))\n(module M (export f) (def ensures (x) (+ x 1)) (def f (x) (if t (ensures x) (ensures x))))\n" + "(import M :as m)\n(def main () (m/f 5))\n")
      ),
      cons(
        "o-lambda",
        ("(def apply2 ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n" + "(def k (c) (let ((g (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n" + "(def m (c) (let ((g (car (cons (lambda (x y) x) 0)))) (g 1 2)))\n" + "(def h (c) (apply2 (if c (lambda (x y) x) (lambda (x y) x))))\n" + "(def e (c) (let (((g (fn (i64 i64) i64)) (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n" + "(def q (c) (funcall (car (cons (lambda (x y) x) 0)) 1 2))\n" + "(def p (c) !try (xa-try (if c (lambda () 1) (lambda () 1))))\n" + "(def main () !try (list (k nil) (m nil) (h nil) (e nil) (q nil) (p nil)))\n")
      ),
      cons(
        "o-dotted",
        ("(defmacro car-of-pair (p) (list (quote quote) (car p)))\n" + "(def f (t) (->> 1 t))\n" + "(def g (x) (match x ((quote (1 . 2)) 42) (_ 0)))\n" + "(def main () (list (car-of-pair (1 . 2)) (case (quote (1 . 2)) (((1 . 2)) 42) (else 0)) (f (lambda (x) (+ x 10))) (g (cons 1 2))))\n")
      ),
      cons(
        "r2-vec",
        ("(data myadt (mk (x i64)))\n(struct box (x str))\n(def take-vec ((v (vec any))) -> i64 (len v))\n" + "(def f1 () (take-vec (vec (if t (quote __pvec) (quote __pvec)) 1 2 3 4)))\n" + "(def f2 () (take-vec (vec (if t (quote __struct_box) (quote __struct_box)) \"hi\")))\n" + "(def f3 () (take-vec (vec (fx+ 4416359 1) 1)))\n" + "(def main () (list (f1) (f2) (f3)))\n")
      ),
      cons("r2-narrow-a", "(def f ((c bool)) (if c (+ (if t t 0) 1) 7))\n(def main () (f nil))\n"),
      cons(
        "r2-narrow-b",
        "(def f ((c bool)) (if c (let ((tmp (if t t 0))) (let (((x i64) tmp)) (+ x 1))) 7))\n(def main () (f nil))\n"
      ),
      cons(
        "r2-narrow-c",
        ("(def two ((x i64) (y i64)) -> i64 x)\n(def apply1 ((g (fn (i64) i64))) -> i64 (g 1))\n" + "(def f (c) (if c (apply1 (if t two nil)) 7))\n(def main () (f nil))\n")
      ),
      cons(
        "r2-narrow-d",
        "(def apply1 ((x i64)) -> i64 (+ x 1))\n(def f (c) (if c (apply1 (car (cons \"bad\" 0))) 7))\n(def main () (f nil))\n"
      ),
      cons(
        "r2-narrow-e",
        "(def g ((x i64)) -> i64 x)\n(def f (c (x i64)) (if c ((if t (+ x 1) g) 1) 7))\n(def main () (f nil 5))\n"
      ),
      cons(
        "r2-narrow-arith",
        "(def f (c (y i64)) (if c (list (string-length (+ y 0)) (string-length (- 0 5))) 7))\n(def main () (f nil 2))\n"
      ),
      cons(
        "r3-root",
        ("(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" + "(def fold3 () -> i64 (+ 1 2))\n(def cc ((x i64)) -> int (car (cons x 0)))\n" + "(def ss () -> string (or nil \"s\"))\n(def apply-o ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n" + "(def no-ret ((y i64)) (+ y 0))\n" + "(def main () (list (cancel-demo 5 7) (fold3) (cc 9) (ss) (apply-o cancel-demo) (no-ret 4)))\n")
      ),
      cons(
        "r3-root-untyped",
        ("(def h ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" + "(def mism ((x i64) (y i64)) -> str (- (+ x y) y))\n" + "(def f (c) (if c (string-length (no-ret 1)) (h 2 3)))\n(def no-ret ((y i64)) (+ y 0))\n" + "(def main () (list (f nil) (h 4 5)))\n")
      ),
      cons(
        "r2-vecscan",
        ("(defmacro gen-mac () (list (quote defmacro) (sym (cat \"my\" \"m\")) (quote (x)) (quote (list (quote quote) x))))\n" + "(gen-mac)\n(def f () `#(,(mym (->>))))\n(def main () (f))\n")
      )
    ];
    const r = xaoStE2ePairs(comp, tmpDir, items, laws);
    return xaoStReport(
      "opt-e2e-parity",
      head(r),
      (
        al_truthy(head(r))
          ? "OPT-1..9 and review-round reproducers: identical exit codes and output after optimization"
          : tail(r)
      )
    );
  }
}

/**
 * Self-test W8 optimizer regressions: lambda arrow hijack guard, Lean unusedVariables option, unbound if-same
 * condition, and struct/ADT type names that shadow a builtin without naming any runtime value.
 */
/** @caps (!io !fs !try) */
export function xaoStTestW8Fixes(laws: unknown, tmpDir: unknown): unknown {
  const lamSrc1 = "(def f ((-> i64) (str i64)) (funcall (lambda () (if t -> ->) str 42)))";
  const lamSrc2 = "(def f ((-> i64) (i64 i64)) (!io !dyn) (let ((list (lambda (v) (print v) (cons v nil)))) (funcall (lambda () (if t -> ->) (list i64) (list 1)))))";
  const lamSrc3 = "(def f ((-> i64) (str i64) (n i64)) (funcall (lambda () (if t -> ->) str (fx+ n 0))))";
  const lamExp3 = [
    [
      sym("def"),
      sym("f"),
      [[sym("->"), sym("i64")], [sym("str"), sym("i64")], [sym("n"), sym("i64")]],
      [
        sym("funcall"),
        [sym("lambda"), null, [sym("if"), true, sym("->"), sym("->")], sym("str"), sym("n")]
      ]
    ]
  ];
  const r1 = (
    al_truthy(xaoStKeptGuarded("w8-opt1-lambda-arrow-hijack", lamSrc1, tmpDir, laws))
      ? (
        al_truthy(xaoStKeptGuarded("w8-opt1-lambda-arrow-drop-call", lamSrc2, tmpDir, laws))
          ? xaoStCheckProg("w8-opt1-lambda-arrow-tail-opt", lamSrc3, lamExp3, laws)
          : null
      )
      : null
  );
  const unusedSrc = "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))\n(def f ((x (? i64)) (n i64)) -> i64 (fx+ n 0))\n";
  const unusedP = xaoParseProgram(unusedSrc);
  const unusedLean = (
    al_truthy(head(unusedP))
      ? (() => {
        const [_of, sv, cr] = xaoOptimizeProgramGuarded(tail(unusedP), laws, 4n, 250n, true, tmpDir);
        if (((al_at(sv, 1n) === 2n) && (al_at(sv, 2n) === 2n))) {
          return xaoEmitLeanProofText(cr, laws);
        } else {
          return "";
        }
      })()
      : ""
  );
  const r2 = xaoStReport(
    "w8-opt2-lean-unused-vars-option",
    (
      al_truthy(xaoStrContainsP(unusedLean, "set_option linter.unusedVariables false"))
        ? (
          al_truthy(xaoStrContainsP(unusedLean, "theorem opt_eff_f_sound"))
            ? xaoStrContainsP(unusedLean, "theorem opt_f_sound")
            : null
        )
        : null
    ),
    "Lean cert emits set_option linter.unusedVariables false for unused params"
  );
  const undefSrc1 = "(def f () -> i64 (if undefined-var 42 42))";
  const undefSrc2 = "(def f () -> i64 (if (numberp undefined-var) 42 42))";
  const boundSrc = "(def f ((c bool)) -> i64 (if c 42 42))";
  const boundExp = [[sym("def"), sym("f"), [[sym("c"), sym("bool")]], sym("->"), sym("i64"), 42n]];
  const r3 = (
    al_truthy(xaoStKeptGuarded("w8-opt3-if-same-undef-var", undefSrc1, tmpDir, laws))
      ? (
        al_truthy(xaoStKeptGuarded("w8-opt3-if-same-undef-in-pred", undefSrc2, tmpDir, laws))
          ? xaoStCheckProg("w8-opt3-if-same-bound-var", boundSrc, boundExp, laws)
          : null
      )
      : null
  );
  const tySrc1 = "(struct Pt (x i64))\n(def f () -> i64 (if Pt 1 1))";
  const tySrc2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if (numberp Opt) 1 1))";
  const tySrc3 = "(module Q (struct Pt (x i64)))\n(def f () -> i64 (if q/Pt 1 1))";
  const tySrc4 = "(module M (export Pt) (struct Pt (x i64)) (def h (x) x))\n(import M)\n(def f () -> i64 (if Pt 1 1))";
  const tySrc5 = "(module M (struct Pt (x i64)) (def h (x) x))\n(import M :only (Pt))\n(def f () -> i64 (if Pt 1 1))";
  const bndSrc1 = "(struct Pt (x i64))\n(def f (Pt) -> i64 (if Pt 1 1))";
  const bndExp1 = [
    [sym("struct"), sym("pt"), [sym("x"), sym("i64")]],
    [sym("def"), sym("f"), [sym("pt")], sym("->"), sym("i64"), 1n]
  ];
  const bndSrc2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if None 1 1))";
  const bndExp2 = [
    [sym("data"), sym("opt"), [sym("none")], [sym("some"), [sym("v"), sym("i64")]]],
    [sym("def"), sym("f"), null, sym("->"), sym("i64"), 1n]
  ];
  const bndSrc3 = "(module M (export h) (def h () 1))\n(import M)\n(def f () -> i64 (if h 1 1))";
  const bndExp3 = [
    [sym("module"), sym("m"), [sym("export"), sym("h")], [sym("def"), sym("h"), null, 1n]],
    [sym("import"), sym("m")],
    [sym("def"), sym("f"), null, sym("->"), sym("i64"), 1n]
  ];
  const r4 = (
    al_truthy(xaoStKeptGuarded("w8-opt4-if-same-struct-type-name", tySrc1, tmpDir, laws))
      ? (
        al_truthy(xaoStKeptGuarded("w8-opt4-if-same-data-type-name-in-pred", tySrc2, tmpDir, laws))
          ? (
            al_truthy(xaoStKeptGuarded("w8-opt4-mod-qualified-type-name", tySrc3, tmpDir, laws))
              ? (
                al_truthy(xaoStKeptGuarded("w8-opt4-exported-type-name", tySrc4, tmpDir, laws))
                  ? (
                    al_truthy(xaoStKeptGuarded("w8-opt4-only-imported-type-name", tySrc5, tmpDir, laws))
                      ? (
                        al_truthy(xaoStCheckProg("w8-opt4-struct-param-bound", bndSrc1, bndExp1, laws))
                          ? (
                            al_truthy(xaoStCheckProg("w8-opt4-data-variant-bound", bndSrc2, bndExp2, laws))
                              ? xaoStCheckGuarded("w8-opt4-exported-defun-bound", bndSrc3, bndExp3, 1n, tmpDir, laws)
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
  return (al_truthy(r1) ? (al_truthy(r2) ? (al_truthy(r3) ? r4 : null) : null) : null);
}

/** Self-test Wave-T9A support: (pid M), (or T1 T2 ...) unions, &rest (xs (list T)), return-type vs refinement split, purity, i64 law guards, and round-trip preservation. */
/** @caps (!io !fs !try) */
export function xaoStTestT9a(laws: unknown, tmpDir: unknown): unknown {
  const tpA = mapPut(new Map(), "a", true);
  const epE = mapPut(new Map(), "!e", true);
  const r1 = xaoStT9aTypeValidation(laws, tmpDir, tpA, epE);
  const r2 = xaoStT9aRetUnion(laws, tmpDir);
  const r3 = xaoStT9aParamsPurity(laws, tmpDir, epE);
  const r4 = xaoStT9aLawGuards(laws, tmpDir);
  const r5 = xaoStT9aRoundTrip(laws, tmpDir);
  const r6 = xaoStT9aAdversarial(laws, tmpDir);
  const r7 = xaoStT9aRound2(laws, tmpDir);
  return (
    al_truthy(r1)
      ? (
        al_truthy(r2)
          ? (
            al_truthy(r3)
              ? (al_truthy(r4) ? (al_truthy(r5) ? (al_truthy(r6) ? r7 : null) : null) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** t9a part 1: type constructors and validation for (pid M) and (or T1 T2 ...). */
/** @caps (!io !fs !try) */
export function xaoStT9aTypeValidation(laws: unknown, tmpDir: unknown, tpA: unknown, epE: unknown): unknown {
  const tTypesOk = (
    al_truthy(xaoBuiltinTypeCtorP("pid"))
      ? (
        al_truthy(xaoBuiltinTypeCtorP("or"))
          ? (
            al_truthy(xaoTypeExprPWith(sym("pid"), null, null))
              ? (
                al_truthy(xaoTypeExprPWith([sym("pid"), sym("i64")], null, null))
                  ? (
                    al_truthy(xaoTypeExprPWith([sym("pid"), [sym("or"), sym("i64"), sym("str")]], null, null))
                      ? (
                        al_truthy(xaoTypeExprPWith([sym("pid"), sym("a")], tpA, null))
                          ? (
                            al_truthy(xaoTypeExprPWith([sym("or"), sym("i64"), sym("str")], null, null))
                              ? (
                                al_truthy(xaoTypeExprPWith([sym("or"), sym("i64"), sym("str"), sym("bool")], null, null))
                                  ? (
                                    al_truthy(xaoTypeExprPWith([sym("or"), [sym("or"), sym("i64"), sym("str")], sym("bool")], null, null))
                                      ? (
                                        al_truthy(xaoTypeExprPWith([sym("or"), sym("i64"), null], null, null))
                                          ? (
                                            al_truthy(xaoTypeExprPWith([sym("or"), null, sym("i64")], null, null))
                                              ? (
                                                al_truthy(xaoTypeExprPWith([sym("or"), [sym("or"), sym("i64"), null], sym("str")], null, null))
                                                  ? (
                                                    al_truthy(xaoTypeExprPWith([sym("or"), [sym("pid"), sym("i64")], sym("str")], null, null))
                                                      ? (
                                                        al_truthy(xaoTypeExprPWithEff(
                                                          [sym("or"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")], sym("str")],
                                                          null,
                                                          epE,
                                                          null
                                                        ))
                                                          ? (
                                                            al_truthy(xaoTypeExprPWithEff([sym("pid"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]], null, epE, null))
                                                              ? (
                                                                al_bool((xaoTypeExprPWith(sym("or"), null, true) === null)) &&
                                                                (
                                                                  al_bool((xaoTypeExprPWith([sym("or")], null, true) === null)) &&
                                                                  (
                                                                    al_bool((xaoTypeExprPWith([sym("or"), sym("i64")], null, true) === null)) &&
                                                                    (
                                                                      al_bool((xaoTypeExprPWith([sym("or"), null, null], null, true) === null)) &&
                                                                      (
                                                                        al_bool((xaoTypeExprPWith([sym("or"), null, [sym("or"), null, null]], null, true) === null)) &&
                                                                        (
                                                                          al_bool((xaoTypeExprPWith([sym("or"), sym("!vec"), sym("i64")], null, true) === null)) &&
                                                                          (
                                                                            al_bool((xaoTypeExprPWith([sym("or"), sym("i64"), [sym("!vec"), sym("i64")]], null, true) === null)) &&
                                                                            (
                                                                              al_bool((xaoTypeExprPWith([sym("or"), sym("i64"), [sym("or"), sym("str"), sym("!map")]], null, true) === null)) &&
                                                                              (
                                                                                al_bool((xaoTypeExprPWith([sym("or"), [sym("list"), null], sym("i64")], null, true) === null)) &&
                                                                                (
                                                                                  al_bool((xaoTypeExprPWith([sym("pid")], null, true) === null)) &&
                                                                                  (
                                                                                    al_bool((xaoTypeExprPWith([sym("pid"), sym("i64"), sym("str")], null, true) === null)) &&
                                                                                    (
                                                                                      al_bool((xaoTypeExprPWith([sym("pid"), null], null, true) === null)) &&
                                                                                      (
                                                                                        al_bool((xaoTypeExprPWith([sym("pid"), sym("!vec")], null, true) === null)) &&
                                                                                        (
                                                                                          al_bool((xaoTypeExprPWith([sym("pid"), [sym("!vec"), sym("i64")]], null, true) === null)) &&
                                                                                          (
                                                                                            al_bool((xaoTypeExprPWith([sym("pid"), [sym("or"), sym("!vec"), sym("i64")]], null, true) === null)) &&
                                                                                            (
                                                                                              al_bool((xaoTypeExprPWithEff(
                                                                                                [sym("or"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")], sym("str")],
                                                                                                null,
                                                                                                null,
                                                                                                true
                                                                                              ) === null)) &&
                                                                                              al_bool((xaoTypeExprPWithEff(
                                                                                                [sym("pid"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]],
                                                                                                null,
                                                                                                null,
                                                                                                true
                                                                                              ) === null))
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
      )
      : null
  );
  const r1 = xaoStReport(
    "t9a-type-validation",
    tTypesOk,
    "(pid M) and (or T1 T2 ...) validation, nested or, (or T nil), and !unique/arity rejections"
  );
  return r1;
}

/** t9a part 2: return type vs refinement disambiguation for unions. */
/** @caps (!io !fs !try) */
export function xaoStT9aRetUnion(laws: unknown, tmpDir: unknown): unknown {
  const retOk = (
    al_truthy(xaoProperListAllP(
      [
        [sym("or"), sym("i64"), sym("str")],
        [sym("or"), sym("i64"), sym("str"), sym("bool")],
        [sym("or"), sym("i64"), null]
      ],
      ((ty) => {
        return xaoStUnsplitTypeP(ty);
      })
    ))
      ? (
        al_equal(xaoSplitRetRefinementWith(
          [[sym("or"), sym("i64"), sym("str")], [sym("not"), [sym("null"), sym("result")]]],
          null
        ), cons([sym("or"), sym("i64"), sym("str")], [sym("not"), [sym("null"), sym("result")]]))
          ? (
            al_truthy(xaoProperListAllP(
              [
                [sym("pid"), sym("i64")],
                [sym("pid"), [sym("list"), sym("i64")]],
                [sym("pid"), [sym("or"), sym("i64"), sym("str")]],
                [sym("list"), [sym("or"), sym("i64"), sym("str")]],
                [sym("option"), [sym("or"), sym("i64"), sym("str")]]
              ],
              ((ty) => {
                return xaoStUnsplitTypeP(ty);
              })
            ))
              ? (
                al_equal(xaoSplitRetRefinementWith(
                  [[sym("pid"), sym("i64")], [sym("not"), [sym("null"), sym("result")]]],
                  null
                ), cons([sym("pid"), sym("i64")], [sym("not"), [sym("null"), sym("result")]])) &&
                (
                  al_equal(xaoSplitRetRefinementWith([sym("pid"), [sym("not"), [sym("null"), sym("result")]]], null), cons(sym("pid"), [sym("not"), [sym("null"), sym("result")]])) &&
                  (
                    al_equal(xaoSplitRetRefinementWith(
                      [sym("pid"), [sym("or"), [sym("eq"), sym("result"), sym("p")], [sym("null"), sym("result")]]],
                      null
                    ), cons(sym("pid"), [sym("or"), [sym("eq"), sym("result"), sym("p")], [sym("null"), sym("result")]])) &&
                    (
                      al_equal(xaoSplitRetRefinementWith(
                        [sym("list"), [sym("or"), [sym(">"), sym("x"), 0n], [sym("<"), sym("x"), 10n]]],
                        null
                      ), cons(sym("list"), [sym("or"), [sym(">"), sym("x"), 0n], [sym("<"), sym("x"), 10n]])) &&
                      (
                        al_equal(xaoSplitRetRefinementWith(
                          [sym("i64"), [sym("or"), [sym(">"), sym("result"), 0n], [sym("="), sym("result"), -1n]]],
                          null
                        ), cons(sym("i64"), [sym("or"), [sym(">"), sym("result"), 0n], [sym("="), sym("result"), -1n]])) &&
                        (
                          al_bool((xaoUserStructRetP([sym("or"), sym("i64"), sym("str")]) === null)) &&
                          (
                            al_bool((xaoUserStructRetP([sym("pid"), sym("i64")]) === null)) &&
                            (
                              al_bool((xaoUserStructRetP([[sym("or"), sym("i64"), sym("str")], [sym("not"), [sym("null"), sym("result")]]]) === null)) &&
                              (
                                al_bool((!(head(xaoParseProgram("(def f ((x i64)) -> (or i64 str) (->> x (+ 1)))")) === null))) &&
                                al_bool((head(xaoParseProgram("(def f ((x i64)) -> ((or i64 str) (->>)) x)")) === null))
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
          )
          : null
      )
      : null
  );
  const r2 = xaoStReport(
    "t9a-ret-union-vs-refinement",
    retOk,
    "-> (or i64 str) and -> (pid M) parsed as types, not refinements; true refinements preserved"
  );
  return r2;
}

/** t9a part 3: &rest params, lambda validation and purity classification. */
/** @caps (!io !fs !try) */
export function xaoStT9aParamsPurity(laws: unknown, tmpDir: unknown, epE: unknown): unknown {
  const paramsOk = (
    al_truthy((() => {
      const [ok, fp, rp] = xaoParseParams([[sym("a"), sym("i64")], sym("&rest"), [sym("xs"), [sym("list"), sym("str")]]]);
      return (
        al_truthy(ok)
          ? (al_equal(fp, [[sym("a"), sym("i64")]]) && al_equal(rp, [sym("xs"), [sym("list"), sym("str")]]))
          : null
      );
    })())
      ? (
        al_truthy((() => {
          const [ok, fp, rp] = xaoParseParams([sym("&rest"), [sym("xs"), [sym("list"), [sym("or"), sym("i64"), sym("str")]]]]);
          return (
            al_truthy(ok)
              ? (
                al_bool((fp === null)) &&
                al_equal(rp, [sym("xs"), [sym("list"), [sym("or"), sym("i64"), sym("str")]]])
              )
              : null
          );
        })())
          ? (
            al_truthy((() => {
              const [ok, fp, rp] = xaoParseParams([sym("a"), sym("&rest"), sym("xs")]);
              return (al_truthy(ok) ? (al_equal(fp, [sym("a")]) && al_equal(rp, sym("xs"))) : null);
            })())
              ? (
                al_truthy((() => {
                  const [ok, fp, rp] = xaoParseParams([[sym("p"), [sym("pid"), sym("i64")]], sym("&rest"), [sym("xs"), sym("list")]]);
                  return (
                    al_truthy(ok)
                      ? (al_equal(fp, [[sym("p"), [sym("pid"), sym("i64")]]]) && al_equal(rp, [sym("xs"), sym("list")]))
                      : null
                  );
                })())
                  ? (
                    al_truthy((() => {
                      const [ok, _fp, _rp] = xaoParseParams([sym("a"), sym("&rest")]);
                      return al_bool((ok === null));
                    })())
                      ? (
                        al_truthy((() => {
                          const [ok, _fp, _rp] = xaoParseParams([sym("&rest"), sym("a"), sym("b")]);
                          return al_bool((ok === null));
                        })())
                          ? (
                            al_truthy((() => {
                              const [ok, _fp, _rp] = xaoParseParams([sym("&rest"), sym("&rest")]);
                              return al_bool((ok === null));
                            })())
                              ? (
                                al_truthy((() => {
                                  const [ok, _fp, _rp] = xaoParseParams([sym("a"), sym("&rest"), [sym("xs"), sym("i64")]]);
                                  return al_bool((ok === null));
                                })())
                                  ? (
                                    al_truthy((() => {
                                      const [ok, _fp, _rp] = xaoParseParams([sym("a"), sym("&rest"), [sym("xs"), [sym("list"), sym("!vec")]]]);
                                      return al_bool((ok === null));
                                    })())
                                      ? (
                                        al_truthy((() => {
                                          const [ok, _fp, _rp] = xaoParseParams([sym("a"), sym("&rest"), [sym("xs"), [sym("list"), sym("i64"), sym("str")]]]);
                                          return al_bool((ok === null));
                                        })())
                                          ? (
                                            al_truthy(xaoValidLambdaFormP(
                                              [
                                                sym("lambda"),
                                                [[sym("x"), sym("i64")], sym("&rest"), [sym("xs"), [sym("list"), sym("str")]]],
                                                sym("->"),
                                                [sym("or"), sym("i64"), sym("str")],
                                                sym("x")
                                              ]
                                            ))
                                              ? (
                                                al_truthy(xaoValidLambdaFormP(
                                                  [
                                                    sym("lambda"),
                                                    [
                                                      [sym("p"), [sym("pid"), sym("i64")]],
                                                      sym("&rest"),
                                                      [sym("xs"), [sym("list"), [sym("pid"), sym("i64")]]]
                                                    ],
                                                    sym("->"),
                                                    [sym("pid"), sym("i64")],
                                                    sym("p")
                                                  ]
                                                ))
                                                  ? (
                                                    al_truthy(xaoValidLambdaFormP([sym("lambda"), [sym("x"), sym("&rest"), sym("xs")], sym("xs")]))
                                                      ? (
                                                        (xaoValidLambdaFormP([sym("lambda"), [sym("x"), sym("&rest")], sym("x")]) === null)
                                                          ? (
                                                            (xaoValidLambdaFormP([sym("lambda"), [sym("&rest"), [sym("xs"), sym("i64")]], sym("xs")]) === null)
                                                              ? (
                                                                (xaoValidLambdaFormP([sym("lambda"), [sym("&rest"), [sym("xs"), [sym("list"), sym("!vec")]]], sym("xs")]) === null)
                                                                  ? (
                                                                    (xaoValidLambdaFormP([sym("lambda"), [[sym("x"), [sym("or"), sym("!vec"), sym("i64")]]], sym("x")]) === null)
                                                                      ? (
                                                                        (xaoValidLambdaFormP([sym("lambda"), [[sym("p"), [sym("pid"), sym("!vec")]]], sym("p")]) === null)
                                                                          ? (
                                                                            (xaoValidLambdaFormP([sym("lambda"), [[sym("x"), sym("i64")]], sym("->"), [sym("or"), sym("!vec"), sym("i64")], sym("x")]) === null)
                                                                              ? (
                                                                                (xaoValidLambdaFormP([sym("lambda"), [[sym("x"), sym("i64")]], sym("->"), [sym("pid"), sym("!vec")], sym("x")]) === null)
                                                                                  ? (
                                                                                    al_truthy(xaoValidLambdaFormWithP(
                                                                                      [
                                                                                        sym("lambda"),
                                                                                        [
                                                                                          [sym("f"), [sym("or"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")], sym("str")]],
                                                                                          sym("&rest"),
                                                                                          [sym("xs"), [sym("list"), sym("i64")]]
                                                                                        ],
                                                                                        sym("->"),
                                                                                        sym("i64"),
                                                                                        1n
                                                                                      ],
                                                                                      epE
                                                                                    ))
                                                                                      ? al_bool((xaoValidLambdaFormP(
                                                                                        [
                                                                                          sym("lambda"),
                                                                                          [[sym("f"), [sym("or"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")], sym("str")]]],
                                                                                          sym("->"),
                                                                                          sym("i64"),
                                                                                          1n
                                                                                        ]
                                                                                      ) === null))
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
  const impForms = tail(xaoParseProgram(("(def pid-pass ((p (pid i64))) -> (pid i64) p)\n" + "(def rest-pure ((n i64) &rest (xs (list (or i64 str)))) -> i64 n)\n" + "(def actor-send ((p (pid i64)) (m i64)) !actors (send p m))\n" + "(def bad-rest ((n i64) &rest (xs i64)) n)\n")));
  const impMap = xaoFindImpureDefuns(impForms);
  const pureOk = (
    al_truthy(xaoPureExprP([sym("pidp"), sym("p")]))
      ? (
        al_truthy(xaoPureExprP([sym("list"), sym("p"), sym("q")]))
          ? (
            al_truthy(xaoPureExprP(
              [
                sym("lambda"),
                [[sym("p"), [sym("pid"), sym("i64")]]],
                sym("->"),
                [sym("pid"), sym("i64")],
                sym("p")
              ]
            ))
              ? (
                al_truthy(xaoPureExprP(
                  [
                    sym("lambda"),
                    [[sym("x"), [sym("or"), sym("i64"), sym("str")]]],
                    sym("->"),
                    [sym("or"), sym("i64"), sym("str")],
                    sym("x")
                  ]
                ))
                  ? (
                    al_truthy(xaoPureExprP(
                      [
                        sym("lambda"),
                        [[sym("n"), sym("i64")], sym("&rest"), [sym("xs"), [sym("list"), sym("i64")]]],
                        sym("->"),
                        [sym("list"), sym("i64")],
                        sym("xs")
                      ]
                    ))
                      ? (
                        al_truthy(xaoPureExprP(
                          [
                            sym("let"),
                            [
                              [[sym("x"), [sym("or"), sym("i64"), sym("str")]], 1n],
                              [[sym("p"), [sym("pid"), sym("i64")]], sym("q")]
                            ],
                            [sym("list"), sym("x"), sym("p")]
                          ]
                        ))
                          ? (
                            al_truthy(xaoPureExprP(
                              [
                                sym("bind"),
                                [[sym("x"), [sym("or"), sym("i64"), sym("str")]], [sym("p"), [sym("pid"), sym("i64")]]],
                                sym("q"),
                                [sym("list"), sym("x"), sym("p")]
                              ]
                            ))
                              ? (
                                al_bool((xaoPureExprP([sym("bind"), [[sym("x"), [sym("or"), sym("!vec"), sym("i64")]]], sym("q"), sym("x")]) === null)) &&
                                (
                                  al_bool((xaoPureExprP([sym("bind"), [[sym("p"), [sym("pid"), sym("!vec")]]], sym("q"), sym("p")]) === null)) &&
                                  (
                                    al_bool((xaoPureExprP([sym("send"), sym("p"), 1n]) === null)) &&
                                    (
                                      al_bool((xaoPureExprP([sym("recv")]) === null)) &&
                                      (
                                        al_bool((xaoPureExprP([sym("recv-match"), [sym("m"), sym("m")]]) === null)) &&
                                        (
                                          al_bool((xaoPureExprP([sym("spawn"), sym("worker"), 0n]) === null)) &&
                                          (
                                            al_bool((xaoPureExprP([sym("self")]) === null)) &&
                                            (
                                              al_bool((xaoPureExprP([sym("lambda"), [[sym("p"), [sym("pid"), sym("!vec")]]], sym("p")]) === null)) &&
                                              (
                                                al_bool((xaoPureExprP([sym("lambda"), [sym("x"), sym("&rest")], sym("x")]) === null)) &&
                                                (
                                                  al_bool((!impMap.has(sym("pid-pass")))) &&
                                                  (
                                                    al_bool((!impMap.has(sym("rest-pure")))) &&
                                                    (al_bool(impMap.has(sym("actor-send"))) && al_bool(impMap.has(sym("bad-rest"))))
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
  const r3 = xaoStReport(
    "t9a-params-lambda-purity",
    (al_truthy(paramsOk) ? pureOk : null),
    (
      (al_truthy(paramsOk) && al_truthy(pureOk))
        ? "&rest params, lambda forms, pure (pid M)/union/rest values, and impure actor ops classified"
        : ("params=" + al_str(paramsOk) + " pure=" + al_str(pureOk))
    )
  );
  return r3;
}

/** t9a part 4: i64 law guards are blocked on union/pid vars and stay active on plain i64 vars. */
/** @caps (!io !fs !try) */
export function xaoStT9aLawGuards(laws: unknown, tmpDir: unknown): unknown {
  const lawSrc = ("(def u-union ((x (or i64 str))) (list (fx+ x 0) (fx* x 1) (fx* x 0) (fx* x 8) (fx- x x) (+ x 0)))\n" + "(def u-opt ((x (or i64 nil))) (list (fx+ x 0) (fx* x 8)))\n" + "(def u-pid ((p (pid i64))) (list (fx+ p 0) (fx* p 8) (fx* p 0)))\n" + "(def u-pid-bare ((p pid)) (list (fx+ p 0) (fx* p 8)))\n" + "(def u-let () (let (((x (or i64 str)) 5)) (list (fx+ x 0) (fx* x 8))))\n" + "(def u-lam () (lambda ((x (or i64 str)) (p (pid i64))) -> (or i64 str) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n" + "(def u-bind ((q (pid i64))) (bind ((x (or i64 str)) (p (pid i64))) (values 5 q) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n" + "(def u-setq ((x (or i64 str))) (progn (setq x 5) (fx* x 8)))\n" + "(def ok-i64 ((x i64) (u (or i64 str)) (p (pid i64))) -> (or i64 str) (if (null u) (fx+ x 0) (fx* x 8)))\n" + "(def ok-rest ((n i64) &rest (xs (list i64))) -> i64 (if (null xs) (fx+ n 0) (fx* n 8)))\n" + "(def keep-rest-var ((n i64) &rest (xs (list i64))) (fx* xs 8))\n" + "(def bad-def-union ((x (or !vec i64)) (n i64)) -> i64 (fx+ n 0))\n" + "(def bad-def-pid ((p (pid !vec)) (n i64)) -> i64 (fx+ n 0))\n" + "(def bad-def-rest ((n i64) &rest (xs i64)) -> i64 (fx+ n 0))\n");
  const lawExp = [
    [
      sym("def"),
      sym("u-union"),
      [[sym("x"), [sym("or"), sym("i64"), sym("str")]]],
      [
        sym("list"),
        [sym("fx+"), sym("x"), 0n],
        [sym("fx*"), sym("x"), 1n],
        [sym("fx*"), sym("x"), 0n],
        [sym("fx*"), sym("x"), 8n],
        [sym("fx-"), sym("x"), sym("x")],
        [sym("+"), sym("x"), 0n]
      ]
    ],
    [
      sym("def"),
      sym("u-opt"),
      [[sym("x"), [sym("or"), sym("i64"), null]]],
      [sym("list"), [sym("fx+"), sym("x"), 0n], [sym("fx*"), sym("x"), 8n]]
    ],
    [
      sym("def"),
      sym("u-pid"),
      [[sym("p"), [sym("pid"), sym("i64")]]],
      [sym("list"), [sym("fx+"), sym("p"), 0n], [sym("fx*"), sym("p"), 8n], [sym("fx*"), sym("p"), 0n]]
    ],
    [
      sym("def"),
      sym("u-pid-bare"),
      [[sym("p"), sym("pid")]],
      [sym("list"), [sym("fx+"), sym("p"), 0n], [sym("fx*"), sym("p"), 8n]]
    ],
    [
      sym("def"),
      sym("u-let"),
      null,
      [
        sym("let"),
        [[[sym("x"), [sym("or"), sym("i64"), sym("str")]], 5n]],
        [sym("list"), [sym("fx+"), sym("x"), 0n], [sym("fx*"), sym("x"), 8n]]
      ]
    ],
    [
      sym("def"),
      sym("u-lam"),
      null,
      [
        sym("lambda"),
        [[sym("x"), [sym("or"), sym("i64"), sym("str")]], [sym("p"), [sym("pid"), sym("i64")]]],
        sym("->"),
        [sym("or"), sym("i64"), sym("str")],
        [sym("list"), [sym("fx+"), sym("x"), 0n], [sym("fx*"), sym("x"), 8n], [sym("fx*"), sym("p"), 8n]]
      ]
    ],
    [
      sym("def"),
      sym("u-bind"),
      [[sym("q"), [sym("pid"), sym("i64")]]],
      [
        sym("bind"),
        [[sym("x"), [sym("or"), sym("i64"), sym("str")]], [sym("p"), [sym("pid"), sym("i64")]]],
        [sym("values"), 5n, sym("q")],
        [sym("list"), [sym("fx+"), sym("x"), 0n], [sym("fx*"), sym("x"), 8n], [sym("fx*"), sym("p"), 8n]]
      ]
    ],
    [
      sym("def"),
      sym("u-setq"),
      [[sym("x"), [sym("or"), sym("i64"), sym("str")]]],
      [sym("progn"), [sym("setq"), sym("x"), 5n], [sym("fx*"), sym("x"), 8n]]
    ],
    [
      sym("def"),
      sym("ok-i64"),
      [
        [sym("x"), sym("i64")],
        [sym("u"), [sym("or"), sym("i64"), sym("str")]],
        [sym("p"), [sym("pid"), sym("i64")]]
      ],
      sym("->"),
      [sym("or"), sym("i64"), sym("str")],
      [sym("if"), [sym("null"), sym("u")], sym("x"), [sym("fxshl"), sym("x"), 3n]]
    ],
    [
      sym("def"),
      sym("ok-rest"),
      [[sym("n"), sym("i64")], sym("&rest"), [sym("xs"), [sym("list"), sym("i64")]]],
      sym("->"),
      sym("i64"),
      [sym("if"), [sym("null"), sym("xs")], sym("n"), [sym("fxshl"), sym("n"), 3n]]
    ],
    [
      sym("def"),
      sym("keep-rest-var"),
      [[sym("n"), sym("i64")], sym("&rest"), [sym("xs"), [sym("list"), sym("i64")]]],
      [sym("fx*"), sym("xs"), 8n]
    ],
    [
      sym("def"),
      sym("bad-def-union"),
      [[sym("x"), [sym("or"), sym("!vec"), sym("i64")]], [sym("n"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("bad-def-pid"),
      [[sym("p"), [sym("pid"), sym("!vec")]], [sym("n"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("bad-def-rest"),
      [[sym("n"), sym("i64")], sym("&rest"), [sym("xs"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [sym("fx+"), sym("n"), 0n]
    ]
  ];
  const lawProgOk = xaoStCheckProg("t9a-law-guards-prog", lawSrc, lawExp, laws);
  const lmap = xaoBuildLawMap(laws);
  const ivNonint = mapPut(mapPut(new Map(), sym("u"), sym("non-int")), sym("n"), sym("fix"));
  const verOk = (
    (xaoVerifyOneStepCtx(
      [sym("fx*"), sym("u"), 8n],
      [sym("fxshl"), sym("u"), 3n],
      sym("fxmul-8-r"),
      sym("fwd"),
      lmap,
      null,
      new Map(),
      ivNonint
    ) === null)
      ? (
        (xaoVerifyOneStepCtx(
          [sym("fx+"), sym("u"), 0n],
          sym("u"),
          sym("fxadd-zero-r"),
          sym("fwd"),
          lmap,
          null,
          new Map(),
          ivNonint
        ) === null)
          ? (
            al_truthy(xaoVerifyOneStepCtx(
              [sym("fx*"), sym("n"), 8n],
              [sym("fxshl"), sym("n"), 3n],
              sym("fxmul-8-r"),
              sym("fwd"),
              lmap,
              null,
              new Map(),
              ivNonint
            ))
              ? xaoVerifyOneStepCtx(
                [
                  sym("lambda"),
                  [[sym("x"), sym("i64")], sym("&rest"), [sym("xs"), [sym("list"), sym("str")]]],
                  sym("->"),
                  [sym("or"), sym("i64"), sym("str")],
                  [sym("fx+"), sym("n"), 0n]
                ],
                [
                  sym("lambda"),
                  [[sym("x"), sym("i64")], sym("&rest"), [sym("xs"), [sym("list"), sym("str")]]],
                  sym("->"),
                  [sym("or"), sym("i64"), sym("str")],
                  sym("n")
                ],
                sym("fxadd-zero-r"),
                sym("fwd"),
                lmap,
                null,
                new Map(),
                ivNonint
              )
              : null
          )
          : null
      )
      : null
  );
  const r4 = xaoStReport(
    "t9a-law-guards-and-verifier",
    (al_truthy(lawProgOk) ? verOk : null),
    "i64 laws blocked on union/pid/rest vars, active on plain i64, verifier consistent"
  );
  return r4;
}

/** t9a part 5: round-trip preservation across def/lambda/let/bind/struct/data/type plus Lean cert emission. */
/** @caps (!io !fs !try) */
export function xaoStT9aRoundTrip(laws: unknown, tmpDir: unknown): unknown {
  const rtSrc = ("(type msg-t (or i64 str))\n" + "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n" + "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n" + "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v (fx+ n 0))) (fx+ n 0)))))\n");
  const rtExp = ("(type msg-t (or i64 str))\n\n" + "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n\n" + "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n\n" + "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v n)) n))))\n");
  const rtOk = xaoStCheckText("t9a-round-trip-text", rtSrc, rtExp, laws);
  const certP = xaoParseProgram(("(def cert-t9a ((n i64) (u (or i64 str)) (p (pid i64)) &rest (xs (list str))) -> i64 (fx+ n 0))\n" + "(def cert-t9a-let ((n i64)) -> i64 (let (((u (or i64 str)) 5)) (fx+ n 0)))\n"));
  const certOk = (
    al_truthy(head(certP))
      ? (() => {
        const [of_, _sv, cr] = xaoOptimizeProgramCertEx(tail(certP), laws, 4n, 250n, true);
        const leanTxt = xaoEmitLeanProofText(cr, laws);
        return (
          al_equal(of_, [
            [
              sym("def"),
              sym("cert-t9a"),
              [
                [sym("n"), sym("i64")],
                [sym("u"), [sym("or"), sym("i64"), sym("str")]],
                [sym("p"), [sym("pid"), sym("i64")]],
                sym("&rest"),
                [sym("xs"), [sym("list"), sym("str")]]
              ],
              sym("->"),
              sym("i64"),
              sym("n")
            ],
            [
              sym("def"),
              sym("cert-t9a-let"),
              [[sym("n"), sym("i64")]],
              sym("->"),
              sym("i64"),
              [sym("let"), [[[sym("u"), [sym("or"), sym("i64"), sym("str")]], 5n]], sym("n")]
            ]
          ])
            ? (
              al_truthy(xaoStrContainsP(leanTxt, "theorem opt_cert_t9a_sound"))
                ? (
                  al_truthy(xaoStrContainsP(leanTxt, "theorem opt_cert_t9a_let_sound"))
                    ? (
                      al_truthy(xaoStrContainsP(leanTxt, "(p_n : BitVec 61)"))
                        ? (
                          al_truthy(xaoStrContainsP(leanTxt, "(p_u : OptVal)"))
                            ? (
                              al_truthy(xaoStrContainsP(leanTxt, "(p_p : OptVal)"))
                                ? (
                                  al_truthy(xaoStrContainsP(leanTxt, "(p_xs : OptVal)"))
                                    ? al_bool((!(al_truthy(xaoStrContainsP(leanTxt, "p___rest")))))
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
  const r5 = xaoStReport(
    "t9a-round-trip-and-lean-cert",
    (al_truthy(rtOk) ? certOk : null),
    "byte-identical annotation round-trip across def/lambda/let/bind/struct/data/type and Lean cert ok"
  );
  return r5;
}

/** t9a part 6: adversarial audit regressions CRITICAL-1/2, HIGH-1/2/3 and MEDIUM-1/2. */
/** @caps (!io !fs !try) */
export function xaoStT9aAdversarial(laws: unknown, tmpDir: unknown): unknown {
  const advUnitOk = (
    al_truthy(xaoTypeExprPWith([sym("result"), sym("i64"), sym("str")], null, true))
      ? (
        al_truthy(xaoTypeExprPWith([sym("pid"), [sym("result"), sym("i64"), sym("str")]], null, true))
          ? (
            al_truthy(xaoTypeExprPWith([sym("or"), [sym("result"), sym("i64"), sym("str")], null], null, true))
              ? (
                al_equal(xaoSplitRetRefinementWith([sym("pid"), [sym("result"), sym("i64"), sym("str")]], null), cons([sym("pid"), [sym("result"), sym("i64"), sym("str")]], null))
                  ? (
                    al_equal(xaoSplitRetRefinementWith([sym("list"), [sym("result"), sym("i64"), sym("str")]], null), cons([sym("list"), [sym("result"), sym("i64"), sym("str")]], null))
                      ? (
                        al_equal(xaoSplitRetRefinementWith([sym("option"), [sym("result"), sym("i64"), sym("str")]], null), cons([sym("option"), [sym("result"), sym("i64"), sym("str")]], null))
                          ? (
                            al_equal(xaoSplitRetRefinementWith([sym("pid"), [sym("or"), sym("!vec"), sym("i64")]], null), cons([sym("pid"), [sym("or"), sym("!vec"), sym("i64")]], null))
                              ? (
                                al_equal(xaoSplitRetRefinementWith([sym("option"), [sym("or"), sym("!vec"), sym("i64")]], null), cons([sym("option"), [sym("or"), sym("!vec"), sym("i64")]], null))
                                  ? (
                                    al_truthy((() => {
                                      const [ok, _fp, _rp] = xaoParseParams([sym("a"), sym("&rest"), true]);
                                      return al_bool((ok === null));
                                    })())
                                      ? (
                                        (xaoValidLambdaFormP([sym("lambda"), [sym("a"), sym("&rest"), [true, [sym("list"), sym("i64")]]], sym("a")]) === null)
                                          ? (
                                            al_truthy((() => {
                                              const [ok, _fp, _rp] = xaoParseParams([sym("xs"), sym("&rest"), [sym("xs"), [sym("list"), sym("i64")]]]);
                                              return al_bool((ok === null));
                                            })())
                                              ? (
                                                (xaoValidLambdaFormP([sym("lambda"), [sym("xs"), sym("&rest"), sym("xs")], sym("xs")]) === null)
                                                  ? (
                                                    al_truthy((() => {
                                                      const [ok, _fp, _rp] = xaoParseParams([sym("_"), sym("_"), sym("&rest"), [sym("xs"), [sym("list"), sym("i64")]]]);
                                                      return ok;
                                                    })())
                                                      ? (
                                                        al_bool((xaoPureExprP([sym("let"), [[[sym("x"), [sym("or"), sym("!vec"), sym("i64")]], 1n]], sym("x")]) === null)) &&
                                                        (
                                                          al_bool((xaoPureExprP([sym("let"), [[[sym("p"), [sym("pid"), sym("!vec")]], sym("q")]], sym("p")]) === null)) &&
                                                          (
                                                            al_bool((xaoPureExprP([sym("let*"), [[[sym("x"), [sym("or"), null, null]], 1n]], sym("x")]) === null)) &&
                                                            (
                                                              al_bool((xaoPureExprP([sym("let"), [[[sym("&rest"), sym("i64")], 1n]], 1n]) === null)) &&
                                                              al_bool((xaoPureExprP([sym("let"), [[[sym("x"), sym("i64"), sym("extra")]], 1n], sym("x")]) === null))
                                                            )
                                                          )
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
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const advSrc = ("(type msg-t (or i64 str))\n" + "(def c1-compound ((u (or i64 str)) (p (pid i64)) &rest (xs (list (or i64 str)))) (list (fx* (let ((y u)) y) 8) (fx* (cond (t u)) 8) (fx* (match u (v v)) 8) (fx* (car xs) 8) (fx* (or u \"hi\") 8) (fx* (and t u) 8) (fx* (case 1 (1 p)) 8) (fx* (bind (a) u a) 8) (fx* (with-arena u) 8) (fx* (pidp p) 8) (fx* (list p) 8) (fx* 'foo 8)))\n" + "(def c2-alias ((c bool) (u (or i64 str)) (p (pid i64)) &rest xs) (list (let ((y u)) (fx* y 8)) (let* ((y p)) (fx* y 8)) (let ((y xs)) (fx* y 8)) (let ((y (if c u 5))) (fx* y 8)) (fx* xs 8) (lambda ((n i64) &rest ys) (fx* ys 8))))\n" + "(def c2-type-alias ((m msg-t)) (list (fx* m 8) (let (((k msg-t) 5)) (fx+ k 0))))\n" + "(def c2-match-setq ((u (or i64 str))) !actors (list (match u (v (fx* v 8))) (match u (u (fx* u 8))) (recv-match (m (fx* m 8))) (let ((y 5)) (setq y u) (fx* y 8))))\n" + "(def h1-result-param ((r (Result i64 str)) (n i64)) -> i64 (fx+ n 0))\n" + "(def h1-result-ret ((r (Result i64 str)) (n i64)) -> (Result i64 str) (Ok (fx+ 2 3)))\n" + "(def h2-bad1 ((n i64)) -> (pid (or !vec i64)) (fx+ n 0))\n" + "(def h2-bad2 ((n i64)) -> (list (or !vec i64)) (fx+ n 0))\n" + "(def h2-bad3 ((n i64)) -> (pid (or nil nil)) (fx+ n 0))\n" + "(def h2-bad4 ((n i64)) -> (pid (or i64)) (fx+ n 0))\n" + "(def h2-bad5 ((n i64)) -> (pid (or (fn (i64) i64 !e) str)) (fx+ n 0))\n" + "(def h2-bad6 ((n i64)) -> (Option (or !vec i64)) (fx+ n 0))\n" + "(def h3-bad-let ((n i64)) -> i64 (let (((x (or !vec i64)) 1)) (fx+ n 0)))\n");
  const advExp = [
    [sym("type"), sym("msg-t"), [sym("or"), sym("i64"), sym("str")]],
    [
      sym("def"),
      sym("c1-compound"),
      [
        [sym("u"), [sym("or"), sym("i64"), sym("str")]],
        [sym("p"), [sym("pid"), sym("i64")]],
        sym("&rest"),
        [sym("xs"), [sym("list"), [sym("or"), sym("i64"), sym("str")]]]
      ],
      [
        sym("list"),
        [sym("fx*"), [sym("let"), [[sym("y"), sym("u")]], sym("y")], 8n],
        [sym("fx*"), [sym("cond"), [true, sym("u")]], 8n],
        [sym("fx*"), [sym("match"), sym("u"), [sym("v"), sym("v")]], 8n],
        [sym("fx*"), [sym("car"), sym("xs")], 8n],
        [sym("fx*"), [sym("or"), sym("u"), "hi"], 8n],
        [sym("fx*"), [sym("and"), true, sym("u")], 8n],
        [sym("fx*"), [sym("case"), 1n, [1n, sym("p")]], 8n],
        [sym("fx*"), [sym("bind"), [sym("a")], sym("u"), sym("a")], 8n],
        [sym("fx*"), [sym("with-arena"), sym("u")], 8n],
        [sym("fx*"), [sym("pidp"), sym("p")], 8n],
        [sym("fx*"), [sym("list"), sym("p")], 8n],
        [sym("fx*"), [sym("quote"), sym("foo")], 8n]
      ]
    ],
    [
      sym("def"),
      sym("c2-alias"),
      [
        [sym("c"), sym("bool")],
        [sym("u"), [sym("or"), sym("i64"), sym("str")]],
        [sym("p"), [sym("pid"), sym("i64")]],
        sym("&rest"),
        sym("xs")
      ],
      [
        sym("list"),
        [sym("let"), [[sym("y"), sym("u")]], [sym("fx*"), sym("y"), 8n]],
        [sym("let*"), [[sym("y"), sym("p")]], [sym("fx*"), sym("y"), 8n]],
        [sym("let"), [[sym("y"), sym("xs")]], [sym("fx*"), sym("y"), 8n]],
        [sym("let"), [[sym("y"), [sym("if"), sym("c"), sym("u"), 5n]]], [sym("fx*"), sym("y"), 8n]],
        [sym("fx*"), sym("xs"), 8n],
        [sym("lambda"), [[sym("n"), sym("i64")], sym("&rest"), sym("ys")], [sym("fx*"), sym("ys"), 8n]]
      ]
    ],
    [
      sym("def"),
      sym("c2-type-alias"),
      [[sym("m"), sym("msg-t")]],
      [
        sym("list"),
        [sym("fx*"), sym("m"), 8n],
        [sym("let"), [[[sym("k"), sym("msg-t")], 5n]], [sym("fx+"), sym("k"), 0n]]
      ]
    ],
    [
      sym("def"),
      sym("c2-match-setq"),
      [[sym("u"), [sym("or"), sym("i64"), sym("str")]]],
      sym("!actors"),
      [
        sym("list"),
        [sym("match"), sym("u"), [sym("v"), [sym("fx*"), sym("v"), 8n]]],
        [sym("match"), sym("u"), [sym("u"), [sym("fx*"), sym("u"), 8n]]],
        [sym("recv-match"), [sym("m"), [sym("fx*"), sym("m"), 8n]]],
        [sym("let"), [[sym("y"), 5n]], [sym("setq"), sym("y"), sym("u")], [sym("fx*"), sym("y"), 8n]]
      ]
    ],
    [
      sym("def"),
      sym("h1-result-param"),
      [[sym("r"), [sym("result"), sym("i64"), sym("str")]], [sym("n"), sym("i64")]],
      sym("->"),
      sym("i64"),
      sym("n")
    ],
    [
      sym("def"),
      sym("h1-result-ret"),
      [[sym("r"), [sym("result"), sym("i64"), sym("str")]], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("result"), sym("i64"), sym("str")],
      [sym("ok"), 5n]
    ],
    [
      sym("def"),
      sym("h2-bad1"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("pid"), [sym("or"), sym("!vec"), sym("i64")]],
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("h2-bad2"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("list"), [sym("or"), sym("!vec"), sym("i64")]],
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("h2-bad3"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("pid"), [sym("or"), null, null]],
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("h2-bad4"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("pid"), [sym("or"), sym("i64")]],
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("h2-bad5"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("pid"), [sym("or"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")], sym("str")]],
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("h2-bad6"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("option"), [sym("or"), sym("!vec"), sym("i64")]],
      [sym("fx+"), sym("n"), 0n]
    ],
    [
      sym("def"),
      sym("h3-bad-let"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [sym("let"), [[[sym("x"), [sym("or"), sym("!vec"), sym("i64")]], 1n]], [sym("fx+"), sym("n"), 0n]]
    ]
  ];
  const advProgOk = xaoStCheckProg("t9a-adv-regressions-prog", advSrc, advExp, laws);
  const resImpMap = xaoFindImpureDefuns(tail(xaoParseProgram("(def h1-pure ((r (Result i64 str))) -> (Result i64 str) r)")));
  const advImpOk = al_bool((!resImpMap.has(sym("h1-pure"))));
  const r6 = xaoStReport(
    "t9a-adversarial-regressions",
    (al_truthy(advUnitOk) ? (al_truthy(advProgOk) ? advImpOk : null) : null),
    (
      (al_truthy(advUnitOk) && al_truthy(advProgOk) && al_truthy(advImpOk))
        ? "CRITICAL-1/2, HIGH-1/2/3, MEDIUM-1/2 regressions all verified"
        : ("unit=" + al_str(advUnitOk) + " prog=" + al_str(advProgOk) + " imp=" + al_str(advImpOk))
    )
  );
  return r6;
}

/** t9a part 7: round-2 cross-tool adversarial regressions (HIGH-1/2, MEDIUM-1/3/4, LOW-1). */
/** @caps (!io !fs !try) */
export function xaoStT9aRound2(laws: unknown, tmpDir: unknown): unknown {
  const h2Src = ("(def (f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n" + "(def (f2 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (fx* (let (((h (fn (i64) i64 !e)) g)) n) 8))\n" + "(def (f3 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let* (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n");
  const h2Exp = [
    [
      sym("def"),
      [sym("f"), sym("!e")],
      [[sym("g"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]], [sym("n"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [sym("let"), [[[sym("h"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]], sym("g")]], sym("n")]
    ],
    [
      sym("def"),
      [sym("f2"), sym("!e")],
      [[sym("g"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]], [sym("n"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [
        sym("fxshl"),
        [sym("let"), [[[sym("h"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]], sym("g")]], sym("n")],
        3n
      ]
    ],
    [
      sym("def"),
      [sym("f3"), sym("!e")],
      [[sym("g"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]], [sym("n"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [sym("let*"), [[[sym("h"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]], sym("g")]], sym("n")]
    ]
  ];
  const h2P = xaoParseProgram(h2Src);
  const h2Ok = (
    al_truthy(head(h2P))
      ? (() => {
        const [of1, sv1, _cr1] = xaoOptimizeProgramCertEx(tail(h2P), laws, 4n, 250n, null);
        const [of2, sv2, cr2] = xaoOptimizeProgramCertEx(tail(h2P), laws, 4n, 250n, true);
        const lt = xaoEmitLeanProofText(cr2, laws);
        return (
          al_equal(of1, h2Exp)
            ? (
              al_equal(of2, h2Exp)
                ? (
                  (al_at(sv1, 1n) === 3n)
                    ? (
                      (al_at(sv2, 1n) === 3n)
                        ? (
                          (al_at(sv2, 2n) === 3n)
                            ? (
                              al_truthy(xaoStrContainsP(lt, "theorem opt_f_sound"))
                                ? (
                                  al_truthy(xaoStrContainsP(lt, "theorem opt_f2_sound"))
                                    ? xaoStrContainsP(lt, "theorem opt_f3_sound")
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
  const h1Src = ("(def h1-a ((u (or i64 str))) (bind (x) (values u) (fx* x 8)))\n" + "(def h1-b ((p (pid i64))) (bind (x) (values p) (fx* x 8)))\n" + "(def h1-c ((u (or i64 str))) (mv-let (x) (values u) (fx* x 8)))\n" + "(def h1-d ((u (or i64 str)) (n i64)) (bind (x y) (values u n) (list (fx* x 8) (fx* y 8))))\n");
  const h1Exp = [
    [
      sym("def"),
      sym("h1-a"),
      [[sym("u"), [sym("or"), sym("i64"), sym("str")]]],
      [sym("bind"), [sym("x")], [sym("values"), sym("u")], [sym("fx*"), sym("x"), 8n]]
    ],
    [
      sym("def"),
      sym("h1-b"),
      [[sym("p"), [sym("pid"), sym("i64")]]],
      [sym("bind"), [sym("x")], [sym("values"), sym("p")], [sym("fx*"), sym("x"), 8n]]
    ],
    [
      sym("def"),
      sym("h1-c"),
      [[sym("u"), [sym("or"), sym("i64"), sym("str")]]],
      [sym("mv-let"), [sym("x")], [sym("values"), sym("u")], [sym("fx*"), sym("x"), 8n]]
    ],
    [
      sym("def"),
      sym("h1-d"),
      [[sym("u"), [sym("or"), sym("i64"), sym("str")]], [sym("n"), sym("i64")]],
      [
        sym("bind"),
        [sym("x"), sym("y")],
        [sym("values"), sym("u"), sym("n")],
        [sym("list"), [sym("fx*"), sym("x"), 8n], [sym("fxshl"), sym("y"), 3n]]
      ]
    ]
  ];
  const h1Ok = xaoStCheckProg("t9a-r2-h1-bind-mv-prog", h1Src, h1Exp, laws);
  const m1Src = ("(def ok-p ((x i64)) -> bool t)\n" + "(def m1-f ((p pid) (n i64)) -> (pid (or (ok-p n) (= n 0))) (progn (fx+ n 0) p))\n" + "(def m1-g ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p 1))) (progn (fx+ n 0) p))\n" + "(def m1-g2 ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p n))) (progn (fx+ n 0) p))\n" + "(def m1-h ((p pid)) -> (pid (or t)) p)\n");
  const m1Exp = [
    [sym("def"), sym("ok-p"), [[sym("x"), sym("i64")]], sym("->"), sym("bool"), true],
    [
      sym("def"),
      sym("m1-f"),
      [[sym("p"), sym("pid")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("pid"), [sym("or"), [sym("ok-p"), sym("n")], [sym("="), sym("n"), 0n]]],
      [sym("progn"), sym("n"), sym("p")]
    ],
    [
      sym("def"),
      sym("m1-g"),
      [[sym("p"), sym("pid")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("pid"), [sym("or"), [sym("ok-p"), sym("n")], [sym("ok-p"), 1n]]],
      [sym("progn"), sym("n"), sym("p")]
    ],
    [
      sym("def"),
      sym("m1-g2"),
      [[sym("p"), sym("pid")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("pid"), [sym("or"), [sym("ok-p"), sym("n")], [sym("ok-p"), sym("n")]]],
      [sym("progn"), sym("n"), sym("p")]
    ],
    [
      sym("def"),
      sym("m1-h"),
      [[sym("p"), sym("pid")]],
      sym("->"),
      [sym("pid"), [sym("or"), true]],
      sym("p")
    ]
  ];
  const m1Ok = xaoStCheckProg("t9a-r2-m1-or-pred-prog", m1Src, m1Exp, laws);
  const m3Ok = (
    al_truthy(xaoStCheckProg(
      "t9a-r2-m3a-alias-uniq-reject",
      "(type UV (!vec i64))\n(def f ((n i64) (x (or i64 UV)) (p (pid UV))) -> i64 (fx+ n 0))\n",
      [
        [sym("type"), sym("uv"), [sym("!vec"), sym("i64")]],
        [
          sym("def"),
          sym("f"),
          [
            [sym("n"), sym("i64")],
            [sym("x"), [sym("or"), sym("i64"), sym("uv")]],
            [sym("p"), [sym("pid"), sym("uv")]]
          ],
          sym("->"),
          sym("i64"),
          [sym("fx+"), sym("n"), 0n]
        ]
      ],
      laws
    ))
      ? (
        al_truthy(xaoStCheckProg(
          "t9a-r2-m3b-alias-rest-list",
          "(type StrList (list str))\n(def f ((n i64) &rest (xs StrList)) -> i64 !io (fx+ n 0))\n",
          [
            [sym("type"), sym("strlist"), [sym("list"), sym("str")]],
            [
              sym("def"),
              sym("f"),
              [[sym("n"), sym("i64")], sym("&rest"), [sym("xs"), sym("strlist")]],
              sym("->"),
              sym("i64"),
              sym("!io"),
              sym("n")
            ]
          ],
          laws
        ))
          ? (
            al_truthy(xaoStCheckProg(
              "t9a-r2-m3c-reserved-pid-alias",
              "(type (pid a) (list a))\n(def f ((n i64) (p (pid i64))) -> i64 (fx+ n 0))\n",
              [
                [sym("type"), [sym("pid"), sym("a")], [sym("list"), sym("a")]],
                [
                  sym("def"),
                  sym("f"),
                  [[sym("n"), sym("i64")], [sym("p"), [sym("pid"), sym("i64")]]],
                  sym("->"),
                  sym("i64"),
                  [sym("fx+"), sym("n"), 0n]
                ]
              ],
              laws
            ))
              ? (
                al_truthy(xaoStCheckProg(
                  "t9a-r2-m3d-bad-alias-nil-nil",
                  "(type U (or nil nil))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                  [
                    [sym("type"), sym("u"), [sym("or"), null, null]],
                    [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
                  ],
                  laws
                ))
                  ? (
                    al_truthy(xaoStCheckProg(
                      "t9a-r2-m3e-bad-alias-arity",
                      "(type U (or i64))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                      [
                        [sym("type"), sym("u"), [sym("or"), sym("i64")]],
                        [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
                      ],
                      laws
                    ))
                      ? xaoStCheckProg(
                        "t9a-r2-m3f-cyclic-alias",
                        "(type A B)\n(type B A)\n(def f ((n i64) (x A)) -> i64 (fx+ n 0))\n",
                        [
                          [sym("type"), sym("a"), sym("b")],
                          [sym("type"), sym("b"), sym("a")],
                          [
                            sym("def"),
                            sym("f"),
                            [[sym("n"), sym("i64")], [sym("x"), sym("a")]],
                            sym("->"),
                            sym("i64"),
                            [sym("fx+"), sym("n"), 0n]
                          ]
                        ],
                        laws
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
  const m4L1Ok = (
    (xaoTypeExprPWith([sym("or"), sym("i64"), [sym("values"), sym("i64"), sym("str")]], null, true) === null)
      ? (
        (xaoTypeExprPWith([sym("pid"), [sym("values"), sym("i64"), sym("str")]], null, true) === null)
          ? (
            (xaoTypeExprPWith([sym("or"), sym("i64"), stringToSymbol("nil")], null, true) === null)
              ? (
                al_truthy(xaoStCheckProg(
                  "t9a-r2-m4-nested-values-reject",
                  "(def f ((n i64) (x (or i64 (values i64 str))) (p (pid (values i64 str)))) -> i64 (fx+ n 0))\n",
                  [
                    [
                      sym("def"),
                      sym("f"),
                      [
                        [sym("n"), sym("i64")],
                        [sym("x"), [sym("or"), sym("i64"), [sym("values"), sym("i64"), sym("str")]]],
                        [sym("p"), [sym("pid"), [sym("values"), sym("i64"), sym("str")]]]
                      ],
                      sym("->"),
                      sym("i64"),
                      [sym("fx+"), sym("n"), 0n]
                    ]
                  ],
                  laws
                ))
                  ? xaoStCheckProg(
                    "t9a-r2-l1-escaped-nil-reject",
                    "(def f ((n i64) (x (or i64 |nil|))) -> i64 (fx+ n 0))\n",
                    [
                      [
                        sym("def"),
                        sym("f"),
                        [[sym("n"), sym("i64")], [sym("x"), [sym("or"), sym("i64"), stringToSymbol("nil")]]],
                        sym("->"),
                        sym("i64"),
                        [sym("fx+"), sym("n"), 0n]
                      ]
                    ],
                    laws
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const r7 = xaoStReport(
    "t9a-round2-cross-tool-regressions",
    (
      al_truthy(h2Ok)
        ? (al_truthy(h1Ok) ? (al_truthy(m1Ok) ? (al_truthy(m3Ok) ? m4L1Ok : null) : null) : null)
        : null
    ),
    (
      (al_truthy(h2Ok) && al_truthy(h1Ok) && al_truthy(m1Ok) && al_truthy(m3Ok) && al_truthy(m4L1Ok))
        ? "HIGH-2, HIGH-1, MEDIUM-1, MEDIUM-3, MEDIUM-4, LOW-1 all verified"
        : ("h2=" + al_str(h2Ok) + " h1=" + al_str(h1Ok) + " m1=" + al_str(m1Ok) + " m3=" + al_str(m3Ok) + " m4l1=" + al_str(m4L1Ok))
    )
  );
  return r7;
}

/** Check a type-declaration fixture without involving the optimizer or relying on a particular error message. */
// local
function xaoStInvalidDeclP(src: string): boolean {
  return al_bool((head(xaoCollectAndValidateAliases(tail(xaoParseProgram(src)), new Map())) === null));
}

/** Self-test Wave-T9B support: !e effect parameters in struct/data/type headers, length-indexed vectors, return-refinement preservation, end-to-end round-trips, and adversarial review regressions (F1..F8). */
/** @caps (!io !fs !exec !try) */
export function xaoStTestT9b(laws: unknown, tmpDir: unknown, certs: unknown): unknown {
  const tpA = mapPut(new Map(), "a", true);
  const epE = mapPut(new Map(), "!e", true);
  const emptySym = stringToSymbol("");
  const r1 = xaoStT9bEparamHeaders(laws, tmpDir, certs, emptySym);
  const r2 = xaoStT9bEparamDecls(laws, tmpDir, certs, tpA, epE);
  const r3 = xaoStT9bVecLengths(laws, tmpDir, certs, tpA, epE);
  const r4 = xaoStT9bRetSplit(laws, tmpDir, certs, epE);
  const r5 = xaoStT9bE2e(laws, tmpDir, certs);
  const r6 = xaoStT9bAdversarial(laws, tmpDir, certs);
  return (
    al_truthy(r1)
      ? (
        al_truthy(r2)
          ? (al_truthy(r3) ? (al_truthy(r4) ? (al_truthy(r5) ? r6 : null) : null) : null)
          : null
      )
      : null
  );
}

/**
 * t9b part 1: effect parameters !e in struct/defstruct/data/type headers, positives and every forbidden
 * binder class.
 */
/** @caps (!io !fs !exec !try) */
export function xaoStT9bEparamHeaders(laws: unknown, tmpDir: unknown, certs: unknown, emptySym: unknown): unknown {
  const hdrOk = (
    al_truthy(xaoTypeHdrValidP([sym("router"), sym("!e")]))
      ? (
        al_equal(xaoTypeHdrName([sym("router"), sym("!e")]), sym("router"))
          ? (
            al_equal(xaoTypeHdrParams([sym("router"), sym("!e")]), [sym("!e")])
              ? (
                (xaoTypeHdrTparams([sym("router"), sym("!e")]) === null)
                  ? (
                    al_equal(xaoTypeHdrEparams([sym("router"), sym("!e")]), [sym("!e")])
                      ? (
                        al_truthy(xaoTypeHdrValidP([sym("pipe"), sym("a"), sym("!e")]))
                          ? (
                            al_equal(xaoTypeHdrParams([sym("pipe"), sym("a"), sym("!e")]), [sym("a"), sym("!e")])
                              ? (
                                al_equal(xaoTypeHdrTparams([sym("pipe"), sym("a"), sym("!e")]), [sym("a")])
                                  ? (
                                    al_equal(xaoTypeHdrEparams([sym("pipe"), sym("a"), sym("!e")]), [sym("!e")])
                                      ? (
                                        al_truthy(xaoTypeHdrValidP([sym("handler"), sym("!e1"), sym("!e2")]))
                                          ? (
                                            al_equal(xaoTypeHdrEparams([sym("handler"), sym("!e1"), sym("!e2")]), [sym("!e1"), sym("!e2")])
                                              ? (
                                                al_truthy(xaoProperListAllP(
                                                  [
                                                    sym("!io"),
                                                    sym("!dyn"),
                                                    sym("!fs"),
                                                    sym("!fs-ro"),
                                                    sym("!fs-rw"),
                                                    sym("!net"),
                                                    sym("!exec"),
                                                    sym("!actors"),
                                                    sym("!jit"),
                                                    sym("!try"),
                                                    sym("!pure"),
                                                    sym("!vec"),
                                                    sym("!map"),
                                                    sym("!i64-vec"),
                                                    sym("!f64-vec"),
                                                    sym("!f32-vec"),
                                                    sym("!i32-vec"),
                                                    sym("!u8-vec"),
                                                    sym("!")
                                                  ],
                                                  ((binder) => {
                                                    return al_bool((xaoTypeHdrValidP([sym("router"), binder]) === null));
                                                  })
                                                ))
                                                  ? (
                                                    al_bool((xaoTypeHdrValidP([sym("pipe"), true, sym("!e")]) === null)) &&
                                                    (
                                                      al_bool((xaoTypeHdrValidP([sym("pipe"), sym("i64"), sym("!e")]) === null)) &&
                                                      (
                                                        al_bool((xaoFnHdrValidP([sym("f"), true]) === null)) &&
                                                        (
                                                          al_bool((xaoFnHdrValidP([sym("f"), sym("i64")]) === null)) &&
                                                          (
                                                            al_bool((xaoTypeHdrValidP([sym("router"), sym("!e"), sym("!e")]) === null)) &&
                                                            (
                                                              al_bool((xaoTypeHdrValidP([sym("router"), sym("!e"), sym("!e")]) === null)) &&
                                                              (
                                                                al_bool((xaoTypeHdrValidP([sym("pipe"), sym("a"), sym("a")]) === null)) &&
                                                                (
                                                                  al_bool((xaoTypeHdrValidP([sym("pipe"), sym("a"), sym("a")]) === null)) &&
                                                                  (
                                                                    al_bool((xaoTypeHdrValidP([sym("router"), stringToSymbol("!e/x")]) === null)) &&
                                                                    (
                                                                      al_bool((xaoTypeHdrValidP([sym("router"), stringToSymbol("!mod/e")]) === null)) &&
                                                                      (
                                                                        al_bool((xaoTypeHdrValidP([sym("router"), stringToSymbol("!/")]) === null)) &&
                                                                        (
                                                                          al_bool((xaoTypeHdrValidP([sym("pipe"), stringToSymbol("a/b"), sym("!e")]) === null)) &&
                                                                          (
                                                                            al_bool((xaoEparamSymP(stringToSymbol("!e/x")) === null)) &&
                                                                            (
                                                                              al_bool((xaoFnHdrValidP([sym("f"), stringToSymbol("!e/x")]) === null)) &&
                                                                              (
                                                                                al_bool((xaoTypeHdrValidP([sym("router")]) === null)) &&
                                                                                al_bool((xaoTypeHdrValidP([sym("router"), emptySym]) === null))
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
  const r1 = xaoStReport(
    "t9b-eparam-type-headers",
    hdrOk,
    "struct/data/type !e header binders accepted; caps, unique sigils, reserved binders, duplicates, and '/' rejected"
  );
  return r1;
}

/** t9b part 2: declaration body validation, undeclared !e rejection and arity/use-site validation. */
/** @caps (!io !fs !exec !try) */
export function xaoStT9bEparamDecls(laws: unknown, tmpDir: unknown, certs: unknown, tpA: unknown, epE: unknown): unknown {
  const declP = xaoParseProgram(("(struct (Router !e) (handler (fn (i64) i64 !e)))\n" + "(defstruct (Router2 !e) (handler (fn (i64) i64 !e)))\n" + "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n" + "(type (Handler !e) (fn (i64) i64 !e))\n" + "(type (PipeAlias a !e) (Pipe a !e))\n"));
  const declAr = (
    al_truthy(head(declP))
      ? xaoCollectAndValidateAliases(tail(declP), new Map())
      : cons(null, null)
  );
  const declAl = tail(declAr);
  const tctxE = xaoMakeTctx(epE, declAl);
  const tctx0 = xaoMakeTctx(null, declAl);
  const declsOk = (
    al_truthy(head(declP))
      ? (
        al_truthy(head(declAr))
          ? (
            al_truthy(xaoTypeExprPWithEff([sym("router"), sym("!e")], null, tctxE, true))
              ? (
                al_truthy(xaoTypeExprPWithEff([sym("router"), sym("!io")], null, tctx0, true))
                  ? (
                    al_truthy(xaoTypeExprPWithEff([sym("router"), sym("!pure")], null, tctx0, true))
                      ? (
                        al_truthy(xaoTypeExprPWithEff([sym("router"), null], null, tctx0, true))
                          ? (
                            al_truthy(xaoTypeExprPWithEff([sym("router"), [sym("!io"), sym("!fs-ro")]], null, tctx0, true))
                              ? (
                                al_truthy(xaoTypeExprPWithEff([sym("router"), [sym("!io"), sym("!e")]], null, tctxE, true))
                                  ? (
                                    al_truthy(xaoTypeExprPWithEff([sym("router2"), sym("!io")], null, tctx0, true))
                                      ? (
                                        al_truthy(xaoTypeExprPWithEff([sym("pipe"), sym("i64"), sym("!e")], null, tctxE, true))
                                          ? (
                                            al_truthy(xaoTypeExprPWithEff([sym("pipe"), sym("a"), sym("!e")], tpA, tctxE, true))
                                              ? (
                                                al_truthy(xaoTypeExprPWithEff([sym("pipe"), [sym("i64-vec"), 4n], sym("!io")], null, tctx0, true))
                                                  ? (
                                                    al_truthy(xaoTypeExprPWithEff([sym("handler"), sym("!e")], null, tctxE, true))
                                                      ? (
                                                        al_truthy(xaoTypeExprPWithEff([sym("handler"), sym("!io")], null, tctx0, true))
                                                          ? (
                                                            al_truthy(xaoTypeExprPWithEff([sym("handler"), [sym("!io"), sym("!e")]], null, tctxE, true))
                                                              ? (
                                                                al_truthy(xaoTypeExprPWithEff([sym("pipealias"), sym("i64"), sym("!e")], null, tctxE, true))
                                                                  ? (
                                                                    al_truthy(xaoTypeExprPWithEff([sym("extrouter"), sym("!e")], null, epE, true))
                                                                      ? (
                                                                        al_truthy(xaoTypeExprPWithEff([sym("extrouter"), sym("!io")], null, null, true))
                                                                          ? (
                                                                            al_truthy(xaoTypeExprPWithEff([sym("extpipe"), sym("i64"), sym("!e")], null, epE, true))
                                                                              ? (
                                                                                al_truthy(xaoTypeExprPWithEff([sym("extrouter"), [sym("!io"), sym("!e")]], null, epE, true))
                                                                                  ? (
                                                                                    (xaoTypeExprPWithEff([sym("extrouter"), sym("!e")], null, null, true) === null)
                                                                                      ? (
                                                                                        (xaoTypeExprPWithEff([sym("extrouter"), sym("!vec")], null, epE, true) === null)
                                                                                          ? (
                                                                                            (xaoTypeExprPWithEff([sym("extrouter"), [sym("!vec"), sym("i64")]], null, epE, true) === null)
                                                                                              ? (
                                                                                                (xaoTypeExprPWithEff(sym("router"), null, tctxE, true) === null)
                                                                                                  ? (
                                                                                                    (xaoTypeExprPWithEff([sym("router")], null, tctxE, true) === null)
                                                                                                      ? (
                                                                                                        (xaoTypeExprPWithEff([sym("router"), sym("!io"), sym("!fs")], null, tctxE, true) === null)
                                                                                                          ? (
                                                                                                            (xaoTypeExprPWithEff([sym("router"), sym("i64")], null, tctxE, true) === null)
                                                                                                              ? (
                                                                                                                (xaoTypeExprPWithEff([sym("router"), sym("!vec")], null, tctxE, true) === null)
                                                                                                                  ? (
                                                                                                                    (xaoTypeExprPWithEff([sym("router"), sym("!e")], null, tctx0, true) === null)
                                                                                                                      ? (
                                                                                                                        (xaoTypeExprPWithEff([sym("pipe"), sym("i64")], null, tctxE, true) === null)
                                                                                                                          ? (
                                                                                                                            (xaoTypeExprPWithEff([sym("pipe"), sym("!io"), sym("i64")], null, tctxE, true) === null)
                                                                                                                              ? (
                                                                                                                                (xaoTypeExprPWithEff([sym("pipe"), [sym("!vec"), sym("i64")], sym("!io")], null, tctx0, true) === null)
                                                                                                                                  ? (
                                                                                                                                    (xaoTypeExprPWithEff(sym("handler"), null, tctxE, true) === null)
                                                                                                                                      ? (
                                                                                                                                        (xaoTypeExprPWithEff([sym("handler")], null, tctxE, true) === null)
                                                                                                                                          ? (
                                                                                                                                            (xaoTypeExprPWithEff([sym("handler"), sym("i64")], null, tctxE, true) === null)
                                                                                                                                              ? (
                                                                                                                                                (xaoTypeExprPWithEff([sym("handler"), sym("!e")], null, tctx0, true) === null)
                                                                                                                                                  ? xaoProperListAllP(
                                                                                                                                                    [
                                                                                                                                                      "(struct (Router !e) (handler (fn (i64) i64 !other)))",
                                                                                                                                                      "(struct Router (handler (fn (i64) i64 !e)))",
                                                                                                                                                      "(defstruct (Router !e) (handler (fn (i64) i64 !bad)))",
                                                                                                                                                      "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !other))))",
                                                                                                                                                      "(data (Pipe a) (PNone) (PStep (f (fn (a) a !e))))",
                                                                                                                                                      "(type (Handler !e) (fn (i64) i64 !other))",
                                                                                                                                                      "(type Handler (fn (i64) i64 !e))",
                                                                                                                                                      "(struct (Bad !e) (x !e))",
                                                                                                                                                      "(type (Bad !e) !e)"
                                                                                                                                                    ],
                                                                                                                                                    ((src) => {
                                                                                                                                                      return xaoStInvalidDeclP(src);
                                                                                                                                                    })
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
  const r2 = xaoStReport(
    "t9b-eparam-decls-and-uses",
    declsOk,
    "struct/defstruct/data/type !e bodies, arity, and use-site validation verified"
  );
  return r2;
}

/** t9b part 3: length-indexed vectors, bounds 0..1048576 and negatives. */
/** @caps (!io !fs !exec !try) */
export function xaoStT9bVecLengths(laws: unknown, tmpDir: unknown, certs: unknown, tpA: unknown, epE: unknown): unknown {
  const vlenOk = (
    al_truthy(xaoProperListAllP(
      [
        "i64-vec",
        "!i64-vec",
        "f64-vec",
        "!f64-vec",
        "f32-vec",
        "!f32-vec",
        "i32-vec",
        "!i32-vec",
        "u8-vec",
        "!u8-vec"
      ],
      ((name) => {
        return xaoBuiltinTypeCtorP(name);
      })
    ))
      ? (
        al_truthy(xaoTypeExprPWith([sym("vec"), sym("i64"), 0n], null, null))
          ? (
            al_truthy(xaoTypeExprPWith([sym("vec"), sym("i64"), 4n], null, null))
              ? (
                al_truthy(xaoTypeExprPWith([sym("vec"), sym("i64"), 1048576n], null, null))
                  ? (
                    al_truthy(xaoTypeExprPWith([sym("vec"), sym("a"), 4n], tpA, null))
                      ? (
                        al_truthy(xaoProperListAllP(
                          [
                            [sym("vec"), [sym("i64-vec"), 4n], 8n],
                            [sym("!vec"), sym("i64"), 0n],
                            [sym("!vec"), sym("i64"), 4n],
                            [sym("!vec"), sym("i64"), 1048576n],
                            [sym("i64-vec"), 0n],
                            [sym("i64-vec"), 4n],
                            [sym("i64-vec"), 1048576n],
                            [sym("!i64-vec"), 4n],
                            [sym("f64-vec"), 8n],
                            [sym("!f64-vec"), 8n],
                            [sym("f32-vec"), 3n],
                            [sym("!f32-vec"), 3n],
                            [sym("i32-vec"), 2n],
                            [sym("!i32-vec"), 2n],
                            [sym("u8-vec"), 16n],
                            [sym("!u8-vec"), 16n],
                            [sym("list"), [sym("i64-vec"), 4n]],
                            [sym("or"), [sym("i64-vec"), 4n], sym("str")],
                            [sym("pid"), [sym("u8-vec"), 16n]]
                          ],
                          ((ty) => {
                            return xaoTypeExprPWith(ty, null, null);
                          })
                        ))
                          ? (
                            al_truthy(xaoTypeExprPWithEff(
                              [sym("fn"), [[sym("f32-vec"), 4n]], [sym("f64-vec"), 4n], sym("!e")],
                              null,
                              epE,
                              null
                            ))
                              ? (
                                al_truthy(xaoProperListAllP(
                                  [
                                    [sym("i64-vec"), -1n],
                                    [sym("!i64-vec"), -1n],
                                    [sym("vec"), sym("i64"), -1n],
                                    [sym("!vec"), sym("i64"), -1n],
                                    [sym("f64-vec"), -5n],
                                    [sym("i64-vec"), 1048577n],
                                    [sym("!vec"), sym("i64"), 1048577n],
                                    [sym("u8-vec"), 1048577n],
                                    [sym("i64-vec"), 999999999999999999999999999n]
                                  ],
                                  ((ty) => {
                                    return al_bool((xaoTypeExprPWith(ty, null, true) === null));
                                  })
                                ))
                                  ? (
                                    (xaoTypeExprPWith([sym("i64-vec"), f64("4.0")], null, true) === null)
                                      ? (
                                        al_truthy(xaoProperListAllP(
                                          [
                                            [sym("i64-vec"), [sym("%f64"), "4.0"]],
                                            [sym("i64-vec"), "4"],
                                            [sym("i64-vec"), sym("n")],
                                            [sym("vec"), sym("i64"), sym("str")],
                                            [sym("i64-vec")],
                                            [sym("!i64-vec")],
                                            [sym("i64-vec"), 4n, 5n],
                                            [sym("vec"), sym("i64"), 4n, 5n],
                                            [sym("!vec"), sym("i64"), 4n, 5n],
                                            [sym("list"), [sym("!i64-vec"), 4n]],
                                            [sym("vec"), [sym("!i64-vec"), 4n], 2n],
                                            [sym("vec"), [sym("!vec"), sym("i64"), 4n], 2n],
                                            [sym("or"), [sym("!i64-vec"), 4n], sym("str")],
                                            [sym("pid"), [sym("!u8-vec"), 16n]]
                                          ],
                                          ((ty) => {
                                            return al_bool((xaoTypeExprPWith(ty, null, true) === null));
                                          })
                                        ))
                                          ? (
                                            (xaoValidLambdaFormP([sym("lambda"), [[sym("v"), [sym("!i64-vec"), 4n]]], sym("v")]) === null)
                                              ? (
                                                (xaoValidLambdaFormP([sym("lambda"), [sym("v")], sym("->"), [sym("!i64-vec"), 4n], sym("v")]) === null)
                                                  ? (
                                                    al_truthy(xaoValidLambdaFormP([sym("lambda"), [[sym("v"), [sym("i64-vec"), 4n]]], sym("->"), [sym("i64-vec"), 4n], sym("v")]))
                                                      ? (
                                                        (xaoPureExprP([sym("bind"), [[sym("v"), [sym("!vec"), sym("i64"), 4n]]], sym("q"), sym("v")]) === null)
                                                          ? xaoPureExprP([sym("bind"), [[sym("v"), [sym("i64-vec"), 4n]]], sym("q"), sym("v")])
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
  const r3 = xaoStReport(
    "t9b-length-indexed-vecs",
    vlenOk,
    "length-indexed vec/!vec/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec validation and bounds enforced"
  );
  return r3;
}

/** t9b part 4: return-refinement splitting and xao-user-struct-ret-p never strip a length or !e. */
/** @caps (!io !fs !exec !try) */
export function xaoStT9bRetSplit(laws: unknown, tmpDir: unknown, certs: unknown, epE: unknown): unknown {
  const splitOk = (
    al_truthy(xaoProperListAllP(
      [
        [sym("i64-vec"), 4n],
        [sym("i64-vec"), [sym("%f64"), "4.0"]],
        [sym("!i64-vec"), 4n],
        [sym("f64-vec"), 8n],
        [sym("!f64-vec"), 8n],
        [sym("f32-vec"), 3n],
        [sym("i32-vec"), 2n],
        [sym("u8-vec"), 16n],
        [sym("!u8-vec"), 16n],
        [sym("vec"), sym("i64"), 4n],
        [sym("!vec"), sym("i64"), 4n]
      ],
      ((ty) => {
        return xaoStUnsplitTypeP(ty);
      })
    ))
      ? (
        al_equal(xaoSplitRetRefinementWith(
          [[sym("i64-vec"), 4n], [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]],
          null
        ), cons([sym("i64-vec"), 4n], [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]))
          ? (
            al_equal(xaoSplitRetRefinementWith(
              [[sym("!i64-vec"), 4n], [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]],
              null
            ), cons([sym("!i64-vec"), 4n], [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]))
              ? (
                al_equal(xaoSplitRetRefinementWith(
                  [[sym("vec"), sym("i64"), 4n], [sym(">"), [sym("vec-len"), sym("result")], 0n]],
                  null
                ), cons([sym("vec"), sym("i64"), 4n], [sym(">"), [sym("vec-len"), sym("result")], 0n]))
                  ? (
                    al_equal(xaoSplitRetRefinementWith(
                      [sym("i64-vec"), [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]],
                      null
                    ), cons(sym("i64-vec"), [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]))
                      ? (
                        al_equal(xaoSplitRetRefinementWithEff([sym("router"), sym("!e")], null, epE), cons([sym("router"), sym("!e")], null))
                          ? (
                            al_equal(xaoSplitRetRefinementWithEff([sym("router"), sym("!io")], null, null), cons([sym("router"), sym("!io")], null))
                              ? (
                                al_equal(xaoSplitRetRefinementWithEff([sym("router"), [sym("!io"), sym("!e")]], null, epE), cons([sym("router"), [sym("!io"), sym("!e")]], null))
                                  ? (
                                    al_equal(xaoSplitRetRefinementWithEff(
                                      [[sym("router"), sym("!e")], [sym("not"), [sym("null"), sym("result")]]],
                                      null,
                                      epE
                                    ), cons([sym("router"), sym("!e")], [sym("not"), [sym("null"), sym("result")]]))
                                      ? (
                                        al_equal(xaoSplitRetRefinementWithEff([sym("pipe"), sym("i64"), sym("!e")], null, epE), cons([sym("pipe"), sym("i64"), sym("!e")], null))
                                          ? (
                                            al_equal(xaoSplitRetRefinementWith([sym("option"), [sym("i64-vec"), 4n]], null), cons([sym("option"), [sym("i64-vec"), 4n]], null))
                                              ? (
                                                al_equal(xaoSplitRetRefinementWithEff([sym("option"), [sym("router"), sym("!e")]], null, epE), cons([sym("option"), [sym("router"), sym("!e")]], null))
                                                  ? (
                                                    al_equal(xaoSplitRetRefinementWith([sym("pid"), [sym("or"), [sym("i64-vec"), 4n], sym("str")]], null), cons([sym("pid"), [sym("or"), [sym("i64-vec"), 4n], sym("str")]], null))
                                                      ? (
                                                        al_equal(xaoSplitRetRefinementWith(
                                                          [sym("list"), [sym("or"), [sym("vec"), sym("i64"), 4n], sym("str")]],
                                                          null
                                                        ), cons([sym("list"), [sym("or"), [sym("vec"), sym("i64"), 4n], sym("str")]], null))
                                                          ? (
                                                            (xaoUserStructRetP([sym("i64-vec"), 4n]) === null)
                                                              ? (
                                                                (xaoUserStructRetP([sym("!i64-vec"), 4n]) === null)
                                                                  ? (
                                                                    (xaoUserStructRetP([sym("f64-vec"), 8n]) === null)
                                                                      ? (
                                                                        (xaoUserStructRetP([sym("!u8-vec"), 16n]) === null)
                                                                          ? (
                                                                            (xaoUserStructRetP([sym("vec"), sym("i64"), 4n]) === null)
                                                                              ? (
                                                                                (xaoUserStructRetP([sym("!vec"), sym("i64"), 4n]) === null)
                                                                                  ? (
                                                                                    (xaoUserStructRetP([[sym("i64-vec"), 4n], [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]]) === null)
                                                                                      ? (
                                                                                        al_truthy(xaoUserStructRetPWithEff([sym("router"), sym("!e")], null, epE))
                                                                                          ? (
                                                                                            al_truthy(xaoUserStructRetPWithEff([sym("pipe"), sym("i64"), sym("!e")], null, epE))
                                                                                              ? (
                                                                                                al_truthy(xaoUserStructRetPWithEff(
                                                                                                  [[sym("router"), sym("!e")], [sym("not"), [sym("null"), sym("result")]]],
                                                                                                  null,
                                                                                                  epE
                                                                                                ))
                                                                                                  ? (
                                                                                                    al_bool((!(head(xaoParseProgram("(def f ((v (i64-vec 4))) -> (i64-vec 4) (->> v))")) === null))) &&
                                                                                                    (
                                                                                                      al_bool((!(head(xaoParseProgram("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (->> v))")) === null))) &&
                                                                                                      (
                                                                                                        al_bool((head(xaoParseProgram("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (->>)) v)")) === null)) &&
                                                                                                        al_bool((head(xaoParseProgram("(def (f !e) ((r (Router !e))) -> ((Router !e) (->>)) !e r)")) === null))
                                                                                                      )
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
          )
          : null
      )
      : null
  );
  const r4 = xaoStReport(
    "t9b-ret-split-no-strip",
    splitOk,
    "-> (i64-vec 4) and -> (Router !e) preserved unsplit; true refinements and xao-user-struct-ret-p exact"
  );
  return r4;
}

/** t9b part 5: parse, optimize, format and reparse round-trip plus fail-closed negatives. */
/** @caps (!io !fs !exec !try) */
export function xaoStT9bE2e(laws: unknown, tmpDir: unknown, certs: unknown): unknown {
  const rtSrc = ("(struct (Router !e) (handler (fn (i64) i64 !e)))\n" + "(defstruct (FixedBuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n" + "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n" + "(type (Handler !e) (fn (i64) i64 !e))\n" + "(type Vec4 (i64-vec 4))\n" + "(def (use-router !e) ((r (Router !e)) (h (Handler !e)) (n i64)) -> (Router !e) !e (progn (funcall h (fx+ 1 2)) r))\n" + "(def use-router-io ((r (Router !io)) (p (Pipe i64 !io)) (n i64)) -> i64 !io (fx+ n 0))\n" + "(def (use-pipe a !e) ((p (Pipe a !e)) (n i64)) -> (Pipe a !e) !e (let (((q (Pipe a !e)) p)) (progn (fx+ 2 3) q)))\n" + "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn (fx+ n 0) v))\n" + "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 (fx+ n 0)))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n");
  const rtExp = ("(struct (router !e) (handler (fn (i64) i64 !e)))\n\n" + "(defstruct (fixedbuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n\n" + "(data (pipe a !e) (pnone) (pstep (f (fn (a) a !e))))\n\n" + "(type (handler !e) (fn (i64) i64 !e))\n\n" + "(type vec4 (i64-vec 4))\n\n" + "(def (use-router !e) ((r (router !e)) (h (handler !e)) (n i64)) -> (router !e) !e (progn (funcall h 3) r))\n\n" + "(def use-router-io ((r (router !io)) (p (pipe i64 !io)) (n i64)) -> i64 !io n)\n\n" + "(def (use-pipe a !e) ((p (pipe a !e)) (n i64)) -> (pipe a !e) !e (let (((q (pipe a !e)) p)) (progn 5 q)))\n\n" + "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn n v))\n\n" + "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 n))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n");
  const rtP1 = xaoParseProgram(rtSrc);
  const rtE2eOk = (
    al_truthy(head(rtP1))
      ? (() => {
        const [of_, _dc, rcnt, vcnt, _on, _nn] = xaoOptimizeProgram(tail(rtP1), laws, 4n, 250n);
        const txt = xaoFormatOut(of_);
        const rtP2 = xaoParseProgram(txt);
        return (
          (rcnt === vcnt)
            ? (
              (rcnt === 5n)
                ? (al_equal(txt, rtExp) ? (al_truthy(head(rtP2)) ? al_equal(tail(rtP2), of_) : null) : null)
                : null
            )
            : null
        );
      })()
      : null
  );
  const negOk = (
    al_truthy(xaoStCheckProg(
      "t9b-neg-bad-struct-hdr-cap",
      "(struct (Router !io) (h (fn (i64) i64 !io)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
      [
        [
          sym("struct"),
          [sym("router"), sym("!io")],
          [sym("h"), [sym("fn"), [sym("i64")], sym("i64"), sym("!io")]]
        ],
        [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
      ],
      laws
    ))
      ? (
        al_truthy(xaoStCheckProg(
          "t9b-neg-bad-struct-undeclared-eff",
          "(struct (Router !e) (h (fn (i64) i64 !other)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
          [
            [
              sym("struct"),
              [sym("router"), sym("!e")],
              [sym("h"), [sym("fn"), [sym("i64")], sym("i64"), sym("!other")]]
            ],
            [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
          ],
          laws
        ))
          ? (
            al_truthy(xaoStCheckProg(
              "t9b-neg-bad-data-undeclared-eff",
              "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !bad))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
              [
                [
                  sym("data"),
                  [sym("pipe"), sym("a"), sym("!e")],
                  [sym("pnone")],
                  [sym("pstep"), [sym("f"), [sym("fn"), [sym("a")], sym("a"), sym("!bad")]]]
                ],
                [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
              ],
              laws
            ))
              ? (
                al_truthy(xaoStCheckProg(
                  "t9b-neg-bad-type-undeclared-eff",
                  "(type (Handler !e) (fn (i64) i64 !bad))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                  [
                    [sym("type"), [sym("handler"), sym("!e")], [sym("fn"), [sym("i64")], sym("i64"), sym("!bad")]],
                    [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
                  ],
                  laws
                ))
                  ? (
                    al_truthy(xaoStCheckProg(
                      "t9b-neg-use-arity-mismatch",
                      "(struct (Router !e) (h (fn (i64) i64 !e)))\n(def f ((r (Router !io !fs)) (n i64)) -> i64 (fx+ n 0))\n",
                      [
                        [
                          sym("struct"),
                          [sym("router"), sym("!e")],
                          [sym("h"), [sym("fn"), [sym("i64")], sym("i64"), sym("!e")]]
                        ],
                        [
                          sym("def"),
                          sym("f"),
                          [[sym("r"), [sym("router"), sym("!io"), sym("!fs")]], [sym("n"), sym("i64")]],
                          sym("->"),
                          sym("i64"),
                          [sym("fx+"), sym("n"), 0n]
                        ]
                      ],
                      laws
                    ))
                      ? (
                        al_truthy(xaoStCheckProg(
                          "t9b-neg-bad-vec-len-neg",
                          "(def f ((v (i64-vec -1)) (n i64)) -> i64 (fx+ n 0))\n",
                          [
                            [
                              sym("def"),
                              sym("f"),
                              [[sym("v"), [sym("i64-vec"), -1n]], [sym("n"), sym("i64")]],
                              sym("->"),
                              sym("i64"),
                              [sym("fx+"), sym("n"), 0n]
                            ]
                          ],
                          laws
                        ))
                          ? (
                            al_truthy(xaoStCheckProg(
                              "t9b-neg-bad-vec-len-over",
                              "(def f ((n i64)) -> (u8-vec 1048577) (fx+ n 0))\n",
                              [
                                [
                                  sym("def"),
                                  sym("f"),
                                  [[sym("n"), sym("i64")]],
                                  sym("->"),
                                  [sym("u8-vec"), 1048577n],
                                  [sym("fx+"), sym("n"), 0n]
                                ]
                              ],
                              laws
                            ))
                              ? (
                                al_truthy(xaoStCheckProg(
                                  "t9b-neg-nested-uniq-vec-len",
                                  "(def f ((xs (list (!i64-vec 4))) (n i64)) -> i64 (fx+ n 0))\n",
                                  [
                                    [
                                      sym("def"),
                                      sym("f"),
                                      [[sym("xs"), [sym("list"), [sym("!i64-vec"), 4n]]], [sym("n"), sym("i64")]],
                                      sym("->"),
                                      sym("i64"),
                                      [sym("fx+"), sym("n"), 0n]
                                    ]
                                  ],
                                  laws
                                ))
                                  ? (
                                    al_truthy(xaoStCheckProg(
                                      "t9b-neg-ret-union-bad-vec-len",
                                      "(def f ((n i64)) -> (pid (or (i64-vec -1) str)) (fx+ n 0))\n",
                                      [
                                        [
                                          sym("def"),
                                          sym("f"),
                                          [[sym("n"), sym("i64")]],
                                          sym("->"),
                                          [sym("pid"), [sym("or"), [sym("i64-vec"), -1n], sym("str")]],
                                          [sym("fx+"), sym("n"), 0n]
                                        ]
                                      ],
                                      laws
                                    ))
                                      ? xaoStCheckProg(
                                        "t9b-neg-ret-refined-bad-vec-len",
                                        "(def f ((n i64)) -> ((i64-vec -1) (> (i64-vec-len result) 0)) (fx+ n 0))\n",
                                        [
                                          [
                                            sym("def"),
                                            sym("f"),
                                            [[sym("n"), sym("i64")]],
                                            sym("->"),
                                            [[sym("i64-vec"), -1n], [sym(">"), [sym("i64-vec-len"), sym("result")], 0n]],
                                            [sym("fx+"), sym("n"), 0n]
                                          ]
                                        ],
                                        laws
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
  const r5 = xaoStReport(
    "t9b-e2e-roundtrip-and-negatives",
    (al_truthy(rtE2eOk) ? negOk : null),
    (
      (al_truthy(rtE2eOk) && al_truthy(negOk))
        ? "end-to-end xao-parse-program round-trip preserved all T9B types and fail-closed negatives held"
        : ("e2e=" + al_str(rtE2eOk) + " neg=" + al_str(negOk))
    )
  );
  return r5;
}

/** t9b part 6: adversarial review regressions F1..F8 (F2 defers its Lean kernel check to certs). */
/** @caps (!io !fs !exec !try) */
export function xaoStT9bAdversarial(laws: unknown, tmpDir: unknown, certs: unknown): unknown {
  const f1Ok = (
    al_truthy(xaoStCheckProg(
      "t9b-f1-reserved-def-t",
      "(def (f T) ((x T) (n i64)) -> i64 (fx+ n 0))\n",
      [
        [
          sym("def"),
          [sym("f"), true],
          [[sym("x"), true], [sym("n"), sym("i64")]],
          sym("->"),
          sym("i64"),
          [sym("fx+"), sym("n"), 0n]
        ]
      ],
      laws
    ))
      ? xaoStCheckProg(
        "t9b-f1-reserved-data-t",
        "(data (Pipe T !e) (PNone) (PStep (f (fn (T) T !e))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
        [
          [
            sym("data"),
            [sym("pipe"), true, sym("!e")],
            [sym("pnone")],
            [sym("pstep"), [sym("f"), [sym("fn"), [true], true, sym("!e")]]]
          ],
          [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
        ],
        laws
      )
      : null
  );
  const f2Lean = xaoStT9bF2Cert(laws);
  const f2Ok = (
    (al_len(f2Lean) > 0n)
      ? (
        al_truthy(xaoStrContainsP(f2Lean, "theorem opt_f_sound"))
          ? (
            al_truthy(xaoStrContainsP(f2Lean, "law_fxmul_8_r_sound"))
              ? (
                (!(al_truthy(xaoStrContainsP(f2Lean, "congrArg"))))
                  ? xaoStDeferKernelCheck("t9b-f2-lean-kernel-router-let", f2Lean, certs)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const f3Ok = (
    al_truthy(xaoStCheckProg(
      "t9b-f3-alias-val-slot-eff-reject",
      "(type (Wrap a) (ExtBox a))\n(def f ((x (Wrap !io)) (n i64)) -> i64 (fx+ n 0))\n",
      [
        [sym("type"), [sym("wrap"), sym("a")], [sym("extbox"), sym("a")]],
        [
          sym("def"),
          sym("f"),
          [[sym("x"), [sym("wrap"), sym("!io")]], [sym("n"), sym("i64")]],
          sym("->"),
          sym("i64"),
          [sym("fx+"), sym("n"), 0n]
        ]
      ],
      laws
    ))
      ? (
        al_truthy(xaoStCheckProg(
          "t9b-f3-alias-unused-arg-reject",
          "(type (Phantom a) i64)\n(def f ((x (Phantom !io)) (n i64)) -> i64 (fx+ n 0))\n",
          [
            [sym("type"), [sym("phantom"), sym("a")], sym("i64")],
            [
              sym("def"),
              sym("f"),
              [[sym("x"), [sym("phantom"), sym("!io")]], [sym("n"), sym("i64")]],
              sym("->"),
              sym("i64"),
              [sym("fx+"), sym("n"), 0n]
            ]
          ],
          laws
        ))
          ? (
            al_truthy(xaoStCheckProg(
              "t9b-f3-alias-unused-bad-vec-reject",
              "(type (Phantom a) i64)\n(def f ((x (Phantom (i64-vec -1))) (n i64)) -> i64 (fx+ n 0))\n",
              [
                [sym("type"), [sym("phantom"), sym("a")], sym("i64")],
                [
                  sym("def"),
                  sym("f"),
                  [[sym("x"), [sym("phantom"), [sym("i64-vec"), -1n]]], [sym("n"), sym("i64")]],
                  sym("->"),
                  sym("i64"),
                  [sym("fx+"), sym("n"), 0n]
                ]
              ],
              laws
            ))
              ? (
                al_truthy(xaoStCheckProg(
                  "t9b-f3-alias-union-subst-reject",
                  "(type (Opt a) (or a nil))\n(def f ((x (Opt nil)) (n i64)) -> i64 (fx+ n 0))\n",
                  [
                    [sym("type"), [sym("opt"), sym("a")], [sym("or"), sym("a"), null]],
                    [
                      sym("def"),
                      sym("f"),
                      [[sym("x"), [sym("opt"), null]], [sym("n"), sym("i64")]],
                      sym("->"),
                      sym("i64"),
                      [sym("fx+"), sym("n"), 0n]
                    ]
                  ],
                  laws
                ))
                  ? xaoStCheckProg(
                    "t9b-f3-alias-union-uniq-reject",
                    "(type (U a) (or a str))\n(def f ((x (U (!vec i64))) (n i64)) -> i64 (fx+ n 0))\n",
                    [
                      [sym("type"), [sym("u"), sym("a")], [sym("or"), sym("a"), sym("str")]],
                      [
                        sym("def"),
                        sym("f"),
                        [[sym("x"), [sym("u"), [sym("!vec"), sym("i64")]]], [sym("n"), sym("i64")]],
                        sym("->"),
                        sym("i64"),
                        [sym("fx+"), sym("n"), 0n]
                      ]
                    ],
                    laws
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const f4Ok = xaoStT9bF4ImportedTypes(laws, tmpDir, certs);
  const f5Ok = (
    al_truthy(xaoStCheckProg(
      "t9b-f5-float-len-no-split",
      "(def f ((x i64)) -> (i64-vec 4.0) (fx+ x 0))\n",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("x"), sym("i64")]],
          sym("->"),
          [sym("i64-vec"), [sym("%f64"), "4.0"]],
          [sym("fx+"), sym("x"), 0n]
        ]
      ],
      laws
    ))
      ? xaoStCheckProg(
        "t9b-f5-float-ref-no-split",
        "(def f ((x i64)) -> (i64 4.0) (fx+ x 0))\n",
        [
          [
            sym("def"),
            sym("f"),
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("i64"), [sym("%f64"), "4.0"]],
            [sym("fx+"), sym("x"), 0n]
          ]
        ],
        laws
      )
      : null
  );
  const f6Ok = xaoStCheckProg(
    "t9b-f6-nested-alias-cycle-restore",
    "(type (Box a) (list a))\n(struct Grid (rows (Box (Box i64))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
    [
      [sym("type"), [sym("box"), sym("a")], [sym("list"), sym("a")]],
      [sym("struct"), sym("grid"), [sym("rows"), [sym("box"), [sym("box"), sym("i64")]]]],
      [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
    ],
    laws
  );
  const f7Ok = (
    al_truthy(xaoStCheckProg(
      "t9b-f7-legacy-nil-field-ok",
      "(data Choice (One (x nil)) (Two))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
      [
        [sym("data"), sym("choice"), [sym("one"), [sym("x"), null]], [sym("two")]],
        [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
      ],
      laws
    ))
      ? (
        al_truthy(xaoStCheckProg(
          "t9b-f7-unique-struct-field-reject",
          "(struct S (v (!vec i64)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
          [
            [sym("struct"), sym("s"), [sym("v"), [sym("!vec"), sym("i64")]]],
            [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
          ],
          laws
        ))
          ? (
            al_truthy(xaoStCheckProg(
              "t9b-f7-dup-decl-reject",
              "(struct S (x i64))\n(struct S (y str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
              [
                [sym("struct"), sym("s"), [sym("x"), sym("i64")]],
                [sym("struct"), sym("s"), [sym("y"), sym("str")]],
                [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
              ],
              laws
            ))
              ? (
                al_truthy(xaoStCheckProg(
                  "t9b-f7-dup-field-reject",
                  "(struct S (x i64) (x str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                  [
                    [sym("struct"), sym("s"), [sym("x"), sym("i64")], [sym("x"), sym("str")]],
                    [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
                  ],
                  laws
                ))
                  ? xaoStCheckProg(
                    "t9b-f7-dup-variant-reject",
                    "(data D (A) (A))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                    [
                      [sym("data"), sym("d"), [sym("a")], [sym("a")]],
                      [sym("def"), sym("f"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("n"), 0n]]
                    ],
                    laws
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const f8Ok = xaoStCheckProg(
    "t9b-f8-user-fn-i64-vec-ret-split",
    "(def i64-vec ((k i64)) -> bool nil)\n(def f ((x any) (n i64)) -> (list (or (i64-vec 4) (futurep x))) (list (fx+ n 0)))\n",
    [
      [sym("def"), sym("i64-vec"), [[sym("k"), sym("i64")]], sym("->"), sym("bool"), null],
      [
        sym("def"),
        sym("f"),
        [[sym("x"), sym("any")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("list"), [sym("or"), [sym("i64-vec"), 4n], [sym("futurep"), sym("x")]]],
        [sym("list"), sym("n")]
      ]
    ],
    laws
  );
  const r6 = xaoStReport(
    "t9b-adversarial-regressions-f1-f8",
    (
      al_truthy(f1Ok)
        ? (
          al_truthy(f2Ok)
            ? (
              al_truthy(f3Ok)
                ? (
                  al_truthy(f4Ok)
                    ? (al_truthy(f5Ok) ? (al_truthy(f6Ok) ? (al_truthy(f7Ok) ? f8Ok : null) : null) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    ),
    (
      (al_truthy(f1Ok) &&
        al_truthy(f2Ok) &&
        al_truthy(f3Ok) &&
        al_truthy(f4Ok) &&
        al_truthy(f5Ok) &&
        al_truthy(f6Ok) &&
        al_truthy(f7Ok) &&
        al_truthy(f8Ok))
        ? "all 8 adversarial review findings (F1..F8) verified including live Lean 4 kernel check"
        : ("f1=" + al_str(f1Ok) + " f2=" + al_str(f2Ok) + " f3=" + al_str(f3Ok) + " f4=" + al_str(f4Ok) + " f5=" + al_str(f5Ok) + " f6=" + al_str(f6Ok) + " f7=" + al_str(f7Ok) + " f8=" + al_str(f8Ok))
    )
  );
  return r6;
}

/**
 * t9b F4: imported parameterized types enforce arity and effect-slot checks, for an in-file module and
 * for external module files.
 */
/** @caps (!io !fs !exec !try) */
export function xaoStT9bF4ImportedTypes(laws: unknown, tmpDir: unknown, certs: unknown): unknown {
  const f4ModPath = xaoPathJoin(tmpDir, "t9b_extmod.aln");
  const _wF4 = writeFile(
    f4ModPath,
    ("(export Box Router)\n" + "(struct (Box a) (v a))\n" + "(struct (Router !e) (h (fn (i64) i64 !e)))\n" + "(struct (Priv a) (p a))\n")
  );
  const f4ExtBadP = xaoParseProgram(("(import t9b_extmod)\n" + "(def bad-arity ((x (t9b_extmod/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n" + "(def bad-eff ((r (t9b_extmod/Router i64)) (n i64)) -> i64 (fx+ n 0))\n" + "(def bad-priv ((p (t9b_extmod/Priv i64)) (n i64)) -> i64 (fx+ n 0))\n" + "(def good-use ((x (t9b_extmod/Box i64)) (r (Router !io)) (n i64)) -> i64 !io (fx+ n 0))\n"));
  const f4ExtOk = (
    al_truthy(head(f4ExtBadP))
      ? (() => {
        const [of_, sv, _cr] = xaoOptimizeProgramGuarded(tail(f4ExtBadP), laws, 4n, 250n, null, tmpDir);
        return (
          al_bool((al_at(sv, 1n) === 1n)) &&
          al_equal(of_, [
            [sym("import"), sym("t9b_extmod")],
            [
              sym("def"),
              sym("bad-arity"),
              [[sym("x"), [sym("t9b_extmod/box"), sym("i64"), sym("str")]], [sym("n"), sym("i64")]],
              sym("->"),
              sym("i64"),
              [sym("fx+"), sym("n"), 0n]
            ],
            [
              sym("def"),
              sym("bad-eff"),
              [[sym("r"), [sym("t9b_extmod/router"), sym("i64")]], [sym("n"), sym("i64")]],
              sym("->"),
              sym("i64"),
              [sym("fx+"), sym("n"), 0n]
            ],
            [
              sym("def"),
              sym("bad-priv"),
              [[sym("p"), [sym("t9b_extmod/priv"), sym("i64")]], [sym("n"), sym("i64")]],
              sym("->"),
              sym("i64"),
              [sym("fx+"), sym("n"), 0n]
            ],
            [
              sym("def"),
              sym("good-use"),
              [
                [sym("x"), [sym("t9b_extmod/box"), sym("i64")]],
                [sym("r"), [sym("router"), sym("!io")]],
                [sym("n"), sym("i64")]
              ],
              sym("->"),
              sym("i64"),
              sym("!io"),
              sym("n")
            ]
          ])
        );
      })()
      : null
  );
  const f4WrapPath = xaoPathJoin(tmpDir, "t9b_wrapmod.aln");
  const _wF4w = writeFile(
    f4WrapPath,
    ("(module t9b_wrapmod\n" + "  (export SupNotice SupCtl WrapBox)\n" + "  (type PrivId sym)\n" + "  (type SupNotice (list (or sym PrivId)))\n" + "  (type SupCtl (or sym (pid SupNotice)))\n" + "  (struct (WrapBox a) (v a)))\n")
  );
  const f4WrapP = xaoParseProgram(("(module client_mod\n" + "  (import t9b_wrapmod :as sup)\n" + "  (type WsSupCmd sup/SupCtl)\n" + "  (type WsSupNotice sup/SupNotice)\n" + "  (struct WsServer (sup (pid WsSupCmd)))\n" + "  (def- step ((t-idx i64) (w !i64-vec)) -> i64-vec (progn (fx* t-idx 4) w))\n" + "  (def bad-arity ((x (sup/WrapBox i64 str)) (n i64)) -> i64 (fx+ n 0))\n" + "  (def bad-priv ((x sup/PrivId) (n i64)) -> i64 (fx+ n 0)))\n"));
  const f4WrapOk = (
    al_truthy(head(f4WrapP))
      ? (() => {
        const [of_, sv, _cr] = xaoOptimizeProgramGuarded(tail(f4WrapP), laws, 4n, 250n, null, tmpDir);
        return (
          al_bool((al_at(sv, 1n) === 1n)) &&
          al_equal(of_, [
            [
              sym("module"),
              sym("client_mod"),
              [sym("import"), sym("t9b_wrapmod"), sym(":as"), sym("sup")],
              [sym("type"), sym("wssupcmd"), sym("sup/supctl")],
              [sym("type"), sym("wssupnotice"), sym("sup/supnotice")],
              [sym("struct"), sym("wsserver"), [sym("sup"), [sym("pid"), sym("wssupcmd")]]],
              [
                sym("def-"),
                sym("step"),
                [[sym("t-idx"), sym("i64")], [sym("w"), sym("!i64-vec")]],
                sym("->"),
                sym("i64-vec"),
                [sym("progn"), [sym("fxshl"), sym("t-idx"), 2n], sym("w")]
              ],
              [
                sym("def"),
                sym("bad-arity"),
                [[sym("x"), [sym("sup/wrapbox"), sym("i64"), sym("str")]], [sym("n"), sym("i64")]],
                sym("->"),
                sym("i64"),
                [sym("fx+"), sym("n"), 0n]
              ],
              [
                sym("def"),
                sym("bad-priv"),
                [[sym("x"), sym("sup/privid")], [sym("n"), sym("i64")]],
                sym("->"),
                sym("i64"),
                [sym("fx+"), sym("n"), 0n]
              ]
            ]
          ])
        );
      })()
      : null
  );
  const f4Ok = (
    al_truthy(f4ExtOk)
      ? (
        al_truthy(f4WrapOk)
          ? (
            al_truthy(xaoStCheckProg(
              "t9b-f4-infile-mod-arity-reject",
              "(module M (export Box) (struct (Box a) (v a)))\n(import M)\n(def bad ((x (M/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n(def ok ((x (M/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
              [
                [
                  sym("module"),
                  sym("m"),
                  [sym("export"), sym("box")],
                  [sym("struct"), [sym("box"), sym("a")], [sym("v"), sym("a")]]
                ],
                [sym("import"), sym("m")],
                [
                  sym("def"),
                  sym("bad"),
                  [[sym("x"), [sym("m/box"), sym("i64"), sym("str")]], [sym("n"), sym("i64")]],
                  sym("->"),
                  sym("i64"),
                  [sym("fx+"), sym("n"), 0n]
                ],
                [
                  sym("def"),
                  sym("ok"),
                  [[sym("x"), [sym("m/box"), sym("i64")]], [sym("n"), sym("i64")]],
                  sym("->"),
                  sym("i64"),
                  sym("n")
                ]
              ],
              laws
            ))
              ? xaoStCheckProg(
                "t9b-f4-unknown-qual-reject",
                "(def bad ((x (Unknown/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
                [
                  [
                    sym("def"),
                    sym("bad"),
                    [[sym("x"), [sym("unknown/box"), sym("i64")]], [sym("n"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    [sym("fx+"), sym("n"), 0n]
                  ]
                ],
                laws
              )
              : null
          )
          : null
      )
      : null
  );
  return f4Ok;
}

/**
 * Self-test Wave-T9C trait support: constrained generic `(tyvar TraitName)` headers, verbatim `(trait ...)` and impl
 * wrapper preservation, impl member optimization, fail-closed malformed constraints, and sequential/parallel parity.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStTestT9c(laws: unknown, tmpDir: unknown): unknown {
  const emptySym = stringToSymbol("");
  const r1 = xaoStT9cGenericHeaders(laws, tmpDir, emptySym);
  const r2 = xaoStCheckProg(
    "t9c-trait-roundtrip",
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64 (ensures (fx>= 1 0))) (eqv ((x a) (y a)) -> bool))\n" + "(def plain ((n i64)) -> i64 (fx+ n 0))\n"),
    [
      [
        sym("trait"),
        [sym("ord"), sym("a")],
        [
          sym("cmp"),
          [[sym("x"), sym("a")], [sym("y"), sym("a")]],
          sym("->"),
          sym("i64"),
          [sym("ensures"), [sym("fx>="), 1n, 0n]]
        ],
        [sym("eqv"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("bool")]
      ],
      [sym("def"), sym("plain"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
    ],
    laws
  );
  const r3 = xaoStCheckProg(
    "t9c-impl-members-optimized",
    ("(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (+ x 0))" + " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n"),
    [
      [
        sym("impl"),
        [sym("ord"), sym("i64")],
        [
          sym("def"),
          sym("cmp"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("i64"),
          sym("x")
        ],
        [
          sym("def"),
          sym("eqv"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("bool"),
          [sym("fx="), sym("x"), sym("y")]
        ]
      ]
    ],
    laws
  );
  const r4 = xaoStCheckProg(
    "t9c-impl-malformed-passthrough",
    ("(impl (Ord) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n" + "(impl (i64 i64) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n" + "(impl (Ord i64 Extra) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n" + "(impl (Ord i64) \"doc\" (def c4 ((x i64)) -> i64 (fx+ x 0)))\n"),
    [
      [
        sym("impl"),
        [sym("ord")],
        [sym("def"), sym("c1"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("x"), 0n]]
      ],
      [
        sym("impl"),
        [sym("i64"), sym("i64")],
        [sym("def"), sym("c2"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("x"), 0n]]
      ],
      [
        sym("impl"),
        [sym("ord"), sym("i64"), sym("extra")],
        [sym("def"), sym("c3"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
      ],
      [
        sym("impl"),
        [sym("ord"), sym("i64")],
        "doc",
        [sym("def"), sym("c4"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
      ]
    ],
    laws
  );
  const r5 = xaoStCheckProg(
    "t9c-constrained-generic-body-optimized",
    "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n",
    [
      [
        sym("def"),
        [sym("max-of"), [sym("a"), sym("ord")], [sym("b"), sym("show")], sym("!e")],
        [[sym("x"), sym("a")], [sym("y"), sym("a")], [sym("n"), sym("i64")]],
        sym("->"),
        sym("a"),
        [sym("progn"), [sym("fxshl"), sym("n"), 3n], sym("x")]
      ]
    ],
    laws
  );
  const r6 = xaoStCheckProg(
    "t9c-malformed-constraint-kept",
    ("(def (bad-ty (a i64)) ((n i64)) -> i64 (fx+ n 0))\n" + "(def (bad-dup-tr (a Ord Ord)) ((n i64)) -> i64 (fx+ n 0))\n" + "(def (bad-dup (a Ord) (a Show)) ((n i64)) -> i64 (fx+ n 0))\n"),
    [
      [
        sym("def"),
        [sym("bad-ty"), [sym("a"), sym("i64")]],
        [[sym("n"), sym("i64")]],
        sym("->"),
        sym("i64"),
        [sym("fx+"), sym("n"), 0n]
      ],
      [
        sym("def"),
        [sym("bad-dup-tr"), [sym("a"), sym("ord"), sym("ord")]],
        [[sym("n"), sym("i64")]],
        sym("->"),
        sym("i64"),
        [sym("fx+"), sym("n"), 0n]
      ],
      [
        sym("def"),
        [sym("bad-dup"), [sym("a"), sym("ord")], [sym("a"), sym("show")]],
        [[sym("n"), sym("i64")]],
        sym("->"),
        sym("i64"),
        [sym("fx+"), sym("n"), 0n]
      ]
    ],
    laws
  );
  const r6b = xaoStCheckProg(
    "w10-t9c-multi-constraint-shadow-and-opt",
    ("(trait (Eq a) (same ((x a) (y a)) -> bool))\n" + "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" + "(impl (Eq i64) (def same ((x i64) (y i64)) -> bool (= x y)))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n" + "(def (fx+ (a Eq Ord)) ((x a) (y a)) -> i64 (if (same x y) (fx* 50 2) (cmp x y)))\n" + "(def caller ((x i64)) -> i64 (fx+ x 0))\n"),
    [
      [
        sym("trait"),
        [sym("eq"), sym("a")],
        [sym("same"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("bool")]
      ],
      [
        sym("trait"),
        [sym("ord"), sym("a")],
        [sym("cmp"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("i64")]
      ],
      [
        sym("impl"),
        [sym("eq"), sym("i64")],
        [
          sym("def"),
          sym("same"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("bool"),
          [sym("="), sym("x"), sym("y")]
        ]
      ],
      [
        sym("impl"),
        [sym("ord"), sym("i64")],
        [
          sym("def"),
          sym("cmp"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("i64"),
          [sym("-"), sym("x"), sym("y")]
        ]
      ],
      [
        sym("def"),
        [sym("fx+"), [sym("a"), sym("eq"), sym("ord")]],
        [[sym("x"), sym("a")], [sym("y"), sym("a")]],
        sym("->"),
        sym("i64"),
        [sym("if"), [sym("same"), sym("x"), sym("y")], 100n, [sym("cmp"), sym("x"), sym("y")]]
      ],
      [
        sym("def"),
        sym("caller"),
        [[sym("x"), sym("i64")]],
        sym("->"),
        sym("i64"),
        [sym("fx+"), sym("x"), 0n]
      ]
    ],
    laws
  );
  const r7 = xaoStT9cMacroGuardImpl(laws, tmpDir);
  const r8 = xaoStT9cParallelParity(laws, tmpDir);
  return (
    al_truthy(r1)
      ? (
        al_truthy(r2)
          ? (
            al_truthy(r3)
              ? (
                al_truthy(r4)
                  ? (
                    al_truthy(r5)
                      ? (al_truthy(r6) ? (al_truthy(r6b) ? (al_truthy(r7) ? r8 : null) : null) : null)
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

/**
 * t9c part 1: constrained generic headers, accepted shapes, binder extraction and every malformed
 * constraint class.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStT9cGenericHeaders(laws: unknown, tmpDir: unknown, emptySym: unknown): unknown {
  const hdrOk = (
    al_truthy(xaoFnHdrValidP([sym("max-of"), [sym("a"), sym("ord")]]))
      ? (
        al_equal(xaoFnHdrName([sym("max-of"), [sym("a"), sym("ord")], [sym("b"), sym("show")], sym("!e")]), sym("max-of"))
          ? (
            al_equal(xaoFnHdrTparams([sym("max-of"), [sym("a"), sym("ord")], [sym("b"), sym("show")], sym("!e")]), [sym("a"), sym("b")])
              ? (
                al_equal(xaoFnHdrEparams([sym("max-of"), [sym("a"), sym("ord")], [sym("b"), sym("show")], sym("!e")]), [sym("!e")])
                  ? (
                    (xaoTparamsSet(
                      xaoFnHdrTparams([sym("max-of"), [sym("a"), sym("ord")], [sym("b"), sym("show")], sym("!e")]),
                      new Map()
                    )).has("a")
                      ? (
                        (xaoTparamsSet(
                          xaoFnHdrTparams([sym("max-of"), [sym("a"), sym("ord")], [sym("b"), sym("show")], sym("!e")]),
                          new Map()
                        )).has("b")
                          ? (
                            al_truthy(xaoFnHdrValidP([sym("mix"), sym("a"), [sym("b"), sym("ord")], sym("!e")]))
                              ? (
                                al_equal(xaoFnHdrTparams([sym("mix"), sym("a"), [sym("b"), sym("ord")], sym("!e")]), [sym("a"), sym("b")])
                                  ? (
                                    al_equal(xaoFnHdrEparams([sym("mix"), sym("a"), [sym("b"), sym("ord")], sym("!e")]), [sym("!e")])
                                      ? (
                                        al_truthy(xaoFnHdrValidP([sym("rel"), [sym("a"), sym("eq"), sym("ord")]]))
                                          ? (
                                            al_equal(xaoFnHdrName([sym("rel"), [sym("a"), sym("eq"), sym("ord")], sym("!e")]), sym("rel")) &&
                                            (
                                              al_equal(xaoFnHdrTparams([sym("rel"), [sym("a"), sym("eq"), sym("ord")], sym("!e")]), [sym("a")]) &&
                                              (
                                                al_equal(xaoFnHdrEparams([sym("rel"), [sym("a"), sym("eq"), sym("ord")], sym("!e")]), [sym("!e")]) &&
                                                (
                                                  al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("ord"), sym("ord")]]) === null)) &&
                                                  (
                                                    al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("ord"), sym("i64")]]) === null)) &&
                                                    (
                                                      al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("ord"), 7n]]) === null)) &&
                                                      (
                                                        al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("i64")]]) === null)) &&
                                                        (
                                                          al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("str")]]) === null)) &&
                                                          (
                                                            al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("bool")]]) === null)) &&
                                                            (
                                                              al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("vec")]]) === null)) &&
                                                              (
                                                                al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("map")]]) === null)) &&
                                                                (
                                                                  al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("fn")]]) === null)) &&
                                                                  (
                                                                    al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("type")]]) === null)) &&
                                                                    (
                                                                      al_bool((xaoFnHdrValidP([sym("f"), [sym("a")]]) === null)) &&
                                                                      (
                                                                        al_bool((xaoFnHdrValidP([sym("f"), null]) === null)) &&
                                                                        (
                                                                          al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), "Ord"]]) === null)) &&
                                                                          (
                                                                            al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), 7n]]) === null)) &&
                                                                            (
                                                                              al_bool((xaoFnHdrValidP([sym("f"), [[sym("a")], sym("ord")]]) === null)) &&
                                                                              (
                                                                                al_bool((xaoFnHdrValidP([sym("f"), [sym("!e"), sym("ord")]]) === null)) &&
                                                                                (
                                                                                  al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("!e")]]) === null)) &&
                                                                                  (
                                                                                    al_bool((xaoFnHdrValidP([sym("f"), [true, sym("ord")]]) === null)) &&
                                                                                    (
                                                                                      al_bool((xaoFnHdrValidP([sym("f"), [sym("i64"), sym("ord")]]) === null)) &&
                                                                                      (
                                                                                        al_bool((xaoFnHdrValidP([sym("f"), [stringToSymbol("a/b"), sym("ord")]]) === null)) &&
                                                                                        (
                                                                                          al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), stringToSymbol("m/Ord")]]) === null)) &&
                                                                                          (
                                                                                            al_bool((xaoFnHdrValidP([sym("f"), [emptySym, sym("ord")]]) === null)) &&
                                                                                            (
                                                                                              al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), emptySym]]) === null)) &&
                                                                                              (
                                                                                                al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("ord")], [sym("a"), sym("show")]]) === null)) &&
                                                                                                al_bool((xaoFnHdrValidP([sym("f"), [sym("a"), sym("ord")], sym("a")]) === null))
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
                                                      )
                                                    )
                                                  )
                                                )
                                              )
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
      )
      : null
  );
  const r1 = xaoStReport(
    "t9c-constrained-generic-headers",
    hdrOk,
    "(tyvar TraitName) binders accepted and typed as value type params; builtin trait names, wrong arity, non-symbols, ! binders, '/' names and duplicates rejected"
  );
  return r1;
}

/**
 * t9c part 7: impl members count as defuns and a trait/impl file never falls back to strict macro-guard
 * mode; the member calling a known macro is restored verbatim.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStT9cMacroGuardImpl(laws: unknown, tmpDir: unknown): unknown {
  const mgSrc = ("(defmacro twice (e) (list 'fx+ e e))\n" + "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))" + " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n" + "(def plain ((n i64)) -> i64 (fx+ n 0))\n");
  const mgP = xaoParseProgram(mgSrc);
  const mgOk = (
    al_truthy(head(mgP))
      ? (() => {
        const [mgOf, mgSv, _mgCr] = xaoOptimizeProgramGuarded(tail(mgP), laws, 4n, 250n, null, tmpDir);
        return (
          al_equal(mgOf, [
            [
              sym("defmacro"),
              sym("twice"),
              [sym("e")],
              [sym("list"), [sym("quote"), sym("fx+")], sym("e"), sym("e")]
            ],
            [
              sym("trait"),
              [sym("ord"), sym("a")],
              [sym("cmp"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("i64")]
            ],
            [
              sym("impl"),
              [sym("ord"), sym("i64")],
              [
                sym("def"),
                sym("cmp"),
                [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
                sym("->"),
                sym("i64"),
                [sym("twice"), [sym("fx+"), sym("x"), 0n]]
              ],
              [
                sym("def"),
                sym("eqv"),
                [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
                sym("->"),
                sym("bool"),
                [sym("fx="), sym("x"), sym("y")]
              ]
            ],
            [sym("def"), sym("plain"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
          ]) &&
          (al_bool((al_at(mgSv, 0n) === 3n)) && al_bool((al_at(mgSv, 1n) === 2n)))
        );
      })()
      : null
  );
  const r7 = xaoStReport(
    "t9c-macro-guard-impl-member",
    mgOk,
    "trait/impl keep the file out of strict mode; the macro-calling impl member is restored verbatim, defuns=3 rewritten=2"
  );
  return r7;
}

/**
 * t9c part 8: sequential and pmap-vec parallel paths agree exactly on a trait/impl/constrained-generic
 * program.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStT9cParallelParity(laws: unknown, tmpDir: unknown): unknown {
  const parSrc = ("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))" + " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n" + "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (fx+ 1 2)))\n" + "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n" + "(def q0 ((x i64)) -> i64 (fx+ x 0))\n" + "(def q1 ((x i64)) -> i64 (fx* x 8))\n" + "(def q2 ((x i64)) -> i64 (fx- x x))\n" + "(def q3 ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n" + "(def q4 ((x i64)) -> i64 (fx+ (fx* 3 4) (fx- 10 5)))\n" + "(def q5 ((x i64)) -> i64 (if t (fx+ x 0) 9))\n");
  const parP = xaoParseLisp(parSrc);
  const parOk = (
    al_truthy(head(parP))
      ? (() => {
        const pf = tail(parP);
        const imp = xaoFindImpureDefuns(pf);
        const sh = xaoCollectTopShadow(pf, new Map());
        const bmap = xaoBuiltinLawNamesMap();
        const [parOf, parSv, parCr] = xaoOptimizeProgramCert(pf, laws, 4n, 250n);
        const [seqOf, seqCnt, seqCr] = xaoOptProgramSeqLoop(pf, laws, 4n, 250n, imp, sh, true, bmap, null, null, null, 0n, 0n, 0n);
        const [ncOf, _ncD, ncRc, ncVc, ncOn, ncNn] = xaoOptimizeProgram(pf, laws, 4n, 250n);
        const leanPar = xaoEmitLeanProofText(parCr, laws);
        const leanSeq = xaoEmitLeanProofText(seqCr, laws);
        return (
          al_equal(parOf, seqOf)
            ? (
              (al_at(parSv, 0n) === al_at(seqCnt, 0n))
                ? (
                  (al_at(parSv, 1n) === al_at(seqCnt, 1n))
                    ? (
                      (al_at(parSv, 2n) === al_at(seqCnt, 2n))
                        ? (
                          al_equal(leanPar, leanSeq)
                            ? (
                              (al_at(parSv, 0n) === 10n)
                                ? (
                                  (al_at(parSv, 1n) === 9n)
                                    ? (
                                      (al_at(parSv, 2n) === 9n)
                                        ? (
                                          al_truthy(xaoStrContainsP(leanPar, "theorem opt_cmp_sound "))
                                            ? (
                                              al_truthy(xaoStrContainsP(leanPar, "theorem opt_cmp_sound_1 "))
                                                ? (
                                                  al_truthy(xaoStrContainsP(leanPar, "theorem opt_eqv_sound "))
                                                    ? (
                                                      al_equal(nth(0n, parOf), nth(0n, pf)) &&
                                                      (
                                                        al_bool((ncRc === 10n)) &&
                                                        (
                                                          al_bool((ncVc === 10n)) &&
                                                          (
                                                            al_bool((ncNn < ncOn)) &&
                                                            al_equal(nth(3n, ncOf), [
                                                              sym("def"),
                                                              [sym("max-of"), [sym("a"), sym("ord")], [sym("b"), sym("show")], sym("!e")],
                                                              [[sym("x"), sym("a")], [sym("y"), sym("a")], [sym("n"), sym("i64")]],
                                                              sym("->"),
                                                              sym("a"),
                                                              [sym("progn"), [sym("fxshl"), sym("n"), 3n], sym("x")]
                                                            ])
                                                          )
                                                        )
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
                )
                : null
            )
            : null
        );
      })()
      : null
  );
  const r8 = xaoStReport(
    "t9c-trait-impl-parallel-parity",
    parOk,
    "10 top-forms (trait + 2 impls + constrained generic) pmap-vec AST, count & Lean4 cert exact parity, defuns=10 certified=9 uncertified-rewritten=10"
  );
  return r8;
}

/**
 * Self-test Wave-T11 semantics: an exact `int` (alias `integer`) and the numeric union `num` (alias `number`) never
 * receive a fixnum-only rewrite, every i64/fixnum rewrite still fires, the i64-only root exception and generic fold
 * fail closed on an `int` return, and Traits v2 supertraits, default methods and parameterized impls survive,
 * shadow their method names, and optimize with sequential == pmap-vec parity.  The five parts run in sequence and
 * every part is evaluated before their results are combined, so each reports whether or not an earlier one failed.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStTestT11(laws: unknown, tmpDir: unknown): unknown {
  const p1 = xaoStTestT11Types(laws);
  const p2 = xaoStTestT11Laws(laws);
  const p3 = xaoStTestT11Taint(laws);
  const p4 = xaoStTestT11DeclTaint(laws);
  const p5 = xaoStTestT11Traits(laws, tmpDir);
  return (
    al_truthy(p1)
      ? (al_truthy(p2) ? (al_truthy(p3) ? (al_truthy(p4) ? p5 : null) : null) : null)
      : null
  );
}

/**
 * Wave-T11 part 1: int/num are primitive type names of their own, only i64/fixnum carries a fix61 fact, and the
 * parameter-kind split, the zero-trust root-step verifier and the Lean certificate binders all agree on that.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStTestT11Types(laws: unknown): unknown {
  const lm = xaoBuildLawMap(laws);
  const ivFix = mapPut(new Map(), sym("x"), sym("fix"));
  const ivInt = mapPut(new Map(), sym("x"), sym("exact-int"));
  const ivNum = mapPut(new Map(), sym("x"), sym("num"));
  const predOk = (
    al_truthy(xaoI64TypeP(sym("i64")))
      ? (
        al_truthy(xaoI64TypeP(sym("fixnum")))
          ? (
            (xaoI64TypeP(sym("int")) === null)
              ? (
                (xaoI64TypeP(sym("integer")) === null)
                  ? (
                    (xaoI64TypeP(sym("num")) === null)
                      ? (
                        (xaoI64TypeP(sym("number")) === null)
                          ? (
                            al_truthy(xaoExactIntTypeP(sym("int")))
                              ? (
                                al_truthy(xaoExactIntTypeP(sym("integer")))
                                  ? (
                                    al_truthy(xaoNumTypeP(sym("num")))
                                      ? (
                                        al_truthy(xaoNumTypeP(sym("number")))
                                          ? (
                                            al_truthy(xaoIntTypeP(sym("int")))
                                              ? (
                                                al_truthy(xaoIntTypeP(sym("i64")))
                                                  ? (
                                                    (xaoIntTypeP(sym("num")) === null)
                                                      ? (
                                                        al_truthy(xaoKnownFieldTypeP(sym("num")))
                                                          ? (
                                                            al_truthy(xaoKnownFieldTypeP(sym("number")))
                                                              ? (
                                                                al_truthy(xaoKnownFieldTypeP(sym("int")))
                                                                  ? (
                                                                    al_truthy(xaoKnownFieldTypeP(sym("integer")))
                                                                      ? (
                                                                        al_bool((xaoReservedTypeAliasNameP("num") === null)) &&
                                                                        (
                                                                          al_bool((xaoReservedTypeAliasNameP("number") === null)) &&
                                                                          (
                                                                            al_eq(xaoDeclaredTypeKind(sym("int")), sym("exact-int")) &&
                                                                            (
                                                                              al_eq(xaoDeclaredTypeKind(sym("number")), sym("num")) &&
                                                                              (
                                                                                al_bool((xaoDeclaredTypeKind(sym("i64")) === null)) &&
                                                                                (
                                                                                  al_eq(xaoDefRootClass(null, [sym("->"), sym("i64")], [sym("x")]), sym("i64")) &&
                                                                                  (
                                                                                    al_eq(xaoDefRootClass(null, [sym("->"), sym("fixnum")], [sym("x")]), sym("i64")) &&
                                                                                    (
                                                                                      al_bool((xaoDefRootClass(null, [sym("->"), sym("int")], [sym("x")]) === null)) &&
                                                                                      (
                                                                                        al_bool((xaoDefRootClass(null, [sym("->"), sym("integer")], [sym("x")]) === null)) &&
                                                                                        al_bool((xaoDefRootClass(null, [sym("->"), sym("num")], [sym("x")]) === null))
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
              )
              : null
          )
          : null
      )
      : null
  );
  const r1 = xaoStReport(
    "t11-int-num-type-predicates",
    predOk,
    "int/integer and num/number are primitive types distinct from i64/fixnum, reserve no user type name, and only an i64/fixnum return keeps the root exception"
  );
  const r1b = xaoStCheckProg(
    "t11-user-num-type-still-optimizes",
    ("(struct Num (val i64) (end i64))\n" + "(type num2 i64)\n" + "(def nf ((x i64)) -> i64 (fx* x 8))\n" + "(def ng ((x num2)) -> num2 (fx* x 8))\n"),
    [
      [sym("struct"), sym("num"), [sym("val"), sym("i64")], [sym("end"), sym("i64")]],
      [sym("type"), sym("num2"), sym("i64")],
      [
        sym("def"),
        sym("nf"),
        [[sym("x"), sym("i64")]],
        sym("->"),
        sym("i64"),
        [sym("fxshl"), sym("x"), 3n]
      ],
      [
        sym("def"),
        sym("ng"),
        [[sym("x"), sym("num2")]],
        sym("->"),
        sym("num2"),
        [sym("fx*"), sym("x"), 8n]
      ]
    ],
    laws
  );
  const kindsOk = (() => {
    const [_psh, piv] = xaoSplitParamInfo(
    [
      [sym("x"), sym("i64")],
      [sym("n"), sym("int")],
      [sym("m"), sym("integer")],
      [sym("y"), sym("num")],
      [sym("z"), sym("number")]
    ],
    new Map(),
    new Map(),
    null
  );
    return (
      al_eq(al_map_get_or(piv, sym("x"), null), sym("fix"))
        ? (
          al_eq(al_map_get_or(piv, sym("n"), null), sym("exact-int"))
            ? (
              al_eq(al_map_get_or(piv, sym("m"), null), sym("exact-int"))
                ? (
                  al_eq(al_map_get_or(piv, sym("y"), null), sym("num"))
                    ? (
                      al_eq(al_map_get_or(piv, sym("z"), null), sym("num"))
                        ? (
                          al_truthy(xaoVarIsFixP(sym("x"), piv))
                            ? (
                              (xaoVarIsFixP(sym("n"), piv) === null)
                                ? (
                                  (xaoVarIsFixP(sym("y"), piv) === null)
                                    ? (
                                      al_truthy(xaoVarIsIntP(sym("n"), piv))
                                        ? (
                                          (xaoVarIsIntP(sym("y"), piv) === null)
                                            ? (
                                              al_truthy(xaoVarIsNonfixTypedP(sym("n"), piv))
                                                ? (
                                                  al_truthy(xaoVarIsNonfixTypedP(sym("y"), piv))
                                                    ? (
                                                      (xaoVarIsNonfixTypedP(sym("x"), piv) === null)
                                                        ? (
                                                          al_truthy(xaoTotalIntP(sym("n"), new Map(), piv))
                                                            ? (
                                                              (xaoTotalFixP(sym("n"), new Map(), piv) === null)
                                                                ? (
                                                                  (xaoTotalIntP(sym("y"), new Map(), piv) === null)
                                                                    ? (
                                                                      al_truthy(xaoExprHasNonfixTypedP([sym("fx+"), [sym("fx*"), sym("n"), 2n], 1n], piv))
                                                                        ? (
                                                                          al_truthy(xaoExprHasNonfixTypedP([sym("list"), [sym("vec"), sym("y")]], piv))
                                                                            ? al_bool((xaoExprHasNonfixTypedP([sym("fx+"), [sym("fx*"), sym("x"), 2n], 1n], piv) === null))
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
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  })();
  const r2 = xaoStReport(
    "t11-int-num-param-kinds",
    kindsOk,
    "int/num parameters carry no fix61 fact, int stays a total exact integer, and the nested-operand scan finds both"
  );
  const verOk = (
    al_truthy(xaoVerifyRootStep(
      [sym("fx+"), sym("x"), 0n],
      sym("x"),
      sym("fxadd-zero-r"),
      sym("fwd"),
      lm,
      null,
      new Map(),
      ivFix
    ))
      ? (
        (xaoVerifyRootStep(
          [sym("fx+"), sym("x"), 0n],
          sym("x"),
          sym("fxadd-zero-r"),
          sym("fwd"),
          lm,
          null,
          new Map(),
          ivInt
        ) === null)
          ? (
            (xaoVerifyRootStep(
              [sym("fx+"), sym("x"), 0n],
              sym("x"),
              sym("fxadd-zero-r"),
              sym("fwd"),
              lm,
              null,
              new Map(),
              ivNum
            ) === null)
              ? (
                al_truthy(xaoVerifyRootStep(
                  [sym("fx*"), sym("x"), 2n],
                  [sym("fxshl"), sym("x"), 1n],
                  sym("fxmul-2-r"),
                  sym("fwd"),
                  lm,
                  null,
                  new Map(),
                  ivFix
                ))
                  ? (
                    al_bool((xaoVerifyRootStep(
                      [sym("fx*"), sym("x"), 2n],
                      [sym("fxshl"), sym("x"), 1n],
                      sym("fxmul-2-r"),
                      sym("fwd"),
                      lm,
                      null,
                      new Map(),
                      ivInt
                    ) === null)) &&
                    (
                      al_bool((xaoVerifyRootStep(
                        [sym("fx*"), sym("x"), 2n],
                        [sym("fxshl"), sym("x"), 1n],
                        sym("fxmul-2-r"),
                        sym("fwd"),
                        lm,
                        null,
                        new Map(),
                        ivNum
                      ) === null)) &&
                      al_bool((xaoVerifyRootStep(
                        [sym("fxand"), sym("x"), 0n],
                        0n,
                        sym("fxand-zero-r"),
                        sym("fwd"),
                        lm,
                        null,
                        new Map(),
                        ivInt
                      ) === null))
                    )
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const r3 = xaoStReport(
    "t11-verifier-rejects-fixnum-step-on-int-num",
    verOk,
    "the zero-trust step verifier accepts fx laws on a fixnum and rejects the same steps on int and num"
  );
  const certOk = (() => {
    const [cok, cbinders, _cvmap, cpmap] = xaoBuildParamCertEnvs(
    [[sym("x"), sym("i64")], [sym("n"), sym("int")], [sym("y"), sym("num")]],
    null,
    new Map(),
    null,
    new Map(),
    new Map()
  );
    return (
      al_truthy(cok)
        ? (
          al_equal(cbinders, ["(p_x : BitVec 61)", "(p_n : Int)", "(p_y : OptVal)"]) &&
          (
            al_eq(al_map_get_or(cpmap, sym("x"), null), sym("tfix")) &&
            (
              al_eq(al_map_get_or(cpmap, sym("n"), null), sym("tint")) &&
              al_eq(al_map_get_or(cpmap, sym("y"), null), sym("total"))
            )
          )
        )
        : null
    );
  })();
  const r4 = xaoStReport(
    "t11-lean-cert-int-is-not-bitvec61",
    certOk,
    "an int parameter is modelled as a mathematical Int and a num parameter as an opaque total OptVal, never as BitVec 61"
  );
  return (
    al_truthy(r1)
      ? (al_truthy(r1b) ? (al_truthy(r2) ? (al_truthy(r3) ? r4 : null) : null) : null)
      : null
  );
}

/**
 * Wave-T11 part 2: whole-program behaviour, where every fixnum-only law fails closed on int/integer and on
 * num/number, i64 and fixnum keep every rewrite, exact ring laws still fire, and no binder launders the taint.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStTestT11Laws(laws: unknown): unknown {
  const r5 = xaoStCheckProg(
    "t11-int-fixnum-laws-fail-closed",
    ("(def f1 ((x int)) -> int (fx+ x 0))\n" + "(def f2 ((x int)) -> int (fx* x 8))\n" + "(def f3 ((x int) (y int)) -> int (fx- (fx+ x y) y))\n" + "(def f4 ((x int)) -> int (fxand x 0))\n" + "(def f5 ((x integer)) -> integer (fx+ x 0))\n" + "(def f6 ((x int)) -> int (fxshl x 0))\n"),
    [
      [sym("def"), sym("f1"), [[sym("x"), sym("int")]], sym("->"), sym("int"), [sym("fx+"), sym("x"), 0n]],
      [sym("def"), sym("f2"), [[sym("x"), sym("int")]], sym("->"), sym("int"), [sym("fx*"), sym("x"), 8n]],
      [
        sym("def"),
        sym("f3"),
        [[sym("x"), sym("int")], [sym("y"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("fx-"), [sym("fx+"), sym("x"), sym("y")], sym("y")]
      ],
      [
        sym("def"),
        sym("f4"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("fxand"), sym("x"), 0n]
      ],
      [
        sym("def"),
        sym("f5"),
        [[sym("x"), sym("integer")]],
        sym("->"),
        sym("integer"),
        [sym("fx+"), sym("x"), 0n]
      ],
      [
        sym("def"),
        sym("f6"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("fxshl"), sym("x"), 0n]
      ]
    ],
    laws
  );
  const r6 = xaoStCheckProg(
    "t11-num-arith-laws-fail-closed",
    ("(def g1 ((y num)) -> num (fx+ y 0))\n" + "(def g2 ((y num)) -> num (+ y 0))\n" + "(def g3 ((y number)) -> number (fx* y 8))\n" + "(def g4 ((y num)) (- y y))\n" + "(def g5 ((y num)) (* y 0))\n"),
    [
      [sym("def"), sym("g1"), [[sym("y"), sym("num")]], sym("->"), sym("num"), [sym("fx+"), sym("y"), 0n]],
      [sym("def"), sym("g2"), [[sym("y"), sym("num")]], sym("->"), sym("num"), [sym("+"), sym("y"), 0n]],
      [
        sym("def"),
        sym("g3"),
        [[sym("y"), sym("number")]],
        sym("->"),
        sym("number"),
        [sym("fx*"), sym("y"), 8n]
      ],
      [sym("def"), sym("g4"), [[sym("y"), sym("num")]], [sym("-"), sym("y"), sym("y")]],
      [sym("def"), sym("g5"), [[sym("y"), sym("num")]], [sym("*"), sym("y"), 0n]]
    ],
    laws
  );
  const r7 = xaoStCheckProg(
    "t11-i64-fixnum-laws-still-fire",
    ("(def h1 ((x i64)) -> i64 (fx* x 8))\n" + "(def h2 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n" + "(def h3 ((x fixnum)) -> fixnum (fx+ x 0))\n" + "(def h4 ((x i64)) -> i64 (fxand x 0))\n"),
    [
      [
        sym("def"),
        sym("h1"),
        [[sym("x"), sym("i64")]],
        sym("->"),
        sym("i64"),
        [sym("fxshl"), sym("x"), 3n]
      ],
      [
        sym("def"),
        sym("h2"),
        [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
        sym("->"),
        sym("i64"),
        sym("x")
      ],
      [sym("def"), sym("h3"), [[sym("x"), sym("fixnum")]], sym("->"), sym("fixnum"), sym("x")],
      [sym("def"), sym("h4"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), 0n]
    ],
    laws
  );
  const r8 = xaoStCheckProg(
    "t11-int-exact-ring-law-ok",
    "(def e1 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n",
    [
      [
        sym("def"),
        sym("e1"),
        [[sym("a"), sym("int")], [sym("b"), sym("int")], [sym("c"), sym("int")]],
        [sym("*"), sym("a"), [sym("+"), sym("b"), sym("c")]]
      ]
    ],
    laws
  );
  const r9 = xaoStCheckProg(
    "t11-int-root-exception-fails-closed",
    ("(def a1 () -> int (+ 1 2))\n" + "(def a2 () -> i64 (+ 1 2))\n" + "(def a3 ((x i64)) -> int (car (cons x 0)))\n" + "(def a4 ((x i64)) -> i64 (car (cons x 0)))\n"),
    [
      [sym("def"), sym("a1"), null, sym("->"), sym("int"), [sym("+"), 1n, 2n]],
      [sym("def"), sym("a2"), null, sym("->"), sym("i64"), 3n],
      [
        sym("def"),
        sym("a3"),
        [[sym("x"), sym("i64")]],
        sym("->"),
        sym("int"),
        [sym("car"), [sym("cons"), sym("x"), 0n]]
      ],
      [sym("def"), sym("a4"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
    ],
    laws
  );
  const r10 = xaoStCheckProg(
    "t11-int-binders-fail-closed",
    ("(def l1 ((x i64)) (let (((y int) (fx+ x 1))) (fx+ y 0)))\n" + "(def l2 ((x i64)) (lambda ((y int)) (fx+ y 0)))\n" + "(def l3 ((x i64)) (let* (((y num) (fx+ x 1))) (fx* y 2)))\n" + "(def l4 ((x i64)) (bind ((y int)) (values (fx+ x 1)) (fx+ y 0)))\n"),
    [
      [
        sym("def"),
        sym("l1"),
        [[sym("x"), sym("i64")]],
        [sym("let"), [[[sym("y"), sym("int")], [sym("fx+"), sym("x"), 1n]]], [sym("fx+"), sym("y"), 0n]]
      ],
      [
        sym("def"),
        sym("l2"),
        [[sym("x"), sym("i64")]],
        [sym("lambda"), [[sym("y"), sym("int")]], [sym("fx+"), sym("y"), 0n]]
      ],
      [
        sym("def"),
        sym("l3"),
        [[sym("x"), sym("i64")]],
        [sym("let*"), [[[sym("y"), sym("num")], [sym("fx+"), sym("x"), 1n]]], [sym("fx*"), sym("y"), 2n]]
      ],
      [
        sym("def"),
        sym("l4"),
        [[sym("x"), sym("i64")]],
        [
          sym("bind"),
          [[sym("y"), sym("int")]],
          [sym("values"), [sym("fx+"), sym("x"), 1n]],
          [sym("fx+"), sym("y"), 0n]
        ]
      ]
    ],
    laws
  );
  const r10b = xaoStCheckProg(
    "t11-untyped-binder-taint-fails-closed",
    ("(def b1 ((x int)) -> int (let ((y x)) (fx* y 8)))\n" + "(def b2 ((x int)) -> int (let ((y (+ x 1))) (fx* y 4)))\n" + "(def b3 ((x int)) -> int (let* ((y x) (z y)) (fx* z 8)))\n" + "(def b4 ((x int)) -> int (par-let ((y x)) (fx* y 8)))\n" + "(def b5 ((x int)) -> int (bind (y) (values x) (fx* y 8)))\n" + "(def b6 ((x int)) -> int (bind (y) x (fx* y 8)))\n" + "(def b7 ((x int)) -> int (mv-let (y) (values x) (fx* y 8)))\n" + "(def b8 ((x int)) -> int (match x (y (fx* y 8))))\n" + "(def b9 ((x int)) -> int (let ((y (fx+ x 1))) (fx* y 8)))\n" + "(def b10 ((x num)) -> num (let ((y (if t x 1))) (fx* y 8)))\n"),
    [
      [
        sym("def"),
        sym("b1"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("let"), [[sym("y"), sym("x")]], [sym("fx*"), sym("y"), 8n]]
      ],
      [
        sym("def"),
        sym("b2"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("let"), [[sym("y"), [sym("+"), sym("x"), 1n]]], [sym("fx*"), sym("y"), 4n]]
      ],
      [
        sym("def"),
        sym("b3"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("let*"), [[sym("y"), sym("x")], [sym("z"), sym("y")]], [sym("fx*"), sym("z"), 8n]]
      ],
      [
        sym("def"),
        sym("b4"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("par-let"), [[sym("y"), sym("x")]], [sym("fx*"), sym("y"), 8n]]
      ],
      [
        sym("def"),
        sym("b5"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("bind"), [sym("y")], [sym("values"), sym("x")], [sym("fx*"), sym("y"), 8n]]
      ],
      [
        sym("def"),
        sym("b6"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("bind"), [sym("y")], sym("x"), [sym("fx*"), sym("y"), 8n]]
      ],
      [
        sym("def"),
        sym("b7"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("mv-let"), [sym("y")], [sym("values"), sym("x")], [sym("fx*"), sym("y"), 8n]]
      ],
      [
        sym("def"),
        sym("b8"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("match"), sym("x"), [sym("y"), [sym("fx*"), sym("y"), 8n]]]
      ],
      [
        sym("def"),
        sym("b9"),
        [[sym("x"), sym("int")]],
        sym("->"),
        sym("int"),
        [sym("let"), [[sym("y"), [sym("fx+"), sym("x"), 1n]]], [sym("fx*"), sym("y"), 8n]]
      ],
      [
        sym("def"),
        sym("b10"),
        [[sym("x"), sym("num")]],
        sym("->"),
        sym("num"),
        [sym("let"), [[sym("y"), [sym("if"), true, sym("x"), 1n]]], [sym("fx*"), sym("y"), 8n]]
      ]
    ],
    laws
  );
  return (
    al_truthy(r5)
      ? (
        al_truthy(r6)
          ? (
            al_truthy(r7)
              ? (al_truthy(r8) ? (al_truthy(r9) ? (al_truthy(r10) ? r10b : null) : null) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Wave-T11 part 3: a trusted custom law is never certified sound over exact integers, expression taint kinds
 * propagate exact-int and num correctly, and a container impl optimizes its members like any other impl.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStTestT11Taint(laws: unknown): unknown {
  const clParsed = xaoParseLawForms([[sym("law"), sym("t11-fx-id"), [sym("a")], [sym("fx*"), sym("a"), 1n], [sym("fx+"), sym("a"), 0n]]]);
  const clLaws = (al_truthy(head(clParsed)) ? xaoAppendFast(laws, tail(clParsed)) : laws);
  const r10c = (
    (!(head(clParsed) === null))
      ? xaoStCheckProg(
        "t11-custom-law-blocked-on-int-num",
        ("(def d1 ((x int)) -> int (let ((y x)) (fx* y 1)))\n" + "(def d2 ((x num)) -> num (let ((y x)) (fx* y 1)))\n" + "(def d3 ((x int)) -> int (fx* x 1))\n" + "(def d4 ((x num)) -> num (match x (y (fx* y 1))))\n"),
        [
          [
            sym("def"),
            sym("d1"),
            [[sym("x"), sym("int")]],
            sym("->"),
            sym("int"),
            [sym("let"), [[sym("y"), sym("x")]], [sym("fx*"), sym("y"), 1n]]
          ],
          [
            sym("def"),
            sym("d2"),
            [[sym("x"), sym("num")]],
            sym("->"),
            sym("num"),
            [sym("let"), [[sym("y"), sym("x")]], [sym("fx*"), sym("y"), 1n]]
          ],
          [sym("def"), sym("d3"), [[sym("x"), sym("int")]], sym("->"), sym("int"), [sym("fx*"), sym("x"), 1n]],
          [
            sym("def"),
            sym("d4"),
            [[sym("x"), sym("num")]],
            sym("->"),
            sym("num"),
            [sym("match"), sym("x"), [sym("y"), [sym("fx*"), sym("y"), 1n]]]
          ]
        ],
        clLaws
      )
      : null
  );
  const taintOk = (() => {
    const [_tsh, tiv] = xaoSplitParamInfo(
    [[sym("x"), sym("i64")], [sym("n"), sym("int")], [sym("y"), sym("num")]],
    new Map(),
    new Map(),
    null
  );
    return (
      al_bool((xaoExprTaintKind([sym("fx+"), sym("x"), 1n], new Map(), tiv) === null)) &&
      (
        al_eq(xaoExprTaintKind(sym("n"), new Map(), tiv), sym("exact-int")) &&
        (
          al_eq(xaoExprTaintKind([sym("+"), sym("n"), 1n], new Map(), tiv), sym("exact-int")) &&
          (
            al_eq(xaoExprTaintKind([sym("if"), true, sym("n"), 1n], new Map(), tiv), sym("num")) &&
            (
              al_eq(xaoExprTaintKind(sym("y"), new Map(), tiv), sym("num")) &&
              (
                al_eq(xaoExprTaintKind([sym("+"), sym("n"), sym("y")], new Map(), tiv), sym("num")) &&
                (
                  al_eq(xaoScrutineePvarKind(sym("n"), null, new Map(), tiv), sym("exact-int")) &&
                  (
                    al_eq(xaoScrutineePvarKind(sym("y"), true, new Map(), tiv), sym("num")) &&
                    (
                      al_eq(xaoScrutineePvarKind([sym("cons"), sym("x"), 1n], true, new Map(), tiv), sym("non-int")) &&
                      (
                        al_bool((xaoScrutineePvarKind(sym("x"), null, new Map(), tiv) === null)) &&
                        (
                          al_eq(al_map_get_or(xaoIntvarsBindPatVars([sym("p"), sym("q")], sym("exact-int"), new Map()), sym("p"), null), sym("exact-int")) &&
                          (
                            al_eq(al_map_get_or(xaoIntvarsBindPatVars([sym("p")], sym("non-int"), new Map()), sym("p"), null), sym("non-int")) &&
                            al_bool((al_map_get_or(xaoIntvarsBindPatVars([sym("p")], null, mapPut(new Map(), sym("p"), sym("fix"))), sym("p"), null) === null))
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
  })();
  const r10d = xaoStReport(
    "t11-expr-taint-kinds",
    taintOk,
    "an int-valued expression taints a binder as exact-int, anything mentioning num as num, and pattern binders inherit that kind"
  );
  const r10e = xaoStCheckProg(
    "t11-container-impl-members-optimized",
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" + "(impl (Ord (list i64)) (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0))" + " (def len ((x i64)) -> str \"s\"))\n" + "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
    [
      [
        sym("trait"),
        [sym("ord"), sym("a")],
        [sym("cmp"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("i64")]
      ],
      [
        sym("impl"),
        [sym("ord"), [sym("list"), sym("i64")]],
        [
          sym("def"),
          sym("cmp"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("i64"),
          sym("x")
        ],
        [sym("def"), sym("len"), [[sym("x"), sym("i64")]], sym("->"), sym("str"), "s"]
      ],
      [
        sym("def"),
        sym("user"),
        [[sym("ys"), [sym("list"), sym("i64")]]],
        [sym("if"), true, [sym("len"), sym("ys")], 1n]
      ]
    ],
    laws
  );
  return (al_truthy(r10c) ? (al_truthy(r10d) ? r10e : null) : null);
}

/**
 * Wave-T11 part 4: declared `int`/`num` result positions the optimizer only sees through a callee signature or a
 * field (struct fields, ADT variant fields, def returns, module-qualified callees, setq-mutated binders) and the
 * taint index that records them.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStTestT11DeclTaint(laws: unknown): unknown {
  const clParsed = xaoParseLawForms([[sym("law"), sym("t11-fx-id"), [sym("a")], [sym("fx*"), sym("a"), 1n], [sym("fx+"), sym("a"), 0n]]]);
  const clLaws = (al_truthy(head(clParsed)) ? xaoAppendFast(laws, tail(clParsed)) : laws);
  const declSrc = ("(struct S (v int) (w i64) (q num))\n" + "(data T (A (n int)) (B (m i64)) (C (p num)))\n" + "(def g ((x i64)) -> int (+ x 1))\n" + "(def gn ((x i64)) -> num (+ x 1))\n" + "(module mm (def mf ((x i64)) -> int (+ x 1)))\n" + "(def e1 ((s S)) (fx* (s-v s) 8))\n" + "(def e2 ((s S)) (fx* (s-q s) 8))\n" + "(def e3 ((t T)) (fx* (A-n t) 8))\n" + "(def e4 ((t T)) (fx* (C-p t) 8))\n" + "(def e5 ((x i64)) (fx* (g x) 8))\n" + "(def e6 ((x i64)) (fx* (gn x) 8))\n" + "(def e7 ((x i64)) (fx* (mm/mf x) 8))\n" + "(def e8 ((s S)) (let ((y (s-v s))) (fx* y 8)))\n" + "(def e9 ((x i64)) (match (g x) (y (fx* y 8))))\n");
  const declExp = [
    [sym("struct"), sym("s"), [sym("v"), sym("int")], [sym("w"), sym("i64")], [sym("q"), sym("num")]],
    [
      sym("data"),
      true,
      [sym("a"), [sym("n"), sym("int")]],
      [sym("b"), [sym("m"), sym("i64")]],
      [sym("c"), [sym("p"), sym("num")]]
    ],
    [sym("def"), sym("g"), [[sym("x"), sym("i64")]], sym("->"), sym("int"), [sym("+"), sym("x"), 1n]],
    [sym("def"), sym("gn"), [[sym("x"), sym("i64")]], sym("->"), sym("num"), [sym("+"), sym("x"), 1n]],
    [
      sym("module"),
      sym("mm"),
      [sym("def"), sym("mf"), [[sym("x"), sym("i64")]], sym("->"), sym("int"), [sym("+"), sym("x"), 1n]]
    ],
    [sym("def"), sym("e1"), [[sym("s"), sym("s")]], [sym("fx*"), [sym("s-v"), sym("s")], 8n]],
    [sym("def"), sym("e2"), [[sym("s"), sym("s")]], [sym("fx*"), [sym("s-q"), sym("s")], 8n]],
    [sym("def"), sym("e3"), [[true, true]], [sym("fx*"), [sym("a-n"), true], 8n]],
    [sym("def"), sym("e4"), [[true, true]], [sym("fx*"), [sym("c-p"), true], 8n]],
    [sym("def"), sym("e5"), [[sym("x"), sym("i64")]], [sym("fx*"), [sym("g"), sym("x")], 8n]],
    [sym("def"), sym("e6"), [[sym("x"), sym("i64")]], [sym("fx*"), [sym("gn"), sym("x")], 8n]],
    [sym("def"), sym("e7"), [[sym("x"), sym("i64")]], [sym("fx*"), [sym("mm/mf"), sym("x")], 8n]],
    [
      sym("def"),
      sym("e8"),
      [[sym("s"), sym("s")]],
      [sym("let"), [[sym("y"), [sym("s-v"), sym("s")]]], [sym("fx*"), sym("y"), 8n]]
    ],
    [
      sym("def"),
      sym("e9"),
      [[sym("x"), sym("i64")]],
      [sym("match"), [sym("g"), sym("x")], [sym("y"), [sym("fx*"), sym("y"), 8n]]]
    ]
  ];
  const r10g = xaoStCheckProg("t11-declared-result-taint-fails-closed", declSrc, declExp, laws);
  const r10h = (
    (!(head(clParsed) === null))
      ? xaoStCheckProg(
        "t11-declared-result-taint-custom-law-blocked",
        ("(struct S (v int) (q num))\n" + "(data T (A (n int)) (C (p num)))\n" + "(def g ((x i64)) -> int (+ x 1))\n" + "(def gn ((x i64)) -> num (+ x 1))\n" + "(def c1 ((s S)) (fx* (s-v s) 1))\n" + "(def c2 ((s S)) (fx* (s-q s) 1))\n" + "(def c3 ((t T)) (fx* (A-n t) 1))\n" + "(def c4 ((t T)) (fx* (C-p t) 1))\n" + "(def c5 ((x i64)) (fx* (g x) 1))\n" + "(def c6 ((x i64)) (fx* (gn x) 1))\n" + "(def c7 ((s S)) (let ((y (s-v s))) (fx* y 1)))\n"),
        [
          [sym("struct"), sym("s"), [sym("v"), sym("int")], [sym("q"), sym("num")]],
          [sym("data"), true, [sym("a"), [sym("n"), sym("int")]], [sym("c"), [sym("p"), sym("num")]]],
          [sym("def"), sym("g"), [[sym("x"), sym("i64")]], sym("->"), sym("int"), [sym("+"), sym("x"), 1n]],
          [sym("def"), sym("gn"), [[sym("x"), sym("i64")]], sym("->"), sym("num"), [sym("+"), sym("x"), 1n]],
          [sym("def"), sym("c1"), [[sym("s"), sym("s")]], [sym("fx*"), [sym("s-v"), sym("s")], 1n]],
          [sym("def"), sym("c2"), [[sym("s"), sym("s")]], [sym("fx*"), [sym("s-q"), sym("s")], 1n]],
          [sym("def"), sym("c3"), [[true, true]], [sym("fx*"), [sym("a-n"), true], 1n]],
          [sym("def"), sym("c4"), [[true, true]], [sym("fx*"), [sym("c-p"), true], 1n]],
          [sym("def"), sym("c5"), [[sym("x"), sym("i64")]], [sym("fx*"), [sym("g"), sym("x")], 1n]],
          [sym("def"), sym("c6"), [[sym("x"), sym("i64")]], [sym("fx*"), [sym("gn"), sym("x")], 1n]],
          [
            sym("def"),
            sym("c7"),
            [[sym("s"), sym("s")]],
            [sym("let"), [[sym("y"), [sym("s-v"), sym("s")]]], [sym("fx*"), sym("y"), 1n]]
          ]
        ],
        clLaws
      )
      : null
  );
  const idx = xaoCollectTaintDecls(
    [
      [sym("struct"), sym("s"), [sym("v"), sym("int")], [sym("w"), sym("i64")], [sym("q"), sym("num")]],
      [
        sym("data"),
        true,
        [sym("a"), [sym("n"), sym("int")]],
        [sym("b"), [sym("m"), sym("i64")]],
        [sym("c"), [sym("p"), sym("num")]]
      ],
      [sym("def"), sym("g"), [[sym("x"), sym("i64")]], sym("->"), sym("int"), [sym("+"), sym("x"), 1n]],
      [sym("def"), sym("gn"), [[sym("x"), sym("i64")]], sym("->"), sym("num"), [sym("+"), sym("x"), 1n]],
      [sym("def"), sym("gi"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("+"), sym("x"), 1n]],
      [
        sym("def"),
        sym("gr"),
        [[sym("x"), sym("i64")]],
        sym("->"),
        [sym("int"), [sym(">"), sym("result"), 0n]],
        [sym("+"), sym("x"), 1n]
      ],
      [
        sym("module"),
        sym("mm"),
        [sym("def"), sym("mf"), [[sym("x"), sym("i64")]], sym("->"), sym("int"), [sym("+"), sym("x"), 1n]]
      ]
    ],
    new Map()
  );
  const idxOk = (
    al_eq(al_map_get_or(idx, stringToSymbol("s-v"), null), sym("ret-exact-int"))
      ? (
        al_eq(al_map_get_or(idx, stringToSymbol("s-q"), null), sym("ret-num"))
          ? (
            (al_map_get_or(idx, stringToSymbol("s-w"), null) === null)
              ? (
                (al_map_get_or(idx, stringToSymbol("s-with-v"), null) === null)
                  ? (
                    al_eq(al_map_get_or(idx, stringToSymbol("a-n"), null), sym("ret-exact-int"))
                      ? (
                        al_eq(al_map_get_or(idx, stringToSymbol("c-p"), null), sym("ret-num"))
                          ? (
                            (al_map_get_or(idx, stringToSymbol("b-m"), null) === null)
                              ? (
                                al_eq(al_map_get_or(idx, sym("g"), null), sym("ret-exact-int"))
                                  ? (
                                    al_eq(al_map_get_or(idx, sym("gn"), null), sym("ret-num"))
                                      ? (
                                        (al_map_get_or(idx, sym("gi"), null) === null)
                                          ? (
                                            al_eq(al_map_get_or(idx, sym("gr"), null), sym("ret-exact-int"))
                                              ? (
                                                al_eq(al_map_get_or(idx, stringToSymbol("mm/mf"), null), sym("ret-exact-int"))
                                                  ? (
                                                    al_eq(xaoDeclResultTaintKind(sym("integer")), sym("ret-exact-int"))
                                                      ? (
                                                        al_eq(xaoDeclResultTaintKind(sym("number")), sym("ret-num"))
                                                          ? (
                                                            (xaoDeclResultTaintKind([sym("list"), sym("int")]) === null)
                                                              ? (
                                                                (xaoDeclResultTaintKind(sym("i64")) === null)
                                                                  ? (
                                                                    (xaoVarIsIntP(sym("g"), idx) === null)
                                                                      ? ((xaoVarIsFixP(sym("g"), idx) === null) ? xaoVarIsNonfixTypedP(sym("g"), idx) : null)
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
              )
              : null
          )
          : null
      )
      : null
  );
  const r10i = xaoStReport(
    "t11-declared-result-taint-index",
    idxOk,
    "def, impl and field result types index as ret-exact-int/ret-num under plain and module-qualified names, i64 and field updaters not at all"
  );
  const r10f = (
    (!(head(clParsed) === null))
      ? xaoStCheckProg(
        "t11-setq-mutated-int-stays-fail-closed",
        ("(def m1 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 1)))\n" + "(def m2 ((x int)) -> int (let (((y int) x)) (setq y y) (fx* y 1)))\n" + "(def m3 ((x num)) -> num (let ((y x)) (setq y y) (fx* y 1)))\n" + "(def m4 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 8)))\n"),
        [
          [
            sym("def"),
            sym("m1"),
            [[sym("x"), sym("int")]],
            sym("->"),
            sym("int"),
            [sym("let"), [[sym("y"), sym("x")]], [sym("setq"), sym("y"), sym("y")], [sym("fx*"), sym("y"), 1n]]
          ],
          [
            sym("def"),
            sym("m2"),
            [[sym("x"), sym("int")]],
            sym("->"),
            sym("int"),
            [
              sym("let"),
              [[[sym("y"), sym("int")], sym("x")]],
              [sym("setq"), sym("y"), sym("y")],
              [sym("fx*"), sym("y"), 1n]
            ]
          ],
          [
            sym("def"),
            sym("m3"),
            [[sym("x"), sym("num")]],
            sym("->"),
            sym("num"),
            [sym("let"), [[sym("y"), sym("x")]], [sym("setq"), sym("y"), sym("y")], [sym("fx*"), sym("y"), 1n]]
          ],
          [
            sym("def"),
            sym("m4"),
            [[sym("x"), sym("int")]],
            sym("->"),
            sym("int"),
            [sym("let"), [[sym("y"), sym("x")]], [sym("setq"), sym("y"), sym("y")], [sym("fx*"), sym("y"), 8n]]
          ]
        ],
        clLaws
      )
      : null
  );
  return (al_truthy(r10g) ? (al_truthy(r10h) ? (al_truthy(r10i) ? r10f : null) : null) : null);
}

/**
 * Wave-T11 part 5: Traits v2 supertraits, default methods and parameterized impls survive a roundtrip and
 * optimize, a default method shadows a builtin, malformed impls fail closed, the macro guard stays off, and the
 * sequential and pmap-vec paths agree exactly.
 */
/** @caps (!io !fs-ro !try) */
export function xaoStTestT11Traits(laws: unknown, tmpDir: unknown): unknown {
  const r11 = xaoStCheckProg(
    "t11-traits-v2-roundtrip-and-opt",
    ("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n" + "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)" + " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n" + "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b)) \"doc\" (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0)))\n" + "(def q0 ((x i64)) -> i64 (fx* x 8))\n"),
    [
      [
        sym("trait"),
        [sym("eq"), sym("a")],
        [sym("def"), sym("eqv"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("bool")]
      ],
      [
        sym("trait"),
        [sym("ord"), sym("a")],
        sym(":super"),
        [sym("eq"), sym("a")],
        [sym("def"), sym("cmp"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("i64")],
        [
          sym("def"),
          sym("le"),
          [[sym("x"), sym("a")], [sym("y"), sym("a")]],
          sym("->"),
          sym("bool"),
          [sym("fx<="), [sym("fx+"), [sym("cmp"), sym("x"), sym("y")], 0n], 0n]
        ]
      ],
      [
        sym("impl"),
        [sym("ord"), sym("i64")],
        [
          sym("def"),
          sym("cmp"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("i64"),
          sym("x")
        ]
      ],
      [
        sym("impl"),
        [[sym("a"), sym("ord")]],
        [sym("ord"), [sym("list"), sym("a")]],
        [
          sym("def"),
          sym("cmp"),
          [[sym("x"), [sym("list"), sym("a")]], [sym("y"), [sym("list"), sym("a")]]],
          sym("->"),
          sym("i64"),
          3n
        ]
      ],
      [
        sym("impl"),
        [[sym("a"), sym("ord")], [sym("b"), sym("ord")]],
        [sym("ord"), [sym("pair"), sym("a"), sym("b")]],
        "doc",
        [
          sym("def"),
          sym("cmp"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("i64"),
          sym("x")
        ]
      ],
      [
        sym("def"),
        sym("q0"),
        [[sym("x"), sym("i64")]],
        sym("->"),
        sym("i64"),
        [sym("fxshl"), sym("x"), 3n]
      ]
    ],
    laws
  );
  const r12 = xaoStCheckProg(
    "t11-traits-v2-default-method-shadows-builtin",
    ("(trait (Shown a) (def len ((x a)) -> str \"s\"))\n" + "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
    [
      [
        sym("trait"),
        [sym("shown"), sym("a")],
        [sym("def"), sym("len"), [[sym("x"), sym("a")]], sym("->"), sym("str"), "s"]
      ],
      [
        sym("def"),
        sym("user"),
        [[sym("ys"), [sym("list"), sym("i64")]]],
        [sym("if"), true, [sym("len"), sym("ys")], 1n]
      ]
    ],
    laws
  );
  const r13 = xaoStCheckProg(
    "t11-param-impl-malformed-fail-closed",
    ("(impl ((a)) (Ord (list a)) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n" + "(impl ((a Ord)) (Ord) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n" + "(impl ((a Ord) (a Show)) (Ord (list a)) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n" + "(impl ((a i64)) (Ord (list a)) (def c4 ((x i64)) -> i64 (fx+ x 0)))\n" + "(impl () (Ord (list a)) (def c5 ((x i64)) -> i64 (fx+ x 0)))\n"),
    [
      [
        sym("impl"),
        [[sym("a")]],
        [sym("ord"), [sym("list"), sym("a")]],
        [sym("def"), sym("c1"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("x"), 0n]]
      ],
      [
        sym("impl"),
        [[sym("a"), sym("ord")]],
        [sym("ord")],
        [sym("def"), sym("c2"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("x"), 0n]]
      ],
      [
        sym("impl"),
        [[sym("a"), sym("ord")], [sym("a"), sym("show")]],
        [sym("ord"), [sym("list"), sym("a")]],
        [sym("def"), sym("c3"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("x"), 0n]]
      ],
      [
        sym("impl"),
        [[sym("a"), sym("i64")]],
        [sym("ord"), [sym("list"), sym("a")]],
        [sym("def"), sym("c4"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("x"), 0n]]
      ],
      [
        sym("impl"),
        null,
        [sym("ord"), [sym("list"), sym("a")]],
        [sym("def"), sym("c5"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), [sym("fx+"), sym("x"), 0n]]
      ]
    ],
    laws
  );
  const mgSrc = ("(defmacro twice (e) (list 'fx+ e e))\n" + "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64))\n" + "(impl ((a Ord)) (Ord (list a)) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))" + " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n" + "(def plain ((n i64)) -> i64 (fx+ n 0))\n");
  const mgP = xaoParseProgram(mgSrc);
  const mgOk = (
    al_truthy(head(mgP))
      ? (() => {
        const [mgOf, mgSv, _mgCr] = xaoOptimizeProgramGuarded(tail(mgP), laws, 4n, 250n, null, tmpDir);
        return (
          al_equal(mgOf, [
            [
              sym("defmacro"),
              sym("twice"),
              [sym("e")],
              [sym("list"), [sym("quote"), sym("fx+")], sym("e"), sym("e")]
            ],
            [
              sym("trait"),
              [sym("ord"), sym("a")],
              sym(":super"),
              [sym("eq"), sym("a")],
              [sym("def"), sym("cmp"), [[sym("x"), sym("a")], [sym("y"), sym("a")]], sym("->"), sym("i64")]
            ],
            [
              sym("impl"),
              [[sym("a"), sym("ord")]],
              [sym("ord"), [sym("list"), sym("a")]],
              [
                sym("def"),
                sym("cmp"),
                [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
                sym("->"),
                sym("i64"),
                [sym("twice"), [sym("fx+"), sym("x"), 0n]]
              ],
              [
                sym("def"),
                sym("eqv"),
                [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
                sym("->"),
                sym("bool"),
                [sym("fx="), sym("x"), sym("y")]
              ]
            ],
            [sym("def"), sym("plain"), [[sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
          ]) &&
          (al_bool((al_at(mgSv, 0n) === 3n)) && al_bool((al_at(mgSv, 1n) === 2n)))
        );
      })()
      : null
  );
  const r14 = xaoStReport(
    "t11-param-impl-macro-guard",
    mgOk,
    "a parameterized impl keeps the file out of strict mode; its macro-calling member is restored verbatim, defuns=3 rewritten=2"
  );
  const parSrc = ("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n" + "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)" + " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n" + "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n" + "(def p0 ((x int)) -> int (fx+ x 0))\n" + "(def p1 ((y num)) -> num (fx* y 8))\n" + "(def p2 ((x i64)) -> i64 (fx* x 8))\n" + "(def p3 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n" + "(def p4 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n" + "(def p5 ((x integer)) -> integer (fxshl x 0))\n");
  const parP = xaoParseLisp(parSrc);
  const parOk = (
    al_truthy(head(parP))
      ? (() => {
        const pf = tail(parP);
        const imp = xaoFindImpureDefuns(pf);
        const sh = xaoCollectTopShadow(pf, new Map());
        const bmap = xaoBuiltinLawNamesMap();
        const [parOf, parSv, parCr] = xaoOptimizeProgramCert(pf, laws, 4n, 250n);
        const [seqOf, seqCnt, seqCr] = xaoOptProgramSeqLoop(pf, laws, 4n, 250n, imp, sh, true, bmap, null, null, null, 0n, 0n, 0n);
        return (
          al_equal(parOf, seqOf) &&
          (
            al_bool((al_at(parSv, 0n) === al_at(seqCnt, 0n))) &&
            (
              al_bool((al_at(parSv, 1n) === al_at(seqCnt, 1n))) &&
              (
                al_bool((al_at(parSv, 2n) === al_at(seqCnt, 2n))) &&
                (
                  al_equal(xaoEmitLeanProofText(parCr, laws), xaoEmitLeanProofText(seqCr, laws)) &&
                  (
                    al_bool((al_at(parSv, 0n) === 8n)) &&
                    (
                      al_bool((al_at(parSv, 1n) === 5n)) &&
                      (
                        al_bool((al_at(parSv, 2n) === 5n)) &&
                        (
                          al_equal(nth(0n, parOf), nth(0n, pf)) &&
                          (
                            al_equal(nth(1n, parOf), nth(1n, pf)) &&
                            (
                              al_equal(nth(4n, parOf), nth(4n, pf)) &&
                              (al_equal(nth(5n, parOf), nth(5n, pf)) && al_equal(nth(9n, parOf), nth(9n, pf)))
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
      })()
      : null
  );
  const r15 = xaoStReport(
    "t11-traits-v2-int-num-parallel-parity",
    parOk,
    "Traits v2 plus int/num program: pmap-vec AST, count and Lean 4 certificate parity with the sequential path"
  );
  return (
    al_truthy(r11)
      ? (al_truthy(r12) ? (al_truthy(r13) ? (al_truthy(r14) ? r15 : null) : null) : null)
      : null
  );
}

/** R29 adversarial soundness regressions: quote arity, lambda totality, module/import visibility, case catch-all, and cert float arith. */
/** @caps (!io !fs !try) */
export function xaoStTestR29Soundness(laws: unknown, tmpDir: unknown): unknown {
  const _wext = writeFile(
    xaoPathJoin(tmpDir, "r29ext.aln"),
    "(module r29ext (export pub) (def pub () 1) (def priv () 2))\n"
  );
  const okQ2 = xaoStKeptGuarded("r29-quote-2arg-kept", "(def f () (if (quote 1 2) 1 1))", tmpDir, laws);
  const okQ0 = xaoStKeptGuarded("r29-quote-0arg-kept", "(def f () (if (quote) 1 1))", tmpDir, laws);
  const okLamTot = al_bool((xaoTotalExprP([sym("lambda"), [sym("x")], sym("unbound-r29")], new Map(), new Map()) === null));
  const okLamVer = al_bool((xaoVerifyRewrite(
    [sym("if"), [sym("lambda"), [sym("x")], sym("unbound-r29")], 1n, 1n],
    1n,
    [
      [
        [sym("if"), [sym("lambda"), [sym("x")], sym("unbound-r29")], 1n, 1n],
        1n,
        sym("if-same"),
        sym("fwd")
      ]
    ],
    laws
  ) === null));
  const okModPriv = xaoStKeptGuarded(
    "r29-mod-private-kept",
    "(module m (export a) (def a () 1) (def secret () 2)) (def f () (if m/secret 1 1))",
    tmpDir,
    laws
  );
  const okExtAs = xaoStKeptGuarded(
    "r29-ext-alias-kept",
    "(import r29ext :as em) (def f () (if r29ext/priv 1 1)) (def g () (if r29ext/pub 1 1))",
    tmpDir,
    laws
  );
  const okImpOrd = xaoStKeptGuarded(
    "r29-forward-import-kept",
    "(module m (export a) (def a () 1)) (def f () (if a 1 1)) (import m)",
    tmpDir,
    laws
  );
  const okNoExp = xaoStKeptGuarded(
    "r29-no-export-mod-kept",
    "(module m (def secret () 2)) (import m) (def f () (if secret 1 1))",
    tmpDir,
    laws
  );
  const okCaseNi = (
    al_truthy(xaoExprMayBeNonIntP(
      [sym("case"), sym("x"), [1n, 5n], [sym("otherwise"), 6n]],
      new Map(),
      mapPut(new Map(), sym("x"), sym("fix"))
    ))
      ? al_bool((!(al_truthy(xaoExprMayBeNonIntP(
        [sym("case"), sym("x"), [1n, 5n], [true, 6n]],
        new Map(),
        mapPut(new Map(), sym("x"), sym("fix"))
      )))))
      : null
  );
  const okCertFl = (
    al_bool((xaoCertInferPred(
      [sym("+"), sym("a"), sym("b")],
      mapPut(mapPut(new Map(), sym("a"), sym("total")), sym("b"), sym("total")),
      new Map()
    ) === null)) &&
    (
      al_eq(xaoCertInferPred(
        [sym("+"), sym("a"), sym("b")],
        mapPut(mapPut(new Map(), sym("a"), sym("int")), sym("b"), sym("int")),
        new Map()
      ), sym("int")) &&
      al_eq(xaoCertInferPred(
        [sym("+"), sym("a"), sym("b")],
        mapPut(mapPut(new Map(), sym("a"), sym("tint")), sym("b"), sym("tint")),
        new Map()
      ), sym("tint"))
    )
  );
  const okExtra = xaoStReport(
    "r29-totality-case-cert-guards",
    (
      al_truthy(okLamTot)
        ? (al_truthy(okLamVer) ? (al_truthy(okCaseNi) ? okCertFl : null) : null)
        : null
    ),
    "lambda totality/verifier, case otherwise vs t non-int, and cert float + guard verified"
  );
  return (
    al_truthy(okQ2)
      ? (
        al_truthy(okQ0)
          ? (
            al_truthy(okModPriv)
              ? (
                al_truthy(okExtAs)
                  ? (al_truthy(okImpOrd) ? (al_truthy(okNoExp) ? okExtra : null) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Builds d nested `(module m ... (def f (x) x) ...)` source text iteratively. */
// local
function xaoStNestedModSrc(d: bigint, i: bigint, open: readonly string[], close: readonly string[]): string {
  if ((i >= d)) {
    return (stringJoin(open, "") + "(def f (x) x)" + stringJoin(close, ""));
  } else {
    return xaoStNestedModSrc(d, al_wrap((i + 1n)), cons("(module m ", open), cons(")", close));
  }
}

/** Builds a d-deep nested `(+ (+ ... x 0.0) ...)` expression iteratively for O(1)-stack e-graph/codec verification. */
// local
function xaoStDeepFloatExpr(d: bigint, acc: unknown): unknown {
  if ((d <= 0n)) {
    return acc;
  } else {
    return xaoStDeepFloatExpr(al_wrap((d - 1n)), [sym("+"), acc, [sym("%f64"), "0.0"]]);
  }
}

/** Regressions for O(D^3) nested-module DoS guard and O(1)-stack xao-add-expr / float-wrapper codec on 50k-deep expressions. */
// local
/** @caps (!io !fs-ro !try) */
function xaoStNestedModAndDeepAdd(laws: unknown, tmpDir: unknown): boolean {
  const msrc = xaoStNestedModSrc(1000n, 0n, null, null);
  const mpr = xaoParseProgramRaw(msrc);
  const mforms = (al_truthy(head(mpr)) ? tail(mpr) : null);
  const t0 = sysTimeNs();
  const mres = xaoMgResolve(mforms, tmpDir, null);
  const mok = (
    al_truthy(head(mpr))
      ? (
        al_truthy(xaoModDepthExceededP(mforms))
          ? (
            al_truthy(al_at(mres, 1n))
              ? (() => {
                const [of_, sv, _cr] = xaoOptimizeProgramGuardedRes(mforms, laws, 4n, 250n, null, mres);
                return (
                  al_bool((al_at(sv, 0n) === 1n)) &&
                  (al_bool((al_at(sv, 1n) === 0n)) && al_bool((!(of_ === null))))
                );
              })()
              : null
          )
          : null
      )
      : null
  );
  const mMs = xaoMsSince(t0);
  const dexpr = xaoStDeepFloatExpr(50000n, sym("x"));
  const dec = xaoFlDecM(dexpr, 0n);
  const enc = xaoEncCore(dec);
  const dok = (() => {
    const [rn, eg] = xaoAddExpr(dexpr, xaoEgEmpty(), new Map(), new Map());
    return (al_bool((rn >= 0n)) && (al_bool((xaoEgNext(eg) > 50000n)) && pairp(enc)));
  })();
  const ok = (al_truthy(mok) ? ((mMs < 2000n) ? dok : null) : null);
  print(("  [" + (al_truthy(ok) ? "PASS" : "FAIL") + "] hostile-nested-module-1k-and-deep-50k-add-expr (mod_ms=" + al_str(mMs) + ")"));
  return ok;
}

/**
 * Execute the full internal optimizer self-test suite inside a pre-validated private scratch directory. The Lean chain
 * (rule module build plus the kernel checks of three precomputed certificates) runs in the background while the
 * in-process tests run, and its checks are reported after them.
 */
/** @caps (!io !fs !exec !actors !try) */
export function xaoRunSelfTestIn(tmpDir: unknown): unknown {
  const t0 = sysTimeNs();
  const laws = xaoBuiltinLaws();
  const certs = xaoStKernelCerts(laws, tmpDir);
  const chain = xaoStStartLeanChain(tmpDir, certs);
  const allOk = xaoAllPass(
    xaoStCheckProg(
      "greedy-trap-factor",
      "(def f ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("a"), sym("i64")], [sym("b"), sym("i64")], [sym("c"), sym("i64")]],
          sym("->"),
          sym("i64"),
          [sym("*"), sym("a"), [sym("+"), sym("b"), sym("c")]]
        ]
      ],
      laws
    ),
    xaoStCheckProg(
      "greedy-trap-cancel-r",
      "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("i64"),
          sym("x")
        ]
      ],
      laws
    ),
    xaoStCheckProg(
      "greedy-trap-cancel-comm",
      "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) x))",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
          sym("->"),
          sym("i64"),
          sym("y")
        ]
      ],
      laws
    ),
    xaoStOptList(
      [
        ["strength-reduce-8", [sym("fx*"), sym("x"), 8n], [sym("fxshl"), sym("x"), 3n]],
        ["strength-reduce-4-l", [sym("fx*"), 4n, sym("x")], [sym("fxshl"), sym("x"), 2n]],
        [
          "dead-branch-same",
          [
            sym("let"),
            [[sym("c"), 1n]],
            [sym("if"), sym("c"), [sym("+"), sym("a"), sym("b")], [sym("+"), sym("a"), sym("b")]]
          ],
          [sym("let"), [[sym("c"), 1n]], [sym("+"), sym("a"), sym("b")]]
        ]
      ],
      laws
    ),
    xaoStCheckOpt("dead-branch-const", [sym("if"), true, 1n, [sym("if"), null, 2n, 3n]], 1n, laws),
    xaoStCheckProg(
      "keep-reverse-copies",
      "(def f (a b) (reverse (reverse (list a b))))",
      [
        [
          sym("def"),
          sym("f"),
          [sym("a"), sym("b")],
          [sym("reverse"), [sym("reverse"), [sym("list"), sym("a"), sym("b")]]]
        ]
      ],
      laws
    ),
    xaoStKept(
      "stream-fusion-car-cons-typed-any-kept",
      [sym("car"), [sym("cons"), [sym("append"), null, sym("xs")], sym("ys")]],
      laws
    ),
    xaoStCheckOpt("const-fold-fx", [sym("fx+"), [sym("fx*"), 3n, 4n], [sym("fx-"), 10n, 5n]], 17n, laws),
    xaoStKeptList(
      [
        cons("side-effect-mul-zero", [sym("*"), [sym("print"), 1n], 0n]),
        cons("side-effect-if-same", [sym("if"), [sym("print"), 1n], sym("a"), sym("a")]),
        cons(
          "side-effect-distrib",
          [sym("+"), [sym("*"), [sym("print"), 1n], sym("b")], [sym("*"), [sym("print"), 1n], sym("c")]]
        )
      ],
      laws
    ),
    xaoStTestCustomLaws(laws, tmpDir),
    xaoStTestTampered(laws),
    xaoStE2eParity(laws, tmpDir),
    xaoStTestSoundness(laws),
    xaoStTestEmitLeanProof(laws),
    xaoStTestSprint234(laws),
    xaoStTestParallelParity(laws),
    xaoStCheckProg(
      "par-let-no-ast-corrupt",
      "(def f () (par-let ((car (cons 1 2))) (let ((y 1)) y)))",
      [
        [
          sym("def"),
          sym("f"),
          null,
          [sym("par-let"), [[sym("car"), [sym("cons"), 1n, 2n]]], [sym("let"), [[sym("y"), 1n]], sym("y")]]
        ]
      ],
      laws
    ),
    xaoStCheckProg(
      "par-let-shadow-intvar",
      "(def f ((x i64)) -> i64 (par-let ((x \"str\")) (+ x 0)))",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("x"), sym("i64")]],
          sym("->"),
          sym("i64"),
          [sym("par-let"), [[sym("x"), "str"]], [sym("+"), sym("x"), 0n]]
        ]
      ],
      laws
    ),
    xaoStCheckProg(
      "par-let-shadow-plus",
      "(def f () (par-let ((+ (lambda (a b) 99))) (+ 1 2)))",
      [
        [
          sym("def"),
          sym("f"),
          null,
          [sym("par-let"), [[sym("+"), [sym("lambda"), [sym("a"), sym("b")], 99n]]], [sym("+"), 1n, 2n]]
        ]
      ],
      laws
    ),
    xaoStCheckProg(
      "future-opt-preserve",
      "(def f ((x i64)) -> i64 (let ((a (future (/ 1 0))) (b (future (fx+ x 0)))) (force b)))",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("x"), sym("i64")]],
          sym("->"),
          sym("i64"),
          [
            sym("let"),
            [[sym("a"), [sym("future"), [sym("/"), 1n, 0n]]], [sym("b"), [sym("future"), sym("x")]]],
            [sym("force"), sym("b")]
          ]
        ]
      ],
      laws
    ),
    xaoStTestFloatLiterals(laws),
    xaoStTestReaderParity(laws),
    xaoStTestEncoding(laws),
    xaoStCheckProg(
      "thread-last-opt-preserve",
      "(def f ((x i64)) -> i64 (->> x (+ 1) (* 2)))",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("x"), sym("i64")]],
          sym("->"),
          sym("i64"),
          [sym("->>"), sym("x"), [sym("+"), 1n], [sym("*"), 2n]]
        ]
      ],
      laws
    ),
    xaoStCheckProg(
      "thread-last-nested-opaque",
      "(def f ((x int)) (+ 1 (->> x (+ 2 0)))) (def g ((x int)) (+ 1 (->> 5 (- x 0))))",
      [
        [
          sym("def"),
          sym("f"),
          [[sym("x"), sym("int")]],
          [sym("+"), 1n, [sym("->>"), sym("x"), [sym("+"), 2n, 0n]]]
        ],
        [
          sym("def"),
          sym("g"),
          [[sym("x"), sym("int")]],
          [sym("+"), 1n, [sym("->>"), 5n, [sym("-"), sym("x"), 0n]]]
        ]
      ],
      laws
    ),
    xaoStCheckProg(
      "setq-in-quote-clause-kept",
      "(def s1 ((x i64) (k symbol)) (case k (quote (setq x \"boom\") (+ x 0)) (else 0))) (def s2 ((x i64)) (let ((quote (setq x \"boom\"))) (+ x 0))) (def s3 ((x i64)) (cond (quote (setq x \"boom\") (+ x 0)) (t 0))) (def s4 ((x i64) (k symbol)) (match k (quote (setq x \"boom\") (+ x 0))))",
      [
        [
          sym("def"),
          sym("s1"),
          [[sym("x"), sym("i64")], [sym("k"), sym("symbol")]],
          [
            sym("case"),
            sym("k"),
            [sym("quote"), [sym("setq"), sym("x"), "boom"], [sym("+"), sym("x"), 0n]],
            [sym("else"), 0n]
          ]
        ],
        [
          sym("def"),
          sym("s2"),
          [[sym("x"), sym("i64")]],
          [sym("let"), [[sym("quote"), [sym("setq"), sym("x"), "boom"]]], [sym("+"), sym("x"), 0n]]
        ],
        [
          sym("def"),
          sym("s3"),
          [[sym("x"), sym("i64")]],
          [sym("cond"), [sym("quote"), [sym("setq"), sym("x"), "boom"], [sym("+"), sym("x"), 0n]], [true, 0n]]
        ],
        [
          sym("def"),
          sym("s4"),
          [[sym("x"), sym("i64")], [sym("k"), sym("symbol")]],
          [sym("match"), sym("k"), [sym("quote"), [sym("setq"), sym("x"), "boom"], [sym("+"), sym("x"), 0n]]]
        ]
      ],
      laws
    ),
    xaoStTestMacroGuardAndLaws(laws),
    xaoStTestR5R4Soundness(laws, tmpDir),
    xaoStTestW2c(laws, tmpDir),
    xaoStTestN07ImportSoundness(laws, tmpDir),
    xaoStTestR16ImportCache(tmpDir),
    xaoStTestT7(laws, tmpDir),
    xaoStTestSyntaxSlots(laws, tmpDir),
    xaoStTestMacroGuard2(laws, tmpDir),
    xaoStTestRedteamFixes(laws, tmpDir),
    xaoStTestR2Fixes(laws, tmpDir),
    xaoStTestR3Root(laws, tmpDir, certs),
    xaoStTestOptE2e(laws, tmpDir),
    xaoStTestOptE2eLean(laws, tmpDir, certs),
    xaoStTestW8Fixes(laws, tmpDir),
    xaoStTestT9a(laws, tmpDir),
    xaoStTestT9b(laws, tmpDir, certs),
    xaoStTestT9c(laws, tmpDir),
    xaoStTestT11(laws, tmpDir),
    xaoStTestR29Soundness(laws, tmpDir),
    (() => {
      const badVer = xaoVerifyOneStepCtx(
        [sym("->>"), 5n, [sym("-"), sym("x"), 0n]],
        [sym("->>"), 5n, sym("x")],
        "sub_zero_r",
        0n,
        xaoBuildLawMap(laws),
        new Map(),
        new Map(),
        mapPut(new Map(), sym("x"), true)
      );
      print(("  [" + ((badVer === null) ? "PASS" : "FAIL") + "] thread-last-verify-reject"));
      return al_bool((badVer === null));
    })(),
    (
      al_truthy(xaoStCheckProg(
        "equal-nontotal-depth-trap-preserved",
        "(def f (a b) (if (equal a b) 1 1))\n",
        [
          [
            sym("def"),
            sym("f"),
            [sym("a"), sym("b")],
            [sym("if"), [sym("equal"), sym("a"), sym("b")], 1n, 1n]
          ]
        ],
        laws
      ))
        ? xaoStCheckProg(
          "eq-still-total-if-same",
          "(def f (a b) (if (eq a b) 1 1))\n",
          [[sym("def"), sym("f"), [sym("a"), sym("b")], 1n]],
          laws
        )
        : null
    ),
    xaoStTestT12(laws, tmpDir),
    xaoStTestT15(laws),
    xaoStTestT18(laws),
    xaoStTestT18b(laws),
    xaoStTestT21(laws),
    xaoStTestT21a(laws),
    xaoStDeepAndWideAst(laws),
    xaoStNestedModAndDeepAdd(laws, tmpDir),
    (() => {
      const symTgt = (tmpDir + "/opt_sym_tgt.txt");
      const symOut = (tmpDir + "/opt_sym.out");
      const elA = (tmpDir + "/opt_eloop_a.aln");
      const elB = (tmpDir + "/opt_eloop_b.aln");
      const ff = (tmpDir + "/opt_fifo.aln");
      const _w = writeFile(symTgt, "KEEP");
      const _l = sysExec(["/bin/ln", "-s", symTgt, symOut], "");
      const _la = sysExec(["/bin/ln", "-s", elB, elA], "");
      const _lb = sysExec(["/bin/ln", "-s", elA, elB], "");
      const mkf = sysExec(["/usr/bin/mkfifo", ff], "");
      const eSym = xaoValidateOutPath("--out", symOut);
      const eDir = xaoValidateOutPath("--out", tmpDir);
      const eOk = xaoValidateOutPath("--out", (tmpDir + "/opt_ok.aln"));
      const pDdBad = xaoParseArgsLoop(["--file", symTgt, "--", "--bogus"], xaoDefaultOpts());
      const pDdOk = xaoParseArgsLoop(["--file", symTgt, "--"], xaoDefaultOpts());
      const outOk = (
        al_bool((!(eSym === null))) &&
        (
          al_bool((!(eDir === null))) &&
          (
            al_bool((eOk === null)) &&
            (
              al_bool((!al_truthy(xaoModFileP(elA)))) &&
              (
                al_bool((!al_truthy(xaoModFileP("/dev/null")))) &&
                (
                  (al_bool((!(head(mkf) === 0n))) || al_bool((!al_truthy(xaoModFileP(ff))))) &&
                  (
                    al_bool((head(pDdBad) === null)) &&
                    (al_bool((!(head(pDdOk) === null))) && al_equal(readFile(symTgt), "KEEP"))
                  )
                )
              )
            )
          )
        )
      );
      print(("  [" + (al_truthy(outOk) ? "PASS" : "FAIL") + "] cli-out-symlink-eloop-fifo-and-dashdash-guard"));
      return outOk;
    })(),
    xaoStFinishLeanChain(chain, certs)
  );
  const ms = xaoFormatMs((sysTimeNs() - t0));
  print(("SELF-TEST " + (al_truthy(allOk) ? "ALL PASSED" : "FAILED") + " in " + ms + " ms"));
  if (al_truthy(allOk)) {
    return 0n;
  } else {
    return 1n;
  }
}

/**
 * --self-test-in is a hidden entry for the --self-test parent but is reachable by users, and the suite writes fixed file
 * names into <dir>. Refuse unless <dir> is a real directory (not a symlink, no trailing-slash trick), owned by the
 * invoking user, mode 0700 and empty; fail closed if the checking tools are unavailable. Contents are removed afterwards.
 */
/** @caps !exec */
export function xaoSelfTestDirOkP(dir: string): boolean {
  return (
    stringp(dir) &&
    (
      al_bool((al_len(dir) > 0n)) &&
      al_bool((head(sysExec(
        [
          "/bin/sh",
          "-c",
          "d=$1; case $d in */) exit 1;; esac; [ ! -L \"$d\" ] && [ -d \"$d\" ] && [ \"$(/usr/bin/stat -c '%u %a' -- \"$d\")\" = \"$(/usr/bin/id -u) 700\" ] && [ -z \"$(/bin/ls -A -- \"$d\")\" ]",
          "_",
          dir
        ],
        ""
      )) === 0n))
    )
  );
}

/** Build an n-deep nested expression wrapping leaf with open/close fragments (O(N), O(1) stack). */
// local
function xaoStNestSrc(open: string, leaf: string, close: string, n: bigint, acc: readonly string[]): string {
  if ((n <= 0n)) {
    return (stringJoin(acc, "") + leaf + stringJoin(xaoStRepList(close, al_len(acc), null), ""));
  } else {
    return xaoStNestSrc(open, leaf, close, al_wrap((n - 1n)), cons(open, acc));
  }
}

/** Build a list of n copies of s (O(1) stack). */
// local
function xaoStRepList(s: string, n: bigint, acc: readonly string[]): readonly string[] {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaoStRepList(s, al_wrap((n - 1n)), cons(s, acc));
  }
}

/** Verify hostile deep (20k add/match/let) and wide (100k args) ASTs optimize without stack overflow. */
// local
/** @caps !io */
function xaoStDeepAndWideAst(laws: unknown): boolean {
  const sAdd = ("(def f ((x i64)) -> i64 " + xaoStNestSrc("(+ x ", "0", ")", 20000n, null) + ")\n");
  const sWide = ("(def f () -> i64 (+ " + stringJoin(xaoStRepList("1", 100000n, null), " ") + "))\n");
  const sMatch = ("(def f ((x i64)) -> i64 " + xaoStNestSrc("(match x (_ ", "x", "))", 20000n, null) + ")\n");
  const sLet = ("(def f ((x i64)) -> i64 " + xaoStNestSrc("(let ((y x)) ", "y", ")", 20000n, null) + ")\n");
  const sWlist = ("(def f ((x i64)) (list " + stringJoin(xaoStRepList("(fx+ x 0)", 600n, null), " ") + "))\n");
  const ok1 = (() => {
    const r = xaoParseProgramRaw(sAdd);
    return (
      al_truthy(head(r))
        ? (() => {
          const [of_, _sv, _cr] = xaoOptimizeProgramCertWithShadowExTl(
          tail(r),
          laws,
          4n,
          250n,
          null,
          new Map(),
          new Map(),
          new Map(),
          true
        );
          return pairp(of_);
        })()
        : null
    );
  })();
  const ok2 = (() => {
    const r = xaoParseProgramRaw(sWide);
    return (
      al_truthy(head(r))
        ? (() => {
          const [of_, _sv, _cr] = xaoOptimizeProgramCertWithShadowExTl(
          tail(r),
          laws,
          4n,
          250n,
          null,
          new Map(),
          new Map(),
          new Map(),
          true
        );
          return pairp(of_);
        })()
        : null
    );
  })();
  const ok3 = (() => {
    const r = xaoParseProgramRaw(sMatch);
    return (
      al_truthy(head(r))
        ? (() => {
          const [of_, _sv, _cr] = xaoOptimizeProgramCertWithShadowExTl(
          tail(r),
          laws,
          4n,
          250n,
          null,
          new Map(),
          new Map(),
          new Map(),
          true
        );
          return pairp(of_);
        })()
        : null
    );
  })();
  const ok4 = (() => {
    const r = xaoParseProgramRaw(sLet);
    return (
      al_truthy(head(r))
        ? (() => {
          const [of_, _sv, _cr] = xaoOptimizeProgramCertWithShadowExTl(
          tail(r),
          laws,
          4n,
          250n,
          null,
          new Map(),
          new Map(),
          new Map(),
          true
        );
          return pairp(of_);
        })()
        : null
    );
  })();
  const ok5 = (() => {
    const r = xaoParseProgramRaw(sWlist);
    return (
      al_truthy(head(r))
        ? (() => {
          const [of_, sv, _cr] = xaoOptimizeProgramCertWithShadowExTl(
          tail(r),
          laws,
          4n,
          250n,
          null,
          new Map(),
          new Map(),
          new Map(),
          true
        );
          return (
            pairp(of_) &&
            (
              al_bool((al_at(sv, 1n) === 1n)) &&
              (
                al_bool((al_at(sv, 2n) === 1n)) &&
                al_bool((!(al_truthy(xaoStrContainsP(formatSexp(head(of_)), "fx+")))))
              )
            )
          );
        })()
        : null
    );
  })();
  const ok6 = (() => {
    const lm = xaoBuildLawMap(laws);
    return al_bool((xaoVstepMatch(
      sym("match"),
      [sym("match"), sym("x"), [0n, sym("a")]],
      [sym("match"), sym("x"), [0n, [sym("fx+"), sym("a"), 0n]]],
      sym("fxadd-zero-r"),
      sym("fwd"),
      lm,
      null,
      new Map(),
      new Map(),
      null
    ) === null));
  })();
  const ok = (
    al_truthy(ok1)
      ? (
        al_truthy(ok2)
          ? (al_truthy(ok3) ? (al_truthy(ok4) ? (al_truthy(ok5) ? ok6 : null) : null) : null)
          : null
      )
      : null
  );
  print(("  [" + (al_truthy(ok) ? "PASS" : "FAIL") + "] hostile-deep-20k-and-wide-100k-no-stack-overflow"));
  return ok;
}

/** Validate the scratch directory passed to --self-test-in, run the suite, and delete all scratch contents. */
/** @caps (!io !fs !exec !actors !try) */
export function xaoRunSelfTestInGuarded(dir: string): bigint {
  if (al_truthy(xaoSelfTestDirOkP(dir))) {
    const rc = xaoRunSelfTestIn(dir);
    const cl = sysExec(["/usr/bin/find", dir, "-mindepth", "1", "-delete"], "");
    return rc;
  } else {
    return xaoErr("--self-test-in requires a fresh empty directory owned by you with mode 0700 (and not a symlink); use --self-test");
  }
}

/** Spawn an isolated child --self-test-in process with a private mktemp -d directory and always clean up. */
/** @caps (!io !fs !exec) */
export function xaoRunSelfTest(): bigint {
  const ex = sysExec(
    [
      "/bin/sh",
      "-c",
      "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
      "_",
      "/tmp/alien-opt-test.XXXXXXXX"
    ],
    ""
  );
  const out = nth(1n, ex);
  if (((!(head(ex) === 0n)) || (al_len(out) === 0n))) {
    return xaoErr("could not create private optimizer self-test directory");
  } else {
    const tmpDir = ((al_at(out, -1n) === 10n) ? al_sub(out, 0n, al_wrap((al_len(out) - 1n))) : out);
    const child = sysExec(["/proc/self/exe", "--self-test-in", tmpDir], "");
    const cleanup = sysExec(["/usr/bin/rm", "-rf", "--", tmpDir], "");
    if (stringp(nth(1n, child))) {
      xaoWriteStdout(nth(1n, child));
    }
    if ((stringp(nth(2n, child)) && (al_len(nth(2n, child)) > 0n))) {
      xaoWriteStderr(nth(2n, child));
    }
    if ((!(head(cleanup) === 0n))) {
      return xaoErr("could not remove private optimizer self-test directory");
    } else if ((head(child) === 0n)) {
      return 0n;
    } else {
      return xaoErr(("optimizer self-test failed (child exit " + al_str(head(child)) + ")"));
    }
  }
}

