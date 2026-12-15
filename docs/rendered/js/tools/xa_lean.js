// [Alien pure view (js) | 38 fns, 0 structs | 19 effectful]
// effects: sys-exec=6
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_int(x) { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Count CPUs visible to this process, not the caller's OpenMP thread request. Fall back to serial if unknown. */
// local
/** @caps (!fs-ro !exec !try) @returns {bigint} */
function xalStCpus() {
  if ((!al_truthy(xalExecutableP("/usr/bin/nproc")))) {
    return 1n;
  } else {
    const ex = sysExec(["/bin/sh", "-c", "unset OMP_NUM_THREADS OMP_THREAD_LIMIT; exec /usr/bin/nproc"], "");
    const raw = xalTrimRight(nth(1n, ex));
    const nbytes = al_len(raw);
    if (((head(ex) === 0n) &&
      (nbytes > 0n) &&
      (nbytes <= 9n) &&
      al_truthy(xalAllDigits(raw, 0n, nbytes)))) {
      const n = al_int(raw);
      if ((n > 0n)) {
        return n;
      } else {
        return 1n;
      }
    } else {
      return 1n;
    }
  }
}

/** Resolves Lean, selects serial or parallel self-test execution, and prints the summary banner with elapsed time. */
/** @param {ReadonlyMap<string, unknown>} opts @param {string} tmpDir @caps (!io !fs !exec !actors !try) @returns {bigint} */
function xalRunSelfTestIn(opts, tmpDir) {
  const t0 = sysTimeNs();
  const explicit = al_map_get_or(opts, "lean", null);
  const leanBin = xalResolveLean(explicit);
  if (((!(explicit === null)) && (leanBin === null))) {
    return xalErr(("explicit --lean binary not found or not executable: " + al_str(explicit)));
  } else {
    const cpus = ((leanBin === null) ? 1n : xalStCpus());
    const cap = ((cpus >= 48n) ? 16n : 8n);
    const njobs = xalMin2(cpus, xalMin2(cap, al_map_get_or(opts, "jobs", 12n)));
    const threads = xalMin2(3n, al_wrap(al_div(xalMin2(24n, cpus), njobs)));
    const preOk = (
      al_truthy(xalStPreludeOpaque())
        ? (al_truthy(xalStT18cLeanErasure()) ? xalStMvBoxing() : null)
        : null
    );
    const res = (al_truthy(preOk) ? xalRunSelfTestSuites(leanBin, tmpDir, njobs, threads) : cons(null, 0n));
    const asRes = (al_truthy(preOk) ? xalStRunAlienS(leanBin, tmpDir) : cons(null, 0n));
    const allOk = (al_truthy(head(res)) ? head(asRes) : null);
    const skips = al_wrap((tail(res) + tail(asRes)));
    const ms = xalFormatMs((sysTimeNs() - t0));
    print(("SELF-TEST " + ((!al_truthy(allOk)) ? "FAILED" : ((skips > 0n) ? ("PASSED WITH " + al_str(skips) + " SKIPPED CHECKS (suite-level; lean not found; not counted as PASS)") : "ALL PASSED")) + " in " + ms + " ms"));
    if (al_truthy(allOk)) {
      return 0n;
    } else {
      return 1n;
    }
  }
}

/** Creates a private `0700` temp directory via `mktemp -d`, runs the self-test under `xa-try`, and cleans up unconditionally. */
/** @caps (!io !fs !exec !actors !try) */
function xalRunSelfTest(opts) {
  const ex = sysExec(
    [
      "/bin/sh",
      "-c",
      "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
      "_",
      "/tmp/alien-lean-test.XXXXXXXX"
    ],
    ""
  );
  const tmpDir = xalTrimRight(nth(1n, ex));
  if (((!(head(ex) === 0n)) || (al_len(tmpDir) === 0n))) {
    return xalErr("could not create private Lean self-test directory");
  } else {
    const result = xaTry(
      (() => {
        return xalRunSelfTestIn(opts, tmpDir);
      })
    );
    const cleanup = sysExec(["/usr/bin/rm", "-rf", "--", tmpDir], "");
    if ((!(head(cleanup) === 0n))) {
      return xalErr("could not remove private Lean self-test directory");
    } else if (al_eq(al_at(result, 0n), sym("ok"))) {
      return al_at(result, 1n);
    } else {
      return xalErr(("Lean self-test failed: " + formatSexp(al_at(result, 1n))));
    }
  }
}

/** Prints the `alien-lean` CLI usage summary and flags to stdout and returns exit code 0. */
/** @caps !io */
function xalPrintHelp() {
  print("Alien -> Lean 4 Mechanized Pure AST & Typed Alien-S Extractor");
  print("");
  print("Usage: alien-lean [options]");
  print("  --file <in.aln>                  Input source file to translate");
  print("  --out <out.lean>                 Output Lean 4 file path (default: stdout)");
  print("  --module <Name>                  Lean 4 namespace name (default: AlienExtracted / AlienSExtracted)");
  print("  --roots <a,b,...>                Extract only these definitions and their callees");
  print("  --emit-prelude                   Emit standalone shared prelude module");
  print("  --import-prelude                 Import shared prelude instead of inlining it");
  print("  --alien-s                        Extract Typed Alien-S (freestanding / runtime leaves)");
  print("  --source <path[:defs]>           Repeatable Typed Alien-S source file or quoted-def spec");
  print("  --quoted-def <d1,d2,...>         Repeatable quoted-def list for --alien-s --file");
  print("  --standalone-leaves              Runtime-leaf mode (no struct-layout/call-leaf, >6 ABI words)");
  print("  --prelude-module <Mod>           Custom prelude module name (requires --alien-s --import-prelude)");
  print("  --mmio-model <trace|ram>         MMIO model for --alien-s (default: trace)");
  print("  --isa-oracle <x86-64|aarch64>    Enable privileged ISA oracle for --alien-s");
  print("  --model-unchecked-as-checked     Opt-in modeling of at-unchecked as checked Slice.load 1");
  print("  --check                          Compare generated output byte-for-byte with existing --out");
  print("  --verify-lean                    Verify emitted Lean 4 with lean -DwarningAsError=true");
  print("  --lean <path>                    Explicit lean4 binary path for --self-test / --verify-lean");
  print("  --jobs <N>                       Requested Lean workers for --self-test (1..16)");
  print("  --stats                          Print stats line");
  print("  --self-test                      Extract suite & verify live with Lean 4 kernel (0 sorry)");
  print("  --help, -h                       Show this help message");
  return 0n;
}

/** Default to a wide-host worker request; execution applies the affinity and thread caps. */
/** @returns {ReadonlyMap<string, unknown>} */
function xalDefaultOpts() {
  return mapPut(mapPut(new Map(), "module", "AlienExtracted"), "jobs", 12n);
}

/** Consumes a required string argument following a CLI flag and resumes argument parsing. */
/** @param {string} flag @param {XalStrlist} rest @param {ReadonlyMap<string, unknown>} opts @param {string} key @returns {XalRespair} */
function xalTakeStr(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    return xalParseArgsLoop(tail(rest), mapPut(opts, key, head(rest)));
  }
}

