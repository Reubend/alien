// [Alien pure view (ts) | 223 fns, 0 structs | 96 effectful]
// effects: sys-exec=5, io=2
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Fold an ASCII uppercase byte (A-Z) to lowercase (a-z). */
export function xacAsciiTolower(c: bigint): bigint {
  if (((c >= 65n) && (c <= 90n))) {
    return al_wrap((c + 32n));
  } else {
    return c;
  }
}

/** Test whether index i begins a case-insensitive delimiter-terminated 'defmacro' token. */
export function xacMatchDefmacroAtP(s: string, i: bigint, n: bigint): boolean {
  return (
    (al_wrap((i + 8n)) <= n)
      ? (
        (xacAsciiTolower(al_at(s, i)) === 100n)
          ? (
            (xacAsciiTolower(al_at(s, al_wrap((i + 1n)))) === 101n)
              ? (
                (xacAsciiTolower(al_at(s, al_wrap((i + 2n)))) === 102n)
                  ? (
                    (xacAsciiTolower(al_at(s, al_wrap((i + 3n)))) === 109n)
                      ? (
                        (xacAsciiTolower(al_at(s, al_wrap((i + 4n)))) === 97n)
                          ? (
                            (xacAsciiTolower(al_at(s, al_wrap((i + 5n)))) === 99n)
                              ? (
                                (xacAsciiTolower(al_at(s, al_wrap((i + 6n)))) === 114n)
                                  ? (
                                    (xacAsciiTolower(al_at(s, al_wrap((i + 7n)))) === 111n)
                                      ? ((al_wrap((i + 8n)) === n) ? true : xacIsDelim(al_at(s, al_wrap((i + 8n)))))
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
}

/** Decode a backslash escape character inside a '|...|' escaped Alien symbol. */
export function xacBarUnescChar(c: bigint): bigint {
  if ((c === 110n)) {
    return 10n;
  } else if ((c === 116n)) {
    return 9n;
  } else if ((c === 114n)) {
    return 13n;
  } else if ((c === 34n)) {
    return 34n;
  } else if ((c === 92n)) {
    return 92n;
  } else {
    return c;
  }
}

/** Return the expected lowercase ASCII byte at position pos of the keyword 'defmacro'. */
export function xacDefmacroByte(pos: bigint): bigint {
  if ((pos === 0n)) {
    return 100n;
  } else if ((pos === 1n)) {
    return 101n;
  } else if ((pos === 2n)) {
    return 102n;
  } else if ((pos === 3n)) {
    return 109n;
  } else if ((pos === 4n)) {
    return 97n;
  } else if ((pos === 5n)) {
    return 99n;
  } else if ((pos === 6n)) {
    return 114n;
  } else if ((pos === 7n)) {
    return 111n;
  } else {
    return -1n;
  }
}

/** Scan a '|...|' escaped symbol to check whether its unescaped spelling is 'defmacro'. */
export function xacScanBarDefmacro(s: string, idx: bigint, n: bigint, pos: bigint, ok: boolean): [boolean, bigint] {
  if ((idx >= n)) {
    return cons(null, n);
  } else {
    const cc = al_at(s, idx);
    if ((cc === 124n)) {
      return cons((al_truthy(ok) ? al_bool((pos === 8n)) : null), al_wrap((idx + 1n)));
    } else if ((cc === 92n)) {
      if ((al_wrap((idx + 1n)) >= n)) {
        return cons(null, n);
      } else {
        const uc = xacBarUnescChar(al_at(s, al_wrap((idx + 1n))));
        const nok = (
          al_truthy(ok)
            ? (al_bool((pos < 8n)) && al_bool((xacAsciiTolower(uc) === xacDefmacroByte(pos))))
            : null
        );
        return xacScanBarDefmacro(s, al_wrap((idx + 2n)), n, al_wrap((pos + 1n)), nok);
      }
    } else {
      const nok = (
        al_truthy(ok)
          ? (al_bool((pos < 8n)) && al_bool((xacAsciiTolower(cc) === xacDefmacroByte(pos))))
          : null
      );
      return xacScanBarDefmacro(s, al_wrap((idx + 1n)), n, al_wrap((pos + 1n)), nok);
    }
  }
}

/** Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro token. */
export function xacMayHaveDefmacroLoop(s: string, i: bigint, n: bigint, prevDelim: boolean): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const cc = al_at(s, i);
    if ((cc === 59n)) {
      return xacMayHaveDefmacroLoop(s, xacSkipComment(s, al_wrap((i + 1n)), n), n, true);
    } else if ((cc === 34n)) {
      return xacMayHaveDefmacroLoop(s, xacSkipStrBytes(s, al_wrap((i + 1n)), n), n, true);
    } else if ((al_truthy(prevDelim) && (cc === 124n))) {
      const res = xacScanBarDefmacro(s, al_wrap((i + 1n)), n, 0n, true);
      if (al_truthy(res[0])) {
        return true;
      } else {
        return xacMayHaveDefmacroLoop(s, res[1], n, true);
      }
    } else if (al_truthy(xacIsDelim(cc))) {
      return xacMayHaveDefmacroLoop(s, al_wrap((i + 1n)), n, true);
    } else if ((al_truthy(prevDelim) && al_truthy(xacMatchDefmacroAtP(s, i, n)))) {
      return true;
    } else {
      return xacMayHaveDefmacroLoop(s, al_wrap((i + 1n)), n, null);
    }
  }
}

/** Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent). */
export function xacSkipShebang(s: string, n: bigint): bigint {
  if (((n >= 2n) && (al_at(s, 0n) === 35n) && (al_at(s, 1n) === 33n))) {
    const nl = bytesFindByte(s, 2n, 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return al_wrap((nl + 1n));
    }
  } else {
    return 0n;
  }
}

/** Conservative fast check determining whether a source file may contain a defmacro form needing expansion. */
export function xacMayHaveDefmacroP(s: unknown): boolean {
  if ((s === null)) {
    return null;
  } else if (((bytesFindByte(s, 0n, 124n) < 0n) && (stringFind(stringDowncase(s), "defmacro", 0n) < 0n))) {
    return null;
  } else {
    const n = al_len(s);
    return xacMayHaveDefmacroLoop(s, xacSkipShebang(s, n), n, true);
  }
}

/** Check the CLI and environment bypasses using a single /proc/self/environ read before looking at the cache filesystem. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroCacheEnabledP(opts: XacOpts): boolean {
  if (al_truthy((opts.get("no-macro-cache") ?? null))) {
    return null;
  } else {
    const eb = xacReadProcEnv();
    return (
      al_bool((!(al_equal(xacEnvInBuf(eb, "NO_CACHE"), "1")))) &&
      (
        al_bool((!(al_equal(xacEnvInBuf(eb, "ALIEN_NO_MACRO_CACHE"), "1")))) &&
        (
          al_bool((!(al_equal(xacEnvInBuf(eb, "ALIEN_NO_DERIVED_CACHE"), "1")))) &&
          al_bool((!(al_equal(xacEnvInBuf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1"))))
        )
      )
    );
  }
}

/** Treat an empty override as unset so cache directory precedence is unambiguous. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroCacheEnv(name: string): unknown {
  const value = xacGetenv(name);
  if ((al_truthy(value) && (al_len(value) > 0n))) {
    return value;
  } else {
    return null;
  }
}

/**
 * Build the ordered list of `(abs-path . make-parent)` macro-cache directory candidates.
 * Explicit overrides return at most one candidate (no silent fallback on an unsafe/relative override).
 * Default discovery prefers `$HOME/.cache/alien-macros`, falling back to `$HOME/.alien-macros` and
 * `$XDG_RUNTIME_DIR/alien-macros` when `$HOME/.cache` is group/world-writable (e.g., mode 2775).
 */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroCacheRoots(): readonly unknown[] {
  const direct = xacMacroCacheEnv("ALIEN_MACRO_CACHE");
  if (al_truthy(direct)) {
    if (al_truthy(xacAbsPathP(direct))) {
      return [cons(direct, null)];
    } else {
      return null;
    }
  } else {
    const derived = xacMacroCacheEnv("ALIEN_DERIVED_CACHE");
    if (al_truthy(derived)) {
      if (al_truthy(xacAbsPathP(derived))) {
        return [cons(xacPathJoin(derived, "macros"), true)];
      } else {
        return null;
      }
    } else {
      const xdg = xacMacroCacheEnv("XDG_CACHE_HOME");
      if (al_truthy(xacAbsPathP(xdg))) {
        return [cons(xacPathJoin(xdg, "alien-macros"), null)];
      } else {
        const home = xacMacroCacheEnv("HOME");
        const rt = xacMacroCacheEnv("XDG_RUNTIME_DIR");
        const c2 = (al_truthy(xacAbsPathP(rt)) ? [cons(xacPathJoin(rt, "alien-macros"), null)] : null);
        const c1 = (
          al_truthy(xacAbsPathP(home))
            ? cons(
              cons(xacPathJoin(home, ".cache/alien-macros"), true),
              cons(cons(xacPathJoin(home, ".alien-macros"), null), c2)
            )
            : c2
        );
        return c1;
      }
    }
  }
}

/**
 * Linux only exposes mode through sys-lstat. Without DAC bypass, successful search of
 * a mode-0700 directory proves ownership (POSIX ACL masks also exclude group/named users).
 */
// local
/** @caps (!fs-ro !try) */
function xacMacroCacheDacP(): boolean {
  const r = xaTry(
    (() => {
      return readFile("/proc/self/status");
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    const s = al_at(r, 1n);
    const i = stringFind(s, "\nCapEff:\t", 0n);
    const end = ((i < 0n) ? -1n : bytesFindByte(s, al_wrap((i + 9n)), 10n));
    return (
      (end === al_wrap((i + 25n)))
        ? (
          (i >= 0n)
            ? (() => {
              const c = al_at(s, al_wrap((end - 1n)));
              return (
                al_bool((c === 48n)) ||
                (al_bool((c === 49n)) || (al_bool((c === 56n)) || al_bool((c === 57n))))
              );
            })()
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Verify every directory component, returning the first missing path if safe to create.
 * A standard sticky temp directory must be followed by a private, searchable directory.
 */
// local
/** @caps (!fs-ro !try) */
function xacMacroDirState(parent: string, segs: XacStrlist, sticky: boolean): unknown {
  const dir = xacPathJoin(parent, head(segs));
  const st = xacTryLstat(dir);
  if ((st === null)) {
    return dir;
  } else {
    const mode = nth(2n, st);
    if ((!(al_truthy(nth(3n, st))))) {
      return sym("unsafe");
    } else if (((al_truthy(sticky) || (tail(segs) === null)) &&
      (!(((mode & 4095n) === 448n) && al_truthy(xacTryLstat((dir + "/."))))))) {
      return sym("unsafe");
    } else if ((tail(segs) === null)) {
      return sym("ready");
    } else if (((mode & 18n) === 0n)) {
      return xacMacroDirState(dir, tail(segs), null);
    } else if (((al_equal(dir, "/tmp") || al_equal(dir, "/var/tmp") || al_equal(dir, "/dev/shm")) &&
      (!((mode & 512n) === 0n)) &&
      al_truthy(xacProtectedSymlinksP()))) {
      return xacMacroDirState(dir, tail(segs), true);
    } else {
      return sym("unsafe");
    }
  }
}

/** Create one component at a time; never chmod or mark an existing user directory. */
// local
/** @caps !exec */
function xacMacroCreateDir(dir: string, leaf: boolean): unknown {
  return sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin:/usr/local/bin; unset -f mkdir chmod printf 2>/dev/null; umask 077; if mkdir -- \"$1\"; then chmod -- 00700 \"$1\" 2>/dev/null || chmod -- 0700 \"$1\" || exit; if [ \"$2\" = yes ]; then printf '%s\\n' 'Alien macro cache' > \"$1/.alien-cache-marker\"; fi; fi",
      "_",
      dir,
      (al_truthy(leaf) ? "yes" : "no")
    ],
    ""
  );
}

/** Only create the leaf and, for a managed path, its immediate parent. Recheck after each creation. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroEnsureDir(dir: string, segs: XacStrlist, makeParent: boolean): unknown {
  const state = xacMacroDirState("/", segs, null);
  if (al_eq(state, sym("ready"))) {
    return dir;
  } else if (al_equal(state, dir)) {
    xaTry(
      (() => {
        return xacMacroCreateDir(dir, true);
      })
    );
    if (al_eq(xacMacroDirState("/", segs, null), sym("ready"))) {
      return dir;
    } else {
      return null;
    }
  } else if ((al_truthy(makeParent) && al_equal(state, xacPathParent(dir)))) {
    xaTry(
      (() => {
        return xacMacroCreateDir(state, null);
      })
    );
    return xacMacroEnsureDir(dir, segs, null);
  } else {
    return null;
  }
}

/** Try each `(abs-path . make-parent)` candidate in order until one passes every safety check. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroTryRoots(roots: readonly unknown[]): unknown {
  if ((roots === null)) {
    return null;
  } else {
    const root = head(roots);
    const abs_2 = head(root);
    const segs = xacSplitPathSegs(abs_2);
    const ready = (
      (al_truthy(segs) &&
        (!al_truthy(xacHasBadPathCtrlP(abs_2))) &&
        (!al_truthy(xacHasDotSegP(segs))))
        ? xacMacroEnsureDir(("/" + stringJoin(segs, "/")), segs, tail(root))
        : null
    );
    if (al_truthy(ready)) {
      return ready;
    } else {
      return xacMacroTryRoots(tail(roots));
    }
  }
}

/** Return a private, searchable cache directory or nil. Unsafe and unsupported hosts miss silently. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroCacheDir(opts: XacOpts): unknown {
  if ((al_truthy(xacMacroCacheEnabledP(opts)) && al_truthy(xacMacroCacheDacP()))) {
    return xacMacroTryRoots(xacMacroCacheRoots());
  } else {
    return null;
  }
}

/** Encode a raw SHA-256 digest as 64 lowercase hexadecimal bytes for filenames and sidecars. */
// local
function xacMacroHexLoop(raw: string, i: bigint, acc: XacStrlist): string {
  if ((i === 32n)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = al_at(raw, i);
    return xacMacroHexLoop(raw, al_wrap((i + 1n)), cons(xacHexNibble((b & 15n)), cons(xacHexNibble((b >> 4n)), acc)));
  }
}

/** Format the SHA-256 of source bytes without delegating to a subprocess. */
export function xacMacroDigest(src: string): string {
  return xacMacroHexLoop(sha256(src), 0n, null);
}

/** Test whether `s` is exactly 64 lowercase hexadecimal digits (`0-9a-f`). */
// local
function xacMacroHex64Loop(s: string, i: bigint): boolean {
  if ((i === 64n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if ((((c >= 48n) && (c <= 57n)) || ((c >= 97n) && (c <= 102n)))) {
      return xacMacroHex64Loop(s, al_wrap((i + 1n)));
    } else {
      return null;
    }
  }
}

/** Split stdout lines from a batched stat invocation, ignoring a single trailing newline. */
// local
function xacStatSplitLines(s: string, i: bigint, n: bigint, acc: XacStrlist): XacStrlist {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const nl = bytesFindByte(s, i, 10n);
    const end = ((nl < 0n) ? n : nl);
    const ln = xacTrim(al_sub(s, i, end));
    return xacStatSplitLines(s, ((nl < 0n) ? n : al_wrap((nl + 1n))), n, cons(ln, acc));
  }
}

/** Stat metadata for multiple paths in one `/usr/bin/stat` call, returning matching lines or nil on error. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroStatFps(paths: XacStrlist): unknown {
  if ((paths === null)) {
    return null;
  } else {
    const cmd = (
      al_truthy(xacHostIsMacosP())
        ? append(["/usr/bin/stat", "-L", "-f", "%d:%i:%z:%m:%c:%Xp", "--"], paths)
        : append(["/usr/bin/stat", "-Lc", "%d:%i:%s:%y:%z:%f", "--"], paths)
    );
    const ex = sysExec(cmd, "");
    if ((!(head(ex) === 0n))) {
      return null;
    } else {
      const raw = nth(1n, ex);
      const lines = xacStatSplitLines(raw, 0n, al_len(raw), null);
      if ((al_len(lines) === al_len(paths))) {
        return lines;
      } else {
        return null;
      }
    }
  }
}

/** Stat metadata for large (>256 KiB) compiler binaries capturing device, inode, size, mtime/ctime (ns on Linux), and mode. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMacroCompilerStatFp(path: string): unknown {
  const lines = xacMacroStatFps([path]);
  if ((pairp(lines) && (al_len(head(lines)) > 0n))) {
    return head(lines);
  } else {
    return null;
  }
}

/** Read a verified private 64-hex cached compiler SHA-256 sidecar, or nil on miss/corruption. */
// local
/** @caps (!fs-ro !try) */
function xacMacroReadCompSha(cf: string): unknown {
  const st = xacTryLstat(cf);
  if ((al_truthy(st) && (nth(2n, st) === 33152n) && (head(st) === 64n))) {
    const r = xaTry(
      (() => {
        return readFile(cf);
      })
    );
    if ((al_eq(al_at(r, 0n), sym("ok")) &&
      stringp(al_at(r, 1n)) &&
      (al_len(al_at(r, 1n)) === 64n) &&
      al_truthy(xacMacroHex64Loop(al_at(r, 1n), 0n)))) {
      return al_at(r, 1n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Collect `comp_<64hex>.sha256` sidecar filenames in the macro cache dir for bounded pruning. */
// local
function xacMacroCompFiles(names: XacStrlist, acc: XacStrlist): XacStrlist {
  if ((names === null)) {
    return acc;
  } else {
    const name = head(names);
    const ok = (
      (al_len(name) === 76n)
        ? (
          al_truthy(xacStartsWithP(name, "comp_"))
            ? (
              al_truthy(xacStrEndsWithP(name, ".sha256"))
                ? xacMacroHex64Loop(al_sub(name, 5n, 69n), 0n)
                : null
            )
            : null
        )
        : null
    );
    return xacMacroCompFiles(tail(names), (al_truthy(ok) ? cons(name, acc) : acc));
  }
}

/** Unlink excess `comp_*.sha256` sidecars beyond the small per-directory cap, never removing `keep`. */
// local
/** @caps !fs */
function xacMacroPruneCompLoop(dir: string, files: XacStrlist, keep: string, excess: bigint): unknown {
  if (((files === null) || (excess <= 0n))) {
    return null;
  } else {
    const p = xacPathJoin(dir, head(files));
    const rm = (al_equal(p, keep) ? 0n : (al_truthy(sysUnlink(p)) ? 1n : 0n));
    return xacMacroPruneCompLoop(dir, tail(files), keep, al_wrap((excess - rm)));
  }
}

/** Atomically publish a cached compiler SHA-256 sidecar (mode 0600) and cap total `comp_*.sha256` files at 16. */
// local
/** @caps (!fs !try) */
function xacMacroPublishCompSha(dir: string, cf: string, digest: string): unknown {
  const id = xacReadProcUuid();
  if (al_truthy(id)) {
    const tmp = xacPathJoin(dir, (".tmp." + id + ".sha256"));
    const _ = xaTry(
      (() => {
        if ((al_truthy(bytesWriteFile(digest, tmp, 384n)) && al_truthy(sysRename(tmp, cf)))) {
          const cfs = xacMacroCompFiles(sysReaddir(dir), null);
          const n = al_len(cfs);
          if ((n > 16n)) {
            return xacMacroPruneCompLoop(dir, cfs, cf, al_wrap((n - 16n)));
          } else {
            return null;
          }
        } else {
          return null;
        }
      })
    );
    sysUnlink(tmp);
    return null;
  } else {
    return null;
  }
}

/**
 * Hash small compilers/wrappers (<=256 KiB) directly in-process with zero forks; cache full SHA-256 of larger
 * binaries (<=64 MiB) in a private `comp_*.sha256` sidecar keyed by `(path, dev:ino:size:mtime_ns:ctime_ns:mode)`,
 * reusing an optional precomputed stat fingerprint `pre-sfp` to avoid duplicate `/usr/bin/stat` forks.
 */
// local
/** @caps (!fs !exec !try) */
function xacMacroCompilerDigestFp(dir: string, path: string, size: bigint, preSfp: unknown): unknown {
  const r = xaTry(
    (() => {
      if ((size <= 262144n)) {
        const body = readFile(path);
        if ((al_len(body) === size)) {
          return xacMacroDigest(body);
        } else {
          return null;
        }
      } else {
        const sfp = ((stringp(preSfp) && (al_len(preSfp) > 0n)) ? preSfp : xacMacroCompilerStatFp(path));
        if ((sfp === null)) {
          return null;
        } else if ((size > 67108864n)) {
          return ("stat:" + sfp);
        } else {
          const cf = xacPathJoin(dir, ("comp_" + xacMacroDigest(("comp-sha-v1\n" + path + "\n" + sfp)) + ".sha256"));
          const hit = xacMacroReadCompSha(cf);
          if (stringp(hit)) {
            return hit;
          } else {
            const body = readFile(path);
            if (((al_len(body) === size) && al_equal(sfp, xacMacroCompilerStatFp(path)))) {
              const h = xacMacroDigest(body);
              xacMacroPublishCompSha(dir, cf, h);
              return h;
            } else {
              return null;
            }
          }
        }
      }
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** Compute or load the verified compiler binary SHA-256 digest without a precomputed stat fingerprint. */
// local
/** @caps (!fs !exec !try) */
function xacMacroCompilerDigest(dir: string, path: string, size: bigint): unknown {
  return xacMacroCompilerDigestFp(dir, path, size, null);
}

/**
 * Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`),
 * optionally reusing a pre-verified `#(real-path stat-tuple digest)` record to avoid a second `/usr/bin/stat` fork.
 */
// local
/** @caps (!fs !exec !try) */
function xacMacroContextWith(opts: XacOpts, compiler: string, preComp: unknown): unknown {
  const dir = xacMacroCacheDir(opts);
  const reuse = (
    al_truthy(dir)
      ? (
        al_truthy(preComp)
          ? (
            stringp(al_at(preComp, 0n)) &&
            (stringp(al_at(preComp, 2n)) && al_equal(al_at(preComp, 1n), xacTryStat(al_at(preComp, 0n))))
          )
          : null
      )
      : null
  );
  const path = ((dir === null) ? null : (al_truthy(reuse) ? al_at(preComp, 0n) : xacRealpath(compiler)));
  const st = ((path === null) ? null : (al_truthy(reuse) ? al_at(preComp, 1n) : xacTryStat(path)));
  const digest = ((st === null) ? null : (al_truthy(reuse) ? al_at(preComp, 2n) : (al_truthy(xacStatRegularP(st)) ? xacMacroCompilerDigest(dir, path, head(st)) : null)));
  const mode = (al_truthy((opts.get("acr") ?? null)) ? "acr" : "stock");
  if ((al_truthy(digest) && al_equal(st, xacTryStat(path)))) {
    return cons(dir, formatSexp([path, st, digest, mode]));
  } else {
    return null;
  }
}

/**
 * Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`).
 * Failed probes bypass caching, and ACR vs non-ACR cache entries stay strictly isolated.
 */
// local
/** @caps (!fs !exec !try) */
function xacMacroContext(opts: XacOpts, compiler: string): unknown {
  return xacMacroContextWith(opts, compiler, null);
}

/** Invalidate pre-fix cache entries while keeping whole-program and private-module namespaces distinct. */
// local
function xacMacroKey(ctx: unknown, kind: string, src: string): string {
  return xacMacroDigest(((al_equal(kind, "prog") ? "alien-macro-cache-v7\n" : "alien-macro-cache-v5\n") + kind + "\n" + tail(ctx) + "\n" + src));
}

/** Give an entry's payload and sidecar the same basename. */
// local
function xacMacroEntry(ctx: unknown, kind: string, key: string): string {
  return xacPathJoin(head(ctx), (kind + "_" + key));
}

/** Verify a private regular payload and its exact digest; return bytes, never an unchecked path. */
// local
/** @caps (!fs-ro !try) */
function xacMacroRead(entry: string): unknown {
  const src = (entry + ".aln");
  const sum_2 = (entry + ".sha256");
  const ss = xacTryLstat(sum_2);
  const ps = ((al_truthy(ss) && (nth(2n, ss) === 33152n) && (head(ss) === 64n)) ? xacTryLstat(src) : null);
  if ((al_truthy(ps) && (nth(2n, ps) === 33152n) && (head(ps) <= 33554432n))) {
    const r = xaTry(
      (() => {
        const body = readFile(src);
        if (al_equal(readFile(sum_2), xacMacroDigest(body))) {
          return body;
        } else {
          return null;
        }
      })
    );
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return al_at(r, 1n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Identify only entries in this cache's namespace for best-effort bounded pruning. */
// local
function xacMacroPruneStems(names: XacStrlist, acc: XacStrlist): XacStrlist {
  if ((names === null)) {
    return acc;
  } else {
    const name = head(names);
    const n = al_len(name);
    const suffix = (al_truthy(xacStrEndsWithP(name, ".aln")) ? 4n : (al_truthy(xacStrEndsWithP(name, ".sha256")) ? 7n : 0n));
    const stem = al_sub(name, 0n, al_wrap((n - suffix)));
    const valid = (
      (suffix > 0n)
        ? (
          al_truthy(al_or(
            ((al_len(stem) === 68n) ? xacStartsWithP(stem, "mod_") : null),
            () => (
              (al_len(stem) === 69n)
                ? al_or(xacStartsWithP(stem, "skip_"), () => xacStartsWithP(stem, "prog_"))
                : null
            )
          ))
            ? xacUuidCharsP(stem, al_wrap((al_len(stem) - 64n)), al_len(stem))
            : null
        )
        : null
    );
    return xacMacroPruneStems(tail(names), (al_truthy(valid) ? cons(stem, acc) : acc));
  }
}

/** Remove cache pairs when the number of artifact files exceeds twice the entry budget. */
// local
/** @caps !fs */
function xacMacroPruneLoop(dir: string, stems: XacStrlist, keep: string, excess: bigint): unknown {
  if (((stems === null) || (excess <= 0n))) {
    return null;
  } else {
    const entry = xacPathJoin(dir, head(stems));
    const removed = (
      al_equal(entry, keep)
        ? 0n
        : al_wrap(((al_truthy(sysUnlink((entry + ".aln"))) ? 1n : 0n) + (al_truthy(sysUnlink((entry + ".sha256"))) ? 1n : 0n)))
    );
    return xacMacroPruneLoop(dir, tail(stems), keep, al_wrap((excess - removed)));
  }
}

/** Reap only regular staging files in our namespace that predate this publication by at least a day. */
// local
/** @caps (!fs !try) */
function xacMacroPruneTemps(dir: string, names: XacStrlist, cutoff: bigint): unknown {
  if ((names === null)) {
    return null;
  } else {
    const name = head(names);
    const n = al_len(name);
    const end = (al_truthy(xacStrEndsWithP(name, ".aln")) ? al_wrap((n - 4n)) : (al_truthy(xacStrEndsWithP(name, ".sha256")) ? al_wrap((n - 7n)) : 0n));
    if (((end >= 41n) &&
      (end <= 69n) &&
      al_truthy(xacStartsWithP(name, ".tmp.")) &&
      al_truthy(xacUuidCharsP(name, 5n, end)))) {
      const path = xacPathJoin(dir, name);
      const st = xacTryLstat(path);
      if ((al_truthy(xacStatRegularP(st)) && (nth(1n, st) < cutoff))) {
        sysUnlink(path);
      }
    }
    return xacMacroPruneTemps(dir, tail(names), cutoff);
  }
}

/** Publish checked pairs atomically. A corrupt pair is replaced, not unlinked by racing readers. */
// local
/** @caps (!fs !try) */
function xacMacroPublish(ctx: unknown, entry: string, body: string): unknown {
  const id = ((al_len(body) <= 33554432n) ? xacReadProcUuid() : null);
  if (al_truthy(id)) {
    const dir = head(ctx);
    const tmp = xacPathJoin(dir, (".tmp." + id));
    const s = (tmp + ".sha256");
    const p = (tmp + ".aln");
    const _ = xaTry(
      (() => {
        if ((al_truthy(bytesWriteFile(xacMacroDigest(body), s, 384n)) &&
          al_truthy(bytesWriteFile(body, p, 384n)) &&
          al_truthy(sysRename(s, (entry + ".sha256"))) &&
          al_truthy(sysRename(p, (entry + ".aln"))))) {
          const names = sysReaddir(dir);
          const published = xacTryLstat((entry + ".aln"));
          const stems = xacMacroPruneStems(names, null);
          const n = al_len(stems);
          if (al_truthy(published)) {
            xacMacroPruneTemps(dir, names, (nth(1n, published) - 86400n));
          }
          if ((n > 1024n)) {
            return xacMacroPruneLoop(dir, stems, entry, al_wrap((n - 1024n)));
          } else {
            return null;
          }
        } else {
          return null;
        }
      })
    );
    sysUnlink(s);
    sysUnlink(p);
    return null;
  } else {
    return null;
  }
}

/** Delete only private staging files or directories. Cache entries are never passed to cleanup. */
/** @caps (!fs !exec !try) */
export function xacCleanupSourceStage(pair: unknown): unknown {
  if (al_truthy(pair)) {
    const tok = head(pair);
    if (al_eq(tok, sym("file"))) {
      const _ = xaTry(
        (() => {
          return sysUnlink(tail(pair));
        })
      );
      return null;
    } else {
      return xacRmTempDir(tok);
    }
  } else {
    return null;
  }
}

/** Snapshot source in private staging so a later cache replacement or prune cannot change compiler input. */
/** @caps (!fs !exec !try) */
export function xacStageSource(src: string): XacResult<unknown> {
  const sf = xacAllocStagingFile(xacTmpBase(), src);
  if (al_truthy(sf)) {
    return cons(true, sf);
  } else {
    return xacLetOkWith(
      e(cons(null, e)),
      dir(xacMktempDir("xa_cli_src"))(),
      (() => {
        const path = xacPathJoin(dir, "source.aln");
        const r = xaTry(
          (() => {
            return bytesWriteFile(src, path, 384n);
          })
        );
        if (al_eq(al_at(r, 0n), sym("ok"))) {
          return cons(true, cons(dir, path));
        } else {
          xacRmTempDir(dir);
          return cons(null, "cannot write temporary source");
        }
      })()
    );
  }
}

/** Run the native pure macro expander, preserving the subprocess's status and diagnostics. */
// local
/** @caps !exec */
function xacMacroRun(runner: unknown, entry: string, path: string): unknown {
  return sysExec(append(head(runner), [tail(runner), "--call", entry, "--aln-file-arg", path, "--raw"]), "");
}

/** Expand the exact bytes used as the cache key, not an input path that may have changed. */
// local
/** @caps (!fs !exec !try) */
function xacMacroRunSnapshot(runner: unknown, entry: string, src: string): unknown {
  const st = xacStageSource(src);
  if (al_truthy(head(st))) {
    const pair = tail(st);
    const r = xaTry(
      (() => {
        return xacMacroRun(runner, entry, tail(pair));
      })
    );
    xacCleanupSourceStage(pair);
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return al_at(r, 1n);
    } else {
      return [1n, "", formatSexp(al_at(r, 1n))];
    }
  } else {
    return [1n, "", tail(st)];
  }
}

/** Collect exported macro names of a module from its `(export ...)` headers and local macro set `mset`. */
// local
function xacT2ExportedMacs(hdrs: readonly unknown[], mset: XacStrset, acc: XacStrlist): XacStrlist {
  if (((hdrs === null) || (al_len(mset) === 0n))) {
    return acc;
  } else {
    const h = head(hdrs);
    if ((pairp(h) && symbolp(head(h)) && al_equal(stringDowncase(al_str(head(h))), "export"))) {
      const syms = tail(h);
      if ((pairp(syms) && symbolp(head(syms)) && al_equal(al_str(head(syms)), "*"))) {
        return mapKeys(mset);
      } else {
        return xacT2ExportedMacs(tail(hdrs), mset, xacT2FilterMacs(syms, mset, acc));
      }
    } else {
      return xacT2ExportedMacs(tail(hdrs), mset, acc);
    }
  }
}

/** Keep symbols in `syms` that belong to `mset`. */
// local
function xacT2FilterMacs(syms: unknown, mset: XacStrset, acc: XacStrlist): XacStrlist {
  if ((!pairp(syms))) {
    return acc;
  } else {
    const s = head(syms);
    return xacT2FilterMacs(tail(syms), mset, (
      (symbolp(s) && (!(s === null)) && mset.has(stringDowncase(al_str(s))))
        ? cons(stringDowncase(al_str(s)), acc)
        : acc
    ));
  }
}

/** Add `<pfx>/<m>` (or bare `<m>` when `pfx` is `""`) for each macro name `m` in `ms` into `acc`. */
// local
function xacT2PutMacTargets(ms: XacStrlist, pfx: string, onlySet: unknown, acc: XacStrset): XacStrset {
  if ((ms === null)) {
    return acc;
  } else {
    const m = head(ms);
    const keep = (al_bool((onlySet === null)) || al_bool(onlySet.has(m)));
    const k = ((al_len(pfx) === 0n) ? m : (pfx + "/" + m));
    return xacT2PutMacTargets(tail(ms), pfx, onlySet, (al_truthy(keep) ? mapPut(acc, k, true) : acc));
  }
}

/** Parse `(import D [:as A] [:only (...)])` options into `(cons alias-or-nil only-set-or-nil)` for Tier-2 analysis. */
// local
function xacT2ImpOpts(opts: unknown, alias: unknown, onlySet: unknown): [unknown, unknown] {
  if ((!(pairp(opts) && symbolp(head(opts)) && pairp(tail(opts))))) {
    return cons(alias, onlySet);
  } else {
    const k = stringDowncase(al_str(head(opts)));
    if ((al_equal(k, ":as") && symbolp(head(tail(opts))) && (!(head(tail(opts)) === null)))) {
      return xacT2ImpOpts(tail(tail(opts)), stringDowncase(al_str(head(tail(opts)))), onlySet);
    } else if (al_equal(k, ":only")) {
      return xacT2ImpOpts(tail(tail(opts)), alias, xacMacAddSymList(head(tail(opts)), new Map()));
    } else {
      return xacT2ImpOpts(tail(tail(opts)), alias, onlySet);
    }
  }
}

/** Collect all qualified and unqualified target symbols by which `hdrs` imports exported macros from `exp-macs`. */
// local
function xacT2ImpTargets(hdrs: readonly unknown[], expMacs: ReadonlyMap<string, XacStrlist>, acc: XacStrset): XacStrset {
  if ((hdrs === null)) {
    return acc;
  } else {
    const h = head(hdrs);
    if ((pairp(h) &&
      symbolp(head(h)) &&
      al_equal(stringDowncase(al_str(head(h))), "import") &&
      pairp(tail(h)) &&
      symbolp(head(tail(h))) &&
      (!(head(tail(h)) === null)))) {
      const dname = stringDowncase(al_str(head(tail(h))));
      if ((!expMacs.has(dname))) {
        return xacT2ImpTargets(tail(hdrs), expMacs, acc);
      } else {
        const ms = (expMacs.get(dname) ?? null);
        const io = xacT2ImpOpts(tail(tail(h)), null, null);
        const alias = io[0];
        const oset = io[1];
        const a1 = xacT2PutMacTargets(ms, dname, null, acc);
        const a2 = (stringp(alias) ? xacT2PutMacTargets(ms, alias, null, a1) : ((!(oset === null)) ? xacT2PutMacTargets(ms, "", oset, a1) : xacT2PutMacTargets(ms, "", null, a1)));
        return xacT2ImpTargets(tail(hdrs), expMacs, a2);
      }
    } else {
      return xacT2ImpTargets(tail(hdrs), expMacs, acc);
    }
  }
}

/** Return true when any symbol token in AST worklist `stk` matches a key in `targets`. */
// local
function xacT2AnySymHitP(stk: readonly unknown[], targets: XacStrset): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (((!(x === null)) && targets.has(stringDowncase(al_str(x))))) {
        return true;
      } else {
        return xacT2AnySymHitP(rem, targets);
      }
    } else if (pairp(x)) {
      return xacT2AnySymHitP(cons(head(x), cons(tail(x), rem)), targets);
    } else if (vecp(x)) {
      return xacT2AnySymHitP(xacMacroPushVec(x, 0n, al_len(x), rem), targets);
    } else {
      return xacT2AnySymHitP(rem, targets);
    }
  }
}

/**
 * Return true when module `body` has both a private `def-`/`defun-local` and a `struct`/`data`/`trait`/`impl` decl
 * (guaranteed to trigger `xa-mod-flat-drops-privacy-p` when flattened).
 */
// local
function xacT2ModPrivDeclP(body: unknown, hasPriv: boolean, hasDecl: boolean): boolean {
  if ((al_truthy(hasPriv) && al_truthy(hasDecl))) {
    return true;
  } else if ((!pairp(body))) {
    return null;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      return xacT2ModPrivDeclP(tail(body), (al_truthy(hasPriv) ? hasPriv : (al_equal(hn, "def-") || al_equal(hn, "defun-local"))), (
        al_truthy(hasDecl)
          ? hasDecl
          : (
            al_equal(hn, "struct") ||
            (
              al_equal(hn, "defstruct") ||
              (al_equal(hn, "data") || (al_equal(hn, "trait") || al_equal(hn, "impl")))
            )
          )
      ));
    } else {
      return xacT2ModPrivDeclP(tail(body), hasPriv, hasDecl);
    }
  }
}

/** Scan top-level `forms` to prove `xa-expand-program-source-cacheable` must return `;; xa-nocache: flattened module privacy`. */
// local
function xacT2FlatPrivScan(forms: unknown, seenNonMod: boolean, mppFails: boolean, hasPrivDecl: boolean, expMacs: ReadonlyMap<string, XacStrlist>): boolean {
  if ((al_truthy(mppFails) && al_truthy(hasPrivDecl))) {
    return true;
  } else if ((!pairp(forms))) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      (!(head(tail(f)) === null)))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      const sp = xacMpmSplitHdrs(tail(tail(f)), null);
      const hdrs = sp[0];
      const body = sp[1];
      const pd = (al_truthy(hasPrivDecl) ? hasPrivDecl : xacT2ModPrivDeclP(body, null, null));
      const mf0 = (al_truthy(mppFails) ? mppFails : seenNonMod);
      const mf = (
        (al_truthy(mf0) || (al_len(expMacs) === 0n))
          ? mf0
          : (() => {
            const tgts = xacT2ImpTargets(hdrs, expMacs, new Map());
            return ((al_len(tgts) > 0n) ? xacT2AnySymHitP([body], tgts) : null);
          })()
      );
      const mset = (al_truthy(seenNonMod) ? new Map() : xacMpmCollectMacs(body, new Map()));
      const ems = ((al_len(mset) === 0n) ? null : xacT2ExportedMacs(hdrs, mset, null));
      const em2 = ((ems === null) ? expMacs : mapPut(expMacs, mname, ems));
      return xacT2FlatPrivScan(tail(forms), seenNonMod, mf, pd, em2);
    } else {
      return xacT2FlatPrivScan(tail(forms), true, mppFails, hasPrivDecl, expMacs);
    }
  }
}

/**
 * Fast in-process check matching `xa-expand-program-source-cacheable`'s flattened-module-privacy nocache rejection,
 * avoiding a wasted 0.7-1.1s subprocess fork on every cold or edited multi-module build.
 */
// local
function xacMacroProgFlatPrivNocacheP(src: string): boolean {
  if (((stringFind(src, "(module", 0n) < 0n) && (stringFind(stringDowncase(src), "(module", 0n) < 0n))) {
    return null;
  } else {
    const r = xacParseLisp(src);
    return (al_truthy(head(r)) ? xacT2FlatPrivScan(tail(r), null, null, null, new Map()) : null);
  }
}

/** Cache reusable expansions and negative skips (privacy or shared literals); required tooling can still print either. */
// local
/** @caps (!fs !exec !try) */
function xacMacroProgram(runner: unknown, ctx: unknown, path: string, src: string, required: boolean): unknown {
  if ((ctx === null)) {
    return xacMacroRun(runner, "xa-expand-program-source", path);
  } else {
    const entry = xacMacroEntry(ctx, "prog", xacMacroKey(ctx, "prog", src));
    const hit = xacMacroRead(entry);
    if (stringp(hit)) {
      return [0n, hit, ""];
    } else {
      const skip = xacMacroEntry(ctx, "skip", xacMacroKey(ctx, "prog-skip", src));
      const r = (al_equal(xacMacroRead(skip), "skip") ? [1n, "", ""] : (((!al_truthy(required)) && al_truthy(xacMacroProgFlatPrivNocacheP(src))) ? [1n, "", ""] : xacMacroRunSnapshot(runner, "xa-expand-program-source-cacheable", src)));
      if (((nth(0n, r) === 0n) && (!(al_truthy(stringEqAt(nth(1n, r), 0n, ";; xa-nocache:")))))) {
        xacMacroPublish(ctx, entry, nth(1n, r));
        return r;
      } else {
        if ((nth(0n, r) === 0n)) {
          xacMacroPublish(ctx, skip, "skip");
        }
        if (al_truthy(required)) {
          return xacMacroRunSnapshot(runner, "xa-expand-program-source", src);
        } else {
          return [1n, "", ""];
        }
      }
    }
  }
}

/** Release the staging snapshot of an expansion. It never points at a cache entry. */
/** @caps (!fs !exec !try) */
export function xacCleanupMac(mpair: unknown): unknown {
  return xacCleanupSourceStage(mpair);
}

/** Check whether any top-level form in `forms` is a surviving `(defmacro ...)`. */
// local
function xacFormsHaveDefmacroP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "defmacro"))) {
      return true;
    } else {
      return xacFormsHaveDefmacroP(tail(forms));
    }
  }
}

/** Detect surviving top-level `defmacro` forms in an expanded payload so compile/JIT never runs a spurious second pass. */
// local
function xacExpandedHasDefmacroP(txt: string): boolean {
  return (
    al_truthy(xacMayHaveDefmacroP(txt))
      ? (() => {
        const r = xacParseLisp(txt);
        if (al_truthy(head(r))) {
          return xacFormsHaveDefmacroP(tail(r));
        } else {
          return true;
        }
      })()
      : null
  );
}

/** For compile/JIT, only split out expansion when caching is available. Tooling must expand even without it. */
// local
/** @caps (!fs !exec !try) */
function xacExpandMacroInput(opts: XacOpts, runner: unknown, srcPath: string, src: string, bundle: unknown, required: boolean): XacTagged<unknown> {
  const ctx = (al_truthy(bundle) ? al_at(head(bundle), 1n) : xacMacroContext(opts, tail(runner)));
  if ((al_truthy(ctx) || al_truthy(required))) {
    const r = xacMacroProgram(runner, ctx, srcPath, src, required);
    if ((nth(0n, r) === 0n)) {
      if (((!al_truthy(required)) && al_truthy(xacExpandedHasDefmacroP(nth(1n, r))))) {
        return cons(sym("direct"), srcPath);
      } else {
        return xacLetOkWith(
          e((al_truthy(required) ? cons(sym("err"), e) : cons(sym("direct"), srcPath))),
          (stage(xacStageSource(nth(1n, r))))(),
          cons(sym("expanded"), stage)
        );
      }
    } else if (al_truthy(required)) {
      return cons(sym("err"), xacPickErrMsg(nth(1n, r), nth(2n, r), "macro expansion failed"));
    } else {
      return cons(sym("direct"), srcPath);
    }
  } else {
    return cons(sym("direct"), srcPath);
  }
}

/** Reuse the validated compiler when the bundler already resolved it for Tier 1. */
// local
/** @caps (!fs-ro !exec !try) */
function xacBundleCompiler(opts: XacOpts, selfDir: string, bundle: unknown): XacResult<string> {
  const runner = (al_truthy(bundle) ? al_at(head(bundle), 2n) : null);
  if (al_truthy(runner)) {
    return cons(true, tail(runner));
  } else {
    return xacResolveCompiler(opts, selfDir);
  }
}

/** Expand likely macro sources for tooling; return tagged read failures for the caller's bundle cleanup. */
/** @caps (!fs !exec !try) */
export function xacMaybeExpandMacros(opts: XacOpts, selfDir: string, srcPath: string, bundle: unknown): XacTagged<unknown> {
  const r = xaTry(
    (() => {
      return readFile(srcPath);
    })
  );
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return cons(sym("err"), formatSexp(al_at(r, 1n)));
  } else if ((!(al_truthy(xacMayHaveDefmacroP(al_at(r, 1n)))))) {
    return cons(sym("direct"), srcPath);
  } else {
    return xacLetOkWith(
      e(cons(sym("err"), e)),
      (compiler(xacBundleCompiler(opts, selfDir, bundle)))(),
      xacExpandMacroInput(opts, cons(null, compiler), srcPath, al_at(r, 1n), bundle, true)
    );
  }
}

/** Skip expansion when the source has no macro token, reusing pre-read text `pre-src` when non-nil. */
// local
/** @caps (!fs !exec !try) */
function xacMacroSourceInputSrc(opts: XacOpts, runner: unknown, srcPath: string, bundle: unknown, required: boolean, preSrc: unknown): XacTagged<unknown> {
  const src = (stringp(preSrc) ? preSrc : null);
  if (stringp(src)) {
    if (al_truthy(xacMayHaveDefmacroP(src))) {
      return xacExpandMacroInput(opts, runner, srcPath, src, bundle, required);
    } else {
      return cons(sym("direct"), srcPath);
    }
  } else {
    const r = xaTry(
      (() => {
        return readFile(srcPath);
      })
    );
    if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
      if (al_truthy(required)) {
        return cons(sym("err"), formatSexp(al_at(r, 1n)));
      } else {
        return cons(sym("direct"), srcPath);
      }
    } else if (al_truthy(xacMayHaveDefmacroP(al_at(r, 1n)))) {
      return xacExpandMacroInput(opts, runner, srcPath, al_at(r, 1n), bundle, required);
    } else {
      return cons(sym("direct"), srcPath);
    }
  }
}

/** Skip expansion when the source has no macro token. Report required reads as tagged errors so callers can clean up. */
// local
/** @caps (!fs !exec !try) */
function xacMacroSourceInput(opts: XacOpts, runner: unknown, srcPath: string, bundle: unknown, required: boolean): XacTagged<unknown> {
  return xacMacroSourceInputSrc(opts, runner, srcPath, bundle, required, null);
}

/** Opportunistically expand for compile/JIT using pre-read `pre-src` when available, avoiding env/file I/O on macro-free files. */
// local
/** @caps (!fs !exec !try) */
function xacMacroCompileInputSrc(opts: XacOpts, runner: unknown, srcPath: string, bundle: unknown, preSrc: unknown): XacTagged<unknown> {
  if ((stringp(preSrc) && (!al_truthy(xacMayHaveDefmacroP(preSrc))))) {
    return cons(sym("direct"), srcPath);
  } else if (al_truthy(xacMacroCacheEnabledP(opts))) {
    const r = xaTry(
      (() => {
        return xacMacroSourceInputSrc(opts, runner, srcPath, bundle, null, preSrc);
      })
    );
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return al_at(r, 1n);
    } else {
      return cons(sym("direct"), srcPath);
    }
  } else {
    return cons(sym("direct"), srcPath);
  }
}

/** Opportunistically expand for compile/JIT, falling back to the original compiler path after a failed cache probe. */
// local
/** @caps (!fs !exec !try) */
function xacMacroCompileInput(opts: XacOpts, runner: unknown, srcPath: string, bundle: unknown): XacTagged<unknown> {
  return xacMacroCompileInputSrc(opts, runner, srcPath, bundle, null);
}

/** Find the first active CLI option key in ks rejected by a mode's allowed-key predicate. */
export function xacFindBadOptKey(ks: XacStrlist, opts: XacOpts, allowedP: ((a0: string) => boolean)): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const k = head(ks);
    if (((!((opts.get(k) ?? null) === null)) && (!al_truthy(allowedP(k))))) {
      return k;
    } else {
      return xacFindBadOptKey(tail(ks), opts, allowedP);
    }
  }
}

/** Whitelist option keys permitted alongside --expand-macros. */
export function xacExpandMacrosAllowedKeyP(k: string): boolean {
  return (
    al_equal(k, "lean-out-flag") ||
    (
      al_equal(k, "expand-macros") ||
      (
        al_equal(k, "file") ||
        (
          al_equal(k, "orig-file") ||
          (
            al_equal(k, "lean-out") ||
            (
              al_equal(k, "compiler") ||
              (
                al_equal(k, "lib-dir") ||
                (
                  al_equal(k, "mod-cache") ||
                  (al_equal(k, "no-macro-cache") || (al_equal(k, "json") || al_equal(k, "assemble")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Find the first active CLI option key incompatible with --expand-macros. */
export function xacExpandMacrosBadKey(ks: XacStrlist, opts: XacOpts): unknown {
  return xacFindBadOptKey(ks, opts, xacExpandMacrosAllowedKeyP);
}

/** Validate that --expand-macros is not combined with conflicting flags. */
export function xacExpandMacrosConflictErr(opts: XacOpts): unknown {
  const badk = xacExpandMacrosBadKey(mapKeys(opts), opts);
  if ((badk === null)) {
    return null;
  } else {
    return ("--expand-macros cannot be combined with " + xacFlagForKey(opts, badk));
  }
}

/** Guard --out for --expand-macros/--emit-air against control chars, symlinks, input aliasing, directories, and FIFOs/sockets. */
/** @caps (!fs-ro !exec !try) */
export function xacValidateExpandOut(opts: XacOpts, outP: unknown, compiler: string): unknown {
  if ((outP === null)) {
    return null;
  } else if (((al_len(outP) === 0n) || al_truthy(xacHasBadPathCtrlP(outP)))) {
    return ("invalid --out path: " + outP);
  } else {
    const shit = xacPathSymlinkHit(outP);
    if ((!(shit === null))) {
      return ("Security error: refusing symlinked --out path: " + shit);
    } else if (al_truthy(xacBuildOutputAliasP(opts, outP, compiler))) {
      return "output aliases a compiler input";
    } else if (al_truthy((() => {
      const st = xacTryStat(outP);
      return (al_truthy(st) ? nth(3n, st) : null);
    })())) {
      return ("--out path is a directory: " + outP);
    } else if (((!(al_equal(outP, "/dev/null"))) &&
      al_truthy((() => {
        const lst = xacTryLstat(outP);
        return (al_truthy(lst) ? al_bool((!((nth(2n, lst) & 61440n) === 32768n))) : null);
      })()))) {
      return ("Security error: refusing non-regular --out path: " + outP);
    } else {
      return null;
    }
  }
}

/** Handle --expand-macros: bundle imports, run xa-expand-program-source in the compiler, and emit to stdout or --out. */
/** @caps (!io !fs !exec !try) */
export function xacDoExpandMacros(opts: XacOpts, selfDir: string, t0: bigint): bigint {
  const fileP = (opts.get("file") ?? null);
  const confErr = xacExpandMacrosConflictErr(opts);
  if ((!(confErr === null))) {
    return xacErrOpts(opts, "expand-macros", confErr, 1n, t0);
  } else if ((fileP === null)) {
    return xacErrOpts(opts, "expand-macros", "--expand-macros requires --file <path>", 1n, t0);
  } else if ((!al_truthy(xacRegularFileP(fileP)))) {
    return xacErrOpts(opts, "expand-macros", ("input file not found: " + fileP), 1n, t0);
  } else {
    return xacLetTagged(
      e(xacErrOpts(opts, "expand-macros", e, 1n, t0)),
      sym("bundled"),
      workPath,
      bpair,
      xacPrepareBundledFile(opts, fileP, selfDir),
      xacLetOkWith(
        e(
          (() => {
            xacCleanupBundle(bpair);
            return xacErrOpts(opts, "expand-macros", e, 1n, t0);
          })()
        ),
        (compiler(xacBundleCompiler(opts, selfDir, bpair)))(),
        (() => {
          const outP = (opts.get("lean-out") ?? null);
          const oerr = xacValidateExpandOut(opts, outP, compiler);
          if ((!(oerr === null))) {
            xacCleanupBundle(bpair);
            return xacErrOpts(opts, "expand-macros", oerr, 1n, t0);
          } else {
            const probe = xaTry(
              (() => {
                const src = readFile(workPath);
                const ctx = (al_truthy(bpair) ? al_at(head(bpair), 1n) : (al_truthy(xacMayHaveDefmacroP(src)) ? xacMacroContext(opts, compiler) : null));
                return xacMacroProgram(cons(null, compiler), ctx, workPath, src, true);
              })
            );
            const ex = (al_eq(al_at(probe, 0n), sym("ok")) ? al_at(probe, 1n) : [1n, "", formatSexp(al_at(probe, 1n))]);
            const rc = nth(0n, ex);
            const out = nth(1n, ex);
            const err = nth(2n, ex);
            const nrc = xacNormRc(rc);
            xacCleanupBundle(bpair);
            if ((!(rc === 0n))) {
              if (al_truthy((opts.get("json") ?? null))) {
                return xacEmitJsonErr("expand-macros", xacPickErrMsg(out, err, "macro expansion failed"), nrc, t0);
              } else {
                xacForwardIo(out, err);
                return nrc;
              }
            } else {
              const outTxt = (((al_len(out) > 0n) && (!(al_at(out, -1n) === 10n))) ? (out + "\n") : out);
              const wres = (
                (outP === null)
                  ? [sym("ok"), null]
                  : xaTry(
                    (() => {
                      return writeFile(outP, outTxt);
                    })
                  )
              );
              if ((!(al_eq(al_at(wres, 0n), sym("ok"))))) {
                return xacErrOpts(
                  opts,
                  "expand-macros",
                  ("cannot write --out file " + outP + ": " + (stringp(al_at(wres, 1n)) ? al_at(wres, 1n) : formatSexp(al_at(wres, 1n)))),
                  1n,
                  t0
                );
              } else if (al_truthy((opts.get("json") ?? null))) {
                print(
                  bytesConcat(
                    [
                      "{\"ok\":true,\"stage\":\"expand-macros\",\"file\":",
                      xacJsonStr(xacOrigLabel(opts, "file")),
                      ((outP === null) ? (",\"stdout\":" + xacJsonStr(out)) : (",\"out\":" + xacJsonStr(outP))),
                      ",\"rc\":0,\"ms\":",
                      xacFormatMs((sysTimeNs() - t0)),
                      "}"
                    ]
                  )
                );
                return 0n;
              } else {
                if ((outP === null)) {
                  xacForwardIo(out, err);
                }
                return 0n;
              }
            }
          }
        })()
      )
    );
  }
}

/** Whitelist option keys permitted alongside --emit-air / --emit-air-l. */
export function xacEmitAirAllowedKeyP(k: string): boolean {
  return (
    al_equal(k, "lean-out-flag") ||
    (
      al_equal(k, "lean-out") ||
      (
        al_equal(k, "emit-air") ||
        (
          al_equal(k, "emit-air-l") ||
          (
            al_equal(k, "no-macro-cache") ||
            (
              al_equal(k, "mod-cache") ||
              (
                al_equal(k, "file") ||
                (
                  al_equal(k, "orig-file") ||
                  (
                    al_equal(k, "compiler") ||
                    (
                      al_equal(k, "lib-dir") ||
                      (
                        al_equal(k, "caps") ||
                        (
                          al_equal(k, "shake") ||
                          (
                            al_equal(k, "no-shake") ||
                            (
                              al_equal(k, "o2") ||
                              (
                                al_equal(k, "o1-set") ||
                                (
                                  al_equal(k, "strict-types") ||
                                  (al_equal(k, "fp-contract") || (al_equal(k, "json") || al_equal(k, "assemble")))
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

/** Find the first active CLI option key incompatible with --emit-air / --emit-air-l. */
export function xacEmitAirBadKey(ks: XacStrlist, opts: XacOpts): unknown {
  return xacFindBadOptKey(ks, opts, xacEmitAirAllowedKeyP);
}

/** Reject mutually exclusive or unsupported flag combinations with --emit-air / --emit-air-l. */
export function xacEmitAirConflictErr(opts: XacOpts): unknown {
  if ((al_truthy((opts.get("emit-air") ?? null)) && al_truthy((opts.get("emit-air-l") ?? null)))) {
    return "--emit-air and --emit-air-l are mutually exclusive";
  } else if ((!((opts.get("manifest") ?? null) === null))) {
    return "--emit-air/--emit-air-l does not support --aln-manifest (use --file <path>)";
  } else if (al_truthy(xacHasBadCtrlP((opts.get("caps") ?? null)))) {
    return "unsafe control character in --caps";
  } else {
    const badk = xacEmitAirBadKey(mapKeys(opts), opts);
    if ((badk === null)) {
      return null;
    } else {
      return ((al_truthy((opts.get("emit-air-l") ?? null)) ? "--emit-air-l" : "--emit-air") + " cannot be combined with " + xacFlagForKey(opts, badk));
    }
  }
}

/** Serialize caps, shake, and O2 options into the S-expression arg list for AIR text emission. */
export function xacEmitAirArgsStr(opts: XacOpts): string {
  const capsStr = al_map_get_or(opts, "caps", "all");
  return ("(" + xacLispStr(capsStr) + " " + (al_truthy((opts.get("shake") ?? null)) ? "t " : "nil ") + (al_truthy((opts.get("o2") ?? null)) ? "t)" : "nil)"));
}

/** Handle --emit-air and --emit-air-l: bundle imports, invoke the compiler's AIR text emitter, and write stdout or --out. */
/** @caps (!io !fs !exec !try) */
export function xacDoEmitAir(opts: XacOpts, selfDir: string, t0: bigint): bigint {
  const isL = (opts.get("emit-air-l") ?? null);
  const stage = (al_truthy(isL) ? "emit-air-l" : "emit-air");
  const fileP = (opts.get("file") ?? null);
  const confErr = xacEmitAirConflictErr(opts);
  if ((!(confErr === null))) {
    return xacErrOpts(opts, stage, confErr, 1n, t0);
  } else if ((fileP === null)) {
    return xacErrOpts(opts, stage, ("--" + stage + " requires --file <path>"), 1n, t0);
  } else if ((!al_truthy(xacRegularFileP(fileP)))) {
    return xacErrOpts(opts, stage, ("input file not found: " + fileP), 1n, t0);
  } else {
    return xacLetTagged(
      e(xacErrOpts(opts, stage, e, 1n, t0)),
      sym("bundled"),
      workPath,
      bpair,
      xacPrepareBundledFile(opts, fileP, selfDir),
      xacLetOkWith(
        e(
          (() => {
            xacCleanupBundle(bpair);
            return xacErrOpts(opts, stage, e, 1n, t0);
          })()
        ),
        (compiler(xacBundleCompiler(opts, selfDir, bpair)))(),
        (() => {
          const outP = (opts.get("lean-out") ?? null);
          const oerr = xacValidateExpandOut(opts, outP, compiler);
          if ((!(oerr === null))) {
            xacCleanupBundle(bpair);
            return xacErrOpts(opts, stage, oerr, 1n, t0);
          } else {
            const entry = (al_truthy(isL) ? "xa-emit-air-l-text" : "xa-emit-air-text");
            const cmd0 = [compiler, "--call", entry, "--aln-file-arg", workPath, "--args", xacEmitAirArgsStr(opts), "--raw"];
            const cmd1 = (al_truthy((opts.get("strict-types") ?? null)) ? append(cmd0, ["--strict-types"]) : cmd0);
            const fpc = (opts.get("fp-contract") ?? null);
            const cmd = ((fpc === null) ? cmd1 : append(cmd1, ["--", ("--fp-contract=" + fpc)]));
            const ex = sysExec(cmd, "");
            const rc = nth(0n, ex);
            const out = nth(1n, ex);
            const err = nth(2n, ex);
            const nrc = xacNormRc(rc);
            xacCleanupBundle(bpair);
            if ((!(rc === 0n))) {
              if (al_truthy((opts.get("json") ?? null))) {
                return xacEmitJsonErr(stage, xacPickErrMsg(out, err, "AIR emission failed"), nrc, t0);
              } else {
                xacForwardIo(out, err);
                return nrc;
              }
            } else {
              const outTxt = (((al_len(out) > 0n) && (!(al_at(out, -1n) === 10n))) ? (out + "\n") : out);
              const wres = (
                (outP === null)
                  ? [sym("ok"), null]
                  : xaTry(
                    (() => {
                      return writeFile(outP, outTxt);
                    })
                  )
              );
              if ((!(al_eq(al_at(wres, 0n), sym("ok"))))) {
                return xacErrOpts(
                  opts,
                  stage,
                  ("cannot write --out file " + outP + ": " + (stringp(al_at(wres, 1n)) ? al_at(wres, 1n) : formatSexp(al_at(wres, 1n)))),
                  1n,
                  t0
                );
              } else if (al_truthy((opts.get("json") ?? null))) {
                print(
                  bytesConcat(
                    [
                      "{\"ok\":true,\"stage\":",
                      xacJsonStr(stage),
                      ",\"file\":",
                      xacJsonStr(xacOrigLabel(opts, "file")),
                      ((outP === null) ? (",\"stdout\":" + xacJsonStr(outTxt)) : (",\"out\":" + xacJsonStr(outP))),
                      ",\"rc\":0,\"ms\":",
                      xacFormatMs((sysTimeNs() - t0)),
                      "}"
                    ]
                  )
                );
                return 0n;
              } else {
                if ((outP === null)) {
                  xacForwardIo(outTxt, err);
                }
                return 0n;
              }
            }
          }
        })()
      )
    );
  }
}

/** Return the smaller non-negative position of a and b, or -1 when both are negative. */
// local
function xacMinPos(a: bigint, b: bigint): bigint {
  if (((a >= 0n) && (b >= 0n))) {
    if ((a < b)) {
      return a;
    } else {
      return b;
    }
  } else if ((a >= 0n)) {
    return a;
  } else {
    return b;
  }
}

/**
 * Find earliest index >= start where s[st..st+5] matches ASCII case-insensitive "import",
 * scanning on the rarer 'p'/'P' byte at offset +2 to minimize candidate probes.
 */
// local
function xacFindImportCiFrom(s: string, i: bigint, last: bigint, pLo: bigint, pHi: bigint): bigint {
  const p1 = (((pLo === -2n) || ((pLo >= 0n) && (pLo < i))) ? bytesFindByte(s, i, 112n) : pLo);
  const p2 = (((pHi === -2n) || ((pHi >= 0n) && (pHi < i))) ? bytesFindByte(s, i, 80n) : pHi);
  const hit = xacMinPos(p1, p2);
  if (((hit < 0n) || (hit > last))) {
    return -1n;
  } else {
    const st = al_wrap((hit - 2n));
    if ((((bytesU32At(s, st) & 3755991007n) === 1330662729n) &&
      ((bytesU32At(s, hit) & 3755991007n) === 1414680400n))) {
      return st;
    } else {
      return xacFindImportCiFrom(s, al_wrap((hit + 1n)), last, p1, p2);
    }
  }
}

/** Return earliest index >= start where case-insensitive "import" occurs in s, or -1. */
// local
function xacFindImportPos(s: string, start: bigint, n: bigint): bigint {
  if ((al_wrap((start + 6n)) > n)) {
    return -1n;
  } else {
    return xacFindImportCiFrom(s, al_wrap((start + 2n)), al_wrap((n - 4n)), -2n, -2n);
  }
}

/** Search only at a candidate i/I. Folding bit 5 matches ASCII case pairs without copying the source. */
export function xacFindImportCase(s: string, i: bigint, last: bigint, lead: bigint): boolean {
  const p = bytesFindByte(s, i, lead);
  return (
    (p >= 0n)
      ? (
        (p <= last)
          ? (
            (((bytesU32At(s, p) & 3755991007n) === 1330662729n) &&
              ((bytesU32At(s, al_wrap((p + 2n))) & 3755991007n) === 1414680400n))
              ? true
              : xacFindImportCase(s, al_wrap((p + 1n)), last, lead)
          )
          : null
      )
      : null
  );
}

/** Strictly O(n) string-body skipper retaining the next '"' position across non-quote escapes (\n, \\, etc.). */
// local
function xacSkipStrBodyQ(s: string, i: bigint, n: bigint, q: bigint): bigint {
  if ((i >= n)) {
    return -1n;
  } else {
    const q1 = (((q === -2n) || ((q >= 0n) && (q < i))) ? bytesFindByte(s, i, 34n) : q);
    if ((q1 < 0n)) {
      return -1n;
    } else {
      const bs = bytesFindByte(s, i, 92n);
      if (((bs < 0n) || (bs > q1))) {
        return al_wrap((q1 + 1n));
      } else if ((al_wrap((bs + 1n)) >= n)) {
        return -1n;
      } else {
        return xacSkipStrBodyQ(s, al_wrap((bs + 2n)), n, q1);
      }
    }
  }
}

/** Advance past a double-quoted string literal body starting at i in O(n) time, returning index after closing '"' or -1 on EOF. */
export function xacSkipStrBody(s: string, i: bigint, n: bigint): bigint {
  return xacSkipStrBodyQ(s, i, n, -2n);
}

/** Jump-scan outside strings and ';' comments for '|' or case-insensitive "import" using cached native byte-search cursors. */
// local
function xacScanCodeImportFast(s: string, i: bigint, n: bigint, nq: bigint, ns: bigint, nb: bigint, ni: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const b1 = (((nb === -2n) || ((nb >= 0n) && (nb < i))) ? bytesFindByte(s, i, 124n) : nb);
    const i1 = (((ni === -2n) || ((ni >= 0n) && (ni < i))) ? xacFindImportPos(s, i, n) : ni);
    const hit = xacMinPos(b1, i1);
    if ((hit < 0n)) {
      return null;
    } else {
      const q1 = (((nq === -2n) || ((nq >= 0n) && (nq < i))) ? bytesFindByte(s, i, 34n) : nq);
      const s1 = (((ns === -2n) || ((ns >= 0n) && (ns < i))) ? bytesFindByte(s, i, 59n) : ns);
      const delim = xacMinPos(q1, s1);
      if (((delim < 0n) || (hit < delim))) {
        return true;
      } else if ((delim === q1)) {
        const nxt = xacSkipStrBody(s, al_wrap((delim + 1n)), n);
        if ((nxt < 0n)) {
          return true;
        } else {
          return xacScanCodeImportFast(s, nxt, n, -2n, s1, b1, i1);
        }
      } else {
        const nl = bytesFindByte(s, al_wrap((delim + 1n)), 10n);
        if ((nl < 0n)) {
          return null;
        } else {
          return xacScanCodeImportFast(s, al_wrap((nl + 1n)), n, q1, -2n, b1, i1);
        }
      }
    }
  }
}

/** Return nil when no '|' or case-insensitive "import" occurs outside strings and comments, skipping full AST parse. */
export function xacSrcMayHaveImportCodeP(s: string): boolean {
  const n = al_len(s);
  const st = xacSkipShebang(s, n);
  return xacScanCodeImportFast(s, st, n, -2n, -2n, -2n, -2n);
}

/** Preserve the conservative reader gate: import text anywhere, bars, or backslashes trigger the full parse. */
export function xacMayHaveImportP(s: unknown): boolean {
  return (
    al_bool((!(s === null))) &&
    (
      al_bool((bytesFindByte(s, 0n, 124n) >= 0n)) ||
      (
        al_bool((bytesFindByte(s, 0n, 92n) >= 0n)) ||
        al_bool((xacFindImportPos(s, 0n, al_len(s)) >= 0n))
      )
    )
  );
}

/** Check whether a byte is a valid leading character of a dotted module path segment (letter or underscore). */
export function xacModSegStartP(c: bigint): boolean {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_bool((c === 95n)))
  );
}

/** Check whether a byte is valid inside a module path segment (alphanumeric, underscore, or hyphen). */
export function xacModSegCharP(c: bigint): boolean {
  return al_or(
    xacModSegStartP(c),
    () => ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 45n)))
  );
}

/** Validate dot-separated module segments (at most 8 segments, no empty segments, safe identifier charset). */
export function xacValidModNameLoop(s: string, i: bigint, n: bigint, segLen: bigint, segCnt: bigint): boolean {
  if ((i >= n)) {
    return (al_bool((segLen > 0n)) && al_bool((segCnt <= 8n)));
  } else {
    const c = al_at(s, i);
    if ((c === 46n)) {
      if (((segLen === 0n) || (segCnt >= 8n))) {
        return null;
      } else {
        return xacValidModNameLoop(s, al_wrap((i + 1n)), n, 0n, al_wrap((segCnt + 1n)));
      }
    } else if ((segLen === 0n)) {
      if (al_truthy(xacModSegStartP(c))) {
        return xacValidModNameLoop(s, al_wrap((i + 1n)), n, 1n, segCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xacModSegCharP(c))) {
      return xacValidModNameLoop(s, al_wrap((i + 1n)), n, al_wrap((segLen + 1n)), segCnt);
    } else {
      return null;
    }
  }
}

/** Enforce module name syntax (1..64 bytes, safe dotted segments) to block path traversal in (import ...). */
export function xacValidModNameP(name: unknown): boolean {
  if (((name === null) || (!stringp(name)))) {
    return null;
  } else {
    const n = al_len(name);
    if (((n === 0n) || (n > 64n))) {
      return null;
    } else {
      return xacValidModNameLoop(name, 0n, n, 0n, 1n);
    }
  }
}

/** Tail-recursively split a validated dotted module name on '.' into path segments. */
export function xacSplitModSegsLoop(s: string, i: bigint, n: bigint, start: bigint, acc: XacStrlist): XacStrlist {
  if ((i >= n)) {
    return reverse(cons(al_sub(s, start, n), acc));
  } else if ((al_at(s, i) === 46n)) {
    return xacSplitModSegsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(al_sub(s, start, i), acc));
  } else {
    return xacSplitModSegsLoop(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Split a module name like 'a.b.c' into relative directory/file segments. */
export function xacSplitModSegs(name: string): XacStrlist {
  return xacSplitModSegsLoop(name, 0n, al_len(name), 0n, null);
}

/** Test via sys-lstat whether a path (with trailing slashes stripped) is itself a symbolic link. */
/** @caps (!fs-ro !try) */
export function xacSymlinkP(path: unknown): boolean {
  if (((path === null) || (al_len(path) === 0n) || al_truthy(xacHasBadPathCtrlP(path)))) {
    return null;
  } else {
    return xacLstatSymlinkP(xacStripTrailingSlashes(path));
  }
}

/** Check via sys-stat that a path exists and is a directory. */
/** @caps (!fs-ro !try) */
export function xacDirP(p: string): boolean {
  const st = xacTryStat(p);
  return (al_bool((!(st === null))) && al_bool((!(nth(3n, st) === null))));
}

/** Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match. */
export function xacProcEnvFindLoop(buf: string, pos: bigint, n: bigint, name: string, nlen: bigint): unknown {
  if ((pos >= n)) {
    return null;
  } else {
    const nul = bytesFindByte(buf, pos, 0n);
    const end = ((nul < 0n) ? n : nul);
    const elen = al_wrap((end - pos));
    if (((elen > nlen) &&
      (al_at(buf, al_wrap((pos + nlen))) === 61n) &&
      al_truthy(xacMatchAtLoop(buf, pos, name, 0n, nlen)))) {
      return cons(true, al_sub(buf, al_wrap((pos + al_wrap((nlen + 1n)))), end));
    } else {
      return xacProcEnvFindLoop(buf, al_wrap((end + 1n)), n, name, nlen);
    }
  }
}

/** Read /proc/self/environ once into a reusable buffer (or nil when procfs is absent). */
// local
/** @caps (!fs-ro !try) */
function xacReadProcEnv(): unknown {
  const pr = xaTry(
    (() => {
      return readFile("/proc/self/environ");
    })
  );
  if (al_eq(al_at(pr, 0n), sym("ok"))) {
    return al_at(pr, 1n);
  } else {
    return null;
  }
}

/** Look up an environment variable in a pre-read /proc/self/environ buffer, falling back to xac-getenv when nil. */
// local
/** @caps (!fs-ro !exec !try) */
function xacEnvInBuf(buf: unknown, name: string): unknown {
  if (stringp(buf)) {
    const hit = xacProcEnvFindLoop(buf, 0n, al_len(buf), name, al_len(name));
    if ((hit === null)) {
      return null;
    } else {
      return tail(hit);
    }
  } else {
    return xacGetenv(name);
  }
}

/** Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent. */
/** @caps (!fs-ro !exec !try) */
export function xacGetenv(name: string): unknown {
  const pr = xaTry(
    (() => {
      return readFile("/proc/self/environ");
    })
  );
  if (al_eq(al_at(pr, 0n), sym("ok"))) {
    const buf = al_at(pr, 1n);
    const hit = xacProcEnvFindLoop(buf, 0n, al_len(buf), name, al_len(name));
    if ((hit === null)) {
      return null;
    } else {
      return tail(hit);
    }
  } else {
    const shCmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\"";
    const ex = sysExec(["/bin/sh", "-c", shCmd, "_", name], "");
    if ((nth(0n, ex) === 0n)) {
      return nth(1n, ex);
    } else {
      return null;
    }
  }
}

/** Check whether a segment list contains "." or ".." traversal components. */
export function xacHasDotSegP(segs: XacStrlist): boolean {
  if ((segs === null)) {
    return null;
  } else if ((al_equal(head(segs), ".") || al_equal(head(segs), ".."))) {
    return true;
  } else {
    return xacHasDotSegP(tail(segs));
  }
}

/** Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else sys-getcwd) or nil on error. */
/** @caps (!fs-ro !exec !try) */
export function xacLogicalCwd(): unknown {
  const phys = xacCurrentDir();
  if ((phys === null)) {
    return null;
  } else {
    const pwdRaw = xacGetenv("PWD");
    if (((!(pwdRaw === null)) && al_truthy(xacAbsPathP(pwdRaw)) && (!al_truthy(xacHasBadCtrlP(pwdRaw))))) {
      const pwdClean = xacStripTrailingSlashes(pwdRaw);
      if (((!al_truthy(xacHasDotSegP(xacSplitPathSegs(pwdClean)))) &&
        al_truthy(xacDirP(pwdClean)) &&
        al_equal(xacRealpath(pwdClean), phys))) {
        return pwdClean;
      } else {
        return phys;
      }
    } else {
      return phys;
    }
  }
}

/** Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it. */
/** @caps (!fs-ro !try) */
export function xacWalkAbsSymlinkStack(segs: XacStrlist, stk: XacStrlist): unknown {
  if ((segs === null)) {
    return null;
  } else {
    const seg = head(segs);
    const rem = tail(segs);
    if ((al_equal(seg, "") || al_equal(seg, "."))) {
      return xacWalkAbsSymlinkStack(rem, stk);
    } else if (al_equal(seg, "..")) {
      return xacWalkAbsSymlinkStack(rem, ((stk === null) ? null : tail(stk)));
    } else {
      const nextP = ((stk === null) ? ("/" + seg) : (head(stk) + "/" + seg));
      if (al_truthy(xacLstatSymlinkP(nextP))) {
        const os = ((stk === null) ? xacAppleOsSymlinkTarget(nextP) : null);
        if ((os === null)) {
          return nextP;
        } else {
          return xacWalkAbsSymlinkStack(rem, [os, "/private"]);
        }
      } else {
        return xacWalkAbsSymlinkStack(rem, cons(nextP, stk));
      }
    }
  }
}

/** Incrementally walk a relative path's segments with a normalized stack (preserving leading '..'), lstat-checking every pushed component before '..' can pop it. */
/** @caps (!fs-ro !try) */
export function xacWalkRelSymlinkStack(segs: XacStrlist, stk: unknown): unknown {
  if ((segs === null)) {
    return null;
  } else {
    const seg = head(segs);
    const rem = tail(segs);
    if ((al_equal(seg, "") || al_equal(seg, "."))) {
      return xacWalkRelSymlinkStack(rem, stk);
    } else if (al_equal(seg, "..")) {
      if (((!(stk === null)) && (!(al_equal(head(head(stk)), ".."))))) {
        return xacWalkRelSymlinkStack(rem, tail(stk));
      } else {
        const nextP = ((stk === null) ? ".." : (tail(head(stk)) + "/.."));
        return xacWalkRelSymlinkStack(rem, cons(cons("..", nextP), stk));
      }
    } else {
      const nextP = ((stk === null) ? seg : (tail(head(stk)) + "/" + seg));
      if (al_truthy(xacLstatSymlinkP(nextP))) {
        return nextP;
      } else {
        return xacWalkRelSymlinkStack(rem, cons(cons(seg, nextP), stk));
      }
    }
  }
}

/** Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot evade symlink guards. */
/** @caps (!fs-ro !try) */
export function xacCheckAbsSymlinkHit(absPath: string): unknown {
  return xacWalkAbsSymlinkStack(xacSplitPathSegs(absPath), null);
}

/** Check every incrementally-pushed prefix of a relative path without prepending $PWD. */
/** @caps (!fs-ro !try) */
export function xacCheckRelSymlinkHit(relPath: string): unknown {
  return xacWalkRelSymlinkStack(xacSplitPathSegs(relPath), null);
}

/** Walk prefix components of a read-only module or --lib-dir path via sys-lstat without prepending $PWD for relative paths. */
/** @caps (!fs-ro !try) */
export function xacModPathSymlinkHit(path: unknown): unknown {
  if (((path === null) || (al_len(path) === 0n))) {
    return null;
  } else if (al_truthy(xacHasBadPathCtrlP(path))) {
    return path;
  } else {
    const p = xacStripTrailingSlashes(path);
    if (al_truthy(xacAbsPathP(p))) {
      return xacCheckAbsSymlinkHit(p);
    } else {
      return xacCheckRelSymlinkHit(p);
    }
  }
}

/** Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat, optionally permitting legal POSIX tab/LF/CR bytes. */
/** @caps (!fs-ro !exec !try) */
export function xacPathSymlinkHitEx(path: unknown, allowWsCtrl: boolean): unknown {
  if (((path === null) || (al_len(path) === 0n))) {
    return null;
  } else if (al_truthy((al_truthy(allowWsCtrl) ? xacHasBadCtrlP(path) : xacHasBadPathCtrlP(path)))) {
    return path;
  } else {
    const p = xacStripTrailingSlashes(path);
    if (al_truthy(xacAbsPathP(p))) {
      return xacCheckAbsSymlinkHit(p);
    } else {
      const lcwd = xacLogicalCwd();
      if ((lcwd === null)) {
        return path;
      } else {
        return xacCheckAbsSymlinkHit(xacPathJoin(lcwd, p));
      }
    }
  }
}

/** Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat. */
/** @caps (!fs-ro !exec !try) */
export function xacPathSymlinkHit(path: unknown): unknown {
  return xacPathSymlinkHitEx(path, null);
}

/** Validate that --lib-dir has no control chars, contains no symlinks along its path, and is an existing directory. */
/** @caps (!fs-ro !try) */
export function xacValidateLibDir(opts: XacOpts): unknown {
  const ld = (opts.get("lib-dir") ?? null);
  if ((ld === null)) {
    return null;
  } else if (((al_len(ld) === 0n) || al_truthy(xacHasBadPathCtrlP(ld)))) {
    return ("--lib-dir is invalid: " + ld);
  } else {
    const shit = xacModPathSymlinkHit(ld);
    if ((!(shit === null))) {
      return ("Security error: refusing symlinked --lib-dir path: " + shit);
    } else {
      const st = xacTryStat(ld);
      if (((st === null) || (nth(3n, st) === null))) {
        return ("--lib-dir is not an existing directory: " + ld);
      } else {
        return null;
      }
    }
  }
}

/** Walk module segments under a verified root via sys-lstat, refusing symlinks and non-regular leaf files. */
/** @caps (!fs-ro !try) */
export function xacProbeModSegsLoop(cur: string, segs: XacStrlist): XacTagged<unknown> {
  if ((segs === null)) {
    return cons(sym("missing"), null);
  } else {
    const lastP = al_bool((tail(segs) === null));
    const seg = (al_truthy(lastP) ? (head(segs) + ".aln") : head(segs));
    const nextP = ((al_at(cur, -1n) === 47n) ? (cur + seg) : (cur + "/" + seg));
    const st = xacTryLstat(nextP);
    if ((st === null)) {
      return cons(sym("missing"), null);
    } else if (((nth(2n, st) & 61440n) === 40960n)) {
      return cons(sym("sec"), ("Security error: refusing symlinked module path: " + nextP));
    } else if (al_truthy(lastP)) {
      if (((nth(2n, st) & 61440n) === 32768n)) {
        return cons(sym("ok"), nextP);
      } else {
        return cons(sym("sec"), ("Security error: module path is not a regular file: " + nextP));
      }
    } else if ((nth(3n, st) === null)) {
      return cons(sym("missing"), null);
    } else {
      return xacProbeModSegsLoop(nextP, tail(segs));
    }
  }
}

/** Pre-validate a module search root once (control chars, symlink-free prefix, and directory check) for repeated DFS lookups. */
// local
/** @caps (!fs-ro !try) */
function xacPrepModRoot(root: unknown): XacTagged<unknown> {
  if (((root === null) || (al_len(root) === 0n))) {
    return cons(sym("missing"), null);
  } else if (al_truthy(xacHasBadPathCtrlP(root))) {
    return cons(sym("sec"), ("Security error: invalid search root: " + root));
  } else {
    const r = xacStripTrailingSlashes(root);
    if ((al_len(r) === 0n)) {
      return cons(sym("missing"), null);
    } else {
      const shit = xacModPathSymlinkHit(r);
      if ((!(shit === null))) {
        return cons(sym("sec"), ("Security error: refusing symlinked module path: " + shit));
      } else {
        const rst = xacTryLstat(r);
        if (((rst === null) || (nth(3n, rst) === null))) {
          return cons(sym("missing"), null);
        } else {
          return cons(sym("ok"), r);
        }
      }
    }
  }
}

/** Probe a module under an already-validated search root descriptor without repeating ancestor lstat walks. */
// local
/** @caps (!fs-ro !try) */
function xacProbePreppedRoot(prep: XacTagged<unknown>, segs: XacStrlist): XacTagged<unknown> {
  if (al_eq(head(prep), sym("ok"))) {
    return xacProbeModSegsLoop(tail(prep), segs);
  } else {
    return prep;
  }
}

/** Locate an imported module file using pre-validated entry-dir and lib-dir descriptors. */
// local
/** @caps (!fs-ro !try) */
function xacFindModFilePrepped(modName: string, entryR: XacTagged<unknown>, libR: XacTagged<unknown>, entryDir: string, libDir: unknown): XacTagged<string> {
  if ((!al_truthy(xacValidModNameP(modName)))) {
    return cons(sym("err"), ("Security error: invalid module name: " + modName));
  } else {
    const segs = xacSplitModSegs(modName);
    const r1 = xacProbePreppedRoot(entryR, segs);
    if (al_eq(head(r1), sym("ok"))) {
      return r1;
    } else if (al_eq(head(r1), sym("sec"))) {
      return cons(sym("err"), tail(r1));
    } else if ((!(libDir === null))) {
      const r2 = xacProbePreppedRoot(libR, segs);
      if (al_eq(head(r2), sym("ok"))) {
        return r2;
      } else if (al_eq(head(r2), sym("sec"))) {
        return cons(sym("err"), tail(r2));
      } else {
        return cons(
          sym("err"),
          ("Module error: module '" + modName + "' not found in " + entryDir + " or " + libDir)
        );
      }
    } else {
      return cons(sym("err"), ("Module error: module '" + modName + "' not found in " + entryDir));
    }
  }
}

/** Safely resolve a module under a trusted root via native sys-lstat, refusing symlinks at any ancestor or leaf and requiring a regular file. */
/** @caps (!fs-ro !try) */
export function xacProbeModInRoot(root: string, segs: XacStrlist): XacTagged<unknown> {
  return xacProbePreppedRoot(xacPrepModRoot(root), segs);
}

/** Locate an imported module file by probing the entry directory first and optional --lib-dir second. */
/** @caps (!fs-ro !try) */
export function xacFindModFile(modName: string, entryDir: string, libDir: unknown): XacTagged<string> {
  return xacFindModFilePrepped(modName, xacPrepModRoot(entryDir), xacPrepModRoot(libDir), entryDir, libDir);
}

/** Format a non-symbol (import ...) argument for security error reporting. */
export function xacFormatBadModArg(arg: unknown): string {
  if (stringp(arg)) {
    return arg;
  } else if ((arg === null)) {
    return "nil";
  } else if (al_eq(arg, true)) {
    return "t";
  } else if (symbolp(arg)) {
    return al_str(arg);
  } else {
    return formatSexp(arg);
  }
}

/** Validate one (import <sym>) form against module naming rules and self-import cycles, deduplicating seen imports. */
export function xacCheckImportForm(form: [unknown, unknown], curMod: unknown, seenImps: XacStrset, impsRev: XacStrlist): XacResult<unknown> {
  if ((!pairp(form[1]))) {
    return cons(null, "Security error: invalid module name: ");
  } else {
    const arg = head(tail(form));
    if ((!symbolp(arg))) {
      return cons(null, ("Security error: invalid module name: " + xacFormatBadModArg(arg)));
    } else {
      const nm = al_str(arg);
      if ((!al_truthy(xacValidModNameP(nm)))) {
        return cons(null, ("Security error: invalid module name: " + nm));
      } else if (((!(curMod === null)) && al_equal(nm, curMod))) {
        return cons(null, ("Module error: circular import detected: " + curMod + " -> " + curMod));
      } else if (seenImps.has(nm)) {
        return cons(true, cons(seenImps, impsRev));
      } else {
        return cons(true, cons(mapPut(seenImps, nm, true), cons(nm, impsRev)));
      }
    }
  }
}

/** Scan direct child forms inside a (module ...) block to collect and validate its (import ...) declarations. */
export function xacScanModChildren(forms: unknown, curMod: unknown, seenImps: XacStrset, impsRev: XacStrlist): XacResult<unknown> {
  if ((!pairp(forms))) {
    return cons(true, cons(seenImps, impsRev));
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("import")))) {
      return xacLetOk(
        (ir(xacCheckImportForm(f, curMod, seenImps, impsRev)))(),
        xacScanModChildren(tail(forms), curMod, head(ir), tail(ir))
      );
    } else {
      return xacScanModChildren(tail(forms), curMod, seenImps, impsRev);
    }
  }
}

/** Walk top-level forms of a file to collect inline (module ...) names and deduplicated (import ...) dependencies. */
export function xacScanAstModsLoop(forms: unknown, inlines: XacStrset, seenImps: XacStrset, impsRev: XacStrlist): XacResult<unknown> {
  if ((!pairp(forms))) {
    return cons(true, [inlines, reverse(impsRev)]);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("module")))) {
      const mname = ((pairp(tail(f)) && symbolp(head(tail(f)))) ? al_str(head(tail(f))) : null);
      const in2 = ((!(mname === null)) ? mapPut(inlines, mname, true) : inlines);
      return xacLetOk(
        (cr(
          (
            pairp(tail(f))
              ? xacScanModChildren(tail(tail(f)), mname, seenImps, impsRev)
              : cons(true, cons(seenImps, impsRev))
          )
        ))(),
        xacScanAstModsLoop(tail(forms), in2, head(cr), tail(cr))
      );
    } else if ((pairp(f) && al_eq(head(f), sym("import")))) {
      return xacLetOk(
        (ir(xacCheckImportForm(f, null, seenImps, impsRev)))(),
        xacScanAstModsLoop(tail(forms), inlines, head(ir), tail(ir))
      );
    } else {
      return xacScanAstModsLoop(tail(forms), inlines, seenImps, impsRev);
    }
  }
}

/** Scan a parsed file's top-level forms for inline module declarations and imported module names. */
export function xacScanAstModsImports(forms: unknown): XacResult<unknown> {
  return xacScanAstModsLoop(forms, new Map(), new Map(), null);
}

/** Filter out inline-defined modules from an import list, retaining only external file dependencies. */
export function xacFilterExtImportsLoop(imps: XacStrlist, inlines: XacStrset, acc: XacStrlist): XacStrlist {
  if ((imps === null)) {
    return reverse(acc);
  } else {
    const m = head(imps);
    if (inlines.has(m)) {
      return xacFilterExtImportsLoop(tail(imps), inlines, acc);
    } else {
      return xacFilterExtImportsLoop(tail(imps), inlines, cons(m, acc));
    }
  }
}

/** Format a circular (import ...) chain from the active DFS stack for module error diagnostics. */
export function xacFormatCycleLoop(active: XacStrlist, target: string, acc: XacStrlist): string {
  if ((active === null)) {
    return stringJoin(cons(target, acc), " -> ");
  } else {
    const m = head(active);
    if (al_equal(m, target)) {
      return stringJoin(cons(m, acc), " -> ");
    } else {
      return xacFormatCycleLoop(tail(active), target, cons(m, acc));
    }
  }
}

/** Push pending ('visit mod depth) frames onto the explicit iterative DFS stack. */
export function xacPushVisitFrames(imps: XacStrlist, depth: bigint, stack: readonly unknown[]): readonly unknown[] {
  if ((imps === null)) {
    return stack;
  } else {
    return xacPushVisitFrames(tail(imps), depth, cons([sym("visit"), head(imps), depth], stack));
  }
}

/** Return true when `--mod-cache` is not disabled by global or script cache bypass env vars in `eb`. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMcEnabledBufP(eb: unknown): boolean {
  return (
    al_bool((!(al_equal(xacEnvInBuf(eb, "NO_CACHE"), "1")))) &&
    (
      al_bool((!(al_equal(xacEnvInBuf(eb, "ALIEN_NO_MOD_CACHE"), "1")))) &&
      (
        al_bool((!(al_equal(xacEnvInBuf(eb, "ALIEN_NO_DERIVED_CACHE"), "1")))) &&
        al_bool((!(al_equal(xacEnvInBuf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1"))))
      )
    )
  );
}

/** Return true when `--mod-cache` is not disabled by global or script cache bypass env vars. */
// local
/** @caps (!fs-ro !exec !try) */
function xacMcEnabledP(): boolean {
  return xacMcEnabledBufP(xacReadProcEnv());
}

/** Build private user-owned candidate roots for bare `--mod-cache` (never falling back to world-shared `/tmp`). */
// local
/** @caps (!fs-ro !exec !try) */
function xacMcDefaultRoots(): readonly unknown[] {
  const direct = xacMacroCacheEnv("ALIEN_MOD_CACHE");
  if (al_truthy(direct)) {
    if (al_truthy(xacAbsPathP(direct))) {
      return [cons(direct, null)];
    } else {
      return null;
    }
  } else {
    const derived = xacMacroCacheEnv("ALIEN_DERIVED_CACHE");
    if (al_truthy(derived)) {
      if (al_truthy(xacAbsPathP(derived))) {
        return [cons(xacPathJoin(derived, "modcache"), true)];
      } else {
        return null;
      }
    } else {
      const xdg = xacMacroCacheEnv("XDG_CACHE_HOME");
      if (al_truthy(xacAbsPathP(xdg))) {
        return [cons(xacPathJoin(xdg, "alien-modcache"), null)];
      } else {
        const home = xacMacroCacheEnv("HOME");
        const rt = xacMacroCacheEnv("XDG_RUNTIME_DIR");
        const c2 = (al_truthy(xacAbsPathP(rt)) ? [cons(xacPathJoin(rt, "alien-modcache"), null)] : null);
        if (al_truthy(xacAbsPathP(home))) {
          return cons(
            cons(xacPathJoin(home, ".cache/alien-modcache"), true),
            cons(cons(xacPathJoin(home, ".alien-modcache"), null), c2)
          );
        } else {
          return c2;
        }
      }
    }
  }
}

/** Filter out `.` segments while rejecting `..` segments; returns `(cons t segs)` or `(cons nil nil)`. */
// local
function xacMcCleanSegs(segs: XacStrlist, acc: XacStrlist): [boolean, unknown] {
  if ((segs === null)) {
    return cons(true, reverse(acc));
  } else if (al_equal(head(segs), ".")) {
    return xacMcCleanSegs(tail(segs), acc);
  } else if (al_equal(head(segs), "..")) {
    return cons(null, null);
  } else {
    return xacMcCleanSegs(tail(segs), cons(head(segs), acc));
  }
}

/** Normalize an explicit `--mod-cache` directory to a clean absolute path (resolving relative paths against CWD). */
// local
/** @caps (!fs-ro !try) */
function xacMcNormAbs(raw: string): unknown {
  if (((al_len(raw) === 0n) || al_truthy(xacHasBadPathCtrlP(raw)))) {
    return null;
  } else {
    const abs_2 = (
      al_truthy(xacAbsPathP(raw))
        ? raw
        : (() => {
          const cr = xaTry(
            (() => {
              return sysGetcwd();
            })
          );
          if ((al_eq(al_at(cr, 0n), sym("ok")) &&
            stringp(al_at(cr, 1n)) &&
            al_truthy(xacAbsPathP(al_at(cr, 1n))))) {
            return xacPathJoin(al_at(cr, 1n), raw);
          } else {
            return null;
          }
        })()
    );
    const segs = (stringp(abs_2) ? xacSplitPathSegs(abs_2) : null);
    const cln = (pairp(segs) ? xacMcCleanSegs(segs, null) : cons(null, null));
    if ((al_truthy(cln[0]) && pairp(cln[1]))) {
      return cons(("/" + stringJoin(cln[1], "/")), cln[1]);
    } else {
      return null;
    }
  }
}

/**
 * Resolve and strictly validate the `--mod-cache` directory via mode-0700 non-symlink DAC checks using one env read.
 * Returns `('ok . abs-dir)`, `('off . nil)` when disabled/unavailable, or `('err . msg)` on unsafe explicit `--mod-cache`.
 */
/** @caps (!fs !exec !try) */
export function xacMcResolveDirChecked(opts: XacOpts): XacTagged<unknown> {
  const optV = (opts.get("mod-cache") ?? null);
  const eb = xacReadProcEnv();
  if ((!stringp(optV))) {
    const envV = xacEnvInBuf(eb, "ALIEN_MOD_CACHE");
    if (((envV === null) ||
      (al_len(envV) === 0n) ||
      (!al_truthy(xacAbsPathP(envV))) ||
      (!al_truthy(xacMcEnabledBufP(eb))))) {
      return cons(sym("off"), null);
    } else {
      const ready = (al_truthy(xacMacroCacheDacP()) ? xacMacroTryRoots([cons(envV, null)]) : null);
      if (stringp(ready)) {
        return cons(sym("ok"), ready);
      } else {
        return cons(sym("off"), null);
      }
    }
  } else if ((!al_truthy(xacMcEnabledBufP(eb)))) {
    return cons(sym("off"), null);
  } else if ((al_len(optV) > 0n)) {
    if ((!(al_truthy(head(xacMcCleanSegs(xacSplitPathSegs(optV), null)))))) {
      return cons(
        sym("err"),
        ("unsafe --mod-cache directory: " + optV + " (--mod-cache path must not contain '..')")
      );
    } else {
      const norm = (al_truthy(xacMacroCacheDacP()) ? xacMcNormAbs(optV) : null);
      if ((norm === null)) {
        return cons(
          sym("err"),
          ("unsafe --mod-cache directory: " + optV + " (must be a private mode-0700 non-symlink directory)")
        );
      } else {
        const ready = xacMacroEnsureDir(head(norm), tail(norm), null);
        if (stringp(ready)) {
          return cons(sym("ok"), ready);
        } else {
          return cons(
            sym("err"),
            ("unsafe --mod-cache directory: " + optV + " (must be a private mode-0700 non-symlink directory)")
          );
        }
      }
    }
  } else {
    const ready = (al_truthy(xacMacroCacheDacP()) ? xacMacroTryRoots(xacMcDefaultRoots()) : null);
    if (stringp(ready)) {
      return cons(sym("ok"), ready);
    } else {
      return cons(sym("off"), null);
    }
  }
}

/**
 * Compute verified SHA-256 fingerprints for both compiler and CLI self-exe in ONE batched `/usr/bin/stat` call.
 * Returns `(vec comp-rec self-fp)` where `comp-rec` is `#(comp-real comp-st comp-fp)` or nil.
 */
/** @caps (!fs !exec !try) */
export function xacMcDualFps(mcDir: string, compiler: unknown): readonly unknown[] {
  const cpath = ((stringp(compiler) && (al_len(compiler) > 0n)) ? xacRealpath(compiler) : null);
  const spath = xacMcSelfExePath(null);
  const cst = (stringp(cpath) ? xacTryStat(cpath) : null);
  const sst = (stringp(spath) ? xacTryStat(spath) : null);
  const cBig = (al_truthy(xacStatRegularP(cst)) ? al_bool((head(cst) > 262144n)) : null);
  const sBig = (al_truthy(xacStatRegularP(sst)) ? al_bool((head(sst) > 262144n)) : null);
  const fps = ((al_truthy(cBig) && al_truthy(sBig)) ? xacMacroStatFps([cpath, spath]) : (al_truthy(cBig) ? xacMacroStatFps([cpath]) : (al_truthy(sBig) ? xacMacroStatFps([spath]) : null)));
  const csfp = ((al_truthy(cBig) && pairp(fps)) ? head(fps) : null);
  const ssfp = ((al_truthy(cBig) && al_truthy(sBig) && pairp(fps) && pairp(tail(fps))) ? head(tail(fps)) : (((!al_truthy(cBig)) && al_truthy(sBig) && pairp(fps)) ? head(fps) : null));
  const cdig = (
    al_truthy(xacStatRegularP(cst))
      ? xacMacroCompilerDigestFp(mcDir, cpath, head(cst), csfp)
      : null
  );
  const sdig = (
    al_truthy(xacStatRegularP(sst))
      ? xacMacroCompilerDigestFp(mcDir, spath, head(sst), ssfp)
      : null
  );
  const crec = (
    (stringp(cdig) && (al_len(cdig) === 64n) && al_equal(cst, xacTryStat(cpath)))
      ? [cpath, cst, cdig]
      : null
  );
  const sfp = ((stringp(sdig) && (al_len(sdig) === 64n) && al_equal(sst, xacTryStat(spath))) ? sdig : null);
  return [crec, sfp];
}

/** Compute a verified compiler binary SHA-256 fingerprint cached inside `mc-dir`, failing closed (nil) on any error. */
/** @caps (!fs !exec !try) */
export function xacMcCompFp(mcDir: string, compiler: unknown): unknown {
  if ((!(stringp(compiler) && (al_len(compiler) > 0n)))) {
    return null;
  } else {
    const path = xacRealpath(compiler);
    const st = (stringp(path) ? xacTryStat(path) : null);
    const dig = (al_truthy(xacStatRegularP(st)) ? xacMacroCompilerDigest(mcDir, path, head(st)) : null);
    if ((stringp(dig) && (al_len(dig) === 64n) && al_equal(st, xacTryStat(path)))) {
      return dig;
    } else {
      return null;
    }
  }
}

/** Resolve the running CLI binary path via `/proc/self/exe` (zero `!io`, Linux) or `argv0` fallback (macOS). */
// local
/** @caps (!fs-ro !try) */
function xacMcSelfExePath(argv0: unknown): unknown {
  const out = sysReadlink("/proc/self/exe");
  if ((stringp(out) && (al_len(out) > 1n) && al_truthy(xacAbsPathP(out)))) {
    return out;
  } else if ((stringp(argv0) && (al_len(argv0) > 0n))) {
    return xacRealpath(argv0);
  } else {
    return null;
  }
}

/** Compute the verified SHA-256 fingerprint of the running `alien` CLI driver binary, failing closed (nil) on error. */
/** @caps (!fs !exec !try) */
export function xacMcSelfFp(mcDir: string): unknown {
  return xacMcCompFp(mcDir, xacMcSelfExePath(null));
}

/** Build a Layer-1 `--mod-cache` metadata context keyed on the CLI self-exe digest, propagating unsafe explicit dir errors. */
// local
/** @caps (!fs !exec !try) */
function xacMcMetaContext(opts: XacOpts): XacTagged<unknown> {
  const dr = xacMcResolveDirChecked(opts);
  if (al_eq(head(dr), sym("err"))) {
    return dr;
  } else if ((!(al_eq(head(dr), sym("ok"))))) {
    return cons(sym("off"), null);
  } else {
    const dir = tail(dr);
    const sfp = xacMcSelfFp(dir);
    if (stringp(sfp)) {
      return cons(sym("ok"), cons(dir, sfp));
    } else {
      return cons(sym("off"), null);
    }
  }
}

/** Collect `--mod-cache` artifact filenames (`.mc1`, `.mc2`, `.mc3`) for bounded pruning. */
// local
function xacMcPruneFiles(names: XacStrlist, acc: XacStrlist): XacStrlist {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    const n = al_len(nm);
    const ok = al_or(
      (
        (n === 72n)
          ? (
            al_truthy(xacStartsWithP(nm, "mod_"))
              ? (al_truthy(xacStrEndsWithP(nm, ".mc1")) ? xacMacroHex64Loop(al_sub(nm, 4n, 68n), 0n) : null)
              : null
          )
          : null
      ),
      () => al_or(
        (
          (n === 71n)
            ? (
              al_truthy(xacStartsWithP(nm, "pf_"))
                ? (al_truthy(xacStrEndsWithP(nm, ".mc2")) ? xacMacroHex64Loop(al_sub(nm, 3n, 67n), 0n) : null)
                : null
            )
            : null
        ),
        () => (
          (n === 72n)
            ? (
              al_truthy(xacStartsWithP(nm, "art_"))
                ? (al_truthy(xacStrEndsWithP(nm, ".mc3")) ? xacMacroHex64Loop(al_sub(nm, 4n, 68n), 0n) : null)
                : null
            )
            : null
        )
      )
    );
    return xacMcPruneFiles(tail(names), (al_truthy(ok) ? cons(nm, acc) : acc));
  }
}

/** Unlink excess `--mod-cache` files beyond the per-directory cap, never removing `keep`. */
// local
/** @caps !fs */
function xacMcPruneLoop(dir: string, files: XacStrlist, keep: string, excess: bigint): unknown {
  if (((files === null) || (excess <= 0n))) {
    return null;
  } else {
    const p = xacPathJoin(dir, head(files));
    const rm = (al_equal(p, keep) ? 0n : (al_truthy(sysUnlink(p)) ? 1n : 0n));
    return xacMcPruneLoop(dir, tail(files), keep, al_wrap((excess - rm)));
  }
}

/** Best-effort bounded pruning of `--mod-cache` entries (cap 1024 entries) after publication. */
/** @caps (!fs !try) */
export function xacMcPruneDir(dir: string, keep: string): unknown {
  xaTry(
    (() => {
      const names = sysReaddir(dir);
      const files = xacMcPruneFiles(names, null);
      const n = al_len(files);
      if ((n > 1024n)) {
        return xacMcPruneLoop(dir, files, keep, al_wrap((n - 1024n)));
      } else {
        return null;
      }
    })
  );
  return null;
}

/** Verify that every element of `xs` is a string. */
// local
function xacMcStrListP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && stringp(head(xs)))) {
    return xacMcStrListP(tail(xs));
  } else {
    return null;
  }
}

/** Convert a list of strings into a `xac-StrSet` map. */
// local
function xacMcStrsToSet(xs: XacStrlist, acc: XacStrset): XacStrset {
  if ((xs === null)) {
    return acc;
  } else {
    return xacMcStrsToSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** Read and verify a private mode-0600 `ALNMC1` per-module metadata entry bound to `key`; returns vec or nil. */
// local
/** @caps (!fs-ro !try) */
function xacMcReadMeta(path: string, key: string): unknown {
  const st = xacTryLstat(path);
  if ((!(al_truthy(st) && (nth(2n, st) === 33152n) && (head(st) <= 4194304n)))) {
    return null;
  } else {
    const r = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if ((!(al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))))) {
      return null;
    } else {
      const raw = al_at(r, 1n);
      const n = al_len(raw);
      if (((n < 74n) || (!(al_equal(al_sub(raw, 0n, 7n), "ALNMC1\n"))) || (!(al_at(raw, 71n) === 10n)))) {
        return null;
      } else {
        const csum = al_sub(raw, 7n, 71n);
        const payload = al_sub(raw, 72n, n);
        const want = xacMacroDigest(("ALNMC1-SUM\n" + key + "\n" + payload));
        if ((!(al_equal(want, csum)))) {
          return null;
        } else {
          const pr = tryParseLisp(payload);
          if ((!(al_eq(al_at(pr, 0n), sym("ok")) && pairp(al_at(pr, 1n)) && (tail(al_at(pr, 1n)) === null)))) {
            return null;
          } else {
            const rec = head(al_at(pr, 1n));
            if ((pairp(rec) &&
              pairp(tail(rec)) &&
              pairp(tail(tail(rec))) &&
              (tail(tail(tail(rec))) === null) &&
              al_truthy(xacMcStrListP(head(rec))) &&
              al_truthy(xacMcStrListP(head(tail(rec)))))) {
              return [xacMcStrsToSet(head(rec), new Map()), head(tail(rec)), al_bool((!(nth(2n, rec) === null)))];
            } else {
              return null;
            }
          }
        }
      }
    }
  }
}

/** Atomically write a key-bound mode-0600 `ALNMC1` metadata entry via random UUID temp + `sys-rename` + pruning. */
// local
/** @caps (!fs !try) */
function xacMcWriteMeta(dir: string, path: string, key: string, inlines: XacStrset, imps: XacStrlist, singleP: boolean): unknown {
  const id = xacReadProcUuid();
  if ((id === null)) {
    return null;
  } else {
    const payload = formatSexp([mapKeys(inlines), imps, (al_truthy(singleP) ? true : null)]);
    const csum = xacMacroDigest(("ALNMC1-SUM\n" + key + "\n" + payload));
    const body = ("ALNMC1\n" + csum + "\n" + payload);
    const tmp = xacPathJoin(dir, (".tmp." + id + ".mc1"));
    const wr = xaTry(
      (() => {
        return (al_truthy(bytesWriteFile(body, tmp, 384n)) ? sysRename(tmp, path) : null);
      })
    );
    if ((al_eq(al_at(wr, 0n), sym("ok")) && al_truthy(al_at(wr, 1n)))) {
      return xacMcPruneDir(dir, path);
    } else {
      xaTry(
        (() => {
          return sysUnlink(tmp);
        })
      );
      return null;
    }
  }
}

/** Scan imports for one file, serving from `--mod-cache` when `mc-ctx` is active and valid. */
// local
/** @caps (!fs !try) */
function xacMcScanFileImports(mcCtx: unknown, path: string, txt: string): XacResult<unknown> {
  if ((mcCtx === null)) {
    return xacScanFileImports(path, txt);
  } else {
    const key = xacMacroDigest(("ALNMC1-META\n" + tail(mcCtx) + "\n" + al_str(al_len(txt)) + "\n" + txt));
    const cpath = xacPathJoin(head(mcCtx), ("mod_" + key + ".mc1"));
    const hit = xacMcReadMeta(cpath, key);
    if ((!(hit === null))) {
      return cons(true, hit);
    } else {
      const res = xacScanFileImports(path, txt);
      if (al_truthy(head(res))) {
        const info = tail(res);
        xacMcWriteMeta(head(mcCtx), cpath, key, al_at(info, 0n), al_at(info, 1n), al_at(info, 2n));
        return res;
      } else {
        return res;
      }
    }
  }
}

/**
 * Scan an Alien source file for inline module names, external imports, and single-module flag using the zero-AST fast scanner,
 * falling back to full `xac-parse-lisp` on malformed syntax, nested modules, or `|...|` heads.
 */
export function xacScanFileImports(path: string, txt: string): XacResult<unknown> {
  const fr = xacFastScanImports(txt);
  if (al_eq(al_at(fr, 0n), sym("ok"))) {
    return cons(true, [al_at(fr, 1n), al_at(fr, 2n), al_at(fr, 3n), null]);
  } else if (al_eq(al_at(fr, 0n), sym("err"))) {
    return cons(null, al_at(fr, 1n));
  } else {
    return xacLetOkWith(
      e(cons(null, ("parse error in " + path + ": " + e))),
      forms(xacParseLisp(txt))(),
      xacLetOk(
        info(xacScanAstModsImports(forms))(),
        cons(
          true,
          [
            al_at(info, 0n),
            al_at(info, 1n),
            (
              pairp(forms) &&
              (
                al_bool((tail(forms) === null)) &&
                (pairp(head(forms)) && al_eq(head(head(forms)), sym("module")))
              )
            ),
            forms
          ]
        )
      )
    );
  }
}

/** Resolve dependencies in topological order using pre-validated search roots, retaining parsed forms for Tier 1. */
// local
/** @caps (!fs !exec !try) */
function xacResolveDfsPrepped(stack: readonly unknown[], visiting: XacStrset, active: XacStrlist, visited: XacStrset, cnt: bigint, orderedRev: readonly unknown[], entryDir: string, libDir: unknown, entryR: XacTagged<unknown>, libR: XacTagged<unknown>, mcCtx: unknown): XacResult<unknown> {
  if ((stack === null)) {
    return cons(true, reverse(orderedRev));
  } else {
    const fr = head(stack);
    const rem = tail(stack);
    const tag = head(fr);
    const mname = nth(1n, fr);
    if (al_eq(tag, sym("finish"))) {
      return xacResolveDfsPrepped(rem, mapDel(visiting, mname), tail(active), mapPut(visited, mname, true), cnt, cons(nth(2n, fr), orderedRev), entryDir, libDir, entryR, libR, mcCtx);
    } else {
      const depth = nth(2n, fr);
      if (visited.has(mname)) {
        return xacResolveDfsPrepped(rem, visiting, active, visited, cnt, orderedRev, entryDir, libDir, entryR, libR, mcCtx);
      } else if (visiting.has(mname)) {
        return cons(
          null,
          ("Module error: circular import detected: " + xacFormatCycleLoop(active, mname, [mname]))
        );
      } else if ((depth > 64n)) {
        return cons(null, "Module error: import recursion depth exceeds limit (64)");
      } else if ((cnt >= 256n)) {
        return cons(null, "Module error: resolved module count exceeds limit (256)");
      } else {
        return xacLetErrWith(
          e(cons(null, e)),
          (mpath(xacFindModFilePrepped(mname, entryR, libR, entryDir, libDir)))(),
          xacLetOkWith(
            e(cons(null, ("Module error: " + e))),
            mtxt(xacTryReadFile(mpath))(),
            xacLetOk(
              (info(xacMcScanFileImports(mcCtx, mpath, mtxt)))(),
              (() => {
                const inlines = al_at(info, 0n);
                const imps = al_at(info, 1n);
                if ((!inlines.has(mname))) {
                  return cons(null, ("Module error: file " + mpath + " must declare (module " + mname + " ...)"));
                } else if (al_truthy(xacStrListContainsP(imps, mname))) {
                  return cons(null, ("Module error: circular import detected: " + mname + " -> " + mname));
                } else {
                  const extImps = xacFilterExtImportsLoop(imps, inlines, null);
                  const part = [cons(mpath, mtxt), mname, extImps, al_at(info, 2n), al_vec_get_or(info, 3n, null)];
                  const st1 = cons([sym("finish"), mname, part], rem);
                  const st2 = xacPushVisitFrames(reverse(extImps), al_wrap((depth + 1n)), st1);
                  return xacResolveDfsPrepped(st2, mapPut(visiting, mname, true), cons(mname, active), visited, al_wrap((cnt + 1n)), orderedRev, entryDir, libDir, entryR, libR, mcCtx);
                }
              })()
            )
          )
        );
      }
    }
  }
}

/** Resolve dependencies in topological order, retaining each file's name, imports and single-module flag for Tier 1. */
/** @caps (!fs !exec !try) */
export function xacResolveDfsLoop(stack: readonly unknown[], visiting: XacStrset, active: XacStrlist, visited: XacStrset, cnt: bigint, orderedRev: readonly unknown[], entryDir: string, libDir: unknown, mcCtx: unknown): XacResult<unknown> {
  return xacResolveDfsPrepped(stack, visiting, active, visited, cnt, orderedRev, entryDir, libDir, xacPrepModRoot(entryDir), xacPrepModRoot(libDir), mcCtx);
}

/** Tail-recursively check whether output (with precomputed sys-stat tuple out-st) aliases any resolved module path. */
/** @caps (!fs-ro !exec !try) */
export function xacModuleOutputAliasLoop(output: unknown, outSt: unknown, modules: unknown): unknown {
  if ((modules === null)) {
    return null;
  } else {
    return al_or(
      xacOutputAliasStP(output, outSt, head(head(modules))),
      () => xacModuleOutputAliasLoop(output, outSt, tail(modules))
    );
  }
}

/** Check whether a build output path aliases any resolved imported module file. */
/** @caps (!fs-ro !exec !try) */
export function xacModuleOutputAliasP(output: unknown, modules: readonly XacStrpair[]): boolean {
  if (((output === null) || (modules === null))) {
    return null;
  } else {
    const outSt = xacTryStat(output);
    if ((outSt === null)) {
      return null;
    } else {
      return xacModuleOutputAliasLoop(output, outSt, modules);
    }
  }
}

/** Project resolved records back to source pairs for bundling and output-alias checks. */
// local
function xacDepSourcePairs(parts: readonly unknown[], acc: readonly XacStrpair[]): readonly XacStrpair[] {
  if ((parts === null)) {
    return reverse(acc);
  } else {
    return xacDepSourcePairs(tail(parts), cons(al_at(head(parts), 0n), acc));
  }
}

/** Resolve transitive imports with optional precomputed `--mod-cache` metadata context `pre-mc` (`'probe` to probe). */
// local
/** @caps (!fs !exec !try) */
function xacResolveEntryDepsInfoMc(opts: XacOpts, entryPath: string, libOk: boolean, preMc: unknown): XacTagged<unknown> {
  const libErr = (al_truthy(libOk) ? null : xacValidateLibDir(opts));
  if ((!(libErr === null))) {
    return cons(sym("err"), libErr);
  } else {
    const mcRes = (al_eq(preMc, sym("probe")) ? xacMcMetaContext(opts) : preMc);
    if (al_eq(head(mcRes), sym("err"))) {
      return mcRes;
    } else {
      return xacLetOkWith(
        e(cons(sym("err"), e)),
        src(xacTryReadFile(entryPath))(),
        (() => {
          const mcCtx = (al_eq(head(mcRes), sym("ok")) ? tail(mcRes) : null);
          if ((!al_truthy(xacSrcMayHaveImportCodeP(src)))) {
            return cons(sym("direct"), cons(entryPath, src));
          } else {
            return xacLetOkWith(
              e(cons(sym("err"), e)),
              (info(xacMcScanFileImports(mcCtx, entryPath, src)))(),
              (() => {
                const inlines = al_at(info, 0n);
                const imps = al_at(info, 1n);
                const extImps = xacFilterExtImportsLoop(imps, inlines, null);
                if ((extImps === null)) {
                  return cons(sym("direct"), cons(entryPath, src));
                } else {
                  const entryDir = xacDirname(entryPath);
                  const libDir = (opts.get("lib-dir") ?? null);
                  const entryR = xacPrepModRoot(entryDir);
                  const libR = xacPrepModRoot(libDir);
                  const initSt = xacPushVisitFrames(reverse(extImps), 1n, null);
                  return xacLetOkWith(
                    e(cons(sym("err"), e)),
                    (mods(xacResolveDfsPrepped(initSt, new Map(), null, new Map(), 0n, null, entryDir, libDir, entryR, libR, mcCtx)))(),
                    (() => {
                      const pairs = xacDepSourcePairs(mods, null);
                      if ((al_truthy(xacModuleOutputAliasP((opts.get("bin") ?? null), pairs)) ||
                        al_truthy(xacModuleOutputAliasP((opts.get("out-obj") ?? null), pairs)) ||
                        al_truthy(xacModuleOutputAliasP((opts.get("link-exe") ?? null), pairs)) ||
                        al_truthy(xacModuleOutputAliasP((opts.get("link-shared") ?? null), pairs)) ||
                        al_truthy(xacModuleOutputAliasP((opts.get("link-staticlib") ?? null), pairs)) ||
                        al_truthy(xacModuleOutputAliasP((opts.get("emit-header") ?? null), pairs)) ||
                        al_truthy(xacModuleOutputAliasP((opts.get("emit-modulemap") ?? null), pairs)) ||
                        ((al_truthy((opts.get("expand-macros") ?? null)) ||
                            al_truthy((opts.get("emit-air") ?? null)) ||
                            al_truthy((opts.get("emit-air-l") ?? null))) &&
                          al_truthy(xacModuleOutputAliasP((opts.get("lean-out") ?? null), pairs))))) {
                        return cons(sym("err"), "output aliases an imported source");
                      } else {
                        return cons(
                          sym("mods"),
                          append(mods, [[cons(entryPath, src), null, null, null, al_vec_get_or(info, 3n, null)]])
                        );
                      }
                    })()
                  );
                }
              })()
            );
          }
        })()
      );
    }
  }
}

/** Resolve transitive imports and retain their metadata for macro expansion, with the entry record last. */
// local
/** @caps (!fs !exec !try) */
function xacResolveEntryDepsInfo(opts: XacOpts, entryPath: string, libOk: boolean): XacTagged<unknown> {
  return xacResolveEntryDepsInfoMc(opts, entryPath, libOk, sym("probe"));
}

/** Return the original source pairs to callers that do not need Tier 1 dependency metadata. */
// local
/** @caps (!fs !exec !try) */
function xacResolveEntryDepsEx(opts: XacOpts, entryPath: string, libOk: boolean): XacTagged<unknown> {
  const r = xacResolveEntryDepsInfo(opts, entryPath, libOk);
  if (al_eq(head(r), sym("mods"))) {
    return cons(sym("mods"), xacDepSourcePairs(tail(r), null));
  } else {
    return r;
  }
}

/** Resolve transitive external imports for an entry file, guarding --lib-dir and output aliasing. */
/** @caps (!fs !exec !try) */
export function xacResolveEntryDeps(opts: XacOpts, entryPath: string): XacTagged<unknown> {
  return xacResolveEntryDepsEx(opts, entryPath, null);
}

/**
 * Concatenate ordered (path . source) module pairs with trailing newlines into a single bundle string,
 * stripping any byte-0 `#!` shebang from each file (replacing with LF so line 2 cannot become a shebang).
 */
export function xacConcatPairContentsLoop(pairs: readonly XacStrpair[], acc: XacStrlist): string {
  if ((pairs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const raw = tail(head(pairs));
    const n = al_len(raw);
    const sb = xacSkipShebang(raw, n);
    const txt = ((sb > 0n) ? ("\n" + al_sub(raw, sb, n)) : raw);
    const tn = al_len(txt);
    const acc1 = cons(txt, acc);
    const acc2 = (((tn > 0n) && (al_at(txt, -1n) === 10n)) ? acc1 : cons("\n", acc1));
    return xacConcatPairContentsLoop(tail(pairs), acc2);
  }
}

/** Check raw bundle parts so macro-free builds never resolve or hash a compiler for the cache. */
// local
function xacMacroPairsP(pairs: readonly XacStrpair[]): boolean {
  return (
    al_truthy(pairs)
      ? al_or(xacMayHaveDefmacroP(tail(head(pairs))), () => xacMacroPairsP(tail(pairs)))
      : null
  );
}

/** Extract the lowercased declared name from a bare symbol or generic `(name ...)` header, or nil if invalid. */
// local
function xacMacroHdrName(hdr: unknown): unknown {
  const s = (pairp(hdr) ? head(hdr) : hdr);
  if ((symbolp(s) && (!(s === null)))) {
    return stringDowncase(al_str(s));
  } else {
    return null;
  }
}

/** Record a lowercased ambient top-level name unless it is missing or collides with reserved `__mg_` gensyms. */
// local
function xacMacroAddName(nm: unknown, names: XacStrset): unknown {
  if ((stringp(nm) && (al_len(nm) > 0n) && (!(al_truthy(xacStartsWithP(nm, "__mg_")))))) {
    return mapPut(names, nm, true);
  } else {
    return null;
  }
}

/** Record conservative `<struct>-<sym>` and `<struct>-with-<sym>` names for every symbol in a struct's field specs. */
// local
function xacMacroAddStructFields(sname: string, stk: readonly unknown[], names: XacStrset): unknown {
  if ((stk === null)) {
    return names;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xacMacroAddStructFields(sname, rem, names);
    } else if (symbolp(x)) {
      const fn = stringDowncase(al_str(x));
      const a = xacMacroAddName((sname + "-" + fn), names);
      const b = (al_truthy(a) ? xacMacroAddName((sname + "-with-" + fn), a) : null);
      if (al_truthy(b)) {
        return xacMacroAddStructFields(sname, rem, b);
      } else {
        return null;
      }
    } else if (pairp(x)) {
      return xacMacroAddStructFields(sname, cons(head(x), cons(tail(x), rem)), names);
    } else {
      return xacMacroAddStructFields(sname, rem, names);
    }
  }
}

/** Record `<variant>-<field>` accessor names for a top-level `data` variant's field list. */
// local
function xacMacroAddDataFields(vname: string, fields: unknown, names: XacStrset): unknown {
  if ((fields === null)) {
    return names;
  } else if ((!pairp(fields))) {
    return null;
  } else {
    const fl = head(fields);
    const fs = (pairp(fl) ? head(fl) : fl);
    const n1 = (
      (symbolp(fs) && (!(fs === null)))
        ? xacMacroAddName((vname + "-" + stringDowncase(al_str(fs))), names)
        : names
    );
    if (al_truthy(n1)) {
      return xacMacroAddDataFields(vname, tail(fields), n1);
    } else {
      return null;
    }
  }
}

/** Record constructor, predicate, field-accessor, and nullary variant names for every variant of a top-level `data` form. */
// local
function xacMacroAddDataVarsEx(vars: unknown, names: XacStrset, nulls: XacStrset): unknown {
  if ((vars === null)) {
    return cons(names, nulls);
  } else if ((!pairp(vars))) {
    return null;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const vn = ((symbolp(vs) && (!(vs === null))) ? stringDowncase(al_str(vs)) : null);
    const n1 = (al_truthy(vn) ? xacMacroAddName(vn, names) : null);
    const n2 = (al_truthy(n1) ? xacMacroAddName((vn + "-p"), n1) : null);
    const n3 = ((al_truthy(n2) && pairp(v)) ? xacMacroAddDataFields(vn, tail(v), n2) : n2);
    const isNullary = (symbolp(v) || (pairp(v) && al_bool((tail(v) === null))));
    const nu1 = ((al_truthy(n3) && al_truthy(isNullary) && al_truthy(vn)) ? mapPut(nulls, vn, true) : nulls);
    if (al_truthy(n3)) {
      return xacMacroAddDataVarsEx(tail(vars), n3, nu1);
    } else {
      return null;
    }
  }
}

/** Record method names declared by a top-level `trait` form. */
// local
function xacMacroAddTraitMethods(ms: unknown, names: XacStrset): unknown {
  if ((ms === null)) {
    return names;
  } else if ((!pairp(ms))) {
    return null;
  } else {
    const m = head(ms);
    const mn = (
      (pairp(m) && symbolp(head(m)) && (!(head(m) === null)))
        ? stringDowncase(al_str(head(m)))
        : null
    );
    const n1 = (al_truthy(mn) ? xacMacroAddName(mn, names) : null);
    if (al_truthy(n1)) {
      return xacMacroAddTraitMethods(tail(ms), n1);
    } else {
      return null;
    }
  }
}

/**
 * Collect top-level `(vec all-names type-names nullary-variants)` outside `(module ...)` blocks; return nil on
 * top-level `defmacro`, `progn`, bare expressions, or malformed forms.
 */
// local
function xacMacroAmbientForms(forms: unknown, names: XacStrset, typs: XacStrset, nulls: XacStrset): unknown {
  if ((forms === null)) {
    return [names, typs, nulls];
  } else if ((!pairp(forms))) {
    return null;
  } else {
    const f = head(forms);
    if (((!pairp(f)) || (!symbolp(head(f))) || (head(f) === null) || (xacProperListLenLoop(f, 0n) < 2n))) {
      return null;
    } else {
      const hn = stringDowncase(al_str(head(f)));
      const st = ((al_equal(hn, "module") ||
        al_equal(hn, "import") ||
        al_equal(hn, "export") ||
        al_equal(hn, "impl") ||
        al_equal(hn, "export-c")) ? [names, typs, nulls] : ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "defvar") ||
        al_equal(hn, "extern-c")) ? (() => {
        const n1 = xacMacroAddName(xacMacroHdrName(head(tail(f))), names);
        if (al_truthy(n1)) {
          return [n1, typs, nulls];
        } else {
          return null;
        }
      })() : (al_equal(hn, "type") ? (() => {
        const tn = xacMacroHdrName(head(tail(f)));
        const n1 = (al_truthy(tn) ? xacMacroAddName(tn, names) : null);
        if (al_truthy(n1)) {
          return [n1, mapPut(typs, tn, true), nulls];
        } else {
          return null;
        }
      })() : ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) ? (() => {
        const sn = xacMacroHdrName(head(tail(f)));
        const a = (al_truthy(sn) ? xacMacroAddName(sn, names) : null);
        const b = (al_truthy(a) ? xacMacroAddName(("make-" + sn), a) : null);
        const c = (al_truthy(b) ? xacMacroAddName((sn + "-p"), b) : null);
        const d = (al_truthy(c) ? xacMacroAddStructFields(sn, tail(tail(f)), c) : null);
        if (al_truthy(d)) {
          return [d, mapPut(typs, sn, true), nulls];
        } else {
          return null;
        }
      })() : (al_equal(hn, "data") ? (() => {
        const dn = xacMacroHdrName(head(tail(f)));
        const a = (al_truthy(dn) ? xacMacroAddName(dn, names) : null);
        const b = (al_truthy(a) ? xacMacroAddName((dn + "-p"), a) : null);
        const pr = (al_truthy(b) ? xacMacroAddDataVarsEx(tail(tail(f)), b, nulls) : null);
        if (al_truthy(pr)) {
          return [head(pr), mapPut(typs, dn, true), tail(pr)];
        } else {
          return null;
        }
      })() : (al_equal(hn, "trait") ? (() => {
        const tn = xacMacroHdrName(head(tail(f)));
        const a = (al_truthy(tn) ? xacMacroAddName(tn, names) : null);
        const b = (al_truthy(a) ? xacMacroAddTraitMethods(tail(tail(f)), a) : null);
        if (al_truthy(b)) {
          return [b, typs, nulls];
        } else {
          return null;
        }
      })() : null))))));
      if (al_truthy(st)) {
        return xacMacroAmbientForms(tail(forms), al_at(st, 0n), al_at(st, 1n), al_at(st, 2n));
      } else {
        return null;
      }
    }
  }
}

/**
 * Scan all non-single-module bundle parts (entry file and multi-form files) for ambient top-level names;
 * return `(vec amb-all amb-types amb-nullaries)` or nil if any part is unparseable or holds a top-level macro/progn/expr.
 */
// local
function xacMacroAmbientScope(parts: readonly unknown[], names: XacStrset, typs: XacStrset, nulls: XacStrset): unknown {
  if ((parts === null)) {
    return [names, typs, nulls];
  } else {
    const part = head(parts);
    if (al_truthy(al_at(part, 3n))) {
      return xacMacroAmbientScope(tail(parts), names, typs, nulls);
    } else {
      const cached = al_vec_get_or(part, 4n, null);
      const r = ((!(cached === null)) ? cons(true, cached) : xacParseLisp(tail(al_at(part, 0n))));
      if (al_truthy(head(r))) {
        const st = xacMacroAmbientForms(tail(r), names, typs, nulls);
        if (al_truthy(st)) {
          return xacMacroAmbientScope(tail(parts), al_at(st, 0n), al_at(st, 1n), al_at(st, 2n));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Push vector elements onto an iterative AST worklist. */
// local
function xacMacroPushVec(v: unknown, i: bigint, n: bigint, stk: readonly unknown[]): readonly unknown[] {
  if ((i >= n)) {
    return stk;
  } else {
    return xacMacroPushVec(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), stk));
  }
}

/** Collect all lowercased symbol names appearing anywhere in an AST worklist. */
// local
function xacMacAllSyms(stk: readonly unknown[], out: XacStrlist): XacStrlist {
  if ((stk === null)) {
    return out;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      return xacMacAllSyms(rem, cons(stringDowncase(al_str(x)), out));
    } else if (pairp(x)) {
      return xacMacAllSyms(cons(head(x), cons(tail(x), rem)), out);
    } else if (vecp(x)) {
      return xacMacAllSyms(xacMacroPushVec(x, 0n, al_len(x), rem), out);
    } else {
      return xacMacAllSyms(rem, out);
    }
  }
}

/** Add one parameter or binder name (ignoring `&rest`) into a lexical-shadowing set. */
// local
function xacMacBindOne(p: unknown, lex: XacStrset): XacStrset {
  const s = (pairp(p) ? head(p) : p);
  if ((symbolp(s) && (!(s === null)))) {
    const sn = stringDowncase(al_str(s));
    if (al_equal(sn, "&rest")) {
      return lex;
    } else {
      return mapPut(lex, sn, true);
    }
  } else {
    return lex;
  }
}

/** Add all parameter names from a proper or dotted parameter list into a lexical-shadowing set. */
// local
function xacMacBindPs(ps: unknown, lex: XacStrset): XacStrset {
  if ((ps === null)) {
    return lex;
  } else if (pairp(ps)) {
    return xacMacBindPs(tail(ps), xacMacBindOne(head(ps), lex));
  } else {
    return xacMacBindOne(ps, lex);
  }
}

/** Push proper or dotted list elements paired with lexical set `lex` onto the eval-symbol worklist. */
// local
function xacMacPushLex(xs: unknown, lex: XacStrset, stk: readonly unknown[]): readonly unknown[] {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xacMacPushLex(tail(xs), lex, cons(cons(head(xs), lex), stk));
  } else {
    return cons(cons(xs, lex), stk);
  }
}

/** Push all elements (including dotted tail) onto a plain AST worklist. */
// local
function xacMacPushAny(xs: unknown, stk: readonly unknown[]): readonly unknown[] {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xacMacPushAny(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/** Push vector elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack. */
// local
function xacMacPushQqVec(v: unknown, i: bigint, n: bigint, d: bigint, stk: readonly unknown[]): readonly unknown[] {
  if ((i >= n)) {
    return stk;
  } else {
    return xacMacPushQqVec(v, al_wrap((i + 1n)), n, d, cons(cons(al_vec_ref(v, i), d), stk));
  }
}

/** Push list elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack. */
// local
function xacMacPushQqList(xs: unknown, d: bigint, stk: readonly unknown[]): readonly unknown[] {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xacMacPushQqList(tail(xs), d, cons(cons(head(xs), d), stk));
  } else {
    return cons(cons(xs, d), stk);
  }
}

/** Walk a quasiquote template (including `#(...)` vectors) and enqueue only depth-0 `unquote`/`unquote-splicing` expressions. */
// local
function xacMacPushQqUnq(stk: readonly unknown[], lex: XacStrset, out: readonly unknown[]): readonly unknown[] {
  if ((stk === null)) {
    return out;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const d = tail(it);
    if (vecp(e)) {
      return xacMacPushQqUnq(xacMacPushQqVec(e, 0n, al_len(e), d, rem), lex, out);
    } else if ((!pairp(e))) {
      return xacMacPushQqUnq(rem, lex, out);
    } else {
      const hd = head(e);
      const tl = tail(e);
      if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
        return xacMacPushQqUnq(xacMacPushQqList(tl, d, rem), lex, out);
      } else if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "unquote") ||
          al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if ((d === 0n)) {
          return xacMacPushQqUnq(rem, lex, cons(cons(head(tl), lex), out));
        } else {
          return xacMacPushQqUnq(cons(cons(head(tl), al_wrap((d - 1n))), rem), lex, out);
        }
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tl) &&
        (tail(tl) === null))) {
        return xacMacPushQqUnq(cons(cons(head(tl), al_wrap((d + 1n))), rem), lex, out);
      } else {
        return xacMacPushQqUnq(cons(cons(hd, d), cons(cons(tl, d), rem)), lex, out);
      }
    }
  }
}

/** Collect pattern-bound variable names (excluding `_`) from a `match`/`recv-match` pattern. */
// local
function xacMacPatLex(stk: readonly unknown[], lex: XacStrset): XacStrset {
  if ((stk === null)) {
    return lex;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || al_eq(p, true) || numberp(p) || f64p(p) || stringp(p))) {
      return xacMacPatLex(rem, lex);
    } else if (symbolp(p)) {
      const sn = stringDowncase(al_str(p));
      if (al_equal(sn, "_")) {
        return xacMacPatLex(rem, lex);
      } else {
        return xacMacPatLex(rem, mapPut(lex, sn, true));
      }
    } else if (pairp(p)) {
      if ((symbolp(head(p)) &&
        (al_equal(stringDowncase(al_str(head(p))), "quote") ||
          al_equal(stringDowncase(al_str(head(p))), "__xa_vec_lit")))) {
        return xacMacPatLex(rem, lex);
      } else {
        return xacMacPatLex(xacMacPushAny(tail(p), rem), lex);
      }
    } else {
      return xacMacPatLex(rem, lex);
    }
  }
}

/** Shadowing set of one `match` clause pattern (bare top-level `else` binds nothing). */
// local
function xacMacClausePatLex(pat: unknown, lex: XacStrset): XacStrset {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return lex;
  } else {
    return xacMacPatLex([pat], lex);
  }
}

/** Enqueue constructor heads appearing inside `match` patterns so top-level/module ADTs are tracked. */
// local
function xacMacPushPatCtors(pstk: readonly unknown[], lex: XacStrset, stk: readonly unknown[]): readonly unknown[] {
  if ((pstk === null)) {
    return stk;
  } else {
    const p = head(pstk);
    const rem = tail(pstk);
    if ((!pairp(p))) {
      return xacMacPushPatCtors(rem, lex, stk);
    } else {
      const hd = head(p);
      if ((!symbolp(hd))) {
        return xacMacPushPatCtors(rem, lex, stk);
      } else {
        const hn = stringDowncase(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xacMacPushPatCtors(rem, lex, stk);
        } else if ((al_equal(hn, "or") ||
          al_equal(hn, "cons") ||
          al_equal(hn, "list") ||
          al_equal(hn, "vec") ||
          al_equal(hn, "and") ||
          al_equal(hn, "as"))) {
          return xacMacPushPatCtors(xacMacPushAny(tail(p), rem), lex, stk);
        } else {
          return xacMacPushPatCtors(xacMacPushAny(tail(p), rem), lex, cons(cons(hd, lex), stk));
        }
      }
    }
  }
}

/** Enqueue `let`/`let*`/`par-let` binding RHSs and typed-binder type annotations, returning `(vec stk blex out)`. */
// local
function xacMacScanLetBnds(bnds: unknown, lex: XacStrset, blex: XacStrset, isSt: boolean, stk: readonly unknown[], out: XacStrlist): unknown {
  if ((!pairp(bnds))) {
    return [stk, blex, out];
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
      const lhs = head(b);
      const s1 = cons(cons(head(tail(b)), (al_truthy(isSt) ? blex : lex)), stk);
      const nb = xacMacBindOne(lhs, blex);
      const out1 = ((pairp(lhs) && pairp(tail(lhs))) ? xacMacAllSyms([tail(lhs)], out) : out);
      return xacMacScanLetBnds(tail(bnds), lex, nb, isSt, s1, out1);
    } else {
      const nb = xacMacBindOne((pairp(b) ? head(b) : b), blex);
      return xacMacScanLetBnds(tail(bnds), lex, nb, isSt, stk, out);
    }
  }
}

/** Enqueue parameter type annotations and refinement predicates of a `def*` or `lambda` parameter list. */
// local
function xacMacScanParamMeta(ps: unknown, lex: XacStrset, stk: readonly unknown[], out: XacStrlist): [readonly unknown[], XacStrlist] {
  if ((!pairp(ps))) {
    return cons(stk, out);
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)))) {
      const out1 = xacMacAllSyms([head(tail(p))], out);
      const stk1 = (pairp(tail(tail(p))) ? cons(cons(nth(2n, p), lex), stk) : stk);
      return xacMacScanParamMeta(tail(ps), lex, stk1, out1);
    } else {
      return xacMacScanParamMeta(tail(ps), lex, stk, out);
    }
  }
}

/** Enqueue `case` clause bodies (skipping datum keys) for free-symbol scanning. */
// local
function xacMacScanCaseCls(cls: unknown, lex: XacStrset, stk: readonly unknown[]): readonly unknown[] {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xacMacScanCaseCls(tail(cls), lex, xacMacPushLex(tail(cl), lex, stk));
    } else {
      return xacMacScanCaseCls(tail(cls), lex, stk);
    }
  }
}

/** Enqueue `match`/`recv-match` pattern constructors, `:after` timeouts, and arm bodies with pattern vars shadowed. */
// local
function xacMacScanMatchCls(cls: unknown, isrecv: boolean, lex: XacStrset, stk: readonly unknown[]): readonly unknown[] {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    if ((!pairp(cl))) {
      return xacMacScanMatchCls(tail(cls), isrecv, lex, stk);
    } else {
      const pat = head(cl);
      const crem = tail(cl);
      if ((al_truthy(isrecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after") &&
        pairp(tail(pat)))) {
        return xacMacScanMatchCls(tail(cls), isrecv, lex, cons(cons(head(tail(pat)), lex), xacMacPushLex(crem, lex, stk)));
      } else {
        const nlex = xacMacClausePatLex(pat, lex);
        const stk1 = xacMacPushPatCtors([pat], lex, xacMacPushLex(crem, nlex, stk));
        return xacMacScanMatchCls(tail(cls), isrecv, lex, stk1);
      }
    }
  }
}

/** Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`, `case`). */
// local
function xacMacScanEvalSyms(stk: readonly unknown[], out: XacStrlist): XacStrlist {
  if ((stk === null)) {
    return out;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const lex = tail(it);
    if (symbolp(e)) {
      const sn = stringDowncase(al_str(e));
      if (lex.has(sn)) {
        return xacMacScanEvalSyms(rem, out);
      } else {
        return xacMacScanEvalSyms(rem, cons(sn, out));
      }
    } else if ((!pairp(e))) {
      return xacMacScanEvalSyms(rem, out);
    } else if ((!symbolp(head(e)))) {
      return xacMacScanEvalSyms(xacMacPushLex(e, lex, rem), out);
    } else {
      const hd = head(e);
      const args = tail(e);
      const hn = stringDowncase(al_str(head(e)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xacMacScanEvalSyms(rem, out);
      } else if ((al_equal(hn, "quasiquote") && pairp(args) && (tail(args) === null))) {
        return xacMacScanEvalSyms(xacMacPushQqUnq([cons(head(args), 0n)], lex, rem), out);
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(args))) {
        const pr = xacMacScanLetBnds(head(args), lex, lex, al_equal(hn, "let*"), rem, out);
        return xacMacScanEvalSyms(xacMacPushLex(tail(args), al_at(pr, 1n), al_at(pr, 0n)), al_at(pr, 2n));
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) && pairp(args) && pairp(tail(args)))) {
        const nlex = xacMacBindPs(head(args), lex);
        return xacMacScanEvalSyms(cons(cons(head(tail(args)), lex), xacMacPushLex(tail(tail(args)), nlex, rem)), out);
      } else if ((al_equal(hn, "lambda") && pairp(args))) {
        const nlex = xacMacBindPs(head(args), lex);
        const pm = xacMacScanParamMeta(head(args), nlex, rem, out);
        const aft0 = tail(args);
        const hasRet = (pairp(aft0) ? (al_truthy(xacArrowSymP(head(aft0))) ? pairp(tail(aft0)) : null) : null);
        const out1 = (al_truthy(hasRet) ? xacMacAllSyms([head(tail(aft0))], pm[1]) : pm[1]);
        const stk1 = (
          (al_truthy(hasRet) && pairp(head(tail(aft0))) && pairp(tail(head(tail(aft0)))))
            ? cons(cons(head(tail(head(tail(aft0)))), mapPut(nlex, "result", true)), pm[0])
            : pm[0]
        );
        const aft1 = (al_truthy(hasRet) ? tail(tail(aft0)) : aft0);
        const body = xacSkipCapSpec(aft1);
        return xacMacScanEvalSyms(xacMacPushLex(body, nlex, stk1), out1);
      } else if ((al_equal(hn, "case") && pairp(args))) {
        return xacMacScanEvalSyms(cons(cons(head(args), lex), xacMacScanCaseCls(tail(args), lex, rem)), out);
      } else if ((al_equal(hn, "match") && pairp(args))) {
        return xacMacScanEvalSyms(cons(cons(head(args), lex), xacMacScanMatchCls(tail(args), null, lex, rem)), out);
      } else if (al_equal(hn, "recv-match")) {
        return xacMacScanEvalSyms(xacMacScanMatchCls(args, true, lex, rem), out);
      } else {
        return xacMacScanEvalSyms(cons(cons(hd, lex), xacMacPushLex(args, lex, rem)), out);
      }
    }
  }
}

