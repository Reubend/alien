// [Alien pure view (ts) | 171 fns, 0 structs | 38 effectful]
// effects: sys-exec=9, io=2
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
function al_int(x: any): any { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Discovered pure test-assertion macros (via alien-fmt --discover-macros)
 * Invoke a compiled binary's `--call` entrypoint and assert exact trimmed stdout.
 */
// macro
export function xatCallOk(bin: unknown, fn: unknown, exp: unknown, msg: unknown): unknown {
  return [sym("xat-expect-ok-exact"), [sym("list"), bin, "--call", fn], exp, msg];
}

/** Invoke a command with two leading flags plus `--call` and assert exact trimmed stdout. */
// macro
export function xatCmdCallOk(bin: unknown, arg1: unknown, arg2: unknown, fn: unknown, exp: unknown, msg: unknown): unknown {
  return [sym("xat-expect-ok-exact"), [sym("list"), bin, arg1, arg2, "--call", fn], exp, msg];
}

/**
 * Expand a table of subprocess assertions into one eager `xat-first-err` chain: `(:ok argv toks label)`, `(:fail ...)`,
 * `(:fail-out ...)` and `(:exact argv exp label)` rows splice into `(list ...)`, `(:lean ref row)` skips row without
 * lean (logged under the row label), and any other form passes through unchanged.
 */
// macro
export function xatChecks(...rows: readonly unknown[]): unknown {
  const call = ((fn, r, toks) => {
    return [fn, cons(sym("list"), nth(1n, r)), toks, nth(3n, r)];
  });
  const toks = ((r) => {
    if ((nth(2n, r) === null)) {
      return null;
    } else {
      return cons(sym("list"), nth(2n, r));
    }
  });
  const conv = ((r) => {
    const k = (pairp(r) ? head(r) : null);
    if (al_eq(k, sym(":ok"))) {
      return call(sym("xat-expect-ok-tokens"), r, toks(r));
    } else if (al_eq(k, sym(":fail"))) {
      return call(sym("xat-expect-fail-tokens"), r, toks(r));
    } else if (al_eq(k, sym(":fail-out"))) {
      return call(sym("xat-expect-fail-stdout-tokens"), r, toks(r));
    } else if (al_eq(k, sym(":exact"))) {
      return call(sym("xat-expect-ok-exact"), r, nth(2n, r));
    } else {
      return r;
    }
  });
  const lean = ((r) => {
    if ((pairp(r) && al_eq(head(r), sym(":lean")))) {
      return [sym("if"), [sym("xat-lean-skip"), nth(3n, nth(2n, r)), nth(1n, r)], null, conv(nth(2n, r))];
    } else {
      return conv(r);
    }
  });
  const go = ((self, xs, acc) => {
    if ((xs === null)) {
      return reverse(acc);
    } else {
      return self(self, tail(xs), cons(lean(head(xs)), acc));
    }
  });
  return [sym("xat-first-err"), cons(sym("list"), go(go, rows, null))];
}

/** Bind a `(values ok out ...)` check result and short-circuit to the `out` diagnostic unless `ok`, else evaluate body. */
// macro
export function xatBindOk(vars: unknown, call: unknown, body: unknown): unknown {
  return [sym("bind"), vars, call, [sym("if"), [sym("null"), head(vars)], head(tail(vars)), body]];
}

/** Bind a `(values err ...)` result and short-circuit to `err` when it is non-nil, else evaluate body. */
// macro
export function xatBindErr(vars: unknown, call: unknown, body: unknown): unknown {
  return [sym("bind"), vars, call, [sym("if"), [sym("not"), [sym("null"), head(vars)]], head(vars), body]];
}

/** Print a phase `[PASS]` banner with the milliseconds elapsed since `t0` and return nil to end an error chain. */
/** @caps !io */
export function xatPass(t0: unknown, name: unknown, msg: unknown): unknown {
  print(("  [PASS] " + name + " (" + al_str(xatMsSince(t0)) + " ms): " + msg));
  return null;
}

/** Write fixture text to a file under a scratch directory and return its path, so one binding names and populates it. */
/** @caps !fs */
export function xatPutFile(dir: unknown, name: unknown, text: unknown): unknown {
  const p = xatPathJoin(dir, name);
  writeFile(p, text);
  return p;
}

/** Test whether a substring appears anywhere inside a target string. */
export function xatContains(hay: unknown, needle: unknown): unknown {
  return al_bool((stringFind(hay, needle, 0n) >= 0n));
}

/** Test whether a string begins with a given prefix. */
export function xatStartswith(s: unknown, pfx: unknown): unknown {
  return stringEqAt(s, 0n, pfx);
}

/** Test whether a string ends with a given suffix. */
export function xatEndswith(s: unknown, sfx: unknown): unknown {
  const ls = al_len(s);
  const lf = al_len(sfx);
  if ((ls < lf)) {
    return null;
  } else {
    return stringEqAt(s, al_wrap((ls - lf)), sfx);
  }
}

/** Classify ASCII whitespace byte codes (space, tab, LF, CR). */
export function xatIsWsCc(cc: unknown): unknown {
  return (
    al_bool((cc === 32n)) ||
    (al_bool((cc === 9n)) || (al_bool((cc === 10n)) || al_bool((cc === 13n))))
  );
}

/** Scan backward past trailing LF/CR bytes to normalize subprocess output. */
export function xatRstripNlLoop(s: unknown, end: unknown): unknown {
  if ((end <= 0n)) {
    return "";
  } else {
    const cc = al_at(s, al_wrap((end - 1n)));
    if (((cc === 10n) || (cc === 13n))) {
      return xatRstripNlLoop(s, al_wrap((end - 1n)));
    } else {
      return al_sub(s, 0n, end);
    }
  }
}

/** Strip trailing newline and carriage-return characters from command output. */
export function xatRstripNl(s: unknown): unknown {
  return xatRstripNlLoop(s, al_len(s));
}

/** Advance past leading ASCII whitespace to find the first non-blank byte offset. */
export function xatTrimLeft(s: unknown, idx: unknown, n: unknown): unknown {
  if ((idx >= n)) {
    return n;
  } else if (al_truthy(xatIsWsCc(al_at(s, idx)))) {
    return xatTrimLeft(s, al_wrap((idx + 1n)), n);
  } else {
    return idx;
  }
}

/** Retreat past trailing ASCII whitespace to find the end of trimmed text. */
export function xatTrimRight(s: unknown, end: unknown, lo: unknown): unknown {
  if ((end <= lo)) {
    return lo;
  } else if (al_truthy(xatIsWsCc(al_at(s, al_wrap((end - 1n)))))) {
    return xatTrimRight(s, al_wrap((end - 1n)), lo);
  } else {
    return end;
  }
}

/** Remove leading and trailing ASCII whitespace for exact output comparisons. */
export function xatTrim(s: unknown): unknown {
  const n = al_len(s);
  const lo = xatTrimLeft(s, 0n, n);
  const hi = xatTrimRight(s, n, lo);
  if ((lo >= hi)) {
    return "";
  } else {
    return al_sub(s, lo, hi);
  }
}

/** Scan backward for the final `/` separator in a filesystem path. */
export function xatLastSlashLoop(s: unknown, idx: unknown): unknown {
  if ((idx < 0n)) {
    return -1n;
  } else if ((al_at(s, idx) === 47n)) {
    return idx;
  } else {
    return xatLastSlashLoop(s, al_wrap((idx - 1n)));
  }
}

/** Drop redundant trailing `/` characters from a non-root directory path. */
export function xatStripTrailingSlash(s: unknown, end: unknown): unknown {
  if (((end > 1n) && (al_at(s, al_wrap((end - 1n))) === 47n))) {
    return xatStripTrailingSlash(s, al_wrap((end - 1n)));
  } else {
    return end;
  }
}

/** Compute a path's parent directory (returning `..` when relative without a slash). */
export function xatDirname(path: unknown): unknown {
  const end = xatStripTrailingSlash(path, al_len(path));
  const idx = xatLastSlashLoop(path, al_wrap((end - 1n)));
  if ((idx < 0n)) {
    return "..";
  } else if ((idx === 0n)) {
    return "/";
  } else {
    return al_sub(path, 0n, idx);
  }
}

/** Join a directory prefix and child name with a single `/` separator. */
export function xatPathJoin(dir: unknown, name: unknown): unknown {
  const n = al_len(dir);
  if ((n === 0n)) {
    return name;
  } else if ((al_at(dir, al_wrap((n - 1n))) === 47n)) {
    return (dir + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Advance past contiguous ASCII decimal digits when parsing telemetry counters. */
export function xatScanDigitsEnd(s: unknown, idx: unknown, n: unknown): unknown {
  if ((idx >= n)) {
    return idx;
  } else {
    const cc = al_at(s, idx);
    if (((cc >= 48n) && (cc <= 57n))) {
      return xatScanDigitsEnd(s, al_wrap((idx + 1n)), n);
    } else {
      return idx;
    }
  }
}

/** Extract the non-negative decimal integer immediately following a marker (e.g., `GC_COLLECTIONS=`), or -1. */
export function xatExtractIntAfter(s: unknown, marker: unknown): unknown {
  const pos = stringFind(s, marker, 0n);
  if ((pos < 0n)) {
    return -1n;
  } else {
    const st = al_wrap((pos + al_len(marker)));
    const en = xatScanDigitsEnd(s, st, al_len(s));
    if ((en <= st)) {
      return -1n;
    } else {
      return al_int(al_sub(s, st, en));
    }
  }
}

/** Scan backward from the end of trimmed text to locate the start of its last line. */
export function xatLastLineLoop(s: unknown, idx: unknown): unknown {
  if ((idx < 0n)) {
    return 0n;
  } else if ((al_at(s, idx) === 10n)) {
    return al_wrap((idx + 1n));
  } else {
    return xatLastLineLoop(s, al_wrap((idx - 1n)));
  }
}

/** Extract the final non-empty trimmed line of CLI stdout for result assertions. */
export function xatLastNonemptyLine(s: unknown): unknown {
  const tr = xatTrim(s);
  const n = al_len(tr);
  if ((n === 0n)) {
    return "";
  } else {
    const st = xatLastLineLoop(tr, al_wrap((n - 1n)));
    return xatTrim(al_sub(tr, st, n));
  }
}

/** Tail-recursive list length counter avoiding stack overflow and improper-list crashes on large form lists. */
export function xatListLenLoop(xs: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xatListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return acc;
  }
}

/** Compute proper list length for arity and count checks. */
export function xatListLen(xs: unknown): unknown {
  return xatListLenLoop(xs, 0n);
}

/** Prepend reversed elements onto a tail list in O(n) time. */
export function xatRevPrepend(xs: unknown, tail_2: unknown): unknown {
  if ((xs === null)) {
    return tail_2;
  } else {
    return xatRevPrepend(tail(xs), cons(head(xs), tail_2));
  }
}

/** Concatenate two lists tail-recursively without deep call stacks. */
export function xatAppendList(a: unknown, b: unknown): unknown {
  return xatRevPrepend(reverse(a), b);
}

/** Compute non-negative elapsed milliseconds since a `sys-time-ns` timestamp. */
/** @caps !io */
export function xatMsSince(t0: unknown): unknown {
  const dt = (sysTimeNs() - t0);
  if ((dt < 0n)) {
    return 0n;
  } else {
    return al_div(dt, 1000000n);
  }
}

/** Truncate long diagnostic strings so failure messages stay concise. */
export function xatTrunc(s: unknown, maxn: unknown): unknown {
  if ((al_len(s) <= maxn)) {
    return s;
  } else {
    return al_sub(s, 0n, maxn);
  }
}

/** Generate space-separated `pfx0 pfx1 ...` parameter names for stress tests (e.g., 130-arg calls). */
export function xatGenPrefixedLoop(pfx: unknown, cur: unknown, lim: unknown, acc: unknown): unknown {
  if ((cur >= lim)) {
    return stringJoin(reverse(acc), " ");
  } else {
    return xatGenPrefixedLoop(pfx, al_wrap((cur + 1n)), lim, cons((pfx + al_str(cur)), acc));
  }
}

/** Generate space-separated integer literals `cur..lim` for generated call sites. */
export function xatGenRangeLoop(cur: unknown, lim: unknown, acc: unknown): unknown {
  if ((cur > lim)) {
    return stringJoin(reverse(acc), " ");
  } else {
    return xatGenRangeLoop(al_wrap((cur + 1n)), lim, cons(al_str(cur), acc));
  }
}

/** Verify every required substring appears in output, returning a diagnostic for the first missing token. */
export function xatCheckAllTokens(s: unknown, toks: unknown): unknown {
  if ((toks === null)) {
    return null;
  } else if (al_truthy(xatContains(s, head(toks)))) {
    return xatCheckAllTokens(s, tail(toks));
  } else {
    return ("missing token: " + head(toks));
  }
}

/** Insert a list of string keys into a HAMT map as a membership set. */
export function xatMapPutList(m: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xatMapPutList(mapPut(m, head(xs), true), tail(xs));
  }
}

/** Check whether a filesystem path exists via `sys-stat`. */
/** @caps !fs-ro */
export function xatStatExists(path: unknown): unknown {
  return al_bool((!(sysStat(path) === null)));
}

/** Probe standard system directories for an executable regular file matching a bare tool name. */
/** @caps !fs-ro */
export function xatWhichLoop(name: unknown, dirs: unknown): unknown {
  if ((dirs === null)) {
    return "";
  } else {
    const p = (head(dirs) + "/" + name);
    const st = sysStat(p);
    if (((!(st === null)) && (!(al_truthy(nth(3n, st)))) && (!((nth(2n, st) & 73n) === 0n)))) {
      return p;
    } else {
      return xatWhichLoop(name, tail(dirs));
    }
  }
}

/** Safely probe `$HOME/.local/bin` for an optional tool only when owned by uid and not group/world-writable. */
/** @caps !exec */
export function xatWhichLocal(name: unknown): unknown {
  const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", name], "");
  if ((head(ex) === 0n)) {
    return head(tail(ex));
  } else {
    return "";
  }
}

/** Resolve an optional host tool's absolute path in system dirs or safe `$HOME/.local/bin`, else `""`. */
/** @caps (!fs-ro !exec) */
export function xatWhich(name: unknown): unknown {
  const p = xatWhichLoop(name, ["/usr/bin", "/bin", "/usr/local/bin"]);
  if (al_equal(p, "")) {
    return xatWhichLocal(name);
  } else {
    return p;
  }
}

/** Recover the active `xa_self_test.*` scratch root from any temporary file path for skip logging. */
export function xatTdOf(path: unknown): unknown {
  const pos = stringFind(path, "xa_self_test.", 0n);
  if ((pos < 0n)) {
    return "";
  } else {
    const sl = stringFind(path, "/", pos);
    if ((sl < 0n)) {
      return path;
    } else {
      const nxt = al_wrap((sl + 1n));
      if (al_truthy(stringEqAt(path, nxt, "c_"))) {
        const sl2 = stringFind(path, "/", nxt);
        if ((sl2 < 0n)) {
          return path;
        } else {
          return al_sub(path, 0n, sl2);
        }
      } else {
        return al_sub(path, 0n, sl);
      }
    }
  }
}

/** Print a `[SKIP]` notice for a missing optional tool and record it in `skips.log` so it is never counted as PASS. */
/** @caps (!io !fs) */
export function xatSkip(tool: unknown, label: unknown, refPath: unknown): unknown {
  const td = xatTdOf(refPath);
  print(("  [SKIP] " + label + (al_equal(tool, "=") ? "" : (": " + tool + " not found"))));
  if (al_equal(td, "")) {
    null;
  } else {
    const lp = (td + "/skips.log");
    const old = (al_truthy(xatStatExists(lp)) ? readFile(lp) : "");
    writeFile(lp, (old + tool + "|" + label + "\n"));
  }
  return null;
}

/** Read the accumulated `skips.log` entries from a phase's temp directory. */
/** @caps !fs */
export function xatReadSkips(td: unknown): unknown {
  const lp = (td + "/skips.log");
  if (al_truthy(xatStatExists(lp))) {
    return readFile(lp);
  } else {
    return "";
  }
}

/** Count newline-delimited entries in a string (used to tally logged skips). */
export function xatCountLinesLoop(s: unknown, idx: unknown, n: unknown, acc: unknown): unknown {
  if ((idx >= n)) {
    return acc;
  } else {
    return xatCountLinesLoop(s, al_wrap((idx + 1n)), n, ((al_at(s, idx) === 10n) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Locate an executable `lean` binary in safe user install directories or PATH for `--verify` checks. */
/** @caps !exec */
export function xatLeanPath(): unknown {
  const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
  const ex = sysExec(["/bin/sh", "-c", shCmd], "");
  return xatTrim(head(tail(ex)));
}

/** Returns t (after printing/logging a [SKIP]) when lean is missing, nil when present. */
/** @caps (!io !fs !exec) */
export function xatLeanSkip(label: unknown, refPath: unknown): unknown {
  if (al_truthy(xatHasLeanP())) {
    return null;
  } else {
    xatSkip("lean", label, refPath);
    return true;
  }
}

/** Print the resolved path or `MISSING` status for one optional host dependency. */
/** @caps (!io !fs-ro !exec) */
export function xatPreflightLine(name: unknown): unknown {
  const p = xatWhich(name);
  return print(("  " + name + ": " + (al_equal(p, "") ? "MISSING (dependent checks will [SKIP])" : p)));
}

/** Iterate over the optional host toolchain list and print each preflight line. */
/** @caps (!io !fs-ro !exec) */
export function xatPreflightLoop(names: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    xatPreflightLine(head(names));
    return xatPreflightLoop(tail(names));
  }
}

/** Run the startup dependency preflight banner reporting which optional host tools are present. */
/** @caps (!io !fs-ro !exec) */
export function xatPreflight(): unknown {
  print("--- dependency preflight (kernel-only core; these tools are optional) ---");
  xatPreflightLoop(["as", "ld", "objdump", "ldd", "python3", "node", "gcc"]);
  {
    const lp = xatLeanPath();
    print(("  lean: " + (al_equal(lp, "") ? "MISSING (dependent checks will [SKIP])" : lp)));
  }
  return print("--- end preflight ---");
}

/** Execute a subprocess and return `(t stdout stderr)` on rc=0 or `(nil diagnostic stdout)` on failure. */
/** @caps !exec */
export function xatExecCheck(argv: unknown, stdinStr: unknown, label: unknown): unknown {
  const res = sysExec(argv, stdinStr);
  const rc = head(res);
  const out = head(tail(res));
  const err = nth(2n, res);
  if ((rc === 0n)) {
    return [true, out, err];
  } else {
    return [null, (label + " exited rc=" + al_str(rc) + " stdout=" + xatTrunc(out, 200n) + " stderr=" + xatTrunc(err, 200n)), out];
  }
}

/** Assert via `ldd` (or `[SKIP]` if absent) that an emitted ELF binary is fully static with zero libc links. */
/** @caps (!io !fs !exec) */
export function xatCheckLddStatic(bin: unknown, label: unknown): unknown {
  const ldd = xatWhich("ldd");
  if (al_equal(ldd, "")) {
    return xatSkip("ldd", (label + " ldd static check"), bin);
  } else {
    const res = sysExec([ldd, bin], "");
    const comb = stringDowncase((head(tail(res)) + nth(2n, res)));
    if (al_truthy(xatContains(comb, "not a dynamic executable"))) {
      return null;
    } else {
      return (label + " ldd not static: " + xatTrunc(comb, 200n));
    }
  }
}

/**
 * objdump output sanity: a present-but-silent/garbage objdump is a FAILURE, never a pass.
 * Instruction lines look like "  401000:\t48 89 e5 \tmov ..."; require >= xat-min-objdump-insns of them.
 * Minimum disassembled instruction lines required to reject silent or broken `objdump` stubs.
 */
export function xatMinObjdumpInsns(): unknown {
  return 4n;
}

/** Count `objdump` instruction lines (marked by `:\t`) to confirm real disassembly occurred. */
export function xatCountInsnLinesLoop(s: unknown, pos: unknown, acc: unknown): unknown {
  const i = stringFind(s, ":\t", pos);
  if ((i < 0n)) {
    return acc;
  } else {
    return xatCountInsnLinesLoop(s, al_wrap((i + 2n)), al_wrap((acc + 1n)));
  }
}

/** "" when the disassembly looks sane, else the failure reason. */
export function xatObjdumpVerdict(out: unknown, label: unknown): unknown {
  if (al_truthy(xatContains(out, "(bad)"))) {
    return (label + " objdump found (bad) opcode");
  } else if ((xatCountInsnLinesLoop(out, 0n, 0n) < xatMinObjdumpInsns())) {
    return (label + " objdump produced no usable disassembly (" + al_str(xatCountInsnLinesLoop(out, 0n, 0n)) + " instruction lines, expected >= " + al_str(xatMinObjdumpInsns()) + "); tool present but unusable");
  } else {
    return "";
  }
}

/** Phase 0 self-check of the verdict logic (stands in for a silent/garbage stub objdump). */
export function xatObjdumpSelfcheck(): unknown {
  const good = "x:\n  401000:\t48 89 e5\tmov %rsp,%rbp\n  401003:\t90\tnop\n  401004:\t90\tnop\n  401005:\tc3\tret\n";
  if (al_equal(xatObjdumpVerdict("", "stub"), "")) {
    return "objdump verdict accepted EMPTY output";
  } else if (al_equal(xatObjdumpVerdict("Disassembly of section .text:\n", "stub"), "")) {
    return "objdump verdict accepted header-only output";
  } else if (al_equal(xatObjdumpVerdict((good + "  401006:\t(bad)\n"), "stub"), "")) {
    return "objdump verdict accepted (bad) opcode";
  } else if ((!(al_equal(xatObjdumpVerdict(good, "stub"), "")))) {
    return "objdump verdict rejected plausible disassembly";
  } else {
    return null;
  }
}

/** Honest PASS-line text: "objdump=0 bad" only when objdump actually ran. */
/** @caps (!fs-ro !exec) */
export function xatObjdumpNote(): unknown {
  if (al_equal(xatWhich("objdump"), "")) {
    return "objdump=SKIPPED";
  } else {
    return "objdump=0 bad";
  }
}

/** Disassemble a GAS-built binary with `objdump -d` and verify zero `(bad)` opcodes (or `[SKIP]` if missing). */
/** @caps (!io !fs !exec) */
export function xatCheckObjdumpGas(bin: unknown, label: unknown): unknown {
  const od = xatWhich("objdump");
  if (al_equal(od, "")) {
    return xatSkip("objdump", (label + " objdump -d"), bin);
  } else {
    const [ok, out, err] = xatExecCheck([od, "-d", bin], "", (label + " objdump -d"));
    const v = xatObjdumpVerdict(out, (label + " -d"));
    if ((ok === null)) {
      return out;
    } else if (al_equal(v, "")) {
      return null;
    } else {
      return v;
    }
  }
}

/** Disassemble a direct-emitted ELF binary via `objdump` if installed, else log `[SKIP]`. */
/** @caps (!io !fs !exec) */
export function xatCheckObjdumpElf(bin: unknown, label: unknown): unknown {
  const od = xatWhich("objdump");
  if (al_equal(od, "")) {
    return xatSkip("objdump", (label + " objdump ELF disassembly"), bin);
  } else {
    return xatCheckObjdumpElfRun(od, bin, label);
  }
}

/** Read `p_filesz` from the ELF header and disassemble its `.text` slice as raw x86-64 Intel code. */
/** @caps (!fs-ro !exec) */
export function xatCheckObjdumpElfRun(od: unknown, bin: unknown, label: unknown): unknown {
  const raw = readFile(bin);
  const n = al_len(raw);
  if ((n < 176n)) {
    return (label + " ELF too small: " + al_str(n));
  } else {
    const pFilesz = bytesU64At(raw, 96n);
    const stopArg = ("--stop-address=" + al_str(pFilesz));
    const [ok, out, err] = xatExecCheck([od, "-D", "-b", "binary", "-m", "i386:x86-64", "-M", "intel", "--start-address=176", stopArg, bin], "", (label + " objdump binary"));
    const v = xatObjdumpVerdict(out, label);
    if ((ok === null)) {
      return out;
    } else if (al_equal(v, "")) {
      return null;
    } else {
      return v;
    }
  }
}

/** Invoke the native Alien compiler to compile a `.aln` source file into a standalone ELF64 binary. */
/** @caps !exec */
export function xatCompileElf(comp: unknown, entry: unknown, srcPath: unknown, outBin: unknown, label: unknown): unknown {
  const [ok, out, err] = xatExecCheck([comp, "--call", entry, "--aln-file-arg", srcPath, "--out-elf", outBin], "", label);
  if (al_truthy(ok)) {
    return null;
  } else {
    return out;
  }
}

/** Verify every byte of a daemon socket path is >= 0x20 so control characters cannot corrupt shell or RPC framing. */
export function xatDmPathSafeLoop(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_at(s, i) < 32n)) {
    return null;
  } else {
    return xatDmPathSafeLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Check that a socket path is a non-empty string free of ASCII control bytes before launching a compiler daemon. */
export function xatDmPathSafeP(s: unknown): unknown {
  return (stringp(s) ? ((al_len(s) > 0n) ? xatDmPathSafeLoop(s, 0n, al_len(s)) : null) : null);
}

/** Escape `"` and `\` bytes in a string in linear slices for S-expression daemon RPC requests. */
export function xatDmEscapeLoop(s: unknown, i: unknown, n: unknown, seg: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
    return bytesConcat(reverse(acc2));
  } else {
    const c = al_at(s, i);
    if (((c === 34n) || (c === 92n))) {
      const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
      return xatDmEscapeLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(((c === 34n) ? "\\\"" : "\\\\"), acc2));
    } else {
      return xatDmEscapeLoop(s, al_wrap((i + 1n)), n, seg, acc);
    }
  }
}

/** Escape quotes and backslashes in a path or argument for transmission over the compiler daemon line protocol. */
export function xatDmEscape(s: unknown): unknown {
  return xatDmEscapeLoop(s, 0n, al_len(s), 0n, null);
}

/** Resolve a potentially relative path against the daemon's recorded working directory `cwd`. */
export function xatDmAbs(p: unknown, cwd: unknown): unknown {
  if (((al_len(p) > 0n) && (al_at(p, 0n) === 47n))) {
    return p;
  } else {
    return xatPathJoin(cwd, p);
  }
}

/** Send one bounded RPC request over a Unix domain socket and read back a single response line within `timeout-ms`. */
/** @caps !net */
export function xatDmRpc(sock: unknown, req: unknown, timeoutMs: unknown): unknown {
  const fd = unixConnect(sock);
  if ((fd === null)) {
    return null;
  } else {
    const wok = unixWriteBounded(fd, req, 5000n);
    const line = (al_truthy(wok) ? unixReadLineBounded(fd, 65535n, timeoutMs) : null);
    const _cl = unixClose(fd);
    return line;
  }
}

/** Gracefully terminate a compiler daemon process (`SIGTERM`, wait up to 500ms, then `SIGKILL`) and unlink its socket and PID files. */
/** @caps (!fs !exec) */
export function xatDmKillPid(pid: unknown, sock: unknown, pidf: unknown): unknown {
  if ((stringp(pid) && (al_len(pid) > 0n))) {
    sysExec(
      [
        "/bin/sh",
        "-c",
        "kill -TERM \"$1\" 2>/dev/null || true; i=0; while kill -0 \"$1\" 2>/dev/null && [ \"$i\" -lt 25 ]; do sleep 0.02; i=$((i+1)); done; kill -0 \"$1\" 2>/dev/null && kill -KILL \"$1\" 2>/dev/null || true",
        "_",
        pid
      ],
      ""
    );
  }
  if ((stringp(sock) && (al_len(sock) > 0n) && al_truthy(xatStatExists(sock)))) {
    sysUnlink(sock);
  }
  if ((stringp(pidf) && (al_len(pidf) > 0n) && al_truthy(xatStatExists(pidf)))) {
    sysUnlink(pidf);
  }
  return null;
}

/** Spawn a persistent `xa-unix-daemon-serve-air` compiler daemon in `td`, wait for its Unix socket, verify `(ping)` -> `PONG`, and return its handle vector. */
/** @caps (!fs !net !exec) */
export function xatDmStart(comp: unknown, td: unknown, tag: unknown): unknown {
  const sock = xatPathJoin(td, ("dm_" + tag + ".sock"));
  const pidf = xatPathJoin(td, ("dm_" + tag + ".pid"));
  if (((al_len(sock) > 100n) || (!al_truthy(xatDmPathSafeP(sock))))) {
    return null;
  } else {
    const shCmd = "set -eu; c=$(readlink -f -- \"$1\" 2>/dev/null || printf '%s' \"$1\"); fp=$(stat -Lc '%d:%i:%s:%Y' -- \"$c\" 2>/dev/null); cwd=$(pwd -P); \"$c\" --call xa-unix-daemon-serve-air --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; printf '%s\\n' \"$pid\" > \"$3\"; i=0; while [ ! -S \"$2\" ] && [ \"$i\" -lt 200 ]; do kill -0 \"$pid\" 2>/dev/null || { rm -f -- \"$3\"; exit 1; }; sleep 0.01; i=$((i+1)); done; if [ ! -S \"$2\" ]; then kill -TERM \"$pid\" 2>/dev/null || true; sleep 0.05; kill -KILL \"$pid\" 2>/dev/null || true; rm -f -- \"$2\" \"$3\"; exit 1; fi; printf '%s\\n%s\\n%s\\n' \"$pid\" \"$fp\" \"$cwd\"";
    const ex = sysExec(["/bin/sh", "-c", shCmd, "_", comp, sock, pidf], "");
    if ((!(head(ex) === 0n))) {
      return null;
    } else {
      const lines = xatSplitLinesLoop(head(tail(ex)), 0n, al_len(head(tail(ex))), null);
      const pid = (pairp(lines) ? xatTrim(nth(0n, lines)) : "");
      const fp = ((pairp(lines) && pairp(tail(lines))) ? xatTrim(nth(1n, lines)) : "");
      const cwd = (
        (pairp(lines) && pairp(tail(lines)) && pairp(tail(tail(lines))))
          ? xatTrim(nth(2n, lines))
          : ""
      );
      if ((al_equal(pid, "") || al_equal(fp, "") || al_equal(cwd, ""))) {
        xatDmKillPid(pid, sock, pidf);
        return null;
      } else {
        const pong = xatDmRpc(sock, "(ping)\n", 5000n);
        if ((stringp(pong) && al_equal(xatTrim(pong), "PONG"))) {
          return [sock, pid, fp, cwd, pidf];
        } else {
          xatDmKillPid(pid, sock, pidf);
          return null;
        }
      }
    }
  }
}

/** Shut down a compiler daemon cleanly via `(quit)` and remove its socket/PID files, falling back to `xat-dm-kill-pid` on failure. */
/** @caps (!fs !net !exec) */
export function xatDmStop(dm: unknown): unknown {
  if ((dm === null)) {
    return null;
  } else {
    const sock = al_at(dm, 0n);
    const pid = al_at(dm, 1n);
    const pidf = al_at(dm, 4n);
    const bye = xatDmRpc(sock, "(quit)\n", 2000n);
    if ((stringp(bye) && al_equal(xatTrim(bye), "BYE"))) {
      if (al_truthy(xatStatExists(sock))) {
        sysUnlink(sock);
      }
      if (al_truthy(xatStatExists(pidf))) {
        sysUnlink(pidf);
      }
      return null;
    } else {
      return xatDmKillPid(pid, sock, pidf);
    }
  }
}

/** Sweep and kill any orphaned compiler daemon PIDs recorded in `dm_*.pid` files under `td` during suite teardown. */
/** @caps !exec */
export function xatDmKillLeftovers(td: unknown): unknown {
  sysExec(
    [
      "/bin/sh",
      "-c",
      "pids=''; for f in \"$1\"/dm_*.pid \"$1\"/c_*/dm_*.pid; do [ -f \"$f\" ] || continue; p=$(cat -- \"$f\" 2>/dev/null || true); case \"$p\" in ''|*[!0-9]*) ;; *) kill -TERM \"$p\" 2>/dev/null || true; pids=\"$pids $p\" ;; esac; rm -f -- \"$f\"; done; if [ -n \"$pids\" ]; then i=0; while [ \"$i\" -lt 25 ]; do alive=0; for p in $pids; do kill -0 \"$p\" 2>/dev/null && alive=1; done; [ \"$alive\" = 0 ] && break; sleep 0.02; i=$((i+1)); done; for p in $pids; do kill -0 \"$p\" 2>/dev/null && kill -KILL \"$p\" 2>/dev/null || true; done; fi",
      "_",
      td
    ],
    ""
  );
  return null;
}

/** Invoke a standalone cold compiler subprocess (`-O1` packed or `-O2`) to compile `lp` to ELF `bp`, returning `(values ok combined-output)`. */
/** @caps !exec */
export function xatDmColdCompile(comp: unknown, lp: unknown, bp: unknown, o2: unknown): unknown {
  const entry = (al_truthy(o2) ? "xa-compile-air-m4b-elf-o2" : "xa-compile-air-m4b-elf-packed");
  const r = sysExec([comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp], "");
  return [al_bool((head(r) === 0n)), (head(tail(r)) + nth(2n, r))];
}

/**
 * Compile via warm daemon if live; returns (values ok msg dm-still-healthy).
 * On transport failure / 60s timeout, immediately stops the wedged daemon and returns dm-healthy=nil
 * so callers drop it and avoid cascading 60s stalls.
 */
/** @caps (!fs !net !exec) */
export function xatDmCompileEx(dm: unknown, comp: unknown, lp: unknown, bp: unknown, o2: unknown): unknown {
  if ((dm === null)) {
    const [ok, msg] = xatDmColdCompile(comp, lp, bp, o2);
    return [ok, msg, null];
  } else {
    const sock = al_at(dm, 0n);
    const fp = al_at(dm, 2n);
    const cwd = al_at(dm, 3n);
    const alp = xatDmAbs(lp, cwd);
    const abp = xatDmAbs(bp, cwd);
    if ((!(al_truthy(xatDmPathSafeP(alp)) &&
      al_truthy(xatDmPathSafeP(abp)) &&
      al_truthy(xatDmPathSafeP(cwd))))) {
      const [ok, msg] = xatDmColdCompile(comp, lp, bp, o2);
      return [ok, msg, true];
    } else {
      const req = ("(compile-v2 \"" + xatDmEscape(alp) + "\" \"" + xatDmEscape(abp) + "\" nil t t " + (al_truthy(o2) ? "t" : "nil") + " nil nil nil nil \"" + fp + "\" \"" + xatDmEscape(cwd) + "\")\n");
      const reply = xatDmRpc(sock, req, 60000n);
      if ((stringp(reply) && al_truthy(xatStartswith(reply, "OK ")))) {
        return [true, al_sub(reply, 3n, al_len(reply)), true];
      } else if ((stringp(reply) && al_truthy(xatStartswith(reply, "ERR ")))) {
        return [null, al_sub(reply, 4n, al_len(reply)), true];
      } else {
        xatDmStop(dm);
        const [ok, msg] = xatDmColdCompile(comp, lp, bp, o2);
        return [ok, msg, null];
      }
    }
  }
}

/** Compile `lp` to ELF `bp` through the daemon when available (falling back to cold compile) and return `(values ok message)`. */
/** @caps (!fs !net !exec) */
export function xatDmCompile(dm: unknown, comp: unknown, lp: unknown, bp: unknown, o2: unknown): unknown {
  const [ok, msg, _h] = xatDmCompileEx(dm, comp, lp, bp, o2);
  return [ok, msg];
}

/** Compile `lp` to ELF `bp` and return `nil` on success or a labeled truncated error string on failure. */
/** @caps (!fs !net !exec) */
export function xatDmCompileElf(dm: unknown, comp: unknown, lp: unknown, bp: unknown, o2: unknown, label: unknown): unknown {
  const [ok, out] = xatDmCompile(dm, comp, lp, bp, o2);
  if (al_truthy(ok)) {
    return null;
  } else {
    return (label + " failed: " + xatTrunc(out, 240n));
  }
}

/** Assert that compiling `lp` fails with all expected error substrings, re-verifying against a cold compile if daemon error formatting stripped a prefix. */
/** @caps (!fs !net !exec) */
export function xatDmExpectFailTokens(dm: unknown, comp: unknown, lp: unknown, bp: unknown, o2: unknown, toks: unknown, label: unknown): unknown {
  const [ok, comb, _h] = xatDmCompileEx(dm, comp, lp, bp, o2);
  if (al_truthy(ok)) {
    return (label + " expected non-zero rc, got 0 (out=" + xatTrunc(comb, 180n) + ")");
  } else {
    const miss = xatCheckAllTokens(comb, toks);
    if ((miss === null)) {
      return null;
    } else if ((dm === null)) {
      return (label + " " + miss + " in: " + xatTrunc(comb, 200n));
    } else {
      const [ok2, comb2] = xatDmColdCompile(comp, lp, bp, o2);
      if (al_truthy(ok2)) {
        return (label + " expected non-zero rc, got 0 (out=" + xatTrunc(comb2, 180n) + ")");
      } else {
        const miss2 = xatCheckAllTokens(comb2, toks);
        if ((miss2 === null)) {
          return null;
        } else {
          return (label + " " + miss2 + " in: " + xatTrunc(comb2, 200n));
        }
      }
    }
  }
}

/** Unlink a non-empty file path only if it currently exists on disk. */
/** @caps !fs */
export function xatSafeUnlink(path: unknown): unknown {
  if ((stringp(path) && (al_len(path) > 0n) && al_truthy(xatStatExists(path)))) {
    return sysUnlink(path);
  } else {
    return null;
  }
}

/** Check whether both optional GNU `as` and `ld` tools are installed for GAS-backend parity checks. */
/** @caps (!fs-ro !exec) */
export function xatGasAvailable(): unknown {
  return (al_bool((!(al_equal(xatWhich("as"), "")))) && al_bool((!(al_equal(xatWhich("ld"), "")))));
}

/** Cross-check compiled output against the reference `alien-eval` interpreter when present. */
/** @caps (!fs-ro !exec) */
export function xatOracleCheck(evalBin: unknown, srcPath: unknown, fn: unknown, argsStr: unknown, got: unknown, label: unknown): unknown {
  if ((al_equal(evalBin, "") || (xatStatExists(evalBin) === null))) {
    return null;
  } else {
    const argv = (
      al_equal(argsStr, "")
        ? [evalBin, "--eval-file", srcPath, "--call", fn]
        : [evalBin, "--eval-file", srcPath, "--call", fn, "--args", argsStr]
    );
    const res = sysExec(argv, "");
    const rc = head(res);
    const out = xatRstripNl(head(tail(res)));
    const err = nth(2n, res);
    if ((!(rc === 0n))) {
      return (label + " eval-oracle rc=" + al_str(rc) + " err=" + xatTrunc(err, 200n));
    } else if (al_equal(out, got)) {
      return null;
    } else {
      return (label + " eval-oracle mismatch got=" + xatTrunc(got, 160n) + " oracle=" + xatTrunc(out, 160n));
    }
  }
}

/** Return the first non-nil error string from a list of check outcomes, or nil if all passed. */
export function xatFirstErr(errs: unknown): unknown {
  if ((errs === null)) {
    return null;
  } else if ((head(errs) === null)) {
    return xatFirstErr(tail(errs));
  } else {
    return head(errs);
  }
}

/** Return the canonical compiler module concatenation order for assembling `src/xa_compiler_all.aln`. */
export function xatCompilerModules(): unknown {
  return [
    "xa_ir_asm",
    "xa_ir_asm_enc",
    "xa_obj_elf",
    "xa_obj_macho",
    "xa_obj_coff",
    "xa_obj_wasm",
    "xa_stdlib",
    "xa_stdlib_embed",
    "xa_air",
    "xa_air_fmt",
    "xa_air_verify",
    "xa_air_verify_term",
    "xa_air_selftest",
    "xa_air_lower",
    "xa_air_lower_plan",
    "xa_air_lower_expr",
    "xa_air_lower_mod",
    "xa_air_lower_dual",
    "xa_air_lower_h2l",
    "xa_air_lower_h2l_ops",
    "xa_air_lower_h2l_flow",
    "xa_air_lower_tvec",
    "xa_ffi_abi",
    "xa_air_rt",
    "xa_air_rt_expand",
    "xa_air_rt_core",
    "xa_air_rt_core_str",
    "xa_air_rt_link",
    "xa_air_rt_link_b",
    "xa_air_rt_pal",
    "xa_air_rt_pal_ffi",
    "xa_air_rt_pal_lib",
    "xa_air_rt_pal_win",
    "xa_air_rt_w1_num",
    "xa_air_rt_w1_num_big",
    "xa_air_rt_w1_data",
    "xa_air_rt_w1_data_hamt_a",
    "xa_air_rt_w1_data_hamt_b",
    "xa_air_rt_w1_data_str",
    "xa_air_rt_w1_data_pvec",
    "xa_air_rt_w1_data_bytes",
    "xa_air_rt_w1_data_poly",
    "xa_air_rt_w1_data_aead",
    "xa_air_rt_w1_data_blake2b",
    "xa_air_rt_w1_data_sha1",
    "xa_air_rt_w1_data_hmac",
    "xa_air_rt_w1_data_modexp",
    "xa_air_rt_w1_data_siv",
    "xa_air_rt_w1_sys",
    "xa_air_rt_w1_sys_gc",
    "xa_air_rt_w1_sys_gc_b",
    "xa_air_rt_w1_sys_io",
    "xa_air_rt_w1_fd",
    "xa_air_rt_w1_r5",
    "xa_air_rt_w1_uring",
    "xa_air_rt_w2_sb",
    "xa_air_rt_w2_sb_iso",
    "xa_air_rt_w2_par",
    "xa_air_rt_w2_par_lock",
    "xa_air_rt_w2_par_pool",
    "xa_air_rt_w2_par_tcp",
    "xa_air_rt_x64_tmpl",
    "xa_air_rt_x64_tmpl_core",
    "xa_air_rt_x64_tmpl_num",
    "xa_air_rt_x64_tmpl_data",
    "xa_air_rt_x64_tmpl_sys",
    "xa_air_rt_x64_tmpl_sb",
    "xa_air_rt_x64_tmpl_par",
    "xa_air_rt_x64_tmpl_pal",
    "xa_air_opt",
    "xa_air_opt_b",
    "xa_air_opt_airh",
    "xa_air_opt_sroa",
    "xa_air_opt_ipa",
    "xa_air_opt_ipa_ret",
    "xa_air_opt_airl_a",
    "xa_air_opt_airl_a2",
    "xa_air_opt_licm",
    "xa_air_opt_loop",
    "xa_air_opt_loop_vec",
    "xa_air_opt_loop_vec_u8",
    "xa_air_opt_loop_slp",
    "xa_air_opt_loop_bw",
    "xa_air_opt_kb",
    "xa_air_opt_airl_c",
    "xa_air_opt_airl_b",
    "xa_air_opt_pwf",
    "xa_air_opt_selftest",
    "xa_air_ra",
    "xa_air_ra_live",
    "xa_air_ra_alloc",
    "xa_air_ra_emit",
    "xa_be_x64",
    "xa_be_x64_isel_a",
    "xa_be_x64_isel_a2",
    "xa_be_x64_isel_b",
    "xa_be_x64_isel_c",
    "xa_be_x64_term",
    "xa_be_x64_peep",
    "xa_be_x64_peep_b",
    "xa_be_x64_opts_a",
    "xa_be_x64_opts_a2",
    "xa_be_x64_opts_b",
    "xa_be_x64_api",
    "xa_be_x64_api_b",
    "xa_be_x64_selftest_a",
    "xa_be_x64_selftest_b",
    "xa_be_x64_leaf",
    "xa_be_leaf_iv",
    "xa_be_leaf_rw",
    "xa_be_leaf_rw2",
    "xa_be_leaf_rw3",
    "xa_be_leaf_unify",
    "xa_be_leaf_splice",
    "xa_be_leaf_fixtures",
    "xa_be_leaf_tests",
    "xa_be_leaf_frame",
    "xa_be_leaf_mir",
    "xa_be_leaf_a64",
    "xa_be_leaf_unwind",
    "xa_be_leaf_meta",
    "xa_be_leaf_tests_b",
    "xa_be_leaf_tests_c",
    "xa_be_x64_media_leaf",
    "xa_be_x64_r5_leaf",
    "xa_be_a64",
    "xa_be_a64_asm_a",
    "xa_be_a64_asm_b",
    "xa_be_a64_elf",
    "xa_be_a64_abi",
    "xa_be_a64_isel_a",
    "xa_be_a64_isel_b",
    "xa_be_a64_term",
    "xa_be_a64_api_a",
    "xa_be_a64_api_b",
    "xa_be_a64_peep",
    "xa_be_a64_prog_a",
    "xa_be_a64_prog_b",
    "xa_be_a64_media_leaf",
    "xa_be_a64_r5_leaf",
    "xa_be_a64_selftest_a",
    "xa_be_a64_selftest_b",
    "xa_be_wasm",
    "xa_be_wasm_isel",
    "xa_be_wasm_isel_b",
    "xa_be_wasm_vec",
    "xa_be_wasm_vec_b",
    "xa_be_wasm_diet",
    "xa_be_wasm_cfg",
    "xa_be_wasm_media_leaf",
    "xa_be_wasm_r5_leaf",
    "xa_comp_mac",
    "xa_comp_mac_struct",
    "xa_comp_newtype",
    "xa_comp_mac_match",
    "xa_comp_mpat",
    "xa_comp_mac_expand",
    "xa_comp_mac_expand_b",
    "xa_comp_mac_hygiene",
    "xa_comp_mac_module",
    "xa_comp_traits",
    "xa_comp_traits_mono",
    "xa_comp_traits_prepass",
    "xa_comp_traits_mp",
    "xa_comp_traits_at",
    "xa_comp_traits_xu",
    "xa_comp_tref",
    "xa_comp_trdyn",
    "xa_comp_types",
    "xa_comp_types_unify",
    "xa_comp_types_join",
    "xa_comp_types_bipoly",
    "xa_comp_types_apply",
    "xa_comp_types_chk",
    "xa_comp_types_strict",
    "xa_comp_nt_erase",
    "xa_comp_o2",
    "xa_comp_o2_rewrite",
    "xa_comp_o2_fbip",
    "xa_air_opt_r2",
    "xa_air_opt_r3",
    "xa_air_opt_r4",
    "xa_air_opt_lsr",
    "xa_air_opt_r5",
    "xa_air_opt_r6",
    "xa_air_opt_r7",
    "xa_air_opt_r8",
    "xa_comp_o2_noalloc",
    "xa_comp_caps",
    "xa_comp_caps_check",
    "xa_comp_borrow",
    "xa_comp_effclaim",
    "xa_comp_sym",
    "xa_comp_vecn",
    "xa_comp_vecn_lin",
    "xa_comp_vecn_unify",
    "xa_comp_refine",
    "xa_comp_refine_ctr",
    "xa_comp_rec",
    "xa_comp_rec_ty",
    "xa_comp_mty",
    "xa_comp_mod",
    "xa_comp_mod_b",
    "xa_comp_mod_xao",
    "xa_comp_mod_iface",
    "xa_comp_mod_macro",
    "xa_comp_mod_mprelude",
    "xa_comp_mod_mir",
    "xa_comp_mod_tramp",
    "xa_comp_mod_m4b",
    "xa_comp_mod_m4b_b",
    "xa_comp_mod_obj",
    "xa_comp_mod_freestanding",
    "xa_comp_modscope",
    "xa_comp_word",
    "xa_comp_aead_x64",
    "xa_comp_aead_simd_x64",
    "xa_comp_aead_a64",
    "xa_dwarf_cfi",
    "xa_dwarf",
    "xa_dwarf_obj",
    "xa_dwarf_stmt",
    "xa_dwarf_a64",
    "xa_dwarf_loc",
    "xa_acr_driver",
    "xa_acr_x64_switch",
    "xa_acr_a64_switch",
    "xa_acr_links",
    "xa_acr_runtime",
    "xa_acr_runtime_core",
    "xa_acr_runtime_sched",
    "xa_acr_dirty_io",
    "xa_acr_dirty_io_pool",
    "xa_acr_reactor",
    "xa_acr_reactor_uring",
    "xa_acr_reactor_core",
    "xa_acr_reactor_net",
    "xa_acr_reactor_node",
    "xa_acr_reactor_tcp",
    "xa_acr_uring_pbuf",
    "xa_acr_par",
    "xa_acr_pass",
    "xa_acr_compile",
    "xa_acr_compile_a64"
  ];
}

/** Concatenate all compiler module `.aln` sources in order to verify parity with `xa_compiler_all.aln`. */
/** @caps !fs-ro */
export function xatReadModsLoop(dir: unknown, mods: unknown, acc: unknown): unknown {
  if ((mods === null)) {
    const joined = stringJoin(reverse(acc), "\n");
    const n = al_len(joined);
    if (((n > 0n) && (al_at(joined, al_wrap((n - 1n))) === 10n))) {
      return joined;
    } else {
      return (joined + "\n");
    }
  } else {
    const p = xatPathJoin(dir, (head(mods) + ".aln"));
    return xatReadModsLoop(dir, tail(mods), cons(readFile(p), acc));
  }
}

/**
 * Names the compiler source may call that tools/bootstrap/stage0_vm.c MUST provide: the cold Stage-0 VM evaluates
 * the compiler source, so a name missing from the VM only fails ~minutes into `make bootstrap`.
 * build/alien-runner (stage0-map-vs-vm) checks every name in this list is a key of the VM primitives table.
 */
export function xatStage0VmNames(): unknown {
  return [
    "cons",
    "car",
    "cdr",
    "cadr",
    "cddr",
    "caar",
    "cdar",
    "list",
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "functionp",
    "eq",
    "equal",
    "append",
    "reverse",
    "length",
    "nth",
    "elt",
    "assoc",
    "member",
    "+",
    "-",
    "*",
    "/",
    "mod",
    "<",
    ">",
    "<=",
    ">=",
    "=",
    "string-length",
    "string-ref",
    "substring",
    "string-append",
    "string-downcase",
    "char-code",
    "string-to-symbol",
    "symbol-to-string",
    "string-to-number",
    "number-to-string",
    "funcall",
    "apply",
    "read-file",
    "write-file",
    "read-line",
    "cli-args",
    "format-sexp",
    "format-program",
    "print",
    "print-err",
    "error",
    "vec",
    "vec-ref",
    "vec-set",
    "vec-len",
    "vecp",
    "make-map",
    "map-get",
    "map-put",
    "map-has",
    "map-del",
    "map-len",
    "map-keys",
    "map-merge",
    "map-fold",
    "mapp",
    "fx+",
    "fx-",
    "fx*",
    "fx/",
    "fxmod",
    "fx<",
    "fx>",
    "fx<=",
    "fx>=",
    "fx=",
    "fxand",
    "fxor",
    "fxxor",
    "fxshl",
    "fxshr",
    "char-code-at",
    "string-eq-at",
    "string-find",
    "string-join",
    "bytes-byte",
    "bytes-u32",
    "bytes-u64",
    "bytes-concat",
    "len",
    "at",
    "put",
    "str",
    "sym",
    "int",
    "cat",
    "sub",
    "byte",
    "get",
    "has",
    "del",
    "map",
    "i64-vec-make",
    "i64-vec-from-list",
    "i64-vec-len",
    "i64-vec-ref",
    "i64-vec-set",
    "i64-vec-sum",
    "i64-vecp",
    "f64-vec-len",
    "f64-vec-ref",
    "f64-vec-add",
    "f64-vec-mul",
    "f64-vec-scale",
    "f64-vec-sum",
    "f64-vec-axpy",
    "f64-vec-set",
    "f64",
    "f64->int",
    "f64->str",
    "f64p",
    "f64+",
    "f64-",
    "f64*",
    "f64/",
    "f64sqrt",
    "f64<",
    "f64>",
    "f64=",
    "mmap-file",
    "xa-try",
    "xa-jit-sandbox",
    "xa-jit-sandbox-stats",
    "bytes-byte",
    "bytes-u32",
    "bytes-u64",
    "bytes-concat",
    "pmap",
    "pmap-vec",
    "pfold",
    "force",
    "futurep"
  ];
}

/** Natively provided, never evaluated by the Stage-0 VM (daemon / JIT / sockets / fs / binary XAO7); must NOT be in the VM list. */
export function xatStage0NativeOnlyNames(): unknown {
  return [
    "xa-jit-sandbox-isolated",
    "xa-write-elf-raw",
    "unix-listen",
    "unix-accept",
    "unix-connect",
    "unix-read-line",
    "unix-read-line-bounded",
    "unix-write",
    "unix-write-bounded",
    "unix-close",
    "sys-argv",
    "sys-stat",
    "sys-lstat",
    "sys-readlink",
    "sys-getcwd",
    "sys-rename",
    "sys-unlink",
    "sys-exec",
    "sys-random-bytes",
    "proc-spawn",
    "proc-write",
    "proc-read-line",
    "proc-wait",
    "append-file",
    "write-stdout"
  ];
}

/** Build the combined lookup set of Stage-0 VM primitives and native-only compiler builtins. */
export function xatStage0BuiltinsMap(): unknown {
  return xatMapPutList(xatMapPutList(new Map(), xatStage0VmNames()), xatStage0NativeOnlyNames());
}

/** Build the lookup set of special forms recognized by the Phase 0 static auditor. */
export function xatSpecialsMap(): unknown {
  return xatMapPutList(new Map(), [
    "quote",
    "quasiquote",
    "unquote",
    "unquote-splicing",
    "if",
    "let",
    "let*",
    "and",
    "or",
    "cond",
    "case",
    "lambda",
    "progn",
    "catch-return",
    "return-val",
    "values",
    "mv-let",
    "bind",
    "par-let",
    "future",
    "->>"
  ]);
}

/** Match top-level function definition heads (`defun`, `defun-local`, `def`, `def-`). */
export function xatIsDefunHead(hd: unknown): unknown {
  return (
    al_eq(hd, sym("defun")) ||
    (al_eq(hd, sym("defun-local")) || (al_eq(hd, sym("def")) || al_eq(hd, sym("def-"))))
  );
}

/**
 * Match the two definition heads a `(trait ...)` body may use for a default method. The private `def-` and
 * `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in `src/xa_comp_traits.aln` is the
 * compiler's own answer), so a trait entry written with one is never audited here as a default method.
 */
export function xatIsTraitDefHead(hd: unknown): unknown {
  return (al_eq(hd, sym("defun")) || al_eq(hd, sym("def")));
}

/** Match `struct` / `defstruct` definition heads during arity collection. */
export function xatIsStructHead(hd: unknown): unknown {
  return (al_eq(hd, sym("defstruct")) || al_eq(hd, sym("struct")));
}

/** Match top-level `type` alias declaration heads. */
export function xatIsTypeHead(hd: unknown): unknown {
  return al_eq(hd, sym("type"));
}

/** Validate that a `!`-prefixed effect parameter has a non-empty suffix not colliding with builtin caps or unique bases. */
export function xatEffParamValidP(nm: unknown): unknown {
  if (((al_len(nm) <= 1n) || (!(al_at(nm, 0n) === 33n)))) {
    return null;
  } else {
    const suf = al_sub(nm, 1n, al_len(nm));
    return al_bool((!(al_equal(suf, "io") ||
      al_equal(suf, "fs") ||
      al_equal(suf, "fs-ro") ||
      al_equal(suf, "fs-rw") ||
      al_equal(suf, "net") ||
      al_equal(suf, "exec") ||
      al_equal(suf, "actors") ||
      al_equal(suf, "jit") ||
      al_equal(suf, "try") ||
      al_equal(suf, "dyn") ||
      al_equal(suf, "pure") ||
      al_equal(suf, "vec") ||
      al_equal(suf, "map") ||
      al_equal(suf, "i64-vec") ||
      al_equal(suf, "f64-vec") ||
      al_equal(suf, "f32-vec") ||
      al_equal(suf, "i32-vec") ||
      al_equal(suf, "u8-vec"))));
  }
}

/**
 * Validate that a generic header tail is a proper list of distinct non-reserved type (and optionally effect) parameters.
 * Validate a generic header's type-parameter list: plain names, `!eff` variables when enabled, and Wave-T9C
 * `(a Trait ...)` trait-constraint entries when `allow-con` is set (never on struct/data/type headers).
 */
export function xatTparamsValidP(tps: unknown, seen: unknown, allowEff: unknown, allowCon: unknown): unknown {
  if ((tps === null)) {
    return true;
  } else if ((pairp(tps) && pairp(head(tps)) && al_truthy(allowCon))) {
    const ent = head(tps);
    if (((xatProperListP(ent) === null) ||
      (pairp(tail(ent)) === null) ||
      (xatSymsNonemptyP(ent) === null))) {
      return null;
    } else {
      const nm = stringDowncase(al_str(head(ent)));
      if ((al_equal(nm, "t") || seen.has(nm) || (al_at(nm, 0n) === 33n))) {
        return null;
      } else {
        return xatTparamsValidP(tail(tps), mapPut(seen, nm, true), allowEff, allowCon);
      }
    }
  } else if ((pairp(tps) && (!(head(tps) === null)) && symbolp(head(tps)))) {
    const nm = stringDowncase(al_str(head(tps)));
    if ((al_equal(nm, "t") || seen.has(nm))) {
      return null;
    } else if (((al_len(nm) > 0n) && (al_at(nm, 0n) === 33n))) {
      if ((al_truthy(allowEff) && al_truthy(xatEffParamValidP(nm)))) {
        return xatTparamsValidP(tail(tps), mapPut(seen, nm, true), allowEff, allowCon);
      } else {
        return null;
      }
    } else {
      return xatTparamsValidP(tail(tps), mapPut(seen, nm, true), allowEff, allowCon);
    }
  } else {
    return null;
  }
}

/** Check that every element of a list is a non-nil symbol (a trait-constraint entry carries only names). */
export function xatSymsNonemptyP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && (!(head(xs) === null)) && symbolp(head(xs)))) {
    return xatSymsNonemptyP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Extract the defined symbol from a plain `name` or generic `(name tp1 ...)` header, allowing `!eff` vars and
 * trait constraints when enabled.
 */
export function xatHdrSym(hdr: unknown, allowEff: unknown, allowCon: unknown): unknown {
  if (((!(hdr === null)) && symbolp(hdr) && (!(al_equal(stringDowncase(al_str(hdr)), "t"))))) {
    return hdr;
  } else if ((pairp(hdr) &&
    (!(head(hdr) === null)) &&
    symbolp(head(hdr)) &&
    (!(al_equal(stringDowncase(al_str(head(hdr))), "t"))) &&
    pairp(tail(hdr)) &&
    al_truthy(xatTparamsValidP(tail(hdr), new Map(), allowEff, allowCon)))) {
    return head(hdr);
  } else {
    return null;
  }
}

/**
 * Extract the defined symbol from a `def`/`defun` header, allowing valid `!`-prefixed effect parameters and
 * Wave-T9C `(a Trait ...)` constrained type parameters.
 */
export function xatDefHdrSym(hdr: unknown): unknown {
  return xatHdrSym(hdr, true, true);
}

/**
 * Extract the defined symbol from a `type`/`struct`/`data`/`trait` header, allowing Wave-T9B `!e` effect parameters
 * (concrete capability and uniqueness sigils stay rejected by xat-eff-param-valid-p; constraints are def-only).
 */
export function xatTypeHdrSym(hdr: unknown): unknown {
  return xatHdrSym(hdr, true, null);
}

/** Collect type-parameter names from a generic `(name tp1 ...)` header into a lookup map for struct-field disambiguation. */
export function xatHdrTparamsMapLoop(tps: unknown, acc: unknown): unknown {
  if ((pairp(tps) === null)) {
    return acc;
  } else {
    return xatHdrTparamsMapLoop(tail(tps), (((!(head(tps) === null)) && symbolp(head(tps))) ? mapPut(acc, stringDowncase(al_str(head(tps))), true) : ((pairp(head(tps)) && (!(head(head(tps)) === null)) && symbolp(head(head(tps)))) ? mapPut(acc, stringDowncase(al_str(head(head(tps)))), true) : acc)));
  }
}

/** Build a lookup map of generic type parameters declared on a struct header, or an empty map for plain headers. */
export function xatHdrTparamsMap(hdr: unknown): unknown {
  if (pairp(hdr)) {
    return xatHdrTparamsMapLoop(tail(hdr), new Map());
  } else {
    return new Map();
  }
}

/** Recognize type annotations (builtins, generic params, declared aliases/structs, or compound forms) in struct field specs. */
export function xatIsTypeSpec(t0: unknown, tpset: unknown, tdecls: unknown): unknown {
  if (pairp(t0)) {
    return true;
  } else if (symbolp(t0)) {
    const s = stringDowncase(al_str(t0));
    return (
      al_equal(s, "i64") ||
      (
        al_equal(s, "int") ||
        (
          al_equal(s, "integer") ||
          (
            al_equal(s, "fixnum") ||
            (
              al_equal(s, "num") ||
              (
                al_equal(s, "number") ||
                (
                  al_equal(s, "f64") ||
                  (
                    al_equal(s, "float") ||
                    (
                      al_equal(s, "str") ||
                      (
                        al_equal(s, "string") ||
                        (
                          al_equal(s, "sym") ||
                          (
                            al_equal(s, "symbol") ||
                            (
                              al_equal(s, "bool") ||
                              (
                                al_equal(s, "boolean") ||
                                (
                                  al_equal(s, "any") ||
                                  (
                                    al_equal(s, "list") ||
                                    (
                                      al_equal(s, "pair") ||
                                      (
                                        al_equal(s, "vec") ||
                                        (
                                          al_equal(s, "vector") ||
                                          (
                                            al_equal(s, "pvec") ||
                                            (
                                              al_equal(s, "!vec") ||
                                              (
                                                al_equal(s, "map") ||
                                                (
                                                  al_equal(s, "!map") ||
                                                  (
                                                    al_equal(s, "slice") ||
                                                    (
                                                      al_equal(s, "f64-vec") ||
                                                      (
                                                        al_equal(s, "i64-vec") ||
                                                        (
                                                          al_equal(s, "f32-vec") ||
                                                          (
                                                            al_equal(s, "i32-vec") ||
                                                            (
                                                              al_equal(s, "u8-vec") ||
                                                              (
                                                                al_equal(s, "pid") ||
                                                                (
                                                                  al_equal(s, "bytes") ||
                                                                  (
                                                                    al_equal(s, "fn") ||
                                                                    (
                                                                      al_equal(s, "function") ||
                                                                      (
                                                                        al_equal(s, "?") ||
                                                                        (
                                                                          al_equal(s, "tuple") ||
                                                                          (
                                                                            al_equal(s, "future") ||
                                                                            (al_equal(s, "values") || (al_bool(tpset.has(s)) || al_bool(tdecls.has(s))))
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
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
  } else {
    return null;
  }
}

/** Normalize both parenthesized and flat `struct`/`defstruct` field declarations into a field list. */
export function xatStructFields(f: unknown, tpset: unknown, tdecls: unknown): unknown {
  const r2 = tail(tail(f));
  if ((r2 === null)) {
    return null;
  } else if ((tail(r2) === null)) {
    const f0 = head(r2);
    if ((f0 === null)) {
      return null;
    } else if (pairp(f0)) {
      if ((symbolp(head(f0)) &&
        pairp(tail(f0)) &&
        (tail(tail(f0)) === null) &&
        al_truthy(xatIsTypeSpec(nth(1n, f0), tpset, tdecls)))) {
        return r2;
      } else {
        return f0;
      }
    } else {
      return r2;
    }
  } else {
    return r2;
  }
}

/** Register generated `struct-field` (arity 1) and `struct-with-field` (arity 2) helpers in the arity table. */
export function xatAddStructFieldArities(nstr: unknown, fields: unknown, arities: unknown, names: unknown): unknown {
  if ((fields === null)) {
    return [arities, names];
  } else {
    const sp = head(fields);
    const fsym = (pairp(sp) ? head(sp) : sp);
    if (symbolp(fsym)) {
      const fnm = stringDowncase(al_str(fsym));
      const accNm = (nstr + "-" + fnm);
      const updNm = (nstr + "-with-" + fnm);
      const a1 = mapPut(mapPut(arities, accNm, 1n), updNm, 2n);
      return xatAddStructFieldArities(nstr, tail(fields), a1, cons(updNm, cons(accNm, names)));
    } else {
      return xatAddStructFieldArities(nstr, tail(fields), arities, names);
    }
  }
}

/** Recognize the `&rest` marker introducing a function's rest parameter (never a bound variable, never counted in arity). */
export function xatRestMarkerP(p: unknown): unknown {
  return (al_bool((!(p === null))) && (symbolp(p) && al_equal(stringDowncase(al_str(p)), "&rest")));
}

/** Count a parameter list's declared arity, skipping the `&rest` marker so `(a &rest (xs (list T)))` stays arity 2. */
export function xatParamsArity(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return acc;
  } else {
    return xatParamsArity(tail(ps), (al_truthy(xatRestMarkerP(head(ps))) ? acc : al_wrap((acc + 1n))));
  }
}

/**
 * Count only the fixed leading parameters, stopping at `&rest`, and report whether the list declares
 * a variadic tail, so `(a &rest (xs (list T)))` is 1 fixed parameter plus any number of rest arguments.
 */
export function xatParamsFixedArity(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return [acc, null];
  } else if (al_truthy(xatRestMarkerP(head(ps)))) {
    return [acc, true];
  } else {
    return xatParamsFixedArity(tail(ps), al_wrap((acc + 1n)));
  }
}

/**
 * Symbol-table key marking a collected function as variadic, kept out of the function namespace by
 * the embedded space (every auditable definition is a single `xa-` prefixed token).
 */
export function xatVarfnKey(nm: unknown): unknown {
  return ("&rest " + nm);
}

/**
 * Check a call's argument count against the collected arity table: a variadic `&rest` callee accepts
 * its fixed leading parameters plus any number of rest arguments, a fixed callee an exact match.
 */
export function xatArityCallOkP(nm: unknown, got: unknown, arities: unknown): unknown {
  const exp = (arities.get(nm) ?? null);
  if (arities.has(xatVarfnKey(nm))) {
    return al_bool((got >= exp));
  } else {
    return al_bool((got === exp));
  }
}

/** Extract the parameter symbol from either a bare parameter or typed `(name Type [pred])` form, or nil if invalid. */
export function xatParamSym(p: unknown): unknown {
  if (((!(p === null)) && symbolp(p))) {
    return p;
  } else if ((pairp(p) &&
    (!(head(p) === null)) &&
    symbolp(head(p)) &&
    pairp(tail(p)) &&
    ((tail(tail(p)) === null) || (pairp(tail(tail(p))) && (tail(tail(tail(p))) === null))))) {
    return head(p);
  } else {
    return null;
  }
}

/** Extract the bound variable symbol from a bare `x` or typed `(x Type)` let/let* binding LHS, or nil if invalid. */
export function xatLetBindSym(lhs: unknown): unknown {
  if (((!(lhs === null)) && symbolp(lhs))) {
    return lhs;
  } else if ((pairp(lhs) &&
    (!(head(lhs) === null)) &&
    symbolp(head(lhs)) &&
    pairp(tail(lhs)) &&
    (tail(tail(lhs)) === null))) {
    return head(lhs);
  } else {
    return null;
  }
}

/** Check whether a type annotation carries a `!` uniqueness prefix (symbol, string, or parameterized `(!vec T)`). */
export function xatTypeIsUniqueP(typ: unknown): unknown {
  if (symbolp(typ)) {
    const s = al_str(typ);
    return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
  } else if (stringp(typ)) {
    return (al_bool((al_len(typ) > 0n)) && al_bool((al_at(typ, 0n) === 33n)));
  } else if (pairp(typ)) {
    const hd = head(typ);
    if (symbolp(hd)) {
      const s = al_str(hd);
      return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
    } else if (stringp(hd)) {
      return (al_bool((al_len(hd) > 0n)) && al_bool((al_at(hd, 0n) === 33n)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extract the bound variable symbol from a bare `x` or typed `(x Type)` lambda/bind spec, rejecting `!` unique types. */
export function xatLamBindSym(spec: unknown): unknown {
  if (((!(spec === null)) && symbolp(spec))) {
    return spec;
  } else if ((pairp(spec) &&
    (!(head(spec) === null)) &&
    symbolp(head(spec)) &&
    pairp(tail(spec)) &&
    (tail(tail(spec)) === null) &&
    (!al_truthy(xatTypeIsUniqueP(head(tail(spec))))))) {
    return head(spec);
  } else {
    return null;
  }
}

/** Strip an optional `-> ReturnType` annotation from a `lambda` body form list. */
export function xatLambdaBody(rest: unknown): unknown {
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    al_equal(al_str(head(rest)), "->") &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest))))) {
    return tail(tail(rest));
  } else {
    return rest;
  }
}

/** Strip leading `requires`/`ensures`/`decreases` clauses before auditing a function body. */
export function xatStripContracts(rest: unknown): unknown {
  if ((pairp(rest) && pairp(tail(rest)))) {
    const f0 = head(rest);
    if ((pairp(f0) &&
      symbolp(head(f0)) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(head(f0)));
        return (al_equal(hn, "requires") || (al_equal(hn, "ensures") || al_equal(hn, "decreases")));
      })()))) {
      return xatStripContracts(tail(rest));
    } else {
      return rest;
    }
  } else {
    return rest;
  }
}

/** Verify every element of a parenthesized capability clause is a `!`-prefixed symbol in a proper list. */
export function xatEffListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) &&
    symbolp(head(xs)) &&
    al_truthy((() => {
      const s = al_str(head(xs));
      return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
    })()))) {
    return xatEffListP(tail(xs));
  } else {
    return null;
  }
}

/** Strip an optional `!cap` or `(!cap ...)` annotation before auditing a function body. */
export function xatStripCap(rest: unknown): unknown {
  if ((pairp(rest) && pairp(tail(rest)))) {
    const c0 = head(rest);
    if ((symbolp(c0) &&
      al_truthy((() => {
        const s = al_str(c0);
        return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
      })()))) {
      return tail(rest);
    } else if ((pairp(c0) && al_truthy(xatEffListP(c0)))) {
      return tail(rest);
    } else {
      return rest;
    }
  } else {
    return rest;
  }
}

/** Extract the executable body forms of a `def`/`defun` after optional `-> Type`, capabilities, and contracts. */
export function xatDefunBody(f: unknown): unknown {
  const rest = tail(tail(tail(f)));
  const body0 = (
    (pairp(rest) &&
      symbolp(head(rest)) &&
      al_equal(al_str(head(rest)), "->") &&
      pairp(tail(rest)) &&
      pairp(tail(tail(rest))))
      ? tail(tail(rest))
      : rest
  );
  return xatStripContracts(xatStripCap(body0));
}

/** Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification. */
export function xatSuperKwP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":super")));
}

/**
 * Trait body entries with every `:super <spec>` pair dropped, so method collection and shape checks never read
 * a supertrait specification as a method signature.
 */
export function xatTraitMembers(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else if (al_truthy(xatSuperKwP(head(ms)))) {
    return xatTraitMembers((pairp(tail(ms)) ? tail(tail(ms)) : null), acc);
  } else {
    return xatTraitMembers(tail(ms), cons(head(ms), acc));
  }
}

/**
 * The `(Trait Type)` header of an `(impl ...)` form, skipping a Wave-T11 leading constraint list
 * `((a Ord))` whose first entry is itself a pair, or nil when the form carries no header.
 */
export function xatImplHdr(f: unknown): unknown {
  if (((pairp(f) && (pairp(tail(f)) && pairp(head(tail(f))))) === null)) {
    return null;
  } else if (pairp(head(head(tail(f))))) {
    if (pairp(tail(tail(f)))) {
      return nth(2n, f);
    } else {
      return null;
    }
  } else {
    return head(tail(f));
  }
}

/** The method clauses of an `(impl ...)` form, skipping its header and any Wave-T11 leading constraint list. */
export function xatImplClausesOf(f: unknown): unknown {
  if (((pairp(f) && (pairp(tail(f)) && pairp(head(tail(f))))) === null)) {
    return null;
  } else if (pairp(head(head(tail(f))))) {
    if (pairp(tail(tail(f)))) {
      return tail(tail(tail(f)));
    } else {
      return null;
    }
  } else {
    return tail(tail(f));
  }
}

/**
 * Register each Wave-T9C trait method signature `(m ((x a) ...) -> T)` as a callable name with its arity, so
 * calls that dispatch through the trait are neither unbound nor mis-arity in the static audit. A Wave-T11
 * default method `(def lt ((x a) ...) -> T body)` registers under its own name, never under `def`.
 */
export function xatAddTraitMethods(sigs: unknown, arities: unknown, names: unknown): unknown {
  return xatAddTraitMethodsLoop(xatTraitMembers(sigs, null), arities, names);
}

/** Fold trait body entries (already `:super`-filtered) into the arity and name tables. */
export function xatAddTraitMethodsLoop(sigs: unknown, arities: unknown, names: unknown): unknown {
  if ((pairp(sigs) === null)) {
    return [arities, names];
  } else {
    const sg0 = head(sigs);
    const defp = (
      pairp(sg0)
        ? (
          symbolp(head(sg0))
            ? (
              (!(head(sg0) === null))
                ? (al_truthy(xatIsDefunHead(head(sg0))) ? pairp(tail(sg0)) : null)
                : null
            )
            : null
        )
        : null
    );
    const nm = (al_truthy(defp) ? xatDefHdrSym(head(tail(sg0))) : (pairp(sg0) ? head(sg0) : null));
    const ps = (al_truthy(defp) ? (pairp(tail(tail(sg0))) ? nth(2n, sg0) : null) : (pairp(tail(sg0)) ? head(tail(sg0)) : null));
    if (((!(nm === null)) && symbolp(nm) && (!(ps === null)))) {
      const [ar, _var] = xatParamsFixedArity(ps, 0n);
      return xatAddTraitMethodsLoop(tail(sigs), mapPut(arities, al_str(nm), ar), cons(al_str(nm), names));
    } else {
      return xatAddTraitMethodsLoop(tail(sigs), arities, names);
    }
  }
}

/** Collect declared arities and symbol names for all top-level functions and structs in the compiler source. */
export function xatCollectAritiesLoop(forms: unknown, arities: unknown, names: unknown, tdecls: unknown): unknown {
  if ((pairp(forms) === null)) {
    return [arities, reverse(names)];
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      if ((al_truthy(xatIsDefunHead(head(f))) && pairp(tail(f)) && pairp(tail(tail(f))))) {
        const hsym = xatDefHdrSym(head(tail(f)));
        if ((!(hsym === null))) {
          const [ar, isVar] = xatParamsFixedArity(nth(2n, f), 0n);
          const nm = al_str(hsym);
          const a1 = mapPut(arities, nm, ar);
          const a2 = (al_truthy(isVar) ? mapPut(a1, xatVarfnKey(nm), true) : a1);
          return xatCollectAritiesLoop(tail(forms), a2, cons(nm, names), tdecls);
        } else {
          return xatCollectAritiesLoop(tail(forms), arities, names, tdecls);
        }
      } else if ((al_eq(head(f), sym("trait")) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        (!(xatTypeHdrSym(head(tail(f))) === null)))) {
        const [a1, n1] = xatAddTraitMethods(tail(tail(f)), arities, names);
        return xatCollectAritiesLoop(tail(forms), a1, n1, tdecls);
      } else if ((al_truthy(xatIsStructHead(head(f))) && pairp(tail(f)))) {
        const hsym = xatTypeHdrSym(head(tail(f)));
        if ((!(hsym === null))) {
          const nstr = stringDowncase(al_str(hsym));
          const tpset = xatHdrTparamsMap(head(tail(f)));
          const fields = xatStructFields(f, tpset, tdecls);
          const mkNm = ("make-" + nstr);
          const prNm = (nstr + "-p");
          const a0 = mapPut(mapPut(arities, mkNm, xatListLen(fields)), prNm, 1n);
          const n0 = cons(prNm, cons(mkNm, names));
          const [a1, n1] = xatAddStructFieldArities(nstr, fields, a0, n0);
          return xatCollectAritiesLoop(tail(forms), a1, n1, tdecls);
        } else {
          return xatCollectAritiesLoop(tail(forms), arities, names, tdecls);
        }
      } else {
        return xatCollectAritiesLoop(tail(forms), arities, names, tdecls);
      }
    } else {
      return xatCollectAritiesLoop(tail(forms), arities, names, tdecls);
    }
  }
}

/** Collect top-level `type` and `struct`/`defstruct` declared type names for namespace, uniqueness, and field-type checks. */
export function xatCollectTypeNamesLoop(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      if ((al_truthy(xatIsTypeHead(head(f))) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        (tail(tail(tail(f))) === null))) {
        const hsym = xatTypeHdrSym(head(tail(f)));
        if ((!(hsym === null))) {
          return xatCollectTypeNamesLoop(tail(forms), cons(stringDowncase(al_str(hsym)), acc));
        } else {
          return xatCollectTypeNamesLoop(tail(forms), acc);
        }
      } else if ((al_truthy(xatIsStructHead(head(f))) && pairp(tail(f)))) {
        const hsym = xatTypeHdrSym(head(tail(f)));
        if ((!(hsym === null))) {
          return xatCollectTypeNamesLoop(tail(forms), cons(stringDowncase(al_str(hsym)), acc));
        } else {
          return xatCollectTypeNamesLoop(tail(forms), acc);
        }
      } else if ((al_eq(head(f), sym("trait")) && pairp(tail(f)))) {
        const hsym = xatTypeHdrSym(head(tail(f)));
        if ((!(hsym === null))) {
          return xatCollectTypeNamesLoop(tail(forms), cons(stringDowncase(al_str(hsym)), acc));
        } else {
          return xatCollectTypeNamesLoop(tail(forms), acc);
        }
      } else {
        return xatCollectTypeNamesLoop(tail(forms), acc);
      }
    } else {
      return xatCollectTypeNamesLoop(tail(forms), acc);
    }
  }
}

/** Collect duplicate names within a top-level definition list so Phase 0 catches accidental redefinitions. */
export function xatFindDupNamesLoop(names: unknown, seen: unknown, bad: unknown): unknown {
  if ((pairp(names) === null)) {
    return reverse(bad);
  } else {
    const nm = head(names);
    if (seen.has(nm)) {
      return xatFindDupNamesLoop(tail(names), seen, cons(nm, bad));
    } else {
      return xatFindDupNamesLoop(tail(names), mapPut(seen, nm, true), bad);
    }
  }
}

/** Validate bare or typed parameter specs and bind their runtime variable names in the lexical scope map. */
export function xatAuditParams(params: unknown, bmap: unknown, fn: unknown, issues: unknown): unknown {
  if ((params === null)) {
    return [bmap, issues];
  } else if ((pairp(params) === null)) {
    return [bmap, cons((fn + ":bad_params"), issues)];
  } else if (al_truthy(xatRestMarkerP(head(params)))) {
    return xatAuditParams(tail(params), bmap, fn, issues);
  } else {
    const ps = xatParamSym(head(params));
    if ((ps === null)) {
      return xatAuditParams(tail(params), bmap, fn, cons((fn + ":bad_param"), issues));
    } else {
      return xatAuditParams(tail(params), mapPut(bmap, al_str(ps), true), fn, issues);
    }
  }
}

/** Push multiple sub-expressions paired with the same lexical bound map onto the static-audit work stack. */
export function xatPushSameBound(exprs: unknown, bmap: unknown, stk: unknown): unknown {
  if ((pairp(exprs) === null)) {
    return stk;
  } else {
    return xatPushSameBound(tail(exprs), bmap, cons(cons(head(exprs), bmap), stk));
  }
}

/** Validate parallel `let` binding pairs (bare or typed), scheduling RHSs under the outer scope while building the body scope. */
export function xatAuditLetBinds(bnds: unknown, oldb: unknown, newb: unknown, fn: unknown, stk: unknown, issues: unknown): unknown {
  if ((bnds === null)) {
    return [newb, stk, issues];
  } else if ((pairp(bnds) === null)) {
    return [newb, stk, cons((fn + ":bad_let"), issues)];
  } else {
    const b = head(bnds);
    const vsym = ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)) ? xatLetBindSym(head(b)) : null);
    if ((vsym === null)) {
      return xatAuditLetBinds(tail(bnds), oldb, newb, fn, stk, cons((fn + ":bad_let"), issues));
    } else {
      const vnm = al_str(vsym);
      const rhs = head(tail(b));
      return xatAuditLetBinds(tail(bnds), oldb, mapPut(newb, vnm, true), fn, cons(cons(rhs, oldb), stk), issues);
    }
  }
}

/** Validate sequential `let*` binding pairs (bare or typed), extending scope incrementally for each subsequent RHS. */
export function xatAuditLetstarBinds(bnds: unknown, curb: unknown, fn: unknown, stk: unknown, issues: unknown): unknown {
  if ((bnds === null)) {
    return [curb, stk, issues];
  } else if ((pairp(bnds) === null)) {
    return [curb, stk, cons((fn + ":bad_let*"), issues)];
  } else {
    const b = head(bnds);
    const vsym = ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)) ? xatLetBindSym(head(b)) : null);
    if ((vsym === null)) {
      return xatAuditLetstarBinds(tail(bnds), curb, fn, stk, cons((fn + ":bad_let*"), issues));
    } else {
      const vnm = al_str(vsym);
      const rhs = head(tail(b));
      return xatAuditLetstarBinds(tail(bnds), mapPut(curb, vnm, true), fn, cons(cons(rhs, curb), stk), issues);
    }
  }
}

/** Push all test and body forms from `cond` clauses onto the static-audit stack. */
export function xatAuditCondPush(cls: unknown, bmap: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xatAuditCondPush(tail(cls), bmap, xatPushSameBound(cl, bmap, stk));
    } else {
      return xatAuditCondPush(tail(cls), bmap, stk);
    }
  }
}

/** Push only the body expressions of `case` clauses (skipping literal keys) onto the static-audit stack. */
export function xatAuditCasePush(cls: unknown, bmap: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xatAuditCasePush(tail(cls), bmap, xatPushSameBound(tail(cl), bmap, stk));
    } else {
      return xatAuditCasePush(tail(cls), bmap, stk);
    }
  }
}

/**
 * Validate bare or typed `(x Type)` lambda parameter specs (rejecting duplicates and `!` unique types) into scope,
 * passing over the `&rest` marker so only its trailing binder enters the lambda's lexical scope.
 */
export function xatAuditLamParams(params: unknown, bmap: unknown, seen: unknown, fn: unknown, issues: unknown): unknown {
  if ((params === null)) {
    return [bmap, issues];
  } else if ((pairp(params) === null)) {
    return [bmap, cons((fn + ":bad_lambda"), issues)];
  } else if (al_truthy(xatRestMarkerP(head(params)))) {
    return xatAuditLamParams(tail(params), bmap, seen, fn, issues);
  } else {
    const ps = xatLamBindSym(head(params));
    if ((ps === null)) {
      return xatAuditLamParams(tail(params), bmap, seen, fn, cons((fn + ":bad_lambda"), issues));
    } else {
      const pnm = al_str(ps);
      if (seen.has(pnm)) {
        return xatAuditLamParams(tail(params), bmap, seen, fn, cons((fn + ":bad_lambda"), issues));
      } else {
        return xatAuditLamParams(tail(params), mapPut(bmap, pnm, true), mapPut(seen, pnm, true), fn, issues);
      }
    }
  }
}

/** Validate and bind bare or typed `(var Type)` target variable names of a `mv-let`/`bind` form. */
export function xatAuditMvVars(vars: unknown, bmap: unknown, seen: unknown, fn: unknown, issues: unknown): unknown {
  if ((vars === null)) {
    return [bmap, issues];
  } else if ((pairp(vars) === null)) {
    return [bmap, cons((fn + ":bad_mv_let"), issues)];
  } else {
    const vs = xatLamBindSym(head(vars));
    if ((vs === null)) {
      return xatAuditMvVars(tail(vars), bmap, seen, fn, cons((fn + ":bad_mv_let"), issues));
    } else {
      const vnm = al_str(vs);
      if (seen.has(vnm)) {
        return xatAuditMvVars(tail(vars), bmap, seen, fn, cons((fn + ":bad_mv_let"), issues));
      } else {
        return xatAuditMvVars(tail(vars), mapPut(bmap, vnm, true), mapPut(seen, vnm, true), fn, issues);
      }
    }
  }
}

/** Reject special forms that cannot legally appear as `->>` thread steps during static auditing. */
export function xatThreadBadHeadP(h: unknown): unknown {
  return (
    al_equal(h, "quote") ||
    (
      al_equal(h, "__xa_vec_lit") ||
      (
        al_equal(h, "if") ||
        (
          al_equal(h, "cond") ||
          (
            al_equal(h, "case") ||
            (
              al_equal(h, "match") ||
              (
                al_equal(h, "recv-match") ||
                (
                  al_equal(h, "if-some") ||
                  (
                    al_equal(h, "when-some") ||
                    (
                      al_equal(h, "if-match") ||
                      (
                        al_equal(h, "when-match") ||
                        (
                          al_equal(h, "pack-dyn") ||
                          (
                            al_equal(h, "let") ||
                            (
                              al_equal(h, "let*") ||
                              (
                                al_equal(h, "par-let") ||
                                (
                                  al_equal(h, "mv-let") ||
                                  (
                                    al_equal(h, "bind") ||
                                    (
                                      al_equal(h, "lambda") ||
                                      (
                                        al_equal(h, "progn") ||
                                        (
                                          al_equal(h, "and") ||
                                          (
                                            al_equal(h, "or") ||
                                            (
                                              al_equal(h, "def") ||
                                              (
                                                al_equal(h, "defun") ||
                                                (
                                                  al_equal(h, "def-") ||
                                                  (
                                                    al_equal(h, "defun-local") ||
                                                    (
                                                      al_equal(h, "struct") ||
                                                      (
                                                        al_equal(h, "defstruct") ||
                                                        (
                                                          al_equal(h, "data") ||
                                                          (
                                                            al_equal(h, "module") ||
                                                            (
                                                              al_equal(h, "import") ||
                                                              (
                                                                al_equal(h, "export") ||
                                                                (
                                                                  al_equal(h, "setq") ||
                                                                  (
                                                                    al_equal(h, "defvar") ||
                                                                    (
                                                                      al_equal(h, "while") ||
                                                                      (
                                                                        al_equal(h, "with-arena") ||
                                                                        (
                                                                          al_equal(h, "catch-return") ||
                                                                          (
                                                                            al_equal(h, "return-val") ||
                                                                            (
                                                                              al_equal(h, "values") ||
                                                                              (
                                                                                al_equal(h, "future") ||
                                                                                (
                                                                                  al_equal(h, "map") ||
                                                                                  (
                                                                                    al_equal(h, "->>") ||
                                                                                    (
                                                                                      al_equal(h, "quasiquote") ||
                                                                                      (
                                                                                        al_equal(h, "unquote") ||
                                                                                        (al_equal(h, "unquote-splicing") || (al_equal(h, "defmacro") || al_equal(h, "newtype")))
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

/** Check that a list is nil-terminated rather than dotted. */
export function xatProperListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xatProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Audit each `->>` pipeline step for valid heads, no local shadowing, and exact arity (+1 threaded arg). */
export function xatAuditThreadSteps(fn: unknown, steps: unknown, bound: unknown, arities: unknown, builtins: unknown, stk: unknown, issues: unknown): unknown {
  if ((steps === null)) {
    return [stk, issues];
  } else if ((!pairp(steps))) {
    return [stk, cons((fn + ":bad_thread"), issues)];
  } else {
    const st = head(steps);
    if (symbolp(st)) {
      const sh = al_str(st);
      const iss1 = (((st === null) || al_truthy(xatThreadBadHeadP(sh))) ? cons((fn + ":bad_thread:" + sh), issues) : (bound.has(sh) ? cons((fn + ":call_local:" + sh), issues) : (arities.has(sh) ? (al_truthy(xatArityCallOkP(sh, 1n, arities)) ? issues : cons((fn + ":arity:" + sh), issues)) : (builtins.has(sh) ? issues : cons((fn + ":unknown:" + sh), issues)))));
      return xatAuditThreadSteps(fn, tail(steps), bound, arities, builtins, stk, iss1);
    } else if ((pairp(st) && al_truthy(xatProperListP(st)))) {
      const shd = head(st);
      const sargs = tail(st);
      if ((symbolp(shd) === null)) {
        return xatAuditThreadSteps(fn, tail(steps), bound, arities, builtins, xatPushSameBound(sargs, bound, stk), cons((fn + ":non_sym_head"), issues));
      } else {
        const sh = al_str(shd);
        const iss1 = (((shd === null) || al_truthy(xatThreadBadHeadP(sh))) ? cons((fn + ":bad_thread:" + sh), issues) : (bound.has(sh) ? cons((fn + ":call_local:" + sh), issues) : (arities.has(sh) ? (
          al_truthy(xatArityCallOkP(sh, al_wrap((xatListLen(sargs) + 1n)), arities))
            ? issues
            : cons((fn + ":arity:" + sh), issues)
        ) : (builtins.has(sh) ? issues : cons((fn + ":unknown:" + sh), issues)))));
        return xatAuditThreadSteps(fn, tail(steps), bound, arities, builtins, xatPushSameBound(sargs, bound, stk), iss1);
      }
    } else {
      return xatAuditThreadSteps(fn, tail(steps), bound, arities, builtins, stk, cons((fn + ":bad_thread"), issues));
    }
  }
}

/** Walk a quasiquoted template and push only depth-0 `unquote`/`unquote-splicing` expressions for auditing. */
export function xatPushQqUnq(qstk: unknown, bound: unknown, out: unknown): unknown {
  if ((qstk === null)) {
    return out;
  } else {
    const it = head(qstk);
    const rem = tail(qstk);
    const e = head(it);
    const d = tail(it);
    if ((pairp(e) === null)) {
      return xatPushQqUnq(rem, bound, out);
    } else {
      const hd = head(e);
      const tl = tail(e);
      if ((symbolp(hd) &&
        (al_equal(al_str(hd), "unquote") || al_equal(al_str(hd), "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if ((d === 0n)) {
          return xatPushQqUnq(rem, bound, cons(cons(head(tl), bound), out));
        } else {
          return xatPushQqUnq(cons(cons(head(tl), al_wrap((d - 1n))), rem), bound, out);
        }
      } else if ((symbolp(hd) && al_equal(al_str(hd), "quasiquote") && pairp(tl) && (tail(tl) === null))) {
        return xatPushQqUnq(cons(cons(head(tl), al_wrap((d + 1n))), rem), bound, out);
      } else {
        return xatPushQqUnq(cons(cons(hd, d), cons(cons(tl, d), rem)), bound, out);
      }
    }
  }
}

/** Explicit-stack static auditor checking unbound vars, unknown calls, arity mismatches, and form syntax. */
export function xatAuditWalk(fn: unknown, stk: unknown, arities: unknown, builtins: unknown, specials: unknown, issues: unknown): unknown {
  if ((stk === null)) {
    return issues;
  } else {
    const job = head(stk);
    const rem = tail(stk);
    const expr = head(job);
    const bound = tail(job);
    if (((expr === null) || al_eq(expr, true) || numberp(expr) || stringp(expr))) {
      return xatAuditWalk(fn, rem, arities, builtins, specials, issues);
    } else if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((bound.has(nm) ||
        arities.has(nm) ||
        builtins.has(nm) ||
        al_equal(nm, "t") ||
        al_equal(nm, "nil"))) {
        return xatAuditWalk(fn, rem, arities, builtins, specials, issues);
      } else {
        return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":unbound:" + nm), issues));
      }
    } else if ((pairp(expr) === null)) {
      return xatAuditWalk(fn, rem, arities, builtins, specials, issues);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":non_sym_head"), issues));
      } else {
        const h = al_str(hd);
        if (al_equal(h, "quote")) {
          return xatAuditWalk(fn, rem, arities, builtins, specials, issues);
        } else if (al_equal(h, "quasiquote")) {
          const s1 = (pairp(args) ? xatPushQqUnq([cons(head(args), 0n)], bound, rem) : rem);
          return xatAuditWalk(fn, s1, arities, builtins, specials, issues);
        } else if ((al_equal(h, "let") || al_equal(h, "par-let"))) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (!al_truthy(xatProperListP(tail(args)))))) {
            return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":bad_" + h), issues));
          } else {
            const [nb, stk1, iss1] = xatAuditLetBinds(head(args), bound, bound, fn, rem, issues);
            return xatAuditWalk(fn, xatPushSameBound(tail(args), nb, stk1), arities, builtins, specials, iss1);
          }
        } else if (al_equal(h, "let*")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (!al_truthy(xatProperListP(tail(args)))))) {
            return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":bad_let*"), issues));
          } else {
            const [nb, stk1, iss1] = xatAuditLetstarBinds(head(args), bound, fn, rem, issues);
            return xatAuditWalk(fn, xatPushSameBound(tail(args), nb, stk1), arities, builtins, specials, iss1);
          }
        } else if ((al_equal(h, "mv-let") || al_equal(h, "bind"))) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (pairp(tail(tail(args))) === null) ||
            (!al_truthy(xatProperListP(tail(tail(args))))))) {
            return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":bad_mv_let"), issues));
          } else {
            const [nb, iss1] = xatAuditMvVars(head(args), bound, new Map(), fn, issues);
            return xatAuditWalk(fn, cons(cons(head(tail(args)), bound), xatPushSameBound(tail(tail(args)), nb, rem)), arities, builtins, specials, iss1);
          }
        } else if (al_equal(h, "lambda")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (!al_truthy(xatProperListP(tail(args)))))) {
            return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":bad_lambda"), issues));
          } else {
            const [nb, iss1] = xatAuditLamParams(head(args), bound, new Map(), fn, issues);
            const rest = tail(args);
            const hasArrow = (
              pairp(rest) &&
              (symbolp(head(rest)) && (al_equal(al_str(head(rest)), "->") && pairp(tail(rest))))
            );
            if ((al_truthy(hasArrow) &&
              ((pairp(tail(tail(rest))) === null) || al_truthy(xatTypeIsUniqueP(head(tail(rest))))))) {
              return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":bad_lambda"), iss1));
            } else {
              return xatAuditWalk(fn, xatPushSameBound(xatLambdaBody(rest), nb, rem), arities, builtins, specials, iss1);
            }
          }
        } else if (al_equal(h, "cond")) {
          return xatAuditWalk(fn, xatAuditCondPush(args, bound, rem), arities, builtins, specials, issues);
        } else if (al_equal(h, "case")) {
          if ((pairp(args) === null)) {
            return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":bad_case"), issues));
          } else {
            return xatAuditWalk(fn, cons(cons(head(args), bound), xatAuditCasePush(tail(args), bound, rem)), arities, builtins, specials, issues);
          }
        } else if (al_equal(h, "->>")) {
          if (((pairp(args) === null) || (!al_truthy(xatProperListP(args))))) {
            return xatAuditWalk(fn, rem, arities, builtins, specials, cons((fn + ":bad_thread"), issues));
          } else {
            const [stk1, iss1] = xatAuditThreadSteps(fn, tail(args), bound, arities, builtins, cons(cons(head(args), bound), rem), issues);
            return xatAuditWalk(fn, stk1, arities, builtins, specials, iss1);
          }
        } else if (specials.has(h)) {
          return xatAuditWalk(fn, xatPushSameBound(args, bound, rem), arities, builtins, specials, issues);
        } else {
          const arity = (arities.get(h) ?? null);
          const iss1 = (bound.has(h) ? cons((fn + ":call_local:" + h), issues) : ((!(arity === null)) ? (
            al_truthy(xatArityCallOkP(h, xatListLen(args), arities))
              ? issues
              : cons((fn + ":arity:" + h), issues)
          ) : (builtins.has(h) ? issues : cons((fn + ":unknown:" + h), issues))));
          return xatAuditWalk(fn, xatPushSameBound(args, bound, rem), arities, builtins, specials, iss1);
        }
      }
    }
  }
}

/** Run `xat-audit-walk` across every top-level function body in the assembled compiler source and validate `type` declarations. */
export function xatStaticAuditLoop(forms: unknown, arities: unknown, builtins: unknown, specials: unknown, issues: unknown): unknown {
  if ((forms === null)) {
    return reverse(issues);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      if (al_truthy(xatIsDefunHead(head(f)))) {
        const hsym = (
          (pairp(tail(f)) && pairp(tail(tail(f))) && pairp(tail(tail(tail(f)))))
            ? xatDefHdrSym(head(tail(f)))
            : null
        );
        if ((hsym === null)) {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, cons("def:bad_hdr", issues));
        } else {
          const fn = al_str(hsym);
          const [b0, iss0] = xatAuditParams(nth(2n, f), new Map(), fn, issues);
          const body = xatDefunBody(f);
          const iss0b = (al_truthy(xatProperListP(body)) ? iss0 : cons((fn + ":bad_body"), iss0));
          const stk = xatPushSameBound(body, b0, null);
          const iss1 = xatAuditWalk(fn, stk, arities, builtins, specials, iss0b);
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, iss1);
        }
      } else if (al_truthy(xatIsTypeHead(head(f)))) {
        if ((pairp(tail(f)) &&
          pairp(tail(tail(f))) &&
          (tail(tail(tail(f))) === null) &&
          (!(xatTypeHdrSym(head(tail(f))) === null)))) {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, issues);
        } else {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, cons("type:bad_decl", issues));
        }
      } else if (al_truthy(xatIsStructHead(head(f)))) {
        if ((pairp(tail(f)) && (!(xatTypeHdrSym(head(tail(f))) === null)))) {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, issues);
        } else {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, cons("struct:bad_hdr", issues));
        }
      } else if (al_eq(head(f), sym("data"))) {
        if ((pairp(tail(f)) && (!(xatTypeHdrSym(head(tail(f))) === null)))) {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, issues);
        } else {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, cons("data:bad_hdr", issues));
        }
      } else if (al_eq(head(f), sym("trait"))) {
        if ((pairp(tail(f)) &&
          pairp(head(tail(f))) &&
          (!(xatTypeHdrSym(head(tail(f))) === null)) &&
          pairp(tail(tail(f))) &&
          al_truthy(xatTraitSigsOkP(tail(tail(f)))))) {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, xatAuditTraitDefaults(xatTraitMembers(tail(tail(f)), null), arities, builtins, specials, issues));
        } else {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, cons("trait:bad_hdr", issues));
        }
      } else if (al_eq(head(f), sym("impl"))) {
        const ih = xatImplHdr(f);
        if ((pairp(ih) &&
          (xatListLen(ih) === 2n) &&
          (!(head(ih) === null)) &&
          symbolp(head(ih)) &&
          (!(head(tail(ih)) === null)) &&
          (symbolp(head(tail(ih))) ||
            (pairp(head(tail(ih))) && symbolp(head(head(tail(ih)))) && (!(head(head(tail(ih))) === null)))) &&
          pairp(xatImplClausesOf(f)))) {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, xatAuditImplClauses(xatImplClausesOf(f), arities, builtins, specials, issues));
        } else {
          return xatStaticAuditLoop(tail(forms), arities, builtins, specials, cons("impl:bad_hdr", issues));
        }
      } else {
        return xatStaticAuditLoop(tail(forms), arities, builtins, specials, issues);
      }
    } else {
      return xatStaticAuditLoop(tail(forms), arities, builtins, specials, issues);
    }
  }
}

/**
 * Audit the Wave-T11 default method bodies of a trait declaration exactly like impl methods, skipping the bare
 * method signatures beside them (a signature declares no body to audit).
 */
export function xatAuditTraitDefaults(ms: unknown, arities: unknown, builtins: unknown, specials: unknown, issues: unknown): unknown {
  if ((pairp(ms) === null)) {
    return issues;
  } else if ((pairp(head(ms)) && symbolp(head(head(ms))) && al_truthy(xatIsTraitDefHead(head(head(ms)))))) {
    return xatAuditTraitDefaults(tail(ms), arities, builtins, specials, xatAuditImplClauses([head(ms)], arities, builtins, specials, issues));
  } else {
    return xatAuditTraitDefaults(tail(ms), arities, builtins, specials, issues);
  }
}

/**
 * Audit the method clauses of a Wave-T9C impl declaration exactly like top-level defs: typed parameters bind the
 * body scope, bodies must be proper lists, and every callee must be a known definition or builtin.
 */
export function xatAuditImplClauses(cls: unknown, arities: unknown, builtins: unknown, specials: unknown, issues: unknown): unknown {
  if ((pairp(cls) === null)) {
    return issues;
  } else {
    const f = head(cls);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_truthy(xatIsDefunHead(head(f))) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))) &&
      pairp(tail(tail(tail(f)))) &&
      (!(xatDefHdrSym(head(tail(f))) === null)))) {
      const fn = al_str(xatDefHdrSym(head(tail(f))));
      const [b0, iss0] = xatAuditParams(nth(2n, f), new Map(), fn, issues);
      const body = xatDefunBody(f);
      const iss0b = (al_truthy(xatProperListP(body)) ? iss0 : cons((fn + ":bad_body"), iss0));
      const stk = xatPushSameBound(body, b0, null);
      return xatAuditImplClauses(tail(cls), arities, builtins, specials, xatAuditWalk(fn, stk, arities, builtins, specials, iss0b));
    } else {
      return xatAuditImplClauses(tail(cls), arities, builtins, specials, cons("impl:bad_method", issues));
    }
  }
}

/**
 * Validate the `(m ((x a) ...) -> T [!eff])` shape of every trait method signature, accepting the Wave-T11
 * `:super <spec>` entries and default `(def m ((x a) ...) -> T body)` methods a trait body may carry.
 */
export function xatTraitSigsOkP(sigs: unknown): unknown {
  return xatTraitSigsOkLoop(xatTraitMembers(sigs, null));
}

/** Check the shape of every `:super`-filtered trait body entry. */
export function xatTraitSigsOkLoop(sigs: unknown): unknown {
  if ((sigs === null)) {
    return true;
  } else if ((!pairp(sigs))) {
    return null;
  } else {
    const sg = head(sigs);
    return (
      pairp(sg)
        ? (
          al_truthy(xatProperListP(sg))
            ? (
              (!(head(sg) === null))
                ? (
                  symbolp(head(sg))
                    ? (
                      pairp(tail(sg))
                        ? (
                          al_truthy((
                            al_truthy(xatIsDefunHead(head(sg)))
                              ? (
                                (!(xatDefHdrSym(head(tail(sg))) === null))
                                  ? (
                                    pairp(tail(tail(sg)))
                                      ? (al_truthy(xatProperListP(nth(2n, sg))) ? al_bool((xatListLen(sg) >= 4n)) : null)
                                      : null
                                  )
                                  : null
                              )
                              : (
                                al_truthy(xatProperListP(head(tail(sg))))
                                  ? (pairp(head(tail(sg))) && al_bool((xatListLen(sg) >= 4n)))
                                  : null
                              )
                          ))
                            ? xatTraitSigsOkLoop(tail(sigs))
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
  }
}

/** Entry point for the Phase 0 static-analysis audit over all parsed compiler forms. */
export function xatStaticAudit(forms: unknown, arities: unknown): unknown {
  return xatStaticAuditLoop(forms, arities, xatStage0BuiltinsMap(), xatSpecialsMap(), null);
}

/** Push only compound expressions: the tail auditor cannot find a direct call in an atom. */
export function xatTrPushAll(xs: unknown, flag: unknown, stk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return stk;
  } else {
    const expr = head(xs);
    return xatTrPushAll(tail(xs), flag, (pairp(expr) ? cons(cons(expr, flag), stk) : stk));
  }
}

/** Push a sequential body onto the tail-recursion stack with only the final form inheriting tail position. */
export function xatTrPushSeq(xs: unknown, tailFlag: unknown, stk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return stk;
  } else if ((pairp(tail(xs)) === null)) {
    return cons(cons(head(xs), tailFlag), stk);
  } else {
    return xatTrPushSeq(tail(xs), tailFlag, cons(cons(head(xs), null), stk));
  }
}

/** Push `let`/`let*` binding RHSs onto the tail-recursion stack marked non-tail. */
export function xatTrPushLetRhss(bnds: unknown, stk: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return stk;
  } else {
    const b = head(bnds);
    return xatTrPushLetRhss(tail(bnds), ((pairp(b) && pairp(tail(b))) ? cons(cons(head(tail(b)), null), stk) : stk));
  }
}

/** Push `cond` tests (non-tail) and clause bodies (inheriting tail status) onto the tail-recursion stack. */
export function xatTrPushCond(cls: unknown, tailFlag: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xatTrPushCond(tail(cls), tailFlag, stk);
    } else {
      const __th_1 = stk;
      const __th_2 = cons(cons(head(cl), null), __th_1);
      const __th_3 = xatTrPushSeq(tail(cl), tailFlag, __th_2);
      return xatTrPushCond(tail(cls), tailFlag, __th_3);
    }
  }
}

/** Push `case` clause bodies onto the tail-recursion stack preserving tail status. */
export function xatTrPushCase(cls: unknown, tailFlag: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xatTrPushCase(tail(cls), tailFlag, stk);
    } else {
      return xatTrPushCase(tail(cls), tailFlag, xatTrPushSeq(tail(cl), tailFlag, stk));
    }
  }
}

/** Push `->>` steps onto the tail-recursion stack with only the final step inheriting tail position. */
export function xatTrPushThreadSteps(steps: unknown, tailFlag: unknown, stk: unknown): unknown {
  if ((pairp(steps) === null)) {
    return stk;
  } else {
    const st = head(steps);
    const form = (symbolp(st) ? [st] : st);
    const tf = ((pairp(tail(steps)) === null) ? tailFlag : null);
    return xatTrPushThreadSteps(tail(steps), tailFlag, cons(cons(form, tf), stk));
  }
}

/** Push the initial expression and steps of a `->>` pipeline onto the tail-recursion audit stack. */
export function xatTrPushThread(args: unknown, tailFlag: unknown, stk: unknown): unknown {
  if ((pairp(args) === null)) {
    return stk;
  } else if ((pairp(tail(args)) === null)) {
    return cons(cons(head(args), tailFlag), stk);
  } else {
    return xatTrPushThreadSteps(tail(args), tailFlag, cons(cons(head(args), null), stk));
  }
}

/** Explicit-stack check returning true if a function contains any direct self-call outside tail position. */
export function xatTrWalk(fn: unknown, stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const job = head(stk);
    const rem = tail(stk);
    const expr = head(job);
    const inTail = tail(job);
    if ((pairp(expr) === null)) {
      return xatTrWalk(fn, rem);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xatTrWalk(fn, xatTrPushAll(expr, null, rem));
      } else {
        const h = al_str(hd);
        if (al_equal(h, "quote")) {
          return xatTrWalk(fn, rem);
        } else if (al_equal(h, "quasiquote")) {
          const s1 = (pairp(args) ? xatPushQqUnq([cons(head(args), 0n)], null, rem) : rem);
          return xatTrWalk(fn, s1);
        } else if (al_equal(h, "if")) {
          const s1 = cons(cons(head(args), null), rem);
          const s2 = (pairp(tail(args)) ? cons(cons(head(tail(args)), inTail), s1) : s1);
          const s3 = (pairp(tail(tail(args))) ? cons(cons(nth(2n, args), inTail), s2) : s2);
          return xatTrWalk(fn, s3);
        } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
          const __th_1 = rem;
          const __th_2 = xatTrPushLetRhss(head(args), __th_1);
          const __th_3 = xatTrPushSeq(tail(args), inTail, __th_2);
          return xatTrWalk(fn, __th_3);
        } else if ((al_equal(h, "mv-let") || al_equal(h, "bind"))) {
          const s1 = (pairp(tail(args)) ? cons(cons(head(tail(args)), null), rem) : rem);
          const s2 = (pairp(tail(args)) ? xatTrPushSeq(tail(tail(args)), inTail, s1) : s1);
          return xatTrWalk(fn, s2);
        } else if ((al_equal(h, "progn") || al_equal(h, "and") || al_equal(h, "or"))) {
          return xatTrWalk(fn, xatTrPushSeq(args, inTail, rem));
        } else if (al_equal(h, "cond")) {
          return xatTrWalk(fn, xatTrPushCond(args, inTail, rem));
        } else if (al_equal(h, "case")) {
          const s1 = (pairp(args) ? cons(cons(head(args), null), rem) : rem);
          const s2 = (pairp(args) ? xatTrPushCase(tail(args), inTail, s1) : s1);
          return xatTrWalk(fn, s2);
        } else if (al_equal(h, "lambda")) {
          return xatTrWalk(fn, xatTrPushAll(xatLambdaBody(tail(args)), null, rem));
        } else if (al_equal(h, "->>")) {
          return xatTrWalk(fn, xatTrPushThread(args, inTail, rem));
        } else if ((al_equal(h, fn) && (inTail === null))) {
          return true;
        } else {
          return xatTrWalk(fn, xatTrPushAll(args, null, rem));
        }
      }
    }
  }
}

