// [Alien pure view (js) | 216 fns, 0 structs | 6 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_list_head_or(xs, d) { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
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

/** List of strings (escaped chunks, formatted lines, exports, CLI argv, suite names). */
/** @typedef {readonly string[]} XaeStrList */

/** List of symbols (builtin names, parameter lists, symbol key lists). */
/** @typedef {readonly string[]} XaeSymList */

/** Set of string keys (type params, alias DFS sets, module export/def sets, lexical shadow sets). */
/** @typedef {ReadonlyMap<string, boolean>} XaeStrSet */

/** String-to-string lookup table (module privacy maps). */
/** @typedef {ReadonlyMap<string, string>} XaeStrMap */

/** String-to-integer lookup table (module type-arity maps, macro gensym ownership maps). */
/** @typedef {ReadonlyMap<string, bigint>} XaeStrIntMap */

/** Symbol-keyed table holding arbitrary evaluator values (global bindings, struct/type registry). */
/** @typedef {ReadonlyMap<string, unknown>} XaeSymMap */

/** Pair of strings (module prefix and local name). */
/** @typedef {[string, string]} XaeStrPair */

/** Lexical environment association list mapping bound symbols to runtime values. */
/** @typedef {readonly [string, unknown][]} XaeLenv */

/** Token stream or iterative formatter work stack of tagged items (tag-code . payload). */
/** @typedef {readonly [bigint, unknown][]} XaeTaggedList */

/** Interpreted callable (closure, builtin, or future) represented as a 0-arg descriptor thunk. */
/** @typedef {(() => readonly unknown[])} XaeCallable */

/** Result pair from high-level try helpers: (ok-bool . value-or-error-msg). */
/** @typedef {[boolean, unknown]} XaeTryRes */

/** Polymorphic predicate function type used by higher-order list helpers. */
/** @template A @typedef {((a0: A) => boolean)} XaePred */

/** Unforgeable marker tagging normal return values inside catch-return envelopes. */
function xaeOkSentinel() {
  return null;
}

/** Unforgeable marker tagging (return-val ...) unwind envelopes inside catch-return. */
function xaeRetSentinel() {
  return null;
}

/** Unforgeable marker tagging raised runtime errors across catch-return boundaries. */
function xaeErrSentinel() {
  return null;
}

/** Unforgeable cons-head marker distinguishing packed multi-values from ordinary lists. */
function xaeMvSentinel() {
  return null;
}

/** Unforgeable cons-head marker tagging a lambda's single `-> T` return guard, distinct from (mv ...) slot guards. */
function xaeLamRetTag() {
  return null;
}

/** Unforgeable vector-slot-0 marker identifying interpreted future thunks. */
function xaeFutureSentinel() {
  return null;
}

/** Unforgeable vector-slot-0 marker distinguishing genuine unboxed raw-struct instances from plain boxed vectors. */
function xaeRawStructTag() {
  return null;
}

/** Unforgeable vector-slot-0 marker distinguishing maps carrying NaN-containing keys from plain boxed vectors. */
function xaeNanMapTag() {
  return null;
}

/** Wraps an inner struct vector (#(__struct_name f1 ... fn)) as a genuine unboxed raw-i64 or raw-f64 struct instance. */
/** @param {string} rkind @param {readonly unknown[]} inner @returns {readonly unknown[]} */
function xaeMakeRawStruct(rkind, inner) {
  return [xaeRawStructTag, rkind, inner];
}

/** Recognizes genuine unboxed raw-struct instances without matching user-forged boxed vectors. */
/** @returns {boolean} */
function xaeRawStructP(v) {
  return (vecp(v) && (al_bool((al_len(v) === 3n)) && al_eq(al_at(v, 0n), xaeRawStructTag)));
}

/** Returns the raw-struct kind ('raw-i64 or 'raw-f64) stored on a genuine raw-struct wrapper. */
/** @param {readonly unknown[]} v @returns {string} */
function xaeRawStructRkind(v) {
  return al_at(v, 1n);
}

/** Returns the inner #(__struct_name f1 ... fn) payload vector of a genuine raw-struct wrapper. */
/** @param {readonly unknown[]} v @returns {readonly unknown[]} */
function xaeRawStructInner(v) {
  return al_at(v, 2n);
}

/** Wraps a base host map and a non-empty list of (key . val) entries whose keys contain IEEE NaN. */
/** @param {ReadonlyMap<unknown, unknown>} base @param {readonly unknown[]} nans @returns {readonly unknown[]} */
function xaeMakeNanMap(base, nans) {
  return [xaeNanMapTag, base, nans];
}

/** Recognizes wrapped maps carrying NaN-containing keys without matching user-forged boxed vectors. */
/** @returns {boolean} */
function xaeNanMapP(v) {
  return (vecp(v) && (al_bool((al_len(v) === 3n)) && al_eq(al_at(v, 0n), xaeNanMapTag)));
}

/** Returns the non-NaN host map inside a wrapped nan-map. */
/** @param {readonly unknown[]} v @returns {ReadonlyMap<unknown, unknown>} */
function xaeNanMapBase(v) {
  return al_at(v, 1n);
}

/** Returns the (key . val) list of NaN-key entries inside a wrapped nan-map. */
/** @param {readonly unknown[]} v @returns {readonly unknown[]} */
function xaeNanMapEntries(v) {
  return al_at(v, 2n);
}

/** Recognizes any user map value (native host map or wrapped nan-map). */
/** @returns {boolean} */
function xaeMapp(v) {
  return (mapp(v) ? true : xaeNanMapP(v));
}

/** Recognizes any user vector value (boxed vec or raw-struct wrapper, excluding wrapped nan-maps). */
/** @returns {boolean} */
function xaeVecp(v) {
  return (vecp(v) && al_bool((!al_truthy(xaeNanMapP(v)))));
}

/** Recognizes a plain boxed vector (excluding raw-struct wrappers and wrapped nan-maps). */
/** @returns {boolean} */
function xaePlainVecP(v) {
  return (vecp(v) && (al_bool((!al_truthy(xaeRawStructP(v)))) && al_bool((!al_truthy(xaeNanMapP(v))))));
}

/** Returns the total entry count of a native host map or wrapped nan-map. */
/** @returns {bigint} */
function xaeMapLenVal(m) {
  if (al_truthy(xaeNanMapP(m))) {
    return al_wrap((al_len(xaeNanMapBase(m)) + al_len(xaeNanMapEntries(m))));
  } else {
    return al_len(m);
  }
}

/** Returns the underlying payload vector for either a genuine raw-struct wrapper or a plain boxed vec. */
/** @param {readonly unknown[]} v @returns {readonly unknown[]} */
function xaeVecUnwrap(v) {
  if (al_truthy(xaeRawStructP(v))) {
    return al_at(v, 2n);
  } else {
    return v;
  }
}

/** Unwinds evaluation to the enclosing evaluator boundary with an error envelope. */
/** @param {string} msg @returns {unknown} */
function xaeRaise(msg) {
  throw cons(xaeErrSentinel, msg);
}

/**
 * Errors the compiled runtime reports WITHOUT a trailing newline (user (error ...) and parse-lisp errors): xa-try must return
 * exactly the same string as compiled code, so these are carried as #(nonl msg) and unwrapped at the boundaries.
 */
/** @param {string} msg @returns {unknown} */
function xaeRaiseNonl(msg) {
  throw cons(xaeErrSentinel, [sym("nonl"), msg]);
}

/** Unwraps the raw error string from either a plain message or a #(nonl msg) wrapper. */
function xaeErrText(m) {
  if (vecp(m)) {
    return al_at(m, 1n);
  } else {
    return m;
  }
}

/** Recognizes packed multi-value envelopes produced by (values ...) with 2+ results. */
/** @returns {boolean} */
function xaeMvp(v) {
  return (pairp(v) && al_eq(head(v), xaeMvSentinel));
}

/** Truncates a multi-value envelope to its primary (first) value for single-value contexts. */
function xaeSingle(v) {
  if ((pairp(v) && al_eq(head(v), xaeMvSentinel))) {
    return al_list_head_or(tail(v), null);
  } else {
    return v;
  }
}

/** Checks whether an integer fits in Alien's signed 61-bit tagged fixnum range (O(1) tag check). */
function xaeFix61p(n) {
  return fixnump(n);
}

/** Inline single-value extraction macro avoiding function-call overhead on non-pair values. */
// macro
function xaeSingleM(v) {
  return [sym("let"), [[sym("_v#"), v]], [sym("if"), [sym("and"), [sym("pairp"), sym("_v#")], [sym("eq"), [sym("car"), sym("_v#")], sym("xae-mv-sentinel")]], [sym("list-head-or"), [sym("cdr"), sym("_v#")], null], sym("_v#")]];
}

/** Inline recursion-depth cap check macro avoiding non-inlined helper calls on every expression. */
// macro
function xaeDepthLimitM(d, genv) {
  return [sym("and"), [sym("fx>="), d, 2500n], [sym("or"), [sym("fx>="), d, 12000n], [sym("at"), genv, 4n]]];
}

/** Wraps an arbitrary-precision integer modulo 2^61 into signed 61-bit fixnum range. */
function xaeToFix61(n) {
  if (al_truthy(xaeFix61p(n))) {
    return n;
  } else {
    const m = al_mod(n, 2305843009213693952n);
    if ((m >= 1152921504606846976n)) {
      return (m - 2305843009213693952n);
    } else {
      return m;
    }
  }
}

/**
 * Interpreted closures and builtins are represented as native 0-arg pure closures
 * returning a descriptor vector, so native functionp/vecp/pairp/mapp/pidp/eq/equal
 * all behave with 100% exact parity without tag collisions or escaping effects.
 * True when tail expression `e` cannot perform a tail call to a user closure (assuming hot builtins are unshadowed).
 */
// local
/** @returns {boolean} */
function xaeExprNoTcP(e) {
  if ((!pairp(e))) {
    return true;
  } else if ((!symbolp(head(e)))) {
    return null;
  } else {
    switch (head(e)) {
      case sym("+"):
      case sym("-"):
      case sym("*"):
      case sym("="):
      case sym("<"):
      case sym(">"):
      case sym("<="):
      case sym(">="):
      case sym("fx+"):
      case sym("fx-"):
      case sym("fx*"):
      case sym("fx="):
      case sym("fx<"):
      case sym("fx>"):
      case sym("fx<="):
      case sym("fx>="):
      case sym("f64+"):
      case sym("f64-"):
      case sym("cons"):
      case sym("car"):
      case sym("cdr"):
      case sym("cadr"):
      case sym("cddr"):
      case sym("list"):
      case sym("null"):
      case sym("not"):
      case sym("eq"):
      case sym("equal"):
      case sym("numberp"):
      case sym("symbolp"):
      case sym("pairp"):
      case sym("stringp"):
      case sym("quote"):
      {
        return true;
      }
      case sym("if"):
      {
        return (
          pairp(tail(e))
            ? (
              pairp(tail(tail(e)))
                ? (
                  al_truthy(xaeExprNoTcP(head(tail(tail(e)))))
                    ? (
                      (tail(tail(tail(e))) === null)
                        ? true
                        : (
                          pairp(tail(tail(tail(e))))
                            ? ((tail(tail(tail(tail(e)))) === null) ? xaeExprNoTcP(head(tail(tail(tail(e))))) : null)
                            : null
                        )
                    )
                    : null
                )
                : null
            )
            : null
        );
      }
      default:
      {
        return null;
      }
    }
  }
}

/** True when the last expression of implicit progn `body` cannot tail-call a user closure. */
// local
/** @returns {boolean} */
function xaeBodyNoTcP(body) {
  if ((!pairp(body))) {
    return true;
  } else if ((tail(body) === null)) {
    return xaeExprNoTcP(head(body));
  } else {
    return xaeBodyNoTcP(tail(body));
  }
}

/**
 * Precomputes closure dispatch bitmask: bit0=has-contracts, bit1=has-ptypes, bit2=has-ret-type,
 * bit4=is-variadic, bit6=has-length-guards, bit7=body-no-tail-call (bit3=typed-lambda, bit5=shadows-hot-bi).
 */
/** @param {bigint} restIdx @returns {bigint} */
function xaeCloFlags(reqs, ens, decs, ptypes, rt, restIdx) {
  const f0 = (((!(reqs === null)) || (!(ens === null)) || (!(decs === null))) ? 1n : 0n);
  const f1 = ((!(ptypes === null)) ? (f0 | 2n) : f0);
  const hasRt = (
    al_bool((!(rt === null))) &&
    (al_equal(rt, "any") || (al_equal(rt, "bool") || al_bool((!al_truthy(xaePtTrivialP(rt))))))
  );
  const f2 = (al_truthy(hasRt) ? (f1 | 4n) : f1);
  const f3 = ((restIdx >= 0n) ? (f2 | 16n) : f2);
  if ((((!(ptypes === null)) || al_truthy(hasRt)) &&
    (al_truthy(xaeT21SigHasLinP(ptypes, rt)) ||
      al_truthy(xaeT12AnyLenvarP(ptypes)) ||
      al_truthy(xaeT12LenvarPtP(rt))))) {
    return (f3 | 64n);
  } else {
    return f3;
  }
}

/** Checks whether any symbol in a parameter or variable list shadows a hot builtin eligible for direct dispatch. */
// local
/** @returns {boolean} */
function xaeAnyHotBiP(xs) {
  if (pairp(xs)) {
    if ((symbolp(head(xs)) && al_truthy(xaeHotBiP(head(xs))))) {
      return true;
    } else {
      return xaeAnyHotBiP(tail(xs));
    }
  } else if (symbolp(xs)) {
    return xaeHotBiP(xs);
  } else {
    return null;
  }
}

/** Checks whether any lexical binding prefix between `nlenv` and `stop` shadows a hot builtin. */
// local
/** @returns {boolean} */
function xaeLenvHasHotBiP(nlenv, stop) {
  if (((nlenv === null) || al_eq(nlenv, stop))) {
    return null;
  } else if ((symbolp(head(head(nlenv))) && al_truthy(xaeHotBiP(head(head(nlenv)))))) {
    return true;
  } else {
    return xaeLenvHasHotBiP(tail(nlenv), stop);
  }
}

/** Marks `genv` slot 16 (`hot-redef`) when `sym` shadows a hot builtin so fast dispatch falls back cleanly. */
// local
/** @param {string} sym_2 @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeGenvMarkHotIf(sym_2, genv) {
  if (((xaeGenvHotRedef(genv) === 0n) && al_truthy(xaeHotBiP(sym_2)))) {
    return mapPut(genv, 16n, 1n);
  } else {
    return genv;
  }
}

/**
 * Builds an interpreted closure carrying contracts, type guards, and optional &rest index in a uniform 14-slot vector
 * whose last slot is the declared capability mask the call narrows the capability context to (-1: no narrowing).
 */
