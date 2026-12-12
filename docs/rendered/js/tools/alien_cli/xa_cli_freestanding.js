// [Alien pure view (js) | 41 fns, 0 structs | 18 effectful]
// effects: sys-exec=3
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Consume a repeatable non-empty string flag (--quoted-def, --source), rejecting control chars. */
/** @param {string} flag @param {XacStrlist} rest @param {XacOpts} opts @param {string} key @returns {XacResult<unknown>} */
function xacTakeRepStr(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    const val = head(rest);
    if (((al_len(val) === 0n) || al_truthy(xacHasBadPathCtrlP(val)))) {
      return cons(null, ("invalid " + flag + " value (empty or contains control characters)"));
    } else {
      return xacParseArgsLoop(tail(rest), mapPut(opts, key, cons(val, al_map_get_or(opts, key, null))));
    }
  }
}

/** Print freestanding Typed Alien-S compilation and --lean --alien-s passthrough CLI flags. */
/** @caps !io @returns {bigint} */
function xacPrintHelpFreestanding() {
  print("");
  print("Freestanding Typed Alien-S (--target x86-64-none / aarch64-none) & --lean --alien-s:");
  print("  --alien-s                 Explicit Typed Alien-S mode (implied on *-none; selects Alien-S in --lean)");
  print("  --quoted-def <d1,d2,...>  Extract Typed Alien-S forms from 0-arg quoted defs in --file (repeatable)");
  print("  --out-bin <path>          Emit flat position-independent machine code bytes");
  print("  --emit-symmap <path>      Emit deterministic symbol/layout/reloc/SHA-256 manifest (.json for JSON)");
  print("  --emit-mir <path>         Emit canonical post-RA MIR dump");
  print("  --base-addr <addr>        Page-aligned virtual load address for --out-elf (decimal or 0x-hex)");
  print("  --phys-addr <addr>        Page-aligned physical load address for --out-elf (required for high-half VA)");
  print("  --entry <leaf>            Entry leaf name for --out-elf e_entry (default: first leaf)");
  print("  --section <name>          Executable section name for --out-obj (default: .text)");
  print("  --sym-prefix <pfx>        Optional symbol prefix for emitted ELF/C/symmap leaf names");
  print("  --leaf-align <1|4|16|32|64> Per-leaf alignment in bytes (default: 32; 1 rejected on aarch64-none)");
  print("  --trap-mode <inline|extern|sym:NAME> Bounds-trap lowering (default: inline; extern/sym: --out-obj only)");
  print("  --allow-priv-isa          Permit target-matching privileged ISA intrinsics (off by default)");
  print("  --allow-fp-simd           Permit hardware popcnt in non-ISR leaves (off by default)");
  print("  --ir-verify-bin <path>    Path to native alien-ir-verify binary for --verify-ir");
  print("  --source <file[:d1,...]>  Repeatable multi-source input for --lean --alien-s (excludes --file)");
  print("  --standalone-leaves       Allow standalone runtime-leaf quoted defs in --lean --alien-s");
  print("  --roots <a,b,...>         Extract only listed roots and transitive callees in --lean --alien-s");
  print("  --emit-prelude            Emit versioned Init-only AlienSModel.lean prelude in --lean --alien-s");
  print("  --import-prelude          Import shared prelude module in --lean --alien-s");
  print("  --prelude-module <Mod>    Override imported prelude module name (requires --import-prelude)");
  print("  --mmio-model <trace|ram>  MMIO semantics for --lean --alien-s (default: trace)");
  print("  --isa-oracle <x86-64|aarch64> Target-gated privileged ISA oracle for --lean --alien-s");
  print("  --model-unchecked-as-checked Model at-unchecked as checked loads in --lean --alien-s");
  print("  --check                   Drift-check extracted Lean output against --out in --lean --alien-s");
  print("  --verify-lean             Run Lean elaboration check on extracted output in --lean --alien-s");
  print("  --lean-exe <path>         Path to lean executable forwarded as alien-lean --lean <path>");
  return 0n;
}

/** Map any internal CLI options key back to its user-facing flag spelling for fail-closed diagnostics. */
/** @param {XacOpts} opts @param {string} k @returns {string} */
function xacFsFlagName(opts, k) {
  if (al_equal(k, "bin")) {
    return "--out-elf";
  } else if (al_equal(k, "manifest")) {
    return "--aln-manifest";
  } else if (al_equal(k, "o2")) {
    return "-O2";
  } else if (al_equal(k, "o1-set")) {
    return "-O1";
  } else if (al_equal(k, "debug-info")) {
    return "-g";
  } else if (al_equal(k, "warn-mask")) {
    return "--warn";
  } else if (al_equal(k, "warn-error")) {
    return "-Werror";
  } else if (al_equal(k, "runtime-set")) {
    return "--runtime";
  } else if (al_equal(k, "quoted-defs-rev")) {
    return "--quoted-def";
  } else if (al_equal(k, "sources-rev")) {
    return "--source";
  } else if (al_equal(k, "debug-prefix-map-rev")) {
    return "--debug-prefix-map";
  } else if (al_equal(k, "target-set")) {
    return "--target";
  } else if (al_equal(k, "freestanding")) {
    return "--freestanding";
  } else {
    return xacFlagForKey(opts, k);
  }
}

