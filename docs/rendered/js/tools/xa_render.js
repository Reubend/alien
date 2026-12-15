// [Alien pure view (js) | 14 fns, 0 structs | 6 effectful]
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Print CLI usage and flag documentation for `alien-render --help` and return exit code 0. */
/** @caps !io */
function xarPrintHelp() {
  print("Alien -> Python / JS / TS / Rust / Go / Erlang / C++20 / Swift / Kotlin / Compact Alien Pure Code-Review Renderer");
  print("");
  print("Usage: alien-render [options] [<in.aln>]");
  print("  --file <in.aln>     Input Alien source file (or pass positional <in.aln>)");
  print("  --lang <L>           Target: py|python|js|javascript|ts|typescript|rust|rs|go|golang|erl|erlang|cpp|c++|cxx|swift|kotlin|kt|compact|alien (default: py)");
  print("  --out <out-file>     Output file path (default: stdout)");
  print("  --annotate           Emit # Alien: / // Alien: / % Alien: / ; Alien: comments above top-level defs");
  print("  --stats              Emit RENDER stats line (stderr if stdout, stdout if --out)");
  print("  --self-test          Run built-in Python ast.parse, Node --check, gofmt -e, Erlang, C++20 g++, Swift, Kotlin & compact self-test suite");
  print("  --help, -h           Show this help message");
  return 0n;
}

/**
 * Normalize CLI `--lang` target aliases (`python`->`py`, `javascript`->`js`, `typescript`->`ts`,
 * `rs`->`rust`, `c++`/`cxx`->`cpp`, `kt`->`kotlin`, `alien`->`compact`).
 */
function xarNormLang(raw) {
  const low = stringDowncase(raw);
  if (al_truthy(xarStrEq2(low, "py", "python"))) {
    return "py";
  } else if (al_truthy(xarStrEq2(low, "js", "javascript"))) {
    return "js";
  } else if (al_truthy(xarStrEq2(low, "ts", "typescript"))) {
    return "ts";
  } else if (al_truthy(xarStrEq2(low, "rust", "rs"))) {
    return "rust";
  } else if (al_truthy(xarStrEq2(low, "go", "golang"))) {
    return "go";
  } else if (al_truthy(xarStrEq2(low, "erl", "erlang"))) {
    return "erl";
  } else if ((al_equal(low, "cpp") || al_equal(low, "c++") || al_equal(low, "cxx"))) {
    return "cpp";
  } else if (al_equal(low, "swift")) {
    return "swift";
  } else if (al_truthy(xarStrEq2(low, "kotlin", "kt"))) {
    return "kotlin";
  } else if (al_truthy(xarStrEq2(low, "compact", "alien"))) {
    return "compact";
  } else {
    return null;
  }
}

/** Return the default CLI options map (`--lang py`). */
function xarDefaultOpts() {
  return mapPut(new Map(), "lang", "py");
}

/** Consume a required string argument following a CLI flag or return a missing-value error. */
/** @param {string} flag @param {XarStrlist} rest @param {ReadonlyMap<unknown, unknown>} opts @param {string} key @returns {XarParseres} */
function xarTakeStr(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    return xarParseArgsLoop(tail(rest), mapPut(opts, key, head(rest)));
  }
}

/**
 * Tail-recursive CLI argument parser supporting flags, `--` end-of-options, and a single positional
 * input path.
 */
/** @param {XarStrlist} args @param {ReadonlyMap<unknown, unknown>} opts @returns {XarParseres} */
function xarParseArgsLoop(args, opts) {
  if ((args === null)) {
    return cons(true, opts);
  } else {
    const a = head(args);
    const rest = tail(args);
    if (al_truthy(xarStrEq2(a, "--help", "-h"))) {
      return xarParseArgsLoop(rest, mapPut(opts, "help", true));
    } else if (al_equal(a, "--file")) {
      if ((!((opts.get("file") ?? null) === null))) {
        return cons(null, "duplicate --file / input file argument");
      } else {
        return xarTakeStr(a, rest, opts, "file");
      }
    } else if (al_equal(a, "--lang")) {
      if ((rest === null)) {
        return cons(null, "missing value for --lang");
      } else {
        const nl = xarNormLang(head(rest));
        if ((nl === null)) {
          return cons(null, ("unsupported --lang: " + head(rest)));
        } else {
          return xarParseArgsLoop(tail(rest), mapPut(mapPut(opts, "lang", nl), "lang-set", true));
        }
      }
    } else if (al_equal(a, "--out")) {
      if ((!((opts.get("out") ?? null) === null))) {
        return cons(null, "duplicate --out option");
      } else {
        return xarTakeStr(a, rest, opts, "out");
      }
    } else if (al_equal(a, "--annotate")) {
      return xarParseArgsLoop(rest, mapPut(opts, "annotate", true));
    } else if (al_equal(a, "--stats")) {
      return xarParseArgsLoop(rest, mapPut(opts, "stats", true));
    } else if (al_equal(a, "--self-test")) {
      return xarParseArgsLoop(rest, mapPut(opts, "self-test", true));
    } else if (al_equal(a, "--")) {
      if ((rest === null)) {
        return cons(true, opts);
      } else if (((tail(rest) === null) && ((opts.get("file") ?? null) === null))) {
        return cons(true, mapPut(opts, "file", head(rest)));
      } else {
        return cons(null, "unexpected extra positional arguments after --");
      }
    } else if (((al_len(a) > 0n) && (al_at(a, 0n) === 45n))) {
      return cons(null, ("unknown option: " + a));
    } else {
      if (((opts.get("file") ?? null) === null)) {
        return xarParseArgsLoop(rest, mapPut(opts, "file", a));
      } else {
        return cons(null, ("unexpected positional argument: " + a));
      }
    }
  }
}

