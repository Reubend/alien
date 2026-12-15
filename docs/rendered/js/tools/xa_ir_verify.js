// [Alien pure view (js) | 40 fns, 0 structs | 18 effectful]
// effects: sys-exec=1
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * The --self-test usage line, counted from the live suites so it cannot drift: AIR/M4b targets, -O2 AIR targets,
 * the AIR regress jobs (each xav-air-reg3-tags source air/m4b/-O2, plus reg_gql and reg_tailfall air/m4b), AIR
 * negatives (including the 2 extra trailing-form and handler-omit checks), gcd units and stub-hoist pass units.
 */
/** @returns {string} */
function xavSelfTestUsage() {
  return ("  --self-test         Run AIR/MIR (" + al_str(xavListLen(xavAirSelfTestTargets())) + "x2+" + al_str(xavListLen(xavAirO2SelfTestTargets())) + "xO2 + " + al_str(al_wrap((al_wrap((3n * xavListLen(xavAirReg3Tags()))) + 4n))) + " regress + " + al_str(al_wrap((xavListLen(xavAirNegativeTests()) + 2n))) + " neg), " + al_str(xavListLen(xavGcdUnitCases())) + " gcd + " + al_str(xavListLen(xavShUnitCases())) + " stub-hoist + " + al_str(xavListLen(xclUnitCases())) + " ct-leaf units & encoder cross-check");
}

/** Print CLI usage and option descriptions for alien-ir-verify. */
/** @caps !io */
function xavPrintHelp() {
  print("Alien Pure Native AIR/MIR CFG Verifier & 0..179 (177-Opcode) Encoder Cross-Checker");
  print("");
  print("Usage: alien-ir-verify [options]");
  print("  --file <aln>        Dump & verify AIR-H/AIR-L CFG/SSA/P1 and x86-64/AArch64 MIR at -O1 and -O2");
  print("  --lib-dir <dir>     Library modules of a --file importing modules it does not define (flattened by the");
  print("                      sibling alien CLI, modules beside the file first; default: the lib/ beside this tool)");
  print("  --arch <arch>       Target architecture for --file / --air-file: x86-64 (default) or aarch64");
  print("  --target <triple>   Target triple: hosted (x86_64-linux, x86-64-linux, aarch64-linux) or freestanding");
  print("                      (x86-64-none, x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf,");
  print("                       aarch64-none, arm64-none, aarch64-unknown-none, aarch64-none-elf)");
  print("  --air-file <dump>   Directly verify a dumped AIR, x86-64 MIR, or AArch64 MIR S-expression file");
  print("  --verify-elf-mir <elf>  Bind a closed packed x86-64 ELF to --air-file <mir> under strict MIR policy");
  print("  --strict-unpriv     Enforce Tier B capability-free MIR policy (reject FFI, JIT, I/O, and effectful closures)");
  print("  --allow-priv-isa    With --strict-unpriv: permit only the narrow Typed Alien-S l.isa MIR lowering matrix");
  print("  --check-encoder     Run exhaustive opcode size + ELF64 vs GAS cross-check");
  print("  --ct-check <fn>:<i,j,...>");
  print("                      Two-level constant-time taint check of <fn> with secret parameters i,j,... over");
  print("                      AIR-L (Level A) and post-RA x86-64 or AArch64 (--arch aarch64) MIR (Level B) of --file");
  print("                      (-O1 and -O2) or --air-file (an xa-air-a64-mir-dump selects the AArch64 model)");
  print("                      Repeatable; one value may also list several specs (a:0s,1s,b:0x). Each report shows");
  print("                      ISA, -O level, function, secret parameters and, per violation, its class and a fix hint;");
  print("                      the exit code is nonzero on any violation, so one line can gate CI");
  print("  --ct-check-all      With --file: check every def whose ;; docblock has a ';; ct-check: <i,j,...>' line");
  print("                      (a ';; ct-declassify' docblock line declassifies that def)");
  print("  --ct-declassify <fn> Allow secret branches in <fn> that only select its returned value (repeatable)");
  print("  --ct-level <a|b|both> Restrict --ct-check to one level (default: both)");
  print("  --ct-leaf <elf>     Decode and audit the machine code of every hand-emitted crypto leaf symbol of a -g");
  print("                      x86-64 or AArch64 ELF: allowlisted opcodes, no secret branches or addresses, wiped");
  print("                      vector registers and stack frame at every ret");
  print("  --ct-leaf-hex <hex> Audit a raw instruction stream for --arch (default x86-64)");
  print("  --leaf <sym>        With --ct-leaf: audit exactly these symbols (repeatable, each must exist); with");
  print("                      --ct-leaf-hex: use the policy of this known leaf");
  print(xavSelfTestUsage());
  print("  --selftest          Alias for --self-test");
  print("  --jobs <N>          Parallel worker threads for --self-test (1..16, default: 8)");
  print("  --compiler <path>   Compiler binary (default: next to this executable)");
  print("  --legacy-dump       Accept historical -v1 MIR dump roots (reserved; no gate passes it)");
  print("  --strict-binding    Reject an AArch64 csp-v1 AIR binding the post-emission passes left inconsistent");
  print("  --image <exe>       Verify linked x86-64 ELF against --air-file <dump> (rt-air-v1) or inspect layout with --x64-edge-table");
  print("  --x64-edge-table    Print the x86-64 lowering edge table and check that every row is well formed");
  print("  --verbose, -v       Print per-target verification details");
  print("  --help, -h          Show this help message");
  return 0n;
}

/**
 * Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
 * resolved), never CWD-relative: running a tool inside an untrusted checkout must not
 * execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
 * Find the index of the final '/' separator in a path string, or -1 if none.
 */
/** @param {string} s @param {bigint} i @returns {bigint} */
function xavLastSlash(s, i) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xavLastSlash(s, al_wrap((i - 1n)));
  }
}