/**
 * Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant.
 * Audit the method clauses of an impl declaration for direct non-tail self-recursion, like any top-level def.
 */
export function xatTrImplClauses(cls: unknown, bad: unknown): unknown {
  if ((pairp(cls) === null)) {
    return bad;
  } else {
    const f = head(cls);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_truthy(xatIsDefunHead(head(f))) &&
      pairp(tail(f)) &&
      (!(xatDefHdrSym(head(tail(f))) === null)))) {
      const fn = al_str(xatDefHdrSym(head(tail(f))));
      const body = xatDefunBody(f);
      return xatTrImplClauses(tail(cls), (al_truthy(xatTrWalk(fn, xatTrPushSeq(body, true, null))) ? cons(fn, bad) : bad));
    } else {
      return xatTrImplClauses(tail(cls), bad);
    }
  }
}

/** Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant, impl methods included. */
export function xatAuditTailRecLoop(forms: unknown, bad: unknown): unknown {
  if ((forms === null)) {
    return reverse(bad);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_eq(head(f), sym("impl")) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      return xatAuditTailRecLoop(tail(forms), xatTrImplClauses(xatImplClausesOf(f), bad));
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_eq(head(f), sym("trait")) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      return xatAuditTailRecLoop(tail(forms), xatTrImplClauses(xatTraitMembers(tail(tail(f)), null), bad));
    } else if ((pairp(f) && symbolp(head(f)) && al_truthy(xatIsDefunHead(head(f))) && pairp(tail(f)))) {
      const hsym = xatDefHdrSym(head(tail(f)));
      if ((hsym === null)) {
        return xatAuditTailRecLoop(tail(forms), bad);
      } else {
        const fn = al_str(hsym);
        const body = xatDefunBody(f);
        const stk = xatTrPushSeq(body, true, null);
        if (al_truthy(xatTrWalk(fn, stk))) {
          return xatAuditTailRecLoop(tail(forms), cons(fn, bad));
        } else {
          return xatAuditTailRecLoop(tail(forms), bad);
        }
      }
    } else {
      return xatAuditTailRecLoop(tail(forms), bad);
    }
  }
}

