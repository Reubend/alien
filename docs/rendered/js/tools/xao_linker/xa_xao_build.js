// [Alien pure view (js) | 144 fns, 0 structs | 49 effectful]
// effects: sys-exec=7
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
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Fold an ASCII uppercase byte to lowercase during fast defmacro prescanning. */
/** @param {bigint} c @returns {bigint} */
function xalMacTolower(c) {
  if (((c >= 65n) && (c <= 90n))) {
    return al_wrap((c + 32n));
  } else {
    return c;
  }
}

/** Check whether a byte terminates a Lisp symbol token during defmacro prescanning. */
/** @param {bigint} c @returns {boolean} */
function xalMacDelimP(c) {
  return (
    al_bool((c <= 32n)) ||
    (
      al_bool((c === 40n)) ||
      (
        al_bool((c === 41n)) ||
        (
          al_bool((c === 59n)) ||
          (
            al_bool((c === 34n)) ||
            (al_bool((c === 39n)) || (al_bool((c === 44n)) || al_bool((c === 96n))))
          )
        )
      )
    )
  );
}

/** Skip from ';' to the end of the line during defmacro prescanning using vectorized byte search. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xalMacSkipCmt(s, i, n) {
  const nl = bytesFindByte(s, i, 10n);
  if ((nl < 0n)) {
    return n;
  } else {
    return nl;
  }
}

/** Skip a double-quoted string literal (respecting backslash escapes) during defmacro prescanning. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xalMacSkipStr(s, i, n) {
  if ((i >= n)) {
    return n;
  } else {
    const c = al_at(s, i);
    if ((c === 34n)) {
      return al_wrap((i + 1n));
    } else if (((c === 92n) && (al_wrap((i + 1n)) < n))) {
      return xalMacSkipStr(s, al_wrap((i + 2n)), n);
    } else {
      return xalMacSkipStr(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Test whether index i begins a delimiter-terminated case-insensitive 'defmacro' keyword. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xalMacMatchAtP(s, i, n) {
  return (
    (al_wrap((i + 8n)) <= n)
      ? (
        (xalMacTolower(al_at(s, i)) === 100n)
          ? (
            (xalMacTolower(al_at(s, al_wrap((i + 1n)))) === 101n)
              ? (
                (xalMacTolower(al_at(s, al_wrap((i + 2n)))) === 102n)
                  ? (
                    (xalMacTolower(al_at(s, al_wrap((i + 3n)))) === 109n)
                      ? (
                        (xalMacTolower(al_at(s, al_wrap((i + 4n)))) === 97n)
                          ? (
                            (xalMacTolower(al_at(s, al_wrap((i + 5n)))) === 99n)
                              ? (
                                (xalMacTolower(al_at(s, al_wrap((i + 6n)))) === 114n)
                                  ? (
                                    (xalMacTolower(al_at(s, al_wrap((i + 7n)))) === 111n)
                                      ? ((al_wrap((i + 8n)) === n) ? true : xalMacDelimP(al_at(s, al_wrap((i + 8n)))))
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

/** Decode a backslash escape inside a '|...|' escaped symbol during defmacro prescanning. */
/** @param {bigint} c @returns {bigint} */
function xalMacBarUnesc(c) {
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

/** Return the expected lowercase ASCII byte at offset pos of 'defmacro'. */
/** @param {bigint} pos @returns {bigint} */
function xalMacDefmacroByte(pos) {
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

/** Scan a '|...|' escaped symbol token to test whether its unescaped spelling is 'defmacro'. */
/** @param {string} s @param {bigint} idx @param {bigint} n @param {bigint} pos @param {boolean} ok @returns {[boolean, bigint]} */
function xalMacScanBar(s, idx, n, pos, ok) {
  if ((idx >= n)) {
    return cons(null, n);
  } else {
    const c = al_at(s, idx);
    if ((c === 124n)) {
      return cons((al_truthy(ok) ? al_bool((pos === 8n)) : null), al_wrap((idx + 1n)));
    } else if ((c === 92n)) {
      if ((al_wrap((idx + 1n)) >= n)) {
        return cons(null, n);
      } else {
        const uc = xalMacBarUnesc(al_at(s, al_wrap((idx + 1n))));
        const nok = (
          al_truthy(ok)
            ? (al_bool((pos < 8n)) && al_bool((xalMacTolower(uc) === xalMacDefmacroByte(pos))))
            : null
        );
        return xalMacScanBar(s, al_wrap((idx + 2n)), n, al_wrap((pos + 1n)), nok);
      }
    } else {
      const nok = (
        al_truthy(ok)
          ? (al_bool((pos < 8n)) && al_bool((xalMacTolower(c) === xalMacDefmacroByte(pos))))
          : null
      );
      return xalMacScanBar(s, al_wrap((idx + 1n)), n, al_wrap((pos + 1n)), nok);
    }
  }
}

/** Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {boolean} prevDelim @returns {boolean} */
function xalMayHaveDefmacroLoop(s, i, n, prevDelim) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if ((c === 59n)) {
      return xalMayHaveDefmacroLoop(s, xalMacSkipCmt(s, al_wrap((i + 1n)), n), n, true);
    } else if ((c === 34n)) {
      return xalMayHaveDefmacroLoop(s, xalMacSkipStr(s, al_wrap((i + 1n)), n), n, true);
    } else if ((al_truthy(prevDelim) && (c === 124n))) {
      const res = xalMacScanBar(s, al_wrap((i + 1n)), n, 0n, true);
      if (al_truthy(head(res))) {
        return true;
      } else {
        return xalMayHaveDefmacroLoop(s, tail(res), n, true);
      }
    } else if (al_truthy(xalMacDelimP(c))) {
      return xalMayHaveDefmacroLoop(s, al_wrap((i + 1n)), n, true);
    } else if ((al_truthy(prevDelim) && al_truthy(xalMacMatchAtP(s, i, n)))) {
      return true;
    } else {
      return xalMayHaveDefmacroLoop(s, al_wrap((i + 1n)), n, null);
    }
  }
}

/**
 * Rule out ordinary macro-free units with native byte search before the exact lexical scan.
 * A vertical bar keeps the slow path: escapes can spell defmacro without that byte substring.
 */
// local
/** @param {(string | null)} s @returns {boolean} */
function xalMayHaveDefmacroP(s) {
  return (
    al_truthy(s)
      ? (
        ((bytesFindByte(s, 0n, 124n) >= 0n) || (stringFind(stringDowncase(s), "defmacro", 0n) >= 0n))
          ? (() => {
            const n = al_len(s);
            return xalMayHaveDefmacroLoop(s, xalSkipShebang(s, n), n, true);
          })()
          : null
      )
      : null
  );
}

/** Check all TOCTOU-verified manifest sources (reusing in-memory src-map when present) to see if any unit contains a defmacro. */
/** @caps (!fs-ro !try) */
function xalAnyHasDefmacroLoopWith(fstats, srcMap) {
  if ((fstats === null)) {
    return [null, null];
  } else {
    const fs = head(fstats);
    const idx = al_at(fs, 0n);
    const p = al_at(fs, 1n);
    const h16 = al_at(fs, 4n);
    const cached = (al_truthy(srcMap) ? (srcMap.get(idx) ?? null) : null);
    const src = (al_truthy(cached) ? cached : xalReadMatchingSource(p, h16));
    if ((src === null)) {
      return [null, ("Source changed during XAO build: " + p)];
    } else if (al_truthy(xalMayHaveDefmacroP(src))) {
      return [true, null];
    } else {
      return xalAnyHasDefmacroLoopWith(tail(fstats), srcMap);
    }
  }
}

/** Read every manifest unit source (reusing in-memory src-map when present, verified against scan-time SHA-256), returning digests and sources in order. */
/** @param {XalVeclist} fstats @param {XalStrlist} shasRev @param {XalStrlist} srcsRev @caps (!fs-ro !try) */
function xalPackageUnitSrcsLoopWith(fstats, srcMap, shasRev, srcsRev) {
  if ((fstats === null)) {
    return [reverse(shasRev), reverse(srcsRev), null];
  } else {
    const fs = head(fstats);
    const idx = al_at(fs, 0n);
    const p = al_at(fs, 1n);
    const h16 = al_at(fs, 4n);
    const cached = (al_truthy(srcMap) ? (srcMap.get(idx) ?? null) : null);
    const src = (al_truthy(cached) ? cached : xalReadMatchingSource(p, h16));
    if ((src === null)) {
      return [null, null, ("Source changed during XAO build: " + p)];
    } else {
      return xalPackageUnitSrcsLoopWith(tail(fstats), srcMap, cons(h16, shasRev), cons(src, srcsRev));
    }
  }
}

/** Read every manifest unit source (verified against its scan-time SHA-256), returning the digests and sources in order. */
/** @param {XalVeclist} fstats @param {XalStrlist} shasRev @param {XalStrlist} srcsRev @caps (!fs-ro !try) */
function xalPackageUnitSrcsLoop(fstats, shasRev, srcsRev) {
  return xalPackageUnitSrcsLoopWith(fstats, null, shasRev, srcsRev);
}

/** Extract all lowercase macro names defined inside parsed XAO macro prelude items, returning nil on non-standard items. */
function xalPreludeMacroNamesLoop(items, acc) {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) && symbolp(head(it)))) {
      const tag = stringDowncase(al_str(head(it)));
      if ((al_equal(tag, "xao-pre-item") &&
        pairp(tail(it)) &&
        pairp(tail(tail(it))) &&
        (tail(tail(tail(it))) === null))) {
        const form = nth(2n, it);
        if ((pairp(form) &&
          symbolp(head(form)) &&
          al_equal(stringDowncase(al_str(head(form))), "defmacro") &&
          pairp(tail(form)) &&
          symbolp(nth(1n, form)))) {
          return xalPreludeMacroNamesLoop(tail(items), mapPut(acc, stringDowncase(al_str(nth(1n, form))), true));
        } else {
          return xalPreludeMacroNamesLoop(tail(items), acc);
        }
      } else if ((al_equal(tag, "xao-pre-alias") ||
        (al_equal(tag, "xao-pre-types") && pairp(tail(it)) && (tail(tail(it)) === null)) ||
        (al_equal(tag, "xao-pre-mods") && pairp(tail(it)) && (tail(tail(it)) === null)))) {
        return xalPreludeMacroNamesLoop(tail(items), acc);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Parse cached macro prelude text into a lowercase macro-name set, or return nil to force conservative full expansion. */
/** @caps !try */
function xalPreludeMacroNames(preTxt) {
  const pr = xalDupParse(preTxt);
  if (al_truthy(head(pr))) {
    return xalPreludeMacroNamesLoop(tail(pr), new Map());
  } else {
    return null;
  }
}

/** Conservatively scan a unit's source for defmacro/module/import/__xam_* /escapes/control bytes or any macro name in pmset. */
function xalUnitNeedsMexpLoop(s, i, n, pmset) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 10n) || (c === 9n) || (c === 13n))) {
      return xalUnitNeedsMexpLoop(s, bytesSkipWs(s, al_wrap((i + 1n))), n, pmset);
    } else if ((c < 32n)) {
      return true;
    } else if ((c === 59n)) {
      return xalUnitNeedsMexpLoop(s, xalMacSkipCmt(s, al_wrap((i + 1n)), n), n, pmset);
    } else if ((c === 34n)) {
      return xalUnitNeedsMexpLoop(s, xalMacSkipStr(s, al_wrap((i + 1n)), n), n, pmset);
    } else if (((c === 124n) || (c === 92n))) {
      return true;
    } else if (al_truthy(xalPrescanDelimP(c))) {
      return xalUnitNeedsMexpLoop(s, al_wrap((i + 1n)), n, pmset);
    } else {
      const e = xalPrescanAtomEnd(s, i, n);
      if (((e < n) &&
        ((al_at(s, e) === 124n) ||
          (al_at(s, e) === 92n) ||
          ((al_at(s, e) < 32n) &&
            (!((al_at(s, e) === 9n) || (al_at(s, e) === 10n) || (al_at(s, e) === 13n))))))) {
        return true;
      } else {
        const tok = stringDowncase(al_sub(s, i, e));
        const tl = al_len(tok);
        if ((al_equal(tok, "defmacro") || al_equal(tok, "module") || al_equal(tok, "import"))) {
          return true;
        } else if (((tl >= 6n) && al_truthy(stringEqAt(tok, 0n, "__xam_")))) {
          return true;
        } else if (pmset.has(tok)) {
          return true;
        } else {
          return xalUnitNeedsMexpLoop(s, e, n, pmset);
        }
      }
    }
  }
}

/** Return true if a unit may require xa-xao-expand-unit against prelude macro set pmset (nil pmset forces conservative true). */
function xalUnitNeedsMexpP(src, pmset) {
  if (((pmset === null) || (src === null))) {
    return true;
  } else {
    const n = al_len(src);
    return xalUnitNeedsMexpLoop(src, xalSkipShebang(src, n), n, pmset);
  }
}

/** Compute the content-addressed cache path ('xme_<sha256>.xme') for one macro-expanded unit using narrow keys. */
/** @param {string} cacheDir @param {string} compKey @param {bigint} idx @param {string} srcSha @param {string} typesSha @param {string} macSha @param {string} modsSha @returns {string} */
function xalXmePathNarrow(cacheDir, compKey, idx, srcSha, typesSha, macSha, modsSha) {
  return xalPathJoin(
    cacheDir,
    ("xme_" + xalSha256MultiHex([compKey, "xme6", al_str(idx), srcSha, typesSha, macSha, modsSha]) + ".xme")
  );
}

/** Index `(mname exps typs nullaries macs)` entries of `(xao-pre-mods (...))` into `lowercase-mname -> formatted-entry`. */
function xalIndexPreModEntries(ents, acc) {
  if ((!pairp(ents))) {
    return acc;
  } else {
    const e = head(ents);
    return xalIndexPreModEntries(tail(ents), ((pairp(e) && stringp(head(e))) ? mapPut(acc, stringDowncase(head(e)), formatSexp(e)) : acc));
  }
}

/** Partition parsed macro prelude forms into `(types-sha mod-map all-mods-sha mac-items-sha)` for narrow `.xme` keys. */
function xalSplitPreludeParts(items, typesSha, modMap, allModsSha, macAcc) {
  if ((!pairp(items))) {
    return [typesSha, modMap, allModsSha, xalSha256MultiHex(reverse(macAcc))];
  } else {
    const it = head(items);
    if ((pairp(it) && symbolp(head(it)))) {
      const tag = stringDowncase(al_str(head(it)));
      if ((al_equal(tag, "xao-pre-types") && pairp(tail(it)) && (tail(tail(it)) === null))) {
        return xalSplitPreludeParts(tail(items), xalSha256Hex(formatSexp(it)), modMap, allModsSha, macAcc);
      } else if ((al_equal(tag, "xao-pre-mods") && pairp(tail(it)) && (tail(tail(it)) === null))) {
        return xalSplitPreludeParts(tail(items), typesSha, xalIndexPreModEntries(head(tail(it)), modMap), xalSha256Hex(formatSexp(it)), macAcc);
      } else {
        return xalSplitPreludeParts(tail(items), typesSha, modMap, allModsSha, cons(formatSexp(it), macAcc));
      }
    } else {
      return xalSplitPreludeParts(tail(items), typesSha, modMap, allModsSha, cons(formatSexp(it), macAcc));
    }
  }
}

/** Parse `pre-txt` into its narrow-key prelude components; falls back cleanly to hashing full `pre-txt` if unparsable. */
/** @param {string} preTxt @param {string} preSha @caps !try @returns {readonly unknown[]} */
function xalSplitPrelude(preTxt, preSha) {
  const pr = xalDupParse(preTxt);
  if (al_truthy(head(pr))) {
    return xalSplitPreludeParts(tail(pr), "", new Map(), "", null);
  } else {
    return [preSha, new Map(), preSha, preSha];
  }
}

/**
 * Scan a unit's source for `(module ...)`, `(import M ...)`, and `M/...` references to modules in `mod-map`.
 * Returns `(values has-mod-imp ref-set conservative-p)`.
 */
/** @param {string} s @param {bigint} i @param {bigint} n @param {ReadonlyMap<string, string>} modMap @param {boolean} afterLp @param {boolean} wantImp @param {boolean} hasMi @param {XalStrset} refs */
function xalUnitModRefsLoop(s, i, n, modMap, afterLp, wantImp, hasMi, refs) {
  if ((i >= n)) {
    return [hasMi, refs, null];
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 10n) || (c === 9n) || (c === 13n))) {
      return xalUnitModRefsLoop(s, bytesSkipWs(s, al_wrap((i + 1n))), n, modMap, afterLp, wantImp, hasMi, refs);
    } else if ((c < 32n)) {
      return [true, refs, true];
    } else if ((c === 59n)) {
      return xalUnitModRefsLoop(s, xalMacSkipCmt(s, al_wrap((i + 1n)), n), n, modMap, afterLp, wantImp, hasMi, refs);
    } else if ((c === 34n)) {
      return xalUnitModRefsLoop(s, xalMacSkipStr(s, al_wrap((i + 1n)), n), n, modMap, null, null, hasMi, refs);
    } else if (((c === 124n) || (c === 92n))) {
      return [true, refs, true];
    } else if ((c === 40n)) {
      return xalUnitModRefsLoop(s, al_wrap((i + 1n)), n, modMap, true, null, hasMi, refs);
    } else if (al_truthy(xalPrescanDelimP(c))) {
      return xalUnitModRefsLoop(s, al_wrap((i + 1n)), n, modMap, null, null, hasMi, refs);
    } else {
      const e = xalPrescanAtomEnd(s, i, n);
      if (((e < n) &&
        ((al_at(s, e) === 124n) ||
          (al_at(s, e) === 92n) ||
          ((al_at(s, e) < 32n) &&
            (!((al_at(s, e) === 9n) || (al_at(s, e) === 10n) || (al_at(s, e) === 13n))))))) {
        return [true, refs, true];
      } else {
        const tok = stringDowncase(al_sub(s, i, e));
        const sl = stringFind(tok, "/", 0n);
        const pfx = ((sl > 0n) ? al_sub(tok, 0n, sl) : "");
        const refs1 = (al_truthy(wantImp) ? mapPut(refs, tok, true) : refs);
        const refs2 = (((sl > 0n) && modMap.has(pfx)) ? mapPut(refs1, pfx, true) : refs1);
        const isImp = (al_truthy(afterLp) ? al_equal(tok, "import") : null);
        const isMod = (al_truthy(afterLp) ? al_equal(tok, "module") : null);
        return xalUnitModRefsLoop(s, e, n, modMap, null, isImp, (al_truthy(hasMi) ? hasMi : (al_truthy(isImp) ? isImp : isMod)), refs2);
      }
    }
  }
}

