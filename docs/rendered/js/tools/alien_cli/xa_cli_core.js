// [Alien pure view (js) | 251 fns, 0 structs | 55 effectful]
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
function al_list_head_or(xs, d) { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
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

/** Short-circuiting Result binder: (cons t val) binds val, (cons nil err) returns early. */
// macro
function xacLetOk(bnds, ...body) {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xac-let-ok"), tail(bnds), ...body]]]];
  }
}

/** Result binder with custom error handler (err-var err-expr) on (cons nil err). */
// macro
function xacLetOkWith(errSpec, bnds, ...body) {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    const evar = head(errSpec);
    const ebody = head(tail(errSpec));
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], [sym("let"), [[evar, [sym("cdr"), sym("res#")]]], ebody], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xac-let-ok-with"), errSpec, tail(bnds), ...body]]]];
  }
}

/** Tagged-error binder with custom error handler (err-var err-expr) on ('err . msg). */
// macro
function xacLetErrWith(errSpec, bnds, ...body) {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    const evar = head(errSpec);
    const ebody = head(tail(errSpec));
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("eq"), [sym("car"), sym("res#")], [sym("quote"), sym("err")]], [sym("let"), [[evar, [sym("cdr"), sym("res#")]]], ebody], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xac-let-err-with"), errSpec, tail(bnds), ...body]]]];
  }
}

/** Tagged-pair binder for ('err . msg) | (pair-tag . (pair . val)) | (_ . val). */
// macro
function xacLetTagged(errSpec, pairTag, valVar, pairVar, expr, ...body) {
  const evar = head(errSpec);
  const ebody = head(tail(errSpec));
  const bforms = ((body === null) ? [null] : body);
  return [sym("let"), [[sym("res#"), expr]], [sym("if"), [sym("eq"), [sym("car"), sym("res#")], [sym("quote"), sym("err")]], [sym("let"), [[evar, [sym("cdr"), sym("res#")]]], ebody], [sym("let*"), [[sym("ptag#"), pairTag], [sym("hit#"), [sym("eq"), [sym("car"), sym("res#")], sym("ptag#")]], [valVar, [sym("if"), sym("hit#"), [sym("cdr"), [sym("cdr"), sym("res#")]], [sym("cdr"), sym("res#")]]], [pairVar, [sym("if"), sym("hit#"), [sym("cdr"), sym("res#")], null]]], ...bforms]]];
}

/** List of string tokens, paths, or lines. */
/** @typedef {readonly string[]} XacStrList */

/** CLI options map keyed by option name. */
/** @typedef {ReadonlyMap<string, unknown>} XacOpts */

/** String set represented as a map from key to boolean presence. */
/** @typedef {ReadonlyMap<string, boolean>} XacStrSet */

/** Symbol set represented as a map from symbol to boolean presence. */
/** @typedef {ReadonlyMap<string, boolean>} XacSymSet */

/** String-to-integer map (e.g., declared type arity table). */
/** @typedef {ReadonlyMap<string, bigint>} XacStrIntMap */

/** String-to-string map. */
/** @typedef {ReadonlyMap<string, string>} XacStrMap */

/** Per-module exported type sets indexed by lowercased module name. */
/** @typedef {ReadonlyMap<string, XacStrSet>} XacModTypeMap */

/** Duplicate-definition tracker mapping symbol name to (first-path . public-path-or-nil). */
/** @typedef {ReadonlyMap<string, [string, unknown]>} XacDupSeenMap */

/** Pair of strings (e.g., (tmpdir . filepath) or (path . source)). */
/** @typedef {[string, string]} XacStrPair */

/** Standard (ok-flag . value-or-error) result pair. */
/** @template A @typedef {[boolean, A]} XacResult */

/** Tagged (tag . payload) result pair (e.g., 'ok/'err/'sec/'direct/'bundled/'expanded). */
/** @template A @typedef {[string, A]} XacTagged */

/** Write non-empty text to stdout without duplicating a trailing newline. */
/** @param {string} s @caps !io */
function xacWriteStdout(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(s, -1n) === 10n)) {
    return print(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return print(s);
  }
}

/**
 * print-err writes to fd 2 without truncating/seeking (unlike write-file on
 * /dev/stderr) and appends one newline; drop a trailing newline so the text
 * is emitted exactly once.
 */
/** @param {string} s @param {bigint} n @caps !io */
function xacPrintErrRaw(s, n) {
  if ((al_at(s, -1n) === 10n)) {
    return printErr(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return printErr(s);
  }
}

/** Write text to stderr when /dev/stderr is present, falling back to stdout otherwise. */
/** @param {string} s @caps (!io !fs) */
function xacWriteStderr(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((!(sysStat("/dev/stderr") === null))) {
    return xacPrintErrRaw(s, n);
  } else {
    return xacWriteStdout(s);
  }
}

/** Print a formatted xa_cli error line to stderr and return exit code 1. */
/** @param {string} msg @caps (!io !fs) @returns {bigint} */
function xacErr(msg) {
  xacWriteStderr(("xa_cli: error: " + msg + "\n"));
  return 1n;
}

/** Convert negative signal exit codes from sys-exec into standard POSIX 128+sig status codes. */
/** @param {bigint} rc @returns {bigint} */
function xacNormRc(rc) {
  if ((rc < 0n)) {
    return al_wrap((128n + al_wrap((0n - rc))));
  } else {
    return rc;
  }
}

/** Relay captured child stdout and stderr verbatim to the CLI's own streams. */
/** @param {string} out @param {string} err @caps (!io !fs) */
function xacForwardIo(out, err) {
  xacWriteStdout(out);
  xacWriteStderr(err);
  return null;
}

/** Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte. */
/** @param {bigint} v @returns {string} */
function xacHexNibble(v) {
  if ((v < 10n)) {
    return bytesByte(al_wrap((48n + v)));
  } else {
    return bytesByte(al_wrap((87n + v)));
  }
}

/** Escape a single special or invalid byte into its JSON string escape sequence. */
/** @param {bigint} cc @returns {string} */
function xacJsonEscChar(cc) {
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
    return ("\\u00" + xacHexNibble(((cc >> 4n) & 15n)) + xacHexNibble((cc & 15n)));
  }
}