/** Entry point verifying zero non-tail direct self-recursion across the compiler source. */
export function xatAuditTailRec(forms: unknown): unknown {
  return xatAuditTailRecLoop(forms, null);
}

/** Collect any compiler definition violating the strict `xa-` / `make-xa-` namespace prefix invariant. */
export function xatCheckNsLoop(names: unknown, bad: unknown): unknown {
  if ((pairp(names) === null)) {
    return reverse(bad);
  } else {
    const d = head(names);
    if ((al_truthy(xatStartswith(d, "xa-")) || al_truthy(xatStartswith(d, "make-xa-")))) {
      return xatCheckNsLoop(tail(names), bad);
    } else {
      return xatCheckNsLoop(tail(names), cons(d, bad));
    }
  }
}

/** Collect any `type`/`struct` declaration name violating the strict `xa-` namespace prefix (disallowing `make-xa-`). */
export function xatCheckTypeNsLoop(tnames: unknown, bad: unknown): unknown {
  if ((pairp(tnames) === null)) {
    return reverse(bad);
  } else {
    const d = head(tnames);
    if (al_truthy(xatStartswith(d, "xa-"))) {
      return xatCheckTypeNsLoop(tail(tnames), bad);
    } else {
      return xatCheckTypeNsLoop(tail(tnames), cons(d, bad));
    }
  }
}