/** Resolve the directory containing the running verifier binary via /proc/$PPID/exe. */
/** @caps !exec */
function xavSelfDir() {
  const ex = sysExec(["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], "");
  const raw = nth(1n, ex);
  const n0 = al_len(raw);
  const out = (
    ((n0 > 0n) && (al_at(raw, al_wrap((n0 - 1n))) === 10n))
      ? al_sub(raw, 0n, al_wrap((n0 - 1n)))
      : raw
  );
  const n = al_len(out);
  if (((nth(0n, ex) === 0n) && (n > 1n) && (al_at(out, 0n) === 47n))) {
    const i = xavLastSlash(out, al_wrap((n - 1n)));
    if ((i > 0n)) {
      return al_sub(out, 0n, i);
    } else {
      return "/";
    }
  } else {
    return null;
  }
}

/** Build a sibling binary path under the verifier's own install directory. */
/** @param {string} name @returns {string} */
function xavDefaultPath(dir, name) {
  if ((dir === null)) {
    return "";
  } else if (al_equal(dir, "/")) {
    return ("/" + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Populate the default sibling alien-compiler path when --compiler was not supplied. */
/** @param {XaiCfgMap} cfg @caps !exec @returns {XaiCfgMap} */
function xavFillDefaults(cfg) {
  if (((cfg.get("compiler") ?? null) === null)) {
    return mapPut(cfg, "compiler", xavDefaultPath(xavSelfDir(), "alien-compiler"));
  } else {
    return cfg;
  }
}

/** Construct the default CLI configuration map before argument parsing. */
/** @returns {XaiCfgMap} */
function xavDefaultCfg() {
  const m = new Map();
  const m_2 = mapPut(m, "file", null);
  const m_3 = mapPut(m_2, "lib-dir", null);
  const m_4 = mapPut(m_3, "air-file", null);
  const m_5 = mapPut(m_4, "elf-mir", null);
  const m_6 = mapPut(m_5, "check-encoder", null);
  const m_7 = mapPut(m_6, "self-test", null);
  const m_8 = mapPut(m_7, "compiler", null);
  const m_9 = mapPut(m_8, "jobs", 8n);
  const m_10 = mapPut(m_9, "verbose", null);
  const m_11 = mapPut(m_10, "strict-unpriv", null);
  const m_12 = mapPut(m_11, "allow-priv-isa", null);
  const m_13 = mapPut(m_12, "arch", "x86-64");
  const m_14 = mapPut(m_13, "arch-explicit", null);
  const m_15 = mapPut(m_14, "arch-val", null);
  const m_16 = mapPut(m_15, "target-val", null);
  const m_17 = mapPut(m_16, "target-arch", null);
  const m_18 = mapPut(m_17, "fs-target", null);
  const m_19 = mapPut(m_18, "help", null);
  const m_20 = mapPut(m_19, "ct-specs", null);
  const m_21 = mapPut(m_20, "ct-declass", null);
  const m_22 = mapPut(m_21, "ct-level", "both");
  const m_23 = mapPut(m_22, "ct-leaf", null);
  const m_24 = mapPut(m_23, "ct-leaf-hex", null);
  const m_25 = mapPut(m_24, "leaves", null);
  return m_25;
}

/** Parse a strictly positive decimal integer string for --jobs (capped at 16 to avoid 61-bit wraparound), returning nil on non-digits or overflow. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc */
function xavParsePosIntLoop(s, i, n, acc) {
  if ((acc > 16n)) {
    return null;
  } else if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xavParsePosIntLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
    } else {
      return null;
    }
  }
}

/** Map a supported hosted or freestanding `--target` triple string to `(arch . fs-target-p)`, or nil when unknown. */
/** @param {string} s @returns {([string, boolean] | null)} */
function xavParseTargetTriple(s) {
  if ((al_equal(s, "x86_64-linux") || al_equal(s, "x86-64-linux"))) {
    return cons("x86-64", null);
  } else if (al_equal(s, "aarch64-linux")) {
    return cons("aarch64", null);
  } else if ((al_equal(s, "x86-64-none") ||
    al_equal(s, "x86_64-none") ||
    al_equal(s, "x86_64-unknown-none") ||
    al_equal(s, "x86-64-unknown-none") ||
    al_equal(s, "x86_64-none-elf"))) {
    return cons("x86-64", true);
  } else if ((al_equal(s, "aarch64-none") ||
    al_equal(s, "arm64-none") ||
    al_equal(s, "aarch64-unknown-none") ||
    al_equal(s, "aarch64-none-elf"))) {
    return cons("aarch64", true);
  } else {
    return null;
  }
}

/** Parse CLI flags and option values into the configuration map, rejecting unknown or incomplete flags. */
/** @param {XaiStrList} args @param {XaiCfgMap} cfg @returns {[boolean, unknown]} */
function xavParseArgsLoop(args, cfg) {
  if ((args === null)) {
    if (al_truthy((cfg.get("help") ?? null))) {
      return cons(true, cfg);
    } else if ((al_truthy((cfg.get("allow-priv-isa") ?? null)) &&
      (!(al_truthy((cfg.get("strict-unpriv") ?? null)))))) {
      return cons(null, "--allow-priv-isa requires --strict-unpriv");
    } else if ((al_truthy((cfg.get("allow-priv-isa") ?? null)) &&
      (!(al_truthy((cfg.get("fs-target") ?? null)))))) {
      return cons(null, "--allow-priv-isa requires a freestanding *-none --target (x86-64-none or aarch64-none)");
    } else if ((al_truthy((cfg.get("fs-target") ?? null)) &&
      (!(al_truthy((cfg.get("strict-unpriv") ?? null)))))) {
      return cons(
        null,
        ("freestanding --target " + al_str((cfg.get("target-val") ?? null)) + " requires --strict-unpriv")
      );
    } else {
      return cons(true, cfg);
    }
  } else {
    const a = head(args);
    const rem = tail(args);
    if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
      return xavParseArgsLoop(rem, mapPut(cfg, "help", true));
    } else if (al_equal(a, "--verbose")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "verbose", true));
    } else if (al_equal(a, "-v")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "verbose", true));
    } else if (al_equal(a, "--strict-unpriv")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "strict-unpriv", true));
    } else if (al_equal(a, "--allow-priv-isa")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "allow-priv-isa", true));
    } else if (al_equal(a, "--arch")) {
      if (((rem === null) || (!(al_equal(head(rem), "x86-64") || al_equal(head(rem), "aarch64"))))) {
        return cons(null, "invalid --arch value (expected x86-64 or aarch64)");
      } else {
        const av = head(rem);
        const tv = (cfg.get("target-val") ?? null);
        if ((!((cfg.get("arch-val") ?? null) === null))) {
          return cons(null, "duplicate --arch flag");
        } else if (((!(tv === null)) && (!(al_equal(av, (cfg.get("target-arch") ?? null)))))) {
          return cons(null, ("--arch " + av + " conflicts with --target " + tv));
        } else if (((!(tv === null)) && al_truthy((cfg.get("fs-target") ?? null)))) {
          return cons(null, ("--arch cannot override freestanding --target " + tv));
        } else {
          return xavParseArgsLoop(tail(rem), mapPut(mapPut(mapPut(cfg, "arch", av), "arch-explicit", true), "arch-val", av));
        }
      }
    } else if (al_equal(a, "--target")) {
      const tp = (pairp(rem) ? xavParseTargetTriple(head(rem)) : null);
      if ((tp === null)) {
        return cons(
          null,
          "invalid --target value (expected x86_64-linux, x86-64-linux, aarch64-linux, x86-64-none, or aarch64-none)"
        );
      } else {
        const tv = head(rem);
        const av = (cfg.get("arch-val") ?? null);
        if ((!((cfg.get("target-val") ?? null) === null))) {
          return cons(null, "duplicate --target flag");
        } else if (((!(av === null)) && (!(al_equal(head(tp), av))))) {
          return cons(null, ("--target " + tv + " conflicts with --arch " + av));
        } else if (((!(av === null)) && al_truthy(tail(tp)))) {
          return cons(null, ("--arch cannot be combined with freestanding --target " + tv));
        } else {
          return xavParseArgsLoop(tail(rem), mapPut(mapPut(mapPut(mapPut(mapPut(cfg, "arch", head(tp)), "arch-explicit", true), "fs-target", tail(tp)), "target-val", tv), "target-arch", head(tp)));
        }
      }
    } else if (al_equal(a, "--check-encoder")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "check-encoder", true));
    } else if ((al_equal(a, "--self-test") || al_equal(a, "--selftest"))) {
      return xavParseArgsLoop(rem, mapPut(cfg, "self-test", true));
    } else if (al_equal(a, "--jobs")) {
      if ((rem === null)) {
        return cons(null, "missing value for --jobs");
      } else {
        const sv = head(rem);
        const jv = ((al_len(sv) === 0n) ? null : xavParsePosIntLoop(sv, 0n, al_len(sv), 0n));
        if (((jv === null) || (jv < 1n) || (jv > 16n))) {
          return cons(null, ("invalid --jobs value (expected 1..16): " + sv));
        } else {
          return xavParseArgsLoop(tail(rem), mapPut(cfg, "jobs", jv));
        }
      }
    } else if (al_equal(a, "--file")) {
      if ((rem === null)) {
        return cons(null, "missing value for --file");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "file", head(rem)));
      }
    } else if (al_equal(a, "--lib-dir")) {
      if ((rem === null)) {
        return cons(null, "missing value for --lib-dir");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "lib-dir", head(rem)));
      }
    } else if (al_equal(a, "--air-file")) {
      if (((rem === null) || al_truthy((cfg.get("air-file") ?? null)))) {
        return cons(null, "expected one --air-file <dump>");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "air-file", head(rem)));
      }
    } else if (al_equal(a, "--verify-elf-mir")) {
      if (((rem === null) || al_truthy((cfg.get("elf-mir") ?? null)))) {
        return cons(null, "expected one --verify-elf-mir <elf>");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "elf-mir", head(rem)));
      }
    } else if (al_equal(a, "--ct-check")) {
      if ((rem === null)) {
        return cons(null, "missing value for --ct-check");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "ct-specs", xavAppendFast((cfg.get("ct-specs") ?? null), xavCtSplitSpecs(head(rem)))));
      }
    } else if (al_equal(a, "--ct-check-all")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "ct-all", true));
    } else if (al_equal(a, "--ct-declassify")) {
      if ((rem === null)) {
        return cons(null, "missing value for --ct-declassify");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "ct-declass", cons(head(rem), (cfg.get("ct-declass") ?? null))));
      }
    } else if (al_equal(a, "--ct-level")) {
      if (((rem === null) ||
        (!(al_equal(head(rem), "a") || al_equal(head(rem), "b") || al_equal(head(rem), "both"))))) {
        return cons(null, "invalid --ct-level value (expected a, b or both)");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "ct-level", head(rem)));
      }
    } else if (al_equal(a, "--ct-leaf")) {
      if ((rem === null)) {
        return cons(null, "missing value for --ct-leaf");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "ct-leaf", head(rem)));
      }
    } else if (al_equal(a, "--ct-leaf-hex")) {
      if ((rem === null)) {
        return cons(null, "missing value for --ct-leaf-hex");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "ct-leaf-hex", head(rem)));
      }
    } else if (al_equal(a, "--leaf")) {
      if ((rem === null)) {
        return cons(null, "missing value for --leaf");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "leaves", xavAppendFast((cfg.get("leaves") ?? null), [head(rem)])));
      }
    } else if (al_equal(a, "--compiler")) {
      if ((rem === null)) {
        return cons(null, "missing value for --compiler");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "compiler", head(rem)));
      }
    } else if (al_equal(a, "--legacy-dump")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "legacy-dump", true));
    } else if (al_equal(a, "--strict-binding")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "strict-binding", true));
    } else if (al_equal(a, "--image")) {
      if (((rem === null) || al_truthy((cfg.get("image") ?? null)))) {
        return cons(null, "expected one --image <exe>");
      } else {
        return xavParseArgsLoop(tail(rem), mapPut(cfg, "image", head(rem)));
      }
    } else if (al_equal(a, "--x64-edge-table")) {
      return xavParseArgsLoop(rem, mapPut(cfg, "x64-edge-table", true));
    } else {
      return cons(null, ("unknown argument: " + a));
    }
  }
}