/**
 * Format the single-line `RENDER lang=... defuns=... structs=... effectful=... lines=... ms=...`
 * summary for `--stats`.
 */
/** @param {string} lang @param {bigint} df @param {bigint} st @param {bigint} ef @param {bigint} lines @param {bigint} ms @returns {string} */
function xarFormatStats(lang, df, st, ef, lines, ms) {
  return ("RENDER lang=" + lang + " defuns=" + al_str(df) + " structs=" + al_str(st) + " effectful=" + al_str(ef) + " lines=" + al_str(lines) + " ms=" + al_str(ms));
}

/** Return true when `p` contains ASCII control bytes (NUL, LF, CR, etc.) unsafe in file paths. */
// local
/** @param {string} p @param {bigint} i @param {bigint} n @returns {boolean} */
function xarPathBadCtrlP(p, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const c = al_at(p, i);
    return (al_bool((c < 32n)) || al_bool((c === 127n)));
  })())) {
    return true;
  } else {
    return xarPathBadCtrlP(p, al_wrap((i + 1n)), n);
  }
}

/** Strip trailing slashes from a path while preserving `"/"`. */
// local
/** @param {string} p @param {bigint} n @returns {string} */
function xarStripSlashes(p, n) {
  if (((n > 1n) && (al_at(p, al_wrap((n - 1n))) === 47n))) {
    return xarStripSlashes(p, al_wrap((n - 1n)));
  } else {
    return al_sub(p, 0n, n);
  }
}

/** Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil. */
// local
/** @param {string} p @param {bigint} i @param {bigint} n @caps (!fs-ro !try) */
function xarOutSymlinkHitLoop(p, i, n) {
  if ((i > n)) {
    return null;
  } else if (((i < n) && (!(al_at(p, i) === 47n)))) {
    return xarOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
  } else {
    const pfx = al_sub(p, 0n, i);
    if (((al_len(pfx) === 0n) || al_equal(pfx, ".") || al_equal(pfx, ".."))) {
      return xarOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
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
        return xarOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
      }
    }
  }
}

/** Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`). */
// local
/** @param {string} a @param {string} b @caps (!fs-ro !exec !try) @returns {boolean} */
function xarSameFileP(a, b) {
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

/** Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil. */
// local
/** @param {string} inPath @caps (!fs-ro !exec !try) */
function xarValidateOutPath(outPath, inPath) {
  if ((outPath === null)) {
    return null;
  } else if (((al_len(outPath) === 0n) || al_truthy(xarPathBadCtrlP(outPath, 0n, al_len(outPath))))) {
    return ("invalid --out path: " + outPath);
  } else {
    const p = xarStripSlashes(outPath, al_len(outPath));
    const shit = xarOutSymlinkHitLoop(p, (((al_len(p) > 0n) && (al_at(p, 0n) === 47n)) ? 1n : 0n), al_len(p));
    if ((!(shit === null))) {
      return ("Security error: refusing symlinked --out path: " + shit);
    } else if (al_truthy(xarSameFileP(outPath, inPath))) {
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

/**
 * Read, parse, and render the input `.aln` file to stdout or `--out`, emitting optional `--stats`,
 * catching render errors cleanly as `alien-render: error:`, and returning CLI exit code 0 or 1.
 */
/** @param {ReadonlyMap<unknown, unknown>} opts @caps (!io !fs !exec !try) @returns {bigint} */
function xarRunRenderFile(opts) {
  const inPath = (opts.get("file") ?? null);
  const outPath = (opts.get("out") ?? null);
  const oerr = ((inPath === null) ? null : xarValidateOutPath(outPath, inPath));
  if ((inPath === null)) {
    return xarErr("missing --file <in.aln> or <in.aln> (use --help for usage)");
  } else if ((!al_truthy(xarTryRegularFileP(inPath)))) {
    return xarErr(("input file not found: " + inPath));
  } else if ((!(oerr === null))) {
    return xarErr(oerr);
  } else {
    const t0 = sysTimeNs();
    const rd = xaTry(
      (() => {
        return readFile(inPath);
      })
    );
    if ((!(vecp(rd) && al_eq(al_at(rd, 0n), sym("ok"))))) {
      return xarErr(("cannot read input file: " + inPath));
    } else {
      const src = al_at(rd, 1n);
      const pres = xarParseLisp(src);
      if ((head(pres) === null)) {
        return xarErr(("parse error in " + inPath + ": " + tail(pres)));
      } else {
        const lang = al_map_get_or(opts, "lang", "py");
        const outPath_2 = (opts.get("out") ?? null);
        const wantAnn = (opts.get("annotate") ?? null);
        const wantStats = (opts.get("stats") ?? null);
        const tr = xaTry(
          (() => {
            const [out, df, st, ef, lines] = (
            al_equal(lang, "compact")
              ? xarRenderCompactSrc(src, tail(pres), opts)
              : xarRenderProgramSrc(src, tail(pres), lang, wantAnn)
          );
            return [out, df, st, ef, lines];
          })
        );
        if ((!(vecp(tr) && al_eq(al_at(tr, 0n), sym("ok"))))) {
          return xarErr(("render error in " + inPath + ": " + al_str((vecp(tr) ? al_at(tr, 1n) : tr))));
        } else {
          const res = al_at(tr, 1n);
          const out = al_at(res, 0n);
          const df = al_at(res, 1n);
          const st = al_at(res, 2n);
          const ef = al_at(res, 3n);
          const lines = al_at(res, 4n);
          const ms = xarMsSince(t0);
          const stLine = xarFormatStats(lang, df, st, ef, lines, ms);
          if ((!(outPath_2 === null))) {
            const wr = xaTry(
              (() => {
                return writeFile(outPath_2, out);
              })
            );
            if ((!(vecp(wr) && al_eq(al_at(wr, 0n), sym("ok"))))) {
              return xarErr(("cannot write output file: " + outPath_2));
            } else {
              if (al_truthy(wantStats)) {
                print(stLine);
              }
              return 0n;
            }
          } else {
            xarWriteStdout(out);
            if (al_truthy(wantStats)) {
              xarWriteStderr((stLine + "\n"));
            }
            return 0n;
          }
        }
      }
    }
  }
}

/** Check that a non-empty CLI argument contains only ASCII digits before converting it as a `--st-case` index. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xarDigitsOnlyP(s, i, n) {
  if ((n === 0n)) {
    return null;
  } else if ((i >= n)) {
    return true;
  } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xarDigitsOnlyP(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/**
 * Exported CLI entrypoint for `alien-render`: parse `sys-argv` and dispatch to `--help`,
 * `--self-test`, or single-file rendering.
 */
/** @caps (!io !fs !exec !actors !try) */
function xaCliMain() {
  const argv = sysArgv();
  const args = ((argv === null) ? null : tail(argv));
  if ((args === null)) {
    return xarErr("no arguments given (use --help for usage)");
  } else if ((al_equal(head(args), "--st-case") && pairp(tail(args)) && pairp(tail(tail(args))))) {
    const sidx = head(tail(args));
    if (((al_len(sidx) > 9n) || (!(al_truthy(xarDigitsOnlyP(sidx, 0n, al_len(sidx))))))) {
      return xarErr(("invalid --st-case index: " + sidx));
    } else {
      const idx = al_int(sidx);
      if (((idx < 1n) || (idx > 52n))) {
        return xarErr(("invalid --st-case index (expected 1..52): " + sidx));
      } else if (al_truthy(xarStRunOne(idx, nth(2n, args)))) {
        return 0n;
      } else {
        return 1n;
      }
    }
  } else {
    const pres = xarParseArgsLoop(args, xarDefaultOpts());
    if ((head(pres) === null)) {
      return xarErr(tail(pres));
    } else {
      const opts = tail(pres);
      if (al_truthy((opts.get("help") ?? null))) {
        return xarPrintHelp();
      } else if (al_truthy((opts.get("self-test") ?? null))) {
        if ((al_truthy((opts.get("file") ?? null)) ||
          al_truthy((opts.get("out") ?? null)) ||
          al_truthy((opts.get("lang-set") ?? null)) ||
          al_truthy((opts.get("annotate") ?? null)) ||
          al_truthy((opts.get("stats") ?? null)))) {
          return xarErr("--self-test cannot be combined with other options or input files");
        } else {
          return xarRunSelfTest();
        }
      } else {
        return xarRunRenderFile(opts);
      }
    }
  }
}

