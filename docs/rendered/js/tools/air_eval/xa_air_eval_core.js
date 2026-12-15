// [Alien pure view (js) | 188 fns, 0 structs | 2 effectful]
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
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

/** Homogeneous list of strings (formatted tokens, function order, CLI args). */
/** @typedef {readonly string[]} XaaeStrList */

/** Homogeneous list of fixnum integers (0..255 byte lists, kind metadata, unpacked float parts). */
/** @typedef {readonly bigint[]} XaaeIntList */

/** Set of exited/dead arena generation ids (`gen -> bool`). */
/** @typedef {ReadonlyMap<bigint, boolean>} XaaeGenSet */

/** Map from virtual addresses to fixnum metadata (arena generation ids or allocation byte sizes). */
/** @typedef {ReadonlyMap<bigint, bigint>} XaaeIntMap */

/** Sparse word-addressed virtual memory and Thread Context slot map (`addr/offset -> word/val`). */
/** @typedef {ReadonlyMap<bigint, unknown>} XaaeMemMap */

/** String-keyed metadata table (blocks, functions, data labels, SSA valtypes, CLI config). */
/** @typedef {ReadonlyMap<string, unknown>} XaaeStrMap */

/** Heterogeneous host map used for user-level AIR map values. */
/** @typedef {ReadonlyMap<unknown, unknown>} XaaeAnyMap */

/**
 * Runtime SSA environment: dense `vec` when `nregs <= 48` (slot 0 = MV map, slot 1 = slot-map, slots `2..n-1` = values),
 * or string-keyed `(map any any)` when `nregs > 48` (O(1) init and updates with zero dead-block precompilation).
 */
/** @typedef {unknown} XaaeEnvMap */

/** Stack of active arena frames pairing `(gen-id . owner-frame-id)`. */
/** @typedef {readonly [bigint, bigint][]} XaaeArenaStack */

/** Explicit tail-recursive formatter stack of `(0 . literal-str)` and `(1 . runtime-val)` entries. */
/** @typedef {readonly [bigint, unknown][]} XaaeFmtStk */

/** Parser result pair `(t . value)` on success or `(nil . error-msg)` on failure. */
/** @typedef {[boolean, unknown]} XaaeParseRes */

/** Homogeneous list of key-value or element pairs. */
/** @template A, B @typedef {readonly [A, B][]} XaaePairList */

/** Unary predicate function type. */
/** @template A @typedef {((a0: A) => boolean)} XaaePred */

/** Homogeneous list of arbitrary runtime or AST values. */
/** @typedef {readonly unknown[]} XaaeAnyList */

/** Homogeneous flat vector of arbitrary runtime or AST values. */
/** @typedef {readonly unknown[]} XaaeAnyVec */

/** Self-test case outcome #(name passed-p got-str expected-str). */
/** @typedef {[string, boolean, string, string]} XaaeStResult */

/** List of recorded self-test case outcomes. */
/** @typedef {readonly XaaeStResult[]} XaaeStList */

/** Recursively expands `xaire-ok*` bindings into nested `(bind (ok v ...) ...)` short-circuit guards. */
// local
function xaireExpandOkStar(bnds, body, ogs, idx) {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return cons(sym("progn"), body);
    }
  } else {
    const b = head(bnds);
    const lhs = head(b);
    const expr = head(tail(b));
    const okSym = stringToSymbol((al_str(ogs) + "_" + al_str(idx)));
    const rest = xaireExpandOkStar(tail(bnds), body, ogs, (idx + 1n));
    if (pairp(lhs)) {
      return [sym("bind"), cons(okSym, lhs), expr, [sym("if"), [sym("null"), okSym], [sym("values"), null, head(lhs)], rest]];
    } else {
      return [sym("bind"), [okSym, lhs], expr, [sym("if"), [sym("null"), okSym], [sym("values"), null, lhs], rest]];
    }
  }
}

/** Threads `(values ok val)` computations sequentially, short-circuiting on `(null ok)` with `(values nil val)`. */
// macro
function xaireOkStar(bindings, ...body) {
  return xaireExpandOkStar(bindings, body, sym("ok#"), 0n);
}

/** Expands to the standard interpreter trap multi-value `(values nil (list 'trap kind msg))`. */
// macro
function xaireTrap(kind, msg) {
  return [sym("values"), null, [sym("list"), [sym("quote"), sym("trap")], kind, msg]];
}

/** Guards an exact argument count for runtime routine `rname`, trapping with canonical arity wording on mismatch. */
// macro
function xaireReqArity(n, rname, vals, ...body) {
  const suffix = ((n === 1n) ? " expects 1 arg" : (" expects " + (al_str(n) + " args")));
  const msg = (stringp(rname) ? (rname + suffix) : [sym("cat"), rname, suffix]);
  const thenExpr = ((tail(body) === null) ? head(body) : cons(sym("progn"), body));
  return [sym("if"), [sym("="), [sym("xaire-list-len"), vals], n], thenExpr, [sym("values"), null, [sym("list"), [sym("quote"), sym("trap")], "arity", msg]]];
}

/** Guards a minimum argument count for instruction `op`, trapping with canonical arity wording on shortage. */
// macro
function xaireReqMinArity(n, op, args, ...body) {
  const suffix = ((n === 1n) ? " expects 1 arg" : (" expects " + (al_str(n) + " args")));
  const msg = (stringp(op) ? (op + suffix) : [sym("cat"), op, suffix]);
  const thenExpr = ((tail(body) === null) ? head(body) : cons(sym("progn"), body));
  return [sym("if"), [sym("<"), [sym("xaire-list-len"), args], n], [sym("values"), null, [sym("list"), [sym("quote"), sym("trap")], "arity", msg]], thenExpr];
}

/** Half-modulus (2^60) used for two's-complement sign folding of 61-bit fixnums. */
function xaireFxHalf() {
  return 1152921504606846976n;
}

/** Full 61-bit wraparound modulus (2^61) for h.fx.* wrapping arithmetic. */
function xaireFxMod() {
  return 2305843009213693952n;
}

/** Signed 64-bit minimum (-2^63), also used as the IEEE-754 f64->i64 overflow/NaN sentinel. */
function xaireI64Min() {
  return -9223372036854775808n;
}

/** Signed 64-bit maximum (2^63 - 1) for AIR-L i64 bounds and overflow checks. */
function xaireI64Max() {
  return 9223372036854775807n;
}

/** Unsigned 64-bit sign-bit threshold (2^63) for two's-complement wrapping and f64 sign bits. */
function xaireI64Half() {
  return 9223372036854775808n;
}

/** Full 64-bit modulus (2^64) for AIR-L unsigned wrapping and high-half multiply scaling. */
function xaireU64Mod() {
  return 18446744073709551616n;
}

/** Full 32-bit modulus (2^32) for splitting 64-bit bitwise ops into fixnum-safe halves. */
function xaireU32Mod() {
  return 4294967296n;
}

/** Checks whether a runtime value is a non-float integer within the signed 61-bit fixnum range. */
/** @param {unknown} v @returns {boolean} */
function xaireFixnumP(v) {
  return (numberp(v) && (al_bool((v >= -1152921504606846976n)) && al_bool((v <= 1152921504606846975n))));
}

/** Wraps an arbitrary integer into signed 61-bit two's-complement range for h.fx.* ops. */
function xaireFxWrap(n) {
  const r = al_mod(n, xaireFxMod());
  if ((r >= xaireFxHalf())) {
    return (r - xaireFxMod());
  } else {
    return r;
  }
}

/** Host fixnums fit in signed i64. Keep the original modulo path for boxed integers. */
function xaireI64Wrap(n) {
  if (al_truthy(xaireFixnumP(n))) {
    return n;
  } else {
    const r = al_mod(n, xaireU64Mod());
    if ((r >= xaireI64Half())) {
      return (r - xaireU64Mod());
    } else {
      return r;
    }
  }
}

/** Tail-recursive accumulator for computing 2^k in chunked 16/4/1-bit steps. */
function xairePow2Loop(k, acc) {
  if ((k <= 0n)) {
    return acc;
  } else if ((k >= 16n)) {
    return xairePow2Loop((k - 16n), (acc * 65536n));
  } else if ((k >= 4n)) {
    return xairePow2Loop((k - 4n), (acc * 16n));
  } else {
    return xairePow2Loop((k - 1n), (acc * 2n));
  }
}

/** Computes exact integer 2^k (clamping non-positive exponents to 1) for bit-width masks and shifts. */
function xairePow2(k) {
  if ((k <= 0n)) {
    return 1n;
  } else {
    return xairePow2Loop(k, 1n);
  }
}

/** Maps an AIR scalar type name to its bit width (1..64) for integer wrapping and sign/zero extension. */
/** @param {unknown} ty @returns {bigint} */
function xaireTypeBits(ty) {
  if (al_equal(ty, "i8")) {
    return 8n;
  } else if (al_equal(ty, "i16")) {
    return 16n;
  } else if (al_equal(ty, "i32")) {
    return 32n;
  } else if (al_equal(ty, "i64")) {
    return 64n;
  } else if (al_equal(ty, "f32")) {
    return 32n;
  } else if (al_equal(ty, "f64")) {
    return 64n;
  } else if (al_equal(ty, "ptr")) {
    return 64n;
  } else if (al_equal(ty, "val")) {
    return 64n;
  } else if (al_equal(ty, "b1")) {
    return 1n;
  } else {
    return 64n;
  }
}

/** Computes byte size of an AIR scalar or SIMD vector type for memory alignment and stride calculations. */
/** @param {unknown} ty @returns {bigint} */
function xaireTypeBytes(ty) {
  if (stringp(ty)) {
    if (al_equal(ty, "i8")) {
      return 1n;
    } else if (al_equal(ty, "i16")) {
      return 2n;
    } else if (al_equal(ty, "i32")) {
      return 4n;
    } else if (al_equal(ty, "f32")) {
      return 4n;
    } else if (al_equal(ty, "b1")) {
      return 1n;
    } else if ((al_equal(ty, "i64") || al_equal(ty, "f64") || al_equal(ty, "ptr") || al_equal(ty, "val"))) {
      return 8n;
    } else {
      return 8n;
    }
  } else if ((pairp(ty) && al_equal(head(ty), sym("vec")))) {
    return (xaireTypeBytes(nth(1n, ty)) * nth(2n, ty));
  } else {
    return 8n;
  }
}

/** Wraps an integer into signed two's-complement range for an arbitrary AIR integer bit width. */
function xaireIntWrap(n, w) {
  if ((w === 64n)) {
    return xaireI64Wrap(n);
  } else {
    const m = xairePow2(w);
    const h = xairePow2((w - 1n));
    const r = al_mod(n, m);
    if ((r >= h)) {
      return (r - m);
    } else {
      return r;
    }
  }
}

/** Masks an integer into unsigned [0, 2^w) range for bitwise, shift, and unsigned AIR-L operations. */
function xaireUwrap(n, w) {
  if ((w === 64n)) {
    return al_mod(n, xaireU64Mod());
  } else {
    return al_mod(n, xairePow2(w));
  }
}

/** Splits 64-bit values into 32-bit halves so bitwise AND/OR/XOR stay within 61-bit host fixnums. */
function xaireU64Binop(a, b, kind) {
  const ua = xaireUwrap(a, 64n);
  const ub = xaireUwrap(b, 64n);
  const m = xaireU32Mod();
  const alo = al_mod(ua, m);
  const ahi = al_div(ua, m);
  const blo = al_mod(ub, m);
  const bhi = al_div(ub, m);
  const rlo = (() => {
    switch (kind) {
      case 0n:
      {
        return (alo & blo);
      }
      case 1n:
      {
        return (alo | blo);
      }
      default:
      {
        return (alo ^ blo);
      }
    }
  })();
  const rhi = (() => {
    switch (kind) {
      case 0n:
      {
        return (ahi & bhi);
      }
      case 1n:
      {
        return (ahi | bhi);
      }
      default:
      {
        return (ahi ^ bhi);
      }
    }
  })();
  return ((rhi * m) + rlo);
}

/** Exact 64-bit unsigned bitwise AND implemented via 32-bit fixnum half-words. */
function xaireU64And(a, b) {
  return xaireU64Binop(a, b, 0n);
}

/** Exact 64-bit unsigned bitwise OR implemented via 32-bit fixnum half-words. */
function xaireU64Or(a, b) {
  return xaireU64Binop(a, b, 1n);
}

/** Exact 64-bit unsigned bitwise XOR implemented via 32-bit fixnum half-words. */
function xaireU64Xor(a, b) {
  return xaireU64Binop(a, b, 2n);
}

/** Computes width-masked bitwise complement by subtracting from 2^w - 1. */
function xaireU64Not(a, w) {
  const u = xaireUwrap(a, w);
  const m = ((w === 64n) ? xaireU64Mod() : xairePow2(w));
  return ((m - 1n) - u);
}

/** Tail-recursive bit-counting loop over an unsigned integer for l.popcnt. */
function xairePopcntLoop(u, acc) {
  if ((u <= 0n)) {
    return acc;
  } else {
    return xairePopcntLoop(al_div(u, 2n), (acc + al_mod(u, 2n)));
  }
}

/** Counts set bits in a width-masked integer for the AIR-L l.popcnt instruction. */
function xairePopcnt(a, w) {
  return xairePopcntLoop(xaireUwrap(a, w), 0n);
}

/** Tail-recursive bit-length counter used by l.clz and dyadic float normalization. */
function xaireBitlenLoop(u, acc) {
  if ((u <= 0n)) {
    return acc;
  } else {
    return xaireBitlenLoop(al_div(u, 2n), (acc + 1n));
  }
}

/** Counts leading zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.clz. */
function xaireClz64(a) {
  const u = xaireUwrap(a, 64n);
  if ((u === 0n)) {
    return 64n;
  } else {
    return (64n - xaireBitlenLoop(u, 0n));
  }
}

/** Tail-recursive trailing-zero counter that halts at the lowest set bit. */
function xaireCtzLoop(u, acc) {
  if (((u <= 0n) || (al_mod(u, 2n) === 1n))) {
    return acc;
  } else {
    return xaireCtzLoop(al_div(u, 2n), (acc + 1n));
  }
}

/** Counts trailing zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.ctz. */
function xaireCtz64(a) {
  const u = xaireUwrap(a, 64n);
  if ((u === 0n)) {
    return 64n;
  } else {
    return xaireCtzLoop(u, 0n);
  }
}

/** Tail-recursive byte-reversal loop shifting one octet per step for l.bswap. */
function xaireBswapLoop(u, nbytes, acc) {
  if ((nbytes <= 0n)) {
    return acc;
  } else {
    return xaireBswapLoop(al_div(u, 256n), (nbytes - 1n), ((acc * 256n) + al_mod(u, 256n)));
  }
}

/** Reverses byte order of a w-bit integer and re-wraps as signed for AIR-L l.bswap. */
function xaireBswap(a, w) {
  const nb = al_div(w, 8n);
  return xaireIntWrap(xaireBswapLoop(xaireUwrap(a, w), nb, 0n), w);
}

/** Performs 32-bit right rotation modulo 32, wrapping signed only when the destination width is i32. */
function xaireRotr32(a, k, w) {
  const u = xaireUwrap(a, 32n);
  const r = al_mod(k, 32n);
  const res = (
    (r === 0n)
      ? u
      : (() => {
        const p = xairePow2(r);
        const p2 = xairePow2((32n - r));
        const lo = al_mod(u, p);
        const hi = al_div(u, p);
        return ((lo * p2) + hi);
      })()
  );
  if ((w === 32n)) {
    return xaireIntWrap(res, 32n);
  } else {
    return res;
  }
}

/** Truncated-toward-zero integer division matching x86-64 IDIV/AIR-L l.sdiv semantics. */
function xaireTruncDiv(a, b) {
  const neg = al_bool((!(al_equal(al_bool((a < 0n)), al_bool((b < 0n))))));
  const aa = ((a < 0n) ? (0n - a) : a);
  const bb = ((b < 0n) ? (0n - b) : b);
  const q = al_div(aa, bb);
  if (al_truthy(neg)) {
    return (0n - q);
  } else {
    return q;
  }
}

/** Truncated-toward-zero integer remainder whose sign matches the dividend for AIR-L l.srem. */
function xaireTruncRem(a, b) {
  return (a - (xaireTruncDiv(a, b) * b));
}

/** Tail-recursive counter for computing proper-list length without host stack growth. */
/** @template A @param {readonly A[]} xs @param {bigint} n @returns {bigint} */
function xaireListLenLoop(xs, n) {
  if ((xs === null)) {
    return n;
  } else {
    return xaireListLenLoop(tail(xs), al_wrap((n + 1n)));
  }
}

/** Computes the length of a proper list in O(n) tail-recursively. */
/** @template A @param {readonly A[]} xs @returns {bigint} */
function xaireListLen(xs) {
  return xaireListLenLoop(xs, 0n);
}

/** Verifies that a host value is a nil-terminated proper list (rejecting dotted pairs). */
/** @param {unknown} xs @returns {boolean} */
function xaireProperListP(xs) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xaireProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Tail-recursively reverses a prefix list onto a tail list. */
/** @template A @param {readonly A[]} rxs @param {readonly A[]} tail_2 @returns {readonly A[]} */
function xaireRevAppend(rxs, tail_2) {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xaireRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Tail-recursive list concatenation built on reverse and xaire-rev-append. */
/** @template A @param {readonly A[]} xs @param {readonly A[]} ys @returns {readonly A[]} */
function xaireAppend(xs, ys) {
  return xaireRevAppend(reverse(xs), ys);
}

/** Tail-recursive loop rebuilding a list with one indexed element replaced. */
/** @template A @param {readonly A[]} xs @param {bigint} idx @param {A} v @param {bigint} i @param {readonly A[]} acc @returns {readonly A[]} */
function xaireListSetLoop(xs, idx, v, i, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaireListSetLoop(tail(xs), idx, v, (i + 1n), cons(((i === idx) ? v : head(xs)), acc));
  }
}

/** Functional indexed update for struct field lists without mutating host state. */
/** @template A @param {readonly A[]} xs @param {bigint} idx @param {A} v @returns {readonly A[]} */
function xaireListSet(xs, idx, v) {
  return xaireListSetLoop(xs, idx, v, 0n, null);
}

/** Tail-recursively checks whether every element of a list satisfies an effect-polymorphic unary predicate. */
/** @template A @param {((a0: A) => boolean)} pred @param {readonly A[]} xs @caps !e @returns {boolean} */
function xaireListEvery(pred, xs) {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xaireListEvery(pred, tail(xs));
  } else {
    return null;
  }
}

