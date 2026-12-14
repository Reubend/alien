// [Alien pure view (js) | 258 fns, 0 structs | 42 effectful]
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

/** @typedef {readonly string[]} XalStrList */

/** @typedef {readonly bigint[]} XalIntList */

/** @typedef {readonly (readonly unknown[])[]} XalVecList */

/** @typedef {ReadonlyMap<string, bigint>} XalIntMap */

/** @typedef {ReadonlyMap<string, boolean>} XalStrSet */

/** @typedef {ReadonlyMap<string, readonly unknown[]>} XalVecMap */

/** @typedef {ReadonlyMap<bigint, bigint>} XalIdxIntMap */

/** @typedef {ReadonlyMap<bigint, boolean>} XalIdxSet */

/** @typedef {ReadonlyMap<bigint, string>} XalIdxStrMap */

/** @typedef {ReadonlyMap<bigint, readonly unknown[]>} XalIdxVecMap */

/** @typedef {ReadonlyMap<string, boolean>} XalUniqStrSet */

/** @typedef {ReadonlyMap<string, bigint>} XalUniqIntMap */

/** @typedef {ReadonlyMap<string, readonly unknown[]>} XalUniqVecMap */

/** @typedef {ReadonlyMap<string, unknown>} XalUniqAnyMap */

/** @typedef {ReadonlyMap<string, [bigint, bigint]>} XalOwnerMaskMap */

/** @typedef {ReadonlyMap<string, [bigint, bigint]>} XalUniqOwnerMaskMap */

/** @typedef {[string, string]} XalStrPair */

/** @typedef {[string, bigint]} XalStrIntPair */

/** @typedef {[bigint, string]} XalIntStrPair */

/** @typedef {[bigint, bigint]} XalIntPair */

/** @typedef {[bigint, readonly unknown[]]} XalIdxObjPair */

/** @typedef {[string, unknown]} XalStrAnyPair */

/** @typedef {readonly (readonly string[])[]} XalStrV256 */

/** Evaluate a `(values v err)` producer and keep only its err slot (nil on success), flattening check pyramids. */
// macro
function xalErrOf(form) {
  return [sym("bind"), [sym("_v#"), sym("e#")], form, sym("e#")];
}

/**
 * Self-test binder: bind each `(var arg)` to the first value of `(producer arg)` in order, returning err-msg as soon
 * as a producer reports an error in its second value; body runs only after every producer succeeded.
 */
// macro
function xalStLetOk(producer, errMsg, bnds, ...body) {
  if ((bnds === null)) {
    return [sym("progn"), ...body];
  } else {
    return [sym("bind"), [head(head(bnds)), sym("e#")], [producer, head(tail(head(bnds)))], [sym("if"), sym("e#"), errMsg, [sym("xal-st-let-ok"), producer, errMsg, tail(bnds), ...body]]];
  }
}

/**
 * Bind the next whitespace-separated token bounds of the line slice [p0, end) to each `(start end)` pair in order,
 * evaluating fail when a token is missing or an extra token follows; s and end must be plain variables.
 */
// macro
function xalWithToks(s, p0, end, bnds, fail, ...body) {
  if ((bnds === null)) {
    return [sym("if"), [sym("fx<"), [sym("xal-skip-ws-l"), s, p0, end], end], fail, [sym("progn"), ...body]];
  } else {
    return [sym("bind"), [head(head(bnds)), head(tail(head(bnds)))], [sym("xal-next-tok"), s, p0, end], [sym("if"), [sym("fx<"), head(head(bnds)), 0n], fail, [sym("xal-with-toks"), s, head(tail(head(bnds))), end, tail(bnds), fail, ...body]]];
  }
}

/** Flat multi-value binder: `(xal-binds (((v ...) expr) ...) body...)` nests one `bind` per clause, in order. */
// macro
function xalBinds(bnds, ...body) {
  if ((bnds === null)) {
    return [sym("progn"), ...body];
  } else {
    return [sym("bind"), head(head(bnds)), head(tail(head(bnds))), [sym("xal-binds"), tail(bnds), ...body]];
  }
}

/**
 * Flat sequential binder for error-propagating pipelines. Each clause is `(var expr)` (sequential let, typed
 * `((var T) expr)` allowed), `(bind (v ...) expr)` (multi-value), `(bind-ok (v ... err) expr)` (multi-value whose
 * last value aborts the chain when non-nil), `(fail-if expr)` (abort with expr's value when non-nil) or
 * `(fail-when test err)` (abort with err when test holds); an abort evaluates `(,@on-err err)`.
 */
// macro
function xalLetChain(onErr, bnds, ...body) {
  if ((bnds === null)) {
    return [sym("progn"), ...body];
  } else {
    const b = head(bnds);
    const rest = tail(bnds);
    if (al_eq(head(b), sym("bind-ok"))) {
      const ev = head(reverse(nth(1n, b)));
      return [sym("bind"), nth(1n, b), nth(2n, b), [sym("if"), ev, [...onErr, ev], [sym("xal-let-chain"), onErr, rest, ...body]]];
    } else if (al_eq(head(b), sym("bind"))) {
      return [sym("bind"), nth(1n, b), nth(2n, b), [sym("xal-let-chain"), onErr, rest, ...body]];
    } else if (al_eq(head(b), sym("fail-if"))) {
      return [sym("let"), [[sym("e#"), nth(1n, b)]], [sym("if"), sym("e#"), [...onErr, sym("e#")], [sym("xal-let-chain"), onErr, rest, ...body]]];
    } else if (al_eq(head(b), sym("fail-when"))) {
      return [sym("if"), nth(1n, b), [...onErr, nth(2n, b)], [sym("xal-let-chain"), onErr, rest, ...body]];
    } else {
      return [sym("let"), [b], [sym("xal-let-chain"), onErr, rest, ...body]];
    }
  }
}

/** Return the smaller of two fixnum integers. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xalMin2(a, b) {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** Tail-recursive accumulator helper counting elements in a list. */
/** @template A @param {readonly A[]} xs @param {bigint} acc @returns {bigint} */
function xalListLenAcc(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xalListLenAcc(tail(xs), al_wrap((acc + 1n)));
  }
}

/** Compute list length in O(1) stack space. */
/** @template A @param {readonly A[]} xs @returns {bigint} */
function xalListLen(xs) {
  return xalListLenAcc(xs, 0n);
}

/** Reverse-append a list onto an accumulator in O(n) tail-recursive steps. */
/** @template A @param {readonly A[]} xs @param {readonly A[]} acc @returns {readonly A[]} */
function xalRevAppend(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xalRevAppend(tail(xs), cons(head(xs), acc));
  }
}

/** Compute the byte padding needed to round offset n up to a multiple of align. */
/** @param {bigint} n @param {bigint} align @returns {bigint} */
function xalAlignPad(n, align) {
  const rem = al_mod(n, align);
  if ((rem === 0n)) {
    return 0n;
  } else {
    return al_wrap((align - rem));
  }
}

/** Round a byte offset or size up to the next 4 KiB ELF page boundary. */
/** @param {bigint} n @returns {bigint} */
function xalPageAlign4096(n) {
  return (al_wrap((n + 4095n)) & -4096n);
}

/** Slice bytes [p0, p1) from a binary string, returning empty string when p0 >= p1. */
/** @param {string} s @param {bigint} p0 @param {bigint} p1 @returns {string} */
function xalSliceOpt(s, p0, p1) {
  if ((p0 >= p1)) {
    return "";
  } else {
    return al_sub(s, p0, p1);
  }
}

/** Repeat a byte chunk cnt times via exponentiation-by-squaring for fast padding generation. */
/** @param {string} chunk @param {bigint} cnt @param {XalStrList} acc @returns {string} */
function xalRepeatChunk(chunk, cnt, acc) {
  if ((cnt <= 0n)) {
    return bytesConcat(acc);
  } else {
    const nacc = (((cnt & 1n) === 1n) ? cons(chunk, acc) : acc);
    const nh = (cnt >> 1n);
    if ((nh <= 0n)) {
      return bytesConcat(nacc);
    } else {
      return xalRepeatChunk((chunk + chunk), nh, nacc);
    }
  }
}

/** Allocate a zero-filled binary string of n bytes using 8-byte word chunks plus tail bytes. */
/** @param {bigint} n @returns {string} */
function xalZeros(n) {
  if ((n <= 0n)) {
    return "";
  } else {
    const q = (n >> 3n);
    const r = (n & 7n);
    const qstr = ((q > 0n) ? xalRepeatChunk(bytesU64(0n), q, null) : "");
    const rstr = ((r > 0n) ? xalRepeatChunk(bytesByte(0n), r, null) : "");
    if ((q === 0n)) {
      return rstr;
    } else if ((r === 0n)) {
      return qstr;
    } else {
      return (qstr + rstr);
    }
  }
}

/** Generate n bytes of x86-64 single-byte NOP (0x90) instructions for .text alignment padding. */
/** @param {bigint} n @returns {string} */
function xalNops(n) {
  if ((n <= 0n)) {
    return "";
  } else {
    return xalRepeatChunk(bytesByte(144n), n, null);
  }
}

/** Generate n bytes of 4-byte AArch64 NOP (0xD503201F) instructions for .text alignment padding. */
/** @param {bigint} n @returns {string} */
function xalA64Nops(n) {
  if ((n <= 0n)) {
    return "";
  } else if ((!((n & 3n) === 0n))) {
    throw new Error("AArch64 NOP padding must be a multiple of 4");
  } else {
    return xalRepeatChunk(bytesU32(3573751839n), (n >> 2n), null);
  }
}

/** Tail-recursively convert a list of byte values into a binary string. */
/** @param {XalIntList} bs @param {XalStrList} acc @returns {string} */
function xalBytesOfLoop(bs, acc) {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalBytesOfLoop(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Pack a list of unsigned byte integers into a binary string. */
/** @param {XalIntList} bs @returns {string} */
function xalBytesOf(bs) {
  return xalBytesOfLoop(bs, null);
}

/** Sign-extend a 32-bit unsigned integer into a signed fixnum. */
/** @param {bigint} u @returns {bigint} */
function xalU32ToI32(u) {
  if ((u >= 2147483648n)) {
    return al_wrap((u - 4294967296n));
  } else {
    return u;
  }
}

/** Bounds-check a binary slice [pos, pos+rlen) against buffer length and the 256 MiB section cap. */
/** @param {string} buf @param {bigint} pos @param {bigint} rlen @param {string} what */
function xalCheckRange(buf, pos, rlen, what) {
  const n = al_len(buf);
  if (((pos < 0n) || (pos > n) || (rlen < 0n) || (rlen > 268435456n) || (rlen > al_wrap((n - pos))))) {
    throw new Error(("Truncated or malformed binary " + what));
  } else {
    return null;
  }
}

/** Validate that a decoded XAO7 section length is non-negative and within the 256 MiB cap. */
/** @param {bigint} v @param {string} what @returns {bigint} */
function xalCheckSecLen(v, what) {
  if (((v < 0n) || (v > 268435456n))) {
    throw new Error(("Invalid or oversized section length: " + what));
  } else {
    return v;
  }
}

/** Bounds-check and read a little-endian u32 from a binary buffer at pos. */
/** @param {string} buf @param {bigint} pos @returns {bigint} */
function xalReadU32At(buf, pos) {
  xalCheckRange(buf, pos, 4n, "u32");
  return bytesU32At(buf, pos);
}

/** Bounds-check and read a little-endian u64 from a binary buffer at pos (returns BigInt for values >= 2^60). */
/** @param {string} buf @param {bigint} pos */
function xalReadU64At(buf, pos) {
  xalCheckRange(buf, pos, 8n, "u64");
  return bytesU64At(buf, pos);
}

/** Bounds-check and extract a binary slice of length rlen starting at pos. */
/** @param {string} buf @param {bigint} pos @param {bigint} rlen @param {string} what @returns {string} */
function xalReadSliceAt(buf, pos, rlen, what) {
  xalCheckRange(buf, pos, rlen, what);
  return xalSliceOpt(buf, pos, al_wrap((pos + rlen)));
}

/** Decode a length-prefixed string and its next offset, checking both fields against one buffer length. */
// local
/** @param {string} buf @param {bigint} pos */
function xalReadStrAt(buf, pos) {
  const n = al_len(buf);
  if (((pos < 0n) || (pos > al_wrap((n - 4n))))) {
    throw new Error("Truncated or malformed binary u32");
  } else {
    const slen = bytesU32At(buf, pos);
    const s0 = al_wrap((pos + 4n));
    if (((slen > 268435456n) || (slen > al_wrap((n - s0))))) {
      throw new Error("Truncated or malformed binary string");
    } else {
      const s1 = al_wrap((s0 + slen));
      return [((slen === 0n) ? "" : al_sub(buf, s0, s1)), s1];
    }
  }
}

/**
 * 2-level 256-way vector (O(1) lookup, <= 2KB stack for any size!)
 * Split up to remaining elements off the front of a list for 256-way vector chunking.
 */
/** @template A @param {readonly A[]} xs @param {bigint} remaining @param {readonly A[]} acc */
function xalSplitPrefix(xs, remaining, acc) {
  if (((xs === null) || (remaining <= 0n))) {
    return [reverse(acc), xs];
  } else {
    return xalSplitPrefix(tail(xs), al_wrap((remaining - 1n)), cons(head(xs), acc));
  }
}

/** Partition a flat list into 256-element vector blocks to build a bounded-stack 2-level vector. */
/** @template A @param {readonly A[]} xs @param {readonly (readonly A[])[]} acc @returns {readonly (readonly A[])[]} */
function xalV256Chunks(xs, acc) {
  if ((xs === null)) {
    return vec(...reverse(acc));
  } else {
    const [blk, rem] = xalSplitPrefix(xs, 256n, null);
    return xalV256Chunks(rem, cons(vec(...blk), acc));
  }
}

/** Convert a list into a 2-level 256-way vector for O(1) indexed relocation lookup. */
/** @template A @param {readonly A[]} xs @returns {readonly (readonly A[])[]} */
function xalListToV256(xs) {
  if ((xs === null)) {
    return [];
  } else {
    return xalV256Chunks(xs, null);
  }
}

/** Bounds-checked O(1) lookup into a 2-level 256-way vector by flat index. */
/** @template A @param {readonly (readonly A[])[]} v @param {bigint} idx @returns {A} */
function xalV256Ref(v, idx) {
  const hi = (idx >> 8n);
  const lo = (idx & 255n);
  if (((idx < 0n) || (hi >= al_len(v)))) {
    throw new Error("Relocation symbol index out of bounds");
  } else {
    const blk = al_at(v, hi);
    if ((lo >= al_len(blk))) {
      throw new Error("Relocation symbol index out of bounds");
    } else {
      return al_at(blk, lo);
    }
  }
}

/**
 * String comparison & 100% tail-recursive natural bottom-up merge sort
 * Compare bytes from the first nonmatching word or the remaining short suffix.
 */
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} lim @returns {bigint} */
function xalStrCmpByteLoop(a, b, i, lim) {
  if ((i >= lim)) {
    return 0n;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca === cb)) {
      return xalStrCmpByteLoop(a, b, al_wrap((i + 1n)), lim);
    } else if ((ca < cb)) {
      return -1n;
    } else {
      return 1n;
    }
  }
}

/** Skip equal four-byte chunks of shared prefixes without changing byte order on a mismatch. */
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} lim @returns {bigint} */
function xalStrCmpLoop(a, b, i, lim) {
  if (((al_wrap((i + 4n)) <= lim) && (bytesU32At(a, i) === bytesU32At(b, i)))) {
    return xalStrCmpLoop(a, b, al_wrap((i + 4n)), lim);
  } else {
    return xalStrCmpByteLoop(a, b, i, lim);
  }
}

/** Return true if string a is lexicographically less than string b. */
/** @param {string} a @param {string} b @returns {boolean} */
function xalStrLt(a, b) {
  const la = al_len(a);
  const lb = al_len(b);
  const lim = ((la < lb) ? la : lb);
  const c = xalStrCmpLoop(a, b, 0n, lim);
  if ((c === 0n)) {
    return al_bool((la < lb));
  } else {
    return al_bool((c < 0n));
  }
}

/** Merge two sorted lists of (string . value) pairs in ascending car order. */
/** @template V @param {readonly [string, V][]} a @param {readonly [string, V][]} b @param {readonly [string, V][]} acc @returns {readonly [string, V][]} */
function xalMergeStrCar(a, b, acc) {
  if ((a === null)) {
    return xalRevAppend(acc, b);
  } else if ((b === null)) {
    return xalRevAppend(acc, a);
  } else if (al_truthy(xalStrLt(caar(b), caar(a)))) {
    return xalMergeStrCar(a, tail(b), cons(head(b), acc));
  } else {
    return xalMergeStrCar(tail(a), b, cons(head(a), acc));
  }
}

/** Pairwise-merge adjacent sorted runs of (string . value) pairs. */
/** @template V @param {readonly (readonly [string, V][])[]} runs @param {readonly (readonly [string, V][])[]} acc @returns {readonly (readonly [string, V][])[]} */
function xalMergeStrPass(runs, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xalMergeStrPass(tail(tail(runs)), cons(xalMergeStrCar(head(runs), head(tail(runs)), null), acc));
  }
}

/** Extract ascending natural runs from a list of (string . value) pairs for bottom-up merge sort. */
/** @template V @param {readonly [string, V][]} xs @param {readonly [string, V][]} curRev @param {readonly (readonly [string, V][])[]} runs @returns {readonly (readonly [string, V][])[]} */
function xalRunsStrCar(xs, curRev, runs) {
  if ((xs === null)) {
    return reverse(((curRev === null) ? runs : cons(reverse(curRev), runs)));
  } else {
    const x = head(xs);
    if (((curRev === null) || (!(al_truthy(xalStrLt(head(x), caar(curRev))))))) {
      return xalRunsStrCar(tail(xs), cons(x, curRev), runs);
    } else {
      return xalRunsStrCar(tail(xs), [x], cons(reverse(curRev), runs));
    }
  }
}

/** Repeatedly merge sorted (string . value) runs until a single sorted list remains. */
/** @template V @param {readonly (readonly [string, V][])[]} runs @returns {readonly [string, V][]} */
function xalMsortStrRuns(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xalMsortStrRuns(xalMergeStrPass(runs, null));
  }
}

/** Tail-recursively sort an association list by ascending string key for deterministic output. */
/** @template V @param {readonly [string, V][]} xs @returns {readonly [string, V][]} */
function xalSortByCarStr(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xalMsortStrRuns(xalRunsStrCar(xs, null, null));
  }
}

/** Merge two sorted lists of strings in ascending lexicographical order. */
/** @param {XalStrList} a @param {XalStrList} b @param {XalStrList} acc @returns {XalStrList} */
function xalMergeStrList(a, b, acc) {
  if ((a === null)) {
    return xalRevAppend(acc, b);
  } else if ((b === null)) {
    return xalRevAppend(acc, a);
  } else if (al_truthy(xalStrLt(head(b), head(a)))) {
    return xalMergeStrList(a, tail(b), cons(head(b), acc));
  } else {
    return xalMergeStrList(tail(a), b, cons(head(a), acc));
  }
}

/** Pairwise-merge adjacent sorted runs of strings. */
/** @param {readonly XalStrList[]} runs @param {readonly XalStrList[]} acc @returns {readonly XalStrList[]} */
function xalMergeStrListPass(runs, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xalMergeStrListPass(tail(tail(runs)), cons(xalMergeStrList(head(runs), head(tail(runs)), null), acc));
  }
}

/** Extract ascending natural runs from a string list for bottom-up merge sort. */
/** @param {XalStrList} xs @param {XalStrList} curRev @param {readonly XalStrList[]} runs @returns {readonly XalStrList[]} */
function xalRunsStrList(xs, curRev, runs) {
  if ((xs === null)) {
    return reverse(((curRev === null) ? runs : cons(reverse(curRev), runs)));
  } else {
    const x = head(xs);
    if (((curRev === null) || (!(al_truthy(xalStrLt(x, head(curRev))))))) {
      return xalRunsStrList(tail(xs), cons(x, curRev), runs);
    } else {
      return xalRunsStrList(tail(xs), [x], cons(reverse(curRev), runs));
    }
  }
}

/** Repeatedly merge sorted string runs until one sorted list remains. */
/** @param {readonly XalStrList[]} runs @returns {XalStrList} */
function xalMsortStrListRuns(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xalMsortStrListRuns(xalMergeStrListPass(runs, null));
  }
}

/** Tail-recursively sort a list of strings lexicographically for canonical cache/table hashing. */
/** @param {XalStrList} xs @returns {XalStrList} */
function xalSortStrList(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xalMsortStrListRuns(xalRunsStrList(xs, null, null));
  }
}

/** Merge two sorted lists of (fixnum . value) pairs in ascending car order. */
/** @template V @param {readonly [bigint, V][]} a @param {readonly [bigint, V][]} b @param {readonly [bigint, V][]} acc @returns {readonly [bigint, V][]} */
function xalMergeFxCar(a, b, acc) {
  if ((a === null)) {
    return xalRevAppend(acc, b);
  } else if ((b === null)) {
    return xalRevAppend(acc, a);
  } else if ((caar(b) < caar(a))) {
    return xalMergeFxCar(a, tail(b), cons(head(b), acc));
  } else {
    return xalMergeFxCar(tail(a), b, cons(head(a), acc));
  }
}

/** Pairwise-merge adjacent sorted runs of (fixnum . value) pairs. */
/** @template V @param {readonly (readonly [bigint, V][])[]} runs @param {readonly (readonly [bigint, V][])[]} acc @returns {readonly (readonly [bigint, V][])[]} */
function xalMergeFxPass(runs, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xalMergeFxPass(tail(tail(runs)), cons(xalMergeFxCar(head(runs), head(tail(runs)), null), acc));
  }
}

/** Extract ascending natural runs from a list of (fixnum . value) pairs. */
/** @template V @param {readonly [bigint, V][]} xs @param {readonly [bigint, V][]} curRev @param {readonly (readonly [bigint, V][])[]} runs @returns {readonly (readonly [bigint, V][])[]} */
function xalRunsFxCar(xs, curRev, runs) {
  if ((xs === null)) {
    return reverse(((curRev === null) ? runs : cons(reverse(curRev), runs)));
  } else {
    const x = head(xs);
    if (((curRev === null) || (head(x) >= caar(curRev)))) {
      return xalRunsFxCar(tail(xs), cons(x, curRev), runs);
    } else {
      return xalRunsFxCar(tail(xs), [x], cons(reverse(curRev), runs));
    }
  }
}

/** Repeatedly merge sorted (fixnum . value) runs until one sorted list remains. */
/** @template V @param {readonly (readonly [bigint, V][])[]} runs @returns {readonly [bigint, V][]} */
function xalMsortFxRuns(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xalMsortFxRuns(xalMergeFxPass(runs, null));
  }
}

/** Sort relocation or offset pairs in ascending fixnum order for single-pass binary patching. */
/** @template V @param {readonly [bigint, V][]} xs @returns {readonly [bigint, V][]} */
function xalSortByCarFx(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xalMsortFxRuns(xalRunsFxCar(xs, null, null));
  }
}

/**
 * Sort job vectors descending by slot `slot` (for LPT scheduling)
 * Merge two descending-sorted lists of vectors keyed by fixnum element at slot.
 */
/** @param {XalVecList} a @param {XalVecList} b @param {bigint} slot @param {XalVecList} acc @returns {XalVecList} */
function xalMergeVdesc(a, b, slot, acc) {
  if ((a === null)) {
    return xalRevAppend(acc, b);
  } else if ((b === null)) {
    return xalRevAppend(acc, a);
  } else if ((al_at(head(b), slot) > al_at(head(a), slot))) {
    return xalMergeVdesc(a, tail(b), slot, cons(head(b), acc));
  } else {
    return xalMergeVdesc(tail(a), b, slot, cons(head(a), acc));
  }
}

/** Pairwise-merge adjacent descending-sorted vector runs by slot. */
/** @param {readonly XalVecList[]} runs @param {bigint} slot @param {readonly XalVecList[]} acc @returns {readonly XalVecList[]} */
function xalMergeVdescPass(runs, slot, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xalMergeVdescPass(tail(tail(runs)), slot, cons(xalMergeVdesc(head(runs), head(tail(runs)), slot, null), acc));
  }
}

/** Extract descending natural runs of job vectors by slot for Longest-Processing-Time scheduling. */
/** @param {XalVecList} xs @param {bigint} slot @param {XalVecList} curRev @param {readonly XalVecList[]} runs @returns {readonly XalVecList[]} */
function xalRunsVdesc(xs, slot, curRev, runs) {
  if ((xs === null)) {
    return reverse(((curRev === null) ? runs : cons(reverse(curRev), runs)));
  } else {
    const x = head(xs);
    if (((curRev === null) || (al_at(x, slot) <= al_at(head(curRev), slot)))) {
      return xalRunsVdesc(tail(xs), slot, cons(x, curRev), runs);
    } else {
      return xalRunsVdesc(tail(xs), slot, [x], cons(reverse(curRev), runs));
    }
  }
}

/** Repeatedly merge descending vector runs until a single sorted list remains. */
/** @param {readonly XalVecList[]} runs @param {bigint} slot @returns {XalVecList} */
function xalMsortVdescRuns(runs, slot) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xalMsortVdescRuns(xalMergeVdescPass(runs, slot, null), slot);
  }
}

/** Sort parallel compile job vectors descending by estimated cost (size) for LPT load balancing. */
/** @param {XalVecList} xs @param {bigint} slot @returns {XalVecList} */
function xalSortVdesc(xs, slot) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xalMsortVdescRuns(xalRunsVdesc(xs, slot, null, null), slot);
  }
}

/**
 * Path Helpers
 * Scan backward from index i to find the last occurrence of byte b, or -1 if absent.
 */