/** Add lowercased symbols from an `(export ...)` or `:only (...)` list into an `xac-StrSet`. */
// local
function xacMacAddSymList(xs: unknown, acc: XacStrset): XacStrset {
  if ((!pairp(xs))) {
    return acc;
  } else {
    const s = head(xs);
    return xacMacAddSymList(tail(xs), ((symbolp(s) && (!(s === null))) ? mapPut(acc, stringDowncase(al_str(s)), true) : acc));
  }
}

/** Collect all names defined inside one module body (used for local def sets and `(export *)` resolution). */
// local
function xacMacModDefSet(body: unknown, defs: XacStrset, typs: XacStrset): [XacStrset, XacStrset] {
  if ((!pairp(body))) {
    return cons(defs, typs);
  } else {
    const f = head(body);
    if (((!pairp(f)) || (!symbolp(head(f))) || (!pairp(tail(f))))) {
      return xacMacModDefSet(tail(body), defs, typs);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "defmacro"))) {
        const nm = xacMacroHdrName(head(tail(f)));
        return xacMacModDefSet(tail(body), (al_truthy(nm) ? mapPut(defs, nm, true) : defs), typs);
      } else if (al_equal(hn, "type")) {
        const tn = xacMacroHdrName(head(tail(f)));
        return xacMacModDefSet(tail(body), (al_truthy(tn) ? mapPut(defs, tn, true) : defs), (al_truthy(tn) ? mapPut(typs, tn, true) : typs));
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const sn = xacMacroHdrName(head(tail(f)));
        const d1 = (
          al_truthy(sn)
            ? mapPut(mapPut(mapPut(defs, sn, true), ("make-" + sn), true), (sn + "-p"), true)
            : defs
        );
        const d2 = (al_truthy(sn) ? al_or(xacMacroAddStructFields(sn, tail(tail(f)), d1), () => d1) : d1);
        return xacMacModDefSet(tail(body), d2, (al_truthy(sn) ? mapPut(typs, sn, true) : typs));
      } else if (al_equal(hn, "data")) {
        const dn = xacMacroHdrName(head(tail(f)));
        const d1 = (al_truthy(dn) ? mapPut(mapPut(defs, dn, true), (dn + "-p"), true) : defs);
        const pr = (al_truthy(dn) ? xacMacroAddDataVarsEx(tail(tail(f)), d1, new Map()) : null);
        const d2 = (al_truthy(pr) ? head(pr) : d1);
        return xacMacModDefSet(tail(body), d2, (al_truthy(dn) ? mapPut(typs, dn, true) : typs));
      } else if (al_equal(hn, "trait")) {
        const tn = xacMacroHdrName(head(tail(f)));
        const d1 = (al_truthy(tn) ? mapPut(defs, tn, true) : defs);
        const d2 = (al_truthy(tn) ? al_or(xacMacroAddTraitMethods(tail(tail(f)), d1), () => d1) : d1);
        return xacMacModDefSet(tail(body), d2, typs);
      } else {
        return xacMacModDefSet(tail(body), defs, typs);
      }
    }
  }
}