/** Tail-recursively maps an effect-polymorphic unary function over a list, preserving element order. */
/** @template A, B @param {((a0: A) => B)} f @param {readonly A[]} xs @param {readonly B[]} acc @caps !e @returns {readonly B[]} */
function xaireListMapLoop(f, xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaireListMapLoop(f, tail(xs), cons(f(head(xs)), acc));
  }
}

/** Tail-recursive loop interspersing single spaces between string fragments. */
/** @param {XaaeStrList} xs @param {XaaeStrList} acc @returns {string} */
function xaireJoinSpLoop(xs, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const nxt = tail(xs);
    if ((nxt === null)) {
      return bytesConcat(reverse(cons(head(xs), acc)));
    } else {
      return xaireJoinSpLoop(nxt, cons(" ", cons(head(xs), acc)));
    }
  }
}

/** Joins a list of formatted strings with spaces for multi-value and trap output. */
/** @param {XaaeStrList} xs @returns {string} */
function xaireJoinSp(xs) {
  if ((xs === null)) {
    return "";
  } else {
    return xaireJoinSpLoop(xs, null);
  }
}

/** Decodes an ASCII hex digit code point to 0..15, returning -1 on invalid characters. */
/** @param {bigint} cc @returns {bigint} */
function xaireHexVal(cc) {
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

/** Tail-recursive hex accumulator returning nil if any character is non-hexadecimal. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {unknown} acc */
function xaireParseHexLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const d = xaireHexVal(al_at(s, i));
    if ((d < 0n)) {
      return null;
    } else {
      return xaireParseHexLoop(s, al_wrap((i + 1n)), n, ((acc * 16n) + d));
    }
  }
}

/** Parses an unsigned hexadecimal string for #x... IEEE-754 bit-pattern float literals. */
/** @param {string} s */
function xaireParseHex(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    return xaireParseHexLoop(s, 0n, n, 0n);
  }
}

/** Checks that every character in a string slice is an ASCII decimal digit. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xaireAllDigitsP(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const cc = al_at(s, i);
    if (((cc >= 48n) && (cc <= 57n))) {
      return xaireAllDigitsP(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Safely parses an optional-sign decimal integer string (e.g., --fuel), returning nil on invalid text. */
/** @param {string} s */
function xaireParseIntStr(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if (((n > 1n) && (al_at(s, 0n) === 45n) && al_truthy(xaireAllDigitsP(s, 1n, n)))) {
    return al_int(s);
  } else if (al_truthy(xaireAllDigitsP(s, 0n, n))) {
    return al_int(s);
  } else {
    return null;
  }
}

/** Converts a nibble 0..15 to its lowercase ASCII hexadecimal single-byte string. */
/** @param {bigint} d @returns {string} */
function xaireHexDigitCh(d) {
  if ((d < 10n)) {
    return bytesByte(al_wrap((48n + d)));
  } else {
    return bytesByte(al_wrap((87n + d)));
  }
}

/** Tail-recursive unsigned integer to lowercase hex digit accumulator. */
/** @param {unknown} u @param {XaaeStrList} acc @returns {string} */
function xaireToHexLoop(u, acc) {
  if ((u === 0n)) {
    if ((acc === null)) {
      return "0";
    } else {
      return bytesConcat(acc);
    }
  } else {
    return xaireToHexLoop(al_div(u, 16n), cons(xaireHexDigitCh(al_mod(u, 16n)), acc));
  }
}

/** Formats a 64-bit unsigned address or value in lowercase hexadecimal for diagnostics and ptr printing. */
/** @param {unknown} u @returns {string} */
function xaireToHex(u) {
  return xaireToHexLoop(xaireUwrap(u, 64n), null);
}