/** @param {string} s @param {bigint} b @param {bigint} i @returns {bigint} */
function xalRfindByte(s, b, i) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === b)) {
    return i;
  } else {
    return xalRfindByte(s, b, al_wrap((i - 1n)));
  }
}

/** Return the parent directory portion of a POSIX path. */
/** @param {string} p @returns {string} */
function xalPathDirname(p) {
  const n = al_len(p);
  const idx = xalRfindByte(p, 47n, al_wrap((n - 1n)));
  if ((idx < 0n)) {
    return ".";
  } else if ((idx === 0n)) {
    return "/";
  } else {
    return al_sub(p, 0n, idx);
  }
}

/** Return the final filename component of a POSIX path. */
/** @param {string} p @returns {string} */
function xalPathBasename(p) {
  const n = al_len(p);
  const idx = xalRfindByte(p, 47n, al_wrap((n - 1n)));
  if ((idx < 0n)) {
    return p;
  } else {
    return al_sub(p, al_wrap((idx + 1n)), n);
  }
}

/** Join two path components with a single slash, omitting empty or '.' prefixes. */
/** @param {string} a @param {string} b @returns {string} */
function xalPathJoin(a, b) {
  const la = al_len(a);
  if (((la === 0n) || al_equal(a, "."))) {
    return b;
  } else if ((al_at(a, al_wrap((la - 1n))) === 47n)) {
    return (a + b);
  } else {
    return (a + "/" + b);
  }
}

/** Strip the trailing '.ext' suffix from a filename when a dot appears after index 0. */
/** @param {string} name @returns {string} */
function xalStripExt(name) {
  const n = al_len(name);
  const idx = xalRfindByte(name, 46n, al_wrap((n - 1n)));
  if ((idx > 0n)) {
    return al_sub(name, 0n, idx);
  } else {
    return name;
  }
}

/** Check whether a byte is safe for sanitized cache filenames (alphanumeric, '_', '-', '.'). */
/** @param {bigint} c @returns {boolean} */
function xalIsStemOk(c) {
  return (
    (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
    (
      (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
      (
        (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
        (al_bool((c === 95n)) || (al_bool((c === 45n)) || al_bool((c === 46n))))
      )
    )
  );
}

/** Collapse runs of unsafe path characters into single underscores to form a safe cache stem. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {boolean} inBad @param {XalStrList} acc @returns {string} */
function xalSafeStemLoop(s, i, n, inBad, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    if (al_truthy(xalIsStemOk(c))) {
      return xalSafeStemLoop(s, al_wrap((i + 1n)), n, null, cons(bytesByte(c), acc));
    } else if (al_truthy(inBad)) {
      return xalSafeStemLoop(s, al_wrap((i + 1n)), n, true, acc);
    } else {
      return xalSafeStemLoop(s, al_wrap((i + 1n)), n, true, cons("_", acc));
    }
  }
}

/** Sanitize a source filename stem for cache artifact naming, using fallback if empty. */
/** @param {string} raw @param {string} fallback @returns {string} */
function xalSafeStem(raw, fallback) {
  const res = xalSafeStemLoop(raw, 0n, al_len(raw), null, null);
  if ((al_len(res) === 0n)) {
    return fallback;
  } else {
    return res;
  }
}

/** Create each missing directory prefix along dir using sys-mkdir. */
/** @param {string} dir @param {bigint} pos @param {bigint} n @caps !fs-rw @returns {boolean} */
function xalMkdirPLoop(dir, pos, n) {
  if ((pos >= n)) {
    return sysMkdir(dir);
  } else {
    const sl = stringFind(dir, "/", pos);
    if ((sl < 0n)) {
      return sysMkdir(dir);
    } else {
      if ((sl > 0n)) {
        sysMkdir(al_sub(dir, 0n, sl));
      }
      return xalMkdirPLoop(dir, al_wrap((sl + 1n)), n);
    }
  }
}

/** Ensure a directory and all its parents exist on disk. */
/** @param {string} dir @caps !fs @returns {boolean} */
function xalMkdirP(dir) {
  if ((al_equal(dir, "") || al_equal(dir, ".") || al_equal(dir, "/"))) {
    return true;
  } else {
    const st = sysStat(dir);
    if ((al_truthy(st) && al_truthy(nth(3n, st)))) {
      return true;
    } else {
      return xalMkdirPLoop(dir, 1n, al_len(dir));
    }
  }
}

/** Write bytes to a timestamped temp file beside path and atomically rename into place. */
/** @param {string} data @param {string} path @param {bigint} mode @param {string} tag @param {string} ts @caps (!io !fs) @returns {boolean} */
function xalAtomicWriteTs(data, path, mode, tag, ts) {
  const dir = xalPathDirname(path);
  const base = xalPathBasename(path);
  const tmp = xalPathJoin(dir, (".tmp_" + tag + "_" + ts + "_" + base));
  xalMkdirP(dir);
  bytesWriteFile(data, tmp, mode);
  if (al_truthy(sysRename(tmp, path))) {
    return true;
  } else {
    sysUnlink(tmp);
    return null;
  }
}

/** Atomically write a file using the current nanosecond clock to disambiguate temp names. */
/** @param {string} data @param {string} path @param {bigint} mode @param {string} tag @caps (!io !fs) @returns {boolean} */
function xalAtomicWrite(data, path, mode, tag) {
  return xalAtomicWriteTs(data, path, mode, tag, al_str(sysTimeNs()));
}

/** Construct the domain-separated HMAC-SHA256 input binding an artifact's basename and exact bytes. */
/** @param {string} path @param {string} data @returns {string} */
function xalMacMsg(path, data) {
  const base = xalPathBasename(path);
  return bytesConcat(["alien-xao-cache-v1\n", al_str(al_len(base)), ":", base, "\n", data]);
}

/** Derive the sidecar HMAC-SHA256 tag path ('<path>.mac') for a cached artifact. */
/** @param {string} path @returns {string} */
function xalMacPath(path) {
  return (path + ".mac");
}

/**
 * sys-lstat under xa-try: the stat record, nil when the path is missing, or 'err when the probe itself traps
 * (EACCES, ENOTDIR, ELOOP, ENAMETOOLONG), so native path walkers fail closed instead of dying with a raw LispError.
 */
/** @param {string} p @caps (!fs-ro !try) */
function xalLstatOrErr(p) {
  const r = xaTry(
    (() => {
      return sysLstat(p);
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return sym("err");
  }
}

/** sys-stat under xa-try that reports an inaccessible path (EACCES, ENOTDIR, ELOOP) like a missing one (nil). */
/** @param {string} p @caps (!fs-ro !try) */
function xalStatQuiet(p) {
  const r = xaTry(
    (() => {
      return sysStat(p);
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** sys-lstat under xa-try that reports an inaccessible path like a missing one (nil). */
/** @param {string} p @caps (!fs-ro !try) */
function xalLstatQuiet(p) {
  const r = xalLstatOrErr(p);
  if (al_eq(r, sym("err"))) {
    return null;
  } else {
    return r;
  }
}

/** sys-readlink under xa-try, returning nil when the link cannot be read. */
/** @param {string} p @caps (!fs-ro !try) */
function xalReadlinkQuiet(p) {
  const r = xaTry(
    (() => {
      return sysReadlink(p);
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** Test whether a stat record represents a regular file (S_IFREG), excluding directories, FIFOs, sockets, and devices. */
/** @returns {boolean} */
function xalRegStatP(st) {
  return (al_bool((!(st === null))) && al_bool(((nth(2n, st) & 61440n) === 32768n)));
}

/** Read a regular file under xa-try, returning nil if missing, non-regular (dir/FIFO/device), or unreadable. */
/** @param {string} path @caps (!fs-ro !try) */
function xalReadRegular(path) {
  const st = xalStatQuiet(path);
  if ((!al_truthy(xalRegStatP(st)))) {
    return null;
  } else {
    return xalReadInput(path);
  }
}

/** Return data only when mac is the 32-byte HMAC-SHA256 tag of exactly these bytes under key; else nil. */
// local
/** @param {string} key @param {string} path */
function xalMacVerified(key, path, data, mac) {
  if ((al_truthy(data) &&
    al_truthy(mac) &&
    (al_len(mac) === 32n) &&
    al_equal(mac, hmacSha256(key, xalMacMsg(path, data))))) {
    return data;
  } else {
    return null;
  }
}

/** Returns the file bytes only if a valid tag for exactly these bytes exists; else nil. */
/** @param {string} key @param {string} path @caps (!fs-ro !try) */
function xalReadAuthentic(key, path) {
  return xalMacVerified(key, path, xalReadRegular(path), xalReadRegular(xalMacPath(path)));
}

/** Verify an artifact's 32-byte HMAC-SHA256 sidecar without !try, returning its bytes or nil on mismatch. */
/** @param {string} key @param {string} path @caps !fs-ro */
function xalReadAuthenticNotry(key, path) {
  return xalMacVerified(key, path, xalReadInputNotry(path), xalReadInputNotry(xalMacPath(path)));
}

/** Return true if a cached file exists and passes HMAC-SHA256 authentication under key. */
/** @param {string} key @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xalAuthenticP(key, path) {
  return al_bool((!(xalReadAuthentic(key, path) === null)));
}

/** Keep the authenticated object bytes for decoding after the entire plan has passed validation. */
/** @param {string} key @param {XalStrList} paths @param {XalStrList} acc @caps (!fs-ro !try) */
function xalReadPlanObjects(key, paths, acc) {
  if ((paths === null)) {
    return [reverse(acc), true];
  } else {
    const raw = xalReadAuthentic(key, head(paths));
    if ((raw === null)) {
      return [null, null];
    } else {
      return xalReadPlanObjects(key, tail(paths), cons(raw, acc));
    }
  }
}

/** Actor worker authenticating plan .xao2 object files in parallel until receiving nil shutdown (catching I/O traps cleanly). */
/** @caps (!fs-ro !actors !try) */
function xalPlanObjWorker(parent, key) {
  const cont = (() => {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg === null)) {
      return null;
    }
    const job = __xar_msg;
    const r = xaTry(
      (() => {
        return xalReadAuthenticNotry(key, tail(job));
      })
    );
    const raw = (al_eq(al_at(r, 0n), sym("ok")) ? al_at(r, 1n) : null);
    send(parent, [sym("ok"), self(), head(job), raw]);
    return true;
  })();
  if (al_truthy(cont)) {
    return xalPlanObjWorker(parent, key);
  } else {
    return null;
  }
}

/** Spawn n actor workers for parallel plan-object HMAC authentication. */
/** @caps (!fs-ro !actors !try) */
function xalSpawnPlanWorkers(parent, key, n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xalSpawnPlanWorkers(parent, key, al_wrap((n - 1n)), cons(spawn(xalPlanObjWorker, [parent, key]), acc));
  }
}

/** Coordinator loop feeding indexed plan object paths to workers and collecting authenticated byte buffers. */
/** @caps !actors */
function xalPlanPoolLoop(remJobs, pending, resMap) {
  if ((pending <= 0n)) {
    return resMap;
  } else {
    const msg = (() => {
      const __xar_msg = recv(); // recv-match
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 4 && (__xar_msg[0] === sym("ok")) && true && true && true)) {
        const wpid = __xar_msg[1];
        const idx = __xar_msg[2];
        const raw = __xar_msg[3];
        return [wpid, idx, raw];
      }
      return null;
    })();
    const wpid = al_at(msg, 0n);
    const idx = al_at(msg, 1n);
    const raw = al_at(msg, 2n);
    const nmap = mapPut(resMap, idx, raw);
    if ((remJobs === null)) {
      send(wpid, null);
      return xalPlanPoolLoop(null, al_wrap((pending - 1n)), nmap);
    } else {
      send(wpid, head(remJobs));
      return xalPlanPoolLoop(tail(remJobs), pending, nmap);
    }
  }
}

/** Build indexed `(idx . path)` jobs for parallel plan-object authentication. */
function xalMkIdxPathJobs(paths, idx, acc) {
  if ((paths === null)) {
    return reverse(acc);
  } else {
    return xalMkIdxPathJobs(tail(paths), al_wrap((idx + 1n)), cons(cons(idx, head(paths)), acc));
  }
}

/** Reassemble indexed plan-object byte buffers in exact order, returning `(values nil nil)` if any failed auth. */
function xalCollectPlanRaws(resMap, i, n, acc) {
  if ((i >= n)) {
    return [reverse(acc), true];
  } else {
    const raw = (resMap.get(i) ?? null);
    if ((raw === null)) {
      return [null, null];
    } else {
      return xalCollectPlanRaws(resMap, al_wrap((i + 1n)), n, cons(raw, acc));
    }
  }
}

/** Authenticate every plan object. Only dispatch actors when count and byte volume justify copying results. */
// local
/** @param {string} key @param {XalStrList} paths @param {bigint} workers @param {boolean} parallelWork @caps (!fs-ro !actors !try) */
function xalReadPlanObjectsPar(key, paths, workers, parallelWork) {
  const n = xalListLen(paths);
  if (((!al_truthy(parallelWork)) || (workers <= 1n) || (n < 16n))) {
    return xalReadPlanObjects(key, paths, null);
  } else {
    const jobs = xalMkIdxPathJobs(paths, 0n, null);
    const nw = xalMin2(workers, n);
    const pids = xalSpawnPlanWorkers(self(), key, nw, null);
    const [rem, pend] = xalDispatchInit(pids, jobs, 0n);
    const resMap = xalPlanPoolLoop(rem, pend, new Map());
    return xalCollectPlanRaws(resMap, 0n, n, null);
  }
}

/** Atomically write a cached artifact and its mode-0600 HMAC-SHA256 sidecar tag. */
/** @param {string} key @param {string} data @param {string} path @param {bigint} mode @param {string} tag @param {string} ts @caps (!io !fs) @returns {boolean} */
function xalAtomicWriteAuthTs(key, data, path, mode, tag, ts) {
  if (al_truthy(xalAtomicWriteTs(data, path, mode, tag, ts))) {
    return xalAtomicWriteTs(hmacSha256(key, xalMacMsg(path, data)), xalMacPath(path), 384n, (tag + "m"), ts);
  } else {
    return null;
  }
}

/** Atomically write an authenticated cache artifact and sidecar tag using a fresh timestamp. */
/** @param {string} key @param {string} data @param {string} path @param {bigint} mode @param {string} tag @caps (!io !fs) @returns {boolean} */
function xalAtomicWriteAuth(key, data, path, mode, tag) {
  return xalAtomicWriteAuthTs(key, data, path, mode, tag, al_str(sysTimeNs()));
}

/** Return a POSIX shell snippet setting $me to effective UID via /proc/self/status with /usr/bin/id fallback. */
/** @returns {string} */
function xalShMeScript() {
  return "me=; if [ -r /proc/self/status ]; then while IFS= read -r _sl; do case $_sl in Uid:*) set -- $_sl; me=$3; break;; esac; done < /proc/self/status; fi; [ -n \"$me\" ] || me=$(/usr/bin/id -u); ";
}

/** Keep BSD detection and the narrowly allowed, root-owned Apple path aliases in one shell fragment. */
// local
/** @returns {string} */
function xalBsdHostScript() {
  return ("xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; " + "os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; [ \"$(/usr/bin/stat -f %u -- \"$1\")\" = 0 ] || return 1; case $(/usr/bin/readlink \"$1\") in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; for _pv in /private \"/private$1\"; do [ -d \"$_pv\" ] && [ ! -L \"$_pv\" ] && [ \"$(/usr/bin/stat -f %u -- \"$_pv\")\" = 0 ] || return 1; done; }; ");
}

/** Translate the linker's three stat formats and absolute utility paths without changing the GNU invocations. */
// local
/** @returns {string} */
function xalBsdStatScript() {
  return ("st() { _fmt=$1; shift; if ! xp_bsd; then /usr/bin/stat -c \"$_fmt\" -- \"$@\"; return; fi; case $_fmt in '%u %a') _fmt='%u @%Mp%Lp';; '%u %a %h') _fmt='%u @%Mp%Lp %l';; '%u %a %h %F') _fmt='%u @%Mp%Lp %l %HT';; *) return 1;; esac; _raw=$(LC_ALL=C /usr/bin/stat -f \"$_fmt\" -- \"$@\") || return 1; printf '%s\\n' \"$_raw\" | /usr/bin/sed -e 's/ @0*\\([0-7]\\)/ \\1/' -e 's/ Regular File$/ regular file/'; }; " + "_mkdir() { if xp_bsd; then /bin/mkdir -p -- \"$1\"; else /usr/bin/mkdir -p -- \"$1\"; fi; }; " + "_key_cat() { if xp_bsd; then /bin/cat -- \"$1\"; else /usr/bin/cat -- \"$1\"; fi; }; " + "_mktemp() { if xp_bsd; then /usr/bin/mktemp \"$@\"; elif [ $# -eq 1 ]; then /usr/bin/mktemp -- \"$1\"; else /usr/bin/mktemp -d -- \"$2\"; fi; }; ");
}

/** Resolve missing paths and symlink chains on BSD while retaining GNU realpath's batched Linux path. */
// local
/** @returns {string} */
function xalBsdRealpathScript() {
  return ("_rp_one() ( _todo=$1; _cur=; _hops=0; _nl=$(printf '\\n.'); _nl=${_nl%.}; case $_todo in '') return 1;; /*) ;; *) _cwd=$(pwd -P && printf .) || return 1; _todo=${_cwd%\"$_nl.\"}/$_todo;; esac; " + "while [ -n \"$_todo\" ]; do case $_todo in *\"$_nl\"*) return 1;; esac; _s=${_todo%%/*}; case $_todo in */*) _todo=${_todo#*/};; *) _todo=;; esac; case $_s in ''|.) continue;; ..) _cur=${_cur%/*}; continue;; esac; _next=$_cur/$_s; " + "if [ -L \"$_next\" ]; then _hops=$((_hops+1)); [ \"$_hops\" -le 40 ] || return 1; _link=$(/usr/bin/readlink \"$_next\" && printf .) || return 1; _link=${_link%\"$_nl.\"}; case $_link in '') return 1;; /*) _cur=;; esac; _todo=$_link/$_todo; else _cur=$_next; fi; done; printf '%s\\n' \"${_cur:-/}\"; ); _rp_m() { if ! xp_bsd; then /usr/bin/realpath -m -- \"$@\"; return; fi; for _path do _rp_one \"$_path\" || return 1; done; }; ");
}

/** Select the BSD directory-service checks only on macOS, rejecting ambiguous, nested or shared primary groups. */
// local
/** @returns {string} */
function xalBsdPgsafeScript() {
  return ("pg_bsd() ( unset IFS; set -f; g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; case $gn in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; case $n in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; [ -n \"$g\" ] && [ \"$(/usr/bin/stat -f %g -- \"$1\")\" = \"$g\" ] && [ $((0$2 & 002)) -eq 0 ] || return 1; " + "record=$(/usr/bin/dscl . -read /Groups/\"$gn\") || return 1; printf '%s\\n' \"$record\" | /usr/bin/awk -v g=\"$g\" -v n=\"$n\" '/^[^[:space:]]/ { attr=$1 } /^PrimaryGroupID:/ { gids++; if (NF != 2 || $2 != g) bad=1 } /^GroupMembership:/ { members++; if (NF > 2 || (NF == 2 && $2 != n)) bad=1 } /^(GroupMembers|NestedGroups):/ { if (NF > 1) bad=1 } /^[[:space:]]/ && attr ~ /^(PrimaryGroupID|GroupMembership|GroupMembers|NestedGroups):$/ { bad=1 } END { exit (bad || gids != 1 || members > 1) }' || return 1; " + "members=$(/usr/bin/dscl /Search -read /Groups/\"$gn\" GroupMembership NestedGroups 2>&1) || return 1; printf '%s\\n' \"$members\" | /usr/bin/awk -v n=\"$n\" '$0 == \"GroupMembership:\" || $0 == \"GroupMembership: \" n || $0 == \"No such key: GroupMembership\" { m++; next } $0 == \"NestedGroups:\" || $0 == \"No such key: NestedGroups\" { nested++; next } { bad=1 } END { exit (bad || m != 1 || nested > 1) }' || return 1; " + "for node in . /Search; do for kind in Groups Users; do hits=$(/usr/bin/dscl \"$node\" -search /\"$kind\" PrimaryGroupID \"$g\" 2>&1 && printf .) || return 1; want=$gn; [ \"$kind\" = Groups ] || want=$n; " + "printf '%s\\n' \"$hits\" | /usr/bin/awk -v n=\"$want\" -v g=\"$g\" 'NR == 1 && (\"n\" $1) == (\"n\" n) && $0 ~ /^[^[:blank:]]+[[:blank:]]+PrimaryGroupID = \\($/ { next } NR == 2 && $0 ~ /^[[:blank:]]+[0-9]+$/ && (\"g\" $1) == (\"g\" g) { next } NR == 3 && $0 == \")\" { next } NR == 4 && $0 == \".\" { next } { bad=1 } END { exit (bad || NR != 4) }' || return 1; done; done; ); pg_safe() { if xp_bsd; then pg_bsd \"$@\"; else pgsafe \"$@\"; fi; }; ");
}

/** Return the POSIX shell definition of chk_pfx(), which fails when any prefix of a (logical-$PWD-expanded) path is a symlink. */
/** @returns {string} */
function xalChkPfxScript() {
  return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ";
}

/** Return the POSIX shell definitions of pgdecide() and pgsafe() (single source of truth audited by xat-pg-fixtures-script). */
/** @returns {string} */
function xalPgsafeDefsScript() {
  return ("pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; " + "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; " + "");
}

/** Return the POSIX shell guard validating ancestor ownership and non-world/group-writable permissions (with UPG check) using one batched stat call. */
function xalCheckAncestorsScript() {
  return (xalPgsafeDefsScript() + xalBsdPgsafeScript() + "set --; parent=$directory; while :; do if [ -e \"$parent\" ]; then set -- \"$@\" \"$parent\"; fi; [ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; " + "if [ $# -gt 0 ]; then _st=$(st '%u %a' \"$@\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; for _p do _ln=${_st%%\"$_nl\"*}; _st=${_st#*\"$_nl\"}; owner=${_ln%% *}; mode=${_ln#* }; [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; [ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pg_safe \"$_p\" \"$mode\"; done; fi; ");
}

/** Return the shell script that verifies/generates the per-user 0600 XAO HMAC key outside the cache directory. */
/** @returns {string} */
function xalCacheSecretScript() {
  return ("set -eu; PATH=/usr/bin:/bin; umask 077; " + xalBsdHostScript() + xalBsdStatScript() + xalBsdRealpathScript() + xalShMeScript() + "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; kd=${kf%/*}; kd=${kd:-/}; else kd=${XDG_CONFIG_HOME:-${HOME:?HOME not set}/.config}/alien; kf=$kd/xao-cache.key; fi; case $kf in /*) ;; *) exit 1;; esac; while [ \"${kd%/}\" != \"$kd\" ] && [ \"$kd\" != / ]; do kd=${kd%/}; done; [ ! -L \"$kd\" ]; directory=$(_rp_m \"$kd\"); " + xalCheckAncestorsScript() + "if [ -z \"${ALIEN_XAO_KEY_FILE:-}\" ] && [ ! -d \"$directory\" ]; then _mkdir \"$directory\"; fi; kd=$directory; kf=$kd/${kf##*/}; [ -d \"$kd\" ] && [ ! -L \"$kd\" ]; " + "if [ ! -e \"$kf\" ] && [ ! -L \"$kf\" ]; then t=$(_mktemp \"$kd/.key.XXXXXX\"); head -c 32 /dev/urandom | od -An -v -tx1 | tr -d ' \\n' > \"$t\"; { mv -n -- \"$t\" \"$kf\" || true; }; rm -f -- \"$t\"; fi; [ -f \"$kf\" ] && [ ! -L \"$kf\" ]; " + "_ks=$(st '%u %a %h' \"$kd\" \"$kf\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; _l1=${_ks%%\"$_nl\"*}; _l2=${_ks#*\"$_nl\"}; set -- $_l1; [ \"$1\" = \"$me\" ]; [ $((0$2 & 022)) -eq 0 ]; set -- $_l2; [ \"$1\" = \"$me\" ]; [ $((0$2 & 077)) -eq 0 ]; [ \"$3\" = 1 ]; k=$(_key_cat \"$kf\"); [ ${#k} -ge 32 ]; printf '%s\\0%s' \"$kf\" \"$k\"");
}

/**
 * Returns (values secret-or-nil key-path-or-nil err-or-nil)
 * Establish or load the private per-user HMAC cache key and return both the secret and its file path.
 */
/** @caps !exec */
function xalResolveCacheSecretWithPath() {
  const res = sysExec(["/bin/sh", "-c", xalCacheSecretScript()], "");
  const out = head(tail(res));
  const nul = ((head(res) === 0n) ? bytesFindByte(out, 0n, 0n) : -1n);
  if (((head(res) === 0n) && (nul > 0n) && (al_wrap((al_len(out) - al_wrap((nul + 1n)))) >= 32n))) {
    return [al_sub(out, al_wrap((nul + 1n)), al_len(out)), al_sub(out, 0n, nul), null];
  } else {
    return [null, null, ("Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory): " + xalTailStr(nth(2n, res), 300n))];
  }
}

/** Verify output ancestor permissions and create a private 0700 staging directory beside the final ELF path. */
/** @param {string} path @caps (!fs !exec) */
function xalOutputStaging(path) {
  const dir = xalPathDirname(path);
  const check = ("set -eu; umask 077; " + xalBsdHostScript() + xalBsdStatScript() + xalBsdRealpathScript() + "directory=$(_rp_m \"$1\"); " + xalShMeScript() + xalCheckAncestorsScript() + "[ -d \"$directory\" ] || _mkdir \"$directory\"; _mktemp -d \"$directory/.alien-xao.XXXXXXXX\"");
  const res = sysExec(["/bin/sh", "-c", check, "_", dir], "");
  const out = head(tail(res));
  if (((!(head(res) === 0n)) || (al_len(out) < 2n))) {
    return [null, "Cannot stage XAO output under an untrusted or inaccessible directory"];
  } else {
    return [al_sub(out, 0n, al_wrap((al_len(out) - 1n))), null];
  }
}

/** Remove an empty staging directory via /bin/rmdir (falling back to /bin/rm -rf if files remain). */
/** @caps !exec */
function xalRmEmptyStage(dir) {
  if ((al_truthy(dir) && (al_len(dir) > 0n))) {
    const r = sysExec(["/bin/rmdir", "--", dir], "");
    if ((head(r) === 0n)) {
      return null;
    } else {
      return xalRmTempDir(dir);
    }
  } else {
    return null;
  }
}

/** Write the ELF64 bytes (mode 0755) into an existing trusted staging dir, rename them beside it and drop the stage. */
// local
/** @param {string} data @param {string} path @param {string} staging @caps (!fs !exec !try) @returns {boolean} */
function xalPublishFromStaging(data, path, staging) {
  const file = xalPathJoin(staging, "elf");
  const destination = xalPathJoin(xalPathDirname(staging), xalPathBasename(path));
  const written = xaTry(
    (() => {
      return bytesWriteFile(data, file, 493n);
    })
  );
  const published = (al_eq(al_at(written, 0n), sym("ok")) ? sysRename(file, destination) : null);
  xalRmEmptyStage(staging);
  return published;
}

/** Write the linked ELF64 executable (mode 0755) into a trusted staging dir and atomically rename it into place. */
/** @param {string} data @param {string} path @caps (!fs !exec !try) @returns {boolean} */
function xalPublishElf(data, path) {
  const [staging, err] = xalOutputStaging(path);
  if (al_truthy(err)) {
    return null;
  } else {
    return xalPublishFromStaging(data, path, staging);
  }
}

/** Publish a linked ELF64 binary using preflight-verified private dir (zero forks) or pre-created staging dir. */
/** @caps (!fs !exec !try) */
function xalPublishElfWithStage(data, path, stageInfo) {
  if ((stageInfo === null)) {
    return xalPublishElf(data, path);
  } else if (al_eq(al_at(stageInfo, 0n), sym("priv"))) {
    const odir = al_at(stageInfo, 1n);
    const ts = al_at(stageInfo, 2n);
    const base = xalPathBasename(path);
    const dest = xalPathJoin(odir, base);
    const tmp = xalPathJoin(odir, (".tmp_elf_" + ts + "_" + al_sub(xalHash16(base), 0n, 8n)));
    const written = xaTry(
      (() => {
        return bytesWriteFile(data, tmp, 493n);
      })
    );
    if ((al_eq(al_at(written, 0n), sym("ok")) && al_truthy(sysRename(tmp, dest)))) {
      return true;
    } else {
      sysUnlink(tmp);
      return null;
    }
  } else {
    return xalPublishFromStaging(data, path, al_at(stageInfo, 1n));
  }
}

/** Map a 4-bit nibble (0..15) to its lowercase hexadecimal digit string. */
/** @param {bigint} n @returns {string} */
function xalHexCh(n) {
  switch (n) {
    case 0n:
    {
      return "0";
    }
    case 1n:
    {
      return "1";
    }
    case 2n:
    {
      return "2";
    }
    case 3n:
    {
      return "3";
    }
    case 4n:
    {
      return "4";
    }
    case 5n:
    {
      return "5";
    }
    case 6n:
    {
      return "6";
    }
    case 7n:
    {
      return "7";
    }
    case 8n:
    {
      return "8";
    }
    case 9n:
    {
      return "9";
    }
    case 10n:
    {
      return "a";
    }
    case 11n:
    {
      return "b";
    }
    case 12n:
    {
      return "c";
    }
    case 13n:
    {
      return "d";
    }
    case 14n:
    {
      return "e";
    }
    default:
    {
      return "f";
    }
  }
}

/** Pack one byte's two lowercase hex digits into a little-endian 16-bit word. */
// local
/** @param {bigint} b @returns {bigint} */
function xalHexPairWord(b) {
  const digits = "0123456789abcdef";
  const hi = al_at(digits, (b >> 4n));
  const lo = al_at(digits, (b & 15n));
  return (hi | al_wrap((lo << 8n)));
}

/** Encode pairs of digest bytes with a single string allocation per four hex digits. */
// local
/** @param {string} d @param {bigint} i @param {bigint} n @param {XalStrList} acc @returns {string} */
function xalDigestHexLoop(d, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const a = xalHexPairWord(al_at(d, i));
    const b = xalHexPairWord(al_at(d, al_wrap((i + 1n))));
    const four = bytesU32((a | al_wrap((b << 16n))));
    return xalDigestHexLoop(d, al_wrap((i + 2n)), n, cons(four, acc));
  }
}

/** Compute the full 64-character lowercase SHA-256 hex digest of a byte string. */
/** @param {string} s @returns {string} */
function xalHash16(s) {
  return xalDigestHexLoop(sha256(s), 0n, 32n, null);
}

/** Return the 8-hex-char prefix of a string's SHA-256 digest for compact artifact naming. */
/** @param {string} s @returns {string} */
function xalHash8(s) {
  return xalDigestHexLoop(sha256(s), 0n, 4n, null);
}

/** SHA-256 over an unambiguous (u64 length-prefixed) encoding of the parts. */
/** @param {XalStrList} xs @param {XalStrList} acc @returns {string} */
function xalHash16MultiLoop(xs, acc) {
  if ((xs === null)) {
    return xalHash16(bytesConcat(reverse(acc)));
  } else {
    return xalHash16MultiLoop(tail(xs), cons(head(xs), cons(bytesU64(al_len(head(xs))), acc)));
  }
}

/** Compute a length-prefixed SHA-256 content identity over a list of byte strings. */
/** @param {XalStrList} xs @returns {string} */
function xalHash16Multi(xs) {
  return xalHash16MultiLoop(xs, null);
}

/** Hash a string with SHA-256 and return its lowercase hex digest. */
/** @param {string} s @returns {string} */
function xalSha256Hex(s) {
  return xalHash16(s);
}

/** Encode a list of strings with '<len>:<bytes>\n' framing for unambiguous multi-part hashing. */
/** @param {XalStrList} xs @param {XalStrList} acc @returns {string} */
function xalFramePartsLoop(xs, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const x = head(xs);
    return xalFramePartsLoop(tail(xs), cons("\n", cons(x, cons(":", cons(al_str(al_len(x)), acc)))));
  }
}

/** Compute an unambiguous SHA-256 hex digest over framed multi-part inputs. */
/** @param {XalStrList} xs @returns {string} */
function xalSha256MultiHex(xs) {
  return xalSha256Hex(xalFramePartsLoop(xs, null));
}

/** Decode one ASCII hex digit byte to 0..15, or -1 if invalid. */
/** @param {bigint} c @returns {bigint} */
function xalHexNib(c) {
  if (((c >= 48n) && (c <= 57n))) {
    return al_wrap((c - 48n));
  } else if (((c >= 97n) && (c <= 102n))) {
    return al_wrap((c - 87n));
  } else if (((c >= 65n) && (c <= 70n))) {
    return al_wrap((c - 55n));
  } else {
    return -1n;
  }
}

/** Decode the remaining (<8 hex chars) byte pairs at the end of a hex-encoded XAO1 section. */
/** @param {string} s @param {bigint} i @param {bigint} end @param {XalStrList} acc */
function xalHexDecTail(s, i, end, acc) {
  if ((i >= end)) {
    return [bytesConcat(reverse(acc)), null];
  } else {
    const hi = xalHexNib(al_at(s, i));
    const lo = xalHexNib(al_at(s, al_wrap((i + 1n))));
    if (((hi < 0n) || (lo < 0n))) {
      return [null, "Invalid hex digit"];
    } else {
      return xalHexDecTail(s, al_wrap((i + 2n)), end, cons(bytesByte((al_wrap((hi << 4n)) | lo)), acc));
    }
  }
}

/** Fast-path decode 8 hex digits (4 bytes) per iteration into little-endian u32 chunks. */
/** @param {string} s @param {bigint} i @param {bigint} lim @param {bigint} end @param {XalStrList} acc */
function xalHexDecU32(s, i, lim, end, acc) {
  if ((i > lim)) {
    return xalHexDecTail(s, i, end, acc);
  } else {
    const n0 = xalHexNib(al_at(s, i));
    const n1 = xalHexNib(al_at(s, al_wrap((i + 1n))));
    const n2 = xalHexNib(al_at(s, al_wrap((i + 2n))));
    const n3 = xalHexNib(al_at(s, al_wrap((i + 3n))));
    const n4 = xalHexNib(al_at(s, al_wrap((i + 4n))));
    const n5 = xalHexNib(al_at(s, al_wrap((i + 5n))));
    const n6 = xalHexNib(al_at(s, al_wrap((i + 6n))));
    const n7 = xalHexNib(al_at(s, al_wrap((i + 7n))));
    if (((((n0 | n1) | (n2 | n3)) | ((n4 | n5) | (n6 | n7))) < 0n)) {
      return [null, "Invalid hex digit"];
    } else {
      const b0 = (al_wrap((n0 << 4n)) | n1);
      const b1 = (al_wrap((n2 << 4n)) | n3);
      const b2 = (al_wrap((n4 << 4n)) | n5);
      const b3 = (al_wrap((n6 << 4n)) | n7);
      const w = (b0 | (al_wrap((b1 << 8n)) | (al_wrap((b2 << 16n)) | al_wrap((b3 << 24n)))));
      return xalHexDecU32(s, al_wrap((i + 8n)), lim, end, cons(bytesU32(w), acc));
    }
  }
}

/** Decode an even-length hex slice [start, end) into raw section bytes. */
/** @param {string} s @param {bigint} start @param {bigint} end */
function xalHexDecode(s, start, end) {
  const len_2 = al_wrap((end - start));
  if ((len_2 === 0n)) {
    return ["", null];
  } else if ((!((len_2 & 1n) === 0n))) {
    return [null, "Odd-length hex string"];
  } else {
    return xalHexDecU32(s, start, al_wrap((end - 8n)), end, null);
  }
}

/** Tail-recursively encode raw section bytes into lowercase hexadecimal. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {XalStrList} acc @returns {string} */
function xalHexEncLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = al_at(s, i);
    return xalHexEncLoop(s, al_wrap((i + 1n)), n, cons(xalHexCh((b & 15n)), cons(xalHexCh((b >> 4n)), acc)));
  }
}

/** Encode a binary string into lowercase hexadecimal for XAO1 ASCII serialization. */
/** @param {string} s @returns {string} */
function xalHexEncode(s) {
  return xalHexEncLoop(s, 0n, al_len(s), null);
}

/** Parse unsigned decimal digits within a slice, guarding against fixnum overflow. */
/** @param {string} s @param {bigint} i @param {bigint} end @param {bigint} acc */
function xalParseIntDigits(s, i, end, acc) {
  if ((i >= end)) {
    return [acc, true];
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      if ((acc > 100000000000000n)) {
        return [0n, null];
      } else {
        return xalParseIntDigits(s, al_wrap((i + 1n)), end, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
      }
    } else {
      return [0n, null];
    }
  }
}

/** Parse an optional-sign decimal integer directly from a string slice without allocating substrings. */
/** @param {string} s @param {bigint} start @param {bigint} end */
function xalParseIntSlice(s, start, end) {
  if ((start >= end)) {
    return [0n, null];
  } else if ((al_at(s, start) === 45n)) {
    if ((al_wrap((start + 1n)) === end)) {
      return [0n, null];
    } else {
      const [v, ok] = xalParseIntDigits(s, al_wrap((start + 1n)), end, 0n);
      if (al_truthy(ok)) {
        return [al_wrap((0n - v)), true];
      } else {
        return [0n, null];
      }
    }
  } else {
    return xalParseIntDigits(s, start, end, 0n);
  }
}

/** Parse an unsigned non-negative decimal integer from a string slice (rejecting '-' including '-0'). */
/** @param {string} s @param {bigint} start @param {bigint} end */
function xalParseUintSlice(s, start, end) {
  if ((start >= end)) {
    return [0n, null];
  } else {
    return xalParseIntDigits(s, start, end, 0n);
  }
}

/** Check that every byte in [i, end) is an ASCII decimal digit. */
/** @param {string} s @param {bigint} i @param {bigint} end @returns {boolean} */
function xalAllDigitsSlice(s, i, end) {
  if ((i >= end)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xalAllDigitsSlice(s, al_wrap((i + 1n)), end);
    } else {
      return null;
    }
  }
}

/** Test whether slice [start, end) syntactically represents an optional-sign decimal integer. */
/** @param {string} s @param {bigint} start @param {bigint} end @returns {boolean} */
function xalIsIntSlice(s, start, end) {
  if ((start >= end)) {
    return null;
  } else if ((al_at(s, start) === 45n)) {
    return ((al_wrap((start + 1n)) < end) ? xalAllDigitsSlice(s, al_wrap((start + 1n)), end) : null);
  } else {
    return xalAllDigitsSlice(s, start, end);
  }
}

/** Parse unsigned decimal digits up to the signed 61-bit fixnum maximum for capability/uniqueness masks. */
/** @param {string} s @param {bigint} i @param {bigint} end @param {bigint} acc */
function xalParseU60Digits(s, i, end, acc) {
  if ((i >= end)) {
    return [acc, true];
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return [0n, null];
      } else {
        return xalParseU60Digits(s, al_wrap((i + 1n)), end, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return [0n, null];
    }
  }
}

/** Parse a non-negative 60-bit mask integer directly from a string slice. */
/** @param {string} s @param {bigint} start @param {bigint} end */
function xalParseU60Slice(s, start, end) {
  if ((start >= end)) {
    return [0n, null];
  } else {
    return xalParseU60Digits(s, start, end, 0n);
  }
}

/** Detect whether obj-id uses the per-unit local symbol prefix ('o..._') separating private symbols from globals. */
/** @param {string} objId @returns {boolean} */
function xalObjHasLocalPfx(objId) {
  const n = al_len(objId);
  return (
    al_bool((n >= 3n)) &&
    (
      al_bool((!(al_equal(objId, "_runtime")))) &&
      (al_bool((al_at(objId, 0n) === 111n)) && al_bool((al_at(objId, al_wrap((n - 1n))) === 95n)))
    )
  );
}

/** Check whether a symbol name ends with '_body' (used to identify internal tail-entry labels). */
/** @param {string} sym_2 @returns {boolean} */
function xalBodySuffixP(sym_2) {
  const n = al_len(sym_2);
  return ((n >= 5n) ? stringEqAt(sym_2, al_wrap((n - 5n)), "_body") : null);
}

/**
 * Every compiler-emitted public function has a corresponding closure.
 * Older XAO1 compilers also emitted tail entries under xfn:*_body.
 */
/** @param {readonly XalStrIntPair[]} defs @param {XalStrSet} acc @returns {XalStrSet} */
function xalBodyNameClosures(defs, acc) {
  if ((defs === null)) {
    return acc;
  } else {
    const sym_2 = head(head(defs));
    return xalBodyNameClosures(tail(defs), (
      (al_truthy(stringEqAt(sym_2, 0n, "xclo:")) && al_truthy(xalBodySuffixP(sym_2)))
        ? mapPut(acc, sym_2, true)
        : acc
    ));
  }
}

/** Test whether a symbol belongs exclusively to this object unit via its obj-id prefix. */
/** @param {string} sym_2 @param {string} objId @param {boolean} hasPfx @returns {boolean} */
function xalIsPrivateSym(sym_2, objId, hasPfx) {
  return (al_truthy(hasPfx) ? stringEqAt(sym_2, 0n, objId) : null);
}

/** Identify unit-private .text labels (xbody:* and unexported xfn:*_body tail entries). */
/** @param {string} sym_2 @param {XalStrSet} bodyClosures @returns {boolean} */
function xalIsPrivateTextSym(sym_2, bodyClosures) {
  return al_or(
    stringEqAt(sym_2, 0n, "xbody:"),
    () => (
      al_truthy(stringEqAt(sym_2, 0n, "xfn:"))
        ? (
          al_truthy(xalBodySuffixP(sym_2))
            ? al_bool((!(bodyClosures.has(("xclo:" + xalSliceOpt(sym_2, 4n, al_len(sym_2)))))))
            : null
        )
        : null
    )
  );
}

/** Split defs into (global-defs-bin, updated-loc-map) where loc-map[sym] = 0x80000000 | (sec<<29) | off */
/** @param {readonly XalStrIntPair[]} defs @param {string} objId @param {boolean} hasPfx @param {bigint} sec @param {bigint} secLen @param {XalIntMap} locMap @param {XalStrList} gacc @returns {readonly unknown[]} */
function xalSplitDefsLoop(defs, objId, hasPfx, sec, secLen, locMap, bodyClosures, gacc) {
  if ((defs === null)) {
    return [((gacc === null) ? "" : bytesConcat(reverse(gacc))), locMap];
  } else {
    const d = head(defs);
    const sym_2 = head(d);
    const off = tail(d);
    if (((off < 0n) ||
      (off > secLen) ||
      (off >= 536870912n) ||
      (((sec === 1n) || (sec === 2n)) && (secLen === 0n)))) {
      throw new Error(("Object " + objId + ": def " + sym_2 + " offset " + al_str(off) + " out of range"));
    } else if ((al_truthy(xalIsPrivateSym(sym_2, objId, hasPfx)) ||
      ((sec === 0n) && al_truthy(xalIsPrivateTextSym(sym_2, bodyClosures))))) {
      const code = (2147483648n | (al_wrap((sec << 29n)) | off));
      return xalSplitDefsLoop(tail(defs), objId, hasPfx, sec, secLen, mapPut(locMap, sym_2, code), bodyClosures, gacc);
    } else {
      return xalSplitDefsLoop(tail(defs), objId, hasPfx, sec, secLen, locMap, bodyClosures, cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(off), gacc))));
    }
  }
}