/** Check whether the byte at index i is in bounds and within the UTF-8 continuation range [lo, hi]. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xacContAtP(s, i, n, lo, hi) {
  return (al_bool((i < n)) && (al_bool((al_at(s, i) >= lo)) && al_bool((al_at(s, i) <= hi))));
}

/**
 * Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
 * byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
 * surrogate, > U+10FFFF, truncated, lone continuation).
 */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacUtf8Len(s, i, n) {
  const c = al_at(s, i);
  if (((c >= 194n) && (c <= 223n))) {
    if (al_truthy(xacContAtP(s, al_wrap((i + 1n)), n, 128n, 191n))) {
      return 2n;
    } else {
      return 0n;
    }
  } else if ((c === 224n)) {
    if ((al_truthy(xacContAtP(s, al_wrap((i + 1n)), n, 160n, 191n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 237n)) {
    if ((al_truthy(xacContAtP(s, al_wrap((i + 1n)), n, 128n, 159n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if (((c >= 225n) && (c <= 239n))) {
    if ((al_truthy(xacContAtP(s, al_wrap((i + 1n)), n, 128n, 191n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 240n)) {
    if ((al_truthy(xacContAtP(s, al_wrap((i + 1n)), n, 144n, 191n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if ((c === 244n)) {
    if ((al_truthy(xacContAtP(s, al_wrap((i + 1n)), n, 128n, 143n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (((c >= 241n) && (c <= 243n))) {
    if ((al_truthy(xacContAtP(s, al_wrap((i + 1n)), n, 128n, 191n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xacContAtP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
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
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} seg @param {XacStrList} acc @returns {string} */
function xacJsonEscLoop(s, i, n, seg, acc) {
  if ((i >= n)) {
    const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
    return bytesConcat(reverse(acc2));
  } else {
    const cc = al_at(s, i);
    if ((cc < 128n)) {
      if (((cc === 34n) || (cc === 92n) || (cc < 32n))) {
        const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
        return xacJsonEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xacJsonEscChar(cc), acc2));
      } else {
        return xacJsonEscLoop(s, al_wrap((i + 1n)), n, seg, acc);
      }
    } else {
      const ul = xacUtf8Len(s, i, n);
      if ((ul > 0n)) {
        return xacJsonEscLoop(s, al_wrap((i + ul)), n, seg, acc);
      } else {
        const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
        return xacJsonEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xacJsonEscChar(cc), acc2));
      }
    }
  }
}

/** Escape an arbitrary byte string for safe inclusion inside a JSON string literal. */
/** @param {unknown} s @returns {string} */
function xacJsonEsc(s) {
  if ((s === null)) {
    return "";
  } else {
    const n = al_len(s);
    if ((n === 0n)) {
      return "";
    } else {
      return xacJsonEscLoop(s, 0n, n, 0n, null);
    }
  }
}

/** Wrap a JSON-escaped string in double quotes. */
/** @param {unknown} s @returns {string} */
function xacJsonStr(s) {
  return ("\"" + xacJsonEsc(s) + "\"");
}

/** Identify unsafe ASCII control bytes (NUL..US except tab/LF/CR, plus DEL) rejected in IPC/CLI inputs. */
/** @param {bigint} cc @returns {boolean} */
function xacBadCtrlByteP(cc) {
  return (
    al_bool((cc === 127n)) ||
    (al_bool((cc < 32n)) && al_bool((!((cc === 9n) || (cc === 10n) || (cc === 13n)))))
  );
}

/** Tail-recursively scan a string for disallowed ASCII control bytes. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacHasBadCtrlLoop(s, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xacBadCtrlByteP(al_at(s, i)))) {
    return true;
  } else {
    return xacHasBadCtrlLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Return true if a string contains any unsafe control byte that could corrupt IPC or generated code. */
/** @param {unknown} s @returns {boolean} */
function xacHasBadCtrlP(s) {
  if ((s === null)) {
    return null;
  } else {
    return xacHasBadCtrlLoop(s, 0n, al_len(s));
  }
}

/** Identify any ASCII control byte (NUL..US including tab/LF/CR, plus DEL) forbidden in filesystem paths. */
/** @param {bigint} cc @returns {boolean} */
function xacBadPathCtrlByteP(cc) {
  return (al_bool((cc < 32n)) || al_bool((cc === 127n)));
}

/** Tail-recursively scan a path string for disallowed ASCII control bytes (including tab/LF/CR). */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacHasBadPathCtrlLoop(s, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xacBadPathCtrlByteP(al_at(s, i)))) {
    return true;
  } else {
    return xacHasBadPathCtrlLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Return true if a filesystem path contains any ASCII control byte (NUL..US or DEL). */
/** @param {unknown} s @returns {boolean} */
function xacHasBadPathCtrlP(s) {
  if ((s === null)) {
    return null;
  } else {
    return xacHasBadPathCtrlLoop(s, 0n, al_len(s));
  }
}

/** Map a special byte to its Alien string literal escape sequence, dropping raw control bytes. */
/** @param {bigint} cc @returns {string} */
function xacLispEscChar(cc) {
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
    return "";
  }
}

/** Tail-recursively accumulate escaped chunks for an Alien string literal. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} seg @param {XacStrList} acc @returns {string} */
function xacLispEscLoop(s, i, n, seg, acc) {
  if ((i >= n)) {
    const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
    return bytesConcat(reverse(acc2));
  } else {
    const cc = al_at(s, i);
    if (((cc === 34n) || (cc === 92n) || (cc < 32n) || (cc === 127n))) {
      const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
      const rep = xacLispEscChar(cc);
      const acc3 = ((al_len(rep) > 0n) ? cons(rep, acc2) : acc2);
      return xacLispEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), acc3);
    } else {
      return xacLispEscLoop(s, al_wrap((i + 1n)), n, seg, acc);
    }
  }
}

/** Escape quotes, backslashes, and control bytes for embedding a string inside generated Alien source. */
/** @param {unknown} s @returns {string} */
function xacLispEsc(s) {
  if ((s === null)) {
    return "";
  } else {
    const n = al_len(s);
    if ((n === 0n)) {
      return "";
    } else {
      return xacLispEscLoop(s, 0n, n, 0n, null);
    }
  }
}

/** Format a string as a double-quoted Alien string literal. */
/** @param {unknown} s @returns {string} */
function xacLispStr(s) {
  return ("\"" + xacLispEsc(s) + "\"");
}

/** Tail-recursively escape embedded single quotes for POSIX single-quoted shell strings. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} seg @param {XacStrList} acc @returns {string} */
function xacShQuoteLoop(s, i, n, seg, acc) {
  if ((i >= n)) {
    const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
    return bytesConcat(reverse(acc2));
  } else if ((al_at(s, i) === 39n)) {
    const acc2 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
    return xacShQuoteLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("'\\''", acc2));
  } else {
    return xacShQuoteLoop(s, al_wrap((i + 1n)), n, seg, acc);
  }
}

/** Safely wrap a string in POSIX single quotes for shell commands and git textconv config. */
/** @param {unknown} s @returns {string} */
function xacShQuote(s) {
  if ((s === null)) {
    return "''";
  } else {
    return ("'" + xacShQuoteLoop(s, 0n, al_len(s), 0n, null) + "'");
  }
}

/** Test list membership by structural equality. */
/** @template A @param {readonly A[]} xs @param {A} target @returns {boolean} */
function xacListContainsP(xs, target) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), target)) {
    return true;
  } else {
    return xacListContainsP(tail(xs), target);
  }
}

/** Check whether a byte code is ASCII whitespace (space, tab, LF, CR). */
/** @param {bigint} cc @returns {boolean} */
function xacWsByteP(cc) {
  return (
    al_bool((cc === 32n)) ||
    (al_bool((cc === 9n)) || (al_bool((cc === 10n)) || al_bool((cc === 13n))))
  );
}

/** Advance past leading ASCII whitespace to find the first non-blank index. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacTrimLeft(s, i, n) {
  if ((i >= n)) {
    return i;
  } else if (al_truthy(xacWsByteP(al_at(s, i)))) {
    return xacTrimLeft(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Retreat past trailing ASCII whitespace to find the trimmed exclusive end index. */
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function xacTrimRight(s, lo, hi) {
  if ((hi <= lo)) {
    return lo;
  } else if (al_truthy(xacWsByteP(al_at(s, al_wrap((hi - 1n)))))) {
    return xacTrimRight(s, lo, al_wrap((hi - 1n)));
  } else {
    return hi;
  }
}

/** Strip leading and trailing ASCII whitespace, returning empty string for nil. */
/** @param {unknown} s @returns {string} */
function xacTrim(s) {
  if ((s === null)) {
    return "";
  } else {
    const n = al_len(s);
    const lo = xacTrimLeft(s, 0n, n);
    const hi = xacTrimRight(s, lo, n);
    return al_sub(s, lo, hi);
  }
}

/** Check whether a string begins with the given prefix. */
/** @param {unknown} s @param {unknown} pfx @returns {boolean} */
function xacStartsWithP(s, pfx) {
  if (((s === null) || (pfx === null))) {
    return null;
  } else {
    const sn = al_len(s);
    const pn = al_len(pfx);
    return (al_bool((sn >= pn)) && al_equal(al_sub(s, 0n, pn), pfx));
  }
}

/** Compare needle bytes against haystack starting at pos. */
/** @param {string} hay @param {bigint} pos @param {string} needle @param {bigint} j @param {bigint} nlen @returns {boolean} */
function xacMatchAtLoop(hay, pos, needle, j, nlen) {
  if ((j >= nlen)) {
    return true;
  } else if ((al_at(hay, al_wrap((pos + j))) === al_at(needle, j))) {
    return xacMatchAtLoop(hay, pos, needle, al_wrap((j + 1n)), nlen);
  } else {
    return null;
  }
}

/** Linearly scan haystack positions for the first occurrence of needle. */
/** @param {string} hay @param {bigint} pos @param {bigint} maxpos @param {string} needle @param {bigint} nlen @returns {bigint} */
function xacStrFindLoop(hay, pos, maxpos, needle, nlen) {
  if ((pos > maxpos)) {
    return -1n;
  } else if (al_truthy(xacMatchAtLoop(hay, pos, needle, 0n, nlen))) {
    return pos;
  } else {
    return xacStrFindLoop(hay, al_wrap((pos + 1n)), maxpos, needle, nlen);
  }
}

/** Find the first index of needle in hay at or after start, returning -1 if absent. */
/** @param {unknown} hay @param {unknown} needle @param {bigint} start @returns {bigint} */
function xacStrFindFrom(hay, needle, start) {
  if (((hay === null) || (needle === null))) {
    return -1n;
  } else {
    const hlen = al_len(hay);
    const nlen = al_len(needle);
    if ((nlen === 0n)) {
      return start;
    } else if (((start < 0n) || (al_wrap((start + nlen)) > hlen))) {
      return -1n;
    } else {
      return xacStrFindLoop(hay, start, al_wrap((hlen - nlen)), needle, nlen);
    }
  }
}

/** Return true if needle occurs anywhere in hay. */
/** @param {unknown} hay @param {unknown} needle @returns {boolean} */
function xacStrContainsP(hay, needle) {
  return al_bool((xacStrFindFrom(hay, needle, 0n) >= 0n));
}

/** Scan forward to the next LF or CR line break, or end of string. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacFindNl(s, i, n) {
  if ((i >= n)) {
    return n;
  } else {
    const cc = al_at(s, i);
    if (((cc === 10n) || (cc === 13n))) {
      return i;
    } else {
      return xacFindNl(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Advance past leading whitespace and blank lines before extracting an error summary. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacSkipWsNl(s, i, n) {
  if ((i >= n)) {
    return i;
  } else if (al_truthy(xacWsByteP(al_at(s, i)))) {
    return xacSkipWsNl(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Extract the headline diagnostic line before any Backtrace section, stripping a leading LispError prefix. */
/** @param {unknown} s @returns {string} */
function xacFirstErrLine(s) {
  if ((s === null)) {
    return "";
  } else {
    const n = al_len(s);
    const st = xacSkipWsNl(s, 0n, n);
    const s1 = al_sub(s, st, n);
    const bt = xacStrFindFrom(s1, "\nBacktrace:", 0n);
    const s2 = ((bt >= 0n) ? al_sub(s1, 0n, bt) : s1);
    const nl = xacFindNl(s2, 0n, al_len(s2));
    const line = al_sub(s2, 0n, nl);
    const ln = al_len(line);
    if (((ln >= 11n) && al_equal(al_sub(line, 0n, 11n), "LispError: "))) {
      return al_sub(line, 11n, ln);
    } else {
      return line;
    }
  }
}

/** Map a compiler or runtime error message to a structured JSON diagnostic error kind. */
/** @param {string} msg @returns {string} */
function xacClassifyErr(msg) {
  if (al_truthy(xacStrContainsP(msg, "Security error"))) {
    return "security_error";
  } else if (al_truthy(xacStrContainsP(msg, "Module error"))) {
    return "module_error";
  } else if ((al_truthy(xacStrContainsP(msg, "Type error")) ||
    al_truthy(xacStrContainsP(msg, "Strict type error")) ||
    al_truthy(xacStrContainsP(msg, "type error")))) {
    return "type_error";
  } else if (al_truthy(xacStrContainsP(msg, "Capability error"))) {
    return "capability_error";
  } else if ((al_truthy(xacStrContainsP(msg, "Pure error")) ||
    al_truthy(xacStrContainsP(msg, "Pure mode forbids")))) {
    return "pure_error";
  } else if (al_truthy(xacStrContainsP(msg, "Contract violation"))) {
    return "contract_violation";
  } else if ((al_truthy(xacStrContainsP(msg, "Non-exhaustive match")) ||
    al_truthy(xacStrContainsP(msg, "Match error")))) {
    return "match_error";
  } else if ((al_truthy(xacStrContainsP(msg, "parse error")) ||
    al_truthy(xacStrContainsP(msg, "Parse error")))) {
    return "parse_error";
  } else if ((al_truthy(xacStrContainsP(msg, "Unbound variable")) ||
    al_truthy(xacStrContainsP(msg, "Unbound function")) ||
    al_truthy(xacStrContainsP(msg, "Undefined function")))) {
    return "name_error";
  } else {
    return "runtime_error";
  }
}

/** Scan forward to the delimiter ending a function name inside an error diagnostic. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacFnEndLoop(s, i, n) {
  if ((i >= n)) {
    return i;
  } else {
    const cc = al_at(s, i);
    if (((cc === 58n) ||
      (cc === 32n) ||
      (cc === 9n) ||
      (cc === 10n) ||
      (cc === 13n) ||
      (cc === 41n) ||
      (cc === 44n))) {
      return i;
    } else {
      return xacFnEndLoop(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Parse the failing function name following 'in ' in a compiler or runtime error headline. */
/** @param {unknown} msg @returns {string} */
function xacExtractErrFn(msg) {
  if ((msg === null)) {
    return "";
  } else {
    const p0 = xacStrFindFrom(msg, " in ", 0n);
    const start = ((p0 >= 0n) ? al_wrap((p0 + 4n)) : (al_truthy(xacStartsWithP(msg, "in ")) ? 3n : -1n));
    if ((start < 0n)) {
      return "";
    } else {
      const end = xacFnEndLoop(msg, start, al_len(msg));
      if ((end > start)) {
        return al_sub(msg, start, end);
      } else {
        return "";
      }
    }
  }
}

/** Print a single-line JSON error envelope with stage, kind, function name, exit code, and elapsed ms. */
/** @param {string} stage @param {string} msg @param {string} defaultFn @param {bigint} rc @param {bigint} t0 @caps !io @returns {bigint} */
function xacEmitJsonErrFn(stage, msg, defaultFn, rc, t0) {
  const core = xacFirstErrLine(msg);
  const kind = (al_equal(stage, "cli") ? "cli_error" : xacClassifyErr(core));
  const efn = xacExtractErrFn(core);
  const fn = ((al_len(efn) > 0n) ? efn : defaultFn);
  const ms = xacFormatMs((sysTimeNs() - t0));
  print(
    bytesConcat(
      [
        "{\"ok\":false,\"stage\":",
        xacJsonStr(stage),
        ",\"kind\":",
        xacJsonStr(kind),
        ",\"fn\":",
        xacJsonStr(fn),
        ",\"error\":",
        xacJsonStr(core),
        ",\"rc\":",
        al_str(rc),
        ",\"ms\":",
        ms,
        "}"
      ]
    )
  );
  return rc;
}

/** Emit a JSON error envelope without a default function name. */
/** @param {string} stage @param {string} msg @param {bigint} rc @param {bigint} t0 @caps !io @returns {bigint} */
function xacEmitJsonErr(stage, msg, rc, t0) {
  return xacEmitJsonErrFn(stage, msg, "", rc, t0);
}

/** Report a CLI error as structured JSON when --json is set, or as a stderr message otherwise. */
/** @param {XacOpts} opts @param {string} stage @param {string} msg @param {bigint} rc @param {bigint} t0 @caps (!io !fs) @returns {bigint} */
function xacErrOpts(opts, stage, msg, rc, t0) {
  if (al_truthy((opts.get("json") ?? null))) {
    return xacEmitJsonErr(stage, msg, rc, t0);
  } else {
    xacWriteStderr(("xa_cli: error: " + msg + "\n"));
    return rc;
  }
}

/** Choose the best available failure message, preferring non-empty stderr, then stdout, then a fallback. */
/** @param {string} out @param {string} err @param {string} fallback @returns {string} */
function xacPickErrMsg(out, err, fallback) {
  const te = xacTrim(err);
  if ((al_len(te) > 0n)) {
    return err;
  } else {
    const to_2 = xacTrim(out);
    if ((al_len(to_2) > 0n)) {
      return out;
    } else {
      return fallback;
    }
  }
}

/** Scan newline-separated output for the first line matching a Lean diagnostic needle (`: error:`, `: warning:`, `sorryAx`). */
/** @param {string} s @param {bigint} pos @param {bigint} n @param {string} needle @returns {unknown} */
function xacFindLineWith(s, pos, n, needle) {
  if ((pos >= n)) {
    return null;
  } else {
    const nl = xacFindNl(s, pos, n);
    const line = xacTrim(al_sub(s, pos, nl));
    const nxt = ((nl < n) ? al_wrap((nl + 1n)) : n);
    if (((al_len(line) > 0n) && al_truthy(xacStrContainsP(line, needle)))) {
      return line;
    } else {
      return xacFindLineWith(s, nxt, n, needle);
    }
  }
}

/** Pick the actual Lean 4 error/warning diagnostic line ahead of informational `#print axioms` stdout lines. */
/** @param {string} out @param {string} err @param {string} fallback @returns {string} */
function xacPickLeanErrMsg(out, err, fallback) {
  const full = (err + "\n" + out);
  return al_or(
    xacFindLineWith(full, 0n, al_len(full), ": error:"),
    () => al_or(
      xacFindLineWith(full, 0n, al_len(full), "error:"),
      () => al_or(
        xacFindLineWith(full, 0n, al_len(full), "sorryAx"),
        () => al_or(
          xacFindLineWith(full, 0n, al_len(full), ": warning:"),
          () => xacPickErrMsg(out, err, fallback)
        )
      )
    )
  );
}

/** Format a nanosecond duration as milliseconds rounded to one decimal place. */
/** @param {bigint} dtNs @returns {string} */
function xacFormatMs(dtNs) {
  const safeDt = ((dtNs < 0n) ? 0n : dtNs);
  const tenths = al_div((safeDt + 50000n), 100000n);
  const whole = al_div(tenths, 10n);
  const frac = al_mod(tenths, 10n);
  return (al_str(whole) + "." + al_str(frac));
}

/** Tail-recursively parse unsigned base-10 ASCII digits in signed 61-bit fixnum range, returning nil on non-digits or overflow. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {unknown} */
function xacParseUintLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return null;
      } else {
        return xacParseUintLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return null;
    }
  }
}

/** Parse a non-empty unsigned decimal integer string for numeric CLI flags and PIDs. */
/** @param {unknown} s @returns {unknown} */
function xacParseUint(s) {
  if (((s === null) || (!stringp(s)))) {
    return null;
  } else {
    const n = al_len(s);
    if ((n === 0n)) {
      return null;
    } else {
      return xacParseUintLoop(s, 0n, n, 0n);
    }
  }
}

/** Scan backward to find the last '/' separator in a path, or -1 if none. */
/** @param {string} s @param {bigint} i @returns {bigint} */
function xacLastSlash(s, i) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xacLastSlash(s, al_wrap((i - 1n)));
  }
}

/** Return the parent directory portion of a POSIX path. */
/** @param {string} path @returns {string} */
function xacDirname(path) {
  const n = al_len(path);
  const idx = xacLastSlash(path, al_wrap((n - 1n)));
  if ((idx < 0n)) {
    return ".";
  } else if ((idx === 0n)) {
    return "/";
  } else {
    return al_sub(path, 0n, idx);
  }
}

/** Join a directory and filename with a single slash separator. */
/** @param {string} dir @param {string} name @returns {string} */
function xacPathJoin(dir, name) {
  const n = al_len(dir);
  if ((n === 0n)) {
    return name;
  } else if ((al_at(dir, -1n) === 47n)) {
    return (dir + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Test whether a CLI token starts with '-', indicating an option flag. */
/** @param {string} s @returns {boolean} */
function xacStartsWithDash(s) {
  return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 45n)));
}

/** Probe sys-stat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so CLI file checks emit diagnostics. */
/** @param {string} path @caps (!fs-ro !try) @returns {unknown} */
function xacTryStat(path) {
  const r = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** Probe sys-lstat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so symlink/path checks fail closed. */
/** @param {string} path @caps (!fs-ro !try) @returns {unknown} */
function xacTryLstat(path) {
  const r = xaTry(
    (() => {
      return sysLstat(path);
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** Read a file under xa-try, returning `(cons t bytes)` or `(cons nil err-msg)` so CLI/JSON modes never backtrace on EACCES. */
/** @param {string} path @caps (!fs-ro !try) @returns {XacResult<unknown>} */
function xacTryReadFile(path) {
  const r = xaTry(
    (() => {
      return readFile(path);
    })
  );
  if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")))) {
    return cons(true, al_at(r, 1n));
  } else {
    return cons(null, ("cannot read file: " + path));
  }
}

/** Check via sys-stat that a path exists and is a regular file (S_IFREG). */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xacRegularFileP(path) {
  const st = xacTryStat(path);
  return (
    al_bool((!(st === null))) &&
    (al_bool((!(al_truthy(nth(3n, st))))) && al_bool(((nth(2n, st) & 61440n) === 32768n)))
  );
}

/** Check via sys-stat that a non-directory path has at least one execute permission bit. */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xacExecutableP(path) {
  const st = xacTryStat(path);
  return (
    al_bool((!(st === null))) &&
    (al_bool((!(al_truthy(nth(3n, st))))) && al_bool((!((nth(2n, st) & 73n) === 0n))))
  );
}

/** Return a file's byte length from sys-stat, or 0 if stat fails. */
/** @param {string} path @caps (!fs-ro !try) @returns {bigint} */
function xacFileSize(path) {
  return al_list_head_or(xacTryStat(path), 0n);
}

/** Check whether a path is non-empty and starts with '/'. */
/** @param {unknown} p @returns {boolean} */
function xacAbsPathP(p) {
  return (al_bool((!(p === null))) && (al_bool((al_len(p) > 0n)) && al_bool((al_at(p, 0n) === 47n))));
}

/** Check via a precomputed sys-stat tuple whether a path is a regular file (S_IFREG). */
// local
/** @param {unknown} st @returns {boolean} */
function xacStatRegularP(st) {
  return (
    al_bool((!(st === null))) &&
    (al_bool((!(al_truthy(nth(3n, st))))) && al_bool(((nth(2n, st) & 61440n) === 32768n)))
  );
}

/** Check via a precomputed sys-stat tuple whether a path is an executable regular file (S_IFREG + x-bit). */
// local
/** @param {unknown} st @returns {boolean} */
function xacStatRegularExecP(st) {
  return (
    (!(st === null))
      ? (
        (!(al_truthy(nth(3n, st))))
          ? (() => {
            const mode = nth(2n, st);
            return (al_bool(((mode & 61440n) === 32768n)) && al_bool((!((mode & 73n) === 0n))));
          })()
          : null
      )
      : null
  );
}

/** Check via a single sys-stat that a path exists, is a regular file (S_IFREG), and has an execute bit. */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xacRegularExecP(path) {
  return xacStatRegularExecP(xacTryStat(path));
}

/** Return (path . stat-tuple) for the first absolute, regular, executable path from a candidate list, or nil. */
// local
/** @param {XacStrList} paths @caps (!fs-ro !try) @returns {unknown} */
function xacProbeExecSt(paths) {
  if ((paths === null)) {
    return null;
  } else {
    const p = head(paths);
    if (al_truthy(xacAbsPathP(p))) {
      const st = xacTryStat(p);
      if (al_truthy(xacStatRegularExecP(st))) {
        return cons(p, st);
      } else {
        return xacProbeExecSt(tail(paths));
      }
    } else {
      return xacProbeExecSt(tail(paths));
    }
  }
}

/** Return the first absolute, regular, executable path from a candidate list. */
/** @param {XacStrList} paths @caps (!fs-ro !try) @returns {unknown} */
function xacProbeExec(paths) {
  const hit = xacProbeExecSt(paths);
  if ((hit === null)) {
    return null;
  } else {
    return head(hit);
  }
}

/**
 * Security: only absolute $PATH entries without "."/".." segments are searched (never `command -v`, which in bash's
 * POSIX mode turns an empty or "." entry into "$PWD/./tool"), so a CWD-relative or repo-planted tool is never run.
 */
/** @param {string} name @caps (!fs-ro !exec !try) @returns {unknown} */
function xacWhich(name) {
  const ex = sysExec(
    [
      "/bin/sh",
      "-c",
      "set -f; unset -f printf test 2>/dev/null; case \"$1\" in ''|*/*) exit 1;; esac; IFS=:; for _d in $PATH; do case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ]; then printf %s \"$_p\"; exit 0; fi; done; exit 1",
      "_",
      name
    ],
    ""
  );
  const rc = nth(0n, ex);
  const out = xacTrim(nth(1n, ex));
  if (((rc === 0n) && al_truthy(xacAbsPathP(out)) && al_truthy(xacExecutableP(out)))) {
    return out;
  } else {
    return null;
  }
}

/**
 * POSIX shell trust predicates for tool discovery (the lib/sh.aln policy): same-named shell functions are unset
 * and external tools run with PATH pinned; upg_ok/chk/anc_ok vet ownership and writability of every ancestor up to /,
 * chk_hit vets a hit and its readlink -f target, and path_hit prints the first vetted absolute-$PATH match.
 */
/** @returns {string} */
function xacShTrustFns() {
  return "set -f; unset -f ls id getent readlink printf test 2>/dev/null; upg_ok() { u=$(PATH=/usr/bin:/bin id -un 2>/dev/null) || return 1; [ \"$1\" = \"$u\" ] || return 1; ent=$(PATH=/usr/bin:/bin getent group \"$1\" 2>/dev/null) || return 1; mem=\"${ent##*:}\"; [ -z \"$mem\" ] || [ \"$mem\" = \"$u\" ]; }; chk() { [ -O \"$1\" ] || return 1; m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; upg_ok \"$5\" || return 1;; esac; return 0; }; anc_ok() { d=\"$1\"; while :; do m=$(PATH=/usr/bin:/bin ls -ldL -- \"$d\" 2>/dev/null) || return 1; case \"$m\" in ????????w[tT]*) ;; ????????w*) return 1;; ?????w*) set -- \"$d\" $m; upg_ok \"$5\" || return 1; d=\"$1\";; esac; [ \"$d\" = / ] && return 0; n=\"${d%/*}\"; [ -n \"$n\" ] || n=/; d=\"$n\"; done; }; no_ww() { m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; esac; return 0; }; under_home() { case \"$HOME\" in /*) ;; *) return 1;; esac; h=\"$HOME\"; while [ \"${#h}\" -gt 1 ]; do case \"$h\" in */) h=\"${h%/}\";; *) break;; esac; done; [ \"$h\" != \"/\" ] || return 1; case \"$1\" in \"$h\"|\"$h\"/*) return 0;; esac; rh=$(PATH=/usr/bin:/bin readlink -f -- \"$h\" 2>/dev/null || true); rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null || true); if [ -n \"$rh\" ] && [ \"$rh\" != \"/\" ] && [ -n \"$rp\" ]; then case \"$rp\" in \"$rh\"|\"$rh\"/*) return 0;; esac; fi; return 1; }; chk_hit() { [ -f \"$1\" ] && [ -x \"$1\" ] || return 1; hd=\"${1%/*}\"; [ -n \"$hd\" ] || hd=\"/\"; no_ww \"$hd\" && no_ww \"$1\" && anc_ok \"$hd\" || return 1; rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null) || return 1; [ -n \"$rp\" ] || return 1; rhd=\"${rp%/*}\"; [ -n \"$rhd\" ] || rhd=\"/\"; no_ww \"$rhd\" && no_ww \"$rp\" && anc_ok \"$rhd\" || return 1; if under_home \"$1\"; then chk \"$hd\" && chk \"$1\" || return 1; fi; if under_home \"$rp\"; then chk \"$rhd\" && chk \"$rp\" || return 1; fi; return 0; }; path_hit() ( _ifs=\"$IFS\"; IFS=:; set -f; for _d in $PATH; do IFS=\"$_ifs\"; case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ] && chk_hit \"$_p\"; then printf '%s' \"$_p\"; exit 0; fi; done; exit 1 )";
}

/** Strip trailing '/' characters from a non-root path so lstat inspects the link itself. */
/** @param {string} p @param {bigint} hi @returns {string} */
function xacStripTrailingSlashesLoop(p, hi) {
  if (((hi > 1n) && (al_at(p, al_wrap((hi - 1n))) === 47n))) {
    return xacStripTrailingSlashesLoop(p, al_wrap((hi - 1n)));
  } else {
    return al_sub(p, 0n, hi);
  }
}

/** Return path with any redundant trailing slashes removed while preserving root "/". */
/** @param {string} p @returns {string} */
function xacStripTrailingSlashes(p) {
  const n = al_len(p);
  if ((n <= 1n)) {
    return p;
  } else {
    return xacStripTrailingSlashesLoop(p, n);
  }
}

/** Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK = 0120000). */
/** @param {string} p @caps (!fs-ro !try) @returns {boolean} */
function xacLstatSymlinkP(p) {
  const st = xacTryLstat(p);
  return (al_bool((!(st === null))) && al_bool(((nth(2n, st) & 61440n) === 40960n)));
}

/** Check via sys-lstat whether a path entry itself is a non-symlink regular file (S_IFREG = 0100000). */
/** @param {string} p @caps (!fs-ro !try) @returns {boolean} */
function xacLstatRegularP(p) {
  const st = xacTryLstat(p);
  return (al_bool((!(st === null))) && al_bool(((nth(2n, st) & 61440n) === 32768n)));
}

/** Tail-recursively split a path string on '/' into non-empty path segments. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} start @param {XacStrList} acc @returns {XacStrList} */
function xacSplitPathSegsLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    return reverse(((i > start) ? cons(al_sub(s, start, i), acc) : acc));
  } else if ((al_at(s, i) === 47n)) {
    const acc2 = ((i > start) ? cons(al_sub(s, start, i), acc) : acc);
    return xacSplitPathSegsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), acc2);
  } else {
    return xacSplitPathSegsLoop(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Split a POSIX path into its non-empty '/' delimited segments. */
/** @param {string} s @returns {XacStrList} */
function xacSplitPathSegs(s) {
  return xacSplitPathSegsLoop(s, 0n, al_len(s), 0n, null);
}

/** Pop the last component of a canonical absolute path, clamping at root "/". */
/** @param {string} cur @returns {string} */
function xacPathParent(cur) {
  const n = al_len(cur);
  if ((n <= 1n)) {
    return "/";
  } else {
    const idx = xacLastSlash(cur, al_wrap((n - 1n)));
    if ((idx <= 0n)) {
      return "/";
    } else {
      return al_sub(cur, 0n, idx);
    }
  }
}

/** Walk canonical path segments via sys-lstat and sys-readlink (capped at 40 hops), matching readlink -f or -m. */
/** @param {string} cur @param {XacStrList} segs @param {bigint} hops @param {boolean} allowMissing @param {boolean} trail @caps (!fs-ro !try) @returns {unknown} */
function xacRealpathLoop(cur, segs, hops, allowMissing, trail) {
  if ((hops > 40n)) {
    return null;
  } else if ((segs === null)) {
    if (((!al_truthy(allowMissing)) && al_truthy(trail) && (!(al_equal(cur, "/"))))) {
      const st = xacTryLstat(cur);
      if (((!(st === null)) && (nth(3n, st) === null))) {
        return null;
      } else {
        return cur;
      }
    } else {
      return cur;
    }
  } else {
    const seg = head(segs);
    const rem = tail(segs);
    if ((al_equal(seg, "") || al_equal(seg, "."))) {
      return xacRealpathLoop(cur, rem, hops, allowMissing, trail);
    } else if (al_equal(seg, "..")) {
      return xacRealpathLoop(xacPathParent(cur), rem, hops, allowMissing, trail);
    } else {
      const nextP = (al_equal(cur, "/") ? ("/" + seg) : (cur + "/" + seg));
      const st = xacTryLstat(nextP);
      if (((!(st === null)) && ((nth(2n, st) & 61440n) === 40960n))) {
        const target = sysReadlink(nextP);
        if (((target === null) || (al_len(target) === 0n) || al_truthy(xacHasBadCtrlP(target)))) {
          return null;
        } else {
          const ttrail = (al_bool((al_len(target) > 1n)) && al_bool((al_at(target, -1n) === 47n)));
          const tsegs = xacSplitPathSegs(target);
          const ntrail = ((rem === null) ? (al_truthy(trail) ? trail : ttrail) : trail);
          const base = (al_truthy(xacAbsPathP(target)) ? "/" : cur);
          return xacRealpathLoop(base, append(tsegs, rem), al_wrap((hops + 1n)), allowMissing, ntrail);
        }
      } else if (al_truthy(allowMissing)) {
        return xacRealpathLoop(nextP, rem, hops, true, trail);
      } else if ((rem === null)) {
        return xacRealpathLoop(nextP, null, hops, null, trail);
      } else if (((!(st === null)) && (!(nth(3n, st) === null)))) {
        return xacRealpathLoop(nextP, rem, hops, null, trail);
      } else {
        return null;
      }
    }
  }
}

/** Canonicalize path using native syscalls without forking; allow-missing selects readlink -m vs -f rules. */
/** @param {unknown} path @param {boolean} allowMissing @caps (!fs-ro !try) @returns {unknown} */
function xacRealpathCore(path, allowMissing) {
  if (((path === null) || (al_len(path) === 0n) || al_truthy(xacHasBadCtrlP(path)))) {
    return null;
  } else {
    const trail = (al_bool((al_len(path) > 1n)) && al_bool((al_at(path, -1n) === 47n)));
    const absP = (
      al_truthy(xacAbsPathP(path))
        ? path
        : (() => {
          const cwd = xacCurrentDir();
          if ((cwd === null)) {
            return null;
          } else {
            return xacPathJoin(cwd, path);
          }
        })()
    );
    if ((absP === null)) {
      return null;
    } else {
      return xacRealpathLoop("/", xacSplitPathSegs(absP), 0n, allowMissing, trail);
    }
  }
}

/** Canonical absolute path of PATH (symlinks resolved, matching readlink -f) or nil. */
/** @param {unknown} path @caps (!fs-ro !try) @returns {unknown} */
function xacRealpath(path) {
  return xacRealpathCore(path, null);
}

/** Canonical absolute path of PATH allowing missing components (matching readlink -m) or nil. */
/** @param {unknown} path @caps (!fs-ro !try) @returns {unknown} */
function xacRealpathMissing(path) {
  return xacRealpathCore(path, true);
}

/**
 * Directory of the running binary, read from /proc/self/exe without forking (Linux, never argv[0]/CWD); without
 * /proc (macOS) an absolute argv[0], or a relative one containing '/' (`build/alien`) canonicalized against the CWD.
 */
/** @param {string} argv0 @caps (!fs-ro !try) @returns {string} */
function xacRealSelfDir(argv0) {
  const out = sysReadlink("/proc/self/exe");
  if (((!(out === null)) && (al_len(out) > 1n) && al_truthy(xacAbsPathP(out)))) {
    return xacDirname(out);
  } else if (al_truthy(xacAbsPathP(argv0))) {
    return xacDirname(argv0);
  } else if (((al_len(argv0) > 0n) && (stringFind(argv0, "/", 0n) >= 0n))) {
    const rp = xacRealpath(argv0);
    if ((stringp(rp) && al_truthy(xacAbsPathP(rp)))) {
      return xacDirname(rp);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/**
 * Zero-fork macOS host probe for the BSD userland and Apple OS symlink rules: no /proc and the SystemVersion.plist
 * every macOS install ships is a regular file, so every Linux code path stays unchanged.
 */
/** @caps (!fs-ro !try) @returns {boolean} */
function xacHostIsMacosP() {
  return (
    (xacTryLstat("/proc/self") === null)
      ? xacRegularFileP("/System/Library/CoreServices/SystemVersion.plist")
      : null
  );
}

/**
 * Physical directory ("/private/tmp" or "/private/var") behind the two root-owned Apple OS symlinks /tmp and /var
 * on a macOS host, or nil for every other path, link target or host (which the symlink guards keep refusing).
 */
/** @param {string} p @caps (!fs-ro !try) @returns {unknown} */
function xacAppleOsSymlinkTarget(p) {
  if (((al_equal(p, "/tmp") || al_equal(p, "/var")) && al_truthy(xacHostIsMacosP()))) {
    const r = xaTry(
      (() => {
        return sysReadlink(p);
      })
    );
    const tg = (al_eq(al_at(r, 0n), sym("ok")) ? al_at(r, 1n) : null);
    const phys = ("/private" + p);
    if ((stringp(tg) &&
      (al_equal(tg, ("private" + p)) || al_equal(tg, phys)) &&
      (!al_truthy(xacLstatSymlinkP("/private"))) &&
      (!al_truthy(xacLstatSymlinkP(phys))) &&
      al_truthy(xacDirP(phys)))) {
      return phys;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * POSIX shell prelude for macOS-reachable scripts (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
 * runs GNU `stat -c FMT` or the BSD `stat -f` translation (%a %h %Y %Z %s %f %A), `cm_d` applies a directory mode
 * clearing setgid (GNU 5-digit form), `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`), `cp_mode` copies a
 * mode (`chmod --reference`), `os_lnk` admits only the Apple /tmp and /var root symlinks, `sha256_` hashes stdin.
 */
/** @returns {string} */
function xacShPortableFns() {
  return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; ";
}

/** Join a candidate binary name onto dir only when dir is an absolute path. */
/** @param {string} dir @param {string} name @returns {string} */
function xacAbsJoin(dir, name) {
  if (al_truthy(xacAbsPathP(dir))) {
    return xacPathJoin(dir, name);
  } else {
    return "";
  }
}

/** Tail-recursively join candidate tool binary names onto an absolute directory path. */
/** @param {string} dir @param {XacStrList} names @param {XacStrList} acc @returns {XacStrList} */
function xacJoinAllLoop(dir, names, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xacJoinAllLoop(dir, tail(names), cons(xacAbsJoin(dir, head(names)), acc));
  }
}

/**
 * NOTE: the "self-dir" parameter threaded through the CLI is really argv[0]; the
 * real directory of the running binary is computed lazily via /proc/$PPID/exe.
 * Map candidate tool binary names onto an absolute directory path for sibling probing.
 */
/** @param {string} dir @param {XacStrList} names @returns {XacStrList} */
function xacJoinAll(dir, names) {
  return xacJoinAllLoop(dir, names, null);
}

/**
 * The real executable (kernel view, symlinks resolved) is always consulted first;
 * argv0 is only a fallback when /proc is unavailable.  Never trust a dir next to a symlink.
 * Returns (path . stat-tuple-or-nil), or nil if no tool is found.
 */
// local
/** @param {string} argv0 @param {XacStrList} names @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindToolSt(argv0, names) {
  const d = xacRealSelfDir(argv0);
  const hit = xacProbeExecSt(xacJoinAll(d, names));
  if ((!(hit === null))) {
    return hit;
  } else {
    const w = xacWhichFirst(names);
    if ((w === null)) {
      return null;
    } else {
      return cons(w, null);
    }
  }
}

/** Resolve a sibling tool next to the running binary or via trusted PATH lookup. */
/** @param {string} argv0 @param {XacStrList} names @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindTool(argv0, names) {
  const hit = xacFindToolSt(argv0, names);
  if ((hit === null)) {
    return null;
  } else {
    return head(hit);
  }
}

/** Resolve the first candidate tool name available via trusted absolute PATH lookup. */
/** @param {XacStrList} names @caps (!fs-ro !exec !try) @returns {unknown} */
function xacWhichFirst(names) {
  if ((names === null)) {
    return null;
  } else {
    const hit = xacWhich(head(names));
    if ((!(hit === null))) {
      return hit;
    } else {
      return xacWhichFirst(tail(names));
    }
  }
}

/** Read $TMPDIR without forking via /proc/self/environ, defaulting to /tmp when unset or empty. */
// local
/** @caps (!fs-ro !exec !try) @returns {string} */
function xacTmpBase() {
  const td = xacGetenv("TMPDIR");
  if ((stringp(td) && (al_len(td) > 0n))) {
    return td;
  } else {
    return "/tmp";
  }
}

/** Create a mode-0700 private temporary directory under $TMPDIR or /tmp using a single mktemp exec when possible. */
/** @param {string} pfx @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacMktempDir(pfx) {
  const template = xacPathJoin(xacTmpBase(), (pfx + ".XXXXXX"));
  const ex = sysExec(["mktemp", "-d", "--", template], "");
  const rc = nth(0n, ex);
  const out = xacTrim(nth(1n, ex));
  if (((rc === 0n) && (al_len(out) > 0n))) {
    const st = xacTryLstat(out);
    if (((!(st === null)) && ((nth(2n, st) & 4095n) === 448n))) {
      return cons(true, out);
    } else {
      const ch0 = sysExec(["chmod", "--", "00700", out], "");
      const ch = ((nth(0n, ch0) === 0n) ? ch0 : sysExec(["chmod", "--", "0700", out], ""));
      if ((nth(0n, ch) === 0n)) {
        return cons(true, out);
      } else {
        xacRmTempDir(out);
        return cons(null, "failed to create private temporary directory");
      }
    }
  } else {
    return cons(null, "failed to create private temporary directory");
  }
}

/** Recursively delete a temporary directory created by the CLI. */
/** @param {unknown} dir @caps !exec */
function xacRmTempDir(dir) {
  if (((!(dir === null)) && (al_len(dir) > 0n))) {
    const _ = sysExec(["/bin/rm", "-rf", "--", dir], "");
    return null;
  } else {
    return null;
  }
}

/** Return true when every byte of s is an ASCII hex digit or '-'. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacUuidCharsP(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if ((((c >= 48n) && (c <= 57n)) ||
      ((c >= 97n) && (c <= 102n)) ||
      ((c >= 65n) && (c <= 70n)) ||
      (c === 45n))) {
      return xacUuidCharsP(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Read a 36-byte kernel CSPRNG UUID from /proc/sys/kernel/random/uuid without forking, or nil if unavailable. */
// local
/** @caps (!fs-ro !try) @returns {unknown} */
function xacReadProcUuid() {
  const r = xaTry(
    (() => {
      return readFile("/proc/sys/kernel/random/uuid");
    })
  );
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return null;
  } else {
    const s = xacTrim(al_at(r, 1n));
    const n = al_len(s);
    if (((n >= 36n) && (n <= 64n) && al_truthy(xacUuidCharsP(s, 0n, n)))) {
      return s;
    } else {
      return null;
    }
  }
}

/** Read the effective UID from procfs, or return nil if it cannot be established without a fork. */
// local
/** @caps (!fs-ro !try) @returns {unknown} */
function xacProcEuid() {
  const r = xaTry(
    (() => {
      return readFile("/proc/self/status");
    })
  );
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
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
        if (((al_len(euid) > 0n) && al_truthy(xacAllDigitsP(euid)))) {
          return euid;
        } else {
          return null;
        }
      }
    }
  }
}

/** Restrict the pre-created staging-file path to callers proven not to be root. */
// local
/** @caps (!fs-ro !try) @returns {boolean} */
function xacProcEuidNonzeroP() {
  const euid = xacProcEuid();
  return (al_truthy(euid) ? al_bool((!(al_equal(euid, "0")))) : null);
}

/** Check whether Linux kernel fs.protected_symlinks is enabled ("1") via /proc without forking. */
// local
/** @caps (!fs-ro !try) @returns {boolean} */
function xacProtectedSymlinksP() {
  const r = xaTry(
    (() => {
      return readFile("/proc/sys/fs/protected_symlinks");
    })
  );
  return (al_eq(al_at(r, 0n), sym("ok")) && al_equal(xacTrim(al_at(r, 1n)), "1"));
}

/**
 * Verify dir is safe for a pre-created mode-0600 CSPRNG staging file without a staging subdirectory:
 * standard root-owned sticky temp dirs (/tmp, /var/tmp, /dev/shm) verified via lstat (non-symlink + sticky bit)
 * under a non-root EUID with kernel protected_symlinks enabled, or a non-group/world-writable dir under a non-root EUID.
 */
// local
/** @param {string} dir @caps (!fs-ro !try) @returns {boolean} */
function xacStagingDirSafeForFileP(dir) {
  if ((al_equal(dir, "/tmp") || al_equal(dir, "/var/tmp") || al_equal(dir, "/dev/shm"))) {
    const st = xacTryLstat(dir);
    return (
      (!(st === null))
        ? (
          (!(nth(3n, st) === null))
            ? (() => {
              const mode = nth(2n, st);
              return (
                ((mode & 61440n) === 16384n)
                  ? (
                    (!((mode & 512n) === 0n))
                      ? (al_truthy(xacProcEuidNonzeroP()) ? xacProtectedSymlinksP() : null)
                      : null
                  )
                  : null
              );
            })()
            : null
        )
        : null
    );
  } else {
    const st = xacTryStat(dir);
    return (
      (!(st === null))
        ? (
          (!(nth(3n, st) === null))
            ? (() => {
              const mode = nth(2n, st);
              return (((mode & 61440n) === 16384n) ? (((mode & 18n) === 0n) ? xacProcEuidNonzeroP() : null) : null);
            })()
            : null
        )
        : null
    );
  }
}

/** Write a private mode-0600 staging file with a kernel CSPRNG name, or return nil for directory staging. */
// local
/** @param {string} dir @param {string} body @caps (!fs !try) @returns {unknown} */
function xacAllocStagingFile(dir, body) {
  if (((al_len(dir) === 0n) || (!al_truthy(xacStagingDirSafeForFileP(dir))))) {
    return null;
  } else {
    const uuid = xacReadProcUuid();
    if ((uuid === null)) {
      return null;
    } else {
      const path = xacPathJoin(dir, (".alien-build." + uuid));
      if ((!(xacTryLstat(path) === null))) {
        return null;
      } else {
        const w = xaTry(
          (() => {
            return bytesWriteFile(body, path, 384n);
          })
        );
        if ((!(al_eq(al_at(w, 0n), sym("ok"))))) {
          const stFail = xacTryLstat(path);
          if (((!(stFail === null)) && (nth(3n, stFail) === null) && ((nth(2n, stFail) & 61440n) === 32768n))) {
            const _ = xaTry(
              (() => {
                return sysUnlink(path);
              })
            );
            return null;
          } else {
            return null;
          }
        } else {
          const st = xacTryLstat(path);
          if (((!(st === null)) &&
            (nth(3n, st) === null) &&
            ((nth(2n, st) & 61440n) === 32768n) &&
            (nth(0n, st) === al_len(body)) &&
            ((nth(2n, st) & 511n) === 384n))) {
            return cons(sym("file"), path);
          } else {
            if (((!(st === null)) && (nth(3n, st) === null) && ((nth(2n, st) & 61440n) === 32768n))) {
              const _ = xaTry(
                (() => {
                  return sysUnlink(path);
                })
              );
              null;
            }
            return null;
          }
        }
      }
    }
  }
}

/**
 * An explicit tool path without a slash is taken relative to the CWD ("./name"): the
 * runtime never execs a bare name from the CWD, so make the intent explicit.
 */
/** @param {unknown} p @returns {unknown} */
function xacExplicitPath(p) {
  if (((p === null) || (al_len(p) === 0n) || (xacLastSlash(p, al_wrap((al_len(p) - 1n))) >= 0n))) {
    return p;
  } else {
    return ("./" + p);
  }
}

/** Verify via kernel eaccess (test -x) that the current user can execute path, respecting noexec mounts and POSIX ACLs. */
/** @param {string} path @caps (!fs-ro !exec !try) @returns {boolean} */
function xacExecOkP(path) {
  const st = xacTryStat(path);
  if (((st === null) ||
    al_truthy(nth(3n, st)) ||
    (!((nth(2n, st) & 61440n) === 32768n)) ||
    ((nth(2n, st) & 73n) === 0n))) {
    return null;
  } else {
    const rc = nth(0n, sysExec(["test", "-x", path], ""));
    if ((rc === 127n)) {
      return al_bool((nth(0n, sysExec(["/bin/sh", "-c", "[ -x \"$1\" ]", "_", path], "")) === 0n));
    } else {
      return al_bool((rc === 0n));
    }
  }
}

/** Resolve a helper tool binary from an explicit CLI override, sibling executable dir, or trusted PATH. */
/** @param {XacOpts} opts @param {string} key @param {string} selfDir @param {XacStrList} names @param {string} label @param {string} flag @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveTool(opts, key, selfDir, names, label, flag) {
  const explicit = xacExplicitPath((opts.get(key) ?? null));
  if ((!(explicit === null))) {
    if ((al_len(explicit) === 0n)) {
      return cons(null, (label + " binary path cannot be empty"));
    } else {
      const st = xacTryStat(explicit);
      if ((!al_truthy(xacStatRegularP(st)))) {
        return cons(null, (label + " binary not found: " + explicit));
      } else if ((!(al_truthy(xacStatRegularExecP(st)) && al_truthy(xacExecOkP(explicit))))) {
        return cons(null, (label + " binary is not executable: " + explicit));
      } else {
        return cons(true, explicit);
      }
    }
  } else {
    const hit = xacFindTool(selfDir, names);
    if ((!(hit === null))) {
      return cons(true, hit);
    } else {
      return cons(null, ("no native " + head(names) + " found (pass " + flag + " <path> or run 'make all')"));
    }
  }
}

/** Resolve the native Alien compiler binary along with its cached stat tuple (when probed), avoiding redundant stats. */
// local
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacResolveCompilerSt(opts, selfDir) {
  const explicit = xacExplicitPath((opts.get("compiler") ?? null));
  if ((!(explicit === null))) {
    if ((al_len(explicit) === 0n)) {
      return cons(null, "compiler binary path cannot be empty");
    } else {
      const st = xacTryStat(explicit);
      if ((!al_truthy(xacStatRegularP(st)))) {
        return cons(null, ("compiler binary not found: " + explicit));
      } else if ((!(al_truthy(xacStatRegularExecP(st)) && al_truthy(xacExecOkP(explicit))))) {
        return cons(null, ("compiler binary is not executable: " + explicit));
      } else {
        return cons(true, cons(explicit, st));
      }
    }
  } else {
    const hit = xacFindToolSt(selfDir, ["alien-compiler", "xa_stage2"]);
    if ((!(hit === null))) {
      return cons(true, hit);
    } else {
      return cons(null, "no native compiler found (pass --compiler <path> or run 'make all')");
    }
  }
}

/** Resolve the native Alien compiler binary (alien-compiler or xa_stage2) from --compiler, sibling dir, or PATH. */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveCompiler(opts, selfDir) {
  const r = xacResolveCompilerSt(opts, selfDir);
  if (al_truthy(head(r))) {
    return cons(true, head(tail(r)));
  } else {
    return r;
  }
}

/** Resolve the native incremental XAO linker binary (alien-link or xa_xao_linker). */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveXaoLinker(opts, selfDir) {
  return xacResolveTool(opts, "xao-linker", selfDir, ["alien-link", "xa_xao_linker"], "xao linker", "--xao-linker");
}

/** Resolve the native E-Graph optimizer binary (alien-opt). */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveOptBin(opts, selfDir) {
  return xacResolveTool(opts, "opt-bin", selfDir, ["alien-opt"], "optimizer", "--opt-bin");
}

/** Resolve the native Lean 4 extractor binary (alien-lean). */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveLeanBin(opts, selfDir) {
  return xacResolveTool(opts, "lean-bin", selfDir, ["alien-lean"], "lean extractor", "--lean-bin");
}

/** Resolve the native zero-dependency certifying verifier binary (alien-verify). */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveVerifyBin(opts, selfDir) {
  return xacResolveTool(opts, "verify-bin", selfDir, ["alien-verify"], "native verifier", "--verify-bin");
}

/** Resolve the native Alien source renderer binary (alien-render). */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveRenderBin(opts, selfDir) {
  return xacResolveTool(opts, "render-bin", selfDir, ["alien-render"], "render", "--render-bin");
}

/** Resolve the native Alien formatter binary (alien-fmt). */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveFmtBin(opts, selfDir) {
  return xacResolveTool(opts, "fmt-bin", selfDir, ["alien-fmt"], "formatter", "--fmt-bin");
}

/** Resolve the native AIR/MIR verifier binary (alien-ir-verify). */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveIrVerifyBin(opts, selfDir) {
  return xacResolveTool(opts, "ir-verify-bin", selfDir, ["alien-ir-verify"], "ir verifier", "--ir-verify-bin");
}

/** Reverse-append a reversed prefix list onto a tail list in O(n) tail-recursive steps. */
/** @template A @param {readonly A[]} rxs @param {readonly A[]} tail_2 @returns {readonly A[]} */
function xacRevAppend(rxs, tail_2) {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xacRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Unlink a path only if it exists as a regular file. */
/** @param {unknown} path @caps (!fs !try) */
function xacSafeUnlink(path) {
  if (((!(path === null)) && al_truthy(xacRegularFileP(path)))) {
    return sysUnlink(path);
  } else {
    return null;
  }
}

/** Print complete CLI usage, mode flags, backend options, and execution flags. */
/** @caps !io @returns {bigint} */
function xacPrintHelp() {
  print(" .-- --.   Alien -- Agent Language: Immutable, Effect-safe, Native");
  print("(  \\ /  )  Pure-by-Default Native x86-64 / AArch64 / ELF64 Compiler CLI");
  print(" \\     /");
  print("  `- -'");
  print("");
  print("Usage: alien [options]");
  print("");
  print("Modes:");
  print(("  --assemble [dir]          Assemble " + al_str(al_len(xacCompilerModules())) + " compiler .aln modules -> <dir>/xa_compiler_all.aln"));
  print("  --file <path>             Input .aln source file to compile or extract");
  print("  --aln-manifest <path>     Manifest file listing .aln sources to compile");
  print("  --check-only              Run every compile check (types, uniqueness, caps), discard the artifact, never run");
  print("  --jit-aln <path>          Run in-process W^X JIT directly via native compiler");
  print("  --no-macro-cache          Bypass the private macro expansion cache");
  print("  --sandbox                 Run --jit-aln in Tier 1 hardened in-process sandbox");
  print("  --safe-jit                Run --jit-aln in Tier 2 OS-isolated seccomp-bpf sandbox (--caps none)");
  print("  --compile-daemon          Invoke native compiler --compile-daemon");
  print("  --daemon-input <file>     Batch stdin file for --compile-daemon");
  print("  --daemon-start            Start persistent background compile daemon in --daemon-dir");
  print("  --daemon-stop             Stop persistent background compile daemon");
  print("  --daemon-status           Report persistent compile daemon status");
  print("  --daemon-dir <dir>        Daemon socket/PID directory (default: private per-user 0700 dir)");
  print("  --eval-fast <code-str>    Evaluate Lisp snippet in warm daemon sandbox (with --run <fn>)");
  print("  --reader-self-test        Check the source readers against the compiler reader (tests/reader_corpus.aln)");
  print("  --verify                  Verify pure compilation + Lean 4 extraction + Lean 4 kernel");
  print("  --verify-native           Verify pure compilation + zero-dep native certifying verifier (alien-verify)");
  print("  --native                  Use native verifier backend with --verify (alias for --verify-native)");
  print("  --lean                    Extract pure Alien --file to Lean 4 via alien-lean");
  print("  --render <py|js|ts|rust|go|erl|cpp|compact>");
  print("                            Render Alien --file to human-readable or compact Alien syntax via alien-render");
  print("  --fmt                     Format/flatten Alien --file (let->let*, ->>, cond, and/or) via alien-fmt");
  print("  --fmt-in-place, -i        Format --file in place (implies --fmt; requires regular file)");
  print("  --fmt-check               Check if --file needs formatting (implies --fmt; exits non-zero on diff)");
  print("  --expand-macros           Expand pure defmacro forms in --file via native sandbox (stdout or --out <path>)");
  print("  --macroexpand             Alias for --expand-macros");
  print("  --emit-air                Emit verified AIR-H IR for --file (stdout or --out <path>)");
  print("  --emit-air-l              Emit verified AIR-L IR for --file (stdout or --out <path>)");
  print("  --setup-git-diff <py|js|ts|rust|go|erl>");
  print("                            Configure git diff.alien.textconv + .gitattributes for Alien files");
  print("");
  print("Target & Output:");
  print("  --acr                     Opt-in ACR M:N preemptive green-actor runtime (zero stock overhead)");
  print("  --runtime <stock|acr>     Actor runtime: stock (default) or acr (alias for --acr)");
  print("  --acr-coop                Cooperative ACR mode without preemption checkpoints (with --acr)");
  print("  --acr-rt-qos              Opt-in soft-real-time QoS build: stamps lib/acr_qos.aln enabled (with --acr)");
  print("  --acr-workers <N>         ACR worker thread count 1..256 (sets ALIEN_ACR_WORKERS=<N>)");
  print("  --no-actor-fastpath       Disable automatic stock delegation for actor-free programs under --acr");
  print("  --target <triple>         Target OS/arch (default: x86-64-linux; aarch64-apple-darwin on a macOS arm64 host)");
  print("                            Supported: x86-64-linux (x86_64-linux, x86-64), aarch64-linux (arm64-linux, aarch64),");
  print("                            aarch64-apple-darwin (arm64-apple-darwin, arm64-macos, arm64-apple-macos),");
  print("                            aarch64-apple-ios (arm64-ios), aarch64-apple-ios-sim (arm64-ios-sim),");
  print("                            aarch64-linux-android (arm64-android, android-arm64),");
  print("                            x86-64-linux-android (x86_64-linux-android, android-x64),");
  print("                            x86-64-pc-windows-msvc (x86_64-pc-windows-msvc, x86-64-windows, win64),");
  print("                            wasm32-unknown-unknown (wasm32, wasm32-web), wasm32-wasi (wasm32-wasip1),");
  print("                            x86-64-none (x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf),");
  print("                            aarch64-none (arm64-none, aarch64-unknown-none, aarch64-none-elf)");
  print("  --a64-lse                 Force ARMv8.1-A LSE atomics on any AArch64 target (auto-ON on macOS, iOS-sim, iOS >= 16)");
  print("  --no-a64-lse              Force ARMv8.0 LL/SC atomics on any AArch64 target (overrides auto-LSE and ALIEN_A64_LSE)");
  print("  --a64-dotprod             Emit ARMv8.2-A +dotprod sdot on AArch64 (OFF by default on every AArch64 target)");
  print("  --no-a64-dotprod          Force ARMv8.0 baseline NEON for v.sdot on AArch64 (default on every AArch64 target)");
  print("  --bin, --out-elf <path>   Output ELF64 path (x86-64-linux/aarch64-linux; a clang-linked Mach-O on a macOS host;");
  print("                            default: temp file cleaned up after run)");
  print("  --out-obj <path>          Emit a relocatable object: ELF64 .o (Linux/Android), Mach-O .o (Apple),");
  print("                            COFF .obj (Windows) or a .wasm module (wasm32); zero external tools");
  print("  --lib                     Library mode (valid with --out-obj/--link-*; required on iOS targets, implied there)");
  print("  --lib-prefix <ident>      ASCII C identifier prefix for the 5 library lifecycle exports");
  print("  --lib-tc=gs|r15           x86-64-linux --lib TC base register: gs (default) or r15 (closed bundle, no %gs/arch_prctl)");
  print("  --freestanding            native --lib --out-obj (x86-64/aarch64-linux): zero-GC, zero-libc, 0-undef leaf .o");
  print("  --strict-c-abi            Reject narrow 61-bit i64/fixnum Alien params for C i64/int64_t export-c/callback entries");
  print("  --win64-leaf-tier2        x86-64-pc-windows-msvc --lib: allow Tier-2 bailout leaf exports (live-qualified baseline)");
  xacPrintHelpWasm();
  print("  --emit-header <path>      Emit deterministic C99/C++ header for exported C-ABI symbols");
  print("  --emit-modulemap <path>   Emit a Clang/Swift module.modulemap for the --emit-header header");
  print("  --android-api <N>         Android API level 21..99 for NDK linking (default: 26)");
  print("  --minos <ver>             Apple LC_BUILD_VERSION minos (major.minor[.patch], Apple targets only)");
  print("  --sdk-version <ver>       Apple LC_BUILD_VERSION sdk (major.minor[.patch], Apple targets only)");
  print("  --link-exe <path>         Emit temp .o and link native executable via host cc");
  print("  --link-shared <path>      Emit temp .o (--lib) and link shared library (.so/.dylib) via host cc");
  print("                            Android: <arch>-linux-android<N>-clang (NDK); Windows: lld-link or link.exe");
  print("                            with kernel32.lib ws2_32.lib bcrypt.lib; wasm32 has no link step (.wasm is final)");
  print("  --link-staticlib <path>   Emit temp .o (--lib) and archive static library (.a/.lib) via host ar");
  print("                            Apple: llvm-ar rcsD --format=darwin ($LLVM_AR or PATH; host ar only on macOS)");
  print("  --soname <name>           ELF DT_SONAME for --link-shared (Android: default output name, -z noexecstack -z text)");
  print("  --link-lib <name>         Repeatable library name (-l<name>) for --link-exe/--link-shared");
  print("  --link-dir <dir>          Repeatable library search dir (-L<dir>) for --link-exe/--link-shared");
  print("  --check-contracts         Enable runtime requires/ensures contract checks");
  print("  --verify-ir               Verify user AIR and backend invariants for ELF, native object, XAO, and Wasm32 builds");
  print("  --no-typecheck            Skip offline static type checking for fast scripting/JIT iteration");
  print("                            (preserves runtime type/memory safety guards and capability checks)");
  print("  --strict-types            Require explicit type annotations on all top-level defs and reject implicit any");
  print("  --caps <list>             Restrict static capabilities: none, all, or a comma list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi");
  print("                            Valid names: io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi (unknown names are an error)");
  print("  --                        End of options; arguments after -- are rejected (use --args for function arguments)");
  print("  --fast                    Use warm background compile daemon when eligible (x86-64; falls back to cold)");
  print("  --json                    Emit machine-readable single-line JSON output and diagnostics");
  print("  --dry-run                 Preview --setup-git-diff changes without writing config or files");
  print("  --opt                     Run proof-carrying E-Graph AST optimizer (alien-opt) before compile");
  print("  --opt-laws <path>         Custom agent rewrite laws file for --opt");
  print("  --opt-stats               Pass --stats to alien-opt and print OPT summary before compile");
  print("  --opt-bin <path>          Path to native alien-opt binary");
  print("  --out, --lean-out, --render-out <path>");
  print("                            Output path for --lean, --render, --expand-macros, --emit-air* (default: stdout)");
  print("  --module, --lean-module <Name>");
  print("                            Lean 4 namespace name for --lean (default: AlienExtracted)");
  print("  --stats                   Print stats summary in --lean or --render mode");
  print("  --lean-bin <path>         Path to native alien-lean binary");
  print("  --verify-bin <path>       Path to native alien-verify binary");
  print("  --annotate                Include original Alien signature comments in --render output");
  print("  --render-bin <path>       Path to native alien-render binary");
  print("  --fmt-bin <path>          Path to native alien-fmt binary");
  print("  --no-letstar              Disable nested let -> let* in --fmt mode");
  print("  --no-thread               Disable linear let* -> ->> in --fmt mode");
  print("  --no-cond                 Disable else-if -> cond in --fmt mode");
  print("  --no-and                  Disable then-guard/and/or flattening in --fmt mode");
  print("  --shake                   Dead-code elimination (tree-shaken ELF64; the default)");
  print("  --no-shake                Disable dead-code elimination");
  print("  -O1, --O1                 Default fast optimization tier (~45 ms cold compile)");
  print("  -O2, --O2                 Release optimization tier (leaf loops, peel inline, escape, FBIP, O2 peephole)");
  print("  -g, --debug-info          Add DWARF debug info, unwind tables and symbols (x86-64/AArch64 Linux, Apple Mach-O, wasm32); docs/DEBUG-INFO.md");
  print("  --debug-prefix-map O=N    With -g, write source paths under O as under N (repeatable; O may be relative)");
  print("  --diag-format=FMT         Diagnostic format: rich (source snippets + carets, default) or plain (also ALIEN_DIAG_PLAIN=1)");
  print("  --warn=KIND               Opt-in static warnings: unused, shadow, unreachable, non-exhaustive, implicit-any, or all (off by default; comma-list or repeatable)");
  print("  -Werror, --warn-error     Treat any emitted compiler warning as a fatal compile error");
  print("  --profile                 Compile instrumented ELF64 and pass --profile on run");
  print("  --profile-json            Compile instrumented ELF64 and pass --profile-json on run");
  print("  --trace <fn>              Trace function calls (or \"*\") during compiled execution");
  print("  --max-bytes <N>           Sandbox heap limit in bytes (--eval-fast: 1048576, --sandbox/--safe-jit: 4194304)");
  print("  --max-steps <N>           Sandbox step limit (default: 1000000)");
  print("  --timeout-ms <N>          Wall-clock timeout in ms for --safe-jit (default: 5000)");
  print("  --xao-cache <dir>         Incremental .xao object cache via native alien-link (xa_xao_linker)");
  print("  --auto-xao                Auto incremental .xao cache in <entry_dir>/.alien_xao_cache");
  print("  --mod-cache [dir]         All-target content-addressed module frontend cache (or ALIEN_MOD_CACHE)");
  print("  --lib-dir <dir>           Additional trusted search root for (import ...) modules");
  print("  --xao-linker <path>       Path to native alien-link (xa_xao_linker) binary");
  print("  --workers <N>             Parallel compile workers for --xao-cache");
  print("  --compiler, --native-compiler <path>");
  print("                            Native stage-2 compiler binary (auto-probes alien-compiler, xa_stage2)");
  xacPrintHelpFreestanding();
  xacPrintHelpRun();
  print("  --help, -h                Show this help message");
  return 0n;
}

/** Print the opt-in freestanding wasm32 flags of the Target & Output help section (all off by default). */
/** @caps !io @returns {bigint} */
function xacPrintHelpWasm() {
  print("  --wasm-no-eh              wasm32: emit no exception handling (no tag section, try or throw; errors trap)");
  print("                            a host exception thrown out of an extern-c import needs alien_wasm_reset()");
  print("                            from top level before the instance is reused");
  print("  --wasm-no-simd            wasm32: emit no v128 (runtime copies lowered to i64; loops stay scalar)");
  print("  --wasm-no-tail-call       wasm32: emit call + return instead of return_call / return_call_indirect");
  print("                            (self tail loops stay in constant stack; other tail-call chains use the host stack)");
  print("  --wasm-compact            wasm32: 192 KiB shadow stack, 4 KiB output buffer, 64 KiB FFI arena and nursery");
  print("  --wasm-strip              wasm32: omit the custom name section");
  print("  --wasm-min-pages <N>      wasm32: initial memory floor in 64 KiB pages, 1..65536 (default: min(128, max-pages))");
  print("  --wasm-max-pages <N>      wasm32: linear memory maximum in 64 KiB pages, 1..65536 (default: 4096)");
  print("  --wasm-stack-size <KiB>   wasm32: shadow root stack size in KiB, 128..16384 (default: 1024; 192 compact)");
  print("  --wasm-import-memory      wasm32-web: import non-shared env.memory (min/max pages) and omit section 5");
  print("  --wasm-embedded           wasm32: --wasm-no-eh --wasm-no-simd --wasm-no-tail-call --wasm-compact --wasm-strip");
  print("                            --wasm-min-pages 1 (no exception-handling, SIMD or tail-call proposal needed)");
  return 0n;
}

/** Print the Execution help section (run-time flags forwarded to --run / --call / --jit-aln). */
/** @caps !io @returns {bigint} */
function xacPrintHelpRun() {
  print("");
  print("Execution (--run / --call / --jit-aln):");
  print("  --run, --call <fn>        Exported function to invoke on compiled binary or JIT");
  print("  --args <sexp>             S-expression argument list for --run/--call");
  print("  --file-arg <path>         Pass file contents as string arg to --run/--call");
  print("  --aln-file-arg <path>     Pass parsed Alien forms from file as arg to --run/--call");
  print("  --raw                     Print raw string return value");
  print("  --format-program          Format returned Lisp forms as program");
  print("  --bench <N>               Run benchmark loop N iterations");
  print("  --gc-stats                Print GC statistics");
  print("  --gc-size <bytes>         Override the GC nursery size (1..4294967296 bytes; clamped to 64 KiB..1 GiB)");
  print("  --gc-max-heap <bytes>     Hard old-gen heap cap for native ELFs (1..4294967296 bytes; env ALIEN_MAX_HEAP)");
  return 0n;
}

/** Construct the initial (empty) CLI options map. */
/** @returns {XacOpts} */
function xacDefaultOpts() {
  return new Map();
}

/** Consume a required string flag argument and continue parsing CLI options. */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @param {string} key @returns {XacResult<unknown>} */
function xacTakeStr(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    return xacParseArgsLoop(tail(rest), mapPut(opts, key, head(rest)));
  }
}

/** Validates one proper argument list, preserving its spelling and treating whitespace or comments as no arguments. */
/** @param {unknown} raw @returns {XacResult<unknown>} */
function xacValidateArgs(raw) {
  if ((raw === null)) {
    return cons(true, null);
  } else {
    const parsed = xacParseLisp(raw);
    const forms = tail(parsed);
    if ((head(parsed) === null)) {
      return cons(null, ("invalid --args: " + forms));
    } else if ((forms === null)) {
      return cons(true, null);
    } else if ((pairp(forms) && (tail(forms) === null) && (xacProperListLenLoop(head(forms), 0n) >= 0n))) {
      return cons(true, raw);
    } else {
      return cons(null, "invalid --args: expected exactly one proper list");
    }
  }
}

/** Consume and validate a non-negative decimal integer flag argument and continue parsing. */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @param {string} key @returns {XacResult<unknown>} */
function xacTakeUint(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing integer value for " + flag));
  } else {
    const raw = head(rest);
    const val = xacParseUint(raw);
    if ((val === null)) {
      if ((al_equal(key, "max-bytes") || al_equal(key, "max-steps") || al_equal(key, "timeout-ms"))) {
        return cons(null, (flag + " must be a positive decimal integer (in 61-bit range): " + raw));
      } else {
        return cons(null, ("invalid non-negative integer for " + flag + ": " + raw));
      }
    } else {
      return xacParseArgsLoop(tail(rest), mapPut(opts, key, raw));
    }
  }
}

/** Consume a positive byte count up to 4294967296 into option `key` (shared by `--gc-size` and `--gc-max-heap`). */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @param {string} key @returns {XacResult<unknown>} */
function xacTakeGcBytes(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing integer value for " + flag));
  } else {
    const raw = head(rest);
    const val = xacParseUint(raw);
    if (((val === null) || (val < 1n) || (val > 4294967296n))) {
      return cons(null, ("invalid " + flag + " (expected a byte count from 1 to 4294967296): " + raw));
    } else {
      return xacParseArgsLoop(tail(rest), mapPut(opts, key, raw));
    }
  }
}

/**
 * Consume --gc-size: a positive byte count up to 4294967296, forwarded unchanged to every build and run mode, each
 * of which clamps it to the runtime's 64 KiB..1 GiB nursery range. 0 is rejected (it used to mean the default heap for
 * --file / --jit-aln runs but a 64 KiB nursery for --out-obj objects).
 */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeGcSize(flag, rest, opts) {
  return xacTakeGcBytes(flag, rest, opts, "gc-size");
}

/** Record the hidden `--fp-contract=fast|off` float-contraction mode (forwarded to the compiler, inert until W13-D). */
/** @param {string} val @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacSetFpContract(val, rest, opts) {
  if ((al_equal(val, "fast") || al_equal(val, "off"))) {
    return xacParseArgsLoop(rest, mapPut(opts, "fp-contract", val));
  } else {
    return cons(null, ("invalid --fp-contract value: " + val + " (expected fast or off)"));
  }
}

/** Validate and store `--diag-format=rich|plain` into opts. */
/** @param {string} val @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacSetDiagFormat(val, rest, opts) {
  if ((al_equal(val, "rich") || al_equal(val, "plain"))) {
    return xacParseArgsLoop(rest, mapPut(opts, "diag-format", val));
  } else {
    return cons(null, ("invalid --diag-format value: " + val + " (expected rich or plain)"));
  }
}

/** Consume and validate `--diag-format <rich|plain>`. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeDiagFormat(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --diag-format");
  } else {
    return xacSetDiagFormat(head(rest), tail(rest), opts);
  }
}

/** Validate and store a --runtime value ("stock" or "acr") into opts. */
/** @param {string} val @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacSetRuntime(val, rest, opts) {
  if (al_equal(val, "acr")) {
    return xacParseArgsLoop(rest, mapPut(mapPut(opts, "acr", true), "runtime-set", true));
  } else if (al_equal(val, "stock")) {
    return xacParseArgsLoop(rest, mapPut(mapPut(opts, "acr", null), "runtime-set", true));
  } else {
    return cons(null, ("invalid --runtime value: " + val + " (expected stock or acr)"));
  }
}

/** Consume and validate the --runtime <stock|acr> flag. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeRuntime(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --runtime (expected stock or acr)");
  } else {
    return xacSetRuntime(head(rest), tail(rest), opts);
  }
}

/** Validate and store an --acr-workers integer in 1..256 into opts. */
/** @param {string} raw @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacSetAcrWorkers(raw, rest, opts) {
  const val = xacParseUint(raw);
  if (((val === null) || (val < 1n) || (val > 256n))) {
    return cons(null, ("invalid --acr-workers value: " + raw + " (expected integer 1..256)"));
  } else {
    return xacParseArgsLoop(rest, mapPut(opts, "acr-workers", al_str(val)));
  }
}

/** Consume and validate the --acr-workers <1..256> flag. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeAcrWorkers(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing integer value for --acr-workers (expected 1..256)");
  } else {
    return xacSetAcrWorkers(head(rest), tail(rest), opts);
  }
}

/** Return the canonical target triple selected in opts (defaulting to x86-64-linux). */
/** @param {XacOpts} opts @returns {string} */
function xacTargetName(opts) {
  return al_map_get_or(opts, "target", "x86-64-linux");
}

/** Check whether the parsed CLI options target aarch64-linux. */
/** @param {XacOpts} opts @returns {boolean} */
function xacA64TargetP(opts) {
  return al_equal((opts.get("target") ?? null), "aarch64-linux");
}

/** Check whether the parsed CLI options target any AArch64 platform (Linux, Android, Darwin, iOS, or iOS Simulator). */
/** @param {XacOpts} opts @returns {boolean} */
function xacAnyA64TargetP(opts) {
  return xacStartsWithP(xacTargetName(opts), "aarch64-");
}

/** Check whether the parsed CLI options target aarch64-apple-darwin. */
/** @param {XacOpts} opts @returns {boolean} */
function xacDarwinTargetP(opts) {
  return al_equal((opts.get("target") ?? null), "aarch64-apple-darwin");
}

/** Check whether the parsed CLI options target iOS or iOS Simulator. */
/** @param {XacOpts} opts @returns {boolean} */
function xacIosTargetP(opts) {
  return (
    al_equal((opts.get("target") ?? null), "aarch64-apple-ios") ||
    al_equal((opts.get("target") ?? null), "aarch64-apple-ios-sim")
  );
}

/** Check whether the parsed CLI options target any Apple Silicon platform (Darwin, iOS, or iOS Simulator). */
/** @param {XacOpts} opts @returns {boolean} */
function xacAppleTargetP(opts) {
  return al_or(xacDarwinTargetP(opts), () => xacIosTargetP(opts));
}

/** Check whether the parsed CLI options explicitly select a non-x86-64-linux target. */
/** @param {XacOpts} opts @returns {boolean} */
function xacNonX64TargetP(opts) {
  const tgt = (opts.get("target") ?? null);
  return (al_bool((!(tgt === null))) && al_bool((!(al_equal(tgt, "x86-64-linux")))));
}

/**
 * Check whether any object-emission or host-linking output flag is active (including the native macOS temporary
 * link `darwin-tmp-link`).
 */
/** @param {XacOpts} opts @returns {boolean} */
function xacObjModeP(opts) {
  return (
    (!((opts.get("out-obj") ?? null) === null))
      ? true
      : al_or(
        (opts.get("darwin-tmp-link") ?? null),
        () => (
          al_bool((!((opts.get("link-exe") ?? null) === null))) ||
          (
            al_bool((!((opts.get("link-shared") ?? null) === null))) ||
            al_bool((!((opts.get("link-staticlib") ?? null) === null)))
          )
        )
      )
  );
}

/** Check whether library mode is active (explicit --lib, iOS target, or --link-shared/--link-staticlib). */
/** @param {XacOpts} opts @returns {boolean} */
function xacEffectiveLibP(opts) {
  return (
    (!((opts.get("lib") ?? null) === null))
      ? true
      : al_or(
        xacIosTargetP(opts),
        () => (
          al_bool((!((opts.get("link-shared") ?? null) === null))) ||
          al_bool((!((opts.get("link-staticlib") ?? null) === null)))
        )
      )
  );
}

/** Normalize target aliases to canonical triples before invoking the compiler. */
/** @returns {unknown} */
function xacTargetTable() {
  return [
    ["x86-64-linux", "x86_64-linux", "x86-64"],
    ["aarch64-linux", "arm64-linux", "aarch64"],
    ["aarch64-apple-darwin", "arm64-apple-darwin", "arm64-macos", "arm64-apple-macos", "aarch64-darwin"],
    ["aarch64-apple-ios", "arm64-ios"],
    ["aarch64-apple-ios-sim", "arm64-ios-sim"],
    ["aarch64-linux-android", "aarch64-android", "arm64-android", "android-arm64"],
    ["x86-64-linux-android", "x86_64-linux-android", "android-x64"],
    ["x86-64-pc-windows-msvc", "x86_64-pc-windows-msvc", "x86-64-windows", "win64"],
    ["wasm32-unknown-unknown", "wasm32", "wasm32-web"],
    ["wasm32-wasi", "wasm32-wasip1"],
    ["x86-64-none", "x86_64-none", "x86_64-unknown-none", "x86-64-unknown-none", "x86_64-none-elf"],
    ["aarch64-none", "arm64-none", "aarch64-unknown-none", "aarch64-none-elf"]
  ];
}

/** Scan the target table for a row whose canonical name or alias equals tgt, returning the canonical triple or nil. */
/** @param {unknown} rows @param {string} tgt @returns {unknown} */
function xacNormalizeTargetLoop(rows, tgt) {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xacListContainsP(head(rows), tgt))) {
    return head(head(rows));
  } else {
    return xacNormalizeTargetLoop(tail(rows), tgt);
  }
}

/** Normalize a --target triple or accepted alias to its canonical triple, or nil if unsupported. */
/** @param {string} tgt @returns {unknown} */
function xacNormalizeTarget(tgt) {
  return xacNormalizeTargetLoop(xacTargetTable(), tgt);
}

/** Human-readable list of the 12 canonical --target triples for diagnostics. */
/** @returns {string} */
function xacTargetExpectedMsg() {
  return "expected x86-64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, aarch64-linux-android, x86-64-linux-android, x86-64-pc-windows-msvc, wasm32-unknown-unknown, wasm32-wasi, x86-64-none, or aarch64-none";
}

/** Consume and normalize the --target flag against all supported canonical triples and aliases, rejecting duplicates. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeTarget(rest, opts) {
  if (al_truthy((opts.get("target-set") ?? null))) {
    return cons(null, "duplicate --target flag");
  } else if ((rest === null)) {
    return cons(null, ("missing value for --target (" + xacTargetExpectedMsg() + ")"));
  } else {
    const tgt = head(rest);
    const canon = xacNormalizeTarget(tgt);
    if ((canon === null)) {
      return cons(null, ("invalid --target value: " + tgt + " (" + xacTargetExpectedMsg() + ")"));
    } else {
      return xacParseArgsLoop(tail(rest), mapPut(mapPut(opts, "target", canon), "target-set", true));
    }
  }
}

/** Consume and validate --android-api <N> (Android API level 21..99; 64-bit NDK targets start at API 21). */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeAndroidApi(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --android-api (expected an integer API level 21..99)");
  } else {
    const n = xacParseUint(head(rest));
    if (((!(n === null)) && (n >= 21n) && (n <= 99n) && (al_len(head(rest)) <= 2n))) {
      return xacParseArgsLoop(tail(rest), mapPut(opts, "android-api", head(rest)));
    } else {
      return cons(
        null,
        ("invalid --android-api value: " + head(rest) + " (expected an integer API level 21..99)")
      );
    }
  }
}

/** Return the selected Android API level string (default 26, Android 8.0). */
/** @param {XacOpts} opts @returns {string} */
function xacAndroidApi(opts) {
  return al_map_get_or(opts, "android-api", "26");
}

/** Check whether the parsed CLI options target Android (aarch64-linux-android or x86-64-linux-android). */
/** @param {XacOpts} opts @returns {boolean} */
function xacAndroidTargetP(opts) {
  return (
    al_equal((opts.get("target") ?? null), "aarch64-linux-android") ||
    al_equal((opts.get("target") ?? null), "x86-64-linux-android")
  );
}

/** Check whether the parsed CLI options target Windows x64 (x86-64-pc-windows-msvc). */
/** @param {XacOpts} opts @returns {boolean} */
function xacWindowsTargetP(opts) {
  return al_equal((opts.get("target") ?? null), "x86-64-pc-windows-msvc");
}

/** Check whether the parsed CLI options target WebAssembly (wasm32-unknown-unknown or wasm32-wasi). */
/** @param {XacOpts} opts @returns {boolean} */
function xacWasmTargetP(opts) {
  return (
    al_equal((opts.get("target") ?? null), "wasm32-unknown-unknown") ||
    al_equal((opts.get("target") ?? null), "wasm32-wasi")
  );
}

/** Check whether the parsed CLI options target a freestanding bare-metal platform (x86-64-none or aarch64-none). */
/** @param {XacOpts} opts @returns {boolean} */
function xacFreestandingTargetP(opts) {
  return (
    al_equal((opts.get("target") ?? null), "x86-64-none") ||
    al_equal((opts.get("target") ?? null), "aarch64-none")
  );
}

/**
 * Check whether any opt-in wasm32 flag (--wasm-no-eh/-no-simd/-no-tail-call/-compact/-strip/-embedded/
 * -import-memory/-min-pages/-max-pages/-stack-size) is set.
 */
/** @param {XacOpts} opts @returns {boolean} */
function xacWasmFlagsP(opts) {
  return al_or(
    (opts.get("wasm-no-eh") ?? null),
    () => al_or(
      (opts.get("wasm-no-simd") ?? null),
      () => al_or(
        (opts.get("wasm-no-tail-call") ?? null),
        () => al_or(
          (opts.get("wasm-compact") ?? null),
          () => al_or(
            (opts.get("wasm-strip") ?? null),
            () => al_or(
              (opts.get("wasm-embedded") ?? null),
              () => al_or(
                (opts.get("wasm-import-memory") ?? null),
                () => (
                  al_bool((!((opts.get("wasm-min-pages") ?? null) === null))) ||
                  (
                    al_bool((!((opts.get("wasm-max-pages") ?? null) === null))) ||
                    al_bool((!((opts.get("wasm-stack-size") ?? null) === null)))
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

/** Canonical `alien-link --target` triple for the 6 XAO-capable targets (Linux, Apple Silicon, Win64), or nil. */
/** @param {XacOpts} opts @returns {unknown} */
function xacXaoLinkTarget(opts) {
  const tgt = xacTargetName(opts);
  if (al_equal(tgt, "x86-64-linux")) {
    return "x86_64-linux";
  } else if (al_equal(tgt, "aarch64-linux")) {
    return "aarch64-linux";
  } else if (al_equal(tgt, "aarch64-apple-darwin")) {
    return "aarch64-apple-darwin";
  } else if (al_equal(tgt, "aarch64-apple-ios")) {
    return "aarch64-apple-ios";
  } else if (al_equal(tgt, "aarch64-apple-ios-sim")) {
    return "aarch64-apple-ios-sim";
  } else if (al_equal(tgt, "x86-64-pc-windows-msvc")) {
    return "x86_64-pc-windows-msvc";
  } else {
    return null;
  }
}

/** True when the selected target is supported by `alien-link` (`--xao-cache` / `--auto-xao`). */
/** @param {XacOpts} opts @returns {boolean} */
function xacXaoTargetP(opts) {
  return al_bool((!(xacXaoLinkTarget(opts) === null)));
}

/** Check whether the selected target can build a static --out-elf executable directly (Linux glibc-free ELF only). */
/** @param {XacOpts} opts @returns {boolean} */
function xacElfExeTargetP(opts) {
  const tgt = xacTargetName(opts);
  return (al_equal(tgt, "x86-64-linux") || al_equal(tgt, "aarch64-linux"));
}

/** Return the object-only artifact hint used when a target cannot emit --out-elf executables. */
/** @param {XacOpts} opts @returns {string} */
function xacObjOnlyHint(opts) {
  if (al_truthy(xacWasmTargetP(opts))) {
    return "use --out-obj <path.wasm>";
  } else if (al_truthy(xacWindowsTargetP(opts))) {
    return "use --out-obj <path.obj>, --link-exe, --link-shared, or --link-staticlib";
  } else if (al_truthy(xacAndroidTargetP(opts))) {
    return "use --out-obj <path.o>, --link-shared, --link-exe, or --link-staticlib";
  } else {
    return "use --out-obj <path.o>";
  }
}

/** Return true if byte cc is an ASCII letter or underscore ([A-Za-z_]). */
/** @param {bigint} cc @returns {boolean} */
function xacCIdentHeadP(cc) {
  return (
    (al_bool((cc >= 65n)) && al_bool((cc <= 90n))) ||
    ((al_bool((cc >= 97n)) && al_bool((cc <= 122n))) || al_bool((cc === 95n)))
  );
}

/** Return true if byte cc is an ASCII alphanumeric or underscore ([A-Za-z0-9_]). */
/** @param {bigint} cc @returns {boolean} */
function xacCIdentBodyP(cc) {
  return al_or(xacCIdentHeadP(cc), () => (al_bool((cc >= 48n)) && al_bool((cc <= 57n))));
}

/** Tail-recursively verify all remaining bytes in a C identifier satisfy [A-Za-z0-9_]. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacCIdentLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xacCIdentBodyP(al_at(s, i)))) {
    return xacCIdentLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Return true iff s matches the strict ASCII C identifier grammar ^[A-Za-z_][A-Za-z0-9_]*$. */
/** @param {string} s @returns {boolean} */
function xacCIdentP(s) {
  const n = al_len(s);
  return ((n > 0n) ? (al_truthy(xacCIdentHeadP(al_at(s, 0n))) ? xacCIdentLoop(s, 1n, n) : null) : null);
}

/** Consume and validate --lib-prefix <ident> against ^[A-Za-z_][A-Za-z0-9_]*$. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeLibPrefix(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --lib-prefix");
  } else {
    const pfx = head(rest);
    if (al_truthy(xacCIdentP(pfx))) {
      return xacParseArgsLoop(tail(rest), mapPut(opts, "lib-prefix", pfx));
    } else {
      return cons(null, ("invalid --lib-prefix value: " + pfx + " (must match ^[A-Za-z_][A-Za-z0-9_]*$)"));
    }
  }
}

/** Validate and record --lib-tc value (`gs` or `r15`). */
/** @param {string} v @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacSetLibTc(v, rest, opts) {
  if ((al_equal(v, "gs") || al_equal(v, "r15"))) {
    return xacParseArgsLoop(rest, mapPut(opts, "lib-tc", v));
  } else {
    return cons(null, ("invalid --lib-tc value: " + v + " (expected gs or r15)"));
  }
}

/** Consume and validate space-separated --lib-tc gs|r15. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeLibTc(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --lib-tc (expected gs or r15)");
  } else {
    return xacSetLibTc(head(rest), tail(rest), opts);
  }
}

/** Split a dot-separated Apple version string into raw component strings without empty-segment loss. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} start @param {XacStrList} acc @returns {XacStrList} */
function xacSplitDotsLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    return reverse(cons(al_sub(s, start, n), acc));
  } else if ((al_at(s, i) === 46n)) {
    return xacSplitDotsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(al_sub(s, start, i), acc));
  } else {
    return xacSplitDotsLoop(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Parse a numeric Apple version component and check that it lies within [0, maxv]. */
/** @param {string} part @param {bigint} maxv @returns {boolean} */
function xacAppleVerPartOkP(part, maxv) {
  const v = xacParseUint(part);
  return (al_bool((!(v === null))) && (al_bool((v >= 0n)) && al_bool((v <= maxv))));
}

/** Validate an Apple version string major.minor[.patch] against Mach-O LC_BUILD_VERSION ranges. */
/** @param {string} s @returns {boolean} */
function xacValidAppleVerP(s) {
  if (((al_len(s) === 0n) || al_truthy(xacHasBadPathCtrlP(s)))) {
    return null;
  } else {
    const parts = xacSplitDotsLoop(s, 0n, al_len(s), 0n, null);
    const cnt = al_len(parts);
    if ((cnt === 2n)) {
      return (
        al_truthy(xacAppleVerPartOkP(nth(0n, parts), 65535n))
          ? xacAppleVerPartOkP(nth(1n, parts), 255n)
          : null
      );
    } else if ((cnt === 3n)) {
      return (
        al_truthy(xacAppleVerPartOkP(nth(0n, parts), 65535n))
          ? (
            al_truthy(xacAppleVerPartOkP(nth(1n, parts), 255n))
              ? xacAppleVerPartOkP(nth(2n, parts), 255n)
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/** Consume and validate --minos or --sdk-version as major.minor[.patch]. */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @param {string} key @returns {XacResult<unknown>} */
function xacTakeAppleVer(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag + " (expected major.minor[.patch])"));
  } else {
    const ver = head(rest);
    if (al_truthy(xacValidAppleVerP(ver))) {
      return xacParseArgsLoop(tail(rest), mapPut(opts, key, ver));
    } else {
      return cons(null, ("invalid " + flag + " value: " + ver + " (expected numeric major.minor[.patch])"));
    }
  }
}

/** Consume and validate repeatable --link-lib / --link-dir arguments, rejecting empty, control-char, or flag-injecting prefixes. */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @param {string} key @returns {XacResult<unknown>} */
function xacTakeLinkArg(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    const val = head(rest);
    const c0 = ((al_len(val) > 0n) ? al_at(val, 0n) : -1n);
    if (((al_len(val) === 0n) || al_truthy(xacHasBadPathCtrlP(val)))) {
      return cons(null, ("invalid " + flag + " value (empty or contains control characters)"));
    } else if ((c0 === 45n)) {
      return cons(null, ("invalid " + flag + " value: " + val + " (leading '-' is forbidden)"));
    } else if ((al_equal(flag, "--link-lib") && ((c0 === 47n) || (c0 === 92n) || (c0 === 64n)))) {
      return cons(null, ("invalid --link-lib value: " + val + " (leading '/', '\\', or '@' is forbidden)"));
    } else {
      const prev = al_map_get_or(opts, key, null);
      return xacParseArgsLoop(tail(rest), mapPut(opts, key, cons(val, prev)));
    }
  }
}

/** Validate a --render target language alias (py, js, ts, rust, go, erl, cpp/c++/cxx, compact/alien). */
/** @param {string} raw @returns {boolean} */
function xacValidRenderLangP(raw) {
  const low = stringDowncase(raw);
  return (
    al_equal(low, "py") ||
    (
      al_equal(low, "python") ||
      (
        al_equal(low, "js") ||
        (
          al_equal(low, "javascript") ||
          (
            al_equal(low, "ts") ||
            (
              al_equal(low, "typescript") ||
              (
                al_equal(low, "rust") ||
                (
                  al_equal(low, "rs") ||
                  (
                    al_equal(low, "go") ||
                    (
                      al_equal(low, "golang") ||
                      (
                        al_equal(low, "erl") ||
                        (
                          al_equal(low, "erlang") ||
                          (
                            al_equal(low, "cpp") ||
                            (
                              al_equal(low, "c++") ||
                              (al_equal(low, "cxx") || (al_equal(low, "compact") || al_equal(low, "alien")))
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

/** Consume and validate the --render language option. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeRender(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --render (expected py, js, ts, rust, go, erl, cpp, or compact)");
  } else {
    const lang = head(rest);
    if (al_truthy(xacValidRenderLangP(lang))) {
      return xacParseArgsLoop(tail(rest), mapPut(opts, "render", lang));
    } else {
      return cons(
        null,
        ("invalid --render value: " + lang + " (expected py, js, ts, rust, go, erl, cpp, or compact)")
      );
    }
  }
}

/** Normalize a --setup-git-diff language alias to its canonical short name (py, js, ts, rust, go, erl). */
/** @param {string} raw @returns {unknown} */
function xacNormalizeGitDiffLang(raw) {
  const low = stringDowncase(raw);
  if ((al_equal(low, "py") || al_equal(low, "python"))) {
    return "py";
  } else if ((al_equal(low, "js") || al_equal(low, "javascript"))) {
    return "js";
  } else if ((al_equal(low, "ts") || al_equal(low, "typescript"))) {
    return "ts";
  } else if ((al_equal(low, "rust") || al_equal(low, "rs"))) {
    return "rust";
  } else if ((al_equal(low, "go") || al_equal(low, "golang"))) {
    return "go";
  } else if ((al_equal(low, "erl") || al_equal(low, "erlang"))) {
    return "erl";
  } else {
    return null;
  }
}

/** Consume and validate the --setup-git-diff language option. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeGitDiff(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --setup-git-diff (expected py, js, ts, rust, go, or erl)");
  } else {
    const raw = head(rest);
    const norm = xacNormalizeGitDiffLang(raw);
    if ((norm === null)) {
      return cons(null, ("invalid --setup-git-diff value: " + raw + " (expected py, js, ts, rust, go, or erl)"));
    } else {
      return xacParseArgsLoop(tail(rest), mapPut(opts, "setup-git-diff", norm));
    }
  }
}

/** Check whether a single capability token is one of the 10 supported static capability names. */
/** @param {string} s @returns {boolean} */
function xacCapsFlagNameOkP(s) {
  return (
    al_equal(s, "io") ||
    (
      al_equal(s, "fs-ro") ||
      (
        al_equal(s, "fs-rw") ||
        (
          al_equal(s, "fs") ||
          (
            al_equal(s, "net") ||
            (
              al_equal(s, "exec") ||
              (al_equal(s, "actors") || (al_equal(s, "jit") || (al_equal(s, "try") || al_equal(s, "ffi"))))
            )
          )
        )
      )
    )
  );
}

/** Validate each comma-separated capability name in a --caps list. */
/** @param {string} s @param {bigint} n @param {bigint} start @param {bigint} i @returns {boolean} */
function xacCapsPartsValidLoop(s, n, start, i) {
  if ((i >= n)) {
    return xacCapsFlagNameOkP(al_sub(s, start, n));
  } else if ((al_at(s, i) === 44n)) {
    return (
      al_truthy(xacCapsFlagNameOkP(al_sub(s, start, i)))
        ? xacCapsPartsValidLoop(s, n, al_wrap((i + 1n)), al_wrap((i + 1n)))
        : null
    );
  } else {
    return xacCapsPartsValidLoop(s, n, start, al_wrap((i + 1n)));
  }
}

/** "none" / "all" / "*" / "" stand alone; otherwise every comma-separated name must be a known capability. */
/** @param {string} s @returns {boolean} */
function xacCapsValidP(s) {
  return (
    al_equal(s, "")
      ? true
      : (
        al_equal(s, "none")
          ? true
          : (
            al_equal(s, "all")
              ? true
              : (al_equal(s, "*") ? true : xacCapsPartsValidLoop(s, al_len(s), 0n, 0n))
          )
      )
  );
}

/** Consume, lowercase, and validate the --caps static capability specification. */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeCaps(rest, opts) {
  if ((rest === null)) {
    return cons(null, "missing value for --caps");
  } else {
    const v = stringDowncase(head(rest));
    if (al_truthy(xacCapsValidP(v))) {
      return xacParseArgsLoop(tail(rest), mapPut(opts, "caps", v));
    } else {
      return cons(
        null,
        ("invalid --caps value: " + head(rest) + " (valid: none, all, or a comma-separated list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi)")
      );
    }
  }
}

/** Consume the --assemble flag and its optional directory argument (defaulting to '.'). */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeAssemble(rest, opts) {
  if (((!(rest === null)) && (!al_truthy(xacStartsWithDash(head(rest)))))) {
    return xacParseArgsLoop(tail(rest), mapPut(opts, "assemble", head(rest)));
  } else {
    return xacParseArgsLoop(rest, mapPut(opts, "assemble", "."));
  }
}

/** Consume the --mod-cache flag and its optional directory argument ("" means auto-default dir). */
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeModCache(rest, opts) {
  if (((!(rest === null)) && (!al_truthy(xacStartsWithDash(head(rest)))))) {
    return xacParseArgsLoop(tail(rest), mapPut(opts, "mod-cache", head(rest)));
  } else {
    return xacParseArgsLoop(rest, mapPut(opts, "mod-cache", ""));
  }
}

/** Map simple single-key boolean CLI flags to their options map key, or nil when not a simple boolean flag. */
// local
/** @param {string} a @returns {unknown} */
function xacBoolFlagKey(a) {
  if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
    return "help";
  } else if (al_equal(a, "--no-macro-cache")) {
    return "no-macro-cache";
  } else if (al_equal(a, "--reader-self-test")) {
    return "reader-self-test";
  } else if (al_equal(a, "--sandbox")) {
    return "sandbox";
  } else if (al_equal(a, "--safe-jit")) {
    return "safe-jit";
  } else if (al_equal(a, "--compile-daemon")) {
    return "compile-daemon";
  } else if (al_equal(a, "--daemon-start")) {
    return "daemon-start";
  } else if (al_equal(a, "--daemon-stop")) {
    return "daemon-stop";
  } else if (al_equal(a, "--daemon-status")) {
    return "daemon-status";
  } else if (al_equal(a, "--fast")) {
    return "fast";
  } else if (al_equal(a, "--verify")) {
    return "verify";
  } else if (al_equal(a, "--verify-native")) {
    return "verify-native";
  } else if ((al_equal(a, "--expand-macros") || al_equal(a, "--macroexpand"))) {
    return "expand-macros";
  } else if (al_equal(a, "--emit-air")) {
    return "emit-air";
  } else if (al_equal(a, "--emit-air-l")) {
    return "emit-air-l";
  } else if (al_equal(a, "--native")) {
    return "native";
  } else if (al_equal(a, "--json")) {
    return "json";
  } else if (al_equal(a, "--dry-run")) {
    return "dry-run";
  } else if (al_equal(a, "--check-only")) {
    return "check-only";
  } else if (al_equal(a, "--check-contracts")) {
    return "check-contracts";
  } else if (al_equal(a, "--verify-ir")) {
    return "verify-ir";
  } else if (al_equal(a, "--no-typecheck")) {
    return "no-typecheck";
  } else if (al_equal(a, "--strict-types")) {
    return "strict-types";
  } else if (al_equal(a, "--strict-c-abi")) {
    return "strict-c-abi";
  } else if (al_equal(a, "--win64-leaf-tier2")) {
    return "win64-leaf-tier2";
  } else if (al_equal(a, "--acr-coop")) {
    return "acr-coop";
  } else if (al_equal(a, "--acr-rt-qos")) {
    return "acr-rt-qos";
  } else if (al_equal(a, "--no-actor-fastpath")) {
    return "no-actor-fastpath";
  } else if (al_equal(a, "--lib")) {
    return "lib";
  } else if (al_equal(a, "--freestanding")) {
    return "freestanding";
  } else if (al_equal(a, "--wasm-no-eh")) {
    return "wasm-no-eh";
  } else if (al_equal(a, "--wasm-no-simd")) {
    return "wasm-no-simd";
  } else if (al_equal(a, "--wasm-no-tail-call")) {
    return "wasm-no-tail-call";
  } else if (al_equal(a, "--wasm-compact")) {
    return "wasm-compact";
  } else if (al_equal(a, "--wasm-strip")) {
    return "wasm-strip";
  } else if (al_equal(a, "--wasm-import-memory")) {
    return "wasm-import-memory";
  } else if (al_equal(a, "--wasm-embedded")) {
    return "wasm-embedded";
  } else if (al_equal(a, "--auto-xao")) {
    return "auto-xao";
  } else if (al_equal(a, "--raw")) {
    return "raw";
  } else if (al_equal(a, "--format-program")) {
    return "format-program";
  } else if (al_equal(a, "--gc-stats")) {
    return "gc-stats";
  } else if (al_equal(a, "--opt")) {
    return "opt";
  } else if (al_equal(a, "--opt-stats")) {
    return "opt-stats";
  } else if (al_equal(a, "--lean")) {
    return "lean";
  } else if (al_equal(a, "--annotate")) {
    return "annotate";
  } else if (al_equal(a, "--fmt")) {
    return "fmt";
  } else if (al_equal(a, "--no-letstar")) {
    return "no-letstar";
  } else if (al_equal(a, "--no-thread")) {
    return "no-thread";
  } else if (al_equal(a, "--no-cond")) {
    return "no-cond";
  } else if (al_equal(a, "--no-and")) {
    return "no-and";
  } else if (al_equal(a, "--stats")) {
    return "stats";
  } else if (al_equal(a, "--profile")) {
    return "profile";
  } else if ((al_equal(a, "-g") || al_equal(a, "--debug-info"))) {
    return "debug-info";
  } else if ((al_equal(a, "-Werror") || al_equal(a, "--warn-error"))) {
    return "warn-error";
  } else if (al_equal(a, "--alien-s")) {
    return "alien-s";
  } else if (al_equal(a, "--allow-priv-isa")) {
    return "allow-priv-isa";
  } else if (al_equal(a, "--allow-fp-simd")) {
    return "allow-fp-simd";
  } else if (al_equal(a, "--standalone-leaves")) {
    return "standalone-leaves";
  } else if (al_equal(a, "--emit-prelude")) {
    return "emit-prelude";
  } else if (al_equal(a, "--import-prelude")) {
    return "import-prelude";
  } else if (al_equal(a, "--model-unchecked-as-checked")) {
    return "model-unchecked-as-checked";
  } else if (al_equal(a, "--check")) {
    return "check";
  } else if (al_equal(a, "--verify-lean")) {
    return "verify-lean";
  } else {
    return null;
  }
}

/** Map simple string-valued CLI flags to their options map key, or nil when not a simple string flag. */
// local
/** @param {string} a @returns {unknown} */
function xacStrFlagKey(a) {
  if (al_equal(a, "--file")) {
    return "file";
  } else if (al_equal(a, "--aln-manifest")) {
    return "manifest";
  } else if (al_equal(a, "--jit-aln")) {
    return "jit-aln";
  } else if (al_equal(a, "--daemon-input")) {
    return "daemon-input";
  } else if (al_equal(a, "--daemon-dir")) {
    return "daemon-dir";
  } else if (al_equal(a, "--eval-fast")) {
    return "eval-fast";
  } else if (al_equal(a, "--verify-bin")) {
    return "verify-bin";
  } else if (al_equal(a, "--trace")) {
    return "trace";
  } else if ((al_equal(a, "--bin") || al_equal(a, "--out-elf"))) {
    return "bin";
  } else if (al_equal(a, "--out-obj")) {
    return "out-obj";
  } else if (al_equal(a, "--emit-header")) {
    return "emit-header";
  } else if (al_equal(a, "--emit-modulemap")) {
    return "emit-modulemap";
  } else if (al_equal(a, "--link-exe")) {
    return "link-exe";
  } else if (al_equal(a, "--link-shared")) {
    return "link-shared";
  } else if (al_equal(a, "--link-staticlib")) {
    return "link-staticlib";
  } else if (al_equal(a, "--soname")) {
    return "soname";
  } else if ((al_equal(a, "--native-compiler") || al_equal(a, "--compiler"))) {
    return "compiler";
  } else if (al_equal(a, "--xao-cache")) {
    return "xao-cache";
  } else if (al_equal(a, "--lib-dir")) {
    return "lib-dir";
  } else if (al_equal(a, "--xao-linker")) {
    return "xao-linker";
  } else if ((al_equal(a, "--run") || al_equal(a, "--call"))) {
    return "run";
  } else if (al_equal(a, "--args")) {
    return "args";
  } else if (al_equal(a, "--file-arg")) {
    return "file-arg";
  } else if (al_equal(a, "--aln-file-arg")) {
    return "aln-file-arg";
  } else if (al_equal(a, "--opt-laws")) {
    return "opt-laws";
  } else if (al_equal(a, "--opt-bin")) {
    return "opt-bin";
  } else if ((al_equal(a, "--lean-module") || al_equal(a, "--module"))) {
    return "lean-module";
  } else if (al_equal(a, "--lean-bin")) {
    return "lean-bin";
  } else if (al_equal(a, "--render-bin")) {
    return "render-bin";
  } else if (al_equal(a, "--fmt-bin")) {
    return "fmt-bin";
  } else if (al_equal(a, "--out-bin")) {
    return "out-bin";
  } else if (al_equal(a, "--emit-symmap")) {
    return "emit-symmap";
  } else if (al_equal(a, "--emit-mir")) {
    return "emit-mir";
  } else if (al_equal(a, "--base-addr")) {
    return "base-addr";
  } else if (al_equal(a, "--phys-addr")) {
    return "phys-addr";
  } else if (al_equal(a, "--entry")) {
    return "entry";
  } else if (al_equal(a, "--section")) {
    return "section";
  } else if (al_equal(a, "--sym-prefix")) {
    return "sym-prefix";
  } else if (al_equal(a, "--leaf-align")) {
    return "leaf-align";
  } else if (al_equal(a, "--trap-mode")) {
    return "trap-mode";
  } else if (al_equal(a, "--ir-verify-bin")) {
    return "ir-verify-bin";
  } else if (al_equal(a, "--roots")) {
    return "roots";
  } else if (al_equal(a, "--prelude-module")) {
    return "prelude-module";
  } else if (al_equal(a, "--mmio-model")) {
    return "mmio-model";
  } else if (al_equal(a, "--isa-oracle")) {
    return "isa-oracle";
  } else if (al_equal(a, "--lean-exe")) {
    return "lean-exe";
  } else {
    return null;
  }
}

/** Consume and validate --wasm-min-pages / --wasm-max-pages as an integer in 1..65536. */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @param {string} key @returns {XacResult<unknown>} */
function xacTakeWasmPages(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag + " (expected integer 1..65536)"));
  } else {
    const raw = head(rest);
    const n = xacParseUint(raw);
    if (((!(n === null)) && (n >= 1n) && (n <= 65536n))) {
      return xacParseArgsLoop(tail(rest), mapPut(opts, key, al_str(n)));
    } else {
      return cons(null, (flag + " expects a page count from 1 to 65536, got: " + raw));
    }
  }
}

/** Consume and validate --wasm-stack-size as a KiB integer in 128..16384. */
/** @param {string} flag @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeWasmStack(flag, rest, opts) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag + " (expected integer KiB 128..16384)"));
  } else {
    const raw = head(rest);
    const n = xacParseUint(raw);
    if (((!(n === null)) && (n >= 128n) && (n <= 16384n))) {
      return xacParseArgsLoop(tail(rest), mapPut(opts, "wasm-stack-size", al_str(n)));
    } else {
      return cons(null, (flag + " expects a KiB stack size from 128 to 16384, got: " + raw));
    }
  }
}

/** Map one --warn category token to its bitmask (0 on unknown). */
// local
/** @param {string} val @returns {bigint} */
function xacWarnCatBit(val) {
  if (al_equal(val, "unused")) {
    return 1n;
  } else if (al_equal(val, "shadow")) {
    return 2n;
  } else if (al_equal(val, "unreachable")) {
    return 4n;
  } else if (al_equal(val, "non-exhaustive")) {
    return 8n;
  } else if (al_equal(val, "implicit-any")) {
    return 16n;
  } else if (al_equal(val, "all")) {
    return 15n;
  } else {
    return 0n;
  }
}

/** Merge a comma-separated --warn list into `cur`, returning `(cons t mask)` or `(cons nil err)`. */
// local
/** @param {string} val @param {bigint} i @param {bigint} n @param {bigint} cur @returns {XacResult<unknown>} */
function xacWarnParseList(val, i, n, cur) {
  const cm = stringFind(val, ",", i);
  const end = ((cm < 0n) ? n : cm);
  const tok = al_sub(val, i, end);
  const bit = xacWarnCatBit(tok);
  if ((bit === 0n)) {
    return cons(
      null,
      ("unknown --warn category (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all): " + tok)
    );
  } else if ((cm < 0n)) {
    return cons(true, (cur | bit));
  } else {
    return xacWarnParseList(val, al_wrap((cm + 1n)), n, (cur | bit));
  }
}

/** Validate and merge one or more comma-separated --warn categories into the options warn-mask bitset. */
// local
/** @param {string} val @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacSetWarn(val, rest, opts) {
  const cur = al_map_get_or(opts, "warn-mask", 0n);
  const r = xacWarnParseList(val, 0n, al_len(val), cur);
  if (al_truthy(head(r))) {
    return xacParseArgsLoop(rest, mapPut(opts, "warn-mask", tail(r)));
  } else {
    return r;
  }
}

/** Consume the argument following --warn and merge it into the options warn-mask bitset. */
// local
/** @param {XacStrList} rest @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacTakeWarn(rest, opts) {
  if ((rest === null)) {
    return cons(
      null,
      "missing value for --warn (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all)"
    );
  } else {
    return xacSetWarn(head(rest), tail(rest), opts);
  }
}

/** Map unsigned-integer CLI flags to their options map key, or nil when not a simple uint flag. */
// local
/** @param {string} a @returns {unknown} */
function xacUintFlagKey(a) {
  if (al_equal(a, "--timeout-ms")) {
    return "timeout-ms";
  } else if (al_equal(a, "--max-bytes")) {
    return "max-bytes";
  } else if (al_equal(a, "--max-steps")) {
    return "max-steps";
  } else if (al_equal(a, "--workers")) {
    return "workers";
  } else if (al_equal(a, "--bench")) {
    return "bench";
  } else {
    return null;
  }
}

/** Parse all CLI argv tokens into a HAMT options map, rejecting unknown flags and post-'--' args. */
/** @param {XacStrList} args @param {XacOpts} opts @returns {XacResult<unknown>} */
function xacParseArgsLoop(args, opts) {
  if ((args === null)) {
    return cons(true, opts);
  } else {
    const a = head(args);
    const rest = tail(args);
    const bk = xacBoolFlagKey(a);
    const sk = ((bk === null) ? xacStrFlagKey(a) : null);
    const uk = (((bk === null) && (sk === null)) ? xacUintFlagKey(a) : null);
    if ((!(bk === null))) {
      return xacParseArgsLoop(rest, mapPut(opts, bk, true));
    } else if ((!(sk === null))) {
      return xacTakeStr(a, rest, opts, sk);
    } else if ((!(uk === null))) {
      return xacTakeUint(a, rest, opts, uk);
    } else if (al_equal(a, "--assemble")) {
      return xacTakeAssemble(rest, opts);
    } else if (al_equal(a, "--mod-cache")) {
      return xacTakeModCache(rest, opts);
    } else if (al_equal(a, "--setup-git-diff")) {
      return xacTakeGitDiff(rest, opts);
    } else if (al_equal(a, "--caps")) {
      return xacTakeCaps(rest, opts);
    } else if (al_equal(a, "--acr")) {
      return xacParseArgsLoop(rest, mapPut(mapPut(opts, "acr", true), "runtime-set", true));
    } else if (al_equal(a, "--runtime")) {
      return xacTakeRuntime(rest, opts);
    } else if (al_truthy(xacStartsWithP(a, "--runtime="))) {
      return xacSetRuntime(al_sub(a, 10n, al_len(a)), rest, opts);
    } else if (al_truthy(xacStartsWithP(a, "--fp-contract="))) {
      return xacSetFpContract(al_sub(a, 14n, al_len(a)), rest, opts);
    } else if (al_equal(a, "--diag-format")) {
      return xacTakeDiagFormat(rest, opts);
    } else if (al_truthy(xacStartsWithP(a, "--diag-format="))) {
      return xacSetDiagFormat(al_sub(a, 14n, al_len(a)), rest, opts);
    } else if (al_equal(a, "--warn")) {
      return xacTakeWarn(rest, opts);
    } else if (al_truthy(xacStartsWithP(a, "--warn="))) {
      return xacSetWarn(al_sub(a, 7n, al_len(a)), rest, opts);
    } else if (al_equal(a, "--acr-workers")) {
      return xacTakeAcrWorkers(rest, opts);
    } else if (al_truthy(xacStartsWithP(a, "--acr-workers="))) {
      return xacSetAcrWorkers(al_sub(a, 14n, al_len(a)), rest, opts);
    } else if (al_equal(a, "--target")) {
      return xacTakeTarget(rest, opts);
    } else if (al_equal(a, "--wasm-min-pages")) {
      return xacTakeWasmPages(a, rest, opts, "wasm-min-pages");
    } else if (al_equal(a, "--wasm-max-pages")) {
      return xacTakeWasmPages(a, rest, opts, "wasm-max-pages");
    } else if (al_equal(a, "--wasm-stack-size")) {
      return xacTakeWasmStack(a, rest, opts);
    } else if (al_equal(a, "--a64-lse")) {
      return xacParseArgsLoop(rest, mapPut(opts, "a64-lse", "on"));
    } else if (al_equal(a, "--no-a64-lse")) {
      return xacParseArgsLoop(rest, mapPut(opts, "a64-lse", "off"));
    } else if (al_equal(a, "--a64-dotprod")) {
      return xacParseArgsLoop(rest, mapPut(opts, "a64-dotprod", "on"));
    } else if (al_equal(a, "--no-a64-dotprod")) {
      return xacParseArgsLoop(rest, mapPut(opts, "a64-dotprod", "off"));
    } else if (al_equal(a, "--lib-prefix")) {
      return xacTakeLibPrefix(rest, opts);
    } else if (al_equal(a, "--lib-tc")) {
      return xacTakeLibTc(rest, opts);
    } else if (al_truthy(xacStartsWithP(a, "--lib-tc="))) {
      return xacSetLibTc(al_sub(a, 9n, al_len(a)), rest, opts);
    } else if (al_equal(a, "--android-api")) {
      return xacTakeAndroidApi(rest, opts);
    } else if (al_equal(a, "--minos")) {
      return xacTakeAppleVer(a, rest, opts, "minos");
    } else if (al_equal(a, "--sdk-version")) {
      return xacTakeAppleVer(a, rest, opts, "sdk-version");
    } else if (al_equal(a, "--link-lib")) {
      return xacTakeLinkArg(a, rest, opts, "link-libs-rev");
    } else if (al_equal(a, "--link-dir")) {
      return xacTakeLinkArg(a, rest, opts, "link-dirs-rev");
    } else if (al_equal(a, "--debug-prefix-map")) {
      return xacTakeLinkArg(a, rest, opts, "debug-prefix-map-rev");
    } else if (al_equal(a, "--quoted-def")) {
      return xacTakeRepStr(a, rest, opts, "quoted-defs-rev");
    } else if (al_equal(a, "--source")) {
      return xacTakeRepStr(a, rest, opts, "sources-rev");
    } else if (al_equal(a, "--gc-size")) {
      return xacTakeGcSize(a, rest, opts);
    } else if (al_equal(a, "--gc-max-heap")) {
      return xacTakeGcBytes(a, rest, opts, "gc-max-heap");
    } else if ((al_equal(a, "--lean-out") || al_equal(a, "--out") || al_equal(a, "--render-out"))) {
      const prev = (opts.get("lean-out-flag") ?? null);
      const flg = (((!(prev === null)) && (!(al_equal(prev, "--out")))) ? prev : a);
      return xacTakeStr(a, rest, mapPut(opts, "lean-out-flag", flg), "lean-out");
    } else if (al_equal(a, "--render")) {
      return xacTakeRender(rest, opts);
    } else if ((al_equal(a, "--fmt-in-place") || al_equal(a, "-i"))) {
      return xacParseArgsLoop(rest, mapPut(mapPut(opts, "fmt", true), "fmt-in-place", true));
    } else if (al_equal(a, "--fmt-check")) {
      return xacParseArgsLoop(rest, mapPut(mapPut(opts, "fmt", true), "fmt-check", true));
    } else if (al_equal(a, "--shake")) {
      return xacParseArgsLoop(rest, mapPut(mapPut(opts, "shake", true), "no-shake", null));
    } else if (al_equal(a, "--no-shake")) {
      return xacParseArgsLoop(rest, mapPut(mapPut(opts, "shake", null), "no-shake", true));
    } else if ((al_equal(a, "-O0") || al_equal(a, "--O0"))) {
      return xacParseArgsLoop(rest, mapPut(mapPut(mapPut(mapPut(opts, "o0", true), "o2", null), "opt-size", null), "o1-set", null));
    } else if ((al_equal(a, "-O1") || al_equal(a, "--O1"))) {
      return xacParseArgsLoop(rest, mapPut(mapPut(mapPut(mapPut(opts, "o0", null), "o2", null), "opt-size", null), "o1-set", true));
    } else if ((al_equal(a, "-O2") || al_equal(a, "--O2"))) {
      return xacParseArgsLoop(rest, mapPut(mapPut(mapPut(opts, "o0", null), "o2", true), "opt-size", null));
    } else if ((al_equal(a, "-Os") || al_equal(a, "--Os"))) {
      return xacParseArgsLoop(rest, mapPut(mapPut(mapPut(opts, "o0", null), "o2", true), "opt-size", true));
    } else if (al_equal(a, "--profile-json")) {
      return xacParseArgsLoop(rest, mapPut(mapPut(opts, "profile", true), "profile-json", true));
    } else if (al_equal(a, "--")) {
      if ((rest === null)) {
        return cons(true, opts);
      } else {
        return cons(
          null,
          ("arguments after -- are not supported (they would be silently ignored): " + head(rest) + " (use --args for function arguments)")
        );
      }
    } else {
      return cons(null, ("unknown argument: " + a));
    }
  }
}

/** Return true when a numeric option string parses to a strictly positive integer. */
/** @param {unknown} s @returns {boolean} */
function xacPosUintStr(s) {
  if ((s === null)) {
    return null;
  } else {
    const v = xacParseUint(s);
    return (al_bool((!(v === null))) && al_bool((v > 0n)));
  }
}

/** Prepend a flag/value pair onto a reversed argv accumulator when val is non-nil. */
/** @param {XacStrList} rev @param {string} flag @param {unknown} val @returns {XacStrList} */
function xacPushOptKv(rev, flag, val) {
  if ((val === null)) {
    return rev;
  } else {
    return cons(val, cons(flag, rev));
  }
}

/** Prepend a boolean flag onto a reversed argv accumulator when enabled. */
/** @param {XacStrList} rev @param {string} flag @param {unknown} on @returns {XacStrList} */
function xacPushOptFlag(rev, flag, on) {
  if ((on === null)) {
    return rev;
  } else {
    return cons(flag, rev);
  }
}

/** Append execution-time flags (--args, --file-arg, --bench, GC, profiling) to a compiled binary command. */
/** @param {XacStrList} baseCmd @param {XacOpts} opts @returns {XacStrList} */
function xacAppendRunFlags(baseCmd, opts) {
  const r0 = reverse(baseCmd);
  const r1 = xacPushOptKv(r0, "--args", (opts.get("args") ?? null));
  const r2 = xacPushOptKv(r1, "--file-arg", (opts.get("file-arg") ?? null));
  const r3 = xacPushOptKv(r2, "--aln-file-arg", (opts.get("aln-file-arg") ?? null));
  const r4 = xacPushOptFlag(r3, "--raw", (opts.get("raw") ?? null));
  const r5 = xacPushOptFlag(r4, "--format-program", (opts.get("format-program") ?? null));
  const benchS = (opts.get("bench") ?? null);
  const r6 = (al_truthy(xacPosUintStr(benchS)) ? xacPushOptKv(r5, "--bench", benchS) : r5);
  const r7 = xacPushOptFlag(r6, "--gc-stats", (opts.get("gc-stats") ?? null));
  const gcszS = (opts.get("gc-size") ?? null);
  const r8 = (al_truthy(xacPosUintStr(gcszS)) ? xacPushOptKv(r7, "--gc-size", gcszS) : r7);
  const r9 = (al_truthy((opts.get("profile-json") ?? null)) ? xacPushOptFlag(r8, "--profile-json", true) : (al_truthy((opts.get("profile") ?? null)) ? xacPushOptFlag(r8, "--profile", true) : r8));
  return reverse(r9);
}

/** True when identifier name should be ignored by unused/shadow warnings (_-prefixed or keywords). */
// local
/** @param {string} s @returns {boolean} */
function xacWarnIgnoredP(s) {
  return (
    al_bool((al_len(s) === 0n)) ||
    (
      al_bool((al_at(s, 0n) === 95n)) ||
      (al_equal(s, "&rest") || (al_equal(s, "->") || (al_equal(s, "t") || al_equal(s, "nil"))))
    )
  );
}

/** Lowercased symbol string for non-nil symbols, or "" for all other values. */
// local
/** @param {unknown} x @returns {string} */
function xacWarnSymStr(x) {
  if ((symbolp(x) && (!(x === null)))) {
    return stringDowncase(al_str(x));
  } else {
    return "";
  }
}

/** Lowercased head symbol name of a pair form, or "". */
// local
/** @param {unknown} f @returns {string} */
function xacWarnHead(f) {
  if (pairp(f)) {
    return xacWarnSymStr(head(f));
  } else {
    return "";
  }
}

/** Extract lowercased definition name from `foo` or `(foo a !e)`. */
// local
/** @param {unknown} hdr @returns {string} */
function xacWarnDefName(hdr) {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    return stringDowncase(al_str(hdr));
  } else if (pairp(hdr)) {
    return xacWarnSymStr(head(hdr));
  } else {
    return "";
  }
}

/** Extract binder symbol name from `x` or `(x T)`. */
// local
/** @param {unknown} b @returns {string} */
function xacWarnBinderName(b) {
  if ((symbolp(b) && (!(b === null)))) {
    return stringDowncase(al_str(b));
  } else if (pairp(b)) {
    return xacWarnSymStr(head(b));
  } else {
    return "";
  }
}

/** Add parameter names from a parameter list into `env`. */
// local
/** @param {unknown} ps @param {XacStrSet} env @returns {XacStrSet} */
function xacWarnBindParams(ps, env) {
  if ((!pairp(ps))) {
    return env;
  } else {
    const nm = xacWarnBinderName(head(ps));
    return xacWarnBindParams(tail(ps), ((al_equal(nm, "") || al_equal(nm, "&rest")) ? env : mapPut(env, nm, true)));
  }
}

/** True when every element of `xs` is a `!`-prefixed capability/effect symbol (e.g. `(!io !fs)`). */
// local
/** @param {unknown} xs @returns {boolean} */
function xacWarnEffListLoop(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const s = xacWarnSymStr(head(xs));
    if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
      return xacWarnEffListLoop(tail(xs));
    } else {
      return null;
    }
  }
}

/** True when `xs` is a non-empty proper list of `!`-prefixed effect symbols, never a function call like `(!fn x)`. */
// local
/** @param {unknown} xs @returns {boolean} */
function xacWarnEffListP(xs) {
  if ((!pairp(xs))) {
    return null;
  } else {
    return xacWarnEffListLoop(xs);
  }
}

/** Skip an optional `-> RetType` before a lambda body: lambdas take no body effect tag, so a leading `!x` or `(!f !x)` is an expression. */
// local
/** @param {unknown} body @returns {unknown} */
function xacWarnSkipRet(body) {
  if ((pairp(body) && al_equal(xacWarnSymStr(head(body)), "->") && pairp(tail(body)))) {
    return tail(tail(body));
  } else {
    return body;
  }
}

/** Skip optional `-> RetType` and optional effect tag (`!io` or `(!io !fs)`) before a function body. */
// local
/** @param {unknown} body @returns {unknown} */
function xacWarnSkipRetEff(body) {
  const b1 = (
    (pairp(body) && al_equal(xacWarnSymStr(head(body)), "->") && pairp(tail(body)))
      ? tail(tail(body))
      : body
  );
  const h = (pairp(b1) ? head(b1) : null);
  const hs = xacWarnSymStr(h);
  const isEff = (((al_len(hs) > 1n) && (al_at(hs, 0n) === 33n)) ? true : xacWarnEffListP(h));
  if ((al_truthy(isEff) && pairp(tail(b1)))) {
    return tail(b1);
  } else {
    return b1;
  }
}

/** Push all elements of a list onto worklist `stk`. */
// local
/** @param {unknown} xs @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacWarnPushList(xs, stk) {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xacWarnPushList(tail(xs), cons(head(xs), stk));
  }
}

/** Push all elements of vector `v` from `i` to `n` onto worklist `stk`. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacWarnPushVec(v, i, n, stk) {
  if ((i >= n)) {
    return stk;
  } else {
    return xacWarnPushVec(v, al_wrap((i + 1n)), n, cons(al_at(v, i), stk));
  }
}

/**
 * Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus `alias/` prefixes.
 * Index of the last `/` byte in `s`, or -1 when absent.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} last @returns {bigint} */
function xacWarnLastSlash(s, i, n, last) {
  if ((i >= n)) {
    return last;
  } else {
    return xacWarnLastSlash(s, al_wrap((i + 1n)), n, ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus module qualifiers. */
// local
/** @param {readonly unknown[]} stk @param {XacStrSet} acc @returns {XacStrSet} */
function xacWarnCollectSymsStk(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if ((symbolp(x) && (!(x === null)))) {
      const s = stringDowncase(al_str(x));
      const sl = xacWarnLastSlash(s, 0n, al_len(s), -1n);
      const a1 = mapPut(acc, s, true);
      const a2 = ((sl > 0n) ? mapPut(a1, ("@pfx:" + al_sub(s, 0n, al_wrap((sl + 1n)))), true) : a1);
      return xacWarnCollectSymsStk(rest, a2);
    } else if (pairp(x)) {
      return xacWarnCollectSymsStk(cons(head(x), cons(tail(x), rest)), acc);
    } else if (vecp(x)) {
      return xacWarnCollectSymsStk(xacWarnPushVec(x, 0n, al_len(x), rest), acc);
    } else {
      return xacWarnCollectSymsStk(rest, acc);
    }
  }
}

/** Increment counts in `cnts` for every key in `ks`. */
// local
/** @param {XacStrList} ks @param {XacStrIntMap} cnts @returns {XacStrIntMap} */
function xacWarnBumpCounts(ks, cnts) {
  if ((ks === null)) {
    return cnts;
  } else {
    const k = head(ks);
    return xacWarnBumpCounts(tail(ks), mapPut(cnts, k, al_wrap((al_map_get_or(cnts, k, 0n) + 1n))));
  }
}

/** Flatten top-level forms (unpacking `(module M ...)` bodies) while collecting `(export ...)` symbols. */
// local
/** @param {unknown} forms @param {readonly unknown[]} acc @param {XacStrSet} exps @returns {[readonly unknown[], XacStrSet]} */
function xacWarnFlattenTop(forms, acc, exps) {
  if ((!pairp(forms))) {
    return cons(reverse(acc), exps);
  } else {
    const f = head(forms);
    const h = xacWarnHead(f);
    if ((al_equal(h, "module") && pairp(tail(f)) && pairp(tail(tail(f))))) {
      return xacWarnFlattenTop(append(tail(tail(f)), tail(forms)), acc, exps);
    } else if (al_equal(h, "export")) {
      return xacWarnFlattenTop(tail(forms), cons(f, acc), xacWarnCollectSymsStk(tail(f), exps));
    } else {
      return xacWarnFlattenTop(tail(forms), cons(f, acc), exps);
    }
  }
}

/** Build per-form symbol presence counts across all non-import top-level forms so imports never self-count. */
// local
/** @param {readonly unknown[]} forms @param {XacStrIntMap} cnts @returns {XacStrIntMap} */
function xacWarnCountForms(forms, cnts) {
  if ((forms === null)) {
    return cnts;
  } else if (al_equal(xacWarnHead(head(forms)), "import")) {
    return xacWarnCountForms(tail(forms), cnts);
  } else {
    const fset = xacWarnCollectSymsStk([head(forms)], new Map());
    return xacWarnCountForms(tail(forms), xacWarnBumpCounts(mapKeys(fset), cnts));
  }
}

/** True when any symbol in `:only` list `xs` appears in at least one non-import top-level form. */
// local
/** @param {unknown} xs @param {XacStrIntMap} cnts @returns {boolean} */
function xacWarnAnyOnlyUsedP(xs, cnts) {
  if ((!pairp(xs))) {
    return null;
  } else {
    const nm = xacWarnSymStr(head(xs));
    if (((al_len(nm) > 0n) && (al_map_get_or(cnts, nm, 0n) > 0n))) {
      return true;
    } else {
      return xacWarnAnyOnlyUsedP(tail(xs), cnts);
    }
  }
}

/** Inspect one `(import ...)` form and return a warning tuple `(vec "unused" sym msg "" 'import)` or nil. */
// local
/** @param {unknown} f @param {XacStrIntMap} cnts @param {XacStrSet} exps @returns {unknown} */
function xacWarnCheckImport(f, cnts, exps) {
  if ((!(pairp(tail(f)) && pairp(tail(tail(f)))))) {
    return null;
  } else {
    const modNm = xacWarnSymStr(nth(1n, f));
    const kw = xacWarnSymStr(nth(2n, f));
    const arg = (pairp(tail(tail(tail(f)))) ? nth(3n, f) : null);
    if (al_equal(kw, ":as")) {
      const al = xacWarnSymStr(arg);
      if (((!al_truthy(xacWarnIgnoredP(al))) &&
        (al_map_get_or(cnts, ("@pfx:" + al + "/"), 0n) === 0n) &&
        (!exps.has(al)))) {
        return ["unused", modNm, ("unused import '" + modNm + "' (alias '" + al + "')"), "", sym("import")];
      } else {
        return null;
      }
    } else if ((al_equal(kw, ":only") && pairp(arg))) {
      if (((!(al_truthy(xacWarnAnyOnlyUsedP(arg, cnts)))) &&
        (al_map_get_or(cnts, ("@pfx:" + modNm + "/"), 0n) === 0n))) {
        return ["unused", modNm, ("unused import '" + modNm + "'"), "", sym("import")];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Check top-level private `def-`/`defun-local` definitions and explicit imports for unused items. */
// local
/** @param {readonly unknown[]} forms @param {XacStrIntMap} cnts @param {XacStrSet} exps @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWarnTopUnused(forms, cnts, exps, acc) {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const h = xacWarnHead(f);
    if (((al_equal(h, "def-") || al_equal(h, "defun-local")) && pairp(tail(f)))) {
      const nm = xacWarnDefName(nth(1n, f));
      if (((!al_truthy(xacWarnIgnoredP(nm))) &&
        (!(al_equal(nm, "main"))) &&
        (!(al_equal(nm, "xa-cli-main"))) &&
        (!exps.has(nm)) &&
        (al_map_get_or(cnts, nm, 0n) <= 1n))) {
        return xacWarnTopUnused(tail(forms), cnts, exps, cons(["unused", nm, ("unused private function '" + nm + "'"), "", sym("def")], acc));
      } else {
        return xacWarnTopUnused(tail(forms), cnts, exps, acc);
      }
    } else if (al_equal(h, "import")) {
      const w = xacWarnCheckImport(f, cnts, exps);
      return xacWarnTopUnused(tail(forms), cnts, exps, (al_truthy(w) ? cons(w, acc) : acc));
    } else {
      return xacWarnTopUnused(tail(forms), cnts, exps, acc);
    }
  }
}

/** Collect bare nullary constructor names from `(data TypeName Ctor1 (Ctor2 ...) ...)` clauses into `acc`. */
// local
/** @param {unknown} cs @param {XacStrSet} acc @returns {XacStrSet} */
function xacWarnAddDataCtors(cs, acc) {
  if ((!pairp(cs))) {
    return acc;
  } else {
    const c = head(cs);
    return xacWarnAddDataCtors(tail(cs), ((symbolp(c) && (!(c === null))) ? mapPut(acc, stringDowncase(al_str(c)), true) : acc));
  }
}

/** Collect all nullary `(data ...)` constructor names declared in `forms` into a lowercase name set. */
// local
/** @param {readonly unknown[]} forms @param {XacStrSet} acc @returns {XacStrSet} */
function xacWarnCollectCtors(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const h = xacWarnHead(f);
    if ((al_equal(h, "data") && pairp(tail(f)) && pairp(tail(tail(f))))) {
      return xacWarnCollectCtors(tail(forms), xacWarnAddDataCtors(tail(tail(f)), acc));
    } else {
      return xacWarnCollectCtors(tail(forms), acc);
    }
  }
}

/** True when symbol `p` in a `match` pattern binds a local variable (not wildcard, bool, keyword, qualified, or nullary ctor). */
// local
/** @param {unknown} p @param {XacStrSet} ctors @returns {boolean} */
function xacWarnPatVarP(p, ctors) {
  if ((!(symbolp(p) && (!(p === null))))) {
    return null;
  } else {
    const raw = al_str(p);
    if ((al_len(raw) === 0n)) {
      return null;
    } else {
      const c0 = al_at(raw, 0n);
      const low = stringDowncase(raw);
      return (
        al_bool((!(c0 === 58n))) &&
        (
          al_bool((stringFind(raw, "/", 0n) < 0n)) &&
          (
            al_bool((!ctors.has(low))) &&
            (
              al_bool((!(al_equal(low, "_")))) &&
              (
                al_bool((!(al_equal(low, "t")))) &&
                (
                  al_bool((!(al_equal(low, "nil")))) &&
                  (al_bool((!(al_equal(low, "else")))) && al_bool((!(al_equal(low, "&rest")))))
                )
              )
            )
          )
        )
      );
    }
  }
}

/** Extract binders and sub-patterns from `(record ...)` field specs, ignoring `:opt` default expressions. */
// local
/** @param {unknown} fs @param {readonly unknown[]} stk @param {XacStrSet} env @returns {[readonly unknown[], XacStrSet]} */
function xacWarnBindRecFields(fs, stk, env) {
  if ((!pairp(fs))) {
    return cons(stk, env);
  } else {
    const f = head(fs);
    if ((!pairp(f))) {
      return xacWarnBindRecFields(tail(fs), stk, env);
    } else {
      const ks = xacWarnSymStr(head(f));
      const r = tail(f);
      if ((r === null)) {
        const e1 = (
          ((al_len(ks) > 1n) && (al_at(ks, 0n) === 58n))
            ? mapPut(env, al_sub(ks, 1n, al_len(ks)), true)
            : env
        );
        return xacWarnBindRecFields(tail(fs), stk, e1);
      } else if ((al_equal(xacWarnSymStr(head(r)), ":opt") && pairp(tail(r)))) {
        return xacWarnBindRecFields(tail(fs), cons(nth(1n, r), stk), env);
      } else {
        return xacWarnBindRecFields(tail(fs), cons(head(r), stk), env);
      }
    }
  }
}

/** Collect `:opt` default expressions and nested sub-patterns from `(record ...)` field specs. */
// local
/** @param {unknown} fs @param {readonly unknown[]} stk @param {readonly unknown[]} acc @returns {[readonly unknown[], readonly unknown[]]} */
function xacWarnRecDflts(fs, stk, acc) {
  if ((!pairp(fs))) {
    return cons(stk, acc);
  } else {
    const f = head(fs);
    if ((pairp(f) && pairp(tail(f)))) {
      const r = tail(f);
      if ((al_equal(xacWarnSymStr(head(r)), ":opt") && pairp(tail(r)))) {
        const acc1 = (pairp(tail(tail(r))) ? cons(nth(2n, r), acc) : acc);
        return xacWarnRecDflts(tail(fs), cons(nth(1n, r), stk), acc1);
      } else {
        return xacWarnRecDflts(tail(fs), cons(head(r), stk), acc);
      }
    } else {
      return xacWarnRecDflts(tail(fs), stk, acc);
    }
  }
}

/** Collect all `:opt` default expressions embedded in `(record ...)` patterns so free-var and shadow walks visit them. */
// local
/** @param {readonly unknown[]} stk @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xacWarnCollectPatDflts(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const p = head(stk);
    const rest = tail(stk);
    if ((!pairp(p))) {
      return xacWarnCollectPatDflts(rest, acc);
    } else {
      const h = xacWarnSymStr(head(p));
      if ((al_equal(h, "quote") || al_equal(h, "quasiquote"))) {
        return xacWarnCollectPatDflts(rest, acc);
      } else if (al_equal(h, ":")) {
        return xacWarnCollectPatDflts((pairp(tail(p)) ? cons(nth(1n, p), rest) : rest), acc);
      } else if (al_equal(h, "record")) {
        const r = xacWarnRecDflts(tail(p), rest, acc);
        return xacWarnCollectPatDflts(head(r), tail(r));
      } else {
        return xacWarnCollectPatDflts(xacWarnPushList(tail(p), rest), acc);
      }
    }
  }
}

/** Bind pattern variables from a `match` pattern into `env`. */
// local
/** @param {readonly unknown[]} stk @param {XacStrSet} ctors @param {XacStrSet} env @returns {XacStrSet} */
function xacWarnBindPatStk(stk, ctors, env) {
  if ((stk === null)) {
    return env;
  } else {
    const p = head(stk);
    const rest = tail(stk);
    if (al_truthy(xacWarnPatVarP(p, ctors))) {
      return xacWarnBindPatStk(rest, ctors, mapPut(env, stringDowncase(al_str(p)), true));
    } else if (pairp(p)) {
      const h = xacWarnSymStr(head(p));
      if ((al_equal(h, "quote") || al_equal(h, "quasiquote"))) {
        return xacWarnBindPatStk(rest, ctors, env);
      } else if (al_equal(h, ":")) {
        return xacWarnBindPatStk((pairp(tail(p)) ? cons(nth(1n, p), rest) : rest), ctors, env);
      } else if (al_equal(h, "record")) {
        const r = xacWarnBindRecFields(tail(p), rest, env);
        return xacWarnBindPatStk(head(r), ctors, tail(r));
      } else {
        return xacWarnBindPatStk(xacWarnPushList(tail(p), rest), ctors, env);
      }
    } else {
      return xacWarnBindPatStk(rest, ctors, env);
    }
  }
}

/** True when `target` is bound by any pair in `bnds` (let binding list). */
// local
/** @param {unknown} bnds @param {string} target @returns {boolean} */
function xacWarnBndsBindP(bnds, target) {
  if ((!pairp(bnds))) {
    return null;
  } else {
    const b = head(bnds);
    if ((pairp(b) && al_equal(xacWarnBinderName(head(b)), target))) {
      return true;
    } else {
      return xacWarnBndsBindP(tail(bnds), target);
    }
  }
}

/** Push binding init expressions of `let` onto `stk` with `qq=0`. */
// local
/** @param {unknown} bnds @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacWarnPushLetInits(bnds, stk) {
  if ((!pairp(bnds))) {
    return stk;
  } else {
    const b = head(bnds);
    return xacWarnPushLetInits(tail(bnds), ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), 0n), stk) : stk));
  }
}

/** Push `let*` init expressions (and `body` if `target` is never rebound) onto `stk` until `target` is shadowed. */
// local
/** @param {unknown} bnds @param {unknown} body @param {string} target @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacWarnPushLetstarFree(bnds, body, target, stk) {
  if ((!pairp(bnds))) {
    return xacWarnPushQlist(body, 0n, stk);
  } else {
    const b = head(bnds);
    const s1 = ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), 0n), stk) : stk);
    if ((pairp(b) && al_equal(xacWarnBinderName(head(b)), target))) {
      return s1;
    } else {
      return xacWarnPushLetstarFree(tail(bnds), body, target, s1);
    }
  }
}

/** Push list elements paired with quasiquote depth `qq` onto `stk`. */
// local
/** @param {unknown} xs @param {bigint} qq @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacWarnPushQlist(xs, qq, stk) {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xacWarnPushQlist(tail(xs), qq, cons(cons(head(xs), qq), stk));
  }
}

/** Push `case` clause body expressions onto `stk`, skipping quoted key datums. */
// local
/** @param {unknown} cls @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacWarnPushCaseFree(cls, stk) {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    return xacWarnPushCaseFree(tail(cls), ((pairp(cl) && pairp(tail(cl))) ? xacWarnPushQlist(tail(cl), 0n, stk) : stk));
  }
}

/** Push `match` record-pattern defaults and non-shadowed clause bodies onto `stk`. */
// local
/** @param {unknown} cls @param {string} target @param {XacStrSet} ctors @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacWarnPushMatchFree(cls, target, ctors, stk) {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const dflts = xacWarnCollectPatDflts([head(cl)], null);
      const s1 = xacWarnPushQlist(dflts, 0n, stk);
      const s2 = (
        (!((xacWarnBindPatStk([head(cl)], ctors, new Map())).has(target)))
          ? xacWarnPushQlist(tail(cl), 0n, s1)
          : s1
      );
      return xacWarnPushMatchFree(tail(cls), target, ctors, s2);
    } else {
      return xacWarnPushMatchFree(tail(cls), target, ctors, stk);
    }
  }
}

/** Collect all locally defined `defmacro` names in `forms` into a lowercase name set. */
// local
/** @param {readonly unknown[]} forms @param {XacStrSet} acc @returns {XacStrSet} */
function xacWarnCollectLocalMacros(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const h = xacWarnHead(f);
    if ((al_equal(h, "defmacro") && pairp(tail(f)))) {
      const nm = xacWarnDefName(nth(1n, f));
      return xacWarnCollectLocalMacros(tail(forms), (al_equal(nm, "") ? acc : mapPut(acc, nm, true)));
    } else {
      return xacWarnCollectLocalMacros(tail(forms), acc);
    }
  }
}

/** Explicit-stack lexical free-variable check: true when `target` appears free in `stk` (or a local macro call could capture it). */
// local
/** @param {string} target @param {[XacStrSet, XacStrSet]} ctx @param {readonly unknown[]} stk @returns {boolean} */
function xacWarnFreeStk(target, ctx, stk) {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const ex = head(it);
    const qq = tail(it);
    const rest = tail(stk);
    if ((symbolp(ex) && (!(ex === null)))) {
      if (((qq === 0n) && al_equal(stringDowncase(al_str(ex)), target))) {
        return true;
      } else {
        return xacWarnFreeStk(target, ctx, rest);
      }
    } else if ((!pairp(ex))) {
      return xacWarnFreeStk(target, ctx, rest);
    } else {
      const h = xacWarnSymStr(head(ex));
      const args = tail(ex);
      if (((qq === 0n) && al_equal(h, "quote"))) {
        return xacWarnFreeStk(target, ctx, rest);
      } else if (al_equal(h, "quasiquote")) {
        return xacWarnFreeStk(target, ctx, xacWarnPushQlist(args, al_wrap((qq + 1n)), rest));
      } else if ((al_equal(h, "unquote") || al_equal(h, "unquote-splicing"))) {
        if ((qq > 0n)) {
          return xacWarnFreeStk(target, ctx, xacWarnPushQlist(args, al_wrap((qq - 1n)), rest));
        } else {
          return xacWarnFreeStk(target, ctx, rest);
        }
      } else if ((qq > 0n)) {
        return xacWarnFreeStk(target, ctx, cons(cons(head(ex), qq), cons(cons(tail(ex), qq), rest)));
      } else if (ctx[0].has(h)) {
        return true;
      } else if (((al_equal(h, "let") || al_equal(h, "par-let")) && pairp(args))) {
        const named = (
          al_equal(h, "let") &&
          (symbolp(head(args)) && (al_bool((!(head(args) === null))) && pairp(tail(args))))
        );
        const lname = (al_truthy(named) ? xacWarnSymStr(head(args)) : "");
        const bnds = (al_truthy(named) ? nth(1n, args) : head(args));
        const body = (al_truthy(named) ? tail(tail(args)) : tail(args));
        const s1 = xacWarnPushLetInits(bnds, rest);
        const s2 = (
          (al_equal(lname, target) || al_truthy(xacWarnBndsBindP(bnds, target)))
            ? s1
            : xacWarnPushQlist(body, 0n, s1)
        );
        return xacWarnFreeStk(target, ctx, s2);
      } else if ((al_equal(h, "let*") && pairp(args))) {
        return xacWarnFreeStk(target, ctx, xacWarnPushLetstarFree(head(args), tail(args), target, rest));
      } else if ((al_equal(h, "lambda") && pairp(args))) {
        if ((xacWarnBindParams(head(args), new Map())).has(target)) {
          return xacWarnFreeStk(target, ctx, rest);
        } else {
          return xacWarnFreeStk(target, ctx, xacWarnPushQlist(xacWarnSkipRet(tail(args)), 0n, rest));
        }
      } else if (((al_equal(h, "bind") || al_equal(h, "mv-let")) && pairp(args) && pairp(tail(args)))) {
        const s1 = cons(cons(nth(1n, args), 0n), rest);
        const s2 = (
          (xacWarnBindParams(head(args), new Map())).has(target)
            ? s1
            : xacWarnPushQlist(tail(tail(args)), 0n, s1)
        );
        return xacWarnFreeStk(target, ctx, s2);
      } else if ((al_equal(h, "case") && pairp(args))) {
        return xacWarnFreeStk(target, ctx, cons(cons(head(args), 0n), xacWarnPushCaseFree(tail(args), rest)));
      } else if (((al_equal(h, "match") || al_equal(h, "recv-match-timeout")) && pairp(args))) {
        return xacWarnFreeStk(target, ctx, cons(cons(head(args), 0n), xacWarnPushMatchFree(tail(args), target, ctx[1], rest)));
      } else if (al_equal(h, "recv-match")) {
        return xacWarnFreeStk(target, ctx, xacWarnPushMatchFree(args, target, ctx[1], rest));
      } else {
        return xacWarnFreeStk(target, ctx, xacWarnPushQlist(ex, 0n, rest));
      }
    }
  }
}

/** Push `(vec expr env qq lenv)` frames for a list of expressions onto `stk`. */
// local
/** @param {unknown} xs @param {XacStrSet} env @param {bigint} qq @param {XacStrSet} lenv @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWarnPushFrames(xs, env, qq, lenv, stk) {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xacWarnPushFrames(tail(xs), env, qq, lenv, cons([head(xs), env, qq, lenv], stk));
  }
}

/** Check all bindings of one `let`/`par-let` form for unused/shadow warnings and return `(vec body-env new-stk new-warns)`. */
// local
/** @param {unknown} bnds @param {unknown} body @param {XacStrSet} env @param {XacStrSet} benv @param {XacStrSet} lenv @param {XacStrSet} blenv @param {bigint} mask @param {[XacStrSet, XacStrSet]} ctx @param {string} fn @param {string} lbl @param {readonly (readonly unknown[])[]} stk @param {readonly (readonly unknown[])[]} warns @returns {readonly unknown[]} */
function xacWarnCheckLet(bnds, body, env, benv, lenv, blenv, mask, ctx, fn, lbl, stk, warns) {
  if ((!pairp(bnds))) {
    return [benv, xacWarnPushFrames(body, benv, 0n, blenv, stk), warns];
  } else {
    const b = head(bnds);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xacWarnCheckLet(tail(bnds), body, env, benv, lenv, blenv, mask, ctx, fn, lbl, stk, warns);
    } else {
      const nm = xacWarnBinderName(head(b));
      const ign = xacWarnIgnoredP(nm);
      const stag = (lenv.has(nm) ? sym("shadow-local") : sym("shadow-param"));
      const w1 = (
        ((!al_truthy(ign)) && (!((mask & 2n) === 0n)) && env.has(nm))
          ? cons(["shadow", nm, ("variable '" + nm + "' shadows outer binding"), fn, stag], warns)
          : warns
      );
      const w2 = (
        ((!al_truthy(ign)) &&
          (!((mask & 1n) === 0n)) &&
          (!(al_truthy(xacWarnFreeStk(nm, ctx, xacWarnPushQlist(body, 0n, null))))))
          ? cons(["unused", nm, ("unused variable '" + nm + "' in " + lbl), fn, sym("unused")], w1)
          : w1
      );
      const benv2 = (al_equal(nm, "") ? benv : mapPut(benv, nm, true));
      const blenv2 = (al_equal(nm, "") ? blenv : mapPut(blenv, nm, true));
      return xacWarnCheckLet(tail(bnds), body, env, benv2, lenv, blenv2, mask, ctx, fn, lbl, cons([nth(1n, b), env, 0n, lenv], stk), w2);
    }
  }
}

/** Check all bindings of one `let*` form sequentially for unused/shadow warnings and return `(vec new-stk new-warns)`. */
// local
/** @param {unknown} bnds @param {unknown} body @param {XacStrSet} env @param {XacStrSet} lenv @param {bigint} mask @param {[XacStrSet, XacStrSet]} ctx @param {string} fn @param {readonly (readonly unknown[])[]} stk @param {readonly (readonly unknown[])[]} warns @returns {readonly unknown[]} */
function xacWarnCheckLetstar(bnds, body, env, lenv, mask, ctx, fn, stk, warns) {
  if ((!pairp(bnds))) {
    return [xacWarnPushFrames(body, env, 0n, lenv, stk), warns];
  } else {
    const b = head(bnds);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xacWarnCheckLetstar(tail(bnds), body, env, lenv, mask, ctx, fn, stk, warns);
    } else {
      const nm = xacWarnBinderName(head(b));
      const ign = xacWarnIgnoredP(nm);
      const stag = (lenv.has(nm) ? sym("shadow-local") : sym("shadow-param"));
      const w1 = (
        ((!al_truthy(ign)) && (!((mask & 2n) === 0n)) && env.has(nm))
          ? cons(["shadow", nm, ("variable '" + nm + "' shadows outer binding"), fn, stag], warns)
          : warns
      );
      const w2 = (
        ((!al_truthy(ign)) &&
          (!((mask & 1n) === 0n)) &&
          (!(al_truthy(xacWarnFreeStk(nm, ctx, xacWarnPushLetstarFree(tail(bnds), body, nm, null))))))
          ? cons(["unused", nm, ("unused variable '" + nm + "' in let*"), fn, sym("unused")], w1)
          : w1
      );
      const env2 = (al_equal(nm, "") ? env : mapPut(env, nm, true));
      const lenv2 = (al_equal(nm, "") ? lenv : mapPut(lenv, nm, true));
      return xacWarnCheckLetstar(tail(bnds), body, env2, lenv2, mask, ctx, fn, cons([nth(1n, b), env, 0n, lenv], stk), w2);
    }
  }
}

/** Push `case` clause body frames onto `stk`, skipping quoted key datums. */
// local
/** @param {unknown} cls @param {XacStrSet} env @param {XacStrSet} lenv @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWarnPushCaseFrames(cls, env, lenv, stk) {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    return xacWarnPushCaseFrames(tail(cls), env, lenv, ((pairp(cl) && pairp(tail(cl))) ? xacWarnPushFrames(tail(cl), env, 0n, lenv, stk) : stk));
  }
}

/** Push `match` record-pattern defaults (in outer `env`/`lenv`) and clause bodies (with pattern vars bound) onto `stk`. */
// local
/** @param {unknown} cls @param {XacStrSet} env @param {XacStrSet} lenv @param {XacStrSet} ctors @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWarnPushMatchFrames(cls, env, lenv, ctors, stk) {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const dflts = xacWarnCollectPatDflts([head(cl)], null);
      const s1 = xacWarnPushFrames(dflts, env, 0n, lenv, stk);
      const env2 = xacWarnBindPatStk([head(cl)], ctors, env);
      const lenv2 = xacWarnBindPatStk([head(cl)], ctors, lenv);
      return xacWarnPushMatchFrames(tail(cls), env, lenv, ctors, xacWarnPushFrames(tail(cl), env2, 0n, lenv2, s1));
    } else {
      return xacWarnPushMatchFrames(tail(cls), env, lenv, ctors, stk);
    }
  }
}

/** Explicit-stack body walker collecting unused/shadow warnings for one function. */
// local
/** @param {readonly (readonly unknown[])[]} stk @param {bigint} mask @param {[XacStrSet, XacStrSet]} ctx @param {string} fn @param {readonly (readonly unknown[])[]} warns @returns {readonly (readonly unknown[])[]} */
function xacWarnWalkFn(stk, mask, ctx, fn, warns) {
  if ((stk === null)) {
    return warns;
  } else {
    const fr = head(stk);
    const ex = al_at(fr, 0n);
    const env = al_at(fr, 1n);
    const qq = al_at(fr, 2n);
    const lenv = al_at(fr, 3n);
    const rest = tail(stk);
    if ((!pairp(ex))) {
      return xacWarnWalkFn(rest, mask, ctx, fn, warns);
    } else {
      const h = xacWarnSymStr(head(ex));
      const args = tail(ex);
      if (((qq === 0n) && al_equal(h, "quote"))) {
        return xacWarnWalkFn(rest, mask, ctx, fn, warns);
      } else if (al_equal(h, "quasiquote")) {
        return xacWarnWalkFn(xacWarnPushFrames(args, env, al_wrap((qq + 1n)), lenv, rest), mask, ctx, fn, warns);
      } else if ((al_equal(h, "unquote") || al_equal(h, "unquote-splicing"))) {
        if ((qq > 0n)) {
          return xacWarnWalkFn(xacWarnPushFrames(args, env, al_wrap((qq - 1n)), lenv, rest), mask, ctx, fn, warns);
        } else {
          return xacWarnWalkFn(rest, mask, ctx, fn, warns);
        }
      } else if ((qq > 0n)) {
        return xacWarnWalkFn(cons([head(ex), env, qq, lenv], cons([tail(ex), env, qq, lenv], rest)), mask, ctx, fn, warns);
      } else if (((al_equal(h, "let") || al_equal(h, "par-let")) && pairp(args))) {
        const named = (
          al_equal(h, "let") &&
          (symbolp(head(args)) && (al_bool((!(head(args) === null))) && pairp(tail(args))))
        );
        const lname = (al_truthy(named) ? xacWarnSymStr(head(args)) : "");
        const bnds = (al_truthy(named) ? nth(1n, args) : head(args));
        const body = (al_truthy(named) ? tail(tail(args)) : tail(args));
        const benv0 = (al_equal(lname, "") ? env : mapPut(env, lname, true));
        const blenv0 = (al_equal(lname, "") ? lenv : mapPut(lenv, lname, true));
        const r = xacWarnCheckLet(bnds, body, env, benv0, lenv, blenv0, mask, ctx, fn, h, rest, warns);
        return xacWarnWalkFn(al_at(r, 1n), mask, ctx, fn, al_at(r, 2n));
      } else if ((al_equal(h, "let*") && pairp(args))) {
        const r = xacWarnCheckLetstar(head(args), tail(args), env, lenv, mask, ctx, fn, rest, warns);
        return xacWarnWalkFn(al_at(r, 0n), mask, ctx, fn, al_at(r, 1n));
      } else if ((al_equal(h, "lambda") && pairp(args))) {
        const env2 = xacWarnBindParams(head(args), env);
        const lenv2 = xacWarnBindParams(head(args), lenv);
        return xacWarnWalkFn(xacWarnPushFrames(xacWarnSkipRet(tail(args)), env2, 0n, lenv2, rest), mask, ctx, fn, warns);
      } else if (((al_equal(h, "bind") || al_equal(h, "mv-let")) && pairp(args) && pairp(tail(args)))) {
        const env2 = xacWarnBindParams(head(args), env);
        const lenv2 = xacWarnBindParams(head(args), lenv);
        return xacWarnWalkFn(cons([nth(1n, args), env, 0n, lenv], xacWarnPushFrames(tail(tail(args)), env2, 0n, lenv2, rest)), mask, ctx, fn, warns);
      } else if ((al_equal(h, "case") && pairp(args))) {
        return xacWarnWalkFn(cons([head(args), env, 0n, lenv], xacWarnPushCaseFrames(tail(args), env, lenv, rest)), mask, ctx, fn, warns);
      } else if (((al_equal(h, "match") || al_equal(h, "recv-match-timeout")) && pairp(args))) {
        return xacWarnWalkFn(cons([head(args), env, 0n, lenv], xacWarnPushMatchFrames(tail(args), env, lenv, ctx[1], rest)), mask, ctx, fn, warns);
      } else if (al_equal(h, "recv-match")) {
        return xacWarnWalkFn(xacWarnPushMatchFrames(args, env, lenv, ctx[1], rest), mask, ctx, fn, warns);
      } else {
        return xacWarnWalkFn(xacWarnPushFrames(ex, env, 0n, lenv, rest), mask, ctx, fn, warns);
      }
    }
  }
}

/** Walk all function definitions (including `(impl ...)` bodies) to collect local unused/shadow warnings. */
// local
/** @param {readonly unknown[]} forms @param {bigint} mask @param {[XacStrSet, XacStrSet]} ctx @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWarnWalkDefs(forms, mask, ctx, acc) {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const h = xacWarnHead(f);
    if (((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local") ||
        al_equal(h, "defmacro")) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      const fn = xacWarnDefName(nth(1n, f));
      const env0 = xacWarnBindParams(nth(2n, f), new Map());
      const body = xacWarnSkipRetEff(tail(tail(tail(f))));
      const ws = xacWarnWalkFn(xacWarnPushFrames(body, env0, 0n, new Map(), null), mask, ctx, fn, acc);
      return xacWarnWalkDefs(tail(forms), mask, ctx, ws);
    } else if ((al_equal(h, "impl") && pairp(tail(f)) && pairp(tail(tail(f))))) {
      return xacWarnWalkDefs(append(tail(tail(f)), tail(forms)), mask, ctx, acc);
    } else {
      return xacWarnWalkDefs(tail(forms), mask, ctx, acc);
    }
  }
}

/** True for ASCII bytes that belong to a bare Lisp symbol token. */
// local
/** @param {bigint} c @returns {boolean} */
function xacWarnSymChP(c) {
  return (
    al_bool((c > 32n)) &&
    (
      al_bool((c < 127n)) &&
      (
        al_bool((!(c === 40n))) &&
        (
          al_bool((!(c === 41n))) &&
          (
            al_bool((!(c === 91n))) &&
            (
              al_bool((!(c === 93n))) &&
              (
                al_bool((!(c === 34n))) &&
                (
                  al_bool((!(c === 39n))) &&
                  (
                    al_bool((!(c === 59n))) &&
                    (al_bool((!(c === 44n))) && (al_bool((!(c === 96n))) && al_bool((!(c === 124n)))))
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

/** Skip a double-quoted string literal starting at `i`, returning `(vec next-i next-ln next-ls)`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @returns {readonly unknown[]} */
function xacWarnSkipStr(s, i, n, ln, ls) {
  if ((i >= n)) {
    return [i, ln, ls];
  } else if ((al_at(s, i) === 92n)) {
    if (((al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 10n))) {
      return xacWarnSkipStr(s, al_wrap((i + 2n)), n, al_wrap((ln + 1n)), al_wrap((i + 2n)));
    } else {
      return xacWarnSkipStr(s, al_wrap((i + 2n)), n, ln, ls);
    }
  } else if ((al_at(s, i) === 34n)) {
    return [al_wrap((i + 1n)), ln, ls];
  } else if ((al_at(s, i) === 10n)) {
    return xacWarnSkipStr(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)));
  } else {
    return xacWarnSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
  }
}

/** Scan a `|...|` escaped symbol starting right after the opening `|`, returning `(vec next-i next-ln next-ls content)`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @param {XacStrList} acc @returns {readonly unknown[]} */
function xacWarnReadPipeSym(s, i, n, ln, ls, acc) {
  if ((i >= n)) {
    return [i, ln, ls, bytesConcat(reverse(acc))];
  } else {
    const c = al_at(s, i);
    if (((c === 92n) && (al_wrap((i + 1n)) < n))) {
      const nc = al_at(s, al_wrap((i + 1n)));
      const nln = ((nc === 10n) ? al_wrap((ln + 1n)) : ln);
      const nls = ((nc === 10n) ? al_wrap((i + 2n)) : ls);
      return xacWarnReadPipeSym(s, al_wrap((i + 2n)), n, nln, nls, cons(bytesByte(nc), acc));
    } else if ((c === 124n)) {
      return [al_wrap((i + 1n)), ln, ls, bytesConcat(reverse(acc))];
    } else if ((c === 10n)) {
      return xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)), cons("\n", acc));
    } else {
      return xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, ln, ls, cons(bytesByte(c), acc));
    }
  }
}

/** Advance to the end of a bare symbol token starting at `i`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacWarnSymEnd(s, i, n) {
  if (((i < n) && al_truthy(xacWarnSymChP(al_at(s, i))))) {
    return xacWarnSymEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Skip ASCII whitespace and `;` line comments from `i`, returning `(vec next-i next-ln next-ls)`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @returns {readonly unknown[]} */
function xacWarnSkipWs(s, i, n, ln, ls) {
  if ((i >= n)) {
    return [i, ln, ls];
  } else {
    const c = al_at(s, i);
    if ((c === 10n)) {
      return xacWarnSkipWs(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)));
    } else if ((c <= 32n)) {
      return xacWarnSkipWs(s, al_wrap((i + 1n)), n, ln, ls);
    } else if ((c === 59n)) {
      const nl = stringFind(s, "\n", i);
      if ((nl < 0n)) {
        return [n, ln, ls];
      } else {
        return xacWarnSkipWs(s, al_wrap((nl + 1n)), n, al_wrap((ln + 1n)), al_wrap((nl + 1n)));
      }
    } else {
      return [i, ln, ls];
    }
  }
}

/** Read one bare or `|...|` symbol at `i`, returning `(vec low start-i ln col end-i end-ln end-ls)` or nil. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @returns {unknown} */
function xacWarnReadSym(s, i, n, ln, ls) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if ((c === 124n)) {
      const r = xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, ln, ls, null);
      return [
        stringDowncase(al_at(r, 3n)),
        i,
        ln,
        al_wrap((al_wrap((i - ls)) + 1n)),
        al_at(r, 0n),
        al_at(r, 1n),
        al_at(r, 2n)
      ];
    } else if (al_truthy(xacWarnSymChP(c))) {
      const e = xacWarnSymEnd(s, i, n);
      return [stringDowncase(al_sub(s, i, e)), i, ln, al_wrap((al_wrap((i - ls)) + 1n)), e, ln, ls];
    } else {
      return null;
    }
  }
}

/** Skip one balanced S-expression starting at `i` (call with `depth=0`), returning `(vec next-i next-ln next-ls)`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @param {bigint} depth @returns {readonly unknown[]} */
function xacWarnSkipSexp(s, i, n, ln, ls, depth) {
  if ((i >= n)) {
    return [i, ln, ls];
  } else {
    const c = al_at(s, i);
    if ((depth === 0n)) {
      if (((c === 40n) || (c === 91n))) {
        return xacWarnSkipSexp(s, al_wrap((i + 1n)), n, ln, ls, 1n);
      } else if ((c === 34n)) {
        return xacWarnSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
      } else if ((c === 124n)) {
        const r = xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, ln, ls, null);
        return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n)];
      } else if (al_truthy(xacWarnSymChP(c))) {
        return [xacWarnSymEnd(s, i, n), ln, ls];
      } else {
        return [al_wrap((i + 1n)), ln, ls];
      }
    } else if ((c === 10n)) {
      return xacWarnSkipSexp(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)), depth);
    } else if ((c === 59n)) {
      const nl = stringFind(s, "\n", i);
      if ((nl < 0n)) {
        return [n, ln, ls];
      } else {
        return xacWarnSkipSexp(s, al_wrap((nl + 1n)), n, al_wrap((ln + 1n)), al_wrap((nl + 1n)), depth);
      }
    } else if ((c === 34n)) {
      const r = xacWarnSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
      return xacWarnSkipSexp(s, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n), depth);
    } else if ((c === 124n)) {
      const r = xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, ln, ls, null);
      return xacWarnSkipSexp(s, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n), depth);
    } else if (((c === 40n) || (c === 91n))) {
      return xacWarnSkipSexp(s, al_wrap((i + 1n)), n, ln, ls, al_wrap((depth + 1n)));
    } else if (((c === 41n) || (c === 93n))) {
      if ((depth === 1n)) {
        return [al_wrap((i + 1n)), ln, ls];
      } else {
        return xacWarnSkipSexp(s, al_wrap((i + 1n)), n, ln, ls, al_wrap((depth - 1n)));
      }
    } else {
      return xacWarnSkipSexp(s, al_wrap((i + 1n)), n, ln, ls, depth);
    }
  }
}

/** True when `kw` introduces a top-level or impl function/macro definition. */
// local
/** @param {string} kw @returns {boolean} */
function xacWarnDefKwP(kw) {
  return (
    al_equal(kw, "def") ||
    (
      al_equal(kw, "def-") ||
      (al_equal(kw, "defun") || (al_equal(kw, "defun-local") || al_equal(kw, "defmacro")))
    )
  );
}

/** Match `(def <fn> ...)` or `(def (<fn> ...) ...)` at opening `(` offset `i`, returning header loc or body start `(vec i ln ls)`. */
// local
/** @param {string} s @param {string} fn @param {boolean} wantHdr @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @returns {unknown} */
function xacWarnMatchDefAt(s, fn, wantHdr, i, n, ln, ls) {
  const w1 = xacWarnSkipWs(s, al_wrap((i + 1n)), n, ln, ls);
  const kw = xacWarnReadSym(s, al_at(w1, 0n), n, al_at(w1, 1n), al_at(w1, 2n));
  if (((kw === null) || (!(al_truthy(xacWarnDefKwP(al_at(kw, 0n))))))) {
    return null;
  } else {
    const w2 = xacWarnSkipWs(s, al_at(kw, 4n), n, al_at(kw, 5n), al_at(kw, 6n));
    const j = al_at(w2, 0n);
    const gen = (al_bool((j < n)) && al_bool((al_at(s, j) === 40n)));
    const w3 = (al_truthy(gen) ? xacWarnSkipWs(s, al_wrap((j + 1n)), n, al_at(w2, 1n), al_at(w2, 2n)) : w2);
    const nm = xacWarnReadSym(s, al_at(w3, 0n), n, al_at(w3, 1n), al_at(w3, 2n));
    if (((nm === null) || (!(al_equal(al_at(nm, 0n), fn))))) {
      return null;
    } else if (al_truthy(wantHdr)) {
      return [al_at(nm, 1n), al_at(nm, 2n), al_at(nm, 3n)];
    } else {
      const afterHdr = (
        al_truthy(gen)
          ? xacWarnSkipSexp(s, j, n, al_at(w2, 1n), al_at(w2, 2n), 0n)
          : [al_at(nm, 4n), al_at(nm, 5n), al_at(nm, 6n)]
      );
      const wp = xacWarnSkipWs(s, al_at(afterHdr, 0n), n, al_at(afterHdr, 1n), al_at(afterHdr, 2n));
      return xacWarnSkipSexp(s, al_at(wp, 0n), n, al_at(wp, 1n), al_at(wp, 2n), 0n);
    }
  }
}

/** Scan `s` for `(def* fn ...)` (respecting strings/comments/`|...|`), returning header loc or post-params body start. */
// local
/** @param {string} s @param {string} fn @param {boolean} wantHdr @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @returns {unknown} */
function xacWarnFindDef(s, fn, wantHdr, i, n, ln, ls) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if ((c === 10n)) {
      return xacWarnFindDef(s, fn, wantHdr, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)));
    } else if ((c === 59n)) {
      const nl = stringFind(s, "\n", i);
      if ((nl < 0n)) {
        return null;
      } else {
        return xacWarnFindDef(s, fn, wantHdr, al_wrap((nl + 1n)), n, al_wrap((ln + 1n)), al_wrap((nl + 1n)));
      }
    } else if ((c === 34n)) {
      const r = xacWarnSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
      return xacWarnFindDef(s, fn, wantHdr, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n));
    } else if ((c === 124n)) {
      const r = xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, ln, ls, null);
      return xacWarnFindDef(s, fn, wantHdr, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n));
    } else if ((c === 40n)) {
      const hit = xacWarnMatchDefAt(s, fn, wantHdr, i, n, ln, ls);
      if (al_truthy(hit)) {
        return hit;
      } else {
        return xacWarnFindDef(s, fn, wantHdr, al_wrap((i + 1n)), n, ln, ls);
      }
    } else {
      return xacWarnFindDef(s, fn, wantHdr, al_wrap((i + 1n)), n, ln, ls);
    }
  }
}

/** Scan `s` for `(import mod-nm ...)`, returning `(vec start-i ln col)` of `mod-nm` or nil. */
// local
/** @param {string} s @param {string} modNm @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @returns {unknown} */
function xacWarnFindImport(s, modNm, i, n, ln, ls) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if ((c === 10n)) {
      return xacWarnFindImport(s, modNm, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)));
    } else if ((c === 59n)) {
      const nl = stringFind(s, "\n", i);
      if ((nl < 0n)) {
        return null;
      } else {
        return xacWarnFindImport(s, modNm, al_wrap((nl + 1n)), n, al_wrap((ln + 1n)), al_wrap((nl + 1n)));
      }
    } else if ((c === 34n)) {
      const r = xacWarnSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
      return xacWarnFindImport(s, modNm, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n));
    } else if ((c === 124n)) {
      const r = xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, ln, ls, null);
      return xacWarnFindImport(s, modNm, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n));
    } else if ((c === 40n)) {
      const w1 = xacWarnSkipWs(s, al_wrap((i + 1n)), n, ln, ls);
      const kw = xacWarnReadSym(s, al_at(w1, 0n), n, al_at(w1, 1n), al_at(w1, 2n));
      if ((al_truthy(kw) && al_equal(al_at(kw, 0n), "import"))) {
        const w2 = xacWarnSkipWs(s, al_at(kw, 4n), n, al_at(kw, 5n), al_at(kw, 6n));
        const nm = xacWarnReadSym(s, al_at(w2, 0n), n, al_at(w2, 1n), al_at(w2, 2n));
        if ((al_truthy(nm) && al_equal(al_at(nm, 0n), modNm))) {
          return [al_at(nm, 1n), al_at(nm, 2n), al_at(nm, 3n)];
        } else {
          return xacWarnFindImport(s, modNm, al_wrap((i + 1n)), n, ln, ls);
        }
      } else {
        return xacWarnFindImport(s, modNm, al_wrap((i + 1n)), n, ln, ls);
      }
    } else {
      return xacWarnFindImport(s, modNm, al_wrap((i + 1n)), n, ln, ls);
    }
  }
}

/** Find `(vec start-i line col end-i end-ln end-ls)` of standalone symbol `sym` (bare or `|...|`) starting at `i`. */
// local
/** @param {string} s @param {string} sym_2 @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @param {boolean} needLp @returns {unknown} */
function xacWarnFindTok(s, sym_2, i, n, ln, ls, needLp) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if ((c === 10n)) {
      return xacWarnFindTok(s, sym_2, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)), needLp);
    } else if ((c === 59n)) {
      const nl = stringFind(s, "\n", i);
      if ((nl < 0n)) {
        return null;
      } else {
        return xacWarnFindTok(s, sym_2, al_wrap((nl + 1n)), n, al_wrap((ln + 1n)), al_wrap((nl + 1n)), needLp);
      }
    } else if ((c === 34n)) {
      const r = xacWarnSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
      return xacWarnFindTok(s, sym_2, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n), needLp);
    } else if ((c === 124n)) {
      const r = xacWarnReadPipeSym(s, al_wrap((i + 1n)), n, ln, ls, null);
      const tok = stringDowncase(al_at(r, 3n));
      if ((al_equal(tok, sym_2) &&
        ((!al_truthy(needLp)) || ((i > 0n) && (al_at(s, al_wrap((i - 1n))) === 40n))))) {
        return [i, ln, al_wrap((al_wrap((i - ls)) + 1n)), al_at(r, 0n), al_at(r, 1n), al_at(r, 2n)];
      } else {
        return xacWarnFindTok(s, sym_2, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n), needLp);
      }
    } else if (al_truthy(xacWarnSymChP(c))) {
      const e = xacWarnSymEnd(s, i, n);
      const tok = stringDowncase(al_sub(s, i, e));
      if ((al_equal(tok, sym_2) &&
        ((!al_truthy(needLp)) || ((i > 0n) && (al_at(s, al_wrap((i - 1n))) === 40n))))) {
        return [i, ln, al_wrap((al_wrap((i - ls)) + 1n)), e, ln, ls];
      } else {
        return xacWarnFindTok(s, sym_2, e, n, ln, ls, needLp);
      }
    } else {
      return xacWarnFindTok(s, sym_2, al_wrap((i + 1n)), n, ln, ls, needLp);
    }
  }
}