/** Advance past ASCII spaces and tabs when scanning sibling tool files for top-level definitions. */
export function xatSkipSp(s: unknown, idx: unknown, n: unknown): unknown {
  if ((idx >= n)) {
    return idx;
  } else {
    const cc = al_at(s, idx);
    if (((cc === 32n) || (cc === 9n))) {
      return xatSkipSp(s, al_wrap((idx + 1n)), n);
    } else {
      return idx;
    }
  }
}

/** Scan to the end of a symbol token in raw source text for fast tool-defun harvesting. */
export function xatScanSymEnd(s: unknown, idx: unknown, n: unknown): unknown {
  if ((idx >= n)) {
    return idx;
  } else {
    const cc = al_at(s, idx);
    if (((cc === 32n) || (cc === 9n) || (cc === 10n) || (cc === 13n) || (cc === 40n) || (cc === 41n))) {
      return idx;
    } else {
      return xatScanSymEnd(s, al_wrap((idx + 1n)), n);
    }
  }
}

/** Advance past whitespace and an optional `(` so generic `(def (name a) ...)` tool headers scan `name`. */
export function xatScanDefNameStart(s: unknown, idx: unknown, n: unknown): unknown {
  const i0 = xatSkipSp(s, idx, n);
  if (((i0 < n) && (al_at(s, i0) === 40n))) {
    return xatSkipSp(s, al_wrap((i0 + 1n)), n);
  } else {
    return i0;
  }
}