/** Collect exported names of a dependency `(module dname ...)` form into an `xac-StrSet`. */
// local
function xacMacModExports(body: unknown, allDefs: XacStrset, exps: XacStrset): XacStrset {
  if ((!pairp(body))) {
    return exps;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "export"))) {
      const syms = tail(f);
      if ((pairp(syms) && symbolp(head(syms)) && al_equal(al_str(head(syms)), "*"))) {
        return allDefs;
      } else {
        return xacMacModExports(tail(body), allDefs, xacMacAddSymList(syms, exps));
      }
    } else {
      return xacMacModExports(tail(body), allDefs, exps);
    }
  }
}

/** Check whether an `(import mod ...)` clause is unqualified (no `:as`), returning `(cons t only-list-or-nil)` or `nil`. */
// local
function xacMacUnqualImpOpts(opts: unknown, only: unknown): unknown {
  if ((opts === null)) {
    return cons(true, only);
  } else if ((!pairp(opts))) {
    return null;
  } else if ((!symbolp(head(opts)))) {
    return null;
  } else {
    const k = stringDowncase(al_str(head(opts)));
    if (al_equal(k, ":as")) {
      return null;
    } else if ((al_equal(k, ":only") && pairp(tail(opts)))) {
      return xacMacUnqualImpOpts(tail(tail(opts)), head(tail(opts)));
    } else {
      return null;
    }
  }
}