/** Locate `(vec line col)` for a warning `(vec kind sym msg fn tag)` in source text `src`. */
// local
/** @param {string} src @param {readonly unknown[]} w @returns {readonly unknown[]} */
function xacWarnLocate(src, w) {
  const n = al_len(src);
  const sym_2 = al_at(w, 1n);
  const fn = al_at(w, 3n);
  const tag = al_at(w, 4n);
  if (al_eq(tag, sym("import"))) {
    const hit = al_or(
      xacWarnFindImport(src, sym_2, 0n, n, 1n, 0n),
      () => xacWarnFindTok(src, sym_2, 0n, n, 1n, 0n, null)
    );
    if (al_truthy(hit)) {
      return [al_at(hit, 1n), al_at(hit, 2n)];
    } else {
      return [1n, 1n];
    }
  } else if (al_eq(tag, sym("def"))) {
    const hit = al_or(
      xacWarnFindDef(src, sym_2, true, 0n, n, 1n, 0n),
      () => xacWarnFindTok(src, sym_2, 0n, n, 1n, 0n, null)
    );
    if (al_truthy(hit)) {
      return [al_at(hit, 1n), al_at(hit, 2n)];
    } else {
      return [1n, 1n];
    }
  } else {
    const bpos = ((al_len(fn) > 0n) ? xacWarnFindDef(src, fn, null, 0n, n, 1n, 0n) : null);
    const i0 = (al_truthy(bpos) ? al_at(bpos, 0n) : 0n);
    const ln0 = (al_truthy(bpos) ? al_at(bpos, 1n) : 1n);
    const ls0 = (al_truthy(bpos) ? al_at(bpos, 2n) : 0n);
    const h1 = xacWarnFindTok(src, sym_2, i0, n, ln0, ls0, al_bool((al_len(fn) > 0n)));
    const hit = (
      (al_eq(tag, sym("shadow-local")) && al_truthy(h1))
        ? al_or(
          xacWarnFindTok(src, sym_2, al_at(h1, 3n), n, al_at(h1, 4n), al_at(h1, 5n), true),
          () => h1
        )
        : (
          al_truthy(h1)
            ? h1
            : al_or(
              xacWarnFindTok(src, sym_2, i0, n, ln0, ls0, null),
              () => xacWarnFindTok(src, sym_2, 0n, n, 1n, 0n, null)
            )
        )
    );
    if (al_truthy(hit)) {
      return [al_at(hit, 1n), al_at(hit, 2n)];
    } else {
      return [1n, 1n];
    }
  }
}