/** Clean up the scratch directory, print timed PASS/FAIL summary, and return exit code 0 or 1. */
/** @param {boolean} okP @param {string} msg @caps (!io !fs-ro !exec) @returns {bigint} */
function xavFinish(td, t0, okP, msg) {
  const _rm = xavRmRf(td);
  const ms = xavMsSince(t0);
  if (al_truthy(okP)) {
    print(("IR-VERIFY PASS (" + al_str(ms) + " ms): " + msg));
    return 0n;
  } else {
    xavWriteStderr(("IR-VERIFY FAIL (" + al_str(ms) + " ms): " + msg + "\n"));
    return 1n;
  }
}

/** Lowercase name of the symbol `x`, or nil. */
/** @returns {(string | null)} */
function xavSymName(x) {
  if (symbolp(x)) {
    return stringDowncase(al_str(x));
  } else {
    return null;
  }
}

/** Explicit-stack collector for module names defined and imported across nested `(module ...)` forms. */
// local
/** @param {ReadonlyMap<string, boolean>} dm @param {readonly unknown[]} im @returns {[ReadonlyMap<string, boolean>, readonly unknown[]]} */
function xavModNamesStk(fs, stk, dm, im) {
  if ((!pairp(fs))) {
    if ((stk === null)) {
      return cons(dm, im);
    } else {
      return xavModNamesStk(head(stk), tail(stk), dm, im);
    }
  } else {
    const f = head(fs);
    const rem = tail(fs);
    const h = (pairp(f) ? xavSymName(head(f)) : null);
    const nm = ((stringp(h) && pairp(tail(f))) ? xavSymName(nth(1n, f)) : null);
    if ((al_equal(h, "import") && stringp(nm))) {
      return xavModNamesStk(rem, stk, dm, cons(nm, im));
    } else if ((al_equal(h, "module") && stringp(nm))) {
      return xavModNamesStk(tail(tail(f)), (pairp(rem) ? cons(rem, stk) : stk), mapPut(dm, nm, true), im);
    } else {
      return xavModNamesStk(rem, stk, dm, im);
    }
  }
}

/** Module names the forms `fs` define and import, as (defined-set . imported-list). */
/** @param {ReadonlyMap<string, boolean>} dm @param {readonly unknown[]} im @returns {[ReadonlyMap<string, boolean>, readonly unknown[]]} */
function xavModNames(fs, dm, im) {
  return xavModNamesStk(fs, null, dm, im);
}

/** True when some name of `im` is missing from defined-module set `dm`. */
/** @param {ReadonlyMap<string, boolean>} dm @returns {boolean} */
function xavNamesMissingP(im, dm) {
  if ((im === null)) {
    return null;
  } else if (dm.has(head(im))) {
    return xavNamesMissingP(tail(im), dm);
  } else {
    return true;
  }
}