/** @param {XaeLenv} lenv @param {readonly unknown[]} genv @param {bigint} restIdx @returns {XaeCallable} */
function xaeMakeCloTrc(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, restIdx, caps) {
  const f0 = xaeCloFlags(reqs, ens, decs, ptypes, rt, restIdx);
  const f1 = ((al_truthy(xaeAnyHotBiP(params)) || al_truthy(xaeLenvHasHotBiP(lenv, null))) ? (f0 | 32n) : f0);
  const f2 = (((!((f1 & 4n) === 0n)) && al_truthy(xaeBodyNoTcP(body))) ? (f1 | 128n) : f1);
  const desc = [sym("xae-clo"), params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, f2, restIdx, caps];
  return (() => {
    return desc;
  });
}

/** Builds an interpreted closure that keeps its caller's capability context (impl methods, accessors, wrappers). */
/** @param {XaeLenv} lenv @param {readonly unknown[]} genv @param {bigint} restIdx @returns {XaeCallable} */
function xaeMakeCloTr(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, restIdx) {
  return xaeMakeCloTrc(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, restIdx, -1n);
}

/** Builds a non-variadic interpreted closure carrying contracts plus parameter/return runtime type guards. */
/** @param {XaeLenv} lenv @param {readonly unknown[]} genv @returns {XaeCallable} */
function xaeMakeCloT(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt) {
  return xaeMakeCloTr(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, -1n);
}

/**
 * Builds an anonymous `lambda` closure: flags bit 3 (8) marks a typed lambda, whose parameter guards fail with compiled
 * code's lambda-specific message (a def may itself be named |<lambda>|, so the name cannot tell them apart). A lambda
 * keeps the capability context of whoever calls it, as its latent effects are charged to that caller.
 */
/** @param {XaeLenv} lenv @param {readonly unknown[]} genv @param {bigint} restIdx @returns {XaeCallable} */
function xaeMakeLamClo(params, body, lenv, genv, ptypes, rt, restIdx) {
  const f0 = xaeCloFlags(null, null, null, ptypes, rt, restIdx);
  const f1 = ((ptypes === null) ? f0 : (f0 | 8n));
  const f2 = ((al_truthy(xaeAnyHotBiP(params)) || al_truthy(xaeLenvHasHotBiP(lenv, null))) ? (f1 | 32n) : f1);
  const desc = [
    sym("xae-clo"),
    params,
    body,
    lenv,
    genv,
    "<lambda>",
    null,
    null,
    null,
    ptypes,
    rt,
    f2,
    restIdx,
    -1n
  ];
  return (() => {
    return desc;
  });
}

/** Builds an interpreted closure with requires, ensures, and decreases contracts (no runtime type guards). */
/** @param {XaeLenv} lenv @param {readonly unknown[]} genv @returns {XaeCallable} */
function xaeMakeCloCd(params, body, lenv, genv, name, reqs, ens, decs) {
  return xaeMakeCloT(params, body, lenv, genv, name, reqs, ens, decs, null, null);
}

/** Builds an interpreted closure with requires/ensures contracts and no decreases or type guards. */
/** @param {XaeLenv} lenv @param {readonly unknown[]} genv @returns {XaeCallable} */
function xaeMakeCloC(params, body, lenv, genv, name, reqs, ens) {
  return xaeMakeCloCd(params, body, lenv, genv, name, reqs, ens, null);
}

/** Builds a plain interpreted closure with no contracts or runtime type annotations. */
/** @param {XaeLenv} lenv @param {readonly unknown[]} genv @returns {XaeCallable} */
function xaeMakeClo(params, body, lenv, genv, name) {
  return xaeMakeCloC(params, body, lenv, genv, name, null, null);
}

/** Wraps a builtin name in a zero-arg descriptor closure for uniform functionp/eq parity. */
/** @param {string} bname @returns {XaeCallable} */
function xaeMakeBuiltin(bname) {
  const desc = [sym("xae-builtin"), bname];
  return (() => {
    return desc;
  });
}

/**
 * Wraps an unboxed raw-struct constructor descriptor so user code cannot forge raw struct instances via vec;
 * `reqs` carries the declared field invariants, checked under --check-contracts like any other requires clause.
 */
/** @param {string} tag @param {string} rkind @param {readonly unknown[]} genv @returns {XaeCallable} */
function xaeMakeRawCtor(params, tag, rkind, ptypes, genv, name, reqs) {
  const desc = [sym("xae-raw-ctor"), params, tag, rkind, ptypes, genv, name, reqs];
  return (() => {
    return desc;
  });
}

/** Wraps a thunk closure and memoization id in a future descriptor closure. */
/** @param {bigint} fid @returns {XaeCallable} */
function xaeMakeFutureId(fid, val) {
  const desc = [xaeFutureSentinel, val, fid];
  return (() => {
    return desc;
  });
}

/** Wraps a restored or uncached thunk in a future descriptor closure with id -1. */
/** @returns {XaeCallable} */
function xaeMakeFuture(val) {
  return xaeMakeFutureId(-1n, val);
}

/** Recognizes interpreted future objects without misclassifying ordinary closures. */
/** @returns {boolean} */
function xaeFuturep(v) {
  return (
    al_truthy(functionp(v))
      ? (() => {
        const desc = v();
        return (vecp(desc) && (al_bool((al_len(desc) >= 2n)) && al_eq(al_at(desc, 0n), xaeFutureSentinel)));
      })()
      : null
  );
}

/**
 * genv slots: bindings, node, peers, crashed, child, structs, stash, env-id, depth, contracts,
 * pending return guards, future cache, barrier, try-depth, nest-try, arena-depth, hot-redef, map mode, capability context.
 * Reads the global symbol-to-value binding map from evaluator state.
 */
// local
/** @param {readonly unknown[]} genv @returns {XaeSymMap} */
function xaeGenvBindings(genv) {
  return al_at(genv, 0n);
}

/** Reads the local distributed-actor node descriptor from evaluator state. */
/** @param {readonly unknown[]} genv */
function xaeGenvNode(genv) {
  return al_at(genv, 1n);
}

/** Reads the map of connected remote actor peer nodes from evaluator state. */
/** @param {readonly unknown[]} genv @returns {ReadonlyMap<unknown, unknown>} */
function xaeGenvPeers(genv) {
  return al_at(genv, 2n);
}

/** Reads the set of child actor pids that reported internal crash tags. */
/** @param {readonly unknown[]} genv @returns {ReadonlyMap<unknown, unknown>} */
function xaeGenvCrashed(genv) {
  return al_at(genv, 3n);
}

/** Returns whether this evaluator instance runs inside a spawned child actor thread. */
/** @param {readonly unknown[]} genv @returns {boolean} */
function xaeGenvIsChild(genv) {
  return al_at(genv, 4n);
}

/** Reads the struct/ADT descriptor and type-declaration registry from evaluator state. */
/** @param {readonly unknown[]} genv @returns {XaeSymMap} */
function xaeGenvStructs(genv) {
  return al_at(genv, 5n);
}

/** Reads the selective-receive mailbox stash of unmatched actor messages. */
/** @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeGenvStash(genv) {
  return al_at(genv, 6n);
}

/** Reads the unique environment identity used to detect cross-environment closure calls. */
/** @param {readonly unknown[]} genv */
function xaeGenvId(genv) {
  return al_at(genv, 7n);
}

/** Returns t iff genv is a sandboxed pure macro-expansion environment where effectful builtins are forbidden. */
/** @param {readonly unknown[]} genv @returns {boolean} */
function xaeGenvPureP(genv) {
  const gid = xaeGenvId(genv);
  return (pairp(gid) && al_eq(head(gid), sym("pure-env")));
}

/** Reads the current non-tail evaluation nesting depth for recursion-limit enforcement. */
// local
/** @param {readonly unknown[]} genv @returns {bigint} */
function xaeGenvDepth(genv) {
  return al_at(genv, 8n);
}

/** Reads whether --check-contracts runtime contract checking is enabled. */
/** @param {readonly unknown[]} genv @returns {boolean} */
function xaeGenvCtr(genv) {
  return al_at(genv, 9n);
}

/** Reads the (depth . pending-return-types) frame used for O(1)-stack typed tail calls. */
/** @param {readonly unknown[]} genv */
function xaeGenvChk(genv) {
  return al_at(genv, 10n);
}

/** Reads the (next-id . results-map) future memoization cache from evaluator state. */
/** @param {readonly unknown[]} genv */
function xaeGenvFcache(genv) {
  return al_at(genv, 11n);
}

/** 12: task barrier flag (t while evaluating a pmap/pmap-vec/pfold/force/par-let task body outside any catch-return of that body) */
/** @param {readonly unknown[]} genv @returns {boolean} */
function xaeGenvBarrier(genv) {
  return al_at(genv, 12n);
}

/** Reads the current xa-try nesting depth from evaluator state (0 outside xa-try). */
/** @param {readonly unknown[]} genv @returns {bigint} */
function xaeGenvTryDepth(genv) {
  return al_at(genv, 13n);
}

/** Reads the cached native xa-try nestability probe result (0 unchecked, 1 nestable, -1 not nestable). */
/** @param {readonly unknown[]} genv @returns {bigint} */
function xaeGenvNestTry(genv) {
  return al_at(genv, 14n);
}

/** Reads the active with-arena nesting depth (capped at 64 for compiled-runtime parity). */
/** @param {readonly unknown[]} genv @returns {bigint} */
function xaeGenvArenaDepth(genv) {
  return al_at(genv, 15n);
}

/** Returns non-zero once any hot pure builtin has been globally redefined, disabling direct fast paths. */
// local
/** @param {readonly unknown[]} genv @returns {bigint} */
function xaeGenvHotRedef(genv) {
  return al_at(genv, 16n);
}

/** Only certified closed CLI programs may omit raw-wrapper reconciliation in native HAMT operations. */
// local
/** @param {readonly unknown[]} genv @returns {boolean} */
function xaeGenvPlainMapsP(genv) {
  return al_eq(al_at(genv, 17n), sym("plain-maps"));
}

/** Returns updated evaluator state with a replaced global binding map. */
/** @param {readonly unknown[]} genv @param {XaeSymMap} nb @returns {readonly unknown[]} */
function xaeGenvWithBindings(genv, nb) {
  return mapPut(genv, 0n, nb);
}

/** Returns updated evaluator state with a replaced local distributed node descriptor. */
/** @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeGenvWithNode(genv, nn) {
  return mapPut(genv, 1n, nn);
}

/** Returns updated evaluator state with a replaced remote actor peer table. */
/** @param {readonly unknown[]} genv @param {ReadonlyMap<unknown, unknown>} np @returns {readonly unknown[]} */
function xaeGenvWithPeers(genv, np) {
  return mapPut(genv, 2n, np);
}

/** Returns updated evaluator state with a replaced crashed-child pid set. */
/** @param {readonly unknown[]} genv @param {ReadonlyMap<unknown, unknown>} nc @returns {readonly unknown[]} */
function xaeGenvWithCrashed(genv, nc) {
  return mapPut(genv, 3n, nc);
}

/** Returns updated evaluator state with a replaced struct/ADT metadata registry. */
/** @param {readonly unknown[]} genv @param {XaeSymMap} ns @returns {readonly unknown[]} */
function xaeGenvWithStructs(genv, ns) {
  return mapPut(genv, 5n, ns);
}

/** Returns updated evaluator state with a replaced selective-receive message stash. */
/** @param {readonly unknown[]} genv @param {readonly unknown[]} nst @returns {readonly unknown[]} */
function xaeGenvWithStash(genv, nst) {
  return mapPut(genv, 6n, nst);
}

/** Returns updated evaluator state with a replaced non-tail recursion depth counter. */
/** @param {readonly unknown[]} genv @param {bigint} nd @returns {readonly unknown[]} */
function xaeGenvWithDepth(genv, nd) {
  return mapPut(genv, 8n, nd);
}

/** Returns updated evaluator state with contract-checking mode toggled. */
/** @param {readonly unknown[]} genv @param {boolean} nc @returns {readonly unknown[]} */
function xaeGenvWithCtr(genv, nc) {
  return mapPut(genv, 9n, nc);
}

/** Returns updated evaluator state with a replaced pending typed-return check frame. */
/** @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeGenvWithChk(genv, nck) {
  return mapPut(genv, 10n, nck);
}

/** Returns updated evaluator state with a replaced future memoization cache. */
/** @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeGenvWithFcache(genv, nfc) {
  return mapPut(genv, 11n, nfc);
}

/** Returns updated evaluator state with the parallel-task catch-return barrier flag updated. */
/** @param {readonly unknown[]} genv @param {boolean} nb @returns {readonly unknown[]} */
function xaeGenvWithBarrier(genv, nb) {
  return mapPut(genv, 12n, nb);
}

/** Returns updated evaluator state with a replaced xa-try nesting depth. */
/** @param {readonly unknown[]} genv @param {bigint} td @returns {readonly unknown[]} */
function xaeGenvWithTryDepth(genv, td) {
  return mapPut(genv, 13n, td);
}

/** Returns updated evaluator state with a replaced native xa-try nestability cache flag. */
/** @param {readonly unknown[]} genv @param {bigint} nt @returns {readonly unknown[]} */
function xaeGenvWithNestTry(genv, nt) {
  return mapPut(genv, 14n, nt);
}

/** Returns updated evaluator state with the active with-arena nesting depth updated. */
/** @param {readonly unknown[]} genv @param {bigint} nad @returns {readonly unknown[]} */
function xaeGenvWithArenaDepth(genv, nad) {
  return mapPut(genv, 15n, nad);
}

/** Reads the running function's capability context (slot 18) without `vec-get-or` overhead. */
/** @param {readonly unknown[]} genv @returns {bigint} */
function xaeGenvCaps(genv) {
  if ((al_len(genv) > 18n)) {
    return al_at(genv, 18n);
  } else {
    return 767n;
  }
}

/** Returns updated evaluator state with a replaced capability context. */
/** @param {readonly unknown[]} genv @param {bigint} c @returns {readonly unknown[]} */
function xaeGenvWithCaps(genv, c) {
  return mapPut(genv, 18n, c);
}