/** Record a definition at `(`, recognizing the same four literal heads in one scan. */
export function xatScanDefAt(txt: unknown, pos: unknown, n: unknown, fname: unknown, sibMap: unknown): unknown {
  const kwLen = (al_truthy(stringEqAt(txt, pos, "(def ")) ? 5n : (al_truthy(stringEqAt(txt, pos, "(defun ")) ? 7n : (al_truthy(stringEqAt(txt, pos, "(defun-local ")) ? 13n : (al_truthy(stringEqAt(txt, pos, "(def- ")) ? 6n : 0n))));
  if ((kwLen === 0n)) {
    return sibMap;
  } else {
    const st = xatScanDefNameStart(txt, al_wrap((pos + kwLen)), n);
    const en = xatScanSymEnd(txt, st, n);
    if ((en > st)) {
      const nm = stringDowncase(al_sub(txt, st, en));
      if (sibMap.has(nm)) {
        return sibMap;
      } else {
        return mapPut(sibMap, nm, fname);
      }
    } else {
      return sibMap;
    }
  }
}

/** Walk all newline-anchored definition candidates, preserving the first file for each name. */
export function xatScanDefLines(txt: unknown, pos: unknown, n: unknown, fname: unknown, sibMap: unknown): unknown {
  const hit = stringFind(txt, "\n(def", pos);
  if ((hit < 0n)) {
    return sibMap;
  } else {
    const start = al_wrap((hit + 1n));
    return xatScanDefLines(txt, start, n, fname, xatScanDefAt(txt, start, n, fname, sibMap));
  }
}

