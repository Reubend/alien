// [Alien pure view (js) | 116 fns, 0 structs | 13 effectful]
// effects: sys-exec=4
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
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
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

/** Homogeneous container & callback type aliases shared across IR, AIR, and MIR verification. */
/** @typedef {readonly string[]} XaiStrList */

/** @typedef {readonly bigint[]} XaiIntList */

/** @typedef {ReadonlyMap<string, boolean>} XaiStrSet */

/** @typedef {ReadonlyMap<bigint, boolean>} XaiIntSet */

/** @typedef {ReadonlyMap<string, bigint>} XaiStrIntMap */

/** @typedef {ReadonlyMap<string, [boolean, boolean]>} XaiBlkMetaMap */

/** @typedef {ReadonlyMap<bigint, bigint>} XaiIntIntMap */

/** @typedef {ReadonlyMap<bigint, XaiIntList>} XaiIntListMap */

/** @typedef {ReadonlyMap<string, XaiIntList>} XaiJtblMap */

/** @typedef {ReadonlyMap<bigint, unknown>} XaiFpMap */

/** @typedef {ReadonlyMap<bigint, XaiIntSet>} XaiDomMap */

/** @typedef {ReadonlyMap<string, string>} XaiStrStrMap */

/** @typedef {[string, string]} XaiStrPair */

/** @typedef {readonly XaiStrPair[]} XaiStrPairList */

/** @typedef {[bigint, bigint]} XaiIntPair */

/** @typedef {readonly XaiIntPair[]} XaiIntPairList */

/** @typedef {unknown} XaiRslotsMap */

/** @typedef {ReadonlyMap<bigint, unknown>} XaiRslotsOv */

/** @typedef {readonly XaiIntPair[]} XaiBlkVec */

/** @typedef {ReadonlyMap<bigint, readonly unknown[]>} XaiInstMap */

/** @typedef {readonly unknown[]} XaiInstVec */

/** @typedef {readonly unknown[]} XaiAmirSt */

/** @typedef {ReadonlyMap<bigint, XaiAmirSt>} XaiStateMap */

/** @typedef {ReadonlyMap<string, unknown>} XaiCfgMap */

/** @typedef {ReadonlyMap<string, string>} XaiSymCache */

/** @typedef {readonly XaiStrSet[]} XaiP1State */

/** @typedef {ReadonlyMap<bigint, XaiP1State>} XaiP1StateMap */

/** @typedef {[bigint, XaiIntList]} XaiRpoFrame */

/** @typedef {[bigint, XaiAmirSt]} XaiEdge */

/** @typedef {readonly XaiEdge[]} XaiEdgeList */

/** @template A @typedef {((a0: A) => boolean)} XaiPred */

/** @typedef {((a0: unknown) => [boolean, string])} XaiNegChecker */

/** @typedef {readonly [string, unknown][]} XaiNegCaseList */

/** Inline operand extractors for short IR instruction lists (avoid out-of-line rt_b_nth calls on hot paths). */
// macro
function xavI1(x) {
  return [sym("car"), [sym("cdr"), x]];
}

/** Extract 3rd element (index 2) of a proper instruction list via inline car/cdr loads. */
// macro
function xavI2(x) {
  return [sym("car"), [sym("cdr"), [sym("cdr"), x]]];
}

/** Extract 4th element (index 3) of a proper instruction list via inline car/cdr loads. */
// macro
function xavI3(x) {
  return [sym("car"), [sym("cdr"), [sym("cdr"), [sym("cdr"), x]]]];
}

/** Extract 5th element (index 4) of a proper instruction list via inline car/cdr loads. */
// macro
function xavI4(x) {
  return [sym("car"), [sym("cdr"), [sym("cdr"), [sym("cdr"), [sym("cdr"), x]]]]];
}

/** Extract 6th element (index 5) of a proper instruction list via inline car/cdr loads. */
// macro
function xavI5(x) {
  return [sym("car"), [sym("cdr"), [sym("cdr"), [sym("cdr"), [sym("cdr"), [sym("cdr"), x]]]]]];
}

/** Inline single-bit register mask (1 << r) for hot MIR dataflow loops. */
// macro
function xavBitm(r) {
  return [sym("fxshl"), 1n, r];
}

/** Inline bit-test predicate on an abstract-state flags word. */
// macro
function xavFlagPm(flags, bit) {
  return [sym("not"), [sym("fx="), [sym("fxand"), flags, bit], 0n]];
}

/**
 * Hygienic multi-value error-chain binder.
 * Each step is:
 *   ((ok-var ... err-var) expr [custom-err-expr])
 *   (let ((var expr) ...))
 *   (guard pred-expr err-expr)
 */
// macro
function xavBindOk(failFn, steps, ...body) {
  if ((steps === null)) {
    if ((body === null)) {
      return null;
    } else if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const st = head(steps);
    if (al_eq(head(st), sym("let"))) {
      return [sym("let*"), head(tail(st)), [sym("xav-bind-ok"), failFn, tail(steps), ...body]];
    } else if (al_eq(head(st), sym("guard"))) {
      return [sym("if"), [sym("not"), head(tail(st))], [failFn, nth(2n, st)], [sym("xav-bind-ok"), failFn, tail(steps), ...body]];
    } else {
      const vars = head(st);
      const expr = head(tail(st));
      const okv = head(vars);
      const errExpr = (pairp(tail(tail(st))) ? nth(2n, st) : head(reverse(vars)));
      return [sym("bind"), vars, expr, [sym("if"), [sym("null"), okv], [failFn, errExpr], [sym("xav-bind-ok"), failFn, tail(steps), ...body]]];
    }
  }
}

/** Prepend multiple (list ...) instruction specs onto acc in order. */
// macro
function xavPushInsts(acc, ...specs) {
  if ((specs === null)) {
    return acc;
  } else {
    return [sym("cons"), [sym("list"), ...head(specs)], [sym("xav-push-insts"), acc, ...tail(specs)]];
  }
}

/** Negative fault-injection test builders (unframed / framed with canonical prologue & epilogue). */
// macro
function xavNegCase(name, noalloc, ...insts) {
  return [sym("cons"), name, [sym("list"), [sym("list"), [sym("quote"), sym("xa-ir-dump")], noalloc, null, [sym("list"), ...insts]]]];
}

/** Build a negative IR fault-injection test wrapped in canonical framed prologue/epilogue. */
// macro
function xavNegFramed(name, noalloc, fnName, nslots, ...body) {
  return [sym("xav-neg-case"), name, noalloc, [sym("list"), 0n, fnName], [sym("list"), 18n, 5n], [sym("list"), 1n, 5n, 4n], [sym("list"), 20n, nslots], [sym("list"), 18n, 3n], [sym("list"), 18n, 14n], [sym("list"), 18n, 15n], ...body, [sym("list"), 2n, 15n, 5n, -32n], [sym("list"), 2n, 14n, 5n, -24n], [sym("list"), 2n, 3n, 5n, -16n], [sym("list"), 1n, 4n, 5n], [sym("list"), 19n, 5n], [sym("list"), 21n]];
}

/** Return a 3-value failure tuple for xav-bind-ok error-chaining. */
/** @param {string} msg @returns {[boolean, unknown, string]} */
function xavFail3(msg) {
  return [null, null, msg];
}

/** Write text to stdout without duplicating a trailing newline. */
/** @param {string} s @caps !io */
function xavWriteStdout(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(s, al_wrap((n - 1n))) === 10n)) {
    return print(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return print(s);
  }
}

/** Write text to stderr (falling back to stdout when /dev/stderr is absent). */
/** @param {string} s @caps (!io !fs-ro) */
function xavWriteStderr(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((!(sysStat("/dev/stderr") === null))) {
    if ((al_at(s, -1n) === 10n)) {
      return printErr(al_sub(s, 0n, al_wrap((n - 1n))));
    } else {
      return printErr(s);
    }
  } else {
    return xavWriteStdout(s);
  }
}

/** Print a formatted CLI error to stderr and return failure exit code 1. */
/** @param {string} msg @caps (!io !fs-ro) @returns {bigint} */
function xavErr(msg) {
  xavWriteStderr(("alien-ir-verify: error: " + msg + "\n"));
  return 1n;
}

/** Tail-recursively prepend reversed list elements onto a tail without stack growth. */
/** @template A @param {readonly A[]} rxs @param {readonly A[]} tail_2 @returns {readonly A[]} */
function xavRevAppend(rxs, tail_2) {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xavRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Concatenate two lists in O(n) via tail-recursive reverse-append for large IR streams. */
/** @template A @param {readonly A[]} xs @param {readonly A[]} ys @returns {readonly A[]} */
function xavAppendFast(xs, ys) {
  return xavRevAppend(reverse(xs), ys);
}

/** Return true if every element of a list satisfies an effect-polymorphic predicate. */
/** @template A @param {((a0: A) => boolean)} pred @param {readonly A[]} xs @caps !e @returns {boolean} */
function xavListAllP(pred, xs) {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xavListAllP(pred, tail(xs));
  } else {
    return null;
  }
}

/** Return true if any element of a list satisfies an effect-polymorphic predicate. */
/** @template A @param {((a0: A) => boolean)} pred @param {readonly A[]} xs @caps !e @returns {boolean} */
function xavListAnyP(pred, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return true;
  } else {
    return xavListAnyP(pred, tail(xs));
  }
}

/** Left-fold a list using an effect-polymorphic accumulator step function. */
/** @template A, B @param {((a0: B, a1: A) => B)} f @param {B} acc @param {readonly A[]} xs @caps !e @returns {B} */
function xavListFold(f, acc, xs) {
  if ((xs === null)) {
    return acc;
  } else {
    return xavListFold(f, f(acc, head(xs)), tail(xs));
  }
}

/** Tail-recursive proper-list length counter returning -1 on improper/dotted lists (4x unrolled). */
/** @param {bigint} acc @returns {bigint} */
function xavListLenLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else if ((!pairp(xs))) {
    return -1n;
  } else {
    const t1 = tail(xs);
    if ((t1 === null)) {
      return al_wrap((acc + 1n));
    } else if ((!pairp(t1))) {
      return -1n;
    } else {
      const t2 = tail(t1);
      if ((t2 === null)) {
        return al_wrap((acc + 2n));
      } else if ((!pairp(t2))) {
        return -1n;
      } else {
        const t3 = tail(t2);
        if ((t3 === null)) {
          return al_wrap((acc + 3n));
        } else if ((!pairp(t3))) {
          return -1n;
        } else {
          return xavListLenLoop(tail(t3), al_wrap((acc + 4n)));
        }
      }
    }
  }
}

/**
 * Return proper list length or -1 for dotted lists during strict instruction arity checks.
 * Unrolls lengths 0..6 inline to avoid recursive calls on 1..6-element IR instructions.
 */
/** @returns {bigint} */
function xavListLen(xs) {
  if ((xs === null)) {
    return 0n;
  } else if ((!pairp(xs))) {
    return -1n;
  } else {
    const t1 = tail(xs);
    if ((t1 === null)) {
      return 1n;
    } else if ((!pairp(t1))) {
      return -1n;
    } else {
      const t2 = tail(t1);
      if ((t2 === null)) {
        return 2n;
      } else if ((!pairp(t2))) {
        return -1n;
      } else {
        const t3 = tail(t2);
        if ((t3 === null)) {
          return 3n;
        } else if ((!pairp(t3))) {
          return -1n;
        } else {
          const t4 = tail(t3);
          if ((t4 === null)) {
            return 4n;
          } else if ((!pairp(t4))) {
            return -1n;
          } else {
            const t5 = tail(t4);
            if ((t5 === null)) {
              return 5n;
            } else if ((!pairp(t5))) {
              return -1n;
            } else {
              const t6 = tail(t5);
              if ((t6 === null)) {
                return 6n;
              } else if ((!pairp(t6))) {
                return -1n;
              } else {
                return xavListLenLoop(t6, 6n);
              }
            }
          }
        }
      }
    }
  }
}

/** Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp. */
/** @caps !io @returns {bigint} */
function xavMsSince(t0) {
  const dt = (sysTimeNs() - t0);
  if ((dt < 0n)) {
    return 0n;
  } else {
    return al_div(dt, 1000000n);
  }
}

/** Return true if a byte is ASCII space, tab, LF, or CR. */
/** @param {bigint} cc @returns {boolean} */
function xavIsWs(cc) {
  return (
    al_bool((cc === 32n)) ||
    (al_bool((cc === 9n)) || (al_bool((cc === 10n)) || al_bool((cc === 13n))))
  );
}

/** Scan forward past leading ASCII whitespace and return the first non-whitespace index. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xavTrimLeft(s, i, n) {
  if ((i >= n)) {
    return n;
  } else if (al_truthy(xavIsWs(al_at(s, i)))) {
    return xavTrimLeft(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Scan backward past trailing ASCII whitespace and return the trimmed end index. */
/** @param {string} s @param {bigint} end @param {bigint} lo @returns {bigint} */
function xavTrimRight(s, end, lo) {
  if ((end <= lo)) {
    return lo;
  } else if (al_truthy(xavIsWs(al_at(s, al_wrap((end - 1n)))))) {
    return xavTrimRight(s, al_wrap((end - 1n)), lo);
  } else {
    return end;
  }
}

/** Strip leading and trailing ASCII whitespace from a string. */
/** @param {string} s @returns {string} */
function xavTrim(s) {
  const n = al_len(s);
  const lo = xavTrimLeft(s, 0n, n);
  const hi = xavTrimRight(s, n, lo);
  if ((lo >= hi)) {
    return "";
  } else {
    return al_sub(s, lo, hi);
  }
}

/** Tail-recursively trim trailing CR/LF bytes from command output. */
/** @param {string} s @param {bigint} end @returns {string} */
function xavRstripNlLoop(s, end) {
  if ((end <= 0n)) {
    return "";
  } else {
    const cc = al_at(s, al_wrap((end - 1n)));
    if (((cc === 10n) || (cc === 13n))) {
      return xavRstripNlLoop(s, al_wrap((end - 1n)));
    } else {
      return al_sub(s, 0n, end);
    }
  }
}

/** Strip trailing CR/LF characters from a string. */
/** @param {string} s @returns {string} */
function xavRstripNl(s) {
  return xavRstripNlLoop(s, al_len(s));
}

/** Cap diagnostic stdout/stderr snippets to a maximum byte length. */
/** @param {string} s @param {bigint} maxn @returns {string} */
function xavTrunc(s, maxn) {
  if ((al_len(s) <= maxn)) {
    return s;
  } else {
    return al_sub(s, 0n, maxn);
  }
}

/** Match a literal prefix without an interpreted per-byte loop. */
/** @param {string} s @param {string} pfx @returns {boolean} */
function xavStrStartsWithP(s, pfx) {
  return stringEqAt(s, 0n, pfx);
}

/** Match a literal suffix, rejecting shorter strings before computing the offset. */
/** @param {string} s @param {string} sfx @returns {boolean} */
function xavStrEndsWithP(s, sfx) {
  const start = al_wrap((al_len(s) - al_len(sfx)));
  return ((start >= 0n) ? stringEqAt(s, start, sfx) : null);
}

/** Return true if haystack contains the literal substring. */
/** @param {string} hay @param {string} needle @returns {boolean} */
function xavStrContainsP(hay, needle) {
  return al_bool((stringFind(hay, needle, 0n) >= 0n));
}

/** Verify that every byte in a string slice is an ASCII decimal digit (0-9). */
/** @param {string} s @param {bigint} i @param {bigint} end @returns {boolean} */
function xavAllDigitsP(s, i, end) {
  if ((i >= end)) {
    return true;
  } else {
    const cc = al_at(s, i);
    if (((cc >= 48n) && (cc <= 57n))) {
      return xavAllDigitsP(s, al_wrap((i + 1n)), end);
    } else {
      return null;
    }
  }
}

/** Return true if a byte is an ASCII hexadecimal digit. */
/** @param {bigint} cc @returns {boolean} */
function xavIsHexCharP(cc) {
  return (
    (al_bool((cc >= 48n)) && al_bool((cc <= 57n))) ||
    (
      (al_bool((cc >= 97n)) && al_bool((cc <= 102n))) ||
      (al_bool((cc >= 65n)) && al_bool((cc <= 70n)))
    )
  );
}

