// [Alien pure view (js) | 139 fns, 0 structs | 34 effectful]
// effects: sys-exec=10, spawn=1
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
function al_vec_get_or(v, i, d) { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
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

/** Parse an ASCII unsigned octal mode string (e.g. "700", "2700", "1777") into an integer, or -1 on invalid input. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function xalParseOctalLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 55n))) {
      return xalParseOctalLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc << 3n)) + al_wrap((c - 48n)))));
    } else {
      return -1n;
    }
  }
}

/** Parse a non-empty octal permission string to an integer, returning -1 if malformed. */
// local
/** @param {string} s @returns {bigint} */
function xalParseOctal(s) {
  if (((al_len(s) === 0n) || (al_len(s) > 6n))) {
    return -1n;
  } else {
    return xalParseOctalLoop(s, 0n, al_len(s), 0n);
  }
}

/** Read the current process's effective UID decimal string from `/proc/self/status`, or nil on non-Linux hosts. */
// local
/** @caps (!fs-ro !try) @returns {unknown} */
function xalReadProcEuid() {
  const r = xaTry(
    (() => {
      return readFile("/proc/self/status");
    })
  );
  if ((!(al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))))) {
    return null;
  } else {
    const txt = al_at(r, 1n);
    const n = al_len(txt);
    const pos = stringFind(txt, "\nUid:\t", 0n);
    if ((pos < 0n)) {
      return null;
    } else {
      const p0 = al_wrap((pos + 6n));
      const t1 = bytesFindByte(txt, p0, 9n);
      if (((t1 < 0n) || (al_wrap((t1 + 1n)) >= n))) {
        return null;
      } else {
        const p1 = al_wrap((t1 + 1n));
        const t2 = bytesFindByte(txt, p1, 9n);
        const euid = ((t2 > p1) ? al_sub(txt, p1, t2) : "");
        if (((al_len(euid) > 0n) && al_truthy(xalAllDigitsSlice(euid, 0n, al_len(euid))))) {
          return euid;
        } else {
          return null;
        }
      }
    }
  }
}

/** Collect all ancestor directories of canonical absolute path `p` up to and including `"/"`. */
// local
/** @param {string} p @param {XalStrlist} acc @returns {XalStrlist} */
function xalAncestorsList(p, acc) {
  if (al_equal(p, "/")) {
    return reverse(cons("/", acc));
  } else {
    const sl = xalRfindByte(p, 47n, al_wrap((al_len(p) - 1n)));
    const par = ((sl <= 0n) ? "/" : al_sub(p, 0n, sl));
    return xalAncestorsList(par, cons(p, acc));
  }
}

/** Join directory `dir` with each child entry name in `names`, returning reversed full paths. */
// local
/** @param {string} dir @param {XalStrlist} names @param {XalStrlist} acc @returns {XalStrlist} */
function xalJoinDirEntries(dir, names, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xalJoinDirEntries(dir, tail(names), cons(xalPathJoin(dir, head(names)), acc));
  }
}

/** Split non-empty `\n`-terminated lines from `/usr/bin/stat` stdout into a list of strings. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrlist} acc @returns {XalStrlist} */
function xalSplitStatLines(s, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const nl = bytesFindByte(s, i, 10n);
    const end = ((nl < 0n) ? n : nl);
    return xalSplitStatLines(s, ((nl < 0n) ? n : al_wrap((nl + 1n))), n, cons(al_sub(s, i, end), acc));
  }
}

/** Take up to `k` elements from `xs`, returning `(cons taken-rev rest)`. */
// local
/** @param {XalStrlist} xs @param {bigint} k @param {XalStrlist} acc @returns {[XalStrlist, XalStrlist]} */
function xalTakeBatch(xs, k, acc) {
  if (((xs === null) || (k <= 0n))) {
    return cons(reverse(acc), xs);
  } else {
    return xalTakeBatch(tail(xs), al_wrap((k - 1n)), cons(head(xs), acc));
  }
}

/** Run `/usr/bin/stat -c '%u|%a|%h|%d:%i:%s:%y:%z:%f|%F' -- ...` directly (no shell) in 1000-path chunks. */
// local
/** @param {XalStrlist} paths @param {XalStrlist} accRev @caps (!fs-ro !exec !try) @returns {unknown} */
function xalStatLinuxBatched(paths, accRev) {
  if ((paths === null)) {
    return reverse(accRev);
  } else {
    const sp = xalTakeBatch(paths, 1000n, null);
    const batch = head(sp);
    const ex = sysExec(
      cons("/usr/bin/stat", cons("-c", cons("%u|%a|%h|%d:%i:%s:%y:%z:%f|%F", cons("--", batch)))),
      ""
    );
    if ((!(head(ex) === 0n))) {
      return null;
    } else {
      const out = head(tail(ex));
      const lines = xalSplitStatLines(out, 0n, al_len(out), null);
      if ((!(xalListLen(lines) === xalListLen(batch)))) {
        return null;
      } else {
        return xalStatLinuxBatched(tail(sp), xalRevAppend(lines, accRev));
      }
    }
  }
}

/** Parse one `%u|%a|%h|%d:%i:%s:%y:%z:%f|%F` stat line into `#(uid mode-str mode-oct nlink sfp ftype)` or nil. */
// local
/** @param {string} ln @returns {unknown} */
function xalParsePfStat(ln) {
  const n = al_len(ln);
  const p1 = bytesFindByte(ln, 0n, 124n);
  const p2 = ((p1 > 0n) ? bytesFindByte(ln, al_wrap((p1 + 1n)), 124n) : -1n);
  const p3 = ((p2 > p1) ? bytesFindByte(ln, al_wrap((p2 + 1n)), 124n) : -1n);
  const p4 = ((p3 > p2) ? bytesFindByte(ln, al_wrap((p3 + 1n)), 124n) : -1n);
  if (((p4 < 0n) || (al_wrap((p4 + 1n)) >= n))) {
    return null;
  } else {
    const ms = al_sub(ln, al_wrap((p1 + 1n)), p2);
    const mo = xalParseOctal(ms);
    if ((mo < 0n)) {
      return null;
    } else {
      return [
        al_sub(ln, 0n, p1),
        ms,
        mo,
        al_sub(ln, al_wrap((p2 + 1n)), p3),
        al_sub(ln, al_wrap((p3 + 1n)), p4),
        al_sub(ln, al_wrap((p4 + 1n)), n)
      ];
    }
  }
}

/** True when stat `%F` describes a regular file (empty or non-empty). */
// local
/** @param {string} ft @returns {boolean} */
function xalPfRegFtypeP(ft) {
  return (al_equal(ft, "regular file") || al_equal(ft, "regular empty file"));
}

/** Validate `cnt` ancestor stat lines for ownership (`me` or root) and safe permissions; returns `'ok`, `bad-sym`, or `'fallback` (for UPG pgsafe). */
// local
/** @param {XalStrlist} lines @param {bigint} cnt @param {string} me @param {string} badSym @returns {[string, XalStrlist]} */
function xalPfCheckAncs(lines, cnt, me, badSym) {
  if ((cnt <= 0n)) {
    return cons(sym("ok"), lines);
  } else if ((lines === null)) {
    return cons(sym("fallback"), null);
  } else {
    const rec = xalParsePfStat(head(lines));
    if ((rec === null)) {
      return cons(sym("fallback"), null);
    } else if (((!(al_equal(al_at(rec, 5n), "directory"))) ||
      ((!(al_equal(al_at(rec, 0n), me))) && (!(al_equal(al_at(rec, 0n), "0")))))) {
      return cons(badSym, null);
    } else if ((((al_at(rec, 2n) & 18n) === 0n) || (!((al_at(rec, 2n) & 512n) === 0n)))) {
      return xalPfCheckAncs(tail(lines), al_wrap((cnt - 1n)), me, badSym);
    } else {
      return cons(sym("fallback"), null);
    }
  }
}

/** Validate all remaining cache-entry stat lines (regular file, owned by `me`, non-group/world-writable, nlink == 1). */
// local
/** @param {XalStrlist} lines @param {string} me @returns {string} */
function xalPfCheckEntries(lines, me) {
  if ((lines === null)) {
    return sym("ok");
  } else {
    const rec = xalParsePfStat(head(lines));
    if ((rec === null)) {
      return sym("fallback");
    } else if ((al_equal(al_at(rec, 0n), me) &&
      ((al_at(rec, 2n) & 18n) === 0n) &&
      al_equal(al_at(rec, 3n), "1") &&
      al_truthy(xalPfRegFtypeP(al_at(rec, 5n))))) {
      return xalPfCheckEntries(tail(lines), me);
    } else {
      return sym("bad-cache");
    }
  }
}

/** Validate parsed stat lines for the zero-shell Linux preflight and return `(values status cdir kf sec sinfo comp-sfp)`. */
// local
/** @param {string} cdirR @param {string} kfR @param {string} odR @param {string} me @param {boolean} hasC @param {bigint} nc @param {bigint} nk @param {bigint} no @param {XalStrlist} lines @caps (!fs-ro !exec !try) */
function xalPreflightLinuxVerify(cdirR, kfR, odR, me, hasC, nc, nk, no, lines) {
  const rCd = xalParsePfStat(nth(0n, lines));
  const rKd = xalParsePfStat(nth(1n, lines));
  const rKf = xalParsePfStat(nth(2n, lines));
  const rOd = xalParsePfStat(nth(3n, lines));
  const rem0 = tail(tail(tail(tail(lines))));
  const rCp = (al_truthy(hasC) ? xalParsePfStat(head(rem0)) : null);
  const rem1 = (al_truthy(hasC) ? tail(rem0) : rem0);
  if (((rCd === null) || (rKd === null) || (rKf === null) || (rOd === null))) {
    return [sym("fallback"), null, null, null, null, null];
  } else if ((!(al_equal(al_at(rCd, 5n), "directory") &&
    al_equal(al_at(rCd, 0n), me) &&
    (al_equal(al_at(rCd, 1n), "700") || al_equal(al_at(rCd, 1n), "2700"))))) {
    return [sym("bad-cache"), null, null, null, null, null];
  } else if ((!(al_equal(al_at(rKd, 5n), "directory") &&
    al_equal(al_at(rKd, 0n), me) &&
    ((al_at(rKd, 2n) & 18n) === 0n)))) {
    return [sym("bad-key"), null, null, null, null, null];
  } else if ((!(al_equal(al_at(rKf, 0n), me) &&
    ((al_at(rKf, 2n) & 63n) === 0n) &&
    al_equal(al_at(rKf, 3n), "1") &&
    al_truthy(xalPfRegFtypeP(al_at(rKf, 5n)))))) {
    return [sym("bad-key"), null, null, null, null, null];
  } else if ((!(al_equal(al_at(rOd, 5n), "directory")))) {
    return [sym("bad-out"), null, null, null, null, null];
  } else {
    const ac = xalPfCheckAncs(rem1, nc, me, sym("bad-cache"));
    const ak = (al_eq(head(ac), sym("ok")) ? xalPfCheckAncs(tail(ac), nk, me, sym("bad-key")) : ac);
    const ao = (al_eq(head(ak), sym("ok")) ? xalPfCheckAncs(tail(ak), no, me, sym("bad-out")) : ak);
    const ae = (al_eq(head(ao), sym("ok")) ? xalPfCheckEntries(tail(ao), me) : head(ao));
    if ((!(al_eq(ae, sym("ok"))))) {
      return [ae, null, null, null, null, null];
    } else {
      const rawSec = xalReadInput(kfR);
      const sec = (al_truthy(rawSec) ? xalTrimTrailLf(rawSec, al_len(rawSec)) : null);
      const compSfp = ((al_truthy(rCp) && al_truthy(xalPfRegFtypeP(al_at(rCp, 5n)))) ? al_at(rCp, 4n) : null);
      if (((sec === null) || (al_len(sec) < 32n))) {
        return [sym("bad-key"), null, null, null, null, null];
      } else if ((al_equal(al_at(rOd, 0n), me) && ((al_at(rOd, 2n) & 18n) === 0n))) {
        return [sym("ok"), cdirR, kfR, sec, [sym("priv"), odR, ""], compSfp];
      } else {
        const mk = sysExec(["/usr/bin/mktemp", "-d", "--", (odR + "/.alien-xao.XXXXXXXX")], "");
        if (((head(mk) === 0n) && (al_len(head(tail(mk))) > 1n))) {
          return [sym("ok"), cdirR, kfR, sec, [sym("stage"), xalTrimTrailLf(head(tail(mk)), al_len(head(tail(mk))))], compSfp];
        } else {
          return [sym("bad-out"), null, null, null, null, null];
        }
      }
    }
  }
}

/** Popcount one lowercase/uppercase ASCII hex nibble for `/proc/self/status` `Cpus_allowed:` masks, or -1 if invalid. */
// local
/** @param {bigint} c @returns {bigint} */
function xalHexPopcnt(c) {
  const v = (((c >= 48n) && (c <= 57n)) ? al_wrap((c - 48n)) : (((c >= 97n) && (c <= 102n)) ? al_wrap((c - 87n)) : (((c >= 65n) && (c <= 70n)) ? al_wrap((c - 55n)) : -1n)));
  if ((v < 0n)) {
    return -1n;
  } else {
    return al_wrap((al_wrap(((v & 1n) + ((v >> 1n) & 1n))) + al_wrap((((v >> 2n) & 1n) + ((v >> 3n) & 1n)))));
  }
}

/** Count set bits in the `Cpus_allowed:` hex bitmask slice `txt[i..n)`, returning 0 on unexpected characters. */
// local
/** @param {string} txt @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function xalCountCpusMask(txt, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(txt, i);
    if (((c === 10n) || (c === 13n))) {
      return acc;
    } else if (((c === 44n) || (c === 9n) || (c === 32n))) {
      return xalCountCpusMask(txt, al_wrap((i + 1n)), n, acc);
    } else {
      const pc = xalHexPopcnt(c);
      if ((pc < 0n)) {
        return 0n;
      } else {
        return xalCountCpusMask(txt, al_wrap((i + 1n)), n, al_wrap((acc + pc)));
      }
    }
  }
}

/** True when ASCII byte `c` is space, tab, LF, or CR. */
// local
/** @param {bigint} c @returns {boolean} */
function xalCgWsP(c) {
  return (
    al_bool((c === 32n)) ||
    (al_bool((c === 9n)) || (al_bool((c === 10n)) || al_bool((c === 13n))))
  );
}