/** Put every key from `src` into `dst`. */
// local
function xacMacUnionSet(ks: XacStrlist, dst: XacStrset): XacStrset {
  if ((ks === null)) {
    return dst;
  } else {
    return xacMacUnionSet(tail(ks), mapPut(dst, head(ks), true));
  }
}

/** Index struct generated accessors/updaters into `vmap` pointing to the defining `struct` form. */
// local
function xacMacPutStructVmap(sname: string, stk: readonly unknown[], f: unknown, vmap: ReadonlyMap<string, unknown>): ReadonlyMap<string, unknown> {
  if ((stk === null)) {
    return vmap;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xacMacPutStructVmap(sname, rem, f, vmap);
    } else if (symbolp(x)) {
      const fn = stringDowncase(al_str(x));
      return xacMacPutStructVmap(sname, rem, f, mapPut(mapPut(vmap, (sname + "-" + fn), f), (sname + "-with-" + fn), f));
    } else if (pairp(x)) {
      return xacMacPutStructVmap(sname, cons(head(x), cons(tail(x), rem)), f, vmap);
    } else {
      return xacMacPutStructVmap(sname, rem, f, vmap);
    }
  }
}

/** Index data variant constructors/predicates into `vmap` pointing to the defining `data` form. */
// local
function xacMacPutDataVmap(vars: unknown, f: unknown, vmap: ReadonlyMap<string, unknown>): ReadonlyMap<string, unknown> {
  if ((!pairp(vars))) {
    return vmap;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const v1 = (
      (symbolp(vs) && (!(vs === null)))
        ? (() => {
          const vn = stringDowncase(al_str(vs));
          return mapPut(mapPut(vmap, vn, f), (vn + "-p"), f);
        })()
        : vmap
    );
    return xacMacPutDataVmap(tail(vars), f, v1);
  }
}

