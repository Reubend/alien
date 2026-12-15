// [Alien pure view (js) | 66 fns, 0 structs | 38 effectful]
// effects: sys-exec=23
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Options vec (16 slots):
 * 0:manifest 1:out-elf 2:compiler 3:cache-dir 4:workers 5:bss-size 6:json 7:self-test 8:target 9:tc-mode 10:verify-ir
 * 11:fp-contract ("", "off" or "fast") 12:o2 (bool) 13:acr-mode ("", "acr" or "acr-coop")
 * 14:a64-lse ("", "on" or "off") 15:a64-dotprod ("", "on" or "off")
 * Encode raw string bytes as lowercase hex for collision-free embedding in build-mode cache keys.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrlist} acc @returns {string} */
function xalHexEncodeLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = al_at(s, i);
    return xalHexEncodeLoop(s, al_wrap((i + 1n)), n, cons(xaljHexNibble((b & 15n)), cons(xaljHexNibble(((b >> 4n) & 15n)), acc)));
  }
}

/** True when `s` contains any ASCII control byte (< 32 or DEL) unsafe in `--debug-prefix-map`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xalDbgCtrlP(s, i, n) {
  if ((i >= n)) {
    return null;
  } else if (((al_at(s, i) < 32n) || (al_at(s, i) === 127n))) {
    return true;
  } else {
    return xalDbgCtrlP(s, al_wrap((i + 1n)), n);
  }
}

/** Replace or set the leading typecheck prefix (before the first `+`) in slot 9 of `opts`. */
// local
/** @param {string} cur @param {string} pfx @returns {string} */
function xalTcSetPrefix(cur, pfx) {
  const p = stringFind(cur, "+", 0n);
  if ((p < 0n)) {
    return pfx;
  } else {
    return (pfx + al_sub(cur, p, al_len(cur)));
  }
}

/** Return the leading typecheck prefix (before the first `+`) in slot 9 of `opts`. */
// local
/** @param {string} cur @returns {string} */
function xalTcGetPrefix(cur) {
  const p = stringFind(cur, "+", 0n);
  if ((p < 0n)) {
    return cur;
  } else {
    return al_sub(cur, 0n, p);
  }
}

/** Construct the default CLI options vector expected by xal-parse-cli (slot 4 = 0 selects auto-scaled workers). */
// local
/** @returns {readonly unknown[]} */
function xalDefaultCliOpts() {
  return ["", "", "", "", 0n, 180224n, null, null, "x86_64-linux", "", null, "", null, "", "", ""];
}

/** Parse alien-link CLI flags, validating target, worker count (0..64), BSS size, optimization, ACR, debug, and typecheck mode. */
/** @param {XalStrlist} args @param {readonly unknown[]} opts */
function xalParseCli(args, opts) {
  if ((al_len(opts) < 11n)) {
    return [null, "Internal error: xal-parse-cli requires an 11-slot options vector"];
  } else if ((args === null)) {
    const tcm = al_at(opts, 9n);
    const tgt = al_at(opts, 8n);
    if (((stringFind(tcm, "+dmap:", 0n) >= 0n) && (stringFind(tcm, "+dbg", 0n) < 0n))) {
      return [null, "CLI error: --debug-prefix-map requires -g"];
    } else if (((!(al_equal(al_vec_get_or(opts, 13n, ""), ""))) &&
      (!(al_equal(tgt, "x86_64-linux") || al_equal(tgt, "aarch64-linux"))))) {
      return [null, ("CLI error: --acr / --acr-coop is not supported on --target " + tgt + " in alien-link")];
    } else {
      return [opts, null];
    }
  } else {
    const flag = head(args);
    const rem = tail(args);
    if ((al_equal(flag, "--help") || al_equal(flag, "-h"))) {
      return [sym("help"), null];
    } else if (al_equal(flag, "--self-test")) {
      return xalParseCli(rem, mapPut(opts, 7n, true));
    } else if (al_equal(flag, "--json")) {
      return xalParseCli(rem, mapPut(opts, 6n, true));
    } else if (al_equal(flag, "--verify-ir")) {
      return xalParseCli(rem, mapPut(opts, 10n, true));
    } else if ((al_equal(flag, "-O2") || al_equal(flag, "--O2"))) {
      if ((al_len(opts) < 14n)) {
        return [null, "Internal error: -O2 requires a 14-slot options vector"];
      } else if (al_equal(al_at(opts, 13n), "acr-coop")) {
        return [null, "CLI error: --acr-coop cannot be combined with -O2"];
      } else {
        return xalParseCli(rem, mapPut(opts, 12n, true));
      }
    } else if (al_equal(flag, "--acr")) {
      if ((al_len(opts) < 14n)) {
        return [null, "Internal error: --acr requires a 14-slot options vector"];
      } else if (al_equal(al_at(opts, 13n), "acr-coop")) {
        return [null, "CLI error: --acr cannot be combined with --acr-coop"];
      } else {
        return xalParseCli(rem, mapPut(opts, 13n, "acr"));
      }
    } else if (al_equal(flag, "--acr-coop")) {
      if ((al_len(opts) < 14n)) {
        return [null, "Internal error: --acr-coop requires a 14-slot options vector"];
      } else if (al_equal(al_at(opts, 13n), "acr")) {
        return [null, "CLI error: --acr-coop cannot be combined with --acr"];
      } else if (al_truthy(al_at(opts, 12n))) {
        return [null, "CLI error: --acr-coop cannot be combined with -O2"];
      } else {
        return xalParseCli(rem, mapPut(opts, 13n, "acr-coop"));
      }
    } else if ((al_equal(flag, "--fp-contract=fast") || al_equal(flag, "--fp-contract=off"))) {
      if ((al_len(opts) < 12n)) {
        return [null, "Internal error: --fp-contract requires a 12-slot options vector"];
      } else {
        return xalParseCli(rem, mapPut(opts, 11n, al_sub(flag, 14n, al_len(flag))));
      }
    } else if ((al_equal(flag, "--a64-lse") || al_equal(flag, "--no-a64-lse"))) {
      if ((al_len(opts) < 15n)) {
        return [null, "Internal error: --a64-lse requires a 15-slot options vector"];
      } else {
        return xalParseCli(rem, mapPut(opts, 14n, (al_equal(flag, "--a64-lse") ? "on" : "off")));
      }
    } else if ((al_equal(flag, "--a64-dotprod") || al_equal(flag, "--no-a64-dotprod"))) {
      if ((al_len(opts) < 16n)) {
        return [null, "Internal error: --a64-dotprod requires a 16-slot options vector"];
      } else {
        return xalParseCli(rem, mapPut(opts, 15n, (al_equal(flag, "--a64-dotprod") ? "on" : "off")));
      }
    } else if (al_equal(flag, "--strict-types")) {
      if (al_equal(xalTcGetPrefix(al_at(opts, 9n)), "notc")) {
        return [null, "CLI error: --strict-types cannot be combined with --no-typecheck"];
      } else {
        return xalParseCli(rem, mapPut(opts, 9n, xalTcSetPrefix(al_at(opts, 9n), "strict")));
      }
    } else if (al_equal(flag, "--no-typecheck")) {
      if (al_equal(xalTcGetPrefix(al_at(opts, 9n)), "strict")) {
        return [null, "CLI error: --strict-types cannot be combined with --no-typecheck"];
      } else {
        return xalParseCli(rem, mapPut(opts, 9n, xalTcSetPrefix(al_at(opts, 9n), "notc")));
      }
    } else if ((al_equal(flag, "-g") || al_equal(flag, "--debug-info"))) {
      const cur = al_at(opts, 9n);
      return xalParseCli(rem, mapPut(opts, 9n, ((stringFind(cur, "+dbg", 0n) >= 0n) ? cur : (cur + "+dbg"))));
    } else if (al_equal(flag, "--debug-prefix-map")) {
      if ((rem === null)) {
        return [null, "Missing value for --debug-prefix-map"];
      } else {
        const v = head(rem);
        if ((stringFind(v, "=", 0n) <= 0n)) {
          return [null, ("Invalid --debug-prefix-map (expected OLD=NEW with non-empty OLD): " + v)];
        } else if (al_truthy(xalDbgCtrlP(v, 0n, al_len(v)))) {
          return [null, "Invalid --debug-prefix-map (control characters are not allowed)"];
        } else {
          return xalParseCli(tail(rem), mapPut(opts, 9n, (al_at(opts, 9n) + "+dmap:" + xalHexEncodeLoop(v, 0n, al_len(v), null))));
        }
      }
    } else if (al_equal(flag, "--manifest")) {
      if ((rem === null)) {
        return [null, "Missing value for --manifest"];
      } else {
        return xalParseCli(tail(rem), mapPut(opts, 0n, head(rem)));
      }
    } else if ((al_equal(flag, "--out-elf") || al_equal(flag, "--out"))) {
      if ((rem === null)) {
        return [null, ("Missing value for " + flag)];
      } else {
        return xalParseCli(tail(rem), mapPut(opts, 1n, head(rem)));
      }
    } else if (al_equal(flag, "--compiler")) {
      if ((rem === null)) {
        return [null, "Missing value for --compiler"];
      } else {
        return xalParseCli(tail(rem), mapPut(opts, 2n, head(rem)));
      }
    } else if (al_equal(flag, "--cache-dir")) {
      if ((rem === null)) {
        return [null, "Missing value for --cache-dir"];
      } else {
        return xalParseCli(tail(rem), mapPut(opts, 3n, head(rem)));
      }
    } else if (al_equal(flag, "--target")) {
      if ((rem === null)) {
        return [null, "Missing value for --target"];
      } else {
        const ntgt = xalNormTarget(head(rem));
        if (al_truthy(ntgt)) {
          return xalParseCli(tail(rem), mapPut(opts, 8n, ntgt));
        } else {
          return [null, ("Invalid --target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " + head(rem))];
        }
      }
    } else if (al_equal(flag, "--workers")) {
      if ((rem === null)) {
        return [null, "Missing value for --workers"];
      } else {
        const [w, ok] = xalParseUintSlice(head(rem), 0n, al_len(head(rem)));
        if ((al_truthy(ok) && (w >= 0n) && (w <= 64n))) {
          return xalParseCli(tail(rem), mapPut(opts, 4n, w));
        } else {
          return [null, ("Invalid --workers (must be 0..64): " + head(rem))];
        }
      }
    } else if (al_equal(flag, "--bss-size")) {
      if ((rem === null)) {
        return [null, "Missing value for --bss-size"];
      } else {
        const [b, ok] = xalParseUintSlice(head(rem), 0n, al_len(head(rem)));
        if ((al_truthy(ok) && (b >= 0n) && (b <= 268435456n))) {
          return xalParseCli(tail(rem), mapPut(opts, 5n, b));
        } else {
          return [null, ("Invalid --bss-size (must be 0..268435456): " + head(rem))];
        }
      }
    } else {
      return [null, ("Unknown argument: " + flag)];
    }
  }
}

/** Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte for JSON escaping. */
/** @param {bigint} v @returns {string} */
function xaljHexNibble(v) {
  if ((v < 10n)) {
    return bytesByte(al_wrap((48n + v)));
  } else {
    return bytesByte(al_wrap((87n + v)));
  }
}

/** Escape a special or invalid byte into its JSON string escape sequence. */
/** @param {bigint} cc @returns {string} */
function xaljJsonEscChar(cc) {
  if ((cc === 92n)) {
    return "\\\\";
  } else if ((cc === 34n)) {
    return "\\\"";
  } else if ((cc === 10n)) {
    return "\\n";
  } else if ((cc === 13n)) {
    return "\\r";
  } else if ((cc === 9n)) {
    return "\\t";
  } else {
    return ("\\u00" + xaljHexNibble(((cc >> 4n) & 15n)) + xaljHexNibble((cc & 15n)));
  }
}