/** Advance `i` past ASCII spaces and tabs in `txt[i..n)`. */
// local
/** @param {string} txt @param {bigint} i @param {bigint} n @returns {bigint} */
function xalCgSkipHws(txt, i, n) {
  if (((i < n) && ((al_at(txt, i) === 32n) || (al_at(txt, i) === 9n)))) {
    return xalCgSkipHws(txt, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Advance `i` past ASCII whitespace (space, tab, LF, CR) in `txt[i..n)`. */
// local
/** @param {string} txt @param {bigint} i @param {bigint} n @returns {bigint} */
function xalCgSkipWs(txt, i, n) {
  if (((i < n) && al_truthy(xalCgWsP(al_at(txt, i))))) {
    return xalCgSkipWs(txt, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** True when `txt[i..n)` holds only ASCII whitespace (rejecting malformed trailing tokens). */
// local
/** @param {string} txt @param {bigint} i @param {bigint} n @returns {boolean} */
function xalCgTrailingWsP(txt, i, n) {
  return al_bool((xalCgSkipWs(txt, i, n) >= n));
}

/**
 * Overflow-safe non-negative ASCII integer token parser returning `(cons val end-idx)`.
 * Returns `val >= 0` for exact values <= 10^16, `-2` for valid integers > 10^16 (no 61-bit wrap or BigInt), and `-1` if malformed.
 */
/** @param {string} txt @param {bigint} i @param {bigint} n @param {bigint} acc @param {boolean} seen @param {boolean} ov @returns {[bigint, bigint]} */
function xalParseU60Tok(txt, i, n, acc, seen, ov) {
  if ((i >= n)) {
    return cons((al_truthy(seen) ? (al_truthy(ov) ? -2n : acc) : -1n), i);
  } else {
    const c = al_at(txt, i);
    if (((c >= 48n) && (c <= 57n))) {
      if ((al_truthy(ov) || (acc > 10000000000000000n))) {
        return xalParseU60Tok(txt, al_wrap((i + 1n)), n, acc, true, true);
      } else {
        return xalParseU60Tok(txt, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))), true, null);
      }
    } else if (al_truthy(xalCgWsP(c))) {
      return cons((al_truthy(seen) ? (al_truthy(ov) ? -2n : acc) : -1n), i);
    } else {
      return cons(-1n, i);
    }
  }
}

/**
 * Parse one cgroup memory limit file (`memory.max` or `memory.limit_in_bytes`) as exact bytes (`>= 0`),
 * `-2` for valid overflow/unlimited values (> 10^16 bytes), or `-1` for `max`, empty, or malformed text.
 */
/** @param {string} txt @returns {bigint} */
function xalParseCgMemBytes(txt) {
  const n = al_len(txt);
  const i0 = xalCgSkipWs(txt, 0n, n);
  if ((i0 >= n)) {
    return -1n;
  } else {
    const pr = xalParseU60Tok(txt, i0, n, 0n, null, null);
    const v = head(pr);
    if (((!(v === -1n)) && al_truthy(xalCgTrailingWsP(txt, tail(pr), n)))) {
      return v;
    } else {
      return -1n;
    }
  }
}

/**
 * Parse cgroup v2 `cpu.max` (`"<quota|max> <period>"`) into effective integer CPU count `>= 1`, or `-1` if unlimited/invalid.
 * Clamps zero or fractional (< 1 CPU) quotas to `1` and rejects period `<= 0` without dividing by zero.
 */
/** @param {string} txt @returns {bigint} */
function xalParseCg2CpuMax(txt) {
  const n = al_len(txt);
  const i0 = xalCgSkipWs(txt, 0n, n);
  if ((i0 >= n)) {
    return -1n;
  } else if (((al_wrap((i0 + 3n)) <= n) &&
    al_truthy(stringEqAt(txt, i0, "max")) &&
    ((al_wrap((i0 + 3n)) === n) || al_truthy(xalCgWsP(al_at(txt, al_wrap((i0 + 3n)))))))) {
    return -1n;
  } else {
    const qr = xalParseU60Tok(txt, i0, n, 0n, null, null);
    const qv = head(qr);
    const i1 = tail(qr);
    const i2 = xalCgSkipHws(txt, i1, n);
    if (((qv === -1n) || (i2 === i1) || (i2 >= n))) {
      return -1n;
    } else {
      const pr = xalParseU60Tok(txt, i2, n, 0n, null, null);
      const pv = head(pr);
      if (((pv <= 0n) || (!(al_truthy(xalCgTrailingWsP(txt, tail(pr), n)))))) {
        return -1n;
      } else if ((qv === -2n)) {
        return -1n;
      } else {
        const cpus = al_wrap(al_div(qv, pv));
        if ((cpus < 1n)) {
          return 1n;
        } else {
          return cpus;
        }
      }
    }
  }
}

/**
 * Parse cgroup v1 `cpu.cfs_quota_us` and `cpu.cfs_period_us` texts into effective CPU count `>= 1`, or `-1` if unlimited/invalid.
 * Treats negative quotas (e.g. `-1`) and huge overflows as unlimited, clamps `0`/fractional quotas to `1`, and guards `period <= 0`.
 */
/** @param {string} qtxt @param {string} ptxt @returns {bigint} */
function xalParseCg1CpuQuota(qtxt, ptxt) {
  const qn = al_len(qtxt);
  const qi = xalCgSkipWs(qtxt, 0n, qn);
  const pn = al_len(ptxt);
  const pi = xalCgSkipWs(ptxt, 0n, pn);
  if (((qi >= qn) || (pi >= pn))) {
    return -1n;
  } else if ((al_at(qtxt, qi) === 45n)) {
    return -1n;
  } else {
    const qr = xalParseU60Tok(qtxt, qi, qn, 0n, null, null);
    const qv = head(qr);
    const pr = xalParseU60Tok(ptxt, pi, pn, 0n, null, null);
    const pv = head(pr);
    if (((qv === -1n) || (qv === -2n) || (!(al_truthy(xalCgTrailingWsP(qtxt, tail(qr), qn)))))) {
      return -1n;
    } else if (((pv <= 0n) || (!(al_truthy(xalCgTrailingWsP(ptxt, tail(pr), pn)))))) {
      return -1n;
    } else {
      const cpus = al_wrap(al_div(qv, pv));
      if ((cpus < 1n)) {
        return 1n;
      } else {
        return cpus;
      }
    }
  }
}

/** Trim trailing CR and `/` bytes from a cgroup relative path slice. */
// local
/** @param {string} s @param {bigint} e @returns {bigint} */
function xalCgTrimEnd(s, e) {
  if (((e > 0n) && ((al_at(s, al_wrap((e - 1n))) === 13n) || (al_at(s, al_wrap((e - 1n))) === 47n)))) {
    return xalCgTrimEnd(s, al_wrap((e - 1n)));
  } else {
    return e;
  }
}

/** Sanitize a relative cgroup path from `/proc/self/cgroup` into `""` (root) or `"/..."`, returning nil on traversal/NUL. */
/** @param {string} raw @returns {(string | null)} */
function xalCgSanitizePath(raw) {
  const e = xalCgTrimEnd(raw, al_len(raw));
  const p = al_sub(raw, 0n, e);
  if ((e === 0n)) {
    return "";
  } else if ((!(al_at(p, 0n) === 47n))) {
    return null;
  } else if ((bytesFindByte(p, 0n, 0n) >= 0n)) {
    return null;
  } else if ((al_equal(p, "/..") ||
    (stringFind(p, "/../", 0n) >= 0n) ||
    ((e >= 3n) && al_truthy(stringEqAt(p, al_wrap((e - 3n)), "/.."))))) {
    return null;
  } else {
    return p;
  }
}

/** True when comma-separated cgroup v1 controller list `ctrls[i..n)` contains an exact match for `want`. */
// local
/** @param {string} ctrls @param {bigint} i @param {bigint} n @param {string} want @returns {boolean} */
function xalCgCtrlHasP(ctrls, i, n, want) {
  if ((i >= n)) {
    return null;
  } else {
    const cm = bytesFindByte(ctrls, i, 44n);
    const end = ((cm < 0n) ? n : cm);
    if (((al_wrap((end - i)) === al_len(want)) && al_truthy(stringEqAt(ctrls, i, want)))) {
      return true;
    } else if ((cm < 0n)) {
      return null;
    } else {
      return xalCgCtrlHasP(ctrls, al_wrap((cm + 1n)), n, want);
    }
  }
}

/** Extract the sanitized cgroup v2 (`0::`) relative path from `/proc/self/cgroup` text, or nil if absent/invalid. */
/** @param {string} txt @returns {(string | null)} */
function xalCgFindV2Path(txt) {
  const pos = (
    al_truthy(stringEqAt(txt, 0n, "0::"))
      ? 0n
      : (() => {
        const p = stringFind(txt, "\n0::", 0n);
        if ((p < 0n)) {
          return -1n;
        } else {
          return al_wrap((p + 1n));
        }
      })()
  );
  if ((pos < 0n)) {
    return null;
  } else {
    const st = al_wrap((pos + 3n));
    const nl = bytesFindByte(txt, st, 10n);
    return xalCgSanitizePath(al_sub(txt, st, ((nl < 0n) ? al_len(txt) : nl)));
  }
}

/** Scan `/proc/self/cgroup` lines `i..n` for a cgroup v1 hierarchy line naming controller `ctrl`, returning its sanitized path or nil. */
/** @param {string} txt @param {bigint} i @param {bigint} n @param {string} ctrl @returns {(string | null)} */
function xalCgFindV1PathLoop(txt, i, n, ctrl) {
  if ((i >= n)) {
    return null;
  } else {
    const nl = bytesFindByte(txt, i, 10n);
    const le = ((nl < 0n) ? n : nl);
    const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
    const c1 = bytesFindByte(txt, i, 58n);
    const c2 = (((c1 > i) && (c1 < le)) ? bytesFindByte(txt, al_wrap((c1 + 1n)), 58n) : -1n);
    if (((c2 > c1) &&
      (c2 < le) &&
      (!((al_wrap((c1 - i)) === 1n) && (al_at(txt, i) === 48n))) &&
      al_truthy(xalCgCtrlHasP(txt, al_wrap((c1 + 1n)), c2, ctrl)))) {
      return xalCgSanitizePath(al_sub(txt, al_wrap((c2 + 1n)), le));
    } else {
      return xalCgFindV1PathLoop(txt, nxt, n, ctrl);
    }
  }
}

/** Extract the sanitized cgroup v1 relative path for controller `ctrl` from `/proc/self/cgroup` text, or nil if absent. */
/** @param {string} txt @param {string} ctrl @returns {(string | null)} */
function xalCgFindV1Path(txt, ctrl) {
  return xalCgFindV1PathLoop(txt, 0n, al_len(txt), ctrl);
}

/** Read one cgroup memory limit file as exact bytes (`>= 0`), or `-1` for `max`, overflow (> 10^16 B), missing, or bad text. */
// local
/** @param {string} path @caps (!fs-ro !try) @returns {bigint} */
function xalCgReadMemLimit(path) {
  const r = xaTry(
    (() => {
      return readFile(path);
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n)))) {
    const v = xalParseCgMemBytes(al_at(r, 1n));
    if ((v >= 0n)) {
      return v;
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/** Drop the last `/` component of cgroup path `cg`, reaching "" at the root. */
// local
/** @param {string} cg @returns {string} */
function xalCgParent(cg) {
  const sl = xalXifLastSlash(cg, 0n, al_len(cg), -1n);
  if ((sl <= 0n)) {
    return "";
  } else {
    return al_sub(cg, 0n, sl);
  }
}

/** Smallest finite cgroup memory limit (`base + cg + "/" + fname`) from `cg` up to root, or `-1`. */
// local
/** @param {string} base @param {string} cg @param {string} fname @param {bigint} best @caps (!fs-ro !try) @returns {bigint} */
function xalCgMemWalk(base, cg, fname, best) {
  const v = xalCgReadMemLimit((base + cg + "/" + fname));
  const nb = (((v >= 0n) && ((best < 0n) || (v < best))) ? v : best);
  if (al_equal(cg, "")) {
    return nb;
  } else {
    return xalCgMemWalk(base, xalCgParent(cg), fname, nb);
  }
}

/** Smallest finite cgroup v2 `cpu.max` CPU count (`>= 1`) from `cg` up to root, or `-1`. */
// local
/** @param {string} cg @param {bigint} best @caps (!fs-ro !try) @returns {bigint} */
function xalCg2CpuWalk(cg, best) {
  const r = xaTry(
    (() => {
      return readFile(("/sys/fs/cgroup" + cg + "/cpu.max"));
    })
  );
  const v = (
    (al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n)))
      ? xalParseCg2CpuMax(al_at(r, 1n))
      : -1n
  );
  const nb = (((v >= 1n) && ((best < 1n) || (v < best))) ? v : best);
  if (al_equal(cg, "")) {
    return nb;
  } else {
    return xalCg2CpuWalk(xalCgParent(cg), nb);
  }
}

/** Smallest finite cgroup v1 `cpu.cfs_quota_us` / `cpu.cfs_period_us` CPU count (`>= 1`) from `cg` up to root, or `-1`. */
// local
/** @param {string} base @param {string} cg @param {bigint} best @caps (!fs-ro !try) @returns {bigint} */
function xalCg1CpuWalk(base, cg, best) {
  const rq = xaTry(
    (() => {
      return readFile((base + cg + "/cpu.cfs_quota_us"));
    })
  );
  const rp = (
    (al_eq(al_at(rq, 0n), sym("ok")) && stringp(al_at(rq, 1n)))
      ? xaTry(
        (() => {
          return readFile((base + cg + "/cpu.cfs_period_us"));
        })
      )
      : [sym("err"), ""]
  );
  const v = (
    (al_eq(al_at(rq, 0n), sym("ok")) &&
      stringp(al_at(rq, 1n)) &&
      al_eq(al_at(rp, 0n), sym("ok")) &&
      stringp(al_at(rp, 1n)))
      ? xalParseCg1CpuQuota(al_at(rq, 1n), al_at(rp, 1n))
      : -1n
  );
  const nb = (((v >= 1n) && ((best < 1n) || (v < best))) ? v : best);
  if (al_equal(cg, "")) {
    return nb;
  } else {
    return xalCg1CpuWalk(base, xalCgParent(cg), nb);
  }
}

/** Effective `(cons mem-kb cpu-quota)` from cgroup v2 (`memory.max`, `cpu.max`) with cgroup v1 fallback, or `(-1 . -1)`. */
// local
/** @caps (!fs-ro !try) @returns {[bigint, bigint]} */
function xalCgLimits() {
  const r = xaTry(
    (() => {
      return readFile("/proc/self/cgroup");
    })
  );
  if ((!(al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))))) {
    return cons(-1n, -1n);
  } else {
    const txt = al_at(r, 1n);
    const v2 = xalCgFindV2Path(txt);
    const m2 = ((v2 === null) ? -1n : xalCgMemWalk("/sys/fs/cgroup", v2, "memory.max", -1n));
    const c2 = ((v2 === null) ? -1n : xalCg2CpuWalk(v2, -1n));
    const m1 = (
      (m2 >= 0n)
        ? m2
        : (() => {
          const mp = xalCgFindV1Path(txt, "memory");
          if ((mp === null)) {
            return -1n;
          } else {
            return xalCgMemWalk("/sys/fs/cgroup/memory", mp, "memory.limit_in_bytes", -1n);
          }
        })()
    );
    const c1 = (
      (c2 >= 1n)
        ? c2
        : (() => {
          const cp = xalCgFindV1Path(txt, "cpu");
          if ((cp === null)) {
            return -1n;
          } else {
            const q0 = xalCg1CpuWalk("/sys/fs/cgroup/cpu", cp, -1n);
            if ((q0 >= 1n)) {
              return q0;
            } else {
              return xalCg1CpuWalk("/sys/fs/cgroup/cpu,cpuacct", cp, -1n);
            }
          }
        })()
    );
    return cons(((m1 < 0n) ? -1n : al_wrap(al_div(m1, 1024n))), c1);
  }
}

/** Return the byte offset right after line-anchored `key` in `txt` (at offset 0 or after `\n`), or `-1`. */
// local
/** @param {string} txt @param {string} key @returns {bigint} */
function xalFindLineValPos(txt, key) {
  if (al_truthy(stringEqAt(txt, 0n, key))) {
    return al_len(key);
  } else {
    const p = stringFind(txt, ("\n" + key), 0n);
    if ((p < 0n)) {
      return -1n;
    } else {
      return al_wrap((al_wrap((p + 1n)) + al_len(key)));
    }
  }
}

/**
 * Pure worker-count computation combining CPU affinity (`ncpu`), host `MemAvailable:` KiB (`avail-kb`, `-2` = >10^16, `-1` = unknown),
 * cgroup memory KiB (`cg-mem-kb`, `-1` = none), and cgroup CPU quota (`cg-cpu`, `-1` = none); always returns `1..12`.
 */
/** @param {bigint} ncpu @param {bigint} availKb @param {bigint} cgMemKb @param {bigint} cgCpu @returns {bigint} */
function xalComputeDefaultWorkers(ncpu, availKb, cgMemKb, cgCpu) {
  const effMem = ((cgMemKb >= 0n) ? (((availKb === -1n) || (availKb === -2n) || (cgMemKb < availKb)) ? cgMemKb : availKb) : availKb);
  const cap = (((effMem === -2n) || (effMem >= 16777216n)) ? 12n : 4n);
  const baseCpu = ((ncpu <= 0n) ? 4n : ncpu);
  const effCpu = (((cgCpu >= 1n) && (cgCpu < baseCpu)) ? cgCpu : baseCpu);
  const res = ((effCpu > cap) ? cap : effCpu);
  if ((res < 1n)) {
    return 1n;
  } else {
    return res;
  }
}

/**
 * Auto-scale default `--workers 0` from `/proc/self/status` `Cpus_allowed:`, `/proc/meminfo` `MemAvailable:`,
 * and cgroup v2/v1 CPU & memory limits; always clamped to `1..12` (or `1..4` under < 16 GiB).
 */
/** @caps (!fs-ro !try) @returns {bigint} */
function xalDefaultWorkers() {
  const rs = xaTry(
    (() => {
      return readFile("/proc/self/status");
    })
  );
  const ncpu = (
    (al_eq(al_at(rs, 0n), sym("ok")) && stringp(al_at(rs, 1n)))
      ? (() => {
        const txt = al_at(rs, 1n);
        const pos = xalFindLineValPos(txt, "Cpus_allowed:");
        if ((pos < 0n)) {
          return 0n;
        } else {
          return xalCountCpusMask(txt, pos, al_len(txt), 0n);
        }
      })()
      : 0n
  );
  const rm = xaTry(
    (() => {
      return readFile("/proc/meminfo");
    })
  );
  const avail = (
    (al_eq(al_at(rm, 0n), sym("ok")) && stringp(al_at(rm, 1n)))
      ? (() => {
        const txt = al_at(rm, 1n);
        const pos = xalFindLineValPos(txt, "MemAvailable:");
        if ((pos < 0n)) {
          return -1n;
        } else {
          const st = xalCgSkipHws(txt, pos, al_len(txt));
          return head(xalParseU60Tok(txt, st, al_len(txt), 0n, null, null));
        }
      })()
      : -1n
  );
  const cg = xalCgLimits();
  return xalComputeDefaultWorkers(ncpu, avail, head(cg), tail(cg));
}

/** Deduplicate path list `xs` preserving first-seen order so `/usr/bin/stat` never stats shared ancestors repeatedly. */
// local
/** @param {XalStrlist} xs @param {XalStrset} seen @param {XalStrlist} acc @returns {XalStrlist} */
function xalDedupPaths(xs, seen, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const p = head(xs);
    if (seen.has(p)) {
      return xalDedupPaths(tail(xs), seen, acc);
    } else {
      return xalDedupPaths(tail(xs), mapPut(seen, p, true), cons(p, acc));
    }
  }
}

/** Zip unique paths `ps` with their `/usr/bin/stat` output lines `ls` into a path -> line map. */
// local
/** @param {XalStrlist} ps @param {XalStrlist} ls @param {ReadonlyMap<string, string>} acc @returns {ReadonlyMap<string, string>} */
function xalZipStatMap(ps, ls, acc) {
  if (((ps === null) || (ls === null))) {
    return acc;
  } else {
    return xalZipStatMap(tail(ps), tail(ls), mapPut(acc, head(ps), head(ls)));
  }
}

/** Reconstruct stat lines in exact `all-p` order from deduplicated map `smap` (nil if any lookup fails). */
// local
/** @param {XalStrlist} ps @param {ReadonlyMap<string, string>} smap @param {XalStrlist} acc @returns {unknown} */
function xalExpandStatLines(ps, smap, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const ln = (smap.get(head(ps)) ?? null);
    if ((ln === null)) {
      return null;
    } else {
      return xalExpandStatLines(tail(ps), smap, cons(ln, acc));
    }
  }
}

/**
 * Zero-shell Linux fast-path preflight using one direct deduplicated `/usr/bin/stat` call (plus optional direct `mktemp -d` if `odir` is shared).
 * Returns `(values status private-dir key-path secret stage-info comp-sfp)`.
 */
// local
/** @param {string} cdirClean @param {string} cdirR @param {string} rawKd @param {string} kdirR @param {string} kfR @param {string} odR @param {unknown} compR @param {string} me @caps (!fs-ro !exec !try) */
function xalPreflightLinuxFast(cdirClean, cdirR, rawKd, kdirR, kfR, odR, compR, me) {
  const rd = xaTry(
    (() => {
      return sysReaddir(cdirR);
    })
  );
  const badPfx = (
    (al_bool((!(al_equal(cdirR, cdirClean)))) && al_bool((!(xalPathSymlinkHit(cdirR) === null)))) ||
    (
      al_bool((!(xalPathSymlinkHit(rawKd) === null))) ||
      (al_bool((!(al_equal(kdirR, rawKd)))) && al_bool((!(xalPathSymlinkHit(kdirR) === null))))
    )
  );
  if ((al_truthy(badPfx) || (!(al_eq(al_at(rd, 0n), sym("ok")))))) {
    return [sym("fallback"), null, null, null, null, null];
  } else {
    const ents = al_at(rd, 1n);
    const [needTmp, needOld] = xalScanReapNeedsLoop(ents, null, null);
    if ((al_truthy(needTmp) || al_truthy(needOld))) {
      return [sym("fallback"), null, null, null, null, null];
    } else {
      const ancC = xalAncestorsList(cdirR, null);
      const ancK = xalAncestorsList(kdirR, null);
      const ancO = xalAncestorsList(odR, null);
      const epaths = xalJoinDirEntries(cdirR, ents, null);
      const hasC = (stringp(compR) && al_bool((al_len(compR) > 0n)));
      const core = (al_truthy(hasC) ? [cdirR, kdirR, kfR, odR, compR] : [cdirR, kdirR, kfR, odR]);
      const allP = append(core, append(ancC, append(ancK, append(ancO, epaths))));
      const uniqP = xalDedupPaths(allP, new Map(), null);
      const ulines = xalStatLinuxBatched(uniqP, null);
      const lines = (
        (ulines === null)
          ? null
          : xalExpandStatLines(allP, xalZipStatMap(uniqP, ulines, new Map()), null)
      );
      if ((lines === null)) {
        return [sym("fallback"), null, null, null, null, null];
      } else {
        return xalPreflightLinuxVerify(cdirR, kfR, odR, me, hasC, xalListLen(ancC), xalListLen(ancK), xalListLen(ancO), lines);
      }
    }
  }
}

/**
 * Combined fast-path preflight verifying cache-dir, key-file, cache entries, out-dir ancestors, and optional compiler stat fp.
 * Uses direct zero-shell `/usr/bin/stat` on Linux and falls back to the portable POSIX shell script on macOS/reap/UPG cases.
 */