/** Index target module macros, local+imported defs, pure helper value map, and type map in one body pass. */
// local
function xacMacIndexTarget(body: unknown, depExps: ReadonlyMap<string, XacStrset>, macs: readonly unknown[], mset: XacStrset, defs: XacStrset, vmap: ReadonlyMap<string, unknown>, tmap: ReadonlyMap<string, unknown>): unknown {
  if ((!pairp(body))) {
    return [reverse(macs), mset, defs, vmap, tmap];
  } else {
    const f = head(body);
    if (((!pairp(f)) || (!symbolp(head(f))) || (!pairp(tail(f))))) {
      return xacMacIndexTarget(tail(body), depExps, macs, mset, defs, vmap, tmap);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "defmacro")) {
        const mn = xacMacroHdrName(head(tail(f)));
        return xacMacIndexTarget(tail(body), depExps, cons(f, macs), (al_truthy(mn) ? mapPut(mset, mn, true) : mset), (al_truthy(mn) ? mapPut(defs, mn, true) : defs), vmap, tmap);
      } else if (al_equal(hn, "import")) {
        const dn = (symbolp(head(tail(f))) ? stringDowncase(al_str(head(tail(f)))) : null);
        const uo = (al_truthy(dn) ? xacMacUnqualImpOpts(tail(tail(f)), null) : null);
        const defs1 = ((uo === null) ? defs : ((!(tail(uo) === null)) ? xacMacAddSymList(tail(uo), defs) : ((al_truthy(dn) && depExps.has(dn)) ? xacMacUnionSet(mapKeys((depExps.get(dn) ?? null)), defs) : defs)));
        return xacMacIndexTarget(tail(body), depExps, macs, mset, defs1, vmap, tmap);
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        const nm = xacMacroHdrName(head(tail(f)));
        return xacMacIndexTarget(tail(body), depExps, macs, mset, (al_truthy(nm) ? mapPut(defs, nm, true) : defs), ((al_truthy(nm) && (xacProperListLenLoop(f, 0n) >= 4n)) ? mapPut(vmap, nm, f) : vmap), tmap);
      } else if (al_equal(hn, "type")) {
        const tn = xacMacroHdrName(head(tail(f)));
        return xacMacIndexTarget(tail(body), depExps, macs, mset, (al_truthy(tn) ? mapPut(defs, tn, true) : defs), vmap, (al_truthy(tn) ? mapPut(tmap, tn, f) : tmap));
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const sn = xacMacroHdrName(head(tail(f)));
        const d1 = (
          al_truthy(sn)
            ? mapPut(mapPut(mapPut(defs, sn, true), ("make-" + sn), true), (sn + "-p"), true)
            : defs
        );
        const d2 = (al_truthy(sn) ? al_or(xacMacroAddStructFields(sn, tail(tail(f)), d1), () => d1) : d1);
        const v1 = (
          al_truthy(sn)
            ? xacMacPutStructVmap(sn, tail(tail(f)), f, mapPut(mapPut(vmap, ("make-" + sn), f), (sn + "-p"), f))
            : vmap
        );
        return xacMacIndexTarget(tail(body), depExps, macs, mset, d2, v1, (al_truthy(sn) ? mapPut(tmap, sn, f) : tmap));
      } else if (al_equal(hn, "data")) {
        const dn = xacMacroHdrName(head(tail(f)));
        const d1 = (al_truthy(dn) ? mapPut(mapPut(defs, dn, true), (dn + "-p"), true) : defs);
        const pr = (al_truthy(dn) ? xacMacroAddDataVarsEx(tail(tail(f)), d1, new Map()) : null);
        const d2 = (al_truthy(pr) ? head(pr) : d1);
        const v1 = (al_truthy(dn) ? xacMacPutDataVmap(tail(tail(f)), f, mapPut(vmap, (dn + "-p"), f)) : vmap);
        return xacMacIndexTarget(tail(body), depExps, macs, mset, d2, v1, (al_truthy(dn) ? mapPut(tmap, dn, f) : tmap));
      } else if (al_equal(hn, "trait")) {
        const tn = xacMacroHdrName(head(tail(f)));
        const d1 = (al_truthy(tn) ? mapPut(defs, tn, true) : defs);
        const d2 = (al_truthy(tn) ? al_or(xacMacroAddTraitMethods(tail(tail(f)), d1), () => d1) : d1);
        return xacMacIndexTarget(tail(body), depExps, macs, mset, d2, vmap, tmap);
      } else {
        return xacMacIndexTarget(tail(body), depExps, macs, mset, defs, vmap, tmap);
      }
    }
  }
}