/**
 * True when the source file `lp` reads and parses and imports a module that it does not define itself (modules
 * defined in the same file are resolved by the compiler, so such a file is verified as is).
 */
/** @param {string} lp @caps (!fs-ro !try) @returns {boolean} */
function xavFileImportsP(lp) {
  const rf = xaTry(
    (() => {
      return readFile(lp);
    })
  );
  return (
    vecp(rf)
      ? (
        al_eq(al_at(rf, 0n), sym("ok"))
          ? (() => {
            const pr = xaTry(
              (() => {
                return parseLisp(al_at(rf, 1n));
              })
            );
            return (
              vecp(pr)
                ? (
                  al_eq(al_at(pr, 0n), sym("ok"))
                    ? (() => {
                      const r = xavModNames(al_at(pr, 1n), new Map(), null);
                      return xavNamesMissingP(tail(r), head(r));
                    })()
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

/**
 * Executable `alien` CLI beside the compiler `comp`, else beside this verifier, else nil (never a CWD-relative
 * binary, like every other default helper of this tool).
 */
/** @param {string} comp @caps (!fs-ro !exec !try) @returns {(string | null)} */
function xavSiblingCli(comp) {
  const i = xavLastSlash(comp, al_wrap((al_len(comp) - 1n)));
  const p1 = ((i > 0n) ? (al_sub(comp, 0n, i) + "/alien") : ((i === 0n) ? "/alien" : ""));
  const p2 = xavDefaultPath(xavSelfDir(), "alien");
  if (((al_len(p1) > 0n) && al_truthy(xavExecutableP(p1)))) {
    return p1;
  } else if (((al_len(p2) > 0n) && al_truthy(xavExecutableP(p2)))) {
    return p2;
  } else {
    return null;
  }
}

/**
 * Library directory for flattening imports: --lib-dir, else the `lib` directory beside this verifier's directory (the
 * repository's lib/ for build/alien-ir-verify) when it exists, else nil (modules beside the source only).
 */
/** @param {XaiCfgMap} cfg @caps (!fs-ro !exec !try) @returns {(string | null)} */
function xavLibDir(cfg) {
  if ((!((cfg.get("lib-dir") ?? null) === null))) {
    return (cfg.get("lib-dir") ?? null);
  } else {
    const sd = xavSelfDir();
    const i = ((sd === null) ? -1n : xavLastSlash(sd, al_wrap((al_len(sd) - 1n))));
    const p = ((i > 0n) ? (al_sub(sd, 0n, i) + "/lib") : "");
    const sr = (
      (al_len(p) > 0n)
        ? xaTry(
          (() => {
            return sysStat(p);
          })
        )
        : null
    );
    const st = ((vecp(sr) && al_eq(al_at(sr, 0n), sym("ok"))) ? al_at(sr, 1n) : null);
    if (((!(st === null)) && al_truthy(nth(3n, st)))) {
      return p;
    } else {
      return null;
    }
  }
}

/**
 * The configuration the --file dump steps use. The compiler resolves no module paths, so a source that imports a
 * module it does not define is first flattened to one file by the `alien` CLI (`--expand-macros`, modules beside the
 * source, then the library directory) under `td`; "file" then names that copy and "file-label" the original. Returns
 * (ok . cfg-or-msg).
 */
/** @param {XaiCfgMap} cfg @param {string} td @caps (!fs-ro !exec !try) @returns {[boolean, unknown]} */
function xavResolveFileCfg(cfg, td) {
  const lp = (cfg.get("file") ?? null);
  if (((lp === null) || (!al_truthy(xavFileExistsP(lp))) || (!al_truthy(xavFileImportsP(lp))))) {
    return cons(true, cfg);
  } else {
    const cli = xavSiblingCli((cfg.get("compiler") ?? null));
    const ld = xavLibDir(cfg);
    const out = xavPathJoin(td, "flat_src.aln");
    if ((cli === null)) {
      return cons(
        null,
        (lp + " imports modules, but no alien CLI was found next to the compiler or this verifier")
      );
    } else {
      const [ok, msg] = xavRunCmd(
  append(
    [cli, "--compiler", (cfg.get("compiler") ?? null)],
    ((ld === null) ? null : ["--lib-dir", ld]),
    ["--file", lp, "--expand-macros", "--out", out]
  ),
  ("flatten imports of " + lp)
);
      if (al_truthy(ok)) {
        return cons(true, mapPut(mapPut(cfg, "file", out), "file-label", lp));
      } else {
        return cons(null, ((ld === null) ? (msg + " (pass --lib-dir <dir> for library modules)") : msg));
      }
    }
  }
}

/** The --file path to report: the original source when its flattened copy is the one verified. */
/** @param {XaiCfgMap} cfg @returns {string} */
function xavFileLabel(cfg) {
  if (((cfg.get("file-label") ?? null) === null)) {
    return (cfg.get("file") ?? null);
  } else {
    return (cfg.get("file-label") ?? null);
  }
}

/** Verify a source file's AIR-H, AIR-L, and MIR in both baseline and shaken -O2 builds. */
/** @param {XaiCfgMap} cfg @param {string} td @caps (!io !fs-ro !exec !try) @returns {bigint} */
function xavRunFileMode(cfg, td, t0) {
  const comp = (cfg.get("compiler") ?? null);
  const lp = (cfg.get("file") ?? null);
  const lbl = xavFileLabel(cfg);
  if ((!al_truthy(xavFileExistsP(lp)))) {
    return xavFinish(td, t0, null, ("source file not found: " + lp));
  } else {
    const rtTbls = xavMakeRtTablesOpts((cfg.get("strict-unpriv") ?? null));
    const [ok1, m1, af1, mf1, mi1] = xavVerifyLispAirRt(comp, lp, td, "file_air", null, rtTbls);
    if ((ok1 === null)) {
      return xavFinish(td, t0, null, (lbl + " (AIR): " + m1));
    } else {
      const [ok2, m2, af2, mf2, mi2] = xavVerifyLispAirRt(comp, lp, td, "file_m4b", true, rtTbls);
      if ((ok2 === null)) {
        return xavFinish(td, t0, null, (lbl + " (AIR m4b): " + m2));
      } else {
        const [ok3, m3, af3, mf3, mi3] = xavVerifyLispAirO2Rt(comp, lp, td, "file_air_o2", rtTbls);
        if ((ok3 === null)) {
          return xavFinish(td, t0, null, (lbl + " (AIR -O2): " + m3));
        } else {
          const [ok4, m4, af4, mf4, mi4] = xavVerifyLispAirM4bO2Rt(comp, lp, td, "file_air_m4b_o2", rtTbls);
          if ((ok4 === null)) {
            return xavFinish(td, t0, null, (lbl + " (AIR m4b -O2): " + m4));
          } else {
            return xavFinish(td, t0, true, ("file=" + lbl + " air(air_fns=" + al_str(af1) + ",mir_fns=" + al_str(mf1) + ",mir_insts=" + al_str(mi1) + ")" + " air-m4b(air_fns=" + al_str(af2) + ",mir_fns=" + al_str(mf2) + ",mir_insts=" + al_str(mi2) + ")" + " air-o2(air_fns=" + al_str(af3) + ",mir_fns=" + al_str(mf3) + ",mir_insts=" + al_str(mi3) + ")" + " air-m4b-o2(air_fns=" + al_str(af4) + ",mir_fns=" + al_str(mf4) + ",mir_insts=" + al_str(mi4) + ")"));
          }
        }
      }
    }
  }
}

/** Source-file mode for the selected --arch, after imports are resolved (xav-resolve-file-cfg). */
/** @param {XaiCfgMap} cfg @param {string} td @caps (!io !fs-ro !exec !try) @returns {bigint} */
function xavRunFileModes(cfg, td, t0) {
  const rc = xavResolveFileCfg(cfg, td);
  if ((!al_truthy(head(rc)))) {
    return xavFinish(td, t0, null, tail(rc));
  } else if (al_equal((cfg.get("arch") ?? null), "aarch64")) {
    return xavA64RunFileMode(tail(rc), td, t0);
  } else {
    return xavRunFileMode(tail(rc), td, t0);
  }
}

/**
 * Split one --ct-check value into specs: a comma at bracket depth 0 starts a new spec only when the next segment
 * names a function ("fn:..."), so "f:0s,1s" stays one spec and "f:0s,1s,g:0x" yields two.
 */
// local
/** @param {string} s @returns {XaiStrList} */
function xavCtSplitSpecs(s) {
  return xavCtMergeSegs(xavCtSegs(s, 0n, 0n, 0n, null), null);
}

/** Depth-0 comma segments of s from i (start = current segment start). */
// local
/** @param {string} s @param {bigint} i @param {bigint} start @param {bigint} depth @param {XaiStrList} acc @returns {XaiStrList} */
function xavCtSegs(s, i, start, depth, acc) {
  if ((i >= al_len(s))) {
    return reverse(cons(al_sub(s, start, i), acc));
  } else if ((al_at(s, i) === 91n)) {
    return xavCtSegs(s, al_wrap((i + 1n)), start, al_wrap((depth + 1n)), acc);
  } else if ((al_at(s, i) === 93n)) {
    return xavCtSegs(s, al_wrap((i + 1n)), start, al_wrap((depth - 1n)), acc);
  } else if (((al_at(s, i) === 44n) && (depth === 0n))) {
    return xavCtSegs(s, al_wrap((i + 1n)), al_wrap((i + 1n)), depth, cons(al_sub(s, start, i), acc));
  } else {
    return xavCtSegs(s, al_wrap((i + 1n)), start, depth, acc);
  }
}

/** Rejoin segments: a segment with ':' opens a spec, any other segment continues the open spec's index list. */
// local
/** @param {XaiStrList} segs @param {XaiStrList} acc @returns {XaiStrList} */
function xavCtMergeSegs(segs, acc) {
  if ((segs === null)) {
    return reverse(acc);
  } else if (((acc === null) || (stringFind(head(segs), ":", 0n) >= 0n))) {
    return xavCtMergeSegs(tail(segs), cons(head(segs), acc));
  } else {
    return xavCtMergeSegs(tail(segs), cons((head(acc) + "," + head(segs)), tail(acc)));
  }
}

/** Name defined by a trimmed source line "(def name ..." / "(def- name ..." (non-generic headers), else nil. */
// local
/** @param {string} ln */
function xavCtDefName(ln) {
  const k = (al_truthy(xavStrStartsWithP(ln, "(def ")) ? 5n : (al_truthy(xavStrStartsWithP(ln, "(def- ")) ? 6n : -1n));
  if (((k < 0n) || (k >= al_len(ln)) || (al_at(ln, k) === 40n))) {
    return null;
  } else {
    const e = xavCtTokEnd(ln, k);
    if ((e > k)) {
      return al_sub(ln, k, e);
    } else {
      return null;
    }
  }
}

/** End of the symbol token of s starting at i (stops at whitespace or a paren). */
// local
/** @param {string} s @param {bigint} i @returns {bigint} */
function xavCtTokEnd(s, i) {
  if (((i >= al_len(s)) ||
    al_truthy(xavIsWs(al_at(s, i))) ||
    (al_at(s, i) === 40n) ||
    (al_at(s, i) === 41n))) {
    return i;
  } else {
    return xavCtTokEnd(s, al_wrap((i + 1n)));
  }
}

/**
 * Scan source lines for ';; ct-check: <indices>' and ';; ct-declassify' docblock lines and attach them to the def that
 * follows: (values specs declassified-names orphan-line). An annotation whose docblock does not end at a
 * "(def name" / "(def- name" header is an orphan (orphan-line = its 1-based line, else 0), so it fails closed; an
 * empty or duplicate ';; ct-check:' line returns -line. ';; ct-declassify' must match exactly; at = newest annotation line.
 */
// local
/** @param {XaiStrList} lines @param {bigint} no @param {bigint} at @param {string} pend @param {boolean} dc @param {XaiStrList} specs @param {XaiStrList} decl @param {bigint} orph */
function xavCtAnnots(lines, no, at, pend, dc, specs, decl, orph) {
  const openP = (al_truthy(dc) ? dc : al_bool((al_len(pend) > 0n)));
  if ((lines === null)) {
    return [reverse(specs), decl, (((orph === 0n) && al_truthy(openP)) ? at : orph)];
  } else {
    const ln = xavTrim(head(lines));
    const n1 = al_wrap((no + 1n));
    if (al_truthy(xavStrStartsWithP(ln, ";; ct-check:"))) {
      const p = xavTrim(al_sub(ln, 12n, al_len(ln)));
      if (((al_len(p) === 0n) || (al_len(pend) > 0n))) {
        return [null, null, al_wrap((0n - n1))];
      } else {
        return xavCtAnnots(tail(lines), n1, n1, p, dc, specs, decl, orph);
      }
    } else if (al_equal(ln, ";; ct-declassify")) {
      return xavCtAnnots(tail(lines), n1, n1, pend, true, specs, decl, orph);
    } else if (al_truthy(xavStrStartsWithP(ln, ";"))) {
      return xavCtAnnots(tail(lines), n1, at, pend, dc, specs, decl, orph);
    } else {
      const nm = xavCtDefName(ln);
      return xavCtAnnots(tail(lines), n1, 0n, "", null, ((stringp(nm) && (al_len(pend) > 0n)) ? cons((nm + ":" + pend), specs) : specs), ((stringp(nm) && al_truthy(dc)) ? cons(nm, decl) : decl), (((orph === 0n) && (nm === null) && al_truthy(openP)) ? at : orph));
    }
  }
}

/** Add the --ct-check-all source annotations of --file to the spec and declassify lists: (pair ok-p cfg-or-error). */
// local
/** @param {XaiCfgMap} cfg @caps (!fs-ro !try) @returns {[boolean, unknown]} */
function xavCtAddAnnots(cfg) {
  const f = (cfg.get("file") ?? null);
  if ((!(al_truthy((cfg.get("ct-all") ?? null))))) {
    return cons(true, cfg);
  } else if (((f === null) || (!al_truthy(xavFileExistsP(f))))) {
    return cons(null, "--ct-check-all requires an existing --file <aln>");
  } else {
    const rf = xaTry(
      (() => {
        return readFile(f);
      })
    );
    if ((!(vecp(rf) && al_eq(al_at(rf, 0n), sym("ok"))))) {
      return cons(null, ("--ct-check-all: cannot read " + f + ": " + al_str((vecp(rf) ? al_at(rf, 1n) : rf))));
    } else {
      const [specs, decl, orph] = xavCtAnnots(xavSplitLines(al_at(rf, 1n)), 0n, 0n, "", null, null, null, 0n);
      if ((orph < 0n)) {
        return cons(
          null,
          ("--ct-check-all: " + f + ":" + al_str(al_wrap((0n - orph))) + ": empty ';; ct-check:' annotation or a second " + "';; ct-check:' line in the same docblock (put every spec on one line: ';; ct-check: 0s,1s')")
        );
      } else if ((orph > 0n)) {
        return cons(
          null,
          ("--ct-check-all: " + f + ":" + al_str(orph) + ": ct-check / ct-declassify annotation is not attached to a " + "(def name ...) or (def- name ...) header (the docblock must end directly above it)")
        );
      } else if ((specs === null)) {
        return cons(null, ("--ct-check-all: no ';; ct-check: <i,j,...>' docblock annotations in " + f));
      } else {
        return cons(
          true,
          mapPut(mapPut(cfg, "ct-specs", xavAppendFast((cfg.get("ct-specs") ?? null), specs)), "ct-declass", xavAppendFast(decl, (cfg.get("ct-declass") ?? null)))
        );
      }
    }
  }
}

/** Final CI verdict line over all reports: "CT-CHECK SUMMARY PASS|FAIL: ..." naming the ISA, -O levels and CT levels. */
// local
/** @param {[bigint, bigint]} r @param {string} isa @param {string} opts @param {string} lvl @caps !io @returns {bigint} */
function xavCtSummary(r, isa, opts, lvl) {
  const n = al_wrap((r[0] + r[1]));
  const lv = (al_equal(lvl, "a") ? "Level A AIR-L" : (al_equal(lvl, "b") ? "Level B post-RA MIR" : "Level A AIR-L + Level B post-RA MIR"));
  print(("CT-CHECK SUMMARY " + ((r[1] === 0n) ? "PASS" : "FAIL") + ": " + al_str(r[0]) + " of " + al_str(n) + " checks passed, " + al_str(r[1]) + " failed (isa=" + isa + ", " + opts + ", " + lv + ")"));
  if ((r[1] === 0n)) {
    return 0n;
  } else {
    return 1n;
  }
}

/**
 * Constant-time taint mode: check every --ct-check spec (and --ct-check-all annotation) against --air-file, or against
 * the -O1 and -O2 dumps of --file produced by the compiler; prints a summary and exits 0 only when every check passes.
 */
/** @param {XaiCfgMap} cfg0 @caps (!io !fs-ro !exec !try) @returns {bigint} */
function xavRunCtMode(cfg0, t0) {
  const ar = xavCtAddAnnots(cfg0);
  if ((head(ar) === null)) {
    return xavErr(tail(ar));
  } else {
    const cfg = tail(ar);
    const specs = (cfg.get("ct-specs") ?? null);
    const lvl = (cfg.get("ct-level") ?? null);
    const dc = (cfg.get("ct-declass") ?? null);
    const isa = (al_equal((cfg.get("arch") ?? null), "aarch64") ? "aarch64" : "x86-64");
    if ((!((cfg.get("air-file") ?? null) === null))) {
      return xavCtSummary(xcbRunDump((cfg.get("air-file") ?? null), specs, "dump", lvl, dc, xavMakeRtTables()), "from dump", "dump", lvl);
    } else if (((cfg.get("file") ?? null) === null)) {
      return xavErr("--ct-check requires --file <aln> or --air-file <dump>");
    } else if ((!(al_truthy(xavFileExistsP((cfg.get("file") ?? null)))))) {
      return xavErr(("source file not found: " + (cfg.get("file") ?? null)));
    } else if ((!(al_truthy(xavFileExistsP((cfg.get("compiler") ?? null)))))) {
      return xavErr(("compiler not found: " + (cfg.get("compiler") ?? null)));
    } else {
      const tdRes = xavMktempDir();
      if ((head(tdRes) === null)) {
        return xavErr(tail(tdRes));
      } else {
        const rc = xavResolveFileCfg(cfg, tail(tdRes));
        const r = (
          al_truthy(head(rc))
            ? xcbRunFile(
              (cfg.get("compiler") ?? null),
              (tail(rc).get("file") ?? null),
              tail(tdRes),
              specs,
              lvl,
              dc,
              al_equal(isa, "aarch64")
            )
            : null
        );
        xavRmRf(tail(tdRes));
        if (al_truthy(head(rc))) {
          return xavCtSummary(r, isa, "-O1 and -O2", lvl);
        } else {
          return xavErr(tail(rc));
        }
      }
    }
  }
}

/** Dispatch binary binding before the dump-only and CT modes so it cannot accidentally report their PASS. */
// local
/** @param {XaiCfgMap} cfg @caps (!io !fs !exec !try) @returns {bigint} */
function xavRunElfMirMode(cfg, t0) {
  const elf = (cfg.get("elf-mir") ?? null);
  const mir = (cfg.get("air-file") ?? null);
  const comp = (cfg.get("compiler") ?? null);
  if (((mir === null) ||
    (!(al_equal((cfg.get("arch") ?? null), "x86-64"))) ||
    al_truthy((cfg.get("file") ?? null)) ||
    al_truthy((cfg.get("check-encoder") ?? null)) ||
    al_truthy((cfg.get("self-test") ?? null)) ||
    al_truthy((cfg.get("ct-leaf") ?? null)) ||
    al_truthy((cfg.get("ct-leaf-hex") ?? null)) ||
    al_truthy((cfg.get("ct-specs") ?? null)) ||
    al_truthy((cfg.get("ct-all") ?? null)))) {
    return xavErr("--verify-elf-mir requires --air-file <x86-64 MIR dump> and no other verifier mode");
  } else if ((!al_truthy(xavFileExistsP(elf)))) {
    return xavErr(("ELF file not found: " + elf));
  } else if ((!al_truthy(xavFileExistsP(mir)))) {
    return xavErr(("MIR dump not found: " + mir));
  } else if ((!al_truthy(xavExecutableP(comp)))) {
    return xavErr(("encoder compiler not executable: " + comp));
  } else {
    const td = xavMktempDir();
    if ((!al_truthy(head(td)))) {
      return xavErr(tail(td));
    } else {
      const err = xavElfBindFiles(elf, mir, comp, tail(td));
      return xavFinish(tail(td), t0, al_equal(err, ""), (al_equal(err, "") ? "packed ELF text and jump-table bytes match verified MIR" : err));
    }
  }
}

/**
 * `--x64-edge-table`: print the x86-64 lowering edge table and every runtime name it accounts for as S-expressions
 * (read by tests/compiler/w13_x64_edge_table_test.aln), passing only when every row is well formed; with
 * `--image <exe>` also print the linked-image layout (xav-elf-image-layout) and require a supported one.
 */
// local
/** @param {XaiCfgMap} cfg @caps (!io !fs-ro !exec !try) @returns {bigint} */
function xavRunX64EdgeTableMode(cfg, t0) {
  const rows = xavX64LowerEdges();
  const err0 = xavX64LowerEdgesErr(rows);
  const img = (cfg.get("image") ?? null);
  const uerr = ((al_equal(err0, "") && (img === null)) ? xavFpreDecoderUnitTests() : "");
  const imgRf = (
    ((img === null) || (!al_truthy(xavFileExistsP(img))))
      ? null
      : xaTry(
        (() => {
          return readFile(img);
        })
      )
  );
  const lay = (
    (vecp(imgRf) && al_eq(al_at(imgRf, 0n), sym("ok")))
      ? xavElfImageLayout(al_at(imgRf, 1n))
      : null
  );
  const err = ((!(al_equal(err0, ""))) ? err0 : ((!(al_equal(uerr, ""))) ? uerr : (((!(img === null)) && ((lay === null) || (al_at(lay, 0n) === 0n))) ? ("unsupported linked image layout: " + img) : "")));
  print(
    formatSexp(
      [
        sym("x64-lower-edges"),
        cons(sym("rows"), rows),
        cons(sym("names"), xavX64LowerEdgeNames(rows, null))
      ]
    )
  );
  if ((lay === null)) {
    null;
  } else {
    print(
      formatSexp(
        [
          sym("image-layout"),
          al_at(lay, 0n),
          al_at(lay, 1n),
          al_at(lay, 2n),
          al_at(lay, 3n),
          al_at(lay, 4n)
        ]
      )
    );
  }
  return xavFinish(null, t0, al_equal(err, ""), (al_equal(err, "") ? ("x64-edge-table rows=" + al_str(xavListLen(rows))) : err));
}

/** `--air-file <dump> --image <exe>`: verify a linked x86-64 ELF against its `(rt-air-v1 ...)` MIR dump. */
// local
/** @param {XaiCfgMap} cfg @caps (!io !fs !exec !try) @returns {bigint} */
function xavRunImageMode(cfg, t0) {
  const img = (cfg.get("image") ?? null);
  const ap = (cfg.get("air-file") ?? null);
  const comp = (cfg.get("compiler") ?? null);
  if ((ap === null)) {
    return xavErr("--image requires --air-file <dump> or --x64-edge-table");
  } else if ((!al_truthy(xavFileExistsP(img)))) {
    return xavErr(("ELF image not found: " + img));
  } else if ((!al_truthy(xavFileExistsP(ap)))) {
    return xavErr(("MIR dump not found: " + ap));
  } else if ((!al_truthy(xavExecutableP(comp)))) {
    return xavErr(("encoder compiler not executable: " + comp));
  } else {
    const td = xavMktempDir();
    if ((!al_truthy(head(td)))) {
      return xavErr(tail(td));
    } else {
      const err = xavFpreVerifyImageFiles(img, ap, comp, tail(td));
      return xavFinish(tail(td), t0, al_equal(err, ""), (al_equal(err, "") ? ("linked image verified: " + img) : err));
    }
  }
}

/** Decode a dump root form once into `(isa . kind)` (`("x86-64" . "mir")`, `("aarch64" . "mir")`, `("any" . "air")`), or nil. */
/** @returns {([string, string] | null)} */
function xavDumpRootIsaKind(form) {
  if ((!pairp(form))) {
    return null;
  } else {
    const id = xavAirId(head(form));
    if ((al_equal(id, "xa-air-mir-dump") || al_equal(id, "xa-air-mir-dump-v2"))) {
      return cons("x86-64", "mir");
    } else if ((al_equal(id, "xa-air-a64-mir-dump-v2") || al_equal(id, "xa-air-a64-mir-dump"))) {
      return cons("aarch64", "mir");
    } else if (al_equal(id, "air-module")) {
      return cons("any", "air");
    } else {
      return null;
    }
  }
}

/** Verify one parsed dump form with format-preserving `(isa, kind)` binding when `req-arch` is non-nil (`fs-target-p` enforces MIR root). */
/** @param {readonly unknown[]} rtTbls @param {boolean} fsTargetP @returns {[boolean, string, bigint, bigint, bigint]} */
function xavVerifyDumpFormBoundRt(form, rtTbls, reqArch, fsTargetP) {
  const rk = xavDumpRootIsaKind(form);
  if (((!(reqArch === null)) &&
    al_truthy(fsTargetP) &&
    ((rk === null) || (!(al_equal(tail(rk), "mir")))))) {
    return [null, ("freestanding target " + al_str(reqArch) + " requires a MIR dump (got " + ((rk === null) ? (pairp(form) ? al_str(head(form)) : "non-list") : tail(rk)) + ")"), 0n, 0n, 0n];
  } else if (((!(reqArch === null)) &&
    (!(rk === null)) &&
    (!(al_equal(head(rk), "any"))) &&
    (!(al_equal(head(rk), reqArch))))) {
    return [null, ("dump root ISA " + head(rk) + " does not match requested target/arch " + al_str(reqArch)), 0n, 0n, 0n];
  } else if (((!(reqArch === null)) &&
    al_truthy(fsTargetP) &&
    (!(rk === null)) &&
    al_equal(tail(rk), "mir") &&
    (xavListLen(form) >= 5n) &&
    (nth(4n, form) === null))) {
    return [null, ("freestanding target " + al_str(reqArch) + " requires MIR functions in dump"), 0n, 0n, 0n];
  } else if (((!(rk === null)) && al_equal(head(rk), "aarch64"))) {
    return xavA64VerifyFormRt(form, rtTbls);
  } else {
    return xavVerifyAirFormRt(form, rtTbls);
  }
}

/** Read, parse once, and verify an `--air-file` dump with optional explicit ISA / freestanding MIR-root binding. */
/** @param {string} airPath @param {readonly unknown[]} rtTbls @param {boolean} fsTargetP @caps (!fs-ro !try) @returns {[boolean, string, bigint, bigint, bigint]} */
function xavVerifyAirFileBoundRt(airPath, rtTbls, reqArch, fsTargetP) {
  if ((!al_truthy(xavFileExistsP(airPath)))) {
    return [null, ("AIR file not found: " + airPath), 0n, 0n, 0n];
  } else {
    const rf = xaTry(
      (() => {
        return readFile(airPath);
      })
    );
    if ((!(vecp(rf) && al_eq(al_at(rf, 0n), sym("ok"))))) {
      return [null, ("AIR read error in " + airPath + ": " + al_str(al_at(rf, 1n))), 0n, 0n, 0n];
    } else {
      const pr = tryParseLisp(al_at(rf, 1n));
      if ((!(vecp(pr) && al_eq(al_at(pr, 0n), sym("ok"))))) {
        return [null, ("AIR parse error in " + airPath + ": " + al_str(al_at(pr, 1n))), 0n, 0n, 0n];
      } else {
        const forms = al_at(pr, 1n);
        if ((forms === null)) {
          return [null, ("empty AIR file: " + airPath), 0n, 0n, 0n];
        } else if ((!(tail(forms) === null))) {
          return [null, ("unexpected top-level forms after the AIR dump in " + airPath), 0n, 0n, 0n];
        } else {
          return xavVerifyDumpFormBoundRt(head(forms), rtTbls, reqArch, fsTargetP);
        }
      }
    }
  }
}

/** Build a D-deep nested `(module mN ...)` form in O(1) stack for `xav-mod-names` regression testing. */
// local
/** @param {bigint} n @param {unknown} inner @returns {unknown} */
function xavNestModForm(n, inner) {
  if ((n <= 0n)) {
    return inner;
  } else {
    return xavNestModForm(al_wrap((n - 1n)), [sym("module"), stringToSymbol(("m" + al_str(n))), inner]);
  }
}

/** Verify explicit-stack O(N) `xav-mod-names` on 2000-deep nested modules and missing-import detection. */
// local
/** @returns {boolean} */
function xavCliHardeningOkP() {
  const fOk = [xavNestModForm(2000n, [sym("import"), sym("m1")])];
  const rOk = xavModNames(fOk, new Map(), null);
  const fMiss = [xavNestModForm(2000n, [sym("import"), sym("ext_mod")])];
  const rMiss = xavModNames(fMiss, new Map(), null);
  return (
    (!(al_truthy(xavNamesMissingP(tail(rOk), head(rOk)))))
      ? xavNamesMissingP(tail(rMiss), head(rMiss))
      : null
  );
}

/** Exported CLI entrypoint dispatching dump, binary binding, source and self-test modes. */
/** @caps (!io !fs !exec !actors !try) */
function xaCliMain() {
  const t0 = sysTimeNs();
  const pres = xavParseArgsLoop(tail(sysArgv()), xavDefaultCfg());
  if ((head(pres) === null)) {
    return xavErr(tail(pres));
  } else {
    const cfg = xavFillDefaults(tail(pres));
    if (al_truthy((cfg.get("help") ?? null))) {
      return xavPrintHelp();
    } else if ((al_truthy((cfg.get("x64-edge-table") ?? null)) &&
      (al_truthy((cfg.get("air-file") ?? null)) ||
        al_truthy((cfg.get("elf-mir") ?? null)) ||
        al_truthy((cfg.get("file") ?? null))))) {
      return xavErr("--x64-edge-table cannot verify a MIR dump or Alien source");
    } else if (al_truthy((cfg.get("x64-edge-table") ?? null))) {
      return xavRunX64EdgeTableMode(cfg, t0);
    } else if (al_truthy((cfg.get("image") ?? null))) {
      return xavRunImageMode(cfg, t0);
    } else if (al_truthy((cfg.get("elf-mir") ?? null))) {
      return xavRunElfMirMode(cfg, t0);
    } else if ((!((cfg.get("ct-leaf") ?? null) === null))) {
      if ((!(al_truthy(xavFileExistsP((cfg.get("ct-leaf") ?? null)))))) {
        return xavErr(("ELF file not found: " + (cfg.get("ct-leaf") ?? null)));
      } else {
        return xavFinish(null, t0, xclRunElf((cfg.get("ct-leaf") ?? null), (cfg.get("leaves") ?? null)), ("ct-leaf " + (cfg.get("ct-leaf") ?? null)));
      }
    } else if ((!((cfg.get("ct-leaf-hex") ?? null) === null))) {
      return xavFinish(null, t0, xclRunHex(
        (cfg.get("ct-leaf-hex") ?? null),
        (cfg.get("arch") ?? null),
        (((cfg.get("leaves") ?? null) === null) ? null : head((cfg.get("leaves") ?? null)))
      ), "ct-leaf-hex");
    } else if ((al_truthy((cfg.get("ct-all") ?? null)) || (!((cfg.get("ct-specs") ?? null) === null)))) {
      return xavRunCtMode(cfg, t0);
    } else if ((!((cfg.get("air-file") ?? null) === null))) {
      const ap = (cfg.get("air-file") ?? null);
      const rt0 = xavMakeRtTablesOpts((cfg.get("strict-unpriv") ?? null));
      const rt1 = (al_truthy((cfg.get("allow-priv-isa") ?? null)) ? xavRtWithAllowPrivIsa(rt0) : rt0);
      const rt2 = (al_truthy((cfg.get("legacy-dump") ?? null)) ? xavA64CspLegacyTbls(rt1) : rt1);
      const rtTbls = (al_truthy((cfg.get("strict-binding") ?? null)) ? xavA64CspStrictTbls(rt2) : rt2);
      const reqArch = (al_truthy((cfg.get("arch-explicit") ?? null)) ? (cfg.get("arch") ?? null) : null);
      const fsP = al_bool((!((cfg.get("fs-target") ?? null) === null)));
      const [ok, msg, af, mf, mi] = xavVerifyAirFileBoundRt(ap, rtTbls, reqArch, fsP);
      if (al_truthy(ok)) {
        return xavFinish(null, t0, true, ("air-file=" + ap + " air_fns=" + al_str(af) + " mir_fns=" + al_str(mf) + " mir_insts=" + al_str(mi)));
      } else {
        return xavFinish(null, t0, null, (ap + ": " + msg));
      }
    } else if ((al_truthy((cfg.get("self-test") ?? null)) ||
      al_truthy((cfg.get("check-encoder") ?? null)) ||
      (!((cfg.get("file") ?? null) === null)))) {
      const comp = (cfg.get("compiler") ?? null);
      if ((!al_truthy(xavFileExistsP(comp)))) {
        return xavErr(("compiler not found: " + comp));
      } else {
        const tdRes = xavMktempDir();
        if ((head(tdRes) === null)) {
          return xavErr(tail(tdRes));
        } else {
          const td = tail(tdRes);
          if (al_truthy((cfg.get("self-test") ?? null))) {
            if ((!al_truthy(xavCliHardeningOkP()))) {
              return xavFinish(td, t0, null, "xav-mod-names deep module regression check failed");
            } else {
              const [ok, msg] = xavRunSelfTest(comp, td, (cfg.get("verbose") ?? null), (cfg.get("jobs") ?? null));
              return xavFinish(td, t0, ok, msg);
            }
          } else if (al_truthy((cfg.get("check-encoder") ?? null))) {
            const [ok, msg] = xavRunCheckEncoder(comp, td);
            return xavFinish(td, t0, ok, msg);
          } else {
            return xavRunFileModes(cfg, td, t0);
          }
        }
      }
    } else {
      xavPrintHelp();
      return 1n;
    }
  }
}