/** Partition section definitions into packed global defs binary and a local target-code map. */
/** @param {readonly XalStrIntPair[]} defs @param {string} objId @param {boolean} hasPfx @param {bigint} sec @param {bigint} secLen @param {XalIntMap} locMap */
function xalSplitDefs(defs, objId, hasPfx, sec, secLen, locMap, bodyClosures) {
  const r = xalSplitDefsLoop(defs, objId, hasPfx, sec, secLen, locMap, bodyClosures, null);
  return [al_at(r, 0n), al_at(r, 1n)];
}

/** Split cdata defs into (other-global-defs-bin, xclo-defs-bin, updated-loc-map, local-xclo-map) */
/** @param {readonly XalStrIntPair[]} defs @param {string} objId @param {boolean} hasPfx @param {bigint} clen @param {XalIntMap} locMap @param {XalIntMap} xcloMap @param {XalStrList} gacc @param {XalStrList} xacc @returns {readonly unknown[]} */
function xalSplitCdataDefsLoop(defs, objId, hasPfx, clen, locMap, xcloMap, gacc, xacc) {
  if ((defs === null)) {
    return [
      ((gacc === null) ? "" : bytesConcat(reverse(gacc))),
      ((xacc === null) ? "" : bytesConcat(reverse(xacc))),
      locMap,
      xcloMap
    ];
  } else {
    const d = head(defs);
    const sym_2 = head(d);
    const off = tail(d);
    if (((off < 0n) || (off > clen) || (off >= 536870912n) || (clen === 0n))) {
      throw new Error(("Object " + objId + ": CDATA_DEF " + sym_2 + " offset " + al_str(off) + " out of range"));
    } else if (al_truthy(xalIsPrivateSym(sym_2, objId, hasPfx))) {
      const code = (2147483648n | (1610612736n | off));
      return xalSplitCdataDefsLoop(tail(defs), objId, hasPfx, clen, mapPut(locMap, sym_2, code), xcloMap, gacc, xacc);
    } else if (((al_len(sym_2) >= 5n) && al_truthy(stringEqAt(sym_2, 0n, "xclo:")))) {
      return xalSplitCdataDefsLoop(tail(defs), objId, hasPfx, clen, locMap, mapPut(xcloMap, sym_2, off), gacc, cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(off), xacc))));
    } else {
      return xalSplitCdataDefsLoop(tail(defs), objId, hasPfx, clen, locMap, xcloMap, cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(off), gacc))), xacc);
    }
  }
}