/** Compute narrow `(values unit-types-sha unit-mods-sha)` for one unit against `pre-parts`. */
/** @param {string} src @param {readonly unknown[]} preParts */
function xalUnitNarrowPreShas(src, preParts) {
  const typesSha = al_at(preParts, 0n);
  const modMap = al_at(preParts, 1n);
  const allModsSha = al_at(preParts, 2n);
  const n = al_len(src);
  const [hasMi, refs, consP] = xalUnitModRefsLoop(src, xalSkipShebang(src, n), n, modMap, null, null, null, new Map());
  if ((!al_truthy(hasMi))) {
    return ["", ""];
  } else if (al_truthy(consP)) {
    return [typesSha, allModsSha];
  } else {
    const ks = xalSortStrList(mapKeys(refs));
    const ms = xalRefModEntriesLoop(ks, modMap, null);
    return [typesSha, ((ms === null) ? "" : xalSha256MultiHex(ms))];
  }
}

/** Collect deterministic `"mname:entry"` strings for sorted referenced module names `ks`. */
/** @param {XalStrlist} ks @param {ReadonlyMap<string, string>} modMap @param {XalStrlist} acc @returns {XalStrlist} */
function xalRefModEntriesLoop(ks, modMap, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xalRefModEntriesLoop(tail(ks), modMap, cons((k + ":" + al_map_get_or(modMap, k, "")), acc));
  }
}

/** Return the index of the first `/` byte in `s[i..n)`, or -1 if absent. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xalFirstSlash(s, i, n) {
  if ((i >= n)) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xalFirstSlash(s, al_wrap((i + 1n)), n);
  }
}

/** Insert lowercased macro name `nm` plus its suffixes after the first and last `/` (if qualified) into `acc`. */
// local
/** @param {string} nm @param {XalStrset} acc @returns {XalStrset} */
function xalPreAddMacName(nm, acc) {
  const low = stringDowncase(nm);
  const n = al_len(low);
  const a1 = mapPut(acc, low, true);
  const sf = xalFirstSlash(low, 0n, n);
  const a2 = (
    ((sf > 0n) && (al_wrap((sf + 1n)) < n))
      ? mapPut(a1, al_sub(low, al_wrap((sf + 1n)), n), true)
      : a1
  );
  const sl = xalXifLastSlash(low, 0n, n, -1n);
  if (((sl > 0n) && (al_wrap((sl + 1n)) < n) && (!(sl === sf)))) {
    return mapPut(a2, al_sub(low, al_wrap((sl + 1n)), n), true);
  } else {
    return a2;
  }
}

/** Insert all exported macro names of one module `mnm` into `acc` (both `mnm/mac` and bare `mac`). */
// local
/** @param {string} mnm @param {XalStrset} acc @returns {XalStrset} */
function xalPreAddModMacs(mnm, macs, acc) {
  if ((!pairp(macs))) {
    return acc;
  } else {
    const m = head(macs);
    return xalPreAddModMacs(mnm, tail(macs), (stringp(m) ? xalPreAddMacName((mnm + "/" + m), acc) : acc));
  }
}

/** Collect all exported macro names from `(xao-pre-mods (...))` entries into `acc`. */
// local
/** @param {XalStrset} acc @returns {XalStrset} */
function xalPreCollectModsMacs(ms, acc) {
  if ((!pairp(ms))) {
    return acc;
  } else {
    const e = head(ms);
    const mnm = ((pairp(e) && stringp(head(e))) ? stringDowncase(head(e)) : "");
    const macs = ((pairp(e) && (xalListLen(e) >= 5n)) ? nth(4n, e) : null);
    return xalPreCollectModsMacs(tail(ms), (((al_len(mnm) > 0n) && pairp(macs)) ? xalPreAddModMacs(mnm, macs, acc) : acc));
  }
}

/**
 * Scan parsed prelude forms to build a header-only prelude `(xao-pre-types + xao-pre-mods)` and the complete set of
 * prelude macro names (qualified and bare); fails closed returning nil on `xao-pre-alias`, non-`__xam_` helper defs,
 * or any unrecognized prelude form.
 */
// local
/** @param {XalStrset} mnames @param {boolean} hasItems */
function xalPreHdrScan(items, hdrRev, mnames, hasItems) {
  if ((items === null)) {
    if ((al_truthy(hasItems) && (!(hdrRev === null)))) {
      return [xalFormatSexpLines(reverse(hdrRev), null), mnames];
    } else {
      return null;
    }
  } else {
    const it = head(items);
    if ((pairp(it) && symbolp(head(it)))) {
      const tag = stringDowncase(al_str(head(it)));
      if ((al_equal(tag, "xao-pre-types") && pairp(tail(it)) && (tail(tail(it)) === null))) {
        return xalPreHdrScan(tail(items), cons(it, hdrRev), mnames, hasItems);
      } else if ((al_equal(tag, "xao-pre-mods") && pairp(tail(it)) && (tail(tail(it)) === null))) {
        return xalPreHdrScan(tail(items), cons(it, hdrRev), xalPreCollectModsMacs(head(tail(it)), mnames), hasItems);
      } else if ((al_equal(tag, "xao-pre-item") &&
        pairp(tail(it)) &&
        pairp(tail(tail(it))) &&
        (tail(tail(tail(it))) === null))) {
        const fm = nth(2n, it);
        if ((pairp(fm) && symbolp(head(fm)) && pairp(tail(fm)) && symbolp(nth(1n, fm)))) {
          const ft = stringDowncase(al_str(head(fm)));
          const fn = stringDowncase(al_str(nth(1n, fm)));
          if (al_equal(ft, "defmacro")) {
            return xalPreHdrScan(tail(items), hdrRev, xalPreAddMacName(fn, mnames), true);
          } else if (((al_equal(ft, "def") || al_equal(ft, "def-") || al_equal(ft, "defun")) &&
            (al_len(fn) >= 6n) &&
            al_truthy(stringEqAt(fn, 0n, "__xam_")))) {
            return xalPreHdrScan(tail(items), hdrRev, mnames, true);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Build `#(hdr-pre-txt mnames)` for macro-free unit fast-path expansion, or nil to stay on the full prelude. */
// local
/** @param {string} preTxt @caps !try */
function xalPreHdrInfo(preTxt) {
  const pr = xalDupParse(preTxt);
  if (al_truthy(head(pr))) {
    return xalPreHdrScan(tail(pr), null, new Map(), null);
  } else {
    return null;
  }
}

/** Return true when `tok` (or its suffix after its first or last `/`) matches a prelude macro name in `mnames`. */
// local
/** @param {string} tok @param {bigint} tl @param {XalStrset} mnames @returns {boolean} */
function xalTokHitsMacP(tok, tl, mnames) {
  if (mnames.has(tok)) {
    return true;
  } else {
    const sf = xalFirstSlash(tok, 0n, tl);
    if ((sf <= 0n)) {
      return null;
    } else {
      return (
        ((al_wrap((sf + 1n)) < tl) && mnames.has(al_sub(tok, al_wrap((sf + 1n)), tl)))
          ? true
          : (() => {
            const sl = xalXifLastSlash(tok, 0n, tl, -1n);
            return (
              al_bool((sl > sf)) &&
              (al_bool((al_wrap((sl + 1n)) < tl)) && al_bool(mnames.has(al_sub(tok, al_wrap((sl + 1n)), tl))))
            );
          })()
      );
    }
  }
}

/**
 * Fail-closed lexical scan testing whether a unit may invoke any prelude macro in `mnames` in head position `(<mac> ...)`
 * (or in any position if the unit uses `(->> ...)` or `(progn ...)`), or contains `defmacro`, `macroexpand`,
 * `load`/`include`/`require`, `__xam_*`, `|...|`, `#|`, `\`, or control bytes. Non-head tokens like return-type `->`
 * never trigger false positives unless `(->> ...)` or `(progn ...)` also appears.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrset} mnames @param {boolean} afterLp @param {boolean} hasThr @param {boolean} anyHit @returns {boolean} */
function xalUnitUsesPreMacrosLoop(s, i, n, mnames, afterLp, hasThr, anyHit) {
  if ((i >= n)) {
    return (al_truthy(hasThr) ? anyHit : null);
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 10n) || (c === 9n) || (c === 13n))) {
      return xalUnitUsesPreMacrosLoop(s, bytesSkipWs(s, al_wrap((i + 1n))), n, mnames, afterLp, hasThr, anyHit);
    } else if ((c < 32n)) {
      return true;
    } else if ((c === 59n)) {
      return xalUnitUsesPreMacrosLoop(s, xalMacSkipCmt(s, al_wrap((i + 1n)), n), n, mnames, afterLp, hasThr, anyHit);
    } else if ((c === 34n)) {
      return xalUnitUsesPreMacrosLoop(s, xalMacSkipStr(s, al_wrap((i + 1n)), n), n, mnames, null, hasThr, anyHit);
    } else if (((c === 35n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 124n))) {
      return true;
    } else if (((c === 124n) || (c === 92n))) {
      return true;
    } else if (((c === 44n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 64n))) {
      return xalUnitUsesPreMacrosLoop(s, al_wrap((i + 2n)), n, mnames, null, hasThr, anyHit);
    } else if ((c === 40n)) {
      return xalUnitUsesPreMacrosLoop(s, al_wrap((i + 1n)), n, mnames, true, hasThr, anyHit);
    } else if (al_truthy(xalPrescanDelimP(c))) {
      return xalUnitUsesPreMacrosLoop(s, al_wrap((i + 1n)), n, mnames, null, hasThr, anyHit);
    } else {
      const e = xalPrescanAtomEnd(s, i, n);
      if (((e < n) &&
        ((al_at(s, e) === 124n) ||
          (al_at(s, e) === 92n) ||
          ((al_at(s, e) < 32n) &&
            (!((al_at(s, e) === 9n) || (al_at(s, e) === 10n) || (al_at(s, e) === 13n))))))) {
        return true;
      } else {
        const tok = stringDowncase(al_sub(s, i, e));
        const tl = al_len(tok);
        const mhit = xalTokHitsMacP(tok, tl, mnames);
        if ((al_equal(tok, "defmacro") || al_equal(tok, "macroexpand"))) {
          return true;
        } else if ((al_truthy(afterLp) &&
          (al_equal(tok, "load") || al_equal(tok, "include") || al_equal(tok, "require")))) {
          return true;
        } else if (((tl >= 6n) && al_truthy(stringEqAt(tok, 0n, "__xam_")))) {
          return true;
        } else if ((al_truthy(mhit) && (al_truthy(afterLp) || al_truthy(hasThr)))) {
          return true;
        } else if ((al_truthy(afterLp) && (al_equal(tok, "->>") || al_equal(tok, "progn")))) {
          if (al_truthy(anyHit)) {
            return true;
          } else {
            return xalUnitUsesPreMacrosLoop(s, e, n, mnames, null, true, null);
          }
        } else {
          return xalUnitUsesPreMacrosLoop(s, e, n, mnames, null, hasThr, (al_truthy(anyHit) ? anyHit : mhit));
        }
      }
    }
  }
}

/** Return true if `src` may reference any macro in `mnames` (nil `mnames` forces conservative true). */
// local
/** @param {unknown} src @returns {boolean} */
function xalUnitUsesPreMacrosP(src, mnames) {
  if (((mnames === null) || (src === null))) {
    return true;
  } else {
    const n = al_len(src);
    return xalUnitUsesPreMacrosLoop(src, xalSkipShebang(src, n), n, mnames, null, null, null);
  }
}

/**
 * Probe HMAC-authenticated .xme expanded units (keyed narrowly on imported module sigs + macro items, using the
 * header-only prelude `hdr-ctx` for provably macro-free units to avoid JIT-compiling unused prelude macros) and enqueue parallel 'mexp' jobs for misses.
 */
/** @param {XalVeclist} fstats @param {XalStrlist} srcShas @param {XalStrlist} srcs @param {string} prePath @param {string} preSha @param {readonly unknown[]} preParts @param {string} compKey @param {string} cacheDir @param {string} compilerBin @param {string} secret @param {XalStrset} queued @param {XalVeclist} jobsRev @param {readonly unknown[]} entriesRev @param {boolean} needHdr @caps (!fs-ro !try) */
function xalXmeCollectLoopEx(fstats, srcShas, srcs, pmset, prePath, preSha, preParts, hdrCtx, compKey, cacheDir, compilerBin, secret, queued, jobsRev, entriesRev, needHdr) {
  if ((fstats === null)) {
    return [reverse(jobsRev), reverse(entriesRev), needHdr];
  } else {
    const fs = head(fstats);
    const idx = al_at(fs, 0n);
    const p = al_at(fs, 1n);
    const sz = al_at(fs, 2n);
    const h16 = al_at(fs, 4n);
    const srcSha = head(srcShas);
    const src = head(srcs);
    if ((!(al_truthy(xalUnitNeedsMexpP(src, pmset))))) {
      return xalXmeCollectLoopEx(tail(fstats), tail(srcShas), tail(srcs), pmset, prePath, preSha, preParts, hdrCtx, compKey, cacheDir, compilerBin, secret, queued, jobsRev, cons(cons(null, fs), entriesRev), needHdr);
    } else {
      const [uTypesSha, uModsSha] = xalUnitNarrowPreShas(src, preParts);
      const useHdr = (
        al_bool((!(hdrCtx === null))) &&
        al_bool((!(al_truthy(xalUnitUsesPreMacrosP(src, al_at(hdrCtx, 2n))))))
      );
      const effMacSha = (al_truthy(useHdr) ? "nomac" : al_at(preParts, 3n));
      const effPrePath = (al_truthy(useHdr) ? al_at(hdrCtx, 0n) : prePath);
      const effPreSha = (al_truthy(useHdr) ? al_at(hdrCtx, 1n) : preSha);
      const xp = xalXmePathNarrow(cacheDir, compKey, idx, srcSha, uTypesSha, effMacSha, uModsSha);
      const need = (al_bool((!queued.has(xp))) && al_bool((!(al_truthy(xalAuthenticP(secret, xp))))));
      const queued2 = (al_truthy(need) ? mapPut(queued, xp, true) : queued);
      const jobs2 = (
        al_truthy(need)
          ? cons(
            [
              sym("mexp"),
              compilerBin,
              p,
              effPrePath,
              [cacheDir, idx, h16, srcSha, effPreSha, compKey],
              xp,
              sz,
              secret
            ],
            jobsRev
          )
          : jobsRev
      );
      return xalXmeCollectLoopEx(tail(fstats), tail(srcShas), tail(srcs), pmset, prePath, preSha, preParts, hdrCtx, compKey, cacheDir, compilerBin, secret, queued2, jobs2, cons(cons(true, xp), entriesRev), (al_truthy(needHdr) ? needHdr : (al_truthy(need) ? useHdr : null)));
    }
  }
}

/** Probe HMAC-authenticated .xme expanded units (compatibility wrapper without header-only prelude fast path). */
/** @param {XalVeclist} fstats @param {XalStrlist} srcShas @param {XalStrlist} srcs @param {string} prePath @param {string} preSha @param {readonly unknown[]} preParts @param {string} compKey @param {string} cacheDir @param {string} compilerBin @param {string} secret @param {XalStrset} queued @param {XalVeclist} jobsRev @param {readonly unknown[]} entriesRev @caps (!fs-ro !try) */
function xalXmeCollectLoop(fstats, srcShas, srcs, pmset, prePath, preSha, preParts, compKey, cacheDir, compilerBin, secret, queued, jobsRev, entriesRev) {
  const [jobs, entries, _nh] = xalXmeCollectLoopEx(fstats, srcShas, srcs, pmset, prePath, preSha, preParts, null, compKey, cacheDir, compilerBin, secret, queued, jobsRev, entriesRev, null);
  return [jobs, entries];
}

/**
 * Authenticate and hash cached .xme expanded units while collecting per-unit wave-defined macro and unqualified
 * import owners from each authenticated `.xme` header and passing skipped no-op unit fstats through directly.
 */
/** @param {readonly unknown[]} entries @param {string} secret @param {bigint} idx @param {XalStrlist} pathsRev @param {XalVeclist} fstatsRev @param {ReadonlyMap<string, bigint>} mowners @param {ReadonlyMap<string, bigint>} iowners @caps (!fs-ro !try) */
function xalXmeLoadFstats(entries, secret, idx, pathsRev, fstatsRev, mowners, iowners) {
  if ((entries === null)) {
    return [reverse(pathsRev), reverse(fstatsRev), mowners, iowners, null];
  } else {
    const ent = head(entries);
    if ((head(ent) === null)) {
      const fs = tail(ent);
      return xalXmeLoadFstats(tail(entries), secret, al_wrap((idx + 1n)), cons(al_at(fs, 1n), pathsRev), cons(fs, fstatsRev), mowners, iowners);
    } else {
      const xp = tail(ent);
      const txt = xalReadAuthentic(secret, xp);
      if ((txt === null)) {
        return [null, null, new Map(), new Map(), ("Cannot read cached macro expansion: " + xp)];
      } else {
        const meta = xalParseXmeMeta(txt);
        if ((meta === null)) {
          return [null, null, new Map(), new Map(), ("Malformed cached macro expansion metadata: " + xp)];
        } else {
          return xalXmeLoadFstats(tail(entries), secret, al_wrap((idx + 1n)), cons(xp, pathsRev), cons([idx, xp, al_len(txt), 0n, xalHash16(txt)], fstatsRev), xalPutOwner(head(meta), idx, mowners), xalPutOwner(tail(meta), idx, iowners));
        }
      }
    }
  }
}

/** Compute the per-unit prelude slice cache path (`xpu_<sha256>.xpu`), mixing unit index only when `defmacro` may appear. */
/** @param {string} cacheDir @param {string} compKey @param {bigint} idx @param {string} srcSha @param {boolean} mayMac @returns {string} */
function xalUprePath(cacheDir, compKey, idx, srcSha, mayMac) {
  const parts = (al_truthy(mayMac) ? [compKey, "xpu4", al_str(idx), srcSha] : [compKey, "xpu4", srcSha]);
  return xalPathJoin(cacheDir, ("xpu_" + xalSha256MultiHex(parts) + ".xpu"));
}

/** Validate and parse one cached `(xao-unit-pre types mods has-exp self-items need-full pub-defs ext-refs)` record. */
/** @param {string} txt @caps !try */
function xalParseUpre(txt) {
  const r = tryParseLisp(txt);
  if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)) && (tail(al_at(r, 1n)) === null))) {
    const f = head(al_at(r, 1n));
    if ((pairp(f) &&
      al_truthy(xalXifProperListP(f)) &&
      (xalListLen(f) === 8n) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "xao-unit-pre"))) {
      return f;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Clean up temporary files created by a failed or aborted `'upre` job. */
/** @param {readonly unknown[]} job @param {string} ts @caps !fs */
function xalCleanupUpreTmps(job, ts) {
  const meta = al_at(job, 4n);
  const cdir = al_at(meta, 0n);
  const idx = al_at(meta, 1n);
  const suffix = ("p" + al_str(idx) + "_" + ts + ".aln");
  sysUnlink(xalPathJoin(cdir, (".tmp_upresrc_" + suffix)));
  sysUnlink(xalPathJoin(cdir, (".tmp_upreout_" + suffix)));
  return xalCleanupAtomicTmps(al_at(job, 5n), ("upre" + al_str(idx)), ts);
}

/** Execute a `'upre` job: verify source, run `xa-xao-unit-prelude-slice`, validate, and HMAC-cache `.xpu`. */
/** @param {readonly unknown[]} job @param {string} ts @caps (!io !fs !exec) */
function xalExecUpreJobNt(job, ts) {
  const comp = al_at(job, 1n);
  const srcPath = al_at(job, 2n);
  const meta = al_at(job, 4n);
  const out = al_at(job, 5n);
  const secret = al_at(job, 7n);
  const cdir = al_at(meta, 0n);
  const idx = al_at(meta, 1n);
  const srcH16 = al_at(meta, 2n);
  const srcSha = al_at(meta, 3n);
  const source = xalReadMatchingSourceNotry(srcPath, srcH16);
  const suffix = ("p" + al_str(idx) + "_" + ts + ".aln");
  const srcTmp = xalPathJoin(cdir, (".tmp_upresrc_" + suffix));
  const outTmp = xalPathJoin(cdir, (".tmp_upreout_" + suffix));
  if (((source === null) || (!(al_equal(xalSha256Hex(source), srcSha))))) {
    return ("Source changed during XAO build: " + srcPath);
  } else {
    bytesWriteFile(source, srcTmp, 420n);
    const res = sysExec(
      [
        comp,
        "--call",
        "xa-xao-unit-prelude-slice",
        "--aln-file-arg",
        srcTmp,
        "--arg",
        al_str(idx),
        "--format-program",
        "--out",
        outTmp
      ],
      ""
    );
    const rc = head(res);
    sysUnlink(srcTmp);
    if ((!(rc === 0n))) {
      sysUnlink(outTmp);
      if (al_truthy(xalXao6MissingErrP(head(tail(res)), nth(2n, res)))) {
        return "__xal_upre_unsupported__";
      } else {
        return bytesConcat(
          [
            "Compiler failed for ",
            srcPath,
            " (prelude slice, rc=",
            al_str(rc),
            "):\nstdout: ",
            xalTailStr(head(tail(res)), 800n),
            "\nstderr: ",
            xalTailStr(nth(2n, res), 800n)
          ]
        );
      }
    } else {
      const st = sysStat(outTmp);
      if (((st === null) || (head(st) <= 0n))) {
        sysUnlink(outTmp);
        return ("Compiler produced empty prelude slice for " + srcPath);
      } else {
        const txt = readFile(outTmp);
        sysUnlink(outTmp);
        if ((xalParseUpre(txt) === null)) {
          return ("Compiler produced malformed prelude slice for " + srcPath);
        } else if (al_truthy(xalAtomicWriteAuthTs(secret, txt, out, 420n, ("upre" + al_str(idx)), ts))) {
          return null;
        } else {
          return ("Failed writing prelude slice for " + srcPath);
        }
      }
    }
  }
}

/** Probe cached per-unit `.xpu` slices and queue parallel `'upre` jobs for misses. */
/** @param {XalVeclist} fstats @param {XalStrlist} srcShas @param {XalStrlist} srcs @param {string} compKey @param {string} cacheDir @param {string} compilerBin @param {string} secret @param {XalStrset} queued @param {XalVeclist} jobsRev @param {readonly unknown[]} entriesRev @caps (!fs-ro !try) */
function xalUpreCollectLoop(fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, queued, jobsRev, entriesRev) {
  if ((fstats === null)) {
    return [reverse(jobsRev), reverse(entriesRev)];
  } else {
    const fs = head(fstats);
    const idx = al_at(fs, 0n);
    const p = al_at(fs, 1n);
    const sz = al_at(fs, 2n);
    const h16 = al_at(fs, 4n);
    const srcSha = head(srcShas);
    const src = head(srcs);
    const xp = xalUprePath(cacheDir, compKey, idx, srcSha, xalMayHaveDefmacroP(src));
    const hit = xalReadAuthentic(secret, xp);
    if (al_truthy(hit)) {
      return xalUpreCollectLoop(tail(fstats), tail(srcShas), tail(srcs), compKey, cacheDir, compilerBin, secret, queued, jobsRev, cons(cons(sym("hit"), hit), entriesRev));
    } else {
      const need = al_bool((!queued.has(xp)));
      const queued2 = (al_truthy(need) ? mapPut(queued, xp, true) : queued);
      const jobs2 = (
        al_truthy(need)
          ? cons([sym("upre"), compilerBin, p, null, [cacheDir, idx, h16, srcSha], xp, sz, secret], jobsRev)
          : jobsRev
      );
      return xalUpreCollectLoop(tail(fstats), tail(srcShas), tail(srcs), compKey, cacheDir, compilerBin, secret, queued2, jobs2, cons(cons(sym("miss"), xp), entriesRev));
    }
  }
}

/** Merge `(name arity)` type pairs into `tmap` (last definition wins, matching `xa-xao-prescan-types`). */
function xalUpreMergeTypes(ts, tmap) {
  if ((!pairp(ts))) {
    return tmap;
  } else {
    const e = head(ts);
    const nm = ((pairp(e) && stringp(head(e))) ? stringDowncase(head(e)) : "");
    return xalUpreMergeTypes(tail(ts), ((al_len(nm) === 0n) ? tmap : mapPut(tmap, nm, e)));
  }
}

/** Convert a merged type-entry map into a deterministically sorted list of `(name arity)` pairs. */
/** @param {XalStrlist} ks */
function xalUpreTypesList(ks, tmap, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xalUpreTypesList(tail(ks), tmap, cons((tmap.get(head(ks)) ?? null), acc));
  }
}