/** Consumes a repeatable string argument and appends it to list `key` in `opts`. */
// local
/** @param {string} flag @param {XalStrlist} rest @param {ReadonlyMap<string, unknown>} opts @param {string} key @returns {XalRespair} */
function xalTakeList(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    const cur = al_map_get_or(opts, key, null);
    return xalParseArgsLoop(tail(rest), mapPut(opts, key, xalAppendFast(cur, [head(rest)])));
  }
}

/** Tail-recursively parses an integer in 1..16 without BigInt allocation (fails closed as soon as acc > 16). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {(bigint | null)} */
function xalParseJobsLoop(s, i, n, acc) {
  if ((acc > 16n)) {
    return null;
  } else if ((i >= n)) {
    if ((acc >= 1n)) {
      return acc;
    } else {
      return null;
    }
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xalParseJobsLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
    } else {
      return null;
    }
  }
}

/** Parses and bounds-checks the `--jobs` worker count string as an integer in `1..16`. */
/** @param {string} s @returns {(bigint | null)} */
function xalParseJobsStr(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    return xalParseJobsLoop(s, 0n, n, 0n);
  }
}

/** Consumes and validates the `--jobs` flag value, returning exit code 2 on missing or out-of-range values. */
/** @param {XalStrlist} rest @param {ReadonlyMap<string, unknown>} opts @returns {XalRespair} */
function xalTakeJobs(rest, opts) {
  if ((rest === null)) {
    return cons(null, cons("missing value for --jobs", 2n));
  } else {
    const v = xalParseJobsStr(head(rest));
    if ((v === null)) {
      return cons(null, cons(("invalid --jobs value (expected integer 1..16): " + head(rest)), 2n));
    } else {
      return xalParseArgsLoop(tail(rest), mapPut(opts, "jobs", v));
    }
  }
}

/** Tail-recursively parses `alien-lean` CLI flags into an options map or an error diagnostic. */
/** @param {XalStrlist} args @param {ReadonlyMap<string, unknown>} opts @returns {XalRespair} */
function xalParseArgsLoop(args, opts) {
  if ((args === null)) {
    return cons(true, opts);
  } else {
    const a = head(args);
    const rest = tail(args);
    if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
      return xalParseArgsLoop(rest, mapPut(opts, "help", true));
    } else if (al_equal(a, "--file")) {
      return xalTakeStr(a, rest, opts, "file");
    } else if (al_equal(a, "--out")) {
      return xalTakeStr(a, rest, opts, "out");
    } else if (al_equal(a, "--module")) {
      if ((rest === null)) {
        return cons(null, "missing value for --module");
      } else {
        return xalParseArgsLoop(tail(rest), mapPut(mapPut(opts, "module", head(rest)), "module-set", true));
      }
    } else if (al_equal(a, "--roots")) {
      return xalTakeStr(a, rest, opts, "roots");
    } else if (al_equal(a, "--emit-prelude")) {
      return xalParseArgsLoop(rest, mapPut(opts, "emit-prelude", true));
    } else if (al_equal(a, "--import-prelude")) {
      return xalParseArgsLoop(rest, mapPut(opts, "import-prelude", true));
    } else if (al_equal(a, "--alien-s")) {
      return xalParseArgsLoop(rest, mapPut(opts, "alien-s", true));
    } else if (al_equal(a, "--source")) {
      return xalTakeList(a, rest, opts, "sources");
    } else if (al_equal(a, "--quoted-def")) {
      return xalTakeList(a, rest, opts, "quoted-defs");
    } else if (al_equal(a, "--standalone-leaves")) {
      return xalParseArgsLoop(rest, mapPut(opts, "standalone-leaves", true));
    } else if (al_equal(a, "--prelude-module")) {
      return xalTakeStr(a, rest, opts, "prelude-module");
    } else if (al_equal(a, "--mmio-model")) {
      return xalTakeStr(a, rest, opts, "mmio-model");
    } else if (al_equal(a, "--isa-oracle")) {
      return xalTakeStr(a, rest, opts, "isa-oracle");
    } else if (al_equal(a, "--model-unchecked-as-checked")) {
      return xalParseArgsLoop(rest, mapPut(opts, "model-unchecked", true));
    } else if (al_equal(a, "--check")) {
      return xalParseArgsLoop(rest, mapPut(opts, "check", true));
    } else if (al_equal(a, "--verify-lean")) {
      return xalParseArgsLoop(rest, mapPut(opts, "verify-lean", true));
    } else if (al_equal(a, "--lean")) {
      return xalTakeStr(a, rest, opts, "lean");
    } else if (al_equal(a, "--jobs")) {
      return xalTakeJobs(rest, opts);
    } else if (al_equal(a, "--stats")) {
      return xalParseArgsLoop(rest, mapPut(opts, "stats", true));
    } else if (al_equal(a, "--self-test")) {
      return xalParseArgsLoop(rest, mapPut(opts, "self-test", true));
    } else if (al_equal(a, "--")) {
      if ((rest === null)) {
        return cons(true, opts);
      } else {
        return cons(null, ("unexpected argument after --: " + head(rest)));
      }
    } else {
      return cons(null, ("unknown argument: " + a));
    }
  }
}