/** Partition .cdata defs into global defs, deferred xclo:* closure defs, and unit-local offset maps. */
/** @param {readonly XalStrIntPair[]} defs @param {readonly unknown[]} meta @param {XalIntMap} locMap */
function xalSplitCdataDefs(defs, meta, locMap) {
  const r = xalSplitCdataDefsLoop(defs, al_at(meta, 0n), al_at(meta, 1n), al_at(meta, 2n), locMap, new Map(), null, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Resolve relocations against local target codes or intern external symbol names into dense indices. */
/** @param {readonly XalIntStrPair[]} rels @param {XalIntMap} locMap @param {XalIntMap} smap @param {XalStrList} srev @param {bigint} cnt @param {readonly XalIntPair[]} out @returns {readonly unknown[]} */
function xalInternRelsLoop(rels, locMap, smap, srev, cnt, out) {
  if ((rels === null)) {
    return [reverse(out), smap, srev, cnt];
  } else {
    const r = head(rels);
    const off = head(r);
    const sym_2 = tail(r);
    const lv = (locMap.get(sym_2) ?? null);
    if (al_truthy(lv)) {
      return xalInternRelsLoop(tail(rels), locMap, smap, srev, cnt, cons(cons(off, lv), out));
    } else {
      const sv = (smap.get(sym_2) ?? null);
      if (al_truthy(sv)) {
        return xalInternRelsLoop(tail(rels), locMap, smap, srev, cnt, cons(cons(off, sv), out));
      } else {
        return xalInternRelsLoop(tail(rels), locMap, mapPut(smap, sym_2, cnt), cons(sym_2, srev), al_wrap((cnt + 1n)), cons(cons(off, cnt), out));
      }
    }
  }
}

/** Intern a section's relocations into local target codes and external symbol table indices. */
/** @param {readonly XalIntStrPair[]} rels @param {XalIntMap} locMap @param {XalIntMap} smap @param {XalStrList} srev @param {bigint} cnt */
function xalInternRels(rels, locMap, smap, srev, cnt) {
  const r = xalInternRelsLoop(rels, locMap, smap, srev, cnt, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Serialize sorted (offset . target_code) relocation pairs into packed 8-byte binary records. */
/** @param {readonly XalIntPair[]} rps @param {XalStrList} acc @returns {string} */
function xalPackRelPairsLoop(rps, acc) {
  if ((rps === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const p = head(rps);
    return xalPackRelPairsLoop(tail(rps), cons(bytesU32(tail(p)), cons(bytesU32(head(p)), acc)));
  }
}

/** Sort x86-64 relocations by offset and pack them into the XAO7 binary relocation table. */
/** @param {readonly XalIntPair[]} rps @returns {string} */
function xalPackRelPairs(rps) {
  if ((rps === null)) {
    return "";
  } else {
    return xalPackRelPairsLoop(xalSortByCarFx(rps), null);
  }
}

/** Pair each AArch64 relocation with its low 29-bit byte offset so sorting ignores the 3-bit kind tag. */
/** @template V @param {readonly [bigint, V][]} rps @param {readonly [bigint, [bigint, V]][]} acc @returns {readonly [bigint, [bigint, V]][]} */
function xalTagOff29(rps, acc) {
  if ((rps === null)) {
    return reverse(acc);
  } else {
    const p = head(rps);
    return xalTagOff29(tail(rps), cons(cons((head(p) & 536870911n), p), acc));
  }
}

/** Strip temporary 29-bit sort keys after ordering AArch64 relocations by byte offset. */
/** @template V @param {readonly [bigint, V][]} tagged @param {readonly V[]} acc @returns {readonly V[]} */
function xalUntagRelPairs(tagged, acc) {
  if ((tagged === null)) {
    return reverse(acc);
  } else {
    return xalUntagRelPairs(tail(tagged), cons(tail(head(tagged)), acc));
  }
}

/** Sort AArch64 relocations by low-29-bit offset and pack them into the XAO7 relocation table. */
/** @param {readonly XalIntPair[]} rps @returns {string} */
function xalPackRelPairsA64(rps) {
  if ((rps === null)) {
    return "";
  } else {
    return xalPackRelPairsLoop(xalUntagRelPairs(xalSortByCarFx(xalTagOff29(rps, null)), null), null);
  }
}

/** Serialize interned external symbol names into u32-length-prefixed binary records. */
/** @param {XalStrList} syms @param {XalStrList} acc @returns {string} */
function xalPackSymsLoop(syms, acc) {
  if ((syms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = head(syms);
    return xalPackSymsLoop(tail(syms), cons(s, cons(bytesU32(al_len(s)), acc)));
  }
}

/** Parse an '@cdata+<off>' reference into a validated .cdata byte offset (or nil if sym is not an @cdata+ token). */
/** @param {string} sym_2 @param {bigint} clen @param {bigint} need */
function xalParseCdataRef(sym_2, clen, need) {
  if (((al_len(sym_2) >= 7n) && al_truthy(stringEqAt(sym_2, 0n, "@cdata+")))) {
    const [off, ok] = xalParseIntSlice(sym_2, 7n, al_len(sym_2));
    if ((al_truthy(ok) && (off >= 0n) && (al_wrap((off + need)) <= clen))) {
      return off;
    } else {
      throw new Error(("Malformed @cdata offset: " + sym_2));
    }
  } else {
    return null;
  }
}

/** Pack EXPORT entries, replacing local xclo/cstr symbols (and @cdata+<off> refs) with validated direct .cdata offsets. */
/** @param {XalVecList} exps @param {XalIntMap} locMap @param {XalIntMap} xcloMap @param {bigint} clen @param {XalStrList} acc @returns {string} */
function xalPackExportsLoop(exps, locMap, xcloMap, clen, acc) {
  if ((exps === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const e = head(exps);
    const fn = al_at(e, 0n);
    const clo = al_at(e, 1n);
    const cstr = al_at(e, 2n);
    const ar = al_at(e, 3n);
    const a0 = cons(fn, cons(bytesU32(al_len(fn)), acc));
    const xoff0 = xalParseCdataRef(clo, clen, 16n);
    const xoff = ((xoff0 === null) ? (xcloMap.get(clo) ?? null) : xoff0);
    const a1 = ((xoff === null) ? cons(clo, cons(bytesU32(al_len(clo)), cons(bytesU32(4294967295n), a0))) : (((xoff >= 0n) && (al_wrap((xoff + 16n)) <= clen)) ? cons(bytesU32(xoff), a0) : (() => { throw new Error(("Malformed EXPORT local closure offset: " + clo)); })()));
    const coff0 = xalParseCdataRef(cstr, clen, 8n);
    const lv = ((coff0 === null) ? (locMap.get(cstr) ?? null) : null);
    if ((!(coff0 === null))) {
      return xalPackExportsLoop(tail(exps), locMap, xcloMap, clen, cons(bytesU32(ar), cons(bytesU32(coff0), a1)));
    } else if ((al_truthy(lv) && (((lv >> 29n) & 3n) === 3n))) {
      const coff = (lv & 536870911n);
      if (((coff >= 0n) && (al_wrap((coff + 8n)) <= clen))) {
        return xalPackExportsLoop(tail(exps), locMap, xcloMap, clen, cons(bytesU32(ar), cons(bytesU32(coff), a1)));
      } else {
        throw new Error(("Malformed EXPORT local cstring offset: " + cstr));
      }
    } else {
      return xalPackExportsLoop(tail(exps), locMap, xcloMap, clen, cons(bytesU32(ar), cons(cstr, cons(bytesU32(al_len(cstr)), cons(bytesU32(4294967295n), a1)))));
    }
  }
}

/** Check whether a .text definition list defines '_start', identifying the runtime object. */
/** @param {readonly XalStrIntPair[]} defs @returns {boolean} */
function xalHasStartDef(defs) {
  if ((defs === null)) {
    return null;
  } else if (al_equal(caar(defs), "_start")) {
    return true;
  } else {
    return xalHasStartDef(tail(defs));
  }
}

/** Serialize a sorted string->u64 map into packed binary [u32 slen, name, u64 val] entries. */
/** @param {XalStrList} keys @param {XalIntMap} mp @param {XalStrList} acc @returns {string} */
function xalPackU64MapLoop(keys, mp, acc) {
  if ((keys === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const k = head(keys);
    return xalPackU64MapLoop(tail(keys), mp, cons(bytesU64(al_map_get_or(mp, k, 0n)), cons(k, cons(bytesU32(al_len(k)), acc))));
  }
}

/** Deterministically pack a uniqueness or capability bitmask map into canonical XAO7 binary form. */
/** @param {XalIntMap} mp @returns {string} */
function xalPackU64Map(mp) {
  const keys = mapKeys(mp);
  if ((keys === null)) {
    return "";
  } else {
    return xalPackU64MapLoop(xalSortStrList(keys), mp, null);
  }
}

/** Tail-recursively unpack [u32 slen, name, u64 val] entries into a HAMT map. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntMap} mp @returns {XalIntMap} */
function xalUnpackU64MapLoop(bin, pos, n, mp) {
  if ((pos >= n)) {
    return mp;
  } else {
    const [nm, p1] = xalReadStrAt(bin, pos);
    const val = xalReadU64At(bin, p1);
    return xalUnpackU64MapLoop(bin, al_wrap((p1 + 8n)), n, mapPut(mp, nm, val));
  }
}

/** Unpack a binary uniqueness or capability bitmask table from an XAO7 object. */
/** @param {string} bin @returns {XalIntMap} */
function xalUnpackU64Map(bin) {
  if ((al_len(bin) === 0n)) {
    return new Map();
  } else {
    return xalUnpackU64MapLoop(bin, 0n, al_len(bin), new Map());
  }
}

/** Build a lookup map from every .cdata label to its local byte offset for compact XAO7 BTBL packing. */
/** @param {readonly XalStrIntPair[]} defs @param {XalIntMap} mp @returns {XalIntMap} */
function xalBuildCdataOffMap(defs, mp) {
  if ((defs === null)) {
    return mp;
  } else {
    const d = head(defs);
    return xalBuildCdataOffMap(tail(defs), mapPut(mp, head(d), tail(d)));
  }
}

/** Pack one BTBL closure or cstring field as a direct .cdata u32 offset (rejecting out-of-bounds local defs) or external symbol name. */
/** @param {string} sym_2 @param {XalIntMap} cmap @param {bigint} clen @param {bigint} need @param {XalStrList} acc @returns {XalStrList} */
function xalPackBtblField(sym_2, cmap, clen, need, acc) {
  if (((al_len(sym_2) >= 7n) && al_truthy(stringEqAt(sym_2, 0n, "@cdata+")))) {
    const [off, ok] = xalParseIntSlice(sym_2, 7n, al_len(sym_2));
    if ((al_truthy(ok) && (off >= 0n) && (al_wrap((off + need)) <= clen))) {
      return cons(bytesU32(off), acc);
    } else {
      throw new Error(("Malformed BTBL @cdata offset: " + sym_2));
    }
  } else {
    const off = (cmap.get(sym_2) ?? null);
    if ((!(off === null))) {
      if (((off >= 0n) && (al_wrap((off + need)) <= clen))) {
        return cons(bytesU32(off), acc);
      } else {
        throw new Error(("Malformed BTBL local .cdata offset: " + sym_2));
      }
    } else {
      return cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(4294967295n), acc)));
    }
  }
}

/** Pack BTBL (clo . cstr) pairs into compact XAO7 binary records. */
/** @param {readonly XalStrPair[]} btbl @param {XalIntMap} cmap @param {bigint} clen @param {XalStrList} acc @returns {string} */
function xalPackBtblLoop(btbl, cmap, clen, acc) {
  if ((btbl === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const e = head(btbl);
    const __th_1 = acc;
    const __th_2 = xalPackBtblField(head(e), cmap, clen, 16n, __th_1);
    const __th_3 = xalPackBtblField(tail(e), cmap, clen, 1n, __th_2);
    return xalPackBtblLoop(tail(btbl), cmap, clen, __th_3);
  }
}

/** Assemble the 25-slot packed XaoObject vector from raw parsed sections, pre-resolving local relocs, exports, and BTBL. */
/** @param {string} objId @param {boolean} isRt @param {string} textB @param {readonly XalStrIntPair[]} textDefs @param {readonly XalIntStrPair[]} textRel32 @param {string} gdataB @param {readonly XalStrIntPair[]} gdataDefs @param {string} mdataB @param {readonly XalStrIntPair[]} mdataDefs @param {string} cdataB @param {readonly XalStrIntPair[]} cdataDefs @param {readonly XalIntStrPair[]} cdataRel64 @param {XalVecList} exports @param {boolean} isA64 @param {readonly XalStrPair[]} btbl @returns {readonly unknown[]} */
function xalBuildObjFull(objId, initSym, isRt, textB, textDefs, textRel32, gdataB, gdataDefs, mdataB, mdataDefs, cdataB, cdataDefs, cdataRel64, exports, isA64, btbl, userTextEnd) {
  const rt = (
    al_truthy(isRt)
      ? isRt
      : (
        al_equal(objId, "_runtime")
          ? true
          : (al_equal(objId, "rt") ? true : (al_equal(objId, "runtime") ? true : xalHasStartDef(textDefs)))
      )
  );
  const hasPfx = ((!al_truthy(rt)) ? xalObjHasLocalPfx(objId) : null);
  const clen = al_len(cdataB);
  const cmap = ((btbl === null) ? new Map() : xalBuildCdataOffMap(cdataDefs, new Map()));
  return xalBinds((tdBin(lm1)(xalSplitDefs(textDefs, objId, hasPfx, 0n, al_len(textB), new Map(), xalBodyNameClosures(cdataDefs, new Map()))))(
    gdBin(lm2)(xalSplitDefs(gdataDefs, objId, hasPfx, 1n, al_len(gdataB), lm1, null)),
    mdBin(lm3)(xalSplitDefs(mdataDefs, objId, hasPfx, 2n, al_len(mdataB), lm2, null)),
    (cdBin(xcBin, lm4, xcloMap))(xalSplitCdataDefs(cdataDefs, [objId, hasPfx, clen], lm3)),
    (trIdx(smap1, srev1, cnt1))(xalInternRels(textRel32, lm4, new Map(), null, 0n)),
    (crIdx(_smap2, srev2, _cnt2))(xalInternRels(cdataRel64, lm4, smap1, srev1, cnt1))
  ), [
    objId,
    initSym,
    rt,
    textB,
    gdataB,
    mdataB,
    cdataB,
    tdBin,
    gdBin,
    mdBin,
    cdBin,
    (al_truthy(isA64) ? xalPackRelPairsA64(trIdx) : xalPackRelPairs(trIdx)),
    xalPackRelPairs(crIdx),
    ((srev2 === null) ? "" : xalPackSymsLoop(reverse(srev2), null)),
    ((exports === null) ? "" : xalPackExportsLoop(exports, lm4, xcloMap, clen, null)),
    xcBin,
    "",
    "",
    "",
    "",
    null,
    null,
    (al_truthy(isA64) ? true : null),
    ((btbl === null) ? "" : xalPackBtblLoop(btbl, cmap, clen, null)),
    userTextEnd,
    "",
    ""
  ]);
}

/** Assemble a 25-slot packed XaoObject vector with no BTBL or user-text-end metadata. */
/** @param {string} objId @param {boolean} isRt @param {string} textB @param {readonly XalStrIntPair[]} textDefs @param {readonly XalIntStrPair[]} textRel32 @param {string} gdataB @param {readonly XalStrIntPair[]} gdataDefs @param {string} mdataB @param {readonly XalStrIntPair[]} mdataDefs @param {string} cdataB @param {readonly XalStrIntPair[]} cdataDefs @param {readonly XalIntStrPair[]} cdataRel64 @param {XalVecList} exports @param {boolean} isA64 @returns {readonly unknown[]} */
function xalBuildObjArch(objId, initSym, isRt, textB, textDefs, textRel32, gdataB, gdataDefs, mdataB, mdataDefs, cdataB, cdataDefs, cdataRel64, exports, isA64) {
  return xalBuildObjFull(objId, initSym, isRt, textB, textDefs, textRel32, gdataB, gdataDefs, mdataB, mdataDefs, cdataB, cdataDefs, cdataRel64, exports, isA64, null, null);
}

/** Assemble an x86-64 XaoObject vector from raw parsed XAO1 sections. */
/** @param {string} objId @param {boolean} isRt @param {string} textB @param {readonly XalStrIntPair[]} textDefs @param {readonly XalIntStrPair[]} textRel32 @param {string} gdataB @param {readonly XalStrIntPair[]} gdataDefs @param {string} mdataB @param {readonly XalStrIntPair[]} mdataDefs @param {string} cdataB @param {readonly XalStrIntPair[]} cdataDefs @param {readonly XalIntStrPair[]} cdataRel64 @param {XalVecList} exports @returns {readonly unknown[]} */
function xalBuildObj(objId, initSym, isRt, textB, textDefs, textRel32, gdataB, gdataDefs, mdataB, mdataDefs, cdataB, cdataDefs, cdataRel64, exports) {
  return xalBuildObjFull(objId, initSym, isRt, textB, textDefs, textRel32, gdataB, gdataDefs, mdataB, mdataDefs, cdataB, cdataDefs, cdataRel64, exports, null, null, null);
}

/** XAO7 wire section names in header order (the section bytes follow the 92-byte header in the same order). */
// local
/** @returns {XalStrList} */
function xalXao7SecNames() {
  return [
    "obj_id",
    "init_sym",
    "text",
    "gdata",
    "mdata",
    "cdata",
    "text_defs",
    "gdata_defs",
    "mdata_defs",
    "cdata_defs",
    "text_rel32",
    "cdata_rel64",
    "rel_syms",
    "exports",
    "xclo_defs",
    "uexp",
    "uchk",
    "cexp",
    "cchk",
    "btbl"
  ];
}

/** Collect slots [i, end) of v in order in front of tail. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} end @returns {readonly unknown[]} */
function xalVecSlots(v, i, end, tail_2) {
  if ((i >= end)) {
    return tail_2;
  } else {
    return xalVecSlots(v, i, al_wrap((end - 1n)), cons(al_at(v, al_wrap((end - 1n))), tail_2));
  }
}

/** Prepend the u32 length word of every section (in reverse order) to acc. */
// local
/** @param {XalStrList} xs @param {XalStrList} acc @returns {XalStrList} */
function xalU32LensRev(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xalU32LensRev(tail(xs), cons(bytesU32(al_len(head(xs))), acc));
  }
}

/** XAO2 (wire magic "XAO7" with pre-resolved local relocs, local export clo/cstr offsets, lazy xclo defs, !unique & effect cap tables, arch flag, BTBL & user_text_end) */
/** @param {readonly unknown[]} obj @returns {string} */
function xalEncodeXao2(obj) {
  const initSym = al_at(obj, 1n);
  const isA64 = al_vec_get_or(obj, 22n, null);
  const flags = ((al_truthy(al_at(obj, 2n)) ? 1n : 0n) | ((al_truthy(initSym) ? 2n : 0n) | ((al_truthy(al_at(obj, 20n)) ? 4n : 0n) | ((al_truthy(al_at(obj, 21n)) ? 8n : 0n) | (al_truthy(isA64) ? 16n : 0n)))));
  const secs = cons(
    al_at(obj, 0n),
    cons((al_truthy(initSym) ? initSym : ""), xalVecSlots(obj, 3n, 20n, [xalObjBtbl(obj)]))
  );
  const ute = ((al_len(obj) > 24n) ? al_at(obj, 24n) : null);
  const uteU32 = ((ute === null) ? 4294967295n : ute);
  const be = xalT18cObjBexp(obj);
  const bc = xalT18cObjBchk(obj);
  const is8 = (al_bool((al_len(be) > 0n)) || al_bool((al_len(bc) > 0n)));
  const secs8 = (al_truthy(is8) ? xalRevAppend(reverse(secs), [be, bc]) : secs);
  return bytesConcat(
    cons(
      (al_truthy(is8) ? "XAO8" : "XAO7"),
      cons(bytesU32(flags), xalRevAppend(xalU32LensRev(secs8, null), cons(bytesU32(uteU32), secs8)))
    )
  );
}

/** Return the next packed BTBL/EXPORT field offset, or -1 for truncated or out-of-bounds data. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {bigint} clen @param {bigint} need @returns {bigint} */
function xalBtblFieldEnd(bin, pos, n, clen, need) {
  const p1 = al_wrap((pos + 4n));
  if ((p1 > n)) {
    return -1n;
  } else {
    const off = bytesU32At(bin, pos);
    if ((off === 4294967295n)) {
      const p2 = al_wrap((p1 + 4n));
      if ((p2 > n)) {
        return -1n;
      } else {
        const slen = bytesU32At(bin, p1);
        if (((slen > 268435456n) || (slen > al_wrap((n - p2))))) {
          return -1n;
        } else {
          return al_wrap((p2 + slen));
        }
      }
    } else if ((al_wrap((off + need)) <= clen)) {
      return p1;
    } else {
      return -1n;
    }
  }
}

/** Validate packed BTBL framing and local .cdata bounds before exposing an XAO7 payload. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {bigint} clen @returns {boolean} */
function xalValidateBtblBin(bin, pos, n, clen) {
  if ((pos === n)) {
    return true;
  } else if ((al_wrap((pos + 8n)) > n)) {
    return null;
  } else {
    const clo = bytesU32At(bin, pos);
    const name = bytesU32At(bin, al_wrap((pos + 4n)));
    if (((!(clo === 4294967295n)) && (!(name === 4294967295n)))) {
      return (
        (al_wrap((clo + 16n)) <= clen)
          ? ((name < clen) ? xalValidateBtblBin(bin, al_wrap((pos + 8n)), n, clen) : null)
          : null
      );
    } else {
      const p1 = xalBtblFieldEnd(bin, pos, n, clen, 16n);
      if ((p1 < 0n)) {
        return null;
      } else {
        const p2 = xalBtblFieldEnd(bin, p1, n, clen, 1n);
        return ((p2 >= 0n) ? xalValidateBtblBin(bin, p2, n, clen) : null);
      }
    }
  }
}

/**
 * Accept only CAP_CHECKED masks built from defined capability bits (0..9 = 1023) plus optional verified
 * effect-poly closure bit 16, which is meaningless without a non-zero capability mask. BigInt-safe range
 * guards run first so a forged 64-bit word can never reach `fxand`.
 */
/** @returns {boolean} */
function xalCchkMaskValidP(v) {
  return (
    al_bool((v >= 0n)) &&
    (
      al_bool((v <= 131071n)) &&
      (
        al_bool(((v & 66559n) === v)) &&
        (al_bool(((v & 65536n) === 0n)) || al_bool(((v & 1023n) > 0n)))
      )
    )
  );
}

/**
 * Walk a packed CAP_CHECKED section ([u32 slen, name, u64 cmask]*) rejecting bad framing, a non-zero mask
 * high word, and any mask bit the linker never validated, so a stale or forged .xao2 cannot smuggle one in.
 */
/** @param {string} bin @param {bigint} pos @param {bigint} end @returns {boolean} */
function xalValidateCchkBin(bin, pos, end) {
  if ((pos >= end)) {
    return al_bool((pos === end));
  } else if ((al_wrap((pos + 4n)) > end)) {
    return null;
  } else {
    const slen = bytesU32At(bin, pos);
    if (((slen > 268435456n) || (slen > al_wrap((end - al_wrap((pos + 4n))))))) {
      return null;
    } else {
      const vpos = al_wrap((al_wrap((pos + 4n)) + slen));
      const npos = al_wrap((vpos + 8n));
      if ((npos > end)) {
        return null;
      } else {
        return (
          (bytesU32At(bin, al_wrap((vpos + 4n))) === 0n)
            ? (
              al_truthy(xalCchkMaskValidP(bytesU32At(bin, vpos)))
                ? xalValidateCchkBin(bin, npos, end)
                : null
            )
            : null
        );
      }
    }
  }
}

/**
 * Bound-check each u32 section length of the XAO7 header from hpos, returning the 21 section start offsets
 * p0..p20 (p20 is the end of the last section) as a vector.
 */
// local
/** @param {string} raw @param {XalStrList} names @param {bigint} hpos @param {bigint} pos @param {XalIntList} acc @returns {readonly unknown[]} */
function xalXao7Bounds(raw, names, hpos, pos, acc) {
  if ((names === null)) {
    return vec(...(reverse(cons(pos, acc))));
  } else {
    return xalXao7Bounds(raw, tail(names), al_wrap((hpos + 4n)), al_wrap((pos + xalCheckSecLen(bytesU32At(raw, hpos), head(names)))), cons(pos, acc));
  }
}

/** Slice XAO7 sections [i, end) out of raw by their start offsets pv, in order, in front of tail. */
// local
/** @param {string} raw @param {readonly unknown[]} pv @param {bigint} i @param {bigint} end @returns {readonly unknown[]} */
function xalXao7Slices(raw, pv, i, end, tail_2) {
  if ((i >= end)) {
    return tail_2;
  } else {
    return xalXao7Slices(raw, pv, i, al_wrap((end - 1n)), cons(xalSliceOpt(raw, al_at(pv, al_wrap((end - 1n))), al_at(pv, end)), tail_2));
  }
}

/** Validate packed `[u32 off, u32 slen, sym]*` definition table framing and optional max-offset bound (`max-off < 0` skips). */
// local
/** @param {string} bin @param {bigint} pos @param {bigint} end @param {bigint} maxOff @returns {boolean} */
function xalValidateDefsBin(bin, pos, end, maxOff) {
  if ((pos >= end)) {
    return al_bool((pos === end));
  } else if ((al_wrap((pos + 8n)) > end)) {
    return null;
  } else {
    const off = bytesU32At(bin, pos);
    const slen = bytesU32At(bin, al_wrap((pos + 4n)));
    if ((((maxOff >= 0n) && (off > maxOff)) ||
      (slen > 268435456n) ||
      (slen > al_wrap((end - al_wrap((pos + 8n))))))) {
      return null;
    } else {
      return xalValidateDefsBin(bin, al_wrap((al_wrap((pos + 8n)) + slen)), end, maxOff);
    }
  }
}

/** Validate packed `[u32 slen, sym]*` string table framing (`rel_syms`), returning entry count or -1 if malformed. */
// local
/** @param {string} bin @param {bigint} pos @param {bigint} end @param {bigint} cnt @returns {bigint} */
function xalCountSymsBin(bin, pos, end, cnt) {
  if ((pos >= end)) {
    if ((pos === end)) {
      return cnt;
    } else {
      return -1n;
    }
  } else if ((al_wrap((pos + 4n)) > end)) {
    return -1n;
  } else {
    const slen = bytesU32At(bin, pos);
    if (((slen > 268435456n) || (slen > al_wrap((end - al_wrap((pos + 4n))))))) {
      return -1n;
    } else {
      return xalCountSymsBin(bin, al_wrap((al_wrap((pos + 4n)) + slen)), end, al_wrap((cnt + 1n)));
    }
  }
}

/** Validate packed EXPORT records (`[u32 fnlen, fn, clo-field, cstr-field, u32 arity]*`) and local .cdata bounds. */
// local
/** @param {string} bin @param {bigint} pos @param {bigint} end @param {bigint} clen @returns {boolean} */
function xalValidateExportsBin(bin, pos, end, clen) {
  if ((pos >= end)) {
    return al_bool((pos === end));
  } else if ((al_wrap((pos + 4n)) > end)) {
    return null;
  } else {
    const fnlen = bytesU32At(bin, pos);
    if (((fnlen > 268435456n) || (fnlen > al_wrap((end - al_wrap((pos + 4n))))))) {
      return null;
    } else {
      const p1 = al_wrap((al_wrap((pos + 4n)) + fnlen));
      const p2 = xalBtblFieldEnd(bin, p1, end, clen, 16n);
      if ((p2 < 0n)) {
        return null;
      } else {
        const p3 = xalBtblFieldEnd(bin, p2, end, clen, 8n);
        return (
          (p3 >= 0n)
            ? ((al_wrap((p3 + 4n)) <= end) ? xalValidateExportsBin(bin, al_wrap((p3 + 4n)), end, clen) : null)
            : null
        );
      }
    }
  }
}

/** Validate packed relocation records (`[u32 off, u32 tc]*`): patch site bounds, local section bounds, and ext sym index. */
// local
/** @param {string} bin @param {bigint} pos @param {bigint} end @param {readonly bigint[]} secLens @param {bigint} nsyms @param {boolean} isText @param {boolean} isA64 @returns {boolean} */
function xalValidateRelsBin(bin, pos, end, secLens, nsyms, isText, isA64) {
  if ((pos >= end)) {
    return al_bool((pos === end));
  } else if ((al_wrap((pos + 8n)) > end)) {
    return null;
  } else {
    const rawOff = bytesU32At(bin, pos);
    const tc = bytesU32At(bin, al_wrap((pos + 4n)));
    const siteOk = ((al_truthy(isText) && al_truthy(isA64)) ? (() => {
      const kind = (rawOff >> 29n);
      const off = (rawOff & 536870911n);
      const sz = ((kind >= 2n) ? 8n : 4n);
      return (
        al_bool((kind <= 3n)) &&
        (
          (al_bool((kind === 3n)) || al_bool(((off & 3n) === 0n))) &&
          al_bool((al_wrap((off + sz)) <= al_at(secLens, 0n)))
        )
      );
    })() : (al_truthy(isText) ? al_bool((al_wrap((rawOff + 4n)) <= al_at(secLens, 0n))) : al_bool((al_wrap((rawOff + 8n)) <= al_at(secLens, 3n)))));
    const tgtOk = (
      (tc >= 2147483648n)
        ? al_bool(((tc & 536870911n) <= al_at(secLens, ((tc >> 29n) & 3n))))
        : al_bool((tc < nsyms))
    );
    return (
      al_truthy(siteOk)
        ? (
          al_truthy(tgtOk)
            ? xalValidateRelsBin(bin, al_wrap((pos + 8n)), end, secLens, nsyms, isText, isA64)
            : null
        )
        : null
    );
  }
}

/** Validate packed `[u32 slen, name, u64 val]*` metadata table framing (`uexp`, `uchk`, `cexp`). */
// local
/** @param {string} bin @param {bigint} pos @param {bigint} end @returns {boolean} */
function xalValidateU64TblBin(bin, pos, end) {
  if ((pos >= end)) {
    return al_bool((pos === end));
  } else if ((al_wrap((pos + 4n)) > end)) {
    return null;
  } else {
    const slen = bytesU32At(bin, pos);
    if (((slen > 268435456n) || (al_wrap((slen + 8n)) > al_wrap((end - al_wrap((pos + 4n))))))) {
      return null;
    } else {
      return xalValidateU64TblBin(bin, al_wrap((al_wrap((pos + 12n)) + slen)), end);
    }
  }
}

/**
 * Validate XAO7 / XAO8 magic, section lengths, user_text_end, and alignment, and slice a cached binary into a 27-slot
 * XaoObject. An `XAO8` object (Wave-T18) carries two more sections, the borrow masks `bexp` / `bchk` (slots 25 and
 * 26); an `XAO7` object decodes with both empty.
 */
/** @param {string} raw */
function xalDecodeXao2(raw) {
  const n = al_len(raw);
  const is8 = xalT18cXao8P(raw);
  const hdr = (al_truthy(is8) ? 100n : 92n);
  const last = (al_truthy(is8) ? 22n : 20n);
  if (((n < hdr) || (!(al_truthy(is8) || al_truthy(stringEqAt(raw, 0n, "XAO7")))))) {
    throw new Error("Invalid XAO7 magic or truncated header");
  } else {
    const flags = bytesU32At(raw, 4n);
    const isA64 = al_bool((!((flags & 16n) === 0n)));
    const pv = xalXao7Bounds(raw, (al_truthy(is8) ? xalT18cXao8SecNames() : xalXao7SecNames()), 8n, hdr, null);
    const lId = al_wrap((al_at(pv, 1n) - al_at(pv, 0n)));
    const lTb = al_wrap((al_at(pv, 3n) - al_at(pv, 2n)));
    const lGb = al_wrap((al_at(pv, 4n) - al_at(pv, 3n)));
    const lMb = al_wrap((al_at(pv, 5n) - al_at(pv, 4n)));
    const lCb = al_wrap((al_at(pv, 6n) - al_at(pv, 5n)));
    const lTr = al_wrap((al_at(pv, 11n) - al_at(pv, 10n)));
    const lCr = al_wrap((al_at(pv, 12n) - al_at(pv, 11n)));
    const uteRaw = bytesU32At(raw, al_wrap((hdr - 4n)));
    const ute = ((uteRaw === 4294967295n) ? null : uteRaw);
    const nsyms = ((al_at(pv, last) === n) ? xalCountSymsBin(raw, al_at(pv, 12n), al_at(pv, 13n), 0n) : -1n);
    const secLens = [lTb, lGb, lMb, lCb];
    if ((!((flags & -32n) === 0n))) {
      throw new Error("Malformed XAO7 flags");
    } else if ((lId === 0n)) {
      throw new Error("Malformed XAO7 empty obj_id");
    } else if ((al_truthy(isA64) && (!((lTb & 3n) === 0n)))) {
      throw new Error("Malformed XAO7 AArch64 .text length (not a multiple of 4)");
    } else if (((!((lTr & 7n) === 0n)) || (!((lCr & 7n) === 0n)))) {
      throw new Error("Malformed XAO7 relocation table length");
    } else if ((!(al_at(pv, last) === n))) {
      throw new Error("Corrupted XAO7 payload length mismatch");
    } else if (((!(ute === null)) &&
      ((ute < 0n) || (ute > lTb) || (al_truthy(isA64) && (!((ute & 3n) === 0n)))))) {
      throw new Error("Malformed XAO7 user_text_end");
    } else if ((!((nsyms >= 0n) &&
      al_truthy(xalValidateDefsBin(raw, al_at(pv, 6n), al_at(pv, 7n), lTb)) &&
      al_truthy(xalValidateDefsBin(raw, al_at(pv, 7n), al_at(pv, 8n), lGb)) &&
      al_truthy(xalValidateDefsBin(raw, al_at(pv, 8n), al_at(pv, 9n), lMb)) &&
      al_truthy(xalValidateDefsBin(raw, al_at(pv, 9n), al_at(pv, 10n), lCb)) &&
      al_truthy(xalValidateRelsBin(raw, al_at(pv, 10n), al_at(pv, 11n), secLens, nsyms, true, isA64)) &&
      al_truthy(xalValidateRelsBin(raw, al_at(pv, 11n), al_at(pv, 12n), secLens, nsyms, null, isA64)) &&
      al_truthy(xalValidateExportsBin(raw, al_at(pv, 13n), al_at(pv, 14n), lCb)) &&
      al_truthy((
        (al_at(pv, 14n) === al_at(pv, 15n))
          ? true
          : (
            (lCb >= 16n)
              ? xalValidateDefsBin(raw, al_at(pv, 14n), al_at(pv, 15n), al_wrap((lCb - 16n)))
              : null
          )
      )) &&
      al_truthy(xalValidateU64TblBin(raw, al_at(pv, 15n), al_at(pv, 16n))) &&
      al_truthy(xalValidateU64TblBin(raw, al_at(pv, 16n), al_at(pv, 17n))) &&
      al_truthy(xalValidateU64TblBin(raw, al_at(pv, 17n), al_at(pv, 18n)))))) {
      throw new Error("Malformed XAO7 packed symbol or metadata table");
    } else if ((!(al_truthy(xalValidateCchkBin(raw, al_at(pv, 18n), al_at(pv, 19n)))))) {
      throw new Error("Malformed XAO7 cchk section");
    } else if ((!(al_truthy(xalValidateBtblBin(raw, al_at(pv, 19n), al_at(pv, 20n), lCb))))) {
      throw new Error("Malformed XAO7 btbl section");
    } else if ((al_truthy(is8) && (!(al_truthy(xalT18cBorSecsOk(raw, pv)))))) {
      throw new Error("Malformed XAO8 borrow-mask section");
    } else {
      return [vec(...(cons(
        xalSliceOpt(raw, al_at(pv, 0n), al_at(pv, 1n)),
        cons(
          (((flags & 2n) === 0n) ? null : xalSliceOpt(raw, al_at(pv, 1n), al_at(pv, 2n))),
          cons(
            al_bool((!((flags & 1n) === 0n))),
            xalXao7Slices(raw, pv, 2n, 19n, [
              al_bool((!((flags & 4n) === 0n))),
              al_bool((!((flags & 8n) === 0n))),
              isA64,
              xalSliceOpt(raw, al_at(pv, 19n), al_at(pv, 20n)),
              ute,
              (al_truthy(is8) ? xalSliceOpt(raw, al_at(pv, 20n), al_at(pv, 21n)) : ""),
              (al_truthy(is8) ? xalSliceOpt(raw, al_at(pv, 21n), al_at(pv, 22n)) : "")
            ])
          )
        )
      ))), null];
    }
  }
}

/** Decode an XAO7 binary payload, converting decoder errors into `(values nil err)` instead of raising. */
/** @param {string} raw @caps !try */
function xalDecodeXao2Safe(raw) {
  const r = xaTry(
    (() => {
      const [o, e] = xalDecodeXao2(raw);
      return cons(o, e);
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return [head(al_at(r, 1n)), tail(al_at(r, 1n))];
  } else {
    return [null, al_str(al_at(r, 1n))];
  }
}

/** Authenticate a cached .xao2 file via HMAC-SHA256 and decode its XAO7 payload. */
/** @param {string} key @param {string} path @caps (!fs-ro !try) */
function xalLoadXao2File(key, path) {
  const raw = xalReadAuthentic(key, path);
  if ((raw === null)) {
    return [null, ("Missing or unauthenticated XAO2 cache file: " + path)];
  } else {
    return xalDecodeXao2Safe(raw);
  }
}

/**
 * XAO1 ASCII Serializer (canonical format matching xa_xao_builder)
 * Unpack length-prefixed external relocation symbol strings into a 2-level 256-way vector.
 */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalStrList} acc @returns {XalStrV256} */
function xalUnpackSymsV256Loop(bin, pos, n, acc) {
  if ((pos >= n)) {
    return xalListToV256(reverse(acc));
  } else {
    const [s, npos] = xalReadStrAt(bin, pos);
    return xalUnpackSymsV256Loop(bin, npos, n, cons(s, acc));
  }
}

/** Build an O(1) 256-way symbol lookup vector from an XAO7 object's rel-syms binary. */
/** @param {string} bin @returns {XalStrV256} */
function xalUnpackSymsV256(bin) {
  return xalUnpackSymsV256Loop(bin, 0n, al_len(bin), null);
}

/**
 * XAO1 name escaping (see xa-xao-esc in src/xa_comp_mod_xao.aln): \\ \s \t \n \r for backslash/space/TAB/LF/CR, \e for "".
 * Map a special byte (backslash, space, tab, LF, CR) to its XAO1 ASCII escape sequence.
 */
/** @param {bigint} c */
function xalEscRep(c) {
  if ((c === 92n)) {
    return "\\\\";
  } else if ((c === 32n)) {
    return "\\s";
  } else if ((c === 9n)) {
    return "\\t";
  } else if ((c === 10n)) {
    return "\\n";
  } else if ((c === 13n)) {
    return "\\r";
  } else {
    return null;
  }
}

/** Tail-recursively escape special characters in a symbol name for XAO1 ASCII serialization. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} start @param {XalStrList} acc @returns {string} */
function xalEscLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(cons(al_sub(s, start, n), acc)));
  } else {
    const r = xalEscRep(al_at(s, i));
    if ((r === null)) {
      return xalEscLoop(s, al_wrap((i + 1n)), n, start, acc);
    } else {
      return xalEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(r, cons(al_sub(s, start, i), acc)));
    }
  }
}

/** Escape an arbitrary symbol name into a single whitespace-free XAO1 ASCII token (empty -> \e). */
/** @param {string} s @returns {string} */
function xalEsc(s) {
  if ((al_len(s) === 0n)) {
    return "\\e";
  } else {
    return xalEscLoop(s, 0n, al_len(s), 0n, null);
  }
}

/** Reverse of xal-esc on text[a,b): returns the name, or nil when the token holds a malformed escape. */
/** @param {string} s @param {bigint} i @param {bigint} b @param {bigint} start @param {XalStrList} acc */
function xalUnescLoop(s, i, b, start, acc) {
  if ((i >= b)) {
    return bytesConcat(reverse(cons(al_sub(s, start, b), acc)));
  } else if ((!(al_at(s, i) === 92n))) {
    return xalUnescLoop(s, al_wrap((i + 1n)), b, start, acc);
  } else if ((al_wrap((i + 1n)) >= b)) {
    return null;
  } else {
    const c = al_at(s, al_wrap((i + 1n)));
    const rep = ((c === 92n) ? "\\" : ((c === 115n) ? " " : ((c === 116n) ? "\t" : ((c === 110n) ? "\n" : ((c === 114n) ? "\r" : null)))));
    if ((rep === null)) {
      return null;
    } else {
      return xalUnescLoop(s, al_wrap((i + 2n)), b, al_wrap((i + 2n)), cons(rep, cons(al_sub(s, start, i), acc)));
    }
  }
}

/** Unescape an XAO1 symbol token slice (decoding \e to empty string), returning nil on malformed escapes. */
/** @param {string} s @param {bigint} a @param {bigint} b */
function xalUnescSlice(s, a, b) {
  if (((al_wrap((b - a)) === 2n) && (al_at(s, a) === 92n) && (al_at(s, al_wrap((a + 1n))) === 101n))) {
    return "";
  } else {
    return xalUnescLoop(s, a, b, a, null);
  }
}

/** Serialize packed binary section definitions into XAO1 '<TAG> <sym> <off>' lines. */
/** @param {string} tag @param {string} bin @param {bigint} pos @param {bigint} n @param {XalStrList} acc @returns {XalStrList} */
function xalSerDefsLoop(tag, bin, pos, n, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const off = xalReadU32At(bin, pos);
    const slen = xalReadU32At(bin, al_wrap((pos + 4n)));
    const s0 = al_wrap((pos + 8n));
    const sym_2 = xalReadSliceAt(bin, s0, slen, "def sym");
    const s1 = al_wrap((s0 + slen));
    const ln = bytesConcat([tag, " ", xalEsc(sym_2), " ", al_str(off), "\n"]);
    return xalSerDefsLoop(tag, bin, s1, n, cons(ln, acc));
  }
}

/** Serialize packed x86-64 relocations into XAO1 '<TAG> <off> <sym>' lines. */
/** @param {string} tag @param {string} bin @param {bigint} pos @param {bigint} n @param {XalStrV256} sv256 @param {XalStrList} acc @returns {XalStrList} */
function xalSerRelsLoop(tag, bin, pos, n, sv256, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const off = xalReadU32At(bin, pos);
    const idx = xalReadU32At(bin, al_wrap((pos + 4n)));
    const sym_2 = xalV256Ref(sv256, idx);
    const ln = bytesConcat([tag, " ", al_str(off), " ", xalEsc(sym_2), "\n"]);
    return xalSerRelsLoop(tag, bin, al_wrap((pos + 8n)), n, sv256, cons(ln, acc));
  }
}