/** Normalizes an AIR symbol or string token to a non-empty identifier string (lowercasing strings). */
/** @param {unknown} x @returns {(string | null)} */
function xaireIdentStr(x) {
  if (symbolp(x)) {
    const s = symbolToString(x);
    if ((al_len(s) > 0n)) {
      return s;
    } else {
      return null;
    }
  } else if (stringp(x)) {
    if ((al_len(x) > 0n)) {
      return stringDowncase(x);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extracts a valid AIR SSA variable or parameter identifier, rejecting the reserved boolean symbol t. */
/** @param {unknown} x @returns {(string | null)} */
function xaireValIdentStr(x) {
  const s = xaireIdentStr(x);
  if (((s === null) || al_equal(s, "t"))) {
    return null;
  } else {
    return s;
  }
}

/** Converts a host list to a host vector, handling the empty-list case cleanly. */
/** @template A @param {readonly A[]} xs @returns {readonly A[]} */
function xaireListToVec(xs) {
  if ((xs === null)) {
    return [];
  } else {
    return vec(...xs);
  }
}

/** Tail-recursive reverse-index traversal converting a host vector into a list. */
/** @template A @param {readonly A[]} v @param {bigint} i @param {readonly A[]} acc @returns {readonly A[]} */
function xaireVecToListLoop(v, i, acc) {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaireVecToListLoop(v, al_wrap((i - 1n)), cons(al_vec_ref(v, i), acc));
  }
}

/** Materializes a host vector's elements as a list for uniform traversal and formatting. */
/** @template A @param {readonly A[]} v @returns {readonly A[]} */
function xaireVecToList(v) {
  return xaireVecToListLoop(v, al_wrap((al_len(v) - 1n)), null);
}

/** Constant f64 value 2^64 used to accelerate large-exponent ldexp scaling. */
/** @returns {number} */
function xaireF64Two64() {
  return (f64(4294967296n) * f64(4294967296n));
}

/** Constructs IEEE-754 negative zero (-0.0) to preserve signed-zero rounding rules. */
/** @returns {number} */
function xaireF64NegZero() {
  return (f64(0n) * f64(-1n));
}

/** Constructs a canonical IEEE-754 quiet NaN via 0.0 / 0.0. */
/** @returns {number} */
function xaireF64Nan() {
  return (f64(0n) / f64(0n));
}

/** Constructs IEEE-754 positive infinity (+inf). */
/** @returns {number} */
function xaireF64Inf() {
  return f64("inf");
}

/** Constructs IEEE-754 negative infinity (-inf). */
/** @returns {number} */
function xaireF64Ninf() {
  return f64("-inf");
}

/** Tests IEEE-754 NaN via reflexivity failure (x != x). */
/** @param {number} x @returns {boolean} */
function xaireF64NanP(x) {
  return al_bool((!(x === x)));
}

/** Distinguishes -0.0 from +0.0 using the sign of 1.0 / x. */
/** @param {number} x @returns {boolean} */
function xaireF64NegZeroP(x) {
  return (al_bool((x === f64(0n))) && al_bool(((f64(1n) / x) < f64(0n))));
}

/** Tail-recursive power-of-two scaling (x * 2^k) in 64-bit and 1-bit steps without libm. */
/** @param {number} x @param {bigint} k @returns {number} */
function xaireF64Ldexp(x, k) {
  if ((k === 0n)) {
    return x;
  } else if ((k >= 64n)) {
    return xaireF64Ldexp((x * xaireF64Two64()), (k - 64n));
  } else if ((k >= 1n)) {
    return xaireF64Ldexp((x * f64(2n)), (k - 1n));
  } else if ((k <= -64n)) {
    return xaireF64Ldexp((x / xaireF64Two64()), (k + 64n));
  } else {
    return xaireF64Ldexp((x / f64(2n)), (k + 1n));
  }
}

/**
 * Decodes a raw 64-bit IEEE-754 bit pattern (wrapped to [0, 2^64 - 1]) into the f64 with exactly those bits, NaN
 * payloads included, as AIR-L `l.bitcast` does on hardware.
 */
/** @param {unknown} u64 @returns {number} */
function xaireBitsToF64(u64) {
  return bitsToF64(xaireUwrap(u64, 64n));
}

/**
 * Returns its argument with no static type, so the bit pattern below stays untyped like the field arithmetic its
 * callers do on it (each extracts fixnum-sized fields from the 64-bit word).
 */
// local
function xaireUntyped(v) {
  return v;
}

/** Encodes an f64 into its exact unsigned 64-bit IEEE-754 bit pattern (signed zeros and NaN payloads included). */
/** @param {number} x */
function xaireF64ToBits(x) {
  return xaireUntyped(f64ToBits(x));
}

/** Decodes a 32-bit IEEE-754 binary32 bit pattern into an exact f64 representation. */
/** @param {unknown} u32 @returns {number} */
function xaireBits32ToF64(u32) {
  const u = xaireUwrap(u32, 32n);
  const p31 = 2147483648n;
  const p23 = 8388608n;
  const sign = al_div(u, p31);
  const rem1 = al_mod(u, p31);
  const exp = al_div(rem1, p23);
  const frac = al_mod(rem1, p23);
  const mag = ((exp === 255n) ? xaireF64Inf() : ((exp === 0n) ? ((frac === 0n) ? f64(0n) : xaireF64Ldexp(f64(frac), -149n)) : xaireF64Ldexp(f64((p23 + frac)), (exp - 150n))));
  if ((exp === 255n)) {
    return xaireBitsToF64(((sign * 9223372036854775808n) + 9218868437227405312n + (frac * 536870912n)));
  } else if ((sign === 1n)) {
    return (mag * f64(-1n));
  } else {
    return mag;
  }
}

/** Rounds an f64 to IEEE-754 binary32 bits using exact round-to-nearest-even across normal and subnormal ranges. */
/** @param {number} x @returns {bigint} */
function xaireF64ToBits32(x) {
  if (al_truthy(xaireF64NanP(x))) {
    const u = xaireF64ToBits(x);
    const sign = al_div(u, 9223372036854775808n);
    const payload = al_div(al_mod(u, 4503599627370496n), 536870912n);
    return ((sign * 2147483648n) + 2139095040n + ((payload === 0n) ? 4194304n : payload));
  } else if ((x === xaireF64Inf())) {
    return 2139095040n;
  } else if ((x === xaireF64Ninf())) {
    return 4286578688n;
  } else if ((x === f64(0n))) {
    if (al_truthy(xaireF64NegZeroP(x))) {
      return 2147483648n;
    } else {
      return 0n;
    }
  } else {
    const u64 = xaireF64ToBits(x);
    const p52 = 4503599627370496n;
    const sign = al_div(u64, xaireI64Half());
    const rem1 = al_mod(u64, xaireI64Half());
    const exp64 = al_div(rem1, p52);
    const frac64 = al_mod(rem1, p52);
    const mant53 = (p52 + frac64);
    const e64 = (exp64 - 1075n);
    const sb32 = (sign * 2147483648n);
    if ((e64 <= -203n)) {
      return sb32;
    } else {
      const shift = (-126n - (e64 + 52n));
      const totalR = ((shift > 0n) ? (29n + shift) : 29n);
      const den = xairePow2(totalR);
      const q = al_div(mant53, den);
      const rem = al_mod(mant53, den);
      const half = al_div(den, 2n);
      const up = (al_bool((rem > half)) || (al_bool((rem === half)) && al_bool((al_mod(q, 2n) === 1n))));
      const q1 = (al_truthy(up) ? (q + 1n) : q);
      if ((shift > 0n)) {
        if ((q1 >= 8388608n)) {
          return (sb32 + 8388608n);
        } else {
          return (sb32 + q1);
        }
      } else {
        const exp32 = ((exp64 - 896n) + ((q1 >= 16777216n) ? 1n : 0n));
        const q2 = ((q1 >= 16777216n) ? al_div(q1, 2n) : q1);
        if ((exp32 >= 255n)) {
          return (sb32 + 2139095040n);
        } else {
          return (sb32 + ((exp32 * 8388608n) + (q2 - 8388608n)));
        }
      }
    }
  }
}

/** Normalize the nonzero binary16 subnormal significand before rebiasing it to binary32. */
// local
/** @param {bigint} frac @param {bigint} exp @returns {bigint} */
function xaireF16Subnormal(frac, exp) {
  if ((frac < 1024n)) {
    return xaireF16Subnormal(al_wrap((frac << 1n)), al_wrap((exp - 1n)));
  } else {
    return (al_wrap((exp << 23n)) | al_wrap(((frac & 1023n) << 13n)));
  }
}

/** Widen raw binary16 bits to binary32, preserving NaN sign/payload and setting the quiet bit. */
/** @param {bigint} bits @returns {bigint} */
function xaireF16WidenBits(bits) {
  const sign = al_wrap(((bits & 32768n) << 16n));
  const exp = ((bits >> 10n) & 31n);
  const frac = (bits & 1023n);
  const mant = al_wrap((frac << 13n));
  return (sign | ((exp === 0n) ? ((frac === 0n) ? 0n : xaireF16Subnormal(frac, 113n)) : ((exp === 31n) ? (2139095040n | ((frac === 0n) ? 0n : (mant | 4194304n))) : (al_wrap((al_wrap((exp + 112n)) << 23n)) | mant))));
}

/** Drop low significand bits without using the host floating-point rounding mode. */
// local
/** @param {bigint} mant @param {bigint} shift @returns {bigint} */
function xaireF16Rne(mant, shift) {
  const q = (mant >> (shift & 63n));
  const den = al_wrap((1n << (shift & 63n)));
  const r = (mant & al_wrap((den - 1n)));
  const half = (den >> 1n);
  if (((r > half) || ((r === half) && ((q & 1n) === 1n)))) {
    return al_wrap((q + 1n));
  } else {
    return q;
  }
}

/** Narrow raw binary32 to binary16 with one RNE step and a positive canonical NaN. */
/** @param {bigint} bits @returns {bigint} */
function xaireF16NarrowBits(bits) {
  const sign = ((bits >> 16n) & 32768n);
  const exp = ((bits >> 23n) & 255n);
  const frac = (bits & 8388607n);
  if (((exp === 255n) && (!(frac === 0n)))) {
    return 32256n;
  } else {
    return (sign | ((exp >= 143n) ? 31744n : ((exp >= 113n) ? al_wrap((al_wrap((al_wrap((exp - 112n)) << 10n)) + xaireF16Rne(frac, 13n))) : ((exp >= 102n) ? xaireF16Rne((frac | 8388608n), al_wrap((126n - exp))) : 0n))));
  }
}

/** Rounds an f64 value to single-precision binary32 semantics via binary32 bit round-trip. */
/** @param {number} x @returns {number} */
function xaireRoundF32(x) {
  return xaireBits32ToF64(xaireF64ToBits32(x));
}

/** Implements AIR-L l.cvt.i64.f64 truncating toward zero and returning INT64_MIN on NaN, inf, or |x| >= 2^63. */
/** @param {number} x */
function xaireCvtF64ToI64(x) {
  const u = xaireF64ToBits(x);
  const p52 = 4503599627370496n;
  const sign = al_div(u, xaireI64Half());
  const rem1 = al_mod(u, xaireI64Half());
  const exp = al_div(rem1, p52);
  const frac = al_mod(rem1, p52);
  if ((exp === 2047n)) {
    return xaireI64Min();
  } else if ((exp < 1023n)) {
    return 0n;
  } else {
    const ub = (exp - 1023n);
    if ((ub >= 63n)) {
      return xaireI64Min();
    } else {
      const m = (p52 + frac);
      const mag = ((ub >= 52n) ? (m * xairePow2((ub - 52n))) : al_div(m, xairePow2((52n - ub))));
      if ((sign === 1n)) {
        return (0n - mag);
      } else {
        return mag;
      }
    }
  }
}

/** Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) to binary64 round-to-nearest-even. */
/** @param {unknown} mag @param {bigint} exp @param {bigint} sign @returns {number} */
function xaireRoundDyadicF64(mag, exp, sign) {
  if ((mag === 0n)) {
    if ((sign === 1n)) {
      return xaireF64NegZero();
    } else {
      return f64(0n);
    }
  } else {
    const bl = xaireBitlenLoop(mag, 0n);
    const sh = (bl - 53n);
    const eTop = (exp + (bl - 1n));
    if ((eTop > 1023n)) {
      if ((sign === 1n)) {
        return xaireF64Ninf();
      } else {
        return xaireF64Inf();
      }
    } else if ((eTop < -1075n)) {
      if ((sign === 1n)) {
        return xaireF64NegZero();
      } else {
        return f64(0n);
      }
    } else {
      const sh1 = ((eTop < -1022n) ? (-1074n - exp) : sh);
      const mant = (
        (sh1 <= 0n)
          ? (mag * xairePow2((0n - sh1)))
          : (() => {
            const d = xairePow2(sh1);
            const q = al_div(mag, d);
            const rem = al_mod(mag, d);
            const half = al_div(d, 2n);
            const up = (al_bool((rem > half)) || (al_bool((rem === half)) && al_bool((al_mod(q, 2n) === 1n))));
            if (al_truthy(up)) {
              return (q + 1n);
            } else {
              return q;
            }
          })()
      );
      const exp1 = (exp + sh1);
      const p52 = 4503599627370496n;
      const p53 = 9007199254740992n;
      const normMant = ((mant >= p53) ? al_div(mant, 2n) : mant);
      const normExp = ((mant >= p53) ? (exp1 + 1n) : exp1);
      const topE = (normExp + 52n);
      if ((topE > 1023n)) {
        if ((sign === 1n)) {
          return xaireF64Ninf();
        } else {
          return xaireF64Inf();
        }
      } else if ((normMant < p52)) {
        return xaireBitsToF64(((sign * xaireI64Half()) + normMant));
      } else {
        const biased = (topE + 1023n);
        return xaireBitsToF64(((sign * xaireI64Half()) + ((biased * p52) + (normMant - p52))));
      }
    }
  }
}

/** Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) directly to binary32 without double rounding. */
/** @param {unknown} mag @param {bigint} exp @param {bigint} sign @returns {number} */
function xaireRoundDyadicF32(mag, exp, sign) {
  if ((mag === 0n)) {
    if ((sign === 1n)) {
      return xaireF64NegZero();
    } else {
      return f64(0n);
    }
  } else {
    const bl = xaireBitlenLoop(mag, 0n);
    const sh = (bl - 24n);
    const eTop = (exp + (bl - 1n));
    if ((eTop > 127n)) {
      if ((sign === 1n)) {
        return xaireF64Ninf();
      } else {
        return xaireF64Inf();
      }
    } else if ((eTop < -150n)) {
      if ((sign === 1n)) {
        return xaireF64NegZero();
      } else {
        return f64(0n);
      }
    } else {
      const sh1 = ((eTop < -126n) ? (-149n - exp) : sh);
      const mant = (
        (sh1 <= 0n)
          ? (mag * xairePow2((0n - sh1)))
          : (() => {
            const d = xairePow2(sh1);
            const q = al_div(mag, d);
            const rem = al_mod(mag, d);
            const half = al_div(d, 2n);
            const up = (al_bool((rem > half)) || (al_bool((rem === half)) && al_bool((al_mod(q, 2n) === 1n))));
            if (al_truthy(up)) {
              return (q + 1n);
            } else {
              return q;
            }
          })()
      );
      const exp1 = (exp + sh1);
      const p23 = 8388608n;
      const p24 = 16777216n;
      const normMant = ((mant >= p24) ? al_div(mant, 2n) : mant);
      const normExp = ((mant >= p24) ? (exp1 + 1n) : exp1);
      const topE = (normExp + 23n);
      if ((topE > 127n)) {
        if ((sign === 1n)) {
          return xaireF64Ninf();
        } else {
          return xaireF64Inf();
        }
      } else if ((normMant < p23)) {
        return xaireBits32ToF64(((sign * 2147483648n) + normMant));
      } else {
        const biased = (topE + 127n);
        return xaireBits32ToF64(((sign * 2147483648n) + ((biased * p23) + (normMant - p23))));
      }
    }
  }
}

/** Unpacks a finite f64 into exact integer components (list sign significand exponent) for software FMA. */
/** @param {number} x @returns {XaaeIntList} */
function xaireF64UnpackFin(x) {
  const u = xaireF64ToBits(x);
  const p52 = 4503599627370496n;
  const sign = al_div(u, xaireI64Half());
  const rem1 = al_mod(u, xaireI64Half());
  const exp = al_div(rem1, p52);
  const frac = al_mod(rem1, p52);
  if (((exp === 0n) && (frac === 0n))) {
    return [sign, 0n, 0n];
  } else if ((exp === 0n)) {
    return [sign, frac, -1074n];
  } else {
    return [sign, (p52 + frac), (exp - 1075n)];
  }
}

/** Use the portable FMA NaN rather than relying on the host's invalid-operation sign and payload. */
// local
/** @returns {number} */
function xaireFmaNan() {
  return xaireBitsToF64(9221120237041090560n);
}

/** Computes single-rounding IEEE-754 fused multiply-add (a*b + c) for f64/f32 using exact BigInt arithmetic and sticky bits. */
/** @param {number} a @param {number} b @param {number} c @param {boolean} isF32 @returns {number} */
function xaireFmaCore(a, b, c, isF32) {
  if ((al_truthy(xaireF64NanP(a)) || al_truthy(xaireF64NanP(b)) || al_truthy(xaireF64NanP(c)))) {
    return xaireFmaNan();
  } else if (((a === xaireF64Inf()) ||
    (a === xaireF64Ninf()) ||
    (b === xaireF64Inf()) ||
    (b === xaireF64Ninf()))) {
    if (((a === f64(0n)) || (b === f64(0n)))) {
      return xaireFmaNan();
    } else {
      const p = (a * b);
      const pneg = al_bool((p < f64(0n)));
      if (((c === xaireF64Inf()) && al_truthy(pneg))) {
        return xaireFmaNan();
      } else if (((c === xaireF64Ninf()) && (!al_truthy(pneg)))) {
        return xaireFmaNan();
      } else {
        return p;
      }
    }
  } else if (((c === xaireF64Inf()) || (c === xaireF64Ninf()))) {
    return c;
  } else {
    const ua = xaireF64UnpackFin(a);
    const ub = xaireF64UnpackFin(b);
    const uc = xaireF64UnpackFin(c);
    const sa = nth(0n, ua);
    const ma = nth(1n, ua);
    const ea = nth(2n, ua);
    const sb = nth(0n, ub);
    const mb = nth(1n, ub);
    const eb = nth(2n, ub);
    const sc = nth(0n, uc);
    const mc = nth(1n, uc);
    const ec = nth(2n, uc);
    const psign = ((sa === sb) ? 0n : 1n);
    const pmag = (ma * mb);
    const pexp = (ea + eb);
    if (((pmag === 0n) && (mc === 0n))) {
      if (((psign === 1n) && (sc === 1n))) {
        return xaireF64NegZero();
      } else {
        return f64(0n);
      }
    } else if ((pmag === 0n)) {
      if (al_truthy(isF32)) {
        return xaireRoundF32(c);
      } else {
        return c;
      }
    } else if ((mc === 0n)) {
      if (al_truthy(isF32)) {
        return xaireRoundDyadicF32(pmag, pexp, psign);
      } else {
        return xaireRoundDyadicF64(pmag, pexp, psign);
      }
    } else {
      const pSigned = ((psign === 1n) ? (0n - pmag) : pmag);
      const cSigned = ((sc === 1n) ? (0n - mc) : mc);
      const diff = (pexp - ec);
      if ((diff > 120n)) {
        const sh = (diff - 120n);
        const d = xairePow2(sh);
        const cHi = xaireTruncDiv(cSigned, d);
        const cStk = ((al_mod(cSigned, d) === 0n) ? 0n : ((cSigned < 0n) ? -1n : 1n));
        const pSc = (pSigned * xairePow2(120n));
        const tot = (pSc + (cHi + cStk));
        const tsign = ((tot < 0n) ? 1n : 0n);
        const tmag = ((tot < 0n) ? (0n - tot) : tot);
        if ((tot === 0n)) {
          return f64(0n);
        } else if (al_truthy(isF32)) {
          return xaireRoundDyadicF32(tmag, (pexp - 120n), tsign);
        } else {
          return xaireRoundDyadicF64(tmag, (pexp - 120n), tsign);
        }
      } else if ((diff < -120n)) {
        const sh = (-120n - diff);
        const d = xairePow2(sh);
        const pHi = xaireTruncDiv(pSigned, d);
        const pStk = ((al_mod(pSigned, d) === 0n) ? 0n : ((pSigned < 0n) ? -1n : 1n));
        const cSc = (cSigned * xairePow2(120n));
        const tot = (cSc + (pHi + pStk));
        const tsign = ((tot < 0n) ? 1n : 0n);
        const tmag = ((tot < 0n) ? (0n - tot) : tot);
        if ((tot === 0n)) {
          return f64(0n);
        } else if (al_truthy(isF32)) {
          return xaireRoundDyadicF32(tmag, (ec - 120n), tsign);
        } else {
          return xaireRoundDyadicF64(tmag, (ec - 120n), tsign);
        }
      } else {
        const baseE = ((pexp < ec) ? pexp : ec);
        const pSc = (pSigned * xairePow2((pexp - baseE)));
        const cSc = (cSigned * xairePow2((ec - baseE)));
        const tot = (pSc + cSc);
        if ((tot === 0n)) {
          return f64(0n);
        } else {
          const tsign = ((tot < 0n) ? 1n : 0n);
          const tmag = ((tot < 0n) ? (0n - tot) : tot);
          if (al_truthy(isF32)) {
            return xaireRoundDyadicF32(tmag, baseE, tsign);
          } else {
            return xaireRoundDyadicF64(tmag, baseE, tsign);
          }
        }
      }
    }
  }
}

/** Double-precision single-rounding FMA wrapper for AIR-L l.fma and SIMD f64 v.fma. */
/** @param {number} a @param {number} b @param {number} c @returns {number} */
function xaireF64Fma(a, b, c) {
  return xaireFmaCore(a, b, c, null);
}

/** Single-precision single-rounding FMA wrapper avoiding double rounding via direct binary32 rounding. */
/** @param {number} a @param {number} b @param {number} c @returns {number} */
function xaireF32Fma(a, b, c) {
  return xaireFmaCore(a, b, c, true);
}

/** Flip the IEEE-754 sign bit of `x` without rounding (exact for signed zeros, subnormals, Infs, and NaNs). */
/** @param {number} x @returns {number} */
function xaireF64NegBits(x) {
  const u = xaireF64ToBits(x);
  const h = xaireI64Half();
  return xaireBitsToF64(((u >= h) ? (u - h) : (u + h)));
}

/** Evaluates ordered and unordered IEEE-754 floating-point comparison predicates for AIR-L l.fcmp. */
/** @param {string} pred @param {number} a @param {number} b @returns {boolean} */
function xaireFcmp(pred, a, b) {
  const ord = (al_bool((a === a)) && al_bool((b === b)));
  if ((al_equal(pred, "eq") || al_equal(pred, "oeq") || al_equal(pred, "=="))) {
    return (al_truthy(ord) ? al_bool((a === b)) : null);
  } else if ((al_equal(pred, "ne") || al_equal(pred, "une") || al_equal(pred, "!="))) {
    return (al_bool((!al_truthy(ord))) || al_bool((!(a === b))));
  } else if (al_equal(pred, "one")) {
    return (al_truthy(ord) ? al_bool((!(a === b))) : null);
  } else if (al_equal(pred, "ueq")) {
    return (al_bool((!al_truthy(ord))) || al_bool((a === b)));
  } else if ((al_equal(pred, "lt") || al_equal(pred, "olt") || al_equal(pred, "<"))) {
    return (al_truthy(ord) ? al_bool((a < b)) : null);
  } else if ((al_equal(pred, "le") || al_equal(pred, "ole") || al_equal(pred, "<="))) {
    return (al_truthy(ord) ? (al_bool((a < b)) || al_bool((a === b))) : null);
  } else if ((al_equal(pred, "gt") || al_equal(pred, "ogt") || al_equal(pred, ">"))) {
    return (al_truthy(ord) ? al_bool((a > b)) : null);
  } else if ((al_equal(pred, "ge") || al_equal(pred, "oge") || al_equal(pred, ">="))) {
    return (al_truthy(ord) ? (al_bool((a > b)) || al_bool((a === b))) : null);
  } else if (al_equal(pred, "ult")) {
    return (al_bool((!al_truthy(ord))) || al_bool((a < b)));
  } else if (al_equal(pred, "ule")) {
    return (al_bool((!al_truthy(ord))) || (al_bool((a < b)) || al_bool((a === b))));
  } else if (al_equal(pred, "ugt")) {
    return (al_bool((!al_truthy(ord))) || al_bool((a > b)));
  } else if (al_equal(pred, "uge")) {
    return (al_bool((!al_truthy(ord))) || (al_bool((a > b)) || al_bool((a === b))));
  } else if (al_equal(pred, "ord")) {
    return ord;
  } else if (al_equal(pred, "uno")) {
    return al_bool((!al_truthy(ord)));
  } else {
    return (al_truthy(ord) ? al_bool((a === b)) : null);
  }
}

/** Wraps a signed 64-bit wrapped integer as a tagged AIR-L raw i64 runtime value. */
function xaireMkI64(n) {
  return [sym("xaire-i64"), xaireI64Wrap(n)];
}

/** Wraps an integer masked to the signed bit width of an AIR integer type as a raw i64 value. */
function xaireMkIntTyped(n, ty) {
  return [sym("xaire-i64"), xaireIntWrap(n, xaireTypeBits(ty))];
}

/** Wraps an unboxed host f64 as a tagged AIR-L raw float value. */
function xaireMkF64(x) {
  return [sym("xaire-f64"), x];
}

/** Wraps an unsigned 64-bit address as a tagged AIR-L raw pointer value. */
function xaireMkPtr(addr) {
  return [sym("xaire-ptr"), xaireUwrap(addr, 64n)];
}

/** Wraps a boolean condition as a tagged AIR b1 value using pre-allocated singleton pairs. */
function xaireMkB1(b) {
  if ((b === null)) {
    return [sym("xaire-b1"), null];
  } else {
    return [sym("xaire-b1"), true];
  }
}

/** Constructs a tagged SIMD vector value pairing its element type name with a list of raw lane values. */
function xaireMkVec(ety, elems) {
  return [sym("xaire-vec"), ety, elems];
}

/** Constructs a tagged AIR-L heap reference pairing a 64-bit aligned base address with a 3-bit Alien value tag. */
function xaireMkHref(addr, tag) {
  return [sym("xaire-href"), xaireUwrap(addr, 64n), tag];
}

/** Constructs a tagged AIR-H closure value holding the target function name and captured environment list. */
function xaireMkClo(fnName, caps) {
  return [sym("xaire-clo"), fnName, caps];
}

/** Constructs a tagged AIR-H struct value pairing its kind name with an ordered field list. */
function xaireMkStruct(kind, fields) {
  return [sym("xaire-struct"), kind, fields];
}

/** Wraps an arena-allocated value with its generation id so use-after-free can be detected after arena exit. */
function xaireMkAobj(gen, payload) {
  return [sym("xaire-aobj"), gen, payload];
}

/** Checks whether a runtime value is an internal tagged record with a specific symbol head. */
/** @param {unknown} v @param {string} tag @returns {boolean} */
function xaireTagHeadP(v, tag) {
  return (pairp(v) && al_eq(head(v), tag));
}

/** Recognizes unboxed AIR-L raw values (i64, f64, ptr, b1, SIMD vec) distinct from boxed val objects. */
/** @param {unknown} v @returns {boolean} */
function xaireRawP(v) {
  return (
    pairp(v) &&
    (
      al_eq(head(v), sym("xaire-i64")) ||
      (
        al_eq(head(v), sym("xaire-f64")) ||
        (
          al_eq(head(v), sym("xaire-ptr")) ||
          (al_eq(head(v), sym("xaire-b1")) || al_eq(head(v), sym("xaire-vec")))
        )
      )
    )
  );
}

/** Wraps a closure thunk as an interpreter future value for `rt_b_future`/`rt_b_force`. */
function xaireMkFut(clo) {
  return [sym("xaire-fut"), clo];
}

/** Recognizes interpreter-internal boxed wrapper records that must not be treated as user cons pairs. */
/** @param {unknown} v @returns {boolean} */
function xaireSpecialValP(v) {
  return (
    pairp(v) &&
    (
      al_eq(head(v), sym("xaire-href")) ||
      (
        al_eq(head(v), sym("xaire-clo")) ||
        (
          al_eq(head(v), sym("xaire-fut")) ||
          (
            al_eq(head(v), sym("xaire-struct")) ||
            (al_eq(head(v), sym("xaire-aobj")) || al_eq(head(v), sym("xaire-hamt-fallback")))
          )
        )
      )
    )
  );
}

/** Extracts an integer from raw i64/ptr/b1 or boxed integer values for permissive AIR-L integer consumers. */
function xaireUnwrapInt(v) {
  if (al_truthy(xaireTagHeadP(v, sym("xaire-i64")))) {
    return nth(1n, v);
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-ptr")))) {
    return nth(1n, v);
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-b1")))) {
    if (al_truthy(nth(1n, v))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (numberp(v)) {
    return v;
  } else {
    return null;
  }
}

/** Extracts an integer only from raw i64 or boxed integer values, rejecting pointers and b1 booleans. */
function xaireUnwrapStrictInt(v) {
  if (al_truthy(xaireTagHeadP(v, sym("xaire-i64")))) {
    return nth(1n, v);
  } else if (numberp(v)) {
    return v;
  } else {
    return null;
  }
}

/** Extracts a host f64 from either a raw xaire-f64 wrapper or a boxed host f64. */
function xaireUnwrapF64(v) {
  if (al_truthy(xaireTagHeadP(v, sym("xaire-f64")))) {
    return nth(1n, v);
  } else if (f64p(v)) {
    return v;
  } else {
    return null;
  }
}

/** Interprets a b1, raw i64 (nonzero), or boxed val (non-nil) as a branch/select truth value. */
/** @param {unknown} v @returns {boolean} */
function xaireB1TrueP(v) {
  if (pairp(v)) {
    const h = head(v);
    if (al_eq(h, sym("xaire-b1"))) {
      return al_bool((!(head(tail(v)) === null)));
    } else if (al_eq(h, sym("xaire-i64"))) {
      return al_bool((!(head(tail(v)) === 0n)));
    } else {
      return true;
    }
  } else {
    return al_bool((!(v === null)));
  }
}

/** Dereference arena wrapper (checking dead_gens). Returns (values ok v-or-trap). */
/** @param {unknown} v @param {XaaeGenSet} deadGens @returns {[boolean, unknown]} */
function xaireDeref(v, deadGens) {
  if ((pairp(v) && al_eq(head(v), sym("xaire-aobj")))) {
    const gen = head(tail(v));
    const payload = head(tail(tail(v)));
    if (deadGens.has(gen)) {
      return [null, [sym("trap"), "arena-use-after-free", ("deref of dead arena generation " + al_str(gen))]];
    } else {
      return xaireDeref(payload, deadGens);
    }
  } else {
    return [true, v];
  }
}

/** Tags a newly allocated value with the innermost active arena generation, or leaves it bare outside arenas. */
/** @param {unknown} v @param {XaaeArenaStack} arenaStack */
function xaireWrapArena(v, arenaStack) {
  if ((arenaStack === null)) {
    return v;
  } else {
    return xaireMkAobj(head(head(arenaStack)), v);
  }
}

/**
 * Tail-recursive deep check ensuring no nested dead arena objects exist
 * Prepends a list of values onto the dead-arena traversal worklist.
 */
/** @template A @param {readonly A[]} xs @param {readonly A[]} wl @returns {readonly A[]} */
function xairePushAllWl(xs, wl) {
  if ((xs === null)) {
    return wl;
  } else {
    return xairePushAllWl(tail(xs), cons(head(xs), wl));
  }
}

/** Pushes all keys and values of a map onto the dead-arena traversal worklist. */
/** @template Kt, Vt @param {readonly Kt[]} ks @param {ReadonlyMap<Kt, Vt>} m @param {XaaeAnyList} wl @returns {XaaeAnyList} */
function xairePushMapWl(ks, m, wl) {
  if ((ks === null)) {
    return wl;
  } else {
    const k = head(ks);
    return xairePushMapWl(tail(ks), m, cons(k, cons((m.get(k) ?? null), wl)));
  }
}

/** Iteratively walks nested values and hrefs via an explicit worklist, trapping on any dead arena generation. */
/** @param {XaaeAnyList} wl @param {XaaeGenSet} deadGens @param {XaaeIntMap} agen @returns {[boolean, unknown]} */
function xaireCheckNoDeadWl(wl, deadGens, agen) {
  if ((wl === null)) {
    return [true, null];
  } else {
    const cur = head(wl);
    const rem = tail(wl);
    const [ok, dv] = xaireDeref(cur, deadGens);
    if ((ok === null)) {
      return [null, dv];
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-href")))) {
      const addr = nth(1n, dv);
      const g = (agen.get(addr) ?? null);
      if ((numberp(g) && deadGens.has(g))) {
        return [null, [sym("trap"), "arena-use-after-free", ("dead arena href 0x" + xaireToHex(addr))]];
      } else {
        return xaireCheckNoDeadWl(rem, deadGens, agen);
      }
    } else if (al_truthy(xaireRawP(dv))) {
      return xaireCheckNoDeadWl(rem, deadGens, agen);
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-clo")))) {
      return xaireCheckNoDeadWl(xairePushAllWl(nth(2n, dv), rem), deadGens, agen);
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-fut")))) {
      return xaireCheckNoDeadWl(cons(nth(1n, dv), rem), deadGens, agen);
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
      return xaireCheckNoDeadWl(xairePushAllWl(nth(2n, dv), rem), deadGens, agen);
    } else if (pairp(dv)) {
      return xaireCheckNoDeadWl(cons(head(dv), cons(tail(dv), rem)), deadGens, agen);
    } else if (vecp(dv)) {
      return xaireCheckNoDeadWl(xairePushAllWl(xaireVecToList(dv), rem), deadGens, agen);
    } else if (mapp(dv)) {
      return xaireCheckNoDeadWl(xairePushMapWl(mapKeys(dv), dv, rem), deadGens, agen);
    } else {
      return xaireCheckNoDeadWl(rem, deadGens, agen);
    }
  }
}

/**
 * Tail-recursive deep structural equality (checking dead-gens at every level; closures compared by eq)
 * Pushes element-wise pairs from two lists onto the deep structural-equality worklist.
 */
/** @template A, B @param {readonly A[]} xs @param {readonly B[]} ys @param {XaaePairList<A, B>} wl @returns {XaaePairList<A, B>} */
function xairePushZipWl(xs, ys, wl) {
  if (((xs === null) || (ys === null))) {
    return wl;
  } else {
    return xairePushZipWl(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), wl));
  }
}

/** Verifies matching map keys and pushes corresponding value pairs onto the deep equality worklist. */
/** @template Kt, Vt @param {readonly Kt[]} ks @param {ReadonlyMap<Kt, Vt>} m1 @param {ReadonlyMap<Kt, Vt>} m2 @param {XaaePairList<Vt, Vt>} wl @returns {[boolean, XaaePairList<Vt, Vt>]} */
function xairePushMapCmpWl(ks, m1, m2, wl) {
  if ((ks === null)) {
    return [true, wl];
  } else {
    const k = head(ks);
    if ((!m2.has(k))) {
      return [null, null];
    } else {
      return xairePushMapCmpWl(tail(ks), m1, m2, cons(cons((m1.get(k) ?? null), (m2.get(k) ?? null)), wl));
    }
  }
}

/** Accumulates 32-bit little-endian unsigned limbs of a tag-6 heap BigInt href from highest to lowest limb. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {bigint} i @param {unknown} acc */
function xaireHrefBigintMag(mem, addr, i, acc) {
  if ((i < 0n)) {
    return acc;
  } else {
    const limb = xaireReadBytesLeLoop(mem, (addr + 24n + (i * 4n)), 0n, 4n, 0n);
    return xaireHrefBigintMag(mem, addr, (i - 1n), ((acc * 4294967296n) + limb));
  }
}

/** Reconstructs the signed host integer value of a tag-6 heap BigInt href (header kind 48, sign at +8, nlimbs at +16, u32 limbs at +24). */
/** @param {unknown} addr @param {XaaeMemMap} mem */
function xaireHrefBigintVal(addr, mem) {
  const hk = xaireHrefHdrKind(addr, mem);
  const sign = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
  const nl = xaireUnwrapInt(xaireMemLoad(mem, (addr + 16n), "i64"));
  if ((numberp(hk) && (hk === 48n) && numberp(sign) && numberp(nl) && (nl >= 0n) && (nl <= 16384n))) {
    const mag = xaireHrefBigintMag(mem, addr, (nl - 1n), 0n);
    if ((sign < 0n)) {
      return (0n - mag);
    } else {
      return mag;
    }
  } else {
    return null;
  }
}

/** Reads raw f64 or i64 fields from a kind-120/152 heap struct href (starting at offset 16 up to totb) as host values. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {bigint} off @param {bigint} totb @param {boolean} isF64 @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireHrefRawStructFields(mem, addr, off, totb, isF64, acc) {
  if ((off >= totb)) {
    return reverse(acc);
  } else {
    const el = (
      al_truthy(isF64)
        ? xaireUnwrapF64(xaireMemLoad(mem, (addr + off), "f64"))
        : xaireUnwrapInt(xaireMemLoad(mem, (addr + off), "i64"))
    );
    return xaireHrefRawStructFields(mem, addr, (off + 8n), totb, isF64, cons(el, acc));
  }
}

/** Validates a kind-104 heap vector length against a safe cap (65536) and header totb when present. */
// local
/** @param {unknown} addr @param {unknown} vlen @param {XaaeMemMap} mem @returns {boolean} */
function xaireHrefVecLenOkP(addr, vlen, mem) {
  return (
    numberp(vlen)
      ? (
        (!f64p(vlen))
          ? (
            (vlen >= 0n)
              ? (
                (vlen <= 65536n)
                  ? (() => {
                    const tb = xaireHrefTotb(addr, mem);
                    return (al_bool((tb === 0n)) || al_bool(((16n + (vlen * 8n)) <= tb)));
                  })()
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Validates a kind-120/152 raw-struct header byte count (8-byte aligned within [16, 524288]). */
// local
/** @param {unknown} totb @returns {boolean} */
function xaireHrefRawTotbOkP(totb) {
  return (
    numberp(totb) &&
    (
      al_bool((!f64p(totb))) &&
      (al_bool((totb >= 16n)) && (al_bool((totb <= 524288n)) && al_bool((al_mod(totb, 8n) === 0n))))
    )
  );
}

/** Dereferences arena wrappers and reifies single-level heap hrefs (pairs, vecs, boxed f64, BigInt) from virtual memory. */
/** @param {unknown} v @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @returns {[boolean, unknown]} */
function xaireDerefMem(v, deadGens, mem) {
  if ((!pairp(v))) {
    return [true, v];
  } else {
    const [ok, dv] = xaireDeref(v, deadGens);
    if ((ok === null)) {
      return [null, dv];
    } else if ((pairp(dv) && al_eq(head(dv), sym("xaire-href")) && (!(mem === null)))) {
      const addr = head(tail(dv));
      const htag = head(tail(tail(dv)));
      if ((htag === 1n)) {
        return [true, cons(xaireMemLoad(mem, (addr + 8n), "val"), xaireMemLoad(mem, (addr + 16n), "val"))];
      } else if ((htag === 5n)) {
        const hk = xaireHrefHdrKind(addr, mem);
        if ((numberp(hk) && (hk === 104n))) {
          const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
          if (al_truthy(xaireHrefVecLenOkP(addr, vlen, mem))) {
            return [true, xaireListToVec(xaireHrefVecToList(mem, addr, 0n, vlen, null))];
          } else {
            return [true, dv];
          }
        } else if ((numberp(hk) && (hk === 216n))) {
          return [true, xaireUnwrapF64(xaireMemLoad(mem, (addr + 8n), "f64"))];
        } else {
          return [true, dv];
        }
      } else if ((htag === 6n)) {
        const iv = xaireHrefBigintVal(addr, mem);
        if (numberp(iv)) {
          return [true, iv];
        } else {
          return [true, dv];
        }
      } else {
        return [true, dv];
      }
    } else {
      return [true, dv];
    }
  }
}

/** Walks a cons spine (unwrapping arena wrappers and tag-1 heap hrefs) with cycle detection and node budget. */
/** @param {unknown} cur @param {XaaeMemMap} mem @param {XaaeAnyList} revAcc @param {XaaeGenSet} vis @param {XaaeGenSet} spVis @param {bigint} budget */
function xaireReifyMemCollectSpine(cur, mem, revAcc, vis, spVis, budget) {
  if ((budget <= 0n)) {
    return [reverse(revAcc), cur, 0n];
  } else if (al_truthy(xaireTagHeadP(cur, sym("xaire-aobj")))) {
    return xaireReifyMemCollectSpine(nth(2n, cur), mem, revAcc, vis, spVis, al_wrap((budget - 1n)));
  } else if ((cur === null)) {
    return [reverse(revAcc), null, budget];
  } else if ((al_truthy(xaireTagHeadP(cur, sym("xaire-href"))) && (nth(2n, cur) === 1n) && (!(mem === null)))) {
    const addr = nth(1n, cur);
    if ((vis.has(addr) || spVis.has(addr))) {
      return [reverse(revAcc), cur, budget];
    } else {
      return xaireReifyMemCollectSpine(xaireMemLoad(mem, (addr + 16n), "val"), mem, cons(xaireMemLoad(mem, (addr + 8n), "val"), revAcc), vis, mapPut(spVis, addr, true), al_wrap((budget - 1n)));
    }
  } else if ((pairp(cur) && (!al_truthy(xaireRawP(cur))) && (!al_truthy(xaireSpecialValP(cur))))) {
    return xaireReifyMemCollectSpine(tail(cur), mem, cons(head(cur), revAcc), vis, spVis, al_wrap((budget - 1n)));
  } else {
    return [reverse(revAcc), cur, budget];
  }
}

/** Enters an AIR-L heap href during iterative reification, bounding cycles, DAG expansion, and forged header sizes. */
// local
/** @param {unknown} v @param {XaaeAnyList} stk @param {XaaeMemMap} mem @param {XaaeGenSet} vis @param {bigint} budget */
function xaireReifyEnterHref(v, stk, mem, vis, budget) {
  const addr = nth(1n, v);
  const htag = nth(2n, v);
  if (((budget <= 0n) || vis.has(addr))) {
    return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, budget);
  } else {
    const vis1 = mapPut(vis, addr, true);
    const stk1 = cons([sym("leave-href"), addr], stk);
    const b1 = al_wrap((budget - 1n));
    if ((htag === 1n)) {
      const [elems, tail_2, b2] = xaireReifyMemCollectSpine(v, mem, null, vis, new Map(), b1);
      if ((elems === null)) {
        return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, b2);
      } else {
        return xaireReifyMemLoop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), null, al_bool((!(tail_2 === null))), tail_2], stk1), mem, vis1, b2);
      }
    } else if ((htag === 5n)) {
      const hk = xaireHrefHdrKind(addr, mem);
      if ((numberp(hk) && (hk === 104n))) {
        const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
        if ((al_truthy(xaireHrefVecLenOkP(addr, vlen, mem)) && (vlen <= b1))) {
          const items = xaireHrefVecToList(mem, addr, 0n, vlen, null);
          if ((items === null)) {
            return xaireReifyMemLoop(sym("ret"), [], stk, mem, vis, b1);
          } else {
            return xaireReifyMemLoop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), null], stk1), mem, vis1, al_wrap((b1 - vlen)));
          }
        } else {
          return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, b1);
        }
      } else if ((numberp(hk) && ((hk === 120n) || (hk === 152n)))) {
        const totb = xaireHrefTotb(addr, mem);
        if ((al_truthy(xaireHrefRawTotbOkP(totb)) && (al_div((totb - 16n), 8n) <= b1))) {
          const fs = xaireHrefRawStructFields(mem, addr, 16n, totb, al_bool((hk === 120n)), null);
          return xaireReifyMemLoop(sym("enter"), xaireMemLoad(mem, (addr + 8n), "val"), cons([sym("raw-struct"), fs], stk1), mem, vis1, al_wrap((b1 - al_div((totb - 16n), 8n))));
        } else {
          return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, b1);
        }
      } else if ((numberp(hk) && (hk === 216n))) {
        return xaireReifyMemLoop(sym("ret"), xaireUnwrapF64(xaireMemLoad(mem, (addr + 8n), "f64")), stk, mem, vis, b1);
      } else {
        return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, b1);
      }
    } else if ((htag === 6n)) {
      const iv = xaireHrefBigintVal(addr, mem);
      return xaireReifyMemLoop(sym("ret"), (numberp(iv) ? iv : v), stk, mem, vis, b1);
    } else {
      return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, b1);
    }
  }
}