/** Searches lexical bindings by symbol identity (4x unrolled to minimize loop calls on deeper frames). */
/** @template K, V @param {K} sym_2 @param {readonly [K, V][]} lenv @returns {unknown} */
function xaeLenvFind(sym_2, lenv) {
  if ((lenv === null)) {
    return null;
  } else {
    const e0 = head(lenv);
    const r1 = tail(lenv);
    if (al_eq(head(e0), sym_2)) {
      return e0;
    } else if ((r1 === null)) {
      return null;
    } else {
      const e1 = head(r1);
      const r2 = tail(r1);
      if (al_eq(head(e1), sym_2)) {
        return e1;
      } else if ((r2 === null)) {
        return null;
      } else {
        const e2 = head(r2);
        const r3 = tail(r2);
        if (al_eq(head(e2), sym_2)) {
          return e2;
        } else if ((r3 === null)) {
          return null;
        } else {
          const e3 = head(r3);
          if (al_eq(head(e3), sym_2)) {
            return e3;
          } else {
            return xaeLenvFind(sym_2, tail(r3));
          }
        }
      }
    }
  }
}

/** Private missing-binding marker keeps bound nil distinct from an absent global. */
function xaeUnboundSentinel() {
  return null;
}

/**
 * Rejects a trait method named outside call-head position. Wave-T9C resolves every trait call statically to its
 * impl helper, so the compiler has no dispatcher object to pass around and rejects the bare name; the evaluator's
 * internal dispatcher binding must not make a first-class trait method work here but not when compiled.
 */
// local
/** @param {string} sym_2 */
function xaeChkNotTraitValue(sym_2, v) {
  if (al_eq(al_at(v(), 0n), sym("xae-trait-disp"))) {
    return xaeRaise(("Unbound variable: " + al_str(sym_2)));
  } else {
    return v;
  }
}

/**
 * Resolves lexical and global bindings before falling back to the unbound t/nil constants and to the
 * `<fn>__xat_<type>` specialization names the monomorphizer's naming contract publishes.
 */
// local
/** @param {string} sym_2 @param {XaeLenv} lenv @param {readonly unknown[]} genv */
function xaeEnvLookup(sym_2, lenv, genv) {
  const ent = xaeLenvFind(sym_2, lenv);
  if (al_truthy(ent)) {
    return tail(ent);
  } else {
    const v = al_map_get_or(xaeGenvBindings(genv), sym_2, xaeUnboundSentinel);
    if ((!(al_eq(v, xaeUnboundSentinel)))) {
      return v;
    } else if (al_eq(sym_2, true)) {
      return true;
    } else if (al_eq(sym_2, sym("nil"))) {
      return null;
    } else {
      const spec = xaeXatSpecLookup(sym_2, genv);
      if ((spec === null)) {
        return xaeRaise(("Unbound symbol: " + al_str(sym_2)));
      } else {
        return spec;
      }
    }
  }
}

/** Returns t iff sym is one of the hot pure builtins eligible for unshadowed direct dispatch in xae-eval-special-d. */
/** @param {string} sym_2 @returns {boolean} */
function xaeHotBiP(sym_2) {
  switch (sym_2) {
    case sym("="):
    case sym("-"):
    case sym("+"):
    case sym("*"):
    case sym("mod"):
    case sym("<"):
    case sym(">"):
    case sym("<="):
    case sym(">="):
    case sym("cons"):
    case sym("car"):
    case sym("cdr"):
    case sym("cadr"):
    case sym("cddr"):
    case sym("nth"):
    case sym("list"):
    case sym("apply"):
    case sym("funcall"):
    case sym("null"):
    case sym("not"):
    case sym("eq"):
    case sym("equal"):
    case sym("numberp"):
    case sym("symbolp"):
    case sym("pairp"):
    case sym("stringp"):
    case sym("map-get"):
    case sym("get"):
    case sym("map-put"):
    case sym("fx+"):
    case sym("fx-"):
    case sym("fx*"):
    case sym("fx="):
    case sym("fx<"):
    case sym("fx>"):
    case sym("fx<="):
    case sym("fx>="):
    case sym("f64+"):
    case sym("f64-"):
    case sym("byte"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Inserts or overwrites a top-level symbol binding in the threaded global environment, invalidating hot-builtin fast paths if needed. */
/** @param {string} sym_2 @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeEnvDefineGlobal(sym_2, val, genv) {
  const g1 = xaeGenvWithBindings(genv, mapPut(xaeGenvBindings(genv), sym_2, val));
  if (((xaeGenvHotRedef(g1) === 0n) && al_truthy(xaeHotBiP(sym_2)))) {
    return mapPut(g1, 16n, 1n);
  } else {
    return g1;
  }
}

/** Tests whether every element of a proper list satisfies a predicate (tail-recursive). */
/** @template A @param {XaePred<A>} pred @param {readonly A[]} xs @returns {boolean} */
function xaeListAllP(pred, xs) {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xaeListAllP(pred, tail(xs));
  } else {
    return null;
  }
}

/** Tests whether any element of a proper list satisfies a predicate (tail-recursive). */
/** @template A @param {XaePred<A>} pred @param {readonly A[]} xs @returns {boolean} */
function xaeListAnyP(pred, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return true;
  } else {
    return xaeListAnyP(pred, tail(xs));
  }
}

/** Maps a function over a proper list using an accumulator (tail-recursive). */
/** @template A, B @param {((a0: A) => B)} f @param {readonly A[]} xs @param {readonly B[]} acc @returns {readonly B[]} */
function xaeListMapAcc(f, xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeListMapAcc(f, tail(xs), cons(f(head(xs)), acc));
  }
}

/** Counts elements of a proper list tail-recursively, returning -1 on improper/dotted tails. */
/** @param {bigint} acc @returns {bigint} */
function xaeProperListLenLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xaeProperListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Verifies a value is a proper list and returns its length, raising a formatted error otherwise. */
/** @param {string} who @returns {bigint} */
function xaeCheckProperList(xs, who) {
  const n = xaeProperListLenLoop(xs, 0n);
  if ((n < 0n)) {
    return xaeRaise((who + ": expected proper list, got " + xaeFormatSexp(xs)));
  } else {
    return n;
  }
}

/** Maps a runtime value to the compiler-parity type name used in error diagnostics. */
/** @returns {string} */
function xaeTypeName(v) {
  if ((v === null)) {
    return "nil";
  } else if (numberp(v)) {
    return "integer";
  } else if (pairp(v)) {
    return "pair";
  } else if (stringp(v)) {
    return "string";
  } else if (symbolp(v)) {
    return "symbol";
  } else if (al_truthy(xaeFuturep(v))) {
    return "object";
  } else if (al_truthy(functionp(v))) {
    return "function";
  } else if (f64p(v)) {
    return "f64";
  } else if (al_truthy(xaeNanMapP(v))) {
    return "map";
  } else if (al_truthy(xaeRawStructP(v))) {
    return "struct";
  } else if (vecp(v)) {
    return "vec";
  } else if (mapp(v)) {
    return "map";
  } else if (al_truthy(slicep(v))) {
    return "slice";
  } else if (al_truthy(pidp(v))) {
    return "pid";
  } else if (Array.isArray(v)) {
    return "i64-vec";
  } else if ((v instanceof Float64Array)) {
    return "f64-vec";
  } else if ((v instanceof Float32Array)) {
    return "f32-vec";
  } else if ((v instanceof Int32Array)) {
    return "i32-vec";
  } else if ((v instanceof Uint8Array)) {
    return "u8-vec";
  } else if (al_truthy(strbufp(v))) {
    return "strbuf";
  } else {
    return "object";
  }
}

/** Normalizes anonymous lambda/future/empty names to "function" for arity mismatch messages. */
/** @returns {string} */
function xaeArityDisplayName(fnName) {
  if (((fnName === null) ||
    al_equal(fnName, "") ||
    al_equal(fnName, "<lambda>") ||
    al_equal(fnName, "<future>"))) {
    return "function";
  } else {
    return fnName;
  }
}

/** Raises an exact-arity mismatch error matching the compiled runtime's diagnostic format. */
/** @param {bigint} expected @param {bigint} got @returns {unknown} */
function xaeRaiseArity(fnName, expected, got) {
  return xaeRaise(("Arity mismatch: " + xaeArityDisplayName(fnName) + " expects " + al_str(expected) + ((expected === 1n) ? " argument, got " : " arguments, got ") + al_str(got)));
}

/** Raises a minimum-arity mismatch error for variadic callables like funcall and apply. */
/** @param {bigint} minN @param {bigint} got @returns {unknown} */
function xaeRaiseArityMin(fnName, minN, got) {
  return xaeRaise(("Arity mismatch: " + xaeArityDisplayName(fnName) + " expects at least " + al_str(minN) + ((minN === 1n) ? " argument, got " : " arguments, got ") + al_str(got)));
}

/** Tests whether a list has strictly more than a threshold number of pairs without scanning the full tail. */
/** @param {bigint} lim @returns {boolean} */
function xaeLenGtP(xs, lim) {
  if ((lim <= 0n)) {
    return pairp(xs);
  } else if (pairp(xs)) {
    return xaeLenGtP(tail(xs), al_wrap((lim - 1n)));
  } else {
    return null;
  }
}

/** Enforces zero-argument arity for nullary builtins. */
function xaeArity0(args, name) {
  if ((args === null)) {
    return null;
  } else {
    return xaeRaiseArity("function", 0n, xaeProperListLenLoop(args, 0n));
  }
}

/** Enforces unary arity and extracts the single argument for 1-arg builtins. */
function xaeArity1(args, name) {
  if ((pairp(args) && (tail(args) === null))) {
    return head(args);
  } else {
    return xaeRaiseArity("function", 1n, xaeProperListLenLoop(args, 0n));
  }
}

/** Enforces binary arity for 2-arg builtins. */
function xaeArity2(args, name) {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    return args;
  } else {
    return xaeRaiseArity("function", 2n, xaeProperListLenLoop(args, 0n));
  }
}

/** Enforces ternary arity for 3-arg builtins. */
function xaeArity3(args, name) {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    (tail(tail(tail(args))) === null))) {
    return args;
  } else {
    return xaeRaiseArity("function", 3n, xaeProperListLenLoop(args, 0n));
  }
}

/** Enforces 4-argument arity for 4-arg builtins. */
function xaeArity4(args, name) {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    pairp(tail(tail(tail(args)))) &&
    (tail(tail(tail(tail(args)))) === null))) {
    return args;
  } else {
    return xaeRaiseArity("function", 4n, xaeProperListLenLoop(args, 0n));
  }
}

/** Validates that a builtin argument is an integer (fixnum or BigInt). */
function xaeExpectInt(v, name) {
  if (numberp(v)) {
    return v;
  } else {
    return xaeRaise("Expected integer");
  }
}

/** Validates that an index argument is a 61-bit fixnum, rejecting BigInt indices for AOT parity. */
function xaeExpectIdx(v, name) {
  if ((numberp(v) && al_truthy(xaeFix61p(v)))) {
    return v;
  } else {
    return xaeRaise("Expected integer");
  }
}

/** Validates a vec, packed-vec or slice index: like compiled code, any non-fixnum (another type or a BigInt) is out of bounds. */
function xaeExpectCidx(v, name) {
  if ((numberp(v) && al_truthy(xaeFix61p(v)))) {
    return v;
  } else {
    return xaeRaise("Index out of bounds");
  }
}

/** Validates that a value is an integer within signed 64-bit raw i64 range, raising overflow or type error. */
function xaeExpectI64(v, name) {
  if (al_truthy(xaeFix64p(v))) {
    return v;
  } else if (numberp(v)) {
    return xaeRaise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
  } else {
    return xaeRaise(("Type error: expected i64, got " + xaeTypeName(v)));
  }
}

/** Validates that a builtin argument is a string. */
function xaeExpectStr(v, name) {
  if (stringp(v)) {
    return v;
  } else {
    return xaeRaise("Expected string");
  }
}

/** Validates that an argument is a vector, matching compiled runtime error messages per caller builtin. */
function xaeExpectVec(v, name) {
  if (al_truthy(xaeVecp(v))) {
    return v;
  } else if ((al_equal(name, "vec-ref") || al_equal(name, "vec-set"))) {
    return xaeRaise((name + " expects vec, got " + xaeTypeName(v)));
  } else if (al_equal(name, "vec-len")) {
    return xaeRaise("Index out of bounds");
  } else if (al_equal(name, "pmap-vec")) {
    return xaeRaise("Runtime type error");
  } else {
    return xaeRaise("Expected vector");
  }
}

/** Validates that a builtin argument is a map. */
function xaeExpectMap(v, name) {
  if (al_truthy(xaeMapp(v))) {
    return v;
  } else {
    return xaeRaise("Expected map");
  }
}

/** Validates that a builtin argument is an actor pid. */
function xaeExpectPid(v, name) {
  if (al_truthy(pidp(v))) {
    return v;
  } else {
    return xaeRaise("Expected pid");
  }
}

/** Validates that a builtin argument is a byte slice. */
function xaeExpectSlice(v, name) {
  if (al_truthy(slicep(v))) {
    return v;
  } else {
    return xaeRaise("Expected slice");
  }
}

/** Validates that an argument is numeric (f64 or integer) with caller-specific type error parity. */
function xaeExpectF64num(v, name) {
  if ((f64p(v) || numberp(v))) {
    return v;
  } else if ((al_equal(name, "f64-vec-from-list") || al_equal(name, "f64-vec-set"))) {
    return xaeRaise(("expected an f64 value, got " + xaeTypeName(v)));
  } else {
    return xaeRaise("Expected integer");
  }
}

/** Validates that a proper list contains only strings. */
function xaeCheckStrList(xs, who) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    xaeExpectStr(head(xs), who);
    return xaeCheckStrList(tail(xs), who);
  } else {
    return xaeRaise((who + " expects proper list of strings"));
  }
}

/** Validates string elements for >1030-arg string-append calls with compiler-parity diagnostics. */
function xaeCheckStrListLong(xs) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if (stringp(head(xs))) {
      return xaeCheckStrListLong(tail(xs));
    } else {
      return xaeRaise(("string-append expects strings, got " + xaeTypeName(head(xs))));
    }
  } else {
    return xaeRaise("Expected string");
  }
}

/** Validates that a proper list contains only symbols (used by export and macro forms). */
function xaeCheckSymList(xs, who) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if (symbolp(head(xs))) {
      return xaeCheckSymList(tail(xs), who);
    } else {
      return xaeRaise((who + " expects symbol, got " + xaeFormatSexp(head(xs))));
    }
  } else {
    return xaeRaise((who + " expects proper list of symbols"));
  }
}

/** Maps escapable ASCII control/quote/backslash byte codes to their Lisp string-literal escapes. */
/** @param {bigint} cc @param {string} ch @returns {string} */
function xaeEscChar(cc, ch) {
  switch (cc) {
    case 92n:
    {
      return "\\\\";
    }
    case 34n:
    {
      return "\\\"";
    }
    case 10n:
    {
      return "\\n";
    }
    case 9n:
    {
      return "\\t";
    }
    case 13n:
    {
      return "\\r";
    }
    default:
    {
      return ch;
    }
  }
}