/** Insert a list of lowercase symbol names into a set map. */
function xalUprePutStrs(xs, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xalUprePutStrs(tail(xs), (stringp(head(xs)) ? mapPut(acc, stringDowncase(head(xs)), true) : acc));
  }
}

/** Insert qualified `mname/exp` names for each module's export list into `pub-set`. */
function xalUprePutModPubs(ms, pubSet) {
  if ((!pairp(ms))) {
    return pubSet;
  } else {
    const e = head(ms);
    const mnm = ((pairp(e) && stringp(head(e))) ? stringDowncase(head(e)) : "");
    const exps = ((pairp(e) && pairp(tail(e))) ? head(tail(e)) : null);
    return xalUprePutModPubs(tail(ms), ((al_len(mnm) === 0n) ? pubSet : xalUprePutModExps(mnm, exps, pubSet)));
  }
}

/** Insert `mnm/exp` and `@t:mnm/exp` entries for one module's export list into `pub-set`. */
/** @param {string} mnm */
function xalUprePutModExps(mnm, exps, pubSet) {
  if ((!pairp(exps))) {
    return pubSet;
  } else {
    return xalUprePutModExps(mnm, tail(exps), (
      stringp(head(exps))
        ? (() => {
          const q = (mnm + "/" + stringDowncase(head(exps)));
          return mapPut(mapPut(pubSet, q, true), ("@t:" + q), true);
        })()
        : pubSet
    ));
  }
}

/** Return true if any external macro reference in `refs` matches a public definition in `pub-set`. */
/** @param {XalStrlist} refs @returns {boolean} */
function xalUpreRefsHitPubP(refs, pubSet) {
  if ((refs === null)) {
    return null;
  } else if (pubSet.has(head(refs))) {
    return true;
  } else {
    return xalUpreRefsHitPubP(tail(refs), pubSet);
  }
}

/** Merge `(mname exps typs nullaries macs)` entries from one unit slice, rejecting duplicate module names. */
function xalUpreMergeMods(ms, seen, accRev) {
  if ((!pairp(ms))) {
    return [seen, accRev, null];
  } else {
    const e = head(ms);
    const nm = ((pairp(e) && stringp(head(e))) ? stringDowncase(head(e)) : "");
    if ((al_len(nm) === 0n)) {
      return xalUpreMergeMods(tail(ms), seen, accRev);
    } else if (seen.has(nm)) {
      return [seen, accRev, ("Module error: duplicate module " + nm)];
    } else {
      return xalUpreMergeMods(tail(ms), mapPut(seen, nm, true), cons(e, accRev));
    }
  }
}

/** Merge self-contained `xao-pre-item`/`xao-pre-alias` items, flagging duplicate exported macro names as `dup-p`. */
function xalUpreMergeItems(items, mseen, accRev, dupP) {
  if ((!pairp(items))) {
    return [mseen, accRev, dupP];
  } else {
    const it = head(items);
    const isMac = (
      pairp(it)
        ? (
          symbolp(head(it))
            ? (
              al_equal(stringDowncase(al_str(head(it))), "xao-pre-item")
                ? (
                  pairp(tail(it))
                    ? (
                      pairp(tail(tail(it)))
                        ? (() => {
                          const fm = nth(2n, it);
                          return (
                            pairp(fm) &&
                            (
                              symbolp(head(fm)) &&
                              (
                                al_equal(stringDowncase(al_str(head(fm))), "defmacro") &&
                                (pairp(tail(fm)) && symbolp(nth(1n, fm)))
                              )
                            )
                          );
                        })()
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
    const mnm = (al_truthy(isMac) ? stringDowncase(al_str(nth(1n, nth(2n, it)))) : "");
    if ((al_truthy(isMac) && mseen.has(mnm))) {
      return xalUpreMergeItems(tail(items), mseen, cons(it, accRev), true);
    } else {
      return xalUpreMergeItems(tail(items), (al_truthy(isMac) ? mapPut(mseen, mnm, true) : mseen), cons(it, accRev), dupP);
    }
  }
}

/** Format a list of S-expressions separated by newlines. */
/** @returns {string} */
function xalFormatSexpLines(xs, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalFormatSexpLines(tail(xs), cons("\n", cons(formatSexp(head(xs)), acc)));
  }
}

/**
 * Load and merge all cached `.xpu` slices; returns `(values status pre-txt err upres-info)` where `upres-info` is
 * `#(upres-list types-list mods-list)` when `status` is `'full`, else nil.
 */
// local
/** @caps (!fs-ro !try) */
function xalUpreLoadMergeEx(entries, secret, tmap, mseen, modsRev, macseen, itemsRev, pubSet, extSet, hasExp, needFull, upresRev) {
  if ((entries === null)) {
    const typesList = ((al_len(tmap) === 0n) ? null : xalUpreTypesList(xalSortStrList(mapKeys(tmap)), tmap, null));
    const modsList = reverse(modsRev);
    const hitPub = xalUpreRefsHitPubP(mapKeys(extSet), pubSet);
    if ((al_truthy(needFull) || al_truthy(hitPub))) {
      return [sym("full"), "", null, [reverse(upresRev), typesList, modsList]];
    } else if ((!al_truthy(hasExp))) {
      const i1 = ((modsList === null) ? null : [[sym("xao-pre-mods"), modsList]]);
      const i2 = ((typesList === null) ? i1 : cons([sym("xao-pre-types"), typesList], i1));
      if ((i2 === null)) {
        return [sym("empty"), "", null, null];
      } else {
        return [sym("priv-only"), xalFormatSexpLines(i2, null), null, null];
      }
    } else {
      const i0 = reverse(itemsRev);
      const i1 = ((modsList === null) ? i0 : cons([sym("xao-pre-mods"), modsList], i0));
      const i2 = ((typesList === null) ? i1 : cons([sym("xao-pre-types"), typesList], i1));
      return [sym("ok"), xalFormatSexpLines(i2, null), null, null];
    }
  } else {
    const ent = head(entries);
    const txt = (al_eq(head(ent), sym("hit")) ? tail(ent) : xalReadAuthentic(secret, tail(ent)));
    if ((txt === null)) {
      return [sym("full"), "", ("Cannot read cached prelude slice: " + (al_eq(head(ent), sym("hit")) ? "<hit>" : tail(ent))), null];
    } else {
      const f = xalParseUpre(txt);
      if ((f === null)) {
        return [sym("full"), "", "Malformed cached prelude slice", null];
      } else {
        const tmap2 = xalUpreMergeTypes(nth(1n, f), tmap);
        const [mseen2, mods2, merr] = xalUpreMergeMods(nth(2n, f), mseen, modsRev);
        if (al_truthy(merr)) {
          return [sym("full"), "", merr, null];
        } else {
          const [macseen2, items2, dupP] = xalUpreMergeItems(nth(4n, f), macseen, itemsRev, null);
          const pub2 = xalUprePutModPubs(nth(2n, f), xalUprePutStrs(nth(6n, f), pubSet));
          const ext2 = xalUprePutStrs(nth(7n, f), extSet);
          return xalUpreLoadMergeEx(tail(entries), secret, tmap2, mseen2, mods2, macseen2, items2, pub2, ext2, (al_truthy(hasExp) ? hasExp : al_bool((!(nth(3n, f) === null)))), (al_truthy(needFull) ? needFull : ((!(nth(5n, f) === null)) ? true : dupP)), cons(f, upresRev));
        }
      }
    }
  }
}

/** Insert a lowercased token (plus `@t:` and slash-split components for `mod/sym`) into `tok-set`. */
// local
/** @param {string} tok @param {XalStrset} tokSet @returns {XalStrset} */
function xalPreAddTok(tok, tokSet) {
  const low = stringDowncase(tok);
  const s1 = mapPut(mapPut(tokSet, low, true), ("@t:" + low), true);
  const sl = stringFind(low, "/", 0n);
  if (((sl > 0n) && (al_wrap((sl + 1n)) < al_len(low)))) {
    const mod = al_sub(low, 0n, sl);
    const mem = al_sub(low, al_wrap((sl + 1n)), al_len(low));
    return mapPut(mapPut(mapPut(s1, mod, true), mem, true), ("@t:" + mem), true);
  } else {
    return s1;
  }
}

/** Linearly scan all symbol tokens in Alien source `s` (skipping comments and string literals) into `tok-set`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrset} tokSet @returns {XalStrset} */
function xalPreScanToks(s, i, n, tokSet) {
  if ((i >= n)) {
    return tokSet;
  } else {
    const c = al_at(s, i);
    if (al_truthy(xalIsLispWs(c))) {
      return xalPreScanToks(s, bytesSkipWs(s, i), n, tokSet);
    } else if ((c === 59n)) {
      const nl = bytesFindByte(s, al_wrap((i + 1n)), 10n);
      if ((nl < 0n)) {
        return tokSet;
      } else {
        return xalPreScanToks(s, al_wrap((nl + 1n)), n, tokSet);
      }
    } else if ((c === 34n)) {
      return xalPreScanToks(s, xalSkipLispStr(s, al_wrap((i + 1n)), n), n, tokSet);
    } else if ((c === 124n)) {
      const e = xalSkipBarSym(s, al_wrap((i + 1n)), n);
      const raw = al_sub(s, i, e);
      const nm = xalBarName(raw);
      return xalPreScanToks(s, e, n, ((al_len(nm) > 0n) ? xalPreAddTok(nm, tokSet) : tokSet));
    } else if (((c === 44n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 64n))) {
      return xalPreScanToks(s, al_wrap((i + 2n)), n, tokSet);
    } else if (al_truthy(xalIsLispDelim(c))) {
      return xalPreScanToks(s, al_wrap((i + 1n)), n, tokSet);
    } else {
      const [e, hasUp] = xalScanLispAtom(s, i, n, null);
      const tok = al_sub(s, i, e);
      return xalPreScanToks(s, e, n, (
        (al_len(tok) > 0n)
          ? xalPreAddTok((al_truthy(hasUp) ? stringDowncase(tok) : tok), tokSet)
          : tokSet
      ));
    }
  }
}

/** Return true if any symbol in AST worklist `stk` equals `target` (case-insensitively). */
// local
/** @param {readonly unknown[]} stk @param {string} target @returns {boolean} */
function xalPreAstHasSymP(stk, target) {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((symbolp(x) && (!(x === null)) && al_equal(stringDowncase(al_str(x)), target))) {
      return true;
    } else if (pairp(x)) {
      return xalPreAstHasSymP(cons(head(x), cons(tail(x), rem)), target);
    } else if (vecp(x)) {
      return xalPreAstHasSymP(xalPrePushVec(x, 0n, al_len(x), rem), target);
    } else {
      return xalPreAstHasSymP(rem, target);
    }
  }
}

/** Push vector elements onto an iterative AST worklist. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalPrePushVec(v, i, n, stk) {
  if ((i >= n)) {
    return stk;
  } else {
    return xalPrePushVec(v, al_wrap((i + 1n)), n, cons(al_at(v, i), stk));
  }
}

/** Collect exported names of a `(module ...)` body from its `(export ...)` clauses (`'*` sentinel if wildcard). */
// local
function xalPreModExpSet(body, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "export"))) {
      const syms = tail(f);
      if ((pairp(syms) && symbolp(head(syms)) && al_equal(al_str(head(syms)), "*"))) {
        return sym("star");
      } else {
        return xalPreModExpSet(tail(body), xalPrePutSyms(syms, acc));
      }
    } else {
      return xalPreModExpSet(tail(body), acc);
    }
  }
}