/** Read an EXPORT closure/cstring field as either an external symbol name or '@cdata+<off>'. */
/** @param {string} bin @param {bigint} pos */
function xalReadExpFieldStr(bin, pos) {
  const off = xalReadU32At(bin, pos);
  if ((off === 4294967295n)) {
    return xalReadStrAt(bin, al_wrap((pos + 4n)));
  } else {
    return [("@cdata+" + al_str(off)), al_wrap((pos + 4n))];
  }
}

/** Serialize packed binary EXPORT records into XAO1 ASCII lines. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalStrList} acc @returns {XalStrList} */
function xalSerExportsLoop(bin, pos, n, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    return xalBinds((fn(p1)(xalReadStrAt(bin, pos)))(
      clo(p2)(xalReadExpFieldStr(bin, p1)),
      cstr(p3)(xalReadExpFieldStr(bin, p2))
    ), (() => {
      const ar = xalU32ToI32(xalReadU32At(bin, p3));
      const ln = bytesConcat(["EXPORT ", xalEsc(fn), " ", xalEsc(clo), " ", xalEsc(cstr), " ", al_str(ar), "\n"]);
      return xalSerExportsLoop(bin, al_wrap((p3 + 4n)), n, cons(ln, acc));
    })());
  }
}

/** Serialize packed binary BTBL records into XAO1 'BTBL <clo> <cstr>' lines. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalStrList} acc @returns {XalStrList} */
function xalSerBtblLoop(bin, pos, n, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const [clo, p1] = xalReadExpFieldStr(bin, pos);
    const [cstr, p2] = xalReadExpFieldStr(bin, p1);
    const ln = bytesConcat(["BTBL ", xalEsc(clo), " ", xalEsc(cstr), "\n"]);
    return xalSerBtblLoop(bin, p2, n, cons(ln, acc));
  }
}

/** Serialize packed uniqueness/capability u64 mask tables into XAO1 ASCII lines. */
/** @param {string} tag @param {string} bin @param {bigint} pos @param {bigint} n @param {XalStrList} acc @returns {XalStrList} */
function xalSerUniqLinesLoop(tag, bin, pos, n, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const [nm, p1] = xalReadStrAt(bin, pos);
    const um = xalReadU64At(bin, p1);
    const ln = bytesConcat([tag, " ", xalEsc(nm), " ", al_str(um), "\n"]);
    return xalSerUniqLinesLoop(tag, bin, al_wrap((p1 + 8n)), n, cons(ln, acc));
  }
}

/** Map an AArch64 3-bit relocation kind (0..3) to its XAO1 directive name. */
/** @param {bigint} kind @returns {string} */
function xalA64RelTag(kind) {
  switch (kind) {
    case 0n:
    {
      return "TEXT_REL_A64_CALL26";
    }
    case 1n:
    {
      return "TEXT_REL_A64_JUMP26";
    }
    case 2n:
    {
      return "TEXT_REL_A64_ADR21";
    }
    case 3n:
    {
      return "TEXT_REL_A64_ABS64";
    }
    default:
    {
      throw new Error("Invalid AArch64 relocation kind");
    }
  }
}

/** Serialize packed AArch64 relocations (unpacking kind and 29-bit offset) into XAO1 ASCII lines. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalStrV256} sv256 @param {XalStrList} acc @returns {XalStrList} */
function xalSerA64RelsLoop(bin, pos, n, sv256, acc) {
  if ((pos >= n)) {
    return acc;
  } else {
    const rawOff = xalReadU32At(bin, pos);
    const kind = ((rawOff >> 29n) & 7n);
    const off = (rawOff & 536870911n);
    const idx = xalReadU32At(bin, al_wrap((pos + 4n)));
    const sym_2 = xalV256Ref(sv256, idx);
    const tag = xalA64RelTag(kind);
    const ln = bytesConcat([tag, " ", al_str(off), " ", xalEsc(sym_2), "\n"]);
    return xalSerA64RelsLoop(bin, al_wrap((pos + 8n)), n, sv256, cons(ln, acc));
  }
}

/** Serialize an in-memory XaoObject back into canonical XAO1 ASCII format. */
/** @param {readonly unknown[]} obj @returns {string} */
function xalSerializeXao1(obj) {
  const objId = al_at(obj, 0n);
  const initSym = al_at(obj, 1n);
  const tb = al_at(obj, 3n);
  const gb = al_at(obj, 4n);
  const mb = al_at(obj, 5n);
  const cb = al_at(obj, 6n);
  const td = al_at(obj, 7n);
  const gd = al_at(obj, 8n);
  const md = al_at(obj, 9n);
  const cd = al_at(obj, 10n);
  const tr = al_at(obj, 11n);
  const cr = al_at(obj, 12n);
  const sv = xalUnpackSymsV256(al_at(obj, 13n));
  const ex = al_at(obj, 14n);
  const xc = al_at(obj, 15n);
  const ue = al_at(obj, 16n);
  const uc = al_at(obj, 17n);
  const ce = al_at(obj, 18n);
  const cc = al_at(obj, 19n);
  const ee = al_at(obj, 20n);
  const pi = al_at(obj, 21n);
  const isA64 = al_vec_get_or(obj, 22n, null);
  const bt = xalObjBtbl(obj);
  const ute = ((al_len(obj) > 24n) ? al_at(obj, 24n) : null);
  const a0 = [("XAO1 " + objId + "\n")];
  const a0a = (al_truthy(isA64) ? cons("ARCH aarch64\n", a0) : a0);
  const a1 = cons(("INIT " + (al_truthy(initSym) ? initSym : "NONE") + "\n"), a0a);
  const a2 = cons(("TEXT_LEN " + al_str(al_len(tb)) + "\n"), a1);
  const a3 = cons(("TEXT_HEX " + xalHexEncode(tb) + "\n"), a2);
  const a4 = xalSerDefsLoop("TEXT_DEF", td, 0n, al_len(td), a3);
  const a5 = (
    al_truthy(isA64)
      ? xalSerA64RelsLoop(tr, 0n, al_len(tr), sv, a4)
      : xalSerRelsLoop("TEXT_REL32", tr, 0n, al_len(tr), sv, a4)
  );
  const a6 = cons(("GDATA_LEN " + al_str(al_len(gb)) + "\n"), a5);
  const a7 = cons(("GDATA_HEX " + xalHexEncode(gb) + "\n"), a6);
  const a8 = xalSerDefsLoop("GDATA_DEF", gd, 0n, al_len(gd), a7);
  const a9 = (
    ((al_len(mb) > 0n) || (al_len(md) > 0n))
      ? (() => {
        const __th_1 = a8;
        const __th_2 = cons(("MDATA_LEN " + al_str(al_len(mb)) + "\n"), __th_1);
        const __th_3 = cons(("MDATA_HEX " + xalHexEncode(mb) + "\n"), __th_2);
        return xalSerDefsLoop("MDATA_DEF", md, 0n, al_len(md), __th_3);
      })()
      : a8
  );
  const a10 = cons(("CDATA_LEN " + al_str(al_len(cb)) + "\n"), a9);
  const a11 = cons(("CDATA_HEX " + xalHexEncode(cb) + "\n"), a10);
  const a12 = xalSerDefsLoop("CDATA_DEF", cd, 0n, al_len(cd), a11);
  const a12b = xalSerDefsLoop("CDATA_DEF", xc, 0n, al_len(xc), a12);
  const a13 = xalSerRelsLoop("CDATA_REL64", cr, 0n, al_len(cr), sv, a12b);
  const a14 = xalSerExportsLoop(ex, 0n, al_len(ex), a13);
  const a14b = xalSerBtblLoop(bt, 0n, al_len(bt), a14);
  const a14t = ((ute === null) ? a14b : cons(("USER_TEXT_END " + al_str(ute) + "\n"), a14b));
  const a14u = xalSerUniqLinesLoop("UNIQ_EXPORT", ue, 0n, al_len(ue), a14t);
  const a14c0 = xalSerUniqLinesLoop("UNIQ_CHECKED", uc, 0n, al_len(uc), a14u);
  const a14bx = xalSerUniqLinesLoop("UNIQ_BORROW", xalT18cObjBexp(obj), 0n, al_len(xalT18cObjBexp(obj)), a14c0);
  const a14c = xalSerUniqLinesLoop("UNIQ_BORROW_CHECKED", xalT18cObjBchk(obj), 0n, al_len(xalT18cObjBchk(obj)), a14bx);
  const a14ce = xalSerUniqLinesLoop("CAP_EXPORT", ce, 0n, al_len(ce), a14c);
  const a14cc = xalSerUniqLinesLoop("CAP_CHECKED", cc, 0n, al_len(cc), a14ce);
  const a14ee = (al_truthy(ee) ? cons("EFF_ESCAPE 1\n", a14cc) : a14cc);
  const __th_1 = (al_truthy(pi) ? cons("PURE_IND_CALL 1\n", a14ee) : a14ee);
  const __th_2 = cons("END\n", __th_1);
  const __th_3 = reverse(__th_2);
  return bytesConcat(__th_3);
}

/**
 * XAO1 ASCII Parser (zero-line-copy fast path using string-find)
 * Check whether a byte is horizontal/CR line whitespace inside an XAO1 line (space, tab, CR).
 */
/** @param {bigint} c @returns {boolean} */
function xalIsLineWs(c) {
  return (al_bool((c === 32n)) || (al_bool((c === 9n)) || al_bool((c === 13n))));
}

/** Advance past leading horizontal whitespace within an XAO1 line slice. */
/** @param {string} s @param {bigint} i @param {bigint} end @returns {bigint} */
function xalSkipWsL(s, i, end) {
  if (((i < end) && al_truthy(xalIsLineWs(al_at(s, i))))) {
    return xalSkipWsL(s, al_wrap((i + 1n)), end);
  } else {
    return i;
  }
}

/** Retreat past trailing horizontal whitespace within an XAO1 line slice. */
/** @param {string} s @param {bigint} start @param {bigint} i @returns {bigint} */
function xalTrimWsR(s, start, i) {
  if (((i > start) && al_truthy(xalIsLineWs(al_at(s, al_wrap((i - 1n))))))) {
    return xalTrimWsR(s, start, al_wrap((i - 1n)));
  } else {
    return i;
  }
}

/** Scan forward to the next whitespace byte or line end to delimit an XAO1 token. */
/** @param {string} s @param {bigint} i @param {bigint} end @returns {bigint} */
function xalScanNonws(s, i, end) {
  if (((i < end) && (!(al_truthy(xalIsLineWs(al_at(s, i))))))) {
    return xalScanNonws(s, al_wrap((i + 1n)), end);
  } else {
    return i;
  }
}

/** Return the [start, end) bounds of the next whitespace-separated token in an XAO1 line. */
/** @param {string} s @param {bigint} i @param {bigint} end */
function xalNextTok(s, i, end) {
  const t0 = xalSkipWsL(s, i, end);
  if ((t0 >= end)) {
    return [-1n, -1n];
  } else {
    return [t0, xalScanNonws(s, t0, end)];
  }
}

/** Parse '<sym> <offset>' arguments from an XAO1 *_DEF directive. */
/** @param {string} s @param {bigint} p0 @param {bigint} end */
function xalParseDefArgs(s, p0, end) {
  return xalWithToks(s, p0, end, a0(a1)(b0(b1)), [null, 0n, null], (() => {
    const [off, ok] = xalParseIntSlice(s, b0, b1);
    const nm = xalUnescSlice(s, a0, a1);
    if ((al_truthy(ok) && al_truthy(nm))) {
      return [nm, off, true];
    } else {
      return [null, 0n, null];
    }
  })());
}

/** Parse '<offset> <sym>' arguments from an XAO1 *_REL* directive. */
/** @param {string} s @param {bigint} p0 @param {bigint} end */
function xalParseRelArgs(s, p0, end) {
  return xalWithToks(s, p0, end, a0(a1)(b0(b1)), [0n, null, null], (() => {
    const [off, ok] = xalParseIntSlice(s, a0, a1);
    const nm = xalUnescSlice(s, b0, b1);
    if ((al_truthy(ok) && al_truthy(nm))) {
      return [off, nm, true];
    } else {
      return [0n, null, null];
    }
  })());
}

/** Parse '<fn> <clo> <cstr> <arity>' arguments from an XAO1 EXPORT directive. */
/** @param {string} s @param {bigint} p0 @param {bigint} end */
function xalParseExpArgs(s, p0, end) {
  return xalWithToks(s, p0, end, a0(a1)(b0(b1), c0(c1), d0(d1)), [null, null], (() => {
    const [ar, ok] = xalParseIntSlice(s, d0, d1);
    const n1 = xalUnescSlice(s, a0, a1);
    const n2 = xalUnescSlice(s, b0, b1);
    const n3 = xalUnescSlice(s, c0, c1);
    if ((al_truthy(ok) && (ar >= 0n) && al_truthy(n1) && al_truthy(n2) && al_truthy(n3))) {
      return [[n1, n2, n3, ar], true];
    } else {
      return [null, null];
    }
  })());
}

/** Parse '<clo> <cstr>' arguments from an XAO1 BTBL directive. */
/** @param {string} s @param {bigint} p0 @param {bigint} end */
function xalParseBtblArgs(s, p0, end) {
  return xalWithToks(s, p0, end, a0(a1)(b0(b1)), [null, null], (() => {
    const n1 = xalUnescSlice(s, a0, a1);
    const n2 = xalUnescSlice(s, b0, b1);
    if ((al_truthy(n1) && al_truthy(n2))) {
      return [cons(n1, n2), true];
    } else {
      return [null, null];
    }
  })());
}

/** Validate '@cdata+<off>' and local CDATA_DEF symbol refs in parsed XAO1 EXPORT or BTBL entries against .cdata length. */
/** @param {string} sym_2 @param {XalIntMap} cmap @param {bigint} clen @param {bigint} need @param {string} objId @param {string} tag */
function xalCheckBtblFieldBounds(sym_2, cmap, clen, need, objId, tag) {
  if (((al_len(sym_2) >= 7n) && al_truthy(stringEqAt(sym_2, 0n, "@cdata+")))) {
    const [off, ok] = xalParseIntSlice(sym_2, 7n, al_len(sym_2));
    if ((al_truthy(ok) && (off >= 0n) && (al_wrap((off + need)) <= clen))) {
      return null;
    } else {
      return ("Object " + objId + ": " + tag + " @cdata offset out of range: " + sym_2);
    }
  } else {
    const off = (cmap.get(sym_2) ?? null);
    if (((!(off === null)) && ((off < 0n) || (al_wrap((off + need)) > clen)))) {
      return ("Object " + objId + ": " + tag + " local symbol offset out of range: " + sym_2);
    } else {
      return null;
    }
  }
}