/** Tail-recursively scans string bytes and wraps the escaped text in double quotes. */
/** @param {string} s @param {bigint} idx @param {bigint} lim @param {XaeStrList} acc @returns {string} */
function xaeEscLoop(s, idx, lim, acc) {
  if ((idx >= lim)) {
    return bytesConcat(reverse(cons("\"", acc)));
  } else {
    const cc = al_at(s, idx);
    const rep = (
      ((cc === 92n) || (cc === 34n) || (cc === 10n) || (cc === 9n) || (cc === 13n))
        ? xaeEscChar(cc, "")
        : stringRef(s, idx)
    );
    return xaeEscLoop(s, al_wrap((idx + 1n)), lim, cons(rep, acc));
  }
}

/** Formats a string as a double-quoted Lisp literal with standard backslash escapes. */
/** @param {string} s @returns {string} */
function xaeEscapeStr(s) {
  return xaeEscLoop(s, 0n, al_len(s), ["\""]);
}

/** Recognizes 2-element (quote x) lists so the formatter prints them using shorthand 'x syntax. */
/** @returns {boolean} */
function xaeIsQuoteForm(v) {
  return (
    pairp(v) &&
    (al_eq(head(v), sym("quote")) && (pairp(tail(v)) && al_bool((tail(tail(v)) === null))))
  );
}

/** Splits a pair chain into reversed proper elements and its final tail (nil or dotted cdr). */
/** @param {readonly unknown[]} acc @returns {[readonly unknown[], unknown]} */
function xaeCollectList(cur, acc) {
  if (pairp(cur)) {
    return xaeCollectList(tail(cur), cons(head(cur), acc));
  } else {
    return cons(acc, cur);
  }
}

/** Pushes reversed list elements separated by spaces onto the iterative formatter work stack. */
/** @param {readonly unknown[]} relems @param {XaeTaggedList} stk @returns {XaeTaggedList} */
function xaePushRevElems(relems, stk) {
  if ((relems === null)) {
    return stk;
  } else {
    const s1 = cons(cons(1n, head(relems)), stk);
    const nxt = tail(relems);
    if ((nxt === null)) {
      return s1;
    } else {
      return xaePushRevElems(nxt, cons(cons(0n, " "), s1));
    }
  }
}

/** Pushes vector elements in index order separated by spaces onto the iterative formatter stack. */
/** @param {readonly unknown[]} v @param {bigint} idx @param {XaeTaggedList} stk @returns {XaeTaggedList} */
function xaePushVecElems(v, idx, stk) {
  if ((idx < 0n)) {
    return stk;
  } else {
    const s1 = cons(cons(1n, al_at(v, idx)), stk);
    if ((idx === 0n)) {
      return s1;
    } else {
      return xaePushVecElems(v, al_wrap((idx - 1n)), cons(cons(0n, " "), s1));
    }
  }
}

/** Stack-driven iterative S-expression serializer matching native format-sexp plus #<fn>/#<future>. */
/** @param {XaeTaggedList} stk @param {XaeStrList} out @returns {string} */
function xaeFmtLoop(stk, out) {
  if ((stk === null)) {
    return bytesConcat(reverse(out));
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const tag = head(top);
    const item = tail(top);
    if ((tag === 0n)) {
      return xaeFmtLoop(rem, cons(item, out));
    } else if ((item === null)) {
      return xaeFmtLoop(rem, cons("nil", out));
    } else if (symbolp(item)) {
      return xaeFmtLoop(rem, cons(xaStdSymRepr(al_str(item)), out));
    } else if (numberp(item)) {
      return xaeFmtLoop(rem, cons(al_str(item), out));
    } else if (stringp(item)) {
      return xaeFmtLoop(rem, cons(xaeEscapeStr(item), out));
    } else if (al_truthy(xaeNanMapP(item))) {
      return xaeFmtLoop(rem, cons(("#<map:" + al_str(xaeMapLenVal(item)) + ">"), out));
    } else if (al_truthy(xaeRawStructP(item))) {
      const iv = xaeRawStructInner(item);
      const n = al_len(iv);
      const s1 = cons(cons(0n, ")"), rem);
      const s2 = xaePushVecElems(iv, al_wrap((n - 1n)), s1);
      return xaeFmtLoop(s2, cons("#(", out));
    } else if (vecp(item)) {
      const n = al_len(item);
      const s1 = cons(cons(0n, ")"), rem);
      const s2 = xaePushVecElems(item, al_wrap((n - 1n)), s1);
      return xaeFmtLoop(s2, cons("#(", out));
    } else if (mapp(item)) {
      return xaeFmtLoop(rem, cons(("#<map:" + al_str(al_len(item)) + ">"), out));
    } else if (al_truthy(pidp(item))) {
      return xaeFmtLoop(rem, cons(formatSexp(item), out));
    } else if (f64p(item)) {
      return xaeFmtLoop(rem, cons(al_str(item), out));
    } else if ((Array.isArray(item) ||
      (item instanceof Float64Array) ||
      (item instanceof Float32Array) ||
      (item instanceof Int32Array) ||
      (item instanceof Uint8Array))) {
      return xaeFmtLoop(rem, cons(formatSexp(item), out));
    } else if (al_truthy(slicep(item))) {
      return xaeFmtLoop(rem, cons(xaeEscapeStr(al_str(item)), out));
    } else if (al_truthy(functionp(item))) {
      return xaeFmtLoop(rem, cons((al_truthy(xaeFuturep(item)) ? "#<future>" : "#<fn>"), out));
    } else if (pairp(item)) {
      if (al_truthy(xaeIsQuoteForm(item))) {
        return xaeFmtLoop(cons(cons(1n, head(tail(item))), rem), cons("'", out));
      } else {
        const col = xaeCollectList(item, null);
        const relems = head(col);
        const tail_2 = tail(col);
        const s1 = cons(cons(0n, ")"), rem);
        const s2 = ((tail_2 === null) ? s1 : cons(cons(0n, " . "), cons(cons(1n, tail_2), s1)));
        const s3 = xaePushRevElems(relems, s2);
        return xaeFmtLoop(s3, cons("(", out));
      }
    } else {
      return xaeFmtLoop(rem, cons("#<obj>", out));
    }
  }
}

/** Formats any Alien runtime value into its canonical S-expression string representation. */
/** @returns {string} */
function xaeFormatSexp(val) {
  return xaeFmtLoop([cons(1n, val)], null);
}

/** Tail-recursively builds an indentation string using 8-space chunks to minimize consing. */
/** @param {bigint} n @param {XaeStrList} acc @returns {string} */
function xaeSpacesLoop(n, acc) {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else if ((n >= 8n)) {
    return xaeSpacesLoop(al_wrap((n - 8n)), cons("        ", acc));
  } else {
    return xaeSpacesLoop(al_wrap((n - 1n)), cons(" ", acc));
  }
}

/** Returns a string of n ASCII spaces for pretty-printer indentation. */
/** @param {bigint} n @returns {string} */
function xaeSpaces(n) {
  return xaeSpacesLoop(n, null);
}

/** Formats a list of values with xae-format-sexp joined by a fixed separator string. */
/** @param {readonly unknown[]} xs @param {string} sep @param {XaeStrList} acc @returns {string} */
function xaeFmtListSep(xs, sep, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = xaeFormatSexp(head(xs));
    const nxt = tail(xs);
    if ((nxt === null)) {
      return bytesConcat(reverse(cons(s, acc)));
    } else {
      return xaeFmtListSep(nxt, sep, cons(sep, cons(s, acc)));
    }
  }
}

/** Formats each sub-form with xae-format-pretty prefixed by a newline-plus-indent pad. */
/** @param {readonly unknown[]} xs @param {bigint} ind @param {string} pad @param {XaeStrList} acc @returns {string} */
function xaeFmtPrettyItems(xs, ind, pad, acc) {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = (pad + xaeFormatPretty(head(xs), ind));
    return xaeFmtPrettyItems(tail(xs), ind, pad, cons(s, acc));
  }
}

/** 88-column pretty printer for def/let/par-let/if/progn forms matching native format-program. */
/** @param {bigint} ind @returns {string} */
function xaeFormatPretty(val, ind) {
  if ((pairp(val) &&
    (al_eq(head(val), sym("defun")) ||
      al_eq(head(val), sym("defun-local")) ||
      al_eq(head(val), sym("def")) ||
      al_eq(head(val), sym("def-"))))) {
    const n = xaeProperListLenLoop(val, 0n);
    if ((n >= 4n)) {
      const kw = al_str(head(val));
      const nm = xaeFormatSexp(nth(1n, val));
      const ps = nth(2n, val);
      const pstr = xaeFormatSexp(ps);
      const body = tail(tail(tail(val)));
      const hdr = ("(" + kw + " " + nm + " " + pstr);
      const flat = (hdr + " " + xaeFmtListSep(body, " ", null) + ")");
      if ((al_wrap((al_len(flat) + ind)) <= 88n)) {
        return flat;
      } else {
        const nind = al_wrap((ind + 2n));
        const pad = ("\n" + xaeSpaces(nind));
        return (hdr + xaeFmtPrettyItems(body, nind, pad, null) + ")");
      }
    } else {
      return xaeFormatSexp(val);
    }
  } else {
    const flat = xaeFormatSexp(val);
    if (((al_wrap((al_len(flat) + ind)) <= 88n) || (!pairp(val)))) {
      return flat;
    } else {
      const n = xaeProperListLenLoop(val, 0n);
      if ((n < 0n)) {
        return flat;
      } else {
        const hd = head(val);
        const nind = al_wrap((ind + 2n));
        const pad = ("\n" + xaeSpaces(nind));
        if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) && (n >= 3n) && pairp(nth(1n, val)))) {
          const kw = al_str(hd);
          const bnds = nth(1n, val);
          const bindind = al_wrap((ind + (al_eq(hd, sym("let")) ? 6n : 10n)));
          const bpad = ("\n" + xaeSpaces(bindind));
          const firstB = xaeFormatPretty(head(bnds), bindind);
          const restB = xaeFmtPrettyItems(tail(bnds), bindind, bpad, null);
          const body = tail(tail(val));
          return ("(" + kw + " (" + firstB + restB + ")" + xaeFmtPrettyItems(body, nind, pad, null) + ")");
        } else if ((al_eq(hd, sym("if")) && ((n === 3n) || (n === 4n)))) {
          const tst = xaeFormatPretty(nth(1n, val), al_wrap((ind + 4n)));
          const thn = xaeFormatPretty(nth(2n, val), nind);
          if ((n === 4n)) {
            return ("(if " + tst + pad + thn + pad + xaeFormatPretty(nth(3n, val), nind) + ")");
          } else {
            return ("(if " + tst + pad + thn + ")");
          }
        } else if ((al_eq(hd, sym("progn")) && (n >= 2n))) {
          return ("(progn" + xaeFmtPrettyItems(tail(val), nind, pad, null) + ")");
        } else {
          return flat;
        }
      }
    }
  }
}

/** Formats top-level forms separated by blank lines with a single trailing newline. */
/** @param {readonly unknown[]} forms @param {XaeStrList} acc @returns {string} */
function xaeFormatProgramLoop(forms, acc) {
  if ((forms === null)) {
    return bytesConcat(reverse(cons("\n", acc)));
  } else {
    const s = xaeFormatPretty(head(forms), 0n);
    const nxt = tail(forms);
    if ((nxt === null)) {
      return xaeFormatProgramLoop(nxt, cons(s, acc));
    } else {
      return xaeFormatProgramLoop(nxt, cons("\n\n", cons(s, acc)));
    }
  }
}

/**
 * Pretty-prints a proper list of forms as a complete Alien source file; any other value raises "Expected pair" like
 * compiled code.
 */
/** @returns {string} */
function xaeFormatProgram(forms) {
  if ((xaeProperListLenLoop(forms, 0n) < 0n)) {
    return xaeRaise("Expected pair");
  } else if ((forms === null)) {
    return "";
  } else {
    return xaeFormatProgramLoop(forms, null);
  }
}

/** Finds the terminating newline of a comment without allocating a substring. */
// local
/** @param {string} s @param {bigint} idx @param {bigint} n @returns {bigint} */
function xaeSkipComment(s, idx, n) {
  const end = bytesFindByte(s, idx, 10n);
  if ((end < 0n)) {
    return n;
  } else {
    return end;
  }
}

/** Translates backslash escape characters inside string and |symbol| literals. */
/** @param {bigint} cc @param {string} ch @returns {string} */
function xaeUnescChar(cc, ch) {
  switch (cc) {
    case 110n:
    {
      return "\n";
    }
    case 116n:
    {
      return "\t";
    }
    case 114n:
    {
      return "\r";
    }
    case 34n:
    {
      return "\"";
    }
    case 92n:
    {
      return "\\";
    }
    default:
    {
      return ch;
    }
  }
}

/** Scans a quoted string or |...| escaped symbol until its matching terminator, raising on EOF. */
/** @param {string} s @param {bigint} idx @param {bigint} n @param {bigint} segStart @param {XaeStrList} acc @param {bigint} term @returns {[bigint, string]} */
function xaeScanStr(s, idx, n, segStart, acc, term) {
  if ((idx >= n)) {
    return xaeRaise(((term === 34n) ? "Unterminated string literal" : "Unterminated |symbol|"));
  } else {
    const cc = al_at(s, idx);
    if ((cc === term)) {
      const acc2 = ((idx > segStart) ? cons(al_sub(s, segStart, idx), acc) : acc);
      return cons(al_wrap((idx + 1n)), bytesConcat(reverse(acc2)));
    } else if (((cc === 92n) && (al_wrap((idx + 1n)) < n))) {
      const acc2 = ((idx > segStart) ? cons(al_sub(s, segStart, idx), acc) : acc);
      const ncc = al_at(s, al_wrap((idx + 1n)));
      const rep = (
        ((ncc === 110n) || (ncc === 116n) || (ncc === 114n) || (ncc === 34n) || (ncc === 92n))
          ? xaeUnescChar(ncc, "")
          : stringRef(s, al_wrap((idx + 1n)))
      );
      return xaeScanStr(s, al_wrap((idx + 2n)), n, al_wrap((idx + 2n)), cons(rep, acc2), term);
    } else {
      return xaeScanStr(s, al_wrap((idx + 1n)), n, segStart, acc, term);
    }
  }
}