/** Tail-recursive hex-character check over a string range. */
/** @param {string} s @param {bigint} i @param {bigint} end @returns {boolean} */
function xavAllHexLoop(s, i, end) {
  if ((i >= end)) {
    return true;
  } else if (al_truthy(xavIsHexCharP(al_at(s, i)))) {
    return xavAllHexLoop(s, al_wrap((i + 1n)), end);
  } else {
    return null;
  }
}

/** Return true if a non-empty string consists solely of hexadecimal digits. */
/** @param {string} s @returns {boolean} */
function xavAllHexP(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    return xavAllHexLoop(s, 0n, n);
  }
}

/** Decode a single ASCII hex digit byte to 0..15, or -1 if invalid. */
/** @param {bigint} cc @returns {bigint} */
function xavHexVal(cc) {
  if (((cc >= 48n) && (cc <= 57n))) {
    return al_wrap((cc - 48n));
  } else if (((cc >= 97n) && (cc <= 102n))) {
    return al_wrap((cc - 87n));
  } else if (((cc >= 65n) && (cc <= 70n))) {
    return al_wrap((cc - 55n));
  } else {
    return -1n;
  }
}

/** Accumulate an unsigned hexadecimal integer from ASCII bytes, returning nil on invalid bytes. */
/** @param {string} s @param {bigint} i @param {bigint} n */
function xavParseHexLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const d = xavHexVal(al_at(s, i));
    if ((d < 0n)) {
      return null;
    } else {
      return xavParseHexLoop(s, al_wrap((i + 1n)), n, ((acc * 16n) + d));
    }
  }
}

/** Parse an optional-0x hexadecimal string (used for objdump addresses and immediates). */
/** @param {string} s */
function xavParseHex(s) {
  const s1 = (al_truthy(xavStrStartsWithP(s, "0x")) ? al_sub(s, 2n, al_len(s)) : s);
  const n = al_len(s1);
  if ((n === 0n)) {
    return null;
  } else {
    return xavParseHexLoop(s1, 0n, n, 0n);
  }
}

/** Join a directory path and filename with a single slash separator. */
/** @param {string} dir @param {string} name @returns {string} */
function xavPathJoin(dir, name) {
  const n = al_len(dir);
  if ((n === 0n)) {
    return name;
  } else if ((al_at(dir, al_wrap((n - 1n))) === 47n)) {
    return (dir + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Return true if path exists and is a regular file (S_IFREG) under guarded sys-stat (failing closed on EACCES/ELOOP/FIFO). */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xavFileExistsP(path) {
  const sr = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  const st = ((vecp(sr) && al_eq(al_at(sr, 0n), sym("ok"))) ? al_at(sr, 1n) : null);
  return (al_bool((!(st === null))) && al_bool(((nth(2n, st) & 61440n) === 32768n)));
}

/** Return true if path is an existing regular file (S_IFREG) with any execute bit set, failing closed on stat errors. */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xavExecutableP(path) {
  const sr = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  const st = ((vecp(sr) && al_eq(al_at(sr, 0n), sym("ok"))) ? al_at(sr, 1n) : null);
  return (
    al_bool((!(st === null))) &&
    (al_bool(((nth(2n, st) & 61440n) === 32768n)) && al_bool((!((nth(2n, st) & 73n) === 0n))))
  );
}

/** Locate an optional host binary (objdump, as) in standard bin dirs, safe ~/.local/bin, or PATH. */
/** @param {string} name @caps (!fs-ro !exec !try) @returns {(string | null)} */
function xavResolveTool(name) {
  if (al_truthy(xavExecutableP(("/usr/bin/" + name)))) {
    return ("/usr/bin/" + name);
  } else if (al_truthy(xavExecutableP(("/bin/" + name)))) {
    return ("/bin/" + name);
  } else if (al_truthy(xavExecutableP(("/usr/local/bin/" + name)))) {
    return ("/usr/local/bin/" + name);
  } else {
    const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac; p=$(command -v \"$1\" 2>/dev/null); case \"$p\" in /*) printf '%s' \"$p\" ;; esac";
    const ex = sysExec(["/bin/sh", "-c", shCmd, "_", name], "");
    const found = ((nth(0n, ex) === 0n) ? xavTrim(nth(1n, ex)) : "");
    if (((al_len(found) > 0n) && al_truthy(xavExecutableP(found)))) {
      return found;
    } else {
      return null;
    }
  }
}

/** Create a umask-077 private scratch directory for temporary IR, ELF, and GAS artifacts. */
/** @caps !exec @returns {[boolean, string]} */
function xavMktempDir() {
  const ex = sysExec(
    ["/bin/sh", "-c", "PATH=/usr/bin:/bin; umask 077; mktemp -d \"${TMPDIR:-/tmp}/xa_irv.XXXXXXXX\""],
    ""
  );
  const rc = nth(0n, ex);
  const td = xavRstripNl(nth(1n, ex));
  if (((rc === 0n) && (al_len(td) > 0n) && (al_at(td, 0n) === 47n))) {
    return cons(true, td);
  } else {
    return cons(null, "failed to create private temporary directory");
  }
}

/** Recursively delete an absolute scratch directory after verification completes. */
/** @param {(string | null)} td @caps !exec */
function xavRmRf(td) {
  if (((!(td === null)) && (al_len(td) > 0n) && (al_at(td, 0n) === 47n))) {
    return sysExec(["/bin/rm", "-rf", "--", td], "");
  } else {
    return null;
  }
}

/** Run a subprocess via sys-exec and flag signal crashes or non-zero exits with truncated diagnostics. */
/** @param {XaiStrList} argv @param {string} label @caps !exec @returns {[boolean, string]} */
function xavRunCmd(argv, label) {
  const res = sysExec(argv, "");
  const rc = nth(0n, res);
  const out = nth(1n, res);
  const err = nth(2n, res);
  if (((rc < 0n) || (rc >= 128n))) {
    return [null, (label + " SIGNAL CRASH rc=" + al_str(rc) + " out=" + xavTrunc(out, 180n) + " err=" + xavTrunc(err, 180n))];
  } else if ((!(rc === 0n))) {
    return [null, (label + " failed rc=" + al_str(rc) + " out=" + xavTrunc(out, 180n) + " err=" + xavTrunc(err, 180n))];
  } else {
    return [true, out];
  }
}

/** Tail-recursively split a buffer on LF bytes using bytes-find-byte. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {XaiStrList} acc @returns {XaiStrList} */
function xavSplitLinesLoop(s, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const nl = bytesFindByte(s, i, 10n);
    if ((nl < 0n)) {
      return reverse(cons(al_sub(s, i, n), acc));
    } else {
      return xavSplitLinesLoop(s, al_wrap((nl + 1n)), n, cons(al_sub(s, i, nl), acc));
    }
  }
}

/** Split subprocess output into a list of newline-delimited lines. */
/** @param {string} s @returns {XaiStrList} */
function xavSplitLines(s) {
  return xavSplitLinesLoop(s, 0n, al_len(s), null);
}

/**
 * Insert the entries of set `src` missing from set `dst` into `dst` (an unordered zero-allocation map-fold: the
 * union does not depend on the visiting order, so no sorted key list is built).
 */
// local
/** @param {XaiStrSet} src @param {XaiStrSet} dst @returns {XaiStrSet} */
function xavMapUnionInto(src, dst) {
  return al_map_fold(((acc, k, v) => {
    if (acc.has(k)) {
      return acc;
    } else {
      return mapPut(acc, k, v);
    }
  }), dst, src);
}

/** Union the P1 sets, retaining either input unchanged when they already agree. */
/** @param {XaiStrSet} a @param {XaiStrSet} b @returns {XaiStrSet} */
function xavMapUnion(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((al_len(a) === 0n)) {
    return b;
  } else if ((al_len(b) === 0n)) {
    return a;
  } else if ((al_len(a) < al_len(b))) {
    return xavMapUnionInto(a, b);
  } else {
    return xavMapUnionInto(b, a);
  }
}

/** Compare boolean sets without materializing and sorting their keys. */
/** @template K @param {ReadonlyMap<K, boolean>} a @param {ReadonlyMap<K, boolean>} b @returns {boolean} */
function xavSetEqP(a, b) {
  return al_equal(a, b);
}

/**
 * Encode a live rslots tag (`nil`, `'fx`, `'nfx`, `'nfx-nil`, `'uninit`, `t`, `'clob`, `'adr`) into a 3-bit code
 * `0..7`, or `-1` for any other tag (such as legacy `'alloc`, which routes to the overflow HAMT map losslessly).
 * `'clob` (code 6) marks a frame spill of a call-clobbered dead register (top of the join lattice); `'adr` (code 7)
 * marks an R2-03 address spill right below `'clob`.
 */
// local
/** @returns {bigint} */
function xavRsEnc(v) {
  if ((v === null)) {
    return 0n;
  } else if (al_eq(v, sym("fx"))) {
    return 1n;
  } else if (al_eq(v, sym("nfx"))) {
    return 2n;
  } else if (al_eq(v, sym("nfx-nil"))) {
    return 3n;
  } else if (al_eq(v, sym("uninit"))) {
    return 4n;
  } else if (al_eq(v, true)) {
    return 5n;
  } else if (al_eq(v, sym("clob"))) {
    return 6n;
  } else if (al_eq(v, sym("adr"))) {
    return 7n;
  } else {
    return -1n;
  }
}

/** Decode a 3-bit rslots code `0..7` back to its symbolic/boolean tag. */
// local
/** @param {bigint} c */
function xavRsDec(c) {
  switch (c) {
    case 0n:
    {
      return null;
    }
    case 1n:
    {
      return sym("fx");
    }
    case 2n:
    {
      return sym("nfx");
    }
    case 3n:
    {
      return sym("nfx-nil");
    }
    case 4n:
    {
      return sym("uninit");
    }
    case 6n:
    {
      return sym("clob");
    }
    case 7n:
    {
      return sym("adr");
    }
    default:
    {
      return true;
    }
  }
}

/** Replace 3-bit lane `slot` (`0..18`, bits `0..56`, leaving bits `57..60` always zero) in word `w` with code `c` (`0..7`). */
// local
/** @param {bigint} w @param {bigint} slot @param {bigint} c @returns {bigint} */
function xavRsSetLane(w, slot, c) {
  const sh = al_wrap((slot * 3n));
  return ((w & (al_wrap((7n << (sh & 63n))) ^ -1n)) | al_wrap((c << (sh & 63n))));
}

/** Read slot tag at rbp-relative offset `off` from compact bit-packed `rs` (`i64` for slots 0..18, or `(w0 w1 . ov)`). */
/** @param {XaiRslotsMap} rs @param {bigint} off */
function xavRsGet(rs, off) {
  if (al_eq(rs, 0n)) {
    return null;
  } else if ((((off & 7n) === 0n) && (off <= -16n))) {
    const slot = (al_wrap((-16n - off)) >> 3n);
    if ((slot < 19n)) {
      const w0 = (numberp(rs) ? rs : head(rs));
      const c = ((w0 >> (al_wrap((slot * 3n)) & 63n)) & 7n);
      if ((!(c === 0n))) {
        return xavRsDec(c);
      } else if (numberp(rs)) {
        return null;
      } else {
        const ov = tail(tail(rs));
        if ((al_len(ov) === 0n)) {
          return null;
        } else {
          return (ov.get(off) ?? null);
        }
      }
    } else if (numberp(rs)) {
      return null;
    } else if ((slot < 38n)) {
      const c = ((head(tail(rs)) >> (al_wrap((al_wrap((slot - 19n)) * 3n)) & 63n)) & 7n);
      if ((!(c === 0n))) {
        return xavRsDec(c);
      } else {
        const ov = tail(tail(rs));
        if ((al_len(ov) === 0n)) {
          return null;
        } else {
          return (ov.get(off) ?? null);
        }
      }
    } else {
      const ov = tail(tail(rs));
      if ((al_len(ov) === 0n)) {
        return null;
      } else {
        return (ov.get(off) ?? null);
      }
    }
  } else if (numberp(rs)) {
    return null;
  } else {
    const ov = tail(tail(rs));
    if ((al_len(ov) === 0n)) {
      return null;
    } else {
      return (ov.get(off) ?? null);
    }
  }
}

/**
 * Update slot tag at rbp-relative offset `off` in compact bit-packed `rs`, preserving eq when unchanged,
 * keeping slots `0..18` (`-16..-160`) as an unboxed 57-bit fixnum, slots `19..37` (`-168..-312`) in `w1`,
 * and routing deeper slots or unknown tags to the overflow HAMT map `ov`.
 */
/** @param {XaiRslotsMap} rs @param {bigint} off @returns {XaiRslotsMap} */
function xavRsPut(rs, off, val) {
  const c = xavRsEnc(val);
  if (((c >= 0n) && ((off & 7n) === 0n) && (off <= -16n) && (off >= -160n))) {
    const slot = (al_wrap((-16n - off)) >> 3n);
    const w0 = (numberp(rs) ? rs : head(rs));
    const nw0 = xavRsSetLane(w0, slot, c);
    if (numberp(rs)) {
      if ((nw0 === w0)) {
        return rs;
      } else {
        return nw0;
      }
    } else {
      const w1 = head(tail(rs));
      const ov = tail(tail(rs));
      const nov = (((al_len(ov) > 0n) && ov.has(off)) ? mapDel(ov, off) : ov);
      if (((nw0 === w0) && al_eq(nov, ov))) {
        return rs;
      } else if (((w1 === 0n) && (al_len(nov) === 0n))) {
        return nw0;
      } else {
        return cons(nw0, cons(w1, nov));
      }
    }
  } else if (((c >= 0n) && ((off & 7n) === 0n) && (off <= -168n) && (off >= -312n))) {
    const slot = al_wrap(((al_wrap((-16n - off)) >> 3n) - 19n));
    const w0 = (numberp(rs) ? rs : head(rs));
    const w1 = (numberp(rs) ? 0n : head(tail(rs)));
    const ov = (numberp(rs) ? new Map() : tail(tail(rs)));
    const nw1 = xavRsSetLane(w1, slot, c);
    const nov = (((al_len(ov) > 0n) && ov.has(off)) ? mapDel(ov, off) : ov);
    if (((nw1 === w1) && al_eq(nov, ov))) {
      return rs;
    } else if (((nw1 === 0n) && (al_len(nov) === 0n))) {
      return w0;
    } else {
      return cons(w0, cons(nw1, nov));
    }
  } else {
    const w0a = (numberp(rs) ? rs : head(rs));
    const w1a = (numberp(rs) ? 0n : head(tail(rs)));
    const ov = (numberp(rs) ? new Map() : tail(tail(rs)));
    const w0 = (
      (((off & 7n) === 0n) && (off <= -16n) && (off >= -160n))
        ? xavRsSetLane(w0a, (al_wrap((-16n - off)) >> 3n), 0n)
        : w0a
    );
    const w1 = (
      (((off & 7n) === 0n) && (off <= -168n) && (off >= -312n))
        ? xavRsSetLane(w1a, al_wrap(((al_wrap((-16n - off)) >> 3n) - 19n)), 0n)
        : w1a
    );
    const oldv = ((al_len(ov) === 0n) ? null : (ov.get(off) ?? null));
    if (((w0 === w0a) && (w1 === w1a) && al_eq(oldv, val))) {
      return rs;
    } else {
      const nov = ((val === null) ? mapDel(ov, off) : mapPut(ov, off, val));
      if (((w1 === 0n) && (al_len(nov) === 0n))) {
        return w0;
      } else {
        return cons(w0, cons(w1, nov));
      }
    }
  }
}

/** Delete slot tag at rbp-relative offset `off` from compact bit-packed `rs`. */
/** @param {XaiRslotsMap} rs @param {bigint} off @returns {XaiRslotsMap} */
function xavRsDel(rs, off) {
  if (al_eq(rs, 0n)) {
    return rs;
  } else {
    return xavRsPut(rs, off, null);
  }
}

/** Join two 3-bit slot codes `ca`, `cb` using the exact `xav-rslots-merge-val` lattice. */
// local
/** @param {bigint} ca @param {bigint} cb @returns {bigint} */
function xavRsMergeCode(ca, cb) {
  if (((ca === 6n) || (cb === 6n))) {
    return 6n;
  } else if (((ca === 7n) || (cb === 7n))) {
    return 7n;
  } else if (((ca === 5n) || (cb === 5n))) {
    return 5n;
  } else if (((ca === 4n) || (cb === 4n))) {
    return 4n;
  } else if (((ca === 2n) || (cb === 2n))) {
    return 2n;
  } else if (((ca === 3n) || (cb === 3n))) {
    return 3n;
  } else if (((ca === 1n) && (cb === 1n))) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Merge differing 3-bit lanes of two 57-bit fixnum slot words `wa`, `wb` (19 lanes, bounded by `sh < 57`). */
// local
/** @param {bigint} wa @param {bigint} wb @param {bigint} diff @param {bigint} sh @returns {bigint} */
function xavRsMergeWord(wa, wb, diff, sh) {
  if (((diff === 0n) || (sh >= 57n))) {
    return wa;
  } else if (((diff & 7n) === 0n)) {
    return xavRsMergeWord(wa, wb, (diff >> 3n), al_wrap((sh + 3n)));
  } else {
    const ca = ((wa >> (sh & 63n)) & 7n);
    const cb = ((wb >> (sh & 63n)) & 7n);
    const cm = xavRsMergeCode(ca, cb);
    const wa1 = ((cm === ca) ? wa : ((wa & (al_wrap((7n << (sh & 63n))) ^ -1n)) | al_wrap((cm << (sh & 63n)))));
    return xavRsMergeWord(wa1, wb, (diff >> 3n), al_wrap((sh + 3n)));
  }
}

/**
 * Join stack-slot taints. A call-clobbered dead spill (`'clob`) dominates `'adr`, which dominates plain raw taint;
 * an allocation pointer survives only when both paths agree.
 */
function xavRslotsMergeVal(va, vb) {
  if ((al_eq(va, sym("clob")) || al_eq(vb, sym("clob")))) {
    return sym("clob");
  } else if ((al_eq(va, sym("adr")) || al_eq(vb, sym("adr")))) {
    return sym("adr");
  } else if ((al_eq(va, true) || al_eq(vb, true))) {
    return true;
  } else if ((al_eq(va, sym("alloc")) && al_eq(vb, sym("alloc")))) {
    return sym("alloc");
  } else if ((al_eq(va, sym("alloc")) || al_eq(vb, sym("alloc")))) {
    return true;
  } else if ((al_eq(va, sym("uninit")) || al_eq(vb, sym("uninit")))) {
    return sym("uninit");
  } else if ((al_eq(va, sym("nfx")) || al_eq(vb, sym("nfx")))) {
    return sym("nfx");
  } else if ((al_eq(va, sym("nfx-nil")) || al_eq(vb, sym("nfx-nil")))) {
    return sym("nfx-nil");
  } else if ((al_eq(va, sym("fx")) && al_eq(vb, sym("fx")))) {
    return sym("fx");
  } else {
    return null;
  }
}

/** Update only left-hand overflow slots whose taint changes in the join. */
/** @param {XaiIntList} ks @param {XaiRslotsOv} a @param {XaiRslotsOv} b @returns {XaiRslotsOv} */
function xavRslotsMergeLeft(ks, a, b) {
  if ((ks === null)) {
    return a;
  } else {
    const k = head(ks);
    const old = (a.get(k) ?? null);
    const v = xavRslotsMergeVal(old, (b.get(k) ?? null));
    return xavRslotsMergeLeft(tail(ks), (al_eq(v, old) ? a : ((v === null) ? mapDel(a, k) : mapPut(a, k, v))), b);
  }
}

/** Add right-only overflow slots not in `orig-a`, demoting allocation pointers that lack left-hand proof. */
/** @param {XaiIntList} ks @param {XaiRslotsOv} origA @param {XaiRslotsOv} acc @param {XaiRslotsOv} b @returns {XaiRslotsOv} */
function xavRslotsMergeRight(ks, origA, acc, b) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const v = (origA.has(k) ? null : xavRslotsMergeVal(null, (b.get(k) ?? null)));
    return xavRslotsMergeRight(tail(ks), origA, ((v === null) ? acc : mapPut(acc, k, v)), b);
  }
}

/** Compare two overflow HAMT rslots maps by key/value eq without invoking generic equal. */
// local
/** @param {XaiIntList} ks @param {XaiRslotsOv} a @param {XaiRslotsOv} b @returns {boolean} */
function xavRslotsOvEqLoop(ks, a, b) {
  if ((ks === null)) {
    return true;
  } else if (al_truthy((() => {
    const k = head(ks);
    return (al_bool(b.has(k)) && al_eq((a.get(k) ?? null), (b.get(k) ?? null)));
  })())) {
    return xavRslotsOvEqLoop(tail(ks), a, b);
  } else {
    return null;
  }
}

/** Fast pointer-first equality for overflow HAMT rslots maps. */
// local
/** @param {XaiRslotsOv} a @param {XaiRslotsOv} b @returns {boolean} */
function xavRslotsOvEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if ((!(al_len(a) === al_len(b)))) {
    return null;
  } else if ((al_len(a) === 0n)) {
    return true;
  } else {
    return xavRslotsOvEqLoop(mapKeys(a), a, b);
  }
}

/** Merge two overflow HAMT rslots maps keeping `a` pointer-identical when unchanged. */
// local
/** @param {XaiRslotsOv} a @param {XaiRslotsOv} b @returns {XaiRslotsOv} */
function xavRslotsOvMerge(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((al_len(a) === 0n)) {
    return xavRslotsMergeRight(mapKeys(b), a, a, b);
  } else if ((al_len(b) === 0n)) {
    return xavRslotsMergeLeft(mapKeys(a), a, b);
  } else {
    return xavRslotsMergeRight(mapKeys(b), a, xavRslotsMergeLeft(mapKeys(a), a, b), b);
  }
}

/** Fast O(1) equality for compact bit-packed `rslots` (1 instruction for <= 19-slot frames). */
/** @param {XaiRslotsMap} a @param {XaiRslotsMap} b @returns {boolean} */
function xavRslotsEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if ((numberp(a) || numberp(b))) {
    return null;
  } else {
    return (
      (head(a) === head(b))
        ? ((head(tail(a)) === head(tail(b))) ? xavRslotsOvEqP(tail(tail(a)), tail(tail(b))) : null)
        : null
    );
  }
}