/** Formats the single-line `LEAN defuns=... pure_ok=... lean_lines=... ms=...` metrics output for `--stats`. */
function xalFormatStats(dcnt, pureOk, lcnt, ms) {
  return ("LEAN defuns=" + al_str(dcnt) + " pure_ok=" + (al_truthy(pureOk) ? "t" : "nil") + " lean_lines=" + al_str(lcnt) + " ms=" + al_str(ms));
}

/** Splits a comma-separated CLI value into non-empty tokens. */
// local
/** @param {string} s @param {bigint} i @param {bigint} start @param {readonly string[]} acc @returns {readonly string[]} */
function xalSplitCommas(s, i, start, acc) {
  if ((i === al_len(s))) {
    return reverse(((i > start) ? cons(al_sub(s, start, i), acc) : acc));
  } else if ((al_at(s, i) === 44n)) {
    return xalSplitCommas(s, al_wrap((i + 1n)), al_wrap((i + 1n)), ((i > start) ? cons(al_sub(s, start, i), acc) : acc));
  } else {
    return xalSplitCommas(s, al_wrap((i + 1n)), start, acc);
  }
}

/** Flattens repeatable `--quoted-def <d1,d2,...>` entries into an ordered list of names, failing on empty entries. */
// local
/** @param {readonly string[]} raws @param {readonly string[]} acc @returns {XalRespair} */
function xalAsFlattenQdefs(raws, acc) {
  if ((raws === null)) {
    return cons(true, acc);
  } else {
    const parts = xalSplitCommas(head(raws), 0n, 0n, null);
    if ((parts === null)) {
      return cons(null, "--quoted-def requires at least one definition name");
    } else {
      return xalAsFlattenQdefs(tail(raws), xalAppendFast(acc, parts));
    }
  }
}

/** Finds the last occurrence of byte `b` in string `s`, or `-1` if absent. */
// local
/** @param {string} s @param {bigint} i @param {bigint} b @returns {bigint} */
function xalAsRfindByte(s, i, b) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === b)) {
    return i;
  } else {
    return xalAsRfindByte(s, al_wrap((i - 1n)), b);
  }
}

/**
 * Parses one `--source <path>` or `--source <path>:<d1,d2,...>` spec into `(cons path qdef-list)`.
 * Colons inside directory components (before the last `/`) are preserved as part of the path.
 */
// local
/** @param {string} spec @returns {XalRespair} */
function xalAsParseSourceSpec(spec) {
  const n = al_len(spec);
  const col = xalAsRfindByte(spec, al_wrap((n - 1n)), 58n);
  const sl = xalAsRfindByte(spec, al_wrap((n - 1n)), 47n);
  if (((col < 0n) || (col < sl))) {
    if ((n === 0n)) {
      return cons(null, "empty --source path");
    } else {
      return cons(true, cons(spec, null));
    }
  } else {
    const p = al_sub(spec, 0n, col);
    const ds = xalSplitCommas(al_sub(spec, al_wrap((col + 1n)), n), 0n, 0n, null);
    if ((al_len(p) === 0n)) {
      return cons(null, ("empty path in --source " + spec));
    } else if ((ds === null)) {
      return cons(null, ("empty quoted-def list in --source " + spec));
    } else {
      return cons(true, cons(p, ds));
    }
  }
}

/** Returns directory prefix of `path` (`"."` when `path` has no `/`). */
// local
/** @param {string} path @returns {string} */
function xalAsDirname(path) {
  const sl = xalAsRfindByte(path, al_wrap((al_len(path) - 1n)), 47n);
  if ((sl < 0n)) {
    return ".";
  } else if ((sl === 0n)) {
    return "/";
  } else {
    return al_sub(path, 0n, sl);
  }
}

/** Loads and parses Typed Alien-S forms from one `(path . qdefs)` entry. */
// local
/** @param {string} path @param {readonly string[]} qdefs @param {boolean} standaloneP @caps (!fs-ro !try) @returns {XalRespair} */
function xalAsLoadOneSource(path, qdefs, standaloneP) {
  if ((!al_truthy(xalRegularFileP(path)))) {
    return cons(null, ("input file not found: " + path));
  } else {
    const rd = xalSafeReadFile(path);
    if ((head(rd) === null)) {
      return rd;
    } else {
      const pr = tryParseLisp(tail(rd));
      if ((!(al_eq(al_at(pr, 0n), sym("ok"))))) {
        return cons(null, ("parse error in " + path + ": " + al_str(al_at(pr, 1n))));
      } else if (al_truthy(xalAstDepthExceedsP([cons(al_at(pr, 1n), 0n)], 2048n))) {
        return cons(null, ("parse error in " + path + ": AST nesting depth exceeds maximum (2048)"));
      } else if ((qdefs === null)) {
        return cons(true, al_at(pr, 1n));
      } else {
        return xalAsExtractQuotedDefs(al_at(pr, 1n), qdefs, standaloneP);
      }
    }
  }
}