// local
/** @caps (!fs-ro !exec !try) */
function xalPreflightBuildEx(cacheDir, outElf, compR) {
  if (((cacheDir === null) ||
    (al_len(cacheDir) === 0n) ||
    al_truthy(xalHasBadCtrlP(cacheDir)) ||
    (!(xalPathSymlinkHit(cacheDir) === null)))) {
    return [sym("bad-cache"), null, null, null, null, null];
  } else {
    const envBuf = xalReadProcEnv();
    const cdirClean = xalStripTrailSlashes(cacheDir);
    const cdirLst = xalLstatOrErr(cdirClean);
    if ((envBuf === null)) {
      return [sym("fallback"), null, null, null, null, null];
    } else if ((al_eq(cdirLst, sym("err")) || (al_truthy(cdirLst) && ((nth(2n, cdirLst) & 61440n) === 40960n)))) {
      return [sym("bad-cache"), null, null, null, null, null];
    } else {
      const [rawKf, _expKf] = xalDefaultKeyFromEnv(envBuf);
      const rawKd = (
        (al_truthy(rawKf) && (al_len(rawKf) > 1n) && (al_at(rawKf, 0n) === 47n))
          ? xalStripTrailSlashes(xalPathDirname(rawKf))
          : null
      );
      const rawOd = xalPathDirname(outElf);
      const cdirR = ((al_truthy(cdirLst) && al_truthy(nth(3n, cdirLst))) ? xalRealpathMissing(cdirClean) : null);
      const kdLst = (al_truthy(rawKd) ? xalLstatQuiet(rawKd) : null);
      const kdSym = (al_truthy(kdLst) ? al_bool(((nth(2n, kdLst) & 61440n) === 40960n)) : null);
      const kdirR = (
        (al_truthy(kdLst) && al_truthy(nth(3n, kdLst)) && (!al_truthy(kdSym)))
          ? xalRealpathMissing(rawKd)
          : null
      );
      const kfR = (al_truthy(kdirR) ? xalPathJoin(kdirR, xalPathBasename(rawKf)) : null);
      const kfLst = (al_truthy(kfR) ? xalLstatQuiet(kfR) : null);
      const odR = xalRealpathMissing(rawOd);
      const odSt = (al_truthy(odR) ? xalStatQuiet(odR) : null);
      if (al_truthy(kdSym)) {
        return [sym("bad-key"), null, null, null, null, null];
      } else if (((cdirR === null) ||
        (kdirR === null) ||
        (kfR === null) ||
        (kfLst === null) ||
        (!((nth(2n, kfLst) & 61440n) === 32768n)) ||
        (odR === null) ||
        (odSt === null) ||
        (!(al_truthy(nth(3n, odSt)))))) {
        return [sym("fallback"), null, null, null, null, null];
      } else {
        const me = xalReadProcEuid();
        if (stringp(me)) {
          const [lst, ldir, lkp, lsec, lsinfo, lcfp] = xalPreflightLinuxFast(cdirClean, cdirR, rawKd, kdirR, kfR, odR, compR, me);
          if ((!(al_eq(lst, sym("fallback"))))) {
            return [lst, ldir, lkp, lsec, lsinfo, lcfp];
          } else {
            return xalPreflightBuildSh(cdirClean, cdirR, rawKd, kdirR, kfR, odR);
          }
        } else {
          return xalPreflightBuildSh(cdirClean, cdirR, rawKd, kdirR, kfR, odR);
        }
      }
    }
  }
}

/** Single-shell portable preflight fallback (used on macOS/BSD, UPG ancestors, reaping, or concurrent stat races). */
// local
/** @param {string} cdirClean @param {string} cdirR @param {string} rawKd @param {string} kdirR @param {string} kfR @param {string} odR @caps (!fs-ro !exec !try) */
function xalPreflightBuildSh(cdirClean, cdirR, rawKd, kdirR, kfR, odR) {
  const [needTmp, needOld] = xalCacheReapNeeds(cdirR);
  const script = ("set -eu; umask 077; LC_ALL=C; export LC_ALL; " + "rc=$1; cdir=$2; rkd=$3; kdir=$4; kf=$5; odir=$6; " + xalBsdHostScript() + xalChkPfxScript() + xalShMeScript() + xalPgsafeDefsScript() + "chk_pfx \"$rc\" && { [ \"$rc\" = \"$cdir\" ] || chk_pfx \"$cdir\"; } || exit 11; " + "[ ! -L \"$rc\" ] && [ -d \"$cdir\" ] && [ ! -L \"$cdir\" ] || exit 11; " + "[ ! -L \"$rkd\" ] && [ -d \"$kdir\" ] && [ ! -L \"$kdir\" ] && [ -f \"$kf\" ] && [ ! -L \"$kf\" ] || exit 12; " + "[ -d \"$odir\" ] && [ ! -L \"$odir\" ] || exit 10; " + "set -- \"$cdir\" \"$kdir\" \"$kf\" \"$odir\"; " + "_n_c=0; _p=$cdir; while :; do set -- \"$@\" \"$_p\"; _n_c=$((_n_c+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " + "_n_k=0; _p=$kdir; while :; do set -- \"$@\" \"$_p\"; _n_k=$((_n_k+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " + "_n_o=0; _p=$odir; while :; do set -- \"$@\" \"$_p\"; _n_o=$((_n_o+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " + "_n_e=0; _over=0; " + "for _e in \"$cdir\"/* \"$cdir\"/.[!.]* \"$cdir\"/..?*; do " + "case \"${_e##*/}\" in '*'|'.[!.]*'|'..?*') [ -e \"$_e\" ] || [ -L \"$_e\" ] || continue;; esac; " + "_n_e=$((_n_e+1)); if [ \"$_n_e\" -gt 200 ]; then _over=1; break; fi; " + "set -- \"$@\" \"$_e\"; done; " + "if [ \"$_over\" -eq 1 ]; then exit 10; fi; " + "_st=$(/usr/bin/stat -c '%u %a %h %F' -- \"$@\" 2>/dev/null) || exit 10; " + "_nl=$(printf '\\n_'); _nl=${_nl%_}; " + "_k=0; _e1=$((4+_n_c)); _e2=$((_e1+_n_k)); _e3=$((_e2+_n_o)); _ou=; _oa=; " + "chk_anc() { [ \"$_f\" = directory ] || exit $2; " + "[ \"$_u\" = \"$me\" ] || [ \"$_u\" = 0 ] || exit $2; " + "[ $((0$_a & 022)) -eq 0 ] || [ $((0$_a & 01000)) -ne 0 ] || pgsafe \"$1\" \"$_a\" || exit $2; }; " + "set -f; IFS=$_nl; for _ln in $_st; do _k=$((_k+1)); [ $# -gt 0 ] || exit 10; " + "_u=${_ln%% *}; _r=${_ln#* }; _a=${_r%% *}; _r=${_r#* }; _h=${_r%% *}; _f=${_r#* }; " + "if [ \"$_k\" -eq 1 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && { [ \"$_a\" = 700 ] || [ \"$_a\" = 2700 ]; } || exit 11; " + "elif [ \"$_k\" -eq 2 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] || exit 12; " + "elif [ \"$_k\" -eq 3 ]; then [ \"$_u\" = \"$me\" ] && [ $((0$_a & 077)) -eq 0 ] && [ \"$_h\" = 1 ] && " + "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 12; " + "elif [ \"$_k\" -eq 4 ]; then [ \"$_f\" = directory ] || exit 13; _ou=$_u; _oa=$_a; " + "elif [ \"$_k\" -le \"$_e1\" ]; then chk_anc \"$1\" 11; " + "elif [ \"$_k\" -le \"$_e2\" ]; then chk_anc \"$1\" 12; " + "elif [ \"$_k\" -le \"$_e3\" ]; then chk_anc \"$1\" 13; " + "else [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] && [ \"$_h\" = 1 ] && " + "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 11; fi; " + "shift; done; unset IFS; set +f; " + "[ \"$_k\" -eq $((_e3+_n_e)) ] && [ $# -eq 0 ] || exit 10; " + "directory=$cdir; " + (al_truthy(needTmp) ? xalReapStaleTmpsScript() : "") + (al_truthy(needOld) ? xalReapOldFormatScript() : "") + "if [ \"$_ou\" = \"$me\" ] && [ $((0$_oa & 022)) -eq 0 ]; then " + "printf 'P%s' \"$odir\"; " + "else _sd=$(/usr/bin/mktemp -d -- \"$odir/.alien-xao.XXXXXXXX\") || exit 13; printf 'S%s' \"$_sd\"; fi");
  const res = sysExec(["/bin/sh", "-c", script, "_", cdirClean, cdirR, rawKd, kdirR, kfR, odR], "");
  const rc = head(res);
  const out = head(tail(res));
  if ((rc === 11n)) {
    return [sym("bad-cache"), null, null, null, null, null];
  } else if ((rc === 12n)) {
    return [sym("bad-key"), null, null, null, null, null];
  } else if ((rc === 13n)) {
    return [sym("bad-out"), null, null, null, null, null];
  } else if (((!(rc === 0n)) || (al_len(out) < 2n))) {
    return [sym("fallback"), null, null, null, null, null];
  } else {
    const rawSec = xalReadInput(kfR);
    const sec = (al_truthy(rawSec) ? xalTrimTrailLf(rawSec, al_len(rawSec)) : null);
    const tag = al_at(out, 0n);
    const spath = al_sub(out, 1n, al_len(out));
    const sinfo = ((tag === 80n) ? [sym("priv"), spath, ""] : [sym("stage"), spath]);
    if (((sec === null) || (al_len(sec) < 32n))) {
      xalCleanupStageInfo(sinfo);
      return [sym("bad-key"), null, null, null, null, null];
    } else {
      return [sym("ok"), cdirR, kfR, sec, sinfo, null];
    }
  }
}

/**
 * Single-shell/native combined fast-path preflight verifying cache-dir, key-file, cache entries, and out-dir ancestors.
 * Returns (values status private-dir key-path secret stage-info) where status is 'ok, 'fallback, 'bad-cache, 'bad-key, or 'bad-out.
 */
/** @caps (!fs-ro !exec !try) */
function xalPreflightBuild(cacheDir, outElf) {
  const [st, dir, kp, sec, sinfo, _cfp] = xalPreflightBuildEx(cacheDir, outElf, null);
  return [st, dir, kp, sec, sinfo];
}

/**
 * Diagnose a --cache-dir that exists but cannot be searched, or that sits below a directory that cannot be searched,
 * returning a clear error string (nil when the directory is accessible or does not exist yet).
 */
/** @param {string} cacheDir @caps (!fs-ro !try) */
function xalCacheDirAccessErr(cacheDir) {
  const c = xalStripTrailSlashes(cacheDir);
  const st = xalLstatOrErr(c);
  if (al_eq(st, sym("err"))) {
    return ("Cannot access XAO cache directory (permission denied or not a directory): " + cacheDir);
  } else if ((al_truthy(st) &&
    al_truthy(nth(3n, st)) &&
    al_eq(xalLstatOrErr(xalPathJoin(c, ".")), sym("err")))) {
    return ("Cannot access XAO cache directory (permission denied): " + cacheDir);
  } else {
    return null;
  }
}

/** Encode typechecking, verification, float contraction, `-O2`, `--acr`/`--acr-coop`, and AArch64 LSE into the cache key. */
/** @param {string} tcMode @param {boolean} verifyIr @param {string} fpc @param {boolean} o2 @param {string} acrMode @param {string} a64Lse @returns {string} */
function xalCompilerBuildModeEx(tcMode, verifyIr, fpc, o2, acrMode, a64Lse) {
  const m0 = xalCompilerBuildMode(tcMode, verifyIr, fpc);
  const m1 = (al_truthy(o2) ? (m0 + "+O2") : m0);
  const m2 = (al_equal(acrMode, "acr") ? (m1 + "+acr") : (al_equal(acrMode, "acr-coop") ? (m1 + "+acr-coop") : m1));
  return xalCompilerBuildModeLse(m2, a64Lse);
}

/** Detect the `+O2` optimization suffix in a compiler build mode. */
/** @param {string} mode @returns {boolean} */
function xalO2ModeP(mode) {
  return al_bool((stringFind(mode, "+O2", 0n) >= 0n));
}

/** Recover the ACR runtime mode (`"acr-coop"`, `"acr"`, or `""`) from a compiler build mode. */
/** @param {string} mode @returns {string} */
function xalAcrModeOf(mode) {
  if ((stringFind(mode, "+acr-coop", 0n) >= 0n)) {
    return "acr-coop";
  } else if ((stringFind(mode, "+acr", 0n) >= 0n)) {
    return "acr";
  } else {
    return "";
  }
}

/** Recover the AArch64 LSE override flag (`"--no-a64-lse"`, `"--a64-lse"`, or `nil`) from a compiler build mode. */
// local
/** @param {string} mode @returns {unknown} */
function xalA64LseDdFlag(mode) {
  if ((stringFind(mode, "+no-a64-lse", 0n) >= 0n)) {
    return "--no-a64-lse";
  } else if ((stringFind(mode, "+a64-lse", 0n) >= 0n)) {
    return "--a64-lse";
  } else {
    return null;
  }
}

/** Recover the AArch64 dotprod override flag (`"--no-a64-dotprod"`, `"--a64-dotprod"`, or `nil`) from a build mode. */
// local
/** @param {string} mode @returns {unknown} */
function xalA64DpDdFlag(mode) {
  if ((stringFind(mode, "+no-a64-dotprod", 0n) >= 0n)) {
    return "--no-a64-dotprod";
  } else if ((stringFind(mode, "+a64-dotprod", 0n) >= 0n)) {
    return "--a64-dotprod";
  } else {
    return null;
  }
}

/** Compiler flags after `--` forwarded to user and stdlib compilation jobs (`--verify-ir` first for `xa-cli-verify-ir-p`). */
/** @param {string} mode @returns {XalStrlist} */
function xalBuildDdFlagsExt(mode) {
  const acr = xalAcrModeOf(mode);
  const lse = xalA64LseDdFlag(mode);
  const dp = xalA64DpDdFlag(mode);
  return append(
    (al_truthy(xalVerifyIrModeP(mode)) ? ["--verify-ir"] : null),
    append(
      ((stringFind(mode, "+fp-contract=fast", 0n) >= 0n) ? ["--fp-contract=fast"] : null),
      append(
        (al_truthy(xalO2ModeP(mode)) ? ["-O2"] : null),
        append(
          (al_equal(acr, "acr") ? ["--acr"] : (al_equal(acr, "acr-coop") ? ["--acr-coop"] : null)),
          append((al_truthy(lse) ? [lse] : null), (al_truthy(dp) ? [dp] : null))
        )
      )
    )
  );
}

/** Derive the exact compiler cache key directly from a 32-byte raw SHA-256 digest (identical to `xal-compiler-cache-key-tc`). */
// local
/** @param {string} target @param {string} tcMode @param {string} rawSha @returns {string} */
function xalCompilerCacheKeySha(target, tcMode, rawSha) {
  if (((tcMode === null) || al_equal(tcMode, ""))) {
    return xalHash16Multi([xalCacheFormatVer(), target, rawSha]);
  } else {
    return xalHash16Multi([xalCacheFormatVer(), target, ("tc:" + tcMode), rawSha]);
  }
}