/** Collect symbols from `all-s` that appear in `vmap` (ADT constructors) or `tmap` (local types). */
// local
function xacMacFilterLocalRefs(allS: XacStrlist, vmap: ReadonlyMap<string, unknown>, tmap: ReadonlyMap<string, unknown>, acc: XacStrlist): XacStrlist {
  if ((allS === null)) {
    return acc;
  } else {
    const nm = head(allS);
    if ((tmap.has(nm) ||
      (vmap.has(nm) &&
        al_truthy((() => {
          const hf = (vmap.get(nm) ?? null);
          return (pairp(hf) && (symbolp(head(hf)) && al_equal(stringDowncase(al_str(head(hf))), "data")));
        })())))) {
      return xacMacFilterLocalRefs(tail(allS), vmap, tmap, cons(nm, acc));
    } else {
      return xacMacFilterLocalRefs(tail(allS), vmap, tmap, acc);
    }
  }
}

/** Test whether any symbol in `xs` is present in `sset`. */
// local
function xacMacAnyInSetP(xs: XacStrlist, sset: XacStrset): boolean {
  if ((xs === null)) {
    return null;
  } else if (sset.has(head(xs))) {
    return true;
  } else {
    return xacMacAnyInSetP(tail(xs), sset);
  }
}

/** Check whether any `defmacro` in `macs` is multi-wave (evaluates another module macro or mentions `defmacro`). */
// local
function xacMacAnyMultiWaveP(macs: readonly unknown[], mset: XacStrset): boolean {
  if ((macs === null)) {
    return null;
  } else {
    const mf = head(macs);
    if ((xacProperListLenLoop(mf, 0n) < 4n)) {
      return true;
    } else {
      const ps = nth(2n, mf);
      const body = tail(tail(tail(mf)));
      const mlex = xacMacBindPs(ps, new Map());
      const esyms = xacMacScanEvalSyms(xacMacPushLex(body, mlex, null), null);
      const allS = xacMacAllSyms([body], null);
      if ((al_truthy(xacMacAnyInSetP(esyms, mset)) || al_truthy(xacStrListContainsP(allS, "defmacro")))) {
        return true;
      } else {
        return xacMacAnyMultiWaveP(tail(macs), mset);
      }
    }
  }
}

