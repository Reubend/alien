// [Alien pure view (ts) | 216 fns, 0 structs | 6 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
function al_int(x: any): any { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** List of strings (escaped chunks, formatted lines, exports, CLI argv, suite names). */
export type XaeStrList = readonly string[];

/** List of symbols (builtin names, parameter lists, symbol key lists). */
export type XaeSymList = readonly string[];

/** Set of string keys (type params, alias DFS sets, module export/def sets, lexical shadow sets). */
export type XaeStrSet = ReadonlyMap<string, boolean>;

/** String-to-string lookup table (module privacy maps). */
export type XaeStrMap = ReadonlyMap<string, string>;

/** String-to-integer lookup table (module type-arity maps, macro gensym ownership maps). */
export type XaeStrIntMap = ReadonlyMap<string, bigint>;

/** Symbol-keyed table holding arbitrary evaluator values (global bindings, struct/type registry). */
export type XaeSymMap = ReadonlyMap<string, unknown>;

/** Pair of strings (module prefix and local name). */
export type XaeStrPair = [string, string];

/** Lexical environment association list mapping bound symbols to runtime values. */
export type XaeLenv = readonly [string, unknown][];

/** Token stream or iterative formatter work stack of tagged items (tag-code . payload). */
export type XaeTaggedList = readonly [bigint, unknown][];

/** Interpreted callable (closure, builtin, or future) represented as a 0-arg descriptor thunk. */
export type XaeCallable = (() => readonly unknown[]);

/** Result pair from high-level try helpers: (ok-bool . value-or-error-msg). */
export type XaeTryRes = [boolean, unknown];

/** Polymorphic predicate function type used by higher-order list helpers. */
export type XaePred<A> = ((a0: A) => boolean);

/** Unforgeable marker tagging normal return values inside catch-return envelopes. */
export function xaeOkSentinel(): unknown {
  return null;
}

/** Unforgeable marker tagging (return-val ...) unwind envelopes inside catch-return. */
export function xaeRetSentinel(): unknown {
  return null;
}

/** Unforgeable marker tagging raised runtime errors across catch-return boundaries. */
export function xaeErrSentinel(): unknown {
  return null;
}

/** Unforgeable cons-head marker distinguishing packed multi-values from ordinary lists. */
export function xaeMvSentinel(): unknown {
  return null;
}

/** Unforgeable cons-head marker tagging a lambda's single `-> T` return guard, distinct from (mv ...) slot guards. */
export function xaeLamRetTag(): unknown {
  return null;
}

/** Unforgeable vector-slot-0 marker identifying interpreted future thunks. */
export function xaeFutureSentinel(): unknown {
  return null;
}

/** Unforgeable vector-slot-0 marker distinguishing genuine unboxed raw-struct instances from plain boxed vectors. */
export function xaeRawStructTag(): unknown {
  return null;
}

/** Unforgeable vector-slot-0 marker distinguishing maps carrying NaN-containing keys from plain boxed vectors. */
export function xaeNanMapTag(): unknown {
  return null;
}

/** Wraps an inner struct vector (#(__struct_name f1 ... fn)) as a genuine unboxed raw-i64 or raw-f64 struct instance. */
export function xaeMakeRawStruct(rkind: string, inner: readonly unknown[]): readonly unknown[] {
  return [xaeRawStructTag, rkind, inner];
}

/** Recognizes genuine unboxed raw-struct instances without matching user-forged boxed vectors. */
export function xaeRawStructP(v: unknown): boolean {
  return (vecp(v) && (al_bool((al_len(v) === 3n)) && al_eq(al_at(v, 0n), xaeRawStructTag)));
}

/** Returns the raw-struct kind ('raw-i64 or 'raw-f64) stored on a genuine raw-struct wrapper. */
export function xaeRawStructRkind(v: readonly unknown[]): string {
  return al_at(v, 1n);
}

/** Returns the inner #(__struct_name f1 ... fn) payload vector of a genuine raw-struct wrapper. */
export function xaeRawStructInner(v: readonly unknown[]): readonly unknown[] {
  return al_at(v, 2n);
}

/** Wraps a base host map and a non-empty list of (key . val) entries whose keys contain IEEE NaN. */
export function xaeMakeNanMap(base: ReadonlyMap<unknown, unknown>, nans: readonly unknown[]): readonly unknown[] {
  return [xaeNanMapTag, base, nans];
}

/** Recognizes wrapped maps carrying NaN-containing keys without matching user-forged boxed vectors. */
export function xaeNanMapP(v: unknown): boolean {
  return (vecp(v) && (al_bool((al_len(v) === 3n)) && al_eq(al_at(v, 0n), xaeNanMapTag)));
}

/** Returns the non-NaN host map inside a wrapped nan-map. */
export function xaeNanMapBase(v: readonly unknown[]): ReadonlyMap<unknown, unknown> {
  return al_at(v, 1n);
}

/** Returns the (key . val) list of NaN-key entries inside a wrapped nan-map. */
export function xaeNanMapEntries(v: readonly unknown[]): readonly unknown[] {
  return al_at(v, 2n);
}

/** Recognizes any user map value (native host map or wrapped nan-map). */
export function xaeMapp(v: unknown): boolean {
  return (mapp(v) ? true : xaeNanMapP(v));
}

/** Recognizes any user vector value (boxed vec or raw-struct wrapper, excluding wrapped nan-maps). */
export function xaeVecp(v: unknown): boolean {
  return (vecp(v) && al_bool((!al_truthy(xaeNanMapP(v)))));
}

/** Recognizes a plain boxed vector (excluding raw-struct wrappers and wrapped nan-maps). */
export function xaePlainVecP(v: unknown): boolean {
  return (vecp(v) && (al_bool((!al_truthy(xaeRawStructP(v)))) && al_bool((!al_truthy(xaeNanMapP(v))))));
}

/** Returns the total entry count of a native host map or wrapped nan-map. */
export function xaeMapLenVal(m: unknown): bigint {
  if (al_truthy(xaeNanMapP(m))) {
    return al_wrap((al_len(xaeNanMapBase(m)) + al_len(xaeNanMapEntries(m))));
  } else {
    return al_len(m);
  }
}

/** Returns the underlying payload vector for either a genuine raw-struct wrapper or a plain boxed vec. */
export function xaeVecUnwrap(v: readonly unknown[]): readonly unknown[] {
  if (al_truthy(xaeRawStructP(v))) {
    return al_at(v, 2n);
  } else {
    return v;
  }
}

/** Unwinds evaluation to the enclosing evaluator boundary with an error envelope. */
export function xaeRaise(msg: string): unknown {
  throw cons(xaeErrSentinel, msg);
}

/**
 * Errors the compiled runtime reports WITHOUT a trailing newline (user (error ...) and parse-lisp errors): xa-try must return
 * exactly the same string as compiled code, so these are carried as #(nonl msg) and unwrapped at the boundaries.
 */
export function xaeRaiseNonl(msg: string): unknown {
  throw cons(xaeErrSentinel, [sym("nonl"), msg]);
}

/** Unwraps the raw error string from either a plain message or a #(nonl msg) wrapper. */
export function xaeErrText(m: unknown): unknown {
  if (vecp(m)) {
    return al_at(m, 1n);
  } else {
    return m;
  }
}

/** Recognizes packed multi-value envelopes produced by (values ...) with 2+ results. */
export function xaeMvp(v: unknown): boolean {
  return (pairp(v) && al_eq(head(v), xaeMvSentinel));
}

/** Truncates a multi-value envelope to its primary (first) value for single-value contexts. */
export function xaeSingle(v: unknown): unknown {
  if ((pairp(v) && al_eq(head(v), xaeMvSentinel))) {
    return al_list_head_or(tail(v), null);
  } else {
    return v;
  }
}

/** Checks whether an integer fits in Alien's signed 61-bit tagged fixnum range (O(1) tag check). */
export function xaeFix61p(n: unknown): unknown {
  return fixnump(n);
}

/** Inline single-value extraction macro avoiding function-call overhead on non-pair values. */
// macro
export function xaeSingleM(v: unknown): unknown {
  return [sym("let"), [[sym("_v#"), v]], [sym("if"), [sym("and"), [sym("pairp"), sym("_v#")], [sym("eq"), [sym("car"), sym("_v#")], sym("xae-mv-sentinel")]], [sym("list-head-or"), [sym("cdr"), sym("_v#")], null], sym("_v#")]];
}

/** Inline recursion-depth cap check macro avoiding non-inlined helper calls on every expression. */
// macro
export function xaeDepthLimitM(d: unknown, genv: unknown): unknown {
  return [sym("and"), [sym("fx>="), d, 2500n], [sym("or"), [sym("fx>="), d, 12000n], [sym("at"), genv, 4n]]];
}

/** Wraps an arbitrary-precision integer modulo 2^61 into signed 61-bit fixnum range. */
export function xaeToFix61(n: unknown): unknown {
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
function xaeExprNoTcP(e: unknown): boolean {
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
function xaeBodyNoTcP(body: unknown): boolean {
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
export function xaeCloFlags(reqs: unknown, ens: unknown, decs: unknown, ptypes: unknown, rt: unknown, restIdx: bigint): bigint {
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
function xaeAnyHotBiP(xs: unknown): boolean {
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
function xaeLenvHasHotBiP(nlenv: unknown, stop: unknown): boolean {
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
function xaeGenvMarkHotIf(sym_2: string, genv: readonly unknown[]): readonly unknown[] {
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
export function xaeMakeCloTrc(params: unknown, body: unknown, lenv: XaeLenv, genv: readonly unknown[], name: unknown, reqs: unknown, ens: unknown, decs: unknown, ptypes: unknown, rt: unknown, restIdx: bigint, caps: unknown): XaeCallable {
  const f0 = xaeCloFlags(reqs, ens, decs, ptypes, rt, restIdx);
  const f1 = ((al_truthy(xaeAnyHotBiP(params)) || al_truthy(xaeLenvHasHotBiP(lenv, null))) ? (f0 | 32n) : f0);
  const f2 = (((!((f1 & 4n) === 0n)) && al_truthy(xaeBodyNoTcP(body))) ? (f1 | 128n) : f1);
  const desc = [sym("xae-clo"), params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, f2, restIdx, caps];
  return (() => {
    return desc;
  });
}

/** Builds an interpreted closure that keeps its caller's capability context (impl methods, accessors, wrappers). */
export function xaeMakeCloTr(params: unknown, body: unknown, lenv: XaeLenv, genv: readonly unknown[], name: unknown, reqs: unknown, ens: unknown, decs: unknown, ptypes: unknown, rt: unknown, restIdx: bigint): XaeCallable {
  return xaeMakeCloTrc(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, restIdx, -1n);
}

/** Builds a non-variadic interpreted closure carrying contracts plus parameter/return runtime type guards. */
export function xaeMakeCloT(params: unknown, body: unknown, lenv: XaeLenv, genv: readonly unknown[], name: unknown, reqs: unknown, ens: unknown, decs: unknown, ptypes: unknown, rt: unknown): XaeCallable {
  return xaeMakeCloTr(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, -1n);
}

/**
 * Builds an anonymous `lambda` closure: flags bit 3 (8) marks a typed lambda, whose parameter guards fail with compiled
 * code's lambda-specific message (a def may itself be named |<lambda>|, so the name cannot tell them apart). A lambda
 * keeps the capability context of whoever calls it, as its latent effects are charged to that caller.
 */
export function xaeMakeLamClo(params: unknown, body: unknown, lenv: XaeLenv, genv: readonly unknown[], ptypes: unknown, rt: unknown, restIdx: bigint): XaeCallable {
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
export function xaeMakeCloCd(params: unknown, body: unknown, lenv: XaeLenv, genv: readonly unknown[], name: unknown, reqs: unknown, ens: unknown, decs: unknown): XaeCallable {
  return xaeMakeCloT(params, body, lenv, genv, name, reqs, ens, decs, null, null);
}

/** Builds an interpreted closure with requires/ensures contracts and no decreases or type guards. */
export function xaeMakeCloC(params: unknown, body: unknown, lenv: XaeLenv, genv: readonly unknown[], name: unknown, reqs: unknown, ens: unknown): XaeCallable {
  return xaeMakeCloCd(params, body, lenv, genv, name, reqs, ens, null);
}

/** Builds a plain interpreted closure with no contracts or runtime type annotations. */
export function xaeMakeClo(params: unknown, body: unknown, lenv: XaeLenv, genv: readonly unknown[], name: unknown): XaeCallable {
  return xaeMakeCloC(params, body, lenv, genv, name, null, null);
}

/** Wraps a builtin name in a zero-arg descriptor closure for uniform functionp/eq parity. */
export function xaeMakeBuiltin(bname: string): XaeCallable {
  const desc = [sym("xae-builtin"), bname];
  return (() => {
    return desc;
  });
}

/**
 * Wraps an unboxed raw-struct constructor descriptor so user code cannot forge raw struct instances via vec;
 * `reqs` carries the declared field invariants, checked under --check-contracts like any other requires clause.
 */
export function xaeMakeRawCtor(params: unknown, tag: string, rkind: string, ptypes: unknown, genv: readonly unknown[], name: unknown, reqs: unknown): XaeCallable {
  const desc = [sym("xae-raw-ctor"), params, tag, rkind, ptypes, genv, name, reqs];
  return (() => {
    return desc;
  });
}

/** Wraps a thunk closure and memoization id in a future descriptor closure. */
export function xaeMakeFutureId(fid: bigint, val: unknown): XaeCallable {
  const desc = [xaeFutureSentinel, val, fid];
  return (() => {
    return desc;
  });
}

/** Wraps a restored or uncached thunk in a future descriptor closure with id -1. */
export function xaeMakeFuture(val: unknown): XaeCallable {
  return xaeMakeFutureId(-1n, val);
}

/** Recognizes interpreted future objects without misclassifying ordinary closures. */
export function xaeFuturep(v: unknown): boolean {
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
function xaeGenvBindings(genv: readonly unknown[]): XaeSymMap {
  return al_at(genv, 0n);
}

/** Reads the local distributed-actor node descriptor from evaluator state. */
export function xaeGenvNode(genv: readonly unknown[]): unknown {
  return al_at(genv, 1n);
}

/** Reads the map of connected remote actor peer nodes from evaluator state. */
export function xaeGenvPeers(genv: readonly unknown[]): ReadonlyMap<unknown, unknown> {
  return al_at(genv, 2n);
}

/** Reads the set of child actor pids that reported internal crash tags. */
export function xaeGenvCrashed(genv: readonly unknown[]): ReadonlyMap<unknown, unknown> {
  return al_at(genv, 3n);
}

/** Returns whether this evaluator instance runs inside a spawned child actor thread. */
export function xaeGenvIsChild(genv: readonly unknown[]): boolean {
  return al_at(genv, 4n);
}

/** Reads the struct/ADT descriptor and type-declaration registry from evaluator state. */
export function xaeGenvStructs(genv: readonly unknown[]): XaeSymMap {
  return al_at(genv, 5n);
}

/** Reads the selective-receive mailbox stash of unmatched actor messages. */
export function xaeGenvStash(genv: readonly unknown[]): readonly unknown[] {
  return al_at(genv, 6n);
}

/** Reads the unique environment identity used to detect cross-environment closure calls. */
export function xaeGenvId(genv: readonly unknown[]): unknown {
  return al_at(genv, 7n);
}

/** Returns t iff genv is a sandboxed pure macro-expansion environment where effectful builtins are forbidden. */
export function xaeGenvPureP(genv: readonly unknown[]): boolean {
  const gid = xaeGenvId(genv);
  return (pairp(gid) && al_eq(head(gid), sym("pure-env")));
}

/** Reads the current non-tail evaluation nesting depth for recursion-limit enforcement. */
// local
function xaeGenvDepth(genv: readonly unknown[]): bigint {
  return al_at(genv, 8n);
}

/** Reads whether --check-contracts runtime contract checking is enabled. */
export function xaeGenvCtr(genv: readonly unknown[]): boolean {
  return al_at(genv, 9n);
}

/** Reads the (depth . pending-return-types) frame used for O(1)-stack typed tail calls. */
export function xaeGenvChk(genv: readonly unknown[]): unknown {
  return al_at(genv, 10n);
}

/** Reads the (next-id . results-map) future memoization cache from evaluator state. */
export function xaeGenvFcache(genv: readonly unknown[]): unknown {
  return al_at(genv, 11n);
}

/** 12: task barrier flag (t while evaluating a pmap/pmap-vec/pfold/force/par-let task body outside any catch-return of that body) */
export function xaeGenvBarrier(genv: readonly unknown[]): boolean {
  return al_at(genv, 12n);
}

/** Reads the current xa-try nesting depth from evaluator state (0 outside xa-try). */
export function xaeGenvTryDepth(genv: readonly unknown[]): bigint {
  return al_at(genv, 13n);
}

/** Reads the cached native xa-try nestability probe result (0 unchecked, 1 nestable, -1 not nestable). */
export function xaeGenvNestTry(genv: readonly unknown[]): bigint {
  return al_at(genv, 14n);
}

/** Reads the active with-arena nesting depth (capped at 64 for compiled-runtime parity). */
export function xaeGenvArenaDepth(genv: readonly unknown[]): bigint {
  return al_at(genv, 15n);
}

/** Returns non-zero once any hot pure builtin has been globally redefined, disabling direct fast paths. */
// local
function xaeGenvHotRedef(genv: readonly unknown[]): bigint {
  return al_at(genv, 16n);
}

/** Only certified closed CLI programs may omit raw-wrapper reconciliation in native HAMT operations. */
// local
function xaeGenvPlainMapsP(genv: readonly unknown[]): boolean {
  return al_eq(al_at(genv, 17n), sym("plain-maps"));
}

/** Returns updated evaluator state with a replaced global binding map. */
export function xaeGenvWithBindings(genv: readonly unknown[], nb: XaeSymMap): readonly unknown[] {
  return mapPut(genv, 0n, nb);
}

/** Returns updated evaluator state with a replaced local distributed node descriptor. */
export function xaeGenvWithNode(genv: readonly unknown[], nn: unknown): readonly unknown[] {
  return mapPut(genv, 1n, nn);
}

/** Returns updated evaluator state with a replaced remote actor peer table. */
export function xaeGenvWithPeers(genv: readonly unknown[], np: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  return mapPut(genv, 2n, np);
}

/** Returns updated evaluator state with a replaced crashed-child pid set. */
export function xaeGenvWithCrashed(genv: readonly unknown[], nc: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  return mapPut(genv, 3n, nc);
}

/** Returns updated evaluator state with a replaced struct/ADT metadata registry. */
export function xaeGenvWithStructs(genv: readonly unknown[], ns: XaeSymMap): readonly unknown[] {
  return mapPut(genv, 5n, ns);
}

/** Returns updated evaluator state with a replaced selective-receive message stash. */
export function xaeGenvWithStash(genv: readonly unknown[], nst: readonly unknown[]): readonly unknown[] {
  return mapPut(genv, 6n, nst);
}

/** Returns updated evaluator state with a replaced non-tail recursion depth counter. */
export function xaeGenvWithDepth(genv: readonly unknown[], nd: bigint): readonly unknown[] {
  return mapPut(genv, 8n, nd);
}

/** Returns updated evaluator state with contract-checking mode toggled. */
export function xaeGenvWithCtr(genv: readonly unknown[], nc: boolean): readonly unknown[] {
  return mapPut(genv, 9n, nc);
}

/** Returns updated evaluator state with a replaced pending typed-return check frame. */
export function xaeGenvWithChk(genv: readonly unknown[], nck: unknown): readonly unknown[] {
  return mapPut(genv, 10n, nck);
}

/** Returns updated evaluator state with a replaced future memoization cache. */
export function xaeGenvWithFcache(genv: readonly unknown[], nfc: unknown): readonly unknown[] {
  return mapPut(genv, 11n, nfc);
}

/** Returns updated evaluator state with the parallel-task catch-return barrier flag updated. */
export function xaeGenvWithBarrier(genv: readonly unknown[], nb: boolean): readonly unknown[] {
  return mapPut(genv, 12n, nb);
}

/** Returns updated evaluator state with a replaced xa-try nesting depth. */
export function xaeGenvWithTryDepth(genv: readonly unknown[], td: bigint): readonly unknown[] {
  return mapPut(genv, 13n, td);
}

/** Returns updated evaluator state with a replaced native xa-try nestability cache flag. */
export function xaeGenvWithNestTry(genv: readonly unknown[], nt: bigint): readonly unknown[] {
  return mapPut(genv, 14n, nt);
}

/** Returns updated evaluator state with the active with-arena nesting depth updated. */
export function xaeGenvWithArenaDepth(genv: readonly unknown[], nad: bigint): readonly unknown[] {
  return mapPut(genv, 15n, nad);
}

/** Reads the running function's capability context (slot 18) without `vec-get-or` overhead. */
export function xaeGenvCaps(genv: readonly unknown[]): bigint {
  if ((al_len(genv) > 18n)) {
    return al_at(genv, 18n);
  } else {
    return 767n;
  }
}

/** Returns updated evaluator state with a replaced capability context. */
export function xaeGenvWithCaps(genv: readonly unknown[], c: bigint): readonly unknown[] {
  return mapPut(genv, 18n, c);
}

/** Searches lexical bindings by symbol identity (4x unrolled to minimize loop calls on deeper frames). */
export function xaeLenvFind<K, V>(sym_2: K, lenv: readonly [K, V][]): unknown {
  if ((lenv === null)) {
    return null;
  } else {
    const e0 = head(lenv);
    const r1 = tail(lenv);
    if (al_eq(e0[0], sym_2)) {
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
export function xaeUnboundSentinel(): unknown {
  return null;
}

/**
 * Rejects a trait method named outside call-head position. Wave-T9C resolves every trait call statically to its
 * impl helper, so the compiler has no dispatcher object to pass around and rejects the bare name; the evaluator's
 * internal dispatcher binding must not make a first-class trait method work here but not when compiled.
 */
// local
function xaeChkNotTraitValue(sym_2: string, v: unknown): unknown {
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
function xaeEnvLookup(sym_2: string, lenv: XaeLenv, genv: readonly unknown[]): unknown {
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
export function xaeHotBiP(sym_2: string): boolean {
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
export function xaeEnvDefineGlobal(sym_2: string, val: unknown, genv: readonly unknown[]): readonly unknown[] {
  const g1 = xaeGenvWithBindings(genv, mapPut(xaeGenvBindings(genv), sym_2, val));
  if (((xaeGenvHotRedef(g1) === 0n) && al_truthy(xaeHotBiP(sym_2)))) {
    return mapPut(g1, 16n, 1n);
  } else {
    return g1;
  }
}

/** Tests whether every element of a proper list satisfies a predicate (tail-recursive). */
export function xaeListAllP<A>(pred: XaePred<A>, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xaeListAllP(pred, tail(xs));
  } else {
    return null;
  }
}

/** Tests whether any element of a proper list satisfies a predicate (tail-recursive). */
export function xaeListAnyP<A>(pred: XaePred<A>, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return true;
  } else {
    return xaeListAnyP(pred, tail(xs));
  }
}

/** Maps a function over a proper list using an accumulator (tail-recursive). */
export function xaeListMapAcc<A, B>(f: ((a0: A) => B), xs: readonly A[], acc: readonly B[]): readonly B[] {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeListMapAcc(f, tail(xs), cons(f(head(xs)), acc));
  }
}

/** Counts elements of a proper list tail-recursively, returning -1 on improper/dotted tails. */
export function xaeProperListLenLoop(xs: unknown, acc: bigint): bigint {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xaeProperListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Verifies a value is a proper list and returns its length, raising a formatted error otherwise. */
export function xaeCheckProperList(xs: unknown, who: string): bigint {
  const n = xaeProperListLenLoop(xs, 0n);
  if ((n < 0n)) {
    return xaeRaise((who + ": expected proper list, got " + xaeFormatSexp(xs)));
  } else {
    return n;
  }
}

/** Maps a runtime value to the compiler-parity type name used in error diagnostics. */
export function xaeTypeName(v: unknown): string {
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
export function xaeArityDisplayName(fnName: unknown): string {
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
export function xaeRaiseArity(fnName: unknown, expected: bigint, got: bigint): unknown {
  return xaeRaise(("Arity mismatch: " + xaeArityDisplayName(fnName) + " expects " + al_str(expected) + ((expected === 1n) ? " argument, got " : " arguments, got ") + al_str(got)));
}

/** Raises a minimum-arity mismatch error for variadic callables like funcall and apply. */
export function xaeRaiseArityMin(fnName: unknown, minN: bigint, got: bigint): unknown {
  return xaeRaise(("Arity mismatch: " + xaeArityDisplayName(fnName) + " expects at least " + al_str(minN) + ((minN === 1n) ? " argument, got " : " arguments, got ") + al_str(got)));
}

/** Tests whether a list has strictly more than a threshold number of pairs without scanning the full tail. */
export function xaeLenGtP(xs: unknown, lim: bigint): boolean {
  if ((lim <= 0n)) {
    return pairp(xs);
  } else if (pairp(xs)) {
    return xaeLenGtP(tail(xs), al_wrap((lim - 1n)));
  } else {
    return null;
  }
}

/** Enforces zero-argument arity for nullary builtins. */
export function xaeArity0(args: unknown, name: unknown): unknown {
  if ((args === null)) {
    return null;
  } else {
    return xaeRaiseArity("function", 0n, xaeProperListLenLoop(args, 0n));
  }
}

/** Enforces unary arity and extracts the single argument for 1-arg builtins. */
export function xaeArity1(args: unknown, name: unknown): unknown {
  if ((pairp(args) && (tail(args) === null))) {
    return head(args);
  } else {
    return xaeRaiseArity("function", 1n, xaeProperListLenLoop(args, 0n));
  }
}

/** Enforces binary arity for 2-arg builtins. */
export function xaeArity2(args: unknown, name: unknown): unknown {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    return args;
  } else {
    return xaeRaiseArity("function", 2n, xaeProperListLenLoop(args, 0n));
  }
}

/** Enforces ternary arity for 3-arg builtins. */
export function xaeArity3(args: unknown, name: unknown): unknown {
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
export function xaeArity4(args: unknown, name: unknown): unknown {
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
export function xaeExpectInt(v: unknown, name: unknown): unknown {
  if (numberp(v)) {
    return v;
  } else {
    return xaeRaise("Expected integer");
  }
}

/** Validates that an index argument is a 61-bit fixnum, rejecting BigInt indices for AOT parity. */
export function xaeExpectIdx(v: unknown, name: unknown): unknown {
  if ((numberp(v) && al_truthy(xaeFix61p(v)))) {
    return v;
  } else {
    return xaeRaise("Expected integer");
  }
}

/** Validates a vec, packed-vec or slice index: like compiled code, any non-fixnum (another type or a BigInt) is out of bounds. */
export function xaeExpectCidx(v: unknown, name: unknown): unknown {
  if ((numberp(v) && al_truthy(xaeFix61p(v)))) {
    return v;
  } else {
    return xaeRaise("Index out of bounds");
  }
}

/** Validates that a value is an integer within signed 64-bit raw i64 range, raising overflow or type error. */
export function xaeExpectI64(v: unknown, name: unknown): unknown {
  if (al_truthy(xaeFix64p(v))) {
    return v;
  } else if (numberp(v)) {
    return xaeRaise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
  } else {
    return xaeRaise(("Type error: expected i64, got " + xaeTypeName(v)));
  }
}

/** Validates that a builtin argument is a string. */
export function xaeExpectStr(v: unknown, name: unknown): unknown {
  if (stringp(v)) {
    return v;
  } else {
    return xaeRaise("Expected string");
  }
}

/** Validates that an argument is a vector, matching compiled runtime error messages per caller builtin. */
export function xaeExpectVec(v: unknown, name: unknown): unknown {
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
export function xaeExpectMap(v: unknown, name: unknown): unknown {
  if (al_truthy(xaeMapp(v))) {
    return v;
  } else {
    return xaeRaise("Expected map");
  }
}

/** Validates that a builtin argument is an actor pid. */
export function xaeExpectPid(v: unknown, name: unknown): unknown {
  if (al_truthy(pidp(v))) {
    return v;
  } else {
    return xaeRaise("Expected pid");
  }
}

/** Validates that a builtin argument is a byte slice. */
export function xaeExpectSlice(v: unknown, name: unknown): unknown {
  if (al_truthy(slicep(v))) {
    return v;
  } else {
    return xaeRaise("Expected slice");
  }
}

/** Validates that an argument is numeric (f64 or integer) with caller-specific type error parity. */
export function xaeExpectF64num(v: unknown, name: unknown): unknown {
  if ((f64p(v) || numberp(v))) {
    return v;
  } else if ((al_equal(name, "f64-vec-from-list") || al_equal(name, "f64-vec-set"))) {
    return xaeRaise(("expected an f64 value, got " + xaeTypeName(v)));
  } else {
    return xaeRaise("Expected integer");
  }
}

/** Validates that a proper list contains only strings. */
export function xaeCheckStrList(xs: unknown, who: unknown): unknown {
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
export function xaeCheckStrListLong(xs: unknown): unknown {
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
export function xaeCheckSymList(xs: unknown, who: unknown): unknown {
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
export function xaeEscChar(cc: bigint, ch: string): string {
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
export function xaeEscLoop(s: string, idx: bigint, lim: bigint, acc: XaeStrList): string {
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
export function xaeEscapeStr(s: string): string {
  return xaeEscLoop(s, 0n, al_len(s), ["\""]);
}

/** Recognizes 2-element (quote x) lists so the formatter prints them using shorthand 'x syntax. */
export function xaeIsQuoteForm(v: unknown): boolean {
  return (
    pairp(v) &&
    (al_eq(head(v), sym("quote")) && (pairp(tail(v)) && al_bool((tail(tail(v)) === null))))
  );
}

/** Splits a pair chain into reversed proper elements and its final tail (nil or dotted cdr). */
export function xaeCollectList(cur: unknown, acc: readonly unknown[]): [readonly unknown[], unknown] {
  if (pairp(cur)) {
    return xaeCollectList(tail(cur), cons(head(cur), acc));
  } else {
    return cons(acc, cur);
  }
}

/** Pushes reversed list elements separated by spaces onto the iterative formatter work stack. */
export function xaePushRevElems(relems: readonly unknown[], stk: XaeTaggedList): XaeTaggedList {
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
export function xaePushVecElems(v: readonly unknown[], idx: bigint, stk: XaeTaggedList): XaeTaggedList {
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
export function xaeFmtLoop(stk: XaeTaggedList, out: XaeStrList): string {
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
        const relems = col[0];
        const tail_2 = col[1];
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
export function xaeFormatSexp(val: unknown): string {
  return xaeFmtLoop([cons(1n, val)], null);
}

/** Tail-recursively builds an indentation string using 8-space chunks to minimize consing. */
export function xaeSpacesLoop(n: bigint, acc: XaeStrList): string {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else if ((n >= 8n)) {
    return xaeSpacesLoop(al_wrap((n - 8n)), cons("        ", acc));
  } else {
    return xaeSpacesLoop(al_wrap((n - 1n)), cons(" ", acc));
  }
}

/** Returns a string of n ASCII spaces for pretty-printer indentation. */
export function xaeSpaces(n: bigint): string {
  return xaeSpacesLoop(n, null);
}

/** Formats a list of values with xae-format-sexp joined by a fixed separator string. */
export function xaeFmtListSep(xs: readonly unknown[], sep: string, acc: XaeStrList): string {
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
export function xaeFmtPrettyItems(xs: readonly unknown[], ind: bigint, pad: string, acc: XaeStrList): string {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = (pad + xaeFormatPretty(head(xs), ind));
    return xaeFmtPrettyItems(tail(xs), ind, pad, cons(s, acc));
  }
}

/** 88-column pretty printer for def/let/par-let/if/progn forms matching native format-program. */
export function xaeFormatPretty(val: unknown, ind: bigint): string {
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
export function xaeFormatProgramLoop(forms: readonly unknown[], acc: XaeStrList): string {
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
export function xaeFormatProgram(forms: unknown): string {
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
function xaeSkipComment(s: string, idx: bigint, n: bigint): bigint {
  const end = bytesFindByte(s, idx, 10n);
  if ((end < 0n)) {
    return n;
  } else {
    return end;
  }
}

/** Translates backslash escape characters inside string and |symbol| literals. */
export function xaeUnescChar(cc: bigint, ch: string): string {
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
export function xaeScanStr(s: string, idx: bigint, n: bigint, segStart: bigint, acc: XaeStrList, term: bigint): [bigint, string] {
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
function xaeTokLoop(s: string, start: bigint, n: bigint, acc: XaeTaggedList): XaeTaggedList {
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
        return xaeTokLoop(s, res[0], n, cons(cons(4n, res[1]), acc));
      }
      case 124n:
      {
        const res = xaeScanStr(s, next, n, next, null, 124n);
        return xaeTokLoop(s, res[0], n, cons(cons(10n, res[1]), acc));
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
function xaeTokAtom(s: string, idx: bigint, next: bigint, n: bigint, acc: XaeTaggedList): XaeTaggedList {
  const end = bytesScanAtom(s, next);
  return xaeTokLoop(s, end, n, cons(cons(5n, al_sub(s, idx, end)), acc));
}

/** Checks whether every byte in a string slice is an ASCII decimal digit. */
export function xaeAllDigits(s: string, idx: bigint, n: bigint): boolean {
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
export function xaeIsIntStr(s: string): boolean {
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
export function xaeFlDigits(s: string, i: bigint, n: bigint): bigint {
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
export function xaeFlExpEnd(s: string, i: bigint, n: bigint): bigint {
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
export function xaeFlLitP(s: string): boolean {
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
function xaeParseAtom(s: string): unknown {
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
export function xaeWrapQuotes(val: unknown, qs: readonly bigint[]): unknown {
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
export function xaeDotMarker(): number {
  return (f64_2(0n) / f64_2(0n));
}

/** Detects the NaN dotted-pair sentinel produced exclusively by an unescaped bare "." token. */
export function xaeDotP(x: unknown): boolean {
  return (f64p(x) && al_bool((!(x === x))));
}

/** Converts a non-structural dotted-pair sentinel back into the ordinary symbol '. */
export function xaeUndot(x: unknown): unknown {
  if (al_truthy(xaeDotP(x))) {
    return sym(".");
  } else {
    return x;
  }
}

/** Reverses accumulated frame elements while restoring any non-structural dot sentinels to symbols. */
export function xaeFixDots(ritems: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((ritems === null)) {
    return acc;
  } else {
    return xaeFixDots(tail(ritems), cons(xaeUndot(head(ritems)), acc));
  }
}

/** Reverses elements before a penultimate dot onto the dotted tail cdr. */
export function xaeBuildDottedRev(ritems: readonly unknown[], acc: unknown): unknown {
  if ((ritems === null)) {
    return acc;
  } else {
    return xaeBuildDottedRev(tail(ritems), cons(xaeUndot(head(ritems)), acc));
  }
}

/** Checks whether a reversed frame ends with the valid dotted-pair pattern (a ... . b). */
export function xaeHasDotPenult(ritems: readonly unknown[]): boolean {
  return (
    pairp(ritems)
      ? (pairp(tail(ritems)) ? (pairp(tail(tail(ritems))) ? xaeDotP(head(tail(ritems))) : null) : null)
      : null
  );
}

/** Finalizes a closed list or #(...) vector frame, rejecting dotted pairs inside vector literals. */
export function xaeCloseFrame(fkind: bigint, ritems: readonly unknown[]): unknown {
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
function xaeParseAttach(val: unknown, stk: readonly (readonly unknown[])[], kstk: readonly bigint[], qstk: readonly (readonly bigint[])[], toks: XaeTaggedList): readonly unknown[] {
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
function xaeParseLoop(toks: XaeTaggedList, stk: readonly (readonly unknown[])[], kstk: readonly bigint[], qstk: readonly (readonly bigint[])[]): readonly unknown[] {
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
function xaeInternToks(toks: XaeTaggedList, m: ReadonlyMap<unknown, unknown>, acc: XaeTaggedList): XaeTaggedList {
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
export function xaeSkipShebang(s: string, n: bigint): bigint {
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
function xaeInternPushVecRaw(v: readonly unknown[], i: bigint, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeInternPushVecRaw(v, al_wrap((i - 1n)), cons(al_at(v, i), stk));
  }
}

/** O(1)-stack fast-path check: true iff `stk` contains any string or BigInt literal that may need eq-interning. */
// local
function xaeInternNeedP(stk: unknown): boolean {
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
function xaeInternListLen(x: unknown, n: bigint): bigint {
  if (pairp(x)) {
    return xaeInternListLen(tail(x), al_wrap((n + 1n)));
  } else {
    return n;
  }
}

/** Returns the terminating tail (nil or dotted atom) of a pair chain (O(1) stack). */
// local
function xaeInternListTail(x: unknown): unknown {
  if (pairp(x)) {
    return xaeInternListTail(tail(x));
  } else {
    return x;
  }
}

/** Collects the spine elements of a possibly improper list in reverse order (O(1) stack). */
// local
function xaeInternRevSpine(x: unknown, acc: unknown): unknown {
  if (pairp(x)) {
    return xaeInternRevSpine(tail(x), cons(head(x), acc));
  } else {
    return acc;
  }
}

/** Pushes reversed list items as `(0 . item)` visit frames onto `stk` so they run in source order. */
// local
function xaeInternPushRev(rxs: unknown, stk: unknown): unknown {
  if ((rxs === null)) {
    return stk;
  } else {
    return xaeInternPushRev(tail(rxs), cons(cons(0n, head(rxs)), stk));
  }
}

/** Pushes vector elements `0..i` as `(0 . item)` visit frames onto `stk` so they run in source order. */
// local
function xaeInternPushVec(v: readonly unknown[], i: bigint, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeInternPushVec(v, al_wrap((i - 1n)), cons(cons(0n, al_at(v, i)), stk));
  }
}

/** Pops `n` interned values from `vals` onto `acc` (nil or dotted tail), returning `(built . rest-vals)`. */
// local
function xaeInternPopN(n: bigint, vals: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(acc, vals);
  } else {
    return xaeInternPopN(al_wrap((n - 1n)), tail(vals), cons(head(vals), acc));
  }
}

/** True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (O(1) stack copy-on-write). */
// local
function xaeInternSameP(a: unknown, b: unknown): boolean {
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
function xaeInternVecSameP(xs: unknown, v: readonly unknown[], i: bigint): boolean {
  if ((xs === null)) {
    return true;
  } else {
    return (al_eq(head(xs), al_at(v, i)) ? xaeInternVecSameP(tail(xs), v, al_wrap((i + 1n))) : null);
  }
}

/** O(1)-stack iterative worklist interning strings and BigInts in source order with copy-on-write sharing. */
// local
function xaeInternLoop(stk: unknown, vals: unknown, m: ReadonlyMap<unknown, unknown>): unknown {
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
function xaeInternAst(x: unknown, m: ReadonlyMap<unknown, unknown>): unknown {
  if (al_truthy(xaeInternNeedP([x]))) {
    return xaeInternLoop([cons(0n, x)], null, m);
  } else {
    return [x, m];
  }
}

/** Parses Alien source via the native builtin `try-parse-lisp` and interns string/BigInt literals for eq parity. */
export function xaeParseLisp(src: string): readonly unknown[] {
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
export function xaeAssq(k: unknown, xs: readonly unknown[]): unknown {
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
function xaeHmix(h: bigint, x: bigint): bigint {
  return (al_wrap(((h | x) * 1099511628211n)) & 1152921504606846975n);
}

/**
 * Cheap O(1) shape code (type tag plus length or low payload bits) feeding the eq-identity table hash.
 * Alien exposes no pointer-address builtin, so bucketing uses this allocation-free shallow fingerprint.
 */
// local
function xaeShapeCode(x: unknown): bigint {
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
function xaeNodeHash(x: unknown): bigint {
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
export function xaeEqtNew(): ReadonlyMap<unknown, unknown> {
  return new Map();
}

/** Tests pointer-identity membership of node x in an eq-identity set table in O(1) bucket probes. */
export function xaeEqtHas(tab: ReadonlyMap<unknown, unknown>, x: unknown): boolean {
  const b = al_map_get_or(tab, xaeNodeHash(x), null);
  return ((!(b === null)) ? xaeMemq(x, tail(b)) : null);
}

/**
 * Adds node x to an eq-identity set table, never dropping an existing entry and capping one bucket at 64
 * so a long run of shape-identical (and therefore unshared) list cells cannot make probes quadratic.
 */
export function xaeEqtAdd(tab: ReadonlyMap<unknown, unknown>, x: unknown): ReadonlyMap<unknown, unknown> {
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
export function xaeEqtGet(tab: ReadonlyMap<unknown, unknown>, x: unknown): unknown {
  const b = al_map_get_or(tab, xaeNodeHash(x), null);
  if ((b === null)) {
    return null;
  } else {
    return xaeAssq(x, tail(b));
  }
}

/** Records a (node . value) memo entry, never dropping an existing entry and capping one bucket at 64. */
export function xaeEqtPut(tab: ReadonlyMap<unknown, unknown>, x: unknown, v: unknown): ReadonlyMap<unknown, unknown> {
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
export function xaePushVecWork<A>(v: readonly A[], idx: bigint, stk: readonly A[]): readonly A[] {
  if ((idx < 0n)) {
    return stk;
  } else {
    return xaePushVecWork(v, al_wrap((idx - 1n)), cons(al_at(v, idx), stk));
  }
}

/** Pushes map keys and values onto an iterative work stack. */
export function xaePushMapWork<K, V>(m: ReadonlyMap<K, V>, ks: readonly K[], stk: readonly unknown[]): readonly unknown[] {
  if ((ks === null)) {
    return stk;
  } else {
    const k0 = head(ks);
    return xaePushMapWork(m, tail(ks), cons(k0, cons((m.get(k0) ?? null), stk)));
  }
}

/** Pushes keys and values from a (key . val) entry list onto an iterative work stack. */
export function xaePushEntriesWork(entries: readonly unknown[], stk: readonly unknown[]): readonly unknown[] {
  if ((entries === null)) {
    return stk;
  } else {
    const e = head(entries);
    return xaePushEntriesWork(tail(entries), cons(head(e), cons(tail(e), stk)));
  }
}

/** Iteratively verifies that a value graph contains only pure immutable data (DAG-safe via an eq-identity table). */
export function xaePureLoop(stk: readonly unknown[], seen: ReadonlyMap<unknown, unknown>): boolean {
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
export function xaeIsPureP(val: unknown): boolean {
  return xaePureLoop([val], xaeEqtNew());
}

/** Enforces pure immutability for actor message sends and spawn args, raising a descriptive error on failure. */
export function xaeCheckPure(val: unknown, who: string): unknown {
  if (al_truthy(xaeIsPureP(val))) {
    return val;
  } else {
    return xaeRaise((who + ": value is not pure immutable: " + xaeFormatSexp(val)));
  }
}

/** Iteratively tests whether a value graph contains any raw-struct or nan-map wrapper (DAG-safe via an eq-identity table). */
export function xaeWireNeedsPackLoop(stk: readonly unknown[], seen: ReadonlyMap<unknown, unknown>): boolean {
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
export function xaeWireNeedsPackP(val: unknown): boolean {
  return (
    (vecp(val) && (al_len(val) === 3n) && al_eq(al_at(val, 0n), sym("__xae_wire_dag")))
      ? true
      : xaeWireNeedsPackLoop([val], xaeEqtNew())
  );
}

/** Pops n slots off the post-order output stack, returning them in original child order plus the rest of the stack. */
export function xaeWpTake(n: bigint, out: readonly unknown[], acc: readonly unknown[]): unknown {
  if ((n <= 0n)) {
    return [acc, out];
  } else {
    return xaeWpTake(al_wrap((n - 1n)), tail(out), cons(head(out), acc));
  }
}

/** Splits the first n slots off a child-order slot list, returning both halves in order. */
export function xaeWpSplit(n: bigint, xs: readonly unknown[], acc: readonly unknown[]): unknown {
  if (((n <= 0n) || (xs === null))) {
    return [reverse(acc), xs];
  } else {
    return xaeWpSplit(al_wrap((n - 1n)), tail(xs), cons(head(xs), acc));
  }
}

/** Re-pairs a flat (k0 v0 k1 v1 ...) slot list into (k-slot . v-slot) wire entry pairs. */
export function xaeWpPairSlots(sls: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if (((sls === null) || (tail(sls) === null))) {
    return reverse(acc);
  } else {
    return xaeWpPairSlots(tail(tail(sls)), cons(cons(head(sls), head(tail(sls))), acc));
  }
}

/** Pushes visit frames for vector elements so element 0 is processed first. */
export function xaeWpPushVec(v: readonly unknown[], i: bigint, stk: readonly unknown[]): readonly unknown[] {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeWpPushVec(v, al_wrap((i - 1n)), cons(cons(sym("v"), al_at(v, i)), stk));
  }
}

/** Pushes key-then-value visit frames for a host map, taking keys reversed so they are processed in key order. */
export function xaeWpPushMap(m: ReadonlyMap<unknown, unknown>, rks: readonly unknown[], stk: readonly unknown[]): readonly unknown[] {
  if ((rks === null)) {
    return stk;
  } else {
    const k = head(rks);
    return xaeWpPushMap(m, tail(rks), cons(cons(sym("v"), k), cons(cons(sym("v"), (m.get(k) ?? null)), stk)));
  }
}

/** Pushes key-then-value visit frames for reversed nan-map (key . val) entries, preserving entry order. */
export function xaeWpPushEntries(rents: readonly unknown[], stk: readonly unknown[]): readonly unknown[] {
  if ((rents === null)) {
    return stk;
  } else {
    const e = head(rents);
    return xaeWpPushEntries(tail(rents), cons(cons(sym("v"), head(e)), cons(cons(sym("v"), tail(e)), stk)));
  }
}

/** Assembles one completed post-order pack frame's wire node from its children's slots on the output stack. */
export function xaeWpBuild(f: readonly unknown[], out: readonly unknown[]): unknown {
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
export function xaeWirePackLoop(stk: readonly unknown[], out: readonly unknown[], memo: ReadonlyMap<unknown, unknown>, nodes: readonly unknown[], nid: bigint): unknown {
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
export function xaeWirePackGo(val: unknown, memo: ReadonlyMap<unknown, unknown>, nodes: readonly unknown[], nid: bigint): unknown {
  return xaeWirePackLoop([cons(sym("v"), val)], null, memo, nodes, nid);
}

/** Encodes raw-struct and nan-map payloads as a shared DAG table for actor transport with a zero-alloc fast path when absent. */
export function xaeWirePack(val: unknown): unknown {
  if (al_truthy(xaeWireNeedsPackP(val))) {
    const [rootSl, _m, nodes, _nid] = xaeWirePackGo(val, xaeEqtNew(), null, 0n);
    return [sym("__xae_wire_dag"), rootSl, vec(...reverse(nodes))];
  } else {
    return val;
  }
}

/** Resolves a DAG wire slot (0 . literal) or (1 . node-id) against the unpacked node table. */
export function xaeDagResolve(sl: unknown, tbl: ReadonlyMap<unknown, unknown>): unknown {
  if ((head(sl) === 0n)) {
    return tail(sl);
  } else {
    return (tbl.get(tail(sl)) ?? null);
  }
}

/** Resolves a list of DAG wire slots into a proper list of unpacked element values. */
export function xaeDagResolveList(sls: readonly unknown[], tbl: ReadonlyMap<unknown, unknown>, acc: readonly unknown[]): readonly unknown[] {
  if ((sls === null)) {
    return reverse(acc);
  } else {
    return xaeDagResolveList(tail(sls), tbl, cons(xaeDagResolve(head(sls), tbl), acc));
  }
}

/** Resolves a list of (k-slot . v-slot) pairs into a native host map. */
export function xaeDagResolveMap(kvs: readonly unknown[], tbl: ReadonlyMap<unknown, unknown>, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((kvs === null)) {
    return acc;
  } else {
    const kv = head(kvs);
    return xaeDagResolveMap(tail(kvs), tbl, mapPut(acc, xaeDagResolve(head(kv), tbl), xaeDagResolve(tail(kv), tbl)));
  }
}

/** Resolves a list of (k-slot . v-slot) pairs into a (key . val) entry list for a nan-map. */
export function xaeDagResolveEntries(kvs: readonly unknown[], tbl: ReadonlyMap<unknown, unknown>, acc: readonly unknown[]): readonly unknown[] {
  if ((kvs === null)) {
    return reverse(acc);
  } else {
    const kv = head(kvs);
    return xaeDagResolveEntries(tail(kvs), tbl, cons(cons(xaeDagResolve(head(kv), tbl), xaeDagResolve(tail(kv), tbl)), acc));
  }
}

/** Iteratively reconstructs a shared DAG from its bottom-up wire node table in O(N) steps without recursion. */
export function xaeWireUnpackDagLoop(nodes: readonly unknown[], i: bigint, n: bigint, tbl: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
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
export function xaeWireUnpack(val: unknown): unknown {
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
export function xaePidNodeId(pid: Pid): bigint {
  const s = formatSexp(pid);
  const dot = stringFind(s, ".", 6n);
  return al_int(al_sub(s, 6n, dot));
}

/** Extracts the numeric local actor id from a formatted #<pid node.local> value. */
export function xaePidLocalId(pid: Pid): bigint {
  const s = formatSexp(pid);
  const dot = stringFind(s, ".", 6n);
  const n = al_len(s);
  return al_int(al_sub(s, al_wrap((dot + 1n)), al_wrap((n - 1n))));
}

/** Serializes an interpreted closure descriptor and its captured lexical snapshot into a pure vector for spawn. */
export function xaeSnapClo(desc: readonly unknown[], sub: XaeLenv): readonly unknown[] {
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
export function xaeSnapLenv(lenv: XaeLenv, depth: bigint, acc: XaeLenv): XaeLenv {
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
export function xaeSnapFn(fn: XaeCallable): readonly unknown[] {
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
export function xaeSnapGenvLoop(m: XaeSymMap, ks: XaeSymList, acc: XaeSymMap): XaeSymMap {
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
export function xaeSnapGenv(genv: readonly unknown[]): readonly unknown[] {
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
export function xaeRestoreLenv(entries: XaeLenv, genv: readonly unknown[], acc: XaeLenv): XaeLenv {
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
export function xaeRestoreVal(sval: readonly unknown[], genv: readonly unknown[]): unknown {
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
export function xaeRestoreGenvLoop(snapMap: XaeSymMap, ks: XaeSymList, genv: readonly unknown[]): readonly unknown[] {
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
export function xaeActorEntry(fnSnap: unknown, args: unknown, genvSnap: unknown, spawnerPid: unknown): unknown {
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
export function xaeRecvRawBlocking(genv: unknown): unknown {
  return [xaeWireUnpack(recv()), genv];
}

/** Timed mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox. */
/** @caps !actors */
export function xaeRecvRawTimeout(ms: unknown, genv: unknown): unknown {
  const r = recvTimeout(ms);
  return [((r === null) ? null : cons(head(r), xaeWireUnpack(tail(r)))), genv];
}

/** Polls the actor mailbox until a monotonic nanosecond deadline (or indefinitely if negative) for recv-match. */
/** @caps (!io !actors) */
export function xaeRecvMboxUntil(deadline: unknown, genv: unknown): unknown {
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
export function xaeRecvLoop(genv: unknown): unknown {
  return xaeRecvRawBlocking((al_eq(al_at(genv, 17n), sym("plain-maps")) ? mapPut(genv, 17n, null) : genv));
}

/** Serves (recv-timeout) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps for actor messages. */
/** @caps !actors */
export function xaeRecvTimeoutLoop(ms: unknown, genv: unknown): unknown {
  return xaeRecvRawTimeout(ms, (al_eq(al_at(genv, 17n), sym("plain-maps")) ? mapPut(genv, 17n, null) : genv));
}