/**
 * Loads all `--source` specs in CLI order and concatenates their extracted Typed Alien-S forms.
 * When a raw spec itself names an existing regular file (including a basename containing `:`), loads it whole.
 */
// local
/** @param {readonly string[]} specs @param {boolean} standaloneP @param {readonly unknown[]} acc @caps (!fs-ro !try) @returns {XalRespair} */
function xalAsLoadSources(specs, standaloneP, acc) {
  if ((specs === null)) {
    return cons(true, acc);
  } else {
    const raw = head(specs);
    return xalLetOk(
      (sp(
        (
          ((al_len(raw) > 0n) && al_truthy(xalRegularFileP(raw)))
            ? cons(true, cons(raw, null))
            : xalAsParseSourceSpec(raw)
        )
      ))(fs(xalAsLoadOneSource(head(sp), tail(sp), standaloneP))),
      xalAsLoadSources(tail(specs), standaloneP, xalAppendFast(acc, fs))
    );
  }
}

/** Verifies emitted Alien-S Lean source with `lean -DwarningAsError=true` in an isolated private `0700` tmpdir. */
// local
/** @param {string} leanBin @param {string} tmpDir @param {string} modName @param {string} src @param {boolean} importPre @param {string} preMod @param {(string | null)} outPath @caps (!fs !exec !try) @returns {XalRespair} */
function xalAsVerifyInTmp(leanBin, tmpDir, modName, src, importPre, preMod, outPath) {
  const preOk = (
    (!al_truthy(importPre))
      ? cons(true, true)
      : (() => {
        const preLean = (tmpDir + "/" + preMod + ".lean");
        const preOlean = (tmpDir + "/" + preMod + ".olean");
        const preSrc = (
          al_equal(preMod, "AlienSModel")
            ? cons(true, xalAsEmitPreludeStandalone("AlienSModel"))
            : (() => {
              const dir = ((outPath === null) ? "." : xalAsDirname(outPath));
              const cand = (dir + "/" + preMod + ".lean");
              if (al_truthy(xalRegularFileP(cand))) {
                return xalSafeReadFile(cand);
              } else {
                return cons(null, ("--verify-lean: custom prelude not found at " + cand));
              }
            })()
        );
        if ((head(preSrc) === null)) {
          return preSrc;
        } else {
          const _w = writeFile(preLean, tail(preSrc));
          const ex = xalAsRunLeanStrict(leanBin, tmpDir, preLean, null, preOlean);
          if (((nth(0n, ex) === 0n) && al_truthy(xalRegularFileP(preOlean)))) {
            return cons(true, true);
          } else {
            return cons(
              null,
              ("prelude verification failed (rc=" + al_str(nth(0n, ex)) + "): " + nth(1n, ex) + nth(2n, ex))
            );
          }
        }
      })()
  );
  if ((head(preOk) === null)) {
    return preOk;
  } else {
    const target = (tmpDir + "/" + modName + ".lean");
    const _wt = writeFile(target, src);
    const ex = xalAsRunLeanStrict(leanBin, tmpDir, target, importPre, null);
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    if ((!(rc === 0n))) {
      return cons(null, ("Lean verification failed (rc=" + al_str(rc) + "):\n" + out + err));
    } else if ((!(al_truthy(xalStNoSorryAxP(out, err))))) {
      return cons(null, "Lean verification failed: sorryAx detected");
    } else {
      return cons(true, true);
    }
  }
}

/** Allocates a private `0700` temp directory, runs strict Lean 4 verification, and removes the temp directory unconditionally. */
/** @param {ReadonlyMap<string, unknown>} opts @param {string} modName @param {string} src @param {boolean} importPre @param {string} preMod @caps (!fs !exec !try) @returns {XalRespair} */
function xalAsVerifyLean(opts, modName, src, importPre, preMod) {
  const explicit = al_map_get_or(opts, "lean", null);
  const leanBin = xalResolveLean(explicit);
  if ((leanBin === null)) {
    if ((!(explicit === null))) {
      return cons(null, ("explicit --lean binary not found or not executable: " + al_str(explicit)));
    } else {
      return cons(null, "--verify-lean requires a lean binary (pass --lean <path> or install ~/.local/bin/lean)");
    }
  } else {
    const ex = sysExec(
      [
        "/bin/sh",
        "-c",
        "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
        "_",
        "/tmp/alien-s-verify.XXXXXXXX"
      ],
      ""
    );
    const tmpDir = xalTrimRight(nth(1n, ex));
    if (((!(head(ex) === 0n)) || (al_len(tmpDir) === 0n))) {
      return cons(null, "could not create private --verify-lean temp directory");
    } else {
      const res = xaTry(
        (() => {
          return xalAsVerifyInTmp(leanBin, tmpDir, modName, src, importPre, preMod, al_map_get_or(opts, "out", null));
        })
      );
      const clean = sysExec(["/usr/bin/rm", "-rf", "--", tmpDir], "");
      if ((!(head(clean) === 0n))) {
        return cons(null, "could not remove private --verify-lean temp directory");
      } else if (al_eq(al_at(res, 0n), sym("ok"))) {
        return al_at(res, 1n);
      } else {
        return cons(null, ("--verify-lean failed: " + formatSexp(al_at(res, 1n))));
      }
    }
  }
}