/** Fold overflow keys `ks` into `acc` using full `(xav-rs-get a k)` / `(xav-rs-get b k)` so mixed packed+overflow slots stay canonical. */
// local
/** @param {XaiIntList} ks @param {XaiRslotsMap} a @param {XaiRslotsMap} b @param {XaiRslotsMap} acc @returns {XaiRslotsMap} */
function xavRslotsMergeOvKeys(ks, a, b, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const v = xavRslotsMergeVal(xavRsGet(a, k), xavRsGet(b, k));
    return xavRslotsMergeOvKeys(tail(ks), a, b, xavRsPut(acc, k, v));
  }
}

/** True when any overflow key in `ks` falls in the 38-slot packed range (`-312..-16`, 8-aligned; only synthetic legacy `'alloc` slots). */
// local
/** @param {XaiIntList} ks @returns {boolean} */
function xavRsOvHasPackedP(ks) {
  if ((ks === null)) {
    return null;
  } else if (al_truthy((() => {
    const k = head(ks);
    return (al_bool((k <= -16n)) && (al_bool((k >= -312n)) && al_bool(((k & 7n) === 0n))));
  })())) {
    return true;
  } else {
    return xavRsOvHasPackedP(tail(ks));
  }
}

/** Merge two compact bit-packed `rslots` values with zero allocation for <= 19-slot frames and shared-HAMT fast paths. */
/** @param {XaiRslotsMap} a @param {XaiRslotsMap} b @returns {XaiRslotsMap} */
function xavRslotsMerge(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((numberp(a) && numberp(b))) {
    return xavRsMergeWord(a, b, (a ^ b), 0n);
  } else {
    const w0a = (numberp(a) ? a : head(a));
    const w1a = (numberp(a) ? 0n : head(tail(a)));
    const ova = (numberp(a) ? new Map() : tail(tail(a)));
    const w0b = (numberp(b) ? b : head(b));
    const w1b = (numberp(b) ? 0n : head(tail(b)));
    const ovb = (numberp(b) ? new Map() : tail(tail(b)));
    const nw0 = ((w0a === w0b) ? w0a : xavRsMergeWord(w0a, w0b, (w0a ^ w0b), 0n));
    const nw1 = ((w1a === w1b) ? w1a : xavRsMergeWord(w1a, w1b, (w1a ^ w1b), 0n));
    if ((al_eq(ova, ovb) || ((al_len(ova) === 0n) && (al_len(ovb) === 0n)))) {
      if (((nw1 === 0n) && (al_len(ova) === 0n))) {
        return nw0;
      } else if (((!numberp(a)) && (nw0 === w0a) && (nw1 === w1a))) {
        return a;
      } else {
        return cons(nw0, cons(nw1, ova));
      }
    } else {
      const ka = ((al_len(ova) === 0n) ? null : mapKeys(ova));
      const kb = ((al_len(ovb) === 0n) ? null : mapKeys(ovb));
      if ((al_truthy(xavRsOvHasPackedP(ka)) || al_truthy(xavRsOvHasPackedP(kb)))) {
        const base = ((nw1 === 0n) ? nw0 : cons(nw0, cons(nw1, new Map())));
        const r1 = ((ka === null) ? base : xavRslotsMergeOvKeys(ka, a, b, base));
        const r2 = ((kb === null) ? r1 : xavRslotsMergeOvKeys(kb, a, b, r1));
        if (al_truthy(xavRslotsEqP(a, r2))) {
          return a;
        } else {
          return r2;
        }
      } else {
        const nov0 = ((ka === null) ? ova : xavRslotsMergeLeft(ka, ova, ovb));
        const nov = ((kb === null) ? nov0 : xavRslotsMergeRight(kb, ova, nov0, ovb));
        if (((nw1 === 0n) && (al_len(nov) === 0n))) {
          return nw0;
        } else if (((!numberp(a)) && (nw0 === w0a) && (nw1 === w1a) && al_eq(nov, ova))) {
          return a;
        } else {
          return cons(nw0, cons(nw1, nov));
        }
      }
    }
  }
}

/** True when any slot in 57-bit word `w` (starting at `slot`, bounded to `rem` lanes) is raw (`5/6/7`) below `hi` or `'uninit` (`4`) below `lo`. */
/** @param {bigint} w @param {bigint} slot @param {bigint} rem @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xavRsWordBadP(w, slot, rem, lo, hi) {
  if (((w === 0n) || (rem <= 0n) || (slot >= hi))) {
    return null;
  } else {
    const c = (w & 7n);
    if (((c >= 5n) || ((c === 4n) && (slot < lo)))) {
      return true;
    } else {
      return xavRsWordBadP((w >> 3n), al_wrap((slot + 1n)), al_wrap((rem - 1n)), lo, hi);
    }
  }
}

/** Clear every `'fx` (code 1) 3-bit lane in 57-bit word `w` to `0` (`nil`), bounded by `sh < 57`. */
/** @param {bigint} w @param {bigint} cur @param {bigint} sh @returns {bigint} */
function xavRsWordDropFx(w, cur, sh) {
  if (((cur === 0n) || (sh >= 57n))) {
    return w;
  } else if (((cur & 7n) === 1n)) {
    return xavRsWordDropFx((w & (al_wrap((7n << (sh & 63n))) ^ -1n)), (cur >> 3n), al_wrap((sh + 3n)));
  } else {
    return xavRsWordDropFx(w, (cur >> 3n), al_wrap((sh + 3n)));
  }
}

/** Test whether GPR `r` is marked non-fixnum-tagged in the 16-bit `nfx` mask. */
/** @param {bigint} nfx @param {bigint} r @returns {boolean} */
function xavNfxP(nfx, r) {
  return al_bool((!((nfx & xavBit(r)) === 0n)));
}

/** Set GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask. */
/** @param {bigint} nfx @param {bigint} r @returns {bigint} */
function xavNfxSet(nfx, r) {
  return (nfx | xavBit(r));
}

/** Clear GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask. */
/** @param {bigint} nfx @param {bigint} r @returns {bigint} */
function xavNfxClr(nfx, r) {
  return (nfx & ((xavBit(r) ^ 65535n) & 65535n));
}

/** Set or clear GPR `r`'s non-fixnum bit in `nfx` according to `flag`. */
/** @param {bigint} nfx @param {bigint} r @returns {bigint} */
function xavNfxPut(nfx, r, flag) {
  if (al_truthy(flag)) {
    return xavNfxSet(nfx, r);
  } else {
    return xavNfxClr(nfx, r);
  }
}

/** Format an x86-64 GPR index (0..15) as its canonical register name for diagnostics. */
/** @param {bigint} r @returns {string} */
function xavRegName(r) {
  switch (r) {
    case 0n:
    {
      return "rax";
    }
    case 1n:
    {
      return "rcx";
    }
    case 2n:
    {
      return "rdx";
    }
    case 3n:
    {
      return "rbx";
    }
    case 4n:
    {
      return "rsp";
    }
    case 5n:
    {
      return "rbp";
    }
    case 6n:
    {
      return "rsi";
    }
    case 7n:
    {
      return "rdi";
    }
    case 8n:
    {
      return "r8";
    }
    case 9n:
    {
      return "r9";
    }
    case 10n:
    {
      return "r10";
    }
    case 11n:
    {
      return "r11";
    }
    case 12n:
    {
      return "r12";
    }
    case 13n:
    {
      return "r13";
    }
    case 14n:
    {
      return "r14";
    }
    case 15n:
    {
      return "r15";
    }
    default:
    {
      return ("r?" + al_str(r));
    }
  }
}

/** Normalize numeric or string IR labels into a unified map key. */
function xavLblKey(lbl) {
  if (numberp(lbl)) {
    return (".L#" + al_str(lbl));
  } else {
    return lbl;
  }
}