/** Insert lowercased symbols from `syms` into `acc`. */
// local
function xalPrePutSyms(syms, acc) {
  if ((!pairp(syms))) {
    return acc;
  } else {
    const s = head(syms);
    return xalPrePutSyms(tail(syms), ((symbolp(s) && (!(s === null))) ? mapPut(acc, stringDowncase(al_str(s)), true) : acc));
  }
}

/** Push elements of proper or dotted list `xs` onto AST worklist `stk` without treating list tails as call heads. */
// local
/** @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalPrePushList(xs, stk) {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xalPrePushList(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/** True when lowercased call head `hn` can dynamically synthesize symbols from strings at macro-expand time. */
// local
/** @param {string} hn @returns {boolean} */
function xalPreDynSymFnP(hn) {
  return (
    al_equal(hn, "sym") ||
    (
      al_equal(hn, "string-to-symbol") ||
      (al_equal(hn, "parse-lisp") || al_equal(hn, "try-parse-lisp"))
    )
  );
}

/**
 * Return true if AST worklist `stk` calls `sym`/`string-to-symbol`/`parse-lisp`/`try-parse-lisp`
 * (or passes any of them to `apply`/`funcall`), ignoring `sym` in type positions like `((name sym))` or `(list sym)`.
 */
// local
/** @param {readonly unknown[]} stk @returns {boolean} */
function xalPreAstCallsSymP(stk) {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      const hd = head(x);
      if ((symbolp(hd) && (!(hd === null)))) {
        const hn = stringDowncase(al_str(hd));
        if (al_truthy(xalPreDynSymFnP(hn))) {
          return true;
        } else if ((al_equal(hn, "funcall") || al_equal(hn, "apply"))) {
          if ((pairp(tail(x)) &&
            symbolp(head(tail(x))) &&
            (!(head(tail(x)) === null)) &&
            al_truthy(xalPreDynSymFnP(stringDowncase(al_str(head(tail(x)))))))) {
            return true;
          } else {
            return xalPreAstCallsSymP(xalPrePushList(tail(x), rem));
          }
        } else {
          return xalPreAstCallsSymP(xalPrePushList(tail(x), rem));
        }
      } else {
        return xalPreAstCallsSymP(cons(hd, xalPrePushList(tail(x), rem)));
      }
    } else if (vecp(x)) {
      return xalPreAstCallsSymP(xalPrePushVec(x, 0n, al_len(x), rem));
    } else {
      return xalPreAstCallsSymP(rem);
    }
  }
}

/** Verify a macro-bearing unit has no macro-generating `defmacro` and track `(has-priv . has-sym)` across top-level & `(module ...)` forms. */
// local
/** @param {boolean} inMod @param {boolean} hasPriv @param {boolean} hasSym @returns {[boolean, [boolean, boolean]]} */
function xalPreFormsSafeP(forms, expSet, inMod, hasPriv, hasSym) {
  if ((!pairp(forms))) {
    return cons(al_bool((!(al_truthy(hasPriv) && al_truthy(hasSym)))), cons(hasPriv, hasSym));
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xalPreFormsSafeP(tail(forms), expSet, inMod, hasPriv, (al_truthy(hasSym) ? hasSym : xalPreAstCallsSymP([f])));
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") && pairp(tail(f)))) {
        const es = xalPreModExpSet(tail(tail(f)), new Map());
        const sub = xalPreFormsSafeP(tail(tail(f)), es, true, null, null);
        const hp2 = (al_truthy(hasPriv) ? hasPriv : head(tail(sub)));
        const hs2 = (al_truthy(hasSym) ? hasSym : tail(tail(sub)));
        if (((!al_truthy(head(sub))) || (al_truthy(hp2) && al_truthy(hs2)))) {
          return cons(null, cons(true, true));
        } else {
          return xalPreFormsSafeP(tail(forms), expSet, inMod, hp2, hs2);
        }
      } else if (al_equal(hn, "defmacro")) {
        const body = ((pairp(tail(f)) && pairp(tail(tail(f)))) ? tail(tail(tail(f))) : null);
        const mn = (
          (pairp(tail(f)) && symbolp(head(tail(f))) && (!(head(tail(f)) === null)))
            ? stringDowncase(al_str(head(tail(f))))
            : ""
        );
        const isPriv = (
          al_truthy(inMod)
            ? (al_bool((!(al_eq(expSet, sym("star"))))) && al_bool((!expSet.has(mn))))
            : null
        );
        const hp2 = (al_truthy(hasPriv) ? hasPriv : isPriv);
        const hs2 = (al_truthy(hasSym) ? hasSym : xalPreAstCallsSymP([body]));
        if ((al_truthy(xalPreAstHasSymP([body], "defmacro")) || (al_truthy(hp2) && al_truthy(hs2)))) {
          return cons(null, cons(true, true));
        } else {
          return xalPreFormsSafeP(tail(forms), expSet, inMod, hp2, hs2);
        }
      } else {
        const hs2 = (al_truthy(hasSym) ? hasSym : xalPreAstCallsSymP([f]));
        if ((al_truthy(hasPriv) && al_truthy(hs2))) {
          return cons(null, cons(true, true));
        } else {
          return xalPreFormsSafeP(tail(forms), expSet, inMod, hasPriv, hs2);
        }
      }
    }
  }
}

/** Classify unit source `src` for filtered prelude extraction: returns `(cons safe-p (cons has-priv has-sym))`. */
// local
/** @param {string} src @returns {[boolean, [boolean, boolean]]} */
function xalUnitPreSafety(src) {
  if (al_truthy(xalMayHaveDefmacroP(src))) {
    const pr = tryParseLisp(src);
    if (al_eq(al_at(pr, 0n), sym("ok"))) {
      return xalPreFormsSafeP(al_at(pr, 1n), sym("star"), null, null, null);
    } else {
      return cons(null, cons(true, true));
    }
  } else {
    const low = stringDowncase(src);
    if (((stringFind(low, "sym", 0n) < 0n) && (stringFind(low, "parse-lisp", 0n) < 0n))) {
      return cons(true, cons(null, null));
    } else {
      const pr = tryParseLisp(src);
      if (al_eq(al_at(pr, 0n), sym("ok"))) {
        return cons(true, cons(null, xalPreAstCallsSymP(al_at(pr, 1n))));
      } else {
        return cons(null, cons(true, true));
      }
    }
  }
}

/** True when any `(name arity)` pair in `types` matches `tok-set`. */
// local
/** @param {XalStrset} tokSet @returns {boolean} */
function xalPreTypesHitP(ts, tokSet) {
  if ((!pairp(ts))) {
    return null;
  } else if ((pairp(head(ts)) &&
    stringp(head(head(ts))) &&
    al_truthy((() => {
      const nm = stringDowncase(head(head(ts)));
      return (al_bool(tokSet.has(nm)) || al_bool(tokSet.has(("@t:" + nm))));
    })()))) {
    return true;
  } else {
    return xalPreTypesHitP(tail(ts), tokSet);
  }
}

/** True when any module name or exported member in `mods` matches `tok-set`. */
// local
/** @param {XalStrset} tokSet @returns {boolean} */
function xalPreModsHitP(ms, tokSet) {
  if ((!pairp(ms))) {
    return null;
  } else {
    const e = head(ms);
    const mnm = ((pairp(e) && stringp(head(e))) ? stringDowncase(head(e)) : "");
    const exps = ((pairp(e) && pairp(tail(e))) ? head(tail(e)) : null);
    if ((((al_len(mnm) > 0n) && tokSet.has(mnm)) || al_truthy(xalPreModExpsHitP(mnm, exps, tokSet)))) {
      return true;
    } else {
      return xalPreModsHitP(tail(ms), tokSet);
    }
  }
}

/** True when any exported symbol name in `exps` (bare or `mnm/exp`) hits `tok-set`. */
// local
/** @param {string} mnm @param {XalStrset} tokSet @returns {boolean} */
function xalPreModExpsHitP(mnm, exps, tokSet) {
  if ((!pairp(exps))) {
    return null;
  } else if ((stringp(head(exps)) &&
    al_truthy((() => {
      const nm = stringDowncase(head(exps));
      return (
        al_bool(tokSet.has(nm)) ||
        (al_bool(tokSet.has((mnm + "/" + nm))) || al_bool(tokSet.has(("@t:" + mnm + "/" + nm))))
      );
    })()))) {
    return true;
  } else {
    return xalPreModExpsHitP(mnm, tail(exps), tokSet);
  }
}

/** True when any public definition name in `pdefs` hits `tok-set`. */
// local
/** @param {XalStrset} tokSet @returns {boolean} */
function xalPrePdefsHitP(pdefs, tokSet) {
  if ((!pairp(pdefs))) {
    return null;
  } else if ((stringp(head(pdefs)) && tokSet.has(stringDowncase(head(pdefs))))) {
    return true;
  } else {
    return xalPrePdefsHitP(tail(pdefs), tokSet);
  }
}

/** True when cached `.xpu` record `u` exposes any type, module, or public definition referenced in `tok-set`. */
// local
/** @param {XalStrset} tokSet @returns {boolean} */
function xalUpreHitsToksP(u, tokSet) {
  return al_or(
    xalPreTypesHitP(nth(1n, u), tokSet),
    () => al_or(xalPreModsHitP(nth(2n, u), tokSet), () => xalPrePdefsHitP(nth(6n, u), tokSet))
  );
}

/** Build index map `idx -> (cons src upre)` and seed initial macro-active unit indices from verified `.xpu` slices. */
// local
/** @param {XalStrlist} srcs @param {readonly unknown[]} upres @param {bigint} idx @param {ReadonlyMap<bigint, unknown>} umap @param {ReadonlyMap<bigint, boolean>} rset @param {XalIntlist} wl @returns {readonly unknown[]} */
function xalPreSeedActive(srcs, upres, idx, umap, rset, wl) {
  if (((srcs === null) || (upres === null))) {
    return [umap, rset, wl, idx];
  } else {
    const s = head(srcs);
    const u = head(upres);
    const act = (
      al_bool((!(nth(3n, u) === null))) ||
      (pairp(nth(4n, u)) || (al_bool((!(nth(5n, u) === null))) || pairp(nth(7n, u))))
    );
    const umap1 = mapPut(umap, idx, cons(s, u));
    const rset1 = (al_truthy(act) ? mapPut(rset, idx, true) : rset);
    const wl1 = (al_truthy(act) ? cons(idx, wl) : wl);
    return xalPreSeedActive(tail(srcs), tail(upres), al_wrap((idx + 1n)), umap1, rset1, wl1);
  }
}

/** Add exact compiler-computed `ext-refs` from a `need-full = nil` `.xpu` slice into `tok-set`. */
// local
/** @param {XalStrset} tokSet @returns {XalStrset} */
function xalPreAddExtRefs(refs, tokSet) {
  if ((!pairp(refs))) {
    return tokSet;
  } else {
    return xalPreAddExtRefs(tail(refs), (stringp(head(refs)) ? xalPreAddTok(head(refs), tokSet) : tokSet));
  }
}

/** Add every symbol occurring anywhere in AST worklist `stk` (including inside quotes, matching `xa-xao-reach-all-ext` line 996) into `tok-set`. */
// local
/** @param {readonly unknown[]} stk @param {XalStrset} tokSet @returns {XalStrset} */
function xalPreAddAstSyms(stk, tokSet) {
  if ((stk === null)) {
    return tokSet;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((symbolp(x) && (!(x === null)))) {
      return xalPreAddAstSyms(rem, xalPreAddTok(al_str(x), tokSet));
    } else if (pairp(x)) {
      return xalPreAddAstSyms(cons(head(x), cons(tail(x), rem)), tokSet);
    } else if (vecp(x)) {
      return xalPreAddAstSyms(xalPrePushVec(x, 0n, al_len(x), rem), tokSet);
    } else {
      return xalPreAddAstSyms(rem, tokSet);
    }
  }
}

/** Collect imported module names and all symbols inside every `(defmacro ...)` body (for cross-unit macro chains) into `tok-set`. */
// local
/** @param {XalStrset} tokSet @returns {XalStrset} */
function xalPreAddFormImpsMacs(forms, tokSet) {
  if ((!pairp(forms))) {
    return tokSet;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "import") && symbolp(head(tail(f))) && (!(head(tail(f)) === null)))) {
        return xalPreAddFormImpsMacs(tail(forms), mapPut(tokSet, stringDowncase(al_str(head(tail(f)))), true));
      } else if (al_equal(hn, "module")) {
        return xalPreAddFormImpsMacs(tail(forms), xalPreAddFormImpsMacs(tail(tail(f)), tokSet));
      } else if ((al_equal(hn, "defmacro") && pairp(tail(tail(f))))) {
        return xalPreAddFormImpsMacs(tail(forms), xalPreAddAstSyms([tail(tail(tail(f)))], tokSet));
      } else {
        return xalPreAddFormImpsMacs(tail(forms), tokSet);
      }
    } else {
      return xalPreAddFormImpsMacs(tail(forms), tokSet);
    }
  }
}

/** Collect `(import <mod> ...)` names and `defmacro` body symbols of `s` into `tok-set`. */
// local
/** @param {string} s @param {XalStrset} tokSet @returns {XalStrset} */
function xalPreAddSrcImps(s, tokSet) {
  const pr = tryParseLisp(s);
  if (al_eq(al_at(pr, 0n), sym("ok"))) {
    return xalPreAddFormImpsMacs(al_at(pr, 1n), tokSet);
  } else {
    return tokSet;
  }
}

/**
 * Scan tokens of every unit index in `wl` into `tok-set` and check cross-unit filtered-prelude safety `(has-priv, has-sym)`.
 * Units with a complete `.xpu` slice (`need-full = nil`) contribute their exact compiler-computed `ext-refs`
 * plus their imported module names instead of blindly scanning quoted datums (e.g. HTML5 tag lists containing `'main`).
 */
// local
/** @param {XalIntlist} wl @param {ReadonlyMap<bigint, unknown>} umap @param {XalStrset} tokSet @param {boolean} seedP @param {boolean} hasPriv @param {boolean} hasSym @returns {readonly unknown[]} */
function xalPreScanWl(wl, umap, tokSet, seedP, hasPriv, hasSym) {
  if ((wl === null)) {
    return [true, tokSet, hasPriv, hasSym];
  } else {
    const ent = (umap.get(head(wl)) ?? null);
    const s = head(ent);
    const u = tail(ent);
    const sf = xalUnitPreSafety(s);
    const hp2 = (al_truthy(hasPriv) ? hasPriv : head(tail(sf)));
    const hs2 = (al_truthy(hasSym) ? hasSym : tail(tail(sf)));
    if (((!al_truthy(head(sf))) || (al_truthy(hp2) && al_truthy(hs2)))) {
      return [null, tokSet, true, true];
    } else {
      const ts1 = (
        (al_truthy(seedP) && (nth(5n, u) === null))
          ? xalPreAddSrcImps(s, xalPreAddExtRefs(nth(7n, u), tokSet))
          : xalPreScanToks(s, xalSkipShebang(s, al_len(s)), al_len(s), tokSet)
      );
      return xalPreScanWl(tail(wl), umap, ts1, seedP, hp2, hs2);
    }
  }
}

/** Pull any non-`rset` unit `i..n-1` whose `.xpu` intersects `tok-set` into `rset` and `new-wl`. */
// local
/** @param {bigint} i @param {bigint} n @param {ReadonlyMap<bigint, unknown>} umap @param {XalStrset} tokSet @param {ReadonlyMap<bigint, boolean>} rset @param {XalIntlist} newWl @returns {[ReadonlyMap<bigint, boolean>, XalIntlist]} */
function xalPrePullDeps(i, n, umap, tokSet, rset, newWl) {
  if ((i >= n)) {
    return cons(rset, newWl);
  } else if (rset.has(i)) {
    return xalPrePullDeps(al_wrap((i + 1n)), n, umap, tokSet, rset, newWl);
  } else {
    const u = tail((umap.get(i) ?? null));
    if (al_truthy(xalUpreHitsToksP(u, tokSet))) {
      return xalPrePullDeps(al_wrap((i + 1n)), n, umap, tokSet, mapPut(rset, i, true), cons(i, newWl));
    } else {
      return xalPrePullDeps(al_wrap((i + 1n)), n, umap, tokSet, rset, newWl);
    }
  }
}

/** Compute the exact fixed-point syntactic token closure `rset`, or nil when all units are relevant or a macro-generator/dynamic-sym is present. */
// local
/** @param {XalIntlist} wl @param {bigint} n @param {ReadonlyMap<bigint, unknown>} umap @param {XalStrset} tokSet @param {ReadonlyMap<bigint, boolean>} rset @param {boolean} seedP @param {boolean} hasPriv @param {boolean} hasSym @returns {unknown} */
function xalPreClosureLoop(wl, n, umap, tokSet, rset, seedP, hasPriv, hasSym) {
  if ((wl === null)) {
    if ((al_len(rset) < n)) {
      return rset;
    } else {
      return null;
    }
  } else {
    const sc = xalPreScanWl(wl, umap, tokSet, seedP, hasPriv, hasSym);
    if ((!(al_truthy(al_at(sc, 0n))))) {
      return null;
    } else {
      const pr = xalPrePullDeps(0n, n, umap, al_at(sc, 1n), rset, null);
      return xalPreClosureLoop(tail(pr), n, umap, al_at(sc, 1n), head(pr), null, al_at(sc, 2n), al_at(sc, 3n));
    }
  }
}