/** Validate all parsed XAO1 EXPORT entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing. */
/** @param {XalVecList} exps @param {XalIntMap} cmap @param {bigint} clen @param {string} objId */
function xalCheckExportsBounds(exps, cmap, clen, objId) {
  if ((exps === null)) {
    return null;
  } else {
    const e = head(exps);
    const e1 = xalCheckBtblFieldBounds(al_at(e, 1n), cmap, clen, 16n, objId, "EXPORT");
    if (al_truthy(e1)) {
      return e1;
    } else {
      const e2 = xalCheckBtblFieldBounds(al_at(e, 2n), cmap, clen, 8n, objId, "EXPORT");
      if (al_truthy(e2)) {
        return e2;
      } else {
        return xalCheckExportsBounds(tail(exps), cmap, clen, objId);
      }
    }
  }
}

/** Validate all parsed XAO1 BTBL entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing. */
/** @param {readonly XalStrPair[]} btbl @param {XalIntMap} cmap @param {bigint} clen @param {string} objId */
function xalCheckBtblBounds(btbl, cmap, clen, objId) {
  if ((btbl === null)) {
    return null;
  } else {
    const e = head(btbl);
    const e1 = xalCheckBtblFieldBounds(head(e), cmap, clen, 16n, objId, "BTBL");
    if (al_truthy(e1)) {
      return e1;
    } else {
      const e2 = xalCheckBtblFieldBounds(tail(e), cmap, clen, 1n, objId, "BTBL");
      if (al_truthy(e2)) {
        return e2;
      } else {
        return xalCheckBtblBounds(tail(btbl), cmap, clen, objId);
      }
    }
  }
}

/** Parse '<name> <u60-mask>' arguments from XAO1 UNIQ_* or CAP_* directives. */
/** @param {string} s @param {bigint} p0 @param {bigint} end */
function xalParseUniqArgs(s, p0, end) {
  return xalWithToks(s, p0, end, a0(a1)(b0(b1)), [null, 0n, null], (() => {
    const [um, ok] = xalParseU60Slice(s, b0, b1);
    const nm = xalUnescSlice(s, a0, a1);
    if ((al_truthy(ok) && al_truthy(nm))) {
      return [nm, um, true];
    } else {
      return [null, 0n, null];
    }
  })());
}

/** Parse a strict 0/1 boolean flag argument from EFF_ESCAPE or PURE_IND_CALL directives. */
/** @param {string} s @param {bigint} p0 @param {bigint} end */
function xalParseFlagArg(s, p0, end) {
  return xalWithToks(s, p0, end, a0(a1)(), [null, null], (() => {
    const [v, ok] = xalParseIntSlice(s, a0, a1);
    if ((al_truthy(ok) && ((v === 0n) || (v === 1n)))) {
      return [al_bool((v === 1n)), true];
    } else {
      return [null, null];
    }
  })());
}

/**
 * Parse state vec (30 slots):
 *  0:obj-id 1:init-sym 2:tlen 3:tb 4:tdefs 5:trels
 *  6:glen 7:gb 8:gdefs 9:mlen 10:mb 11:mdefs
 * 12:clen 13:cb 14:cdefs 15:crels 16:exps 17:uexp-map 18:uchk-map
 * 19:cexp-map 20:cchk-map 21:eff-escape 22:pure-ind-call
 * 23:is-a64 24:saw-a64-rel 25:saw-x64-rel 26:seen-arch
 * 27:btbl 28:user-text-end 29:seen-ute
 * Verify every section definition offset is within [0, sec-len] and below the 29-bit local-reloc limit.
 */
/** @param {readonly XalStrIntPair[]} defs @param {bigint} secLen @param {boolean} disallowEmpty @param {string} kind @param {string} objId */
function xalCheckDefsBounds(defs, secLen, disallowEmpty, kind, objId) {
  if ((defs === null)) {
    return null;
  } else {
    const d = head(defs);
    const sym_2 = head(d);
    const off = tail(d);
    if (((off < 0n) ||
      (off > secLen) ||
      (off >= 536870912n) ||
      (al_truthy(disallowEmpty) && (secLen === 0n)))) {
      return ("Object " + objId + ": " + kind + " " + sym_2 + " offset " + al_str(off) + " out of range");
    } else {
      return xalCheckDefsBounds(tail(defs), secLen, disallowEmpty, kind, objId);
    }
  }
}

/** Verify every parsed XAO1 text/cdata relocation offset lies within the section bounds (preventing 32-bit wraparound). */
/** @param {readonly XalIntStrPair[]} rels @param {bigint} secLen @param {boolean} isA64 @param {boolean} isCdata @param {string} objId */
function xalCheckRelsBounds(rels, secLen, isA64, isCdata, objId) {
  if ((rels === null)) {
    return null;
  } else {
    const r = head(rels);
    const raw = head(r);
    const kind = ((al_truthy(isA64) && (!al_truthy(isCdata))) ? (raw >> 29n) : 0n);
    const off = ((al_truthy(isA64) && (!al_truthy(isCdata))) ? (raw & 536870911n) : raw);
    const need = (al_truthy(isCdata) ? 8n : ((al_truthy(isA64) && (kind >= 2n)) ? 8n : 4n));
    const tag = (al_truthy(isCdata) ? "CDATA_REL64" : (al_truthy(isA64) ? "TEXT_REL_A64" : "TEXT_REL32"));
    if (((off < 0n) || (al_wrap((off + need)) > secLen))) {
      return ("Object " + objId + ": " + tag + " offset out of range");
    } else {
      return xalCheckRelsBounds(tail(rels), secLen, isA64, isCdata, objId);
    }
  }
}

/** Validate section sizes, arch/reloc consistency, and def/reloc bounds, then build the packed XaoObject. */
/** @param {readonly unknown[]} st @param {boolean} sawEnd */
function xalXao1Finish(st, sawEnd) {
  const objId = al_at(st, 0n);
  const initSym = al_at(st, 1n);
  const tlen = al_at(st, 2n);
  const tb = al_at(st, 3n);
  const glen = al_at(st, 6n);
  const gb = al_at(st, 7n);
  const mlen = al_at(st, 9n);
  const mb = al_at(st, 10n);
  const clen = al_at(st, 12n);
  const cb = al_at(st, 13n);
  const isA64 = al_at(st, 23n);
  const sawA64Rel = al_at(st, 24n);
  const sawX64Rel = al_at(st, 25n);
  const tdefs = reverse(al_at(st, 4n));
  const trels = reverse(al_at(st, 5n));
  const gdefs = reverse(al_at(st, 8n));
  const mdefs = reverse(al_at(st, 11n));
  const cdefs = reverse(al_at(st, 14n));
  const crels = reverse(al_at(st, 15n));
  const exps = reverse(al_at(st, 16n));
  const btbl = reverse(al_at(st, 27n));
  const ute = al_at(st, 28n);
  const defErr = (
    al_truthy(objId)
      ? (() => {
        const cmap = (((exps === null) && (btbl === null)) ? new Map() : xalBuildCdataOffMap(cdefs, new Map()));
        return al_or(
          xalCheckDefsBounds(tdefs, al_len(tb), null, "TEXT_DEF", objId),
          () => al_or(
            xalCheckDefsBounds(gdefs, al_len(gb), true, "GDATA_DEF", objId),
            () => al_or(
              xalCheckDefsBounds(mdefs, al_len(mb), true, "MDATA_DEF", objId),
              () => al_or(
                xalCheckDefsBounds(cdefs, al_len(cb), true, "CDATA_DEF", objId),
                () => al_or(
                  xalCheckExportsBounds(exps, cmap, al_len(cb), objId),
                  () => al_or(
                    xalCheckBtblBounds(btbl, cmap, al_len(cb), objId),
                    () => al_or(
                      xalCheckRelsBounds(trels, al_len(tb), isA64, null, objId),
                      () => xalCheckRelsBounds(crels, al_len(cb), isA64, true, objId)
                    )
                  )
                )
              )
            )
          )
        );
      })()
      : null
  );
  if ((objId === null)) {
    return [null, "Missing XAO1 header"];
  } else if ((sawEnd === null)) {
    return [null, ("Object " + objId + ": missing END directive")];
  } else if (((al_len(tb) > 268435456n) ||
    (al_len(gb) > 268435456n) ||
    (al_len(mb) > 268435456n) ||
    (al_len(cb) > 268435456n))) {
    return [null, ("Object " + objId + ": section exceeds 256 MiB limit")];
  } else if (((tlen >= 0n) && (!(al_len(tb) === tlen)))) {
    return [null, ("Object " + objId + ": TEXT_LEN mismatch")];
  } else if ((al_truthy(isA64) && (!((al_len(tb) & 3n) === 0n)))) {
    return [null, ("Object " + objId + ": malformed AArch64 .text length (not a multiple of 4)")];
  } else if (((!(ute === null)) &&
    ((ute < 0n) || (ute > al_len(tb)) || (al_truthy(isA64) && (!((ute & 3n) === 0n)))))) {
    return [null, ("Object " + objId + ": malformed USER_TEXT_END")];
  } else if ((al_truthy(isA64) && al_truthy(sawX64Rel))) {
    return [null, ("Object " + objId + ": TEXT_REL32 not valid in ARCH aarch64 object")];
  } else if (((!al_truthy(isA64)) && al_truthy(sawA64Rel))) {
    return [null, ("Object " + objId + ": AArch64 text relocations require ARCH aarch64")];
  } else if (((glen >= 0n) && (!(al_len(gb) === glen)))) {
    return [null, ("Object " + objId + ": GDATA_LEN mismatch")];
  } else if (((mlen >= 0n) && (!(al_len(mb) === mlen)))) {
    return [null, ("Object " + objId + ": MDATA_LEN mismatch")];
  } else if (((clen >= 0n) && (!(al_len(cb) === clen)))) {
    return [null, ("Object " + objId + ": CDATA_LEN mismatch")];
  } else if (al_truthy(defErr)) {
    return [null, defErr];
  } else {
    const obj0 = xalBuildObjFull(objId, initSym, null, tb, tdefs, trels, gb, gdefs, mb, mdefs, cb, cdefs, crels, exps, isA64, btbl, ute);
    const obj1 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(obj0, 16n, xalPackU64Map(al_at(st, 17n))), 17n, xalPackU64Map(al_at(st, 18n))), 18n, xalPackU64Map(al_at(st, 19n))), 19n, xalPackU64Map(al_at(st, 20n))), 20n, al_at(st, 21n)), 21n, al_at(st, 22n));
    return [mapPut(mapPut(obj1, 25n, xalPackU64Map(al_at(st, 30n))), 26n, xalPackU64Map(al_at(st, 31n))), null];
  }
}

/** Check that a parsed XAO1 *_LEN value succeeded and lies within [0, 256 MiB]. */
/** @param {bigint} v @param {boolean} ok @returns {boolean} */
function xalXao1SecLenOk(v, ok) {
  return (al_truthy(ok) ? (al_bool((v >= 0n)) && al_bool((v <= 268435456n))) : null);
}

/** Parse and alignment-check an AArch64 relocation line, packing (kind<<29 | off) into parse state. */
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st @param {bigint} kind @param {string} tag */
function xalParseA64RelLine(text, r0, l1, lineno, st, kind, tag) {
  const [off, sym_2, ok] = xalParseRelArgs(text, r0, l1);
  if ((al_truthy(ok) && (off >= 0n) && (off < 536870912n) && ((kind === 3n) || ((off & 3n) === 0n)))) {
    const packed = (al_wrap((kind << 29n)) | off);
    const st1 = mapPut(st, 5n, cons(cons(packed, sym_2), al_at(st, 5n)));
    return [mapPut(st1, 24n, true), null, null];
  } else {
    return [null, null, ("Line " + al_str(lineno) + ": malformed " + tag)];
  }
}

/** Reject the current XAO1 line with the standard "Line N: <msg>" parser diagnostic. */
// local
/** @param {bigint} lineno @param {string} msg */
function xalXao1Bad(lineno, msg) {
  return [null, null, ("Line " + al_str(lineno) + ": " + msg)];
}

/** Parse a `<TAG> sym off` definition line, consing (sym . off) onto parse-state list slot. */
// local
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st @param {bigint} slot @param {string} tag */
function xalXao1DefLine(text, r0, l1, lineno, st, slot, tag) {
  const [sym_2, off, ok] = xalParseDefArgs(text, r0, l1);
  if (al_truthy(ok)) {
    return [mapPut(st, slot, cons(cons(sym_2, off), al_at(st, slot))), null, null];
  } else {
    return xalXao1Bad(lineno, ("malformed " + tag));
  }
}

/** Parse a `<TAG> off sym` x86-64 relocation line (offset within 256 MiB), consing (off . sym) onto slot. */
// local
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st @param {bigint} slot @param {string} tag */
function xalXao1RelLine(text, r0, l1, lineno, st, slot, tag) {
  const [off, sym_2, ok] = xalParseRelArgs(text, r0, l1);
  if ((al_truthy(ok) && (off >= 0n) && (off <= 268435456n))) {
    return [mapPut(st, slot, cons(cons(off, sym_2), al_at(st, slot))), null, null];
  } else {
    return xalXao1Bad(lineno, ("malformed " + tag));
  }
}

/** Parse a `<TAG> name mask` !unique/capability line into the map at slot; zero masks are dropped when skip-zero. */
// local
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st @param {bigint} slot @param {string} tag @param {boolean} skipZero @param {boolean} capChk */
function xalXao1MaskLine(text, r0, l1, lineno, st, slot, tag, skipZero, capChk) {
  const [nm, m, ok] = xalParseUniqArgs(text, r0, l1);
  if ((!(al_truthy(ok) && ((!al_truthy(capChk)) || al_truthy(xalCchkMaskValidP(m)))))) {
    return xalXao1Bad(lineno, ("malformed " + tag));
  } else if ((al_truthy(skipZero) && (!(m > 0n)))) {
    return [st, null, null];
  } else {
    return [mapPut(st, slot, mapPut(al_at(st, slot), stringDowncase(nm), m)), null, null];
  }
}

/** Parse a `<TAG> 0|1` boolean flag line into slot. */
// local
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st @param {bigint} slot @param {string} tag */
function xalXao1FlagLine(text, r0, l1, lineno, st, slot, tag) {
  const [flg, ok] = xalParseFlagArg(text, r0, l1);
  if (al_truthy(ok)) {
    return [mapPut(st, slot, flg), null, null];
  } else {
    return xalXao1Bad(lineno, ("malformed " + tag));
  }
}

/** Parse a `<SEC>_LEN n` declared section length (0..256 MiB) into slot. */
// local
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st @param {bigint} slot @param {string} tag */
function xalXao1LenLine(text, r0, l1, lineno, st, slot, tag) {
  const [v, ok] = xalParseIntSlice(text, r0, l1);
  if (al_truthy(xalXao1SecLenOk(v, ok))) {
    return [mapPut(st, slot, v), null, null];
  } else {
    return xalXao1Bad(lineno, ("bad " + tag));
  }
}

/** Decode a `<SEC>_HEX bytes` section payload (at most 256 MiB of bytes) into slot. */
// local
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st @param {bigint} slot @param {string} tag */
function xalXao1HexLine(text, r0, l1, lineno, st, slot, tag) {
  if ((al_wrap((l1 - r0)) > 536870912n)) {
    return xalXao1Bad(lineno, (tag + " exceeds 256 MiB limit"));
  } else {
    const [b, err] = xalHexDecode(text, r0, l1);
    if (al_truthy(err)) {
      return xalXao1Bad(lineno, err);
    } else {
      return [mapPut(st, slot, b), null, null];
    }
  }
}

/** Read the single value token after a one-shot directive, as (values a0 a1 err-msg); err-msg is nil on success. */
// local
/** @param {string} text @param {bigint} r0 @param {bigint} l1 @param {string} tag */
function xalXao1OneTok(text, r0, l1, tag) {
  const [a0, a1] = xalNextTok(text, r0, l1);
  if ((a0 < 0n)) {
    return [a0, a1, ("missing " + tag + " value")];
  } else if ((xalSkipWsL(text, a1, l1) >= l1)) {
    return [a0, a1, null];
  } else {
    return [a0, a1, ("malformed " + tag)];
  }
}

/** Dispatch and parse a single non-empty XAO1 directive line into the 30-slot parser state vector. */
/** @param {string} text @param {bigint} l0 @param {bigint} l1 @param {bigint} lineno @param {readonly unknown[]} st */
function xalXao1Line(text, l0, l1, lineno, st) {
  const [k0, k1] = xalNextTok(text, l0, l1);
  const tag = al_sub(text, k0, k1);
  const r0 = xalSkipWsL(text, k1, l1);
  if (al_equal(tag, "TEXT_REL32")) {
    const [st2, done, err] = xalXao1RelLine(text, r0, l1, lineno, st, 5n, tag);
    return [(al_truthy(err) ? null : mapPut(st2, 25n, true)), done, err];
  } else if (al_equal(tag, "TEXT_REL_A64_CALL26")) {
    return xalParseA64RelLine(text, r0, l1, lineno, st, 0n, tag);
  } else if (al_equal(tag, "TEXT_REL_A64_JUMP26")) {
    return xalParseA64RelLine(text, r0, l1, lineno, st, 1n, tag);
  } else if (al_equal(tag, "TEXT_REL_A64_ADR21")) {
    return xalParseA64RelLine(text, r0, l1, lineno, st, 2n, tag);
  } else if (al_equal(tag, "TEXT_REL_A64_ABS64")) {
    return xalParseA64RelLine(text, r0, l1, lineno, st, 3n, tag);
  } else if (al_equal(tag, "ARCH")) {
    if (al_truthy(al_at(st, 26n))) {
      return xalXao1Bad(lineno, "Duplicate ARCH directive in XAO1");
    } else {
      const [a0, a1, terr] = xalXao1OneTok(text, r0, l1, tag);
      const arch = (al_truthy(terr) ? "" : al_sub(text, a0, a1));
      const st1 = mapPut(st, 26n, true);
      if (al_truthy(terr)) {
        return xalXao1Bad(lineno, terr);
      } else if (al_equal(arch, "aarch64")) {
        return [mapPut(st1, 23n, true), null, null];
      } else if (al_equal(arch, "x86_64")) {
        return [mapPut(st1, 23n, null), null, null];
      } else {
        return xalXao1Bad(lineno, ("unknown ARCH " + arch));
      }
    }
  } else if (al_equal(tag, "TEXT_DEF")) {
    return xalXao1DefLine(text, r0, l1, lineno, st, 4n, tag);
  } else if (al_equal(tag, "CDATA_DEF")) {
    return xalXao1DefLine(text, r0, l1, lineno, st, 14n, tag);
  } else if (al_equal(tag, "CDATA_REL64")) {
    return xalXao1RelLine(text, r0, l1, lineno, st, 15n, tag);
  } else if (al_equal(tag, "GDATA_DEF")) {
    return xalXao1DefLine(text, r0, l1, lineno, st, 8n, tag);
  } else if (al_equal(tag, "MDATA_DEF")) {
    return xalXao1DefLine(text, r0, l1, lineno, st, 11n, tag);
  } else if (al_equal(tag, "EXPORT")) {
    const [exp, ok] = xalParseExpArgs(text, r0, l1);
    if (al_truthy(ok)) {
      return [mapPut(st, 16n, cons(exp, al_at(st, 16n))), null, null];
    } else {
      return xalXao1Bad(lineno, "malformed EXPORT");
    }
  } else if (al_equal(tag, "BTBL")) {
    const [bt, ok] = xalParseBtblArgs(text, r0, l1);
    if (al_truthy(ok)) {
      return [mapPut(st, 27n, cons(bt, al_at(st, 27n))), null, null];
    } else {
      return xalXao1Bad(lineno, "malformed BTBL");
    }
  } else if (al_equal(tag, "USER_TEXT_END")) {
    if (al_truthy(al_at(st, 29n))) {
      return xalXao1Bad(lineno, "Duplicate USER_TEXT_END directive in XAO1");
    } else {
      const [a0, a1, terr] = xalXao1OneTok(text, r0, l1, tag);
      if (al_truthy(terr)) {
        return xalXao1Bad(lineno, terr);
      } else {
        const [v, ok] = xalParseIntSlice(text, a0, a1);
        if (al_truthy(xalXao1SecLenOk(v, ok))) {
          return [mapPut(mapPut(st, 28n, v), 29n, true), null, null];
        } else {
          return xalXao1Bad(lineno, "bad USER_TEXT_END");
        }
      }
    }
  } else if (al_equal(tag, "UNIQ_EXPORT")) {
    return xalXao1MaskLine(text, r0, l1, lineno, st, 17n, tag, true, null);
  } else if (al_equal(tag, "UNIQ_CHECKED")) {
    return xalXao1MaskLine(text, r0, l1, lineno, st, 18n, tag, null, null);
  } else if (al_equal(tag, "UNIQ_BORROW")) {
    return xalXao1MaskLine(text, r0, l1, lineno, st, 30n, tag, true, null);
  } else if (al_equal(tag, "UNIQ_BORROW_CHECKED")) {
    return xalXao1MaskLine(text, r0, l1, lineno, st, 31n, tag, null, null);
  } else if (al_equal(tag, "CAP_EXPORT")) {
    return xalXao1MaskLine(text, r0, l1, lineno, st, 19n, tag, true, null);
  } else if (al_equal(tag, "CAP_CHECKED")) {
    return xalXao1MaskLine(text, r0, l1, lineno, st, 20n, tag, null, true);
  } else if (al_equal(tag, "EFF_ESCAPE")) {
    return xalXao1FlagLine(text, r0, l1, lineno, st, 21n, tag);
  } else if (al_equal(tag, "PURE_IND_CALL")) {
    return xalXao1FlagLine(text, r0, l1, lineno, st, 22n, tag);
  } else if (al_equal(tag, "END")) {
    return [st, true, null];
  } else if (al_equal(tag, "XAO1")) {
    if ((!(al_at(st, 0n) === null))) {
      return xalXao1Bad(lineno, "Duplicate XAO1 directive");
    } else if ((r0 >= l1)) {
      return xalXao1Bad(lineno, "XAO1 missing obj_id");
    } else {
      return [mapPut(st, 0n, al_sub(text, r0, l1)), null, null];
    }
  } else if (al_equal(tag, "INIT")) {
    const v = ((r0 >= l1) ? "" : al_sub(text, r0, l1));
    return [mapPut(st, 1n, ((al_equal(v, "") || al_equal(v, "NONE")) ? null : v)), null, null];
  } else if (al_equal(tag, "TEXT_LEN")) {
    return xalXao1LenLine(text, r0, l1, lineno, st, 2n, tag);
  } else if (al_equal(tag, "TEXT_HEX")) {
    return xalXao1HexLine(text, r0, l1, lineno, st, 3n, tag);
  } else if (al_equal(tag, "GDATA_LEN")) {
    return xalXao1LenLine(text, r0, l1, lineno, st, 6n, tag);
  } else if (al_equal(tag, "GDATA_HEX")) {
    return xalXao1HexLine(text, r0, l1, lineno, st, 7n, tag);
  } else if (al_equal(tag, "MDATA_LEN")) {
    return xalXao1LenLine(text, r0, l1, lineno, st, 9n, tag);
  } else if (al_equal(tag, "MDATA_HEX")) {
    return xalXao1HexLine(text, r0, l1, lineno, st, 10n, tag);
  } else if (al_equal(tag, "CDATA_LEN")) {
    return xalXao1LenLine(text, r0, l1, lineno, st, 12n, tag);
  } else if (al_equal(tag, "CDATA_HEX")) {
    return xalXao1HexLine(text, r0, l1, lineno, st, 13n, tag);
  } else {
    return xalXao1Bad(lineno, ("unknown XAO1 directive " + tag));
  }
}

/** Stream through XAO1 text line by line without copying lines until END or EOF. */
/** @param {string} text @param {bigint} pos @param {bigint} n @param {bigint} lineno @param {readonly unknown[]} st */
function xalParseXao1Loop(text, pos, n, lineno, st) {
  if ((pos >= n)) {
    return xalXao1Finish(st, null);
  } else {
    const nl = bytesFindByte(text, pos, 10n);
    const rawEnd = ((nl < 0n) ? n : nl);
    const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
    const l0 = xalSkipWsL(text, pos, rawEnd);
    const l1 = xalTrimWsR(text, l0, rawEnd);
    if ((l0 >= l1)) {
      return xalParseXao1Loop(text, nxt, n, al_wrap((lineno + 1n)), st);
    } else {
      const [st2, done, err] = xalXao1Line(text, l0, l1, lineno, st);
      if (al_truthy(err)) {
        return [null, err];
      } else if (al_truthy(done)) {
        return xalXao1Finish(st2, true);
      } else {
        return xalParseXao1Loop(text, nxt, n, al_wrap((lineno + 1n)), st2);
      }
    }
  }
}

/** Parse XAO1 ASCII compiler output inside a temporary arena into a packed XaoObject. */
/** @param {string} text */
function xalParseXao1(text) {
  const r = (() => {
    const [obj, err] = xalParseXao1Loop(text, 0n, al_len(text), 1n, [
    null,
    null,
    -1n,
    "",
    null,
    null,
    -1n,
    "",
    null,
    -1n,
    "",
    null,
    -1n,
    "",
    null,
    null,
    null,
    new Map(),
    new Map(),
    new Map(),
    new Map(),
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    new Map(),
    new Map()
  ]);
    return [obj, err];
  })();
  return [al_at(r, 0n), al_at(r, 1n)];
}