/** Harvest definition names at byte zero and after newlines without rescanning for each head. */
export function xatScanFileDefuns(txt: unknown, fname: unknown, sibMap: unknown): unknown {
  const n = al_len(txt);
  return xatScanDefLines(txt, 0n, n, fname, xatScanDefAt(txt, 0n, n, fname, sibMap));
}

/** Scan every `.aln` file of one tools directory into a map of tool defun names to detect collisions with `src/`. */
/** @caps !fs-ro */
export function xatScanSiblingsLoop(parentDir: unknown, files: unknown, sibMap: unknown, fcnt: unknown): unknown {
  if ((files === null)) {
    return [sibMap, fcnt];
  } else {
    const fn = head(files);
    if (al_truthy(xatEndswith(fn, ".aln"))) {
      const p = xatPathJoin(parentDir, fn);
      const st = sysStat(p);
      if (((!(st === null)) && (nth(3n, st) === null))) {
        const m2 = xatScanFileDefuns(readFile(p), fn, sibMap);
        return xatScanSiblingsLoop(parentDir, tail(files), m2, al_wrap((fcnt + 1n)));
      } else {
        return xatScanSiblingsLoop(parentDir, tail(files), sibMap, fcnt);
      }
    } else {
      return xatScanSiblingsLoop(parentDir, tail(files), sibMap, fcnt);
    }
  }
}