/** Explicit-stack iterative loop materializing AIR-L heap hrefs and arena wrappers with cycle and work-budget bounds. */
/** @param {string} mode @param {unknown} v @param {XaaeAnyList} stk @param {XaaeMemMap} mem @param {XaaeGenSet} vis @param {bigint} budget */
function xaireReifyMemLoop(mode, v, stk, mem, vis, budget) {
  if (al_eq(mode, sym("enter"))) {
    if ((budget <= 0n)) {
      return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, 0n);
    } else if (al_truthy(xaireTagHeadP(v, sym("xaire-aobj")))) {
      return xaireReifyMemLoop(sym("enter"), nth(2n, v), stk, mem, vis, al_wrap((budget - 1n)));
    } else if ((al_truthy(xaireTagHeadP(v, sym("xaire-href"))) && (!(mem === null)))) {
      return xaireReifyEnterHref(v, stk, mem, vis, budget);
    } else if ((pairp(v) && (!al_truthy(xaireRawP(v))) && (!al_truthy(xaireSpecialValP(v))))) {
      const [elems, tail_2, b2] = xaireReifyMemCollectSpine(v, mem, null, vis, new Map(), budget);
      if ((elems === null)) {
        return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, b2);
      } else {
        return xaireReifyMemLoop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), null, al_bool((!(tail_2 === null))), tail_2], stk), mem, vis, b2);
      }
    } else if (vecp(v)) {
      const items = xaireVecToList(v);
      if ((items === null)) {
        return xaireReifyMemLoop(sym("ret"), [], stk, mem, vis, al_wrap((budget - 1n)));
      } else {
        return xaireReifyMemLoop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), null], stk), mem, vis, al_wrap((budget - 1n)));
      }
    } else if (mapp(v)) {
      const kvs = xaireMapPlainPairs(v);
      if ((kvs === null)) {
        return xaireReifyMemLoop(sym("ret"), new Map(), stk, mem, vis, al_wrap((budget - 1n)));
      } else {
        return xaireReifyMemLoop(sym("enter"), head(head(kvs)), cons([sym("map-kvs"), tail(kvs), null, sym("key"), tail(head(kvs)), null], stk), mem, vis, al_wrap((budget - 1n)));
      }
    } else {
      return xaireReifyMemLoop(sym("ret"), v, stk, mem, vis, al_wrap((budget - 1n)));
    }
  } else if ((stk === null)) {
    return v;
  } else {
    const fr = head(stk);
    const rest = tail(stk);
    const ftag = head(fr);
    if (al_eq(ftag, sym("leave-href"))) {
      return xaireReifyMemLoop(sym("ret"), v, rest, mem, mapDel(vis, nth(1n, fr)), budget);
    } else if (al_eq(ftag, sym("vec-items"))) {
      const rem = nth(1n, fr);
      const ndone = cons(v, nth(2n, fr));
      if ((rem === null)) {
        return xaireReifyMemLoop(sym("ret"), xaireListToVec(reverse(ndone)), rest, mem, vis, budget);
      } else {
        return xaireReifyMemLoop(sym("enter"), head(rem), cons([sym("vec-items"), tail(rem), ndone], rest), mem, vis, budget);
      }
    } else if (al_eq(ftag, sym("raw-struct"))) {
      return xaireReifyMemLoop(sym("ret"), xaireListToVec(cons(v, nth(1n, fr))), rest, mem, vis, budget);
    } else if (al_eq(ftag, sym("list-elems"))) {
      const rem = nth(1n, fr);
      const ndone = cons(v, nth(2n, fr));
      const hasTail = nth(3n, fr);
      const rawTail = nth(4n, fr);
      if ((!(rem === null))) {
        return xaireReifyMemLoop(sym("enter"), head(rem), cons([sym("list-elems"), tail(rem), ndone, hasTail, rawTail], rest), mem, vis, budget);
      } else if (al_truthy(hasTail)) {
        return xaireReifyMemLoop(sym("enter"), rawTail, cons([sym("list-tail"), ndone], rest), mem, vis, budget);
      } else {
        return xaireReifyMemLoop(sym("ret"), reverse(ndone), rest, mem, vis, budget);
      }
    } else if (al_eq(ftag, sym("list-tail"))) {
      return xaireReifyMemLoop(sym("ret"), xaireRtAppendPrefix(nth(1n, fr), v), rest, mem, vis, budget);
    } else {
      const remKvs = nth(1n, fr);
      const phase = nth(3n, fr);
      const slot = nth(4n, fr);
      const rpairs = nth(5n, fr);
      if (al_eq(phase, sym("key"))) {
        return xaireReifyMemLoop(sym("enter"), slot, cons([sym("map-kvs"), remKvs, null, sym("val"), v, rpairs], rest), mem, vis, budget);
      } else {
        const np = cons(cons(slot, v), rpairs);
        if ((remKvs === null)) {
          return xaireReifyMemLoop(sym("ret"), xaireMapFromReified(np, new Map()), rest, mem, vis, budget);
        } else {
          return xaireReifyMemLoop(sym("enter"), head(head(remKvs)), cons([sym("map-kvs"), tail(remKvs), null, sym("key"), tail(head(remKvs)), np], rest), mem, vis, budget);
        }
      }
    }
  }
}

/**
 * Host map of reified (key . value) entries; a key containing NaN gets its own entry with its value kept in the map's
 * registry (as xaire-map-put-key does), so displaying the reified map still shows it.
 */
/** @param {XaaePairList<unknown, unknown>} ps @param {XaaeAnyMap} m @returns {XaaeAnyMap} */
function xaireMapFromReified(ps, m) {
  if ((ps === null)) {
    return m;
  } else {
    const k = head(head(ps));
    const v = tail(head(ps));
    return xaireMapFromReified(tail(ps), (
      al_equal(k, k)
        ? mapPut(m, k, v)
        : mapPut(mapPut(m, k, xaireMkvTag), xaireNanregKey(), cons([xaireMkvTag, k, v, k], xaireMapNanreg(m)))
    ));
  }
}

/** Converts AIR-L heap hrefs (pairs, vecs, raw structs, boxed f64, BigInt) and arena wrappers into host values iteratively. */
/** @param {unknown} v @param {XaaeMemMap} mem */
function xaireReifyMemVal(v, mem) {
  return xaireReifyMemLoop(sym("enter"), v, null, mem, new Map(), 65536n);
}