/** Check whether raw bytes start with a valid 64-bit ARM64 Mach-O MH_OBJECT header (0xFEEDFACF, CPU_TYPE_ARM64). */
/** @param {string} bs @returns {boolean} */
function xalMachoArm64ValidP(bs) {
  return (
    stringp(bs) &&
    (
      al_bool((al_len(bs) >= 32n)) &&
      (
        al_bool((al_at(bs, 0n) === 207n)) &&
        (
          al_bool((al_at(bs, 1n) === 250n)) &&
          (
            al_bool((al_at(bs, 2n) === 237n)) &&
            (
              al_bool((al_at(bs, 3n) === 254n)) &&
              (
                al_bool((al_at(bs, 4n) === 12n)) &&
                (
                  al_bool((al_at(bs, 5n) === 0n)) &&
                  (
                    al_bool((al_at(bs, 6n) === 0n)) &&
                    (
                      al_bool((al_at(bs, 7n) === 1n)) &&
                      (
                        al_bool((al_at(bs, 12n) === 1n)) &&
                        (
                          al_bool((al_at(bs, 13n) === 0n)) &&
                          (al_bool((al_at(bs, 14n) === 0n)) && al_bool((al_at(bs, 15n) === 0n)))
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

/** Read a little-endian unsigned 32-bit integer at byte offset `off` inside `bs`. */
// local
/** @param {string} bs @param {bigint} off @returns {bigint} */
function xalU32Le(bs, off) {
  return (al_at(bs, off) | (al_wrap((al_at(bs, al_wrap((off + 1n))) << 8n)) | (al_wrap((al_at(bs, al_wrap((off + 2n))) << 16n)) | al_wrap((al_at(bs, al_wrap((off + 3n))) << 24n)))));
}

/** Encode a 32-bit unsigned integer `v` as 4 little-endian raw bytes. */
// local
/** @param {bigint} v @returns {string} */
function xalPutU32Le(v) {
  return bytesConcat(
    [
      bytesByte((v & 255n)),
      bytesByte(((v >> 8n) & 255n)),
      bytesByte(((v >> 16n) & 255n)),
      bytesByte(((v >> 24n) & 255n))
    ]
  );
}

/** Scan Mach-O 64-bit load commands to locate `LC_SYMTAB` (cmd == 2); returns `(vec symoff nsyms stroff strsize)` or nil. */
// local
/** @param {string} bs @param {bigint} off @param {bigint} rem @param {bigint} n @returns {unknown} */
function xalMachoFindSymtab(bs, off, rem, n) {
  if (((rem <= 0n) || (al_wrap((off + 8n)) > n))) {
    return null;
  } else {
    const cmd = xalU32Le(bs, off);
    const csz = xalU32Le(bs, al_wrap((off + 4n)));
    if ((csz < 8n)) {
      return null;
    } else if (((cmd === 2n) && (csz >= 24n) && (al_wrap((off + 24n)) <= n))) {
      return [
        xalU32Le(bs, al_wrap((off + 8n))),
        xalU32Le(bs, al_wrap((off + 12n))),
        xalU32Le(bs, al_wrap((off + 16n))),
        xalU32Le(bs, al_wrap((off + 20n)))
      ];
    } else {
      return xalMachoFindSymtab(bs, al_wrap((off + csz)), al_wrap((rem - 1n)), n);
    }
  }
}

/**
 * Extract all external defined (`N_SECT | N_EXT`, non-stab, non-private-ext) symbol names from a Mach-O 64-bit symtab,
 * deduplicating `strx` offsets and bounding total extracted bytes to O(N) so hostile overlapping strtab bombs cannot OOM.
 */
// local
/** @param {string} bs @param {bigint} symoff @param {bigint} i @param {bigint} nsyms @param {bigint} stroff @param {bigint} strlim @param {bigint} n @param {ReadonlyMap<bigint, boolean>} seen @param {bigint} rem @param {XalStrList} acc @returns {XalStrList} */
function xalMachoCollectExtSyms(bs, symoff, i, nsyms, stroff, strlim, n, seen, rem, acc) {
  if (((i >= nsyms) || (rem <= 0n))) {
    return acc;
  } else {
    const eoff = al_wrap((symoff + al_wrap((i * 16n))));
    if ((al_wrap((eoff + 16n)) > n)) {
      return acc;
    } else {
      const strx = xalU32Le(bs, eoff);
      const ntype = al_at(bs, al_wrap((eoff + 4n)));
      if (((ntype === 15n) && (strx > 0n) && (!seen.has(strx)) && (al_wrap((stroff + strx)) < strlim))) {
        const s0 = al_wrap((stroff + strx));
        const nul = bytesFindByteIn(bs, s0, strlim, 0n);
        const s1 = ((nul >= s0) ? nul : strlim);
        const slen = al_wrap((s1 - s0));
        if (((slen <= 0n) || (slen > rem))) {
          return xalMachoCollectExtSyms(bs, symoff, al_wrap((i + 1n)), nsyms, stroff, strlim, n, mapPut(seen, strx, true), ((slen > rem) ? 0n : rem), acc);
        } else {
          return xalMachoCollectExtSyms(bs, symoff, al_wrap((i + 1n)), nsyms, stroff, strlim, n, mapPut(seen, strx, true), al_wrap((rem - slen)), cons(al_sub(bs, s0, s1), acc));
        }
      } else {
        return xalMachoCollectExtSyms(bs, symoff, al_wrap((i + 1n)), nsyms, stroff, strlim, n, seen, rem, acc);
      }
    }
  }
}

/** Tail-recursively deduplicate adjacent repeats from an already-sorted string list. */
// local
/** @param {XalStrList} xs @param {unknown} prev @param {XalStrList} acc @returns {XalStrList} */
function xalDedupSortedStrs(xs, prev, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if ((stringp(prev) && al_equal(x, prev))) {
      return xalDedupSortedStrs(tail(xs), prev, acc);
    } else {
      return xalDedupSortedStrs(tail(xs), x, cons(x, acc));
    }
  }
}

/** Extract sorted, deduplicated external defined symbol names from a Mach-O 64-bit object file in O(N log N). */
// local
/** @param {string} bs @returns {XalStrList} */
function xalMachoExtSyms(bs) {
  const n = al_len(bs);
  const ncmds = ((n >= 32n) ? xalU32Le(bs, 16n) : 0n);
  const st = xalMachoFindSymtab(bs, 32n, ncmds, n);
  if ((st === null)) {
    return null;
  } else {
    const stroff = al_at(st, 2n);
    const strsize = al_at(st, 3n);
    const strlim = (
      ((stroff < 0n) || (stroff > n))
        ? n
        : (() => {
          const e = al_wrap((stroff + strsize));
          if ((e < n)) {
            return e;
          } else {
            return n;
          }
        })()
    );
    return xalDedupSortedStrs(xalSortStrList(xalMachoCollectExtSyms(bs, al_at(st, 0n), 0n, al_at(st, 1n), stroff, strlim, n, new Map(), al_wrap((al_wrap((n * 2n)) + 65536n)), null)), null, null);
  }
}

/** Right-pad ASCII string `s` with spaces to exact width `w` for deterministic BSD `ar` headers. */
// local
/** @param {string} s @param {bigint} w @returns {string} */
function xalArPadRight(s, w) {
  const n = al_len(s);
  if ((n >= w)) {
    return al_sub(s, 0n, w);
  } else {
    return xalArPadRight((s + " "), w);
  }
}

/** Encode one BSD `ar` member header + payload (with even-byte padding). */
// local
/** @param {string} name @param {string} mode @param {string} payload @returns {string} */
function xalArMember(name, mode, payload) {
  const sz = al_len(payload);
  const hdr = bytesConcat(
    [
      xalArPadRight(name, 16n),
      xalArPadRight("0", 12n),
      xalArPadRight("0", 6n),
      xalArPadRight("0", 6n),
      xalArPadRight(mode, 8n),
      xalArPadRight(al_str(sz), 10n),
      "`\n"
    ]
  );
  const pad = (((sz & 1n) === 1n) ? "\n" : "");
  return bytesConcat([hdr, payload, pad]);
}

/** Build `(ranlib-entries-rev . strtab-parts-rev . strtab-len)` for sorted external symbols pointing at `member-off`. */
// local
/** @param {XalStrList} syms @param {bigint} memberOff @param {bigint} strx @param {XalStrList} rlAcc @param {XalStrList} stAcc */
function xalSymdefBuildLoop(syms, memberOff, strx, rlAcc, stAcc) {
  if ((syms === null)) {
    return [bytesConcat(reverse(rlAcc)), bytesConcat(reverse(stAcc)), strx];
  } else {
    const s = head(syms);
    const entry = bytesConcat([xalPutU32Le(strx), xalPutU32Le(memberOff)]);
    const sNul = (s + bytesByte(0n));
    return xalSymdefBuildLoop(tail(syms), memberOff, al_wrap((strx + al_len(sNul))), cons(entry, rlAcc), cons(sNul, stAcc));
  }
}

/** Return `k` zero bytes for 8-byte alignment padding in BSD `__.SYMDEF SORTED` tables and `#1/N` names. */
// local
/** @param {bigint} k @param {XalStrList} acc @returns {string} */
function xalNulPad(k, acc) {
  if ((k <= 0n)) {
    return bytesConcat(acc);
  } else {
    return xalNulPad(al_wrap((k - 1n)), cons(bytesByte(0n), acc));
  }
}

/**
 * Pack a single Mach-O arm64 `.o` object into a real Apple/BSD `ar` archive with a `__.SYMDEF SORTED` TOC
 * and 8-byte aligned 64-bit Mach-O member payload (matching `llvm-ar --format=darwin` and Apple `ld64`).
 */
// local
/** @param {string} objName @param {string} objBytes @returns {string} */
function xalBsdArPack(objName, objBytes) {
  const syms = xalMachoExtSyms(objBytes);
  const nsyms = al_len(syms);
  const rlBytes = al_wrap((nsyms * 8n));
  const stRawLen = xalSymdefStrtabLen(syms, 0n);
  const stPad = (al_wrap((8n - (stRawLen & 7n))) & 7n);
  const stLen = al_wrap((stRawLen + stPad));
  const tocBodyLen = al_wrap((20n + al_wrap((4n + al_wrap((rlBytes + al_wrap((4n + stLen))))))));
  const objOff = al_wrap((68n + tocBodyLen));
  const nameLen = al_len(objName);
  const nameMin = al_wrap((nameLen + 1n));
  const extNameLen = al_wrap((nameMin + (al_wrap((4n - (nameMin & 7n))) & 7n)));
  const extNameBytes = (objName + xalNulPad(al_wrap((extNameLen - nameLen)), null));
  const [rlBlob, stBlob, _sl] = xalSymdefBuildLoop(syms, objOff, 0n, null, null);
  const tocName = ("__.SYMDEF SORTED" + xalNulPad(4n, null));
  const tocBody = bytesConcat([tocName, xalPutU32Le(rlBytes), rlBlob, xalPutU32Le(stLen), stBlob, xalNulPad(stPad, null)]);
  const m1 = xalArMember("#1/20", "0", tocBody);
  const m2 = xalArMember(("#1/" + al_str(extNameLen)), "100644", (extNameBytes + objBytes));
  return bytesConcat(["!<arch>\n", m1, m2]);
}

/** Sum exact NUL-terminated string table bytes across `syms`. */
// local
/** @param {XalStrList} syms @param {bigint} acc @returns {bigint} */
function xalSymdefStrtabLen(syms, acc) {
  if ((syms === null)) {
    return acc;
  } else {
    return xalSymdefStrtabLen(tail(syms), al_wrap((acc + al_wrap((al_len(head(syms)) + 1n)))));
  }
}

/** Extract `(mod-names . import-names)` from top-level parsed forms of one source file. */
// local
/** @param {unknown} forms @param {XalStrList} mods @param {XalStrList} imps @returns {[XalStrList, XalStrList]} */
function xalMachoScanForms(forms, mods, imps) {
  if ((!pairp(forms))) {
    return cons(reverse(mods), reverse(imps));
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") && symbolp(head(tail(f))))) {
        const mn = stringDowncase(al_str(head(tail(f))));
        const subRes = xalMachoScanForms(tail(tail(f)), null, null);
        return xalMachoScanForms(tail(forms), cons(mn, mods), append(tail(subRes), imps));
      } else if ((al_equal(hn, "import") && symbolp(head(tail(f))))) {
        return xalMachoScanForms(tail(forms), mods, cons(stringDowncase(al_str(head(tail(f)))), imps));
      } else {
        return xalMachoScanForms(tail(forms), mods, imps);
      }
    } else {
      return xalMachoScanForms(tail(forms), mods, imps);
    }
  }
}

/** Parse one source string and return `(mod-names . import-names)` for Mach-O dependency ordering. */
// local
/** @param {string} src @returns {[XalStrList, XalStrList]} */
function xalMachoFileMeta(src) {
  const pr = tryParseLisp(src);
  if (al_eq(al_at(pr, 0n), sym("ok"))) {
    return xalMachoScanForms(al_at(pr, 1n), null, null);
  } else {
    return cons(null, null);
  }
}

/** Return true when `xs` is a proper list containing only strings. */
// local
/** @param {unknown} xs @returns {boolean} */
function xalMachoStrListP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && stringp(head(xs)))) {
    return xalMachoStrListP(tail(xs));
  } else {
    return null;
  }
}

/** Read a cached per-module metadata entry `(mod-names . import-names)` from `cache-dir`, or nil on miss/corruption. */
// local
/** @param {string} path @param {string} mkey @caps (!fs-ro !try) @returns {unknown} */
function xalMachoReadMetaCache(path, mkey) {
  const raw = xalReadInput(path);
  if (((raw === null) ||
    (al_len(raw) < 74n) ||
    (!(al_equal(al_sub(raw, 0n, 7n), "ALNMM1\n"))) ||
    (!(al_at(raw, 71n) === 10n)))) {
    return null;
  } else {
    const csum = al_sub(raw, 7n, 71n);
    const payload = al_sub(raw, 72n, al_len(raw));
    const want = xalSha256Hex(("ALNMM1-SUM\n" + mkey + "\n" + payload));
    if ((!(al_equal(want, csum)))) {
      return null;
    } else {
      const pr = tryParseLisp(payload);
      if ((al_eq(al_at(pr, 0n), sym("ok")) &&
        pairp(al_at(pr, 1n)) &&
        (tail(al_at(pr, 1n)) === null) &&
        pairp(head(al_at(pr, 1n))))) {
        const rec = head(al_at(pr, 1n));
        if ((al_truthy(xalMachoStrListP(head(rec))) && al_truthy(xalMachoStrListP(tail(rec))))) {
          return rec;
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Atomically write a key-bound per-module metadata cache entry inside `cache-dir` (mode 0600). */
// local
/** @param {string} path @param {string} mkey @param {[XalStrList, XalStrList]} meta @caps (!io !fs !try) @returns {unknown} */
function xalMachoWriteMetaCache(path, mkey, meta) {
  const payload = formatSexp(meta);
  const csum = xalSha256Hex(("ALNMM1-SUM\n" + mkey + "\n" + payload));
  const body = ("ALNMM1\n" + csum + "\n" + payload);
  const tmp = (path + ".tmp." + al_str(sysTimeNs()));
  const wr = xaTry(
    (() => {
      return (al_truthy(bytesWriteFile(body, tmp, 384n)) ? sysRename(tmp, path) : null);
    })
  );
  if ((al_eq(al_at(wr, 0n), sym("ok")) && al_truthy(al_at(wr, 1n)))) {
    return null;
  } else {
    xaTry(
      (() => {
        return sysUnlink(tmp);
      })
    );
    return null;
  }
}

/** Load or parse per-module metadata for every manifest entry, counting genuine parse cache hits and misses. */
// local
/** @param {bigint} idx @param {bigint} n @param {readonly unknown[]} fvec @param {unknown} srcMap @param {string} compKey @param {string} cacheDir @param {readonly unknown[]} metasAcc @param {ReadonlyMap<string, bigint>} modOwner @param {bigint} hits @param {bigint} misses @caps (!io !fs !try) */
function xalMachoLoadMetasLoop(idx, n, fvec, srcMap, compKey, cacheDir, metasAcc, modOwner, hits, misses) {
  if ((idx >= n)) {
    return [vec(...reverse(metasAcc)), modOwner, hits, misses];
  } else {
    const fs = al_at(fvec, idx);
    const fpath = al_at(fs, 1n);
    const fhash = al_at(fs, 4n);
    const mkey = xalHash16Multi(["macho-meta-v1", compKey, fhash]);
    const mpath = xalPathJoin(cacheDir, ("mmeta_" + mkey + ".meta"));
    const hit = xalMachoReadMetaCache(mpath, mkey);
    if ((!(hit === null))) {
      return xalMachoLoadMetasLoop(al_wrap((idx + 1n)), n, fvec, srcMap, compKey, cacheDir, cons(hit, metasAcc), xalMachoRegMods(head(hit), idx, modOwner), al_wrap((hits + 1n)), misses);
    } else {
      const cached = (al_truthy(srcMap) ? (srcMap.get(idx) ?? null) : null);
      const src = (
        al_truthy(cached)
          ? cached
          : al_or(xalReadMatchingSource(fpath, fhash), () => al_or(xalReadInput(fpath), () => ""))
      );
      const meta = xalMachoFileMeta(src);
      xalMachoWriteMetaCache(mpath, mkey, meta);
      return xalMachoLoadMetasLoop(al_wrap((idx + 1n)), n, fvec, srcMap, compKey, cacheDir, cons(meta, metasAcc), xalMachoRegMods(head(meta), idx, modOwner), hits, al_wrap((misses + 1n)));
    }
  }
}

/** Record every module name in `mnames` as provided by manifest index `idx` inside `mod-owner`. */
// local
/** @param {XalStrList} mnames @param {bigint} idx @param {ReadonlyMap<string, bigint>} modOwner @returns {ReadonlyMap<string, bigint>} */
function xalMachoRegMods(mnames, idx, modOwner) {
  if ((mnames === null)) {
    return modOwner;
  } else {
    return xalMachoRegMods(tail(mnames), idx, mapPut(modOwner, head(mnames), idx));
  }
}

/** Resolve import names of index `idx` to manifest dependency indices (order-independent across the whole manifest). */
// local
/** @param {XalStrList} imps @param {bigint} selfIdx @param {ReadonlyMap<string, bigint>} modOwner @param {readonly bigint[]} acc @returns {readonly bigint[]} */
function xalMachoImpIdxs(imps, selfIdx, modOwner, acc) {
  if ((imps === null)) {
    return reverse(acc);
  } else {
    const owner = (modOwner.get(head(imps)) ?? null);
    if (((!(owner === null)) && (!(owner === selfIdx)))) {
      return xalMachoImpIdxs(tail(imps), selfIdx, modOwner, cons(owner, acc));
    } else {
      return xalMachoImpIdxs(tail(imps), selfIdx, modOwner, acc);
    }
  }
}

/** Iterative DFS post-order topological sort over all manifest indices so dependencies always precede importers. */
// local
/** @param {readonly unknown[]} stack @param {readonly unknown[]} metas @param {ReadonlyMap<string, bigint>} modOwner @param {ReadonlyMap<bigint, boolean>} visiting @param {ReadonlyMap<bigint, boolean>} visited @param {readonly bigint[]} orderRev @returns {[ReadonlyMap<bigint, boolean>, readonly bigint[]]} */
function xalMachoTopoDfs(stack, metas, modOwner, visiting, visited, orderRev) {
  if ((stack === null)) {
    return cons(visited, orderRev);
  } else {
    const fr = head(stack);
    const rem = tail(stack);
    const tag = head(fr);
    const idx = tail(fr);
    if (al_eq(tag, sym("done"))) {
      return xalMachoTopoDfs(rem, metas, modOwner, mapDel(visiting, idx), mapPut(visited, idx, true), cons(idx, orderRev));
    } else if ((visited.has(idx) || visiting.has(idx))) {
      return xalMachoTopoDfs(rem, metas, modOwner, visiting, visited, orderRev);
    } else {
      const deps = xalMachoImpIdxs(tail(al_at(metas, idx)), idx, modOwner, null);
      const st1 = cons(cons(sym("done"), idx), rem);
      const st2 = xalMachoPushVisit(deps, st1);
      return xalMachoTopoDfs(st2, metas, modOwner, mapPut(visiting, idx, true), visited, orderRev);
    }
  }
}

/** Push `(cons 'visit idx)` frames onto the DFS stack in reverse so dependencies visit in source order. */
// local
/** @param {readonly bigint[]} idxs @param {readonly unknown[]} stack @returns {readonly unknown[]} */
function xalMachoPushVisit(idxs, stack) {
  if ((idxs === null)) {
    return stack;
  } else {
    return xalMachoPushVisit(tail(idxs), cons(cons(sym("visit"), head(idxs)), stack));
  }
}

/** Compute a complete topological ordering of manifest indices `0..n-1`. */
// local
/** @param {bigint} i @param {bigint} n @param {readonly unknown[]} metas @param {ReadonlyMap<string, bigint>} modOwner @param {ReadonlyMap<bigint, boolean>} visited @param {readonly bigint[]} orderRev @returns {readonly bigint[]} */
function xalMachoTopoAll(i, n, metas, modOwner, visited, orderRev) {
  if ((i >= n)) {
    return reverse(orderRev);
  } else if (visited.has(i)) {
    return xalMachoTopoAll(al_wrap((i + 1n)), n, metas, modOwner, visited, orderRev);
  } else {
    const res = xalMachoTopoDfs([cons(sym("visit"), i)], metas, modOwner, new Map(), visited, orderRev);
    return xalMachoTopoAll(al_wrap((i + 1n)), n, metas, modOwner, head(res), tail(res));
  }
}

/** Map a list of manifest indices `idxs` to their source paths or hashes from `fstats` vector `fvec`. */
// local
/** @param {readonly bigint[]} idxs @param {readonly unknown[]} fvec @param {bigint} slot @param {XalStrList} acc @returns {XalStrList} */
function xalMachoIdxField(idxs, fvec, slot, acc) {
  if ((idxs === null)) {
    return reverse(acc);
  } else {
    return xalMachoIdxField(tail(idxs), fvec, slot, cons(al_at(al_at(fvec, head(idxs)), slot), acc));
  }
}

/** Push repeated `flag val` pairs onto `acc` in original list order. */
// local
/** @param {string} flag @param {XalStrList} xs @param {XalStrList} acc @returns {XalStrList} */
function xalDbgPushKvLoop(flag, xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalDbgPushKvLoop(flag, tail(xs), cons(head(xs), cons(flag, acc)));
  }
}

/** Push repeated `--debug-map OLD=NEW` pairs onto `acc` preserving exact CLI order. */
// local
/** @param {readonly XalStrPair[]} ps @param {XalStrList} acc @returns {XalStrList} */
function xalDbgPushMapLoop(ps, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xalDbgPushMapLoop(tail(ps), cons((head(p) + "=" + tail(p)), cons("--debug-map", acc)));
  }
}

/** Build `xa-compile-air-obj-cli` `-g` flags (`--debug-comp-dir`, `--debug-src`, `--debug-map`), or nil when `-g` is off. */
/** @param {string} tcMode @param {string} cwd @param {XalStrList} dbgSrcs @returns {XalStrList} */
function xalDbgObjCliFlags(tcMode, cwd, dbgSrcs) {
  if ((!al_truthy(xalDbgModeP(tcMode)))) {
    return null;
  } else {
    const pmaps = xalDbgExtractMaps(tcMode, 0n, null);
    const sFlags = xalDbgPushKvLoop("--debug-src", dbgSrcs, null);
    const mFlags = xalDbgPushMapLoop(pmaps, null);
    return append(["--debug-comp-dir", cwd], append(sFlags, mFlags));
  }
}

/** Build `xa-compile-air-obj-cli` argv for whole-program Mach-O arm64 compilation, forwarding all supported flags. */
// local
/** @param {string} compBin @param {string} tcMode @param {string} inFlag @param {string} inVal @param {string} outObj @param {string} cwd @param {XalStrList} dbgSrcs @returns {XalStrList} */
function xalMachoObjArgv(compBin, tcMode, inFlag, inVal, outObj, cwd, dbgSrcs) {
  const b0 = [
    compBin,
    "--call",
    "xa-compile-air-obj-cli",
    "--",
    "--target",
    "aarch64-apple-darwin",
    "--out-obj",
    outObj
  ];
  const b1 = (al_truthy(xalO2ModeP(tcMode)) ? append(b0, ["-O2"]) : append(b0, ["-O1"]));
  const b2 = ((stringFind(tcMode, "strict", 0n) >= 0n) ? append(b1, ["--strict-types"]) : ((stringFind(tcMode, "notc", 0n) >= 0n) ? append(b1, ["--no-typecheck"]) : b1));
  const b3 = ((stringFind(tcMode, "verify-ir", 0n) >= 0n) ? append(b2, ["--verify-ir"]) : b2);
  const b4 = ((stringFind(tcMode, "+fp-contract=fast", 0n) >= 0n) ? append(b3, ["--fp-contract=fast"]) : b3);
  const lse = xalA64LseDdFlag(tcMode);
  const dp = xalA64DpDdFlag(tcMode);
  const b5 = (al_truthy(lse) ? append(b4, [lse]) : b4);
  const b6 = (al_truthy(dp) ? append(b5, [dp]) : b5);
  const dflags = xalDbgObjCliFlags(tcMode, cwd, dbgSrcs);
  const b7 = (al_truthy(dflags) ? append(b6, dflags) : b6);
  return append(b7, [inFlag, inVal]);
}

/** Join manifest file paths with trailing newlines for temporary ordered compilation manifests. */
// local
/** @param {XalStrList} ps @param {XalStrList} acc @returns {XalStrList} */
function xalMachoManLines(ps, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xalMachoManLines(tail(ps), cons((head(ps) + "\n"), acc));
  }
}

/** Encode a list of strings as a JSON array of quoted strings. */
// local
/** @param {XalStrList} xs @param {XalStrList} acc @returns {string} */
function xalMachoJsonArr(xs, acc) {
  if ((xs === null)) {
    return ("[" + bytesConcat(reverse(acc)) + "]");
  } else {
    return xalMachoJsonArr(tail(xs), cons((((acc === null) ? "" : ", ") + xalJsonStr(head(xs))), acc));
  }
}

/** Derive a safe executable output path for `.darwin-link.json` that never overwrites a `.a` archive. */
// local
/** @param {string} outPath @returns {string} */
function xalMachoExeOutPath(outPath) {
  const n = al_len(outPath);
  if (((n > 2n) && al_equal(al_sub(outPath, al_wrap((n - 2n)), n), ".a"))) {
    return al_sub(outPath, 0n, al_wrap((n - 2n)));
  } else {
    return (outPath + ".out");
  }
}

/** Build deterministic JSON link plan describing the cached Mach-O `.o` object, BSD archive, and Apple `clang` command. */
// local
/** @param {string} outPath @param {string} objPath @param {bigint} parseHits @param {bigint} parseMisses @param {boolean} objHit @param {boolean} dbgP @returns {string} */
function xalMachoLinkPlanJson(outPath, objPath, parseHits, parseMisses, objHit, dbgP) {
  const exeOut = xalMachoExeOutPath(outPath);
  const cmd = ["clang", "-arch", "arm64", "-Wl,-dead_strip", objPath, "-o", exeOut];
  return bytesConcat(
    [
      "{\n",
      "  \"target\": \"aarch64-apple-darwin\",\n",
      "  \"archive\": ",
      xalJsonStr(outPath),
      ",\n",
      "  \"object\": ",
      xalJsonStr(objPath),
      ",\n",
      "  \"exe_out\": ",
      xalJsonStr(exeOut),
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

/** True when running natively on macOS (`uname -s` == "Darwin") so `clang -arch arm64 -Wl,-dead_strip` can link directly. */
// local
/** @caps (!exec !try) @returns {boolean} */
function xalHostDarwinP() {
  const r = xaTry(
    (() => {
      return sysExec(["/usr/bin/uname", "-s"], "");
    })
  );
  return (
    al_eq(al_at(r, 0n), sym("ok")) &&
    (
      al_bool((head(al_at(r, 1n)) === 0n)) &&
      al_bool((stringFind(head(tail(al_at(r, 1n))), "Darwin", 0n) >= 0n))
    )
  );
}

/** Unlink every file path in `paths`, ignoring missing files. */
// local
/** @param {XalStrList} paths @caps (!fs !try) @returns {unknown} */
function xalMachoUnlinkList(paths) {
  if ((paths === null)) {
    return null;
  } else {
    xaTry(
      (() => {
        return sysUnlink(head(paths));
      })
    );
    return xalMachoUnlinkList(tail(paths));
  }
}

/** Write scanned `src-map` snapshots (or hash-verified reads) into private `stage-dir` so live source edits cannot poison the Mach-O cache. */
// local
/** @param {readonly bigint[]} idxs @param {readonly unknown[]} fvec @param {unknown} srcMap @param {string} stageDir @param {bigint} outI @param {XalStrList} acc @caps (!fs !try) */
function xalMachoStageSrcs(idxs, fvec, srcMap, stageDir, outI, acc) {
  if ((idxs === null)) {
    return [reverse(acc), null];
  } else {
    const midx = head(idxs);
    const fs = al_at(fvec, midx);
    const p = al_at(fs, 1n);
    const fhash = al_at(fs, 4n);
    const cached = (al_truthy(srcMap) ? (srcMap.get(midx) ?? null) : null);
    const src = (al_truthy(cached) ? cached : xalReadMatchingSource(p, fhash));
    if ((!stringp(src))) {
      return [reverse(acc), ("Source changed or unreadable during Mach-O staging: " + p)];
    } else {
      const stem = xalSafeStem(xalStripExt(xalPathBasename(p)), "mod");
      const sp = xalPathJoin(stageDir, ("u" + al_str(outI) + "_" + stem + ".aln"));
      if (al_truthy(bytesWriteFile(src, sp, 384n))) {
        return xalMachoStageSrcs(tail(idxs), fvec, srcMap, stageDir, al_wrap((outI + 1n)), cons(sp, acc));
      } else {
        return [reverse(acc), ("Cannot write staged Mach-O source snapshot: " + sp)];
      }
    }
  }
}

/**
 * Compile or reuse the cached Mach-O arm64 `.o` object using the verified private compiler snapshot
 * and private staged copies of the scanned `src-map` bytes (eliminating mid-build TOCTOU).
 */
// local
/** @param {readonly bigint[]} topoIdxs @param {readonly unknown[]} fvec @param {XalStrList} orderedHashes @param {unknown} srcMap @param {readonly unknown[]} compiler @param {string} tcMode @param {string} cacheDir @caps (!io !fs !exec !try) */
function xalMachoEnsureObj(topoIdxs, fvec, orderedHashes, srcMap, compiler, tcMode, cacheDir) {
  const compKey = al_at(compiler, 1n);
  const dbgP = xalDbgModeP(tcMode);
  const cwd = (al_truthy(dbgP) ? xalDbgCwd() : "");
  const absPaths = (al_truthy(dbgP) ? xalDbgAbsPaths(cwd, xalMachoIdxField(topoIdxs, fvec, 1n, null), null) : null);
  const dbgSrcs = (al_truthy(dbgP) ? reverse(absPaths) : null);
  const okey = (
    al_truthy(dbgP)
      ? xalHash16Multi(cons(
        "macho-obj-dbg-v1",
        cons(
          compKey,
          cons("aarch64-apple-darwin", cons(tcMode, cons(cwd, append(absPaths, orderedHashes))))
        )
      ))
      : xalHash16Multi(cons("macho-obj-v2", cons(compKey, cons("aarch64-apple-darwin", cons(tcMode, orderedHashes)))))
  );
  const objPath = xalPathJoin(cacheDir, ("macho_" + okey + ".o"));
  const shaPath = xalPathJoin(cacheDir, ("macho_" + okey + ".sha256"));
  const cObj = xalReadInput(objPath);
  const cSha = xalReadInput(shaPath);
  const hitP = (
    stringp(cObj)
      ? (
        stringp(cSha)
          ? (
            al_truthy(xalMachoArm64ValidP(cObj))
              ? al_equal(xalSha256Hex(("MACHO-OBJ-V2\n" + okey + "\n" + cObj)), cSha)
              : null
          )
          : null
      )
      : null
  );
  if (al_truthy(hitP)) {
    return [objPath, cObj, true, null];
  } else {
    const snap0 = al_at(compiler, 0n);
    const compBytes = al_vec_get_or(compiler, 7n, null);
    const compBin = ((stringp(snap0) && (al_len(snap0) > 0n)) ? snap0 : (stringp(compBytes) ? xalEnsureCachedCompilerSnap(cacheDir, compKey, compBytes) : null));
    if ((compBin === null)) {
      return [null, null, null, "Cannot materialize private compiler snapshot for Mach-O build"];
    } else {
      const tmpTag = al_str(sysTimeNs());
      const stageDir = (objPath + ".src." + tmpTag);
      if ((!al_truthy(sysMkdir(stageDir)))) {
        return [null, null, null, ("Cannot create private Mach-O source staging directory: " + stageDir)];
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
          const argv = xalMachoObjArgv(compBin, tcMode, (al_truthy(tmpMan) ? "--aln-manifest" : "--file"), (al_truthy(tmpMan) ? tmpMan : head(stagedPaths)), tmpObj, cwd, dbgSrcs);
          const ex = sysExec(argv, "");
          if (al_truthy(tmpMan)) {
            sysUnlink(tmpMan);
          }
          xalMachoUnlinkList(stagedPaths);
          xalRmEmptyStage(stageDir);
          if ((!(head(ex) === 0n))) {
            sysUnlink(tmpObj);
            return [null, null, null, ("Mach-O arm64 compile failed: " + nth(2n, ex) + head(tail(ex)))];
          } else {
            const bs = xalReadInput(tmpObj);
            if ((!al_truthy(xalMachoArm64ValidP(bs)))) {
              sysUnlink(tmpObj);
              return [null, null, null, "Invalid Mach-O arm64 object emitted"];
            } else {
              const dig = xalSha256Hex(("MACHO-OBJ-V2\n" + okey + "\n" + bs));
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
                return [null, null, null, ("Cannot publish cached Mach-O object: " + objPath)];
              }
            }
          }
        }
      }
    }
  }
}

/** Human-readable label for a link-plan sidecar path based on its target suffix. */
// local
/** @param {string} planP @returns {string} */
function xalPlanLabel(planP) {
  if ((stringFind(planP, ".win64-link.json", 0n) >= 0n)) {
    return "Win64 link plan";
  } else if ((stringFind(planP, ".ios-link.json", 0n) >= 0n)) {
    return "iOS link plan";
  } else {
    return "Darwin link plan";
  }
}

/** Validate link-plan sidecar path against symlinks, directories, cache aliasing, and input aliasing. */
// local
/** @param {string} planP @param {string} cacheDir @param {unknown} keyPath @param {unknown} stagingDir @param {string} compilerLabel @param {string} manifestPath @param {XalStrList} userPaths @caps (!fs-ro !exec !try) @returns {unknown} */
function xalMachoPlanSafeErr(planP, cacheDir, keyPath, stagingDir, compilerLabel, manifestPath, userPaths) {
  const lbl = xalPlanLabel(planP);
  if (al_truthy(xalLstatSymlinkP(planP))) {
    return ("Refusing symlinked " + lbl + " output: " + planP);
  } else if (al_truthy((() => {
    const st = xalLstatOrErr(planP);
    return (pairp(st) ? nth(3n, st) : null);
  })())) {
    return (lbl + " output is a directory: " + planP);
  } else {
    const [calias, cerr] = xalOutputCacheAlias(planP, cacheDir, keyPath, null, stagingDir);
    if (al_truthy(cerr)) {
      return cerr;
    } else if (al_truthy(calias)) {
      return calias;
    } else {
      const [ialias, ierr] = xalOutputInputAlias(planP, cons(compilerLabel, cons(manifestPath, userPaths)));
      if (al_truthy(ierr)) {
        return ierr;
      } else if (al_truthy(ialias)) {
        return (lbl + " output aliases a build input: " + ialias);
      } else {
        return null;
      }
    }
  }
}

/**
 * Publish archive `out-path` and sidecar `plan-p` (each by rename) from a private mode-0700 staging directory, or
 * from temp names inside the preflight-verified private output directory ('priv, zero forks, like xal-publish-elf-with-stage).
 */
// local
/** @param {string} outPath @param {string} arBytes @param {string} planP @param {string} planJson @param {unknown} stageInfo @caps (!io !fs !exec !try) @returns {unknown} */
function xalMachoPublishPair(outPath, arBytes, planP, planJson, stageInfo) {
  const lbl = xalPlanLabel(planP);
  const haveStage = (al_truthy(stageInfo) ? al_eq(al_at(stageInfo, 0n), sym("stage")) : null);
  const priv = (al_truthy(stageInfo) ? al_eq(al_at(stageInfo, 0n), sym("priv")) : null);
  const stRes = (al_truthy(haveStage) ? cons(al_at(stageInfo, 1n), null) : (al_truthy(priv) ? cons(al_at(stageInfo, 1n), null) : (() => {
    const [d, e] = xalOutputStaging(outPath);
    return cons(d, e);
  })()));
  const staging = head(stRes);
  const serr = tail(stRes);
  if (al_truthy(serr)) {
    return serr;
  } else {
    const odir = (al_truthy(priv) ? staging : xalPathDirname(staging));
    const ts = al_str(sysTimeNs());
    const arTmp = (
      al_truthy(priv)
        ? xalPathJoin(odir, (".tmp_mar_" + ts + "_" + al_sub(xalHash16(outPath), 0n, 8n)))
        : xalPathJoin(staging, "archive.a")
    );
    const plTmp = (
      al_truthy(priv)
        ? xalPathJoin(odir, (".tmp_mpl_" + ts + "_" + al_sub(xalHash16(planP), 0n, 8n)))
        : xalPathJoin(staging, "plan.json")
    );
    const arDst = xalPathJoin(odir, xalPathBasename(outPath));
    const plDst = xalPathJoin(odir, xalPathBasename(planP));
    const wAr = xaTry(
      (() => {
        return bytesWriteFile(arBytes, arTmp, 420n);
      })
    );
    const wPl = (
      (al_eq(al_at(wAr, 0n), sym("ok")) && al_truthy(al_at(wAr, 1n)))
        ? xaTry(
          (() => {
            return bytesWriteFile(planJson, plTmp, 420n);
          })
        )
        : [sym("err"), null]
    );
    const err = ((!(al_eq(al_at(wAr, 0n), sym("ok")) && al_truthy(al_at(wAr, 1n)))) ? ("Cannot write archive: " + outPath) : ((!(al_eq(al_at(wPl, 0n), sym("ok")) && al_truthy(al_at(wPl, 1n)))) ? ("Cannot write " + lbl + ": " + planP) : ((!(al_truthy(sysRename(arTmp, arDst)))) ? ("Cannot publish archive: " + outPath) : ((!(al_truthy(sysRename(plTmp, plDst)))) ? ("Cannot publish " + lbl + ": " + planP) : null))));
    if (al_truthy(err)) {
      xaTry(
        (() => {
          return sysUnlink(arTmp);
        })
      );
      xaTry(
        (() => {
          return sysUnlink(plTmp);
        })
      );
    }
    if ((al_truthy(haveStage) || al_truthy(priv))) {
      null;
    } else {
      xalRmEmptyStage(staging);
    }
    return err;
  }
}

/** True when `p` is an absolute path to a regular executable file accessible via `sys-stat`. */
// local
/** @param {string} p @caps (!fs-ro !try) @returns {boolean} */
function xalDarwinExecFileP(p) {
  return (
    stringp(p)
      ? (
        (al_len(p) > 0n)
          ? (
            (al_at(p, 0n) === 47n)
              ? (() => {
                const st = xalStatQuiet(p);
                return (
                  pairp(st) &&
                  (al_bool(((nth(2n, st) & 61440n) === 32768n)) && al_bool((!((nth(2n, st) & 73n) === 0n))))
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Locate `dsymutil` via absolute executable `$DSYMUTIL`, `/usr/bin/dsymutil`, `/opt/llvm/bin/dsymutil`, or `PATH`, returning `""` if absent. */
// local
/** @caps (!fs-ro !exec !try) @returns {string} */
function xalDarwinFindDsymutil() {
  const ev = xalGetenv("DSYMUTIL");
  if ((stringp(ev) && al_truthy(xalDarwinExecFileP(ev)))) {
    return ev;
  } else if (al_truthy(xalDarwinExecFileP("/usr/bin/dsymutil"))) {
    return "/usr/bin/dsymutil";
  } else if (al_truthy(xalDarwinExecFileP("/opt/llvm/bin/dsymutil"))) {
    return "/opt/llvm/bin/dsymutil";
  } else {
    const r = sysExec(["/bin/sh", "-c", "command -v dsymutil 2>/dev/null || true"], "");
    const o0 = ((head(r) === 0n) ? head(tail(r)) : "");
    const n = al_len(o0);
    const o = (((n > 1n) && (al_at(o0, al_wrap((n - 1n))) === 10n)) ? al_sub(o0, 0n, al_wrap((n - 1n))) : o0);
    if (al_truthy(xalDarwinExecFileP(o))) {
      return o;
    } else {
      return "";
    }
  }
}

/** Run `dsymutil` inside the private staging dir, verify success, then publish `<out>` and `<out>.dSYM` safely. */
// local
/** @param {string} dsymutil @param {string} stagedExe @param {string} stagedDsym @param {string} stagedObj @param {string} outDst @caps (!fs !exec !try) @returns {unknown} */
function xalDarwinFinishDsym(dsymutil, stagedExe, stagedDsym, stagedObj, outDst) {
  const dsymDst = (outDst + ".dSYM");
  const dx = sysExec([dsymutil, "-o", stagedDsym, stagedExe], "");
  xaTry(
    (() => {
      return sysUnlink(stagedObj);
    })
  );
  if ((!(head(dx) === 0n))) {
    return ("dsymutil failed: " + nth(2n, dx) + head(tail(dx)));
  } else if ((xalStatQuiet(stagedDsym) === null)) {
    return ("dsymutil did not produce expected bundle: " + dsymDst);
  } else if (al_truthy(xalLstatSymlinkP(outDst))) {
    return ("Refusing symlinked Darwin output: " + outDst);
  } else if (al_truthy((() => {
    const ost = xalLstatOrErr(outDst);
    return (pairp(ost) ? nth(3n, ost) : null);
  })())) {
    return ("Darwin output is a directory: " + outDst);
  } else if (al_truthy(xalLstatSymlinkP(dsymDst))) {
    return ("Refusing symlinked dSYM output: " + dsymDst);
  } else {
    if (pairp(xalLstatOrErr(dsymDst))) {
      xalRmTempDir(dsymDst);
    }
    if ((!(al_truthy(sysRename(stagedDsym, dsymDst))))) {
      return ("Cannot publish dSYM bundle: " + dsymDst);
    } else if ((!(al_truthy(sysRename(stagedExe, outDst))))) {
      xalRmTempDir(dsymDst);
      return ("Cannot publish Darwin executable: " + outDst);
    } else {
      return null;
    }
  }
}

/** Link a cached `-g` Mach-O arm64 `.o` on macOS inside a private `mkdtemp` staging dir and publish `<out>` + `<out>.dSYM`. */
// local
/** @param {string} outPath @param {string} objBytes @param {unknown} stageInfo @caps (!io !fs !exec !try) @returns {unknown} */
function xalDarwinLinkDbg(outPath, objBytes, stageInfo) {
  const dsymOut = (outPath + ".dSYM");
  const base = xalPathBasename(outPath);
  const dsymutil = xalDarwinFindDsymutil();
  if ((al_equal(base, "") || al_equal(base, ".") || al_equal(base, ".."))) {
    return ("Invalid Darwin output path: " + outPath);
  } else if (al_truthy(xalLstatSymlinkP(outPath))) {
    return ("Refusing symlinked Darwin output: " + outPath);
  } else if (al_truthy(xalLstatSymlinkP(dsymOut))) {
    return ("Refusing symlinked dSYM output: " + dsymOut);
  } else if (al_equal(dsymutil, "")) {
    return "-g direct Darwin linking requires 'dsymutil' to generate <out>.dSYM (install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)";
  } else {
    const haveStage = (al_truthy(stageInfo) ? al_eq(al_at(stageInfo, 0n), sym("stage")) : null);
    const stRes = (
      al_truthy(haveStage)
        ? cons(al_at(stageInfo, 1n), null)
        : (() => {
          const [d, e] = xalOutputStaging(outPath);
          return cons(d, e);
        })()
    );
    const staging = head(stRes);
    const serr = tail(stRes);
    if (al_truthy(serr)) {
      return serr;
    } else {
      const odir = xalPathDirname(staging);
      const ts = al_str(sysTimeNs());
      const stagedObj = xalPathJoin(staging, (".tmp_mobj_" + ts + ".o"));
      const stagedExe = xalPathJoin(staging, base);
      const stagedDsym = xalPathJoin(staging, (base + ".dSYM"));
      const outDst = xalPathJoin(odir, base);
      const wObj = xaTry(
        (() => {
          return bytesWriteFile(objBytes, stagedObj, 384n);
        })
      );
      const err = (
        (!(al_eq(al_at(wObj, 0n), sym("ok")) && al_truthy(al_at(wObj, 1n))))
          ? ("Cannot stage Mach-O -g object for Darwin link: " + stagedObj)
          : (() => {
            const lx = sysExec(["clang", "-arch", "arm64", "-Wl,-dead_strip", stagedObj, "-o", stagedExe], "");
            if ((!(head(lx) === 0n))) {
              return ("clang arm64 link failed: " + nth(2n, lx) + head(tail(lx)));
            } else {
              return xalDarwinFinishDsym(dsymutil, stagedExe, stagedDsym, stagedObj, outDst);
            }
          })()
      );
      if (al_truthy(err)) {
        xalRmTempDir(staging);
      } else if (al_truthy(haveStage)) {
        null;
      } else {
        xalRmEmptyStage(staging);
      }
      return err;
    }
  }
}

/** Link a cached non-debug Mach-O arm64 `.o` on macOS into a private staging dir and atomically rename to `out-path`. */
// local
/** @param {string} outPath @param {string} objPath @param {unknown} stageInfo @caps (!io !fs !exec !try) @returns {unknown} */
function xalDarwinLinkPlain(outPath, objPath, stageInfo) {
  const base = xalPathBasename(outPath);
  if ((al_equal(base, "") || al_equal(base, ".") || al_equal(base, ".."))) {
    return ("Invalid Darwin output path: " + outPath);
  } else if (al_truthy(xalLstatSymlinkP(outPath))) {
    return ("Refusing symlinked Darwin output: " + outPath);
  } else {
    const haveStage = (al_truthy(stageInfo) ? al_eq(al_at(stageInfo, 0n), sym("stage")) : null);
    const stRes = (
      al_truthy(haveStage)
        ? cons(al_at(stageInfo, 1n), null)
        : (() => {
          const [d, e] = xalOutputStaging(outPath);
          return cons(d, e);
        })()
    );
    const staging = head(stRes);
    const serr = tail(stRes);
    if (al_truthy(serr)) {
      return serr;
    } else {
      const odir = xalPathDirname(staging);
      const stagedExe = xalPathJoin(staging, base);
      const outDst = xalPathJoin(odir, base);
      const lx = sysExec(["clang", "-arch", "arm64", "-Wl,-dead_strip", objPath, "-o", stagedExe], "");
      const err = ((!(head(lx) === 0n)) ? ("clang arm64 link failed: " + nth(2n, lx)) : (al_truthy(xalLstatSymlinkP(outDst)) ? ("Refusing symlinked Darwin output: " + outDst) : ((!(al_truthy(sysRename(stagedExe, outDst)))) ? ("Cannot publish Darwin executable: " + outDst) : null)));
      if (al_truthy(err)) {
        xalRmTempDir(staging);
      } else if (al_truthy(haveStage)) {
        null;
      } else {
        xalRmEmptyStage(staging);
      }
      return err;
    }
  }
}

/**
 * Incremental Mach-O frontend + object cache builder for `--target aarch64-apple-darwin`.
 * Caches per-module metadata/parse results + whole-program Mach-O `.o` object, and emits a valid
 * Apple/BSD `__.SYMDEF SORTED` `.a` archive + `.darwin-link.json` (or links directly on macOS).
 */
/** @param {string} manifestPath @param {string} outPath @param {readonly unknown[]} compiler @param {string} cacheDir @param {XalIntPair} wbPair @param {bigint} tTot0 @caps (!io !fs !exec !actors !try) */
function xalBuildMachoManifest(manifestPath, outPath, compiler, cacheDir, wbPair, tTot0) {
  const nw = ((head(wbPair) <= 0n) ? xalDefaultWorkers() : head(wbPair));
  const compKey = al_at(compiler, 1n);
  const compilerLabel = al_at(compiler, 2n);
  const keyPath = al_vec_get_or(compiler, 5n, null);
  const stagingDir = al_vec_get_or(compiler, 6n, null);
  const stageInfo = al_vec_get_or(compiler, 8n, null);
  const preUpaths = al_vec_get_or(compiler, 9n, null);
  const tcMode = al_vec_get_or(compiler, 10n, "");
  const dbgP = xalDbgModeP(tcMode);
  const acrM = xalAcrModeOf(tcMode);
  const tScan0 = sysTimeNs();
  if ((!(al_equal(acrM, "")))) {
    return xalFailStaged(
      stageInfo,
      "--acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link"
    );
  } else {
    const [userPaths, merr] = (al_truthy(preUpaths) ? [preUpaths, null] : xalReadManifest(manifestPath));
    if (al_truthy(merr)) {
      return xalFailStaged(stageInfo, merr);
    } else {
      const isArOut = (
        al_bool((al_len(outPath) >= 2n)) &&
        al_equal(al_sub(outPath, al_wrap((al_len(outPath) - 2n)), al_len(outPath)), ".a")
      );
      const useDarwinLd = (al_truthy(xalHostDarwinP()) ? al_bool((!al_truthy(isArOut))) : null);
      const planP = (outPath + ".darwin-link.json");
      const planErr = (
        al_truthy(useDarwinLd)
          ? null
          : xalMachoPlanSafeErr(planP, cacheDir, keyPath, stagingDir, compilerLabel, manifestPath, userPaths)
      );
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
          const [objPath, objBytes, objHit, oerr] = xalMachoEnsureObj(topoIdxs, fvec, ordHashes, srcMap, compiler, tcMode, cacheDir);
          if (al_truthy(oerr)) {
            return xalFailStaged(stageInfo, oerr);
          } else {
            const compNs = al_wrap((sysTimeNs() - tComp0));
            const tLnk0 = sysTimeNs();
            const linkErr = ((al_truthy(useDarwinLd) && al_truthy(dbgP)) ? xalDarwinLinkDbg(outPath, objBytes, stageInfo) : (al_truthy(useDarwinLd) ? xalDarwinLinkPlain(outPath, objPath, stageInfo) : (() => {
              const arBytes = xalBsdArPack("app.o", objBytes);
              const planJson = xalMachoLinkPlanJson(outPath, objPath, parseHits, parseMisses, objHit, dbgP);
              return xalMachoPublishPair(outPath, arBytes, planP, planJson, stageInfo);
            })()));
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
                "aarch64-apple-darwin",
                (al_truthy(useDarwinLd) ? "" : planP)
              ], null];
            }
          }
        }
      }
    }
  }
}