/** Finalizes `--alien-s` output: runs `--verify-lean` and `--check` or writes `--out`/stdout and optional `--stats`. */
// local
/** @param {ReadonlyMap<string, unknown>} opts @param {string} modName @param {string} res @param {boolean} importPre @param {string} preMod @param {(readonly unknown[] | null)} stats @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xalAsFinishOutput(opts, modName, res, importPre, preMod, stats, t0) {
  const outPath = al_map_get_or(opts, "out", null);
  const checkP = al_map_get_or(opts, "check", null);
  const verifyP = al_map_get_or(opts, "verify-lean", null);
  const wantStats = al_map_get_or(opts, "stats", null);
  const vres = (al_truthy(verifyP) ? xalAsVerifyLean(opts, modName, res, importPre, preMod) : cons(true, true));
  if ((head(vres) === null)) {
    return xalErr(tail(vres));
  } else if (al_truthy(checkP)) {
    if ((outPath === null)) {
      return xalErr("--check requires --out <existing.lean>");
    } else if ((!al_truthy(xalRegularFileP(outPath)))) {
      return xalErr(("--check target not found: " + outPath));
    } else {
      const rd = xalSafeReadFile(outPath);
      if ((head(rd) === null)) {
        return xalErr(tail(rd));
      } else if ((!(al_equal(tail(rd), res)))) {
        return xalErr(("--check drift detected: " + outPath + " differs from freshly extracted Lean 4"));
      } else {
        return 0n;
      }
    }
  } else {
    const stLine = (
      (stats === null)
        ? ("ALIEN-S prelude=1 lines=" + al_str(xalCountLines(res)) + " ms=" + al_str(xalMsSince(t0)))
        : ("ALIEN-S structs=" + al_str(al_at(stats, 0n)) + " leaves=" + al_str(al_at(stats, 1n)) + " isr_leaves=" + al_str(al_at(stats, 2n)) + " priv_leaves=" + al_str(al_at(stats, 3n)) + " lines=" + al_str(al_at(stats, 4n)) + " ms=" + al_str(xalMsSince(t0)))
    );
    const inputs = (() => {
      const f = al_map_get_or(opts, "file", null);
      const srcs = xalSourcePaths(al_map_get_or(opts, "sources", null), null);
      if ((f === null)) {
        return srcs;
      } else {
        return cons(f, srcs);
      }
    })();
    if ((!(outPath === null))) {
      const werr = xalSafeWriteOut(outPath, res, inputs);
      if ((!(werr === null))) {
        return xalErr(werr);
      } else {
        if (al_truthy(wantStats)) {
          print(stLine);
        }
        return 0n;
      }
    } else {
      xalWriteStdout(res);
      if (al_truthy(wantStats)) {
        xalWriteStderr((stLine + "\n"));
      }
      return 0n;
    }
  }
}

/** Validates `--alien-s` CLI options and dispatches prelude emission or Typed Alien-S module extraction. */
// local
/** @param {ReadonlyMap<string, unknown>} opts @caps (!io !fs !exec !try) @returns {bigint} */
function xalRunAlienS(opts) {
  const t0 = sysTimeNs();
  const emitPre = al_map_get_or(opts, "emit-prelude", null);
  const importPre = al_map_get_or(opts, "import-prelude", null);
  const preModRaw = al_map_get_or(opts, "prelude-module", null);
  const preMod = ((preModRaw === null) ? "AlienSModel" : preModRaw);
  const modName = (al_truthy(al_map_get_or(opts, "module-set", null)) ? al_map_get_or(opts, "module", "AlienSExtracted") : (al_truthy(emitPre) ? "AlienSModel" : "AlienSExtracted"));
  const mmioModel = al_map_get_or(opts, "mmio-model", "trace");
  const isaOracle = al_map_get_or(opts, "isa-oracle", null);
  const inFile = al_map_get_or(opts, "file", null);
  const sources = al_map_get_or(opts, "sources", null);
  const qdefsRaw = al_map_get_or(opts, "quoted-defs", null);
  const standaloneP = al_map_get_or(opts, "standalone-leaves", null);
  const explicitLean = al_map_get_or(opts, "lean", null);
  if (((!(explicitLean === null)) && (xalResolveLean(explicitLean) === null))) {
    return xalErr(("explicit --lean binary not found or not executable: " + al_str(explicitLean)));
  } else if ((!al_truthy(xalAsValidLeanModP(modName)))) {
    return xalErr(("invalid Lean --module name: " + modName));
  } else if (((!(preModRaw === null)) && (!al_truthy(importPre)))) {
    return xalErr("--prelude-module requires --import-prelude");
  } else if ((!al_truthy(xalAsValidLeanSegP(preMod)))) {
    return xalErr(("invalid --prelude-module name (single non-keyword identifier required): " + preMod));
  } else if ((!(al_equal(mmioModel, "trace") || al_equal(mmioModel, "ram")))) {
    return xalErr(("invalid --mmio-model (expected trace or ram): " + mmioModel));
  } else if (((!(isaOracle === null)) &&
    (!(al_equal(isaOracle, "x86-64") || al_equal(isaOracle, "aarch64"))))) {
    return xalErr(("invalid --isa-oracle (expected x86-64 or aarch64): " + isaOracle));
  } else if (al_truthy(emitPre)) {
    if (((!(inFile === null)) || (!(sources === null)) || al_truthy(importPre))) {
      return xalErr("--emit-prelude cannot be combined with --file, --source, or --import-prelude");
    } else {
      return xalAsFinishOutput(opts, modName, xalAsEmitPreludeStandalone(modName), null, preMod, null, t0);
    }
  } else if (((!(inFile === null)) && (!(sources === null)))) {
    return xalErr("--file and --source are mutually exclusive");
  } else if (((!(sources === null)) && (!(qdefsRaw === null)))) {
    return xalErr("--quoted-def cannot be combined with --source (use --source <path>:<d1,d2>)");
  } else if (((inFile === null) && (sources === null))) {
    return xalErr("--alien-s requires --file <in.aln>, --source <path[:defs]>, or --emit-prelude");
  } else {
    const rootsS = al_map_get_or(opts, "roots", null);
    const roots = ((rootsS === null) ? null : xalSplitCommas(rootsS, 0n, 0n, null));
    if (((!(rootsS === null)) && (roots === null))) {
      return xalErr("--roots needs at least one name");
    } else {
      const formsRes = ((!(sources === null)) ? xalAsLoadSources(sources, standaloneP, null) : ((qdefsRaw === null) ? xalAsLoadOneSource(inFile, null, standaloneP) : (() => {
        const qf = xalAsFlattenQdefs(qdefsRaw, null);
        if ((head(qf) === null)) {
          return qf;
        } else {
          return xalAsLoadOneSource(inFile, tail(qf), standaloneP);
        }
      })()));
      if ((head(formsRes) === null)) {
        return xalErr(tail(formsRes));
      } else {
        const cfg = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), "module", modName), "import-prelude", importPre), "prelude-module", preMod), "mmio-model", mmioModel), "isa-oracle", isaOracle), "standalone-leaves", standaloneP), "model-unchecked", al_map_get_or(opts, "model-unchecked", null)), "roots", roots);
        const ares = xalAsAnalyzeModule(tail(formsRes), cfg);
        if ((head(ares) === null)) {
          return xalErr(tail(ares));
        } else {
          const em = xalAsEmitModule(tail(ares), cfg);
          return xalAsFinishOutput(opts, modName, al_at(em, 0n), importPre, preMod, al_at(em, 1n), t0);
        }
      }
    }
  }
}

