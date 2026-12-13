// [Alien pure view (js) | 223 fns, 0 structs | 96 effectful]
// effects: sys-exec=5, io=2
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Fold an ASCII uppercase byte (A-Z) to lowercase (a-z). */
/** @param {bigint} c @returns {bigint} */
function xacAsciiTolower(c) {
  if (((c >= 65n) && (c <= 90n))) {
    return al_wrap((c + 32n));
  } else {
    return c;
  }
}

/** Test whether index i begins a case-insensitive delimiter-terminated 'defmacro' token. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacMatchDefmacroAtP(s, i, n) {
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
/** @param {bigint} c @returns {bigint} */
function xacBarUnescChar(c) {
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
/** @param {bigint} pos @returns {bigint} */
function xacDefmacroByte(pos) {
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
/** @param {string} s @param {bigint} idx @param {bigint} n @param {bigint} pos @param {boolean} ok @returns {[boolean, bigint]} */
function xacScanBarDefmacro(s, idx, n, pos, ok) {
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
/** @param {string} s @param {bigint} i @param {bigint} n @param {boolean} prevDelim @returns {boolean} */
function xacMayHaveDefmacroLoop(s, i, n, prevDelim) {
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
      if (al_truthy(head(res))) {
        return true;
      } else {
        return xacMayHaveDefmacroLoop(s, tail(res), n, true);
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
/** @param {string} s @param {bigint} n @returns {bigint} */
function xacSkipShebang(s, n) {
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
/** @param {unknown} s @returns {boolean} */
function xacMayHaveDefmacroP(s) {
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
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {boolean} */
function xacMacroCacheEnabledP(opts) {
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
/** @param {string} name @caps (!fs-ro !exec !try) @returns {unknown} */
function xacMacroCacheEnv(name) {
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
/** @caps (!fs-ro !exec !try) @returns {readonly unknown[]} */
function xacMacroCacheRoots() {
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
/** @caps (!fs-ro !try) @returns {boolean} */
function xacMacroCacheDacP() {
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
/** @param {string} parent @param {XacStrlist} segs @param {boolean} sticky @caps (!fs-ro !try) @returns {unknown} */
function xacMacroDirState(parent, segs, sticky) {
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
/** @param {string} dir @param {boolean} leaf @caps !exec */
function xacMacroCreateDir(dir, leaf) {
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
/** @param {string} dir @param {XacStrlist} segs @param {boolean} makeParent @caps (!fs-ro !exec !try) @returns {unknown} */
function xacMacroEnsureDir(dir, segs, makeParent) {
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
/** @param {readonly unknown[]} roots @caps (!fs-ro !exec !try) @returns {unknown} */
function xacMacroTryRoots(roots) {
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
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {unknown} */
function xacMacroCacheDir(opts) {
  if ((al_truthy(xacMacroCacheEnabledP(opts)) && al_truthy(xacMacroCacheDacP()))) {
    return xacMacroTryRoots(xacMacroCacheRoots());
  } else {
    return null;
  }
}

/** Encode a raw SHA-256 digest as 64 lowercase hexadecimal bytes for filenames and sidecars. */
// local
/** @param {string} raw @param {bigint} i @param {XacStrlist} acc @returns {string} */
function xacMacroHexLoop(raw, i, acc) {
  if ((i === 32n)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = al_at(raw, i);
    return xacMacroHexLoop(raw, al_wrap((i + 1n)), cons(xacHexNibble((b & 15n)), cons(xacHexNibble((b >> 4n)), acc)));
  }
}

/** Format the SHA-256 of source bytes without delegating to a subprocess. */
/** @param {string} src @returns {string} */
function xacMacroDigest(src) {
  return xacMacroHexLoop(sha256(src), 0n, null);
}

/** Test whether `s` is exactly 64 lowercase hexadecimal digits (`0-9a-f`). */
// local
/** @param {string} s @param {bigint} i @returns {boolean} */
function xacMacroHex64Loop(s, i) {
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
/** @param {string} s @param {bigint} i @param {bigint} n @param {XacStrlist} acc @returns {XacStrlist} */
function xacStatSplitLines(s, i, n, acc) {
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
/** @param {XacStrlist} paths @caps (!fs-ro !exec !try) @returns {unknown} */
function xacMacroStatFps(paths) {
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
/** @param {string} path @caps (!fs-ro !exec !try) @returns {unknown} */
function xacMacroCompilerStatFp(path) {
  const lines = xacMacroStatFps([path]);
  if ((pairp(lines) && (al_len(head(lines)) > 0n))) {
    return head(lines);
  } else {
    return null;
  }
}

/** Read a verified private 64-hex cached compiler SHA-256 sidecar, or nil on miss/corruption. */
// local
/** @param {string} cf @caps (!fs-ro !try) @returns {unknown} */
function xacMacroReadCompSha(cf) {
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
/** @param {XacStrlist} names @param {XacStrlist} acc @returns {XacStrlist} */
function xacMacroCompFiles(names, acc) {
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
/** @param {string} dir @param {XacStrlist} files @param {string} keep @param {bigint} excess @caps !fs @returns {unknown} */
function xacMacroPruneCompLoop(dir, files, keep, excess) {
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
/** @param {string} dir @param {string} cf @param {string} digest @caps (!fs !try) @returns {unknown} */
function xacMacroPublishCompSha(dir, cf, digest) {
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
/** @param {string} dir @param {string} path @param {bigint} size @param {unknown} preSfp @caps (!fs !exec !try) @returns {unknown} */
function xacMacroCompilerDigestFp(dir, path, size, preSfp) {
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
/** @param {string} dir @param {string} path @param {bigint} size @caps (!fs !exec !try) @returns {unknown} */
function xacMacroCompilerDigest(dir, path, size) {
  return xacMacroCompilerDigestFp(dir, path, size, null);
}

/**
 * Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`),
 * optionally reusing a pre-verified `#(real-path stat-tuple digest)` record to avoid a second `/usr/bin/stat` fork.
 */
// local
/** @param {XacOpts} opts @param {string} compiler @param {unknown} preComp @caps (!fs !exec !try) @returns {unknown} */
function xacMacroContextWith(opts, compiler, preComp) {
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
/** @param {XacOpts} opts @param {string} compiler @caps (!fs !exec !try) @returns {unknown} */
function xacMacroContext(opts, compiler) {
  return xacMacroContextWith(opts, compiler, null);
}

/** Invalidate pre-fix cache entries while keeping whole-program and private-module namespaces distinct. */
// local
/** @param {unknown} ctx @param {string} kind @param {string} src @returns {string} */
function xacMacroKey(ctx, kind, src) {
  return xacMacroDigest(((al_equal(kind, "prog") ? "alien-macro-cache-v7\n" : "alien-macro-cache-v5\n") + kind + "\n" + tail(ctx) + "\n" + src));
}

/** Give an entry's payload and sidecar the same basename. */
// local
/** @param {unknown} ctx @param {string} kind @param {string} key @returns {string} */
function xacMacroEntry(ctx, kind, key) {
  return xacPathJoin(head(ctx), (kind + "_" + key));
}

/** Verify a private regular payload and its exact digest; return bytes, never an unchecked path. */
// local
/** @param {string} entry @caps (!fs-ro !try) @returns {unknown} */
function xacMacroRead(entry) {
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
/** @param {XacStrlist} names @param {XacStrlist} acc @returns {XacStrlist} */
function xacMacroPruneStems(names, acc) {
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
/** @param {string} dir @param {XacStrlist} stems @param {string} keep @param {bigint} excess @caps !fs @returns {unknown} */
function xacMacroPruneLoop(dir, stems, keep, excess) {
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
/** @param {string} dir @param {XacStrlist} names @param {bigint} cutoff @caps (!fs !try) @returns {unknown} */
function xacMacroPruneTemps(dir, names, cutoff) {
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
/** @param {unknown} ctx @param {string} entry @param {string} body @caps (!fs !try) @returns {unknown} */
function xacMacroPublish(ctx, entry, body) {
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
/** @param {unknown} pair @caps (!fs !exec !try) @returns {unknown} */
function xacCleanupSourceStage(pair) {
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
/** @param {string} src @caps (!fs !exec !try) @returns {XacResult<unknown>} */
function xacStageSource(src) {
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
/** @param {unknown} runner @param {string} entry @param {string} path @caps !exec @returns {unknown} */
function xacMacroRun(runner, entry, path) {
  return sysExec(append(head(runner), [tail(runner), "--call", entry, "--aln-file-arg", path, "--raw"]), "");
}

/** Expand the exact bytes used as the cache key, not an input path that may have changed. */
// local
/** @param {unknown} runner @param {string} entry @param {string} src @caps (!fs !exec !try) @returns {unknown} */
function xacMacroRunSnapshot(runner, entry, src) {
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
/** @param {readonly unknown[]} hdrs @param {XacStrset} mset @param {XacStrlist} acc @returns {XacStrlist} */
function xacT2ExportedMacs(hdrs, mset, acc) {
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
/** @param {unknown} syms @param {XacStrset} mset @param {XacStrlist} acc @returns {XacStrlist} */
function xacT2FilterMacs(syms, mset, acc) {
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
/** @param {XacStrlist} ms @param {string} pfx @param {unknown} onlySet @param {XacStrset} acc @returns {XacStrset} */
function xacT2PutMacTargets(ms, pfx, onlySet, acc) {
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
/** @param {unknown} opts @param {unknown} alias @param {unknown} onlySet @returns {[unknown, unknown]} */
function xacT2ImpOpts(opts, alias, onlySet) {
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
/** @param {readonly unknown[]} hdrs @param {ReadonlyMap<string, XacStrlist>} expMacs @param {XacStrset} acc @returns {XacStrset} */
function xacT2ImpTargets(hdrs, expMacs, acc) {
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
        const alias = head(io);
        const oset = tail(io);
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
/** @param {readonly unknown[]} stk @param {XacStrset} targets @returns {boolean} */
function xacT2AnySymHitP(stk, targets) {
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
/** @param {unknown} body @param {boolean} hasPriv @param {boolean} hasDecl @returns {boolean} */
function xacT2ModPrivDeclP(body, hasPriv, hasDecl) {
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
/** @param {unknown} forms @param {boolean} seenNonMod @param {boolean} mppFails @param {boolean} hasPrivDecl @param {ReadonlyMap<string, XacStrlist>} expMacs @returns {boolean} */
function xacT2FlatPrivScan(forms, seenNonMod, mppFails, hasPrivDecl, expMacs) {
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
      const hdrs = head(sp);
      const body = tail(sp);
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
/** @param {string} src @returns {boolean} */
function xacMacroProgFlatPrivNocacheP(src) {
  if (((stringFind(src, "(module", 0n) < 0n) && (stringFind(stringDowncase(src), "(module", 0n) < 0n))) {
    return null;
  } else {
    const r = xacParseLisp(src);
    return (al_truthy(head(r)) ? xacT2FlatPrivScan(tail(r), null, null, null, new Map()) : null);
  }
}

/** Cache reusable expansions and negative skips (privacy or shared literals); required tooling can still print either. */
// local
/** @param {unknown} runner @param {unknown} ctx @param {string} path @param {string} src @param {boolean} required @caps (!fs !exec !try) @returns {unknown} */
function xacMacroProgram(runner, ctx, path, src, required) {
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
/** @param {unknown} mpair @caps (!fs !exec !try) @returns {unknown} */
function xacCleanupMac(mpair) {
  return xacCleanupSourceStage(mpair);
}

/** Check whether any top-level form in `forms` is a surviving `(defmacro ...)`. */
// local
/** @param {unknown} forms @returns {boolean} */
function xacFormsHaveDefmacroP(forms) {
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
/** @param {string} txt @returns {boolean} */
function xacExpandedHasDefmacroP(txt) {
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
/** @param {XacOpts} opts @param {unknown} runner @param {string} srcPath @param {string} src @param {unknown} bundle @param {boolean} required @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacExpandMacroInput(opts, runner, srcPath, src, bundle, required) {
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
/** @param {XacOpts} opts @param {string} selfDir @param {unknown} bundle @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacBundleCompiler(opts, selfDir, bundle) {
  const runner = (al_truthy(bundle) ? al_at(head(bundle), 2n) : null);
  if (al_truthy(runner)) {
    return cons(true, tail(runner));
  } else {
    return xacResolveCompiler(opts, selfDir);
  }
}

/** Expand likely macro sources for tooling; return tagged read failures for the caller's bundle cleanup. */
/** @param {XacOpts} opts @param {string} selfDir @param {string} srcPath @param {unknown} bundle @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacMaybeExpandMacros(opts, selfDir, srcPath, bundle) {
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
/** @param {XacOpts} opts @param {unknown} runner @param {string} srcPath @param {unknown} bundle @param {boolean} required @param {unknown} preSrc @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacMacroSourceInputSrc(opts, runner, srcPath, bundle, required, preSrc) {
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
/** @param {XacOpts} opts @param {unknown} runner @param {string} srcPath @param {unknown} bundle @param {boolean} required @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacMacroSourceInput(opts, runner, srcPath, bundle, required) {
  return xacMacroSourceInputSrc(opts, runner, srcPath, bundle, required, null);
}

/** Opportunistically expand for compile/JIT using pre-read `pre-src` when available, avoiding env/file I/O on macro-free files. */
// local
/** @param {XacOpts} opts @param {unknown} runner @param {string} srcPath @param {unknown} bundle @param {unknown} preSrc @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacMacroCompileInputSrc(opts, runner, srcPath, bundle, preSrc) {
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
/** @param {XacOpts} opts @param {unknown} runner @param {string} srcPath @param {unknown} bundle @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacMacroCompileInput(opts, runner, srcPath, bundle) {
  return xacMacroCompileInputSrc(opts, runner, srcPath, bundle, null);
}

/** Find the first active CLI option key in ks rejected by a mode's allowed-key predicate. */
/** @param {XacStrlist} ks @param {XacOpts} opts @param {((a0: string) => boolean)} allowedP @returns {unknown} */
function xacFindBadOptKey(ks, opts, allowedP) {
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
/** @param {string} k @returns {boolean} */
function xacExpandMacrosAllowedKeyP(k) {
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
/** @param {XacStrlist} ks @param {XacOpts} opts @returns {unknown} */
function xacExpandMacrosBadKey(ks, opts) {
  return xacFindBadOptKey(ks, opts, xacExpandMacrosAllowedKeyP);
}

/** Validate that --expand-macros is not combined with conflicting flags. */
/** @param {XacOpts} opts @returns {unknown} */
function xacExpandMacrosConflictErr(opts) {
  const badk = xacExpandMacrosBadKey(mapKeys(opts), opts);
  if ((badk === null)) {
    return null;
  } else {
    return ("--expand-macros cannot be combined with " + xacFlagForKey(opts, badk));
  }
}

/** Guard --out for --expand-macros/--emit-air against control chars, symlinks, input aliasing, directories, and FIFOs/sockets. */
/** @param {XacOpts} opts @param {unknown} outP @param {string} compiler @caps (!fs-ro !exec !try) @returns {unknown} */
function xacValidateExpandOut(opts, outP, compiler) {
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
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoExpandMacros(opts, selfDir, t0) {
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
/** @param {string} k @returns {boolean} */
function xacEmitAirAllowedKeyP(k) {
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
/** @param {XacStrlist} ks @param {XacOpts} opts @returns {unknown} */
function xacEmitAirBadKey(ks, opts) {
  return xacFindBadOptKey(ks, opts, xacEmitAirAllowedKeyP);
}

/** Reject mutually exclusive or unsupported flag combinations with --emit-air / --emit-air-l. */
/** @param {XacOpts} opts @returns {unknown} */
function xacEmitAirConflictErr(opts) {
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
/** @param {XacOpts} opts @returns {string} */
function xacEmitAirArgsStr(opts) {
  const capsStr = al_map_get_or(opts, "caps", "all");
  return ("(" + xacLispStr(capsStr) + " " + (al_truthy((opts.get("shake") ?? null)) ? "t " : "nil ") + (al_truthy((opts.get("o2") ?? null)) ? "t)" : "nil)"));
}

/** Handle --emit-air and --emit-air-l: bundle imports, invoke the compiler's AIR text emitter, and write stdout or --out. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoEmitAir(opts, selfDir, t0) {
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
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xacMinPos(a, b) {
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
/** @param {string} s @param {bigint} i @param {bigint} last @param {bigint} pLo @param {bigint} pHi @returns {bigint} */
function xacFindImportCiFrom(s, i, last, pLo, pHi) {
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
/** @param {string} s @param {bigint} start @param {bigint} n @returns {bigint} */
function xacFindImportPos(s, start, n) {
  if ((al_wrap((start + 6n)) > n)) {
    return -1n;
  } else {
    return xacFindImportCiFrom(s, al_wrap((start + 2n)), al_wrap((n - 4n)), -2n, -2n);
  }
}

/** Search only at a candidate i/I. Folding bit 5 matches ASCII case pairs without copying the source. */
/** @param {string} s @param {bigint} i @param {bigint} last @param {bigint} lead @returns {boolean} */
function xacFindImportCase(s, i, last, lead) {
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
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} q @returns {bigint} */
function xacSkipStrBodyQ(s, i, n, q) {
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
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacSkipStrBody(s, i, n) {
  return xacSkipStrBodyQ(s, i, n, -2n);
}

/** Jump-scan outside strings and ';' comments for '|' or case-insensitive "import" using cached native byte-search cursors. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} nq @param {bigint} ns @param {bigint} nb @param {bigint} ni @returns {boolean} */
function xacScanCodeImportFast(s, i, n, nq, ns, nb, ni) {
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
/** @param {string} s @returns {boolean} */
function xacSrcMayHaveImportCodeP(s) {
  const n = al_len(s);
  const st = xacSkipShebang(s, n);
  return xacScanCodeImportFast(s, st, n, -2n, -2n, -2n, -2n);
}

/** Preserve the conservative reader gate: import text anywhere, bars, or backslashes trigger the full parse. */
/** @param {unknown} s @returns {boolean} */
function xacMayHaveImportP(s) {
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
/** @param {bigint} c @returns {boolean} */
function xacModSegStartP(c) {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_bool((c === 95n)))
  );
}

/** Check whether a byte is valid inside a module path segment (alphanumeric, underscore, or hyphen). */
/** @param {bigint} c @returns {boolean} */
function xacModSegCharP(c) {
  return al_or(
    xacModSegStartP(c),
    () => ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 45n)))
  );
}

/** Validate dot-separated module segments (at most 8 segments, no empty segments, safe identifier charset). */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} segLen @param {bigint} segCnt @returns {boolean} */
function xacValidModNameLoop(s, i, n, segLen, segCnt) {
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
/** @param {unknown} name @returns {boolean} */
function xacValidModNameP(name) {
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
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} start @param {XacStrlist} acc @returns {XacStrlist} */
function xacSplitModSegsLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    return reverse(cons(al_sub(s, start, n), acc));
  } else if ((al_at(s, i) === 46n)) {
    return xacSplitModSegsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(al_sub(s, start, i), acc));
  } else {
    return xacSplitModSegsLoop(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Split a module name like 'a.b.c' into relative directory/file segments. */
/** @param {string} name @returns {XacStrlist} */
function xacSplitModSegs(name) {
  return xacSplitModSegsLoop(name, 0n, al_len(name), 0n, null);
}

/** Test via sys-lstat whether a path (with trailing slashes stripped) is itself a symbolic link. */
/** @param {unknown} path @caps (!fs-ro !try) @returns {boolean} */
function xacSymlinkP(path) {
  if (((path === null) || (al_len(path) === 0n) || al_truthy(xacHasBadPathCtrlP(path)))) {
    return null;
  } else {
    return xacLstatSymlinkP(xacStripTrailingSlashes(path));
  }
}

/** Check via sys-stat that a path exists and is a directory. */
/** @param {string} p @caps (!fs-ro !try) @returns {boolean} */
function xacDirP(p) {
  const st = xacTryStat(p);
  return (al_bool((!(st === null))) && al_bool((!(nth(3n, st) === null))));
}

/** Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match. */
/** @param {string} buf @param {bigint} pos @param {bigint} n @param {string} name @param {bigint} nlen @returns {unknown} */
function xacProcEnvFindLoop(buf, pos, n, name, nlen) {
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
/** @caps (!fs-ro !try) @returns {unknown} */
function xacReadProcEnv() {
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
/** @param {unknown} buf @param {string} name @caps (!fs-ro !exec !try) @returns {unknown} */
function xacEnvInBuf(buf, name) {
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
/** @param {string} name @caps (!fs-ro !exec !try) @returns {unknown} */
function xacGetenv(name) {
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
/** @param {XacStrlist} segs @returns {boolean} */
function xacHasDotSegP(segs) {
  if ((segs === null)) {
    return null;
  } else if ((al_equal(head(segs), ".") || al_equal(head(segs), ".."))) {
    return true;
  } else {
    return xacHasDotSegP(tail(segs));
  }
}

/** Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else sys-getcwd) or nil on error. */
/** @caps (!fs-ro !exec !try) @returns {unknown} */
function xacLogicalCwd() {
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
/** @param {XacStrlist} segs @param {XacStrlist} stk @caps (!fs-ro !try) @returns {unknown} */
function xacWalkAbsSymlinkStack(segs, stk) {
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
/** @param {XacStrlist} segs @param {unknown} stk @caps (!fs-ro !try) @returns {unknown} */
function xacWalkRelSymlinkStack(segs, stk) {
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
/** @param {string} absPath @caps (!fs-ro !try) @returns {unknown} */
function xacCheckAbsSymlinkHit(absPath) {
  return xacWalkAbsSymlinkStack(xacSplitPathSegs(absPath), null);
}

/** Check every incrementally-pushed prefix of a relative path without prepending $PWD. */
/** @param {string} relPath @caps (!fs-ro !try) @returns {unknown} */
function xacCheckRelSymlinkHit(relPath) {
  return xacWalkRelSymlinkStack(xacSplitPathSegs(relPath), null);
}

/** Walk prefix components of a read-only module or --lib-dir path via sys-lstat without prepending $PWD for relative paths. */
/** @param {unknown} path @caps (!fs-ro !try) @returns {unknown} */
function xacModPathSymlinkHit(path) {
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
/** @param {unknown} path @param {boolean} allowWsCtrl @caps (!fs-ro !exec !try) @returns {unknown} */
function xacPathSymlinkHitEx(path, allowWsCtrl) {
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
/** @param {unknown} path @caps (!fs-ro !exec !try) @returns {unknown} */
function xacPathSymlinkHit(path) {
  return xacPathSymlinkHitEx(path, null);
}

/** Validate that --lib-dir has no control chars, contains no symlinks along its path, and is an existing directory. */
/** @param {XacOpts} opts @caps (!fs-ro !try) @returns {unknown} */
function xacValidateLibDir(opts) {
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
/** @param {string} cur @param {XacStrlist} segs @caps (!fs-ro !try) @returns {XacTagged<unknown>} */
function xacProbeModSegsLoop(cur, segs) {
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
/** @param {unknown} root @caps (!fs-ro !try) @returns {XacTagged<unknown>} */
function xacPrepModRoot(root) {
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
/** @param {XacTagged<unknown>} prep @param {XacStrlist} segs @caps (!fs-ro !try) @returns {XacTagged<unknown>} */
function xacProbePreppedRoot(prep, segs) {
  if (al_eq(head(prep), sym("ok"))) {
    return xacProbeModSegsLoop(tail(prep), segs);
  } else {
    return prep;
  }
}

/** Locate an imported module file using pre-validated entry-dir and lib-dir descriptors. */
// local
/** @param {string} modName @param {XacTagged<unknown>} entryR @param {XacTagged<unknown>} libR @param {string} entryDir @param {unknown} libDir @caps (!fs-ro !try) @returns {XacTagged<string>} */
function xacFindModFilePrepped(modName, entryR, libR, entryDir, libDir) {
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
/** @param {string} root @param {XacStrlist} segs @caps (!fs-ro !try) @returns {XacTagged<unknown>} */
function xacProbeModInRoot(root, segs) {
  return xacProbePreppedRoot(xacPrepModRoot(root), segs);
}

/** Locate an imported module file by probing the entry directory first and optional --lib-dir second. */
/** @param {string} modName @param {string} entryDir @param {unknown} libDir @caps (!fs-ro !try) @returns {XacTagged<string>} */
function xacFindModFile(modName, entryDir, libDir) {
  return xacFindModFilePrepped(modName, xacPrepModRoot(entryDir), xacPrepModRoot(libDir), entryDir, libDir);
}

/** Format a non-symbol (import ...) argument for security error reporting. */
/** @param {unknown} arg @returns {string} */
function xacFormatBadModArg(arg) {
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
/** @param {[unknown, unknown]} form @param {unknown} curMod @param {XacStrset} seenImps @param {XacStrlist} impsRev @returns {XacResult<unknown>} */
function xacCheckImportForm(form, curMod, seenImps, impsRev) {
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
/** @param {unknown} forms @param {unknown} curMod @param {XacStrset} seenImps @param {XacStrlist} impsRev @returns {XacResult<unknown>} */
function xacScanModChildren(forms, curMod, seenImps, impsRev) {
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
/** @param {unknown} forms @param {XacStrset} inlines @param {XacStrset} seenImps @param {XacStrlist} impsRev @returns {XacResult<unknown>} */
function xacScanAstModsLoop(forms, inlines, seenImps, impsRev) {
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
/** @param {unknown} forms @returns {XacResult<unknown>} */
function xacScanAstModsImports(forms) {
  return xacScanAstModsLoop(forms, new Map(), new Map(), null);
}

/** Filter out inline-defined modules from an import list, retaining only external file dependencies. */
/** @param {XacStrlist} imps @param {XacStrset} inlines @param {XacStrlist} acc @returns {XacStrlist} */
function xacFilterExtImportsLoop(imps, inlines, acc) {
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
/** @param {XacStrlist} active @param {string} target @param {XacStrlist} acc @returns {string} */
function xacFormatCycleLoop(active, target, acc) {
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
/** @param {XacStrlist} imps @param {bigint} depth @param {readonly unknown[]} stack @returns {readonly unknown[]} */
function xacPushVisitFrames(imps, depth, stack) {
  if ((imps === null)) {
    return stack;
  } else {
    return xacPushVisitFrames(tail(imps), depth, cons([sym("visit"), head(imps), depth], stack));
  }
}

/** Return true when `--mod-cache` is not disabled by global or script cache bypass env vars in `eb`. */
// local
/** @param {unknown} eb @caps (!fs-ro !exec !try) @returns {boolean} */
function xacMcEnabledBufP(eb) {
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
/** @caps (!fs-ro !exec !try) @returns {boolean} */
function xacMcEnabledP() {
  return xacMcEnabledBufP(xacReadProcEnv());
}

/** Build private user-owned candidate roots for bare `--mod-cache` (never falling back to world-shared `/tmp`). */
// local
/** @caps (!fs-ro !exec !try) @returns {readonly unknown[]} */
function xacMcDefaultRoots() {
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
/** @param {XacStrlist} segs @param {XacStrlist} acc @returns {[boolean, unknown]} */
function xacMcCleanSegs(segs, acc) {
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
/** @param {string} raw @caps (!fs-ro !try) @returns {unknown} */
function xacMcNormAbs(raw) {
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
    if ((al_truthy(head(cln)) && pairp(tail(cln)))) {
      return cons(("/" + stringJoin(tail(cln), "/")), tail(cln));
    } else {
      return null;
    }
  }
}

/**
 * Resolve and strictly validate the `--mod-cache` directory via mode-0700 non-symlink DAC checks using one env read.
 * Returns `('ok . abs-dir)`, `('off . nil)` when disabled/unavailable, or `('err . msg)` on unsafe explicit `--mod-cache`.
 */
/** @param {XacOpts} opts @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacMcResolveDirChecked(opts) {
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
/** @param {string} mcDir @param {unknown} compiler @caps (!fs !exec !try) @returns {readonly unknown[]} */
function xacMcDualFps(mcDir, compiler) {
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
/** @param {string} mcDir @param {unknown} compiler @caps (!fs !exec !try) @returns {unknown} */
function xacMcCompFp(mcDir, compiler) {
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
/** @param {unknown} argv0 @caps (!fs-ro !try) @returns {unknown} */
function xacMcSelfExePath(argv0) {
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
/** @param {string} mcDir @caps (!fs !exec !try) @returns {unknown} */
function xacMcSelfFp(mcDir) {
  return xacMcCompFp(mcDir, xacMcSelfExePath(null));
}

/** Build a Layer-1 `--mod-cache` metadata context keyed on the CLI self-exe digest, propagating unsafe explicit dir errors. */
// local
/** @param {XacOpts} opts @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacMcMetaContext(opts) {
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
/** @param {XacStrlist} names @param {XacStrlist} acc @returns {XacStrlist} */
function xacMcPruneFiles(names, acc) {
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
/** @param {string} dir @param {XacStrlist} files @param {string} keep @param {bigint} excess @caps !fs @returns {unknown} */
function xacMcPruneLoop(dir, files, keep, excess) {
  if (((files === null) || (excess <= 0n))) {
    return null;
  } else {
    const p = xacPathJoin(dir, head(files));
    const rm = (al_equal(p, keep) ? 0n : (al_truthy(sysUnlink(p)) ? 1n : 0n));
    return xacMcPruneLoop(dir, tail(files), keep, al_wrap((excess - rm)));
  }
}

/** Best-effort bounded pruning of `--mod-cache` entries (cap 1024 entries) after publication. */
/** @param {string} dir @param {string} keep @caps (!fs !try) @returns {unknown} */
function xacMcPruneDir(dir, keep) {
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
/** @param {unknown} xs @returns {boolean} */
function xacMcStrListP(xs) {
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
/** @param {XacStrlist} xs @param {XacStrset} acc @returns {XacStrset} */
function xacMcStrsToSet(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xacMcStrsToSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** Read and verify a private mode-0600 `ALNMC1` per-module metadata entry bound to `key`; returns vec or nil. */
// local
/** @param {string} path @param {string} key @caps (!fs-ro !try) @returns {unknown} */
function xacMcReadMeta(path, key) {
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
/** @param {string} dir @param {string} path @param {string} key @param {XacStrset} inlines @param {XacStrlist} imps @param {boolean} singleP @caps (!fs !try) @returns {unknown} */
function xacMcWriteMeta(dir, path, key, inlines, imps, singleP) {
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
/** @param {unknown} mcCtx @param {string} path @param {string} txt @caps (!fs !try) @returns {XacResult<unknown>} */
function xacMcScanFileImports(mcCtx, path, txt) {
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
/** @param {string} path @param {string} txt @returns {XacResult<unknown>} */
function xacScanFileImports(path, txt) {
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
/** @param {readonly unknown[]} stack @param {XacStrset} visiting @param {XacStrlist} active @param {XacStrset} visited @param {bigint} cnt @param {readonly unknown[]} orderedRev @param {string} entryDir @param {unknown} libDir @param {XacTagged<unknown>} entryR @param {XacTagged<unknown>} libR @param {unknown} mcCtx @caps (!fs !exec !try) @returns {XacResult<unknown>} */
function xacResolveDfsPrepped(stack, visiting, active, visited, cnt, orderedRev, entryDir, libDir, entryR, libR, mcCtx) {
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
/** @param {readonly unknown[]} stack @param {XacStrset} visiting @param {XacStrlist} active @param {XacStrset} visited @param {bigint} cnt @param {readonly unknown[]} orderedRev @param {string} entryDir @param {unknown} libDir @param {unknown} mcCtx @caps (!fs !exec !try) @returns {XacResult<unknown>} */
function xacResolveDfsLoop(stack, visiting, active, visited, cnt, orderedRev, entryDir, libDir, mcCtx) {
  return xacResolveDfsPrepped(stack, visiting, active, visited, cnt, orderedRev, entryDir, libDir, xacPrepModRoot(entryDir), xacPrepModRoot(libDir), mcCtx);
}

/** Tail-recursively check whether output (with precomputed sys-stat tuple out-st) aliases any resolved module path. */
/** @caps (!fs-ro !exec !try) */
function xacModuleOutputAliasLoop(output, outSt, modules) {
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
/** @param {unknown} output @param {readonly XacStrpair[]} modules @caps (!fs-ro !exec !try) @returns {boolean} */
function xacModuleOutputAliasP(output, modules) {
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
/** @param {readonly unknown[]} parts @param {readonly XacStrpair[]} acc @returns {readonly XacStrpair[]} */
function xacDepSourcePairs(parts, acc) {
  if ((parts === null)) {
    return reverse(acc);
  } else {
    return xacDepSourcePairs(tail(parts), cons(al_at(head(parts), 0n), acc));
  }
}

/** Resolve transitive imports with optional precomputed `--mod-cache` metadata context `pre-mc` (`'probe` to probe). */
// local
/** @param {XacOpts} opts @param {string} entryPath @param {boolean} libOk @param {unknown} preMc @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacResolveEntryDepsInfoMc(opts, entryPath, libOk, preMc) {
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
/** @param {XacOpts} opts @param {string} entryPath @param {boolean} libOk @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacResolveEntryDepsInfo(opts, entryPath, libOk) {
  return xacResolveEntryDepsInfoMc(opts, entryPath, libOk, sym("probe"));
}

/** Return the original source pairs to callers that do not need Tier 1 dependency metadata. */
// local
/** @param {XacOpts} opts @param {string} entryPath @param {boolean} libOk @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacResolveEntryDepsEx(opts, entryPath, libOk) {
  const r = xacResolveEntryDepsInfo(opts, entryPath, libOk);
  if (al_eq(head(r), sym("mods"))) {
    return cons(sym("mods"), xacDepSourcePairs(tail(r), null));
  } else {
    return r;
  }
}

/** Resolve transitive external imports for an entry file, guarding --lib-dir and output aliasing. */
/** @param {XacOpts} opts @param {string} entryPath @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacResolveEntryDeps(opts, entryPath) {
  return xacResolveEntryDepsEx(opts, entryPath, null);
}

/**
 * Concatenate ordered (path . source) module pairs with trailing newlines into a single bundle string,
 * stripping any byte-0 `#!` shebang from each file (replacing with LF so line 2 cannot become a shebang).
 */
/** @param {readonly XacStrpair[]} pairs @param {XacStrlist} acc @returns {string} */
function xacConcatPairContentsLoop(pairs, acc) {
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
/** @param {readonly XacStrpair[]} pairs @returns {boolean} */
function xacMacroPairsP(pairs) {
  return (
    al_truthy(pairs)
      ? al_or(xacMayHaveDefmacroP(tail(head(pairs))), () => xacMacroPairsP(tail(pairs)))
      : null
  );
}

/** Extract the lowercased declared name from a bare symbol or generic `(name ...)` header, or nil if invalid. */
// local
/** @param {unknown} hdr @returns {unknown} */
function xacMacroHdrName(hdr) {
  const s = (pairp(hdr) ? head(hdr) : hdr);
  if ((symbolp(s) && (!(s === null)))) {
    return stringDowncase(al_str(s));
  } else {
    return null;
  }
}

/** Record a lowercased ambient top-level name unless it is missing or collides with reserved `__mg_` gensyms. */
// local
/** @param {unknown} nm @param {XacStrset} names @returns {unknown} */
function xacMacroAddName(nm, names) {
  if ((stringp(nm) && (al_len(nm) > 0n) && (!(al_truthy(xacStartsWithP(nm, "__mg_")))))) {
    return mapPut(names, nm, true);
  } else {
    return null;
  }
}

/** Record conservative `<struct>-<sym>` and `<struct>-with-<sym>` names for every symbol in a struct's field specs. */
// local
/** @param {string} sname @param {readonly unknown[]} stk @param {XacStrset} names @returns {unknown} */
function xacMacroAddStructFields(sname, stk, names) {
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
/** @param {string} vname @param {unknown} fields @param {XacStrset} names @returns {unknown} */
function xacMacroAddDataFields(vname, fields, names) {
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
/** @param {unknown} vars @param {XacStrset} names @param {XacStrset} nulls @returns {unknown} */
function xacMacroAddDataVarsEx(vars, names, nulls) {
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
/** @param {unknown} ms @param {XacStrset} names @returns {unknown} */
function xacMacroAddTraitMethods(ms, names) {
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
/** @param {unknown} forms @param {XacStrset} names @param {XacStrset} typs @param {XacStrset} nulls @returns {unknown} */
function xacMacroAmbientForms(forms, names, typs, nulls) {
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
/** @param {readonly unknown[]} parts @param {XacStrset} names @param {XacStrset} typs @param {XacStrset} nulls @returns {unknown} */
function xacMacroAmbientScope(parts, names, typs, nulls) {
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
/** @param {unknown} v @param {bigint} i @param {bigint} n @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacroPushVec(v, i, n, stk) {
  if ((i >= n)) {
    return stk;
  } else {
    return xacMacroPushVec(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), stk));
  }
}

/** Collect all lowercased symbol names appearing anywhere in an AST worklist. */
// local
/** @param {readonly unknown[]} stk @param {XacStrlist} out @returns {XacStrlist} */
function xacMacAllSyms(stk, out) {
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
/** @param {unknown} p @param {XacStrset} lex @returns {XacStrset} */
function xacMacBindOne(p, lex) {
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
/** @param {unknown} ps @param {XacStrset} lex @returns {XacStrset} */
function xacMacBindPs(ps, lex) {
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
/** @param {unknown} xs @param {XacStrset} lex @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacPushLex(xs, lex, stk) {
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
/** @param {unknown} xs @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacPushAny(xs, stk) {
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
/** @param {unknown} v @param {bigint} i @param {bigint} n @param {bigint} d @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacPushQqVec(v, i, n, d, stk) {
  if ((i >= n)) {
    return stk;
  } else {
    return xacMacPushQqVec(v, al_wrap((i + 1n)), n, d, cons(cons(al_vec_ref(v, i), d), stk));
  }
}

/** Push list elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack. */
// local
/** @param {unknown} xs @param {bigint} d @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacPushQqList(xs, d, stk) {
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
/** @param {readonly unknown[]} stk @param {XacStrset} lex @param {readonly unknown[]} out @returns {readonly unknown[]} */
function xacMacPushQqUnq(stk, lex, out) {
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
/** @param {readonly unknown[]} stk @param {XacStrset} lex @returns {XacStrset} */
function xacMacPatLex(stk, lex) {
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
/** @param {unknown} pat @param {XacStrset} lex @returns {XacStrset} */
function xacMacClausePatLex(pat, lex) {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return lex;
  } else {
    return xacMacPatLex([pat], lex);
  }
}

/** Enqueue constructor heads appearing inside `match` patterns so top-level/module ADTs are tracked. */
// local
/** @param {readonly unknown[]} pstk @param {XacStrset} lex @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacPushPatCtors(pstk, lex, stk) {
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
/** @param {unknown} bnds @param {XacStrset} lex @param {XacStrset} blex @param {boolean} isSt @param {readonly unknown[]} stk @param {XacStrlist} out @returns {unknown} */
function xacMacScanLetBnds(bnds, lex, blex, isSt, stk, out) {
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
/** @param {unknown} ps @param {XacStrset} lex @param {readonly unknown[]} stk @param {XacStrlist} out @returns {[readonly unknown[], XacStrlist]} */
function xacMacScanParamMeta(ps, lex, stk, out) {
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
/** @param {unknown} cls @param {XacStrset} lex @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacScanCaseCls(cls, lex, stk) {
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
/** @param {unknown} cls @param {boolean} isrecv @param {XacStrset} lex @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacMacScanMatchCls(cls, isrecv, lex, stk) {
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
/** @param {readonly unknown[]} stk @param {XacStrlist} out @returns {XacStrlist} */
function xacMacScanEvalSyms(stk, out) {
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
        const out1 = (al_truthy(hasRet) ? xacMacAllSyms([head(tail(aft0))], tail(pm)) : tail(pm));
        const stk1 = (
          (al_truthy(hasRet) && pairp(head(tail(aft0))) && pairp(tail(head(tail(aft0)))))
            ? cons(cons(head(tail(head(tail(aft0)))), mapPut(nlex, "result", true)), head(pm))
            : head(pm)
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
/** @param {unknown} xs @param {XacStrset} acc @returns {XacStrset} */
function xacMacAddSymList(xs, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else {
    const s = head(xs);
    return xacMacAddSymList(tail(xs), ((symbolp(s) && (!(s === null))) ? mapPut(acc, stringDowncase(al_str(s)), true) : acc));
  }
}

/** Collect all names defined inside one module body (used for local def sets and `(export *)` resolution). */
// local
/** @param {unknown} body @param {XacStrset} defs @param {XacStrset} typs @returns {[XacStrset, XacStrset]} */
function xacMacModDefSet(body, defs, typs) {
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
/** @param {unknown} body @param {XacStrset} allDefs @param {XacStrset} exps @returns {XacStrset} */
function xacMacModExports(body, allDefs, exps) {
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
/** @param {unknown} opts @param {unknown} only @returns {unknown} */
function xacMacUnqualImpOpts(opts, only) {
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
/** @param {XacStrlist} ks @param {XacStrset} dst @returns {XacStrset} */
function xacMacUnionSet(ks, dst) {
  if ((ks === null)) {
    return dst;
  } else {
    return xacMacUnionSet(tail(ks), mapPut(dst, head(ks), true));
  }
}

/** Index struct generated accessors/updaters into `vmap` pointing to the defining `struct` form. */
// local
/** @param {string} sname @param {readonly unknown[]} stk @param {unknown} f @param {ReadonlyMap<string, unknown>} vmap @returns {ReadonlyMap<string, unknown>} */
function xacMacPutStructVmap(sname, stk, f, vmap) {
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
/** @param {unknown} vars @param {unknown} f @param {ReadonlyMap<string, unknown>} vmap @returns {ReadonlyMap<string, unknown>} */
function xacMacPutDataVmap(vars, f, vmap) {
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
/** @param {unknown} body @param {ReadonlyMap<string, XacStrset>} depExps @param {readonly unknown[]} macs @param {XacStrset} mset @param {XacStrset} defs @param {ReadonlyMap<string, unknown>} vmap @param {ReadonlyMap<string, unknown>} tmap @returns {unknown} */
function xacMacIndexTarget(body, depExps, macs, mset, defs, vmap, tmap) {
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
/** @param {XacStrlist} allS @param {ReadonlyMap<string, unknown>} vmap @param {ReadonlyMap<string, unknown>} tmap @param {XacStrlist} acc @returns {XacStrlist} */
function xacMacFilterLocalRefs(allS, vmap, tmap, acc) {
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
/** @param {XacStrlist} xs @param {XacStrset} sset @returns {boolean} */
function xacMacAnyInSetP(xs, sset) {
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
/** @param {readonly unknown[]} macs @param {XacStrset} mset @returns {boolean} */
function xacMacAnyMultiWaveP(macs, mset) {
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
/** @param {unknown} hf @param {ReadonlyMap<string, unknown>} vmap @param {ReadonlyMap<string, unknown>} tmap @param {boolean} multiWave @returns {XacStrlist} */
function xacMacHelperSyms(hf, vmap, tmap, multiWave) {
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
    const out1 = (al_truthy(hasRet) ? xacMacAllSyms([head(tail(rest0))], tail(pm)) : tail(pm));
    const stk1 = (
      (al_truthy(hasRet) && pairp(head(tail(rest0))) && pairp(tail(head(tail(rest0)))))
        ? cons(cons(head(tail(head(tail(rest0)))), mapPut(hlex, "result", true)), head(pm))
        : head(pm)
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
/** @param {readonly unknown[]} macs @param {ReadonlyMap<string, unknown>} vmap @param {ReadonlyMap<string, unknown>} tmap @param {boolean} multiWave @param {XacStrlist} acc @returns {XacStrlist} */
function xacMacMacroRoots(macs, vmap, tmap, multiWave, acc) {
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
/** @param {XacStrlist} todo @param {readonly unknown[]} macs @param {XacStrset} mset @param {XacStrset} mDefs @param {ReadonlyMap<string, unknown>} vmap @param {ReadonlyMap<string, unknown>} tmap @param {XacStrset} ambAll @param {boolean} multiWave @param {XacStrset} seen @returns {boolean} */
function xacMacReachConflictLoop(todo, macs, mset, mDefs, vmap, tmap, ambAll, multiWave, seen) {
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
/** @param {unknown} body @param {XacStrset} localTyps @param {XacStrset} ambTyps @returns {boolean} */
function xacMacStructTypeConflictP(body, localTyps, ambTyps) {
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
/** @param {XacStrlist} syms @param {XacStrset} local @param {XacStrset} target @returns {boolean} */
function xacMacAnyOutsideP(syms, local, target) {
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
/** @param {readonly unknown[]} stk @param {XacStrset} mDefs @param {XacStrset} ambNulls @returns {boolean} */
function xacMacMatchNullaryConflictP(stk, mDefs, ambNulls) {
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
/** @param {unknown} cls @param {XacStrset} mDefs @param {XacStrset} ambNulls @returns {boolean} */
function xacMacMatchClsNullaryP(cls, mDefs, ambNulls) {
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
/** @param {string} src @param {unknown} cachedForms @param {XacStrset} ambTyps @returns {unknown} */
function xacMacPartMeta(src, cachedForms, ambTyps) {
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
    const tconf = ((al_len(ambTyps) > 0n) ? xacMacStructTypeConflictP(body, tail(dt), ambTyps) : null);
    const dname = stringDowncase(al_str(head(tail(m))));
    const exps = xacMacModExports(body, head(dt), new Map());
    return [m, tconf, dname, exps];
  }
}

/**
 * Check whether target `part` (and its clean dependency closure `deps`) can observe any ambient top-level declaration in `amb`,
 * reusing per-module parsed metadata in O(M) instead of re-parsing concatenated closures.
 */
// local
/** @param {unknown} part @param {ReadonlyMap<string, XacStrset>} depExps @param {unknown} amb @returns {boolean} */
function xacMacroPartConflictsP(part, depExps, amb) {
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
/** @param {readonly unknown[]} pending @param {ReadonlyMap<string, unknown>} cleanDeps @param {XacStrset} conflictDeps @param {XacStrset} seen @param {readonly XacStrpair[]} acc @param {ReadonlyMap<string, XacStrset>} depExps @param {XacStrset} ambTyps @param {boolean} needExps @returns {XacTagged<unknown>} */
function xacMacroDepsLoop(pending, cleanDeps, conflictDeps, seen, acc, depExps, ambTyps, needExps) {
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
/** @param {unknown} part @param {ReadonlyMap<string, unknown>} cleanDeps @param {XacStrset} conflictDeps @param {unknown} amb @returns {unknown} */
function xacMacroModuleInputEx(part, cleanDeps, conflictDeps, amb) {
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
/** @param {string} out @param {string} name @returns {boolean} */
function xacMacroModuleOutputP(out, name) {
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
/** @param {unknown} xs @param {readonly unknown[]} hdrs @returns {[readonly unknown[], unknown]} */
function xacMpmSplitHdrs(xs, hdrs) {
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
/** @param {unknown} body @param {XacStrset} acc @returns {XacStrset} */
function xacMpmCollectMacs(body, acc) {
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
/** @param {unknown} syms @param {XacStrset} mset @returns {boolean} */
function xacMpmExportsMacSymsP(syms, mset) {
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
/** @param {readonly unknown[]} hdrs @param {XacStrset} mset @returns {boolean} */
function xacMpmHdrsExportMacP(hdrs, mset) {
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
/** @param {string} src @param {unknown} cachedForms @returns {boolean} */
function xacMacroNotPrivateFormsP(src, cachedForms) {
  const r = ((!(cachedForms === null)) ? cons(true, cachedForms) : xacParseLisp(src));
  const forms = tail(r);
  const mf = ((al_truthy(head(r)) && pairp(forms) && (tail(forms) === null)) ? head(forms) : null);
  if ((pairp(mf) &&
    symbolp(head(mf)) &&
    al_equal(stringDowncase(al_str(head(mf))), "module") &&
    pairp(tail(mf)) &&
    symbolp(head(tail(mf))))) {
    const sp = xacMpmSplitHdrs(tail(tail(mf)), null);
    const mset = xacMpmCollectMacs(tail(sp), new Map());
    return ((al_len(mset) === 0n) ? true : xacMpmHdrsExportMacP(head(sp), mset));
  } else {
    return null;
  }
}

/** Finalize one Tier-1 compiler run `(rc out err)`, publishing a valid `mod_` expansion or `skip_` marker. */
// local
/** @param {unknown} ctx @param {string} src @param {string} name @param {string} entry @param {string} skip @param {unknown} r @caps (!fs !try) @returns {string} */
function xacMacroFinishModRun(ctx, src, name, entry, skip, r) {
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
/** @param {string} compiler @param {readonly unknown[]} job @caps (!fs !exec !try) @returns {unknown} */
function xacMacroSpawnParJob(compiler, job) {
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
/** @param {string} compiler @param {readonly (readonly unknown[])[]} jobs @param {bigint} lim @param {readonly unknown[]} acc @caps (!fs !exec !try) @returns {[readonly unknown[], readonly (readonly unknown[])[]]} */
function xacMacroSpawnBatch(compiler, jobs, lim, acc) {
  if (((jobs === null) || (lim <= 0n))) {
    return cons(acc, jobs);
  } else {
    const sp = xacMacroSpawnParJob(compiler, head(jobs));
    return xacMacroSpawnBatch(compiler, tail(jobs), al_wrap((lim - 1n)), cons((al_truthy(sp) ? cons(sym("par"), sp) : cons(sym("seq"), head(jobs))), acc));
  }
}

/** Wait for one spawned/fallback Tier-1 job, clean up staging files, and return `(cons idx expanded-src)`. */
// local
/** @param {unknown} runner @param {unknown} ctx @param {unknown} item @caps (!fs !exec !try) @returns {[bigint, string]} */
function xacMacroWaitOne(runner, ctx, item) {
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
/** @param {unknown} runner @param {unknown} ctx @param {readonly (readonly unknown[])[]} jobs @param {ReadonlyMap<bigint, string>} resM @caps (!fs !exec !try) @returns {ReadonlyMap<bigint, string>} */
function xacMacroRunWave(runner, ctx, jobs, resM) {
  if ((jobs === null)) {
    return resM;
  } else if (((tail(jobs) === null) || (!(head(runner) === null)))) {
    const one = xacMacroWaitOne(runner, ctx, cons(sym("seq"), head(jobs)));
    return xacMacroRunWave(runner, ctx, tail(jobs), mapPut(resM, head(one), tail(one)));
  } else {
    const sp = xacMacroSpawnBatch(tail(runner), jobs, 8n, null);
    const res2 = xacMacroWaitBatch(runner, ctx, reverse(head(sp)), resM);
    return xacMacroRunWave(runner, ctx, tail(sp), res2);
  }
}

/** Drain a spawned batch of Tier-1 jobs into `res-m`. */
// local
/** @param {unknown} runner @param {unknown} ctx @param {readonly unknown[]} items @param {ReadonlyMap<bigint, string>} resM @caps (!fs !exec !try) @returns {ReadonlyMap<bigint, string>} */
function xacMacroWaitBatch(runner, ctx, items, resM) {
  if ((items === null)) {
    return resM;
  } else {
    const one = xacMacroWaitOne(runner, ctx, head(items));
    return xacMacroWaitBatch(runner, ctx, tail(items), mapPut(resM, head(one), tail(one)));
  }
}

/** True when every import name in `imps` is present in `done-set`. */
// local
/** @param {XacStrlist} imps @param {XacStrset} doneSet @returns {boolean} */
function xacMacAllInSetP(imps, doneSet) {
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
/** @param {bigint} idx @param {unknown} part @param {string} txt @param {boolean} conflict @param {XacStrset} ambTyps @param {ReadonlyMap<bigint, XacStrpair>} outM @param {ReadonlyMap<string, unknown>} cleanDeps @param {XacStrset} conflictDeps @param {XacStrset} doneSet @returns {readonly unknown[]} */
function xacMacRecordDone(idx, part, txt, conflict, ambTyps, outM, cleanDeps, conflictDeps, doneSet) {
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
/** @param {unknown} ctx @param {readonly [bigint, unknown][]} rem @param {unknown} amb @param {ReadonlyMap<bigint, XacStrpair>} outM @param {ReadonlyMap<string, unknown>} cleanDeps @param {XacStrset} conflictDeps @param {XacStrset} doneSet @param {readonly (readonly unknown[])[]} jobs @param {readonly [bigint, unknown][]} later @caps (!fs !try) @returns {readonly unknown[]} */
function xacMacWaveStep(ctx, rem, amb, outM, cleanDeps, conflictDeps, doneSet, jobs, later) {
  if ((rem === null)) {
    return [outM, cleanDeps, conflictDeps, doneSet, reverse(jobs), reverse(later)];
  } else {
    const ip = head(rem);
    const idx = head(ip);
    const part = tail(ip);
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
/** @param {readonly (readonly unknown[])[]} jobs @param {ReadonlyMap<bigint, string>} resM @param {XacStrset} ambTyps @param {ReadonlyMap<bigint, XacStrpair>} outM @param {ReadonlyMap<string, unknown>} cleanDeps @param {XacStrset} conflictDeps @param {XacStrset} doneSet @returns {readonly unknown[]} */
function xacMacCommitWave(jobs, resM, ambTyps, outM, cleanDeps, conflictDeps, doneSet) {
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
/** @param {readonly [bigint, unknown][]} rem @param {ReadonlyMap<bigint, XacStrpair>} outM @returns {ReadonlyMap<bigint, XacStrpair>} */
function xacMacFillRaw(rem, outM) {
  if ((rem === null)) {
    return outM;
  } else {
    const ip = head(rem);
    return xacMacFillRaw(tail(rem), mapPut(outM, head(ip), al_at(tail(ip), 0n)));
  }
}

/** Execute Tier-1 private-macro pre-expansion in parallel topological waves while preserving exact bundle order. */
// local
/** @param {unknown} runner @param {unknown} ctx @param {readonly [bigint, unknown][]} rem @param {unknown} amb @param {ReadonlyMap<bigint, XacStrpair>} outM @param {ReadonlyMap<string, unknown>} cleanDeps @param {XacStrset} conflictDeps @param {XacStrset} doneSet @caps (!fs !exec !try) @returns {ReadonlyMap<bigint, XacStrpair>} */
function xacMacroModulesWaves(runner, ctx, rem, amb, outM, cleanDeps, conflictDeps, doneSet) {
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
/** @param {readonly unknown[]} parts @param {bigint} idx @param {readonly [bigint, unknown][]} acc @returns {[readonly [bigint, unknown][], XacStrpair]} */
function xacMacIndexNonEntry(parts, idx, acc) {
  if ((tail(parts) === null)) {
    return cons(reverse(acc), al_at(head(parts), 0n));
  } else {
    return xacMacIndexNonEntry(tail(parts), al_wrap((idx + 1n)), cons(cons(idx, head(parts)), acc));
  }
}

/** Rebuild ordered `(list xac-StrPair)` from `out-m` (`0..n-1`) plus trailing `entry-item`. */
// local
/** @param {bigint} idx @param {bigint} n @param {ReadonlyMap<bigint, XacStrpair>} outM @param {XacStrpair} entryItem @param {readonly XacStrpair[]} acc @returns {readonly XacStrpair[]} */
function xacMacCollectOrdered(idx, n, outM, entryItem, acc) {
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
/** @param {unknown} runner @param {unknown} ctx @param {readonly unknown[]} parts @param {unknown} amb @caps (!fs !exec !try) @returns {readonly XacStrpair[]} */
function xacMacroModulesLoop(runner, ctx, parts, amb) {
  const ix = xacMacIndexNonEntry(parts, 0n, null);
  const nonEntry = head(ix);
  const entryItem = tail(ix);
  const outM = xacMacroModulesWaves(runner, ctx, nonEntry, amb, new Map(), new Map(), new Map(), new Map());
  return xacMacCollectOrdered(0n, al_len(nonEntry), outM, entryItem, null);
}

/** Run Tier-1 private-macro pre-expansion over `resolved` bundle records and return `#(ctx mac-runner entry-txt work-src)`. */
// local
/** @param {XacOpts} opts @param {string} selfDir @param {unknown} runner @param {unknown} preComp @param {readonly unknown[]} resolved @param {readonly XacStrpair[]} pairs @caps (!fs !exec !try) @returns {readonly unknown[]} */
function xacFinishBundleMacros(opts, selfDir, runner, preComp, resolved, pairs) {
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
/** @param {XacOpts} opts @param {string} entryPath @param {boolean} libOk @param {string} selfDir @param {unknown} runner @param {unknown} preMc @param {unknown} preComp @param {boolean} stageP @param {boolean} keepDirectSrc @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacPrepareBundleSrcOpt(opts, entryPath, libOk, selfDir, runner, preMc, preComp, stageP, keepDirectSrc) {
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
/** @param {XacOpts} opts @param {string} entryPath @param {boolean} libOk @param {string} selfDir @param {unknown} runner @param {unknown} preMc @param {unknown} preComp @param {boolean} stageP @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacPrepareBundleSrcEx(opts, entryPath, libOk, selfDir, runner, preMc, preComp, stageP) {
  return xacPrepareBundleSrcOpt(opts, entryPath, libOk, selfDir, runner, preMc, preComp, stageP, null);
}

/**
 * Materialize imports and carry one cache context through both expansion tiers. The bundle record is
 * (vec stage ctx mac-runner entry-text): entry-text is the in-memory entry source the bundle ends with, so
 * `--verify` can tell entry modules from library modules without re-reading the entry file.
 */
// local
/** @param {XacOpts} opts @param {string} entryPath @param {boolean} libOk @param {string} selfDir @param {unknown} runner @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacPrepareBundledFileEx(opts, entryPath, libOk, selfDir, runner) {
  return xacPrepareBundleSrcEx(opts, entryPath, libOk, selfDir, runner, sym("probe"), null, true);
}

/** Return a self-contained entry directly or snapshot resolved imports for source tooling. */
/** @param {XacOpts} opts @param {string} entryPath @param {string} selfDir @caps (!fs !exec !try) @returns {XacTagged<unknown>} */
function xacPrepareBundledFile(opts, entryPath, selfDir) {
  return xacPrepareBundledFileEx(opts, entryPath, null, selfDir, null);
}

/** Release only the staging snapshot, not the cache context or any of its entries. */
/** @param {unknown} bpair @caps (!fs !exec !try) @returns {unknown} */
function xacCleanupBundle(bpair) {
  if (al_truthy(bpair)) {
    return xacCleanupSourceStage(al_at(head(bpair), 0n));
  } else {
    return null;
  }
}