/** Attach `(line, col)` spans to raw warnings, returning `(vec kind sym msg line col)` entries. */
// local
/** @param {string} src @param {readonly (readonly unknown[])[]} ws @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWarnAttachLocs(src, ws, acc) {
  if ((ws === null)) {
    return reverse(acc);
  } else {
    const w = head(ws);
    const loc = xacWarnLocate(src, w);
    return xacWarnAttachLocs(src, tail(ws), cons([al_at(w, 0n), al_at(w, 1n), al_at(w, 2n), al_at(loc, 0n), al_at(loc, 1n)], acc));
  }
}

/** Analyze entry source `src` under `warn-mask` (bit 0 = unused, bit 1 = shadow, bit 2 = unreachable) and return located warning vectors. */
/** @param {string} src @param {bigint} mask @caps !try @returns {readonly (readonly unknown[])[]} */
function xacWarnAnalyzeSrc(src, mask) {
  if ((mask === 0n)) {
    return null;
  } else {
    const baseWs = (
      ((mask & 3n) === 0n)
        ? null
        : (() => {
          const pr = xaTry(
            (() => {
              return xaStdParseLisp(src);
            })
          );
          if ((!(al_eq(al_at(pr, 0n), sym("ok"))))) {
            return null;
          } else {
            const fl = xacWarnFlattenTop(al_at(pr, 1n), null, new Map());
            const forms = head(fl);
            const exps = tail(fl);
            const macs = xacWarnCollectLocalMacros(forms, new Map());
            const ctors = xacWarnCollectCtors(forms, new Map());
            const topWs = (
              (!((mask & 1n) === 0n))
                ? xacWarnTopUnused(forms, xacWarnCountForms(forms, new Map()), exps, null)
                : null
            );
            const fnWs = xacWarnWalkDefs(forms, mask, cons(macs, ctors), null);
            return xacWarnAttachLocs(src, append(topWs, fnWs), null);
          }
        })()
    );
    const unreachWs = ((!((mask & 4n) === 0n)) ? xacWarnAnalyzeUnreachable(src) : null);
    const nonexWs = ((!((mask & 8n) === 0n)) ? xacWarnAnalyzeNonExhaustive(src) : null);
    const impanyWs = ((!((mask & 16n) === 0n)) ? xacWarnAnalyzeImplicitAny(src) : null);
    return append(baseWs, append(unreachWs, append(nonexWs, impanyWs)));
  }
}