/** Parses for `--roots` slicing: depth and f64 checks run now, the non-UTF-8 check after pruning (xal-roots-prune). */
// local
/** @param {string} src @returns {XalRespair} */
function xalParseLispForRoots(src) {
  const r = tryParseLisp(src);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return cons(null, ("parse error: " + al_str(al_at(r, 1n))));
  } else if (al_truthy(xalAstDepthExceedsP([cons(al_at(r, 1n), 0n)], 2048n))) {
    return cons(null, "AST nesting depth exceeds maximum (2048)");
  } else if (al_truthy(xalHasF64P([al_at(r, 1n)]))) {
    return cons(
      null,
      "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
    );
  } else {
    return cons(true, al_at(r, 1n));
  }
}

/** Returns an error message when `--self-test` is combined with extraction or `--alien-s` options (only `--lean` and `--jobs` are allowed). */
// local
/** @param {ReadonlyMap<string, unknown>} opts @returns {(string | null)} */
function xalCheckSelfTestConflicts(opts) {
  if ((al_truthy(al_map_get_or(opts, "file", null)) ||
    al_truthy(al_map_get_or(opts, "out", null)) ||
    al_truthy(al_map_get_or(opts, "module-set", null)) ||
    al_truthy(al_map_get_or(opts, "roots", null)) ||
    al_truthy(al_map_get_or(opts, "emit-prelude", null)) ||
    al_truthy(al_map_get_or(opts, "import-prelude", null)) ||
    al_truthy(al_map_get_or(opts, "alien-s", null)) ||
    al_truthy(al_map_get_or(opts, "stats", null)) ||
    al_truthy(xalCheckNoAlienSFlags(opts)))) {
    return "--self-test cannot be combined with extraction options (only --lean and --jobs are allowed)";
  } else {
    return null;
  }
}

/** Returns an error message if any `--alien-s`-only option was passed without `--alien-s`. */
// local
/** @param {ReadonlyMap<string, unknown>} opts @returns {(string | null)} */
function xalCheckNoAlienSFlags(opts) {
  if ((!(al_map_get_or(opts, "sources", null) === null))) {
    return "--source requires --alien-s";
  } else if ((!(al_map_get_or(opts, "quoted-defs", null) === null))) {
    return "--quoted-def requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "standalone-leaves", null))) {
    return "--standalone-leaves requires --alien-s";
  } else if ((!(al_map_get_or(opts, "prelude-module", null) === null))) {
    return "--prelude-module requires --alien-s";
  } else if ((!(al_map_get_or(opts, "mmio-model", null) === null))) {
    return "--mmio-model requires --alien-s";
  } else if ((!(al_map_get_or(opts, "isa-oracle", null) === null))) {
    return "--isa-oracle requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "model-unchecked", null))) {
    return "--model-unchecked-as-checked requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "check", null))) {
    return "--check requires --alien-s";
  } else if (al_truthy(al_map_get_or(opts, "verify-lean", null))) {
    return "--verify-lean requires --alien-s";
  } else {
    return null;
  }
}

/** Return true when `p` contains ASCII control bytes unsafe in file paths. */
// local
/** @param {string} p @param {bigint} i @param {bigint} n @returns {boolean} */
function xalPathBadCtrlP(p, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const c = al_at(p, i);
    return (al_bool((c < 32n)) || al_bool((c === 127n)));
  })())) {
    return true;
  } else {
    return xalPathBadCtrlP(p, al_wrap((i + 1n)), n);
  }
}