/**
 * Token kinds: 1=LPAREN, 2=RPAREN, 3=QUOTE, 4=STR, 5=ATOM, 6=HASH_LPAREN, 7=QUASIQUOTE, 8=UNQUOTE, 9=UNQUOTE_SPLICING, 10=|SYMBOL|
 * Lexes complete input in reverse order so lexical errors still take precedence over structural errors.
 */
// local
/** @param {string} s @param {bigint} start @param {bigint} n @param {XaeTaggedList} acc @returns {XaeTaggedList} */
function xaeTokLoop(s, start, n, acc) {
  const idx = bytesSkipWs(s, start);
  if ((idx >= n)) {
    return acc;
  } else {
    const cc = al_at(s, idx);
    const next = al_wrap((idx + 1n));
    switch (cc) {
      case 59n:
      {
        return xaeTokLoop(s, xaeSkipComment(s, next, n), n, acc);
      }
      case 35n:
      {
        if (((next < n) && (al_at(s, next) === 40n))) {
          return xaeTokLoop(s, al_wrap((next + 1n)), n, cons([6n], acc));
        } else {
          return xaeTokAtom(s, idx, next, n, acc);
        }
      }
      case 40n:
      {
        return xaeTokLoop(s, next, n, cons([1n], acc));
      }
      case 41n:
      {
        return xaeTokLoop(s, next, n, cons([2n], acc));
      }
      case 39n:
      {
        return xaeTokLoop(s, next, n, cons([3n], acc));
      }
      case 96n:
      {
        return xaeTokLoop(s, next, n, cons([7n], acc));
      }
      case 44n:
      {
        if (((next < n) && (al_at(s, next) === 64n))) {
          return xaeTokLoop(s, al_wrap((next + 1n)), n, cons([9n], acc));
        } else {
          return xaeTokLoop(s, next, n, cons([8n], acc));
        }
      }
      case 34n:
      {
        const res = xaeScanStr(s, next, n, next, null, 34n);
        return xaeTokLoop(s, head(res), n, cons(cons(4n, tail(res)), acc));
      }
      case 124n:
      {
        const res = xaeScanStr(s, next, n, next, null, 124n);
        return xaeTokLoop(s, head(res), n, cons(cons(10n, tail(res)), acc));
      }
      default:
      {
        return xaeTokAtom(s, idx, next, n, acc);
      }
    }
  }
}

/** Scans the remaining bytes of a bare atom with the runtime reader's delimiter set. */
// local
/** @param {string} s @param {bigint} idx @param {bigint} next @param {bigint} n @param {XaeTaggedList} acc @returns {XaeTaggedList} */
function xaeTokAtom(s, idx, next, n, acc) {
  const end = bytesScanAtom(s, next);
  return xaeTokLoop(s, end, n, cons(cons(5n, al_sub(s, idx, end)), acc));
}

/** Checks whether every byte in a string slice is an ASCII decimal digit. */
/** @param {string} s @param {bigint} idx @param {bigint} n @returns {boolean} */
function xaeAllDigits(s, idx, n) {
  if ((idx >= n)) {
    return true;
  } else {
    const cc = al_at(s, idx);
    if (((cc < 48n) || (cc > 57n))) {
      return null;
    } else {
      return xaeAllDigits(s, al_wrap((idx + 1n)), n);
    }
  }
}

/** Recognizes optional-minus decimal integer literals for exact Fixnum/BigInt parsing. */
/** @param {string} s @returns {boolean} */
function xaeIsIntStr(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 === 45n) && (n > 1n))) {
      return xaeAllDigits(s, 1n, n);
    } else {
      return xaeAllDigits(s, 0n, n);
    }
  }
}

/**
 * f64 literal token: [+-]? D+ ( "." D+ )? ( [eE] [+-]? D+ )? with a fraction or an exponent (1.5 -0.5 1e5 1.0e+22);
 * "1." ".5" "1e" "e5" "1.2.3" "0x1f" "a.b" stay symbols. Same grammar as the runtime reader / xa-std-fl-lit-p.
 * Advances past a run of ASCII decimal digits while matching the f64 literal grammar.
 */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xaeFlDigits(s, i, n) {
  if ((i >= n)) {
    return i;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xaeFlDigits(s, (i + 1n), n);
    } else {
      return i;
    }
  }
}

/** Parses an optional [eE][+-]?D+ float exponent suffix, returning -1 if the exponent has no digits. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xaeFlExpEnd(s, i, n) {
  if (((i < n) && (al_equal(al_at(s, i), 101n) || al_equal(al_at(s, i), 69n)))) {
    const j = (
      (((i + 1n) < n) && (al_equal(al_at(s, (i + 1n)), 45n) || al_equal(al_at(s, (i + 1n)), 43n)))
        ? (i + 2n)
        : (i + 1n)
    );
    const k = xaeFlDigits(s, j, n);
    if (al_equal(k, j)) {
      return -1n;
    } else {
      return k;
    }
  } else {
    return i;
  }
}

/** Validates the runtime f64 literal grammar so invalid forms like 1. or .5 remain symbols. */
/** @param {string} s @returns {boolean} */
function xaeFlLitP(s) {
  const n = al_len(s);
  const c0 = ((n > 0n) ? al_at(s, 0n) : 0n);
  const i1 = ((al_equal(c0, 45n) || al_equal(c0, 43n)) ? 1n : 0n);
  const e1 = xaeFlDigits(s, i1, n);
  if (al_equal(e1, i1)) {
    return null;
  } else {
    const dot = (al_bool((e1 < n)) && al_equal(al_at(s, e1), 46n));
    const e2 = (al_truthy(dot) ? xaeFlDigits(s, (e1 + 1n), n) : e1);
    if ((al_truthy(dot) && al_equal(e2, (e1 + 1n)))) {
      return null;
    } else {
      const e3 = xaeFlExpEnd(s, e2, n);
      return (al_equal(e3, n) ? (al_truthy(dot) ? dot : al_bool((e3 > e2))) : null);
    }
  }
}

/** Classifies numbers only when the first byte can start one, without lowercasing ordinary symbols. */
// local
/** @param {string} s */
function xaeParseAtom(s) {
  const n = al_len(s);
  const cc = ((n > 0n) ? al_at(s, 0n) : 0n);
  if (((n === 1n) && ((cc === 116n) || (cc === 84n)))) {
    return true;
  } else if (((n === 3n) && ((cc === 110n) || (cc === 78n)) && al_equal(stringDowncase(s), "nil"))) {
    return null;
  } else if (((cc === 45n) || (cc === 43n) || ((cc >= 48n) && (cc <= 57n)))) {
    if (al_truthy(xaeIsIntStr(s))) {
      return al_int(s);
    } else if (al_truthy(xaeFlLitP(s))) {
      return f64_2(s);
    } else {
      return stringToSymbol(s);
    }
  } else if (((n === 1n) && (cc === 46n))) {
    return xaeDotMarker();
  } else {
    return stringToSymbol(s);
  }
}

/** Applies stacked prefix reader macros (', `, ,, ,@) around a parsed datum from innermost outward. */
/** @param {readonly bigint[]} qs */
function xaeWrapQuotes(val, qs) {
  if ((qs === null)) {
    return val;
  } else {
    const q = head(qs);
    if ((q === 7n)) {
      return xaeWrapQuotes([sym("quasiquote"), val], tail(qs));
    } else if ((q === 8n)) {
      return xaeWrapQuotes([sym("unquote"), val], tail(qs));
    } else if ((q === 9n)) {
      return xaeWrapQuotes([sym("unquote-splicing"), val], tail(qs));
    } else {
      return xaeWrapQuotes([sym("quote"), val], tail(qs));
    }
  }
}

/**
 * A bare unescaped "." token is the dotted-pair marker (an f64 NaN: no token can produce one); the quoted tokens |.| and
 * (quote .) are ordinary symbols. A marker that is not the penultimate item of a list turns back into the symbol '.
 */
/** @returns {number} */
function xaeDotMarker() {
  return (f64_2(0n) / f64_2(0n));
}

/** Detects the NaN dotted-pair sentinel produced exclusively by an unescaped bare "." token. */
/** @returns {boolean} */
function xaeDotP(x) {
  return (f64p(x) && al_bool((!(x === x))));
}

/** Converts a non-structural dotted-pair sentinel back into the ordinary symbol '. */
function xaeUndot(x) {
  if (al_truthy(xaeDotP(x))) {
    return sym(".");
  } else {
    return x;
  }
}

/** Reverses accumulated frame elements while restoring any non-structural dot sentinels to symbols. */
/** @param {readonly unknown[]} ritems @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeFixDots(ritems, acc) {
  if ((ritems === null)) {
    return acc;
  } else {
    return xaeFixDots(tail(ritems), cons(xaeUndot(head(ritems)), acc));
  }
}

/** Reverses elements before a penultimate dot onto the dotted tail cdr. */
/** @param {readonly unknown[]} ritems */
function xaeBuildDottedRev(ritems, acc) {
  if ((ritems === null)) {
    return acc;
  } else {
    return xaeBuildDottedRev(tail(ritems), cons(xaeUndot(head(ritems)), acc));
  }
}

/** Checks whether a reversed frame ends with the valid dotted-pair pattern (a ... . b). */
/** @param {readonly unknown[]} ritems @returns {boolean} */
function xaeHasDotPenult(ritems) {
  return (
    pairp(ritems)
      ? (pairp(tail(ritems)) ? (pairp(tail(tail(ritems))) ? xaeDotP(head(tail(ritems))) : null) : null)
      : null
  );
}

/** Finalizes a closed list or #(...) vector frame, rejecting dotted pairs inside vector literals. */
/** @param {bigint} fkind @param {readonly unknown[]} ritems */
function xaeCloseFrame(fkind, ritems) {
  if ((fkind === 2n)) {
    if (al_truthy(xaeHasDotPenult(ritems))) {
      return xaeRaise("Dotted pair syntax not allowed inside vector literal");
    } else {
      return vec(...(xaeFixDots(ritems, null)));
    }
  } else if (al_truthy(xaeHasDotPenult(ritems))) {
    return xaeBuildDottedRev(tail(tail(ritems)), xaeUndot(head(ritems)));
  } else {
    return xaeFixDots(ritems, null);
  }
}

/** Wraps a completed datum in any pending prefix quotes and appends it to the active parser frame. */
// local
/** @param {readonly (readonly unknown[])[]} stk @param {readonly bigint[]} kstk @param {readonly (readonly bigint[])[]} qstk @param {XaeTaggedList} toks @returns {readonly unknown[]} */
function xaeParseAttach(val, stk, kstk, qstk, toks) {
  const qs = head(qstk);
  if ((qs === null)) {
    return xaeParseLoop(toks, cons(cons(val, head(stk)), tail(stk)), kstk, qstk);
  } else {
    const w = xaeWrapQuotes(xaeUndot(val), qs);
    return xaeParseLoop(toks, cons(cons(w, head(stk)), tail(stk)), kstk, cons(null, tail(qstk)));
  }
}

/**
 * kstk kinds: 0=TOP, 1=LIST, 2=VEC
 * Iterative shift-reduce S-expression parser enforcing balanced frames, quotes, and dotted-pair rules.
 */
// local
/** @param {XaeTaggedList} toks @param {readonly (readonly unknown[])[]} stk @param {readonly bigint[]} kstk @param {readonly (readonly bigint[])[]} qstk @returns {readonly unknown[]} */
function xaeParseLoop(toks, stk, kstk, qstk) {
  if ((toks === null)) {
    if ((pairp(tail(stk)) || (!(head(qstk) === null)))) {
      return xaeRaise("Unclosed '(' or '#(' or dangling quote");
    } else {
      return xaeFixDots(head(stk), null);
    }
  } else {
    const tok = head(toks);
    const rem = tail(toks);
    const kind = head(tok);
    const val = tail(tok);
    switch (kind) {
      case 3n:
      {
        return xaeParseLoop(rem, stk, kstk, cons(cons(3n, head(qstk)), tail(qstk)));
      }
      case 7n:
      {
        return xaeParseLoop(rem, stk, kstk, cons(cons(7n, head(qstk)), tail(qstk)));
      }
      case 8n:
      {
        return xaeParseLoop(rem, stk, kstk, cons(cons(8n, head(qstk)), tail(qstk)));
      }
      case 9n:
      {
        return xaeParseLoop(rem, stk, kstk, cons(cons(9n, head(qstk)), tail(qstk)));
      }
      case 1n:
      {
        return xaeParseLoop(rem, cons(null, stk), cons(1n, kstk), cons(null, qstk));
      }
      case 6n:
      {
        return xaeParseLoop(rem, cons(null, stk), cons(2n, kstk), cons(null, qstk));
      }
      case 2n:
      {
        if ((tail(stk) === null)) {
          return xaeRaise("Unexpected ')'");
        } else if ((!(head(qstk) === null))) {
          return xaeRaise("Dangling quote before ')'");
        } else {
          const closed = xaeCloseFrame(head(kstk), head(stk));
          return xaeParseAttach(closed, tail(stk), tail(kstk), tail(qstk), rem);
        }
      }
      case 4n:
      {
        return xaeParseAttach(val, stk, kstk, qstk, rem);
      }
      case 10n:
      {
        return xaeParseAttach(stringToSymbol(val), stk, kstk, qstk, rem);
      }
      default:
      {
        return xaeParseAttach(xaeParseAtom(val), stk, kstk, qstk, rem);
      }
    }
  }
}

/** Interns string and BigInt literals for eq parity while restoring the reversed tokens to source order. */
// local
/** @param {XaeTaggedList} toks @param {ReadonlyMap<unknown, unknown>} m @param {XaeTaggedList} acc @returns {XaeTaggedList} */
function xaeInternToks(toks, m, acc) {
  if ((toks === null)) {
    return acc;
  } else {
    const tok = head(toks);
    const kind = head(tok);
    const val = tail(tok);
    if ((kind === 4n)) {
      const hit = (m.get(val) ?? null);
      if ((hit === null)) {
        return xaeInternToks(tail(toks), mapPut(m, val, val), cons(tok, acc));
      } else {
        return xaeInternToks(tail(toks), m, cons(cons(4n, hit), acc));
      }
    } else if (((kind === 5n) && (al_len(val) >= 19n) && al_truthy(xaeIsIntStr(val)))) {
      const key = [sym("big"), val];
      const hit = (m.get(key) ?? null);
      const n = ((hit === null) ? al_int(val) : hit);
      return xaeInternToks(tail(toks), ((hit === null) ? mapPut(m, key, n) : m), cons(cons(4n, n), acc));
    } else {
      return xaeInternToks(tail(toks), m, cons(tok, acc));
    }
  }
}

/** Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent). */
/** @param {string} s @param {bigint} n @returns {bigint} */
function xaeSkipShebang(s, n) {
  if (((n >= 2n) && (al_at(s, 0n) === 35n) && (al_at(s, 1n) === 33n))) {
    const nl = xaeSkipComment(s, 2n, n);
    if ((nl < n)) {
      return al_wrap((nl + 1n));
    } else {
      return n;
    }
  } else {
    return 0n;
  }
}

/** Pushes vector elements onto a worklist stack for the O(1)-stack interning scan. */
// local
/** @param {readonly unknown[]} v @param {bigint} i */
function xaeInternPushVecRaw(v, i, stk) {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeInternPushVecRaw(v, al_wrap((i - 1n)), cons(al_at(v, i), stk));
  }
}

/** O(1)-stack fast-path check: true iff `stk` contains any string or BigInt literal that may need eq-interning. */
// local
/** @returns {boolean} */
function xaeInternNeedP(stk) {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (stringp(x)) {
      return true;
    } else if (pairp(x)) {
      return xaeInternNeedP(cons(head(x), cons(tail(x), rest)));
    } else if ((numberp(x) && (!al_truthy(xaeFix61p(x))))) {
      return true;
    } else if (vecp(x)) {
      return xaeInternNeedP(xaeInternPushVecRaw(x, al_wrap((al_len(x) - 1n)), rest));
    } else {
      return xaeInternNeedP(rest);
    }
  }
}

/** Counts cons cells along the spine of a possibly improper list (O(1) stack). */
// local
/** @param {bigint} n @returns {bigint} */
function xaeInternListLen(x, n) {
  if (pairp(x)) {
    return xaeInternListLen(tail(x), al_wrap((n + 1n)));
  } else {
    return n;
  }
}

/** Returns the terminating tail (nil or dotted atom) of a pair chain (O(1) stack). */
// local
function xaeInternListTail(x) {
  if (pairp(x)) {
    return xaeInternListTail(tail(x));
  } else {
    return x;
  }
}

/** Collects the spine elements of a possibly improper list in reverse order (O(1) stack). */
// local
function xaeInternRevSpine(x, acc) {
  if (pairp(x)) {
    return xaeInternRevSpine(tail(x), cons(head(x), acc));
  } else {
    return acc;
  }
}

/** Pushes reversed list items as `(0 . item)` visit frames onto `stk` so they run in source order. */
// local
function xaeInternPushRev(rxs, stk) {
  if ((rxs === null)) {
    return stk;
  } else {
    return xaeInternPushRev(tail(rxs), cons(cons(0n, head(rxs)), stk));
  }
}

/** Pushes vector elements `0..i` as `(0 . item)` visit frames onto `stk` so they run in source order. */
// local
/** @param {readonly unknown[]} v @param {bigint} i */
function xaeInternPushVec(v, i, stk) {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeInternPushVec(v, al_wrap((i - 1n)), cons(cons(0n, al_at(v, i)), stk));
  }
}

/** Pops `n` interned values from `vals` onto `acc` (nil or dotted tail), returning `(built . rest-vals)`. */
// local
/** @param {bigint} n */
function xaeInternPopN(n, vals, acc) {
  if ((n <= 0n)) {
    return cons(acc, vals);
  } else {
    return xaeInternPopN(al_wrap((n - 1n)), tail(vals), cons(head(vals), acc));
  }
}

/** True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (O(1) stack copy-on-write). */
// local
/** @returns {boolean} */
function xaeInternSameP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if ((pairp(a) && pairp(b) && al_eq(head(a), head(b)))) {
    return xaeInternSameP(tail(a), tail(b));
  } else {
    return null;
  }
}

/** True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq` (O(1) stack). */
// local
/** @param {readonly unknown[]} v @param {bigint} i @returns {boolean} */
function xaeInternVecSameP(xs, v, i) {
  if ((xs === null)) {
    return true;
  } else {
    return (al_eq(head(xs), al_at(v, i)) ? xaeInternVecSameP(tail(xs), v, al_wrap((i + 1n))) : null);
  }
}

/** O(1)-stack iterative worklist interning strings and BigInts in source order with copy-on-write sharing. */
// local
/** @param {ReadonlyMap<unknown, unknown>} m */
function xaeInternLoop(stk, vals, m) {
  if ((stk === null)) {
    return [head(vals), m];
  } else {
    const fr = head(stk);
    const kind = head(fr);
    const x = tail(fr);
    const rest = tail(stk);
    if ((kind === 0n)) {
      if ((stringp(x) || (numberp(x) && (!al_truthy(xaeFix61p(x)))))) {
        const hit = al_map_get_or(m, x, null);
        if ((hit === null)) {
          return xaeInternLoop(rest, cons(x, vals), mapPut(m, x, x));
        } else {
          return xaeInternLoop(rest, cons(hit, vals), m);
        }
      } else if (pairp(x)) {
        const n = xaeInternListLen(x, 0n);
        const tl = xaeInternListTail(x);
        const rxs = xaeInternRevSpine(x, null);
        const st1 = (
          (tl === null)
            ? cons(cons(1n, cons(n, x)), rest)
            : cons(cons(0n, tl), cons(cons(2n, cons(n, x)), rest))
        );
        return xaeInternLoop(xaeInternPushRev(rxs, st1), vals, m);
      } else if (vecp(x)) {
        const n = al_len(x);
        return xaeInternLoop(xaeInternPushVec(x, al_wrap((n - 1n)), cons(cons(3n, cons(n, x)), rest)), vals, m);
      } else {
        return xaeInternLoop(rest, cons(x, vals), m);
      }
    } else if ((kind === 1n)) {
      const pr = xaeInternPopN(head(x), vals, null);
      return xaeInternLoop(rest, cons((al_truthy(xaeInternSameP(head(pr), tail(x))) ? tail(x) : head(pr)), tail(pr)), m);
    } else if ((kind === 2n)) {
      const pr = xaeInternPopN(head(x), tail(vals), head(vals));
      return xaeInternLoop(rest, cons((al_truthy(xaeInternSameP(head(pr), tail(x))) ? tail(x) : head(pr)), tail(pr)), m);
    } else {
      const pr = xaeInternPopN(head(x), vals, null);
      return xaeInternLoop(rest, cons((al_truthy(xaeInternVecSameP(head(pr), tail(x), 0n)) ? tail(x) : vec(...head(pr))), tail(pr)), m);
    }
  }
}

/** Interns string and BigInt literals across a parsed AST in source order for eq parity in O(1) call stack. */
// local
/** @param {ReadonlyMap<unknown, unknown>} m */
function xaeInternAst(x, m) {
  if (al_truthy(xaeInternNeedP([x]))) {
    return xaeInternLoop([cons(0n, x)], null, m);
  } else {
    return [x, m];
  }
}

/** Parses Alien source via the native builtin `try-parse-lisp` and interns string/BigInt literals for eq parity. */
/** @param {string} src @returns {readonly unknown[]} */
function xaeParseLisp(src) {
  const r = tryParseLisp(src);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return xaeRaise(al_at(r, 1n));
  } else {
    const forms = al_at(r, 1n);
    if (((al_len(src) < 19n) && (bytesFindByte(src, 0n, 34n) < 0n))) {
      return forms;
    } else {
      const [res, _m] = xaeInternAst(forms, new Map());
      return res;
    }
  }
}

/** Looks up key k by pointer identity (eq) in an association list, returning the matching pair or nil. */
/** @param {readonly unknown[]} xs */
function xaeAssq(k, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_eq(k, head(head(xs)))) {
    return head(xs);
  } else {
    return xaeAssq(k, tail(xs));
  }
}

/** Mixes one word into a running FNV-style hash, masked back into non-negative fixnum range. */
// local
/** @param {bigint} h @param {bigint} x @returns {bigint} */
function xaeHmix(h, x) {
  return (al_wrap(((h | x) * 1099511628211n)) & 1152921504606846975n);
}

/**
 * Cheap O(1) shape code (type tag plus length or low payload bits) feeding the eq-identity table hash.
 * Alien exposes no pointer-address builtin, so bucketing uses this allocation-free shallow fingerprint.
 */
// local
/** @returns {bigint} */
function xaeShapeCode(x) {
  if ((x === null)) {
    return 1n;
  } else if (f64p(x)) {
    return 2n;
  } else if (numberp(x)) {
    if (al_truthy(xaeFix61p(x))) {
      return (3n | al_wrap(((x & 1048575n) << 4n)));
    } else {
      return 3n;
    }
  } else if (stringp(x)) {
    return (4n | al_wrap(((al_len(x) & 1048575n) << 4n)));
  } else if (symbolp(x)) {
    return 5n;
  } else if (pairp(x)) {
    return 6n;
  } else if (vecp(x)) {
    return (7n | al_wrap(((al_len(x) & 1048575n) << 4n)));
  } else if (mapp(x)) {
    return (8n | al_wrap(((al_len(x) & 1048575n) << 4n)));
  } else {
    return 9n;
  }
}

/**
 * Hashes a node from its own shape plus one nested level of child shapes, in constant time, so that
 * structurally distinct DAG nodes land in distinct buckets however many nodes were visited before them.
 */
// local
/** @returns {bigint} */
function xaeNodeHash(x) {
  if (pairp(x)) {
    const a = head(x);
    const d = tail(x);
    return xaeHmix(xaeHmix(xaeHmix(6n, xaeShapeCode(a)), xaeShapeCode(d)), xaeHmix((pairp(a) ? xaeShapeCode(head(a)) : 0n), (pairp(d) ? xaeShapeCode(head(d)) : 0n)));
  } else if (vecp(x)) {
    const n = al_len(x);
    return xaeHmix(xaeHmix(7n, n), xaeHmix(((n > 0n) ? xaeShapeCode(al_at(x, 0n)) : 0n), ((n > 1n) ? xaeShapeCode(al_at(x, 1n)) : 0n)));
  } else if (mapp(x)) {
    return xaeHmix(8n, al_len(x));
  } else {
    return xaeHmix(9n, xaeShapeCode(x));
  }
}

/**
 * Fresh eq-identity table: a host map from O(1) node hashes to (count . entries) buckets. Replaces the old
 * flat 1024-entry seen/memo lists whose hard cap made DAGs behind >1024 earlier nodes blow up exponentially.
 */
/** @returns {ReadonlyMap<unknown, unknown>} */
function xaeEqtNew() {
  return new Map();
}

/** Tests pointer-identity membership of node x in an eq-identity set table in O(1) bucket probes. */
/** @param {ReadonlyMap<unknown, unknown>} tab @returns {boolean} */
function xaeEqtHas(tab, x) {
  const b = al_map_get_or(tab, xaeNodeHash(x), null);
  return ((!(b === null)) ? xaeMemq(x, tail(b)) : null);
}

/**
 * Adds node x to an eq-identity set table, never dropping an existing entry and capping one bucket at 64
 * so a long run of shape-identical (and therefore unshared) list cells cannot make probes quadratic.
 */
/** @param {ReadonlyMap<unknown, unknown>} tab @returns {ReadonlyMap<unknown, unknown>} */
function xaeEqtAdd(tab, x) {
  const h = xaeNodeHash(x);
  const b = al_map_get_or(tab, h, null);
  if ((b === null)) {
    return mapPut(tab, h, cons(1n, [x]));
  } else if ((head(b) >= 64n)) {
    return tab;
  } else {
    return mapPut(tab, h, cons(al_wrap((head(b) + 1n)), cons(x, tail(b))));
  }
}

/** Looks up the memoized (node . value) entry for x by pointer identity in an eq-identity memo table, or nil. */
/** @param {ReadonlyMap<unknown, unknown>} tab */
function xaeEqtGet(tab, x) {
  const b = al_map_get_or(tab, xaeNodeHash(x), null);
  if ((b === null)) {
    return null;
  } else {
    return xaeAssq(x, tail(b));
  }
}

/** Records a (node . value) memo entry, never dropping an existing entry and capping one bucket at 64. */
/** @param {ReadonlyMap<unknown, unknown>} tab @returns {ReadonlyMap<unknown, unknown>} */
function xaeEqtPut(tab, x, v) {
  const h = xaeNodeHash(x);
  const b = al_map_get_or(tab, h, null);
  if ((b === null)) {
    return mapPut(tab, h, cons(1n, [cons(x, v)]));
  } else if ((head(b) >= 64n)) {
    return tab;
  } else {
    return mapPut(tab, h, cons(al_wrap((head(b) + 1n)), cons(cons(x, v), tail(b))));
  }
}

/** Pushes vector elements onto an iterative work stack. */
/** @template A @param {readonly A[]} v @param {bigint} idx @param {readonly A[]} stk @returns {readonly A[]} */
function xaePushVecWork(v, idx, stk) {
  if ((idx < 0n)) {
    return stk;
  } else {
    return xaePushVecWork(v, al_wrap((idx - 1n)), cons(al_at(v, idx), stk));
  }
}

/** Pushes map keys and values onto an iterative work stack. */
/** @template K, V @param {ReadonlyMap<K, V>} m @param {readonly K[]} ks @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaePushMapWork(m, ks, stk) {
  if ((ks === null)) {
    return stk;
  } else {
    const k0 = head(ks);
    return xaePushMapWork(m, tail(ks), cons(k0, cons((m.get(k0) ?? null), stk)));
  }
}

/** Pushes keys and values from a (key . val) entry list onto an iterative work stack. */
/** @param {readonly unknown[]} entries @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaePushEntriesWork(entries, stk) {
  if ((entries === null)) {
    return stk;
  } else {
    const e = head(entries);
    return xaePushEntriesWork(tail(entries), cons(head(e), cons(tail(e), stk)));
  }
}

/** Iteratively verifies that a value graph contains only pure immutable data (DAG-safe via an eq-identity table). */
/** @param {readonly unknown[]} stk @param {ReadonlyMap<unknown, unknown>} seen @returns {boolean} */
function xaePureLoop(stk, seen) {
  if ((stk === null)) {
    return true;
  } else {
    const item = head(stk);
    const rem = tail(stk);
    if (((item === null) ||
      numberp(item) ||
      stringp(item) ||
      symbolp(item) ||
      al_truthy(pidp(item)) ||
      f64p(item) ||
      al_truthy(slicep(item)) ||
      Array.isArray(item) ||
      (item instanceof Float64Array) ||
      (item instanceof Float32Array) ||
      (item instanceof Int32Array) ||
      (item instanceof Uint8Array))) {
      return xaePureLoop(rem, seen);
    } else if (al_truthy(xaeFuturep(item))) {
      return null;
    } else if ((pairp(item) || vecp(item) || mapp(item))) {
      if (al_truthy(xaeEqtHas(seen, item))) {
        return xaePureLoop(rem, seen);
      } else {
        const ns = xaeEqtAdd(seen, item);
        if (pairp(item)) {
          return xaePureLoop(cons(head(item), cons(tail(item), rem)), ns);
        } else if (al_truthy(xaeRawStructP(item))) {
          return xaePureLoop(cons(xaeRawStructInner(item), rem), ns);
        } else if (al_truthy(xaeNanMapP(item))) {
          const base = xaeNanMapBase(item);
          const s1 = xaePushEntriesWork(xaeNanMapEntries(item), rem);
          const s2 = xaePushMapWork(base, mapKeys(base), s1);
          return xaePureLoop(s2, ns);
        } else if (vecp(item)) {
          return xaePureLoop(xaePushVecWork(item, al_wrap((al_len(item) - 1n)), rem), ns);
        } else {
          return xaePureLoop(xaePushMapWork(item, mapKeys(item), rem), ns);
        }
      }
    } else {
      return null;
    }
  }
}