/**
 * Extract all compile-time referenced symbols (evaluated body, param/return types & refinements) of a module helper form.
 * When `multi-wave` is true, include all symbols in the helper body so quoted Wave-2 code cannot bypass conflict checks.
 */
// local
function xacMacHelperSyms(hf: unknown, vmap: ReadonlyMap<string, unknown>, tmap: ReadonlyMap<string, unknown>, multiWave: boolean): XacStrlist {
  const hhd = stringDowncase(al_str(head(hf)));
  if ((al_equal(hhd, "struct") ||
    al_equal(hhd, "defstruct") ||
    al_equal(hhd, "data") ||
    al_equal(hhd, "type"))) {
    return xacMacAllSyms([tail(tail(hf))], null);
  } else if (((al_equal(hhd, "def") ||
      al_equal(hhd, "defun") ||
      al_equal(hhd, "def-") ||
      al_equal(hhd, "defun-local")) &&
    (xacProperListLenLoop(hf, 0n) >= 4n))) {
    const ps = nth(2n, hf);
    const hlex = xacMacBindPs(ps, new Map());
    const pm = xacMacScanParamMeta(ps, hlex, null, null);
    const rest0 = tail(tail(tail(hf)));
    const hasRet = (pairp(rest0) ? (al_truthy(xacArrowSymP(head(rest0))) ? pairp(tail(rest0)) : null) : null);
    const out1 = (al_truthy(hasRet) ? xacMacAllSyms([head(tail(rest0))], pm[1]) : pm[1]);
    const stk1 = (
      (al_truthy(hasRet) && pairp(head(tail(rest0))) && pairp(tail(head(tail(rest0)))))
        ? cons(cons(head(tail(head(tail(rest0)))), mapPut(hlex, "result", true)), pm[0])
        : pm[0]
    );
    const rest1 = (al_truthy(hasRet) ? tail(tail(rest0)) : rest0);
    const hbody = xacSkipCapSpec(rest1);
    const es = xacMacScanEvalSyms(xacMacPushLex(hbody, hlex, stk1), out1);
    const allB = xacMacAllSyms([hbody], null);
    if (al_truthy(multiWave)) {
      return append(allB, es);
    } else {
      return xacMacFilterLocalRefs(allB, vmap, tmap, es);
    }
  } else {
    return null;
  }
}

/** Collect initial compile-time symbol roots from all `defmacro` bodies in `macs`. */
// local
function xacMacMacroRoots(macs: readonly unknown[], vmap: ReadonlyMap<string, unknown>, tmap: ReadonlyMap<string, unknown>, multiWave: boolean, acc: XacStrlist): XacStrlist {
  if ((macs === null)) {
    return acc;
  } else {
    const mf = head(macs);
    if ((xacProperListLenLoop(mf, 0n) < 4n)) {
      return xacMacMacroRoots(tail(macs), vmap, tmap, multiWave, xacMacAllSyms([mf], acc));
    } else {
      const ps = nth(2n, mf);
      const body = tail(tail(tail(mf)));
      const mlex = xacMacBindPs(ps, new Map());
      const esyms = xacMacScanEvalSyms(xacMacPushLex(body, mlex, null), null);
      const allS = xacMacAllSyms([body], null);
      const acc1 = (
        al_truthy(multiWave)
          ? append(allS, acc)
          : xacMacFilterLocalRefs(allS, vmap, tmap, append(esyms, acc))
      );
      return xacMacMacroRoots(tail(macs), vmap, tmap, multiWave, acc1);
    }
  }
}

/**
 * Follow reachable module-internal macro helpers and return true iff any genuinely free compile-time symbol hits
 * `amb-all`; if a reachable helper calls another module macro (indirect multi-wave), restart conservatively.
 */
// local
function xacMacReachConflictLoop(todo: XacStrlist, macs: readonly unknown[], mset: XacStrset, mDefs: XacStrset, vmap: ReadonlyMap<string, unknown>, tmap: ReadonlyMap<string, unknown>, ambAll: XacStrset, multiWave: boolean, seen: XacStrset): boolean {
  if ((todo === null)) {
    return null;
  } else {
    const nm = head(todo);
    const rem = tail(todo);
    if (((stringFind(nm, "/", 0n) >= 0n) || seen.has(nm))) {
      return xacMacReachConflictLoop(rem, macs, mset, mDefs, vmap, tmap, ambAll, multiWave, seen);
    } else if (((!al_truthy(multiWave)) && mset.has(nm))) {
      return xacMacReachConflictLoop(xacMacMacroRoots(macs, vmap, tmap, true, null), macs, mset, mDefs, vmap, tmap, ambAll, true, new Map());
    } else if ((!mDefs.has(nm))) {
      if (ambAll.has(nm)) {
        return true;
      } else {
        return xacMacReachConflictLoop(rem, macs, mset, mDefs, vmap, tmap, ambAll, multiWave, mapPut(seen, nm, true));
      }
    } else {
      const s1 = mapPut(seen, nm, true);
      const t1 = (
        vmap.has(nm)
          ? append(xacMacHelperSyms((vmap.get(nm) ?? null), vmap, tmap, multiWave), rem)
          : rem
      );
      const t2 = (
        tmap.has(nm)
          ? append(xacMacHelperSyms((tmap.get(nm) ?? null), vmap, tmap, multiWave), t1)
          : t1
      );
      return xacMacReachConflictLoop(t2, macs, mset, mDefs, vmap, tmap, ambAll, multiWave, s1);
    }
  }
}

/** Check whether any `(struct ...)`/`(defstruct ...)` field spec in `body` references an ambient type not defined locally. */
// local
function xacMacStructTypeConflictP(body: unknown, localTyps: XacStrset, ambTyps: XacStrset): boolean {
  if ((!pairp(body))) {
    return null;
  } else {
    const f = head(body);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(head(f)));
        return (al_equal(hn, "struct") || al_equal(hn, "defstruct"));
      })()) &&
      pairp(tail(f)))) {
      const syms = xacMacAllSyms([tail(tail(f))], null);
      if (al_truthy(xacMacAnyOutsideP(syms, localTyps, ambTyps))) {
        return true;
      } else {
        return xacMacStructTypeConflictP(tail(body), localTyps, ambTyps);
      }
    } else {
      return xacMacStructTypeConflictP(tail(body), localTyps, ambTyps);
    }
  }
}

/** Return true iff any symbol in `syms` is in `target` and NOT in `local`. */
// local
function xacMacAnyOutsideP(syms: XacStrlist, local: XacStrset, target: XacStrset): boolean {
  if ((syms === null)) {
    return null;
  } else {
    const s = head(syms);
    if ((target.has(s) && (!local.has(s)))) {
      return true;
    } else {
      return xacMacAnyOutsideP(tail(syms), local, target);
    }
  }
}

/** Check whether any `match`/`recv-match` pattern in `stk` mentions an ambient nullary ADT variant not defined in `m-defs`. */
// local
function xacMacMatchNullaryConflictP(stk: readonly unknown[], mDefs: XacStrset, ambNulls: XacStrset): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xacMacMatchNullaryConflictP(rem, mDefs, ambNulls);
    } else {
      const hd = head(x);
      if ((symbolp(hd) &&
        al_truthy((() => {
          const hn = stringDowncase(al_str(hd));
          return (al_equal(hn, "match") || al_equal(hn, "recv-match"));
        })()))) {
        const cls = (
          al_equal(stringDowncase(al_str(hd)), "match")
            ? (pairp(tail(x)) ? tail(tail(x)) : null)
            : tail(x)
        );
        if (al_truthy(xacMacMatchClsNullaryP(cls, mDefs, ambNulls))) {
          return true;
        } else {
          return xacMacMatchNullaryConflictP(xacMacPushAny(tail(x), rem), mDefs, ambNulls);
        }
      } else {
        return xacMacMatchNullaryConflictP(cons(hd, cons(tail(x), rem)), mDefs, ambNulls);
      }
    }
  }
}

/** Check clause heads of one `match`/`recv-match` against `amb-nulls` (ignoring local defs). */
// local
function xacMacMatchClsNullaryP(cls: unknown, mDefs: XacStrset, ambNulls: XacStrset): boolean {
  if ((!pairp(cls))) {
    return null;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xacMacAnyOutsideP(xacMacAllSyms([head(cl)], null), mDefs, ambNulls)))) {
      return true;
    } else {
      return xacMacMatchClsNullaryP(tail(cls), mDefs, ambNulls);
    }
  }
}

/** Parse a single-module part once (reusing cached forms in slot 4 when present) into `#(mod-form typ-conflict-p dname exps)` or nil. */
// local
function xacMacPartMeta(src: string, cachedForms: unknown, ambTyps: XacStrset): unknown {
  const r = ((!(cachedForms === null)) ? cons(true, cachedForms) : xacParseLisp(src));
  const forms = (al_truthy(head(r)) ? tail(r) : null);
  const m = ((pairp(forms) && (tail(forms) === null)) ? head(forms) : null);
  if (((!pairp(m)) ||
    (!symbolp(head(m))) ||
    (!(al_equal(stringDowncase(al_str(head(m))), "module"))) ||
    (!pairp(tail(m))) ||
    (!symbolp(head(tail(m)))))) {
    return null;
  } else {
    const body = tail(tail(m));
    const dt = xacMacModDefSet(body, new Map(), new Map());
    const tconf = ((al_len(ambTyps) > 0n) ? xacMacStructTypeConflictP(body, dt[1], ambTyps) : null);
    const dname = stringDowncase(al_str(head(tail(m))));
    const exps = xacMacModExports(body, dt[0], new Map());
    return [m, tconf, dname, exps];
  }
}

/**
 * Check whether target `part` (and its clean dependency closure `deps`) can observe any ambient top-level declaration in `amb`,
 * reusing per-module parsed metadata in O(M) instead of re-parsing concatenated closures.
 */
// local
function xacMacroPartConflictsP(part: unknown, depExps: ReadonlyMap<string, XacStrset>, amb: unknown): boolean {
  const ambAll = al_at(amb, 0n);
  const ambTyps = al_at(amb, 1n);
  const ambNulls = al_at(amb, 2n);
  if ((al_len(ambAll) === 0n)) {
    return null;
  } else {
    const pm = xacMacPartMeta(tail(al_at(part, 0n)), al_vec_get_or(part, 4n, null), ambTyps);
    if (((pm === null) || al_truthy(al_at(pm, 1n)))) {
      return true;
    } else {
      const body = tail(tail(al_at(pm, 0n)));
      const idx = xacMacIndexTarget(body, depExps, null, new Map(), new Map(), new Map(), new Map());
      const macs = al_at(idx, 0n);
      const mset = al_at(idx, 1n);
      const mDefs = al_at(idx, 2n);
      const vmap = al_at(idx, 3n);
      const tmap = al_at(idx, 4n);
      return al_or(
        ((al_len(ambNulls) > 0n) ? xacMacMatchNullaryConflictP(body, mDefs, ambNulls) : null),
        () => (() => {
          const mw = xacMacAnyMultiWaveP(macs, mset);
          const roots = xacMacMacroRoots(macs, vmap, tmap, mw, null);
          return xacMacReachConflictLoop(roots, macs, mset, mDefs, vmap, tmap, ambAll, mw, new Map());
        })()
      );
    }
  }
}

/** Order a target's clean dependency closure and accumulate cached `dep-exps` (returning `'conflict` on any bypassed or type-conflicting dep). */
// local
function xacMacroDepsLoop(pending: readonly unknown[], cleanDeps: ReadonlyMap<string, unknown>, conflictDeps: XacStrset, seen: XacStrset, acc: readonly XacStrpair[], depExps: ReadonlyMap<string, XacStrset>, ambTyps: XacStrset, needExps: boolean): XacTagged<unknown> {
  if ((pending === null)) {
    return cons(sym("ok"), cons(reverse(acc), depExps));
  } else {
    const item = head(pending);
    const rest = tail(pending);
    if (pairp(item)) {
      return xacMacroDepsLoop(rest, cleanDeps, conflictDeps, seen, cons(item, acc), depExps, ambTyps, needExps);
    } else if (seen.has(item)) {
      return xacMacroDepsLoop(rest, cleanDeps, conflictDeps, seen, acc, depExps, ambTyps, needExps);
    } else if (conflictDeps.has(item)) {
      return cons(sym("conflict"), null);
    } else if (cleanDeps.has(item)) {
      const dep = (cleanDeps.get(item) ?? null);
      const dm = (
        al_truthy(needExps)
          ? al_or(al_at(dep, 2n), () => xacMacPartMeta(tail(al_at(dep, 0n)), al_at(dep, 3n), ambTyps))
          : null
      );
      if ((al_truthy(needExps) && ((dm === null) || al_truthy(al_at(dm, 1n))))) {
        return cons(sym("conflict"), null);
      } else {
        return xacMacroDepsLoop(append(al_at(dep, 1n), cons(al_at(dep, 0n), rest)), cleanDeps, conflictDeps, mapPut(seen, item, true), acc, (al_truthy(needExps) ? mapPut(depExps, al_at(dm, 2n), al_at(dm, 3n)) : depExps), ambTyps, needExps);
      }
    } else {
      return cons(sym("miss"), null);
    }
  }
}

/** Build `(cons input dep-exps)` for a target module, `'conflict` on caller shadowing, or `nil` when closure is incomplete. */
// local
function xacMacroModuleInputEx(part: unknown, cleanDeps: ReadonlyMap<string, unknown>, conflictDeps: XacStrset, amb: unknown): unknown {
  if (al_truthy(al_at(part, 3n))) {
    const imports = al_at(part, 2n);
    const pair = al_at(part, 0n);
    const needExps = al_bool((al_len(al_at(amb, 0n)) > 0n));
    if ((imports === null)) {
      return cons(tail(pair), new Map());
    } else {
      const deps = xacMacroDepsLoop(imports, cleanDeps, conflictDeps, new Map(), null, new Map(), al_at(amb, 1n), needExps);
      if (al_eq(head(deps), sym("ok"))) {
        return cons(xacConcatPairContentsLoop(append(head(tail(deps)), [pair]), null), tail(tail(deps)));
      } else if (al_eq(head(deps), sym("conflict"))) {
        return sym("conflict");
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Only a single macro-free module with the target name can replace one source pair in the bundle. */
// local
function xacMacroModuleOutputP(out: string, name: string): boolean {
  return (
    (!al_truthy(xacMayHaveDefmacroP(out)))
      ? (() => {
        const r = xacParseLisp(out);
        const forms = tail(r);
        const form = (pairp(forms) ? head(forms) : null);
        return (
          al_truthy(head(r))
            ? (
              pairp(form) &&
              (
                al_bool((tail(forms) === null)) &&
                (
                  al_eq(head(form), sym("module")) &&
                  (
                    pairp(tail(form)) &&
                    (
                      symbolp(head(tail(form))) &&
                      (al_equal(al_str(head(tail(form))), name) && al_bool((xacProperListLenLoop(form, 0n) >= 2n)))
                    )
                  )
                )
              )
            )
            : null
        );
      })()
      : null
  );
}

/** Split leading `(import ...)`/`(export ...)` headers from body forms inside a module form. */
// local
function xacMpmSplitHdrs(xs: unknown, hdrs: readonly unknown[]): [readonly unknown[], unknown] {
  if ((pairp(xs) &&
    pairp(head(xs)) &&
    symbolp(head(head(xs))) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(xs))));
      return (al_equal(h, "import") || al_equal(h, "export"));
    })()))) {
    return xacMpmSplitHdrs(tail(xs), cons(head(xs), hdrs));
  } else {
    return cons(reverse(hdrs), xs);
  }
}