/** Query one Linux path's `dev:ino:size:mtime_ns:ctime_ns:mode_hex` stat fingerprint via direct `/usr/bin/stat`, or nil. */
// local
/** @param {string} path @caps (!fs-ro !exec !try) @returns {unknown} */
function xalStatFpOne(path) {
  const ex = sysExec(["/usr/bin/stat", "-c", "%d:%i:%s:%y:%z:%f", "--", path], "");
  if ((head(ex) === 0n)) {
    const out = head(tail(ex));
    const s = xalTrimTrailLf(out, al_len(out));
    if ((al_len(s) > 0n)) {
      return s;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Resolve the compiler's 32-byte raw SHA-256 digest via an HMAC-authenticated sidecar keyed by `(canon-path, stat-fp)`
 * to avoid re-reading and hashing the 32 MiB compiler binary on warm links; returns `(values raw-sha bytes-or-nil err)`.
 */
// local
/** @param {string} cacheDir @param {string} secret @param {string} compilerBin @param {unknown} compR @param {unknown} compSfp @caps (!io !fs !try) */
function xalResolveCompSha(cacheDir, secret, compilerBin, compR, compSfp) {
  const compSt0 = (stringp(compR) ? xalStatQuiet(compR) : null);
  const canFp = (stringp(compR) && (stringp(compSfp) && al_bool((!(compSt0 === null)))));
  const fpPath = (
    al_truthy(canFp)
      ? xalPathJoin(cacheDir, ("_compfp_" + xalHash16Multi(["comp-fp-v1", compR, compSfp]) + ".fp"))
      : null
  );
  const hit = (al_truthy(fpPath) ? xalReadAuthentic(secret, fpPath) : null);
  if ((stringp(hit) && (al_len(hit) === 32n) && al_equal(compSt0, xalStatQuiet(compR)))) {
    return [hit, null, null];
  } else {
    const bytes = xalReadInput(compilerBin);
    if ((bytes === null)) {
      return [null, null, ("Cannot read native compiler: " + compilerBin)];
    } else {
      const rawSha = sha256(bytes);
      if ((al_truthy(fpPath) && al_equal(compSt0, xalStatQuiet(compR)))) {
        const _w = xaTry(
          (() => {
            return xalAtomicWriteAuth(secret, rawSha, fpPath, 384n, "cfp");
          })
        );
        null;
      }
      return [rawSha, bytes, null];
    }
  }
}

/** Cache key for `_runtime_acr_<sha>.xao2`: keyed per compiler binary and target so one ACR runtime serves all modes. */
/** @param {string} target @param {string} compKey @returns {string} */
function xalRtAcrKey(target, compKey, compBytesOrSha) {
  if ((stringp(compBytesOrSha) && (al_len(compBytesOrSha) === 32n))) {
    return xalHash16Multi([xalCacheFormatVer(), target, "acr-rt1", compBytesOrSha]);
  } else if (stringp(compBytesOrSha)) {
    return xalHash16Multi([xalCacheFormatVer(), target, "acr-rt1", sha256(compBytesOrSha)]);
  } else {
    return compKey;
  }
}

/** Probe before using the post-delimiter flag that older compilers would silently ignore. */
// local
/** @param {string} compiler @caps !exec @returns {boolean} */
function xalCompilerVerifyIrP(compiler) {
  const r = sysExec([compiler, "--call", "xa-cli-verify-ir-p", "--", "--verify-ir"], "");
  return (al_bool((head(r) === 0n)) && al_equal(nth(1n, r), "t\n"));
}

/** Build with a compiler mode that encodes typechecking and optional IR verification for the cache. */
/** @caps (!io !fs !exec !actors !try) */
function xalBuildManifestTargetTc(manifestPath, outElf, compilerBin, cacheDir, wbPair, target, tcMode) {
  const ntgt = xalNormTarget((((target === null) || al_equal(target, "")) ? "x86_64-linux" : target));
  const tcm = (((tcMode === null) || al_equal(tcMode, "")) ? "" : tcMode);
  const cacc = (((cacheDir === null) || al_equal(cacheDir, "")) ? null : xalCacheDirAccessErr(cacheDir));
  if ((ntgt === null)) {
    return [null, ("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " + target)];
  } else if (al_truthy(cacc)) {
    return [null, cacc];
  } else {
    const compSt = xalStatQuiet(compilerBin);
    const compReg = (
      al_truthy(compSt)
        ? (al_bool((!(al_truthy(nth(3n, compSt))))) && al_bool(((nth(2n, compSt) & 61440n) === 32768n)))
        : null
    );
    const compR = (al_truthy(compReg) ? xalRealpathMissing(compilerBin) : null);
    if ((!al_truthy(compReg))) {
      return [null, ("Cannot read native compiler: " + compilerBin)];
    } else {
      const prePlan = xalPathJoin(cacheDir, xalPlanFileNameFor(ntgt));
      const [calias, cerr] = xalOutputCacheAlias(outElf, cacheDir, null, prePlan, null);
      if (al_truthy(cerr)) {
        return [null, cerr];
      } else if (al_truthy(calias)) {
        return [null, calias];
      } else {
        const [upaths, merr] = xalReadManifest(manifestPath);
        const [ialias, ierr] = (
  (!al_truthy(merr))
    ? xalOutputInputAlias(outElf, cons(compilerBin, cons(manifestPath, upaths)))
    : [null, null]
);
        if (al_truthy(merr)) {
          return [null, merr];
        } else if (al_truthy(ierr)) {
          return [null, ierr];
        } else if (al_truthy(ialias)) {
          return [null, ("XAO output aliases a build input: " + ialias)];
        } else {
          const [pstat, pdir, kp, sec, sinfo, compSfp] = xalPreflightBuildEx(cacheDir, outElf, compR);
          if (al_eq(pstat, sym("bad-cache"))) {
            return [null, "XAO cache must be a private, user-owned directory containing regular cache files"];
          } else if (al_eq(pstat, sym("bad-key"))) {
            return [null, "Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory)"];
          } else if (al_eq(pstat, sym("bad-out"))) {
            return [null, "Cannot stage XAO output under an untrusted or inaccessible directory"];
          } else if (al_eq(pstat, sym("ok"))) {
            const [rawSha, bytes, rerr] = xalResolveCompSha(pdir, sec, compilerBin, compR, compSfp);
            if (al_truthy(rerr)) {
              return xalFailStaged(sinfo, rerr);
            } else {
              const key = xalCompilerCacheKeySha(ntgt, tcm, rawSha);
              const sdir = ((al_truthy(sinfo) && al_eq(al_at(sinfo, 0n), sym("stage"))) ? al_at(sinfo, 1n) : null);
              const needBytes = (
                (!(al_equal(ntgt, "x86_64-linux") || al_equal(ntgt, "aarch64-linux")))
                  ? true
                  : xalDbgModeP(tcm)
              );
              const effBytes = ((al_truthy(needBytes) && (bytes === null)) ? xalReadInput(compilerBin) : bytes);
              if ((al_truthy(needBytes) && (effBytes === null))) {
                return xalFailStaged(sinfo, ("Cannot read native compiler: " + compilerBin));
              } else {
                return xalBuildManifestPrivate(manifestPath, outElf, [null, key, compilerBin, sec, ntgt, kp, sdir, effBytes, sinfo, upaths, tcm, rawSha], pdir, wbPair);
              }
            }
          } else {
            const bytes = xalReadInput(compilerBin);
            if ((bytes === null)) {
              return [null, ("Cannot read native compiler: " + compilerBin)];
            } else {
              const privateDir = xalPrepareCacheDir(cacheDir);
              if ((privateDir === null)) {
                return [null, "XAO cache must be a private, user-owned directory containing regular cache files"];
              } else {
                const [secret, keyPath, serr] = xalResolveCacheSecretWithPath();
                if (al_truthy(serr)) {
                  return [null, serr];
                } else {
                  const rawSha = sha256(bytes);
                  const key = xalCompilerCacheKeySha(ntgt, tcm, rawSha);
                  return xalBuildManifestPrivate(manifestPath, outElf, [null, key, compilerBin, secret, ntgt, keyPath, null, bytes, null, upaths, tcm, rawSha], privateDir, wbPair);
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Top-level incremental manifest builder defaulting to normal typechecking. */
/** @caps (!io !fs !exec !actors !try) */
function xalBuildManifestTarget(manifestPath, outElf, compilerBin, cacheDir, wbPair, target) {
  return xalBuildManifestTargetTc(manifestPath, outElf, compilerBin, cacheDir, wbPair, target, "");
}

/** Dedicated background actor compiling _runtime.xao2 concurrently with macro expansion, signature scanning, and _stdlib. */
/** @param {Pid} parent @param {readonly unknown[]} job @caps (!io !fs !exec !actors !try) */
function xalRtCompileWorker(parent, job) {
  const err = xalExecCompileJob(job);
  return send(parent, [sym("rt-done"), self(), err]);
}

/** Wait for the background _runtime compilation actor (if spawned) and return its error status. */
/** @caps !actors */
function xalJoinRtActor(rtPid) {
  if ((rtPid === null)) {
    return null;
  } else {
    const __xar_msg = recv(); // recv-match
    if ((Array.isArray(__xar_msg) && __xar_msg.length === 3 && (__xar_msg[0] === sym("rt-done")) && true && true)) {
      const pid = __xar_msg[1];
      const err = __xar_msg[2];
      if (al_equal(pid, rtPid)) {
        return err;
      }
    }
    return null;
  }
}

/** Execute the full incremental cache-miss pipeline: macro expansion, XSG8 sig scan, overlapped _stdlib + XIF1 interfaces, and parallel user .xao2 builds. */
/** @caps (!io !fs !exec !actors !try) */
function xalIncrPipeline(userPaths, fstats, srcMap, rtX2, rtHit, rtRaw, rtSeqJob, manifestPath, outElf, compilerBin, compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tScan0, tcMode) {
  return xalLetChain(
    xalPipeFail(),
    nUser(xalListLen(userPaths))(
      bindOk(
        effPaths(effFstats, effSrcMap, preTxt, xmeMowners, xmeIowners, macErr),
        xalPrepareMacroFstatsWith(userPaths, fstats, srcMap, compKey, cacheDir, compilerBin, secret, nw)
      ),
      sigCachePath(xalPathJoin(cacheDir, xalSigFileNameFor(target))),
      sigCache0(xalLoadSigCache(secret, sigCachePath)),
      (() => {
        const [hashes, sizes, hitMap, misses] = xalPrepAllSources(userPaths, effFstats, sigCache0);
        return null;
      })(),
      missMap(xalRunScanMissesWith(misses, nw, effSrcMap)),
      changed(xalFirstMissingScan(misses, missMap)),
      failWhen(changed, ("Source changed during XAO build: " + changed)),
      (() => {
        const [sums, sigCache1, hasStdParse] = xalMergeAllSummaries(userPaths, hitMap, missMap, sigCache0);
        return null;
      })(),
      _sv(((!(misses === null)) ? xalSaveSigCache(secret, sigCachePath, sigCache1) : null)),
      includeStdlib(al_bool((!al_truthy(hasStdParse)))),
      scanNs(al_wrap((sysTimeNs() - tScan0))),
      tComp0(sysTimeNs()),
      stdX2(xalPathJoin(cacheDir, ("_stdlib_" + compKey + ".xao2"))),
      stdRaw0((al_truthy(includeStdlib) ? xalReadAuthentic(secret, stdX2) : null)),
      stdHit((al_truthy(includeStdlib) ? al_bool((!(stdRaw0 === null))) : true)),
      stdEntry((al_equal(target, "aarch64-linux") ? "xa-compile-stdlib-xao-a64" : "xa-compile-stdlib-xao-air-x64")),
      bj0(
        (
          (al_truthy(includeStdlib) && (!al_truthy(stdHit)))
            ? [[sym("base"), compilerBin, stdEntry, "_stdlib", cacheDir, stdX2, 500000n, secret, tcMode]]
            : null
        )
      ),
      baseJobs((al_truthy(rtSeqJob) ? cons(rtSeqJob, bj0) : bj0)),
      (() => {
        const [xifJobs, xifXps] = xalXifCollectLoopWith(
        userPaths,
        effPaths,
        hashes,
        sizes,
        0n,
        compKey,
        cacheDir,
        compilerBin,
        secret,
        effSrcMap,
        null,
        null
      );
        return null;
      })(),
      failIf(xalRunCompileJobs(append(baseJobs, xifJobs), nw)),
      stdRaw(((al_truthy(includeStdlib) && (stdRaw0 === null)) ? xalReadAuthentic(secret, stdX2) : stdRaw0)),
      bindOk(
        stdObj(serr),
        (
          al_truthy(includeStdlib)
            ? (
              (stdRaw === null)
                ? [null, ("Missing or unauthenticated XAO2 cache file: " + stdX2)]
                : xalDecodeXao2Safe(stdRaw)
            )
            : [null, null]
        )
      ),
      gmap0(
        (
          al_truthy(includeStdlib)
            ? (() => {
              const eb = al_at(stdObj, 14n);
              return xalSeedStdlibSigs(eb, 0n, al_len(eb), new Map());
            })()
            : new Map()
        )
      ),
      umap0((al_truthy(includeStdlib) ? xalUnpackU64Map(al_at(stdObj, 16n)) : new Map())),
      cmap0((al_truthy(includeStdlib) ? xalUnpackU64Map(al_at(stdObj, 18n)) : new Map())),
      (() => {
        const [gmap1, umap, cmap] = xalMergeAllSigs(sums, gmap0, umap0, cmap0);
        return null;
      })(),
      bindOk(imap0(lerr), xalXifLoadAll(xifXps, secret, 0n, new Map())),
      failIf(
        al_or(
          xalXifDupCheck(0n, al_len(xifXps), imap0, userPaths, new Map()),
          () => (
            al_truthy(xalXifAnyTraitP(0n, al_len(xifXps), imap0))
              ? (() => {
                const nU = al_len(xifXps);
                const modExps = xalPreludeModExports(preTxt, xalImapModExports(0n, nU, imap0, new Map()));
                const mowners = xalMergeOwnerMap(
                  xmeMowners,
                  xalPreludeMacroOwners(preTxt, nUser, xalMacroOwnerMap(userPaths, 0n, new Map()))
                );
                const iowners = xalMergeOwnerMap(xmeIowners, xalImportOwnerMap(userPaths, modExps, 0n, new Map()));
                const sowners = xalScopeOwnerMap(userPaths, modExps, 0n, new Map());
                return xalXifTraitCollideCheckWith(imap0, sums, nU, userPaths, mowners, iowners, sowners);
              })()
              : null
          )
        )
      ),
      bindOk(
        imap(rerr),
        xalXifRefine(
          imap0,
          xalXifContext(imap0, nUser, new Map()),
          sums,
          userPaths,
          effPaths,
          hashes,
          sizes,
          compKey,
          cacheDir,
          compilerBin,
          secret,
          effSrcMap,
          nw
        )
      ),
      sovr(xalStdlibOverrides(sums, gmap0, new Map())),
      ictx(
        xalXifWithPins(
          xalXifContext(imap, nUser, xalSigStdlibOverrides(0n, nUser, imap, gmap0, sovr)),
          xalDbasePins(imap0, nUser)
        )
      ),
      (() => {
        const [gmap, umap2, cmap1] = xalSigOverrideSigs(mapKeys(al_at(ictx, 2n)), al_at(ictx, 2n), al_at(ictx, 4n), sovr, xalXifSeedGmap(mapKeys(al_at(ictx, 2n)), al_at(ictx, 2n), gmap1), umap, cmap);
        return null;
      })(),
      cmap2(xalXifSeedImplCaps(mapKeys(al_at(ictx, 2n)), al_at(ictx, 2n), cmap1)),
      raws0(
        (() => {
          const m0 = (al_truthy(rtRaw) ? mapPut(new Map(), rtX2, rtRaw) : new Map());
          if (al_truthy(stdRaw)) {
            return mapPut(m0, stdX2, stdRaw);
          } else {
            return m0;
          }
        })()
      ),
      (() => {
        const [userX2s, compJobs, uhits, umisses, rawsMap] = xalPlanAllObjs(
        userPaths,
        effPaths,
        hashes,
        sizes,
        sums,
        [compilerBin, compKey, cacheDir, gmap, umap2, cmap2, secret, ictx, cons(target, tcMode)],
        raws0
      );
        return null;
      })(),
      failIf(xalRunCompileJobs(compJobs, nw)),
      allX2s(cons(rtX2, (al_truthy(includeStdlib) ? cons(stdX2, userX2s) : userX2s))),
      btot(al_wrap((1n + (al_truthy(includeStdlib) ? 1n : 0n)))),
      bhits(al_wrap(((al_truthy(rtHit) ? 1n : 0n) + ((al_truthy(includeStdlib) && al_truthy(stdHit)) ? 1n : 0n)))),
      hits(al_wrap((bhits + uhits))),
      missesTot(al_wrap((al_wrap((btot - bhits)) + umisses))),
      meta(
        [
          outElf,
          manifestPath,
          compilerLabel,
          cacheDir,
          nUser,
          includeStdlib,
          hits,
          missesTot,
          uhits,
          umisses,
          rtHit,
          stdHit,
          nw,
          bssSize,
          secret
        ]
      )
    ),
    [allX2s, meta, scanNs, tComp0, null, rawsMap]
  );
}

/** Wrap an incremental-pipeline error in its 6-slot result vector `#(nil nil 0 0 err nil)`. */
// local
/** @returns {readonly unknown[]} */
function xalPipeFail(err) {
  return [null, null, 0n, 0n, err, null];
}

/**
 * Validate target/mode flags (`-O2` works on x86_64-linux and aarch64-linux; `--acr` is x86_64-linux only)
 * and probe the exact compiler snapshot before enabling verified jobs.
 */
/** @caps (!io !fs !exec !actors !try) */
function xalRunMissBuild(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, compilerBin, compBytes, compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode) {
  if ((al_truthy(isA64) && (!(al_equal(xalAcrModeOf(tcMode), ""))))) {
    return xalFailStaged(
      stageInfo,
      "--acr / --acr-coop in alien-link is currently supported for x86_64-linux only"
    );
  } else if ((al_truthy(xalVerifyIrModeP(tcMode)) && (!al_truthy(xalCompilerVerifyIrP(compilerBin))))) {
    return xalFailStaged(stageInfo, "Compiler does not support --verify-ir");
  } else {
    return xalRunMissBuildChecked(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, compilerBin, compBytes, compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode);
  }
}

/** Execute the object pipeline with the accepted compiler and save the authenticated plan. */
// local
/** @caps (!io !fs !exec !actors !try) */
function xalRunMissBuildChecked(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, compilerBin, compBytes, compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode) {
  const acrP = al_bool((!(al_equal(xalAcrModeOf(tcMode), ""))));
  const rtX2 = (
    al_truthy(acrP)
      ? xalPathJoin(cacheDir, ("_runtime_acr_" + xalRtAcrKey(target, compKey, compBytes) + ".xao2"))
      : xalPathJoin(cacheDir, ("_runtime_" + compKey + ".xao2"))
  );
  const rtRaw = xalReadAuthentic(secret, rtX2);
  const rtHit = al_bool((!(rtRaw === null)));
  const rtEntry = (al_equal(target, "aarch64-linux") ? "xa-compile-rt-xao-a64" : (al_truthy(acrP) ? "xa-compile-rt-acr-xao-air-x64" : "xa-compile-rt-xao-air-x64"));
  const rtBmode = (
    al_truthy(isA64)
      ? (() => {
        const m0 = ((stringFind(tcMode, "+no-a64-lse", 0n) >= 0n) ? "+no-a64-lse" : ((stringFind(tcMode, "+a64-lse", 0n) >= 0n) ? "+a64-lse" : ""));
        const m1 = ((stringFind(tcMode, "+no-a64-dotprod", 0n) >= 0n) ? (m0 + "+no-a64-dotprod") : ((stringFind(tcMode, "+a64-dotprod", 0n) >= 0n) ? (m0 + "+a64-dotprod") : m0));
        if (al_equal(m1, "")) {
          return null;
        } else {
          return m1;
        }
      })()
      : null
  );
  const rtJob = (
    (!al_truthy(rtHit))
      ? (
        al_truthy(rtBmode)
          ? [
            sym("base"),
            compilerBin,
            rtEntry,
            (al_truthy(acrP) ? "_runtime_acr" : "_runtime"),
            cacheDir,
            rtX2,
            200000n,
            secret,
            rtBmode
          ]
          : [
            sym("base"),
            compilerBin,
            rtEntry,
            (al_truthy(acrP) ? "_runtime_acr" : "_runtime"),
            cacheDir,
            rtX2,
            200000n,
            secret
          ]
      )
      : null
  );
  const rtPid = ((al_truthy(rtJob) && (nw > 1n)) ? spawn(xalRtCompileWorker, [self(), rtJob]) : null);
  const rtSeqJob = ((al_truthy(rtJob) && (nw <= 1n)) ? rtJob : null);
  const pres = xalT21aRunPipe(
    (() => {
      return xalIncrPipeline(userPaths, fstats, srcMap, rtX2, rtHit, rtRaw, rtSeqJob, manifestPath, outElf, compilerBin, compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tScan0, tcMode);
    })
  );
  const rtErr = xalJoinRtActor(rtPid);
  const pipeErr = al_at(pres, 4n);
  if (al_truthy(pipeErr)) {
    return xalFailStaged(stageInfo, pipeErr);
  } else if (al_truthy(rtErr)) {
    return xalFailStaged(stageInfo, rtErr);
  } else {
    const allX2s = al_at(pres, 0n);
    const meta = al_at(pres, 1n);
    const scanNs = al_at(pres, 2n);
    const compNs = al_wrap((sysTimeNs() - al_at(pres, 3n)));
    const rawsMap = al_at(pres, 5n);
    const _sp = xalSavePlan(secret, planPath, mkey, al_at(meta, 5n), allX2s);
    return xalFinishBuildStaged(allX2s, null, rawsMap, meta, tTot0, scanNs, compNs, stageInfo);
  }
}

/** Ensure a bit-for-bit verified content-addressed compiler snapshot exists in the private 0700 cache-dir (mode 0700). */
/** @caps (!io !fs !try) */
function xalEnsureCachedCompilerSnap(cacheDir, compKey, compBytes) {
  const snap = xalPathJoin(cacheDir, ("_compiler_" + compKey + ".bin"));
  const st = xalLstatQuiet(snap);
  if ((al_truthy(st) &&
    ((nth(2n, st) & 61440n) === 32768n) &&
    (head(st) === al_len(compBytes)) &&
    (!((nth(2n, st) & 64n) === 0n)) &&
    al_truthy((() => {
      const existing = xalReadInput(snap);
      return (al_truthy(existing) ? al_equal(existing, compBytes) : null);
    })()))) {
    return snap;
  } else {
    const wr = xaTry(
      (() => {
        return xalAtomicWrite(compBytes, snap, 448n, "comp");
      })
    );
    if ((al_eq(al_at(wr, 0n), sym("ok")) && al_truthy(al_at(wr, 1n)))) {
      return snap;
    } else {
      return null;
    }
  }
}

/**
 * Verify or materialize `_compiler_<comp-key>.bin` using an HMAC-authenticated stat sidecar so incremental builds
 * skip re-reading and byte-comparing 65 MiB of compiler+snapshot bytes on every miss.
 */
// local
/** @caps (!io !fs !exec !try) */
function xalEnsureCachedCompilerSnapFast(cacheDir, secret, compKey, compilerLabel, compBytes, compRawSha) {
  const snap = xalPathJoin(cacheDir, ("_compiler_" + compKey + ".bin"));
  const sfpPath = xalPathJoin(cacheDir, ("_compfp_snap_" + compKey + ".fp"));
  const st = xalLstatQuiet(snap);
  const snapOk = (
    al_truthy(st)
      ? (al_bool(((nth(2n, st) & 61440n) === 32768n)) && al_bool((!((nth(2n, st) & 64n) === 0n))))
      : null
  );
  const auth = (
    (al_truthy(snapOk) && stringp(compRawSha) && (al_len(compRawSha) === 32n))
      ? xalReadAuthentic(secret, sfpPath)
      : null
  );
  const liveSfp = (stringp(auth) ? xalStatFpOne(snap) : null);
  if ((stringp(liveSfp) &&
    al_equal(auth, (liveSfp + "\n" + compRawSha)) &&
    al_equal(st, xalLstatQuiet(snap)))) {
    return [snap, compBytes];
  } else {
    const bytes = (al_truthy(compBytes) ? compBytes : xalReadInput(compilerLabel));
    if (((bytes === null) ||
      (stringp(compRawSha) &&
        (al_len(compRawSha) === 32n) &&
        (!(al_equal(sha256(bytes), compRawSha)))))) {
      return [null, null];
    } else {
      const s = xalEnsureCachedCompilerSnap(cacheDir, compKey, bytes);
      if ((stringp(s) && stringp(compRawSha) && (al_len(compRawSha) === 32n))) {
        const st2 = xalLstatQuiet(s);
        const sfp2 = xalStatFpOne(s);
        if ((stringp(sfp2) && al_truthy(st2) && al_equal(st2, xalLstatQuiet(s)))) {
          const _w = xaTry(
            (() => {
              return xalAtomicWriteAuth(secret, (sfp2 + "\n" + compRawSha), sfpPath, 384n, "sfp");
            })
          );
          null;
        }
      }
      return [s, bytes];
    }
  }
}

/** Materialize the in-memory compiler bytes into a persistent content-addressed cache snapshot (or staging fallback) on plan miss, then run the build. */
/** @caps (!io !fs !exec !actors !try) */
function xalRunMissWithCompiler(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, compilerBin, compBytes, compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode, compRawSha) {
  if ((!(compilerBin === null))) {
    return xalRunMissBuild(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, compilerBin, (al_truthy(compRawSha) ? compRawSha : compBytes), compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode);
  } else if (((compBytes === null) && (compRawSha === null))) {
    return xalFailStaged(stageInfo, "Cannot write the native compiler snapshot");
  } else {
    const [cachedSnap, effBytes] = xalEnsureCachedCompilerSnapFast(cacheDir, secret, compKey, compilerLabel, compBytes, compRawSha);
    if (al_truthy(cachedSnap)) {
      return xalRunMissBuild(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, cachedSnap, (al_truthy(compRawSha) ? compRawSha : effBytes), compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode);
    } else {
      const bytes0 = (al_truthy(effBytes) ? effBytes : xalReadInput(compilerLabel));
      const bytes = (
        (stringp(bytes0) &&
          stringp(compRawSha) &&
          (al_len(compRawSha) === 32n) &&
          (!(al_equal(sha256(bytes0), compRawSha))))
          ? null
          : bytes0
      );
      if ((bytes === null)) {
        return xalFailStaged(stageInfo, "Native compiler changed during the XAO build; rerun alien-link");
      } else {
        const [dir, err] = xalOutputStaging(outElf);
        if (al_truthy(err)) {
          return xalFailStaged(stageInfo, err);
        } else {
          const snapshot = xalPathJoin(dir, "compiler");
          const written = xaTry(
            (() => {
              return bytesWriteFile(bytes, snapshot, 448n);
            })
          );
          if (al_eq(al_at(written, 0n), sym("ok"))) {
            const [stats, buildErr] = xalRunMissBuild(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, snapshot, (al_truthy(compRawSha) ? compRawSha : bytes), compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode);
            xalRmTempDir(dir);
            return [stats, buildErr];
          } else {
            xalRmTempDir(dir);
            xalCleanupStageInfo(stageInfo);
            return [null, "Cannot write the native compiler snapshot"];
          }
        }
      }
    }
  }
}

/** Run an incremental manifest build using a private compiler snapshot (lazy on plan hit), checking aliases, trying the XPL2 plan fast path, and linking. */
/** @param {string} manifestPath @param {string} outElf @param {readonly unknown[]} compiler @param {string} cacheDir @param {XalIntpair} wbPair @caps (!io !fs !exec !actors !try) */
function xalBuildManifestPrivate(manifestPath, outElf, compiler, cacheDir, wbPair) {
  const workers = head(wbPair);
  const bssSize = tail(wbPair);
  const tTot0 = sysTimeNs();
  const compilerBin = al_at(compiler, 0n);
  const compKey = al_at(compiler, 1n);
  const compilerLabel = al_at(compiler, 2n);
  const secret = al_at(compiler, 3n);
  const rawTarget = al_vec_get_or(compiler, 4n, "x86_64-linux");
  const keyPath = al_vec_get_or(compiler, 5n, null);
  const stagingDir = al_vec_get_or(compiler, 6n, null);
  const compBytes = al_vec_get_or(compiler, 7n, null);
  const stageInfo = al_vec_get_or(compiler, 8n, null);
  const preUpaths = al_vec_get_or(compiler, 9n, null);
  const tcMode = al_vec_get_or(compiler, 10n, "");
  const compRawSha = al_vec_get_or(compiler, 11n, null);
  const target = xalNormTarget((((rawTarget === null) || al_equal(rawTarget, "")) ? "x86_64-linux" : rawTarget));
  const isA64 = al_equal(target, "aarch64-linux");
  if ((target === null)) {
    return xalFailStaged(
      stageInfo,
      ("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " + rawTarget)
    );
  } else if (((workers < 0n) || (workers > 64n))) {
    return xalFailStaged(stageInfo, "Invalid workers (must be 0..64)");
  } else if (((bssSize < 0n) || (bssSize > 268435456n))) {
    return xalFailStaged(stageInfo, "Invalid bss-size (must be 0..268435456)");
  } else if (al_equal(target, "aarch64-apple-darwin")) {
    return xalBuildMachoManifest(manifestPath, outElf, compiler, cacheDir, wbPair, tTot0);
  } else if ((al_equal(target, "aarch64-apple-ios") ||
    al_equal(target, "aarch64-apple-ios-sim") ||
    al_equal(target, "x86_64-pc-windows-msvc"))) {
    return xalBuildExtTargetManifest(target, manifestPath, outElf, compiler, cacheDir, wbPair, tTot0);
  } else if (al_truthy(xalDbgModeP(tcMode))) {
    return xalBuildLinuxDbgManifest(target, manifestPath, outElf, compiler, cacheDir, wbPair, tTot0);
  } else {
    return xalLetChain(
      xalFailStaged(stageInfo),
      (nw(((workers <= 0n) ? xalDefaultWorkers() : workers)))(
        tScan0(sysTimeNs()),
        planPath(xalPathJoin(cacheDir, xalPlanFileNameFor(target))),
        bindOk(calias(cerr), xalOutputCacheAlias(outElf, cacheDir, keyPath, planPath, stagingDir)),
        failIf(calias),
        (() => {
          const [userPaths, merr] = (al_truthy(preUpaths) ? [preUpaths, null] : xalReadManifest(manifestPath));
          return null;
        })(),
        (() => {
          const [alias, aliasErr] = (
          ((!al_truthy(merr)) && (preUpaths === null))
            ? xalOutputInputAlias(outElf, cons(compilerLabel, cons(manifestPath, userPaths)))
            : [null, null]
        );
          return null;
        })(),
        failIf(merr),
        failIf(aliasErr),
        failWhen(alias, ("XAO output aliases a build input: " + alias)),
        bindOk(fstats(srcMap, ferr), xalHashAllSourcesWithSrcs(userPaths, nw)),
        nUser(xalListLen(userPaths)),
        mkey(xalManifestKey(compKey, fstats)),
        (() => {
          const [planOk, pIncStd, pX2s, pRaws] = xalTryLoadPlanPar(secret, planPath, mkey, cacheDir, nw);
          return null;
        })()
      ),
      (
        al_truthy(planOk)
          ? (() => {
            const scanNs = al_wrap((sysTimeNs() - tScan0));
            const nAll = xalListLen(pX2s);
            const meta = [
              outElf,
              manifestPath,
              compilerLabel,
              cacheDir,
              nUser,
              pIncStd,
              nAll,
              0n,
              nUser,
              0n,
              true,
              true,
              nw,
              bssSize,
              secret
            ];
            return xalFinishBuildStaged(pX2s, pRaws, null, meta, tTot0, scanNs, 0n, stageInfo);
          })()
          : (() => {
            const dupErr = xalManifestDupErrWithSrcs(userPaths, nw, srcMap);
            if (stringp(dupErr)) {
              return xalFailStaged(stageInfo, dupErr);
            } else {
              return xalRunMissWithCompiler(userPaths, fstats, srcMap, mkey, planPath, manifestPath, outElf, compilerBin, compBytes, compKey, compilerLabel, secret, target, isA64, cacheDir, nw, bssSize, tTot0, tScan0, stageInfo, tcMode, compRawSha);
            }
          })()
      )
    );
  }
}

/** Module prefix of a qualified name (`m` of `m/f`), or "" for an unqualified name, as `xa-tr-name-mod` reads it. */
/** @param {string} nm @returns {string} */
function xalTgenModOf(nm) {
  const sl = xalXifLastSlash(nm, 0n, al_len(nm), -1n);
  if ((sl <= 0n)) {
    return "";
  } else {
    return al_sub(nm, 0n, sl);
  }
}

/** A published name: non-empty, lowercase, outside the reserved `__xat_` namespace. */
/** @returns {boolean} */
function xalTgenNameP(nm) {
  return (
    stringp(nm) &&
    (
      al_bool((al_len(nm) > 0n)) &&
      (al_equal(nm, stringDowncase(nm)) && al_bool((stringFind(nm, "__xat_", 0n) < 0n)))
    )
  );
}

/** An integer in `[lo, hi)`. */
/** @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xalTgenIntInP(x, lo, hi) {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= lo)) && al_bool((x < hi)))));
}

/** One generic header entry: a bare type or effect parameter, or a constrained `(a Trait ...)` list of symbols. */
/** @returns {boolean} */
function xalTgenTpP(x) {
  return (
    (symbolp(x) && (!(x === null)))
      ? true
      : (
        pairp(x)
          ? (al_truthy(xalXifProperListP(x)) ? (pairp(tail(x)) ? xalXifSymListP(x) : null) : null)
          : null
      )
  );
}

/** Every entry of a header tail is a valid generic parameter, and at least one (`seen`) carries a trait constraint. */
/** @param {boolean} seen @returns {boolean} */
function xalTgenTpsP(xs, seen) {
  if ((xs === null)) {
    return seen;
  } else if ((pairp(xs) && symbolp(head(xs)) && al_equal(stringDowncase(al_str(head(xs))), ":where"))) {
    return xalT15WhereP(tail(xs));
  } else if ((pairp(xs) && al_truthy(xalTgenTpP(head(xs))))) {
    return xalTgenTpsP(tail(xs), (al_truthy(seen) ? seen : pairp(head(xs))));
  } else {
    return null;
  }
}

/**
 * The template definition: a proper `def`/`def-`/`defun`/`defun-local` form defining exactly `nm` under a
 * constrained generic header, with a proper parameter list and a body.
 */
/** @param {string} nm @returns {boolean} */
function xalTgenDefP(f, nm) {
  return (
    pairp(f)
      ? (
        al_truthy(xalXifProperListP(f))
          ? (
            (xalListLen(f) >= 4n)
              ? (
                symbolp(head(f))
                  ? (
                    (!(head(f) === null))
                      ? (
                        al_truthy((() => {
                          const h = stringDowncase(al_str(head(f)));
                          return (
                            al_equal(h, "def") ||
                            (al_equal(h, "def-") || (al_equal(h, "defun") || al_equal(h, "defun-local")))
                          );
                        })())
                          ? (
                            al_truthy((() => {
                              const hdr = nth(1n, f);
                              return (
                                pairp(hdr)
                                  ? (
                                    al_truthy(xalXifProperListP(hdr))
                                      ? (
                                        symbolp(head(hdr))
                                          ? (
                                            (!(head(hdr) === null))
                                              ? (al_equal(stringDowncase(al_str(head(hdr))), nm) ? xalTgenTpsP(tail(hdr), null) : null)
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              );
                            })())
                              ? (al_truthy(xalXifProperListP(nth(2n, f))) ? xalTgenHasBodyP(tail(tail(tail(f)))) : null)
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

/**
 * The link list: `("<fn>" <ar> <umask> <cmask> <pub> <stub>)` entries naming functions of the template's own module
 * (a top-level template links only public top-level functions), an arity below 4096, a non-negative fixnum unique
 * mask, a capability mask of defined bits (0..9) and a body-less `defun` stub of exactly that name and arity.
 */
/** @param {string} mod @returns {boolean} */
function xalTgenLinksP(ls, mod) {
  if ((ls === null)) {
    return true;
  } else if ((!pairp(ls))) {
    return null;
  } else {
    const e = head(ls);
    return (
      pairp(e)
        ? (
          al_truthy(xalXifProperListP(e))
            ? (
              (xalListLen(e) === 6n)
                ? (
                  al_truthy(xalTgenNameP(nth(0n, e)))
                    ? (
                      al_equal(xalTgenModOf(nth(0n, e)), mod)
                        ? (
                          al_truthy(xalTgenIntInP(nth(1n, e), 0n, 4096n))
                            ? (
                              numberp(nth(2n, e))
                                ? (
                                  (!(f64p(nth(2n, e))))
                                    ? (
                                      (nth(2n, e) >= 0n)
                                        ? (
                                          (nth(2n, e) <= 1152921504606846975n)
                                            ? (
                                              al_truthy(xalTgenIntInP(nth(3n, e), 0n, 1024n))
                                                ? (
                                                  ((nth(4n, e) === null) || al_eq(nth(4n, e), true))
                                                    ? (
                                                      ((!(al_equal(mod, ""))) || al_eq(nth(4n, e), true))
                                                        ? (
                                                          al_truthy(xalTgenStubP(nth(5n, e), nth(0n, e), nth(1n, e)))
                                                            ? xalTgenLinksP(tail(ls), mod)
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
  }
}

/** The tail of a stub after its parameters: an optional `-> <ret>`, an optional capability spec, then the `nil` body. */
/** @returns {boolean} */
function xalTgenStubTailP(xs) {
  const r1 = ((pairp(xs) && al_eq(head(xs), sym("->")) && pairp(tail(xs))) ? tail(tail(xs)) : xs);
  const r2 = ((pairp(r1) && pairp(tail(r1)) && al_truthy(xalTgenCapSpecP(head(r1)))) ? tail(r1) : r1);
  return (pairp(r2) && (al_bool((head(r2) === null)) && al_bool((tail(r2) === null))));
}

/** A capability spec: a `!cap` symbol or a non-empty proper list of them. */
/** @returns {boolean} */
function xalTgenCapSpecP(x) {
  return al_or(
    xalTgenBangP(x),
    () => (pairp(x) ? (al_truthy(xalXifProperListP(x)) ? xalTgenAllBangP(x) : null) : null)
  );
}

/** A non-nil symbol spelled with a leading `!`. */
/** @returns {boolean} */
function xalTgenBangP(x) {
  return (
    symbolp(x) &&
    (
      al_bool((!(x === null))) &&
      (al_bool((al_len(al_str(x)) > 1n)) && al_bool((al_at(al_str(x), 0n) === 33n)))
    )
  );
}

/** Every element of a proper list is a `!` symbol. */
/** @returns {boolean} */
function xalTgenAllBangP(xs) {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xalTgenBangP(head(xs)))) {
    return xalTgenAllBangP(tail(xs));
  } else {
    return null;
  }
}

/** A template body follows the parameters, an optional `-> <ret>` and an optional capability spec. */
/** @returns {boolean} */
function xalTgenHasBodyP(xs) {
  const r1 = ((pairp(xs) && al_eq(head(xs), sym("->")) && pairp(tail(xs))) ? tail(tail(xs)) : xs);
  const r2 = ((pairp(r1) && pairp(tail(r1)) && al_truthy(xalTgenCapSpecP(head(r1)))) ? tail(r1) : r1);
  return pairp(r2);
}

/**
 * A link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` under a plain
 * or unconstrained generic header, with `ar` parameters and no `&rest` tail.
 */
/** @param {string} nm @param {bigint} ar @returns {boolean} */
function xalTgenStubP(st, nm, ar) {
  return (
    pairp(st)
      ? (
        al_truthy(xalXifProperListP(st))
          ? (
            al_eq(head(st), sym("defun"))
              ? (
                (xalListLen(st) >= 4n)
                  ? (
                    al_truthy(xalTgenStubTailP(tail(tail(tail(st)))))
                      ? (
                        al_truthy((() => {
                          const hdr = nth(1n, st);
                          return (
                            (symbolp(hdr) && (!(hdr === null)) && al_equal(stringDowncase(al_str(hdr)), nm))
                              ? true
                              : (
                                pairp(hdr)
                                  ? (
                                    al_truthy(xalXifProperListP(hdr))
                                      ? (
                                        symbolp(head(hdr))
                                          ? (
                                            (!(head(hdr) === null))
                                              ? (al_equal(stringDowncase(al_str(head(hdr))), nm) ? xalXifSymListP(tail(hdr)) : null)
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                          );
                        })())
                          ? (
                            al_truthy(xalXifProperListP(nth(2n, st)))
                              ? (
                                al_bool((!(al_truthy(xalTgenHasRestP(nth(2n, st)))))) &&
                                al_bool((xalXifParamCount(nth(2n, st), 0n) === ar))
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

/** Whether a parameter list carries an `&rest` marker. */
/** @returns {boolean} */
function xalTgenHasRestP(ps) {
  if ((!pairp(ps))) {
    return null;
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    return true;
  } else {
    return xalTgenHasRestP(tail(ps));
  }
}

/** Validate one parsed `__xa_tgen_meta` record, mirroring `xa-tgx-valid-meta-p` in src/xa_comp_traits.aln. */
/** @returns {boolean} */
function xalTgenValidP(f) {
  return (
    pairp(f)
      ? (
        al_truthy(xalXifProperListP(f))
          ? (
            (xalListLen(f) === 6n)
              ? (
                al_truthy(xalTgenNameP(nth(1n, f)))
                  ? (
                    ((nth(2n, f) === null) || al_eq(nth(2n, f), true))
                      ? (
                        al_truthy(xalTgenDefP(nth(3n, f), nth(1n, f)))
                          ? (
                            al_truthy(xalTgenLinksP(nth(4n, f), xalTgenModOf(nth(1n, f))))
                              ? xalTgenFreesP(nth(5n, f))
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

/** The free-reference list: a proper list of published names. */
/** @returns {boolean} */
function xalTgenFreesP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xalTgenNameP(head(xs))))) {
    return xalTgenFreesP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Parsed `__xa_tgen_meta` records among a list of pulled metadata texts, plus the import shape of the Wave-T18E
 * parameterized-impl and default-method records (`xal-xu-tgen-forms`), whose link and free lists work the same way.
 */
/** @param {XalStrlist} metas @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalTgenForms(metas, acc) {
  if ((metas === null)) {
    return acc;
  } else {
    return xalTgenForms(tail(metas), (
      al_truthy(stringEqAt(head(metas), 0n, "(__xa_tgen_meta"))
        ? (() => {
          const r = tryParseLisp(head(metas));
          if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))) {
            return cons(head(al_at(r, 1n)), acc);
          } else {
            return acc;
          }
        })()
        : xalXuTgenForms(head(metas), acc)
    ));
  }
}

/** Adds every string of a list to a set unless `self` (the caller's own definitions) holds it. */
/** @param {XalStrset} self @param {XalStrset} acc @returns {XalStrset} */
function xalTgenAddNames(xs, self, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else if (self.has(head(xs))) {
    return xalTgenAddNames(tail(xs), self, acc);
  } else {
    return xalTgenAddNames(tail(xs), self, mapPut(acc, head(xs), true));
  }
}

/** Adds the link-list names of one record to a set unless `self` holds them. */
/** @param {XalStrset} self @param {XalStrset} acc @returns {XalStrset} */
function xalTgenAddLinks(ls, self, acc) {
  if ((!pairp(ls))) {
    return acc;
  } else if (self.has(nth(0n, head(ls)))) {
    return xalTgenAddLinks(tail(ls), self, acc);
  } else {
    return xalTgenAddLinks(tail(ls), self, mapPut(acc, nth(0n, head(ls)), true));
  }
}

/**
 * The candidate references the imported templates of a record list add to a caller: each record's free
 * references and linked functions, never a name the caller defines itself (a caller definition must not be
 * overridden by an extern, and one that collides with a template reference is refused by the caller's compile).
 */
/** @param {readonly unknown[]} fs @param {XalStrset} self @param {XalStrset} acc @returns {XalStrset} */
function xalTgenTokens(fs, self, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    return xalTgenTokens(tail(fs), self, xalTgenAddLinks(nth(4n, head(fs)), self, xalTgenAddNames(nth(5n, head(fs)), self, acc)));
  }
}

/** Extern entry value of one link-list entry, in the `xal-ext-sig-val` shape. */
/** @returns {unknown} */
function xalTgenExtVal(e) {
  const ar = nth(1n, e);
  const um = nth(2n, e);
  const cm = nth(3n, e);
  if ((cm > 0n)) {
    return cons(ar, cons(um, cm));
  } else if ((um > 0n)) {
    return cons(ar, um);
  } else {
    return ar;
  }
}

/** Map of the externs the link lists of a record list declare, `name -> extern value`. */
/** @param {readonly unknown[]} fs @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalTgenLinkMap(fs, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    return xalTgenLinkMap(tail(fs), xalTgenLinkMapOne(nth(4n, head(fs)), acc));
  }
}

/** Adds one record's link-list entries to an extern map. */
/** @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalTgenLinkMapOne(ls, acc) {
  if ((!pairp(ls))) {
    return acc;
  } else {
    return xalTgenLinkMapOne(tail(ls), mapPut(acc, nth(0n, head(ls)), xalTgenExtVal(head(ls))));
  }
}

/**
 * Pull closure of a unit's imported templates: their symbols are scanned like the unit's own candidate references,
 * pulling the sibling units and signatures they name, until no new symbol appears (bounded, since each round only
 * grows `toks`). Returns (vec mods sigs toks forms).
 */
/** @param {bigint} self @param {readonly unknown[]} ictx @param {XalStrset} toks @param {bigint} rounds @param {XalStrset} own @returns {readonly unknown[]} */
function xalTgenExtend(self, ictx, mods, sigs, toks, rounds, own) {
  const fs = xalTgenForms(xalXifModsMetas(xalXifSortFx(mapKeys(mods)), al_at(ictx, 0n), null), null);
  const ntoks = xalTgenTokens(fs, own, toks);
  if (((fs === null) || (al_len(ntoks) === al_len(toks)) || (rounds > 64n))) {
    return [mods, sigs, ntoks, fs];
  } else {
    const bin = xalXifNamesBin(xalSortStrList(mapKeys(ntoks)), null);
    const r = xalXifScanCands(bin, 0n, al_len(bin), self, ictx, mods, sigs);
    const seed = xalXifClosureSeed(
      mapKeys(al_at(r, 1n)),
      al_at(ictx, 2n),
      mapKeys(al_at(r, 0n)),
      al_at(ictx, 0n),
      null
    );
    const m2 = xalXifMetaClosure(seed, self, ictx, al_at(r, 0n));
    return xalTgenExtend(self, ictx, m2, al_at(r, 1n), ntoks, al_wrap((rounds + 1n)), own);
  }
}

/**
 * Adds the names of a packed `[u32 len, name]*` table to a set: applied to a unit's XSG8 pruned references, the
 * names it both references and defines itself (public, `def-` and module members alike).
 */
/** @param {string} bin @param {bigint} pos @param {bigint} n @returns {XalStrset} */
function xalTgenBinNames(bin, pos, n, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const [nm, np] = xalReadStrAt(bin, pos);
    return xalTgenBinNames(bin, np, n, mapPut(acc, nm, true));
  }
}

/** Adds the extern entries of a template link map that a unit's externs alist does not already carry. */
/** @param {readonly XalStranypair[]} exts @param {ReadonlyMap<string, unknown>} lm @returns {readonly XalStranypair[]} */
function xalTgenAddExterns(exts, lm) {
  if ((al_len(lm) === 0n)) {
    return exts;
  } else {
    const have = xalTgenExtNames(exts, new Map());
    return xalTgenAddExternsLoop(mapKeys(lm), lm, have, exts);
  }
}

/** The names of an externs alist. */
/** @param {readonly XalStranypair[]} exts @param {XalStrset} acc @returns {XalStrset} */
function xalTgenExtNames(exts, acc) {
  if ((exts === null)) {
    return acc;
  } else {
    return xalTgenExtNames(tail(exts), mapPut(acc, head(head(exts)), true));
  }
}

/** Appends every link-map entry whose name `have` lacks. */
/** @param {XalStrlist} ks @param {ReadonlyMap<string, unknown>} lm @param {XalStrset} have @param {readonly XalStranypair[]} acc @returns {readonly XalStranypair[]} */
function xalTgenAddExternsLoop(ks, lm, have, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xalTgenAddExternsLoop(tail(ks), lm, have, (have.has(head(ks)) ? acc : cons(cons(head(ks), (lm.get(head(ks)) ?? null)), acc)));
  }
}

/**
 * A COMDAT symbol: the function or closure symbol of a compiler-generated `__xat_` definition (a template instance
 * or impl helper). No source definition can spell such a name (compiler and linker reject it), and every unit derives
 * it identically from one published template and the manifest's single impl per `(trait, type)`.
 */
/** @param {string} sym_2 @returns {boolean} */
function xalComdatSymP(sym_2) {
  return (
    al_truthy(al_or(stringEqAt(sym_2, 0n, "xfn:"), () => stringEqAt(sym_2, 0n, "xclo:")))
      ? al_bool((stringFind(sym_2, "__xat_", 0n) >= 0n))
      : null
  );
}

/** Lowercase function name a `xfn:` / `xclo:` symbol carries (the CAP_EXPORT / UNIQ_EXPORT key). */
/** @param {string} sym_2 @returns {string} */
function xalDupSymFn(sym_2) {
  return stringDowncase(al_sub(sym_2, (al_truthy(stringEqAt(sym_2, 0n, "xfn:")) ? 4n : 5n), al_len(sym_2)));
}

/** Two definers of one COMDAT symbol must export the same capability, uniqueness and (Wave-T18) borrow masks for it. */
/** @param {string} sym_2 @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xalComdatAgreeP(sym_2, a, b) {
  const fn = xalDupSymFn(sym_2);
  return (
    al_truthy(xalT18cComdatBorAgreeP(fn, a, b))
      ? (
        al_equal(((xalUnpackU64Map(al_at(a, 18n))).get(fn) ?? null), ((xalUnpackU64Map(al_at(b, 18n))).get(fn) ?? null)) &&
        al_equal(((xalUnpackU64Map(al_at(a, 16n))).get(fn) ?? null), ((xalUnpackU64Map(al_at(b, 16n))).get(fn) ?? null))
      )
      : null
  );
}

/**
 * Wave-T15 (Section 3.6): two definers of one COMDAT symbol fold only when both record a generated-body identity
 * for it and the identities are equal; a missing or differing identity is a link error, never a fold. The compiler
 * records the identity as the `__xat_gid:<fn>` entry of the object's CAP_EXPORT table (`xa-trmp-fmt-gen-idents`),
 * a name no function can take, so every object format and cache path carries it unchanged.
 */
/** @param {string} sym_2 @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xalComdatIdentP(sym_2, a, b) {
  const k = ("__xat_gid:" + xalDupSymFn(sym_2));
  const ia = ((xalUnpackU64Map(al_at(a, 18n))).get(k) ?? null);
  const ib = ((xalUnpackU64Map(al_at(b, 18n))).get(k) ?? null);
  return (al_bool((!(ia === null))) && (al_bool((!(ib === null))) && al_equal(ia, ib)));
}

/** Checks one packed `[u32 off, u32 slen, sym]*` definition table of user object `idx` against the owners seen so far. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {bigint} idx @param {readonly unknown[]} obj @param {XalIntmap} owners @param {XalIdxvecmap} objs @returns {readonly unknown[]} */
function xalDupSymsBin(bin, pos, n, idx, obj, owners, objs) {
  if ((pos >= n)) {
    return [owners, null];
  } else {
    const slen = xalReadU32At(bin, al_wrap((pos + 4n)));
    const s0 = al_wrap((pos + 8n));
    const sym_2 = xalReadSliceAt(bin, s0, slen, "def sym");
    const prev = (
      (al_truthy(stringEqAt(sym_2, 0n, "xfn:")) || al_truthy(stringEqAt(sym_2, 0n, "xclo:")))
        ? (owners.get(sym_2) ?? null)
        : null
    );
    if (((prev === null) || (prev === idx))) {
      return xalDupSymsBin(bin, al_wrap((s0 + slen)), n, idx, obj, (
        (al_truthy(stringEqAt(sym_2, 0n, "xfn:")) || al_truthy(stringEqAt(sym_2, 0n, "xclo:")))
          ? mapPut(owners, sym_2, idx)
          : owners
      ), objs);
    } else if ((!al_truthy(xalComdatSymP(sym_2)))) {
      return [
        owners,
        ("Link error: symbol " + sym_2 + " is defined by both units " + al_at((objs.get(prev) ?? null), 0n) + " and " + al_at(obj, 0n))
      ];
    } else if ((!(al_truthy(xalComdatAgreeP(sym_2, (objs.get(prev) ?? null), obj))))) {
      return [
        owners,
        ("Link error: template instance " + sym_2 + " has different capability or uniqueness exports in units " + al_at((objs.get(prev) ?? null), 0n) + " and " + al_at(obj, 0n))
      ];
    } else if ((!(al_truthy(xalComdatIdentP(sym_2, (objs.get(prev) ?? null), obj))))) {
      return [
        owners,
        ("Link error: generated symbol " + sym_2 + " differs between " + al_at((objs.get(prev) ?? null), 0n) + " and " + al_at(obj, 0n))
      ];
    } else {
      return xalDupSymsBin(bin, al_wrap((s0 + slen)), n, idx, obj, owners, objs);
    }
  }
}

/** Walks every user object's global text and deferred closure definitions in manifest order (`xal-check-dup-syms`). */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIntmap} owners @param {XalIdxvecmap} objs @returns {unknown} */
function xalDupSymsLoop(iobjs, owners, objs) {
  if ((iobjs === null)) {
    return null;
  } else {
    const idx = head(head(iobjs));
    const obj = tail(head(iobjs));
    if ((al_truthy(al_at(obj, 2n)) || (!(al_truthy(xalObjHasLocalPfx(al_at(obj, 0n))))))) {
      return xalDupSymsLoop(tail(iobjs), owners, objs);
    } else {
      const objs1 = mapPut(objs, idx, obj);
      const r1 = xalDupSymsBin(al_at(obj, 7n), 0n, al_len(al_at(obj, 7n)), idx, obj, owners, objs1);
      const r2 = (
        al_truthy(al_at(r1, 1n))
          ? r1
          : xalDupSymsBin(al_at(obj, 15n), 0n, al_len(al_at(obj, 15n)), idx, obj, al_at(r1, 0n), objs1)
      );
      if (al_truthy(al_at(r2, 1n))) {
        return al_at(r2, 1n);
      } else {
        return xalDupSymsLoop(tail(iobjs), al_at(r2, 0n), objs1);
      }
    }
  }
}

/**
 * Rejects a function or closure symbol two user units both define, except a COMDAT `__xat_` duplicate whose
 * exports agree; the layout passes then keep its first definition (`xal-reg-defs-loop`, `xal-scan-xclo-defs-loop`).
 * Returns an error string or nil.
 */
/** @param {readonly XalIdxobjpair[]} iobjs @returns {unknown} */
function xalCheckDupSyms(iobjs) {
  return xalDupSymsLoop(iobjs, new Map(), new Map());
}

/** Capability mask of an `S` stub's trailing capability spec (the form before its `nil` body), or 0. */
/** @returns {bigint} */
function xalStubCapMask(stub) {
  const n = (al_truthy(xalXifProperListP(stub)) ? xalListLen(stub) : 0n);
  const c = ((n >= 5n) ? nth(al_wrap((n - 2n)), stub) : null);
  if (al_truthy(xalTgenBangP(c))) {
    return xalCapTokMask(stringDowncase(al_str(c)));
  } else if ((pairp(c) && al_truthy(xalTgenCapSpecP(c)))) {
    return xalStubCapListMask(c, 0n);
  } else {
    return 0n;
  }
}

/** Sum of the masks of a list of `!cap` symbols. */
/** @param {bigint} acc @returns {bigint} */
function xalStubCapListMask(cs, acc) {
  if ((cs === null)) {
    return acc;
  } else {
    return xalStubCapListMask(tail(cs), (acc | xalCapTokMask(stringDowncase(al_str(head(cs))))));
  }
}

/**
 * Seeds the capability masks of the Wave-T9C impl helpers (`__xat_impl_*`) from their `S` stubs. No source scan sees a
 * lowered impl name, so without this a caller's extern for an effectful impl method carries mask 0 and either fails
 * the link-time CAP_EXPORT equality or misses the caller's compile-time capability check.
 */
/** @param {XalStrlist} names @param {XalVecmap} smap @param {XalIntmap} cmap @returns {XalIntmap} */
function xalXifSeedImplCaps(names, smap, cmap) {
  if ((names === null)) {
    return cmap;
  } else {
    const nm = head(names);
    return xalXifSeedImplCaps(tail(names), smap, (
      (al_truthy(stringEqAt(nm, 0n, "__xat_impl_")) && (!cmap.has(nm)))
        ? (() => {
          const r = tryParseLisp(al_at((smap.get(nm) ?? null), 2n));
          const st = ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n))) ? head(al_at(r, 1n)) : null);
          const cm = ((st === null) ? 0n : xalStubCapMask(st));
          if ((cm > 0n)) {
            return mapPut(cmap, nm, cm);
          } else {
            return cmap;
          }
        })()
        : cmap
    ));
  }
}

/**
 * Stdlib-override set `acc` plus every XIF1 signature name that user units `i..n-1` publish over a stdlib export. A
 * generated struct, ADT or newtype helper (`get-or` of `(newtype Get i64 or)`) overrides the stdlib function at link
 * time like a top-level `def`, but only the `def` reaches the source scan's override set.
 */
/** @param {bigint} i @param {bigint} n @param {XalIdxvecmap} imap @param {XalIntmap} std @param {XalStrset} acc @returns {XalStrset} */
function xalSigStdlibOverrides(i, n, imap, std, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    return xalSigStdlibOverrides(al_wrap((i + 1n)), n, imap, std, xalSigOverridesOf(al_at((imap.get(i) ?? null), 2n), std, acc));
  }
}

/** One unit's signature loop of `xal-sig-stdlib-overrides`. */
/** @param {XalVeclist} sigs @param {XalIntmap} std @param {XalStrset} acc @returns {XalStrset} */
function xalSigOverridesOf(sigs, std, acc) {
  if ((sigs === null)) {
    return acc;
  } else {
    const low = stringDowncase(al_at(head(sigs), 0n));
    return xalSigOverridesOf(tail(sigs), std, (std.has(low) ? mapPut(acc, low, true) : acc));
  }
}

/**
 * Gives each signature of `smap` that overrides a stdlib function without a scanned `def` (in `ovr`, not in `sovr`) its
 * own arity and drops the stdlib's unique, capability and borrow masks, as `xal-merge-top-ord-bin` does for a `def`,
 * so a caller's extern for such a helper is checked against the helper it links to, not the stdlib function.
 */
/** @param {XalStrlist} names @param {XalVecmap} smap @param {XalStrset} ovr @param {XalStrset} sovr @param {XalIntmap} gmap @param {XalIntmap} umap @param {XalIntmap} cmap */
function xalSigOverrideSigs(names, smap, ovr, sovr, gmap, umap, cmap) {
  if ((names === null)) {
    return [gmap, umap, cmap];
  } else {
    const nm = head(names);
    const low = stringDowncase(nm);
    if ((ovr.has(low) && (!sovr.has(low)))) {
      return xalSigOverrideSigs(tail(names), smap, ovr, sovr, mapPut(gmap, nm, al_at((smap.get(nm) ?? null), 1n)), (umap.has(nm) ? mapDel(umap, nm) : umap), xalT18cDelBor((cmap.has(nm) ? mapDel(cmap, nm) : cmap), nm));
    } else {
      return xalSigOverrideSigs(tail(names), smap, ovr, sovr, gmap, umap, cmap);
    }
  }
}

/** Encode an unsigned 32-bit big-endian integer as a 4-byte binary string for COFF `.lib` linker member `/`. */
// local
/** @param {bigint} v @returns {string} */
function xalCoffU32be(v) {
  return xalBytesOf([((v >> 24n) & 255n), ((v >> 16n) & 255n), ((v >> 8n) & 255n), (v & 255n)]);
}

/** Validate a Win64 x86-64 COFF `.obj` header (`IMAGE_FILE_MACHINE_AMD64 == 0x8664` and in-bounds symbol table). */
// local
/** @param {string} bs @returns {boolean} */
function xalCoffX64ValidP(bs) {
  const n = al_len(bs);
  if ((n < 20n)) {
    return null;
  } else {
    const mach = xalElfU16le(bs, 0n);
    const symOff = xalU32Le(bs, 8n);
    const nsyms = xalU32Le(bs, 12n);
    return (
      al_bool((mach === 34404n)) &&
      (
        al_bool((symOff === 0n)) ||
        (al_bool((symOff >= 20n)) && al_bool((al_wrap((symOff + al_wrap((nsyms * 18n)))) <= n)))
      )
    );
  }
}

/** Decode a COFF symbol name at `pos` (8-byte inline short name or `strtab-off + offset` long name within `strtab-end`). */
// local
/** @param {string} bs @param {bigint} pos @param {bigint} strtabOff @param {bigint} strtabEnd @returns {string} */
function xalCoffSymName(bs, pos, strtabOff, strtabEnd) {
  if ((xalU32Le(bs, pos) === 0n)) {
    const rel = xalU32Le(bs, al_wrap((pos + 4n)));
    const soff = al_wrap((strtabOff + rel));
    if (((rel < 4n) || (soff >= strtabEnd))) {
      return "";
    } else {
      const nul = bytesFindByteIn(bs, soff, strtabEnd, 0n);
      return al_sub(bs, soff, ((nul >= soff) ? nul : strtabEnd));
    }
  } else {
    const lim = al_wrap((pos + 8n));
    const nul = bytesFindByteIn(bs, pos, lim, 0n);
    return al_sub(bs, pos, ((nul >= pos) ? nul : lim));
  }
}

/**
 * Collect defined external COFF symbol names (`SectionNumber > 0`, `StorageClass == 2`), deduplicating strtab offsets
 * and symbol names and bounding total extracted bytes to O(N) against overlapping strtab OOM bombs.
 */
// local
/** @param {string} bs @param {bigint} symOff @param {bigint} nsyms @param {bigint} strtabOff @param {bigint} strtabEnd @param {bigint} idx @param {ReadonlyMap<bigint, boolean>} seenRel @param {XalStrset} seenNm @param {bigint} rem @param {XalStrlist} acc @returns {XalStrlist} */
function xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, idx, seenRel, seenNm, rem, acc) {
  if (((idx >= nsyms) || (rem <= 0n))) {
    return reverse(acc);
  } else {
    const pos = al_wrap((symOff + al_wrap((idx * 18n))));
    const sec = xalElfU16le(bs, al_wrap((pos + 12n)));
    const sclass = al_at(bs, al_wrap((pos + 16n)));
    const naux = al_at(bs, al_wrap((pos + 17n)));
    const nextIdx = al_wrap((idx + al_wrap((1n + naux))));
    if (((sec > 0n) && (sec < 32768n) && (sclass === 2n))) {
      if ((xalU32Le(bs, pos) === 0n)) {
        const rel = xalU32Le(bs, al_wrap((pos + 4n)));
        const soff = al_wrap((strtabOff + rel));
        if (((rel < 4n) || (soff >= strtabEnd) || seenRel.has(rel))) {
          return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel, seenNm, rem, acc);
        } else {
          const nul = bytesFindByteIn(bs, soff, strtabEnd, 0n);
          const s1 = ((nul >= soff) ? nul : strtabEnd);
          const slen = al_wrap((s1 - soff));
          const seenRel1 = mapPut(seenRel, rel, true);
          if (((slen <= 0n) || (slen > rem))) {
            return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel1, seenNm, ((slen > rem) ? 0n : rem), acc);
          } else {
            const nm = al_sub(bs, soff, s1);
            if (seenNm.has(nm)) {
              return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel1, seenNm, rem, acc);
            } else {
              return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel1, mapPut(seenNm, nm, true), al_wrap((rem - slen)), cons(nm, acc));
            }
          }
        }
      } else {
        const nm = xalCoffSymName(bs, pos, strtabOff, strtabEnd);
        if (((al_len(nm) <= 0n) || seenNm.has(nm) || (al_len(nm) > rem))) {
          return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel, seenNm, ((al_len(nm) > rem) ? 0n : rem), acc);
        } else {
          return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel, mapPut(seenNm, nm, true), al_wrap((rem - al_len(nm))), cons(nm, acc));
        }
      }
    } else {
      return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel, seenNm, rem, acc);
    }
  }
}

/** Collect all defined external symbol names (`SectionNumber > 0`, `StorageClass == 2`) from a COFF `.obj`. */
// local
/** @param {string} bs @param {bigint} symOff @param {bigint} nsyms @param {bigint} strtabOff @param {bigint} strtabEnd @param {bigint} idx @param {XalStrlist} acc @returns {XalStrlist} */
function xalCoffExtSymsLoop(bs, symOff, nsyms, strtabOff, strtabEnd, idx, acc) {
  return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, idx, new Map(), new Map(), al_wrap((al_wrap((al_len(bs) * 2n)) + 65536n)), acc);
}

/** Right-pad `s` with ASCII spaces to exact width `w` (truncating if longer) for `ar` headers. */
// local
/** @param {string} s @param {bigint} w @param {XalStrlist} acc @returns {string} */
function xalCoffSpPad(s, w, acc) {
  const n = al_len(s);
  if ((n >= w)) {
    return al_sub(s, 0n, w);
  } else if ((al_wrap((n + xalListLen(acc))) === w)) {
    return (s + bytesConcat(acc));
  } else {
    return xalCoffSpPad(s, w, cons(" ", acc));
  }
}

/** Format a 60-byte standard `ar` member header for COFF `.lib` archives. */
// local
/** @param {string} name @param {bigint} sz @param {string} mode @returns {string} */
function xalCoffArHdr(name, sz, mode) {
  return (xalCoffSpPad(name, 16n, null) + "0           " + "0     " + "0     " + xalCoffSpPad(mode, 8n, null) + xalCoffSpPad(al_str(sz), 10n, null) + "`\n");
}

/** Repeat `u32be(off)` `cnt` times for the COFF `.lib` first-linker member offset table. */
// local
/** @param {string} offB @param {bigint} cnt @param {XalStrlist} acc @returns {string} */
function xalCoffRepOff(offB, cnt, acc) {
  if ((cnt <= 0n)) {
    return bytesConcat(acc);
  } else {
    return xalCoffRepOff(offB, al_wrap((cnt - 1n)), cons(offB, acc));
  }
}

/** Concatenate `syms` as NUL-terminated strings for the COFF `.lib` first-linker member string table. */
// local
/** @param {XalStrlist} syms @param {XalStrlist} acc @returns {string} */
function xalCoffNulJoin(syms, acc) {
  if ((syms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalCoffNulJoin(tail(syms), cons(bytesByte(0n), cons(head(syms), acc)));
  }
}

/** Pack a single Win64 COFF `.obj` into a standard COFF `.lib` archive (`!<arch>\n` + `/` linker member + `<name>/`). */
// local
/** @param {string} memberName @param {string} objBytes @returns {string} */
function xalCoffLibPack(memberName, objBytes) {
  const n = al_len(objBytes);
  const symOff = xalU32Le(objBytes, 8n);
  const nsyms = xalU32Le(objBytes, 12n);
  const strtabOff = al_wrap((symOff + al_wrap((nsyms * 18n))));
  const strtabSz = ((al_wrap((strtabOff + 4n)) <= n) ? xalU32Le(objBytes, strtabOff) : 0n);
  const strtabEnd = (
    (strtabSz < 4n)
      ? strtabOff
      : (() => {
        const e = al_wrap((strtabOff + strtabSz));
        if ((e < n)) {
          return e;
        } else {
          return n;
        }
      })()
  );
  const syms = (
    ((symOff > 0n) && (nsyms > 0n))
      ? xalCoffExtSymsLoop(objBytes, symOff, nsyms, strtabOff, strtabEnd, 0n, null)
      : null
  );
  const cnt = xalListLen(syms);
  const strTbl = xalCoffNulJoin(syms, null);
  const tocLen = al_wrap((4n + al_wrap((al_wrap((cnt * 4n)) + al_len(strTbl)))));
  const tocPad = (((tocLen & 1n) === 1n) ? "\n" : "");
  const memOff = al_wrap((68n + al_wrap((tocLen + al_len(tocPad)))));
  const tocBody = (xalCoffU32be(cnt) + xalCoffRepOff(xalCoffU32be(memOff), cnt, null) + strTbl);
  const objPad = (((n & 1n) === 1n) ? "\n" : "");
  return bytesConcat(
    [
      "!<arch>\n",
      xalCoffArHdr("/", tocLen, "0"),
      tocBody,
      tocPad,
      xalCoffArHdr((memberName + "/"), n, "100644"),
      objBytes,
      objPad
    ]
  );
}

/** Build `xa-compile-air-obj-cli` argv for iOS (`--lib` enforced), iOS-Sim (`--lib`), or Win64 COFF targets. */
// local
/** @param {string} compBin @param {string} target @param {string} tcMode @param {string} inFlag @param {string} inVal @param {string} outObj @param {string} cwd @param {XalStrlist} dbgSrcs @returns {XalStrlist} */
function xalExtObjArgv(compBin, target, tcMode, inFlag, inVal, outObj, cwd, dbgSrcs) {
  const isIos = (al_equal(target, "aarch64-apple-ios") || al_equal(target, "aarch64-apple-ios-sim"));
  const b0 = append(
    [compBin, "--call", "xa-compile-air-obj-cli", "--", "--target", target],
    (al_truthy(isIos) ? ["--lib", "--out-obj", outObj] : ["--out-obj", outObj])
  );
  const b1 = (al_truthy(xalO2ModeP(tcMode)) ? append(b0, ["-O2"]) : append(b0, ["-O1"]));
  const b2 = ((stringFind(tcMode, "strict", 0n) >= 0n) ? append(b1, ["--strict-types"]) : ((stringFind(tcMode, "notc", 0n) >= 0n) ? append(b1, ["--no-typecheck"]) : b1));
  const b3 = ((stringFind(tcMode, "verify-ir", 0n) >= 0n) ? append(b2, ["--verify-ir"]) : b2);
  const b4 = ((stringFind(tcMode, "+fp-contract=fast", 0n) >= 0n) ? append(b3, ["--fp-contract=fast"]) : b3);
  const lse = (al_truthy(isIos) ? xalA64LseDdFlag(tcMode) : null);
  const dp = (al_truthy(isIos) ? xalA64DpDdFlag(tcMode) : null);
  const b5 = (al_truthy(lse) ? append(b4, [lse]) : b4);
  const b6 = (al_truthy(dp) ? append(b5, [dp]) : b5);
  const dflags = xalDbgObjCliFlags(tcMode, cwd, dbgSrcs);
  const b7 = (al_truthy(dflags) ? append(b6, dflags) : b6);
  return append(b7, [inFlag, inVal]);
}

/**
 * Compile or reuse the cached iOS Mach-O `.o` or Win64 COFF `.obj` using the verified compiler snapshot and
 * TOCTOU-free staged source copies, with key-bound SHA-256 verification and mode-0600 atomic cache publication.
 */
// local
/** @param {string} target @param {readonly bigint[]} topoIdxs @param {readonly unknown[]} fvec @param {XalStrlist} ordHashes @param {unknown} srcMap @param {readonly unknown[]} compiler @param {string} tcMode @param {string} cacheDir @caps (!io !fs !exec !try) */
function xalExtEnsureObj(target, topoIdxs, fvec, ordHashes, srcMap, compiler, tcMode, cacheDir) {
  const isWin = al_equal(target, "x86_64-pc-windows-msvc");
  const compKey = al_at(compiler, 1n);
  const dbgP = xalDbgModeP(tcMode);
  const cwd = (al_truthy(dbgP) ? xalDbgCwd() : "");
  const absPaths = (al_truthy(dbgP) ? xalDbgAbsPaths(cwd, xalMachoIdxField(topoIdxs, fvec, 1n, null), null) : null);
  const dbgSrcs = (al_truthy(dbgP) ? reverse(absPaths) : null);
  const okey = (
    al_truthy(dbgP)
      ? xalHash16Multi(
        cons(
          "ext-obj-dbg-v1",
          cons(compKey, cons(target, cons(tcMode, cons(cwd, append(absPaths, ordHashes)))))
        )
      )
      : xalHash16Multi(cons("ext-obj-v1", cons(compKey, cons(target, cons(tcMode, ordHashes)))))
  );
  const pfx = (al_truthy(isWin) ? "coff_" : "ios_");
  const ext = (al_truthy(isWin) ? ".obj" : ".o");
  const dom = (al_truthy(isWin) ? "COFF-OBJ-V1\n" : "IOS-OBJ-V1\n");
  const objPath = xalPathJoin(cacheDir, (pfx + okey + ext));
  const shaPath = xalPathJoin(cacheDir, (pfx + okey + ".sha256"));
  const cObj = xalReadInput(objPath);
  const cSha = xalReadInput(shaPath);
  const validC = (stringp(cObj) ? (al_truthy(isWin) ? xalCoffX64ValidP(cObj) : xalMachoArm64ValidP(cObj)) : null);
  const hitP = (
    al_truthy(validC)
      ? (stringp(cSha) && al_equal(xalSha256Hex((dom + okey + "\n" + cObj)), cSha))
      : null
  );
  if (al_truthy(hitP)) {
    return [objPath, cObj, true, null];
  } else {
    const snap0 = al_at(compiler, 0n);
    const compBytes = al_vec_get_or(compiler, 7n, null);
    const compBin = ((stringp(snap0) && (al_len(snap0) > 0n)) ? snap0 : (stringp(compBytes) ? xalEnsureCachedCompilerSnap(cacheDir, compKey, compBytes) : null));
    if ((compBin === null)) {
      return [null, null, null, ("Cannot materialize private compiler snapshot for " + target + " build")];
    } else {
      const tmpTag = al_str(sysTimeNs());
      const stageDir = (objPath + ".src." + tmpTag);
      if ((!al_truthy(sysMkdir(stageDir)))) {
        return [null, null, null, ("Cannot create private source staging directory: " + stageDir)];
      } else {
        const [stagedPaths, serr] = xalMachoStageSrcs(topoIdxs, fvec, srcMap, stageDir, 0n, null);
        if (al_truthy(serr)) {
          xalMachoUnlinkList(stagedPaths);
          xalRmEmptyStage(stageDir);
          return [null, null, null, serr];
        } else {
          const tmpObj = (objPath + ".tmp." + tmpTag);
          const singleP = (pairp(stagedPaths) && al_bool((tail(stagedPaths) === null)));
          const tmpMan = (al_truthy(singleP) ? null : (objPath + ".man." + tmpTag));
          const _wm = (
            al_truthy(tmpMan)
              ? bytesWriteFile(bytesConcat(xalMachoManLines(stagedPaths, null)), tmpMan, 384n)
              : null
          );
          const argv = xalExtObjArgv(compBin, target, tcMode, (al_truthy(tmpMan) ? "--aln-manifest" : "--file"), (al_truthy(tmpMan) ? tmpMan : head(stagedPaths)), tmpObj, cwd, dbgSrcs);
          const ex = sysExec(argv, "");
          if (al_truthy(tmpMan)) {
            sysUnlink(tmpMan);
          }
          xalMachoUnlinkList(stagedPaths);
          xalRmEmptyStage(stageDir);
          if ((!(head(ex) === 0n))) {
            sysUnlink(tmpObj);
            return [null, null, null, (target + " object compile failed: " + nth(2n, ex) + head(tail(ex)))];
          } else {
            const bs = xalReadInput(tmpObj);
            if ((!(stringp(bs) && al_truthy((al_truthy(isWin) ? xalCoffX64ValidP(bs) : xalMachoArm64ValidP(bs)))))) {
              sysUnlink(tmpObj);
              return [null, null, null, ("Invalid object emitted for " + target)];
            } else {
              const dig = xalSha256Hex((dom + okey + "\n" + bs));
              const tmpSha = (shaPath + ".tmp." + tmpTag);
              const chOk = al_bool((head(sysExec(["/bin/chmod", "0600", tmpObj], "")) === 0n));
              const pubOk = (
                al_truthy(chOk)
                  ? (
                    al_truthy(bytesWriteFile(dig, tmpSha, 384n))
                      ? (al_truthy(sysRename(tmpObj, objPath)) ? sysRename(tmpSha, shaPath) : null)
                      : null
                  )
                  : null
              );
              if (al_truthy(pubOk)) {
                return [objPath, bs, null, null];
              } else {
                xaTry(
                  (() => {
                    return sysUnlink(tmpObj);
                  })
                );
                xaTry(
                  (() => {
                    return sysUnlink(tmpSha);
                  })
                );
                return [null, null, null, ("Cannot publish cached object: " + objPath)];
              }
            }
          }
        }
      }
    }
  }
}

/** Build deterministic JSON link plan sidecar for iOS, iOS-Sim, or Win64 cached static libraries. */
// local
/** @param {string} target @param {string} outPath @param {string} objPath @param {bigint} parseHits @param {bigint} parseMisses @param {boolean} objHit @param {boolean} dbgP @returns {string} */
function xalExtLinkPlanJson(target, outPath, objPath, parseHits, parseMisses, objHit, dbgP) {
  const cmd = (al_equal(target, "aarch64-apple-ios") ? ["clang", "-arch", "arm64", "-mios-version-min=17.0", "-Wl,-dead_strip", outPath] : (al_equal(target, "aarch64-apple-ios-sim") ? ["clang", "-arch", "arm64", "-mios-simulator-version-min=17.0", "-Wl,-dead_strip", outPath] : (al_truthy(dbgP) ? [
    "lld-link",
    "/nologo",
    "/debug:dwarf",
    "/subsystem:console",
    outPath,
    "kernel32.lib",
    "ws2_32.lib",
    "bcrypt.lib",
    "libcmt.lib"
  ] : [
    "lld-link",
    "/nologo",
    "/subsystem:console",
    outPath,
    "kernel32.lib",
    "ws2_32.lib",
    "bcrypt.lib",
    "libcmt.lib"
  ])));
  return bytesConcat(
    [
      "{\n",
      "  \"target\": ",
      xalJsonStr(target),
      ",\n",
      "  \"archive\": ",
      xalJsonStr(outPath),
      ",\n",
      "  \"object\": ",
      xalJsonStr(objPath),
      ",\n",
      "  \"link_cmd\": ",
      xalMachoJsonArr(cmd, null),
      ",\n",
      "  \"mod_parse_hits\": ",
      al_str(parseHits),
      ",\n",
      "  \"mod_parse_misses\": ",
      al_str(parseMisses),
      ",\n",
      "  \"obj_hit\": ",
      (al_truthy(objHit) ? "true" : "false"),
      ",\n",
      "  \"debug\": ",
      (al_truthy(dbgP) ? "true" : "false"),
      "\n",
      "}\n"
    ]
  );
}

/**
 * Incremental cached static-library builder for `aarch64-apple-ios`, `aarch64-apple-ios-sim`, and `x86_64-pc-windows-msvc`.
 * Emits an 8-byte aligned Apple/BSD `__.SYMDEF SORTED` `.a` (iOS/iOS-sim, `--lib`) or standard COFF `.lib` (Win64).
 */
/** @param {string} target @param {string} manifestPath @param {string} outPath @param {readonly unknown[]} compiler @param {string} cacheDir @param {XalIntpair} wbPair @param {bigint} tTot0 @caps (!io !fs !exec !actors !try) */
function xalBuildExtTargetManifest(target, manifestPath, outPath, compiler, cacheDir, wbPair, tTot0) {
  const nw = ((head(wbPair) <= 0n) ? xalDefaultWorkers() : head(wbPair));
  const compKey = al_at(compiler, 1n);
  const compilerLabel = al_at(compiler, 2n);
  const keyPath = al_vec_get_or(compiler, 5n, null);
  const stagingDir = al_vec_get_or(compiler, 6n, null);
  const stageInfo = al_vec_get_or(compiler, 8n, null);
  const preUpaths = al_vec_get_or(compiler, 9n, null);
  const tcMode = al_vec_get_or(compiler, 10n, "");
  const acrM = xalAcrModeOf(tcMode);
  const isWin = al_equal(target, "x86_64-pc-windows-msvc");
  const tScan0 = sysTimeNs();
  if ((!(al_equal(acrM, "")))) {
    return xalFailStaged(
      stageInfo,
      ("--acr / --acr-coop is not supported on --target " + target + " in alien-link")
    );
  } else {
    const [userPaths, merr] = (al_truthy(preUpaths) ? [preUpaths, null] : xalReadManifest(manifestPath));
    if (al_truthy(merr)) {
      return xalFailStaged(stageInfo, merr);
    } else {
      const planP = (outPath + (al_truthy(isWin) ? ".win64-link.json" : ".ios-link.json"));
      const planErr = xalMachoPlanSafeErr(planP, cacheDir, keyPath, stagingDir, compilerLabel, manifestPath, userPaths);
      if (al_truthy(planErr)) {
        return xalFailStaged(stageInfo, planErr);
      } else {
        const [fstats, srcMap, ferr] = xalHashAllSourcesWithSrcs(userPaths, nw);
        if (al_truthy(ferr)) {
          return xalFailStaged(stageInfo, ferr);
        } else {
          const fvec = vec(...fstats);
          const nUser = al_len(fvec);
          const [metas, modOwner, parseHits, parseMisses] = xalMachoLoadMetasLoop(0n, nUser, fvec, srcMap, compKey, cacheDir, null, new Map(), 0n, 0n);
          const scanNs = al_wrap((sysTimeNs() - tScan0));
          const tComp0 = sysTimeNs();
          const topoIdxs = xalMachoTopoAll(0n, nUser, metas, modOwner, new Map(), null);
          const ordHashes = xalMachoIdxField(topoIdxs, fvec, 4n, null);
          const [objPath, objBytes, objHit, oerr] = xalExtEnsureObj(target, topoIdxs, fvec, ordHashes, srcMap, compiler, tcMode, cacheDir);
          if (al_truthy(oerr)) {
            return xalFailStaged(stageInfo, oerr);
          } else {
            const compNs = al_wrap((sysTimeNs() - tComp0));
            const tLnk0 = sysTimeNs();
            const arBytes = (al_truthy(isWin) ? xalCoffLibPack("app.obj", objBytes) : xalBsdArPack("app.o", objBytes));
            const planJson = xalExtLinkPlanJson(target, outPath, objPath, parseHits, parseMisses, objHit, xalDbgModeP(tcMode));
            const linkErr = xalMachoPublishPair(outPath, arBytes, planP, planJson, stageInfo);
            if (al_truthy(linkErr)) {
              return xalFailStaged(stageInfo, linkErr);
            } else {
              const lnkNs = al_wrap((sysTimeNs() - tLnk0));
              const totNs = al_wrap((sysTimeNs() - tTot0));
              const outBs = al_or(xalReadInput(outPath), () => "");
              const outSz = al_len(outBs);
              xalCleanupStageInfo(stageInfo);
              return [[
                outPath,
                manifestPath,
                compilerLabel,
                cacheDir,
                nUser,
                nUser,
                null,
                parseHits,
                parseMisses,
                parseHits,
                parseMisses,
                objHit,
                null,
                al_wrap(al_div(al_wrap((scanNs + 50000n)), 100000n)),
                al_wrap(al_div(al_wrap((compNs + 50000n)), 100000n)),
                0n,
                al_wrap(al_div(al_wrap((lnkNs + 50000n)), 100000n)),
                al_wrap(al_div(al_wrap((totNs + 50000n)), 100000n)),
                outSz,
                al_len(objBytes),
                0n,
                0n,
                0n,
                0n,
                0n,
                target,
                planP
              ], null];
            }
          }
        }
      }
    }
  }
}

/** True when `tc-mode` carries the `-g` / `--debug-info` (`+dbg`) flag. */
/** @param {string} tcMode @returns {boolean} */
function xalDbgModeP(tcMode) {
  return al_bool((stringFind(tcMode, "+dbg", 0n) >= 0n));
}

/** Decode a hex-encoded byte string `s` from `i` to `n`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrlist} acc @returns {string} */
function xalDbgHexDecode(s, i, n, acc) {
  if ((al_wrap((i + 1n)) >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const hi = xalHexNib(al_at(s, i));
    const lo = xalHexNib(al_at(s, al_wrap((i + 1n))));
    if (((hi < 0n) || (lo < 0n))) {
      return bytesConcat(reverse(acc));
    } else {
      return xalDbgHexDecode(s, al_wrap((i + 2n)), n, cons(bytesByte((al_wrap((hi << 4n)) | lo)), acc));
    }
  }
}

/** Extract all `+dmap:<hex>` `--debug-prefix-map` `(old . new)` pairs from `tc-mode` in CLI order. */
// local
/** @param {string} tcMode @param {bigint} pos @param {readonly XalStrpair[]} acc @returns {readonly XalStrpair[]} */
function xalDbgExtractMaps(tcMode, pos, acc) {
  const hit = stringFind(tcMode, "+dmap:", pos);
  if ((hit < 0n)) {
    return reverse(acc);
  } else {
    const hs = al_wrap((hit + 6n));
    const nxt = stringFind(tcMode, "+", hs);
    const he = ((nxt < 0n) ? al_len(tcMode) : nxt);
    const raw = xalDbgHexDecode(al_sub(tcMode, hs, he), 0n, al_wrap((he - hs)), null);
    const eqp = stringFind(raw, "=", 0n);
    const acc2 = (
      (eqp > 0n)
        ? cons(cons(al_sub(raw, 0n, eqp), al_sub(raw, al_wrap((eqp + 1n)), al_len(raw))), acc)
        : acc
    );
    return xalDbgExtractMaps(tcMode, he, acc2);
  }
}

/** Format `s` as an Alien double-quoted string literal escaping `\`, `"`, `\n`, `\r`, `\t` and dropping raw controls. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrlist} acc @returns {string} */
function xalDbgLispStrLoop(s, i, n, acc) {
  if ((i >= n)) {
    return ("\"" + bytesConcat(reverse(acc)) + "\"");
  } else {
    const c = al_at(s, i);
    return xalDbgLispStrLoop(s, al_wrap((i + 1n)), n, ((c === 92n) ? cons("\\\\", acc) : ((c === 34n) ? cons("\\\"", acc) : ((c === 10n) ? cons("\\n", acc) : ((c === 13n) ? cons("\\r", acc) : ((c === 9n) ? cons("\\t", acc) : (((c < 32n) || (c === 127n)) ? acc : cons(bytesByte(c), acc))))))));
  }
}

/** Format a list of strings as an Alien string list literal `("a" "b" ...)`. */
// local
/** @param {XalStrlist} xs @param {XalStrlist} acc @returns {string} */
function xalDbgLispSlist(xs, acc) {
  if ((xs === null)) {
    return ("(" + bytesConcat(reverse(acc)) + ")");
  } else {
    return xalDbgLispSlist(tail(xs), cons((((acc === null) ? "" : " ") + xalDbgLispStrLoop(head(xs), 0n, al_len(head(xs)), null)), acc));
  }
}

/** Format a list of `(old . new)` pairs as an Alien alist literal `(("old" . "new") ...)`. */
// local
/** @param {readonly XalStrpair[]} ps @param {XalStrlist} acc @returns {string} */
function xalDbgLispPlist(ps, acc) {
  if ((ps === null)) {
    return ("(" + bytesConcat(reverse(acc)) + ")");
  } else {
    const p = head(ps);
    return xalDbgLispPlist(tail(ps), cons(
      (((acc === null) ? "" : " ") + "(" + xalDbgLispStrLoop(head(p), 0n, al_len(head(p)), null) + " . " + xalDbgLispStrLoop(tail(p), 0n, al_len(tail(p)), null) + ")"),
      acc
    ));
  }
}

/** Resolve the current working directory via `pwd`, falling back to `"/"`. */
// local
/** @caps (!exec !try) @returns {string} */
function xalDbgCwd() {
  const r = sysExec(["pwd"], "");
  const o = head(tail(r));
  if (((head(r) === 0n) && (al_len(o) > 1n))) {
    return al_sub(o, 0n, al_wrap((al_len(o) - 1n)));
  } else {
    return "/";
  }
}

/** Make relative paths absolute against `cwd` while preserving manifest order. */
// local
/** @param {string} cwd @param {XalStrlist} ps @param {XalStrlist} acc @returns {XalStrlist} */
function xalDbgAbsPaths(cwd, ps, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const ap = (((al_len(p) > 0n) && (al_at(p, 0n) === 47n)) ? p : xalPathJoin(cwd, p));
    return xalDbgAbsPaths(cwd, tail(ps), cons(ap, acc));
  }
}

/** Collect source hashes from `fvec` in manifest order `0..n-1`. */
// local
/** @param {readonly unknown[]} fvec @param {bigint} i @param {bigint} n @param {XalStrlist} acc @returns {XalStrlist} */
function xalDbgOrderedHashes(fvec, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xalDbgOrderedHashes(fvec, al_wrap((i + 1n)), n, cons(al_at(al_at(fvec, i), 4n), acc));
  }
}

/** True when `bs` begins with a valid 64-byte ELF header (`\x7fELF`). */
// local
/** @param {unknown} bs @returns {boolean} */
function xalDbgElfValidP(bs) {
  return (
    stringp(bs) &&
    (
      al_bool((al_len(bs) >= 64n)) &&
      (
        al_bool((al_at(bs, 0n) === 127n)) &&
        (
          al_bool((al_at(bs, 1n) === 69n)) &&
          (al_bool((al_at(bs, 2n) === 76n)) && al_bool((al_at(bs, 3n) === 70n)))
        )
      )
    )
  );
}

/** Build compiler argv for Linux ELF64 `-g` build using the verified compiler snapshot, placing compiler-side flags after `--`. */
// local
/** @param {string} compBin @param {string} target @param {string} tcMode @param {string} manPath @param {string} outElf @param {string} dbgSpec @returns {XalStrlist} */
function xalDbgCompileArgv(compBin, target, tcMode, manPath, outElf, dbgSpec) {
  const isA64 = al_equal(target, "aarch64-linux");
  const o2 = xalO2ModeP(tcMode);
  const acr = xalAcrModeOf(tcMode);
  const vir = xalVerifyIrModeP(tcMode);
  const plus = stringFind(tcMode, "+", 0n);
  const tcm = ((plus < 0n) ? tcMode : al_sub(tcMode, 0n, plus));
  const entry = ((!(al_equal(acr, ""))) ? (al_truthy(isA64) ? "xa-acr-compile-a64-elf-opts" : "xa-acr-compile-elf-opts") : (al_truthy(vir) ? "xa-compile-air-elf-verified" : (al_truthy(isA64) ? "xa-compile-air-a64-elf-dbg" : "xa-compile-air-m4b-elf-dbg")));
  const argsS = ((!(al_equal(acr, ""))) ? ("(" + (al_truthy(o2) ? "t " : "nil ") + (al_equal(acr, "acr-coop") ? "nil " : "t ") + "nil \"all\" nil " + dbgSpec + ")") : (al_truthy(vir) ? ("(\"all\" t nil t " + (al_truthy(o2) ? "t " : "nil ") + "nil nil " + (al_truthy(isA64) ? "t " : "nil ") + dbgSpec + ")") : ("(\"all\" t nil t " + (al_truthy(o2) ? "t " : "nil ") + "nil nil " + dbgSpec + ")")));
  const b0 = [compBin, "--call", entry, "--aln-manifest", manPath, "--args", argsS, "--out-elf", outElf];
  const b1 = (al_equal(tcm, "strict") ? append(b0, ["--strict-types"]) : (al_equal(tcm, "notc") ? append(b0, ["--no-typecheck"]) : b0));
  const lse = (al_truthy(isA64) ? xalA64LseDdFlag(tcMode) : null);
  const dp = (al_truthy(isA64) ? xalA64DpDdFlag(tcMode) : null);
  const fpc = al_bool((stringFind(tcMode, "+fp-contract=fast", 0n) >= 0n));
  const extra = append(
    (al_truthy(vir) ? ["--verify-ir"] : null),
    append(
      (al_truthy(fpc) ? ["--fp-contract=fast"] : null),
      append((al_truthy(lse) ? [lse] : null), (al_truthy(dp) ? [dp] : null))
    )
  );
  if (al_truthy(extra)) {
    return append(b1, cons("--", extra));
  } else {
    return b1;
  }
}

/** Re-verify every manifest source file still matches its pre-compile digest before publishing to the cache. */
// local
/** @param {XalStrlist} ps @param {XalStrlist} hs @caps (!fs-ro !try) @returns {boolean} */
function xalDbgHashesMatchP(ps, hs) {
  if ((ps === null)) {
    return al_bool((hs === null));
  } else if ((hs === null)) {
    return null;
  } else if ((xalReadMatchingSource(head(ps), head(hs)) === null)) {
    return null;
  } else {
    return xalDbgHashesMatchP(tail(ps), tail(hs));
  }
}

/** Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` when `--bss-size > 180224`. */
// local
/** @param {string} bs @param {bigint} bssSize @returns {(string | null)} */
function xalDbgPatchBssSize(bs, bssSize) {
  return xalDbgPatchElfBssSize(bs, bssSize);
}

/** Compile or reuse a content-addressed whole-program Linux ELF64 `-g` executable in `cache-dir` with key-bound SHA-256 verification. */
// local
/** @param {string} target @param {XalStrlist} absPaths @param {XalStrlist} ordHashes @param {readonly unknown[]} compiler @param {string} tcMode @param {bigint} bssSize @param {string} cacheDir @param {string} cwd @caps (!io !fs !exec !try) */
function xalDbgEnsureElf(target, absPaths, ordHashes, compiler, tcMode, bssSize, cacheDir, cwd) {
  const compKey = al_at(compiler, 1n);
  const dkey = xalHash16Multi(
    cons(
      "elf-dbg-v2",
      cons(
        compKey,
        cons(target, cons(tcMode, cons(al_str(bssSize), cons(cwd, append(absPaths, ordHashes)))))
      )
    )
  );
  const elfPath = xalPathJoin(cacheDir, ("elfdbg_" + dkey + ".elf"));
  const shaPath = xalPathJoin(cacheDir, ("elfdbg_" + dkey + ".sha256"));
  const cElf = xalReadInput(elfPath);
  const cSha = xalReadInput(shaPath);
  const hitP = (
    al_truthy(xalDbgElfValidP(cElf))
      ? (stringp(cSha) && al_equal(xalSha256Hex(("ELF-DBG-V2\n" + dkey + "\n" + cElf)), cSha))
      : null
  );
  if (al_truthy(hitP)) {
    return [cElf, true, null];
  } else {
    const snap0 = al_at(compiler, 0n);
    const compBytes = al_vec_get_or(compiler, 7n, null);
    const compBin = ((stringp(snap0) && (al_len(snap0) > 0n)) ? snap0 : (stringp(compBytes) ? xalEnsureCachedCompilerSnap(cacheDir, compKey, compBytes) : null));
    if ((compBin === null)) {
      return [null, null, "Cannot materialize private compiler snapshot for -g ELF64 build"];
    } else {
      const tag = al_str(sysTimeNs());
      const tmpMan = (elfPath + ".man." + tag);
      const tmpElf = (elfPath + ".tmp." + tag);
      const tmpSha = (shaPath + ".tmp." + tag);
      const pmaps = xalDbgExtractMaps(tcMode, 0n, null);
      const dspec = ("(" + xalDbgLispStrLoop(cwd, 0n, al_len(cwd), null) + " " + xalDbgLispSlist(reverse(absPaths), null) + " () " + xalDbgLispPlist(pmaps, null) + " nil)");
      const wmOk = bytesWriteFile(bytesConcat(xalMachoManLines(absPaths, null)), tmpMan, 384n);
      if ((!al_truthy(wmOk))) {
        xaTry(
          (() => {
            return sysUnlink(tmpMan);
          })
        );
        return [null, null, "Cannot write temporary manifest for -g ELF64 build"];
      } else {
        const ex = sysExec(xalDbgCompileArgv(compBin, target, tcMode, tmpMan, tmpElf, dspec), "");
        xaTry(
          (() => {
            return sysUnlink(tmpMan);
          })
        );
        if ((!(head(ex) === 0n))) {
          xaTry(
            (() => {
              return sysUnlink(tmpElf);
            })
          );
          return [null, null, ("-g ELF64 compile failed: " + nth(2n, ex) + head(tail(ex)))];
        } else if ((!(al_truthy(xalDbgHashesMatchP(absPaths, ordHashes))))) {
          xaTry(
            (() => {
              return sysUnlink(tmpElf);
            })
          );
          return [null, null, "Source changed during -g ELF64 build"];
        } else {
          const bs0 = xalReadInput(tmpElf);
          if ((!al_truthy(xalDbgElfValidP(bs0)))) {
            xaTry(
              (() => {
                return sysUnlink(tmpElf);
              })
            );
            return [null, null, "Invalid ELF64 binary emitted for -g build"];
          } else {
            const bs = xalDbgPatchBssSize(bs0, bssSize);
            if ((bs === null)) {
              xaTry(
                (() => {
                  return sysUnlink(tmpElf);
                })
              );
              return [null, null, "Cannot patch RW PT_LOAD p_memsz and .bss sh_size for --bss-size in -g ELF64"];
            } else {
              const wroteP = ((bssSize === 180224n) ? true : bytesWriteFile(bs, tmpElf, 384n));
              const dig = xalSha256Hex(("ELF-DBG-V2\n" + dkey + "\n" + bs));
              const chOk = (al_truthy(wroteP) ? al_bool((head(sysExec(["/bin/chmod", "0600", tmpElf], "")) === 0n)) : null);
              const pubOk = (
                al_truthy(chOk)
                  ? (
                    al_truthy(bytesWriteFile(dig, tmpSha, 384n))
                      ? (al_truthy(sysRename(tmpElf, elfPath)) ? sysRename(tmpSha, shaPath) : null)
                      : null
                  )
                  : null
              );
              if (al_truthy(pubOk)) {
                return [bs, null, null];
              } else {
                xaTry(
                  (() => {
                    return sysUnlink(tmpElf);
                  })
                );
                xaTry(
                  (() => {
                    return sysUnlink(tmpSha);
                  })
                );
                return [null, null, ("Cannot publish cached -g ELF64 binary: " + elfPath)];
              }
            }
          }
        }
      }
    }
  }
}

/** Whole-program cached Linux ELF64 `-g` builder preserving full DWARF sections across all manifest modules. */
/** @param {string} target @param {string} manifestPath @param {string} outElf @param {readonly unknown[]} compiler @param {string} cacheDir @param {XalIntpair} wbPair @param {bigint} tTot0 @caps (!io !fs !exec !actors !try) */
function xalBuildLinuxDbgManifest(target, manifestPath, outElf, compiler, cacheDir, wbPair, tTot0) {
  const nw = ((head(wbPair) <= 0n) ? xalDefaultWorkers() : head(wbPair));
  const bssSize = tail(wbPair);
  const compilerLabel = al_at(compiler, 2n);
  const keyPath = al_vec_get_or(compiler, 5n, null);
  const stagingDir = al_vec_get_or(compiler, 6n, null);
  const stageInfo = al_vec_get_or(compiler, 8n, null);
  const preUpaths = al_vec_get_or(compiler, 9n, null);
  const tcMode = al_vec_get_or(compiler, 10n, "");
  const tScan0 = sysTimeNs();
  const planPath = xalPathJoin(cacheDir, xalPlanFileNameFor(target));
  if ((bssSize < 180224n)) {
    return xalFailStaged(
      stageInfo,
      "--bss-size < 180224 is not supported with -g (minimum runtime BSS is 180224)"
    );
  } else {
    return xalLetChain(
      xalFailStaged(stageInfo),
      (bindOk(calias(cerr), xalOutputCacheAlias(outElf, cacheDir, keyPath, planPath, stagingDir)))(
        failIf(calias),
        (() => {
          const [userPaths, merr] = (al_truthy(preUpaths) ? [preUpaths, null] : xalReadManifest(manifestPath));
          return null;
        })(),
        (() => {
          const [alias, aliasErr] = (
          ((!al_truthy(merr)) && (preUpaths === null))
            ? xalOutputInputAlias(outElf, cons(compilerLabel, cons(manifestPath, userPaths)))
            : [null, null]
        );
          return null;
        })(),
        failIf(merr),
        failIf(aliasErr),
        failWhen(alias, ("XAO output aliases a build input: " + alias)),
        bindOk(fstats(srcMap, ferr), xalHashAllSourcesWithSrcs(userPaths, nw))
      ),
      (() => {
        const dupErr = xalManifestDupErrWithSrcs(userPaths, nw, srcMap);
        if (stringp(dupErr)) {
          return xalFailStaged(stageInfo, dupErr);
        } else {
          const fvec = vec(...fstats);
          const nUser = al_len(fvec);
          const cwd = xalDbgCwd();
          const absPaths = xalDbgAbsPaths(cwd, userPaths, null);
          const ordHashes = xalDbgOrderedHashes(fvec, 0n, nUser, null);
          const scanNs = al_wrap((sysTimeNs() - tScan0));
          const tComp0 = sysTimeNs();
          const [elfBytes, hitP, cerr2] = xalDbgEnsureElf(target, absPaths, ordHashes, compiler, tcMode, bssSize, cacheDir, cwd);
          if (al_truthy(cerr2)) {
            return xalFailStaged(stageInfo, cerr2);
          } else {
            const compNs = al_wrap((sysTimeNs() - tComp0));
            const tLnk0 = sysTimeNs();
            if ((!(al_truthy(xalPublishElfWithStage(elfBytes, outElf, stageInfo))))) {
              return xalFailStaged(stageInfo, ("Failed to publish -g ELF64 atomically to " + outElf));
            } else {
              const lnkNs = al_wrap((sysTimeNs() - tLnk0));
              const totNs = al_wrap((sysTimeNs() - tTot0));
              const hits = (al_truthy(hitP) ? 1n : 0n);
              const misses = (al_truthy(hitP) ? 0n : 1n);
              xalCleanupStageInfo(stageInfo);
              return [[
                outElf,
                manifestPath,
                compilerLabel,
                cacheDir,
                nUser,
                nUser,
                true,
                hits,
                misses,
                hits,
                misses,
                hitP,
                true,
                al_wrap(al_div(al_wrap((scanNs + 50000n)), 100000n)),
                al_wrap(al_div(al_wrap((compNs + 50000n)), 100000n)),
                0n,
                al_wrap(al_div(al_wrap((lnkNs + 50000n)), 100000n)),
                al_wrap(al_div(al_wrap((totNs + 50000n)), 100000n)),
                al_len(elfBytes),
                0n,
                0n,
                0n,
                0n,
                0n,
                0n,
                "linux-dbg-elf",
                target
              ], null];
            }
          }
        }
      })()
    );
  }
}