/**
 * Worklist walk: true when a (dereferenced) map key is an AIR-L heap href, or reaches an href, arena wrapper, or
 * internal map-entry box (xaire-mkv / nanreg) through pairs, vectors, structs or maps; such keys need a canonical form
 * because host `equal` would compare their addresses, generations, or internal wrapper boxes.
 */
/** @param {XaaeAnyList} wl @param {boolean} top @returns {boolean} */
function xaireKeyCanonLoop(wl, top) {
  if ((wl === null)) {
    return null;
  } else {
    const v = head(wl);
    const rem = tail(wl);
    if (al_truthy(xaireTagHeadP(v, sym("xaire-href")))) {
      return true;
    } else if (al_truthy(xaireTagHeadP(v, sym("xaire-aobj")))) {
      if (al_truthy(top)) {
        return xaireKeyCanonLoop(cons(nth(2n, v), rem), null);
      } else {
        return true;
      }
    } else if (al_truthy(xaireTagHeadP(v, sym("xaire-struct")))) {
      return xaireKeyCanonLoop(append(nth(2n, v), rem), null);
    } else if ((al_truthy(xaireMkvP(v)) || al_truthy(xaireNanregKeyP(v)))) {
      return true;
    } else if ((pairp(v) && (!al_truthy(xaireRawP(v))) && (!al_truthy(xaireSpecialValP(v))))) {
      return xaireKeyCanonLoop(cons(head(v), cons(tail(v), rem)), null);
    } else if (vecp(v)) {
      return xaireKeyCanonLoop(append(xaireVecToList(v), rem), null);
    } else if (mapp(v)) {
      return xaireKeyCanonLoop(xairePushMapWl(mapKeys(v), v, rem), null);
    } else {
      return xaireKeyCanonLoop(rem, null);
    }
  }
}

/**
 * Canonical host map key: a key reaching AIR-L heap hrefs (raw structs, pairs, vecs, boxed f64, BigInt) is reified to a
 * host value, so lookups use the same structural `equal` (and map-keys the same order) as native code and alien-eval
 * instead of the virtual address of one particular copy; other keys are used as-is.
 */
/** @param {XaaeMemMap} mem */
function xaireMapKey(dk, mem) {
  if (((!(mem === null)) && al_truthy(xaireKeyCanonLoop([dk], true)))) {
    return xaireReifyMemVal(dk, mem);
  } else {
    return dk;
  }
}

/**
 * Unforgeable private tag of a map entry stored under a canonical key: #(tag original-key value), or
 * #(tag original-key value canonical-key) for an entry whose key contains NaN (see xaire-map-put-key).
 */
function xaireMkvTag(x) {
  return x;
}

/** True when a stored map value is a canonical-key entry box. */
/** @returns {boolean} */
function xaireMkvP(v) {
  return (
    vecp(v) &&
    (al_bool((al_len(v) >= 3n)) && (al_bool((al_len(v) <= 4n)) && al_eq(al_at(v, 0n), xaireMkvTag)))
  );
}

/** Stored map value -> program value (unboxing a canonical-key entry). */
function xaireMkvVal(v) {
  if (al_truthy(xaireMkvP(v))) {
    return al_at(v, 2n);
  } else {
    return v;
  }
}

/** Stored map key/value -> the key object the program inserted (raw-struct hrefs stay usable by accessors). */
function xaireMkvKey(k, v) {
  if (al_truthy(xaireMkvP(v))) {
    return al_at(v, 1n);
  } else {
    return k;
  }
}

/** Host key of a map's NaN-key registry: it holds a private host closure, so no program key is ever equal to it. */
function xaireNanregKey() {
  return [xaireMkvTag, sym("nanreg")];
}

/** True for the registry key in a host key list. */
/** @returns {boolean} */
function xaireNanregKeyP(k) {
  return (vecp(k) && (al_bool((al_len(k) === 2n)) && al_eq(al_at(k, 0n), xaireMkvTag)));
}

/** The NaN-key entry boxes #(tag original-key value canonical-key) of a host map (nil when it has none). */
/** @param {XaaeAnyMap} m @returns {XaaeAnyList} */
function xaireMapNanreg(m) {
  return al_map_get_or(m, xaireNanregKey(), null);
}

/**
 * Insert KEY -> VAL with structural key semantics. A key needing canonicalization is stored under its reified form with
 * the value boxed together with the original key object, so map-keys returns what the program put. A key containing
 * NaN never equals itself, so (exactly as natively) each such put adds an entry that no get/has/del can find; its host
 * entry only orders it among the keys, and its data lives in the map's registry, matched back by xaire-map-entries.
 */
/** @param {XaaeAnyMap} m @param {XaaeMemMap} mem @returns {XaaeAnyMap} */
function xaireMapPutKey(m, k, v, mem) {
  const ck = xaireMapKey(k, mem);
  if ((!(al_equal(ck, ck)))) {
    return mapPut(mapPut(m, ck, xaireMkvTag), xaireNanregKey(), cons([xaireMkvTag, k, v, ck], xaireMapNanreg(m)));
  } else if (al_eq(ck, k)) {
    return mapPut(m, k, v);
  } else {
    return mapPut(m, ck, [xaireMkvTag, k, v]);
  }
}

/** Look up KEY with structural key semantics, unboxing canonical-key entries (nil when absent). */
/** @param {XaaeAnyMap} m @param {XaaeMemMap} mem */
function xaireMapGetKey(m, k, mem) {
  return xaireMkvVal((m.get(xaireMapKey(k, mem)) ?? null));
}

/** Number of program entries of a host map (the NaN-key registry is not one). */
/** @param {XaaeAnyMap} m @returns {bigint} */
function xaireMapCount(m) {
  if (m.has(xaireNanregKey())) {
    return (al_len(m) - 1n);
  } else {
    return al_len(m);
  }
}

/** Merge two host maps like map-merge: NaN-key entries never collide, so both registries survive. */
/** @param {XaaeAnyMap} a @param {XaaeAnyMap} b @returns {XaaeAnyMap} */
function xaireMapMerge(a, b) {
  const ra = xaireMapNanreg(a);
  const rb = xaireMapNanreg(b);
  const m = mapMerge(a, b);
  if (((ra === null) || (rb === null))) {
    return m;
  } else {
    return mapPut(m, xaireNanregKey(), append(rb, ra));
  }
}

/** Element-wise equality of two f64-vec or f32-vec values treating two NaNs as equal. */
/** @param {bigint} i @param {bigint} n @param {boolean} isF32 @returns {boolean} */
function xaireFvecNanEqP(a, b, i, n, isF32) {
  if ((i >= n)) {
    return true;
  } else {
    const x = (al_truthy(isF32) ? al_vec_ref(a, i) : al_vec_ref(a, i));
    const y = (al_truthy(isF32) ? al_vec_ref(b, i) : al_vec_ref(b, i));
    if (((al_truthy(xaireF64NanP(x)) && al_truthy(xaireF64NanP(y))) || al_equal(x, y))) {
      return xaireFvecNanEqP(a, b, (i + 1n), n, isF32);
    } else {
      return null;
    }
  }
}

/** Structural equality treating two NaNs as equal (worklist of pairs), used to match a NaN host key to its registry box. */
/** @param {XaaePairList<unknown, unknown>} wl @returns {boolean} */
function xaireNanEqualWl(wl) {
  if ((wl === null)) {
    return true;
  } else {
    const a = head(head(wl));
    const b = tail(head(wl));
    const rem = tail(wl);
    if ((f64p(a) && f64p(b))) {
      if (((al_truthy(xaireF64NanP(a)) && al_truthy(xaireF64NanP(b))) || al_equal(a, b))) {
        return xaireNanEqualWl(rem);
      } else {
        return null;
      }
    } else if ((pairp(a) && pairp(b))) {
      return xaireNanEqualWl(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)));
    } else if ((vecp(a) && vecp(b))) {
      if ((al_len(a) === al_len(b))) {
        return xaireNanEqualWl(xairePushZipWl(xaireVecToList(a), xaireVecToList(b), rem));
      } else {
        return null;
      }
    } else if ((mapp(a) && mapp(b))) {
      if ((xaireMapCount(a) === xaireMapCount(b))) {
        return xaireNanEqualWl(xairePushZipWl(xaireMapPlainPairs(a), xaireMapPlainPairs(b), rem));
      } else {
        return null;
      }
    } else if (((a instanceof Float64Array) && (b instanceof Float64Array))) {
      if (((al_len(a) === al_len(b)) && al_truthy(xaireFvecNanEqP(a, b, 0n, al_len(a), null)))) {
        return xaireNanEqualWl(rem);
      } else {
        return null;
      }
    } else if (((a instanceof Float32Array) && (b instanceof Float32Array))) {
      if (((al_len(a) === al_len(b)) && al_truthy(xaireFvecNanEqP(a, b, 0n, al_len(a), true)))) {
        return xaireNanEqualWl(rem);
      } else {
        return null;
      }
    } else if (al_equal(a, b)) {
      return xaireNanEqualWl(rem);
    } else {
      return null;
    }
  }
}

/** Remove and return the first registry box whose canonical key matches CK up to NaN: (values box rest-of-registry). */
/** @param {XaaeAnyList} reg @param {XaaeAnyList} acc */
function xaireNanregTake(reg, ck, acc) {
  if ((reg === null)) {
    return [null, reverse(acc)];
  } else if (al_truthy(xaireNanEqualWl([cons(al_at(head(reg), 3n), ck)]))) {
    return [head(reg), append(reverse(acc), tail(reg))];
  } else {
    return xaireNanregTake(tail(reg), ck, cons(head(reg), acc));
  }
}

/**
 * (host-key . stored-value) entries of a host map in its (canonical, native-matching) key order, without the registry;
 * each NaN key takes one matching registry box (entries with equal-up-to-NaN keys are indistinguishable natively).
 */
/** @param {XaaeAnyList} ks @param {XaaeAnyMap} m @param {XaaeAnyList} reg @param {XaaePairList<unknown, unknown>} acc @returns {XaaePairList<unknown, unknown>} */
function xaireMapEntriesLoop(ks, m, reg, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else if (al_truthy(xaireNanregKeyP(head(ks)))) {
    return xaireMapEntriesLoop(tail(ks), m, reg, acc);
  } else if (al_equal(head(ks), head(ks))) {
    return xaireMapEntriesLoop(tail(ks), m, reg, cons(cons(head(ks), (m.get(head(ks)) ?? null)), acc));
  } else {
    const [box, reg1] = xaireNanregTake(reg, head(ks), null);
    return xaireMapEntriesLoop(tail(ks), m, reg1, cons(cons(head(ks), box), acc));
  }
}

/** All program entries of a host map as (host-key . stored-value), in key order. */
/** @param {XaaeAnyMap} m @returns {XaaePairList<unknown, unknown>} */
function xaireMapEntries(m) {
  return xaireMapEntriesLoop(mapKeys(m), m, xaireMapNanreg(m), null);
}

/** Original key objects of a host map in its (canonical, native-matching) key order. */
/** @param {XaaeAnyMap} m @returns {XaaeAnyList} */
function xaireMapOrigKeys(m) {
  return xaireEntriesOrigKeys(xaireMapEntries(m), null);
}

/** Original key objects of host-map entries. */
/** @param {XaaePairList<unknown, unknown>} es @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireEntriesOrigKeys(es, acc) {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaireEntriesOrigKeys(tail(es), cons(xaireMkvKey(head(head(es)), tail(head(es))), acc));
  }
}

/** True when any stored value of the map is a canonical-key entry box. */
/** @param {XaaeAnyList} ks @param {XaaeAnyMap} m @returns {boolean} */
function xaireMapHasMkvP(ks, m) {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaireMkvP((m.get(head(ks)) ?? null)))) {
    return true;
  } else {
    return xaireMapHasMkvP(tail(ks), m);
  }
}

/**
 * Rebuild a host map with canonical-key entry boxes replaced by their values and no registry (for printing, equality
 * and reification, where the canonical key prints and compares exactly like the original object).
 */
/** @param {XaaeAnyMap} m @returns {XaaeAnyMap} */
function xaireMapPlain(m) {
  if (((!m.has(xaireNanregKey())) && (!(al_truthy(xaireMapHasMkvP(mapKeys(m), m)))))) {
    return m;
  } else {
    return xairePlainFromEntries(xaireMapEntries(m), new Map());
  }
}

/** Host map of (host-key -> program-value) from entries (a NaN key is re-added as its own entry, as natively). */
/** @param {XaaePairList<unknown, unknown>} es @param {XaaeAnyMap} acc @returns {XaaeAnyMap} */
function xairePlainFromEntries(es, acc) {
  if ((es === null)) {
    return acc;
  } else {
    return xairePlainFromEntries(tail(es), mapPut(acc, head(head(es)), xaireMkvVal(tail(head(es)))));
  }
}

/** (canonical-key . program-value) pairs of a host map in key order, unboxing canonical-key entries. */
/** @param {XaaeAnyMap} m @returns {XaaePairList<unknown, unknown>} */
function xaireMapPlainPairs(m) {
  return xaireEntriesPlainPairs(xaireMapEntries(m), null);
}

/** (host-key . program-value) pairs of host-map entries. */
/** @param {XaaePairList<unknown, unknown>} es @param {XaaePairList<unknown, unknown>} acc @returns {XaaePairList<unknown, unknown>} */
function xaireEntriesPlainPairs(es, acc) {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaireEntriesPlainPairs(tail(es), cons(cons(head(head(es)), xaireMkvVal(tail(head(es)))), acc));
  }
}

/** Reifies a list of return values from virtual memory before finalizing interpreter output. */
/** @param {XaaeAnyList} vals @param {XaaeMemMap} mem @param {XaaeGenSet} dgen @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireReifyMemList(vals, mem, dgen, acc) {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    return xaireReifyMemList(tail(vals), mem, dgen, cons(xaireReifyMemVal(head(vals), mem), acc));
  }
}

/** Compares raw f64 or i64 payload words of two raw-struct heap objects word-by-word. */
/** @param {unknown} a1 @param {unknown} a2 @param {bigint} off @param {bigint} totb @param {boolean} isF64 @param {XaaeMemMap} mem @returns {boolean} */
function xaireHrefRawPayloadEq(a1, a2, off, totb, isF64, mem) {
  if ((off >= totb)) {
    return true;
  } else if (al_truthy(isF64)) {
    const f1 = xaireUnwrapF64(xaireMemLoad(mem, (a1 + off), "f64"));
    const f2 = xaireUnwrapF64(xaireMemLoad(mem, (a2 + off), "f64"));
    if ((f64p(f1) && f64p(f2) && (f1 === f2))) {
      return xaireHrefRawPayloadEq(a1, a2, (off + 8n), totb, isF64, mem);
    } else {
      return null;
    }
  } else {
    const i1 = xaireUnwrapInt(xaireMemLoad(mem, (a1 + off), "i64"));
    const i2 = xaireUnwrapInt(xaireMemLoad(mem, (a2 + off), "i64"));
    if ((numberp(i1) && numberp(i2) && (i1 === i2))) {
      return xaireHrefRawPayloadEq(a1, a2, (off + 8n), totb, isF64, mem);
    } else {
      return null;
    }
  }
}

/** Pushes element pairs of two heap-allocated vec hrefs onto the structural-equality worklist. */
/** @param {unknown} a1 @param {unknown} a2 @param {bigint} i @param {bigint} n @param {XaaePairList<unknown, unknown>} wl @param {XaaeMemMap} mem @returns {XaaePairList<unknown, unknown>} */
function xaireHrefVecPushWl(a1, a2, i, n, wl, mem) {
  if ((i >= n)) {
    return wl;
  } else {
    const e1 = xaireMemLoad(mem, (a1 + 16n + (i * 8n)), "val");
    const e2 = xaireMemLoad(mem, (a2 + 16n + (i * 8n)), "val");
    return xaireHrefVecPushWl(a1, a2, (i + 1n), n, cons(cons(e1, e2), wl), mem);
  }
}

/** Compares raw-f64/raw-i64 heap struct payload fields against a host vector's boxed elements. */
/** @param {unknown} a1 @param {XaaeAnyVec} v2 @param {bigint} i @param {bigint} k @param {boolean} isF64 @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem */
function xaireHrefRawVsVecEq(a1, v2, i, k, isF64, deadGens, mem) {
  if ((i > k)) {
    return [true, true];
  } else {
    const [ok2, el2] = xaireDerefMem(al_vec_ref(v2, i), deadGens, mem);
    if ((ok2 === null)) {
      return [null, el2];
    } else if (al_truthy(isF64)) {
      const f1 = xaireUnwrapF64(xaireMemLoad(mem, (a1 + 8n + (i * 8n)), "f64"));
      const f2 = xaireUnwrapF64(el2);
      if ((f64p(f1) && f64p(f2) && (f1 === f2))) {
        return xaireHrefRawVsVecEq(a1, v2, (i + 1n), k, isF64, deadGens, mem);
      } else {
        return [true, null];
      }
    } else {
      const i1 = xaireUnwrapInt(xaireMemLoad(mem, (a1 + 8n + (i * 8n)), "i64"));
      const i2 = xaireUnwrapStrictInt(el2);
      if ((numberp(i1) && numberp(i2) && (i1 === i2))) {
        return xaireHrefRawVsVecEq(a1, v2, (i + 1n), k, isF64, deadGens, mem);
      } else {
        return [true, null];
      }
    }
  }
}