/** Collect lowercase names of top-level `(defmacro <name> ...)` forms in a module body. */
// local
function xacMpmCollectMacs(body: unknown, acc: XacStrset): XacStrset {
  if ((!pairp(body))) {
    return acc;
  } else {
    const f = head(body);
    return xacMpmCollectMacs(tail(body), (
      (pairp(f) &&
        symbolp(head(f)) &&
        al_equal(stringDowncase(al_str(head(f))), "defmacro") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)))
        ? mapPut(acc, stringDowncase(al_str(head(tail(f)))), true)
        : acc
    ));
  }
}

/** True when an `(export ...)` symbol list contains `*` or any macro name in `mset`. */
// local
function xacMpmExportsMacSymsP(syms: unknown, mset: XacStrset): boolean {
  if ((!pairp(syms))) {
    return null;
  } else if ((symbolp(head(syms)) &&
    (!(head(syms) === null)) &&
    al_truthy((() => {
      const s = stringDowncase(al_str(head(syms)));
      return (al_equal(s, "*") || al_bool(mset.has(s)));
    })()))) {
    return true;
  } else {
    return xacMpmExportsMacSymsP(tail(syms), mset);
  }
}

/** True when any `(export ...)` clause in `hdrs` exports `*` or a macro in `mset`. */
// local
function xacMpmHdrsExportMacP(hdrs: readonly unknown[], mset: XacStrset): boolean {
  if ((hdrs === null)) {
    return null;
  } else if ((pairp(head(hdrs)) &&
    symbolp(head(head(hdrs))) &&
    al_equal(stringDowncase(al_str(head(head(hdrs)))), "export") &&
    al_truthy(xacMpmExportsMacSymsP(tail(head(hdrs)), mset)))) {
    return true;
  } else {
    return xacMpmHdrsExportMacP(tail(hdrs), mset);
  }
}

/** Fast in-process check matching `xa-expand-module-private-macros-source`'s `NOT_PRIVATE_MODULE` rejection using optional cached forms. */
// local
function xacMacroNotPrivateFormsP(src: string, cachedForms: unknown): boolean {
  const r = ((!(cachedForms === null)) ? cons(true, cachedForms) : xacParseLisp(src));
  const forms = tail(r);
  const mf = ((al_truthy(head(r)) && pairp(forms) && (tail(forms) === null)) ? head(forms) : null);
  if ((pairp(mf) &&
    symbolp(head(mf)) &&
    al_equal(stringDowncase(al_str(head(mf))), "module") &&
    pairp(tail(mf)) &&
    symbolp(head(tail(mf))))) {
    const sp = xacMpmSplitHdrs(tail(tail(mf)), null);
    const mset = xacMpmCollectMacs(sp[1], new Map());
    return ((al_len(mset) === 0n) ? true : xacMpmHdrsExportMacP(sp[0], mset));
  } else {
    return null;
  }
}

/** Finalize one Tier-1 compiler run `(rc out err)`, publishing a valid `mod_` expansion or `skip_` marker. */
// local
/** @caps (!fs !try) */
function xacMacroFinishModRun(ctx: unknown, src: string, name: string, entry: string, skip: string, r: unknown): string {
  const rc = nth(0n, r);
  const out = nth(1n, r);
  if (((rc === 0n) && al_truthy(xacMacroModuleOutputP(out, name)))) {
    xacMacroPublish(ctx, entry, out);
    return out;
  } else {
    const msg = (out + nth(2n, r));
    if (((rc === 0n) ||
      (stringFind(msg, "NOT_PRIVATE_MODULE:", 0n) >= 0n) ||
      (stringFind(msg, "Unknown exported function", 0n) >= 0n))) {
      xacMacroPublish(ctx, skip, "skip");
    }
    return src;
  }
}

/** Spawn one Tier-1 expansion job asynchronously via `proc-spawn` into private staging files, or return nil to run sequentially. */
// local
/** @caps (!fs !exec !try) */
function xacMacroSpawnParJob(compiler: string, job: readonly unknown[]): unknown {
  const base = xacTmpBase();
  const inSf = xacAllocStagingFile(base, al_at(job, 2n));
  const outSf = (al_truthy(inSf) ? xacAllocStagingFile(base, "") : null);
  const errSf = (al_truthy(outSf) ? xacAllocStagingFile(base, "") : null);
  if ((errSf === null)) {
    xacCleanupSourceStage(outSf);
    xacCleanupSourceStage(inSf);
    return null;
  } else {
    const sr = xaTry(
      (() => {
        return procSpawn(
          [
            "/bin/sh",
            "-c",
            "exec \"$1\" --call xa-expand-module-private-macros-source --aln-file-arg \"$2\" --raw >\"$3\" 2>\"$4\"",
            "_",
            compiler,
            tail(inSf),
            tail(outSf),
            tail(errSf)
          ]
        );
      })
    );
    if (al_eq(al_at(sr, 0n), sym("ok"))) {
      return [al_at(sr, 1n), inSf, outSf, errSf, job];
    } else {
      xacCleanupSourceStage(errSf);
      xacCleanupSourceStage(outSf);
      xacCleanupSourceStage(inSf);
      return null;
    }
  }
}

/** Spawn up to `lim` jobs from `jobs` concurrently; returns `(cons spawned-rev remaining-jobs)`. */
// local
/** @caps (!fs !exec !try) */
function xacMacroSpawnBatch(compiler: string, jobs: readonly (readonly unknown[])[], lim: bigint, acc: readonly unknown[]): [readonly unknown[], readonly (readonly unknown[])[]] {
  if (((jobs === null) || (lim <= 0n))) {
    return cons(acc, jobs);
  } else {
    const sp = xacMacroSpawnParJob(compiler, head(jobs));
    return xacMacroSpawnBatch(compiler, tail(jobs), al_wrap((lim - 1n)), cons((al_truthy(sp) ? cons(sym("par"), sp) : cons(sym("seq"), head(jobs))), acc));
  }
}

/** Wait for one spawned/fallback Tier-1 job, clean up staging files, and return `(cons idx expanded-src)`. */
// local
/** @caps (!fs !exec !try) */
function xacMacroWaitOne(runner: unknown, ctx: unknown, item: unknown): [bigint, string] {
  if (al_eq(head(item), sym("seq"))) {
    const job = tail(item);
    const part = al_at(job, 1n);
    const src = tail(al_at(part, 0n));
    const r = xacMacroRunSnapshot(runner, "xa-expand-module-private-macros-source", al_at(job, 2n));
    return cons(
      al_at(job, 0n),
      xacMacroFinishModRun(ctx, src, al_at(part, 1n), al_at(job, 3n), al_at(job, 4n), r)
    );
  } else {
    const sp = tail(item);
    const h = al_at(sp, 0n);
    const inSf = al_at(sp, 1n);
    const outSf = al_at(sp, 2n);
    const errSf = al_at(sp, 3n);
    const job = al_at(sp, 4n);
    const part = al_at(job, 1n);
    const src = tail(al_at(part, 0n));
    const wr = xaTry(
      (() => {
        return procWait(h);
      })
    );
    const rc = (al_eq(al_at(wr, 0n), sym("ok")) ? al_at(wr, 1n) : 1n);
    const ro = xaTry(
      (() => {
        return readFile(tail(outSf));
      })
    );
    const re = xaTry(
      (() => {
        return readFile(tail(errSf));
      })
    );
    const out = ((al_eq(al_at(ro, 0n), sym("ok")) && stringp(al_at(ro, 1n))) ? al_at(ro, 1n) : "");
    const err = ((al_eq(al_at(re, 0n), sym("ok")) && stringp(al_at(re, 1n))) ? al_at(re, 1n) : "");
    xacCleanupSourceStage(errSf);
    xacCleanupSourceStage(outSf);
    xacCleanupSourceStage(inSf);
    return cons(
      al_at(job, 0n),
      xacMacroFinishModRun(ctx, src, al_at(part, 1n), al_at(job, 3n), al_at(job, 4n), [rc, out, err])
    );
  }
}

/** Run a wave of Tier-1 cache misses in parallel batches of up to 8 workers, returning `idx -> expanded-src` map. */
// local
/** @caps (!fs !exec !try) */
function xacMacroRunWave(runner: unknown, ctx: unknown, jobs: readonly (readonly unknown[])[], resM: ReadonlyMap<bigint, string>): ReadonlyMap<bigint, string> {
  if ((jobs === null)) {
    return resM;
  } else if (((tail(jobs) === null) || (!(head(runner) === null)))) {
    const one = xacMacroWaitOne(runner, ctx, cons(sym("seq"), head(jobs)));
    return xacMacroRunWave(runner, ctx, tail(jobs), mapPut(resM, one[0], one[1]));
  } else {
    const sp = xacMacroSpawnBatch(tail(runner), jobs, 8n, null);
    const res2 = xacMacroWaitBatch(runner, ctx, reverse(sp[0]), resM);
    return xacMacroRunWave(runner, ctx, sp[1], res2);
  }
}

/** Drain a spawned batch of Tier-1 jobs into `res-m`. */
// local
/** @caps (!fs !exec !try) */
function xacMacroWaitBatch(runner: unknown, ctx: unknown, items: readonly unknown[], resM: ReadonlyMap<bigint, string>): ReadonlyMap<bigint, string> {
  if ((items === null)) {
    return resM;
  } else {
    const one = xacMacroWaitOne(runner, ctx, head(items));
    return xacMacroWaitBatch(runner, ctx, tail(items), mapPut(resM, one[0], one[1]));
  }
}

/** True when every import name in `imps` is present in `done-set`. */
// local
function xacMacAllInSetP(imps: XacStrlist, doneSet: XacStrset): boolean {
  if ((imps === null)) {
    return true;
  } else if (doneSet.has(head(imps))) {
    return xacMacAllInSetP(tail(imps), doneSet);
  } else {
    return null;
  }
}

/** Record a finished module `part` with final text `txt` into `(vec out-m clean-deps conflict-deps done-set)`. */
// local
function xacMacRecordDone(idx: bigint, part: unknown, txt: string, conflict: boolean, ambTyps: XacStrset, outM: ReadonlyMap<bigint, XacStrpair>, cleanDeps: ReadonlyMap<string, unknown>, conflictDeps: XacStrset, doneSet: XacStrset): readonly unknown[] {
  const item = al_at(part, 0n);
  const next = (al_eq(txt, tail(item)) ? item : cons(head(item), txt));
  const mname = al_at(part, 1n);
  const cdeps = ((al_truthy(conflict) && stringp(mname)) ? mapPut(conflictDeps, mname, true) : conflictDeps);
  const dset = (stringp(mname) ? mapPut(doneSet, mname, true) : doneSet);
  const clean = (
    (al_truthy(al_at(part, 3n)) && stringp(mname) && (xacMayHaveDefmacroP(tail(next)) === null))
      ? (() => {
        const dm = (
          (al_len(ambTyps) > 0n)
            ? xacMacPartMeta(tail(next), (al_eq(txt, tail(item)) ? al_vec_get_or(part, 4n, null) : null), ambTyps)
            : null
        );
        return mapPut(cleanDeps, mname, [next, al_at(part, 2n), dm, (al_eq(txt, tail(item)) ? al_vec_get_or(part, 4n, null) : null)]);
      })()
      : cleanDeps
  );
  return [mapPut(outM, idx, next), clean, cdeps, dset];
}

/** Scan remaining indexed non-entry parts for one topological wave: handle hits/skips/conflicts in-process and collect misses into `jobs`. */
// local
/** @caps (!fs !try) */
function xacMacWaveStep(ctx: unknown, rem: readonly [bigint, unknown][], amb: unknown, outM: ReadonlyMap<bigint, XacStrpair>, cleanDeps: ReadonlyMap<string, unknown>, conflictDeps: XacStrset, doneSet: XacStrset, jobs: readonly (readonly unknown[])[], later: readonly [bigint, unknown][]): readonly unknown[] {
  if ((rem === null)) {
    return [outM, cleanDeps, conflictDeps, doneSet, reverse(jobs), reverse(later)];
  } else {
    const ip = head(rem);
    const idx = ip[0];
    const part = ip[1];
    const item = al_at(part, 0n);
    const src = tail(item);
    const imps = al_at(part, 2n);
    if ((!(al_truthy(xacMacAllInSetP(imps, doneSet))))) {
      return xacMacWaveStep(ctx, tail(rem), amb, outM, cleanDeps, conflictDeps, doneSet, jobs, cons(ip, later));
    } else {
      const hasMac = xacMayHaveDefmacroP(src);
      if ((!al_truthy(hasMac))) {
        const st = xacMacRecordDone(idx, part, src, null, al_at(amb, 1n), outM, cleanDeps, conflictDeps, doneSet);
        return xacMacWaveStep(ctx, tail(rem), amb, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), jobs, later);
      } else {
        const ires = xacMacroModuleInputEx(part, cleanDeps, conflictDeps, amb);
        const input = (pairp(ires) ? head(ires) : null);
        const conflict = (
          al_eq(ires, sym("conflict"))
            ? true
            : (pairp(ires) ? xacMacroPartConflictsP(part, tail(ires), amb) : null)
        );
        if (al_truthy(conflict)) {
          const st = xacMacRecordDone(idx, part, src, true, al_at(amb, 1n), outM, cleanDeps, conflictDeps, doneSet);
          return xacMacWaveStep(ctx, tail(rem), amb, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), jobs, later);
        } else {
          const entry = (al_truthy(input) ? xacMacroEntry(ctx, "mod", xacMacroKey(ctx, "mod", input)) : null);
          const hit = (al_truthy(entry) ? xacMacroRead(entry) : null);
          if (stringp(hit)) {
            const st = xacMacRecordDone(idx, part, hit, null, al_at(amb, 1n), outM, cleanDeps, conflictDeps, doneSet);
            return xacMacWaveStep(ctx, tail(rem), amb, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), jobs, later);
          } else {
            const skip = xacMacroEntry(ctx, "skip", xacMacroKey(ctx, "skip", (al_truthy(input) ? input : src)));
            if (al_equal(xacMacroRead(skip), "skip")) {
              const st = xacMacRecordDone(idx, part, src, null, al_at(amb, 1n), outM, cleanDeps, conflictDeps, doneSet);
              return xacMacWaveStep(ctx, tail(rem), amb, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), jobs, later);
            } else if (((input === null) || al_truthy(xacMacroNotPrivateFormsP(src, al_vec_get_or(part, 4n, null))))) {
              xacMacroPublish(ctx, skip, "skip");
              const st = xacMacRecordDone(idx, part, src, null, al_at(amb, 1n), outM, cleanDeps, conflictDeps, doneSet);
              return xacMacWaveStep(ctx, tail(rem), amb, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), jobs, later);
            } else {
              return xacMacWaveStep(ctx, tail(rem), amb, outM, cleanDeps, conflictDeps, doneSet, cons([idx, part, input, entry, skip], jobs), later);
            }
          }
        }
      }
    }
  }
}

/** Commit completed parallel wave job outputs into `(vec out-m clean-deps conflict-deps done-set)`. */
// local
function xacMacCommitWave(jobs: readonly (readonly unknown[])[], resM: ReadonlyMap<bigint, string>, ambTyps: XacStrset, outM: ReadonlyMap<bigint, XacStrpair>, cleanDeps: ReadonlyMap<string, unknown>, conflictDeps: XacStrset, doneSet: XacStrset): readonly unknown[] {
  if ((jobs === null)) {
    return [outM, cleanDeps, conflictDeps, doneSet];
  } else {
    const job = head(jobs);
    const idx = al_at(job, 0n);
    const part = al_at(job, 1n);
    const txt = al_map_get_or(resM, idx, tail(al_at(part, 0n)));
    const st = xacMacRecordDone(idx, part, txt, null, ambTyps, outM, cleanDeps, conflictDeps, doneSet);
    return xacMacCommitWave(tail(jobs), resM, ambTyps, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n));
  }
}

/** Populate any remaining stalled wave items with their raw `(path . src)` pairs so `out-m` never has missing indices. */
// local
function xacMacFillRaw(rem: readonly [bigint, unknown][], outM: ReadonlyMap<bigint, XacStrpair>): ReadonlyMap<bigint, XacStrpair> {
  if ((rem === null)) {
    return outM;
  } else {
    const ip = head(rem);
    return xacMacFillRaw(tail(rem), mapPut(outM, ip[0], al_at(ip[1], 0n)));
  }
}

/** Execute Tier-1 private-macro pre-expansion in parallel topological waves while preserving exact bundle order. */
// local
/** @caps (!fs !exec !try) */
function xacMacroModulesWaves(runner: unknown, ctx: unknown, rem: readonly [bigint, unknown][], amb: unknown, outM: ReadonlyMap<bigint, XacStrpair>, cleanDeps: ReadonlyMap<string, unknown>, conflictDeps: XacStrset, doneSet: XacStrset): ReadonlyMap<bigint, XacStrpair> {
  if ((rem === null)) {
    return outM;
  } else {
    const ws = xacMacWaveStep(ctx, rem, amb, outM, cleanDeps, conflictDeps, doneSet, null, null);
    const jobs = al_at(ws, 4n);
    const later = al_at(ws, 5n);
    if ((jobs === null)) {
      if (((later === null) || (al_len(later) === al_len(rem)))) {
        return xacMacFillRaw(later, al_at(ws, 0n));
      } else {
        return xacMacroModulesWaves(runner, ctx, later, amb, al_at(ws, 0n), al_at(ws, 1n), al_at(ws, 2n), al_at(ws, 3n));
      }
    } else {
      const resM = xacMacroRunWave(runner, ctx, jobs, new Map());
      const st = xacMacCommitWave(jobs, resM, al_at(amb, 1n), al_at(ws, 0n), al_at(ws, 1n), al_at(ws, 2n), al_at(ws, 3n));
      return xacMacroModulesWaves(runner, ctx, later, amb, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n));
    }
  }
}

/** Index non-entry parts as `(idx . part)` and return `(cons indexed-non-entry entry-pair)`. */
// local
function xacMacIndexNonEntry(parts: readonly unknown[], idx: bigint, acc: readonly [bigint, unknown][]): [readonly [bigint, unknown][], XacStrpair] {
  if ((tail(parts) === null)) {
    return cons(reverse(acc), al_at(head(parts), 0n));
  } else {
    return xacMacIndexNonEntry(tail(parts), al_wrap((idx + 1n)), cons(cons(idx, head(parts)), acc));
  }
}

/** Rebuild ordered `(list xac-StrPair)` from `out-m` (`0..n-1`) plus trailing `entry-item`. */
// local
function xacMacCollectOrdered(idx: bigint, n: bigint, outM: ReadonlyMap<bigint, XacStrpair>, entryItem: XacStrpair, acc: readonly XacStrpair[]): readonly XacStrpair[] {
  if ((idx >= n)) {
    return reverse(cons(entryItem, acc));
  } else {
    return xacMacCollectOrdered(al_wrap((idx + 1n)), n, outM, entryItem, cons((outM.get(idx) ?? null), acc));
  }
}

/**
 * Preserve bundle order and index preceding macro-free modules, bypassing Tier 1 without publishing `skip_` when
 * caller top-level names overlap free compile-time references of the target's macros or its type/pattern scopes.
 */
// local
/** @caps (!fs !exec !try) */
function xacMacroModulesLoop(runner: unknown, ctx: unknown, parts: readonly unknown[], amb: unknown): readonly XacStrpair[] {
  const ix = xacMacIndexNonEntry(parts, 0n, null);
  const nonEntry = ix[0];
  const entryItem = ix[1];
  const outM = xacMacroModulesWaves(runner, ctx, nonEntry, amb, new Map(), new Map(), new Map(), new Map());
  return xacMacCollectOrdered(0n, al_len(nonEntry), outM, entryItem, null);
}

/** Run Tier-1 private-macro pre-expansion over `resolved` bundle records and return `#(ctx mac-runner entry-txt work-src)`. */
// local
/** @caps (!fs !exec !try) */
function xacFinishBundleMacros(opts: XacOpts, selfDir: string, runner: unknown, preComp: unknown, resolved: readonly unknown[], pairs: readonly XacStrpair[]): readonly unknown[] {
  const macRunner = (
    (al_truthy(xacMacroCacheEnabledP(opts)) && al_truthy(xacMacroPairsP(pairs)))
      ? (
        al_truthy(runner)
          ? runner
          : (() => {
            const r = xacResolveCompiler(opts, selfDir);
            if (al_truthy(head(r))) {
              return cons(null, tail(r));
            } else {
              return null;
            }
          })()
      )
      : null
  );
  const ctx = (al_truthy(macRunner) ? xacMacroContextWith(opts, tail(macRunner), preComp) : null);
  const amb = (al_truthy(ctx) ? xacMacroAmbientScope(resolved, new Map(), new Map(), new Map()) : null);
  const parts = (al_truthy(amb) ? xacMacroModulesLoop(macRunner, ctx, resolved, amb) : pairs);
  const src = xacConcatPairContentsLoop(parts, null);
  const entryTxt = tail(head(reverse(pairs)));
  return [ctx, macRunner, entryTxt, src];
}

/**
 * Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
 * `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))`), and `keep-direct-src`
 * (when true, returns `('direct-fast . (entry-path . src))` for standalone files so callers avoid re-reading `entry-path`).
 */
// local
/** @caps (!fs !exec !try) */
function xacPrepareBundleSrcOpt(opts: XacOpts, entryPath: string, libOk: boolean, selfDir: string, runner: unknown, preMc: unknown, preComp: unknown, stageP: boolean, keepDirectSrc: boolean): XacTagged<unknown> {
  const dres = xacResolveEntryDepsInfoMc(opts, entryPath, libOk, preMc);
  if (al_eq(head(dres), sym("err"))) {
    return dres;
  } else if (al_eq(head(dres), sym("direct"))) {
    if ((!al_truthy(stageP))) {
      return cons(sym("direct-src"), tail(dres));
    } else if (al_truthy(keepDirectSrc)) {
      return cons(sym("direct-fast"), tail(dres));
    } else {
      return cons(sym("direct"), entryPath);
    }
  } else {
    const resolved = tail(dres);
    const pairs = xacDepSourcePairs(resolved, null);
    if ((!al_truthy(stageP))) {
      return cons(sym("raw"), [resolved, pairs, xacConcatPairContentsLoop(pairs, null)]);
    } else {
      const mv = xacFinishBundleMacros(opts, selfDir, runner, preComp, resolved, pairs);
      return xacLetOkWith(
        e(cons(sym("err"), e)),
        (stage(xacStageSource(al_at(mv, 3n))))(),
        cons(sym("bundled"), cons([stage, al_at(mv, 0n), al_at(mv, 1n), al_at(mv, 2n)], tail(stage)))
      );
    }
  }
}

/**
 * Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
 * and `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))` for zero-macro Layer-3 hits).
 */
// local
/** @caps (!fs !exec !try) */
function xacPrepareBundleSrcEx(opts: XacOpts, entryPath: string, libOk: boolean, selfDir: string, runner: unknown, preMc: unknown, preComp: unknown, stageP: boolean): XacTagged<unknown> {
  return xacPrepareBundleSrcOpt(opts, entryPath, libOk, selfDir, runner, preMc, preComp, stageP, null);
}

/**
 * Materialize imports and carry one cache context through both expansion tiers. The bundle record is
 * (vec stage ctx mac-runner entry-text): entry-text is the in-memory entry source the bundle ends with, so
 * `--verify` can tell entry modules from library modules without re-reading the entry file.
 */
// local
/** @caps (!fs !exec !try) */
function xacPrepareBundledFileEx(opts: XacOpts, entryPath: string, libOk: boolean, selfDir: string, runner: unknown): XacTagged<unknown> {
  return xacPrepareBundleSrcEx(opts, entryPath, libOk, selfDir, runner, sym("probe"), null, true);
}

/** Return a self-contained entry directly or snapshot resolved imports for source tooling. */
/** @caps (!fs !exec !try) */
export function xacPrepareBundledFile(opts: XacOpts, entryPath: string, selfDir: string): XacTagged<unknown> {
  return xacPrepareBundledFileEx(opts, entryPath, null, selfDir, null);
}

/** Release only the staging snapshot, not the cache context or any of its entries. */
/** @caps (!fs !exec !try) */
export function xacCleanupBundle(bpair: unknown): unknown {
  if (al_truthy(bpair)) {
    return xacCleanupSourceStage(al_at(head(bpair), 0n));
  } else {
    return null;
  }
}