/** Validate that a conditional jump/cmov mnemonic suffix is one of the 14 supported x86-64 codes. */
/** @returns {boolean} */
function xavValidCcP(cc) {
  if ((!stringp(cc))) {
    return null;
  } else {
    return (
      al_equal(cc, "e") ||
      (
        al_equal(cc, "ne") ||
        (
          al_equal(cc, "l") ||
          (
            al_equal(cc, "le") ||
            (
              al_equal(cc, "g") ||
              (
                al_equal(cc, "ge") ||
                (
                  al_equal(cc, "b") ||
                  (
                    al_equal(cc, "be") ||
                    (
                      al_equal(cc, "a") ||
                      (
                        al_equal(cc, "ae") ||
                        (al_equal(cc, "o") || (al_equal(cc, "no") || (al_equal(cc, "s") || al_equal(cc, "ns"))))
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

/**
 * Non-returning trap/error/unwind labels in Alien runtime (audited against src/xa_rt_*.aln;
 * NEVER wildcard rt_sb_ or rt_sandbox_ because rt_sandbox_tick & rt_sb_chk_cap return normally!).
 * Dispatches on byte 3 after confirming the "rt_" prefix for O(1) rejection of non-trap symbols.
 */
/** @returns {boolean} */
function xavTrapLabelP(lbl) {
  if ((!(stringp(lbl) && (al_len(lbl) >= 6n) && al_truthy(stringEqAt(lbl, 0n, "rt_"))))) {
    return null;
  } else {
    switch (al_at(lbl, 3n)) {
      case 98n:
      {
        return (
          al_equal(lbl, "rt_b_error") ||
          (
            al_equal(lbl, "rt_b_error_sb") ||
            (al_equal(lbl, "rt_bytes_notstr") || al_equal(lbl, "rt_bad_ret"))
          )
        );
      }
      case 99n:
      {
        return (al_equal(lbl, "rt_cap_err") || al_equal(lbl, "rt_contract_err"));
      }
      case 100n:
      {
        return al_equal(lbl, "rt_div_zero");
      }
      case 101n:
      {
        return stringEqAt(lbl, 0n, "rt_err_");
      }
      case 102n:
      {
        return (al_equal(lbl, "rt_fatal") || al_equal(lbl, "rt_fx_ovf"));
      }
      case 103n:
      {
        return al_equal(lbl, "rt_gc_oom");
      }
      case 105n:
      {
        return al_equal(lbl, "rt_io_err");
      }
      case 111n:
      {
        return (al_equal(lbl, "rt_oom") || al_equal(lbl, "rt_oob_err"));
      }
      case 112n:
      {
        return al_equal(lbl, "rt_prim_oob");
      }
      case 115n:
      {
        return al_or(
          stringEqAt(lbl, 0n, "rt_sb_unwind"),
          () => (
            al_equal(lbl, "rt_sandbox_fuel_err") ||
            (
              al_equal(lbl, "rt_sandbox_mem_err") ||
              (
                al_equal(lbl, "rt_sandbox_stack_err") ||
                (
                  al_equal(lbl, "rt_sb_stack_err") ||
                  (
                    al_equal(lbl, "rt_sb_cap_err") ||
                    (
                      al_equal(lbl, "rt_sb_bad_lim") ||
                      (
                        al_equal(lbl, "rt_sb_bad_arity") ||
                        (
                          al_equal(lbl, "rt_sb_fn_notstr") ||
                          (
                            al_equal(lbl, "rt_sb_nested_err") ||
                            (
                              al_equal(lbl, "rt_sb_nested_sb_err") ||
                              (al_equal(lbl, "rt_sb_nested_try_err") || al_equal(lbl, "rt_sb_do_longjmp"))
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
      case 116n:
      {
        return al_equal(lbl, "rt_type_err");
      }
      case 117n:
      {
        return al_equal(lbl, "rt_unwind_return");
      }
      default:
      {
        return null;
      }
    }
  }
}

/** O(1) byte-dispatched check for variadic `(rdi=argc, rsi=argv)` runtime helpers matching `xa-be-x64-rt-variadic-p`. */
/** @param {string} lbl @returns {boolean} */
function xavRtVariadicNameP(lbl) {
  if ((!((al_len(lbl) >= 8n) && al_truthy(stringEqAt(lbl, 0n, "rt_b_"))))) {
    return null;
  } else {
    switch (al_at(lbl, 5n)) {
      case 97n:
      {
        return (al_equal(lbl, "rt_b_append") || (al_equal(lbl, "rt_b_apply") || al_equal(lbl, "rt_b_add")));
      }
      case 101n:
      {
        return al_equal(lbl, "rt_b_error");
      }
      case 102n:
      {
        return (al_equal(lbl, "rt_b_funcall") || al_equal(lbl, "rt_b_fx_sub_v"));
      }
      case 108n:
      {
        return al_equal(lbl, "rt_b_list");
      }
      case 109n:
      {
        return (al_equal(lbl, "rt_b_mul") || al_equal(lbl, "rt_b_map_new"));
      }
      case 112n:
      {
        return (al_equal(lbl, "rt_b_print") || al_equal(lbl, "rt_b_print_err"));
      }
      case 115n:
      {
        return (al_equal(lbl, "rt_b_string_append") || al_equal(lbl, "rt_b_sub"));
      }
      case 118n:
      {
        return al_equal(lbl, "rt_b_vec");
      }
      case 120n:
      {
        return (
          al_equal(lbl, "rt_b_xa_jit_sandbox") ||
          (al_equal(lbl, "rt_b_xa_jit_sandbox_stats") || al_equal(lbl, "rt_b_xa_jit_sandbox_isolated"))
        );
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Populate a HAMT membership set from a list of keys via checked higher-order fold. */
/** @template K @param {readonly K[]} xs @param {ReadonlyMap<K, boolean>} m @returns {ReadonlyMap<K, boolean>} */
function xavBuildSetLoop(xs, m) {
  return xavListFold(((acc, x) => {
    return mapPut(acc, x, true);
  }), m, xs);
}

/** Map a list of keys to a shared value via checked higher-order fold. */
/** @template K, V @param {readonly K[]} xs @param {V} mask @param {ReadonlyMap<K, V>} m @returns {ReadonlyMap<K, V>} */
function xavBuildMaskMapLoop(xs, mask, m) {
  return xavListFold(((acc, x) => {
    return mapPut(acc, x, mask);
  }), m, xs);
}

/**
 * Identifies runtime calls whose result in `rax` is raw/unboxed or undefined/clobbered (never a valid GC-traced
 * Alien `val`): integer/u64/bool unboxers and probes, float/vector-scratch helpers returning in `xmm0` or frame
 * scratch, void helpers, and raw/void-returning `rt_ffi_*` helpers.
 */
function xavRtI64UnboxP(tgt) {
  return (
    al_equal(tgt, "rt_val_to_i64")
      ? true
      : (
        al_equal(tgt, "rt_val_to_raw_i64")
          ? true
          : (
            al_equal(tgt, "rt_w1d_val_to_low_u64")
              ? true
              : (
                al_equal(tgt, "rt_w1d_in_nursery")
                  ? true
                  : (
                    al_equal(tgt, "rt_w1d_strbuf_writable")
                      ? true
                      : (
                        al_equal(tgt, "rt_w1d_vec_writable")
                          ? true
                          : (
                            al_equal(tgt, "rt_w1d_hash_seed")
                              ? true
                              : (
                                al_equal(tgt, "rt_b_i64_bit_raw")
                                  ? true
                                  : (
                                    al_equal(tgt, "rt_cmp")
                                      ? true
                                      : (
                                        al_equal(tgt, "rt_cmp_i")
                                          ? true
                                          : (
                                            al_equal(tgt, "rt_equal_bool")
                                              ? true
                                              : (
                                                al_equal(tgt, "rt_f32_to_f16")
                                                  ? true
                                                  : (
                                                    al_equal(tgt, "rt_f64_unbox")
                                                      ? true
                                                      : (
                                                        al_equal(tgt, "rt_f64_from_i64_u")
                                                          ? true
                                                          : (
                                                            al_equal(tgt, "rt_f64_both")
                                                              ? true
                                                              : (
                                                                al_equal(tgt, "rt_f16_to_f32")
                                                                  ? true
                                                                  : (
                                                                    al_equal(tgt, "rt_b_f64_vec_sum_u")
                                                                      ? true
                                                                      : (
                                                                        al_equal(tgt, "rt_b_f64_vec_dot_u")
                                                                          ? true
                                                                          : (
                                                                            al_equal(tgt, "rt_ext_bytes_f32_dot_at_u")
                                                                              ? true
                                                                              : (
                                                                                al_equal(tgt, "rt_ext_bytes_f32_l2_at_u")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(tgt, "rt_fma_soft_f64")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(tgt, "rt_fma_soft_f32")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(tgt, "rt_fmsub_soft_f64")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(tgt, "rt_fmsub_soft_f32")
                                                                                                  ? true
                                                                                                  : (
                                                                                                    al_equal(tgt, "rt_soft_f64_floor")
                                                                                                      ? true
                                                                                                      : (
                                                                                                        al_equal(tgt, "rt_soft_f64_ceil")
                                                                                                          ? true
                                                                                                          : (
                                                                                                            al_equal(tgt, "rt_soft_f64_trunc")
                                                                                                              ? true
                                                                                                              : (
                                                                                                                al_equal(tgt, "rt_soft_f64_round")
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    al_equal(tgt, "rt_rem_slot")
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        al_equal(tgt, "rt_arena_enter")
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            al_equal(tgt, "rt_arena_unwind_to")
                                                                                                                              ? true
                                                                                                                              : (
                                                                                                                                al_equal(tgt, "rt_arena_unwind_to_depth")
                                                                                                                                  ? true
                                                                                                                                  : (
                                                                                                                                    al_equal(tgt, "rt_arena_exit_mv")
                                                                                                                                      ? true
                                                                                                                                      : (
                                                                                                                                        al_equal(tgt, "rt_sandbox_tick")
                                                                                                                                          ? true
                                                                                                                                          : (
                                                                                                                                            al_equal(tgt, "rt_ffi_f64_dot_ptr_u")
                                                                                                                                              ? true
                                                                                                                                              : (
                                                                                                                                                al_equal(tgt, "rt_ffi_cleanup_pop_one")
                                                                                                                                                  ? true
                                                                                                                                                  : (
                                                                                                                                                    al_equal(tgt, "rt_ffi_cleanup_unwind")
                                                                                                                                                      ? true
                                                                                                                                                      : (
                                                                                                                                                        al_equal(tgt, "rt_ffi_set_last_err")
                                                                                                                                                          ? true
                                                                                                                                                          : (
                                                                                                                                                            al_equal(tgt, "rt_ffi_clear_last_err")
                                                                                                                                                              ? true
                                                                                                                                                              : (
                                                                                                                                                                al_equal(tgt, "rt_ffi_set_last_err_val")
                                                                                                                                                                  ? true
                                                                                                                                                                  : al_or(
                                                                                                                                                                    (stringp(tgt) ? stringEqAt(tgt, 0n, "rt_ffi_val_to_") : null),
                                                                                                                                                                    () => al_bool((xavAmirVecScratchSize(tgt) > 0n))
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

/** Strictly non-allocating rt_* helpers (verified via CFG fixed-point over src/xa_rt_*.aln) */
/** @returns {XaiStrSet} */
function xavRtStrictNoallocSet() {
  return xavBuildSetLoop([
    "rt_b_car",
    "rt_b_cdr",
    "rt_b_cadr",
    "rt_b_cddr",
    "rt_b_caar",
    "rt_b_cdar",
    "rt_b_null",
    "rt_b_not",
    "rt_b_pairp",
    "rt_b_symbolp",
    "rt_b_stringp",
    "rt_b_numberp",
    "rt_b_vecp",
    "rt_b_mapp",
    "rt_b_slicep",
    "rt_b_pidp",
    "rt_b_f64p",
    "rt_b_i64_vecp",
    "rt_b_f64_vecp",
    "rt_b_f32_vecp",
    "rt_b_i32_vecp",
    "rt_b_u8_vecp",
    "rt_b_functionp",
    "rt_b_futurep",
    "rt_b_string_length",
    "rt_b_vec_len",
    "rt_b_map_len",
    "rt_b_slice_len",
    "rt_b_i64_vec_len",
    "rt_b_f64_vec_len",
    "rt_b_f32_vec_len",
    "rt_b_i32_vec_len",
    "rt_b_u8_vec_len",
    "rt_b_len",
    "rt_b_length",
    "rt_b_char_code",
    "rt_b_char_code_at",
    "rt_b_string_ref",
    "rt_b_eq",
    "rt_b_equal",
    "rt_equal_bool",
    "rt_cmp",
    "rt_cmp_i",
    "rt_b_fx_add",
    "rt_b_fx_sub",
    "rt_b_fx_sub_v",
    "rt_b_fx_mul",
    "rt_b_fx_div",
    "rt_b_fx_mod",
    "rt_b_fx_lt",
    "rt_b_fx_gt",
    "rt_b_fx_le",
    "rt_b_fx_ge",
    "rt_b_fx_eq",
    "rt_b_lt",
    "rt_b_le",
    "rt_b_gt",
    "rt_b_ge",
    "rt_b_num_eq",
    "rt_b_fxand",
    "rt_b_fxor",
    "rt_b_fxxor",
    "rt_b_fxshl",
    "rt_b_fxshr",
    "rt_b_bytes_skip_ws",
    "rt_b_bytes_scan_atom",
    "rt_b_bytes_find_byte",
    "rt_b_bytes_u32_at",
    "rt_b_bytes_u16_at",
    "rt_b_bytes_u56_at",
    "rt_b_bytes_u16be_at",
    "rt_b_bytes_u32be_at",
    "rt_b_fxmulhi",
    "rt_w1d_val_to_low_u64",
    "rt_b_u64_add_carry",
    "rt_b_u64_sub_borrow",
    "rt_b_u64_eq",
    "rt_b_u64_lt",
    "rt_b_u64_le",
    "rt_b_u64_gt",
    "rt_b_u64_ge",
    "rt_b_i64_bit_raw",
    "rt_b_i64_popcnt",
    "rt_b_i64_ctz",
    "rt_b_i64_clz",
    "rt_b_bytes_byte",
    "rt_b_bytes_find_non_ascii",
    "rt_b_bytes_find_byte_in",
    "rt_b_crc32_ieee_str",
    "rt_b_crc32_ieee_u8_vec",
    "rt_b_adler32_update",
    "rt_b_adler32_combine",
    "rt_ext_bytes_len",
    "rt_ext_bytes_u8_at",
    "rt_ext_bytes_u16_at",
    "rt_ext_bytes_u32_at",
    "rt_ext_bytes_eq",
    "rt_ext_bytes_eq_str_at",
    "rt_ext_bytes_cmp_str_range",
    "rt_ext_bytes_crc32c",
    "rt_ext_bytes_f32_dot_at_u",
    "rt_ext_bytes_f32_l2_at_u",
    "rt_mut_bytes_len",
    "rt_mut_bytes_u8_at",
    "rt_mut_bytes_u16_at",
    "rt_mut_bytes_u32_at",
    "rt_mut_bytes_set_u8",
    "rt_mut_bytes_set_u16",
    "rt_mut_bytes_set_u32",
    "rt_mut_bytes_set_i64",
    "rt_mut_bytes_fill",
    "rt_mut_bytes_copy_from",
    "rt_mut_bytes_swizzle4",
    "rt_mut_bytes_color_conv",
    "rt_mut_bytes_png_unfilter",
    "rt_mut_bytes_yuv420_to_rgba",
    "rt_b_bytes_find_json_special",
    "rt_b_bytes_skip_json_ws",
    "rt_b_bytes_find_html_special",
    "rt_fma_soft_f64",
    "rt_fma_soft_f32",
    "rt_fmsub_soft_f64",
    "rt_fmsub_soft_f32",
    "rt_w1d_strbuf_writable",
    "rt_w1d_in_nursery",
    "rt_w1d_vec_writable",
    "rt_w1d_hash_seed",
    "rt_x64_wr_slow",
    "rt_b_i32_vec_ref",
    "rt_b_u8_vec_ref",
    "rt_b_u8_vec_u16_at",
    "rt_b_u8_vec_u32_at",
    "rt_b_u8_vec_u56_at",
    "rt_b_u8_vec_find",
    "rt_b_u8_vec_sum",
    "rt_b_nth",
    "rt_b_assoc",
    "rt_b_member",
    "rt_b_f64_vec_sum_u",
    "rt_b_f64_vec_dot_u",
    "rt_b_map_get",
    "rt_b_map_has",
    "rt_b_map_get_raw",
    "rt_b_map_has_raw",
    "rt_b_map_get_sym_raw",
    "rt_b_map_has_sym_raw",
    "rt_b_map_get_id_sub",
    "rt_b_map_get_str_sub",
    "rt_map_get_str_range",
    "rt_b_string_eq_at",
    "rt_b_string_find",
    "rt_b_slice_ref",
    "rt_b_slice_eq",
    "rt_str_range_eq",
    "rt_b_f64_eq",
    "rt_b_f64_lt",
    "rt_b_f64_gt",
    "rt_f64_unbox",
    "rt_f64_from_i64_u",
    "rt_f64_both",
    "rt_big_cmp_abs",
    "rt_crc32c_hw",
    "rt_el_core",
    "rt_ryu_ent_mv",
    "rt_slice_chk",
    "rt_sha256_blocks_shani",
    "rt_sha1_blocks_shani",
    "rt_ffi_find_json_special",
    "rt_ffi_skip_json_ws",
    "rt_ffi_span_eq",
    "rt_ffi_memeq",
    "rt_ffi_copy_at",
    "rt_ffi_memcpy",
    "rt_ffi_read_u8",
    "rt_ffi_write_u8",
    "rt_ffi_read_i64_fx",
    "rt_ffi_read_i32",
    "rt_ffi_read_u32",
    "rt_ffi_write_i32",
    "rt_ffi_write_i64",
    "rt_ffi_write_f64",
    "rt_ffi_write_f32",
    "rt_ffi_read_u32_be",
    "rt_ffi_write_u32_be",
    "rt_ffi_write_u64_be",
    "rt_ffi_f64_dot_ptr_u",
    "rt_ffi_scan_copy_json_str",
    "rt_ffi_parse_i64_to",
    "rt_ffi_parse_f64_to",
    "rt_ffi_read_leb128_to",
    "rt_ffi_read_zigzag_to",
    "rt_ffi_read_zigzag_array",
    "rt_ffi_write_i64_dec",
    "rt_ffi_write_leb128",
    "rt_ffi_write_zigzag",
    "rt_ffi_write_zigzag_from",
    "rt_ffi_write_zigzag_array",
    "rt_val_to_i64",
    "rt_val_to_raw_i64",
    "rt_rem_slot",
    "rt_cell_set",
    "rt_sandbox_tick",
    "rt_sb_chk_cap",
    "rt_tail_guard_chk",
    "rt_arena_unwind_to",
    "rt_arena_unwind_to_depth",
    "rt_fma_soft_f64",
    "rt_fma_soft_f32",
    "rt_fmsub_soft_f64",
    "rt_fmsub_soft_f32",
    "rt_fma_soft_v2f64",
    "rt_fma_soft_v4f32",
    "rt_f16_to_f32",
    "rt_f32_to_f16",
    "rt_f16_widen_v",
    "rt_f16_narrow_v",
    "rt_soft_f64_floor",
    "rt_soft_f64_ceil",
    "rt_soft_f64_trunc",
    "rt_soft_f64_round"
  ], new Map());
}

/**
 * Decode an uncounted no-heap-regs `[rbp - 8]` tag `0x5A5A5A00 | (q12 << 4) | q13` into its 8-bit `(q12<<4)|q13`
 * payload (with `q12`/`q13` in `{0, 2..6}`, at least one non-zero and distinct), or `0` for any other immediate.
 */
/** @param {bigint} imm @returns {bigint} */
function xavAmirNhrHdrMeta(imm) {
  if ((!((imm >> 8n) === 5921370n))) {
    return 0n;
  } else {
    const q12 = ((imm >> 4n) & 15n);
    const q13 = (imm & 15n);
    const ok12 = (al_bool((q12 === 0n)) || (al_bool((q12 >= 2n)) && al_bool((q12 <= 6n))));
    const ok13 = (al_bool((q13 === 0n)) || (al_bool((q13 >= 2n)) && al_bool((q13 <= 6n))));
    if ((al_truthy(ok12) &&
      al_truthy(ok13) &&
      ((q12 > 0n) || (q13 > 0n)) &&
      ((q12 === 0n) || (q13 === 0n) || (!(q12 === q13))))) {
      return (imm & 255n);
    } else {
      return 0n;
    }
  }
}

/** Leaf rt_* helpers proven to ONLY write rax(0) (preserve all other GPRs and all XMM0..15) */
/** @returns {XaiStrSet} */
function xavRtRaxOnlySet() {
  return xavBuildSetLoop([
    "rt_b_car",
    "rt_b_cdr",
    "rt_b_vec_len",
    "rt_b_map_len",
    "rt_b_slice_len",
    "rt_b_string_length",
    "rt_b_i64_vec_len",
    "rt_b_f64_vec_len",
    "rt_b_char_code",
    "rt_sandbox_tick",
    "rt_sb_chk_cap"
  ], new Map());
}

/**
 * rt_* helpers proven to clobber only (rax, rcx, rdx, rsi) and preserve r8..r11 + XMM0..15
 * (rt_cmp / rt_cmp_i: the O1 branch codegen keeps chained-compare operands in r8..r11 across the call; the integer,
 * BigInt and dynamic boxed-f64 slow paths touch only rax/rcx/rdx and the f64 wrappers save and restore the rest.)
 */
/** @returns {XaiStrSet} */
function xavRtCcaPreserveSet() {
  return xavBuildSetLoop(["rt_b_char_code_at", "rt_b_string_ref", "rt_cmp", "rt_cmp_i"], new Map());
}

/**
 * Audited allowlist of rt_* helpers proven XMM-preserving (xmm_clob == 0 across all returning
 * paths in src/xa_rt_*.aln). Any rt_* helper NOT listed here or in xav-rt-xmm-partial-map
 * fails closed and clobbers ALL xmm0..15 (65535)!
 */
/** @returns {XaiStrSet} */
function xavRtXmmPreserveSet() {
  return xavBuildSetLoop([
    "rt_alloc",
    "rt_gc",
    "rt_alloc_cell",
    "rt_alloc_clo",
    "rt_cons_slow",
    "rt_f64_box_slow",
    "rt_f64_xmm0_to_int",
    "rt_rem_slot",
    "rt_cell_set",
    "rt_val_to_i64",
    "rt_val_to_raw_i64",
    "rt_i64_to_val",
    "rt_intern_buf",
    "rt_cstr_to_num",
    "rt_slice_chk",
    "rt_sandbox_tick",
    "rt_sb_chk_cap",
    "rt_add2",
    "rt_sub2",
    "rt_mul2",
    "rt_div2",
    "rt_mod2",
    "rt_neg",
    "rt_cmp",
    "rt_cmp_i",
    "rt_b_add",
    "rt_b_sub",
    "rt_b_mul",
    "rt_b_fx_add",
    "rt_b_fx_sub",
    "rt_b_fx_sub_v",
    "rt_b_fx_mul",
    "rt_b_fx_div",
    "rt_b_fx_mod",
    "rt_b_fx_lt",
    "rt_b_fx_gt",
    "rt_b_fx_le",
    "rt_b_fx_ge",
    "rt_b_fx_eq",
    "rt_b_fxand",
    "rt_b_fxor",
    "rt_b_fxxor",
    "rt_b_fxshl",
    "rt_b_fxshr",
    "rt_b_eq",
    "rt_b_lt",
    "rt_b_gt",
    "rt_b_le",
    "rt_b_ge",
    "rt_b_num_eq",
    "rt_b_cons",
    "rt_b_car",
    "rt_b_cdr",
    "rt_b_cadr",
    "rt_b_cddr",
    "rt_b_caar",
    "rt_b_cdar",
    "rt_b_list",
    "rt_b_append",
    "rt_b_reverse",
    "rt_fbip_reverse",
    "rt_b_nth",
    "rt_b_null",
    "rt_b_not",
    "rt_b_pairp",
    "rt_b_symbolp",
    "rt_b_stringp",
    "rt_b_numberp",
    "rt_b_vecp",
    "rt_b_mapp",
    "rt_b_slicep",
    "rt_b_pidp",
    "rt_b_f64p",
    "rt_b_i64_vecp",
    "rt_b_f64_vecp",
    "rt_b_f32_vecp",
    "rt_b_i32_vecp",
    "rt_b_u8_vecp",
    "rt_b_functionp",
    "rt_b_futurep",
    "rt_b_len",
    "rt_b_length",
    "rt_b_elt",
    "rt_b_string_length",
    "rt_b_vec_len",
    "rt_b_map_len",
    "rt_b_slice_len",
    "rt_b_i64_vec_len",
    "rt_b_f64_vec_len",
    "rt_b_f32_vec_len",
    "rt_b_i32_vec_len",
    "rt_b_u8_vec_len",
    "rt_b_vec",
    "rt_b_vec_ref",
    "rt_b_vec_set",
    "rt_fbip_vec_set",
    "rt_b_i64_vec_make",
    "rt_b_i64_vec_from_list",
    "rt_b_i64_vec_ref",
    "rt_b_i64_vec_set",
    "rt_fbip_i64_vec_set",
    "rt_b_i64_vec_sum",
    "rt_b_i32_vec_make",
    "rt_b_i32_vec_from_list",
    "rt_b_i32_vec_ref",
    "rt_b_i32_vec_set",
    "rt_fbip_i32_vec_set",
    "rt_b_i32_vec_sum",
    "rt_b_u8_vec_make",
    "rt_b_u8_vec_from_list",
    "rt_b_u8_vec_ref",
    "rt_b_u8_vec_u16_at",
    "rt_b_u8_vec_u32_at",
    "rt_b_u8_vec_u56_at",
    "rt_b_u8_vec_set",
    "rt_fbip_u8_vec_set",
    "rt_b_u8_vec_sum",
    "rt_b_f64_vec_ref",
    "rt_b_char_code",
    "rt_b_char_code_at",
    "rt_b_string_ref",
    "rt_b_string_append",
    "rt_str_append2",
    "rt_b_string_downcase",
    "rt_b_string_join",
    "rt_b_string_eq_at",
    "rt_b_string_find",
    "rt_str_range_eq",
    "rt_b_substring",
    "rt_b_sub",
    "rt_b_slice",
    "rt_b_slice_eq",
    "rt_b_slice_ref",
    "rt_b_slice_to_string",
    "rt_b_slice_to_symbol",
    "rt_str_range_to_str",
    "rt_str_range_to_sym",
    "rt_b_string_to_number",
    "rt_b_number_to_string",
    "rt_b_string_to_symbol",
    "rt_b_symbol_to_string",
    "rt_b_sym",
    "rt_b_bytes_byte",
    "rt_b_bytes_concat",
    "rt_b_bytes_scan_atom",
    "rt_b_bytes_u32",
    "rt_b_bytes_u32_at",
    "rt_b_bytes_u64",
    "rt_b_bytes_u64_at",
    "rt_b_bytes_u16_at",
    "rt_b_bytes_u56_at",
    "rt_b_bytes_u16be_at",
    "rt_b_bytes_u32be_at",
    "rt_b_fxmulhi",
    "rt_w1d_val_to_low_u64",
    "rt_w1d_u64_to_val",
    "rt_w1d_i64_to_val",
    "rt_b_u64",
    "rt_b_u64_to_i64",
    "rt_b_u64_not",
    "rt_b_u64_bswap",
    "rt_b_u64_add",
    "rt_b_u64_sub",
    "rt_b_u64_mul",
    "rt_b_u64_mulhi",
    "rt_b_u64_div",
    "rt_b_u64_rem",
    "rt_b_u64_add_carry",
    "rt_b_u64_sub_borrow",
    "rt_b_u64_and",
    "rt_b_u64_or",
    "rt_b_u64_xor",
    "rt_b_u64_shl",
    "rt_b_u64_shr",
    "rt_b_u64_sar",
    "rt_b_u64_rotl",
    "rt_b_u64_rotr",
    "rt_b_u64_eq",
    "rt_b_u64_lt",
    "rt_b_u64_le",
    "rt_b_u64_gt",
    "rt_b_u64_ge",
    "rt_b_i64_bit_raw",
    "rt_b_i64_popcnt",
    "rt_b_i64_ctz",
    "rt_b_i64_clz",
    "rt_w1d_strbuf_writable",
    "rt_b_bytes_i64_at",
    "rt_b_bytes_patch_u32",
    "rt_b_bytes_write_file",
    "rt_b_make_map",
    "rt_b_map_get_sym_raw",
    "rt_b_map_get_id_sub",
    "rt_b_map_has_sym_raw",
    "rt_map_get_str_range",
    "rt_b_read_file",
    "rt_b_read_line",
    "rt_b_write_file",
    "rt_b_write_stdout",
    "rt_b_print_str",
    "rt_b_print_err_str",
    "rt_b_append_file",
    "rt_b_write_elf_raw",
    "rt_b_mmap_file",
    "rt_b_sys_argv",
    "rt_b_cli_args",
    "rt_b_sys_mkdir",
    "rt_b_sys_readdir",
    "rt_b_sys_rename",
    "rt_b_sys_stat",
    "rt_b_sys_lstat",
    "rt_b_sys_readlink",
    "rt_b_sys_getcwd",
    "rt_b_sys_time_ns",
    "rt_b_sys_wall_seconds",
    "rt_b_sys_unlink",
    "rt_b_self",
    "rt_b_send",
    "rt_b_make_pid",
    "rt_b_monitor",
    "rt_b_node_listen",
    "rt_b_unix_accept",
    "rt_b_unix_close",
    "rt_b_unix_connect",
    "rt_b_unix_listen",
    "rt_b_unix_read_line",
    "rt_b_unix_read_line_bounded",
    "rt_b_unix_write",
    "rt_b_unix_write_bounded",
    "rt_b_proc_spawn",
    "rt_b_proc_write",
    "rt_b_proc_read_line",
    "rt_b_proc_wait"
  ], new Map());
}

/**
 * Audited partial XMM clobber masks for rt_* helpers that touch a bounded subset of XMM/YMMs
 * (verified via fixed-point CFG audit of src/xa_rt_*.aln; axpy clobbers xmm0..8 = 511!)
 */
/** @returns {XaiStrIntMap} */
function xavRtXmmPartialMap() {
  const m0 = new Map();
  const m1 = xavBuildMaskMapLoop([
    "rt_equal_bool",
    "rt_b_equal",
    "rt_b_assoc",
    "rt_b_member",
    "rt_b_bytes_find_byte",
    "rt_b_u8_vec_find",
    "rt_b_map_get",
    "rt_b_map_get_raw",
    "rt_b_map_get_str_sub",
    "rt_b_map_has",
    "rt_b_map_has_raw",
    "rt_b_map_put",
    "rt_b_map_del",
    "rt_b_map_merge",
    "rt_b_map_from_pairs",
    "rt_fbip_map_put",
    "rt_b_recv",
    "rt_b_recv_timeout"
  ], 3n, m0);
  const m2 = xavBuildMaskMapLoop([
    "rt_b_f64",
    "rt_b_f64_i64",
    "rt_b_f64_add",
    "rt_b_f64_sub",
    "rt_b_f64_mul",
    "rt_b_f64_div",
    "rt_b_f64_sqrt",
    "rt_b_f64_floor",
    "rt_b_f64_ceil",
    "rt_b_f64_trunc",
    "rt_b_f64_eq",
    "rt_b_f64_lt",
    "rt_b_f64_gt",
    "rt_b_f64_to_int",
    "rt_b_f64_to_str",
    "rt_b_int",
    "rt_b_f64_vec_add",
    "rt_b_f64_vec_mul",
    "rt_b_f64_vec_set",
    "rt_fbip_f64_vec_set",
    "rt_b_f64_vec_scale",
    "rt_b_f64_vec_from_list",
    "rt_b_print",
    "rt_b_print_err",
    "rt_b_at",
    "rt_b_put",
    "rt_b_str",
    "rt_b_format_sexp"
  ], 15n, m1);
  const m3 = mapPut(mapPut(m2, "rt_b_f64_vec_sum", 31n), "rt_b_f64_vec_sum_u", 31n);
  const m4 = mapPut(mapPut(m3, "rt_b_f64_vec_dot", 63n), "rt_b_f64_vec_dot_u", 63n);
  const m5 = mapPut(m4, "rt_b_bytes_skip_ws", 255n);
  const m6 = mapPut(m5, "rt_b_f64_vec_axpy", 511n);
  const m7 = mapPut(m6, "rt_fbip_f64_vec_axpy", 511n);
  return xavBuildMaskMapLoop(["rt_b_sha256", "rt_b_hmac_sha256", "rt_b_node_connect"], 2047n, m7);
}

/** Tables record passed around: (list strict-noalloc-set rax-only-set cca-set xmm-preserve-set xmm-partial-map) */
/** @returns {readonly unknown[]} */
function xavMakeRtTables() {
  return [
    xavRtStrictNoallocSet(),
    xavRtRaxOnlySet(),
    xavRtCcaPreserveSet(),
    xavRtXmmPreserveSet(),
    xavRtXmmPartialMap()
  ];
}

/** Fallback k-step walk for legacy list-shaped runtime tables. */
// local
/** @param {bigint} k */
function xavRtTblList(rtTbls, k, dflt) {
  if ((!pairp(rtTbls))) {
    return dflt;
  } else if ((k <= 0n)) {
    return head(rtTbls);
  } else {
    return xavRtTblList(tail(rtTbls), al_wrap((k - 1n)), dflt);
  }
}

/** Slot `k` of the runtime tables record (O(1) on vec `tbls`, k-step walk on legacy list `rt-tbls`), or `dflt`. */
/** @param {bigint} k */
function xavRtTbl(rtTbls, k, dflt) {
  if (vecp(rtTbls)) {
    if (((k >= 0n) && (k < al_len(rtTbls)))) {
      return al_at(rtTbls, k);
    } else {
      return dflt;
    }
  } else {
    return xavRtTblList(rtTbls, k, dflt);
  }
}

/** Return true if `fn-name` is in `mir-nhr` (O(1) cached slot 18 on per-fn vec `rt-tbls`, else map lookup). */
/** @param {string} fnName @returns {boolean} */
function xavRtInNhrP(rtTbls, fnName) {
  if ((vecp(rtTbls) && (al_len(rtTbls) >= 22n))) {
    return al_at(rtTbls, 18n);
  } else {
    const mnhr = xavRtTbl(rtTbls, 5n, null);
    return (al_bool((!(mnhr === null))) && al_bool(mnhr.has(fnName)));
  }
}

/** Return true if `fn-name` is a bound AIR-L `raw-mv` function (O(1) cached slot 19 on per-fn vec `rt-tbls`). */
/** @param {string} fnName @returns {boolean} */
function xavRtInRawMvP(rtTbls, fnName) {
  if ((vecp(rtTbls) && (al_len(rtTbls) >= 22n))) {
    return al_at(rtTbls, 19n);
  } else {
    const rm = xavRtTbl(rtTbls, 16n, null);
    return (al_bool((!(rm === null))) && al_bool(rm.has(fnName)));
  }
}

/** Return true if `fn-name` is in `mir-ipra` (O(1) cached slot 21 on per-fn vec `rt-tbls`). */
/** @param {string} fnName @returns {boolean} */
function xavRtInIpraP(rtTbls, fnName) {
  if ((vecp(rtTbls) && (al_len(rtTbls) >= 22n))) {
    return al_at(rtTbls, 21n);
  } else {
    const mp = xavRtTbl(rtTbls, 13n, null);
    return (al_bool((!(mp === null))) && al_bool(mp.has(fnName)));
  }
}

/** Convert a register index 0..15 into its single-bit 16-bit mask. */
/** @param {bigint} r @returns {bigint} */
function xavBit(r) {
  return al_wrap((1n << (r & 63n)));
}

/** Normalize a callee label: strip "$u" suffix so xfn_12$u resolves to xfn_12 */
function xavNormCalleeFn(lbl) {
  if ((stringp(lbl) && al_truthy(xavStrEndsWithP(lbl, "$u")))) {
    return al_sub(lbl, 0n, al_wrap((al_len(lbl) - 2n)));
  } else {
    return lbl;
  }
}

/**
 * True for an indirect call, a direct user-function call, or a closure dispatcher that runs the callee and
 * forwards its multi-value return registers (rt_b_funcall tail-jumps into rt_call_clo; rt_b_apply into its apply loop).
 */
/** @returns {boolean} */
function xavMvUserCallP(lbl) {
  return (
    al_bool((lbl === null)) ||
    (
      al_equal(lbl, "rt_call_clo") ||
      (
        al_equal(lbl, "rt_b_apply") ||
        (al_equal(lbl, "rt_b_funcall") || al_bool((!(al_truthy(xavStrStartsWithP(lbl, "rt_"))))))
      )
    )
  );
}

/** Returns (values gpr-set-clob gpr-clear-clob xmm-set-clob xmm-clear-clob) for a call target */
/** @param {XaiStrIntMap} fnMvMin @returns {[bigint, bigint, bigint, bigint]} */
function xavCallClobberMasks(lbl, rtTbls, fnMvMin) {
  const raxOnly = (vecp(rtTbls) ? al_at(rtTbls, 1n) : nth(1n, rtTbls));
  const ccaSet = (vecp(rtTbls) ? al_at(rtTbls, 2n) : nth(2n, rtTbls));
  const xmmPres = (vecp(rtTbls) ? al_at(rtTbls, 3n) : nth(3n, rtTbls));
  const xmmPart = (vecp(rtTbls) ? al_at(rtTbls, 4n) : nth(4n, rtTbls));
  if (al_truthy(xavMvUserCallP(lbl))) {
    const isF64abi = (stringp(lbl) ? xavStrEndsWithP(lbl, "$f64") : null);
    const mvn0 = (
      ((!(lbl === null)) && (!(al_truthy(xavStrStartsWithP(lbl, "rt_")))))
        ? al_map_get_or(fnMvMin, xavNormCalleeFn(lbl), 1n)
        : 1n
    );
    const mvn = ((mvn0 > 4n) ? 1n : mvn0);
    const gclr = ((mvn >= 4n) ? 263n : ((mvn === 3n) ? 7n : ((mvn === 2n) ? 5n : 1n)));
    const gset = (4038n & (gclr ^ 65535n));
    if (al_truthy(isF64abi)) {
      return [4039n, 0n, 65534n, 1n];
    } else {
      return [gset, gclr, 65535n, 0n];
    }
  } else if (al_equal(lbl, "rt_apply_tp")) {
    return [3014n, 1025n, 65535n, 0n];
  } else if (al_equal(lbl, "rt_x64_wr_slow")) {
    return [2048n, 1024n, 0n, 0n];
  } else if (raxOnly.has(lbl)) {
    return [0n, 1n, 0n, 0n];
  } else if (ccaSet.has(lbl)) {
    return [70n, 1n, 0n, 0n];
  } else if (xmmPres.has(lbl)) {
    return [4038n, 1n, 0n, 0n];
  } else if (xmmPart.has(lbl)) {
    return [4038n, 1n, (xmmPart.get(lbl) ?? null), 0n];
  } else if ((xavAmirVecScratchSize(lbl) > 0n)) {
    return [4038n, 65537n, 65535n, 0n];
  } else {
    return [4038n, 1n, 65535n, 0n];
  }
}

/** Check that an operand is a valid x86-64 GPR/XMM/YMM register index in 0..15 (an exact fixnum, never an f64). */
/** @returns {boolean} */
function xavRegOkP(x) {
  return (al_truthy(fixnump(x)) ? (al_bool((x >= 0n)) && al_bool((x <= 15n))) : null);
}

/** Check that a displacement or immediate is an exact integer (never an f64) fitting in a signed 32-bit integer. */
/** @returns {boolean} */
function xavI32OkP(x) {
  return (al_truthy(fixnump(x)) ? (al_bool((x >= -2147483648n)) && al_bool((x <= 2147483647n))) : null);
}

/** Check that a 64-bit immediate is an exact integer (never an f64) within signed/unsigned 64-bit bounds. */
/** @returns {boolean} */
function xavI64OkP(x) {
  return (
    numberp(x) &&
    (
      al_bool((!f64p(x))) &&
      (al_bool((x >= -9223372036854775808n)) && al_bool((x <= 18446744073709551615n)))
    )
  );
}

/** Check exact arity and register/immediate classes for the W13-D numeric MIR forms. */
/** @param {string} fnName @param {bigint} idx @param {bigint} op @param {bigint} alen @returns {(string | null)} */
function xavCheckFpxInst(ins, fnName, idx, op, alen) {
  const s = xavI2(ins);
  const u = xavI3(ins);
  const ok = (
    al_truthy(xavRegOkP(xavI1(ins)))
      ? (() => {
        switch (op) {
          case 215n:
          case 216n:
          {
            return ((alen === 4n) ? (al_truthy(xavRegOkP(s)) ? xavRegOkP(u) : null) : null);
          }
          case 220n:
          {
            return (
              (alen === 3n)
                ? (al_truthy(fixnump(s)) ? (al_bool((s >= 0n)) && al_bool((s <= 255n))) : null)
                : null
            );
          }
          case 221n:
          case 223n:
          {
            return (
              (alen === 4n)
                ? (
                  al_truthy(xavRegOkP(s))
                    ? (al_truthy(fixnump(u)) ? (al_bool((u >= 0n)) && al_bool((u <= 255n))) : null)
                    : null
                )
                : null
            );
          }
          case 226n:
          {
            return (
              (alen === 4n)
                ? (al_truthy(xavRegOkP(s)) ? (al_truthy(fixnump(u)) ? al_bool((u === 0n)) : null) : null)
                : null
            );
          }
          default:
          {
            return ((alen === 3n) ? xavRegOkP(s) : null);
          }
        }
      })()
      : null
  );
  if (al_truthy(ok)) {
    return null;
  } else {
    return (fnName + "@" + al_str(idx) + ": invalid numeric SIMD operand in op " + al_str(op));
  }
}

/** Check that a branch, call, or RIP-relative label operand is a non-empty string or numeric ID. */
/** @returns {boolean} */
function xavLblOperandOkP(x) {
  return ((stringp(x) && al_bool((al_len(x) > 0n))) || numberp(x));
}

/** Analysis 1: validate opcode range 0..139, arity, register/immediate bounds, SIB rsp-index ban, and label targets. */
/** @template V @param {string} fnName @param {bigint} idx @param {ReadonlyMap<string, V>} localLbls @param {XaiStrSet} fnEntries */
function xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries) {
  if ((!pairp(ins))) {
    return (fnName + "@" + al_str(idx) + ": instruction is not a list");
  } else {
    const op = head(ins);
    const alen = xavListLen(ins);
    if (((!numberp(op)) || (op < 0n) || ((op > 139n) && (!(op === 142n))))) {
      return (fnName + "@" + al_str(idx) + ": opcode out of range 0..139 (or 142): " + al_str(op));
    } else {
      switch (op) {
        case 0n:
        {
          if ((!((alen === 2n) && al_truthy(xavLblOperandOkP(nth(1n, ins)))))) {
            return (fnName + "@" + al_str(idx) + ": malformed label inst");
          } else {
            const lbl = nth(1n, ins);
            if ((stringp(lbl) && al_truthy(xavStrStartsWithP(lbl, "rt_")))) {
              return (fnName + "@" + al_str(idx) + ": forbidden rt_* label definition in user/std IR: " + lbl);
            } else if ((stringp(lbl) &&
              (al_truthy(xavStrEndsWithP(lbl, "$u")) ||
                al_truthy(xavStrEndsWithP(lbl, "_body")) ||
                al_truthy(xavStrEndsWithP(lbl, "_ret")) ||
                al_truthy(xavIsTgSublabelP(lbl))) &&
              (!(al_equal(lbl, fnName) ||
                al_equal(lbl, (fnName + "$u")) ||
                al_equal(lbl, (fnName + "_body")) ||
                al_equal(lbl, (fnName + "_ret")) ||
                al_truthy(xavStrStartsWithP(lbl, (fnName + "_tg"))))))) {
              return (fnName + "@" + al_str(idx) + ": foreign sublabel inside " + fnName + ": " + lbl);
            } else {
              return null;
            }
          }
        }
        case 1n:
        case 22n:
        case 23n:
        case 24n:
        case 25n:
        case 26n:
        case 27n:
        case 28n:
        case 263n:
        case 29n:
        case 30n:
        case 37n:
        case 56n:
        case 69n:
        case 78n:
        case 79n:
        case 80n:
        case 82n:
        case 83n:
        case 84n:
        case 85n:
        case 86n:
        case 87n:
        case 88n:
        case 89n:
        case 90n:
        case 91n:
        case 92n:
        case 93n:
        case 94n:
        case 99n:
        case 100n:
        case 101n:
        case 102n:
        case 116n:
        case 117n:
        case 118n:
        case 119n:
        case 132n:
        case 133n:
        case 139n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid reg-reg operand in op " + al_str(op));
          }
        }
        case 2n:
        case 14n:
        case 38n:
        case 81n:
        case 95n:
        case 97n:
        case 106n:
        case 111n:
        case 114n:
        case 121n:
        case 126n:
        case 127n:
        case 134n:
        case 135n:
        case 261n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavI32OkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid reg-mem operand/disp in op " + al_str(op));
          }
        }
        case 3n:
        case 39n:
        case 72n:
        case 73n:
        case 74n:
        case 96n:
        case 98n:
        case 107n:
        case 115n:
        case 122n:
        case 128n:
        case 136n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavI32OkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid mem-reg operand/disp in op " + al_str(op));
          }
        }
        case 4n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavI64OkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid mov-ri operand/imm64");
          }
        }
        case 5n:
        case 6n:
        {
          if ((!((alen === 3n) && al_truthy(xavValidCcP(xavI1(ins))) && al_truthy(xavLblOperandOkP(xavI2(ins)))))) {
            return (fnName + "@" + al_str(idx) + ": invalid jcc condition/label in op " + al_str(op));
          } else {
            const tgt = xavI2(ins);
            const k = xavLblKey(tgt);
            if ((localLbls.has(k) || al_truthy(xavTrapLabelP(tgt)))) {
              return null;
            } else {
              return (fnName + "@" + al_str(idx) + ": jcc target neither local nor known trap: " + al_str(tgt));
            }
          }
        }
        case 7n:
        case 8n:
        {
          if ((!((alen === 2n) && al_truthy(xavLblOperandOkP(xavI1(ins)))))) {
            return (fnName + "@" + al_str(idx) + ": invalid jmp label in op " + al_str(op));
          } else {
            const tgt = xavI1(ins);
            const k = xavLblKey(tgt);
            if ((localLbls.has(k) ||
              fnEntries.has(k) ||
              (stringp(tgt) && al_truthy(stringEqAt(tgt, 0n, "rt_"))))) {
              return null;
            } else {
              return (fnName + "@" + al_str(idx) + ": jmp target neither local nor valid fn entry/rt_*: " + al_str(tgt));
            }
          }
        }
        case 9n:
        {
          if ((!((alen === 2n) && al_truthy(xavLblOperandOkP(xavI1(ins)))))) {
            return (fnName + "@" + al_str(idx) + ": invalid call label");
          } else {
            const tgt = xavI1(ins);
            const k = xavLblKey(tgt);
            if ((fnEntries.has(k) || (stringp(tgt) && al_truthy(stringEqAt(tgt, 0n, "rt_"))))) {
              return null;
            } else {
              return (fnName + "@" + al_str(idx) + ": call target not a valid fn entry or rt_* helper: " + al_str(tgt));
            }
          }
        }
        default:
        {
          return xavCheckInstOperands(ins, fnName, idx, op, alen);
        }
      }
    }
  }
}

/** Analysis 1 operand checks for immediate ALU, rip-relative, push/pop, shift/rotate and SIB opcodes. */
// local
/** @param {string} fnName @param {bigint} idx @param {bigint} alen */
function xavCheckInstOperands(ins, fnName, idx, op, alen) {
  switch (op) {
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 31n:
    case 32n:
    case 33n:
    case 70n:
    {
      if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavI32OkP(xavI2(ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid alu/gs imm32 operand in op " + al_str(op));
      }
    }
    case 15n:
    case 16n:
    {
      if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavLblOperandOkP(xavI2(ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid rip-load operand in op " + al_str(op));
      }
    }
    case 17n:
    {
      if (((alen === 3n) && al_truthy(xavLblOperandOkP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid mov-ripr operand");
      }
    }
    case 18n:
    case 19n:
    case 57n:
    case 58n:
    case 59n:
    case 60n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 67n:
    case 138n:
    case 207n:
    case 235n:
    case 236n:
    case 238n:
    {
      if (((alen === 2n) && al_truthy(xavRegOkP(xavI1(ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid unary reg operand in op " + al_str(op));
      }
    }
    case 20n:
    {
      if (((alen === 2n) && al_truthy(xavI32OkP(xavI1(ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid push-i imm32");
      }
    }
    case 21n:
    case 50n:
    case 51n:
    case 52n:
    case 53n:
    case 54n:
    case 55n:
    case 68n:
    case 75n:
    case 103n:
    case 104n:
    case 105n:
    case 227n:
    case 228n:
    case 229n:
    case 230n:
    case 231n:
    case 232n:
    case 233n:
    case 234n:
    case 237n:
    case 243n:
    case 244n:
    {
      if ((alen === 1n)) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": unexpected operands on 0-arg op " + al_str(op));
      }
    }
    case 34n:
    case 35n:
    case 36n:
    {
      if (((alen === 3n) &&
        al_truthy(xavRegOkP(xavI1(ins))) &&
        numberp(xavI2(ins)) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 63n))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": shift immediate out of 0..63 in op " + al_str(op));
      }
    }
    case 137n:
    {
      if (((alen === 3n) &&
        al_truthy(xavRegOkP(xavI1(ins))) &&
        numberp(xavI2(ins)) &&
        (xavI2(ins) >= 0n) &&
        (xavI2(ins) <= 31n))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": rotate immediate out of 0..31 in op 137");
      }
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    {
      if ((!((alen === 4n) &&
        al_truthy(xavRegOkP(nth(1n, ins))) &&
        al_truthy(xavRegOkP(nth(2n, ins))) &&
        al_truthy(xavRegOkP(nth(3n, ins)))))) {
        return (fnName + "@" + al_str(idx) + ": invalid SIB load regs in op " + al_str(op));
      } else if ((nth(3n, ins) === 4n)) {
        return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + al_str(op));
      } else {
        return null;
      }
    }
    case 41n:
    case 43n:
    case 45n:
    {
      if ((!((alen === 4n) &&
        al_truthy(xavRegOkP(nth(1n, ins))) &&
        al_truthy(xavRegOkP(nth(2n, ins))) &&
        al_truthy(xavRegOkP(nth(3n, ins)))))) {
        return (fnName + "@" + al_str(idx) + ": invalid SIB store regs in op " + al_str(op));
      } else if ((nth(2n, ins) === 4n)) {
        return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + al_str(op));
      } else {
        return null;
      }
    }
    default:
    {
      return xavCheckInstOperandsB(ins, fnName, idx, op, alen);
    }
  }
}

/** Analysis 1 operand checks for mov-mi64, data pseudo-ops, gs:/cmov/imul-rri and VEX opcodes; others are unhandled. */
// local
/** @param {string} fnName @param {bigint} idx @param {bigint} alen */
function xavCheckInstOperandsB(ins, fnName, idx, op, alen) {
  switch (op) {
    case 142n:
    {
      if (((alen === 4n) &&
        al_truthy(xavRegOkP(nth(1n, ins))) &&
        al_truthy(xavI32OkP(nth(2n, ins))) &&
        al_truthy(xavI32OkP(nth(3n, ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid mov-mi64 operand");
      }
    }
    case 46n:
    {
      if (((alen === 2n) && numberp(nth(1n, ins)))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid quad-data");
      }
    }
    case 47n:
    {
      if (((alen === 2n) && al_truthy(xavLblOperandOkP(nth(1n, ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid quad-label");
      }
    }
    case 48n:
    {
      if (((alen === 2n) && (stringp(nth(1n, ins)) || (numberp(nth(1n, ins)) && (nth(1n, ins) >= 0n))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid ascii pseudo");
      }
    }
    case 49n:
    {
      if (((alen === 2n) && numberp(nth(1n, ins)) && (nth(1n, ins) >= 0n))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid zero-bytes pseudo");
      }
    }
    case 71n:
    {
      if (((alen === 3n) && al_truthy(xavI32OkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid mov-gsr operand");
      }
    }
    case 76n:
    {
      if (((alen === 4n) &&
        al_truthy(xavValidCcP(nth(1n, ins))) &&
        al_truthy(xavRegOkP(nth(2n, ins))) &&
        al_truthy(xavRegOkP(nth(3n, ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid cmovcc operand");
      }
    }
    case 77n:
    {
      if (((alen === 4n) &&
        al_truthy(xavRegOkP(nth(1n, ins))) &&
        al_truthy(xavRegOkP(nth(2n, ins))) &&
        al_truthy(xavI32OkP(nth(3n, ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid imul-rri operand");
      }
    }
    case 108n:
    case 109n:
    case 110n:
    case 113n:
    case 123n:
    case 124n:
    case 125n:
    case 129n:
    case 130n:
    case 131n:
    {
      if ((((alen === 4n) ||
          ((alen === 5n) && ((op === 110n) || (op === 125n)) && al_equal(nth(4n, ins), 0n))) &&
        al_truthy(xavRegOkP(nth(1n, ins))) &&
        al_truthy(xavRegOkP(nth(2n, ins))) &&
        al_truthy(xavRegOkP(nth(3n, ins))))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid VEX yyy operand in op " + al_str(op));
      }
    }
    case 112n:
    {
      if (((alen === 4n) &&
        al_truthy(xavRegOkP(nth(1n, ins))) &&
        al_truthy(xavRegOkP(nth(2n, ins))) &&
        numberp(nth(3n, ins)) &&
        (nth(3n, ins) >= 0n) &&
        (nth(3n, ins) <= 255n))) {
        return null;
      } else {
        return (fnName + "@" + al_str(idx) + ": invalid vextractf128 operand/imm8");
      }
    }
    default:
    {
      return (fnName + "@" + al_str(idx) + ": unhandled opcode " + al_str(op));
    }
  }
}

/** Recognize param-type-guard sublabel "<fn>_tg<digits>" */
/** @param {string} lbl @returns {boolean} */
function xavIsTgSublabelP(lbl) {
  const pos = stringFind(lbl, "_tg", 0n);
  if ((pos < 0n)) {
    return null;
  } else {
    const after = al_wrap((pos + 3n));
    const n = al_len(lbl);
    return ((after < n) ? xavAllDigitsP(lbl, after, n) : null);
  }
}

/**
 * Index function instructions into map (idx -> ins), lbl-to-idx map, local-lbls list, block-starts set
 * Return true if an instruction terminates a basic block (branch, jump, ret, jmp-r, or trap call).
 */
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavIsTermInstP(ins) {
  const op = head(ins);
  return (
    (op === 5n)
      ? true
      : (
        (op === 6n)
          ? true
          : (
            (op === 7n)
              ? true
              : (
                (op === 8n)
                  ? true
                  : (
                    (op === 21n)
                      ? true
                      : (
                        (op === 60n)
                          ? true
                          : ((op === 9n) ? (pairp(tail(ins)) ? xavTrapLabelP(xavI1(ins)) : null) : null)
                      )
                  )
              )
          )
      )
  );
}

/**
 * True when MIR instruction `ins` (opcode `op`) can consume unsigned upper bounds: a jump-table dispatch or table
 * address (`lea-rip` of an `xjtbl_*` label, whose loads are bounded), a staged-array call, or a multi-value count store.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @returns {boolean} */
function xavInstNeedsUbndP(ins, op) {
  if ((op === 60n)) {
    return true;
  } else if ((op === 15n)) {
    const l = xavI2(ins);
    return (stringp(l) ? xavStrContainsP(l, "xjtbl_") : null);
  } else if ((op === 71n)) {
    return al_equal(xavI1(ins), 216n);
  } else if ((((op === 5n) || (op === 6n)) && pairp(tail(ins)) && pairp(tail(tail(ins))))) {
    const tgt = xavI2(ins);
    return (
      stringp(tgt)
        ? (
          al_equal(tgt, "rt_call_clo")
            ? true
            : (al_equal(tgt, "rt_f16_widen_v") ? true : xavRtVariadicNameP(tgt))
        )
        : null
    );
  } else if ((((op === 7n) || (op === 8n) || (op === 9n)) && pairp(tail(ins)))) {
    const tgt = xavI1(ins);
    return (
      stringp(tgt)
        ? (
          al_equal(tgt, "rt_call_clo")
            ? true
            : (al_equal(tgt, "rt_f16_widen_v") ? true : xavRtVariadicNameP(tgt))
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * True when MIR instruction `ins` (opcode `op`) can read `cd.ptr60` or distinguish `'nfx` from `'nfx-nil`
 * (`cmp-ri`, whose `r != 7` edge clears a nil-only `nfx` (xav-nonnil-guard-edge), `and-rr`, non-tag `and-ri`, lock RMW,
 * GPR->XMM, XMM/YMM loads, `mov-ripr`, writable-TC `mov-gsr`, or `'tcb` base load `gs:[0]`).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @returns {boolean} */
function xavInstNeedsPtr60P(ins, op) {
  switch (op) {
    case 10n:
    case 17n:
    case 26n:
    case 72n:
    case 73n:
    case 74n:
    case 79n:
    case 81n:
    case 92n:
    case 95n:
    case 97n:
    case 106n:
    case 111n:
    case 114n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 171n:
    case 259n:
    {
      return true;
    }
    case 31n:
    {
      return (
        pairp(tail(ins))
          ? (
            (!(al_equal(xavI1(ins), 4n)))
              ? (
                pairp(tail(tail(ins)))
                  ? (() => {
                    const imm = xavI2(ins);
                    return al_bool((!(numberp(imm) && (imm >= 0n) && (imm <= 7n))));
                  })()
                  : null
              )
              : null
          )
          : null
      );
    }
    case 70n:
    {
      return (pairp(tail(ins)) && (pairp(tail(tail(ins))) && al_equal(xavI2(ins), 0n)));
    }
    case 71n:
    {
      return (
        pairp(tail(ins))
          ? (() => {
            const off = xavI1(ins);
            return (
              numberp(off) &&
              (
                (al_bool((off < 232n)) && al_bool((al_wrap((off + 8n)) > 216n))) ||
                (al_bool((off < 336n)) && al_bool((al_wrap((off + 8n)) > 328n)))
              )
            );
          })()
          : null
      );
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True when MIR instruction `ins` (opcode `op`) reads the closure CFI or fuel state of Section 9d (a static CFI sink):
 * an indirect call or jump, a sandbox fuel store, or a direct transfer to a closure-taking runtime routine
 * (xav-amir-cfi-rt-kind). A function with no such sink and no direct transfer into an r10-reading closure body is
 * verified with fail-closed constant CFI slots (xav-amir-verify-fn), so no CFI word is computed for it.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @returns {boolean} */
function xavInstNeedsCfiP(ins, op) {
  switch (op) {
    case 59n:
    case 60n:
    {
      return true;
    }
    case 71n:
    {
      return (pairp(tail(ins)) && al_equal(xavI1(ins), 328n));
    }
    case 5n:
    case 6n:
    {
      return (pairp(tail(ins)) && (pairp(tail(tail(ins))) && al_bool((xavAmirCfiRtKind(xavI2(ins)) > 0n))));
    }
    case 7n:
    case 8n:
    case 9n:
    {
      return (pairp(tail(ins)) && al_bool((xavAmirCfiRtKind(xavI1(ins)) > 0n)));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Single-pass CFG builder: builds flat block-range vector `(cons start end)`, block count, `l2b`, label list, packed
 * need bits (bit 0 = `need-ubnd`, bit 1 = `need-ptr60`, bit 2 = the static CFI sink flag `need-cfi`,
 * xav-inst-needs-cfi-p), the user function entries whose exact address a lea-rip takes (`erefs`) and the
 * `(idx . lbl)` static closure records it takes (`crefs`, xav-sclo-roots), without intermediate
 * `bstarts`/`l2i`/`i2b` sorting.
 */
/** @param {readonly unknown[]} insts @param {bigint} idx @param {bigint} curStart @param {bigint} nb @param {boolean} prevTerm @param {readonly unknown[]} bacc @param {XaiStrIntMap} l2b @param {readonly unknown[]} llist @param {bigint} nfBits @param {readonly unknown[]} erefs @param {readonly unknown[]} crefs @returns {readonly unknown[]} */
function xavIndexFnLoop(insts, idx, curStart, nb, prevTerm, bacc, l2b, llist, nfBits, erefs, crefs) {
  if ((insts === null)) {
    const hasTail = al_bool((curStart < idx));
    const bacc2 = (al_truthy(hasTail) ? cons(cons(curStart, idx), bacc) : bacc);
    const nb2 = (al_truthy(hasTail) ? al_wrap((nb + 1n)) : nb);
    return [
      idx,
      vec(...reverse(bacc2)),
      nb2,
      l2b,
      reverse(llist),
      al_bool((!((nfBits & 1n) === 0n))),
      al_bool((!((nfBits & 2n) === 0n))),
      al_bool((!((nfBits & 4n) === 0n))),
      erefs,
      crefs
    ];
  } else {
    const ins = head(insts);
    const op = head(ins);
    const isLbl = (al_bool((op === 0n)) && pairp(tail(ins)));
    const newBlk = ((idx > curStart) ? (al_truthy(isLbl) ? isLbl : prevTerm) : null);
    const bacc1 = (al_truthy(newBlk) ? cons(cons(curStart, idx), bacc) : bacc);
    const nb1 = (al_truthy(newBlk) ? al_wrap((nb + 1n)) : nb);
    const cs1 = (al_truthy(newBlk) ? idx : curStart);
    const l2b1 = (al_truthy(isLbl) ? mapPut(l2b, xavLblKey(xavI1(ins)), nb1) : l2b);
    const llist1 = (al_truthy(isLbl) ? cons(xavI1(ins), llist) : llist);
    const termP = xavIsTermInstP(ins);
    const nf1 = ((((nfBits & 1n) === 0n) && al_truthy(xavInstNeedsUbndP(ins, op))) ? (nfBits | 1n) : nfBits);
    const nf2 = ((((nf1 & 2n) === 0n) && al_truthy(xavInstNeedsPtr60P(ins, op))) ? (nf1 | 2n) : nf1);
    const nf3 = ((((nf2 & 4n) === 0n) && al_truthy(xavInstNeedsCfiP(ins, op))) ? (nf2 | 4n) : nf2);
    const lrip = (al_bool((op === 15n)) && (pairp(tail(ins)) && (pairp(tail(tail(ins))) && stringp(xavI2(ins)))));
    const er1 = (
      (al_truthy(lrip) &&
        (stringFind(xavI2(ins), "xfn", 0n) >= 0n) &&
        (al_truthy(xavAmirUserNsP(xavI2(ins), "xfn_")) || al_truthy(xavAmirUserNsP(xavI2(ins), "xfn:"))))
        ? cons(xavI2(ins), erefs)
        : erefs
    );
    const cr1 = (
      (al_truthy(lrip) &&
        (stringFind(xavI2(ins), "xclo", 0n) >= 0n) &&
        al_truthy(xavScloLblP(xavI2(ins))))
        ? cons(cons(idx, xavI2(ins)), crefs)
        : crefs
    );
    return xavIndexFnLoop(tail(insts), al_wrap((idx + 1n)), cs1, nb1, termP, bacc1, l2b1, llist1, nf3, er1, cr1);
  }
}

/**
 * Build O(1) instruction vector, flat block vector, block count, `l2b` map, label list, `need-ubnd`, `need-ptr60`, the
 * static CFI sink flag, the lea-rip user entry references and the lea-rip static closure records (xav-index-fn-loop)
 * in one pass: (n imap bvec nb l2b llist need-ubnd need-ptr60 need-cfi erefs crefs).
 */
/** @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavIndexFn(insts) {
  const res = xavIndexFnLoop(insts, 0n, 0n, 0n, null, null, new Map(), null, 0n, null, null);
  return [
    nth(0n, res),
    vec(...insts),
    nth(1n, res),
    nth(2n, res),
    nth(3n, res),
    nth(4n, res),
    nth(5n, res),
    nth(6n, res),
    nth(7n, res),
    nth(8n, res),
    nth(9n, res)
  ];
}

/**
 * Check if jmp-r at last-idx is a case jump-table dispatch:
 * Pattern: (15 base "...Lctbl_<tid>") followed by (44 dst base idx) followed by (60 dst)
 * Returns jump-table label string or nil
 */
/** @param {XaiInstVec} imap @param {bigint} startIdx @param {bigint} lastIdx @param {bigint} dstReg */
function xavJtblLabelAt(imap, startIdx, lastIdx, dstReg) {
  if ((al_wrap((lastIdx - startIdx)) < 2n)) {
    return null;
  } else {
    const i1 = al_at(imap, al_wrap((lastIdx - 1n)));
    const i2 = al_at(imap, al_wrap((lastIdx - 2n)));
    if (((head(i1) === 44n) &&
      (xavI1(i1) === dstReg) &&
      (head(i2) === 15n) &&
      (xavI1(i2) === xavI2(i1)) &&
      stringp(xavI2(i2)) &&
      al_truthy(xavStrContainsP(xavI2(i2), ".Lctbl_")))) {
      return xavI2(i2);
    } else {
      return null;
    }
  }
}

/** Given tlbl = "<pfx>.Lctbl_<tid>", collect all local block IDs matching "<pfx>.Lcta_<tid>_" or "<pfx>.Lctd_<tid>" */
/** @param {readonly unknown[]} llist @param {string} armPfx @param {string} defLbl @param {XaiStrIntMap} l2b @param {XaiIntList} acc @returns {XaiIntList} */
function xavCollectJtblSuccsLoop(llist, armPfx, defLbl, l2b, acc) {
  if ((llist === null)) {
    return acc;
  } else {
    const lbl = head(llist);
    if ((stringp(lbl) && (al_truthy(xavStrStartsWithP(lbl, armPfx)) || al_equal(lbl, defLbl)))) {
      const b = (l2b.get(xavLblKey(lbl)) ?? null);
      return xavCollectJtblSuccsLoop(tail(llist), armPfx, defLbl, l2b, cons(b, acc));
    } else {
      return xavCollectJtblSuccsLoop(tail(llist), armPfx, defLbl, l2b, acc);
    }
  }
}

/** Resolve a case jump-table label (.Lctbl_<tid>) to all matching local arm (.Lcta_) and default (.Lctd_) blocks. */
/** @param {string} tlbl @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @returns {XaiIntList} */
function xavJtblSuccs(tlbl, llist, l2b) {
  const pos = stringFind(tlbl, ".Lctbl_", 0n);
  const pfx = al_sub(tlbl, 0n, pos);
  const tid = al_sub(tlbl, al_wrap((pos + 7n)), al_len(tlbl));
  const armPfx = (pfx + ".Lcta_" + tid + "_");
  const defLbl = (pfx + ".Lctd_" + tid);
  return xavCollectJtblSuccsLoop(llist, armPfx, defLbl, l2b, null);
}

/**
 * Compute successors of block b: (values succs is-jtbl-p fall-err)
 * Rejects any reachable fallthrough off the end of a function (b == nb - 1)!
 */
/** @param {bigint} b @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName */
function xavBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName) {
  const br = al_at(bmap, b);
  const s = head(br);
  const e = tail(br);
  const lastIdx = al_wrap((e - 1n));
  const ins = al_at(imap, lastIdx);
  const op = head(ins);
  const hasFall = al_bool((al_wrap((b + 1n)) < nb));
  const fall = (al_truthy(hasFall) ? [al_wrap((b + 1n))] : null);
  if (((op === 7n) || (op === 8n))) {
    const k = xavLblKey(xavI1(ins));
    if (l2b.has(k)) {
      return [[(l2b.get(k) ?? null)], null, null];
    } else {
      return [null, null, null];
    }
  } else if (((op === 5n) || (op === 6n))) {
    if ((!al_truthy(hasFall))) {
      return [null, null, (fnName + "@" + al_str(lastIdx) + ": conditional branch falls off end of function without ret/jmp/trap")];
    } else {
      const k = xavLblKey(xavI2(ins));
      if (l2b.has(k)) {
        return [cons((l2b.get(k) ?? null), fall), null, null];
      } else {
        return [fall, null, null];
      }
    }
  } else if ((op === 21n)) {
    return [null, null, null];
  } else if ((op === 60n)) {
    const tlbl = xavJtblLabelAt(imap, s, lastIdx, xavI1(ins));
    if ((tlbl === null)) {
      return [null, null, null];
    } else {
      const js = xavJtblSuccs(tlbl, llist, l2b);
      if ((js === null)) {
        return [null, null, null];
      } else {
        return [js, true, null];
      }
    }
  } else if (((op === 9n) && al_truthy(xavTrapLabelP(xavI1(ins))))) {
    return [null, null, null];
  } else {
    if ((!al_truthy(hasFall))) {
      return [null, null, (fnName + "@" + al_str(lastIdx) + ": control falls off end of function without ret/jmp/trap")];
    } else {
      return [fall, null, null];
    }
  }
}

/**
 * Rows `(KEY PRED (add EDGE ...) (remove EDGE ...))`: KEY an AIR-L op or terminator, or `(fn KIND)` for a
 * function-level emission owned by no occurrence; PRED names the backend predicate under which the row applies.
 */
/** @returns {readonly unknown[]} */
function xavX64LowerEdges() {
  return [
    ["l.sdiv", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
    ["l.udiv", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
    ["l.srem", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
    ["l.urem", sym("always"), [sym("add"), [sym("call"), "rt_div_zero"]], [sym("remove")]],
    ["l.alloc", sym("always"), [sym("add"), [sym("call"), "rt_alloc"]], [sym("remove")]],
    [
      "l.alloc.fill",
      sym("always"),
      [sym("add"), [sym("call"), "rt_alloc"], [sym("call"), "rt_rem_slot"]],
      [sym("remove")]
    ],
    ["l.store.wb", sym("always"), [sym("add"), [sym("call"), "rt_rem_slot"]], [sym("remove")]],
    [
      "h.clo.new",
      sym("always"),
      [sym("add"), [sym("call"), "rt_alloc_clo"], [sym("call"), "rt_rem_slot"]],
      [sym("remove")]
    ],
    ["call.clo", sym("always"), [sym("add"), [sym("call"), "rt_call_clo"]], [sym("remove")]],
    ["h.mv.call", sym("always"), [sym("add"), [sym("call"), "rt_call_clo"]], [sym("remove")]],
    ["h.arena.enter", sym("always"), [sym("add"), [sym("call"), "rt_arena_enter"]], [sym("remove")]],
    ["h.arena.exit", sym("one-value"), [sym("add"), [sym("call"), "rt_arena_exit"]], [sym("remove")]],
    [
      "h.arena.exit",
      sym("multi-value"),
      [sym("add"), [sym("call"), "rt_arena_exit_mv"]],
      [sym("remove")]
    ],
    ["h.catch.enter", sym("always"), [sym("add"), [sym("call"), "rt_err_catch_depth"]], [sym("remove")]],
    [
      "call.rt",
      sym("rt-in-nursery-1x1"),
      [sym("add")],
      [sym("remove"), [sym("call"), "rt_w1d_in_nursery"]]
    ],
    [
      "call.rt",
      sym("rt-vec-writable-1x1"),
      [sym("add"), [sym("call"), "rt_x64_wr_slow"]],
      [sym("remove"), [sym("call"), "rt_w1d_vec_writable"]]
    ],
    [
      "call.rt",
      sym("rt-hash-seed-0x1"),
      [sym("add")],
      [sym("remove"), [sym("call"), "rt_w1d_hash_seed"]]
    ],
    [
      "br",
      sym("fused-writable-probe"),
      [sym("add"), [sym("call"), "rt_x64_wr_slow"]],
      [sym("remove"), [sym("call"), "rt_w1d_in_nursery"], [sym("call"), "rt_w1d_vec_writable"]]
    ],
    ["tailcall.clo", sym("unguarded"), [sym("add"), [sym("call"), "rt_call_clo"]], [sym("remove")]],
    [
      "tailcall.clo",
      sym("guarded"),
      [
        sym("add"),
        [sym("call"), "rt_call_clo"],
        [sym("tail"), "rt_tail_guard"],
        [sym("call"), "rt_tail_guard_chk"]
      ],
      [sym("remove")]
    ],
    ["tailcall", sym("self-unguarded"), [sym("add")], [sym("remove"), [sym("tail"), "F"]]],
    [
      "tailcall",
      sym("guarded"),
      [sym("add"), [sym("addr"), "F"], [sym("tail"), "rt_tail_guard"]],
      [sym("remove"), [sym("tail"), "F"]]
    ],
    ["tailcall.u", sym("self-unguarded"), [sym("add")], [sym("remove"), [sym("tail"), "F"]]],
    [
      "tailcall.u",
      sym("guarded"),
      [sym("add"), [sym("addr"), "F"], [sym("tail"), "rt_tail_guard"]],
      [sym("remove"), [sym("tail"), "F"]]
    ],
    ["tailcall.rt", sym("self-unguarded"), [sym("add")], [sym("remove"), [sym("tail"), "F"]]],
    [
      "tailcall.rt",
      sym("guarded"),
      [sym("add"), [sym("addr"), "F"], [sym("tail"), "rt_tail_guard"]],
      [sym("remove"), [sym("tail"), "F"]]
    ],
    [
      "tailcall.rt",
      sym("variadic"),
      [sym("add"), [sym("call"), "F"], [sym("call"), "rt_tail_guard_chk"]],
      [sym("remove"), [sym("tail"), "F"]]
    ],
    ["trap", sym("type"), [sym("add"), [sym("call"), "rt_err_type"]], [sym("remove")]],
    ["trap", sym("pair"), [sym("add"), [sym("call"), "rt_err_pair"]], [sym("remove")]],
    ["trap", sym("int"), [sym("add"), [sym("call"), "rt_err_not_num"]], [sym("remove")]],
    ["trap", sym("i64"), [sym("add"), [sym("call"), "rt_err_i64_val"]], [sym("remove")]],
    ["trap", sym("bounds"), [sym("add"), [sym("call"), "rt_prim_oob"]], [sym("remove")]],
    ["trap", sym("arity"), [sym("add"), [sym("call"), "rt_err_arity"]], [sym("remove")]],
    ["trap", sym("overflow"), [sym("add"), [sym("call"), "rt_err_i64raw_ovf"]], [sym("remove")]],
    ["trap", sym("cap"), [sym("add"), [sym("call"), "rt_sb_cap_err"]], [sym("remove")]],
    ["trap", sym("stack"), [sym("add"), [sym("call"), "rt_sb_stack_err"]], [sym("remove")]],
    ["trap", sym("fuel"), [sym("add"), [sym("call"), "rt_sandbox_fuel_err"]], [sym("remove")]],
    ["trap", sym("oom"), [sym("add"), [sym("call"), "rt_gc_oom"]], [sym("remove")]],
    ["trap", sym("user"), [sym("add"), [sym("call"), "rt_b_error"]], [sym("remove")]],
    ["unreachable", sym("always"), [sym("add"), [sym("call"), "rt_err_type"]], [sym("remove")]],
    ["h.catch-ret", sym("values-0-1"), [sym("add"), [sym("tail"), "rt_unwind_return"]], [sym("remove")]],
    [
      "h.catch-ret",
      sym("values-n"),
      [sym("add"), [sym("cjmp"), "rt_unwind_return"], [sym("call"), "rt_arena_unwind_to"]],
      [sym("remove")]
    ],
    [
      [sym("fn"), sym("prologue")],
      sym("stack-guard"),
      [sym("add"), [sym("cjmp"), "rt_sb_stack_err"]],
      [sym("remove")]
    ],
    [
      [sym("fn"), sym("prologue")],
      sym("frame-above-i32"),
      [sym("add"), [sym("tail"), "rt_sb_stack_err"]],
      [sym("remove")]
    ],
    [
      [sym("fn"), sym("prologue")],
      sym("sandbox-fuel"),
      [sym("add"), [sym("cjmp"), "rt_sandbox_fuel_err"]],
      [sym("remove")]
    ],
    [
      [sym("fn"), sym("loop-header")],
      sym("sandbox-fuel-frameless"),
      [sym("add"), [sym("cjmp"), "rt_sandbox_fuel_err"]],
      [sym("remove")]
    ],
    [
      [sym("fn"), sym("loop-header")],
      sym("sandbox-fuel-framed"),
      [sym("add"), [sym("call"), "rt_sandbox_fuel_err"]],
      [sym("remove")]
    ]
  ];
}

/**
 * Runtime names the x86-64 selectors only compare and never emit as an edge: the syscall name table, the `nogc` /
 * `nhr` / `tco-rt-ok` whitelists, the noreturn-label predicate, the stack-guard matcher, name-prefix tests and the JIT-only init.
 */
/** @returns {readonly unknown[]} */
function xavX64LowerEdgeNonEdges() {
  return [
    "rt_sigaction",
    "rt_",
    "rt_err_",
    "rt_arena_",
    "rt_fatal_str",
    "rt_prim_oob_val",
    "rt_map_get_str_range",
    "rt_ffi_memset",
    "rt_equal_bool",
    "rt_b_recv_stash_put",
    "rt_b_map_has_sym_raw",
    "rt_b_map_has_raw",
    "rt_b_map_has",
    "rt_b_map_get_sym_raw",
    "rt_b_map_get_raw",
    "rt_b_map_get_id_sub",
    "rt_b_map_get_str_sub",
    "rt_b_map_get",
    "rt_b_fx_sub",
    "rt_b_fx_mul",
    "rt_b_fx_mod",
    "rt_b_fx_div",
    "rt_b_fx_add",
    "rt_b_equal",
    "rt_w1d_strbuf_writable",
    "rt_w2s_jit_init_freeze",
    "rt_sha1_blocks_shani",
    "rt_alloc_slow",
    "rt_b_cons"
  ];
}

/** RW data words the lowering reads RIP-relative (CPU feature flags): data references, never code-item edges. */
/** @returns {readonly unknown[]} */
function xavX64LowerEdgeDataSyms() {
  return [
    "rt_has_fsgsbase",
    "rt_has_avx2_fma",
    "rt_has_f16c",
    "rt_has_sse41",
    "rt_has_avx512vl_dq",
    "rt_hash_seed"
  ];
}

/** True for a well-formed edge `(KIND CALLEE)` of the lowering edge table. */
// local
/** @returns {boolean} */
function xavX64EdgeOkP(e) {
  return (
    pairp(e) &&
    (
      al_bool((xavListLen(e) === 2n)) &&
      (
        stringp(nth(1n, e)) &&
        (
          al_eq(head(e), sym("call")) ||
          (al_eq(head(e), sym("tail")) || (al_eq(head(e), sym("cjmp")) || al_eq(head(e), sym("addr"))))
        )
      )
    )
  );
}

/** True when every element of `es` is a well-formed edge. */
// local
/** @returns {boolean} */
function xavX64EdgesOkP(es) {
  if ((es === null)) {
    return true;
  } else if (al_truthy(xavX64EdgeOkP(head(es)))) {
    return xavX64EdgesOkP(tail(es));
  } else {
    return null;
  }
}

/** First malformed row of the lowering edge table as a diagnostic, or "" when every row is well formed. */
/** @param {readonly unknown[]} rows @returns {string} */
function xavX64LowerEdgesErr(rows) {
  if ((rows === null)) {
    return "";
  } else {
    const r = head(rows);
    if ((pairp(r) &&
      (xavListLen(r) === 4n) &&
      (stringp(nth(0n, r)) || pairp(nth(0n, r))) &&
      symbolp(nth(1n, r)) &&
      pairp(nth(2n, r)) &&
      al_eq(head(nth(2n, r)), sym("add")) &&
      al_truthy(xavX64EdgesOkP(tail(nth(2n, r)))) &&
      pairp(nth(3n, r)) &&
      al_eq(head(nth(3n, r)), sym("remove")) &&
      al_truthy(xavX64EdgesOkP(tail(nth(3n, r)))) &&
      (pairp(tail(nth(2n, r))) || pairp(tail(nth(3n, r)))))) {
      return xavX64LowerEdgesErr(tail(rows));
    } else {
      return ("malformed x86-64 lowering edge row: " + al_str(r));
    }
  }
}

/** Callee names of every edge in `es` onto `acc`. */
// local
function xavX64EdgeNames(es, acc) {
  if ((es === null)) {
    return acc;
  } else {
    return xavX64EdgeNames(tail(es), cons(nth(1n, head(es)), acc));
  }
}

/** Every runtime name the table accounts for (row add / remove callees, non-edges, data symbols), for the static scan. */
/** @param {readonly unknown[]} rows @returns {readonly unknown[]} */
function xavX64LowerEdgeNames(rows, acc) {
  if ((rows === null)) {
    return append(acc, xavX64LowerEdgeNonEdges(), xavX64LowerEdgeDataSyms());
  } else {
    return xavX64LowerEdgeNames(tail(rows), xavX64EdgeNames(tail(nth(2n, head(rows))), xavX64EdgeNames(tail(nth(3n, head(rows))), acc)));
  }
}