/** Returns true iff a value and all nested containers are pure immutable values safe to send across actors. */
/** @returns {boolean} */
function xaeIsPureP(val) {
  return xaePureLoop([val], xaeEqtNew());
}

/** Enforces pure immutability for actor message sends and spawn args, raising a descriptive error on failure. */
/** @param {string} who */
function xaeCheckPure(val, who) {
  if (al_truthy(xaeIsPureP(val))) {
    return val;
  } else {
    return xaeRaise((who + ": value is not pure immutable: " + xaeFormatSexp(val)));
  }
}

/** Iteratively tests whether a value graph contains any raw-struct or nan-map wrapper (DAG-safe via an eq-identity table). */
/** @param {readonly unknown[]} stk @param {ReadonlyMap<unknown, unknown>} seen @returns {boolean} */
function xaeWireNeedsPackLoop(stk, seen) {
  if ((stk === null)) {
    return null;
  } else {
    const item = head(stk);
    const rem = tail(stk);
    if ((al_truthy(xaeRawStructP(item)) || al_truthy(xaeNanMapP(item)))) {
      return true;
    } else if ((pairp(item) || vecp(item) || mapp(item))) {
      if (al_truthy(xaeEqtHas(seen, item))) {
        return xaeWireNeedsPackLoop(rem, seen);
      } else {
        const ns = xaeEqtAdd(seen, item);
        if (vecp(item)) {
          return xaeWireNeedsPackLoop(xaePushVecWork(item, al_wrap((al_len(item) - 1n)), rem), ns);
        } else if (pairp(item)) {
          return xaeWireNeedsPackLoop(cons(head(item), cons(tail(item), rem)), ns);
        } else {
          return xaeWireNeedsPackLoop(xaePushMapWork(item, mapKeys(item), rem), ns);
        }
      }
    } else {
      return xaeWireNeedsPackLoop(rem, seen);
    }
  }
}

/** Checks whether an actor payload needs DAG wire packing (raw-structs, nan-maps, or top-level wire marker collision). */
/** @returns {boolean} */
function xaeWireNeedsPackP(val) {
  return (
    (vecp(val) && (al_len(val) === 3n) && al_eq(al_at(val, 0n), sym("__xae_wire_dag")))
      ? true
      : xaeWireNeedsPackLoop([val], xaeEqtNew())
  );
}

/** Pops n slots off the post-order output stack, returning them in original child order plus the rest of the stack. */
/** @param {bigint} n @param {readonly unknown[]} out @param {readonly unknown[]} acc */
function xaeWpTake(n, out, acc) {
  if ((n <= 0n)) {
    return [acc, out];
  } else {
    return xaeWpTake(al_wrap((n - 1n)), tail(out), cons(head(out), acc));
  }
}

/** Splits the first n slots off a child-order slot list, returning both halves in order. */
/** @param {bigint} n @param {readonly unknown[]} xs @param {readonly unknown[]} acc */
function xaeWpSplit(n, xs, acc) {
  if (((n <= 0n) || (xs === null))) {
    return [reverse(acc), xs];
  } else {
    return xaeWpSplit(al_wrap((n - 1n)), tail(xs), cons(head(xs), acc));
  }
}

/** Re-pairs a flat (k0 v0 k1 v1 ...) slot list into (k-slot . v-slot) wire entry pairs. */
/** @param {readonly unknown[]} sls @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeWpPairSlots(sls, acc) {
  if (((sls === null) || (tail(sls) === null))) {
    return reverse(acc);
  } else {
    return xaeWpPairSlots(tail(tail(sls)), cons(cons(head(sls), head(tail(sls))), acc));
  }
}

/** Pushes visit frames for vector elements so element 0 is processed first. */
/** @param {readonly unknown[]} v @param {bigint} i @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeWpPushVec(v, i, stk) {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeWpPushVec(v, al_wrap((i - 1n)), cons(cons(sym("v"), al_at(v, i)), stk));
  }
}

/** Pushes key-then-value visit frames for a host map, taking keys reversed so they are processed in key order. */
/** @param {ReadonlyMap<unknown, unknown>} m @param {readonly unknown[]} rks @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeWpPushMap(m, rks, stk) {
  if ((rks === null)) {
    return stk;
  } else {
    const k = head(rks);
    return xaeWpPushMap(m, tail(rks), cons(cons(sym("v"), k), cons(cons(sym("v"), (m.get(k) ?? null)), stk)));
  }
}

/** Pushes key-then-value visit frames for reversed nan-map (key . val) entries, preserving entry order. */
/** @param {readonly unknown[]} rents @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeWpPushEntries(rents, stk) {
  if ((rents === null)) {
    return stk;
  } else {
    const e = head(rents);
    return xaeWpPushEntries(tail(rents), cons(cons(sym("v"), head(e)), cons(cons(sym("v"), tail(e)), stk)));
  }
}

/** Assembles one completed post-order pack frame's wire node from its children's slots on the output stack. */
/** @param {readonly unknown[]} f @param {readonly unknown[]} out */
function xaeWpBuild(f, out) {
  const k = al_at(f, 0n);
  if (al_eq(k, sym("ep"))) {
    const [sls, rest] = xaeWpTake(2n, out, null);
    return [[1n, head(sls), head(tail(sls))], rest];
  } else if (al_eq(k, sym("ev"))) {
    const [sls, rest] = xaeWpTake(al_at(f, 2n), out, null);
    return [[2n, sls], rest];
  } else if (al_eq(k, sym("em"))) {
    const [sls, rest] = xaeWpTake(al_wrap((al_at(f, 2n) * 2n)), out, null);
    return [[3n, xaeWpPairSlots(sls, null)], rest];
  } else {
    const [sls, rest] = xaeWpTake(al_wrap((al_wrap((al_at(f, 2n) + al_at(f, 3n))) * 2n)), out, null);
    const [bsl, nsl] = xaeWpSplit(al_wrap((al_at(f, 2n) * 2n)), sls, null);
    return [[4n, xaeWpPairSlots(bsl, null), xaeWpPairSlots(nsl, null)], rest];
  }
}

/**
 * Drives DAG wire packing from an explicit heap work stack of (v . value) visit frames and #(tag value ...)
 * post-order emit frames, so 50k-element lists pack with O(1) host call stack instead of recursing on cdr.
 */
/** @param {readonly unknown[]} stk @param {readonly unknown[]} out @param {ReadonlyMap<unknown, unknown>} memo @param {readonly unknown[]} nodes @param {bigint} nid */
function xaeWirePackLoop(stk, out, memo, nodes, nid) {
  if ((stk === null)) {
    return [head(out), memo, nodes, nid];
  } else {
    const f = head(stk);
    const rem = tail(stk);
    if (pairp(f)) {
      const val = tail(f);
      const contp = (pairp(val) || (vecp(val) || mapp(val)));
      const hit = (al_truthy(contp) ? xaeEqtGet(memo, val) : null);
      if ((!al_truthy(contp))) {
        return xaeWirePackLoop(rem, cons(cons(0n, val), out), memo, nodes, nid);
      } else if ((!(hit === null))) {
        return xaeWirePackLoop(rem, cons(cons(1n, tail(hit)), out), memo, nodes, nid);
      } else if (al_truthy(xaeRawStructP(val))) {
        return xaeWirePackLoop(rem, cons(cons(1n, nid), out), xaeEqtPut(memo, val, nid), cons([0n, xaeRawStructRkind(val), xaeRawStructInner(val)], nodes), al_wrap((nid + 1n)));
      } else if (al_truthy(xaeNanMapP(val))) {
        const base = xaeNanMapBase(val);
        const bks = mapKeys(base);
        const ents = xaeNanMapEntries(val);
        const s1 = xaeWpPushEntries(reverse(ents), cons([sym("en"), val, al_len(bks), al_len(ents)], rem));
        const s2 = xaeWpPushMap(base, reverse(bks), s1);
        return xaeWirePackLoop(s2, out, memo, nodes, nid);
      } else if (vecp(val)) {
        return xaeWirePackLoop(xaeWpPushVec(val, al_wrap((al_len(val) - 1n)), cons([sym("ev"), val, al_len(val)], rem)), out, memo, nodes, nid);
      } else if (pairp(val)) {
        return xaeWirePackLoop(cons(cons(sym("v"), head(val)), cons(cons(sym("v"), tail(val)), cons([sym("ep"), val], rem))), out, memo, nodes, nid);
      } else {
        const ks = mapKeys(val);
        return xaeWirePackLoop(xaeWpPushMap(val, reverse(ks), cons([sym("em"), val, al_len(ks)], rem)), out, memo, nodes, nid);
      }
    } else {
      const [nd, rest] = xaeWpBuild(f, out);
      return xaeWirePackLoop(rem, cons(cons(1n, nid), rest), xaeEqtPut(memo, al_at(f, 1n), nid), cons(nd, nodes), al_wrap((nid + 1n)));
    }
  }
}

/** Encodes a value into a post-order DAG node table, sharing eq-identical containers so deep DAGs stay O(N) on the wire. */
/** @param {ReadonlyMap<unknown, unknown>} memo @param {readonly unknown[]} nodes @param {bigint} nid */
function xaeWirePackGo(val, memo, nodes, nid) {
  return xaeWirePackLoop([cons(sym("v"), val)], null, memo, nodes, nid);
}

/** Encodes raw-struct and nan-map payloads as a shared DAG table for actor transport with a zero-alloc fast path when absent. */
function xaeWirePack(val) {
  if (al_truthy(xaeWireNeedsPackP(val))) {
    const [rootSl, _m, nodes, _nid] = xaeWirePackGo(val, xaeEqtNew(), null, 0n);
    return [sym("__xae_wire_dag"), rootSl, vec(...reverse(nodes))];
  } else {
    return val;
  }
}

/** Resolves a DAG wire slot (0 . literal) or (1 . node-id) against the unpacked node table. */
/** @param {ReadonlyMap<unknown, unknown>} tbl */
function xaeDagResolve(sl, tbl) {
  if ((head(sl) === 0n)) {
    return tail(sl);
  } else {
    return (tbl.get(tail(sl)) ?? null);
  }
}

/** Resolves a list of DAG wire slots into a proper list of unpacked element values. */
/** @param {readonly unknown[]} sls @param {ReadonlyMap<unknown, unknown>} tbl @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeDagResolveList(sls, tbl, acc) {
  if ((sls === null)) {
    return reverse(acc);
  } else {
    return xaeDagResolveList(tail(sls), tbl, cons(xaeDagResolve(head(sls), tbl), acc));
  }
}

/** Resolves a list of (k-slot . v-slot) pairs into a native host map. */
/** @param {readonly unknown[]} kvs @param {ReadonlyMap<unknown, unknown>} tbl @param {ReadonlyMap<unknown, unknown>} acc @returns {ReadonlyMap<unknown, unknown>} */
function xaeDagResolveMap(kvs, tbl, acc) {
  if ((kvs === null)) {
    return acc;
  } else {
    const kv = head(kvs);
    return xaeDagResolveMap(tail(kvs), tbl, mapPut(acc, xaeDagResolve(head(kv), tbl), xaeDagResolve(tail(kv), tbl)));
  }
}

/** Resolves a list of (k-slot . v-slot) pairs into a (key . val) entry list for a nan-map. */
/** @param {readonly unknown[]} kvs @param {ReadonlyMap<unknown, unknown>} tbl @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeDagResolveEntries(kvs, tbl, acc) {
  if ((kvs === null)) {
    return reverse(acc);
  } else {
    const kv = head(kvs);
    return xaeDagResolveEntries(tail(kvs), tbl, cons(cons(xaeDagResolve(head(kv), tbl), xaeDagResolve(tail(kv), tbl)), acc));
  }
}

/** Iteratively reconstructs a shared DAG from its bottom-up wire node table in O(N) steps without recursion. */
/** @param {readonly unknown[]} nodes @param {bigint} i @param {bigint} n @param {ReadonlyMap<unknown, unknown>} tbl @returns {ReadonlyMap<unknown, unknown>} */
function xaeWireUnpackDagLoop(nodes, i, n, tbl) {
  if ((i >= n)) {
    return tbl;
  } else {
    const nd = al_at(nodes, i);
    const tag = al_at(nd, 0n);
    const v = ((tag === 0n) ? xaeMakeRawStruct(al_at(nd, 1n), al_at(nd, 2n)) : ((tag === 1n) ? cons(xaeDagResolve(al_at(nd, 1n), tbl), xaeDagResolve(al_at(nd, 2n), tbl)) : ((tag === 2n) ? vec(...(xaeDagResolveList(al_at(nd, 1n), tbl, null))) : ((tag === 3n) ? xaeDagResolveMap(al_at(nd, 1n), tbl, new Map()) : xaeMakeNanMap(xaeDagResolveMap(al_at(nd, 1n), tbl, new Map()), xaeDagResolveEntries(al_at(nd, 2n), tbl, null))))));
    return xaeWireUnpackDagLoop(nodes, al_wrap((i + 1n)), n, mapPut(tbl, i, v));
  }
}

/** Decodes a wire-packed DAG payload back into live evaluator values with an O(1) root check when unpacked. */
function xaeWireUnpack(val) {
  if ((vecp(val) &&
    (al_len(val) === 3n) &&
    al_eq(al_at(val, 0n), sym("__xae_wire_dag")) &&
    vecp(al_at(val, 2n)))) {
    const nodes = al_at(val, 2n);
    const tbl = xaeWireUnpackDagLoop(nodes, 0n, al_len(nodes), new Map());
    return xaeDagResolve(al_at(val, 1n), tbl);
  } else {
    return val;
  }
}

/** Extracts the numeric node id from a formatted #<pid node.local> value. */
/** @param {Pid} pid @returns {bigint} */
function xaePidNodeId(pid) {
  const s = formatSexp(pid);
  const dot = stringFind(s, ".", 6n);
  return al_int(al_sub(s, 6n, dot));
}