/** Strip trailing slashes from a path while preserving `"/"`. */
// local
/** @param {string} p @param {bigint} n @returns {string} */
function xalStripSlashes(p, n) {
  if (((n > 1n) && (al_at(p, al_wrap((n - 1n))) === 47n))) {
    return xalStripSlashes(p, al_wrap((n - 1n)));
  } else {
    return al_sub(p, 0n, n);
  }
}

/** Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil. */
// local
/** @param {string} p @param {bigint} i @param {bigint} n @caps (!fs-ro !try) */
function xalOutSymlinkHitLoop(p, i, n) {
  if ((i > n)) {
    return null;
  } else if (((i < n) && (!(al_at(p, i) === 47n)))) {
    return xalOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
  } else {
    const pfx = al_sub(p, 0n, i);
    if (((al_len(pfx) === 0n) || al_equal(pfx, ".") || al_equal(pfx, ".."))) {
      return xalOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
    } else {
      const lr = xaTry(
        (() => {
          return sysLstat(pfx);
        })
      );
      const st = ((vecp(lr) && al_eq(al_at(lr, 0n), sym("ok"))) ? al_at(lr, 1n) : null);
      if (((!(st === null)) && ((nth(2n, st) & 61440n) === 40960n))) {
        return pfx;
      } else {
        return xalOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
      }
    }
  }
}

/** Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`). */
// local
/** @param {string} a @param {string} b @caps (!fs-ro !exec !try) @returns {boolean} */
function xalSameFileP(a, b) {
  const ra = xaTry(
    (() => {
      return sysStat(a);
    })
  );
  const rb = xaTry(
    (() => {
      return sysStat(b);
    })
  );
  const sa = ((vecp(ra) && al_eq(al_at(ra, 0n), sym("ok"))) ? al_at(ra, 1n) : null);
  const sb = ((vecp(rb) && al_eq(al_at(rb, 0n), sym("ok"))) ? al_at(rb, 1n) : null);
  if (((sa === null) || (sb === null))) {
    return null;
  } else if (((!(al_equal(nth(0n, sa), nth(0n, sb)))) ||
    (!(al_equal(nth(1n, sa), nth(1n, sb)))) ||
    (!(nth(2n, sa) === nth(2n, sb))))) {
    return null;
  } else if (al_equal(a, b)) {
    return true;
  } else {
    return al_bool((head(sysExec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b], "")) === 0n));
  }
}

/** Check whether `out-path` aliases any input path in `inputs`. */
// local
/** @param {string} outPath @caps (!fs-ro !exec !try) @returns {boolean} */
function xalAliasesAnyP(outPath, inputs) {
  if ((inputs === null)) {
    return null;
  } else if ((stringp(head(inputs)) && al_truthy(xalSameFileP(outPath, head(inputs))))) {
    return true;
  } else {
    return xalAliasesAnyP(outPath, tail(inputs));
  }
}

/** Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil. */
// local
/** @caps (!fs-ro !exec !try) */
function xalValidateOutPath(outPath, inputs) {
  if ((outPath === null)) {
    return null;
  } else if (((al_len(outPath) === 0n) || al_truthy(xalPathBadCtrlP(outPath, 0n, al_len(outPath))))) {
    return ("invalid --out path: " + outPath);
  } else {
    const p = xalStripSlashes(outPath, al_len(outPath));
    const shit = xalOutSymlinkHitLoop(p, (((al_len(p) > 0n) && (al_at(p, 0n) === 47n)) ? 1n : 0n), al_len(p));
    if ((!(shit === null))) {
      return ("Security error: refusing symlinked --out path: " + shit);
    } else if (al_truthy(xalAliasesAnyP(outPath, inputs))) {
      return ("refusing to overwrite input file: " + outPath);
    } else {
      const sr = xaTry(
        (() => {
          return sysStat(outPath);
        })
      );
      const st = ((vecp(sr) && al_eq(al_at(sr, 0n), sym("ok"))) ? al_at(sr, 1n) : null);
      if ((st === null)) {
        return null;
      } else if (al_truthy(nth(3n, st))) {
        return ("--out path is a directory: " + outPath);
      } else if (((!((nth(2n, st) & 61440n) === 32768n)) && (!(al_equal(outPath, "/dev/null"))))) {
        return ("--out path is not a regular file: " + outPath);
      } else {
        return null;
      }
    }
  }
}

/** Extract path portion from `--source <path[:defs]>` entries for output alias checking (matching `xal-as-parse-source-spec`). */
// local
function xalSourcePaths(srcs, acc) {
  if ((srcs === null)) {
    return reverse(acc);
  } else {
    const s = head(srcs);
    const n = al_len(s);
    const c = xalAsRfindByte(s, al_wrap((n - 1n)), 58n);
    const sl = xalAsRfindByte(s, al_wrap((n - 1n)), 47n);
    const p = (((c > 0n) && (c > sl)) ? al_sub(s, 0n, c) : s);
    return xalSourcePaths(tail(srcs), cons(p, cons(s, acc)));
  }
}

/** Write `text` to `out-path` after validating safety, returning nil on success or an error message string. */
// local
/** @param {string} outPath @param {string} text @caps (!fs !fs-ro !exec !try) */
function xalSafeWriteOut(outPath, text, inputs) {
  const oerr = xalValidateOutPath(outPath, inputs);
  if ((!(oerr === null))) {
    return oerr;
  } else {
    const wr = xaTry(
      (() => {
        return writeFile(outPath, text);
      })
    );
    if ((vecp(wr) && al_eq(al_at(wr, 0n), sym("ok")))) {
      return null;
    } else {
      return ("cannot write output file: " + outPath);
    }
  }
}