/**
 * Fold xat-scan-siblings-loop over every `tools/<subdir>` shard directory (tools/cli holds the macOS compiler
 * entrypoint and tools/scripts holds standalone scripts, so both are skipped), so future tool shards are collision-checked.
 */
/** @caps !fs-ro */
export function xatScanToolSubdirsLoop(toolsDir: unknown, entries: unknown, sibMap: unknown, fcnt: unknown): unknown {
  if ((entries === null)) {
    return [sibMap, fcnt];
  } else {
    const e = head(entries);
    const p = xatPathJoin(toolsDir, e);
    const st = (
      (al_equal(e, "cli") || al_equal(e, "scripts") || al_truthy(xatStartswith(e, ".")))
        ? null
        : sysStat(p)
    );
    if (((!(st === null)) && al_truthy(nth(3n, st)))) {
      const [m2, c2] = xatScanSiblingsLoop(p, sysReaddir(p), sibMap, fcnt);
      return xatScanToolSubdirsLoop(toolsDir, tail(entries), m2, c2);
    } else {
      return xatScanToolSubdirsLoop(toolsDir, tail(entries), sibMap, fcnt);
    }
  }
}

/** Report any compiler `src/` definition name that collides with a `tools/ *.aln` definition. */
export function xatFindCollisionsLoop(names: unknown, sibMap: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const d = head(names);
    if (sibMap.has(d)) {
      return xatFindCollisionsLoop(tail(names), sibMap, cons((d + "@" + (sibMap.get(d) ?? null)), acc));
    } else {
      return xatFindCollisionsLoop(tail(names), sibMap, acc);
    }
  }
}