/** Tail-recursive structural equality across host values and heap hrefs with cycle/step budget and forged-header caps. */
// local
/** @param {XaaePairList<unknown, unknown>} wl @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {bigint} budget */
function xaireDeepEqualWlStep(wl, deadGens, mem, budget) {
  if ((wl === null)) {
    return [true, true];
  } else if ((budget <= 0n)) {
    return [null, [sym("trap"), "fuel", "equal step or cycle limit exceeded"]];
  } else {
    const pr = head(wl);
    const rem = tail(wl);
    const b1 = al_wrap((budget - 1n));
    const [ok1, dx] = xaireDerefMem(head(pr), deadGens, mem);
    if ((ok1 === null)) {
      return [null, dx];
    } else {
      const [ok2, dy] = xaireDerefMem(tail(pr), deadGens, mem);
      if ((ok2 === null)) {
        return [null, dy];
      } else if ((al_truthy(xaireTagHeadP(dx, sym("xaire-clo"))) &&
        al_truthy(xaireTagHeadP(dy, sym("xaire-clo"))))) {
        if (al_eq(dx, dy)) {
          return xaireDeepEqualWlStep(rem, deadGens, mem, b1);
        } else {
          return [true, null];
        }
      } else if ((al_truthy(xaireTagHeadP(dx, sym("xaire-clo"))) ||
        al_truthy(xaireTagHeadP(dy, sym("xaire-clo"))))) {
        return [true, null];
      } else if ((al_truthy(xaireTagHeadP(dx, sym("xaire-fut"))) &&
        al_truthy(xaireTagHeadP(dy, sym("xaire-fut"))))) {
        if (al_eq(dx, dy)) {
          return xaireDeepEqualWlStep(rem, deadGens, mem, b1);
        } else {
          return [true, null];
        }
      } else if ((al_truthy(xaireTagHeadP(dx, sym("xaire-fut"))) ||
        al_truthy(xaireTagHeadP(dy, sym("xaire-fut"))))) {
        return [true, null];
      } else if ((al_truthy(xaireTagHeadP(dx, sym("xaire-href"))) &&
        al_truthy(xaireTagHeadP(dy, sym("xaire-href"))))) {
        if (((nth(1n, dx) === nth(1n, dy)) &&
          (nth(2n, dx) === nth(2n, dy)) &&
          (!((nth(2n, dx) === 5n) &&
            (!(mem === null)) &&
            al_equal(xaireHrefHdrKind(nth(1n, dx), mem), 120n))))) {
          return xaireDeepEqualWlStep(rem, deadGens, mem, b1);
        } else if (((nth(2n, dx) === 5n) && (nth(2n, dy) === 5n) && (!(mem === null)))) {
          const a1 = nth(1n, dx);
          const a2 = nth(1n, dy);
          const hk1 = xaireHrefHdrKind(a1, mem);
          const hk2 = xaireHrefHdrKind(a2, mem);
          const tb1 = xaireHrefTotb(a1, mem);
          const tb2 = xaireHrefTotb(a2, mem);
          if ((numberp(hk1) &&
            numberp(hk2) &&
            (hk1 === hk2) &&
            ((hk1 === 120n) || (hk1 === 152n)) &&
            (tb1 === tb2) &&
            al_truthy(xaireHrefRawTotbOkP(tb1)))) {
            if (al_truthy(xaireHrefRawPayloadEq(a1, a2, 16n, tb1, al_bool((hk1 === 120n)), mem))) {
              const t1 = xaireMemLoad(mem, (a1 + 8n), "val");
              const t2 = xaireMemLoad(mem, (a2 + 8n), "val");
              return xaireDeepEqualWlStep(cons(cons(t1, t2), rem), deadGens, mem, b1);
            } else {
              return [true, null];
            }
          } else if ((numberp(hk1) && numberp(hk2) && (hk1 === 104n) && (hk2 === 104n))) {
            const n1 = xaireUnwrapInt(xaireMemLoad(mem, (a1 + 8n), "i64"));
            const n2 = xaireUnwrapInt(xaireMemLoad(mem, (a2 + 8n), "i64"));
            if ((al_truthy(xaireHrefVecLenOkP(a1, n1, mem)) &&
              al_truthy(xaireHrefVecLenOkP(a2, n2, mem)) &&
              (n1 === n2))) {
              return xaireDeepEqualWlStep(xaireHrefVecPushWl(a1, a2, 0n, n1, rem, mem), deadGens, mem, b1);
            } else {
              return [true, null];
            }
          } else {
            return [true, null];
          }
        } else {
          return [true, null];
        }
      } else if ((((al_truthy(xaireTagHeadP(dx, sym("xaire-href"))) && (nth(2n, dx) === 5n) && vecp(dy)) ||
          (al_truthy(xaireTagHeadP(dy, sym("xaire-href"))) && (nth(2n, dy) === 5n) && vecp(dx))) &&
        (!(mem === null)))) {
        const hv = (al_truthy(xaireTagHeadP(dx, sym("xaire-href"))) ? dx : dy);
        const vv = (al_truthy(xaireTagHeadP(dx, sym("xaire-href"))) ? dy : dx);
        const a1 = nth(1n, hv);
        const hk = xaireHrefHdrKind(a1, mem);
        const tb = xaireHrefTotb(a1, mem);
        if ((numberp(hk) &&
          ((hk === 120n) || (hk === 152n)) &&
          al_truthy(xaireHrefRawTotbOkP(tb)) &&
          (al_len(vv) === al_div((tb - 8n), 8n)))) {
          const k = al_div((tb - 16n), 8n);
          const [okc, eqp] = xaireHrefRawVsVecEq(a1, vv, 1n, k, al_bool((hk === 120n)), deadGens, mem);
          if ((okc === null)) {
            return [null, eqp];
          } else if ((eqp === null)) {
            return [true, null];
          } else {
            const t1 = xaireMemLoad(mem, (a1 + 8n), "val");
            return xaireDeepEqualWlStep(cons(cons(t1, al_vec_ref(vv, 0n)), rem), deadGens, mem, b1);
          }
        } else {
          return [true, null];
        }
      } else if ((al_truthy(xaireTagHeadP(dx, sym("xaire-struct"))) &&
        al_truthy(xaireTagHeadP(dy, sym("xaire-struct"))))) {
        const fx_2 = nth(2n, dx);
        const fy = nth(2n, dy);
        if ((al_equal(nth(1n, dx), nth(1n, dy)) && (xaireListLen(fx_2) === xaireListLen(fy)))) {
          return xaireDeepEqualWlStep(xairePushZipWl(fx_2, fy, rem), deadGens, mem, b1);
        } else {
          return [true, null];
        }
      } else if ((pairp(dx) &&
        (!al_truthy(xaireRawP(dx))) &&
        (!al_truthy(xaireSpecialValP(dx))) &&
        pairp(dy) &&
        (!al_truthy(xaireRawP(dy))) &&
        (!al_truthy(xaireSpecialValP(dy))))) {
        return xaireDeepEqualWlStep(cons(cons(head(dx), head(dy)), cons(cons(tail(dx), tail(dy)), rem)), deadGens, mem, b1);
      } else if ((vecp(dx) && vecp(dy))) {
        if ((al_len(dx) === al_len(dy))) {
          return xaireDeepEqualWlStep(xairePushZipWl(xaireVecToList(dx), xaireVecToList(dy), rem), deadGens, mem, b1);
        } else {
          return [true, null];
        }
      } else if ((mapp(dx) && mapp(dy))) {
        if ((!(xaireMapCount(dx) === xaireMapCount(dy)))) {
          return [true, null];
        } else {
          const [okm, nwl] = xairePushMapCmpWl(mapKeys(xaireMapPlain(dx)), xaireMapPlain(dx), xaireMapPlain(dy), rem);
          if ((okm === null)) {
            return [true, null];
          } else {
            return xaireDeepEqualWlStep(nwl, deadGens, mem, b1);
          }
        }
      } else if (al_equal(dx, dy)) {
        return xaireDeepEqualWlStep(rem, deadGens, mem, b1);
      } else {
        return [true, null];
      }
    }
  }
}

/** Tail-recursive structural equality across host values and heap hrefs, checking dead arenas and comparing closures by eq. */
/** @param {XaaePairList<unknown, unknown>} wl @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem */
function xaireDeepEqualWl(wl, deadGens, mem) {
  return xaireDeepEqualWlStep(wl, deadGens, mem, 262144n);
}

/** Computes proper-list length while dereferencing each cons link against dead-arena generations. */
/** @param {unknown} xs @param {XaaeGenSet} deadGens @param {bigint} n */
function xaireListLenDeref(xs, deadGens, n) {
  const [ok, dv] = xaireDeref(xs, deadGens);
  if ((ok === null)) {
    return [null, dv];
  } else if ((dv === null)) {
    return [true, n];
  } else if ((pairp(dv) && (!al_truthy(xaireRawP(dv))) && (!al_truthy(xaireSpecialValP(dv))))) {
    return xaireListLenDeref(tail(dv), deadGens, al_wrap((n + 1n)));
  } else {
    return [true, null];
  }
}

/** Cycle-guarded helper computing runtime list length across host pairs and tag-1 heap pair hrefs. */
// local
/** @param {unknown} xs @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {bigint} n @param {XaaeGenSet} vis */
function xaireRtListLengthVis(xs, deadGens, mem, n, vis) {
  const [ok, dv] = xaireDeref(xs, deadGens);
  if ((ok === null)) {
    return [null, dv];
  } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 1n))) {
    const addr = nth(1n, dv);
    if (vis.has(addr)) {
      return [null, [sym("trap"), "fuel", "cyclic heap list in length"]];
    } else {
      return xaireRtListLengthVis(xaireMemLoad(mem, (addr + 16n), "val"), deadGens, mem, al_wrap((n + 1n)), mapPut(vis, addr, true));
    }
  } else if ((pairp(dv) && (!al_truthy(xaireRawP(dv))) && (!al_truthy(xaireSpecialValP(dv))))) {
    return xaireRtListLengthVis(tail(dv), deadGens, mem, al_wrap((n + 1n)), vis);
  } else {
    return [true, [n]];
  }
}

/** Computes runtime list length across both host cons lists and tag-1 heap pair hrefs for rt_b_length. */
/** @param {unknown} xs @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {bigint} n */
function xaireRtListLength(xs, deadGens, mem, n) {
  return xaireRtListLengthVis(xs, deadGens, mem, n, new Map());
}

/** Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness. */
// local
/** @param {unknown} xs @param {XaaeAnyList} tail_2 @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {XaaeGenSet} vis */
function xaireRevAppendDerefVis(xs, tail_2, deadGens, mem, vis) {
  const [ok0, dv0] = xaireDeref(xs, deadGens);
  if ((ok0 === null)) {
    return [null, dv0];
  } else if ((al_truthy(xaireTagHeadP(dv0, sym("xaire-href"))) && (nth(2n, dv0) === 1n) && (!(mem === null)))) {
    const addr = nth(1n, dv0);
    if (vis.has(addr)) {
      return [null, [sym("trap"), "fuel", "cyclic heap list in h.rev.reuse"]];
    } else {
      return xaireRevAppendDerefVis(xaireMemLoad(mem, (addr + 16n), "val"), cons(xaireMemLoad(mem, (addr + 8n), "val"), tail_2), deadGens, mem, mapPut(vis, addr, true));
    }
  } else if ((dv0 === null)) {
    return [true, tail_2];
  } else if ((pairp(dv0) && (!al_truthy(xaireRawP(dv0))) && (!al_truthy(xaireSpecialValP(dv0))))) {
    return xaireRevAppendDerefVis(tail(dv0), cons(head(dv0), tail_2), deadGens, mem, vis);
  } else {
    return [null, [sym("trap"), "type", "h.rev.reuse expects proper list"]];
  }
}

/** Reverses a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness; traps on improper lists. */
/** @param {unknown} xs @param {XaaeAnyList} tail_2 @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem */
function xaireRevAppendDeref(xs, tail_2, deadGens, mem) {
  return xaireRevAppendDerefVis(xs, tail_2, deadGens, mem, new Map());
}

/** Marks every 8-byte aligned word of a heap allocation with its owning arena generation for UAF checks. */
/** @param {XaaeIntMap} agen @param {unknown} base @param {bigint} off @param {bigint} limit @param {bigint} gen @returns {XaaeIntMap} */
function xaireRecordAllocGen(agen, base, off, limit, gen) {
  if ((off >= limit)) {
    return agen;
  } else {
    return xaireRecordAllocGen(mapPut(agen, (base + off), gen), base, (off + 8n), limit, gen);
  }
}

/**
 * Tail-recursive explicit-stack evacuator for h.arena.exit and h.catch-ret.
 * evst = (list mem hp agen asize)
 */
/** @param {unknown} srcAddr @param {unknown} dstBase @param {bigint} off @param {bigint} limit @param {bigint} tag @param {XaaeAnyList} stk @param {XaaeGenSet} deadGens @param {bigint} outerGen @param {XaaeAnyList} evst */
function xaireEvacHrefStep(srcAddr, dstBase, off, limit, tag, stk, deadGens, outerGen, evst) {
  if ((off >= limit)) {
    return xaireEvacFinish(xaireMkHref(dstBase, tag), stk, deadGens, outerGen, evst);
  } else {
    const mem = nth(0n, evst);
    const sw = (mem.get((srcAddr + off)) ?? null);
    if (al_truthy(xaireTagHeadP(sw, sym("wval")))) {
      return xaireEvacPush(nth(1n, sw), cons([sym("ev-href-slot"), srcAddr, dstBase, off, limit, tag], stk), deadGens, outerGen, evst);
    } else if ((sw === null)) {
      return xaireEvacHrefStep(srcAddr, dstBase, (off + 8n), limit, tag, stk, deadGens, outerGen, evst);
    } else {
      const nm = mapPut(mem, (dstBase + off), sw);
      return xaireEvacHrefStep(srcAddr, dstBase, (off + 8n), limit, tag, stk, deadGens, outerGen, [nm, nth(1n, evst), nth(2n, evst), nth(3n, evst)]);
    }
  }
}

/** Unwinds explicit evacuation continuation frames, rebuilding copied values in the surviving outer generation. */
/** @param {unknown} val @param {XaaeAnyList} stk @param {XaaeGenSet} deadGens @param {bigint} outerGen @param {XaaeAnyList} evst */
function xaireEvacFinish(val, stk, deadGens, outerGen, evst) {
  if ((stk === null)) {
    return [true, cons(val, evst)];
  } else {
    const fr = head(stk);
    const rem = tail(stk);
    const tag = nth(0n, fr);
    if (al_eq(tag, sym("ev-aobj"))) {
      const og = nth(1n, fr);
      return xaireEvacFinish(((og === 0n) ? val : xaireMkAobj(og, val)), rem, deadGens, outerGen, evst);
    } else if (al_eq(tag, sym("ev-href-slot"))) {
      const srcAddr = nth(1n, fr);
      const dstBase = nth(2n, fr);
      const off = nth(3n, fr);
      const limit = nth(4n, fr);
      const htag = nth(5n, fr);
      const nm = mapPut(nth(0n, evst), (dstBase + off), [sym("wval"), val]);
      const nev = [nm, nth(1n, evst), nth(2n, evst), nth(3n, evst)];
      return xaireEvacHrefStep(srcAddr, dstBase, (off + 8n), limit, htag, rem, deadGens, outerGen, nev);
    } else if (al_eq(tag, sym("ev-cons-l"))) {
      return xaireEvacPush(nth(2n, fr), cons([sym("ev-cons-r"), nth(1n, fr), val], rem), deadGens, outerGen, evst);
    } else if (al_eq(tag, sym("ev-cons-r"))) {
      const p = cons(nth(2n, fr), val);
      return xaireEvacFinish(p, rem, deadGens, outerGen, evst);
    } else if (al_eq(tag, sym("ev-vec"))) {
      const done = cons(val, nth(2n, fr));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaireEvacFinish(xaireListToVec(reverse(done)), rem, deadGens, outerGen, evst);
      } else {
        return xaireEvacPush(head(todo), cons([sym("ev-vec"), nth(1n, fr), done, tail(todo)], rem), deadGens, outerGen, evst);
      }
    } else if (al_eq(tag, sym("ev-struct"))) {
      const done = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      if ((todo === null)) {
        return xaireEvacFinish(xaireMkStruct(nth(2n, fr), reverse(done)), rem, deadGens, outerGen, evst);
      } else {
        return xaireEvacPush(head(todo), cons([sym("ev-struct"), nth(1n, fr), nth(2n, fr), done, tail(todo)], rem), deadGens, outerGen, evst);
      }
    } else if (al_eq(tag, sym("ev-clo"))) {
      const done = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      if ((todo === null)) {
        const nclo = (
          al_truthy(nth(1n, fr))
            ? [sym("xaire-clo"), nth(2n, fr), reverse(done), sym("builtin")]
            : xaireMkClo(nth(2n, fr), reverse(done))
        );
        return xaireEvacFinish(nclo, rem, deadGens, outerGen, evst);
      } else {
        return xaireEvacPush(head(todo), cons([sym("ev-clo"), nth(1n, fr), nth(2n, fr), done, tail(todo)], rem), deadGens, outerGen, evst);
      }
    } else if (al_eq(tag, sym("ev-fut"))) {
      return xaireEvacFinish(xaireMkFut(val), rem, deadGens, outerGen, evst);
    } else if (al_eq(tag, sym("ev-map-k"))) {
      const curPair = nth(1n, fr);
      return xaireEvacPush(tail(curPair), cons([sym("ev-map-v"), val, nth(2n, fr), nth(3n, fr)], rem), deadGens, outerGen, evst);
    } else if (al_eq(tag, sym("ev-map-v"))) {
      const done = cons(cons(nth(1n, fr), val), nth(3n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaireEvacFinish(mapFromPairs(reverse(done)), rem, deadGens, outerGen, evst);
      } else {
        return xaireEvacPush(head(head(todo)), cons([sym("ev-map-k"), head(todo), tail(todo), done], rem), deadGens, outerGen, evst);
      }
    } else {
      return xaireEvacFinish(val, rem, deadGens, outerGen, evst);
    }
  }
}

/** Extracts a map's entries into an explicit (key . val) list for tail-recursive evacuation and formatting. */
/** @template Kt, Vt @param {readonly Kt[]} ks @param {ReadonlyMap<Kt, Vt>} m @param {XaaePairList<Kt, Vt>} acc @returns {XaaePairList<Kt, Vt>} */
function xaireEvacMapPairs(ks, m, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaireEvacMapPairs(tail(ks), m, cons(cons(k, (m.get(k) ?? null)), acc));
  }
}