/** Skip one balanced S-expression starting at `(` at index `i`, returning index after matching `)` or -1. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @returns {bigint} */
function xalPreSkipBalanced(s, i, n, depth) {
  if ((i >= n)) {
    return -1n;
  } else {
    const c = al_at(s, i);
    if (al_truthy(xalIsLispWs(c))) {
      return xalPreSkipBalanced(s, bytesSkipWs(s, i), n, depth);
    } else if ((c === 59n)) {
      const nl = bytesFindByte(s, al_wrap((i + 1n)), 10n);
      if ((nl < 0n)) {
        return -1n;
      } else {
        return xalPreSkipBalanced(s, al_wrap((nl + 1n)), n, depth);
      }
    } else if ((c === 34n)) {
      return xalPreSkipBalanced(s, xalSkipLispStr(s, al_wrap((i + 1n)), n), n, depth);
    } else if ((c === 124n)) {
      return xalPreSkipBalanced(s, xalSkipBarSym(s, al_wrap((i + 1n)), n), n, depth);
    } else if ((c === 40n)) {
      return xalPreSkipBalanced(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)));
    } else if ((c === 41n)) {
      if ((depth <= 1n)) {
        return al_wrap((i + 1n));
      } else {
        return xalPreSkipBalanced(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)));
      }
    } else if (((c === 44n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 64n))) {
      return xalPreSkipBalanced(s, al_wrap((i + 2n)), n, depth);
    } else if (al_truthy(xalIsLispDelim(c))) {
      return xalPreSkipBalanced(s, al_wrap((i + 1n)), n, depth);
    } else {
      const [e, _up] = xalScanLispAtom(s, i, n, null);
      return xalPreSkipBalanced(s, ((e > i) ? e : al_wrap((i + 1n))), n, depth);
    }
  }
}

/** Strip leading `(xao-pre-types ...)` and `(xao-pre-mods ...)` forms from `raw-pre`, returning remaining `items0` text or nil on parse issue. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {unknown} */
function xalPreStripHdrs(s, i, n) {
  const p = bytesSkipWs(s, i);
  if ((p >= n)) {
    return "";
  } else if ((((al_wrap((p + 15n)) <= n) && al_truthy(stringEqAt(s, p, "(xao-pre-types "))) ||
    ((al_wrap((p + 14n)) <= n) && al_truthy(stringEqAt(s, p, "(xao-pre-mods "))))) {
    const end = xalPreSkipBalanced(s, al_wrap((p + 1n)), n, 1n);
    if ((end < 0n)) {
      return null;
    } else {
      return xalPreStripHdrs(s, end, n);
    }
  } else {
    return al_sub(s, p, n);
  }
}

/** Build filtered source list (`src_k` when `k` is in `rset`, `""` otherwise) and narrow memo key parts. */
// local
/** @param {XalStrlist} srcs @param {XalStrlist} shas @param {bigint} idx @param {ReadonlyMap<bigint, boolean>} rset @param {XalStrlist} fsrcsRev @param {XalStrlist} kpartsRev @returns {[XalStrlist, XalStrlist]} */
function xalPreFilterInputs(srcs, shas, idx, rset, fsrcsRev, kpartsRev) {
  if ((srcs === null)) {
    return cons(reverse(fsrcsRev), reverse(kpartsRev));
  } else if (rset.has(idx)) {
    return xalPreFilterInputs(tail(srcs), tail(shas), al_wrap((idx + 1n)), rset, cons(head(srcs), fsrcsRev), cons((al_str(idx) + ":" + head(shas)), kpartsRev));
  } else {
    return xalPreFilterInputs(tail(srcs), tail(shas), al_wrap((idx + 1n)), rset, cons("", fsrcsRev), kpartsRev);
  }
}