/**
 * Embedded-stdlib parity: the xa-std-* names defined by src/xa_stdlib.aln must equal
 * those of the backtick-encoded chunks in src/xa_stdlib_embed.aln (xa-prep-embed-std
 * rejects the compiler's own source otherwise).
 * Recursively collect all string literals inside a parsed `xa-std-*-chunks` definition form.
 */
export function xatCollectStrs(f: unknown, acc: unknown): unknown {
  if (stringp(f)) {
    return cons(f, acc);
  } else if (pairp(f)) {
    return xatCollectStrs(tail(f), xatCollectStrs(head(f), acc));
  } else {
    return acc;
  }
}

/**
 * Collect, in source order, every top-level def form whose name starts with the given prefix (e.g. `xa-std-embedded-chunks`).
 * Lets `xa_stdlib_embed.aln` split its embedded chunks across multiple helper defs (`xa-std-embedded-chunks`,
 * `xa-std-embedded-chunks-a`, `xa-std-embedded-chunks-b`, etc.) without losing byte-parity in Phase 0.
 */
export function xatFindDefFormsByPrefix(forms: unknown, prefix: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const hsym = (
      (pairp(f) && pairp(tail(f)) && symbolp(head(f)) && al_truthy(xatIsDefunHead(head(f))))
        ? xatDefHdrSym(nth(1n, f))
        : null
    );
    const hit = ((!(hsym === null)) ? xatStartswith(al_str(hsym), prefix) : null);
    return xatFindDefFormsByPrefix(tail(forms), prefix, (al_truthy(hit) ? cons(f, acc) : acc));
  }
}

/** Fold `xat-collect-strs` over a list of def forms, preserving source order of the collected string literals. */
export function xatCollectStrsForms(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    return xatCollectStrsForms(tail(forms), xatCollectStrs(head(forms), acc));
  }
}

/** Decode escaped parens in runs, allocating one substring per run rather than one per byte. */
export function xatDecodeEmb(s: unknown, i: unknown, n: unknown, tick: unknown, dollar: unknown, acc: unknown): unknown {
  const hit = ((tick < 0n) ? dollar : (((dollar < 0n) || (tick < dollar)) ? tick : dollar));
  if ((hit < 0n)) {
    return bytesConcat(reverse(cons(al_sub(s, i, n), acc)));
  } else {
    const next = al_wrap((hit + 1n));
    const tickP = al_bool((hit === tick));
    const acc2 = cons((al_truthy(tickP) ? "(" : ")"), cons(al_sub(s, i, hit), acc));
    return xatDecodeEmb(s, next, n, (al_truthy(tickP) ? bytesFindByte(s, next, 96n) : tick), (al_truthy(tickP) ? dollar : bytesFindByte(s, next, 36n)), acc2);
  }
}

/** Extract all `xa-std-*` definition names from parsed stdlib forms. */
export function xatStdDefNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && pairp(tail(f)) && symbolp(head(f)) && al_truthy(xatIsDefunHead(head(f))))) {
      const hsym = xatDefHdrSym(nth(1n, f));
      if (((!(hsym === null)) && al_truthy(xatStartswith(al_str(hsym), "xa-std-")))) {
        return xatStdDefNames(tail(forms), cons(al_str(hsym), acc));
      } else {
        return xatStdDefNames(tail(forms), acc);
      }
    } else {
      return xatStdDefNames(tail(forms), acc);
    }
  }
}

/** Find the first name absent from the indexed side of the embedded-stdlib parity check. */
// local
function xatFirstMissing(xs: readonly string[], ys: ReadonlyMap<string, boolean>): string | null {
  if ((xs === null)) {
    return null;
  } else if ((!ys.has(head(xs)))) {
    return head(xs);
  } else {
    return xatFirstMissing(tail(xs), ys);
  }
}

/**
 * Verify `src/xa_stdlib.aln` and the decoded chunks in `src/xa_stdlib_embed.aln` define the exact same `xa-std-*` set.
 * Accepts a single-def layout (`xa-std-embedded-chunks` / `xa-std-pvec-chunks`) or a multi-def split where
 * the chunk strings are spread across any set of defs whose names start with those prefixes.
 */
/** @caps !fs-ro */
export function xatCheckStdEmbedParity(dir: unknown): unknown {
  const srcForms = xaStdParseLisp(readFile(xatPathJoin(dir, "xa_stdlib.aln")));
  const embForms = xaStdParseLisp(readFile(xatPathJoin(dir, "xa_stdlib_embed.aln")));
  const c1s = xatFindDefFormsByPrefix(embForms, "xa-std-embedded-chunks", null);
  const c2s = xatFindDefFormsByPrefix(embForms, "xa-std-pvec-chunks", null);
  if (((c1s === null) || (c2s === null))) {
    return "Phase 0 embedded-stdlib parity: chunk defs not found";
  } else {
    const raw = stringJoin(reverse(xatCollectStrsForms(c2s, xatCollectStrsForms(c1s, null))), "");
    const dec = xatDecodeEmb(raw, 0n, al_len(raw), bytesFindByte(raw, 0n, 96n), bytesFindByte(raw, 0n, 36n), null);
    const en = xatStdDefNames(xaStdParseLisp(dec), null);
    const sn = xatStdDefNames(srcForms, null);
    const m1 = xatFirstMissing(en, xatMapPutList(new Map(), sn));
    const m2 = ((m1 === null) ? xatFirstMissing(sn, xatMapPutList(new Map(), en)) : null);
    if (al_truthy(m1)) {
      return ("Phase 0 embedded-stdlib parity: " + m1 + " is in xa_stdlib_embed.aln but missing from xa_stdlib.aln");
    } else if (al_truthy(m2)) {
      return ("Phase 0 embedded-stdlib parity: " + m2 + " is in xa_stdlib.aln but missing from xa_stdlib_embed.aln");
    } else {
      return null;
    }
  }
}

/** Check whether assembled compiler forms contain any `defmacro` requiring pre-expansion before auditing. */
export function xatFormsHasDefmacro(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(stringDowncase(al_str(head(head(forms)))), "defmacro"))) {
    return true;
  } else {
    return xatFormsHasDefmacro(tail(forms));
  }
}

/** Verify every `defmacro` in the compiler source obeys the `xa-` namespace prefix. */
export function xatCheckDefmacroNs(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(stringDowncase(al_str(head(head(forms)))), "defmacro") &&
    pairp(tail(head(forms))) &&
    symbolp(head(tail(head(forms)))))) {
    const nm = stringDowncase(al_str(head(tail(head(forms)))));
    if (al_truthy(xatStartswith(nm, "xa-"))) {
      return xatCheckDefmacroNs(tail(forms));
    } else {
      return nm;
    }
  } else {
    return xatCheckDefmacroNs(tail(forms));
  }
}

/** Report whether any expected audit finding is absent from an issue list, so a selfcheck can demand several at once. */
// local
function xatMissingAny(xs: unknown, names: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if ((member(head(names), xs) === null)) {
    return true;
  } else {
    return xatMissingAny(xs, tail(names));
  }
}

/** Collect a selfcheck fixture's def names (arity table discarded) for namespace and duplicate-name audits. */
// local
function xatScNames(forms: unknown): unknown {
  const [_ar, names] = xatCollectAritiesLoop(forms, new Map(), null, new Map());
  return names;
}

/** Statically audit a selfcheck fixture against its own arity table and return the issue list. */
// local
function xatScAudit(forms: unknown): unknown {
  const [ar, _names] = xatCollectAritiesLoop(forms, new Map(), null, new Map());
  return xatStaticAudit(forms, ar);
}

/**
 * Parse a known-good auditor fixture and return `(values err arities names tnames)`, where err tags the first
 * false static, non-tail, or namespace finding (nil when the fixture audits clean).
 */
// local
function xatScPositive(tag: unknown, src: unknown): unknown {
  const forms = xaStdParseLisp(src);
  const tnames = xatCollectTypeNamesLoop(forms, null);
  const tdecls = xatMapPutList(new Map(), tnames);
  const [ar, names] = xatCollectAritiesLoop(forms, new Map(), null, tdecls);
  const iss = xatStaticAudit(forms, ar);
  const tr = xatAuditTailRec(forms);
  const ns = xatAppendList(xatCheckNsLoop(names, null), xatCheckTypeNsLoop(tnames, null));
  return [((!(iss === null)) ? (tag + " static issues: " + stringJoin(iss, ", ")) : ((!(tr === null)) ? (tag + " false non-tail: " + head(tr)) : ((!(ns === null)) ? (tag + " false ns: " + head(ns)) : null))), ar, names, tnames];
}

/** Verify Phase 0 auditor handles Wave 1+2 syntax (generic defs, type aliases, generic structs, typed let/let* /lambda) while still catching real bugs. */
export function xatPhase0Wave12Selfcheck(): unknown {
  const okSrc = ("(type xa-Score i64)\n" + "(type (xa-Tbl v) (map str v))\n" + "(struct (xa-box a) (val a))\n" + "(struct xa-sbox (val xa-Score))\n" + "(struct xa-ubox (v !vec))\n" + "(def (xa-w2-id a) ((x a)) -> a x)\n" + "(def- (xa-w2-swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n" + "(def (xa-w2-mk a) ((x a)) -> (xa-box a) (make-xa-box x))\n" + "(def xa-w2-use ((xs (vec i64)) (u !vec)) -> i64\n" + "  (let (((v (!vec i64)) xs)\n" + "        ((sb xa-sbox) (make-xa-sbox 1))\n" + "        ((ub xa-ubox) (make-xa-ubox u))\n" + "        ((f (fn (i64) i64)) (lambda ((k i64)) -> i64 (+ k 1))))\n" + "    (let* (((n i64) (vec-len v))\n" + "           ((m (!map str i64)) (put (map) \"n\" (funcall f n))))\n" + "      (xa-w2-id (+ (xa-sbox-val sb) (+ (vec-len (xa-ubox-v ub)) (get m \"n\")))))))\n");
  const badNsForms = xaStdParseLisp("(type BadAlias i64)\n(type (BadGen v) (map str v))\n(type make-xa-bad i64)\n(def (bad-fn a) ((x a)) -> a x)\n");
  const badImpForms = xaStdParseLisp("(def xa-imp-p (x . y) x)\n(def xa-imp-l (x) (let ((a 1) . b) a))\n(def xa-imp-b (x) 1 . 2)\n");
  const btr = xatAuditTailRec(xaStdParseLisp("(def (xa-bad-rec a) ((x a)) -> a (+ 1 (xa-bad-rec x)))\n"));
  const bns = xatAppendList(xatCheckNsLoop(xatScNames(badNsForms), null), xatCheckTypeNsLoop(xatCollectTypeNamesLoop(badNsForms, null), null));
  const bvar = xatScAudit(xaStdParseLisp("(type xa-Env (map str i64))\n(def (xa-bad-var a) ((x a)) -> a (xa-Env y))\n"));
  const blet = xatScAudit(xaStdParseLisp("(def xa-bad-let () (let (((123 i64) 1)) 1))\n(def xa-empty-let () (let))\n(def xa-nob-let () (let ((a 1))))\n"));
  const btp = xatStaticAudit(xaStdParseLisp("(type (xa-dup-tp a a) (pair a a))\n(def (xa-bad-tp t) ((x i64)) x)\n"), new Map());
  const bimp = xatScAudit(badImpForms);
  const bimpTr = xatAuditTailRec(badImpForms);
  const bdup = xatFindDupNamesLoop(xatScNames(xaStdParseLisp("(def (xa-dup a) ((x a)) -> a x)\n(def xa-dup (x) x)\n")), new Map(), null);
  const bdupts = xatFindDupNamesLoop(xatCollectTypeNamesLoop(xaStdParseLisp("(type xa-ts i64)\n(struct xa-ts (a i64))\n"), null), new Map(), null);
  const toolScan = xatScanFileDefuns("(def (xa-coll a) ((x a)) -> a x)\n", "t.aln", new Map());
  const [okErr, _ar, okNames, okTnames] = xatScPositive("positive", okSrc);
  const okDup = xatFindDupNamesLoop(okNames, new Map(), null);
  const okTdup = xatFindDupNamesLoop(okTnames, new Map(), null);
  if (al_truthy(okErr)) {
    return okErr;
  } else if ((!(okDup === null))) {
    return ("positive false dup: " + head(okDup));
  } else if ((!(okTdup === null))) {
    return ("positive false type dup: " + head(okTdup));
  } else if ((member("xa-bad-rec", btr) === null)) {
    return "missed non-tail self-rec in generic def";
  } else if (al_truthy(xatMissingAny(bns, ["bad-fn", "badalias", "badgen", "make-xa-bad"]))) {
    return "missed namespace violation on generic def or type alias";
  } else if (al_truthy(xatMissingAny(bvar, ["xa-bad-var:unknown:xa-env", "xa-bad-var:unbound:y"]))) {
    return "missed unknown type-alias call or unbound runtime var";
  } else if (al_truthy(xatMissingAny(blet, ["xa-bad-let:bad_let", "xa-empty-let:bad_let", "xa-nob-let:bad_let"]))) {
    return "missed malformed/empty let binding";
  } else if (al_truthy(xatMissingAny(btp, ["type:bad_decl", "def:bad_hdr"]))) {
    return "missed duplicate/reserved type parameter";
  } else if ((al_truthy(xatMissingAny(bimp, ["xa-imp-p:bad_params", "xa-imp-l:bad_let", "xa-imp-b:bad_body"])) ||
    (!(bimpTr === null)))) {
    return "improper list audit mismatch";
  } else if ((member("xa-dup", bdup) === null)) {
    return "missed duplicate def across generic/plain headers";
  } else if ((member("xa-ts", bdupts) === null)) {
    return "missed type vs struct name collision";
  } else if ((al_bool(toolScan.has("xa-coll")) === null)) {
    return "missed generic def in tools collision scanner";
  } else {
    return null;
  }
}