/** Check whether byte i is in bounds and within the UTF-8 continuation range [lo, hi]. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xaljContAtP(s, i, n, lo, hi) {
  return (al_bool((i < n)) && (al_bool((al_at(s, i) >= lo)) && al_bool((al_at(s, i) <= hi))));
}

/**
 * Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
 * byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
 * surrogate, > U+10FFFF, truncated, lone continuation).
 */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xaljUtf8Len(s, i, n) {
  const c = al_at(s, i);
  if (((c >= 194n) && (c <= 223n))) {
    if (al_truthy(xaljContAtP(s, al_wrap((i + 1n)), n, 128n, 191n))) {
      return 2n;
    } else {
      return 0n;
    }
  } else if ((c === 224n)) {
    if ((al_truthy(xaljContAtP(s, al_wrap((i + 1n)), n, 160n, 191n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 237n)) {
    if ((al_truthy(xaljContAtP(s, al_wrap((i + 1n)), n, 128n, 159n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if (((c >= 225n) && (c <= 239n))) {
    if ((al_truthy(xaljContAtP(s, al_wrap((i + 1n)), n, 128n, 191n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 240n)) {
    if ((al_truthy(xaljContAtP(s, al_wrap((i + 1n)), n, 144n, 191n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if ((c === 244n)) {
    if ((al_truthy(xaljContAtP(s, al_wrap((i + 1n)), n, 128n, 143n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (((c >= 241n) && (c <= 243n))) {
    if ((al_truthy(xaljContAtP(s, al_wrap((i + 1n)), n, 128n, 191n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xaljContAtP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/**
 * Valid UTF-8 passes through unchanged; every byte of an invalid sequence
 * becomes \u00XX; quote, backslash and controls are escaped.
 */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} seg @param {XalStrlist} acc @returns {string} */
function xaljJsonEscLoop(s, i, n, seg, acc) {
  if ((i >= n)) {
    const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
    return bytesConcat(reverse(acc2));
  } else {
    const cc = al_at(s, i);
    if ((cc < 128n)) {
      if (((cc === 34n) || (cc === 92n) || (cc < 32n))) {
        const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
        return xaljJsonEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xaljJsonEscChar(cc), acc2));
      } else {
        return xaljJsonEscLoop(s, al_wrap((i + 1n)), n, seg, acc);
      }
    } else {
      const ul = xaljUtf8Len(s, i, n);
      if ((ul > 0n)) {
        return xaljJsonEscLoop(s, al_wrap((i + ul)), n, seg, acc);
      } else {
        const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
        return xaljJsonEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xaljJsonEscChar(cc), acc2));
      }
    }
  }
}

/** Wrapper delegating JSON string escaping to the UTF-8-aware xalj-json-esc-loop. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrlist} acc @returns {string} */
function xalJsonEscLoop(s, i, n, acc) {
  return xaljJsonEscLoop(s, i, n, i, acc);
}

/** Format a string as a double-quoted JSON string literal. */
/** @param {string} s @returns {string} */
function xalJsonStr(s) {
  return bytesConcat(["\"", xalJsonEscLoop(s, 0n, al_len(s), null), "\""]);
}

/** Format a Lisp boolean as JSON 'true' or 'false'. */
/** @param {boolean} b @returns {string} */
function xalJsonBool(b) {
  if (al_truthy(b)) {
    return "true";
  } else {
    return "false";
  }
}

/** True when `tgt` uses the archive/object-cache build summary schema (Darwin, iOS, iOS-Sim, Win64). */
// local
/** @param {string} tgt @returns {boolean} */
function xalExtSummaryTargetP(tgt) {
  return (
    al_equal(tgt, "aarch64-apple-darwin") ||
    (
      al_equal(tgt, "aarch64-apple-ios") ||
      (al_equal(tgt, "aarch64-apple-ios-sim") || al_equal(tgt, "x86_64-pc-windows-msvc"))
    )
  );
}

/** Print pretty-printed JSON build statistics (object/archive for Apple/Win64, whole-program -g ELF, or XAO ELF for Linux). */
/** @param {readonly unknown[]} st @caps !io */
function xalPrintBuildJson(st) {
  const tgt = al_vec_get_or(st, 25n, "");
  if (al_equal(tgt, "linux-dbg-elf")) {
    return print(
      bytesConcat(
        [
          "{\n",
          "  \"target\": ",
          xalJsonStr(al_vec_get_or(st, 26n, "")),
          ",\n",
          "  \"cache_mode\": \"whole_program_dbg_elf\",\n",
          "  \"out_elf\": ",
          xalJsonStr(al_at(st, 0n)),
          ",\n",
          "  \"manifest\": ",
          xalJsonStr(al_at(st, 1n)),
          ",\n",
          "  \"compiler\": ",
          xalJsonStr(al_at(st, 2n)),
          ",\n",
          "  \"cache_dir\": ",
          xalJsonStr(al_at(st, 3n)),
          ",\n",
          "  \"total_modules\": ",
          al_str(al_at(st, 4n)),
          ",\n",
          "  \"elf_hit\": ",
          xalJsonBool(al_at(st, 11n)),
          ",\n",
          "  \"hits\": ",
          al_str(al_at(st, 7n)),
          ",\n",
          "  \"misses\": ",
          al_str(al_at(st, 8n)),
          ",\n",
          "  \"scan_ms\": ",
          xalFmtMs10(al_at(st, 13n)),
          ",\n",
          "  \"compile_ms\": ",
          xalFmtMs10(al_at(st, 14n)),
          ",\n",
          "  \"link_ms\": ",
          xalFmtMs10(al_at(st, 16n)),
          ",\n",
          "  \"total_ms\": ",
          xalFmtMs10(al_at(st, 17n)),
          ",\n",
          "  \"elf_bytes\": ",
          al_str(al_at(st, 18n)),
          "\n",
          "}"
        ]
      )
    );
  } else if (al_truthy(xalExtSummaryTargetP(tgt))) {
    return print(
      bytesConcat(
        [
          "{\n",
          "  \"target\": ",
          xalJsonStr(tgt),
          ",\n",
          "  \"out_path\": ",
          xalJsonStr(al_at(st, 0n)),
          ",\n",
          "  \"manifest\": ",
          xalJsonStr(al_at(st, 1n)),
          ",\n",
          "  \"compiler\": ",
          xalJsonStr(al_at(st, 2n)),
          ",\n",
          "  \"cache_dir\": ",
          xalJsonStr(al_at(st, 3n)),
          ",\n",
          "  \"total_modules\": ",
          al_str(al_at(st, 4n)),
          ",\n",
          "  \"mod_parse_hits\": ",
          al_str(al_at(st, 7n)),
          ",\n",
          "  \"mod_parse_misses\": ",
          al_str(al_at(st, 8n)),
          ",\n",
          "  \"obj_hit\": ",
          xalJsonBool(al_at(st, 11n)),
          ",\n",
          "  \"scan_ms\": ",
          xalFmtMs10(al_at(st, 13n)),
          ",\n",
          "  \"compile_ms\": ",
          xalFmtMs10(al_at(st, 14n)),
          ",\n",
          "  \"link_ms\": ",
          xalFmtMs10(al_at(st, 16n)),
          ",\n",
          "  \"total_ms\": ",
          xalFmtMs10(al_at(st, 17n)),
          ",\n",
          "  \"out_bytes\": ",
          al_str(al_at(st, 18n)),
          ",\n",
          "  \"obj_bytes\": ",
          al_str(al_at(st, 19n)),
          ",\n",
          "  \"link_plan\": ",
          xalJsonStr(al_vec_get_or(st, 26n, "")),
          "\n",
          "}"
        ]
      )
    );
  } else {
    return print(
      bytesConcat(
        [
          "{\n",
          "  \"out_elf\": ",
          xalJsonStr(al_at(st, 0n)),
          ",\n",
          "  \"manifest\": ",
          xalJsonStr(al_at(st, 1n)),
          ",\n",
          "  \"compiler\": ",
          xalJsonStr(al_at(st, 2n)),
          ",\n",
          "  \"cache_dir\": ",
          xalJsonStr(al_at(st, 3n)),
          ",\n",
          "  \"total_objects\": ",
          al_str(al_at(st, 4n)),
          ",\n",
          "  \"user_objects\": ",
          al_str(al_at(st, 5n)),
          ",\n",
          "  \"include_stdlib\": ",
          xalJsonBool(al_at(st, 6n)),
          ",\n",
          "  \"hits\": ",
          al_str(al_at(st, 7n)),
          ",\n",
          "  \"misses\": ",
          al_str(al_at(st, 8n)),
          ",\n",
          "  \"user_hits\": ",
          al_str(al_at(st, 9n)),
          ",\n",
          "  \"user_misses\": ",
          al_str(al_at(st, 10n)),
          ",\n",
          "  \"rt_hit\": ",
          xalJsonBool(al_at(st, 11n)),
          ",\n",
          "  \"stdlib_hit\": ",
          xalJsonBool(al_at(st, 12n)),
          ",\n",
          "  \"scan_ms\": ",
          xalFmtMs10(al_at(st, 13n)),
          ",\n",
          "  \"compile_ms\": ",
          xalFmtMs10(al_at(st, 14n)),
          ",\n",
          "  \"load_ms\": ",
          xalFmtMs10(al_at(st, 15n)),
          ",\n",
          "  \"link_ms\": ",
          xalFmtMs10(al_at(st, 16n)),
          ",\n",
          "  \"total_ms\": ",
          xalFmtMs10(al_at(st, 17n)),
          ",\n",
          "  \"elf_bytes\": ",
          al_str(al_at(st, 18n)),
          ",\n",
          "  \"code_bytes\": ",
          al_str(al_at(st, 19n)),
          ",\n",
          "  \"data_bytes\": ",
          al_str(al_at(st, 20n)),
          ",\n",
          "  \"symbols\": ",
          al_str(al_at(st, 21n)),
          ",\n",
          "  \"exports\": ",
          al_str(al_at(st, 22n)),
          ",\n",
          "  \"rel32\": ",
          al_str(al_at(st, 23n)),
          ",\n",
          "  \"rel64\": ",
          al_str(al_at(st, 24n)),
          "\n",
          "}"
        ]
      )
    );
  }
}

/** Print a concise single-line human-readable build summary with size, cache hits, and stage timings. */
/** @param {readonly unknown[]} st @caps !io */
function xalPrintBuildText(st) {
  const tgt = al_vec_get_or(st, 25n, "");
  if (al_equal(tgt, "linux-dbg-elf")) {
    return print(
      bytesConcat(
        [
          "Built ",
          al_at(st, 0n),
          " (",
          al_str(al_at(st, 18n)),
          " B, ",
          al_str(al_at(st, 4n)),
          " modules, whole-program -g ELF cache ",
          (al_truthy(al_at(st, 11n)) ? "hit" : "miss"),
          ") in ",
          xalFmtMs10(al_at(st, 17n)),
          " ms (scan=",
          xalFmtMs10(al_at(st, 13n)),
          ", compile=",
          xalFmtMs10(al_at(st, 14n)),
          ", link=",
          xalFmtMs10(al_at(st, 16n)),
          ")"
        ]
      )
    );
  } else if (al_truthy(xalExtSummaryTargetP(tgt))) {
    return print(
      bytesConcat(
        [
          "Built ",
          al_at(st, 0n),
          " (",
          al_str(al_at(st, 18n)),
          " B, ",
          al_str(al_at(st, 4n)),
          " modules, parse cache ",
          al_str(al_at(st, 7n)),
          "/",
          al_str(al_at(st, 4n)),
          " hits, obj=",
          (al_truthy(al_at(st, 11n)) ? "hit" : "miss"),
          ") in ",
          xalFmtMs10(al_at(st, 17n)),
          " ms (scan=",
          xalFmtMs10(al_at(st, 13n)),
          ", compile=",
          xalFmtMs10(al_at(st, 14n)),
          ", link=",
          xalFmtMs10(al_at(st, 16n)),
          ")"
        ]
      )
    );
  } else {
    return print(
      bytesConcat(
        [
          "Built ",
          al_at(st, 0n),
          " (",
          al_str(al_at(st, 18n)),
          " B, ",
          al_str(al_at(st, 5n)),
          " engines, cache ",
          al_str(al_at(st, 7n)),
          "/",
          al_str(al_at(st, 4n)),
          " hits) in ",
          xalFmtMs10(al_at(st, 17n)),
          " ms (scan=",
          xalFmtMs10(al_at(st, 13n)),
          ", compile=",
          xalFmtMs10(al_at(st, 14n)),
          ", load=",
          xalFmtMs10(al_at(st, 15n)),
          ", link=",
          xalFmtMs10(al_at(st, 16n)),
          ")"
        ]
      )
    );
  }
}

/** Self-test verifying XAO1 symbol escaping/unescaping (including empty \e and special bytes) across XAO7 round-trips. */
function xalStNameEscape() {
  const txt = ("XAO1 o_esc_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e;\"|#:,é% 0\n" + "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT a\\sb xclo:a\\sb @cdata+0 1\nEXPORT \\e xclo: @cdata+0 1\nEND\n");
  const [o1, e1] = xalParseXao1(txt);
  if (al_truthy(e1)) {
    return ("name-escape parse: " + e1);
  } else {
    const defs = al_at(o1, 7n);
    const [q1, d1] = xalDecodeXao2(xalEncodeXao2(o1));
    if (al_truthy(d1)) {
      return ("name-escape XAO7 round trip: " + d1);
    } else {
      const s1 = xalSerializeXao1(q1);
      if ((stringFind(s1, "TEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e", 0n) < 0n)) {
        return "name-escape: serializer did not re-escape names";
      } else if ((stringFind(s1, "EXPORT \\e xclo: ", 0n) < 0n)) {
        return "name-escape: empty name not re-escaped";
      } else {
        const [o2, e2] = xalParseXao1(s1);
        if ((al_truthy(e2) || (!(al_equal(al_at(o2, 7n), defs))))) {
          return "name-escape: serialize/parse round trip differs";
        } else {
          const [_o3, e3] = xalParseXao1("XAO1 o_bad_\nTEXT_DEF xfn:a\\q 0\nEND\n");
          if ((e3 === null)) {
            return "name-escape: malformed escape accepted";
          } else {
            return null;
          }
        }
      }
    }
  }
}

/**
 * Cache identity self-tests: SHA-256 keys, key sensitivity, old-format caches ignored, stale temp reaping
 * Check that a string is a 64-character lowercase hexadecimal SHA-256 digest.
 */
/** @param {string} h @returns {boolean} */
function xalStHexOkP(h) {
  return (al_bool((al_len(h) === 64n)) && al_equal(h, stringDowncase(h)));
}

/** Self-test verifying SHA-256 content keys, manifest key sensitivity, length-prefixed multi-hashing, scanner-version sig invalidation, and bumped cache filenames. */
function xalStCacheChecks1() {
  const srcA = "(def f () 1)";
  const ha = xalHash16(srcA);
  const fa = [[0n, "m/a.aln", 12n, 7n, ha]];
  const fb = [[0n, "m/a.aln", 12n, 7n, xalHash16("(def f () 2)")]];
  const k1 = xalManifestKey("ck", fa);
  const k2 = xalManifestKey("ck", fb);
  const k3 = xalManifestKey("ck2", fa);
  const eh = xalSigEntryHash(ha);
  const sumCur = xalScanSummary(srcA, 12n, 7n, ha);
  const sumStale = [
    12n,
    7n,
    ha,
    al_at(sumCur, 3n),
    al_at(sumCur, 4n),
    al_at(sumCur, 5n),
    al_at(sumCur, 6n),
    al_at(sumCur, 7n),
    al_at(sumCur, 8n),
    al_at(sumCur, 9n),
    al_at(sumCur, 10n)
  ];
  const bStale = xalEncSigEntries(["m/a.aln"], mapPut(new Map(), "m/a.aln", sumStale), [bytesU32(1n), "XSG8"]);
  const mStale = xalDecSigEntries(bStale, 8n, al_len(bStale), 1n, new Map());
  const bCur = xalEncSigEntries(["m/a.aln"], mapPut(new Map(), "m/a.aln", sumCur), [bytesU32(1n), "XSG8"]);
  const mCur = xalDecSigEntries(bCur, 8n, al_len(bCur), 1n, new Map());
  const pStale = xalPrepSources(["m/a.aln"], fa, mStale, null, null, new Map(), null);
  const pCur = xalPrepSources(["m/a.aln"], fa, mCur, null, null, new Map(), null);
  if ((!(al_equal(xalHash16("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") &&
    al_equal(xalSha256Hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") &&
    al_equal(xalHash8("abc"), "ba7816bf")))) {
    return "cache self-test: unexpected SHA-256 hex encoding";
  } else if ((!(al_truthy(xalValidPlanPathP("/cache/object.xao2", "/cache")) &&
    al_truthy(xalValidPlanPathP("/cache/.object", "/cache/")) &&
    al_truthy(xalValidPlanPathP("nested/object.xao2", ".")) &&
    (!(al_truthy(xalValidPlanPathP("/cache2/object.xao2", "/cache")))) &&
    (!(al_truthy(xalValidPlanPathP("/cache/nested/object.xao2", "/cache")))) &&
    (!(al_truthy(xalValidPlanPathP("/cache/..", "/cache/")))) &&
    (!(al_truthy(xalValidPlanPathP("/cache/", "/cache")))) &&
    (!(al_truthy(xalValidPlanPathP("/object.xao2", ".")))) &&
    (!(al_truthy(xalValidPlanPathP("nested//object.xao2", ".")))) &&
    (!(al_truthy(xalValidPlanPathP("nested/", ".")))) &&
    (!(al_truthy(xalValidPlanPathP(("object" + bytesByte(0n)), "."))))))) {
    return "cache self-test: plan path validation mismatch";
  } else if ((!al_truthy(xalStHexOkP(k1)))) {
    return "cache self-test: manifest key is not a 256-bit hex digest";
  } else if (al_equal(k1, k2)) {
    return "cache self-test: manifest key unchanged after a one-byte source change";
  } else if (al_equal(k1, k3)) {
    return "cache self-test: manifest key ignores the compiler key";
  } else if (al_equal(xalHash16("(def f () 1)"), xalHash16("(def f () 2)"))) {
    return "cache self-test: source hash ignores a one-byte change";
  } else if (al_equal(xalHash16Multi(["ab", "c"]), xalHash16Multi(["a", "bc"]))) {
    return "cache self-test: multi-key encoding is ambiguous";
  } else if (((!al_truthy(xalStHexOkP(eh))) || al_equal(eh, ha))) {
    return "cache self-test: sig entry hash did not mix scanner version";
  } else if (((!(al_len(al_at(pStale, 2n)) === 0n)) || (!(xalListLen(al_at(pStale, 3n)) === 1n)))) {
    return "cache self-test: stale pre-versioning XSG8 entry was not invalidated";
  } else if (((!(al_len(al_at(pCur, 2n)) === 1n)) || (!(al_at(pCur, 3n) === null)))) {
    return "cache self-test: current-version XSG8 entry did not hit";
  } else if (al_equal(xalPlanFileName(), "_plan_v1.bin")) {
    return "cache self-test: plan cache format not bumped";
  } else if (al_equal(xalSigFileName(), "_sigs_v5.bin")) {
    return "cache self-test: sig cache format not bumped";
  } else {
    return null;
  }
}

/** Self-test verifying private cache dir validation, stale .tmp_ reaping, legacy-format cleanup, and preservation of user files. */
/** @param {string} td @caps (!fs !exec !try) */
function xalStCacheDirChecks(td) {
  const oldT = xalPathJoin(td, ".tmp_mall_123.aln");
  const newT = xalPathJoin(td, ".tmp_mall_456.aln");
  const keep = xalPathJoin(td, "keep_x.xao2");
  const oldp = xalPathJoin(td, "_plan_v1.bin");
  const olds = xalPathJoin(td, "_sigs_v5.bin");
  const oldo = xalPathJoin(td, "mod_0123456789abcdef.xao2");
  const newo = xalPathJoin(td, ("mod_" + xalHash16("k") + ".xao2"));
  const w6 = xaTry(
    (() => {
      return bytesWriteFile("x", oldo, 384n);
    })
  );
  const look = xalPathJoin(td, "notes_0123456789abcdef.xao2");
  const look2 = xalPathJoin(td, "_sigs_v3.bin");
  const orph = xalPathJoin(td, "xif_0123456789abcdef.xif.mac");
  const wl = xaTry(
    (() => {
      return bytesWriteFile("user", look, 384n);
    })
  );
  const wl2 = xaTry(
    (() => {
      return bytesWriteFile("user", look2, 384n);
    })
  );
  const wm = xaTry(
    (() => {
      return bytesWriteFile("m", orph, 384n);
    })
  );
  const wm1 = xaTry(
    (() => {
      return bytesWriteFile("m", (oldp + ".mac"), 384n);
    })
  );
  const wm2 = xaTry(
    (() => {
      return bytesWriteFile("m", (olds + ".mac"), 384n);
    })
  );
  const wm3 = xaTry(
    (() => {
      return bytesWriteFile("m", (oldo + ".mac"), 384n);
    })
  );
  const w7 = xaTry(
    (() => {
      return bytesWriteFile("x", newo, 384n);
    })
  );
  const mk = xalPathJoin(td, ".alien-cache-marker");
  const w8 = xaTry(
    (() => {
      return bytesWriteFile("marker", mk, 384n);
    })
  );
  const w1 = xaTry(
    (() => {
      return bytesWriteFile("x", oldT, 384n);
    })
  );
  const w2 = xaTry(
    (() => {
      return bytesWriteFile("x", newT, 384n);
    })
  );
  const w3 = xaTry(
    (() => {
      return bytesWriteFile("x", keep, 384n);
    })
  );
  const w4 = xaTry(
    (() => {
      return bytesWriteFile("XPL1garbage-garbage-garbage-garbage", oldp, 384n);
    })
  );
  const w5 = xaTry(
    (() => {
      return bytesWriteFile("XSG6garbage", olds, 384n);
    })
  );
  const _t = sysExec(["/usr/bin/touch", "-d", "3 hours ago", oldT, keep], "");
  if ((!(al_eq(al_at(w1, 0n), sym("ok")) &&
    al_eq(al_at(w2, 0n), sym("ok")) &&
    al_eq(al_at(w3, 0n), sym("ok")) &&
    al_eq(al_at(w4, 0n), sym("ok")) &&
    al_eq(al_at(w5, 0n), sym("ok")) &&
    al_eq(al_at(w6, 0n), sym("ok")) &&
    al_eq(al_at(w7, 0n), sym("ok")) &&
    al_eq(al_at(w8, 0n), sym("ok")) &&
    al_eq(al_at(wl, 0n), sym("ok")) &&
    al_eq(al_at(wl2, 0n), sym("ok")) &&
    al_eq(al_at(wm, 0n), sym("ok")) &&
    al_eq(al_at(wm1, 0n), sym("ok")) &&
    al_eq(al_at(wm2, 0n), sym("ok")) &&
    al_eq(al_at(wm3, 0n), sym("ok"))))) {
    return "cache self-test: cannot create fixtures";
  } else if ((xalPrepareCacheDir(td) === null)) {
    return "cache self-test: private cache dir rejected";
  } else if (al_truthy(sysStat(oldT))) {
    return "cache self-test: stale .tmp_ file was not reaped";
  } else if ((sysStat(newT) === null)) {
    return "cache self-test: fresh .tmp_ file was reaped";
  } else if ((sysStat(keep) === null)) {
    return "cache self-test: non-temp cache file was reaped";
  } else if (al_truthy(sysStat(oldp))) {
    return "cache self-test: old-format plan file was not removed";
  } else if (al_truthy(sysStat(olds))) {
    return "cache self-test: old-format sig file was not removed";
  } else if (al_truthy(sysStat(oldo))) {
    return "cache self-test: old-format 16-hex object was not removed";
  } else if (al_truthy(sysStat((oldp + ".mac")))) {
    return "cache self-test: old-format plan sidecar was left behind";
  } else if (al_truthy(sysStat((olds + ".mac")))) {
    return "cache self-test: old-format sig sidecar was left behind";
  } else if (al_truthy(sysStat((oldo + ".mac")))) {
    return "cache self-test: old-format object sidecar was left behind";
  } else if (al_truthy(sysStat(orph))) {
    return "cache self-test: orphan old-format sidecar was not removed";
  } else if ((sysStat(look) === null)) {
    return "cache self-test: look-alike user .xao2 without sidecar was deleted";
  } else if ((sysStat(look2) === null)) {
    return "cache self-test: look-alike user _sigs_v3.bin without sidecar was deleted";
  } else if ((sysStat(newo) === null)) {
    return "cache self-test: current-format 64-hex object was removed";
  } else if ((sysStat(mk) === null)) {
    return "cache self-test: Makefile .alien-cache-marker was removed";
  } else {
    const key = "0123456789abcdef0123456789abcdef0123456789abcdef";
    const sg = xaTry(
      (() => {
        return xalLoadSigCache(key, xalPathJoin(td, xalSigFileName()));
      })
    );
    const pl = xaTry(
      (() => {
        return xalTryLoadPlan(key, xalPathJoin(td, xalPlanFileName()), xalHash16("m"), td);
      })
    );
    if ((!(al_eq(al_at(sg, 0n), sym("ok")) && (xalListLen(mapKeys(al_at(sg, 1n))) === 0n)))) {
      return "cache self-test: old-format sig cache was not ignored";
    } else if ((!(al_eq(al_at(pl, 0n), sym("ok"))))) {
      return "cache self-test: old-format plan cache was not ignored";
    } else {
      return null;
    }
  }
}

/** A refused (group-writable or symlinked/traversal) cache dir must be left untouched: no reaping or subdir creation. */
/** @param {string} td @caps (!io !fs !exec !try) */
function xalStRefusedDirCheck(td) {
  const bad = xalPathJoin(td, "refused");
  const t1 = xalPathJoin(bad, ".tmp_old_1.aln");
  const o1 = xalPathJoin(bad, "_plan_v1.bin");
  const victim = xalPathJoin(td, "refused_sym_victim");
  const exsub = xalPathJoin(victim, "existing_sub");
  const reald = xalPathJoin(td, "refused_real_dir");
  const symc = xalPathJoin(td, "refused_sym_cache");
  const dang = xalPathJoin(td, "refused_dang_sym");
  const _m = sysExec(["/bin/mkdir", "-m", "770", bad], "");
  const _mv = sysExec(["/bin/mkdir", "-m", "700", victim], "");
  const _me = sysExec(["/bin/mkdir", "-m", "700", exsub], "");
  const _mr = sysExec(["/bin/mkdir", "-m", "700", reald], "");
  const _ln = sysExec(["/bin/ln", "-s", "--", victim, symc], "");
  const _lnd = sysExec(["/bin/ln", "-s", "--", xalPathJoin(victim, "nonexistent"), dang], "");
  const w1 = xaTry(
    (() => {
      return bytesWriteFile("x", t1, 384n);
    })
  );
  const w2 = xaTry(
    (() => {
      return bytesWriteFile("x", o1, 384n);
    })
  );
  const _t = sysExec(["/usr/bin/touch", "-d", "3 hours ago", t1], "");
  const _c = sysExec(["/bin/chmod", "770", bad], "");
  const exe = head(sysArgv());
  const comp = xalPathJoin(td, "refused_sym_fake_comp");
  const src = xalPathJoin(td, "refused_sym_u.aln");
  const man = xalPathJoin(td, "refused_sym_m.manifest");
  const wc = xaTry(
    (() => {
      return bytesWriteFile("fake", comp, 448n);
    })
  );
  const ws = xaTry(
    (() => {
      return bytesWriteFile("(def main () 0)\n", src, 384n);
    })
  );
  const wm = xaTry(
    (() => {
      return bytesWriteFile((src + "\n"), man, 384n);
    })
  );
  const outEx = xalPathJoin(td, "refused_sym_out.elf");
  const rCwd = sysExec(
    [
      "/bin/sh",
      "-c",
      "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
      "_",
      symc,
      exe,
      "--manifest",
      man,
      "--out-elf",
      outEx,
      "--compiler",
      comp,
      "--cache-dir",
      "rel_sub"
    ],
    ""
  );
  const rCwdEx = sysExec(
    [
      "/bin/sh",
      "-c",
      "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
      "_",
      symc,
      exe,
      "--manifest",
      man,
      "--out-elf",
      outEx,
      "--compiler",
      comp,
      "--cache-dir",
      "existing_sub"
    ],
    ""
  );
  const pfSym = (() => {
    const [st, _d, _k, _s, _si] = xalPreflightBuild(xalPathJoin(symc, "existing_sub"), outEx);
    return st;
  })();
  const pfDot = (() => {
    const [st, _d, _k, _s, _si] = xalPreflightBuild(xalPathJoin(td, "refused_real_dir/../refused_sym_cache/existing_sub"), outEx);
    return st;
  })();
  if ((!(al_eq(al_at(w1, 0n), sym("ok")) &&
    al_eq(al_at(w2, 0n), sym("ok")) &&
    al_eq(al_at(wc, 0n), sym("ok")) &&
    al_eq(al_at(ws, 0n), sym("ok")) &&
    al_eq(al_at(wm, 0n), sym("ok"))))) {
    return "refused-dir self-test: cannot create fixtures";
  } else if (al_truthy(xalPrepareCacheDir(bad))) {
    return "refused-dir self-test: group-writable cache dir was accepted";
  } else if ((sysStat(t1) === null)) {
    return "refused-dir self-test: stale .tmp_ file deleted in a refused dir";
  } else if ((sysStat(o1) === null)) {
    return "refused-dir self-test: old-format file deleted in a refused dir";
  } else if (al_truthy(xalPrepareCacheDir(symc))) {
    return "refused-dir self-test: direct symlink cache dir was accepted";
  } else if (al_truthy(xalPrepareCacheDir(xalPathJoin(symc, "sub")))) {
    return "refused-dir self-test: child of symlink cache dir was accepted";
  } else if (al_truthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_sym_cache/sub")))) {
    return "refused-dir self-test: ghost/../sym_cache/sub traversal was accepted";
  } else if (al_truthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_sym_cache/..")))) {
    return "refused-dir self-test: ghost/../sym_cache/.. traversal was accepted";
  } else if (al_truthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_dang_sym/..")))) {
    return "refused-dir self-test: ghost/../dang_sym/.. dangling symlink traversal was accepted";
  } else if (al_truthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_dang_sym/../sub")))) {
    return "refused-dir self-test: ghost/../dang_sym/../sub dangling symlink traversal was accepted";
  } else if ((!(al_eq(pfSym, sym("bad-cache"))))) {
    return "refused-dir self-test: xal-preflight-build accepted existing 0700 dir under symlink parent";
  } else if ((!(al_eq(pfDot, sym("bad-cache"))))) {
    return "refused-dir self-test: xal-preflight-build accepted real_dir/../sym_cache/existing_sub";
  } else if ((head(rCwd) === 0n)) {
    return "refused-dir self-test: relative --cache-dir in symlinked CWD was accepted";
  } else if ((head(rCwdEx) === 0n)) {
    return "refused-dir self-test: relative existing --cache-dir in symlinked CWD was accepted";
  } else if (al_truthy(sysStat(xalPathJoin(victim, "sub")))) {
    return "refused-dir self-test: sub dir created inside symlink target";
  } else if (al_truthy(sysStat(xalPathJoin(victim, "rel_sub")))) {
    return "refused-dir self-test: rel_sub created inside symlink target via CWD";
  } else {
    return null;
  }
}

/** Self-test assertion requiring xal-output-cache-alias to reject an aliased output path with the expected diagnostic. */
/** @param {string} label @param {string} out @param {string} wantSub @caps (!fs-ro !exec !try) */
function xalStAliasExpectHit(label, out, cdir, kfile, pfile, sdir, wantSub) {
  const [hit, err] = xalOutputCacheAlias(out, cdir, kfile, pfile, sdir);
  if (al_truthy(err)) {
    return ("cache-alias self-test (" + label + "): unexpected check error: " + err);
  } else if ((hit === null)) {
    return ("cache-alias self-test (" + label + "): aliased output was accepted: " + out);
  } else if ((stringFind(hit, wantSub, 0n) < 0n)) {
    return ("cache-alias self-test (" + label + "): expected '" + wantSub + "' in: " + hit);
  } else {
    return null;
  }
}

/** Self-test assertion requiring xal-output-cache-alias to accept a valid non-aliasing output path. */
/** @param {string} label @param {string} out @caps (!fs-ro !exec !try) */
function xalStAliasExpectOk(label, out, cdir, kfile, pfile, sdir) {
  const [hit, err] = xalOutputCacheAlias(out, cdir, kfile, pfile, sdir);
  if (al_truthy(err)) {
    return ("cache-alias self-test (" + label + "): unexpected check error: " + err);
  } else if (al_truthy(hit)) {
    return ("cache-alias self-test (" + label + "): valid output rejected: " + hit);
  } else {
    return null;
  }
}

/** End-to-end CLI self-test asserting that alien-link rejects an aliased --out-elf before writing or staging. */
/** @param {string} label @param {string} exe @param {string} man @param {string} comp @param {string} cdir @param {string} out @param {string} wantSub @caps !exec */
function xalStCliAliasReject(label, exe, kf, man, comp, cdir, out, wantSub) {
  const cmd = (
    al_truthy(kf)
      ? [
        "/usr/bin/env",
        ("ALIEN_XAO_KEY_FILE=" + kf),
        exe,
        "--manifest",
        man,
        "--out-elf",
        out,
        "--compiler",
        comp,
        "--cache-dir",
        cdir
      ]
      : [exe, "--manifest", man, "--out-elf", out, "--compiler", comp, "--cache-dir", cdir]
  );
  const r = sysExec(cmd, "");
  const comb = (head(tail(r)) + nth(2n, r));
  if ((head(r) === 0n)) {
    return ("cache-alias CLI (" + label + "): accepted aliased --out-elf " + out);
  } else if ((stringFind(comb, wantSub, 0n) < 0n)) {
    return ("cache-alias CLI (" + label + "): expected '" + wantSub + "', got: " + xalTailStr(comb, 200n));
  } else {
    return null;
  }
}

/** Comprehensive self-test covering cache-dir, key-file, plan-file, staging-dir, symlink, and input aliasing guards. */
/** @param {string} td @caps (!io !fs !exec !actors !try) */
function xalStCacheAliasChecks(td) {
  const exe = head(sysArgv());
  const cdir = xalPathJoin(td, "acache");
  const cdir2 = xalPathJoin(td, "acache2");
  const cdirSym = xalPathJoin(td, "acache_sym");
  const kdir = xalPathJoin(td, "akeys");
  const kfile = xalPathJoin(kdir, "cache.key");
  const sdir = xalPathJoin(td, ".alien-xao.fake");
  const fhome = xalPathJoin(td, "fhome");
  const defkey = xalPathJoin(fhome, ".config/alien/xao-cache.key");
  const comp = xalPathJoin(td, "fake_comp");
  const src = xalPathJoin(td, "u.aln");
  const man = xalPathJoin(td, "m.manifest");
  const plan = xalPathJoin(cdir, xalPlanFileName());
  const symCdir = xalPathJoin(td, "sym_cache");
  const symPlan = xalPathJoin(td, "sym_plan");
  const symNew = xalPathJoin(td, "sym_new");
  const symKey = xalPathJoin(td, "sym_key");
  const symIn = xalPathJoin(td, "sym_in");
  const symDangIn = xalPathJoin(td, "sym_dang_in");
  const symDir = xalPathJoin(td, "sym_dir");
  const outInCache = xalPathJoin(cdirSym, "out_link");
  const setup = sysExec(
    [
      "/bin/sh",
      "-c",
      ("set -eu; umask 077; " + "mkdir -m 700 -- \"$1\" \"$2\" \"$3\" \"$4\" \"$5\" \"$6\"; " + "printf '0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef' > \"$7\"; chmod 600 -- \"$7\"; " + "ln -s -- \"$1\" \"$8\"; " + "ln -s -- \"$1/_plan_v2.bin\" \"$9\"; " + "ln -s -- \"$1/nonexistent.xao2\" \"${10}\"; " + "ln -s -- \"$7\" \"${11}\"; " + "ln -s -- \"${12}\" \"${13}\"; " + "ln -s -- \"${14}/not_yet.aln\" \"${15}\"; " + "ln -s -- \"${14}\" \"${16}\"; " + "ln -s -- \"${14}/safe_out\" \"${17}\""),
      "_",
      cdir,
      cdir2,
      cdirSym,
      kdir,
      sdir,
      fhome,
      kfile,
      symCdir,
      symPlan,
      symNew,
      symKey,
      src,
      symIn,
      td,
      symDangIn,
      symDir,
      outInCache
    ],
    ""
  );
  const wc = xaTry(
    (() => {
      return bytesWriteFile("fake-compiler-bytes", comp, 448n);
    })
  );
  const ws = xaTry(
    (() => {
      return bytesWriteFile("(def xa-cli-main () 0)\n", src, 384n);
    })
  );
  const wm = xaTry(
    (() => {
      return bytesWriteFile((src + "\n"), man, 384n);
    })
  );
  if ((!((head(setup) === 0n) &&
    al_eq(al_at(wc, 0n), sym("ok")) &&
    al_eq(al_at(ws, 0n), sym("ok")) &&
    al_eq(al_at(wm, 0n), sym("ok"))))) {
    return "cache-alias self-test: cannot create fixtures";
  } else {
    return al_or(
      xalStAliasExpectHit("cache-dir", cdir, cdir, kfile, plan, sdir, "cache directory"),
      () => al_or(
        xalStAliasExpectHit("cache-dir-slash", (cdir + "/"), cdir, kfile, plan, sdir, "cache directory"),
        () => al_or(
          xalStAliasExpectHit("cache-dir-dot", xalPathJoin(cdir, "."), cdir, kfile, plan, sdir, "cache directory"),
          () => al_or(
            xalStAliasExpectHit("cache-dir-dotdot", xalPathJoin(cdir, ".."), cdir, kfile, plan, sdir, "cache directory"),
            () => al_or(
              xalStAliasExpectHit("cache-dir-sub-dotdot2", xalPathJoin(cdir, "sub/../.."), cdir, kfile, plan, sdir, "cache directory"),
              () => al_or(
                xalStAliasExpectHit("cache-dir-sym", symCdir, cdir, kfile, plan, sdir, "cache directory"),
                () => al_or(
                  xalStAliasExpectHit("key-file", kfile, cdir, kfile, plan, sdir, "cache key file"),
                  () => al_or(
                    xalStAliasExpectHit("key-sym", symKey, cdir, kfile, plan, sdir, "cache key file"),
                    () => al_or(
                      xalStAliasExpectHit("plan-missing", plan, cdir, kfile, plan, sdir, "plan file"),
                      () => al_or(
                        xalStAliasExpectHit("plan-dangling-sym", symPlan, cdir, kfile, plan, sdir, "plan file"),
                        () => al_or(
                          xalStAliasExpectHit("cache-new-file", xalPathJoin(cdir, "new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                          () => al_or(
                            xalStAliasExpectHit("cache-new-sub", xalPathJoin(cdir, "sub/new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                            () => al_or(
                              xalStAliasExpectHit("cache-sym-new", xalPathJoin(symCdir, "new.elf"), cdir, kfile, plan, sdir, "cache directory"),
                              () => al_or(
                                xalStAliasExpectHit("cache-dangling-sym", symNew, cdir, kfile, plan, sdir, "cache directory"),
                                () => al_or(
                                  xalStAliasExpectHit("cache-sym-pointing-out", outInCache, cdirSym, kfile, "", sdir, "cache directory"),
                                  () => al_or(
                                    xalStAliasExpectHit("cache-sym-pointing-out-slash", (outInCache + "/"), cdirSym, kfile, "", sdir, "cache directory"),
                                    () => al_or(
                                      xalStAliasExpectHit("stage-dir", sdir, cdir, kfile, plan, sdir, "staging directory"),
                                      () => al_or(
                                        xalStAliasExpectHit("stage-file", xalPathJoin(sdir, "compiler"), cdir, kfile, plan, sdir, "staging directory"),
                                        () => al_or(
                                          xalStAliasExpectHit("stage-new", xalPathJoin(sdir, "new.elf"), cdir, kfile, plan, sdir, "staging directory"),
                                          () => al_or(
                                            xalStAliasExpectOk("normal-new", xalPathJoin(td, "normal.elf"), cdir, kfile, plan, sdir),
                                            () => al_or(
                                              xalStAliasExpectOk("sibling-prefix", xalPathJoin(cdir2, "sibling.elf"), cdir, kfile, plan, sdir),
                                              () => al_or(
                                                xalStAliasExpectOk("new-parent-dir", xalPathJoin(td, "fresh_out/normal.elf"), cdir, kfile, plan, sdir),
                                                () => al_or(
                                                  xalBinds(
                                                    (a1(e1)(xalOutputInputAlias(symIn, [comp, man, src])))(
                                                      a2(e2)(xalOutputInputAlias(symDangIn, [xalPathJoin(td, "not_yet.aln")])),
                                                      a3(e3)(xalOutputInputAlias(xalPathJoin(symDir, "u.aln"), [comp, man, src])),
                                                      a4(e4)(xalOutputInputAlias(xalPathJoin(td, "brand_new.elf"), [comp, man, src]))
                                                    ),
                                                    ((al_truthy(e1) || (!(al_equal(a1, src)))) ? "cache-alias self-test: symlink to input was not caught" : ((al_truthy(e2) || (a2 === null)) ? "cache-alias self-test: dangling symlink to non-existent input was not caught" : ((al_truthy(e3) || (!(al_equal(a3, src)))) ? "cache-alias self-test: symlinked-dir path to input was not caught" : ((al_truthy(e4) || al_truthy(a4)) ? "cache-alias self-test: non-existent non-aliasing output falsely flagged" : null))))
                                                  ),
                                                  () => al_or(
                                                    (() => {
                                                      const lfPath = xalPathJoin(td, "line\nbreak.aln");
                                                      const [alias, err] = xalOutputInputAlias(lfPath, [comp, lfPath, src]);
                                                      if ((al_truthy(err) || (!(al_equal(alias, lfPath))))) {
                                                        return "cache-alias self-test: input with a newline was not caught";
                                                      } else {
                                                        return null;
                                                      }
                                                    })(),
                                                    () => al_or(
                                                      (() => {
                                                        const fakeComp = [comp, "ck", comp, "0123456789abcdef0123456789abcdef", "x86_64-linux", kfile, sdir];
                                                        if (al_truthy(xalStLacksP(
                                                          xalErrOf(xalBuildManifestPrivate(man, plan, fakeComp, cdir, cons(1n, 65536n))),
                                                          "plan file"
                                                        ))) {
                                                          return "cache-alias private: plan file not rejected";
                                                        } else if (al_truthy(xalStLacksP(
                                                          xalErrOf(xalBuildManifestPrivate(man, symPlan, fakeComp, cdir, cons(1n, 65536n))),
                                                          "plan file"
                                                        ))) {
                                                          return "cache-alias private: dangling plan symlink not rejected";
                                                        } else if (al_truthy(xalStLacksP(
                                                          xalErrOf(xalBuildManifestPrivate(man, kfile, fakeComp, cdir, cons(1n, 65536n))),
                                                          "key file"
                                                        ))) {
                                                          return "cache-alias private: key file not rejected";
                                                        } else if (al_truthy(xalStLacksP(
                                                          xalErrOf(xalBuildManifestPrivate(man, xalPathJoin(sdir, "new.elf"), fakeComp, cdir, cons(1n, 65536n))),
                                                          "staging directory"
                                                        ))) {
                                                          return "cache-alias private: staging path not rejected";
                                                        } else {
                                                          return null;
                                                        }
                                                      })(),
                                                      () => al_or(
                                                        xalStCliAliasReject("cli-cdir", exe, kfile, man, comp, cdir, cdir, "XAO output aliases"),
                                                        () => al_or(
                                                          xalStCliAliasReject("cli-key", exe, kfile, man, comp, cdir, kfile, "cache key file"),
                                                          () => al_or(
                                                            xalStCliAliasReject("cli-sym-key", exe, kfile, man, comp, cdir, symKey, "cache key file"),
                                                            () => al_or(
                                                              xalStCliAliasReject("cli-plan", exe, kfile, man, comp, cdir, plan, "plan file"),
                                                              () => al_or(
                                                                xalStCliAliasReject("cli-sym-plan", exe, kfile, man, comp, cdir, symPlan, "plan file"),
                                                                () => al_or(
                                                                  xalStCliAliasReject("cli-sym-new", exe, kfile, man, comp, cdir, symNew, "cache directory"),
                                                                  () => al_or(
                                                                    xalStCliAliasReject("cli-sub-in-cache", exe, kfile, man, comp, cdir, xalPathJoin(cdir, "sub/evil"), "cache directory"),
                                                                    () => al_or(
                                                                      (
                                                                        al_truthy(sysStat(xalPathJoin(cdir, "sub")))
                                                                          ? "cache-alias CLI: staging created subdirectory inside cache-dir before rejecting --out-elf"
                                                                          : null
                                                                      ),
                                                                      () => (() => {
                                                                        const rd = sysExec(
                                                                          [
                                                                            "/usr/bin/env",
                                                                            "-u",
                                                                            "ALIEN_XAO_KEY_FILE",
                                                                            "-u",
                                                                            "XDG_CONFIG_HOME",
                                                                            ("HOME=" + fhome),
                                                                            exe,
                                                                            "--manifest",
                                                                            man,
                                                                            "--out-elf",
                                                                            defkey,
                                                                            "--compiler",
                                                                            comp,
                                                                            "--cache-dir",
                                                                            cdir
                                                                          ],
                                                                          ""
                                                                        );
                                                                        const comb = (head(tail(rd)) + nth(2n, rd));
                                                                        if ((head(rd) === 0n)) {
                                                                          return "cache-alias CLI (default-key): accepted default key file as --out-elf";
                                                                        } else if ((stringFind(comb, "cache key file", 0n) < 0n)) {
                                                                          return ("cache-alias CLI (default-key): expected 'cache key file', got: " + xalTailStr(comb, 200n));
                                                                        } else if ((!(al_equal(readFile(kfile), "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef")))) {
                                                                          return "cache-alias CLI: key file content was modified";
                                                                        } else {
                                                                          return null;
                                                                        }
                                                                      })()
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
}

/** Create n regular cache-entry fixtures `e<k>.bin` (mode 0600) in dir. */
/** @param {string} dir @param {bigint} k @param {bigint} n @caps (!fs !try) */
function xalStMkEntries(dir, k, n) {
  if ((k > n)) {
    return true;
  } else {
    const w = xaTry(
      (() => {
        return bytesWriteFile("x", xalPathJoin(dir, ("e" + al_str(k) + ".bin")), 384n);
      })
    );
    if (al_eq(al_at(w, 0n), sym("ok"))) {
      return xalStMkEntries(dir, al_wrap((k + 1n)), n);
    } else {
      return null;
    }
  }
}

/**
 * The single-pass cache-entry check (stat lines split once instead of popped one by one) must still vet every entry:
 * a private dir of 150 files passes, and one group-writable or hard-linked entry near the end fails it.
 */
/** @param {string} td @caps (!fs !exec !try) */
function xalStCacheEntryChecks(td) {
  const dir = xalPathJoin(td, "entries");
  const _mk = sysMkdir(dir);
  const _ch = sysExec(["/bin/chmod", "700", dir], "");
  const ok = xalStMkEntries(dir, 1n, 150n);
  const e149 = xalPathJoin(dir, "e149.bin");
  if ((!al_truthy(ok))) {
    return "cache entry self-test: cannot create fixtures";
  } else if ((xalPrepareCacheDir(dir) === null)) {
    return "cache entry self-test: 150 private entries rejected";
  } else {
    const _g = sysExec(["/bin/chmod", "660", e149], "");
    const rGw = xalPrepareCacheDir(dir);
    const _r = sysExec(["/bin/chmod", "600", e149], "");
    const _l = sysExec(["/bin/ln", "--", e149, xalPathJoin(dir, "zz-hard.bin")], "");
    const rHl = xalPrepareCacheDir(dir);
    if ((!(rGw === null))) {
      return "cache entry self-test: group-writable entry accepted";
    } else if ((!(rHl === null))) {
      return "cache entry self-test: hard-linked entry accepted";
    } else {
      return null;
    }
  }
}

/**
 * Verify an authenticated _plan_v2.bin saved under another cache directory (e.g. after moving a cache dir) misses cleanly
 * instead of raising an uncaught LispError, while keeping its foreign path untouched.
 */
/** @param {string} td @caps (!io !fs !try) */
function xalStMovedPlanCheck(td) {
  const d1 = xalPathJoin(td, "plan_src");
  const d2 = xalPathJoin(td, "plan_dst");
  const key = "0123456789abcdef0123456789abcdef0123456789abcdef";
  const mkey = xalHash16("moved-plan-manifest");
  const obj1 = xalPathJoin(d1, ("u_" + xalHash16("u") + ".xao2"));
  const pl2 = xalPathJoin(d2, xalPlanFileName());
  sysMkdir(d1);
  sysMkdir(d2);
  xalAtomicWriteAuth(key, "stub", obj1, 384n, "obj");
  xalSavePlan(key, pl2, mkey, true, [obj1]);
  const r = xaTry(
    (() => {
      return xalTryLoadPlan(key, pl2, mkey, d2);
    })
  );
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return ("moved-plan self-test: raised error instead of cache miss: " + al_str(al_at(r, 1n)));
  } else if ((!(al_at(r, 1n) === null))) {
    return "moved-plan self-test: accepted plan referencing a foreign cache directory";
  } else {
    return null;
  }
}

/** Return a fake compiler script that exits 0 after writing malformed XAO7, XIF1, macro-expansion, or prelude output to --out. */
/** @returns {string} */
function xalStBadCompScript() {
  return ("#!/bin/sh\nout=; prev=\nfor a in \"$@\"; do [ \"$prev\" = --out ] && out=$a; prev=$a; done\n" + "case \" $* \" in\n" + "  *\" xa-xao-iface \"*) printf 'XIF1\\nZ bogus\\n' > \"$out\";;\n" + "  *\" xa-xao-expand-unit\"*) printf '(def main () (* 2' > \"$out\";;\n" + "  *\" xa-xao-macro-prelude-srcs \"*) printf '(defmacro m (x)' > \"$out\";;\n" + "  *) printf XAO7 > \"$out\" && head -c 88 /dev/zero >> \"$out\";;\n" + "esac\nexit 0\n");
}

/** Test that path p and its HMAC sidecar are both absent (nothing was signed into the cache). */
/** @param {string} p @caps !fs-ro @returns {boolean} */
function xalStUnsignedP(p) {
  return (al_bool((sysStat(p) === null)) && al_bool((sysStat(xalMacPath(p)) === null)));
}

/**
 * A compiler that exits 0 but emits malformed XAO7, XIF1, macro-expansion, or prelude output must fail the job
 * without HMAC-signing it into the cache, where every later build would load it as a hit and fail.
 */
/** @param {string} td @caps (!io !fs !exec !try) */
function xalStCompilerOutputCheck(td) {
  const comp = xalPathJoin(td, "bad_out_comp.sh");
  const wc = xaTry(
    (() => {
      return bytesWriteFile(xalStBadCompScript(), comp, 448n);
    })
  );
  const key = "st-key";
  const src = xalPathJoin(td, "bad_out_u.aln");
  const srcTxt = "(def main () 0)\n";
  const ws = xaTry(
    (() => {
      return bytesWriteFile(srcTxt, src, 384n);
    })
  );
  const obj = xalPathJoin(td, ("u_" + xalHash16("bad-xao7") + ".xao2"));
  const rx = xaTry(
    (() => {
      return xalCompileOneXaoNt(
        [comp, "--call", "xa-compile-xao-air-x64"],
        obj,
        "bad (bad.aln)",
        td,
        "u0",
        key,
        "1"
      );
    })
  );
  const xif = xalPathJoin(td, "xif_bad.xif");
  const ri = xaTry(
    (() => {
      return xalExecIfaceJobNt(
        [sym("iface"), comp, src, null, [td, 0n, xalHash16(srcTxt), src], xif, 0n, key],
        "2"
      );
    })
  );
  const pre = xalPathJoin(td, "xmp_bad.xmp");
  const preTxt = "(defmacro twice (x) (list (quote *) 2 x))\n";
  const wp = xalAtomicWriteAuth(key, preTxt, pre, 384n, "xmp");
  const ck = "st-comp-key";
  const xme = xalPathJoin(td, "xme_bad.xme");
  const rm = xaTry(
    (() => {
      return xalExecMexpJobNt(
        [
          sym("mexp"),
          comp,
          src,
          pre,
          [td, 0n, xalHash16(srcTxt), xalSha256Hex(srcTxt), xalSha256MultiHex([ck, "xmac2", preTxt]), ck],
          xme,
          0n,
          key
        ],
        "3"
      );
    })
  );
  const rp = (() => {
    const [ptxt, perr] = xalExtractMacroPrelude([srcTxt], comp, td, "4");
    return [ptxt, perr];
  })();
  if ((!(al_eq(al_at(wc, 0n), sym("ok")) && al_eq(al_at(ws, 0n), sym("ok")) && al_truthy(wp)))) {
    return "compiler-output self-test: cannot create fixtures";
  } else if ((al_eq(al_at(rx, 0n), sym("ok")) && (al_at(rx, 1n) === null))) {
    return "compiler-output self-test: malformed compiler XAO7 was accepted into the cache";
  } else if ((al_eq(al_at(rx, 0n), sym("err")) &&
    (stringFind(al_str(al_at(rx, 1n)), "Malformed XAO7", 0n) < 0n))) {
    return ("compiler-output self-test: unexpected XAO7 error: " + al_str(al_at(rx, 1n)));
  } else if ((!(al_eq(al_at(ri, 0n), sym("ok")) &&
    stringp(al_at(ri, 1n)) &&
    (stringFind(al_at(ri, 1n), "malformed interface", 0n) >= 0n)))) {
    return ("compiler-output self-test: malformed XIF1 interface was not rejected: " + al_str(al_at(ri, 1n)));
  } else if ((!(al_eq(al_at(rm, 0n), sym("ok")) &&
    stringp(al_at(rm, 1n)) &&
    (stringFind(al_at(rm, 1n), "malformed macro expansion", 0n) >= 0n)))) {
    return ("compiler-output self-test: truncated macro expansion was not rejected: " + al_str(al_at(rm, 1n)));
  } else if ((!((al_at(rp, 0n) === null) &&
    stringp(al_at(rp, 1n)) &&
    (stringFind(al_at(rp, 1n), "malformed manifest macro prelude", 0n) >= 0n)))) {
    return "compiler-output self-test: truncated macro prelude was not rejected";
  } else if ((!(al_truthy(xalStUnsignedP(obj)) &&
    al_truthy(xalStUnsignedP(xif)) &&
    al_truthy(xalStUnsignedP(xme))))) {
    return "compiler-output self-test: malformed compiler output left a signed cache artifact";
  } else {
    return null;
  }
}

/** Orchestrate all cache identity, directory reaping, refused-dir, and output-aliasing self-tests in a temp directory. */
/** @caps (!io !fs !exec !actors !try) */
function xalStCacheChecks() {
  return al_or(
    xalStCacheChecks1(),
    () => (() => {
      const [td, tdErr] = xalMktempDir("xa_xao_cachetest");
      if (al_truthy(tdErr)) {
        return tdErr;
      } else {
        const e2 = al_or(
          xalStCacheDirChecks(td),
          () => al_or(
            xalStCacheEntryChecks(td),
            () => al_or(
              xalStMovedPlanCheck(td),
              () => al_or(
                xalStCompilerOutputCheck(td),
                () => al_or(xalStRefusedDirCheck(td), () => xalStCacheAliasChecks(td))
              )
            )
          )
        );
        xalRmTempDir(td);
        return e2;
      }
    })()
  );
}

/** Self-test verifying AArch64 XAO1/XAO7 round-trips, arch flag bit 4, and rejection of malformed/duplicate ARCH and OOB defs. */
function xalStA64Xao6AndParse() {
  const rtTxt = bytesConcat(
    [
      "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
      "TEXT_LEN 24\n",
      "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
      "TEXT_DEF _start 0\n",
      "TEXT_REL_A64_CALL26 0 xa_init_program\n",
      "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
      "TEXT_REL_A64_ADR21 8 rt_cval\n",
      "TEXT_REL_A64_ABS64 16 obj2_cval\n",
      "GDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
      "CDATA_DEF rt_cval 0\nEND\n"
    ]
  );
  const [o1, e1] = xalParseXao1(rtTxt);
  if (al_truthy(e1)) {
    return ("a64 XAO1 parse failed: " + e1);
  } else {
    const enc = xalEncodeXao2(o1);
    const [o2, e2] = xalDecodeXao2(enc);
    if (al_truthy(e2)) {
      return ("a64 XAO7 decode failed: " + e2);
    } else if (((xalReadU32At(enc, 4n) & 16n) === 0n)) {
      return "a64 XAO7 flags bit 4 (16) not set";
    } else if ((!((al_len(o2) === 27n) && al_truthy(al_at(o2, 22n))))) {
      return "a64 XAO7 decode did not set slot 22 = t";
    } else {
      const ser = xalSerializeXao1(o2);
      if ((stringFind(ser, "ARCH aarch64\n", 0n) < 0n)) {
        return "a64 XAO1 serializer missing ARCH aarch64";
      } else if (((stringFind(ser, "TEXT_REL_A64_CALL26 0 ", 0n) < 0n) ||
        (stringFind(ser, "TEXT_REL_A64_JUMP26 4 ", 0n) < 0n) ||
        (stringFind(ser, "TEXT_REL_A64_ADR21 8 ", 0n) < 0n) ||
        (stringFind(ser, "TEXT_REL_A64_ABS64 16 ", 0n) < 0n))) {
        return "a64 XAO1 serializer missing TEXT_REL_A64_* lines";
      } else if ((xalErrOf(xalParseXao1("XAO1 o_bad_\nARCH sparc64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")) === null)) {
        return "unknown ARCH was not rejected";
      } else if ((xalErrOf(xalParseXao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nTEXT_REL_A64_CALL26 2 foo\nEND\n")) === null)) {
        return "unaligned TEXT_REL_A64_CALL26 was not rejected";
      } else if ((xalErrOf(xalParseXao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 3\nTEXT_HEX 010203\nEND\n")) === null)) {
        return "non-4B-aligned AArch64 .text was not rejected";
      } else if (al_truthy(xalStLacksP(
        xalErrOf(xalParseXao1("XAO1 o_dup_\nARCH aarch64\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
        "Duplicate ARCH directive in XAO1"
      ))) {
        return "duplicate ARCH directive was not rejected";
      } else if (al_truthy(xalStLacksP(
        xalErrOf(xalParseXao1("XAO1 o_dup2_\nARCH aarch64\nARCH x86_64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
        "Duplicate ARCH directive in XAO1"
      ))) {
        return "conflicting ARCH directive was not rejected";
      } else if ((xalErrOf(xalParseXao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3909090\nTEXT_DEF o_bad_fn 10000\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n")) === null)) {
        return "out-of-bounds private TEXT_DEF was not rejected";
      } else if ((xalErrOf(xalParseXao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 4096\nCDATA_LEN 0\nCDATA_HEX \nEND\n")) === null)) {
        return "out-of-bounds private GDATA_DEF was not rejected";
      } else if ((xalErrOf(xalParseXao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 0\nCDATA_LEN 0\nCDATA_HEX \nEND\n")) === null)) {
        return "zero-length section GDATA_DEF was not rejected";
      } else {
        return null;
      }
    }
  }
}

/** Self-test linking synthetic AArch64 objects and asserting EM_AARCH64 headers, 64 KiB alignment, and exact CALL26/JUMP26/ADR21/ABS64 encodings. */
/** @caps (!fs !exec !actors !try) */
function xalStA64LinkAndRelocs() {
  const rtTxt = bytesConcat(
    [
      "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
      "TEXT_LEN 24\n",
      "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
      "TEXT_DEF _start 0\n",
      "TEXT_REL_A64_CALL26 0 xa_init_program\n",
      "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
      "TEXT_REL_A64_ADR21 8 rt_cval\n",
      "TEXT_REL_A64_ABS64 16 obj2_cval\n",
      "GDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
      "CDATA_DEF rt_cval 0\nEND\n"
    ]
  );
  const o2Txt = bytesConcat(
    [
      "XAO1 o_a64_\nARCH aarch64\nINIT init_a64\n",
      "TEXT_LEN 20\n",
      "TEXT_HEX c0035fd60200009042000091c0035fd61f2003d5\n",
      "TEXT_DEF init_a64 0\n",
      "TEXT_DEF obj2_fn 4\n",
      "TEXT_REL_A64_ADR21 4 o_a64_local_c\n",
      "GDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 16\nCDATA_HEX 4d000000000000000000000000000000\n",
      "CDATA_DEF obj2_cval 0\n",
      "CDATA_DEF o_a64_local_c 8\n",
      "CDATA_REL64 8 obj2_fn\nEND\n"
    ]
  );
  const [p1, e1] = xalParseXao1(rtTxt);
  const [p2, e2] = xalParseXao1(o2Txt);
  if ((al_truthy(e1) || al_truthy(e2))) {
    return ("a64 link parse failed: " + (al_truthy(e1) ? e1 : e2));
  } else {
    const [q1, d1] = xalDecodeXao2(xalEncodeXao2(p1));
    const [q2, d2] = xalDecodeXao2(xalEncodeXao2(p2));
    if ((al_truthy(d1) || al_truthy(d2))) {
      return ("a64 link XAO7 failed: " + (al_truthy(d1) ? d1 : d2));
    } else {
      const [td, tdErr] = xalMktempDir("xa_a64_linktest");
      if (al_truthy(tdErr)) {
        return tdErr;
      } else {
        const elfPath = xalPathJoin(td, "a64_test.elf");
        const [_stats, lerr] = xalLinkXaoObjects([q1, q2], elfPath, 65536n, 2n);
        if (al_truthy(lerr)) {
          xalRmTempDir(td);
          return ("a64 link failed: " + lerr);
        } else {
          const elf = readFile(elfPath);
          xalRmTempDir(td);
          const emach = ((xalReadU32At(elf, 16n) >> 16n) & 65535n);
          const p1Align = xalReadU64At(elf, al_wrap((64n + 48n)));
          const p2Off = xalReadU64At(elf, al_wrap((120n + 8n)));
          const p2Va = xalReadU64At(elf, al_wrap((120n + 16n)));
          const p2Align = xalReadU64At(elf, al_wrap((120n + 48n)));
          const wBl = xalReadU32At(elf, 192n);
          const wB = xalReadU32At(elf, 196n);
          const wAdrp = xalReadU32At(elf, 200n);
          const wAdd = xalReadU32At(elf, 204n);
          const vAbs64 = xalReadU64At(elf, 208n);
          const wPad1 = xalReadU32At(elf, 216n);
          const wLocAdrp = xalReadU32At(elf, 228n);
          const wLocAdd = xalReadU32At(elf, 232n);
          const wPad2 = xalReadU32At(elf, 244n);
          const wInit0 = xalReadU32At(elf, 256n);
          const wInit1 = xalReadU32At(elf, 260n);
          const wInit2 = xalReadU32At(elf, 264n);
          const wInit3 = xalReadU32At(elf, 268n);
          const wInitBl = xalReadU32At(elf, 272n);
          const wInit4 = xalReadU32At(elf, 276n);
          const wInit5 = xalReadU32At(elf, 280n);
          const wInit6 = xalReadU32At(elf, 284n);
          const vCrel64 = xalReadU64At(elf, 65552n);
          if ((!(emach === 183n))) {
            return ("a64 ELF64 e_machine expected 183, got " + al_str(emach));
          } else if ((!((p1Align === 65536n) && (p2Align === 65536n) && (p2Off === 65536n) && (p2Va === 4259840n)))) {
            return "a64 ELF64 64KiB p_align/dataoff mismatch";
          } else if ((!((wPad1 === 3573751839n) && (wPad2 === 3573751839n)))) {
            return "a64 inter-object NOP padding mismatch";
          } else if ((!(wBl === 2483027984n))) {
            return ("a64 CALL26 mismatch: " + al_str(wBl));
          } else if ((!(wB === 335544328n))) {
            return ("a64 JUMP26 mismatch: " + al_str(wB));
          } else if ((!((wAdrp === 2415919233n) && (wAdd === 2432696353n)))) {
            return "a64 external ADR21 mismatch";
          } else if ((!(vAbs64 === 4259848n))) {
            return ("a64 ABS64 mismatch: " + al_str(vAbs64));
          } else if ((!((wLocAdrp === 2415919234n) && (wLocAdd === 2432712770n)))) {
            return "a64 local ADR21 mismatch";
          } else if ((!((wInit0 === 2847898621n) &&
            (wInit1 === 2432697341n) &&
            (wInit2 === 3506455551n) &&
            (wInit3 === 2835382271n) &&
            (wInitBl === 2550136820n) &&
            (wInit4 === 2432697279n) &&
            (wInit5 === 2831252477n) &&
            (wInit6 === 3596551104n)))) {
            return "a64 xa_init_program stub mismatch";
          } else if ((!(vCrel64 === 4194532n))) {
            return "a64 CDATA_REL64 mismatch";
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Self-test verifying mixed-arch link rejection, AArch64 x16 veneer deduplication/encoding, and x86-64/aarch64 cache isolation. */
/** @caps (!fs !exec !actors !try) */
function xalStA64VeneerAndGuards() {
  const rtB = bytesConcat([bytesU32(2483027968n), bytesU32(335544320n), bytesU32(2483027968n), bytesU32(3596551104n)]);
  const qRt = xalBuildObjArch(
    "_runtime",
    null,
    true,
    rtB,
    [cons("_start", 0n)],
    [cons(0n, "target_far"), cons((al_wrap((1n << 29n)) | 4n), "target_far"), cons(8n, "target_near")],
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const o2B = xalRepeatChunk(bytesU32(3596551104n), 20n, null);
  const qO2 = xalBuildObjArch(
    "o_ven_",
    null,
    null,
    o2B,
    [cons("target_near", 0n), cons("target_far", 64n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const qX64 = xalBuildObj(
    "_runtime",
    null,
    true,
    xalBytesOf([195n]),
    [cons("_start", 0n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null
  );
  const [_ms, merr] = xalLinkXaoObjects([qX64, qO2], "/dev/null", 0n, 1n);
  if ((!(al_equal(merr, "Cannot link mixed x86-64 and aarch64 objects")))) {
    return ("a64 mixed-arch guard mismatch: " + (al_truthy(merr) ? merr : "nil"));
  } else {
    const [td, tdErr] = xalMktempDir("xa_a64_veneer");
    if (al_truthy(tdErr)) {
      return tdErr;
    } else {
      const elfPath = xalPathJoin(td, "a64_ven.elf");
      const [_st, verr] = xalLinkXaoObjectsWithThresh([qRt, qO2], elfPath, 65536n, 1n, 64n);
      if (al_truthy(verr)) {
        xalRmTempDir(td);
        return ("a64 veneer link failed: " + verr);
      } else {
        const elf = readFile(elfPath);
        xalRmTempDir(td);
        const tva = 4194592n;
        const wFarBl = xalReadU32At(elf, 192n);
        const wFarB = xalReadU32At(elf, 196n);
        const wNearBl = xalReadU32At(elf, 200n);
        const v0 = xalReadU32At(elf, 208n);
        const v1 = xalReadU32At(elf, 212n);
        const v2 = xalReadU32At(elf, 216n);
        const v3 = xalReadU32At(elf, 220n);
        const expV0 = (3531603984n | al_wrap(((tva & 65535n) << 5n)));
        const expV1 = (4070572048n | al_wrap((((tva >> 16n) & 65535n) << 5n)));
        const expV2 = (4072669200n | al_wrap((((tva >> 32n) & 65535n) << 5n)));
        const expV3 = 3592356352n;
        const kX64 = xalCompilerCacheKey("x86_64-linux", "same");
        const kA64 = xalCompilerCacheKey("aarch64-linux", "same");
        const fakeFs = [[0n, "a.aln", 1n, 0n, xalHash16("x")]];
        const [cliA64, cliErr1] = xalParseCli(["--target", "arm64-linux"], xalDefaultCliOpts());
        const [cliA64b, cliErr1b] = xalParseCli(["--target", "aarch64"], xalDefaultCliOpts());
        if ((!(wFarBl === 2483027972n))) {
          return ("a64 veneer bl mismatch: " + al_str(wFarBl));
        } else if ((!(wFarB === 335544323n))) {
          return ("a64 veneer b mismatch: " + al_str(wFarB));
        } else if ((!(wNearBl === 2483027974n))) {
          return ("a64 near direct bl mismatch: " + al_str(wNearBl));
        } else if ((!((v0 === expV0) && (v1 === expV1) && (v2 === expV2) && (v3 === expV3)))) {
          return "a64 x16 veneer instruction words mismatch";
        } else if ((!(xalReadU64At(elf, al_wrap((64n + 32n))) === 348n))) {
          return "a64 veneer island codeend / deduplication mismatch";
        } else if (al_equal(kX64, kA64)) {
          return "cache key collided between x86_64-linux and aarch64-linux";
        } else if (al_equal(xalPlanFileNameFor("x86_64-linux"), xalPlanFileNameFor("aarch64-linux"))) {
          return "plan file name collided across targets";
        } else if (al_equal(xalSigFileNameFor("x86_64-linux"), xalSigFileNameFor("aarch64-linux"))) {
          return "sig file name collided across targets";
        } else if (al_equal(xalManifestKey(kX64, fakeFs), xalManifestKey(kA64, fakeFs))) {
          return "manifest key collided across targets";
        } else if ((al_truthy(cliErr1) || (!(al_equal(al_at(cliA64, 8n), "aarch64-linux"))))) {
          return "alien-link --target arm64-linux normalization failed";
        } else if ((al_truthy(cliErr1b) || (!(al_equal(al_at(cliA64b, 8n), "aarch64-linux"))))) {
          return "alien-link --target aarch64 normalization failed";
        } else if ((xalErrOf(xalParseCli(["--target", "riscv64-linux"], xalDefaultCliOpts())) === null)) {
          return "alien-link invalid --target was not rejected";
        } else if ((xalErrOf(xalParseCli(["--backend", "elf"], xalDefaultCliOpts())) === null)) {
          return "alien-link --backend was not rejected";
        } else if ((xalErrOf(xalParseCli(["--target", "x86_64-linux-air"], xalDefaultCliOpts())) === null)) {
          return "alien-link --target x86_64-linux-air was not rejected";
        } else {
          return null;
        }
      }
    }
  }
}

/** Self-test verifying forward AArch64 veneer island placement and rejection of invalid ADR21 templates or rd=31. */
/** @caps (!fs !exec !actors !try) */
function xalStA64FwdVeneerAndGuards() {
  const thresh = 128n;
  const f0B = bytesConcat([bytesU32(2483027968n), bytesU32(3596551104n), bytesU32(3573751839n), bytesU32(3573751839n)]);
  const qF0 = xalBuildObjArch(
    "_runtime",
    null,
    true,
    f0B,
    [cons("_start", 0n)],
    [cons(0n, "target_in_obj2")],
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const f1B = xalRepeatChunk(bytesU32(3596551104n), 40n, null);
  const qF1 = xalBuildObjArch(
    "o_mid_",
    null,
    null,
    f1B,
    null,
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const f2B = xalRepeatChunk(bytesU32(3596551104n), 4n, null);
  const qF2 = xalBuildObjArch(
    "o_end_",
    null,
    null,
    f2B,
    [cons("target_in_obj2", 0n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const [td, tdErr] = xalMktempDir("xa_a64_fwdven");
  if (al_truthy(tdErr)) {
    return tdErr;
  } else {
    const elfPath = xalPathJoin(td, "a64_fwd.elf");
    const [_st, ferr] = xalLinkXaoObjectsWithThresh([qF0, qF1, qF2], elfPath, 65536n, 1n, thresh);
    if (al_truthy(ferr)) {
      xalRmTempDir(td);
      return ("a64 forward veneer link failed: " + ferr);
    } else {
      const elf = readFile(elfPath);
      xalRmTempDir(td);
      const pc = 4194496n;
      const veneerVa = 4194512n;
      const obj1Va = 4194528n;
      const tva = 4194688n;
      const initEndVa = 4194748n;
      const wBl = xalReadU32At(elf, 192n);
      const v0 = xalReadU32At(elf, 208n);
      const v1 = xalReadU32At(elf, 212n);
      const v2 = xalReadU32At(elf, 216n);
      const v3 = xalReadU32At(elf, 220n);
      const expV0 = (3531603984n | al_wrap(((tva & 65535n) << 5n)));
      const expV1 = (4070572048n | al_wrap((((tva >> 16n) & 65535n) << 5n)));
      const expV2 = (4072669200n | al_wrap((((tva >> 32n) & 65535n) << 5n)));
      const expV3 = 3592356352n;
      const badNopTxt = bytesConcat(
        [
          "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
          "TEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\n",
          "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
          "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
          "CDATA_DEF rt_c 0\nEND\n"
        ]
      );
      const badXzrTxt = bytesConcat(
        [
          "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
          "TEXT_LEN 8\nTEXT_HEX 1f000090ff030091\n",
          "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
          "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
          "CDATA_DEF rt_c 0\nEND\n"
        ]
      );
      const rtagBad = xaTry(
        (() => {
          return xalA64RelTag(4n);
        })
      );
      const [onop, _e1] = xalParseXao1(badNopTxt);
      const [oxzr, _e2] = xalParseXao1(badXzrTxt);
      if (((al_wrap((tva - pc)) < thresh) || (al_wrap((initEndVa - pc)) <= thresh))) {
        return "a64 forward veneer test geometry invalid";
      } else if (((veneerVa >= obj1Va) || (al_wrap((veneerVa - pc)) >= thresh))) {
        return "a64 forward veneer placement invalid";
      } else if ((!(wBl === 2483027972n))) {
        return ("a64 forward veneer bl mismatch: " + al_str(wBl));
      } else if ((!((v0 === expV0) && (v1 === expV1) && (v2 === expV2) && (v3 === expV3)))) {
        return "a64 forward veneer x16 words mismatch";
      } else if (al_truthy(xalStLacksP(
        xalErrOf(xalLinkXaoObjects([onop], "/dev/null", 65536n, 1n)),
        "invalid AArch64 ADR21 template or rd=31"
      ))) {
        return "a64 ADR21 NOP;NOP template was not rejected";
      } else if (al_truthy(xalStLacksP(
        xalErrOf(xalLinkXaoObjects([oxzr], "/dev/null", 65536n, 1n)),
        "invalid AArch64 ADR21 template or rd=31"
      ))) {
        return "a64 ADR21 rd=31 (XZR/SP) was not rejected";
      } else if ((!(al_equal(xalNormTarget("arm64-linux"), "aarch64-linux") &&
        al_equal(xalNormTarget("aarch64"), "aarch64-linux") &&
        al_equal(xalNormTarget("arm64"), "aarch64-linux") &&
        al_equal(xalNormTarget("x86-64-linux"), "x86_64-linux") &&
        al_equal(xalNormTarget("aarch64-apple-darwin"), "aarch64-apple-darwin") &&
        al_equal(xalNormTarget("arm64-darwin"), "aarch64-apple-darwin") &&
        al_equal(xalNormTarget("macos-arm64"), "aarch64-apple-darwin") &&
        (!(al_equal(xalCompilerCacheKey("aarch64-apple-darwin", "same"), xalCompilerCacheKey("aarch64-linux", "same")))) &&
        (!(al_equal(xalCompilerCacheKey("aarch64-apple-darwin", "same"), xalCompilerCacheKey("x86_64-linux", "same")))) &&
        (xalNormTarget("riscv64-linux") === null)))) {
        return "xal-norm-target failed";
      } else if ((!(al_eq(al_at(rtagBad, 0n), sym("err"))))) {
        return "xal-a64-rel-tag accepted invalid kind 4";
      } else {
        return null;
      }
    }
  }
}

/** Self-test verifying xa_init_* -> rt_freeze_const_globals -> xa_top_* startup ordering on x86-64 and AArch64. */
function xalStInitFreezeTopOrder() {
  const xRt = xalBuildObj(
    "_runtime",
    null,
    true,
    xalBytesOf([195n, 195n]),
    [cons("_start", 0n), cons("rt_freeze_const_globals", 1n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null
  );
  const xU1 = xalBuildObj(
    "u1",
    "xa_init_u1",
    null,
    xalBytesOf([195n]),
    [cons("xa_init_u1", 0n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null
  );
  const xU2 = xalBuildObj(
    "u2",
    "xa_init_u2",
    null,
    xalBytesOf([195n, 195n]),
    [cons("xa_init_u2", 0n), cons("xa_top_u2", 1n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null
  );
  const xU3 = xalBuildObj(
    "u3",
    "xa_init_u3",
    null,
    xalBytesOf([195n, 195n]),
    [cons("xa_init_u3", 0n), cons("xa_top_u3", 1n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null
  );
  const aRet = bytesU32(3596551104n);
  const aRet2 = bytesConcat([aRet, aRet]);
  const aRt = xalBuildObjArch(
    "_runtime",
    null,
    true,
    aRet2,
    [cons("_start", 0n), cons("rt_freeze_const_globals", 4n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const aU1 = xalBuildObjArch(
    "u1",
    "xa_init_u1",
    null,
    aRet,
    [cons("xa_init_u1", 0n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const aU2 = xalBuildObjArch(
    "u2",
    "xa_init_u2",
    null,
    aRet2,
    [cons("xa_init_u2", 0n), cons("xa_top_u2", 4n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const aU3 = xalBuildObjArch(
    "u3",
    "xa_init_u3",
    null,
    aRet2,
    [cons("xa_init_u3", 0n), cons("xa_top_u3", 4n)],
    null,
    "",
    null,
    "",
    null,
    "",
    null,
    null,
    null,
    true
  );
  const expFull = ["xa_init_u1", "xa_init_u2", "xa_init_u3", "rt_freeze_const_globals", "xa_top_u2", "xa_top_u3"];
  const expNotop = ["xa_init_u1"];
  const expNofreeze = ["xa_init_u2", "xa_top_u2"];
  const tx1 = xalP1LayoutText(xalIdxList([xRt, xU1, xU2, xU3], 0n, null), null, 134217728n);
  const tx2 = xalP1LayoutText(xalIdxList([xRt, xU1], 0n, null), null, 134217728n);
  const tx3 = xalP1LayoutText(xalIdxList([xU2], 0n, null), null, 134217728n);
  const ta1 = xalP1LayoutText(xalIdxList([aRt, aU1, aU2, aU3], 0n, null), true, 134217728n);
  const ta2 = xalP1LayoutText(xalIdxList([aRt, aU1], 0n, null), true, 134217728n);
  const ta3 = xalP1LayoutText(xalIdxList([aU2], 0n, null), true, 134217728n);
  if ((al_truthy(al_at(tx1, 12n)) || (!(al_equal(al_at(tx1, 1n), expFull))))) {
    return "x64 init/freeze/top ordering mismatch";
  } else if ((al_truthy(al_at(tx2, 12n)) || (!(al_equal(al_at(tx2, 1n), expNotop))))) {
    return "x64 no-top init list mismatch";
  } else if ((al_truthy(al_at(tx3, 12n)) || (!(al_equal(al_at(tx3, 1n), expNofreeze))))) {
    return "x64 no-freeze init/top list mismatch";
  } else if ((al_truthy(al_at(ta1, 12n)) || (!(al_equal(al_at(ta1, 1n), expFull))))) {
    return "a64 init/freeze/top ordering mismatch";
  } else if ((al_truthy(al_at(ta2, 12n)) || (!(al_equal(al_at(ta2, 1n), expNotop))))) {
    return "a64 no-top init list mismatch";
  } else if ((al_truthy(al_at(ta3, 12n)) || (!(al_equal(al_at(ta3, 1n), expNofreeze))))) {
    return "a64 no-freeze init/top list mismatch";
  } else {
    return null;
  }
}

/** Verify a linked ELF64's xa_exports_table + BTBL + barrier layout at file offset exp-off for one architecture. */
/** @param {string} elf @param {bigint} expOff @param {bigint} cva @param {bigint} rtVa @param {bigint} objBarVa @param {string} tag */
function xalStCheckBtblElf(elf, expOff, cva, rtVa, objBarVa, tag) {
  const e0Cstr = xalReadU64At(elf, expOff);
  const e0Clo = xalReadU64At(elf, al_wrap((expOff + 8n)));
  const e0Ar = xalReadU64At(elf, al_wrap((expOff + 16n)));
  const t0Q0 = xalReadU64At(elf, al_wrap((expOff + 24n)));
  const t0Q1 = xalReadU64At(elf, al_wrap((expOff + 32n)));
  const t0Q2 = xalReadU64At(elf, al_wrap((expOff + 40n)));
  const b0Q0 = xalReadU64At(elf, al_wrap((expOff + 48n)));
  const b0Q1 = xalReadU64At(elf, al_wrap((expOff + 56n)));
  const b0Q2 = xalReadU64At(elf, al_wrap((expOff + 64n)));
  const b1Cstr = xalReadU64At(elf, al_wrap((expOff + 72n)));
  const b1Clo = xalReadU64At(elf, al_wrap((expOff + 80n)));
  const b2Cstr = xalReadU64At(elf, al_wrap((expOff + 96n)));
  const b2Clo = xalReadU64At(elf, al_wrap((expOff + 104n)));
  const b3Cstr = xalReadU64At(elf, al_wrap((expOff + 120n)));
  const b3Clo = xalReadU64At(elf, al_wrap((expOff + 128n)));
  const b4Q0 = xalReadU64At(elf, al_wrap((expOff + 144n)));
  const b4Q1 = xalReadU64At(elf, al_wrap((expOff + 152n)));
  const b4Q2 = xalReadU64At(elf, al_wrap((expOff + 160n)));
  const endQ0 = xalReadU64At(elf, al_wrap((expOff + 168n)));
  const endQ1 = xalReadU64At(elf, al_wrap((expOff + 176n)));
  const endQ2 = xalReadU64At(elf, al_wrap((expOff + 184n)));
  if ((!((e0Cstr === al_wrap((cva + 72n))) && (e0Clo === cva) && (e0Ar === 1n)))) {
    return (tag + ": public export entry mismatch");
  } else if ((!((t0Q0 === 0n) && (t0Q1 === 1112817986n) && (t0Q2 === 0n)))) {
    return (tag + ": BTBL sentinel terminator mismatch");
  } else if ((!((b0Q0 === 1n) && (b0Q1 === 0n) && (b0Q2 === rtVa)))) {
    return (tag + ": runtime barrier entry mismatch");
  } else if ((!((b1Cstr === al_wrap((cva + 72n))) && (b1Clo === cva)))) {
    return (tag + ": BTBL public entry mismatch");
  } else if ((!((b2Cstr === al_wrap((cva + 80n))) && (b2Clo === al_wrap((cva + 24n)))))) {
    return (tag + ": BTBL private def- entry mismatch");
  } else if ((!((b3Cstr === al_wrap((cva + 80n))) && (b3Clo === al_wrap((cva + 48n)))))) {
    return (tag + ": BTBL lifted-lambda entry mismatch");
  } else if ((!((b4Q0 === 1n) && (b4Q1 === 0n) && (b4Q2 === objBarVa)))) {
    return (tag + ": object non-user barrier entry mismatch");
  } else if ((!((endQ0 === 0n) && (endQ1 === 0n) && (endQ2 === 0n)))) {
    return (tag + ": BTBL trailing zero terminator mismatch");
  } else {
    return null;
  }
}

/** Verify M1/M2 short-closure (< 16B) guards across XAO1 parse, lazy xclo:* link, binary XAO7 EXPORT, and valid slow BTBL. */
/** @param {readonly unknown[]} rx1 @caps (!fs !exec !actors !try) */
function xalStBtblShortCloGuards(rx1) {
  const [_s1, es1] = xalParseXao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nEXPORT f xclo:f o_l_xen_1 0\nEND\n");
  const [_s2, es2] = xalParseXao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nBTBL xclo:f o_l_xen_1\nEND\n");
  const [_s3, es3] = xalParseXao1("XAO1 o_g_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:g 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6700000000000000\nCDATA_DEF glob_clo 0\nCDATA_DEF glob_str 0\nBTBL glob_clo glob_str\nEND\n");
  const [oaShort, eoaS] = xalParseXao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_DEF xclo:short_f 0\nEND\n");
  const [obShort, eobS] = xalParseXao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:short_f o_b_xen_1\nEND\n");
  const [oaOk, eoaOk] = xalParseXao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 24\nCDATA_HEX 000000000000000000000000000000000000000000000000\nCDATA_DEF xclo:ext_f 0\nEND\n");
  const [obOk, eobOk] = xalParseXao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:ext_f o_b_xen_1\nEND\n");
  if ((es1 === null)) {
    return "short local EXPORT closure (< 16B) was not rejected at parse time";
  } else if ((es2 === null)) {
    return "short local BTBL xclo closure (< 16B) was not rejected at parse time";
  } else if ((es3 === null)) {
    return "short local BTBL global closure (< 16B) was not rejected at parse time";
  } else if ((al_truthy(eoaS) || al_truthy(eobS) || al_truthy(eoaOk) || al_truthy(eobOk))) {
    return ("cross-object BTBL fixture parse failed: " + (al_truthy(eoaS) ? eoaS : (al_truthy(eobS) ? eobS : (al_truthy(eoaOk) ? eoaOk : eobOk))));
  } else {
    const xshortRes = xaTry(
      (() => {
        return xalLinkXaoObjects([rx1, oaShort, obShort], "/dev/null", 65536n, 1n);
      })
    );
    const badExpBin = bytesConcat([bytesU32(1n), "f", bytesU32(16n), bytesU32(0n), bytesU32(0n)]);
    const okBtBin = bytesConcat([bytesU32(0n), bytesU32(0n)]);
    const obBinBase = mapPut(mapPut(mapPut(xalBuildObjFull(
      "o_x_",
      null,
      null,
      xalBytesOf([195n]),
      null,
      null,
      "",
      null,
      "",
      null,
      xalZeros(24n),
      null,
      null,
      null,
      null,
      null,
      null
    ), 14n, badExpBin), 23n, okBtBin), 24n, 1n);
    const binExpRes = xaTry(
      (() => {
        return xalLinkXaoObjects([rx1, obBinBase], "/dev/null", 65536n, 1n);
      })
    );
    if ((!(al_eq(al_at(xshortRes, 0n), sym("err"))))) {
      return "cross-object 8B lazy xclo:* BTBL target was not rejected at link time";
    } else if ((!(al_eq(al_at(binExpRes, 0n), sym("err"))))) {
      return "binary XAO7 8B local EXPORT closure alongside BTBL was not rejected at link time";
    } else {
      const [td, tdErr] = xalMktempDir("xa_btbl_slow");
      if (al_truthy(tdErr)) {
        return tdErr;
      } else {
        const elfP = xalPathJoin(td, "slow_bt.elf");
        const [_st, slErr] = xalLinkXaoObjects([rx1, oaOk, obOk], elfP, 65536n, 1n);
        xalRmTempDir(td);
        if (al_truthy(slErr)) {
          return ("valid cross-object lazy xclo:* BTBL slow link failed: " + slErr);
        } else {
          return null;
        }
      }
    }
  }
}

/** Self-test verifying XAO7 BTBL + USER_TEXT_END round-trips, stale XAO6 rejection, and x86-64/AArch64 ELF64 BTBL layouts. */
/** @caps (!fs !exec !actors !try) */
function xalStBtblAndXao7() {
  const cdataHex = xalHexEncode(bytesConcat([xalZeros(72n), "pub", xalZeros(5n), "prv", xalZeros(5n)]));
  const rtX64Txt = "XAO1 _runtime\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n";
  const oX64Txt = bytesConcat(
    [
      "XAO1 o_bt_\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3\n",
      "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xlam_0 8\nTEXT_DEF init_bt 12\n",
      "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
      cdataHex,
      "\n",
      "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
      "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
      "EXPORT pub xclo:pub o_bt_xen_1 1\n",
      "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
      "USER_TEXT_END 12\nEND\n"
    ]
  );
  const rtA64Txt = "XAO1 _runtime\nARCH aarch64\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n";
  const oA64Txt = bytesConcat(
    [
      "XAO1 o_bt_\nARCH aarch64\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c0035fd6c0035fd6c0035fd6c0035fd6\n",
      "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xfn_lam_0 8\nTEXT_DEF init_bt 12\n",
      "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
      cdataHex,
      "\n",
      "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
      "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
      "EXPORT pub xclo:pub o_bt_xen_1 1\n",
      "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
      "USER_TEXT_END 12\nEND\n"
    ]
  );
  const staleXao6 = bytesConcat(["XAO6", xalZeros(88n)]);
  const decStale = xaTry(
    (() => {
      return xalDecodeXao2(staleXao6);
    })
  );
  const truncBt = bytesConcat(["XAO7", xalZeros(80n), bytesU32(4n), bytesU32(4294967295n), bytesU32(0n)]);
  const decTruncBt = xaTry(
    (() => {
      return xalDecodeXao2(truncBt);
    })
  );
  if ((!(al_eq(al_at(decStale, 0n), sym("err"))))) {
    return "stale XAO6 magic was not rejected by XAO7 decoder";
  } else if ((!(al_eq(al_at(decTruncBt, 0n), sym("err"))))) {
    return "truncated XAO7 btbl section was not rejected by decoder";
  } else if ((xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 1\nUSER_TEXT_END 2\nEND\n")) === null)) {
    return "duplicate USER_TEXT_END was not rejected";
  } else if ((xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 8\nEND\n")) === null)) {
    return "out-of-bounds USER_TEXT_END was not rejected";
  } else if ((xalErrOf(xalParseXao1("XAO1 o_b_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nUSER_TEXT_END 2\nEND\n")) === null)) {
    return "unaligned AArch64 USER_TEXT_END was not rejected";
  } else if ((xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nBTBL @cdata+999 @cdata+0\nEND\n")) === null)) {
    return "out-of-bounds BTBL @cdata offset was not rejected";
  } else if (al_truthy(xalStLacksP(
    xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT f @cdata+4 @cdata+0 0\nEND\n")),
    "EXPORT @cdata offset out of range"
  ))) {
    return "out-of-bounds EXPORT @cdata offset was not rejected";
  } else {
    return xalBinds(
      rx1(er1)(xalParseXao1(rtX64Txt))(
        ox1(eo1)(xalParseXao1(oX64Txt)),
        ra1(era1)(xalParseXao1(rtA64Txt)),
        oa1(eoa1)(xalParseXao1(oA64Txt))
      ),
      (
        (al_truthy(er1) || al_truthy(eo1) || al_truthy(era1) || al_truthy(eoa1))
          ? ("btbl XAO1 parse failed: " + (al_truthy(er1) ? er1 : (al_truthy(eo1) ? eo1 : (al_truthy(era1) ? era1 : eoa1))))
          : (() => {
            const gerr = xalStBtblShortCloGuards(rx1);
            if (al_truthy(gerr)) {
              return gerr;
            } else {
              const ex1 = xalEncodeXao2(ox1);
              const ea1 = xalEncodeXao2(oa1);
              const [dx1, edx1] = xalDecodeXao2(ex1);
              const [da1, eda1] = xalDecodeXao2(ea1);
              if ((al_truthy(edx1) || al_truthy(eda1))) {
                return ("btbl XAO7 decode failed: " + (al_truthy(edx1) ? edx1 : eda1));
              } else if (((!(al_truthy(stringEqAt(ex1, 0n, "XAO7")))) || (!(al_truthy(stringEqAt(ea1, 0n, "XAO7")))))) {
                return "XAO7 magic missing from encoded object";
              } else if (((!(al_len(dx1) === 27n)) || (!(al_at(dx1, 24n) === 12n)) || (al_len(al_at(dx1, 23n)) === 0n))) {
                return "x86-64 XAO7 BTBL/USER_TEXT_END decode mismatch";
              } else if (((!(al_len(da1) === 27n)) || (!(al_at(da1, 24n) === 12n)) || (al_len(al_at(da1, 23n)) === 0n))) {
                return "a64 XAO7 BTBL/USER_TEXT_END decode mismatch";
              } else {
                const sx1 = xalSerializeXao1(dx1);
                const sa1 = xalSerializeXao1(da1);
                if (((stringFind(sx1, "BTBL @cdata+24 @cdata+80\n", 0n) < 0n) ||
                  (stringFind(sx1, "USER_TEXT_END 12\n", 0n) < 0n) ||
                  (stringFind(sa1, "BTBL @cdata+48 @cdata+80\n", 0n) < 0n) ||
                  (stringFind(sa1, "USER_TEXT_END 12\n", 0n) < 0n))) {
                  return "XAO1 serializer missing BTBL or USER_TEXT_END lines";
                } else {
                  return xalBinds(
                    rx2(_er2)(xalParseXao1(xalSerializeXao1(rx1)))(
                      ox2(eo2)(xalParseXao1(sx1)),
                      ra2(_era2)(xalParseXao1(xalSerializeXao1(ra1))),
                      oa2(eoa2)(xalParseXao1(sa1))
                    ),
                    (
                      (al_truthy(eo2) || al_truthy(eoa2))
                        ? ("btbl XAO1 round-trip parse failed: " + (al_truthy(eo2) ? eo2 : eoa2))
                        : (() => {
                          const [td, tdErr] = xalMktempDir("xa_btbl_test");
                          if (al_truthy(tdErr)) {
                            return tdErr;
                          } else {
                            const elfX64 = xalPathJoin(td, "bt_x64.elf");
                            const elfA64 = xalPathJoin(td, "bt_a64.elf");
                            const [_s1, l1] = xalLinkXaoObjects([rx2, ox2], elfX64, 65536n, 1n);
                            const [_s2, l2] = xalLinkXaoObjects([ra2, oa2], elfA64, 65536n, 1n);
                            if ((al_truthy(l1) || al_truthy(l2))) {
                              xalRmTempDir(td);
                              return ("btbl link failed: " + (al_truthy(l1) ? l1 : l2));
                            } else {
                              const bx = readFile(elfX64);
                              const ba = readFile(elfA64);
                              xalRmTempDir(td);
                              const cx = xalStCheckBtblElf(bx, 4184n, 4198400n, 4194496n, 4194572n, "x86-64 btbl");
                              if (al_truthy(cx)) {
                                return cx;
                              } else {
                                return xalStCheckBtblElf(ba, 65624n, 4259840n, 4194496n, 4194540n, "a64 btbl");
                              }
                            }
                          }
                        })()
                    )
                  );
                }
              }
            }
          })()
      )
    );
  }
}

/** A nonzero .text slice bias must not change branch PCs or local target bases on either architecture. */
function xalStRelocSliceBias() {
  const tb = xalZeros(16n);
  const base = 4194304n;
  const bvas = [base, 0n, 0n, 0n];
  const vas = bytesU64(al_wrap((base + 32n)));
  const tr = bytesConcat([bytesU32(0n), bytesU32(0n), bytesU32(8n), bytesU32(2147483648n)]);
  const x64 = xalPatchJobText(tb, tr, 0n, 16n, 0n, bvas, vas, null, "bias");
  const a64Cfg = [null, 134217728n];
  const a64 = xalPatchJobText(tb, tr, 0n, 16n, 0n, bvas, vas, a64Cfg, "bias");
  const xb = xalPatchJobText(al_sub(tb, 8n, 16n), al_sub(tr, 8n, 16n), 0n, 8n, 8n, bvas, vas, null, "bias");
  const ab = xalPatchJobText(al_sub(tb, 8n, 16n), al_sub(tr, 8n, 16n), 0n, 8n, 8n, bvas, vas, a64Cfg, "bias");
  const xo = xalPatchJobText(al_sub(tb, 8n, 16n), al_sub(tr, 0n, 8n), 0n, 8n, 8n, bvas, vas, null, "bias");
  const ao = xalPatchJobText(al_sub(tb, 8n, 16n), al_sub(tr, 0n, 8n), 0n, 8n, 8n, bvas, vas, a64Cfg, "bias");
  if ((al_truthy(al_at(x64, 1n)) ||
    al_truthy(al_at(a64, 1n)) ||
    al_truthy(al_at(xb, 1n)) ||
    al_truthy(al_at(ab, 1n)))) {
    return "Relocation slice patch failed";
  } else if ((!(al_equal(al_at(xb, 0n), al_sub((al_at(x64, 0n)), 8n, 16n))))) {
    return "x86-64 relocation slice changed PC displacement";
  } else if ((!(al_equal(al_at(ab, 0n), al_sub((al_at(a64, 0n)), 8n, 16n))))) {
    return "AArch64 relocation slice changed PC displacement";
  } else if ((!(al_truthy(al_at(xo, 1n)) && al_truthy(al_at(ao, 1n))))) {
    return "Relocation before the slice was not rejected";
  } else {
    return null;
  }
}

/** Check local BTBL boundary offsets and both orders of mixed local/external fields. */
function xalStBtblFraming() {
  const clo = bytesU32(0n);
  const name = bytesU32(15n);
  const ext = (bytesU32(4294967295n) + bytesU32(1n) + "n");
  const local = (clo + name);
  const extFirst = (ext + name + local);
  const extLast = (local + clo + ext);
  if ((!(al_truthy(xalValidateBtblBin(local, 0n, 8n, 16n))))) {
    return "Local BTBL boundary offsets were rejected";
  } else if ((al_truthy(xalValidateBtblBin(local, 0n, 8n, 15n)) ||
    al_truthy(xalValidateBtblBin((clo + bytesU32(16n)), 0n, 8n, 16n)) ||
    al_truthy(xalValidateBtblBin(local, 0n, 7n, 16n)))) {
    return "Invalid local BTBL framing or offset was accepted";
  } else if ((!(al_truthy(xalValidateBtblBin(extFirst, 0n, al_len(extFirst), 16n)) &&
    al_truthy(xalValidateBtblBin(extLast, 0n, al_len(extLast), 16n))))) {
    return "Mixed local/external BTBL framing was rejected";
  } else if (al_truthy(xalValidateBtblBin(extLast, 0n, al_wrap((al_len(extLast) - 1n)), 16n))) {
    return "Truncated external BTBL field was accepted";
  } else {
    return null;
  }
}

/** Build a synthetic Mach-O 64-bit object with `n` external symbols in reverse name order plus one trailing duplicate. */
// local
/** @param {bigint} k @param {bigint} n @param {bigint} stOff @param {XalStrlist} nlistAcc @param {XalStrlist} strAcc @returns {readonly unknown[]} */
function xalStMakeMachoSyms(k, n, stOff, nlistAcc, strAcc) {
  if ((k >= n)) {
    const dup = bytesConcat([bytesU32(1n), bytesByte(15n), bytesByte(1n), xalBytesOf([0n, 0n]), xalZeros(8n)]);
    const nlists = bytesConcat(reverse(cons(dup, nlistAcc)));
    const strtab = bytesConcat(cons(bytesByte(0n), reverse(strAcc)));
    return [nlists, strtab];
  } else {
    const nm = ("_s" + al_str(al_wrap((n - k))));
    const rec = bytesConcat([bytesU32(stOff), bytesByte(15n), bytesByte(1n), xalBytesOf([0n, 0n]), xalZeros(8n)]);
    return xalStMakeMachoSyms(al_wrap((k + 1n)), n, al_wrap((stOff + al_wrap((al_len(nm) + 1n)))), cons(rec, nlistAcc), cons((nm + bytesByte(0n)), strAcc));
  }
}

/** Verify XAO7 decode rejects hostile exports/relocs, Mach-O symtab sorts O(N log N) within strsize, and COFF rejects offset < 4. */
/** @caps !try @returns {unknown} */
function xalStXao7HostileDecode() {
  const base = xalBuildObjFull(
    "o_h_",
    null,
    null,
    xalBytesOf([195n, 195n, 195n, 195n]),
    null,
    null,
    "",
    null,
    "",
    null,
    xalZeros(16n),
    null,
    null,
    null,
    null,
    null,
    null
  );
  const badExpTrunc = xalEncodeXao2(mapPut(base, 14n, "abc"));
  const badExpClo = xalEncodeXao2(mapPut(base, 14n, bytesConcat([bytesU32(1n), "f", bytesU32(8n), bytesU32(0n), bytesU32(0n)])));
  const badExpCstr = xalEncodeXao2(mapPut(base, 14n, bytesConcat([bytesU32(1n), "f", bytesU32(0n), bytesU32(12n), bytesU32(0n)])));
  const badRelLoc = xalEncodeXao2(mapPut(base, 11n, (bytesU32(0n) + bytesU32(2684354559n))));
  const badRelExt = xalEncodeXao2(mapPut(base, 11n, (bytesU32(0n) + bytesU32(9n))));
  const badCrelOff = xalEncodeXao2(mapPut(base, 12n, (bytesU32(12n) + bytesU32(2147483648n))));
  const ms = xalStMakeMachoSyms(0n, 512n, 1n, null, null);
  const nlists = al_at(ms, 0n);
  const strtab = al_at(ms, 1n);
  const symoff = 56n;
  const stroff = al_wrap((symoff + al_len(nlists)));
  const lc = bytesConcat(
    [
      bytesU32(2n),
      bytesU32(24n),
      bytesU32(symoff),
      bytesU32(513n),
      bytesU32(stroff),
      bytesU32(al_len(strtab))
    ]
  );
  const mh = bytesConcat(
    [
      bytesU32(4277009103n),
      bytesU32(16777228n),
      bytesU32(0n),
      bytesU32(1n),
      bytesU32(1n),
      bytesU32(24n),
      bytesU32(0n),
      bytesU32(0n)
    ]
  );
  const mobj = bytesConcat([mh, lc, nlists, strtab, "TRAILING_GARBAGE"]);
  const msyms = xalMachoExtSyms(mobj);
  const cstr = (bytesU32(16n) + "_ok_long_sym");
  const csymBad = bytesConcat([bytesU32(0n), bytesU32(2n), bytesU32(0n), xalBytesOf([1n, 0n, 0n, 0n, 2n, 0n])]);
  const csymOk = bytesConcat([bytesU32(0n), bytesU32(4n), bytesU32(0n), xalBytesOf([1n, 0n, 0n, 0n, 2n, 0n])]);
  const cobj = bytesConcat(
    [
      xalBytesOf([100n, 134n, 1n, 0n]),
      xalZeros(4n),
      bytesU32(20n),
      bytesU32(2n),
      xalZeros(4n),
      csymBad,
      csymOk,
      cstr,
      "JUNK"
    ]
  );
  const csyms = xalCoffExtSymsLoop(cobj, 20n, 2n, 56n, 72n, 0n, null);
  const badXao7Oob = bytesConcat(
    [
      "XAO7",
      xalZeros(4n),
      bytesU32(1n),
      xalZeros(44n),
      bytesU32(16n),
      xalZeros(28n),
      bytesU32(4294967295n)
    ]
  );
  const badXao8Oob = bytesConcat(
    [
      "XAO8",
      xalZeros(4n),
      bytesU32(1n),
      xalZeros(44n),
      bytesU32(16n),
      xalZeros(36n),
      bytesU32(4294967295n)
    ]
  );
  const x7Err = (() => {
    const [_o, e] = xalDecodeXao2Safe(badXao7Oob);
    return e;
  })();
  const x8Err = (() => {
    const [_o, e] = xalDecodeXao2Safe(badXao8Oob);
    return e;
  })();
  const mbRec = bytesConcat([bytesU32(1n), bytesByte(15n), bytesByte(1n), xalBytesOf([0n, 0n]), xalZeros(8n)]);
  const mbNlists = xalRepeatChunk(mbRec, 512n, null);
  const mbStr = (bytesByte(0n) + xalRepeatChunk("AAAAAAAA", 256n, null));
  const mbLc = bytesConcat(
    [
      bytesU32(2n),
      bytesU32(24n),
      bytesU32(56n),
      bytesU32(512n),
      bytesU32(al_wrap((56n + al_len(mbNlists)))),
      bytesU32(al_len(mbStr))
    ]
  );
  const mbSyms = xalMachoExtSyms(bytesConcat([mh, mbLc, mbNlists, mbStr]));
  const cbRec = bytesConcat([bytesU32(0n), bytesU32(4n), bytesU32(0n), xalBytesOf([1n, 0n, 0n, 0n, 2n, 0n])]);
  const cbSymsBin = xalRepeatChunk(cbRec, 512n, null);
  const cbStr = (bytesU32(2052n) + xalRepeatChunk("BBBBBBBB", 256n, null));
  const cbObj = bytesConcat(
    [
      xalBytesOf([100n, 134n, 1n, 0n]),
      xalZeros(4n),
      bytesU32(20n),
      bytesU32(512n),
      xalZeros(4n),
      cbSymsBin,
      cbStr
    ]
  );
  const cbSyms = xalCoffExtSymsLoop(cbObj, 20n, 512n, al_wrap((20n + al_len(cbSymsBin))), al_len(cbObj), 0n, null);
  const moNlists = xalStMakeMachoOverlapNlists(1n, 257n, null);
  const moLc = bytesConcat(
    [
      bytesU32(2n),
      bytesU32(24n),
      bytesU32(56n),
      bytesU32(256n),
      bytesU32(al_wrap((56n + al_len(moNlists)))),
      bytesU32(al_len(mbStr))
    ]
  );
  const moSyms = xalMachoExtSyms(bytesConcat([mh, moLc, moNlists, mbStr]));
  if (((() => {
    const [_o, e] = xalDecodeXao2Safe(badExpTrunc);
    return e;
  })() === null)) {
    return "Hostile truncated XAO7 exports accepted";
  } else if (((() => {
    const [_o, e] = xalDecodeXao2Safe(badExpClo);
    return e;
  })() === null)) {
    return "Hostile OOB XAO7 export closure accepted";
  } else if (((() => {
    const [_o, e] = xalDecodeXao2Safe(badExpCstr);
    return e;
  })() === null)) {
    return "Hostile OOB XAO7 export cstring accepted";
  } else if (((() => {
    const [_o, e] = xalDecodeXao2Safe(badRelLoc);
    return e;
  })() === null)) {
    return "Hostile OOB XAO7 local reloc target accepted";
  } else if (((() => {
    const [_o, e] = xalDecodeXao2Safe(badRelExt);
    return e;
  })() === null)) {
    return "Hostile OOB XAO7 ext reloc index accepted";
  } else if (((() => {
    const [_o, e] = xalDecodeXao2Safe(badCrelOff);
    return e;
  })() === null)) {
    return "Hostile OOB XAO7 crel patch site accepted";
  } else if ((!(stringp(x7Err) && (stringFind(x7Err, "payload length mismatch", 0n) >= 0n)))) {
    return ("Hostile XAO7 OOB rel_syms gave wrong error: " + al_str(x7Err));
  } else if ((!(stringp(x8Err) && (stringFind(x8Err, "payload length mismatch", 0n) >= 0n)))) {
    return ("Hostile XAO8 OOB rel_syms gave wrong error: " + al_str(x8Err));
  } else if ((!((xalListLen(mbSyms) === 1n) && (al_len(head(mbSyms)) === 2048n)))) {
    return "Mach-O duplicate strx symtab bomb did not deduplicate to 1 symbol";
  } else if ((!((xalListLen(cbSyms) === 1n) && (al_len(head(cbSyms)) === 2048n)))) {
    return "COFF duplicate strtab-offset symtab bomb did not deduplicate to 1 symbol";
  } else if ((xalListLen(moSyms) > 48n)) {
    return "Mach-O overlapping-suffix symtab bomb exceeded O(N) byte cap";
  } else if ((!(xalListLen(msyms) === 512n))) {
    return "Mach-O ext sym sort/dedup count mismatch";
  } else if ((!(al_equal(head(msyms), "_s1")))) {
    return "Mach-O ext sym sort order mismatch";
  } else if ((!(al_equal(csyms, ["_ok_long_sym"])))) {
    return "COFF ext-syms failed strtab boundary/header-offset check";
  } else {
    return null;
  }
}

/** Build Mach-O nlist_64 records with distinct strx offsets k..lim-1 for overlapping-suffix OOM-cap testing. */
// local
/** @param {bigint} k @param {bigint} lim @param {XalStrlist} acc @returns {string} */
function xalStMakeMachoOverlapNlists(k, lim, acc) {
  if ((k >= lim)) {
    return bytesConcat(reverse(acc));
  } else {
    const rec = bytesConcat([bytesU32(k), bytesByte(15n), bytesByte(1n), xalBytesOf([0n, 0n]), xalZeros(8n)]);
    return xalStMakeMachoOverlapNlists(al_wrap((k + 1n)), lim, cons(rec, acc));
  }
}

/** Run all AArch64, init-freeze-top, and XAO7/BTBL linker self-test suites in sequence. */
/** @caps (!fs !exec !actors !try) */
function xalStA64Tests() {
  return al_or(
    xalStRelocSliceBias(),
    () => al_or(
      xalStBtblFraming(),
      () => al_or(
        xalStXao7HostileDecode(),
        () => al_or(
          xalStInitFreezeTopOrder(),
          () => al_or(
            xalStA64Xao6AndParse(),
            () => al_or(
              xalStA64LinkAndRelocs(),
              () => al_or(
                xalStA64VeneerAndGuards(),
                () => al_or(xalStA64FwdVeneerAndGuards(), () => xalStBtblAndXao7())
              )
            )
          )
        )
      )
    )
  );
}

/** Write fixture units and return a manifest in source order. */
/** @param {string} td @param {XalStrlist} sources @param {bigint} i @param {XalStrlist} paths @caps (!io !fs) @returns {XalStrlist} */
function xalStXifWriteUnits(td, sources, i, paths) {
  if ((sources === null)) {
    return reverse(paths);
  } else {
    const path = xalPathJoin(td, ("unit-" + al_str(i) + ".aln"));
    const _w = bytesWriteFile(head(sources), path, 384n);
    return xalStXifWriteUnits(td, tail(sources), al_wrap((i + 1n)), cons((path + "\n"), paths));
  }
}

/**
 * Run one manifest through each target and check the value `main` prints or the specific build error. An
 * aarch64-linux binary runs under `qemu`; with `qemu` "" it is only built (the caller reports the run as [SKIP]).
 */
/** @param {string} td @param {string} comp @param {string} man @param {XalStrlist} targets @param {string} want @param {boolean} bad @param {string} qemu @caps (!io !fs !exec !actors !try) */
function xalStXifBackends(td, comp, man, targets, want, bad, qemu) {
  if ((targets === null)) {
    return null;
  } else {
    const target = head(targets);
    const a64 = al_equal(target, "aarch64-linux");
    const out = xalPathJoin(td, (target + ".elf"));
    const cache = xalPathJoin(td, ("cache-" + target));
    const [_stats, err] = xalBuildManifestTarget(man, out, comp, cache, cons(0n, 180224n), target);
    const problem = (al_truthy(bad) ? (
      (al_truthy(err) && (stringFind(err, want, 0n) >= 0n))
        ? null
        : ("expected " + want + ", got " + (al_truthy(err) ? err : "success"))
    ) : (al_truthy(err) ? err : ((al_truthy(a64) && al_equal(qemu, "")) ? null : (() => {
      const r = sysExec((al_truthy(a64) ? [qemu, out, "--call", "main"] : [out, "--call", "main"]), "");
      if (((head(r) === 0n) && al_equal(head(tail(r)), (want + "\n")))) {
        return null;
      } else {
        return ("expected " + want + ", got " + head(tail(r)) + nth(2n, r));
      }
    })())));
    if (al_truthy(problem)) {
      return (target + ": " + problem);
    } else {
      return xalStXifBackends(td, comp, man, tail(targets), want, bad, qemu);
    }
  }
}

/** Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on `targets` (AArch64 runs under `qemu`). */
/** @param {string} comp @param {string} label @param {XalStrlist} sources @param {string} want @param {boolean} bad @param {XalStrlist} targets @param {string} qemu @caps (!io !fs !exec !actors !try) */
function xalStXifBuildOn(comp, label, sources, want, bad, targets, qemu) {
  const [td, tempErr] = xalMktempDir("xa_xif_test");
  if (al_truthy(tempErr)) {
    return tempErr;
  } else {
    const man = xalPathJoin(td, "test.manifest");
    const paths = xalStXifWriteUnits(td, sources, 0n, null);
    const _w = bytesWriteFile(bytesConcat(paths), man, 384n);
    const problem = xalStXifBackends(td, comp, man, targets, want, bad, qemu);
    xalRmTempDir(td);
    if (al_truthy(problem)) {
      return (label + ": " + problem);
    } else {
      return null;
    }
  }
}

/** Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on x86-64 AIR. */
/** @param {string} comp @param {string} label @param {XalStrlist} sources @param {string} want @param {boolean} bad @caps (!io !fs !exec !actors !try) */
function xalStXifBuild(comp, label, sources, want, bad) {
  return xalStXifBuildOn(comp, label, sources, want, bad, ["x86_64-linux"], "");
}

/** First executable regular file `nm` in `dirs` (the system bin dirs `sys-exec` resolves bare names in), or "". */
/** @param {string} nm @param {XalStrlist} dirs @caps (!fs-ro !try) @returns {string} */
function xalStWhichIn(nm, dirs) {
  if ((dirs === null)) {
    return "";
  } else {
    const p = (head(dirs) + "/" + nm);
    const st = xalStatQuiet(p);
    if ((al_truthy(xalRegStatP(st)) && (!((nth(2n, st) & 73n) === 0n)))) {
      return p;
    } else {
      return xalStWhichIn(nm, tail(dirs));
    }
  }
}

/**
 * Probe `$HOME/.local/bin/<nm>` for an optional tool only when it and that directory are owned by the user and not
 * group- (unless the user's own group) or world-writable; "" otherwise.
 */
/** @param {string} nm @caps !exec @returns {string} */
function xalStWhichLocal(nm) {
  const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", nm], "");
  if ((head(ex) === 0n)) {
    return head(tail(ex));
  } else {
    return "";
  }
}

/** Absolute path of optional tool `nm` in the system bin dirs, else a safe `$HOME/.local/bin` entry; "" when absent. */
/** @param {string} nm @caps (!fs-ro !exec !try) @returns {string} */
function xalStWhich(nm) {
  const p = xalStWhichIn(nm, ["/usr/bin", "/bin", "/usr/local/bin"]);
  if (al_equal(p, "")) {
    return xalStWhichLocal(nm);
  } else {
    return p;
  }
}

/** Locate qemu-aarch64 (else qemu-aarch64-static) to run the AArch64 XIF self-test binaries; "" when absent. */
/** @caps (!fs-ro !exec !try) @returns {string} */
function xalStFindQemu() {
  const q = xalStWhich("qemu-aarch64");
  if (al_equal(q, "")) {
    return xalStWhich("qemu-aarch64-static");
  } else {
    return q;
  }
}

/** Cover provisional fields, late Wave-2 activation, reserved twin defs/structs/ADTs/macros, and module flattening. */
/** @param {string} comp @caps (!io !fs !exec !actors !try) */
function xalStXifResolution(comp) {
  return al_or(
    xalStXifBuild(comp, "cross-unit fields", [
      "(type (Id a) a) (struct (Box a) (val a)) (data (Opt a) None (Some (val a)))",
      "(struct Pt (x (Id f64))) (struct Hold (b (Box i64))) (data Wrap (W (x (Opt i64))) Empty)\n         (def mk () (list (pt-x (make-pt 1.5)) (box-val (hold-b (make-hold (make-box 42))))))\n         (def wrap () -> Wrap (W (Some 24)))",
      "(def main () (list (mk) (match (wrap) ((W (Some n)) n) (_ 0))))"
    ], "((1.5 42) 24)", null),
    () => al_or(
      xalStXifBuild(comp, "undefined generic field", ["(struct Hold (b (Missing i64)))", "(def main () 42)"], "unknown parameterized type missing", true),
      () => al_or(
        xalStXifBuild(comp, "wrong sibling type arity", ["(struct (Box a) (val a))", "(struct Hold (b (Box i64 str))) (def main () 42)"], "Type box expects 1 type argument, got 2", true),
        () => al_or(
          xalStXifBuild(comp, "caller-owned Wave-2 alias", [
            "(def get-k ((m MyMap)) -> i64 (map-get-or m \"k\" 0))",
            "(type MyMap (map str i64)) (def dyn-list () -> any (list 42))\n         (def take-str ((s str)) -> i64 (string-length s))\n         (def main () -> i64\n           (let ((xs (dyn-list)) (n (get-k (map \"k\" 7))))\n             (+ n (if (and (pairp xs) (stringp (car xs))) (take-str (car xs)) 0))))"
          ], "7", null),
          () => al_or(
            xalStXifBuild(comp, "reserved parser twin", ["(def xa-std-parse-lisp-try (s) nil)", "(def main () 42)"], "Reserved internal name: xa-std-parse-lisp-try", true),
            () => al_or(
              xalStXifBuild(comp, "reserved parser twin via data", [
                "(data Fake (xa-std-parse-lisp-try (x any)))",
                "(def main () !try (xa-std-parse-lisp-try \"(+ 1 2)\"))"
              ], "Reserved internal name: xa-std-parse-lisp-try", true),
              () => al_or(
                xalStXifBuild(comp, "reserved pvec len via data", ["(data Fake (xa-pvec-len (x any)))", "(def main () (xa-pvec-len (pvec-empty)))"], "Reserved internal name: xa-pvec-len", true),
                () => al_or(
                  xalStXifBuild(comp, "reserved pvec pred via struct", ["(struct xa-pvec-ok (v i64))", "(def main () (xa-pvec-ok-p (pvec-empty)))"], "Reserved internal name: xa-pvec-ok-p", true),
                  () => al_or(
                    xalStXifBuild(comp, "reserved pvec acc via struct", ["(struct xa-pvec (len i64) (ref i64))", "(def main () (xa-pvec-len (pvec-empty)))"], "Reserved internal name: xa-pvec-len", true),
                    () => al_or(
                      xalStXifBuild(comp, "reserved parser acc via struct", ["(struct xa-std-parse-lisp (try i64))", "(def main () (xa-std-parse-lisp-try \"(+ 1 2)\"))"], "Reserved internal name: xa-std-parse-lisp-try", true),
                      () => al_or(
                        xalStXifBuild(comp, "reserved pvec len via defmacro", ["(defmacro xa-pvec-len (x) 999)", "(def main () (xa-pvec-len (pvec-empty)))"], "reserved name", true),
                        () => al_or(
                          xalStXifBuild(comp, "cross-unit macro with mixed-case head", ["(DeFmAcRo inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"], "42", null),
                          () => al_or(
                            xalStXifBuild(comp, "cross-unit macro with escaped head", ["(|def\\macro| inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"], "42", null),
                            () => al_or(
                              xalStXifBuild(comp, "module field and macro prelude", [
                                "(type Real f64)",
                                "(module gm (export Wrap make-wrap wrap-x) (struct Wrap (x Real)))",
                                "(defmacro real-value () 3.5) (def main () (gm/wrap-x (gm/make-wrap (real-value))))"
                              ], "3.5", null),
                              () => al_or(
                                xalStXifBuild(comp, "module field with outer type and sibling import", [
                                  "(type Real f64)",
                                  "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x Real)) (def call-a () (wrap-real)))",
                                  "(def main () (list (b/wrap-x (b/make-wrap 2.5)) (b/call-a)))"
                                ], "(2.5 99)", null),
                                () => al_or(
                                  xalStXifBuild(comp, "genuine 2-field module import collision still rejected", [
                                    "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x real)) (def call-a () (wrap-real)))",
                                    "(def main () (list (b/wrap-x (b/make-wrap 2.5 1)) (b/call-a)))"
                                  ], "conflicts with local definition in b", true),
                                  () => al_or(
                                    xalStXifBuild(comp, "cross-unit effect-poly direct effectful fn arg", [
                                      "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                      "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                      "(def main () -> i64 !io (mh/apply1 mio/bump-io 41))"
                                    ], "42", null),
                                    () => al_or(
                                      xalStXifBuild(comp, "cross-unit effect-poly missing caller cap rejected", [
                                        "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                        "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                        "(def main () -> i64 (mh/apply1 mio/bump-io 41))"
                                      ], "requires !io", true),
                                      () => al_or(
                                        xalStXifBuild(comp, "untyped cross-unit multiple values", [
                                          "(def two () (values 1 2)) (def three (x) (if (> x 0) (values x (+ x 1) (+ x 2)) (values 0 0 0)))\n         (def spin-a (n) (if (= n 0) 'done (spin-b (- n 1))))",
                                          "(def fwd () (two)) (def spin-b (n) (spin-a n))",
                                          "(def main () (list (bind (x y) (two) (list x y)) (bind (x y) (fwd) (list x y)) (bind (a b c) (three 5) (list a b c))\n           (spin-a 1000000)))"
                                        ], "((1 2) (1 2) (5 6 7) done)", null),
                                        () => al_or(
                                          xalStXifBuild(comp, "cross-unit &rest packing (bare and typed, direct and apply)", [
                                            "(def g (a &rest xs) (list a xs))\n         (def u1-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))",
                                            "(def fwd (q) (g q 20 30))",
                                            "(def main () (list (g 10 20) (u1-sum 10 1 2 3) (fwd 10) (apply g 10 (list 1 2)) (g 10)))"
                                          ], "((10 (20)) 13 (10 (20 30)) (10 (1 2)) (10 nil))", null),
                                          () => al_or(
                                            xalStXifBuild(comp, "private defmacro with cross-unit module import", [
                                              "(module m1 (export f) (def f () -> i64 42))",
                                              "(module m2 (export g) (import m1 :as m1) (defmacro id (x) x) (def g () -> i64 (id (m1/f))))",
                                              "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                            ], "42", null),
                                            () => al_or(
                                              xalStXifBuild(comp, "private defmacro with unqualified cross-unit import", [
                                                "(module m1 (export f) (def f () -> i64 40))",
                                                "(module m2 (export g) (import m1) (defmacro add2 (x) `(+ ,x 2)) (def g () -> i64 (add2 (f))))",
                                                "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                              ], "42", null),
                                              () => al_or(
                                                xalStXifBuild(comp, "private defmacro calling imported sibling pure helper", [
                                                  "(module mh (export mk) (def- bump ((n i64)) -> i64 (+ n 2)) (def mk ((n i64)) -> i64 (bump n)))",
                                                  "(module m2 (export g) (import mh :as h) (def- w ((n i64)) -> i64 (h/mk n)) (defmacro gen () (w 40)) (def g () -> i64 (gen)))",
                                                  "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                ], "42", null),
                                                () => xalStXifBuild(comp, "chained private-macro helper called by needed sibling private macro", [
                                                  "(module ma (export mk) (defmacro twice (x) `(* 2 ,x)) (def mk ((n i64)) -> i64 (twice n)))",
                                                  "(module mb (export g em) (import ma :as a) (defmacro gen () (a/mk 21)) (defmacro em () 0) (def g () -> i64 (gen)))",
                                                  "(import mb :as b) (def main () -> i64 (+ (b/em) (b/g)))"
                                                ], "42", null)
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

/**
 * Wave-T9C across real units: a unit declaring `(trait ...)` and `(impl ...)` publishes `__xa_trait_meta` and
 * `__xa_impl_meta` in its XIF1 interface, so a sibling that declares neither resolves trait-method calls and
 * constrained generics against it and links and runs; whole-program impl coherence rejects one `(trait, type)` or
 * one `(trait, constructor)` blanket impl provided by two units, while two types stay legal.
 */
/** @param {string} comp @caps (!io !fs !exec !actors !try) */
function xalStXifT9cCrossUnit(comp) {
  const traitU = "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n";
  const implI64 = "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n";
  const bimplL = "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (- (len x) (len y))))\n";
  const implStr = "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y))))\n";
  return al_or(
    xalStXifBuild(comp, "cross-unit trait call and constrained generic", [
      (traitU + implI64),
      ("(def (mx (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n" + "(def main () -> (list i64) (list (cmp 9 2) (mx 3 8)))\n")
    ], "(7 8)", null),
    () => al_or(
      xalStXifBuild(comp, "cross-unit effect-polymorphic constrained generic", [
        (traitU + implI64),
        ("(def (mx (a Ord) !e) ((x a) (y a)) -> a !e (if (> (cmp x y) 0) x y))\n" + "(def main () -> i64 (mx 7 3))\n")
      ], "7", null),
      () => al_or(
        xalStXifBuild(comp, "one trait implemented for two types across units", [traitU, implI64, implStr, "(def main () -> (list i64) (list (cmp 9 2) (cmp \"abc\" \"d\")))\n"], "(7 2)", null),
        () => al_or(
          xalStXifBuild(comp, "duplicate cross-unit impl rejected", [
            traitU,
            "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 111))\n",
            "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 999))\n",
            "(def main () -> i64 (cmp 1 2))\n"
          ], "duplicate impl of trait", true),
          () => xalStXifBuild(comp, "duplicate cross-unit blanket impl rejected", [
            (traitU + implI64 + bimplL + "(def h1 () -> i64 (cmp (list 1) (list 2)))\n"),
            (bimplL + "(def main () -> i64 (+ (h1) (cmp (list 3) (list 4))))\n")
          ], "duplicate impl of trait", true)
        )
      )
    )
  );
}

/**
 * Whole-program ADT tag bases across units on x86-64 AIR and aarch64-linux (run under `qemu`, built only when ""):
 * taa/tguh share hash slot 23117, tab/tgui slot 23118 and tac slot 23119, so later units' isolated bases are pinned to
 * the whole-program ones and sibling metas must carry the pinned bases when a pinned unit is refined or compiled.
 */
/** @param {string} comp @param {string} qemu @caps (!io !fs !exec !actors !try) */
function xalStXifAdtBases(comp, qemu) {
  const tgts = ["x86_64-linux", "aarch64-linux"];
  return al_or(
    xalStXifBuildOn(comp, "whole-program ADT tag bases across colliding units", [
      "(data Taa (A1) (A2 (x i64)))",
      "(data Tguh (G1) (G2 (y i64))) (def mk-g2 (n) (G2 n)) (def tg (v) (match v ((G1) 'g1) ((G2 y) (list 'g2 y)) (_ 'other)))",
      "(def ta (v) (match v ((A1) 'a1) ((A2 x) (list 'a2 x)) (_ 'other))) (data Tab (B1) (B2 (z i64)))",
      "(def main () (list (A2 1) (mk-g2 2) (B2 3) (ta (mk-g2 4)) (tg (A2 5)) (tg (B2 6)) (taa-p (mk-g2 7)) (tab-p (B2 8))))"
    ], "(#(1480489 1) #(1480553 2) #(1480617 3) other other other nil t)", null, tgts, qemu),
    () => al_or(
      xalStXifBuildOn(comp, "pinned ADT field naming a sibling isolated at its pinned base", [
        "(data Taa (A1) (A2 (x i64)))",
        "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
        "(data Tab (B1) (B2 (z i64)))",
        "(def main () (list (A2 1) (G2 (B2 2)) (B2 3) (tg (G2 (B1))) (tg (B2 4)) (taa-p (G1)) (tguh-p (B1)) (tab-p (G2 (B1)))\n             (match (G2 (B2 5)) ((G2 (B2 z)) z) (_ 0))))"
      ], "(#(1480489 1) #(1480553 #(1480617 2)) #(1480617 3) (g2 t) other nil nil nil 5)", null, tgts, qemu),
      () => al_or(
        xalStXifBuildOn(comp, "pinned ADT field naming a generic sibling", [
          "(data Taa (A1) (A2 (x i64)))",
          "(data Tguh (G1) (G2 (b (Tab i64)))) (def tg ((v Tguh)) (match v ((G1) 'g1) ((G2 (B2 z)) (list 'g2 z)) ((G2 b) (list 'g2b (tab-p b)))))",
          "(data (Tab a) (B1) (B2 (z a)))",
          "(def main () (list (G2 (B2 2)) (B2 3) (tg (G2 (B2 4))) (tg (G2 (B1))) (tg (G1)) (tab-p (G1)) (tguh-p (B1)) (taa-p (G1))))"
        ], "(#(1480553 #(1480617 2)) #(1480617 3) (g2 4) (g2b t) g1 nil nil nil)", null, tgts, qemu),
        () => al_or(
          xalStXifBuildOn(comp, "pinned ADT fields naming two siblings isolated at one base", [
            "(data Taa (A1) (A2 (x i64)))",
            "(data Tguh (G1) (G2 (y i64)))",
            "(data Tab (B1 (a Taa) (g Tguh)) (B2)) (def tb (v) (match v ((B1 a g) (list (taa-p a) (tguh-p g) (tguh-p a))) ((B2) 'b2) (_ 'other)))",
            "(def main () (list (A2 1) (G2 2) (B1 (A1) (G2 3)) (tb (B1 (A2 4) (G1))) (tb (G2 5)) (tb (B2)) (taa-p (G1)) (tguh-p (A1))\n             (match (B1 (A2 6) (G2 7)) ((B1 (A2 x) (G2 y)) (list x y)) (_ 0))))"
          ], "(#(1480489 1) #(1480553 2) #(1480616 #(1480488) #(1480553 3)) (t t nil) other b2 nil nil (6 7))", null, tgts, qemu),
          () => xalStXifBuildOn(comp, "mutual and chained colliding ADTs across units", [
            "(data Taa (A1) (A2 (i Tgui)))",
            "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
            "(data Tab (B1) (B2 (g Tguh)) (B3 (c Tac)))\n           (def tb (v) (match v ((B1) 'b1) ((B2 g) (list 'b2 (tguh-p g))) ((B3 c) (list 'b3 (tac-p c))) (_ 'other)))",
            "(data Tac (C1 (a Taa)) (C2))",
            "(data Tgui (I1) (I2 (c Tac))) (def ti (v) (match v ((I1) 'i1) ((I2 c) (list 'i2 (tac-p c))) (_ 'other)))",
            "(def main () (list (A2 (I2 (C2))) (G2 (B2 (G1))) (B3 (C1 (A1))) (I1) (tg (B1)) (tg (G2 (B3 (C2)))) (tb (G2 (B1)))\n             (tb (B2 (G1))) (tb (B3 (C2))) (ti (C2)) (ti (I2 (C1 (A1)))) (taa-p (I1)) (tab-p (G1)) (tac-p (I1)) (tgui-p (B1))\n             (match (A2 (I2 (C1 (A2 (I1))))) ((A2 (I2 (C1 (A2 (I1))))) 'deep) (_ 'flat))))"
          ], "(#(1480489 #(1480745 #(1480681))) #(1480553 #(1480617 #(1480552))) #(1480618 #(1480680 #(1480488))) #(1480744) other (g2 t) other (b2 t) (b3 t) other (i2 t) nil nil nil nil deep)", null, tgts, qemu)
        )
      )
    )
  );
}

/** Reject -0 on unsigned CLI flags (--workers, --bss-size) and fail closed without blocking on FIFO/ELOOP/dir manifests and sources. */
// local
/** @caps (!fs !exec !try) @returns {(string | null)} */
function xalStHostileCliIo() {
  const ew0 = xalErrOf(xalParseCli(["--workers", "-0"], xalDefaultCliOpts()));
  const eb0 = xalErrOf(xalParseCli(["--bss-size", "-0"], xalDefaultCliOpts()));
  if (((ew0 === null) || (eb0 === null))) {
    return "CLI accepted -0 for --workers or --bss-size";
  } else {
    const [td, terr] = xalMktempDir("xa_hostile_io");
    if (al_truthy(terr)) {
      return terr;
    } else {
      const fifo = xalPathJoin(td, "p.fifo");
      const eloop = xalPathJoin(td, "loop");
      const subd = xalPathJoin(td, "subd");
      const manF = xalPathJoin(td, "fifo_entry.manifest");
      const manD = xalPathJoin(td, "dir_entry.manifest");
      const _mk = sysExec(["mkfifo", fifo], "");
      const _ln = sysExec(["ln", "-s", eloop, eloop], "");
      const _md = sysMkdir(subd);
      const _wf = bytesWriteFile((fifo + "\n"), manF, 384n);
      const _wd = bytesWriteFile((subd + "\n"), manD, 384n);
      const rFifoIn = xalReadInput(fifo);
      const rFifoReg = xalReadRegular(fifo);
      const rEloopIn = xalReadInput(eloop);
      const eMf = xalErrOf(xalReadManifest(fifo));
      const eMe = xalErrOf(xalReadManifest(eloop));
      const eMd = xalErrOf(xalReadManifest(subd));
      const eEf = xalErrOf(xalReadManifest(manF));
      const eEd = xalErrOf(xalReadManifest(manD));
      xalRmTempDir(td);
      if (((rFifoIn === null) &&
        (rFifoReg === null) &&
        (rEloopIn === null) &&
        al_truthy(eMf) &&
        al_truthy(eMe) &&
        al_truthy(eMd) &&
        al_truthy(eEf) &&
        al_truthy(eEd))) {
        return null;
      } else {
        return "FIFO/ELOOP/dir hostile manifest or source read unexpectedly succeeded";
      }
    }
  }
}

/** Reject malformed/wraparound XAO1 directives, invalid XAO7 headers, malformed XIF1 meta/sig/trigger lines, and non-converging refinement. */
/** @caps (!io !fs !exec !actors !try) */
function xalStR16Malformed() {
  const e1 = xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -1 foo\nEND\n"));
  const e2 = xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 4294967296 foo\nEND\n"));
  const e3 = xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -4294967296 foo\nEND\n"));
  const e4 = xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 2 foo\nEND\n"));
  const e5 = xalErrOf(xalParseXao1("XAO1 o1_\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_REL64 4294967296 foo\nEND\n"));
  const e6 = xalErrOf(xalParseXao1("XAO1 o1_\nXAO1 o2_\nEND\n"));
  const e7 = xalErrOf(xalParseXao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\nTEXT_REL_A64_ABS64 1 foo\nEND\n"));
  const e8 = xalErrOf(xalParseXao1("XAO1 o1_\nCDATA_LEN 32\nCDATA_HEX 0000000000000000000000000000000000000000000000000000000000000000\nEXPORT f @cdata+0 @cdata+16 -1\nEND\n"));
  const e9 = xalErrOf(xalParseXao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 0100009021000091\nTEXT_REL_A64_ADR21 4 foo\nEND\n"));
  const ex1 = xalErrOf(xalDecodeXao2Safe(("XAO7" + xalZeros(88n))));
  const ex2 = xalErrOf(xalDecodeXao2Safe(bytesConcat(["XAO7", bytesU32(32n), bytesU32(3n), xalZeros(80n), "o1_"])));
  const ex3 = xalErrOf(xalDecodeXao2Safe(bytesConcat(["XAO7", bytesU32(16n), bytesU32(3n), bytesU32(0n), bytesU32(5n), xalZeros(72n), "o1_12345"])));
  const ei1 = xalErrOf(xalXifParse("XIF1\nM (__xa_struct_meta)\n"));
  const ei2 = xalErrOf(xalXifParse("XIF1\nM (__xa_data_meta)\n"));
  const ei3 = xalErrOf(xalXifParse("XIF1\nM (__xa_mod_meta \"m\" (123) () () ())\n"));
  const ei4 = xalErrOf(xalXifParse("XIF1\nS f 1 (def f (x . y) nil)\n"));
  const ei5 = xalErrOf(xalXifParse("XIF1\nS f 99 (def f (x) nil)\n"));
  const ei6 = xalErrOf(xalXifParse("XIF1\nT a\nT b\n"));
  const ei7 = xalErrOf(xalXifParse("XIF1\nM (__xa_data_base \"m0/s\")\n"));
  const ei8 = xalErrOf(xalXifParse("XIF1\nM (__xa_data_base \"m0/s\" 1001)\n"));
  const ei9 = xalErrOf(xalXifParse("XIF1\nM (__xa_data_base \"\" 1000)\n"));
  const efp = xalErrOf(
    xalXifRefineFp(
      4n,
      4n,
      new Map(),
      new Map(),
      [],
      null,
      null,
      null,
      null,
      null,
      "",
      "",
      "",
      "",
      null,
      new Map(),
      1n
    )
  );
  if ((al_truthy(e1) &&
    al_truthy(e2) &&
    al_truthy(e3) &&
    al_truthy(e4) &&
    al_truthy(e5) &&
    al_truthy(e6) &&
    al_truthy(e7) &&
    al_truthy(e8) &&
    al_truthy(e9) &&
    al_truthy(ex1) &&
    al_truthy(ex2) &&
    al_truthy(ex3) &&
    al_truthy(ei1) &&
    al_truthy(ei2) &&
    al_truthy(ei3) &&
    al_truthy(ei4) &&
    al_truthy(ei5) &&
    al_truthy(ei6) &&
    al_truthy(ei7) &&
    al_truthy(ei8) &&
    al_truthy(ei9) &&
    al_truthy(efp) &&
    (stringFind(efp, "did not converge", 0n) >= 0n))) {
    return xalStHostileCliIo();
  } else {
    return "malformed XAO1/XAO7/XIF1/refine-cap check unexpectedly succeeded";
  }
}

/** Build the `m0..m<hops-1>` module-alias chain units followed by `mw` (`(struct W (x T<hops-1>))`) and `main-src`. */
/** @param {bigint} i @param {bigint} hops @param {string} mainSrc @param {XalStrlist} acc @returns {XalStrlist} */
function xalStR18AliasChainLoop(i, hops, mainSrc, acc) {
  if ((i >= hops)) {
    const lastI = al_str(al_wrap((hops - 1n)));
    const mw = bytesConcat(["(module mw (export W make-w w-x w-p) (import m", lastI, ") (struct W (x T", lastI, ")))"]);
    return reverse(cons(mainSrc, cons(mw, acc)));
  } else {
    const si = al_str(i);
    const u = (
      (i === 0n)
        ? "(module m0 (export T0) (type T0 f64))"
        : (() => {
          const sp = al_str(al_wrap((i - 1n)));
          return bytesConcat(["(module m", si, " (export T", si, ") (import m", sp, ") (type T", si, " T", sp, "))"]);
        })()
    );
    return xalStR18AliasChainLoop(al_wrap((i + 1n)), hops, mainSrc, cons(u, acc));
  }
}

/** Construct a multi-unit manifest with a `hops`-long cross-unit module alias chain feeding `(struct W (x T<hops-1>))`. */
/** @param {bigint} hops @param {string} mainSrc @returns {XalStrlist} */
function xalStR18AliasChain(hops, mainSrc) {
  return xalStR18AliasChainLoop(0n, hops, mainSrc, null);
}

/**
 * Round-16/18 cross-unit XAO/XIF1 self-tests on x86-64 AIR and aarch64-linux: cross-unit module imports (diamond, cyclic,
 * 3/9/12-hop alias chains, ADT match, defmacro), duplicate module rejection, module privacy + opaque types + colliding
 * private ADT tag-base allocation, and concrete effect-annotated fn params + funcall/apply eta-wrapping.
 */
/** @param {string} comp @param {string} qemu @caps (!io !fs !exec !actors !try) */
function xalStR16XaoChecks(comp, qemu) {
  const tgts = ["x86_64-linux", "aarch64-linux"];
  const privU0 = "(module m0 (export leak leak2) (data Secret S1 S2) (def leak () -> any (S2)) (def leak2 () -> any (S1))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))";
  const privU0Ar = "(module m0 (export leak leak2) (data Secret (S1 (a i64) (b i64)) (S2 (c i64))) (def leak () -> any (S2 99)) (def leak2 () -> any (S1 1 2))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))";
  const nireU1 = "(data Nire Red Green)";
  const clsU2 = "(def classify (c) (match c (Red 'red) (Green 'green) (_ 'other))) (def main () (list (classify (get-leak)) (classify (get-leak2)) (green-p (get-leak)) (nire-p (get-leak))))";
  return al_or(
    xalStR16Malformed(),
    () => al_or(
      xalStXifBuildOn(comp, "r16 diamond cross-unit module import + raw-f64 struct", [
        "(module base (export Real Pt make-pt pt-x pt-y pt-p) (type Real f64) (struct Pt (x Real) (y Real)))",
        "(module left (export add-x) (import base) (def add-x ((p Pt) (dx Real)) -> Real (f64+ (pt-x p) dx)))",
        "(module right (export add-y) (import base) (def add-y ((p Pt) (dy Real)) -> Real (f64+ (pt-y p) dy)))",
        "(import base) (import left) (import right)\n           (def main () (let ((p (make-pt 1.5 2.5)) (fake (vec '__struct_base/pt 1.5 2.5)))\n             (list (pt-p p) (pt-p fake) (add-x p 10.0) (add-y p 20.0) (match p ((Pt a b) (f64+ a b)) (_ -1.0)))))"
      ], "(t nil 11.5 22.5 4.0)", null, tgts, qemu),
      () => al_or(
        xalStXifBuildOn(comp, "r16 cyclic cross-unit module imports", [
          "(module m0 (export even-p) (import m1) (def even-p ((n i64)) -> bool (if (= n 0) t (odd-p (- n 1)))))",
          "(module m1 (export odd-p) (import m0) (def odd-p ((n i64)) -> bool (if (= n 0) nil (even-p (- n 1)))))",
          "(import m0) (def main () (list (even-p 10) (even-p 11)))"
        ], "(t nil)", null, tgts, qemu),
        () => al_or(
          xalStXifBuildOn(comp, "r16 3-hop module alias chain + 1-field raw-f64 struct", [
            "(module u0 (export Real) (type Real f64))",
            "(module m1 (export MyR) (import u0) (type MyR Real))",
            "(module m2 (export Wrap make-wrap wrap-x wrap-p) (import m1) (struct Wrap (x MyR)))",
            "(import m2) (def main () (let ((w (make-wrap 3.5)) (fake (vec '__struct_m2/wrap 3.5))) (list (wrap-p w) (wrap-p fake) (wrap-x w))))"
          ], "(t nil 3.5)", null, tgts, qemu),
          () => al_or(
            xalStXifBuildOn(comp, "r18 9-hop module alias chain + 1-field raw-f64 struct", xalStR18AliasChain(9n, "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"), "(t nil 3.5)", null, tgts, qemu),
            () => al_or(
              xalStXifBuildOn(comp, "r18 9-hop module alias chain rejects wrong 2-arg ctor call", xalStR18AliasChain(9n, "(import mw) (def main () (make-w 3.5 9.25))"), "expects 1", true, tgts, qemu),
              () => al_or(
                xalStXifBuildOn(comp, "r18 9-hop module alias chain rejects wrong 2-field struct pattern", xalStR18AliasChain(9n, "(import mw) (def main () (match (make-w 3.5) ((W a b) (list a b)) (_ nil)))"), "match: wrong arity for struct", true, tgts, qemu),
                () => al_or(
                  xalStXifBuildOn(comp, "r18 12-hop module alias chain + 1-field raw-f64 struct", xalStR18AliasChain(12n, "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"), "(t nil 3.5)", null, tgts, qemu),
                  () => al_or(
                    xalStXifBuildOn(comp, "r16 cross-unit imported ADT + defmacro", [
                      "(module m0 (export Color Red Green Blue add2) (data Color Red Green Blue) (defmacro add2 (x) `(+ ,x 2)))",
                      "(import m0 :as c) (def main () (list (c/add2 40) (match (c/Red) (c/Red 1) (c/Green 2) (c/Blue 3))))"
                    ], "(42 1)", null, tgts, qemu),
                    () => al_or(
                      xalStXifBuildOn(comp, "r16 duplicate module across units rejected", [
                        "(module m (export f) (def f () 1))",
                        "(module m (export g) (def g () 2))",
                        "(def main () (+ (m/f) (m/g)))"
                      ], "duplicate module m", true, tgts, qemu),
                      () => al_or(
                        xalStXifBuildOn(comp, "r16 module private struct ctor/accessor blocked", [
                          "(module m0 (export pub-fn) (struct Secret (x i64)) (def pub-fn () (secret-x (make-secret 42))))",
                          "(def main () (m0/secret-x (m0/make-secret 99)))"
                        ], "Unbound variable", true, tgts, qemu),
                        () => al_or(
                          xalStXifBuildOn(comp, "r16 module private opaque struct pass-through ok", [
                            "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                            "(import m0) (def main () (read-op (mk-op 42)))"
                          ], "42", null, tgts, qemu),
                          () => al_or(
                            xalStXifBuildOn(comp, "r16 module private opaque struct external match blocked", [
                              "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                              "(def main () (match (m0/mk-op 42) ((m0/Secret x) x) (_ -1)))"
                            ], "unknown pattern head", true, tgts, qemu),
                            () => al_or(
                              xalStXifBuildOn(comp, "r18 colliding private module ADT vs public ADT (private first, hash 46197)", [privU0, nireU1, clsU2], "(other other nil nil)", null, tgts, qemu),
                              () => al_or(
                                xalStXifBuildOn(comp, "r18 colliding private module ADT vs public ADT (public first, private pinned)", [nireU1, privU0, clsU2], "(other other nil nil)", null, tgts, qemu),
                                () => al_or(
                                  xalStXifBuildOn(comp, "r18 colliding private module ADT vs public ADT (differing variant arities)", [privU0Ar, nireU1, clsU2], "(other other nil nil)", null, tgts, qemu),
                                  () => xalStXifBuildOn(comp, "r16 concrete effect fn param + alias + funcall/apply", [
                                    "(type IoFn (fn (i64) i64 !io))",
                                    "(def run-io ((f IoFn) (x i64)) -> i64 !io (funcall f x))\n           (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x))",
                                    "(def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1))",
                                    "(def main () -> (list i64) !io (list (run-io bump-io 41) (funcall apply1 bump-io 41) (apply apply1 bump-io (list 41)) (funcall run-io bump-io 41)))"
                                  ], "(42 42 42 42)", null, tgts, qemu)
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

/** Exercise real linker argv and require a fresh compile or cache hit in exactly the requested verification mode. */
// local
/** @param {XalStrlist} argv @param {readonly boolean[]} modes @param {readonly bigint[]} misses @caps !exec @returns {(string | null)} */
function xalStVerifyIrModes(argv, modes, misses) {
  if ((modes === null)) {
    return null;
  } else {
    const verified = head(modes);
    const r = sysExec((al_truthy(verified) ? append(argv, ["--verify-ir"]) : argv), "");
    const want = ("\"user_misses\": " + al_str(head(misses)) + ",");
    if (((head(r) === 0n) && (stringFind(head(tail(r)), want, 0n) >= 0n))) {
      return xalStVerifyIrModes(argv, tail(modes), tail(misses));
    } else {
      return ("XAO --verify-ir cache mode=" + al_str(verified) + ": expected " + want + "\n" + head(tail(r)) + nth(2n, r));
    }
  }
}

/** Check cold and warm cache isolation, including a first-class function from another unit, on both ISAs. */
// local
/** @param {string} comp @caps (!io !fs !exec !try) @returns {(string | null)} */
function xalStVerifyIr(comp) {
  const [td, err] = xalMktempDir("xa_verify_ir");
  if (al_truthy(err)) {
    return err;
  } else {
    const man = xalPathJoin(td, "test.manifest");
    const paths = xalStXifWriteUnits(td, [
      ("(def bump ((x i64)) -> i64 (+ x 1)) (def through (f) f)" + "(def read-len ((v (&vec i64))) -> i64 !io (print (len v)) (len v))"),
      ("(def main () (let ((f (through bump))) (funcall f 41)))" + "(def borrow-demo () -> i64 !io (let (((v (!vec i64)) (vec 1 2 3))) (read-len v)))")
    ], 0n, null);
    const _w = bytesWriteFile(bytesConcat(paths), man, 384n);
    const argv = [
      head(sysArgv()),
      "--manifest",
      man,
      "--compiler",
      comp,
      "--json",
      "--out-elf",
      xalPathJoin(td, "out.elf"),
      "--cache-dir",
      xalPathJoin(td, "cache")
    ];
    const modes = [null, true, true, null];
    const misses = [2n, 2n, 0n, 0n];
    const problem = al_or(
      xalStVerifyIrModes(argv, modes, misses),
      () => xalStVerifyIrModes(append(argv, ["--target", "aarch64-linux"]), modes, misses)
    );
    xalRmTempDir(td);
    return problem;
  }
}

/** Run reader parity, XAO1 escaping, cache/alias security, AArch64, and end-to-end ELF64 linker self-tests. */
/** @param {string} comp @caps (!io !fs !exec !actors !try) */
function xalRunSelfTestAll(comp) {
  const rerr = al_or(
    xalStReaderParity(),
    () => al_or(
      xalStNameEscape(),
      () => al_or(
        xalStCacheChecks(),
        () => al_or(
          xalStA64Tests(),
          () => al_or(
            xalStDbgParity(),
            () => al_or(xalStCgroupWorkers(), () => al_or(xalStCompErrOrder(), () => xalStCliHardening()))
          )
        )
      )
    )
  );
  if ((xalRcCorpusPath() === null)) {
    print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)");
  }
  print((((rerr === null) ? "[PASS] " : "[FAIL] ") + "linker reader parity (|...| strings comments vs compiler reader) + XAO1 name escaping + cache identity/reaping + AArch64 XAO7/BTBL/relocs/veneers" + ((rerr === null) ? "" : (": " + rerr))));
  const ierr = (al_truthy(rerr) ? rerr : (((!(al_equal(comp, ""))) && (xalStatQuiet(comp) === null)) ? ("Compiler not found: " + comp) : (((!(al_equal(comp, ""))) || al_truthy(xalStatQuiet("build/alien-compiler"))) ? (() => {
    const c = (al_equal(comp, "") ? "build/alien-compiler" : comp);
    const err = al_or(xalStVerifyIr(c), () => al_or(xalStXifResolution(c), () => xalStXifT9cCrossUnit(c)));
    if (al_truthy(err)) {
      return err;
    } else {
      const _p = print("[PASS] Verified XAO cache isolation (both targets); XIF field resolution, aliases, names, cross-unit values and traits (x86-64 AIR)");
      const qemu = xalStFindQemu();
      const aerr = xalStXifAdtBases(c, qemu);
      if (al_truthy(aerr)) {
        return aerr;
      } else {
        const _p2 = (
          al_equal(qemu, "")
            ? (() => {
              print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR run, aarch64-linux built)");
              return print("[SKIP] XIF whole-program ADT tag bases (aarch64-linux run): qemu-aarch64 not found");
            })()
            : print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR + aarch64-linux)")
        );
        const r16err = al_or(
          xalStR16XaoChecks(c, qemu),
          () => al_or(xalStXifT14CrossUnit(c, qemu), () => xalStT18cXif(c))
        );
        if (al_truthy(r16err)) {
          return r16err;
        } else if (al_equal(qemu, "")) {
          print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR run, aarch64-linux built)");
          print("[SKIP] XIF/XAO cross-unit imports/privacy/effects/T14 templates (aarch64-linux run): qemu-aarch64 not found");
          return null;
        } else {
          print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR + aarch64-linux)");
          return null;
        }
      }
    }
  })() : (() => {
    print("[SKIP] XIF integration: build/alien-compiler not found; pass --compiler");
    return null;
  })())));
  if (al_truthy(ierr)) {
    return [null, ierr];
  } else {
    return xalRunSelfTest();
  }
}