/** Read `path` under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`. */
// local
/** @param {string} path @caps (!fs-ro !try) */
function xalSafeReadFile(path) {
  const rd = xaTry(
    (() => {
      return readFile(path);
    })
  );
  if ((vecp(rd) && al_eq(al_at(rd, 0n), sym("ok")))) {
    return cons(true, al_at(rd, 1n));
  } else {
    return cons(null, ("cannot read file: " + path));
  }
}

/** Reads an Alien source file, extracts it to Lean 4, writes to `--out` or stdout, and optionally prints stats. */
/** @param {ReadonlyMap<string, unknown>} opts @caps (!io !fs !exec !try) @returns {bigint} */
function xalRunExtractFile(opts) {
  const inPath = al_map_get_or(opts, "file", null);
  const outPath = al_map_get_or(opts, "out", null);
  const oerr = ((inPath === null) ? null : xalValidateOutPath(outPath, [inPath]));
  if ((inPath === null)) {
    return xalErr("missing --file <in.aln> (or pass --self-test / --help)");
  } else if ((!al_truthy(xalRegularFileP(inPath)))) {
    return xalErr(("input file not found: " + inPath));
  } else if ((!(oerr === null))) {
    return xalErr(oerr);
  } else {
    const t0 = sysTimeNs();
    const rootsS = al_map_get_or(opts, "roots", null);
    const roots = ((rootsS === null) ? null : xalSplitCommas(rootsS, 0n, 0n, null));
    const rd = xalSafeReadFile(inPath);
    if ((head(rd) === null)) {
      return xalErr(tail(rd));
    } else {
      const src = tail(rd);
      const pres = (((!(rootsS === null)) && (roots === null)) ? cons(null, "--roots needs at least one name") : ((roots === null) ? xalParseLispGuarded(src) : xalParseLispForRoots(src)));
      if ((head(pres) === null)) {
        return xalErr(("parse error in " + inPath + ": " + tail(pres)));
      } else {
        const modName = al_map_get_or(opts, "module", "AlienExtracted");
        const wantStats = al_map_get_or(opts, "stats", null);
        if ((!al_truthy(xalAsValidLeanModP(modName)))) {
          return xalErr(("invalid Lean --module name: " + modName));
        } else {
          const [ok, res, dcnt, lcnt] = xalTranslateProgramRoots(
  xalT18cLeanEraseForms(tail(pres), null),
  modName,
  (al_truthy((opts.get("import-prelude") ?? null)) ? sym("open") : null),
  roots
);
          if ((ok === null)) {
            return xalErr(res);
          } else {
            const ms = xalMsSince(t0);
            const stLine = xalFormatStats(dcnt, true, lcnt, ms);
            if ((!(outPath === null))) {
              const werr = xalSafeWriteOut(outPath, res, [inPath]);
              if ((!(werr === null))) {
                return xalErr(werr);
              } else {
                if (al_truthy(wantStats)) {
                  print(stLine);
                }
                return 0n;
              }
            } else {
              xalWriteStdout(res);
              if (al_truthy(wantStats)) {
                xalWriteStderr((stLine + "\n"));
              }
              return 0n;
            }
          }
        }
      }
    }
  }
}

/** Emits the standalone shared AlienPrelude.lean module to `--out` or stdout. */
// local
/** @param {ReadonlyMap<string, unknown>} opts @caps (!io !fs !exec !try) @returns {bigint} */
function xalRunEmitPrelude(opts) {
  const outPath = al_map_get_or(opts, "out", null);
  const res = xalEmitPreludeStandalone();
  if ((!(outPath === null))) {
    const werr = xalSafeWriteOut(outPath, res, null);
    if ((!(werr === null))) {
      return xalErr(werr);
    } else {
      return 0n;
    }
  } else {
    xalWriteStdout(res);
    return 0n;
  }
}

/** Exported `alien-lean` CLI entrypoint dispatching `--help`, `--self-test`, `--alien-s`, `--emit-prelude`, and file extraction. */
/** @caps (!io !fs !exec !actors !try) */
function xaCliMain() {
  const argv = sysArgv();
  const args = ((argv === null) ? null : tail(argv));
  if ((args === null)) {
    return xalErr("no arguments given (use --help for usage)");
  } else {
    const pres = xalParseArgsLoop(args, xalDefaultOpts());
    if ((head(pres) === null)) {
      if (pairp(tail(pres))) {
        return xalErrCode(head(tail(pres)), tail(tail(pres)));
      } else {
        return xalErr(tail(pres));
      }
    } else {
      const opts = tail(pres);
      if (al_truthy((opts.get("help") ?? null))) {
        return xalPrintHelp();
      } else if (al_truthy((opts.get("self-test") ?? null))) {
        const serr = xalCheckSelfTestConflicts(opts);
        if ((!(serr === null))) {
          return xalErr(serr);
        } else {
          return xalRunSelfTest(opts);
        }
      } else if (al_truthy((opts.get("alien-s") ?? null))) {
        return xalRunAlienS(opts);
      } else {
        const bad = xalCheckNoAlienSFlags(opts);
        if ((!(bad === null))) {
          return xalErr(bad);
        } else if (al_truthy((opts.get("emit-prelude") ?? null))) {
          return xalRunEmitPrelude(opts);
        } else {
          return xalRunExtractFile(opts);
        }
      }
    }
  }
}