/** Strict positive allowlist of CLI option keys permitted on freestanding (*-none) compile targets. */
/** @param {string} k @returns {boolean} */
function xacFsAllowedKeyP(k) {
  return (
    al_equal(k, "target") ||
    (
      al_equal(k, "target-set") ||
      (
        al_equal(k, "alien-s") ||
        (
          al_equal(k, "file") ||
          (
            al_equal(k, "orig-file") ||
            (
              al_equal(k, "quoted-defs-rev") ||
              (
                al_equal(k, "o1-set") ||
                (
                  al_equal(k, "o2") ||
                  (
                    al_equal(k, "caps") ||
                    (
                      al_equal(k, "compiler") ||
                      (
                        al_equal(k, "ir-verify-bin") ||
                        (
                          al_equal(k, "json") ||
                          (
                            al_equal(k, "out-obj") ||
                            (
                              al_equal(k, "bin") ||
                              (
                                al_equal(k, "out-bin") ||
                                (
                                  al_equal(k, "emit-header") ||
                                  (
                                    al_equal(k, "emit-symmap") ||
                                    (
                                      al_equal(k, "emit-mir") ||
                                      (
                                        al_equal(k, "base-addr") ||
                                        (
                                          al_equal(k, "phys-addr") ||
                                          (
                                            al_equal(k, "entry") ||
                                            (
                                              al_equal(k, "section") ||
                                              (
                                                al_equal(k, "sym-prefix") ||
                                                (
                                                  al_equal(k, "leaf-align") ||
                                                  (
                                                    al_equal(k, "trap-mode") ||
                                                    (al_equal(k, "allow-priv-isa") || (al_equal(k, "allow-fp-simd") || al_equal(k, "verify-ir")))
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
  );
}

/** Find the first active option key from keys and return its user-facing flag spelling, or nil. */
// local
/** @param {XacOpts} opts @param {XacStrlist} keys @returns {unknown} */
function xacFirstActiveKey(opts, keys) {
  if ((keys === null)) {
    return null;
  } else if ((!((opts.get(head(keys)) ?? null) === null))) {
    return xacFsFlagName(opts, head(keys));
  } else {
    return xacFirstActiveKey(opts, tail(keys));
  }
}

/** Reject freestanding-only or --lean --alien-s-only flags when invoked on a hosted target/mode. */
/** @param {XacOpts} opts @returns {unknown} */
function xacHostedFsFlagErr(opts) {
  const fsF = xacFirstActiveKey(opts, [
    "out-bin",
    "emit-symmap",
    "emit-mir",
    "base-addr",
    "phys-addr",
    "entry",
    "section",
    "sym-prefix",
    "leaf-align",
    "trap-mode",
    "allow-priv-isa",
    "allow-fp-simd",
    "ir-verify-bin"
  ]);
  const lnF = xacFirstActiveKey(opts, [
    "sources-rev",
    "standalone-leaves",
    "roots",
    "emit-prelude",
    "import-prelude",
    "prelude-module",
    "mmio-model",
    "isa-oracle",
    "model-unchecked-as-checked",
    "check",
    "verify-lean",
    "lean-exe"
  ]);
  if ((!(fsF === null))) {
    return cons(
      "cli",
      (fsF + " is only valid with freestanding targets (--target x86-64-none or --target aarch64-none)")
    );
  } else if (al_truthy((opts.get("alien-s") ?? null))) {
    return cons(
      "cli",
      "--alien-s requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s"
    );
  } else if ((!((opts.get("quoted-defs-rev") ?? null) === null))) {
    return cons(
      "cli",
      "--quoted-def requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s"
    );
  } else if ((!(lnF === null))) {
    return cons("cli", (lnF + " requires --lean --alien-s"));
  } else {
    return null;
  }
}

/** Validate --leaf-align (1|4|16|32|64; 1 forbidden on aarch64-none). */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacFsLeafAlignErr(opts) {
  const la = (opts.get("leaf-align") ?? null);
  const tgt = xacTargetName(opts);
  if ((la === null)) {
    return null;
  } else if ((al_equal(la, "1") && al_equal(tgt, "aarch64-none"))) {
    return "--leaf-align 1 is not supported on aarch64-none (minimum alignment is 4)";
  } else if ((al_equal(la, "1") ||
    al_equal(la, "4") ||
    al_equal(la, "16") ||
    al_equal(la, "32") ||
    al_equal(la, "64"))) {
    return null;
  } else {
    return ("invalid --leaf-align value: " + la + " (expected 1, 4, 16, 32, or 64)");
  }
}

/** Validate --trap-mode (inline, extern, or sym:<NAME>; extern/sym: allowed only with --out-obj). */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacFsTrapModeErr(opts) {
  const tm = (opts.get("trap-mode") ?? null);
  if (((tm === null) || al_equal(tm, "inline"))) {
    return null;
  } else if ((al_equal(tm, "extern") ||
    (al_truthy(xacStartsWithP(tm, "sym:")) &&
      (al_len(tm) > 4n) &&
      (!al_truthy(xacHasBadPathCtrlP(tm)))))) {
    if (((opts.get("out-obj") ?? null) === null)) {
      return ("--trap-mode " + tm + " requires --out-obj");
    } else if (((!((opts.get("bin") ?? null) === null)) || (!((opts.get("out-bin") ?? null) === null)))) {
      return ("--trap-mode " + tm + " cannot be combined with --out-elf or --out-bin");
    } else {
      return null;
    }
  } else {
    return ("invalid --trap-mode value: " + tm + " (expected inline, extern, or sym:<NAME>)");
  }
}

/** Validate a list of non-empty control-char-free string option keys, returning the first error or nil. */
// local
/** @param {XacOpts} opts @param {XacStrlist} keys @returns {unknown} */
function xacFsCheckStrOpts(opts, keys) {
  if ((keys === null)) {
    return null;
  } else {
    const k = head(keys);
    const v = (opts.get(k) ?? null);
    if (((!(v === null)) && ((al_len(v) === 0n) || al_truthy(xacHasBadPathCtrlP(v))))) {
      return ("invalid " + xacFsFlagName(opts, k) + " value (empty or contains control characters)");
    } else {
      return xacFsCheckStrOpts(opts, tail(keys));
    }
  }
}

/** Validate all freestanding compile options against the Section 2.2 positive allowlist and flag dependencies. */
/** @param {XacOpts} opts @returns {unknown} */
function xacFsValidateOpts(opts) {
  const tgt = xacTargetName(opts);
  const badk = xacFindBadOptKey(mapKeys(opts), opts, xacFsAllowedKeyP);
  const caps = (opts.get("caps") ?? null);
  const hasPrimary = (
    al_bool((!((opts.get("out-obj") ?? null) === null))) ||
    (
      al_bool((!((opts.get("bin") ?? null) === null))) ||
      al_bool((!((opts.get("out-bin") ?? null) === null)))
    )
  );
  const serr = xacFsCheckStrOpts(opts, ["base-addr", "phys-addr", "entry", "section"]);
  if ((!(badk === null))) {
    return ("freestanding target " + tgt + " does not support " + xacFsFlagName(opts, badk));
  } else if (((!(caps === null)) && (!(al_equal(caps, "none"))))) {
    return ("freestanding target " + tgt + " only supports --caps none (got --caps " + caps + ")");
  } else if (((opts.get("file") ?? null) === null)) {
    return "freestanding compilation requires --file <path>";
  } else if (((al_len((opts.get("file") ?? null)) === 0n) ||
    al_truthy(xacHasBadPathCtrlP((opts.get("file") ?? null))))) {
    return "invalid --file path";
  } else if ((!al_truthy(hasPrimary))) {
    return "freestanding compilation requires at least one primary output (--out-obj, --out-elf, or --out-bin)";
  } else if (((!((opts.get("base-addr") ?? null) === null)) && ((opts.get("bin") ?? null) === null))) {
    return "--base-addr requires --out-elf";
  } else if (((!((opts.get("phys-addr") ?? null) === null)) && ((opts.get("bin") ?? null) === null))) {
    return "--phys-addr requires --out-elf";
  } else if (((!((opts.get("entry") ?? null) === null)) && ((opts.get("bin") ?? null) === null))) {
    return "--entry requires --out-elf";
  } else if (((!((opts.get("section") ?? null) === null)) && ((opts.get("out-obj") ?? null) === null))) {
    return "--section requires --out-obj";
  } else if (((!((opts.get("ir-verify-bin") ?? null) === null)) &&
    (!(al_truthy((opts.get("verify-ir") ?? null)))))) {
    return "--ir-verify-bin requires --verify-ir";
  } else if ((!(xacFsLeafAlignErr(opts) === null))) {
    return xacFsLeafAlignErr(opts);
  } else if ((!(xacFsTrapModeErr(opts) === null))) {
    return xacFsTrapModeErr(opts);
  } else if ((!(serr === null))) {
    return serr;
  } else if (((!((opts.get("sym-prefix") ?? null) === null)) &&
    al_truthy(xacHasBadPathCtrlP((opts.get("sym-prefix") ?? null))))) {
    return "invalid --sym-prefix value (contains control characters)";
  } else {
    return null;
  }
}

/** Extract the final filename component of a POSIX path. */
// local
/** @param {string} path @returns {string} */
function xacFsBasename(path) {
  const n = al_len(path);
  const idx = ((n > 0n) ? xacLastSlash(path, al_wrap((n - 1n))) : -1n);
  if ((idx < 0n)) {
    return path;
  } else {
    return al_sub(path, al_wrap((idx + 1n)), n);
  }
}

/** Collect active freestanding outputs as #(key flag dest) entries in deterministic order. */
// local
/** @param {XacOpts} opts @param {readonly XacStrpair[]} pairs @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacFsCollectSpecs(opts, pairs, acc) {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const p = head(pairs);
    const v = (opts.get(head(p)) ?? null);
    return xacFsCollectSpecs(opts, tail(pairs), ((v === null) ? acc : cons([head(p), tail(p), v], acc)));
  }
}

/** Return active freestanding output specs across all 6 output flags. */
// local
/** @param {XacOpts} opts @returns {readonly (readonly unknown[])[]} */
function xacFsOutputSpecs(opts) {
  return xacFsCollectSpecs(opts, [
    cons("out-obj", "--out-obj"),
    cons("bin", "--out-elf"),
    cons("out-bin", "--out-bin"),
    cons("emit-header", "--emit-header"),
    cons("emit-symmap", "--emit-symmap"),
    cons("emit-mir", "--emit-mir")
  ], null);
}

/** Check whether two paths refer to the same file via raw equality, canonicalized path, or hard link. */
/** @param {string} p1 @param {string} p2 @caps (!fs-ro !exec !try) @returns {boolean} */
function xacFsPathsAliasP(p1, p2) {
  if (al_equal(p1, p2)) {
    return true;
  } else {
    const r1 = xacRealpathMissing(p1);
    const r2 = xacRealpathMissing(p2);
    if ((stringp(r1) && stringp(r2) && al_equal(r1, r2))) {
      return true;
    } else {
      return xacOutputAliasP(p1, p2);
    }
  }
}

/** Validate each output path against empty/control bytes, trailing slashes, symlinks, and directories. */
// local
/** @param {readonly (readonly unknown[])[]} specs @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFsCheckOutPaths(specs) {
  if ((specs === null)) {
    return null;
  } else {
    const sp = head(specs);
    const flag = al_at(sp, 1n);
    const outP = al_at(sp, 2n);
    const n = al_len(outP);
    if (((n === 0n) || al_truthy(xacHasBadPathCtrlP(outP)))) {
      return ("invalid " + flag + " path: " + outP);
    } else if ((al_at(outP, al_wrap((n - 1n))) === 47n)) {
      return (flag + " path is a directory: " + outP);
    } else if (al_truthy((() => {
      const bn = xacFsBasename(outP);
      return (al_bool((al_len(bn) === 0n)) || (al_equal(bn, ".") || al_equal(bn, "..")));
    })())) {
      return ("invalid " + flag + " path: " + outP);
    } else {
      const shit = xacPathSymlinkHit(outP);
      if ((!(shit === null))) {
        return ("Security error: refusing symlinked " + flag + " path: " + shit);
      } else if (al_truthy((() => {
        const st = xacTryStat(outP);
        return (al_truthy(st) ? nth(3n, st) : null);
      })())) {
        return (flag + " path is a directory: " + outP);
      } else if (al_truthy((() => {
        const lst = xacTryLstat(outP);
        return (al_truthy(lst) ? al_bool((!((nth(2n, lst) & 61440n) === 32768n))) : null);
      })())) {
        return ("Security error: refusing non-regular " + flag + " path: " + outP);
      } else {
        return xacFsCheckOutPaths(tail(specs));
      }
    }
  }
}

/** Compare one (flag . path) entry against every later entry for path aliasing. */
// local
/** @param {XacStrpair} entry @param {readonly XacStrpair[]} rest @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFsCheckAliasOne(entry, rest) {
  if ((rest === null)) {
    return null;
  } else {
    const other = head(rest);
    if (al_truthy(xacFsPathsAliasP(tail(entry), tail(other)))) {
      return ("path alias: " + head(entry) + " and " + head(other) + " refer to the same path (" + tail(entry) + ")");
    } else {
      return xacFsCheckAliasOne(entry, tail(rest));
    }
  }
}

/** Pairwise path-alias scan across all active input and output paths. */
// local
/** @param {readonly XacStrpair[]} entries @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFsCheckAliasLoop(entries) {
  if ((entries === null)) {
    return null;
  } else {
    const e = xacFsCheckAliasOne(head(entries), tail(entries));
    if ((!(e === null))) {
      return e;
    } else {
      return xacFsCheckAliasLoop(tail(entries));
    }
  }
}

/** Convert #(key flag dest) output specs into (flag . dest) pairs for pairwise alias checking. */
// local
/** @param {readonly (readonly unknown[])[]} specs @param {readonly XacStrpair[]} acc @returns {readonly XacStrpair[]} */
function xacFsSpecsToPairs(specs, acc) {
  if ((specs === null)) {
    return reverse(acc);
  } else {
    const sp = head(specs);
    return xacFsSpecsToPairs(tail(specs), cons(cons(al_at(sp, 1n), al_at(sp, 2n)), acc));
  }
}

/** Check all freestanding output paths and pairwise aliases across --file and every requested output. */
// local
/** @param {XacOpts} opts @param {readonly (readonly unknown[])[]} specs @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFsCheckPathsAndAliases(opts, specs) {
  const oerr = xacFsCheckOutPaths(specs);
  if ((!(oerr === null))) {
    return oerr;
  } else {
    const outPairs = xacFsSpecsToPairs(specs, null);
    const fileP = (opts.get("file") ?? null);
    const origF = (opts.get("orig-file") ?? null);
    const e1 = xacFsCheckAliasLoop(cons(cons("--file", fileP), outPairs));
    if (((!(e1 === null)) || (origF === null) || al_equal(origF, fileP))) {
      return e1;
    } else {
      return xacFsCheckAliasOne(cons("--file", origF), outPairs);
    }
  }
}

/** Check that no freestanding output path aliases a resolved tool binary (compiler or alien-ir-verify). */
// local
/** @param {readonly (readonly unknown[])[]} specs @param {string} toolPath @param {string} label @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFsCheckToolAlias(specs, toolPath, label) {
  if ((specs === null)) {
    return null;
  } else if (al_truthy(xacFsPathsAliasP(al_at(head(specs), 2n), toolPath))) {
    return (al_at(head(specs), 1n) + " aliases the " + label + " binary (" + toolPath + ")");
  } else {
    return xacFsCheckToolAlias(tail(specs), toolPath, label);
  }
}

/** Pre-dispatch freestanding validation hook called from xa-cli-main before hosted conflict checks. */
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFsPreErr(opts) {
  const verr = xacFsValidateOpts(opts);
  if ((!(verr === null))) {
    return cons("cli", verr);
  } else {
    const perr = xacFsCheckPathsAndAliases(opts, xacFsOutputSpecs(opts));
    if ((!(perr === null))) {
      return cons("cli", perr);
    } else {
      return null;
    }
  }
}

/** Clean up every temporary staging directory in dirs. */
// local
/** @param {XacStrlist} dirs @caps !exec */
function xacFsRmDirs(dirs) {
  if ((dirs === null)) {
    return null;
  } else {
    xacRmTempDir(head(dirs));
    return xacFsRmDirs(tail(dirs));
  }
}

/** Allocate private sibling staging dirs and paths (#(key flag dest staged)) for every requested output. */
// local
/** @param {readonly (readonly unknown[])[]} specs @param {XacStrmap} dmap @param {XacStrlist} dirs @param {XacStrset} used @param {readonly (readonly unknown[])[]} acc @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacFsStageAlloc(specs, dmap, dirs, used, acc) {
  if ((specs === null)) {
    return cons(true, cons(dirs, reverse(acc)));
  } else {
    const sp = head(specs);
    const dest = al_at(sp, 2n);
    const dkey = xacDirname(dest);
    const bn = xacFsBasename(dest);
    const existingSd = (dmap.get(dkey) ?? null);
    const reuseOk = (stringp(existingSd) && al_bool((!(used.has(xacPathJoin(existingSd, bn))))));
    if (al_truthy(reuseOk)) {
      const spath = xacPathJoin(existingSd, bn);
      return xacFsStageAlloc(tail(specs), dmap, dirs, mapPut(used, spath, true), cons([al_at(sp, 0n), al_at(sp, 1n), dest, spath], acc));
    } else {
      const dr = xacBuildStagingDir(dest);
      if ((head(dr) === null)) {
        xacFsRmDirs(dirs);
        return dr;
      } else {
        const sd = tail(dr);
        const spath = xacPathJoin(sd, bn);
        const dmap2 = ((existingSd === null) ? mapPut(dmap, dkey, sd) : dmap);
        return xacFsStageAlloc(tail(specs), dmap2, cons(sd, dirs), mapPut(used, spath, true), cons([al_at(sp, 0n), al_at(sp, 1n), dest, spath], acc));
      }
    }
  }
}

/** Find the staged path for an output key in staged specs, or nil if absent. */
// local
/** @param {readonly (readonly unknown[])[]} staged @param {string} key @returns {unknown} */
function xacFsFindStaged(staged, key) {
  if ((staged === null)) {
    return null;
  } else if (al_equal(al_at(head(staged), 0n), key)) {
    return al_at(head(staged), 3n);
  } else {
    return xacFsFindStaged(tail(staged), key);
  }
}

/** Append repeated flag/value pairs onto a reversed argv accumulator in original CLI order. */
// local
/** @param {XacStrlist} rev @param {string} flag @param {XacStrlist} items @returns {XacStrlist} */
function xacFsPushRep(rev, flag, items) {
  if ((items === null)) {
    return rev;
  } else {
    return xacFsPushRep(cons(head(items), cons(flag, rev)), flag, tail(items));
  }
}

/** Append staged output flag/path pairs onto a reversed argv accumulator. */
// local
/** @param {XacStrlist} rev @param {readonly (readonly unknown[])[]} staged @returns {XacStrlist} */
function xacFsPushStaged(rev, staged) {
  if ((staged === null)) {
    return rev;
  } else {
    const sp = head(staged);
    return xacFsPushStaged(cons(al_at(sp, 3n), cons(al_at(sp, 1n), rev)), tail(staged));
  }
}

/** Append a list of optional (key . flag) string options onto a reversed argv accumulator. */
// local
/** @param {XacOpts} opts @param {readonly XacStrpair[]} pairs @param {XacStrlist} rev @returns {XacStrlist} */
function xacFsPushKvs(opts, pairs, rev) {
  if ((pairs === null)) {
    return rev;
  } else {
    const p = head(pairs);
    return xacFsPushKvs(opts, tail(pairs), xacPushOptKv(rev, tail(p), (opts.get(head(p)) ?? null)));
  }
}

/** Append a list of optional (key . flag) boolean options onto a reversed argv accumulator. */
// local
/** @param {XacOpts} opts @param {readonly XacStrpair[]} pairs @param {XacStrlist} rev @returns {XacStrlist} */
function xacFsPushFlags(opts, pairs, rev) {
  if ((pairs === null)) {
    return rev;
  } else {
    const p = head(pairs);
    return xacFsPushFlags(opts, tail(pairs), xacPushOptFlag(rev, tail(p), (opts.get(head(p)) ?? null)));
  }
}

/** Build the compiler argv for freestanding xa-compile-air-obj-cli using staged output paths. */
// local
/** @param {XacOpts} opts @param {string} compiler @param {readonly (readonly unknown[])[]} staged @param {unknown} tmpMir @returns {XacStrlist} */
function xacFsCompileArgv(opts, compiler, staged, tmpMir) {
  const r0 = reverse(
    [
      compiler,
      "--call",
      "xa-compile-air-obj-cli",
      "--",
      "--target",
      xacTargetName(opts),
      "--file",
      (opts.get("file") ?? null)
    ]
  );
  const r1 = xacPushOptFlag(r0, "--alien-s", (opts.get("alien-s") ?? null));
  const r2 = xacFsPushRep(r1, "--quoted-def", reverse(al_map_get_or(opts, "quoted-defs-rev", null)));
  const r3 = xacPushOptKv(
    cons((al_truthy((opts.get("o2") ?? null)) ? "-O2" : "-O1"), r2),
    "--caps",
    (opts.get("caps") ?? null)
  );
  const r4 = xacFsPushStaged(r3, staged);
  const __th_1 = ((!(tmpMir === null)) ? xacPushOptKv(r4, "--emit-mir", tmpMir) : r4);
  const __th_2 = xacFsPushKvs(opts, [
    cons("base-addr", "--base-addr"),
    cons("phys-addr", "--phys-addr"),
    cons("entry", "--entry"),
    cons("section", "--section"),
    cons("sym-prefix", "--sym-prefix"),
    cons("leaf-align", "--leaf-align"),
    cons("trap-mode", "--trap-mode")
  ], __th_1);
  const __th_3 = xacFsPushFlags(opts, [
    cons("allow-priv-isa", "--allow-priv-isa"),
    cons("allow-fp-simd", "--allow-fp-simd"),
    cons("verify-ir", "--verify-ir")
  ], __th_2);
  return reverse(__th_3);
}

/** Confirm every requested output was written as a regular staged file before publication. */
// local
/** @param {readonly (readonly unknown[])[]} staged @caps (!fs-ro !try) @returns {unknown} */
function xacFsCheckStagedFiles(staged) {
  if ((staged === null)) {
    return null;
  } else if ((!(al_truthy(xacRegularFileP(al_at(head(staged), 3n)))))) {
    return ("compiler produced no output for " + al_at(head(staged), 1n));
  } else {
    return xacFsCheckStagedFiles(tail(staged));
  }
}

/** Publish every staged output to its destination via atomic sys-rename. */
// local
/** @param {readonly (readonly unknown[])[]} staged @caps (!fs !try) @returns {unknown} */
function xacFsPublishStaged(staged) {
  if ((staged === null)) {
    return null;
  } else if ((!(al_truthy(sysRename(al_at(head(staged), 3n), al_at(head(staged), 2n)))))) {
    return ("could not publish output: " + al_at(head(staged), 2n));
  } else {
    return xacFsPublishStaged(tail(staged));
  }
}

/** Run independent Tier-B alien-ir-verify over the staged MIR dump before publishing any output. */
// local
/** @param {XacOpts} opts @param {string} irvBin @param {string} mirPath @param {bigint} t0 @caps (!io !fs !exec !try) @returns {XacResult<bigint>} */
function xacFsRunIrVerify(opts, irvBin, mirPath, t0) {
  if ((!al_truthy(xacRegularFileP(mirPath)))) {
    return cons(null, xacErrOpts(opts, "verify-ir", "compiler produced no MIR dump for --verify-ir", 1n, t0));
  } else {
    const r0 = reverse([irvBin, "--target", xacTargetName(opts), "--air-file", mirPath, "--strict-unpriv"]);
    const ex = sysExec(reverse(xacPushOptFlag(r0, "--allow-priv-isa", (opts.get("allow-priv-isa") ?? null))), "");
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const nrc = xacNormRc(rc);
    if ((rc === 0n)) {
      return cons(true, 0n);
    } else {
      const frc = ((nrc === 0n) ? 1n : nrc);
      return cons(
        null,
        (
          al_truthy((opts.get("json") ?? null))
            ? xacEmitJsonErr("verify-ir", xacPickErrMsg(out, err, "alien-ir-verify failed"), frc, t0)
            : (() => {
              xacForwardIo(out, err);
              return frc;
            })()
        )
      );
    }
  }
}

/** Execute staged freestanding compile, optional independent MIR verification, and atomic publication. */
// local
/** @param {XacOpts} opts @param {string} compiler @param {unknown} irvBin @param {readonly (readonly unknown[])[]} staged @param {XacStrlist} allDirs @param {unknown} tmpMir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacFsExecStaged(opts, compiler, irvBin, staged, allDirs, tmpMir, t0) {
  const ex = sysExec(xacFsCompileArgv(opts, compiler, staged, tmpMir), "");
  const rc = nth(0n, ex);
  const out = nth(1n, ex);
  const err = nth(2n, ex);
  if ((!(rc === 0n))) {
    xacFsRmDirs(allDirs);
    return xacEmitBuildFail(opts, out, err, rc, "freestanding compilation failed", t0);
  } else {
    const missErr = xacFsCheckStagedFiles(staged);
    if ((!(missErr === null))) {
      xacFsRmDirs(allDirs);
      if (al_truthy((opts.get("json") ?? null))) {
        return xacEmitJsonErr("compile", xacPickErrMsg(out, err, missErr), 1n, t0);
      } else {
        xacForwardIo(out, err);
        return xacErr(missErr);
      }
    } else {
      const mirPath = (al_truthy(tmpMir) ? tmpMir : xacFsFindStaged(staged, "emit-mir"));
      const ivRes = (
        al_truthy((opts.get("verify-ir") ?? null))
          ? xacFsRunIrVerify(opts, irvBin, mirPath, t0)
          : cons(true, 0n)
      );
      if ((head(ivRes) === null)) {
        xacFsRmDirs(allDirs);
        return tail(ivRes);
      } else {
        const pubErr = xacFsPublishStaged(staged);
        xacFsRmDirs(allDirs);
        if ((!(pubErr === null))) {
          return xacErrOpts(opts, "compile", pubErr, 1n, t0);
        } else {
          const primary = al_or(
            (opts.get("out-obj") ?? null),
            () => al_or((opts.get("bin") ?? null), () => (opts.get("out-bin") ?? null))
          );
          xacEmitBuildOk(opts, primary, "freestanding", err, t0);
          return 0n;
        }
      }
    }
  }
}

/** Top-level freestanding target dispatcher: validate allowlist/aliases, resolve tools, stage, verify, and publish. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDispatchFreestanding(opts, selfDir, t0) {
  const pre = xacFsPreErr(opts);
  if ((!(pre === null))) {
    return xacErrOpts(opts, head(pre), tail(pre), 1n, t0);
  } else {
    const fileP = (opts.get("file") ?? null);
    if ((!al_truthy(xacRegularFileP(fileP)))) {
      return xacErrOpts(opts, "cli", ("input file not found: " + fileP), 1n, t0);
    } else {
      const specs = xacFsOutputSpecs(opts);
      return xacLetOkWith(
        e(xacErrOpts(opts, "compile", e, 1n, t0)),
        (compiler(xacResolveCompiler(opts, selfDir)))(),
        xacLetOkWith(
          e(xacErrOpts(opts, "verify-ir", e, 1n, t0)),
          (irvBin(
            (
              al_truthy((opts.get("verify-ir") ?? null))
                ? xacResolveIrVerifyBin(opts, selfDir)
                : cons(true, null)
            )
          ))(),
          (() => {
            const tErr = al_or(
              xacFsCheckToolAlias(specs, compiler, "compiler"),
              () => (stringp(irvBin) ? xacFsCheckToolAlias(specs, irvBin, "ir verifier") : null)
            );
            if ((!(tErr === null))) {
              return xacErrOpts(opts, "compile", tErr, 1n, t0);
            } else {
              return xacLetOkWith(
                e(xacErrOpts(opts, "compile", e, 1n, t0)),
                (stPair(xacFsStageAlloc(specs, new Map(), null, new Map(), null)))(),
                (() => {
                  const sdirs = head(stPair);
                  const staged = tail(stPair);
                  return xacLetOkWith(
                    e(
                      (() => {
                        xacFsRmDirs(sdirs);
                        return xacErrOpts(opts, "compile", e, 1n, t0);
                      })()
                    ),
                    (tmir(
                      (
                        (al_truthy((opts.get("verify-ir") ?? null)) && ((opts.get("emit-mir") ?? null) === null))
                          ? xacLetOk(
                            mdir(xacMktempDir("xa_cli_fs_mir"))(),
                            cons(true, cons(mdir, xacPathJoin(mdir, "verify.mir")))
                          )
                          : cons(true, null)
                      )
                    ))(),
                    (() => {
                      const allDirs = ((tmir === null) ? sdirs : cons(head(tmir), sdirs));
                      const tmpMir = ((tmir === null) ? null : tail(tmir));
                      return xacFsExecStaged(opts, compiler, irvBin, staged, allDirs, tmpMir, t0);
                    })()
                  );
                })()
              );
            }
          })()
        )
      );
    }
  }
}

/** Positive allowlist of CLI option keys permitted for --lean --alien-s passthrough. */
/** @param {string} k @returns {boolean} */
function xacLeanAlienSAllowedKeyP(k) {
  return (
    al_equal(k, "lean") ||
    (
      al_equal(k, "alien-s") ||
      (
        al_equal(k, "file") ||
        (
          al_equal(k, "orig-file") ||
          (
            al_equal(k, "sources-rev") ||
            (
              al_equal(k, "quoted-defs-rev") ||
              (
                al_equal(k, "standalone-leaves") ||
                (
                  al_equal(k, "roots") ||
                  (
                    al_equal(k, "lean-out") ||
                    (
                      al_equal(k, "lean-out-flag") ||
                      (
                        al_equal(k, "lean-module") ||
                        (
                          al_equal(k, "emit-prelude") ||
                          (
                            al_equal(k, "import-prelude") ||
                            (
                              al_equal(k, "prelude-module") ||
                              (
                                al_equal(k, "mmio-model") ||
                                (
                                  al_equal(k, "isa-oracle") ||
                                  (
                                    al_equal(k, "model-unchecked-as-checked") ||
                                    (
                                      al_equal(k, "check") ||
                                      (
                                        al_equal(k, "verify-lean") ||
                                        (
                                          al_equal(k, "lean-exe") ||
                                          (
                                            al_equal(k, "lean-bin") ||
                                            (
                                              al_equal(k, "stats") ||
                                              (al_equal(k, "target") || (al_equal(k, "target-set") || al_equal(k, "json")))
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
  );
}

/** Validate --target and --isa-oracle consistency for --lean --alien-s (accepting only *-none targets). */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacLeanAlienSTargetErr(opts) {
  const tgt = (opts.get("target") ?? null);
  const oracle = (opts.get("isa-oracle") ?? null);
  if (((!(oracle === null)) && (!(al_equal(oracle, "x86-64"))) && (!(al_equal(oracle, "aarch64"))))) {
    return ("invalid --isa-oracle value: " + oracle + " (expected x86-64 or aarch64)");
  } else if ((tgt === null)) {
    return null;
  } else if ((!al_truthy(xacFreestandingTargetP(opts)))) {
    return ("--lean --alien-s does not support hosted --target " + tgt + " (use x86-64-none or aarch64-none)");
  } else if ((al_equal(tgt, "x86-64-none") && al_equal(oracle, "aarch64"))) {
    return "--target x86-64-none conflicts with --isa-oracle aarch64";
  } else if ((al_equal(tgt, "aarch64-none") && al_equal(oracle, "x86-64"))) {
    return "--target aarch64-none conflicts with --isa-oracle x86-64";
  } else {
    return null;
  }
}

/** Find the last index `<= i` of byte `b` in string `s`, or `-1` when absent. */
// local
/** @param {string} s @param {bigint} i @param {bigint} b @returns {bigint} */
function xacRfindByte(s, i, b) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === b)) {
    return i;
  } else {
    return xacRfindByte(s, al_wrap((i - 1n)), b);
  }
}

/** Extract the file path prefix from a --source <path[:defs]> entry (splitting at the last `:`) and check if it aliases out-p. */
// local
/** @param {XacStrlist} srcs @param {string} outP @caps (!fs-ro !exec !try) @returns {unknown} */
function xacLeanSourcesAliasErr(srcs, outP) {
  if ((srcs === null)) {
    return null;
  } else {
    const s = head(srcs);
    const colon = xacRfindByte(s, al_wrap((al_len(s) - 1n)), 58n);
    const p = ((colon > 0n) ? al_sub(s, 0n, colon) : s);
    if ((al_truthy(xacFsPathsAliasP(s, outP)) || al_truthy(xacFsPathsAliasP(p, outP)))) {
      return ("path alias: --source and --out refer to the same path (" + p + ")");
    } else {
      return xacLeanSourcesAliasErr(tail(srcs), outP);
    }
  }
}

/** Validate all --lean --alien-s options fail-closed (rejecting --opt, --no-typecheck, --strict-types, hosted --target). */
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {unknown} */
function xacLeanAlienSPreErr(opts) {
  const terr = xacLeanAlienSTargetErr(opts);
  const badk = xacFindBadOptKey(mapKeys(opts), opts, xacLeanAlienSAllowedKeyP);
  const mmio = (opts.get("mmio-model") ?? null);
  const fileP = (opts.get("file") ?? null);
  const srcs = (opts.get("sources-rev") ?? null);
  const outP = (opts.get("lean-out") ?? null);
  const serr = xacFsCheckStrOpts(opts, ["roots", "prelude-module", "lean-exe"]);
  if (al_truthy((opts.get("no-typecheck") ?? null))) {
    return cons("lean", "--lean --alien-s cannot be combined with --no-typecheck");
  } else if (al_truthy((opts.get("strict-types") ?? null))) {
    return cons("lean", "--lean --alien-s cannot be combined with --strict-types");
  } else if (al_truthy((opts.get("opt") ?? null))) {
    return cons("lean", "--lean --alien-s cannot be combined with --opt");
  } else if ((!(terr === null))) {
    return cons("lean", terr);
  } else if ((!(badk === null))) {
    return cons("lean", ("--lean --alien-s cannot be combined with " + xacFsFlagName(opts, badk)));
  } else if ((!(serr === null))) {
    return cons("lean", serr);
  } else if (((!(mmio === null)) && (!(al_equal(mmio, "trace"))) && (!(al_equal(mmio, "ram"))))) {
    return cons("lean", ("invalid --mmio-model value: " + mmio + " (expected trace or ram)"));
  } else if (((!((opts.get("prelude-module") ?? null) === null)) &&
    (!(al_truthy((opts.get("import-prelude") ?? null)))))) {
    return cons("lean", "--prelude-module requires --import-prelude");
  } else if (((!(fileP === null)) && (!(srcs === null)))) {
    return cons("lean", "--file and --source are mutually exclusive");
  } else if (((!(al_truthy((opts.get("emit-prelude") ?? null)))) && (fileP === null) && (srcs === null))) {
    return cons("lean", "--lean --alien-s requires --file <path>, --source <spec>, or --emit-prelude");
  } else if ((al_truthy((opts.get("check") ?? null)) && (outP === null))) {
    return cons("lean", "--check requires --out <path>");
  } else if (((!((opts.get("lean-out-flag") ?? null) === null)) &&
    (!(al_equal((opts.get("lean-out-flag") ?? null), "--out"))))) {
    return cons(
      "lean",
      ("--lean --alien-s accepts only --out (got " + (opts.get("lean-out-flag") ?? null) + ")")
    );
  } else if (((!(outP === null)) && ((al_len(outP) === 0n) || al_truthy(xacHasBadPathCtrlP(outP))))) {
    return cons("lean", ("invalid --out path: " + outP));
  } else if (((!(outP === null)) &&
    (!(al_truthy((opts.get("check") ?? null)))) &&
    (!(xacPathSymlinkHit(outP) === null)))) {
    return cons("lean", ("Security error: refusing symlinked --out path: " + xacPathSymlinkHit(outP)));
  } else if (((!(outP === null)) &&
    (!(al_truthy((opts.get("check") ?? null)))) &&
    al_truthy((() => {
      const st = xacTryStat(outP);
      return (al_truthy(st) ? nth(3n, st) : null);
    })()))) {
    return cons("lean", ("--out path is a directory: " + outP));
  } else if (((!(fileP === null)) && (!(outP === null)) && al_truthy(xacFsPathsAliasP(fileP, outP)))) {
    return cons("lean", ("path alias: --file and --out refer to the same path (" + fileP + ")"));
  } else if (((!(srcs === null)) && (!(outP === null)) && (!(xacLeanSourcesAliasErr(srcs, outP) === null)))) {
    return cons("lean", xacLeanSourcesAliasErr(srcs, outP));
  } else {
    return null;
  }
}

/** Build direct alien-lean argv for --lean --alien-s (mapping --lean-exe to alien-lean --lean and forwarding --target as --isa-oracle). */
// local
/** @param {XacOpts} opts @param {string} leanBin @returns {XacStrlist} */
function xacLeanAlienSArgv(opts, leanBin) {
  const r0 = reverse([leanBin, "--alien-s"]);
  const r1 = xacPushOptKv(r0, "--file", (opts.get("file") ?? null));
  const r2 = xacFsPushRep(r1, "--source", reverse(al_map_get_or(opts, "sources-rev", null)));
  const tgt = (opts.get("target") ?? null);
  const oracle = al_or(
    (opts.get("isa-oracle") ?? null),
    () => (al_equal(tgt, "x86-64-none") ? "x86-64" : (al_equal(tgt, "aarch64-none") ? "aarch64" : null))
  );
  const opts2 = ((oracle === null) ? opts : mapPut(opts, "isa-oracle", oracle));
  const __th_1 = null;
  const __th_2 = al_map_get_or(opts, "quoted-defs-rev", __th_1);
  const __th_3 = reverse(__th_2);
  const __th_4 = xacFsPushRep(r2, "--quoted-def", __th_3);
  const __th_5 = xacFsPushKvs(opts2, [
    cons("roots", "--roots"),
    cons("lean-out", "--out"),
    cons("lean-module", "--module"),
    cons("prelude-module", "--prelude-module"),
    cons("mmio-model", "--mmio-model"),
    cons("isa-oracle", "--isa-oracle"),
    cons("lean-exe", "--lean")
  ], __th_4);
  const __th_6 = xacFsPushFlags(opts, [
    cons("standalone-leaves", "--standalone-leaves"),
    cons("emit-prelude", "--emit-prelude"),
    cons("import-prelude", "--import-prelude"),
    cons("model-unchecked-as-checked", "--model-unchecked-as-checked"),
    cons("check", "--check"),
    cons("verify-lean", "--verify-lean"),
    cons("stats", "--stats")
  ], __th_5);
  return reverse(__th_6);
}

/** Handle --lean --alien-s directly by forwarding all Typed Alien-S flags to build/alien-lean. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoLeanAlienS(opts, selfDir, t0) {
  const pre = xacLeanAlienSPreErr(opts);
  if ((!(pre === null))) {
    return xacErrOpts(opts, head(pre), tail(pre), 1n, t0);
  } else {
    const fileP = (opts.get("file") ?? null);
    if (((!(fileP === null)) && (!al_truthy(xacRegularFileP(fileP))))) {
      return xacErrOpts(opts, "lean", ("input file not found: " + fileP), 1n, t0);
    } else {
      return xacLetOkWith(
        e(xacErrOpts(opts, "lean", e, 1n, t0)),
        (leanBin(xacResolveLeanBin(opts, selfDir)))(),
        (() => {
          const ex = sysExec(xacLeanAlienSArgv(opts, leanBin), "");
          const rc = nth(0n, ex);
          const out = nth(1n, ex);
          const err = nth(2n, ex);
          const nrc = xacNormRc(rc);
          const label = al_or(xacOrigLabel(opts, "file"), () => "");
          if (al_truthy((opts.get("json") ?? null))) {
            if ((rc === 0n)) {
              print(
                bytesConcat(
                  [
                    "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                    xacJsonStr(label),
                    ",\"stdout\":",
                    xacJsonStr(out),
                    ",\"stderr\":",
                    xacJsonStr(err),
                    ",\"rc\":0,\"ms\":",
                    xacFormatMs((sysTimeNs() - t0)),
                    "}"
                  ]
                )
              );
              return 0n;
            } else {
              return xacEmitJsonErr("lean", xacPickErrMsg(out, err, "alien-lean failed"), nrc, t0);
            }
          } else {
            xacForwardIo(out, err);
            return nrc;
          }
        })()
      );
    }
  }
}