/** Extracts the numeric local actor id from a formatted #<pid node.local> value. */
/** @param {Pid} pid @returns {bigint} */
function xaePidLocalId(pid) {
  const s = formatSexp(pid);
  const dot = stringFind(s, ".", 6n);
  const n = al_len(s);
  return al_int(al_sub(s, al_wrap((dot + 1n)), al_wrap((n - 1n))));
}

/** Serializes an interpreted closure descriptor and its captured lexical snapshot into a pure vector for spawn. */
/** @param {readonly unknown[]} desc @param {XaeLenv} sub @returns {readonly unknown[]} */
function xaeSnapClo(desc, sub) {
  const rt0 = al_vec_get_or(desc, 10n, null);
  const rtWire = (al_truthy(xaeLamPtP(rt0)) ? cons(sym("__xae_wire_lamrt"), tail(rt0)) : rt0);
  const isLam = al_bool((!((al_vec_get_or(desc, 11n, 0n) & 8n) === 0n)));
  return [
    sym("sc"),
    al_at(desc, 1n),
    al_at(desc, 2n),
    sub,
    al_at(desc, 5n),
    al_at(desc, 6n),
    al_at(desc, 7n),
    al_vec_get_or(desc, 9n, null),
    rtWire,
    isLam,
    al_vec_get_or(desc, 12n, -1n),
    al_vec_get_or(desc, 13n, -1n)
  ];
}

/** Snapshots pure values, builtins, futures, and closures (up to bounded depth) from a lexical env for child actors. */
/** @param {XaeLenv} lenv @param {bigint} depth @param {XaeLenv} acc @returns {XaeLenv} */
function xaeSnapLenv(lenv, depth, acc) {
  if ((lenv === null)) {
    return reverse(acc);
  } else {
    const ent = head(lenv);
    const sym_2 = head(ent);
    const v = tail(ent);
    if (al_truthy(xaeFuturep(v))) {
      if ((depth > 0n)) {
        const tdesc = (al_at(v(), 1n))();
        const sub = xaeSnapLenv(al_at(tdesc, 3n), al_wrap((depth - 1n)), null);
        return xaeSnapLenv(tail(lenv), depth, cons(cons(sym_2, [sym("sfut"), xaeSnapClo(tdesc, sub)]), acc));
      } else {
        return xaeSnapLenv(tail(lenv), depth, acc);
      }
    } else if (al_truthy(xaeIsPureP(v))) {
      return xaeSnapLenv(tail(lenv), depth, cons(cons(sym_2, [sym("sv"), xaeWirePack(v)]), acc));
    } else if (al_truthy(functionp(v))) {
      const desc = v();
      if (al_eq(al_at(desc, 0n), sym("xae-builtin"))) {
        return xaeSnapLenv(tail(lenv), depth, cons(cons(sym_2, [sym("sb"), al_at(desc, 1n)]), acc));
      } else if (al_eq(al_at(desc, 0n), sym("xae-raw-ctor"))) {
        return xaeSnapLenv(tail(lenv), depth, cons(
          cons(
            sym_2,
            [
              sym("sraw"),
              al_at(desc, 1n),
              al_at(desc, 2n),
              al_at(desc, 3n),
              al_at(desc, 4n),
              al_at(desc, 6n),
              al_at(desc, 7n)
            ]
          ),
          acc
        ));
      } else if (al_eq(al_at(desc, 0n), sym("xae-trait-disp"))) {
        return xaeSnapLenv(tail(lenv), depth, cons(
          cons(sym_2, [sym("stdisp"), al_at(desc, 1n), al_at(desc, 2n), al_at(desc, 3n), al_at(desc, 4n)]),
          acc
        ));
      } else if ((al_eq(al_at(desc, 0n), sym("xae-clo")) && (depth > 0n))) {
        const sub = xaeSnapLenv(al_at(desc, 3n), al_wrap((depth - 1n)), null);
        return xaeSnapLenv(tail(lenv), depth, cons(cons(sym_2, xaeSnapClo(desc, sub)), acc));
      } else {
        return xaeSnapLenv(tail(lenv), depth, acc);
      }
    } else {
      return xaeSnapLenv(tail(lenv), depth, acc);
    }
  }
}

/** Serializes a top-level builtin or closure value into a sendable snapshot vector for actor spawn. */
/** @param {XaeCallable} fn @returns {readonly unknown[]} */
function xaeSnapFn(fn) {
  const desc = fn();
  if (al_eq(al_at(desc, 0n), sym("xae-builtin"))) {
    return [sym("sb"), al_at(desc, 1n)];
  } else if (al_eq(al_at(desc, 0n), sym("xae-raw-ctor"))) {
    return [
      sym("sraw"),
      al_at(desc, 1n),
      al_at(desc, 2n),
      al_at(desc, 3n),
      al_at(desc, 4n),
      al_at(desc, 6n),
      al_at(desc, 7n)
    ];
  } else if (al_eq(al_at(desc, 0n), sym("xae-trait-disp"))) {
    return [sym("stdisp"), al_at(desc, 1n), al_at(desc, 2n), al_at(desc, 3n), al_at(desc, 4n)];
  } else {
    return xaeSnapClo(desc, xaeSnapLenv(al_at(desc, 3n), 4n, null));
  }
}

/** Serializes non-default global bindings into pure snapshot entries transferable across OS-thread actors. */
/** @param {XaeSymMap} m @param {XaeSymList} ks @param {XaeSymMap} acc @returns {XaeSymMap} */
function xaeSnapGenvLoop(m, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const sym_2 = head(ks);
    const v = (m.get(sym_2) ?? null);
    if (al_truthy(functionp(v))) {
      const desc = v();
      if (al_eq(al_at(desc, 0n), xaeFutureSentinel)) {
        return xaeSnapGenvLoop(m, tail(ks), mapPut(acc, sym_2, [sym("sfut"), xaeSnapFn(al_at(desc, 1n))]));
      } else if (al_eq(al_at(desc, 0n), sym("xae-builtin"))) {
        if (al_eq(al_at(desc, 1n), sym_2)) {
          return xaeSnapGenvLoop(m, tail(ks), acc);
        } else {
          return xaeSnapGenvLoop(m, tail(ks), mapPut(acc, sym_2, [sym("sb"), al_at(desc, 1n)]));
        }
      } else if (al_eq(al_at(desc, 0n), sym("xae-raw-ctor"))) {
        return xaeSnapGenvLoop(m, tail(ks), mapPut(acc, sym_2, [
          sym("sraw"),
          al_at(desc, 1n),
          al_at(desc, 2n),
          al_at(desc, 3n),
          al_at(desc, 4n),
          al_at(desc, 6n),
          al_at(desc, 7n)
        ]));
      } else if (al_eq(al_at(desc, 0n), sym("xae-trait-disp"))) {
        return xaeSnapGenvLoop(m, tail(ks), mapPut(acc, sym_2, [sym("stdisp"), al_at(desc, 1n), al_at(desc, 2n), al_at(desc, 3n), al_at(desc, 4n)]));
      } else {
        const sub = xaeSnapLenv(al_at(desc, 3n), 4n, null);
        return xaeSnapGenvLoop(m, tail(ks), mapPut(acc, sym_2, xaeSnapClo(desc, sub)));
      }
    } else if (al_truthy(xaeIsPureP(v))) {
      return xaeSnapGenvLoop(m, tail(ks), mapPut(acc, sym_2, [sym("sv"), xaeWirePack(v)]));
    } else {
      return xaeSnapGenvLoop(m, tail(ks), acc);
    }
  }
}

/** Bundles global bindings, node/peer state, struct metadata, and contract mode for spawning a child actor. */
/** @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeSnapGenv(genv) {
  const m = xaeGenvBindings(genv);
  return [
    xaeSnapGenvLoop(m, mapKeys(m), new Map()),
    xaeGenvNode(genv),
    xaeGenvPeers(genv),
    xaeGenvStructs(genv),
    xaeGenvCtr(genv),
    xaeGenvCaps(genv)
  ];
}

/** Reconstructs a live lexical environment from a spawned actor's serialized closure snapshot. */
/** @param {XaeLenv} entries @param {readonly unknown[]} genv @param {XaeLenv} acc @returns {XaeLenv} */
function xaeRestoreLenv(entries, genv, acc) {
  if ((entries === null)) {
    return reverse(acc);
  } else {
    const ent = head(entries);
    const sym_2 = head(ent);
    const val = xaeRestoreVal(tail(ent), genv);
    return xaeRestoreLenv(tail(entries), genv, cons(cons(sym_2, val), acc));
  }
}

/** Materializes a serialized pure value, builtin, future, or closure snapshot inside a child actor's genv. */
/** @param {readonly unknown[]} sval @param {readonly unknown[]} genv */
function xaeRestoreVal(sval, genv) {
  const tag = al_at(sval, 0n);
  if (al_eq(tag, sym("sv"))) {
    return xaeWireUnpack(al_at(sval, 1n));
  } else if (al_eq(tag, sym("sfut"))) {
    return xaeMakeFuture(xaeRestoreVal(al_at(sval, 1n), genv));
  } else if (al_eq(tag, sym("sb"))) {
    return (xaeGenvBindings(genv).get(al_at(sval, 1n)) ?? null);
  } else if (al_eq(tag, sym("sraw"))) {
    return xaeMakeRawCtor(al_at(sval, 1n), al_at(sval, 2n), al_at(sval, 3n), al_at(sval, 4n), genv, al_at(sval, 5n), al_vec_get_or(sval, 6n, null));
  } else if (al_eq(tag, sym("stdisp"))) {
    return xaeMakeTraitDisp(al_at(sval, 1n), al_at(sval, 2n), al_at(sval, 3n), al_at(sval, 4n));
  } else {
    const rlenv = xaeRestoreLenv(al_at(sval, 3n), genv, null);
    const reqs = al_vec_get_or(sval, 5n, null);
    const ens = al_vec_get_or(sval, 6n, null);
    const ptypes = al_vec_get_or(sval, 7n, null);
    const rtWire = al_vec_get_or(sval, 8n, null);
    const rt = (
      (pairp(rtWire) && al_eq(head(rtWire), sym("__xae_wire_lamrt")))
        ? cons(xaeLamRetTag, tail(rtWire))
        : rtWire
    );
    const isLam = al_vec_get_or(sval, 9n, null);
    const restIdx = al_vec_get_or(sval, 10n, -1n);
    if (al_truthy(isLam)) {
      return xaeMakeLamClo(al_at(sval, 1n), al_at(sval, 2n), rlenv, genv, ptypes, rt, restIdx);
    } else {
      return xaeMakeCloTrc(al_at(sval, 1n), al_at(sval, 2n), rlenv, genv, al_at(sval, 4n), reqs, ens, null, ptypes, rt, restIdx, al_vec_get_or(sval, 11n, -1n));
    }
  }
}

/** Populates a newly spawned child actor's global environment from the parent's binding snapshot. */
/** @param {XaeSymMap} snapMap @param {XaeSymList} ks @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeRestoreGenvLoop(snapMap, ks, genv) {
  if ((ks === null)) {
    return genv;
  } else {
    const sym_2 = head(ks);
    const val = xaeRestoreVal((snapMap.get(sym_2) ?? null), genv);
    const ng = xaeEnvDefineGlobal(sym_2, val, genv);
    return xaeRestoreGenvLoop(snapMap, tail(ks), ng);
  }
}

/** Top-level zero-capture entry point invoked by native OS-thread (spawn ...) */
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeActorEntry(fnSnap, args, genvSnap, spawnerPid) {
  const cg0 = xaeMakeEnvEx(true);
  const cg1 = xaeGenvWithNode(cg0, al_at(genvSnap, 1n));
  const cg2 = xaeGenvWithPeers(cg1, al_at(genvSnap, 2n));
  const cg3 = xaeGenvWithStructs(cg2, al_at(genvSnap, 3n));
  const cg4 = xaeGenvWithCaps(xaeGenvWithCtr(cg3, al_at(genvSnap, 4n)), al_vec_get_or(genvSnap, 5n, xaeCapsAll()));
  const smap = al_at(genvSnap, 0n);
  const cgenv = xaeRestoreGenvLoop(smap, mapKeys(smap), cg4);
  const fn = xaeRestoreVal(fnSnap, cgenv);
  const uargs = xaeWireUnpack(args);
  const res = (() => {
    try {
      const [v, _ng] = xaeApplyTail(fn, uargs, cgenv);
      return cons(xaeOkSentinel, v);
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((pairp(res) && al_eq(head(res), xaeOkSentinel))) {
    null;
  } else {
    throw new Error("actor-crash");
  }
  return null;
}

/** Blocking mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox. */
/** @caps !actors */
function xaeRecvRawBlocking(genv) {
  return [xaeWireUnpack(recv()), genv];
}

/** Timed mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox. */
/** @caps !actors */
function xaeRecvRawTimeout(ms, genv) {
  const r = recvTimeout(ms);
  return [((r === null) ? null : cons(head(r), xaeWireUnpack(tail(r)))), genv];
}

/** Polls the actor mailbox until a monotonic nanosecond deadline (or indefinitely if negative) for recv-match. */
/** @caps (!io !actors) */
function xaeRecvMboxUntil(deadline, genv) {
  if ((deadline < 0n)) {
    return [cons(sym("ok"), xaeWireUnpack(recv())), genv];
  } else if ((deadline === 0n)) {
    const r = recvTimeout(0n);
    return [((r === null) ? null : cons(head(r), xaeWireUnpack(tail(r)))), genv];
  } else {
    const rem = (deadline - sysTimeNs());
    if ((rem <= 0n)) {
      return [null, genv];
    } else {
      const wms0 = al_div(rem, 1000000n);
      const wms = ((wms0 <= 0n) ? 1n : wms0);
      const hit = recvTimeout(wms);
      if ((hit === null)) {
        return xaeRecvMboxUntil(deadline, genv);
      } else {
        return [cons(head(hit), xaeWireUnpack(tail(hit))), genv];
      }
    }
  }
}

/** Serves (recv) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps since a raw struct may arrive. */
/** @caps !actors */
function xaeRecvLoop(genv) {
  return xaeRecvRawBlocking((al_eq(al_at(genv, 17n), sym("plain-maps")) ? mapPut(genv, 17n, null) : genv));
}

/** Serves (recv-timeout) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps for actor messages. */
/** @caps !actors */
function xaeRecvTimeoutLoop(ms, genv) {
  return xaeRecvRawTimeout(ms, (al_eq(al_at(genv, 17n), sym("plain-maps")) ? mapPut(genv, 17n, null) : genv));
}