/** Inspects a value during arena evacuation, deep-copying younger-generation aobj/href allocations into outer-gen. */
/** @param {unknown} v @param {XaaeAnyList} stk @param {XaaeGenSet} deadGens @param {bigint} outerGen @param {XaaeAnyList} evst */
function xaireEvacPush(v, stk, deadGens, outerGen, evst) {
  if (al_truthy(xaireTagHeadP(v, sym("xaire-aobj")))) {
    const gen = nth(1n, v);
    const pl = nth(2n, v);
    if (deadGens.has(gen)) {
      return [null, [sym("trap"), "arena-use-after-free", ("evacuate dead arena generation " + al_str(gen))]];
    } else if ((gen > outerGen)) {
      return xaireEvacPush(pl, cons([sym("ev-aobj"), outerGen], stk), deadGens, outerGen, evst);
    } else {
      return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
    }
  } else if (al_truthy(xaireRawP(v))) {
    return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-href")))) {
    const addr = nth(1n, v);
    const htag = nth(2n, v);
    const agen = nth(2n, evst);
    const g = (agen.get(addr) ?? null);
    if ((numberp(g) && deadGens.has(g))) {
      return [null, [sym("trap"), "arena-use-after-free", ("evacuate dead arena href 0x" + xaireToHex(addr))]];
    } else if ((numberp(g) && (g > outerGen))) {
      const asize = nth(3n, evst);
      const asz = al_map_get_or(asize, addr, 8n);
      const hp = nth(1n, evst);
      const nhp = (hp + asz);
      const agen1 = ((outerGen > 0n) ? xaireRecordAllocGen(agen, hp, 0n, asz, outerGen) : agen);
      const __th_1 = asz;
      const __th_2 = mapPut(asize, hp, __th_1);
      const __th_3 = [nth(0n, evst), nhp, agen1, __th_2];
      return xaireEvacHrefStep(addr, hp, 0n, asz, htag, stk, deadGens, outerGen, __th_3);
    } else {
      return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
    }
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-clo")))) {
    const caps = nth(2n, v);
    const isBclo = (pairp(tail(tail(tail(v)))) && al_eq(nth(3n, v), sym("builtin")));
    if ((caps === null)) {
      return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
    } else {
      return xaireEvacPush(head(caps), cons([sym("ev-clo"), isBclo, nth(1n, v), null, tail(caps)], stk), deadGens, outerGen, evst);
    }
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-fut")))) {
    return xaireEvacPush(nth(1n, v), cons([sym("ev-fut")], stk), deadGens, outerGen, evst);
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-struct")))) {
    const fs = nth(2n, v);
    if ((fs === null)) {
      return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
    } else {
      return xaireEvacPush(head(fs), cons([sym("ev-struct"), 0n, nth(1n, v), null, tail(fs)], stk), deadGens, outerGen, evst);
    }
  } else if (pairp(v)) {
    return xaireEvacPush(head(v), cons([sym("ev-cons-l"), 0n, tail(v)], stk), deadGens, outerGen, evst);
  } else if (vecp(v)) {
    const xs = xaireVecToList(v);
    if ((xs === null)) {
      return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
    } else {
      return xaireEvacPush(head(xs), cons([sym("ev-vec"), 0n, null, tail(xs)], stk), deadGens, outerGen, evst);
    }
  } else if (mapp(v)) {
    const ks = mapKeys(v);
    if ((ks === null)) {
      return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
    } else {
      const kvs = xaireEvacMapPairs(ks, v, null);
      return xaireEvacPush(head(head(kvs)), cons([sym("ev-map-k"), head(kvs), tail(kvs), null], stk), deadGens, outerGen, evst);
    }
  } else {
    return xaireEvacFinish(v, stk, deadGens, outerGen, evst);
  }
}

/** Evacuates a list of escaping values (from h.arena.exit or h.catch-ret) out of dying arena generations. */
/** @param {XaaeAnyList} vals @param {XaaeGenSet} deadGens @param {bigint} outerGen @param {XaaeAnyList} evst @param {XaaeAnyList} acc */
function xaireEvacuateList(vals, deadGens, outerGen, evst, acc) {
  if ((vals === null)) {
    return [true, cons(reverse(acc), evst)];
  } else {
    const [ok, res] = xaireEvacPush(head(vals), null, deadGens, outerGen, evst);
    if ((ok === null)) {
      return [null, res];
    } else {
      return xaireEvacuateList(tail(vals), deadGens, outerGen, tail(res), cons(head(res), acc));
    }
  }
}

/**
 * Canonical formatter (tail-recursive explicit stack)
 * Formats a host f64 using canonical lowercase nan, inf, and -inf spellings for non-finite values.
 */
/** @param {number} x @returns {string} */
function xaireFmtF64(x) {
  if (al_truthy(xaireF64NanP(x))) {
    return "nan";
  } else if ((x === xaireF64Inf())) {
    return "inf";
  } else if ((x === xaireF64Ninf())) {
    return "-inf";
  } else {
    return f64ToStr(x);
  }
}

/** Joins a list of strings with a separator string using tail-recursive accumulation. */
/** @param {XaaeStrList} xs @param {string} sep @param {XaaeStrList} acc @returns {string} */
function xaireFmtListJoin(xs, sep, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const nxt = tail(xs);
    if ((nxt === null)) {
      return bytesConcat(reverse(cons(head(xs), acc)));
    } else {
      return xaireFmtListJoin(nxt, sep, cons(sep, cons(head(xs), acc)));
    }
  }
}

/** Schedules reversed map key:value entries onto the explicit formatter stack. */
/** @param {XaaePairList<unknown, unknown>} rkvs @param {XaaeFmtStk} stk @returns {XaaeFmtStk} */
function xairePushMapFmtRev(rkvs, stk) {
  if ((rkvs === null)) {
    return stk;
  } else {
    const kv = head(rkvs);
    const nxt = tail(rkvs);
    const s1 = cons(cons(1n, head(kv)), cons(cons(0n, ":"), cons(cons(1n, tail(kv)), stk)));
    if ((nxt === null)) {
      return s1;
    } else {
      return xairePushMapFmtRev(nxt, cons(cons(0n, " "), s1));
    }
  }
}