/** Extract or reuse the filtered macro prelude memo over relevant subset `rset`, then splice full `.xpu` types/mods headers. */
// local
/** @param {ReadonlyMap<bigint, boolean>} rset @param {readonly unknown[]} allTypes @param {readonly unknown[]} allMods @param {XalStrlist} userPaths @param {XalVeclist} fstats @param {XalStrlist} srcShas @param {XalStrlist} srcs @param {string} compKey @param {string} cacheDir @param {string} compilerBin @param {string} secret @param {bigint} nw @param {string} ts @caps (!io !fs !exec !actors !try) */
function xalPrepareMacroFstatsFiltered(rset, allTypes, allMods, userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts) {
  const fi = xalPreFilterInputs(srcs, srcShas, 0n, rset, null, null);
  const fsrcs = head(fi);
  const memoPath = xalPathJoin(
    cacheDir,
    ("xmq_" + xalSha256MultiHex(cons(compKey, cons("xmpq2", cons(al_str(xalListLen(srcs)), tail(fi))))) + ".xmq")
  );
  const memo = xalReadAuthentic(secret, memoPath);
  const [rawPre, perr] = (
  (!(memo === null))
    ? [memo, null]
    : (() => {
      const [pt, err] = xalExtractMacroPrelude(fsrcs, compilerBin, cacheDir, ts);
      if (al_truthy(err)) {
        return [null, err];
      } else {
        const mw = xaTry(
          (() => {
            return xalAtomicWriteAuthTs(secret, pt, memoPath, 420n, "xmq", ts);
          })
        );
        if ((al_eq(al_at(mw, 0n), sym("ok")) && al_truthy(al_at(mw, 1n)))) {
          null;
        } else {
          xalCleanupAtomicTmps(memoPath, "xmq", ts);
        }
        return [pt, null];
      }
    })()
);
  if (al_truthy(perr)) {
    return [null, null, "", new Map(), new Map(), perr];
  } else if ((al_len(rawPre) === 0n)) {
    return xalMacroFstatsFromPrelude("", userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
  } else {
    const itemsTxt = xalPreStripHdrs(rawPre, 0n, al_len(rawPre));
    if ((itemsTxt === null)) {
      return xalPrepareMacroFstatsFull(userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
    } else if ((al_len(itemsTxt) === 0n)) {
      return xalMacroFstatsFromPrelude("", userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
    } else {
      const tHdr = ((allTypes === null) ? "" : (formatSexp([sym("xao-pre-types"), allTypes]) + "\n"));
      const mHdr = ((allMods === null) ? "" : (formatSexp([sym("xao-pre-mods"), allMods]) + "\n"));
      const preTxt = bytesConcat([tHdr, mHdr, itemsTxt]);
      return xalMacroFstatsFromPrelude(preTxt, userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
    }
  }
}

/**
 * When any manifest file has a defmacro, build or assemble the prelude from cached per-unit slices (falling back to
 * filtered or whole-manifest extraction only when exported macros reference manifest-defined helpers/overrides or macro generators)
 * and expand affected units in parallel (.xme).
 */
/** @caps (!io !fs !exec !actors !try) */
function xalPrepareMacroFstatsWith(userPaths, fstats, srcMap, compKey, cacheDir, compilerBin, secret, nw) {
  const [hasMac, herr] = xalAnyHasDefmacroLoopWith(fstats, srcMap);
  if (al_truthy(herr)) {
    return [null, null, null, "", new Map(), new Map(), herr];
  } else if ((hasMac === null)) {
    return [userPaths, fstats, srcMap, "", new Map(), new Map(), null];
  } else {
    const [srcShas, srcs, cerr] = xalPackageUnitSrcsLoopWith(fstats, srcMap, null, null);
    if (al_truthy(cerr)) {
      return [null, null, null, "", new Map(), new Map(), cerr];
    } else {
      const ts = al_str(sysTimeNs());
      const [ujobs, uentries] = xalUpreCollectLoop(fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, new Map(), null, null);
      const uerr = xalRunCompileJobs(ujobs, nw);
      if ((al_truthy(uerr) && al_equal(uerr, "__xal_upre_unsupported__"))) {
        const [effP, effF, preTxt, xmeM, xmeI, err] = xalPrepareMacroFstatsFull(userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
        return [effP, effF, ((al_len(preTxt) === 0n) ? srcMap : null), preTxt, xmeM, xmeI, err];
      } else if (al_truthy(uerr)) {
        return [null, null, null, "", new Map(), new Map(), uerr];
      } else {
        const [ust, preTxt, merr, uinfo] = xalUpreLoadMergeEx(uentries, secret, new Map(), new Map(), null, new Map(), null, new Map(), new Map(), null, null, null);
        if (al_truthy(merr)) {
          return [null, null, null, "", new Map(), new Map(), merr];
        } else if (al_eq(ust, sym("empty"))) {
          return [userPaths, fstats, srcMap, "", new Map(), new Map(), null];
        } else if ((al_eq(ust, sym("ok")) || al_eq(ust, sym("priv-only")))) {
          const [effP, effF, pt, xmeM, xmeI, err] = xalMacroFstatsFromPrelude(preTxt, userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
          return [effP, effF, null, pt, xmeM, xmeI, err];
        } else {
          const seed = (
            al_truthy(uinfo)
              ? xalPreSeedActive(srcs, al_at(uinfo, 0n), 0n, new Map(), new Map(), null)
              : null
          );
          const rset = (
            al_truthy(seed)
              ? xalPreClosureLoop(al_at(seed, 2n), al_at(seed, 3n), al_at(seed, 0n), new Map(), al_at(seed, 1n), true, null, null)
              : null
          );
          const [effP, effF, pt, xmeM, xmeI, err] = (
  al_truthy(rset)
    ? xalPrepareMacroFstatsFiltered(rset, al_at(uinfo, 1n), al_at(uinfo, 2n), userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts)
    : xalPrepareMacroFstatsFull(userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts)
);
          return [effP, effF, ((al_len(pt) === 0n) ? srcMap : null), pt, xmeM, xmeI, err];
        }
      }
    }
  }
}

/**
 * Path of the authenticated memo of the macro prelude extracted from one exact ordered list of unit sources: the
 * extraction is a pure function of the compiler and those sources, so a plan miss over unchanged sources (warm objects)
 * skips re-parsing every unit in a compiler process.
 */
/** @param {string} cacheDir @param {string} compKey @param {XalStrlist} srcShas @returns {string} */
function xalPreludeMemoPath(cacheDir, compKey, srcShas) {
  return xalPathJoin(cacheDir, ("xmq_" + xalSha256MultiHex(cons(compKey, cons("xmpq1", srcShas))) + ".xmq"));
}

/** Package the unit sources (one quoted string per unit, in manifest order) as the macro-prelude extractor's input. */
/** @param {XalStrlist} srcs @param {XalStrlist} acc @returns {string} */
function xalPackageAllSrc(srcs, acc) {
  if ((srcs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalPackageAllSrc(tail(srcs), cons("\n", cons(formatSexp(head(srcs)), acc)));
  }
}

/**
 * Run the compiler's whole-manifest macro-prelude extraction over the packaged unit sources, returning
 * (values prelude-text nil) or (values nil error).
 */
/** @param {XalStrlist} srcs @param {string} compilerBin @param {string} cacheDir @param {string} ts @caps (!fs !exec !try) */
function xalExtractMacroPrelude(srcs, compilerBin, cacheDir, ts) {
  const allTmp = xalPathJoin(cacheDir, (".tmp_mall_" + ts + ".aln"));
  const preTmp = xalPathJoin(cacheDir, (".tmp_mpre_out_" + ts + ".aln"));
  const wr = xaTry(
    (() => {
      return bytesWriteFile(xalPackageAllSrc(srcs, null), allTmp, 420n);
    })
  );
  if ((!(al_eq(al_at(wr, 0n), sym("ok"))))) {
    sysUnlink(allTmp);
    return [null, ("Failed writing macro prelude input: " + al_at(wr, 1n))];
  } else {
    const res = sysExec(
      [
        compilerBin,
        "--call",
        "xa-xao-macro-prelude-srcs",
        "--aln-file-arg",
        allTmp,
        "--format-program",
        "--out",
        preTmp
      ],
      ""
    );
    const rc = head(res);
    sysUnlink(allTmp);
    if ((!(rc === 0n))) {
      sysUnlink(preTmp);
      return [null, bytesConcat(
        [
          "Compiler failed extracting manifest macro prelude (rc=",
          al_str(rc),
          "):\nstdout: ",
          xalTailStr(head(tail(res)), 800n),
          "\nstderr: ",
          xalTailStr(nth(2n, res), 800n)
        ]
      )];
    } else {
      const st = sysStat(preTmp);
      if (((st === null) || (head(st) < 0n))) {
        sysUnlink(preTmp);
        return [null, "Compiler produced no macro prelude output"];
      } else {
        const rd = (
          (head(st) === 0n)
            ? [sym("ok"), ""]
            : xaTry(
              (() => {
                return readFile(preTmp);
              })
            )
        );
        sysUnlink(preTmp);
        if ((!(al_eq(al_at(rd, 0n), sym("ok"))))) {
          return [null, ("Failed reading macro prelude output: " + al_at(rd, 1n))];
        } else if ((!(al_eq(al_at(tryParseLisp(al_at(rd, 1n)), 0n), sym("ok"))))) {
          return [null, "Compiler produced malformed manifest macro prelude"];
        } else {
          return [al_at(rd, 1n), null];
        }
      }
    }
  }
}

/** Cache the extracted prelude (.xmp) and expand only the units that use its macros (.xme), in parallel, using narrow per-unit keys. */
/** @param {string} preTxt @param {XalStrlist} userPaths @param {XalVeclist} fstats @param {XalStrlist} srcShas @param {XalStrlist} srcs @param {string} compKey @param {string} cacheDir @param {string} compilerBin @param {string} secret @param {bigint} nw @param {string} ts @caps (!io !fs !exec !actors !try) */
function xalMacroFstatsFromPrelude(preTxt, userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts) {
  if ((al_len(preTxt) === 0n)) {
    return [userPaths, fstats, "", new Map(), new Map(), null];
  } else {
    const preSha = xalSha256MultiHex([compKey, "xmac2", preTxt]);
    const prePath = xalPathJoin(cacheDir, ("xmp_" + preSha + ".xmp"));
    const existingPre = xalReadAuthentic(secret, prePath);
    const preRes = (
      ((!(existingPre === null)) && al_equal(existingPre, preTxt))
        ? [sym("ok"), true]
        : xaTry(
          (() => {
            return xalAtomicWriteAuthTs(secret, preTxt, prePath, 420n, "xmp", ts);
          })
        )
    );
    if ((!(al_eq(al_at(preRes, 0n), sym("ok"))))) {
      xalCleanupAtomicTmps(prePath, "xmp", ts);
      return [null, null, "", new Map(), new Map(), ("Failed writing macro prelude cache: " + prePath + " (" + al_at(preRes, 1n) + ")")];
    } else if ((!(al_truthy(al_at(preRes, 1n))))) {
      return [null, null, "", new Map(), new Map(), ("Failed writing macro prelude cache: " + prePath)];
    } else {
      const pmset = xalPreludeMacroNames(preTxt);
      const preParts = xalSplitPrelude(preTxt, preSha);
      const hinfo = xalPreHdrInfo(preTxt);
      const hdrCtx = (
        (hinfo === null)
          ? null
          : (() => {
            const htxt = al_at(hinfo, 0n);
            const hsha = xalSha256MultiHex([compKey, "xmac2", htxt]);
            const hpath = xalPathJoin(cacheDir, ("xmp_" + hsha + ".xmp"));
            return [hpath, hsha, al_at(hinfo, 1n), htxt];
          })()
      );
      const [jobs, entries, needHdr] = xalXmeCollectLoopEx(fstats, srcShas, srcs, pmset, prePath, preSha, preParts, hdrCtx, compKey, cacheDir, compilerBin, secret, new Map(), null, null, null);
      const hres = (
        (al_truthy(needHdr) && (!(hdrCtx === null)))
          ? (() => {
            const hpath = al_at(hdrCtx, 0n);
            const htxt = al_at(hdrCtx, 3n);
            const exH = xalReadAuthentic(secret, hpath);
            if (((!(exH === null)) && al_equal(exH, htxt))) {
              return [sym("ok"), true];
            } else {
              return xaTry(
                (() => {
                  return xalAtomicWriteAuthTs(secret, htxt, hpath, 420n, "xmh", ts);
                })
              );
            }
          })()
          : [sym("ok"), true]
      );
      if (((!(al_eq(al_at(hres, 0n), sym("ok")))) || (!(al_truthy(al_at(hres, 1n)))))) {
        if (al_truthy(hdrCtx)) {
          xalCleanupAtomicTmps(al_at(hdrCtx, 0n), "xmh", ts);
        }
        return [null, null, "", new Map(), new Map(), "Failed writing header-only macro prelude cache"];
      } else {
        const jerr = xalRunCompileJobs(jobs, nw);
        if (al_truthy(jerr)) {
          return [null, null, "", new Map(), new Map(), jerr];
        } else {
          const [effPaths, effFstats, xmeM, xmeI, lerr] = xalXmeLoadFstats(entries, secret, 0n, null, null, new Map(), new Map());
          if (al_truthy(lerr)) {
            return [null, null, "", new Map(), new Map(), lerr];
          } else {
            return [effPaths, effFstats, preTxt, xmeM, xmeI, null];
          }
        }
      }
    }
  }
}

/** Fallback whole-manifest prelude extraction (used only when a unit has cross-unit macro helpers/generators). */
/** @param {XalStrlist} userPaths @param {XalVeclist} fstats @param {XalStrlist} srcShas @param {XalStrlist} srcs @param {string} compKey @param {string} cacheDir @param {string} compilerBin @param {string} secret @param {bigint} nw @param {string} ts @caps (!io !fs !exec !actors !try) */
function xalPrepareMacroFstatsFull(userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts) {
  const memoPath = xalPreludeMemoPath(cacheDir, compKey, srcShas);
  const memo = xalReadAuthentic(secret, memoPath);
  if ((!(memo === null))) {
    return xalMacroFstatsFromPrelude(memo, userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
  } else {
    const [preTxt, perr] = xalExtractMacroPrelude(srcs, compilerBin, cacheDir, ts);
    if (al_truthy(perr)) {
      return [null, null, "", new Map(), new Map(), perr];
    } else {
      const mw = xaTry(
        (() => {
          return xalAtomicWriteAuthTs(secret, preTxt, memoPath, 420n, "xmq", ts);
        })
      );
      if ((al_eq(al_at(mw, 0n), sym("ok")) && al_truthy(al_at(mw, 1n)))) {
        null;
      } else {
        xalCleanupAtomicTmps(memoPath, "xmq", ts);
      }
      return xalMacroFstatsFromPrelude(preTxt, userPaths, fstats, srcShas, srcs, compKey, cacheDir, compilerBin, secret, nw, ts);
    }
  }
}

/**
 * When any manifest file has a defmacro, extract (or reuse per-unit slices) shared macro prelude (.xmp) and expand only
 * affected units in parallel (.xme).
 */
/** @param {XalStrlist} userPaths @param {XalVeclist} fstats @param {string} compKey @param {string} cacheDir @param {string} compilerBin @param {string} secret @param {bigint} nw @caps (!io !fs !exec !actors !try) */
function xalPrepareMacroFstats(userPaths, fstats, compKey, cacheDir, compilerBin, secret, nw) {
  const [effP, effF, _sm, preTxt, xmeM, xmeI, err] = xalPrepareMacroFstatsWith(userPaths, fstats, null, compKey, cacheDir, compilerBin, secret, nw);
  return [effP, effF, preTxt, xmeM, xmeI, err];
}

/** Compute each unit's obj-id, externs + XIF1 slice, and content cache key, keeping authenticated hit .xao2 bytes in raws-map and queuing parallel 'user' compile jobs for misses. */
/** @caps (!fs-ro !try) */
function xalPlanUserObjs(origPaths, paths, hashes, sizes, sums, idx, compilerBin, compilerKey, cacheDir, secret, gmap, umap, cmap, modSigMap, globalDeclsH16, ictx, tgtTag, usedIds, x2pathsRev, jobsRev, uhits, umisses, rawsMap) {
  if ((paths === null)) {
    return [reverse(x2pathsRev), reverse(jobsRev), uhits, umisses, rawsMap];
  } else {
    const origPath = head(origPaths);
    const srcPath = head(paths);
    const srcH16 = head(hashes);
    const srcSz = head(sizes);
    const sum_2 = head(sums);
    const baseId = ("o" + xalHash8(origPath) + "_");
    const objId = (usedIds.has(baseId) ? (baseId + al_str(idx) + "_") : baseId);
    const nused = mapPut(usedIds, objId, true);
    const cbin = al_at(sum_2, 5n);
    const pbin = al_at(sum_2, 10n);
    const ibin = al_at(sum_2, 6n);
    const xms = xalXifModsFor(idx, cbin, pbin, ibin, ictx);
    const xcbin = ((al_len(al_at(xms, 2n)) === 0n) ? cbin : (cbin + al_at(xms, 2n)));
    const extsRaw = (
      (al_len(ibin) === 0n)
        ? xalCollectExternsBin(xcbin, 0n, al_len(xcbin), gmap, umap, cmap, null)
        : (() => {
          const selfSigs = xalCollectTbinSet(al_at(sum_2, 4n), 0n, al_len(al_at(sum_2, 4n)), new Map());
          const em0 = xalCollectExternsMap(xcbin, 0n, al_len(xcbin), gmap, umap, cmap, new Map());
          const em1 = xalCollectImportExterns(ibin, 0n, al_len(ibin), modSigMap, selfSigs, em0);
          return xalMapToAlist(mapKeys(em1), em1, null);
        })()
    );
    const selfrec = ((al_at(ictx, 0n)).get(idx) ?? null);
    const exts = xalSortByCarStr(
      xalXifDropSelf(
        xalTgenAddExterns(extsRaw, al_at(xms, 3n)),
        xalXifSelfNames(al_at(selfrec, 2n), new Map()),
        null
      )
    );
    const extBytes = (xalFormatExterns(exts) + xalXifItemsWithPins(xalXifTextOf(xms, xcbin, ictx), xalXifPinFor(ictx, idx)));
    const keyParts = (
      (al_len(globalDeclsH16) === 0n)
        ? [compilerKey, "xif5", objId, srcH16, extBytes]
        : [compilerKey, "xif5", objId, srcH16, extBytes, globalDeclsH16]
    );
    const key16 = xalHash16Multi(keyParts);
    const rawStem = xalStripExt(xalPathBasename(origPath));
    const stem = xalSafeStem(rawStem, ("eng" + al_str(idx)));
    const x2path = xalPathJoin(cacheDir, (stem + "_" + key16 + ".xao2"));
    const rawHit = xalReadAuthentic(secret, x2path);
    if (al_truthy(rawHit)) {
      return xalPlanUserObjs(tail(origPaths), tail(paths), tail(hashes), tail(sizes), tail(sums), al_wrap((idx + 1n)), compilerBin, compilerKey, cacheDir, secret, gmap, umap, cmap, modSigMap, globalDeclsH16, ictx, tgtTag, nused, cons(x2path, x2pathsRev), jobsRev, al_wrap((uhits + 1n)), umisses, mapPut(rawsMap, x2path, rawHit));
    } else {
      const tcMode = (pairp(tgtTag) ? tail(tgtTag) : "");
      const realTgt = (pairp(tgtTag) ? head(tgtTag) : tgtTag);
      const job = [
        sym("user"),
        compilerBin,
        srcPath,
        objId,
        [stem, extBytes, cacheDir, idx, srcH16, origPath, realTgt, tcMode],
        x2path,
        srcSz,
        secret
      ];
      return xalPlanUserObjs(tail(origPaths), tail(paths), tail(hashes), tail(sizes), tail(sums), al_wrap((idx + 1n)), compilerBin, compilerKey, cacheDir, secret, gmap, umap, cmap, modSigMap, globalDeclsH16, ictx, tgtTag, nused, cons(x2path, x2pathsRev), cons(job, jobsRev), uhits, al_wrap((umisses + 1n)), rawsMap);
    }
  }
}

/** Plan all manifest user .xao2 objects using merged signatures, module index, global decl hash, and XIF1 context, returning hit raw bytes in raws-map. */
/** @caps (!fs-ro !try) */
function xalPlanAllObjs(origPaths, paths, hashes, sizes, sums, cfg, rawsMap) {
  const gmap = al_at(cfg, 3n);
  const umap = al_at(cfg, 4n);
  const cmap = al_at(cfg, 5n);
  const tgtTag = al_vec_get_or(cfg, 8n, null);
  const modSigMap = xalBuildModSigMap(sums, gmap, umap, cmap);
  const gdecls = xalCollectGlobalDeclsH16(sums, null, null);
  const r = xalPlanUserObjs(origPaths, paths, hashes, sizes, sums, 0n, al_at(cfg, 0n), al_at(cfg, 1n), al_at(cfg, 2n), al_at(cfg, 6n), gmap, umap, cmap, modSigMap, gdecls, al_at(cfg, 7n), tgtTag, new Map(), null, null, 0n, 0n, rawsMap);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
}

/** Convert nanoseconds to rounded tenths of a millisecond for build timing summaries. */
/** @param {bigint} ns @returns {bigint} */
function xalNsToMs10(ns) {
  return al_wrap(al_div(al_wrap((ns + 50000n)), 100000n));
}

/** Format tenths of a millisecond as '<whole>.<frac>'. */
/** @param {bigint} ms10 @returns {string} */
function xalFmtMs10(ms10) {
  return (al_str(al_wrap(al_div(ms10, 10n))) + "." + al_str(al_mod(ms10, 10n)));
}

/** Clean up an unused preflight staging directory when a build aborts before ELF publication. */
/** @caps !exec */
function xalCleanupStageInfo(stageInfo) {
  if ((al_truthy(stageInfo) && al_eq(al_at(stageInfo, 0n), sym("stage")))) {
    return xalRmEmptyStage(al_at(stageInfo, 1n));
  } else {
    return null;
  }
}

/** Abort a build: drop the preflight staging dir (if any) and return `(values nil err)`. */
// local
/** @caps !exec */
function xalFailStaged(stageInfo, err) {
  xalCleanupStageInfo(stageInfo);
  return [null, err];
}

/** Shared load+link tail for both plan-hit fast path and full incremental build path */
/** @caps (!io !fs !exec !actors !try) */
function xalFinishBuildStaged(allX2s, verifiedRaws, rawsMap, meta, tTot0, scanNs, compNs, stageInfo) {
  const outElf = al_at(meta, 0n);
  const manifestPath = al_at(meta, 1n);
  const compilerBin = al_at(meta, 2n);
  const cacheDir = al_at(meta, 3n);
  const nUser = al_at(meta, 4n);
  const includeStdlib = al_at(meta, 5n);
  const hits = al_at(meta, 6n);
  const missesTot = al_at(meta, 7n);
  const uhits = al_at(meta, 8n);
  const umisses = al_at(meta, 9n);
  const rtHit = al_at(meta, 10n);
  const stdHit = al_at(meta, 11n);
  const nw = al_at(meta, 12n);
  const bssSize = al_at(meta, 13n);
  const tLoad0 = sysTimeNs();
  const effStage = (
    (al_truthy(stageInfo) && al_eq(al_at(stageInfo, 0n), sym("priv")))
      ? [sym("priv"), al_at(stageInfo, 1n), al_str(sysTimeNs())]
      : stageInfo
  );
  const [loaded, lerr] = xalLoadXao2SeqMap(al_at(meta, 14n), allX2s, verifiedRaws, rawsMap, null);
  if (al_truthy(lerr)) {
    return xalFailStaged(stageInfo, lerr);
  } else {
    const rtObj = mapPut(head(loaded), 2n, true);
    const allObjs = cons(rtObj, tail(loaded));
    const loadNs = al_wrap((sysTimeNs() - tLoad0));
    const tLink0 = sysTimeNs();
    const [lstats, lkerr] = xalLinkXaoObjectsStaged(allObjs, outElf, bssSize, nw, effStage);
    if (al_truthy(lkerr)) {
      return xalFailStaged(stageInfo, lkerr);
    } else {
      const linkNs = al_wrap((sysTimeNs() - tLink0));
      const totNs = al_wrap((sysTimeNs() - tTot0));
      return [[
        outElf,
        manifestPath,
        compilerBin,
        cacheDir,
        xalListLen(allObjs),
        nUser,
        includeStdlib,
        hits,
        missesTot,
        uhits,
        umisses,
        rtHit,
        stdHit,
        xalNsToMs10(scanNs),
        xalNsToMs10(compNs),
        xalNsToMs10(loadNs),
        xalNsToMs10(linkNs),
        xalNsToMs10(totNs),
        al_at(lstats, 1n),
        al_at(lstats, 2n),
        al_at(lstats, 3n),
        al_at(lstats, 5n),
        al_at(lstats, 6n),
        al_at(lstats, 7n),
        al_at(lstats, 8n)
      ], null];
    }
  }
}

/**
 * Main incremental build entry: returns (values stats-vec err-or-nil)
 * Reap temp files orphaned by a killed link: ONLY regular, user-owned, non-symlink files named
 * `.tmp_*` directly inside the validated cache dir and older than ALIEN_XAO_TMP_AGE_MIN minutes
 * (default 60; a non-numeric value falls back to 60). Live links keep their temps younger than that.
 */
/** @returns {string} */
function xalReapStaleTmpsScript() {
  return ("age=${ALIEN_XAO_TMP_AGE_MIN:-60}; case \"$age\" in ''|*[!0-9]*) age=60;; esac; " + "if xp_bsd; then (cd -P -- \"$directory\" && /usr/bin/find . ! -name . -prune -type f -user \"$me\" " + "-name '.tmp_*' -mmin \"+$age\" -exec /bin/rm -f -- {} +) 2>/dev/null || true; else " + "/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" " + "-name '.tmp_*' -mmin \"+$age\" -delete 2>/dev/null || true; fi; ");
}

/**
 * Remove cache files of the pre-SHA-256 formats (exact names this tool used to generate, never produced by
 * the current formats): `_sigs_v1..v5.bin`, `_plan_v1.bin`, `<stem>_<16 hex>.xao2` (current objects carry a 64-hex
 * key, so the last `_` is followed by 64 hex digits and cannot match), `xif_<16 hex>.xif`, `xme_<16 hex>.xme`.
 * Every file this tool ever wrote carries an HMAC sidecar `<file>.mac`, so a name match alone is not enough: an
 * old-format file is removed ONLY together with its regular, user-owned, non-symlink sidecar (look-alike user files
 * without a sidecar stay), and an old-format sidecar whose data file is gone is removed as an orphan.
 * Regular, user-owned, non-symlink files directly inside the validated cache dir only.
 */
/** @returns {string} */
function xalReapOldFormatScript() {
  return ("(if xp_bsd; then cd -P -- \"$directory\" || exit 1; set -- -E . ! -name . -prune -type f -user \"$me\"; else " + "set -- \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" -regextype posix-extended; fi; " + "/usr/bin/find \"$@\" -regex '.*/(_sigs_v[1-5][.]bin|_plan_v1[.]bin|[^/]+_[0-9a-f]{16}[.]xao2|xif_[0-9a-f]{16}[.]xif|xme_[0-9a-f]{16}[.]xme)([.]mac)?' " + "-exec /bin/sh -c 'for f; do case \"$f\" in " + "*.mac) d=${f%.mac}; if [ ! -e \"$d\" ] && [ ! -L \"$d\" ]; then /bin/rm -f -- \"$f\"; fi;; " + "*) m=\"$f.mac\"; if [ -f \"$m\" ] && [ ! -L \"$m\" ] && [ -O \"$m\" ]; then /bin/rm -f -- \"$f\" \"$m\"; fi;; " + "esac; done' _ {} +) 2>/dev/null || true; ");
}

/** Return true if string `s` contains `rem` consecutive lowercase hex bytes starting at `i`. */
function xalHexRunP(s, i, rem) {
  if ((rem <= 0n)) {
    return true;
  } else {
    const b = al_at(s, i);
    if ((((b >= 48n) && (b <= 57n)) || ((b >= 97n) && (b <= 102n)))) {
      return xalHexRunP(s, al_wrap((i + 1n)), al_wrap((rem - 1n)));
    } else {
      return null;
    }
  }
}

/** Return true if `s` has `_<16 lowercase hex>` immediately before `end` (matching legacy 16-hex cache keys, not 64-hex SHA-256 keys). */
function xalLegacyHex16BeforeP(s, end) {
  return (
    (end >= 18n)
      ? ((al_at(s, al_wrap((end - 17n))) === 95n) ? xalHexRunP(s, al_wrap((end - 16n)), 16n) : null)
      : null
  );
}

/** Test whether a filename matches a pre-SHA-256 legacy cache file (_sigs_v1..5, _plan_v1, or _<16 hex>.{xao2,xif,xme}[.mac]). */
function xalMayBeLegacyEntryP(name) {
  const n = al_len(name);
  if (((n >= 12n) &&
    al_truthy(stringEqAt(name, 0n, "_sigs_v")) &&
    (al_at(name, 7n) >= 49n) &&
    (al_at(name, 7n) <= 53n))) {
    return true;
  } else if (((n >= 12n) && al_truthy(stringEqAt(name, 0n, "_plan_v1.bin")))) {
    return true;
  } else if (((n >= 23n) && al_truthy(stringEqAt(name, al_wrap((n - 5n)), ".xao2")))) {
    return xalLegacyHex16BeforeP(name, al_wrap((n - 5n)));
  } else if (((n >= 27n) && al_truthy(stringEqAt(name, al_wrap((n - 9n)), ".xao2.mac")))) {
    return xalLegacyHex16BeforeP(name, al_wrap((n - 9n)));
  } else if (((n >= 22n) && al_truthy(stringEqAt(name, al_wrap((n - 4n)), ".xif")))) {
    return xalLegacyHex16BeforeP(name, al_wrap((n - 4n)));
  } else if (((n >= 26n) && al_truthy(stringEqAt(name, al_wrap((n - 8n)), ".xif.mac")))) {
    return xalLegacyHex16BeforeP(name, al_wrap((n - 8n)));
  } else if (((n >= 22n) && al_truthy(stringEqAt(name, al_wrap((n - 4n)), ".xme")))) {
    return xalLegacyHex16BeforeP(name, al_wrap((n - 4n)));
  } else if (((n >= 26n) && al_truthy(stringEqAt(name, al_wrap((n - 8n)), ".xme.mac")))) {
    return xalLegacyHex16BeforeP(name, al_wrap((n - 8n)));
  } else {
    return null;
  }
}

/** Scan sys-readdir entries of a cache directory to decide whether stale-.tmp_ or legacy-format reaping is needed. */
function xalScanReapNeedsLoop(ents, needTmp, needOld) {
  if (((ents === null) || (al_truthy(needTmp) && al_truthy(needOld)))) {
    return [needTmp, needOld];
  } else {
    const nm = head(ents);
    const nt = (al_truthy(needTmp) ? needTmp : ((al_len(nm) >= 5n) ? stringEqAt(nm, 0n, ".tmp_") : null));
    const no = (al_truthy(needOld) ? needOld : xalMayBeLegacyEntryP(nm));
    return xalScanReapNeedsLoop(tail(ents), nt, no);
  }
}

/** Inspect a directory natively with sys-readdir to skip unnecessary reap find subprocesses on clean caches. */
/** @caps (!fs-ro !try) */
function xalCacheReapNeeds(dir) {
  const rd = xaTry(
    (() => {
      return sysReaddir(dir);
    })
  );
  if (al_eq(al_at(rd, 0n), sym("ok"))) {
    return xalScanReapNeedsLoop(al_at(rd, 1n), null, null);
  } else {
    return [true, true];
  }
}

/**
 * POSIX shell snippet verifying every direct child of $directory is a regular, user-owned, non-group/world-writable, nlink==1 file
 * using one batched stat call (<=200 entries) with automatic /usr/bin/find fallback for large directories or concurrent races.
 */
function xalCheckCacheEntriesScript() {
  return ("_ce_find() { if xp_bsd; then for _ce in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do " + "[ -e \"$_ce\" ] || [ -L \"$_ce\" ] || continue; _cs=$(st '%u %a %h %F' \"$_ce\") || return 1; _ce_check || return 1; done; return 0; fi; " + "bad=$(/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 \\( ! -type f -o ! -uid \"$me\" -o -perm /022 -o -links +1 \\) -print -quit); [ -z \"$bad\" ]; }; " + "_ce_check() ( _nl=$(printf '\\n_'); _nl=${_nl%_}; " + "set -f; IFS=$_nl; for _ln in $_cs; do " + "_eu=${_ln%% *}; _r=${_ln#* }; _ea=${_r%% *}; _r=${_r#* }; _eh=${_r%% *}; _ef=${_r#* }; " + "[ \"$_eu\" = \"$me\" ] && [ $((0$_ea & 022)) -eq 0 ] && [ \"$_eh\" = 1 ] && " + "{ [ \"$_ef\" = 'regular file' ] || [ \"$_ef\" = 'regular empty file' ]; } || exit 1; " + "done; ); " + "set --; _cnt=0; _over=0; for _e in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do " + "[ -e \"$_e\" ] || [ -L \"$_e\" ] || continue; _cnt=$((_cnt+1)); if [ \"$_cnt\" -gt 200 ]; then _over=1; break; fi; " + "set -- \"$@\" \"$_e\"; done; if [ \"$_over\" -eq 1 ]; then _ce_find; elif [ $# -gt 0 ]; then " + "if _cs=$(st '%u %a %h %F' \"$@\" 2>/dev/null); then _ce_check; else _ce_find; fi; fi; ");
}

/** Tail-recursively scan a string for disallowed ASCII control bytes (NUL..US or DEL). */
function xalHasBadCtrlLoop(s, i, n) {
  if ((i >= n)) {
    return null;
  } else if (((al_at(s, i) < 32n) || (al_at(s, i) === 127n))) {
    return true;
  } else {
    return xalHasBadCtrlLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Return true if a path contains unsafe ASCII control bytes. */
function xalHasBadCtrlP(s) {
  if ((s === null)) {
    return null;
  } else {
    return xalHasBadCtrlLoop(s, 0n, al_len(s));
  }
}

/** Check whether a path is non-empty and begins with '/'. */
function xalAbsPathP(p) {
  return (al_bool((!(p === null))) && (al_bool((al_len(p) > 0n)) && al_bool((al_at(p, 0n) === 47n))));
}

/** Check whether a path segment list contains "." or ".." dot segments. */
function xalHasDotSegP(segs) {
  if ((segs === null)) {
    return null;
  } else if ((al_equal(head(segs), ".") || al_equal(head(segs), ".."))) {
    return true;
  } else {
    return xalHasDotSegP(tail(segs));
  }
}

/**
 * Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK); an entry that cannot be probed
 * (EACCES, ENOTDIR, ELOOP) counts as one, so prefix walks over user-supplied cache paths fail closed.
 */
/** @caps (!fs-ro !try) */
function xalLstatSymlinkP(p) {
  const st = xalLstatOrErr(p);
  return (
    al_eq(st, sym("err")) ||
    (al_bool((!(st === null))) && al_bool(((nth(2n, st) & 61440n) === 40960n)))
  );
}

/** Check via sys-stat whether a path exists and resolves to a directory. */
/** @caps (!fs-ro !try) */
function xalDirP(p) {
  const st = xalStatQuiet(p);
  return (al_bool((!(st === null))) && al_bool((!(nth(3n, st) === null))));
}

/** Compare needle bytes against haystack starting at byte offset pos. */
function xalMatchAtLoop(hay, pos, needle, j, nlen) {
  if ((j >= nlen)) {
    return true;
  } else if ((al_at(hay, al_wrap((pos + j))) === al_at(needle, j))) {
    return xalMatchAtLoop(hay, pos, needle, al_wrap((j + 1n)), nlen);
  } else {
    return null;
  }
}

/** Scan NUL-delimited KEY=VAL entries in /proc/self/environ for an exact variable name match. */
function xalProcEnvFindLoop(buf, pos, n, name, nlen) {
  if ((pos >= n)) {
    return null;
  } else {
    const nul = bytesFindByte(buf, pos, 0n);
    const end = ((nul < 0n) ? n : nul);
    const elen = al_wrap((end - pos));
    if (((elen > nlen) &&
      (al_at(buf, al_wrap((pos + nlen))) === 61n) &&
      al_truthy(xalMatchAtLoop(buf, pos, name, 0n, nlen)))) {
      return cons(true, al_sub(buf, al_wrap((pos + al_wrap((nlen + 1n)))), end));
    } else {
      return xalProcEnvFindLoop(buf, al_wrap((end + 1n)), n, name, nlen);
    }
  }
}

/** Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent. */
/** @caps (!fs-ro !exec !try) */
function xalGetenv(name) {
  const pr = xaTry(
    (() => {
      return readFile("/proc/self/environ");
    })
  );
  if (al_eq(al_at(pr, 0n), sym("ok"))) {
    const buf = al_at(pr, 1n);
    const hit = xalProcEnvFindLoop(buf, 0n, al_len(buf), name, al_len(name));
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

/** Read physical current working directory via sys-getcwd under xa-try, returning nil on failure. */
/** @caps (!fs-ro !try) */
function xalCurrentDir() {
  const r = xaTry(
    (() => {
      return sysGetcwd();
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && al_truthy(xalAbsPathP(al_at(r, 1n))))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/**
 * Iteratively resolve path segments via sys-lstat and sys-readlink up to 40 symlink hops (matching readlink -f);
 * a component that cannot be probed resolves to nil like a missing one.
 */
/** @caps (!fs-ro !try) */
function xalRealpathFLoop(cur, segs, hops, wantDir) {
  if ((hops > 40n)) {
    return null;
  } else if ((segs === null)) {
    if ((al_truthy(wantDir) &&
      al_truthy((() => {
        const st = xalLstatQuiet(cur);
        return (al_bool((st === null)) || al_bool((nth(3n, st) === null)));
      })()))) {
      return null;
    } else {
      return cur;
    }
  } else {
    const seg = head(segs);
    const rem = tail(segs);
    if ((al_equal(seg, "") || al_equal(seg, "."))) {
      return xalRealpathFLoop(cur, rem, hops, wantDir);
    } else if (al_equal(seg, "..")) {
      const cst = xalLstatQuiet(cur);
      if (((cst === null) || (nth(3n, cst) === null))) {
        return null;
      } else {
        return xalRealpathFLoop(xalAbsParent(cur), rem, hops, wantDir);
      }
    } else {
      const next = (al_equal(cur, "/") ? ("/" + seg) : (cur + "/" + seg));
      const st = xalLstatQuiet(next);
      if (((!(st === null)) && ((nth(2n, st) & 61440n) === 40960n))) {
        const tgt = xalReadlinkQuiet(next);
        if (((tgt === null) || (al_len(tgt) === 0n) || al_truthy(xalHasBadCtrlP(tgt)))) {
          return null;
        } else {
          const ttrail = (al_bool((al_len(tgt) > 1n)) && al_bool((al_at(tgt, al_wrap((al_len(tgt) - 1n))) === 47n)));
          const nwant = ((rem === null) ? (al_truthy(wantDir) ? wantDir : ttrail) : wantDir);
          const tsegs = xalSplitSegs(tgt);
          const base = (al_truthy(xalAbsPathP(tgt)) ? "/" : cur);
          return xalRealpathFLoop(base, append(tsegs, rem), al_wrap((hops + 1n)), nwant);
        }
      } else if ((rem === null)) {
        if ((al_truthy(wantDir) && ((st === null) || (nth(3n, st) === null)))) {
          return null;
        } else {
          return next;
        }
      } else if (((!(st === null)) && (!(nth(3n, st) === null)))) {
        return xalRealpathFLoop(next, rem, hops, wantDir);
      } else {
        return null;
      }
    }
  }
}

/** Resolve canonical absolute path via native syscalls without forking, or return nil on failure. */
/** @caps (!fs-ro !try) */
function xalRealpathF(path) {
  if (((path === null) || (al_len(path) === 0n) || al_truthy(xalHasBadCtrlP(path)))) {
    return null;
  } else {
    const wantDir = (al_bool((al_len(path) > 1n)) && al_bool((al_at(path, al_wrap((al_len(path) - 1n))) === 47n)));
    const absP = (
      al_truthy(xalAbsPathP(path))
        ? path
        : (() => {
          const cwd = xalCurrentDir();
          if ((cwd === null)) {
            return null;
          } else {
            return xalPathJoin(cwd, path);
          }
        })()
    );
    if ((absP === null)) {
      return null;
    } else {
      return xalRealpathFLoop("/", xalSplitSegs(absP), 0n, wantDir);
    }
  }
}

/** Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else physical CWD) or nil. */
/** @caps (!fs-ro !exec !try) */
function xalLogicalCwd() {
  const phys = xalCurrentDir();
  if ((phys === null)) {
    return null;
  } else {
    const pwdRaw = xalGetenv("PWD");
    if (((!(pwdRaw === null)) && al_truthy(xalAbsPathP(pwdRaw)) && (!al_truthy(xalHasBadCtrlP(pwdRaw))))) {
      const pwdClean = xalStripTrailSlashes(pwdRaw);
      if (((!al_truthy(xalHasDotSegP(xalSplitSegs(pwdClean)))) &&
        al_truthy(xalDirP(pwdClean)) &&
        al_equal(xalRealpathF(pwdClean), phys))) {
        return pwdClean;
      } else {
        return phys;
      }
    } else {
      return phys;
    }
  }
}

/** Only the protected Apple /tmp and /var aliases can be crossed by a writable cache path. */
// local
/** @param {string} path @caps !exec @returns {boolean} */
function xalOsLinkP(path) {
  return (
    (al_equal(path, "/tmp") || al_equal(path, "/var")) &&
    al_bool((head(sysExec(["/bin/sh", "-c", (xalBsdHostScript() + "os_lnk \"$1\""), "_", path], "")) === 0n))
  );
}

/** Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it. */
/** @caps (!fs-ro !exec !try) */
function xalWalkAbsSymlinkStack(segs, stk) {
  if ((segs === null)) {
    return null;
  } else {
    const seg = head(segs);
    const rem = tail(segs);
    if ((al_equal(seg, "") || al_equal(seg, "."))) {
      return xalWalkAbsSymlinkStack(rem, stk);
    } else if (al_equal(seg, "..")) {
      return xalWalkAbsSymlinkStack(rem, ((stk === null) ? null : tail(stk)));
    } else {
      const next = ((stk === null) ? ("/" + seg) : (head(stk) + "/" + seg));
      if ((!al_truthy(xalLstatSymlinkP(next)))) {
        return xalWalkAbsSymlinkStack(rem, cons(next, stk));
      } else if (al_truthy(xalOsLinkP(next))) {
        return xalWalkAbsSymlinkStack(rem, [("/private" + next), "/private"]);
      } else {
        return next;
      }
    }
  }
}

/** Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot bypass symlink checks. */
/** @caps (!fs-ro !exec !try) */
function xalCheckAbsSymlinkHit(absPath) {
  return xalWalkAbsSymlinkStack(xalSplitSegs(absPath), null);
}

/** Walk every prefix of a writable cache path (expanding logical $PWD for relative paths) and return the first symlink found. */
/** @caps (!fs-ro !exec !try) */
function xalPathSymlinkHit(path) {
  if (((path === null) || (al_len(path) === 0n))) {
    return null;
  } else if (al_truthy(xalHasBadCtrlP(path))) {
    return path;
  } else {
    const p = xalStripTrailSlashes(path);
    if (al_truthy(xalAbsPathP(p))) {
      return xalCheckAbsSymlinkHit(p);
    } else {
      const lcwd = xalLogicalCwd();
      if ((lcwd === null)) {
        return path;
      } else {
        return xalCheckAbsSymlinkHit(xalPathJoin(lcwd, p));
      }
    }
  }
}

/** Verify symlink-free prefixes, ancestor ownership/permissions, and 0700 private cache directory integrity, then reap stale temps and legacy cache files. */
/** @caps (!fs-ro !exec !try) */
function xalPrepareCacheDir(path) {
  if (((path === null) ||
    (al_len(path) === 0n) ||
    al_truthy(xalHasBadCtrlP(path)) ||
    (!(xalPathSymlinkHit(path) === null)))) {
    return null;
  } else {
    const cpath = xalStripTrailSlashes(path);
    const lst = xalLstatOrErr(cpath);
    if ((al_eq(lst, sym("err")) || (al_truthy(lst) && ((nth(2n, lst) & 61440n) === 40960n)))) {
      return null;
    } else {
      const [needTmp, needOld] = ((al_truthy(lst) && al_truthy(nth(3n, lst))) ? xalCacheReapNeeds(cpath) : [null, null]);
      const check = ("set -eu; umask 077; LC_ALL=C; export LC_ALL; " + xalBsdHostScript() + xalBsdStatScript() + xalBsdRealpathScript() + xalChkPfxScript() + "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$(_rp_m \"$1\"); chk_pfx \"$directory\"; " + xalShMeScript() + xalCheckAncestorsScript() + "[ -d \"$directory\" ] || _mkdir \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; " + "_ds=$(st '%u %a' \"$directory\"); set -- $_ds; [ \"$1\" = \"$me\" ]; { [ \"$2\" = 700 ] || [ \"$2\" = 2700 ]; }; " + xalCheckCacheEntriesScript() + (al_truthy(needTmp) ? xalReapStaleTmpsScript() : "") + (al_truthy(needOld) ? xalReapOldFormatScript() : "") + "printf %s \"$directory\"");
      const res = sysExec(["/bin/sh", "-c", check, "_", cpath], "");
      if ((head(res) === 0n)) {
        return head(tail(res));
      } else {
        return null;
      }
    }
  }
}

/** Strip trailing '/' bytes from a non-root path. */
function xalStripTrailSlashesLoop(p, hi) {
  if (((hi > 1n) && (al_at(p, al_wrap((hi - 1n))) === 47n))) {
    return xalStripTrailSlashesLoop(p, al_wrap((hi - 1n)));
  } else {
    return al_sub(p, 0n, hi);
  }
}

/** Return path with redundant trailing '/' characters removed while preserving "/". */
function xalStripTrailSlashes(p) {
  const n = al_len(p);
  if ((n <= 1n)) {
    return p;
  } else {
    return xalStripTrailSlashesLoop(p, n);
  }
}

/** Tail-recursively split a POSIX path string on '/' into non-empty segments. */
function xalSplitSegsLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    return reverse(((i > start) ? cons(al_sub(s, start, i), acc) : acc));
  } else if ((al_at(s, i) === 47n)) {
    const acc2 = ((i > start) ? cons(al_sub(s, start, i), acc) : acc);
    return xalSplitSegsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), acc2);
  } else {
    return xalSplitSegsLoop(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Split a POSIX path on '/' into non-empty components. */
function xalSplitSegs(s) {
  return xalSplitSegsLoop(s, 0n, al_len(s), 0n, null);
}

/** Pop the last segment of an absolute canonical path, clamping at "/". */
function xalAbsParent(cur) {
  const n = al_len(cur);
  if ((n <= 1n)) {
    return "/";
  } else {
    const idx = xalRfindByte(cur, 47n, al_wrap((n - 1n)));
    if ((idx <= 0n)) {
      return "/";
    } else {
      return al_sub(cur, 0n, idx);
    }
  }
}

/**
 * Walk canonical path segments via sys-lstat and sys-readlink (up to 40 symlink hops), matching realpath -m; a
 * component that cannot be probed (EACCES, ENOTDIR, ELOOP) yields nil, so callers take the /bin/sh fallback.
 */
/** @caps (!fs-ro !try) */
function xalRealpathMLoop(cur, segs, hops) {
  if ((hops > 40n)) {
    return null;
  } else if ((segs === null)) {
    return cur;
  } else {
    const seg = head(segs);
    const rem = tail(segs);
    if ((al_equal(seg, "") || al_equal(seg, "."))) {
      return xalRealpathMLoop(cur, rem, hops);
    } else if (al_equal(seg, "..")) {
      return xalRealpathMLoop(xalAbsParent(cur), rem, hops);
    } else {
      const nextP = (al_equal(cur, "/") ? ("/" + seg) : (cur + "/" + seg));
      const st = xalLstatOrErr(nextP);
      if (al_eq(st, sym("err"))) {
        return null;
      } else if (((!(st === null)) && ((nth(2n, st) & 61440n) === 40960n))) {
        const target = xalReadlinkQuiet(nextP);
        if (((target === null) ||
          (al_len(target) === 0n) ||
          al_truthy(xalHasNulP(target, 0n, al_len(target))))) {
          return null;
        } else {
          const base = ((al_at(target, 0n) === 47n) ? "/" : cur);
          return xalRealpathMLoop(base, append(xalSplitSegs(target), rem), al_wrap((hops + 1n)));
        }
      } else {
        return xalRealpathMLoop(nextP, rem, hops);
      }
    }
  }
}

/**
 * Canonicalize path using native syscalls without forking (matching realpath -m), returning nil on symlink loop, NUL,
 * an unreadable working directory, or a component that cannot be probed.
 */
/** @caps (!fs-ro !try) */
function xalRealpathMissing(path) {
  if (((path === null) || (al_len(path) === 0n) || al_truthy(xalHasNulP(path, 0n, al_len(path))))) {
    return null;
  } else {
    const absP = (
      (al_at(path, 0n) === 47n)
        ? path
        : (() => {
          const cwd = xalCurrentDir();
          if (((cwd === null) || (al_len(cwd) === 0n))) {
            return null;
          } else if (al_equal(cwd, "/")) {
            return ("/" + path);
          } else {
            return (cwd + "/" + path);
          }
        })()
    );
    if ((absP === null)) {
      return null;
    } else {
      return xalRealpathMLoop("/", xalSplitSegs(absP), 0n);
    }
  }
}

/** Natively compute (values out_r out_p out_d) matching xal-sh-resolve-out-script without forking. */
/** @caps (!fs-ro !try) */
function xalResolveOutNative(out) {
  if (((out === null) || (al_len(out) === 0n))) {
    return [null, null, null];
  } else {
    const outR = xalRealpathMissing(out);
    if ((outR === null)) {
      return [null, null, null];
    } else {
      const tpath = xalStripTrailSlashes(out);
      const tn = al_len(tpath);
      const sl = xalRfindByte(tpath, 47n, al_wrap((tn - 1n)));
      if (al_equal(tpath, "/")) {
        return [outR, "/", "/"];
      } else if ((sl >= 0n)) {
        const d = ((sl === 0n) ? "/" : al_sub(tpath, 0n, sl));
        const b = al_sub(tpath, al_wrap((sl + 1n)), tn);
        const outP = xalRealpathMissing(d);
        if ((outP === null)) {
          return [null, null, null];
        } else {
          const outD = (((al_len(b) === 0n) || al_equal(b, ".")) ? outP : (al_equal(b, "..") ? xalRealpathMissing((outP + "/..")) : (al_equal(outP, "/") ? ("/" + b) : (outP + "/" + b))));
          if ((outD === null)) {
            return [null, null, null];
          } else {
            return [outR, outP, outD];
          }
        }
      } else if ((al_equal(tpath, ".") || al_equal(tpath, ".."))) {
        const outP = xalRealpathMissing(".");
        if ((outP === null)) {
          return [null, null, null];
        } else {
          return [outR, outP, outR];
        }
      } else {
        const outP = xalRealpathMissing(".");
        if ((outP === null)) {
          return [null, null, null];
        } else {
          return [outR, outP, (al_equal(outP, "/") ? ("/" + tpath) : (outP + "/" + tpath))];
        }
      }
    }
  }
}

/** Check whether canonical path a equals or lies inside canonical directory b. */
function xalInDirP(a, b) {
  const la = al_len(a);
  const lb = al_len(b);
  if (al_equal(a, b)) {
    return true;
  } else if (al_equal(b, "/")) {
    return true;
  } else if (((la > lb) && al_truthy(stringEqAt(a, 0n, b)) && (al_at(a, lb) === 47n))) {
    return true;
  } else {
    return null;
  }
}

/** Return true only if both stat records exist and match on size, mtime, mode, and is-dir (necessary condition for hardlink -ef). */
function xalStatMayBeEfP(st1, st2) {
  return (
    al_bool((!(st1 === null))) &&
    (
      al_bool((!(st2 === null))) &&
      (
        al_bool((head(st1) === head(st2))) &&
        (
          al_bool((head(tail(st1)) === head(tail(st2)))) &&
          (al_bool((nth(2n, st1) === nth(2n, st2))) && al_equal(nth(3n, st1), nth(3n, st2)))
        )
      )
    )
  );
}

/** Read /proc/self/environ under xa-try, returning the raw NUL-delimited buffer or nil. */
/** @caps (!fs-ro !try) */
function xalReadProcEnv() {
  const r = xaTry(
    (() => {
      return readFile("/proc/self/environ");
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** Scan a NUL-delimited /proc/self/environ buffer for 'KEY=' and return its value or nil. */
function xalEnvGetLoop(buf, pos, n, pfx, plen) {
  if ((pos >= n)) {
    return null;
  } else {
    const nul = bytesFindByte(buf, pos, 0n);
    const end = ((nul < 0n) ? n : nul);
    const nxt = ((nul < 0n) ? n : al_wrap((nul + 1n)));
    if (((al_wrap((end - pos)) >= plen) && al_truthy(stringEqAt(buf, pos, pfx)))) {
      return al_sub(buf, al_wrap((pos + plen)), end);
    } else {
      return xalEnvGetLoop(buf, nxt, n, pfx, plen);
    }
  }
}

/** Look up an environment variable name in a /proc/self/environ buffer, returning nil if absent. */
function xalEnvGet(envBuf, name) {
  if ((envBuf === null)) {
    return null;
  } else {
    const pfx = (name + "=");
    return xalEnvGetLoop(envBuf, 0n, al_len(envBuf), pfx, al_len(pfx));
  }
}

/** Derive (values key-file-path explicit-p) from /proc/self/environ matching xal-cache-secret-script. */
function xalDefaultKeyFromEnv(envBuf) {
  const akf = xalEnvGet(envBuf, "ALIEN_XAO_KEY_FILE");
  if ((al_truthy(akf) && (al_len(akf) > 0n))) {
    return [akf, true];
  } else {
    const xdg = xalEnvGet(envBuf, "XDG_CONFIG_HOME");
    if ((al_truthy(xdg) && (al_len(xdg) > 0n))) {
      return [(xdg + "/alien/xao-cache.key"), null];
    } else {
      const hm = xalEnvGet(envBuf, "HOME");
      if ((al_truthy(hm) && (al_len(hm) > 0n))) {
        return [(hm + "/.config/alien/xao-cache.key"), null];
      } else {
        return [null, null];
      }
    }
  }
}

/** Strip trailing LF bytes from a key file read natively so it matches POSIX $(cat -- "$kf"). */
function xalTrimTrailLf(s, hi) {
  if (((hi > 0n) && (al_at(s, al_wrap((hi - 1n))) === 10n))) {
    return xalTrimTrailLf(s, al_wrap((hi - 1n)));
  } else {
    return al_sub(s, 0n, hi);
  }
}

/** Return the POSIX shell snippet canonicalizing --out-elf into target realpath (out_r), parent realpath (out_p), and symlink-preserving path (out_d). */
/** @returns {string} */
function xalShResolveOutScript() {
  return (xalBsdHostScript() + xalBsdRealpathScript() + "[ -n \"$out\" ] || exit 2; " + "out_r=$(_rp_m \"$out\") || exit 2; t=$out; while [ \"${t%/}\" != \"$t\" ] && [ \"$t\" != \"/\" ]; do t=${t%/}; done; " + "case \"$t\" in /) out_p=/; out_d=/ ;; */*) d=${t%/*}; d=${d:-/}; b=${t##*/}; out_p=$(_rp_m \"$d\") || exit 2; " + "case \"$b\" in ''|.) out_d=$out_p ;; ..) out_d=$(_rp_m \"$out_p/..\") || exit 2 ;; *) out_d=${out_p%/}/$b ;; esac ;; " + ".|..) out_p=$(_rp_m .) || exit 2; out_d=$out_r ;; *) out_p=$(_rp_m .) || exit 2; out_d=${out_p%/}/$t ;; esac; ");
}

/** Turn a tagged cache-alias probe result (key:/plan:/cache:/stage:) into a clear error message. */
/** @param {string} raw @returns {string} */
function xalFormatCacheAlias(raw) {
  if (((al_len(raw) >= 4n) && al_equal(al_sub(raw, 0n, 4n), "key:"))) {
    return ("XAO output aliases the XAO cache key file: " + al_sub(raw, 4n, al_len(raw)));
  } else if (((al_len(raw) >= 5n) && al_equal(al_sub(raw, 0n, 5n), "plan:"))) {
    return ("XAO output aliases the XAO cache plan file: " + al_sub(raw, 5n, al_len(raw)));
  } else if (((al_len(raw) >= 6n) && al_equal(al_sub(raw, 0n, 6n), "cache:"))) {
    return ("XAO output aliases the XAO cache directory or a file inside it: " + al_sub(raw, 6n, al_len(raw)));
  } else if (((al_len(raw) >= 6n) && al_equal(al_sub(raw, 0n, 6n), "stage:"))) {
    return ("XAO output aliases the XAO private staging directory: " + al_sub(raw, 6n, al_len(raw)));
  } else {
    return ("XAO output aliases an XAO cache path: " + raw);
  }
}

/** Shell fallback for xal-output-cache-alias used only on symlink loops, missing /proc/self/environ, or hardlink stat collisions. */
/** @caps !exec */
function xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir) {
  const check = ("out=$1; cdir=$2; kf=$3; pf=$4; sdir=$5; " + xalShResolveOutScript() + "in_dir() { [ \"$1\" = \"$2\" ] && return 0; case \"$2\" in /) return 0;; *) case \"$1\" in \"$2\"/*) return 0;; esac;; esac; return 1; }; " + "same_p() { [ \"$out\" -ef \"$1\" ] && return 0; r=$(_rp_m \"$1\") || exit 2; [ \"$out_r\" = \"$r\" ] || [ \"$out_d\" = \"$r\" ]; }; " + "if [ -z \"$kf\" ]; then " + "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; " + "elif [ -n \"${XDG_CONFIG_HOME:-}\" ]; then kf=$XDG_CONFIG_HOME/alien/xao-cache.key; " + "elif [ -n \"${HOME:-}\" ]; then kf=$HOME/.config/alien/xao-cache.key; fi; fi; " + "if [ -n \"$kf\" ] && same_p \"$kf\"; then printf 'key:%s' \"$kf\" || exit 2; exit 0; fi; " + "if [ -n \"$pf\" ] && same_p \"$pf\"; then printf 'plan:%s' \"$pf\" || exit 2; exit 0; fi; " + "if [ -n \"$cdir\" ]; then cr=$(_rp_m \"$cdir\") || exit 2; " + "if [ \"$out\" -ef \"$cdir\" ] || in_dir \"$out_r\" \"$cr\" || in_dir \"$out_d\" \"$cr\" || in_dir \"$out_p\" \"$cr\"; then printf 'cache:%s' \"$cr\" || exit 2; exit 0; fi; fi; " + "if [ -n \"$sdir\" ]; then sr=$(_rp_m \"$sdir\") || exit 2; " + "if [ \"$out\" -ef \"$sdir\" ] || in_dir \"$out_r\" \"$sr\" || in_dir \"$out_d\" \"$sr\" || in_dir \"$out_p\" \"$sr\"; then printf 'stage:%s' \"$sr\" || exit 2; exit 0; fi; fi; " + "exit 1");
  const res = sysExec(
    [
      "/bin/sh",
      "-c",
      check,
      "_",
      output,
      ((cacheDir === null) ? "" : cacheDir),
      ((keyPath === null) ? "" : keyPath),
      ((planPath === null) ? "" : planPath),
      ((stagingDir === null) ? "" : stagingDir)
    ],
    ""
  );
  if ((head(res) === 0n)) {
    return [xalFormatCacheAlias(head(tail(res))), null];
  } else if ((head(res) === 1n)) {
    return [null, null];
  } else {
    return [null, "Cannot check XAO output against XAO cache paths"];
  }
}

/** Check whether a single target path aliases output natively (returns 'yes, 'no, or 'fallback for hardlink/symlink-loop). */
/** @caps (!fs-ro !try) */
function xalNativeSameP(outR, outD, outSt, target) {
  const tr = xalRealpathMissing(target);
  if ((tr === null)) {
    return sym("fallback");
  } else if ((al_equal(outR, tr) || al_equal(outD, tr))) {
    return sym("yes");
  } else if ((al_truthy(outSt) && al_truthy(xalStatMayBeEfP(outSt, xalStatQuiet(target))))) {
    return sym("fallback");
  } else {
    return sym("no");
  }
}

/** Check whether a directory target aliases or encloses output natively (returns (values 'yes|'no|'fallback canon-dir)). */
/** @caps (!fs-ro !try) */
function xalNativeInDirP(outR, outP, outD, outSt, dir) {
  const dr = xalRealpathMissing(dir);
  if ((dr === null)) {
    return [sym("fallback"), null];
  } else if ((al_truthy(xalInDirP(outR, dr)) ||
    al_truthy(xalInDirP(outD, dr)) ||
    al_truthy(xalInDirP(outP, dr)))) {
    return [sym("yes"), dr];
  } else if ((al_truthy(outSt) && al_truthy(xalStatMayBeEfP(outSt, xalStatQuiet(dir))))) {
    return [sym("fallback"), dr];
  } else {
    return [sym("no"), dr];
  }
}

/**
 * Refuse --out-elf aliasing the cache key file, plan file, cache dir (or any path inside it),
 * or the private staging dir: natively with zero forks, falling back to /bin/sh only on symlink loops or hardlink stat collisions.
 */
/** @caps (!fs-ro !exec !try) */
function xalOutputCacheAlias(output, cacheDir, keyPath, planPath, stagingDir) {
  const [outR, outP, outD] = xalResolveOutNative(output);
  if ((outR === null)) {
    return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir);
  } else {
    const envBuf = (((keyPath === null) || (al_len(keyPath) === 0n)) ? xalReadProcEnv() : null);
    const kf = ((al_truthy(keyPath) && (al_len(keyPath) > 0n)) ? keyPath : ((envBuf === null) ? null : (() => {
      const [dkf, _exp] = xalDefaultKeyFromEnv(envBuf);
      return (al_truthy(dkf) ? dkf : "");
    })()));
    if ((kf === null)) {
      return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir);
    } else {
      const outSt = xalStatQuiet(output);
      const kres = ((al_len(kf) > 0n) ? xalNativeSameP(outR, outD, outSt, kf) : sym("no"));
      if (al_eq(kres, sym("yes"))) {
        return [xalFormatCacheAlias(("key:" + kf)), null];
      } else if (al_eq(kres, sym("fallback"))) {
        return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir);
      } else {
        const pres = (
          (al_truthy(planPath) && (al_len(planPath) > 0n))
            ? xalNativeSameP(outR, outD, outSt, planPath)
            : sym("no")
        );
        if (al_eq(pres, sym("yes"))) {
          return [xalFormatCacheAlias(("plan:" + planPath)), null];
        } else if (al_eq(pres, sym("fallback"))) {
          return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir);
        } else {
          const [cres, cr] = (
  (al_truthy(cacheDir) && (al_len(cacheDir) > 0n))
    ? xalNativeInDirP(outR, outP, outD, outSt, cacheDir)
    : [sym("no"), null]
);
          if (al_eq(cres, sym("yes"))) {
            return [xalFormatCacheAlias(("cache:" + cr)), null];
          } else if (al_eq(cres, sym("fallback"))) {
            return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir);
          } else {
            const [sres, sr] = (
  (al_truthy(stagingDir) && (al_len(stagingDir) > 0n))
    ? xalNativeInDirP(outR, outP, outD, outSt, stagingDir)
    : [sym("no"), null]
);
            if (al_eq(sres, sym("yes"))) {
              return [xalFormatCacheAlias(("stage:" + sr)), null];
            } else if (al_eq(sres, sym("fallback"))) {
              return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir);
            } else {
              return [null, null];
            }
          }
        }
      }
    }
  }
}

/** Check in bounded argv batches (falling back to size 1 on E2BIG) whether --out-elf aliases any build input file. */
/** @param {string} output @param {XalStrlist} inputs @param {bigint} batchSize @caps !exec */
function xalOutputInputAliasLoop(output, inputs, batchSize) {
  if ((inputs === null)) {
    return [null, null];
  } else {
    const [batch, remaining] = xalSplitPrefix(inputs, batchSize, null);
    const check = ("out=$1; shift; " + xalShResolveOutScript() + (
      pairp(tail(batch))
        ? ("check_batch() { resolved=$(_rp_m \"$@\" && printf .) || return; " + "nl='\n'; alias=; for input do case $resolved in *\"$nl\"*) ;; *) return;; esac; " + "in_r=${resolved%%\"$nl\"*}; resolved=${resolved#*\"$nl\"}; " + "if [ -z \"$alias\" ] && { [ \"$out\" -ef \"$input\" ] || [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; }; then alias=$input; fi; " + "done; [ \"$resolved\" = . ] || return; [ -n \"$alias\" ] || exit 1; printf %s \"$alias\" || exit 2; exit 0; }; " + "check_batch \"$@\"; ")
        : ""
    ) + "for input do if [ \"$out\" -ef \"$input\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; " + "in_r=$(_rp_m \"$input\") || exit 2; if [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; done; exit 1");
    const res = sysExec(cons("/bin/sh", cons("-c", cons(check, cons("_", cons(output, batch))))), "");
    if ((head(res) === 0n)) {
      return [head(tail(res)), null];
    } else if ((head(res) === 1n)) {
      return xalOutputInputAliasLoop(output, remaining, batchSize);
    } else if (pairp(tail(batch))) {
      return xalOutputInputAliasLoop(output, inputs, 1n);
    } else {
      return [null, "Cannot check XAO output against build inputs"];
    }
  }
}

/** Scan input paths natively against resolved output path, collecting only hardlink stat-collision candidates for shell -ef verification. */
/** @caps (!fs-ro !try) */
function xalOutputInputAliasNativeLoop(inputs, outR, outD, outSt, needEf) {
  if ((inputs === null)) {
    return [null, reverse(needEf), null];
  } else {
    const inp = head(inputs);
    const inR = xalRealpathMissing(inp);
    if ((inR === null)) {
      return [null, inputs, true];
    } else if ((al_equal(outR, inR) || al_equal(outD, inR))) {
      return [inp, null, null];
    } else if ((al_truthy(outSt) && al_truthy(xalStatMayBeEfP(outSt, xalStatQuiet(inp))))) {
      return xalOutputInputAliasNativeLoop(tail(inputs), outR, outD, outSt, cons(inp, needEf));
    } else {
      return xalOutputInputAliasNativeLoop(tail(inputs), outR, outD, outSt, needEf);
    }
  }
}

/** Verify --out-elf does not alias the compiler binary, manifest, or any manifest source file (zero forks unless hardlink stat match or symlink loop). */
/** @caps (!fs-ro !exec !try) */
function xalOutputInputAlias(output, inputs) {
  const [outR, _outP, outD] = xalResolveOutNative(output);
  if ((outR === null)) {
    return xalOutputInputAliasLoop(output, inputs, 16n);
  } else {
    const [hit, needEf, fullFb] = xalOutputInputAliasNativeLoop(inputs, outR, outD, xalStatQuiet(output), null);
    if (al_truthy(hit)) {
      return [hit, null];
    } else if (al_truthy(fullFb)) {
      return xalOutputInputAliasLoop(output, inputs, 16n);
    } else if ((needEf === null)) {
      return [null, null];
    } else {
      return xalOutputInputAliasLoop(output, inputs, 16n);
    }
  }
}

/**
 * Normalize target triples (x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios,
 * aarch64-apple-ios-sim, x86_64-pc-windows-msvc) or return nil on invalid targets.
 */
/** @param {string} tgt */
function xalNormTarget(tgt) {
  if ((al_equal(tgt, "x86_64-linux") || al_equal(tgt, "x86-64-linux"))) {
    return "x86_64-linux";
  } else if ((al_equal(tgt, "aarch64-linux") ||
    al_equal(tgt, "arm64-linux") ||
    al_equal(tgt, "aarch64") ||
    al_equal(tgt, "arm64"))) {
    return "aarch64-linux";
  } else if ((al_equal(tgt, "aarch64-apple-darwin") ||
    al_equal(tgt, "arm64-darwin") ||
    al_equal(tgt, "macos-arm64") ||
    al_equal(tgt, "arm64-apple-darwin"))) {
    return "aarch64-apple-darwin";
  } else if ((al_equal(tgt, "aarch64-apple-ios") ||
    al_equal(tgt, "arm64-ios") ||
    al_equal(tgt, "arm64-apple-ios"))) {
    return "aarch64-apple-ios";
  } else if ((al_equal(tgt, "aarch64-apple-ios-sim") ||
    al_equal(tgt, "arm64-ios-sim") ||
    al_equal(tgt, "arm64-apple-ios-sim"))) {
    return "aarch64-apple-ios-sim";
  } else if ((al_equal(tgt, "x86_64-pc-windows-msvc") ||
    al_equal(tgt, "x86-64-pc-windows-msvc") ||
    al_equal(tgt, "x86-64-windows") ||
    al_equal(tgt, "x86_64-windows") ||
    al_equal(tgt, "win64"))) {
    return "x86_64-pc-windows-msvc";
  } else {
    return null;
  }
}