/** Extract 1-based line `target` from `text` for warning caret rendering. */
// local
/** @param {string} text @param {bigint} i @param {bigint} n @param {bigint} cur @param {bigint} target @returns {string} */
function xacWarnLineAt(text, i, n, cur, target) {
  if ((i > n)) {
    return "";
  } else {
    const nl = stringFind(text, "\n", i);
    const end = ((nl < 0n) ? n : nl);
    if ((cur === target)) {
      const e2 = (((end > i) && (al_at(text, al_wrap((end - 1n))) === 13n)) ? al_wrap((end - 1n)) : end);
      return al_sub(text, i, e2);
    } else if ((nl < 0n)) {
      return "";
    } else {
      return xacWarnLineAt(text, al_wrap((nl + 1n)), n, al_wrap((cur + 1n)), target);
    }
  }
}

/** Repeat single-character string `ch` `n` times (clamped to 0..256). */
// local
/** @param {string} ch @param {bigint} n @param {XacStrList} acc @returns {string} */
function xacWarnRep(ch, n, acc) {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else {
    return xacWarnRep(ch, al_wrap((((n > 256n) ? 256n : n) - 1n)), cons(ch, acc));
  }
}

/** Format located warnings for stderr in rich caret format or plain single-line format. */
/** @param {string} file @param {string} src @param {readonly (readonly unknown[])[]} ws @param {boolean} plain @param {XacStrList} acc @returns {string} */
function xacWarnFormatText(file, src, ws, plain, acc) {
  if ((ws === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const w = head(ws);
    const kind = al_at(w, 0n);
    const sym_2 = al_at(w, 1n);
    const msg = al_at(w, 2n);
    const ln = al_at(w, 3n);
    const col = al_at(w, 4n);
    const lstr = al_str(ln);
    const cstr = al_str(col);
    const txt = (
      al_truthy(plain)
        ? (file + ":" + lstr + ":" + cstr + ": warning[" + kind + "]: " + msg + "\n")
        : (() => {
          const lt = xacWarnLineAt(src, 0n, al_len(src), 1n, ln);
          const c0 = ((col > 0n) ? al_wrap((col - 1n)) : 0n);
          const c1 = ((c0 > al_len(lt)) ? al_len(lt) : c0);
          const nlInSym = stringFind(sym_2, "\n", 0n);
          const w0 = ((nlInSym >= 0n) ? al_wrap((nlInSym + 1n)) : al_len(sym_2));
          const wlen = ((w0 > 0n) ? w0 : 1n);
          const avail = ((al_len(lt) > c1) ? al_wrap((al_len(lt) - c1)) : 1n);
          const w1 = ((wlen > avail) ? avail : wlen);
          const w2 = ((w1 > 64n) ? 64n : w1);
          return ("warning[" + kind + "]: " + msg + "\n" + "  --> " + file + ":" + lstr + ":" + cstr + "\n" + "  " + lstr + " | " + lt + "\n" + "  " + xacWarnRep(" ", al_len(lstr), null) + " | " + xacWarnRep(" ", c1, null) + xacWarnRep("^", w2, null) + "\n");
        })()
    );
    return xacWarnFormatText(file, src, tail(ws), plain, cons(txt, acc));
  }
}

/** Serialize located warnings as a JSON array string `[{...},...]`. */
/** @param {string} file @param {readonly (readonly unknown[])[]} ws @param {XacStrList} acc @returns {string} */
function xacWarnJsonArray(file, ws, acc) {
  if ((ws === null)) {
    return ("[" + bytesConcat(reverse(acc)) + "]");
  } else {
    const w = head(ws);
    const item = bytesConcat(
      [
        ((acc === null) ? "" : ","),
        "{\"kind\":",
        xacJsonStr(al_at(w, 0n)),
        ",\"message\":",
        xacJsonStr(al_at(w, 2n)),
        ",\"file\":",
        xacJsonStr(file),
        ",\"line\":",
        al_str(al_at(w, 3n)),
        ",\"col\":",
        al_str(al_at(w, 4n)),
        ",\"symbol\":",
        xacJsonStr(al_at(w, 1n)),
        "}"
      ]
    );
    return xacWarnJsonArray(file, tail(ws), cons(item, acc));
  }
}