/** Decodes raw f64/f32 bit lanes of a SIMD vector into printable floats before formatting. */
/** @param {string} ety @param {XaaeAnyList} elems @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireFmtVecElems(ety, elems, acc) {
  if ((elems === null)) {
    return reverse(acc);
  } else {
    const el = head(elems);
    return xaireFmtVecElems(ety, tail(elems), cons(
      (al_equal(ety, "f64") ? xaireBitsToF64(el) : (al_equal(ety, "f32") ? xaireBits32ToF64(el) : el)),
      acc
    ));
  }
}

/** Tail-recursive explicit-stack value printer handling raw AIR values, hrefs, closures, structs, lists, vecs, and maps. */
/** @param {XaaeFmtStk} stk @param {XaaeStrList} out @returns {string} */
function xaireFmtLoop(stk, out) {
  if ((stk === null)) {
    return bytesConcat(reverse(out));
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const tag = head(top);
    const item = tail(top);
    if ((tag === 0n)) {
      return xaireFmtLoop(rem, cons(item, out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-aobj")))) {
      return xaireFmtLoop(cons(cons(1n, nth(2n, item)), rem), out);
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-i64")))) {
      return xaireFmtLoop(rem, cons(al_str(nth(1n, item)), out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-f64")))) {
      return xaireFmtLoop(rem, cons(xaireFmtF64(nth(1n, item)), out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-b1")))) {
      return xaireFmtLoop(rem, cons((al_truthy(nth(1n, item)) ? "t" : "nil"), out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-ptr")))) {
      return xaireFmtLoop(rem, cons(("#<ptr 0x" + (xaireToHex(nth(1n, item)) + ">")), out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-href")))) {
      return xaireFmtLoop(rem, cons(("#<href 0x" + (xaireToHex((nth(1n, item) + nth(2n, item))) + ">")), out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-clo")))) {
      return xaireFmtLoop(rem, cons(("#<closure " + (nth(1n, item) + ">")), out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-fut")))) {
      return xaireFmtLoop(rem, cons("#<future>", out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-hamt-fallback")))) {
      return xaireFmtLoop(rem, cons("#<hamt-fallback>", out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-struct")))) {
      const fs = nth(2n, item);
      return xaireFmtLoop(xairePushSepItems(fs, cons(cons(0n, ">"), rem)), cons(("#<struct " + (nth(1n, item) + " ")), out));
    } else if (al_truthy(xaireTagHeadP(item, sym("xaire-vec")))) {
      const es = xaireFmtVecElems(nth(1n, item), nth(2n, item), null);
      return xaireFmtLoop(xairePushSepItems(es, cons(cons(0n, ")"), rem)), cons("#(", out));
    } else if (pairp(item)) {
      const col = xaireCollectPair(item, null);
      if (((tail(col) === null) && al_truthy(xaireQuoteFormRevP(head(col))))) {
        return xaireFmtLoop(cons(cons(1n, head(head(col))), rem), cons("'", out));
      } else {
        return xaireFmtLoop(xairePushSepItems(reverse(head(col)), (
          (tail(col) === null)
            ? cons(cons(0n, ")"), rem)
            : cons(cons(0n, " . "), cons(cons(1n, tail(col)), cons(cons(0n, ")"), rem)))
        )), cons("(", out));
      }
    } else if (vecp(item)) {
      const es = xaireVecToList(item);
      return xaireFmtLoop(xairePushSepItems(es, cons(cons(0n, ")"), rem)), cons("#(", out));
    } else if (mapp(item)) {
      const ks = mapKeys(item);
      if ((ks === null)) {
        return xaireFmtLoop(rem, cons("#{}", out));
      } else {
        const kvs = xaireMapPlainPairs(item);
        return xaireFmtLoop(xairePushMapFmtRev(reverse(kvs), cons(cons(0n, "}"), rem)), cons("#{", out));
      }
    } else if (f64p(item)) {
      return xaireFmtLoop(rem, cons(xaireFmtF64(item), out));
    } else {
      return xaireFmtLoop(rem, cons(formatSexp(item), out));
    }
  }
}

/** True when reversed proper-list elements spell `(quote x)`, which the native printer abbreviates as `'x`. */
/** @param {XaaeAnyList} ritems @returns {boolean} */
function xaireQuoteFormRevP(ritems) {
  return (
    pairp(ritems) &&
    (
      pairp(tail(ritems)) &&
      (al_bool((tail(tail(ritems)) === null)) && al_eq(head(tail(ritems)), sym("quote")))
    )
  );
}

/** Walks a cons spine (unwrapping arena objects) to separate list elements from any non-nil dotted tail. */
/** @param {unknown} p @param {XaaeAnyList} acc @returns {[XaaeAnyList, unknown]} */
function xaireCollectPair(p, acc) {
  if (al_truthy(xaireTagHeadP(p, sym("xaire-aobj")))) {
    return xaireCollectPair(nth(2n, p), acc);
  } else if ((pairp(p) && (!al_truthy(xaireRawP(p))) && (!al_truthy(xaireSpecialValP(p))))) {
    return xaireCollectPair(tail(p), cons(head(p), acc));
  } else {
    return cons(acc, p);
  }
}

/** Pushes reversed items separated by space tokens onto the explicit formatter stack. */
/** @param {XaaeAnyList} ritems @param {XaaeFmtStk} stk @returns {XaaeFmtStk} */
function xairePushSepItemsRev(ritems, stk) {
  if ((ritems === null)) {
    return stk;
  } else {
    const it = head(ritems);
    const nxt = tail(ritems);
    const s1 = cons(cons(1n, it), stk);
    if ((nxt === null)) {
      return s1;
    } else {
      return xairePushSepItemsRev(nxt, cons(cons(0n, " "), s1));
    }
  }
}

/** Schedules a sequence of values onto the formatter stack in forward order with space separators. */
/** @param {XaaeAnyList} items @param {XaaeFmtStk} stk @returns {XaaeFmtStk} */
function xairePushSepItems(items, stk) {
  return xairePushSepItemsRev(reverse(items), stk);
}

/** Formats any interpreter runtime value into its canonical printable string representation. */
/** @param {unknown} v @returns {string} */
function xaireFormatVal(v) {
  return xaireFmtLoop([cons(1n, v)], null);
}

/** Kind info: (list kind-num tag) */
/** @param {string} name @returns {XaaeIntList} */
function xaireKindInfo(name) {
  if (al_equal(name, "pair")) {
    return [8n, 1n];
  } else if (al_equal(name, "string")) {
    return [16n, 2n];
  } else if (al_equal(name, "symbol")) {
    return [24n, 3n];
  } else if (al_equal(name, "closure")) {
    return [32n, 4n];
  } else if (al_equal(name, "cell")) {
    return [40n, 5n];
  } else if (al_equal(name, "bigint")) {
    return [48n, 6n];
  } else if (al_equal(name, "f64-vec")) {
    return [56n, 5n];
  } else if (al_equal(name, "ext-bytes")) {
    return [64n, 5n];
  } else if (al_equal(name, "pid")) {
    return [72n, 5n];
  } else if (al_equal(name, "f32-vec")) {
    return [88n, 5n];
  } else if (al_equal(name, "vec")) {
    return [104n, 5n];
  } else if (al_equal(name, "raw-f64-struct")) {
    return [120n, 5n];
  } else if (al_equal(name, "i64-vec")) {
    return [136n, 5n];
  } else if (al_equal(name, "raw-i64-struct")) {
    return [152n, 5n];
  } else if (al_equal(name, "map")) {
    return [168n, 5n];
  } else if (al_equal(name, "future")) {
    return [176n, 5n];
  } else if (al_equal(name, "i32-vec")) {
    return [184n, 5n];
  } else if (al_equal(name, "slice")) {
    return [200n, 5n];
  } else if (al_equal(name, "strbuf")) {
    return [208n, 5n];
  } else if (al_equal(name, "f64")) {
    return [216n, 5n];
  } else if (al_equal(name, "hnode")) {
    return [232n, 5n];
  } else if (al_equal(name, "u8-vec")) {
    return [248n, 5n];
  } else {
    return null;
  }
}

/** Maps a Thread Context (TC) slot name to its byte offset and GC-root boolean flag per the Alien runtime ABI. */
/** @param {string} name @returns {XaaeAnyList} */
function xaireTcSlotInfo(name) {
  if (al_equal(name, "base")) {
    return [0n, null];
  } else if (al_equal(name, "thread-kind")) {
    return [8n, null];
  } else if (al_equal(name, "nursery-start")) {
    return [16n, null];
  } else if (al_equal(name, "nursery-end")) {
    return [24n, null];
  } else if (al_equal(name, "nursery-size")) {
    return [32n, null];
  } else if (al_equal(name, "old-start")) {
    return [40n, null];
  } else if (al_equal(name, "old-end")) {
    return [48n, null];
  } else if (al_equal(name, "old-bump")) {
    return [56n, null];
  } else if (al_equal(name, "old-alt-start")) {
    return [64n, null];
  } else if (al_equal(name, "old-alt-end")) {
    return [72n, null];
  } else if (al_equal(name, "semi-size")) {
    return [80n, null];
  } else if (al_equal(name, "is-major")) {
    return [96n, null];
  } else if (al_equal(name, "weak-sym-head")) {
    return [104n, null];
  } else if (al_equal(name, "weak-sym-dirty")) {
    return [112n, null];
  } else if (al_equal(name, "remset-buf")) {
    return [120n, null];
  } else if (al_equal(name, "remset-count")) {
    return [128n, null];
  } else if (al_equal(name, "remset-cap")) {
    return [136n, null];
  } else if (al_equal(name, "gc-minor-cnt")) {
    return [144n, null];
  } else if (al_equal(name, "gc-major-cnt")) {
    return [152n, null];
  } else if (al_equal(name, "gc-bytes-alloc")) {
    return [160n, null];
  } else if (al_equal(name, "gc-bytes-live")) {
    return [168n, null];
  } else if (al_equal(name, "extra-argc")) {
    return [200n, null];
  } else if (al_equal(name, "catch-top")) {
    return [208n, null];
  } else if (al_equal(name, "mv-count")) {
    return [216n, null];
  } else if (al_equal(name, "mv-marker")) {
    return [224n, null];
  } else if (al_equal(name, "mv-roots")) {
    return [232n, true];
  } else if (al_equal(name, "non-main")) {
    return [272n, null];
  } else if (al_equal(name, "jit-roots")) {
    return [280n, true];
  } else if (al_equal(name, "sandbox")) {
    return [320n, null];
  } else if (al_equal(name, "jit-chain")) {
    return [400n, true];
  } else if (al_equal(name, "equal-depth")) {
    return [440n, null];
  } else if (al_equal(name, "fmt-depth")) {
    return [448n, null];
  } else if (al_equal(name, "caps-mask")) {
    return [496n, null];
  } else if (al_equal(name, "stack-limit")) {
    return [504n, null];
  } else if (al_equal(name, "extra-args")) {
    return [512n, true];
  } else if (al_equal(name, "catch-records")) {
    return [8704n, null];
  } else if (al_equal(name, "arena-stack")) {
    return [63424n, null];
  } else if (al_equal(name, "sb-stack-limit")) {
    return [65472n, null];
  } else if (al_equal(name, "root-stash")) {
    return [65480n, true];
  } else if (al_equal(name, "arena-base")) {
    return [65488n, null];
  } else if (al_equal(name, "arena-depth")) {
    return [65496n, null];
  } else if (al_equal(name, "arena-epoch")) {
    return [70112n, null];
  } else if (al_equal(name, "arena-epoch-gen")) {
    return [70120n, null];
  } else if (al_equal(name, "arena-epochs")) {
    return [72192n, null];
  } else if (al_equal(name, "errbuf")) {
    return [65536n, null];
  } else if (al_equal(name, "efw")) {
    return [66560n, null];
  } else if (al_equal(name, "ffi-saved-hp")) {
    return [70016n, null];
  } else if (al_equal(name, "ffi-saved-hl")) {
    return [70024n, null];
  } else if (al_equal(name, "ffi-host-gs")) {
    return [70032n, null];
  } else if (al_equal(name, "ffi-depth")) {
    return [70040n, null];
  } else if (al_equal(name, "ffi-last-err")) {
    return [70048n, null];
  } else if (al_equal(name, "ffi-saved-fp")) {
    return [70056n, null];
  } else if (al_equal(name, "ffi-cleanup-top")) {
    return [70064n, null];
  } else if (al_equal(name, "ffi-tramp-prev")) {
    return [70072n, null];
  } else {
    return null;
  }
}

/** Returns the qword array capacity of a named TC slot for bounds-checking indexed l.tc.load/l.tc.store. */
/** @param {string} name @returns {bigint} */
function xaireTcSlotQwords(name) {
  if (al_equal(name, "mv-roots")) {
    return 4n;
  } else if (al_equal(name, "extra-args")) {
    return 1024n;
  } else if (al_equal(name, "jit-roots")) {
    return 2n;
  } else if (al_equal(name, "sandbox")) {
    return 10n;
  } else if (al_equal(name, "catch-records")) {
    return 6836n;
  } else if (al_equal(name, "arena-stack")) {
    return 256n;
  } else if (al_equal(name, "arena-epochs")) {
    return 64n;
  } else if (al_equal(name, "errbuf")) {
    return 128n;
  } else if (al_equal(name, "efw")) {
    return 8n;
  } else if ((!(xaireTcSlotInfo(name) === null))) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Computes the 3-bit Alien runtime tag (0..7, or -1 for raw values) of a dereferenced value for (tag N) fact checks. */
/** @param {unknown} v @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem */
function xaireValTag(v, deadGens, mem) {
  const [ok, dv] = xaireDeref(v, deadGens);
  if ((ok === null)) {
    return [null, dv];
  } else {
    return [true, (al_truthy(xaireRawP(dv)) ? -1n : (al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) ? nth(2n, dv) : (al_truthy(xaireFixnumP(dv)) ? 0n : (numberp(dv) ? 6n : ((dv === null) ? 7n : (stringp(dv) ? 2n : (symbolp(dv) ? 3n : (al_truthy(xaireTagHeadP(dv, sym("xaire-clo"))) ? 4n : (al_truthy(xaireTagHeadP(dv, sym("xaire-fut"))) ? 5n : (al_truthy(xaireTagHeadP(dv, sym("xaire-struct"))) ? 5n : (al_truthy(xaireTagHeadP(dv, sym("xaire-hamt-fallback"))) ? 5n : (pairp(dv) ? 1n : ((vecp(dv) ||
      mapp(dv) ||
      f64p(dv) ||
      (dv instanceof Float64Array) ||
      (dv instanceof Float32Array) ||
      Array.isArray(dv) ||
      (dv instanceof Int32Array) ||
      (dv instanceof Uint8Array) ||
      al_truthy(slicep(dv)) ||
      al_truthy(strbufp(dv)) ||
      al_truthy(pidp(dv)) ||
      al_truthy(futurep(dv))) ? 5n : -1n)))))))))))))];
  }
}

/** Reads the masked object-kind subtag (bits 3..7) from an AIR-L heap object's header word at its base address. */
/** @param {unknown} addr @param {XaaeMemMap} mem */
function xaireHrefHdrKind(addr, mem) {
  const w = (mem.get(addr) ?? null);
  if ((w === null)) {
    return null;
  } else if (al_truthy(xaireTagHeadP(w, sym("wraw")))) {
    return (al_mod(nth(1n, w), 256n) & 248n);
  } else if (numberp(w)) {
    return (al_mod(w, 256n) & 248n);
  } else {
    return null;
  }
}

/** Recognizes special guard categories (fix, nil, number, list) alongside heap-header kinds. */
/** @param {unknown} k @returns {boolean} */
function xaireGuardKindP(k) {
  return (
    stringp(k) &&
    (
      al_bool((!(xaireKindInfo(k) === null))) ||
      (al_equal(k, "fix") || (al_equal(k, "nil") || (al_equal(k, "number") || al_equal(k, "list"))))
    )
  );
}

/** Checks whether a dereferenced value or heap href matches an AIR kind name (fix, nil, number, list, pair, vec, etc.). */
/** @param {unknown} v @param {string} kname @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem */
function xaireValIsKindP(v, kname, deadGens, mem) {
  const [ok, dv] = xaireDeref(v, deadGens);
  if ((ok === null)) {
    return [null, dv];
  } else if (al_equal(kname, "fix")) {
    return [true, xaireFixnumP(dv)];
  } else if (al_equal(kname, "nil")) {
    return [true, al_bool((dv === null))];
  } else if (al_equal(kname, "number")) {
    return [true, (al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) ? (() => {
      const tg = nth(2n, dv);
      const hk = xaireHrefHdrKind(nth(1n, dv), mem);
      return (al_bool((tg === 6n)) || (al_bool((tg === 5n)) && (numberp(hk) && al_bool((hk === 216n)))));
    })() : (numberp(dv) || f64p(dv)))];
  } else if (al_equal(kname, "list")) {
    return [true, (al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) ? al_bool((nth(2n, dv) === 1n)) : (
      al_bool((dv === null)) ||
      (
        pairp(dv) &&
        (al_bool((!al_truthy(xaireRawP(dv)))) && al_bool((!al_truthy(xaireSpecialValP(dv)))))
      )
    ))];
  } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-href")))) {
    const ki = xaireKindInfo(kname);
    const addr = nth(1n, dv);
    const tg = nth(2n, dv);
    const hk = xaireHrefHdrKind(addr, mem);
    return [true, (
      al_equal(kname, "vec")
        ? (
          al_bool((tg === 5n)) &&
          (numberp(hk) && (al_bool((hk === 104n)) || (al_bool((hk === 120n)) || al_bool((hk === 152n)))))
        )
        : (
          al_bool((!(ki === null))) &&
          (al_bool((tg === nth(1n, ki))) && (numberp(hk) && al_bool((hk === nth(0n, ki)))))
        )
    )];
  } else {
    return [true, (al_truthy(xaireRawP(dv)) ? null : (al_equal(kname, "pair") ? (pairp(dv) && al_bool((!al_truthy(xaireSpecialValP(dv))))) : (al_equal(kname, "string") ? stringp(dv) : (al_equal(kname, "symbol") ? (al_bool((!(dv === null))) && symbolp(dv)) : (al_equal(kname, "closure") ? xaireTagHeadP(dv, sym("xaire-clo")) : (al_equal(kname, "bigint") ? (numberp(dv) && al_bool((!al_truthy(xaireFixnumP(dv))))) : (al_equal(kname, "f64-vec") ? al_bool((dv instanceof Float64Array)) : (al_equal(kname, "pid") ? pidp(dv) : (al_equal(kname, "f32-vec") ? al_bool((dv instanceof Float32Array)) : (al_equal(kname, "vec") ? (
      vecp(dv)
        ? true
        : (
          al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))
            ? (
              al_equal(nth(1n, dv), "vec") ||
              (al_equal(nth(1n, dv), "raw-f64-struct") || al_equal(nth(1n, dv), "raw-i64-struct"))
            )
            : null
        )
    ) : (al_equal(kname, "raw-f64-struct") ? (
      al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))
        ? al_equal(nth(1n, dv), "raw-f64-struct")
        : null
    ) : (al_equal(kname, "i64-vec") ? al_bool(Array.isArray(dv)) : (al_equal(kname, "raw-i64-struct") ? (
      al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))
        ? al_equal(nth(1n, dv), "raw-i64-struct")
        : null
    ) : (al_equal(kname, "map") ? mapp(dv) : (al_equal(kname, "future") ? al_or(futurep(dv), () => xaireTagHeadP(dv, sym("xaire-fut"))) : (al_equal(kname, "i32-vec") ? al_bool((dv instanceof Int32Array)) : (al_equal(kname, "slice") ? slicep(dv) : (al_equal(kname, "strbuf") ? strbufp(dv) : (al_equal(kname, "f64") ? f64p(dv) : (al_equal(kname, "u8-vec") ? al_bool((dv instanceof Uint8Array)) : (al_equal(kname, "cell") ? (al_truthy(xaireTagHeadP(dv, sym("xaire-struct"))) ? al_equal(nth(1n, dv), "cell") : null) : (al_equal(kname, "hnode") ? (al_truthy(xaireTagHeadP(dv, sym("xaire-struct"))) ? al_equal(nth(1n, dv), "hnode") : null) : (al_equal(kname, "ext-bytes") ? (al_truthy(xaireTagHeadP(dv, sym("xaire-struct"))) ? al_equal(nth(1n, dv), "ext-bytes") : null) : null)))))))))))))))))))))))];
  }
}

/** Computes logical length of a collection, string, struct, href, or list for dynamic (len-of ...) fact verification. */
/** @param {unknown} v @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem */
function xaireValLen(v, deadGens, mem) {
  const [ok, dv] = xaireDeref(v, deadGens);
  if ((ok === null)) {
    return [null, dv];
  } else if (vecp(dv)) {
    return [true, al_len(dv)];
  } else if (stringp(dv)) {
    return [true, al_len(dv)];
  } else if (mapp(dv)) {
    return [true, xaireMapCount(dv)];
  } else if ((dv instanceof Float64Array)) {
    return [true, al_len(dv)];
  } else if ((dv instanceof Float32Array)) {
    return [true, al_len(dv)];
  } else if (Array.isArray(dv)) {
    return [true, al_len(dv)];
  } else if ((dv instanceof Int32Array)) {
    return [true, al_len(dv)];
  } else if ((dv instanceof Uint8Array)) {
    return [true, al_len(dv)];
  } else if (al_truthy(slicep(dv))) {
    return [true, al_len(dv)];
  } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
    return [true, xaireListLen(nth(2n, dv))];
  } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (!(mem === null)))) {
    const addr = nth(1n, dv);
    const htag = nth(2n, dv);
    if ((htag === 1n)) {
      const [okl, rlen] = xaireRtListLength(dv, deadGens, mem, 0n);
      if ((okl === null)) {
        return [null, rlen];
      } else {
        return [true, head(rlen)];
      }
    } else if ((htag === 5n)) {
      const hk = xaireHrefHdrKind(addr, mem);
      if ((al_equal(hk, 104n) ||
        al_equal(hk, 168n) ||
        al_equal(hk, 56n) ||
        al_equal(hk, 88n) ||
        al_equal(hk, 136n) ||
        al_equal(hk, 184n) ||
        al_equal(hk, 248n))) {
        return [true, xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"))];
      } else if ((al_equal(hk, 120n) || al_equal(hk, 152n))) {
        return [true, al_div((xaireHrefTotb(addr, mem) - 8n), 8n)];
      } else if (al_equal(hk, 200n)) {
        return [true, xaireUnwrapInt(xaireMemLoad(mem, (addr + 24n), "i64"))];
      } else {
        return [true, null];
      }
    } else {
      return [true, null];
    }
  } else if ((pairp(dv) && (!al_truthy(xaireRawP(dv))) && (!al_truthy(xaireSpecialValP(dv))))) {
    return xaireListLenDeref(dv, deadGens, 0n);
  } else if ((dv === null)) {
    return [true, 0n];
  } else {
    return [true, null];
  }
}

/** Marks an unbound SSA slot without confusing it with a bound AIR nil value. */
function xaireMissingOperand() {
  return null;
}

/** Looks up an SSA variable by name in the register-file vector via its slot-map at index 1. */
/** @param {XaaeEnvMap} env @param {string} nm @returns {unknown} */
function xaireEnvGetByName(env, nm) {
  if (vecp(env)) {
    const sl = al_map_get_or(al_at(env, 1n), nm, -1n);
    if ((sl >= 2n)) {
      return al_at(env, sl);
    } else {
      return xaireMissingOperand;
    }
  } else {
    return al_map_get_or(env, nm, xaireMissingOperand);
  }
}

/** Dynamically verifies a single AIR §4.2 fact (fix, nonzero, kind, tag, range, len-of, len-lin, shape) under --check-facts. */
/** @param {unknown} v @param {unknown} fact @param {XaaeEnvMap} env @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {string} ctx */
function xaireCheckFact(v, fact, env, deadGens, mem, ctx) {
  const [ok0, dv] = xaireDeref(v, deadGens);
  if ((ok0 === null)) {
    return [null, dv];
  } else if (stringp(fact)) {
    if (al_equal(fact, "fix")) {
      if (al_truthy(xaireFixnumP(dv))) {
        return [true, null];
      } else {
        return [null, [sym("fact-fail"), (ctx + ": expected fix, got " + xaireFormatVal(v))]];
      }
    } else if (al_equal(fact, "nonzero")) {
      const nv = xaireUnwrapStrictInt(dv);
      const fv = xaireUnwrapF64(dv);
      if (numberp(nv)) {
        if ((!(nv === 0n))) {
          return [true, null];
        } else {
          return [null, [sym("fact-fail"), (ctx + ": expected nonzero, got 0")]];
        }
      } else if (f64p(fv)) {
        if ((!(fv === f64(0n)))) {
          return [true, null];
        } else {
          return [null, [sym("fact-fail"), (ctx + ": expected nonzero f64, got 0.0")]];
        }
      } else {
        return [null, [sym("fact-fail"), (ctx + ": nonzero on non-numeric " + xaireFormatVal(v))]];
      }
    } else {
      return [true, null];
    }
  } else if (pairp(fact)) {
    const hd = head(fact);
    if (al_equal(hd, "kind")) {
      const k = nth(1n, fact);
      const [ok, res] = xaireValIsKindP(dv, k, deadGens, mem);
      if ((ok === null)) {
        return [null, res];
      } else if (al_truthy(res)) {
        return [true, null];
      } else {
        return [null, [sym("fact-fail"), (ctx + ": expected (kind " + (k + ("), got " + xaireFormatVal(v))))]];
      }
    } else if (al_equal(hd, "tag")) {
      const tg = nth(1n, fact);
      const [ok, actual] = xaireValTag(dv, deadGens, mem);
      if ((ok === null)) {
        return [null, actual];
      } else if ((actual === tg)) {
        return [true, null];
      } else {
        return [null, [sym("fact-fail"), (ctx + ": expected (tag " + (al_str(tg) + ("), got tag " + al_str(actual))))]];
      }
    } else if (al_equal(hd, "range")) {
      const lo = nth(1n, fact);
      const hi = nth(2n, fact);
      const nv = xaireUnwrapStrictInt(dv);
      if ((numberp(nv) && (nv >= lo) && (nv <= hi))) {
        return [true, null];
      } else {
        return [null, [
          sym("fact-fail"),
          (ctx + ": expected (range " + (al_str(lo) + (" " + (al_str(hi) + ("), got " + xaireFormatVal(v))))))
        ]];
      }
    } else if (al_equal(hd, "len-of")) {
      const tname = nth(1n, fact);
      const nv = xaireUnwrapStrictInt(dv);
      const tv = xaireEnvGetByName(env, tname);
      if (al_eq(tv, xaireMissingOperand)) {
        return [null, [sym("fact-fail"), (ctx + ": len-of target not in scope: " + tname)]];
      } else {
        const [ok, tlen] = xaireValLen(tv, deadGens, mem);
        if ((ok === null)) {
          return [null, tlen];
        } else if ((numberp(nv) && numberp(tlen) && (nv === tlen))) {
          return [true, null];
        } else {
          return [null, [
            sym("fact-fail"),
            (ctx + ": expected (len-of " + (tname + (")=" + (al_str(tlen) + (", got " + xaireFormatVal(v))))))
          ]];
        }
      }
    } else if (al_equal(hd, "len-is")) {
      const k = nth(1n, fact);
      const [ok, l] = xaireValLen(v, deadGens, mem);
      if ((ok === null)) {
        return [null, l];
      } else if ((numberp(l) && (l === k))) {
        return [true, null];
      } else {
        return [null, [sym("fact-fail"), (ctx + ": expected (len-is " + (al_str(k) + ("), got " + al_str(l))))]];
      }
    } else if (al_equal(hd, "len-class")) {
      return [true, null];
    } else if (al_equal(hd, "len-lin")) {
      return xaireCheckLenLin(v, fact, env, deadGens, mem, ctx);
    } else if (al_equal(hd, "shape")) {
      return xaireCheckShape(dv, al_str(nth(1n, fact)), ctx);
    } else {
      return [true, null];
    }
  } else {
    return [true, null];
  }
}

/** Exact `K + sum C*len(P)` of the `(C P)` peer terms `ts` of a `len-lin` fact in `env`, or `(values nil err)`. */
/** @param {unknown} ts @param {unknown} acc @param {XaaeEnvMap} env @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {string} ctx */
function xaireLenLinRhs(ts, acc, env, deadGens, mem, ctx) {
  if ((ts === null)) {
    return [true, acc];
  } else {
    const pn = al_str(nth(1n, head(ts)));
    const pv = xaireEnvGetByName(env, pn);
    if (al_eq(pv, xaireMissingOperand)) {
      return [null, [sym("fact-fail"), (ctx + ": len-lin peer not in scope: " + pn)]];
    } else {
      const [ok, l] = xaireValLen(pv, deadGens, mem);
      if ((ok === null)) {
        return [null, l];
      } else if ((!numberp(l))) {
        return [null, [sym("fact-fail"), (ctx + ": len-lin peer " + (pn + " has no length"))]];
      } else {
        return xaireLenLinRhs(tail(ts), (acc + (nth(0n, head(ts)) * l)), env, deadGens, mem, ctx);
      }
    }
  }
}

/** Dynamically verifies a W13-C `(len-lin K (C P) ...)` claim under --check-facts with exact arithmetic. */
/** @param {unknown} v @param {unknown} fact @param {XaaeEnvMap} env @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {string} ctx */
function xaireCheckLenLin(v, fact, env, deadGens, mem, ctx) {
  const [ok, l] = xaireValLen(v, deadGens, mem);
  if ((ok === null)) {
    return [null, l];
  } else {
    const [okr, rhs] = xaireLenLinRhs(tail(tail(fact)), nth(1n, fact), env, deadGens, mem, ctx);
    if ((okr === null)) {
      return [null, rhs];
    } else if ((numberp(l) && (l === rhs))) {
      return [true, null];
    } else {
      return [null, [sym("fact-fail"), (ctx + ": expected len-lin length " + (al_str(rhs) + (", got " + al_str(l))))]];
    }
  }
}

/** Dynamically verifies a W13-C `(shape NAME)` claim: the value is a struct whose name (or slot-0 symbol) is `NAME`. */
/** @param {unknown} dv @param {string} nm @param {string} ctx */
function xaireCheckShape(dv, nm, ctx) {
  const ok = (al_truthy(xaireTagHeadP(dv, sym("xaire-struct"))) ? al_equal(al_str(nth(1n, dv)), nm) : ((vecp(dv) && (al_len(dv) > 0n)) ? (() => {
    const s0 = al_str(al_vec_ref(dv, 0n));
    return (al_equal(s0, nm) || al_equal(s0, ("__struct_" + nm)));
  })() : null));
  if (al_truthy(ok)) {
    return [true, null];
  } else {
    return [null, [sym("fact-fail"), (ctx + ": expected (shape " + (nm + ("), got " + xaireFormatVal(dv))))]];
  }
}

/** Checks a list of AIR facts against a value, halting on the first fact-fail or dead-arena trap. */
/** @param {unknown} v @param {XaaeAnyList} facts @param {XaaeEnvMap} env @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {string} ctx */
function xaireCheckFactsList(v, facts, env, deadGens, mem, ctx) {
  if ((facts === null)) {
    return [true, null];
  } else {
    const [ok, err] = xaireCheckFact(v, head(facts), env, deadGens, mem, ctx);
    if ((ok === null)) {
      return [null, err];
    } else {
      return xaireCheckFactsList(v, tail(facts), env, deadGens, mem, ctx);
    }
  }
}

