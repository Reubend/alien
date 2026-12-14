// [Alien pure view (ts) | 198 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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

/** Hygienic Result short-circuiting binder: (cons t val) continues, (cons nil err) returns early. */
// macro
export function xanLetOk(bnds: unknown, ...body: readonly unknown[]): unknown {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xan-let-ok"), tail(bnds), ...body]]]];
  }
}

/**
 * Discovered pure macro (via alien-fmt --discover-macros)
 * Construct a (cons nil msg) error Result by concatenating two string fragments.
 */
// macro
export function xanErrCat(a: unknown, b: unknown): unknown {
  return [sym("cons"), null, [sym("cat"), a, b]];
}

/** Type aliases for common native verifier container, result, and predicate shapes. */
export type XanStrList = readonly string[];

export type XanSymList = readonly string[];

export type XanIntList = readonly bigint[];

export type XanStrMap = ReadonlyMap<string, string>;

export type XanStrSet = ReadonlyMap<string, boolean>;

export type XanSymSet = ReadonlyMap<string, boolean>;

export type XanIntSet = ReadonlyMap<bigint, boolean>;

export type XanIntUSet = ReadonlyMap<bigint, boolean>;

export type XanIntAnyUMap = ReadonlyMap<bigint, unknown>;

export type XanIntCntUMap = ReadonlyMap<bigint, bigint>;

export type XanAnyUMap = ReadonlyMap<unknown, unknown>;

export type XanStrPair = [string, string];

export type XanResPair = [boolean, unknown];

export type XanRes<A> = [boolean, A];

export type XanPred<A> = ((a0: A) => boolean);

/** Write text to stdout without duplicating a trailing newline. */
/** @caps !io */
export function xanWriteStdout(s: string): unknown {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(s, -1n) === 10n)) {
    return print(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return print(s);
  }
}

/** Write text to stderr, falling back to stdout if /dev/stderr is absent. */
/** @caps (!io !fs-ro) */
export function xanWriteStderr(s: string): unknown {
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
    return xanWriteStdout(s);
  }
}

/** Print a formatted alien-verify CLI error to stderr and return exit code 1. */
/** @caps (!io !fs-ro) */
export function xanErr(msg: string): bigint {
  xanWriteStderr(("alien-verify: error: " + msg + "\n"));
  return 1n;
}

/** Tail-recursively prepend reversed list elements onto a tail without stack growth. */
export function xanRevAppend<A>(rxs: readonly A[], tail_2: readonly A[]): readonly A[] {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xanRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Concatenate two lists in O(n) via tail-recursive reverse-append. */
export function xanAppendFast<A>(xs: readonly A[], ys: readonly A[]): readonly A[] {
  return xanRevAppend(reverse(xs), ys);
}

/** Tail-recursively verify that every element of a list satisfies a predicate function. */
export function xanListAllP<A>(pred: XanPred<A>, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xanListAllP(pred, tail(xs));
  } else {
    return null;
  }
}

/** Tail-recursively check whether some element of a list satisfies a predicate function. */
export function xanListAnyP<A>(pred: XanPred<A>, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return true;
  } else {
    return xanListAnyP(pred, tail(xs));
  }
}

/** Tail-recursively transform each list element through a pure function into a reversed accumulator. */
export function xanListMapRev<A, B>(f: ((a0: A) => B), xs: readonly A[], acc: readonly B[]): readonly B[] {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xanListMapRev(f, tail(xs), cons(f(head(xs)), acc));
  }
}

/** Map a pure function over a list in linear time preserving element order. */
export function xanListMap<A, B>(f: ((a0: A) => B), xs: readonly A[]): readonly B[] {
  return xanListMapRev(f, xs, null);
}

/** Tail-recursive proper-list length counter returning -1 on improper/dotted lists. */
export function xanProperListLenLoop(xs: unknown, acc: bigint): bigint {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xanProperListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Return the length of a proper list, or -1 if improper/dotted. */
export function xanProperListLen(xs: unknown): bigint {
  return xanProperListLenLoop(xs, 0n);
}

/** Return true if a value is a proper nil-terminated list. */
export function xanProperListP(xs: unknown): boolean {
  return al_bool((xanProperListLen(xs) >= 0n));
}

/** Verify that every element of a proper list is a symbol. */
export function xanAllSymbolsP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && symbolp(head(xs)))) {
    return xanAllSymbolsP(tail(xs));
  } else {
    return null;
  }
}

/** Validate the 5-element shape, non-boolean symbol name, and variable list of a law/verify-theorem form. */
export function xanLawFormValidP(f: unknown): unknown {
  return (
    (xanProperListLen(f) === 5n)
      ? (al_truthy(xanNameSymP(head(tail(f)))) ? xanAllSymbolsP(nth(2n, f)) : null)
      : null
  );
}

/** Compute exact BigInt absolute value for GCD and linear-combination weights. */
export function xanAbs(n: unknown): unknown {
  if ((n < 0n)) {
    return (0n - n);
  } else {
    return n;
  }
}

/** Euclidean GCD loop over non-negative exact BigInts for Chvatal-Gomory cuts. */
export function xanGcdLoop(a: unknown, b: unknown): unknown {
  if ((b === 0n)) {
    return a;
  } else {
    return xanGcdLoop(b, al_mod(a, b));
  }
}

/** Exact ceiling division for d > 0 using Alien's exact floor division / and mod */
export function xanCeilDiv(a: unknown, d: unknown): unknown {
  const q = al_div(a, d);
  const r = al_mod(a, d);
  if ((r === 0n)) {
    return q;
  } else {
    return (q + 1n);
  }
}

/** Return true if a filesystem path exists and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES). */
/** @caps (!fs-ro !try) */
export function xanRegularFileP(path: string): boolean {
  const r = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  if ((!(vecp(r) && al_eq(al_at(r, 0n), sym("ok"))))) {
    return null;
  } else {
    const st = al_at(r, 1n);
    return (
      al_bool((!(st === null))) &&
      (al_bool((!(al_truthy(nth(3n, st))))) && al_bool(((nth(2n, st) & 61440n) === 32768n)))
    );
  }
}

/** Format a nanosecond duration as milliseconds with one decimal place. */
export function xanFormatMs(dtNs: unknown): string {
  const safeDt = ((dtNs < 0n) ? 0n : dtNs);
  const tenths = al_div((safeDt + 50000n), 100000n);
  const whole = al_div(tenths, 10n);
  const frac = al_mod(tenths, 10n);
  return (al_str(whole) + "." + al_str(frac));
}

/** Recognize a literal byte prefix without an interpreted per-byte loop. */
export function xanStrStartsWithP(s: string, pfx: string): boolean {
  return stringEqAt(s, 0n, pfx);
}

/** Return true if a literal byte substring is present. */
export function xanStrContainsP(hay: string, needle: string): boolean {
  return al_bool((stringFind(hay, needle, 0n) >= 0n));
}

/** Escape quotes, backslashes, and control characters for --json diagnostic output. */
export function xanJsonEscLoop(s: string, i: bigint, n: bigint, acc: XanStrList): string {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    return xanJsonEscLoop(s, al_wrap((i + 1n)), n, cons(
      ((c === 34n) ? "\\\"" : ((c === 92n) ? "\\\\" : ((c === 10n) ? "\\n" : ((c === 13n) ? "\\r" : ((c === 9n) ? "\\t" : ((c < 32n) ? " " : stringRef(s, i))))))),
      acc
    ));
  }
}

/** Format a string as a JSON-escaped double-quoted string literal. */
export function xanJsonStr(s: string): string {
  return ("\"" + xanJsonEscLoop(s, 0n, al_len(s), null) + "\"");
}

/** Convert vector elements from high to low index into a list. */
export function xanVecToListLoop<A>(v: readonly A[], i: bigint, acc: readonly A[]): readonly A[] {
  if ((i < 0n)) {
    return acc;
  } else {
    return xanVecToListLoop(v, al_wrap((i - 1n)), cons(al_at(v, i), acc));
  }
}

/** Convert a vector literal into a list for AST scanning. */
export function xanVecToList<A>(v: readonly A[]): readonly A[] {
  return xanVecToListLoop(v, al_wrap((al_len(v) - 1n)), null);
}

/** Runtime exact domain bounds (matching compiled Alien runtime & xa_lean) */
export function xanFxMin(): unknown {
  return (0n - 1152921504606846976n);
}

/** Return Alien's maximum signed 61-bit tagged fixnum (2^60 - 1). */
export function xanFxMax(): unknown {
  return 1152921504606846975n;
}

/** Return the minimum signed 64-bit integer (-2^63) for raw struct fields and packed i64 lanes. */
export function xanI64RawMin(): unknown {
  return (0n - 9223372036854775808n);
}

/** Return the maximum signed 64-bit integer (2^63 - 1) for raw struct fields and packed i64 lanes. */
export function xanI64RawMax(): unknown {
  return 9223372036854775807n;
}

/** Return the maximum sound runtime container length bound (2^47). */
export function xanVlenMax(): unknown {
  return 140737488355328n;
}

/**
 * True for an exact integer literal outside the signed 64-bit range, whose only source type is the
 * arbitrary-precision `int` (`exint`): no `i64` annotation or `i64` impl can ever hold it.
 */
export function xanBigintLitP(v: unknown): boolean {
  return (numberp(v) && (al_bool((v > xanI64RawMax())) || al_bool((v < xanI64RawMin()))));
}

/** Return the minimum signed 32-bit element value (-2^31) for i32-vec bounds. */
export function xanI32Min(): unknown {
  return (0n - 2147483648n);
}

/** Return the maximum signed 32-bit element value (2^31 - 1) for i32-vec bounds. */
export function xanI32Max(): unknown {
  return 2147483647n;
}

/** Return the runtime maximum element count cap for i64-vec and f64-vec allocations. */
export function xanI64vecCap(): unknown {
  return 33554432n;
}

/** Return the runtime maximum element count cap for i32-vec allocations. */
export function xanI32vecCap(): unknown {
  return 134217724n;
}

/** Return the runtime maximum element count cap for f32-vec allocations. */
export function xanF32vecCap(): unknown {
  return 134217724n;
}

/** Return the runtime maximum element count cap for u8-vec allocations. */
export function xanU8vecCap(): unknown {
  return 268435456n;
}

/** Return the largest length accepted in a length-indexed vector type such as (i64-vec N) or (vec T N). */
export function xanTylenMax(): unknown {
  return 1048576n;
}

/**
 * Source reader.  The verifier MUST read a program exactly as the compiler does, so it uses pure `try-parse-lisp` (the
 * compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, bare-`.` dotted tails, f64 literals,
 * ASCII case folding of symbols) instead of a private re-implementation.  The earlier private tokenizer did not know `|...|`
 * (so `|a b|`, `|;|` or `|"|` desynchronised it from the compiler, and a program could be verified against a different
 * AST than the one compiled) and read `1.5` as a symbol.  f64 values have no faithful model in the integer/Lean encoding, so a
 * float literal anywhere in the source (code or quoted data) is rejected rather than modelled (`|1.5|` is a symbol, not a
 * float literal, and is accepted).
 */
export function xanHasF64P(stk: readonly unknown[]): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (f64p(x)) {
      return true;
    } else if (pairp(x)) {
      return xanHasF64P(cons(head(x), cons(tail(x), rest)));
    } else if (vecp(x)) {
      return xanHasF64P(xanRevAppend(reverse(xanVecToList(x)), rest));
    } else {
      return xanHasF64P(rest);
    }
  }
}

/** Parses Alien source with pure `try-parse-lisp` without `!try`, reporting syntax and f64-literal errors as `(nil . msg)`. */
export function xanParseLisp(src: string): XanResPair {
  const r = tryParseLisp(src);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return cons(null, ("parse error: " + al_str(al_at(r, 1n))));
  } else if (al_truthy(xanHasF64P([al_at(r, 1n)]))) {
    return cons(
      null,
      "float literal is not modelled by the native verifier (f64 values are unmodelled; verification fails closed)"
    );
  } else {
    return cons(true, al_at(r, 1n));
  }
}

/** Recognize mutable/linear container base types that permit a leading '!' uniqueness sigil. */
export function xanBangBaseP(s: unknown): unknown {
  return (
    al_equal(s, "strbuf") ||
    (
      al_equal(s, "vec") ||
      (
        al_equal(s, "map") ||
        (
          al_equal(s, "i64-vec") ||
          (
            al_equal(s, "f64-vec") ||
            (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
          )
        )
      )
    )
  );
}

/** Recognize a packed vector base name that may carry a length index, as in (i64-vec N). */
export function xanPackedVecBaseP(s: unknown): unknown {
  return (
    al_equal(s, "i64-vec") ||
    (
      al_equal(s, "i32-vec") ||
      (al_equal(s, "u8-vec") || (al_equal(s, "f32-vec") || al_equal(s, "f64-vec")))
    )
  );
}

/** Validate the N of a length-indexed vector type: an exact non-negative integer no larger than the type-length cap. */
export function xanTylenLitP(x: unknown): unknown {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= 0n)) && al_bool((x <= xanTylenMax())))));
}

/**
 * Map a length-indexed vector base name to the length builtin whose invariant is assumed, or nil to stay fail-closed
 * (f32-vec and f64-vec carry no modelled length fact, matching the verifier's refusal to model float lanes).
 */
export function xanTylenLenOp(s: unknown): unknown {
  if (al_equal(s, "i64-vec")) {
    return sym("i64-vec-len");
  } else if (al_equal(s, "i32-vec")) {
    return sym("i32-vec-len");
  } else if (al_equal(s, "u8-vec")) {
    return sym("u8-vec-len");
  } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
    return sym("vec-len");
  } else {
    return null;
  }
}

/** Strip a valid leading '!' uniqueness prefix from a container type name and lowercase it. */
export function xanUnbangTypeStr(sym_2: unknown): unknown {
  const s = stringDowncase((symbolp(sym_2) ? al_str(sym_2) : sym_2));
  if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
    const base = al_sub(s, 1n, al_len(s));
    if (al_truthy(xanBangBaseP(base))) {
      return base;
    } else {
      return s;
    }
  } else {
    return s;
  }
}

/** Recognize reserved built-in type and keyword names forbidden as type parameter or alias names. */
export function xanBuiltinTypeNameP(s: unknown): unknown {
  return (
    al_equal(s, "any") ||
    (
      al_equal(s, "val") ||
      (
        al_equal(s, "t") ||
        (
          al_equal(s, "nil") ||
          (
            al_equal(s, "_") ||
            (
              al_equal(s, "i64") ||
              (
                al_equal(s, "int") ||
                (
                  al_equal(s, "integer") ||
                  (
                    al_equal(s, "fixnum") ||
                    (
                      al_equal(s, "num") ||
                      (
                        al_equal(s, "number") ||
                        (
                          al_equal(s, "f64") ||
                          (
                            al_equal(s, "float") ||
                            (
                              al_equal(s, "bool") ||
                              (
                                al_equal(s, "boolean") ||
                                (
                                  al_equal(s, "str") ||
                                  (
                                    al_equal(s, "string") ||
                                    (
                                      al_equal(s, "sym") ||
                                      (
                                        al_equal(s, "symbol") ||
                                        (
                                          al_equal(s, "slice") ||
                                          (
                                            al_equal(s, "strbuf") ||
                                            (
                                              al_equal(s, "ext-bytes") ||
                                              (
                                                al_equal(s, "mut-bytes") ||
                                                (
                                                  al_equal(s, "f64-vec") ||
                                                  (
                                                    al_equal(s, "i64-vec") ||
                                                    (
                                                      al_equal(s, "f32-vec") ||
                                                      (
                                                        al_equal(s, "i32-vec") ||
                                                        (
                                                          al_equal(s, "u8-vec") ||
                                                          (
                                                            al_equal(s, "vec") ||
                                                            (
                                                              al_equal(s, "vector") ||
                                                              (
                                                                al_equal(s, "pvec") ||
                                                                (
                                                                  al_equal(s, "map") ||
                                                                  (
                                                                    al_equal(s, "pid") ||
                                                                    (
                                                                      al_equal(s, "pair") ||
                                                                      (
                                                                        al_equal(s, "list") ||
                                                                        (
                                                                          al_equal(s, "fn") ||
                                                                          (
                                                                            al_equal(s, "function") ||
                                                                            (
                                                                              al_equal(s, "?") ||
                                                                              (
                                                                                al_equal(s, "or") ||
                                                                                (
                                                                                  al_equal(s, "&rest") ||
                                                                                  (
                                                                                    al_equal(s, "tuple") ||
                                                                                    (
                                                                                      al_equal(s, "future") ||
                                                                                      (
                                                                                        al_equal(s, "values") ||
                                                                                        (
                                                                                          al_equal(s, "struct") ||
                                                                                          (
                                                                                            al_equal(s, "defstruct") ||
                                                                                            (
                                                                                              al_equal(s, "data") ||
                                                                                              (
                                                                                                al_equal(s, "type") ||
                                                                                                (
                                                                                                  al_equal(s, "module") ||
                                                                                                  (al_equal(s, "import") || (al_equal(s, "export") || al_equal(s, "__xan_nom")))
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
 * Builtin type names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not
 * among them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
 * shadows the builtin cleanly, exactly as the compiler, `alien-eval` and `lib/semver.aln` expect. Type
 * PARAMETER positions keep using `xan-builtin-type-name-p` and so keep rejecting both names outright.
 */
export function xanDeclReservedTypeNameP(s: unknown): boolean {
  return (
    al_truthy(xanBuiltinTypeNameP(s))
      ? (al_bool((!(al_equal(s, "num")))) && al_bool((!(al_equal(s, "number")))))
      : null
  );
}

/** Check whether a symbol names a built-in Alien primitive or container type. */
export function xanKnownPrimTypeP(sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const s = xanUnbangTypeStr(sym_2);
    return (
      al_equal(s, "i64") ||
      (
        al_equal(s, "int") ||
        (
          al_equal(s, "integer") ||
          (
            al_equal(s, "fixnum") ||
            (
              al_equal(s, "num") ||
              (
                al_equal(s, "number") ||
                (
                  al_equal(s, "f64") ||
                  (
                    al_equal(s, "float") ||
                    (
                      al_equal(s, "bool") ||
                      (
                        al_equal(s, "boolean") ||
                        (
                          al_equal(s, "str") ||
                          (
                            al_equal(s, "string") ||
                            (
                              al_equal(s, "sym") ||
                              (
                                al_equal(s, "symbol") ||
                                (
                                  al_equal(s, "slice") ||
                                  (
                                    al_equal(s, "strbuf") ||
                                    (
                                      al_equal(s, "ext-bytes") ||
                                      (
                                        al_equal(s, "mut-bytes") ||
                                        (
                                          al_equal(s, "f64-vec") ||
                                          (
                                            al_equal(s, "i64-vec") ||
                                            (
                                              al_equal(s, "f32-vec") ||
                                              (
                                                al_equal(s, "i32-vec") ||
                                                (
                                                  al_equal(s, "u8-vec") ||
                                                  (
                                                    al_equal(s, "vec") ||
                                                    (
                                                      al_equal(s, "vector") ||
                                                      (
                                                        al_equal(s, "pvec") ||
                                                        (
                                                          al_equal(s, "map") ||
                                                          (
                                                            al_equal(s, "pid") ||
                                                            (
                                                              al_equal(s, "any") ||
                                                              (
                                                                al_equal(s, "val") ||
                                                                (
                                                                  al_equal(s, "list") ||
                                                                  (
                                                                    al_equal(s, "pair") ||
                                                                    (al_equal(s, "fn") || (al_equal(s, "function") || al_equal(s, "future")))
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

/** Return true if x is a bindable name: a symbol other than nil and t. */
export function xanNameSymP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_bool((!(al_eq(x, true))))));
}

/** Return true if a token is the '->' return-type separator symbol. */
export function xanArrowSymP(x: unknown): unknown {
  return (symbolp(x) && al_equal(al_str(x), "->"));
}

/** Return true if a symbol begins with '!' (capability annotation or uniqueness sigil). */
export function xanSymBangP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Validate a lowercased capability name against Alien's static capability set. */
export function xanCapNameValidP(low: unknown): unknown {
  return (
    al_equal(low, "io") ||
    (
      al_equal(low, "fs-ro") ||
      (
        al_equal(low, "fs-rw") ||
        (
          al_equal(low, "fs") ||
          (
            al_equal(low, "net") ||
            (
              al_equal(low, "exec") ||
              (
                al_equal(low, "actors") ||
                (
                  al_equal(low, "jit") ||
                  (al_equal(low, "try") || (al_equal(low, "dyn") || al_equal(low, "ffi")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Recognize an effect variable (!e): '!' followed by a non-builtin-cap, non-pure, non-unique-base name. */
export function xanEffVarP(x: unknown): unknown {
  return (
    al_truthy(xanNameSymP(x))
      ? (() => {
        const raw = al_str(x);
        return (
          (al_len(raw) > 1n)
            ? (
              (al_at(raw, 0n) === 33n)
                ? (
                  (!al_truthy(xanHasSlashP(raw)))
                    ? (() => {
                      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
                      return (
                        al_bool((!(al_equal(low, "pure")))) &&
                        (al_bool((!al_truthy(xanCapNameValidP(low)))) && al_bool((!al_truthy(xanBangBaseP(low)))))
                      );
                    })()
                    : null
                )
                : null
            )
            : null
        );
      })()
      : null
  );
}

/** Detect whether a header token is a capability annotation (!cap or (!cap ...)). */
export function xanCapFormP(c0: unknown): unknown {
  return al_or(xanSymBangP(c0), () => (pairp(c0) ? xanSymBangP(head(c0)) : null));
}

/** Parse a single capability symbol or in-scope effect variable, rejecting removed !pure and undeclared effects. */
export function xanParseOneCap(sym_2: unknown, epSet: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return xanErrCat("Unknown capability annotation: ", al_str(sym_2));
  } else {
    const raw = al_str(sym_2);
    if (((al_len(raw) < 2n) || (!(al_at(raw, 0n) === 33n)))) {
      return xanErrCat("Unknown capability annotation: ", raw);
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      if (al_equal(low, "pure")) {
        return cons(null, "Capability error: functions are pure by default; !pure is removed");
      } else if (al_truthy(xanCapNameValidP(low))) {
        return cons(true, low);
      } else if ((al_truthy(xanEffVarP(sym_2)) && (!(epSet === null)) && epSet.has(sym_2))) {
        return cons(true, stringDowncase(raw));
      } else {
        return xanErrCat("Unknown capability annotation: ", raw);
      }
    }
  }
}

/** Validate and format a parenthesized list of capability annotations and in-scope effect variables. */
export function xanParseCapListLoop(xs: unknown, hasother: unknown, acc: unknown, epSet: unknown): unknown {
  if ((xs === null)) {
    if ((hasother === null)) {
      return cons(null, "Unknown capability annotation: empty capability list");
    } else {
      return cons(true, [sym("effect"), null, bytesConcat(reverse(cons(")", acc)))]);
    }
  } else if ((!pairp(xs))) {
    return cons(null, "Unknown capability annotation: invalid capability list");
  } else {
    return xanLetOk((pr(xanParseOneCap(head(xs), epSet)))(), (() => {
      const sep = ((tail(acc) === null) ? "" : " ");
      const nacc = cons(al_str(head(xs)), cons(sep, acc));
      return xanParseCapListLoop(tail(xs), true, nacc, epSet);
    })());
  }
}

/** Parse a function header capability clause into (vec cap-mode cap-err cap-spec). */
export function xanParseFnCapSpec(c0: unknown, epSet: unknown): unknown {
  if (symbolp(c0)) {
    const pr = xanParseOneCap(c0, epSet);
    if ((head(pr) === null)) {
      return [sym("effect"), tail(pr), al_str(c0)];
    } else {
      return [sym("effect"), null, al_str(c0)];
    }
  } else if ((pairp(c0) && al_truthy(xanProperListP(c0)))) {
    const res = xanParseCapListLoop(c0, null, ["("], epSet);
    if ((head(res) === null)) {
      return [sym("effect"), tail(res), ""];
    } else {
      return tail(res);
    }
  } else {
    return [sym("effect"), "Unknown capability annotation: invalid capability spec", ""];
  }
}

/** Validate every item in a non-empty (fn (...) R (!c1 !e ...)) effect list (rejecting !pure and undeclared !e). */
export function xanValidFnEffListP(xs: unknown, epSet: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const c = head(xs);
    if ((!symbolp(c))) {
      return null;
    } else {
      const raw = al_str(c);
      if (((al_len(raw) < 2n) || (!(al_at(raw, 0n) === 33n)))) {
        return null;
      } else {
        const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
        if ((al_truthy(xanCapNameValidP(low)) ||
          (al_truthy(xanEffVarP(c)) && (!(epSet === null)) && epSet.has(c)))) {
          return xanValidFnEffListP(tail(xs), epSet);
        } else {
          return null;
        }
      }
    }
  }
}

/** Validate the 3rd effect argument of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e ...). */
export function xanValidFnEffP(eff: unknown, epSet: unknown): unknown {
  if ((eff === null)) {
    return true;
  } else if (symbolp(eff)) {
    const raw = al_str(eff);
    if (((al_len(raw) < 2n) || (!(al_at(raw, 0n) === 33n)))) {
      return null;
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      return (
        al_equal(low, "pure")
          ? true
          : al_or(
            xanCapNameValidP(low),
            () => (al_truthy(xanEffVarP(eff)) ? (al_bool((!(epSet === null))) && al_bool(epSet.has(eff))) : null)
          )
      );
    }
  } else if ((pairp(eff) && al_truthy(xanProperListP(eff)))) {
    return xanValidFnEffListP(eff, epSet);
  } else {
    return null;
  }
}

/** Compare two strings lexicographically by byte value for deterministic effect-set canonicalization. */
export function xanStrLtLoop(a: unknown, b: unknown, i: unknown, na: unknown, nb: unknown): unknown {
  if (((i >= na) && (i >= nb))) {
    return null;
  } else if ((i >= na)) {
    return true;
  } else if ((i >= nb)) {
    return null;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xanStrLtLoop(a, b, al_wrap((i + 1n)), na, nb);
  }
}

/** Insert a lowercased effect name into a strictly sorted deduplicated list. */
export function xanInsertStrSorted(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return [s];
  } else if (al_equal(s, head(xs))) {
    return xs;
  } else if (al_truthy(xanStrLtLoop(s, head(xs), 0n, al_len(s), al_len(head(xs))))) {
    return cons(s, xs);
  } else {
    return cons(head(xs), xanInsertStrSorted(s, tail(xs)));
  }
}

/** Fold a list of validated effect tokens into a sorted deduplicated list of lowercased effect names. */
export function xanNormFnEffList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xanNormFnEffList(tail(xs), xanInsertStrSorted(stringDowncase(al_str(head(xs))), acc));
  }
}

/** Recognize the ':when' guard keyword inside match clauses. */
export function xanWhenKwP(x: unknown): unknown {
  return (symbolp(x) && al_equal(stringDowncase(al_str(x)), ":when"));
}

/** Decompose a match clause into validity flag, pattern, optional :when guard, and body expressions. */
export function xanSplitMatchClause(cl: unknown): unknown {
  if (((!pairp(cl)) || (!al_truthy(xanProperListP(cl))))) {
    return [null, null, null, null, null];
  } else {
    const pat = head(cl);
    const rest = tail(cl);
    if ((pairp(rest) && al_truthy(xanWhenKwP(head(rest))))) {
      if ((pairp(tail(rest)) && pairp(tail(tail(rest))))) {
        return [true, pat, true, nth(1n, rest), tail(tail(rest))];
      } else {
        return [null, null, null, null, null];
      }
    } else if ((rest === null)) {
      return [null, null, null, null, null];
    } else {
      return [true, pat, null, true, rest];
    }
  }
}

/** Recognize all Alien special forms and top-level keywords that cannot be redefined or used as bare values. */
export function xanSpecialHeadP(op: unknown): unknown {
  return al_or(xanPureSpecialP(op), () => xanSpecialDeclHeadP(op));
}

/** Recognize the non-expression special heads: ->>, definition, declaration, module, and contract keywords. */
// local
function xanSpecialDeclHeadP(op: unknown): unknown {
  switch (op) {
    case sym("->>"):
    {
      return true;
    }
    case sym("def"):
    {
      return true;
    }
    case sym("defun"):
    {
      return true;
    }
    case sym("def-"):
    {
      return true;
    }
    case sym("defun-local"):
    {
      return true;
    }
    case sym("struct"):
    {
      return true;
    }
    case sym("defstruct"):
    {
      return true;
    }
    case sym("data"):
    {
      return true;
    }
    case sym("law"):
    {
      return true;
    }
    case sym("bidi-law"):
    {
      return true;
    }
    case sym("verify-theorem"):
    {
      return true;
    }
    case sym("module"):
    {
      return true;
    }
    case sym("import"):
    {
      return true;
    }
    case sym("export"):
    {
      return true;
    }
    case sym("extern-c"):
    {
      return true;
    }
    case sym("export-c"):
    {
      return true;
    }
    case sym("requires"):
    {
      return true;
    }
    case sym("ensures"):
    {
      return true;
    }
    case sym("decreases"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Recognize all top-level and module-level function definition heads. */
export function xanDefHeadP(hd: unknown): unknown {
  return (
    al_eq(hd, sym("def")) ||
    (al_eq(hd, sym("defun")) || (al_eq(hd, sym("def-")) || al_eq(hd, sym("defun-local"))))
  );
}

/** Recognize pure special forms permitted inside verified pure expressions. */
export function xanPureSpecialP(op: unknown): unknown {
  switch (op) {
    case sym("quote"):
    {
      return true;
    }
    case sym("__xa_vec_lit"):
    {
      return true;
    }
    case sym("__xan_float"):
    {
      return true;
    }
    case sym("if"):
    {
      return true;
    }
    case sym("let"):
    {
      return true;
    }
    case sym("par-let"):
    {
      return true;
    }
    case sym("let*"):
    {
      return true;
    }
    case sym("mv-let"):
    {
      return true;
    }
    case sym("bind"):
    {
      return true;
    }
    case sym("values"):
    {
      return true;
    }
    case sym("progn"):
    {
      return true;
    }
    case sym("with-arena"):
    {
      return true;
    }
    case sym("and"):
    {
      return true;
    }
    case sym("or"):
    {
      return true;
    }
    case sym("cond"):
    {
      return true;
    }
    case sym("case"):
    {
      return true;
    }
    case sym("match"):
    {
      return true;
    }
    case sym("lambda"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Identify effectful, mutating, concurrency, dynamic-dispatch, and unmodeled float-reduction ops forbidden in pure code. */
export function xanImpureOpP(sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const raw = stringDowncase(al_str(sym_2));
    const s = (
      ((al_len(raw) > 7n) && al_equal(al_sub(raw, 0n, 7n), "__xa_b_"))
        ? al_sub(raw, 7n, al_len(raw))
        : raw
    );
    return (
      al_equal(s, "defvar") ||
      (
        al_equal(s, "setq") ||
        (
          al_equal(s, "while") ||
          (
            al_equal(s, "print") ||
            (
              al_equal(s, "print-err") ||
              (
                al_equal(s, "write-stdout") ||
                (
                  al_equal(s, "read-file") ||
                  (
                    al_equal(s, "write-file") ||
                    (
                      al_equal(s, "append-file") ||
                      (
                        al_equal(s, "bytes-write-file") ||
                        (
                          al_equal(s, "bytes-patch-u32") ||
                          (
                            al_equal(s, "read-line") ||
                            (
                              al_equal(s, "mmap-file") ||
                              (
                                al_equal(s, "cli-args") ||
                                (
                                  al_equal(s, "spawn") ||
                                  (
                                    al_equal(s, "pmap") ||
                                    (
                                      al_equal(s, "pmap-vec") ||
                                      (
                                        al_equal(s, "pfold") ||
                                        (
                                          al_equal(s, "par-run") ||
                                          (
                                            al_equal(s, "future") ||
                                            (
                                              al_equal(s, "force") ||
                                              (
                                                al_equal(s, "futurep") ||
                                                (
                                                  al_equal(s, "spawn-future") ||
                                                  (
                                                    al_equal(s, "await") ||
                                                    (
                                                      al_equal(s, "self") ||
                                                      (
                                                        al_equal(s, "send") ||
                                                        (
                                                          al_equal(s, "recv") ||
                                                          (
                                                            al_equal(s, "recv-timeout") ||
                                                            (
                                                              al_equal(s, "recv-match") ||
                                                              (
                                                                al_equal(s, "monitor") ||
                                                                (
                                                                  al_equal(s, "demonitor") ||
                                                                  (
                                                                    al_equal(s, "make-pid") ||
                                                                    (
                                                                      al_equal(s, "spawn-link") ||
                                                                      (
                                                                        al_equal(s, "spawn-monitor") ||
                                                                        (
                                                                          al_equal(s, "trap-exit") ||
                                                                          (
                                                                            al_equal(s, "__xa_recv_stash_take") ||
                                                                            (
                                                                              al_equal(s, "__xa_recv_stash_put") ||
                                                                              (
                                                                                al_equal(s, "__xa_recv_deadline") ||
                                                                                (
                                                                                  al_equal(s, "__xa_recv_mbox_raw") ||
                                                                                  (
                                                                                    al_equal(s, "xa-write-elf-raw") ||
                                                                                    (
                                                                                      al_equal(s, "xa-try") ||
                                                                                      (
                                                                                        al_equal(s, "error") ||
                                                                                        (
                                                                                          al_equal(s, "return-val") ||
                                                                                          (
                                                                                            al_equal(s, "catch-return") ||
                                                                                            (
                                                                                              al_equal(s, "apply") ||
                                                                                              (
                                                                                                al_equal(s, "funcall") ||
                                                                                                (
                                                                                                  al_equal(s, "map-fold") ||
                                                                                                  (
                                                                                                    al_equal(s, "sys-argv") ||
                                                                                                    (
                                                                                                      al_equal(s, "sys-stat") ||
                                                                                                      (
                                                                                                        al_equal(s, "sys-lstat") ||
                                                                                                        (
                                                                                                          al_equal(s, "sys-readlink") ||
                                                                                                          (
                                                                                                            al_equal(s, "sys-getcwd") ||
                                                                                                            (
                                                                                                              al_equal(s, "sys-mkdir") ||
                                                                                                              (
                                                                                                                al_equal(s, "sys-rename") ||
                                                                                                                (
                                                                                                                  al_equal(s, "sys-unlink") ||
                                                                                                                  (
                                                                                                                    al_equal(s, "sys-time-ns") ||
                                                                                                                    (
                                                                                                                      al_equal(s, "sys-wall-seconds") ||
                                                                                                                      (
                                                                                                                        al_equal(s, "sys-readdir") ||
                                                                                                                        (
                                                                                                                          al_equal(s, "sys-exec") ||
                                                                                                                          (
                                                                                                                            al_equal(s, "proc-spawn") ||
                                                                                                                            (
                                                                                                                              al_equal(s, "proc-write") ||
                                                                                                                              (
                                                                                                                                al_equal(s, "proc-read-line") ||
                                                                                                                                (
                                                                                                                                  al_equal(s, "proc-wait") ||
                                                                                                                                  (
                                                                                                                                    al_equal(s, "unix-listen") ||
                                                                                                                                    (
                                                                                                                                      al_equal(s, "unix-accept") ||
                                                                                                                                      (
                                                                                                                                        al_equal(s, "unix-connect") ||
                                                                                                                                        (
                                                                                                                                          al_equal(s, "unix-read-line") ||
                                                                                                                                          (
                                                                                                                                            al_equal(s, "unix-read-line-bounded") ||
                                                                                                                                            (
                                                                                                                                              al_equal(s, "unix-write") ||
                                                                                                                                              (
                                                                                                                                                al_equal(s, "unix-write-bounded") ||
                                                                                                                                                (
                                                                                                                                                  al_equal(s, "unix-close") ||
                                                                                                                                                  (
                                                                                                                                                    al_equal(s, "node-listen") ||
                                                                                                                                                    (
                                                                                                                                                      al_equal(s, "node-connect") ||
                                                                                                                                                      (
                                                                                                                                                        al_equal(s, "xa-jit-call") ||
                                                                                                                                                        (
                                                                                                                                                          al_equal(s, "xa-jit-sandbox") ||
                                                                                                                                                          (
                                                                                                                                                            al_equal(s, "xa-jit-sandbox-stats") ||
                                                                                                                                                            (
                                                                                                                                                              al_equal(s, "xa-jit-sandbox-isolated") ||
                                                                                                                                                              (
                                                                                                                                                                al_equal(s, "f64-vec-make") ||
                                                                                                                                                                (
                                                                                                                                                                  al_equal(s, "f64-vec-from-list") ||
                                                                                                                                                                  (
                                                                                                                                                                    al_equal(s, "f64-vec-len") ||
                                                                                                                                                                    (
                                                                                                                                                                      al_equal(s, "f64-vec-ref") ||
                                                                                                                                                                      (
                                                                                                                                                                        al_equal(s, "f64-vec-set") ||
                                                                                                                                                                        (
                                                                                                                                                                          al_equal(s, "f64-vec-add") ||
                                                                                                                                                                          (
                                                                                                                                                                            al_equal(s, "f64-vec-mul") ||
                                                                                                                                                                            (
                                                                                                                                                                              al_equal(s, "f64-vec-scale") ||
                                                                                                                                                                              (
                                                                                                                                                                                al_equal(s, "f64-vec-axpy") ||
                                                                                                                                                                                (
                                                                                                                                                                                  al_equal(s, "f64-vec-dot") ||
                                                                                                                                                                                  (
                                                                                                                                                                                    al_equal(s, "f64-vec-sum") ||
                                                                                                                                                                                    (
                                                                                                                                                                                      al_equal(s, "f32-vec-dot") ||
                                                                                                                                                                                      (
                                                                                                                                                                                        al_equal(s, "f32-vec-sum") ||
                                                                                                                                                                                        (
                                                                                                                                                                                          al_equal(s, "ffi-ptr-add") ||
                                                                                                                                                                                          (
                                                                                                                                                                                            al_equal(s, "ffi-read-bytes") ||
                                                                                                                                                                                            (
                                                                                                                                                                                              al_equal(s, "ffi-write-bytes") ||
                                                                                                                                                                                              (
                                                                                                                                                                                                al_equal(s, "ffi-read-str") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                  al_equal(s, "ffi-read-cstr") ||
                                                                                                                                                                                                  (
                                                                                                                                                                                                    al_equal(s, "ffi-read-i64") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                      al_equal(s, "ffi-read-i64-fx") ||
                                                                                                                                                                                                      (
                                                                                                                                                                                                        al_equal(s, "ffi-write-i64") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                          al_equal(s, "ffi-read-i32") ||
                                                                                                                                                                                                          (
                                                                                                                                                                                                            al_equal(s, "ffi-read-u32") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                              al_equal(s, "ffi-write-i32") ||
                                                                                                                                                                                                              (
                                                                                                                                                                                                                al_equal(s, "ffi-read-f64") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                  al_equal(s, "ffi-write-f64") ||
                                                                                                                                                                                                                  (
                                                                                                                                                                                                                    al_equal(s, "ffi-read-f32") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                      al_equal(s, "ffi-write-f32") ||
                                                                                                                                                                                                                      (
                                                                                                                                                                                                                        al_equal(s, "ffi-read-u32-be") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                          al_equal(s, "ffi-write-u32-be") ||
                                                                                                                                                                                                                          (
                                                                                                                                                                                                                            al_equal(s, "ffi-read-u64-be") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                              al_equal(s, "ffi-write-u64-be") ||
                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                al_equal(s, "ffi-read-u8") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                  al_equal(s, "ffi-write-u8") ||
                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                    al_equal(s, "ffi-memcpy") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                      al_equal(s, "ffi-memset") ||
                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                        al_equal(s, "ffi-find-json-special") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                          al_equal(s, "ffi-skip-json-ws") ||
                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                            al_equal(s, "ffi-span-eq") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                              al_equal(s, "ffi-memeq") ||
                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                al_equal(s, "ffi-copy-at") ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                  al_equal(s, "ffi-scan-copy-json-str") ||
                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                    al_equal(s, "ffi-parse-i64-to") ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                      al_equal(s, "ffi-parse-f64-to") ||
                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-leb128-to") ||
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                          al_equal(s, "ffi-read-zigzag-to") ||
                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                            al_equal(s, "ffi-read-zigzag-array") ||
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                              al_equal(s, "ffi-write-i64-dec") ||
                                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                                al_equal(s, "ffi-write-leb128") ||
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                  al_equal(s, "ffi-write-zigzag") ||
                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                    al_equal(s, "ffi-write-zigzag-from") ||
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                      al_equal(s, "ffi-write-zigzag-array") ||
                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-f64-vec") ||
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                          al_equal(s, "ffi-read-f64-vec-into!") ||
                                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                                            al_equal(s, "ffi-write-f64-vec") ||
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                              al_equal(s, "ffi-read-i64-vec") ||
                                                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                                                al_equal(s, "ffi-write-i64-vec") ||
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                  al_equal(s, "ffi-f64-dot-ptr") ||
                                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-f64-dot-norm-ptr") ||
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                      al_equal(s, "ffi-alloc-buf") ||
                                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-free-buf") ||
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                          al_equal(s, "ffi-state-get") ||
                                                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-state-set") ||
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                              al_equal(s, "ffi-secret-alloc") ||
                                                                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-zeroize!") ||
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                  al_equal(s, "ffi-aes128-gcm-seal") ||
                                                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-aes128-gcm-open") ||
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                      al_equal(s, "ffi-aes256-gcm-seal") ||
                                                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-aes256-gcm-open") ||
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                          al_equal(s, "ffi-chacha20-poly1305-seal") ||
                                                                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-chacha20-poly1305-open") ||
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                              al_equal(s, "ffi-sha256") ||
                                                                                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-hmac-sha256") ||
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                  al_equal(s, "ffi-ext-bytes-wrap") ||
                                                                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                                                                    al_equal(s, "mut-bytes-set-u8!") ||
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                      al_equal(s, "mut-bytes-set-u16!") ||
                                                                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                                                                        al_equal(s, "mut-bytes-set-u32!") ||
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                          al_equal(s, "mut-bytes-set-i64!") ||
                                                                                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                                                                                            al_equal(s, "mut-bytes-fill!") ||
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                              al_equal(s, "mut-bytes-copy-from!") ||
                                                                                                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                                                                                                al_equal(s, "mut-bytes-swizzle4!") ||
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                  al_equal(s, "mut-bytes-color-conv!") ||
                                                                                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                                                                                    al_equal(s, "mut-bytes-png-unfilter-row!") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                      al_equal(s, "mut-bytes-yuv420-to-rgba!") ||
                                                                                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                                                                                        al_equal(s, "sys-fd-read-ptr") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                          al_equal(s, "sys-fd-read-exact-ptr") ||
                                                                                                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                                                                                                            al_equal(s, "sys-fd-write-ptr") ||
                                                                                                                                                                                                                                                                                                                                            (al_equal(s, "sys-fd-read-bytes") || al_equal(s, "sys-fd-write-bytes"))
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
          )
        )
      )
    );
  }
}

/** Allowlist of pure built-in functions permitted during the static purity audit. */
export function xanPureBuiltinP(op: unknown): unknown {
  switch (op) {
    case sym("+"):
    {
      return true;
    }
    case sym("-"):
    {
      return true;
    }
    case sym("*"):
    {
      return true;
    }
    case sym("/"):
    {
      return true;
    }
    case sym("mod"):
    {
      return true;
    }
    case sym("fx+"):
    {
      return true;
    }
    case sym("fx-"):
    {
      return true;
    }
    case sym("fx*"):
    {
      return true;
    }
    case sym("fx/"):
    {
      return true;
    }
    case sym("fxmod"):
    {
      return true;
    }
    case sym("fxand"):
    {
      return true;
    }
    case sym("fxor"):
    {
      return true;
    }
    case sym("fxxor"):
    {
      return true;
    }
    case sym("fxshl"):
    {
      return true;
    }
    case sym("fxshr"):
    {
      return true;
    }
    case sym("<"):
    {
      return true;
    }
    case sym(">"):
    {
      return true;
    }
    case sym("<="):
    {
      return true;
    }
    case sym(">="):
    {
      return true;
    }
    case sym("="):
    {
      return true;
    }
    case sym("fx<"):
    {
      return true;
    }
    case sym("fx>"):
    {
      return true;
    }
    case sym("fx<="):
    {
      return true;
    }
    case sym("fx>="):
    {
      return true;
    }
    case sym("fx="):
    {
      return true;
    }
    case sym("eq"):
    {
      return true;
    }
    case sym("equal"):
    {
      return true;
    }
    case sym("cons"):
    {
      return true;
    }
    case sym("car"):
    {
      return true;
    }
    case sym("cdr"):
    {
      return true;
    }
    case sym("cadr"):
    {
      return true;
    }
    case sym("cddr"):
    {
      return true;
    }
    case sym("caar"):
    {
      return true;
    }
    case sym("cdar"):
    {
      return true;
    }
    case sym("list"):
    {
      return true;
    }
    case sym("append"):
    {
      return true;
    }
    case sym("reverse"):
    {
      return true;
    }
    case sym("length"):
    {
      return true;
    }
    case sym("nth"):
    {
      return true;
    }
    case sym("assoc"):
    {
      return true;
    }
    case sym("member"):
    {
      return true;
    }
    case sym("null"):
    {
      return true;
    }
    case sym("not"):
    {
      return true;
    }
    case sym("pairp"):
    {
      return true;
    }
    case sym("numberp"):
    {
      return true;
    }
    case sym("symbolp"):
    {
      return true;
    }
    case sym("stringp"):
    {
      return true;
    }
    case sym("fixnump"):
    {
      return true;
    }
    case sym("vecp"):
    {
      return true;
    }
    case sym("pvecp"):
    {
      return true;
    }
    case sym("mapp"):
    {
      return true;
    }
    case sym("pidp"):
    {
      return true;
    }
    case sym("f64p"):
    {
      return true;
    }
    case sym("slicep"):
    {
      return true;
    }
    case sym("strbufp"):
    {
      return true;
    }
    case sym("ext-bytes-p"):
    {
      return true;
    }
    case sym("mut-bytes-p"):
    {
      return true;
    }
    case sym("functionp"):
    {
      return true;
    }
    case sym("i64-vecp"):
    {
      return true;
    }
    case sym("f64-vecp"):
    {
      return true;
    }
    case sym("f32-vecp"):
    {
      return true;
    }
    case sym("i32-vecp"):
    {
      return true;
    }
    case sym("u8-vecp"):
    {
      return true;
    }
    case sym("vec"):
    {
      return true;
    }
    case sym("vec-make"):
    {
      return true;
    }
    case sym("vec-ref"):
    {
      return true;
    }
    case sym("vec-set"):
    {
      return true;
    }
    case sym("vec-len"):
    {
      return true;
    }
    case sym("vec-get-or"):
    {
      return true;
    }
    case sym("vec-append"):
    {
      return true;
    }
    case sym("vec-push"):
    {
      return true;
    }
    case sym("vec-sub"):
    {
      return true;
    }
    case sym("vec-take"):
    {
      return true;
    }
    case sym("vec-drop"):
    {
      return true;
    }
    case sym("vec-tail"):
    {
      return true;
    }
    case sym("pvec-empty"):
    {
      return true;
    }
    case sym("pvec-len"):
    {
      return true;
    }
    case sym("pvec-ref"):
    {
      return true;
    }
    case sym("pvec-set"):
    {
      return true;
    }
    case sym("pvec-push"):
    {
      return true;
    }
    case sym("pvec-get-or"):
    {
      return true;
    }
    case sym("list-head-or"):
    {
      return true;
    }
    case sym("try-parse-lisp"):
    {
      return true;
    }
    case sym("i64-vec-make"):
    {
      return true;
    }
    case sym("i64-vec-from-list"):
    {
      return true;
    }
    case sym("i64-vec-len"):
    {
      return true;
    }
    case sym("i64-vec-ref"):
    {
      return true;
    }
    case sym("i64-vec-set"):
    {
      return true;
    }
    case sym("i64-vec-sum"):
    {
      return true;
    }
    case sym("f32-vec-make"):
    {
      return true;
    }
    case sym("f32-vec-from-list"):
    {
      return true;
    }
    case sym("f32-vec-len"):
    {
      return true;
    }
    case sym("f32-vec-ref"):
    {
      return true;
    }
    case sym("f32-vec-set"):
    {
      return true;
    }
    case sym("f32-vec-add"):
    {
      return true;
    }
    case sym("f32-vec-scale"):
    {
      return true;
    }
    case sym("i32-vec-make"):
    {
      return true;
    }
    case sym("i32-vec-from-list"):
    {
      return true;
    }
    case sym("i32-vec-len"):
    {
      return true;
    }
    case sym("i32-vec-ref"):
    {
      return true;
    }
    case sym("i32-vec-set"):
    {
      return true;
    }
    case sym("i32-vec-add"):
    {
      return true;
    }
    case sym("i32-vec-dot"):
    {
      return true;
    }
    case sym("i32-vec-sum"):
    {
      return true;
    }
    case sym("u8-vec-make"):
    {
      return true;
    }
    case sym("u8-vec-from-list"):
    {
      return true;
    }
    case sym("u8-vec-len"):
    {
      return true;
    }
    case sym("u8-vec-ref"):
    {
      return true;
    }
    case sym("u8-vec-set"):
    {
      return true;
    }
    case sym("u8-vec-find"):
    {
      return true;
    }
    case sym("u8-vec-sum"):
    {
      return true;
    }
    case sym("make-map"):
    {
      return true;
    }
    case sym("map"):
    {
      return true;
    }
    case sym("map-get"):
    {
      return true;
    }
    case sym("map-get-or"):
    {
      return true;
    }
    case sym("map-put"):
    {
      return true;
    }
    case sym("map-has"):
    {
      return true;
    }
    case sym("map-del"):
    {
      return true;
    }
    case sym("map-len"):
    {
      return true;
    }
    case sym("get"):
    {
      return true;
    }
    case sym("get-or"):
    {
      return true;
    }
    case sym("put"):
    {
      return true;
    }
    case sym("has"):
    {
      return true;
    }
    case sym("del"):
    {
      return true;
    }
    case sym("string-length"):
    {
      return true;
    }
    case sym("string-append"):
    {
      return true;
    }
    case sym("cat"):
    {
      return true;
    }
    case sym("substring"):
    {
      return true;
    }
    case sym("sub"):
    {
      return true;
    }
    case sym("char-code-at"):
    {
      return true;
    }
    case sym("byte"):
    {
      return true;
    }
    case sym("symbol-to-string"):
    {
      return true;
    }
    case sym("string-to-symbol"):
    {
      return true;
    }
    case sym("sym"):
    {
      return true;
    }
    case sym("number-to-string"):
    {
      return true;
    }
    case sym("str"):
    {
      return true;
    }
    case sym("string-to-number"):
    {
      return true;
    }
    case sym("int"):
    {
      return true;
    }
    case sym("f64"):
    {
      return true;
    }
    case sym("len"):
    {
      return true;
    }
    case sym("at"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Reserve the native byte and word primitives without treating them as proved or exempting their range checks. */
export function xanReservedOpP(sym_2: unknown): unknown {
  return al_or(
    xanSpecialHeadP(sym_2),
    () => al_or(
      xanPureBuiltinP(sym_2),
      () => al_or(
        xanImpureOpP(sym_2),
        () => (
          al_eq(sym_2, sym("bytes-find-non-ascii"))
            ? true
            : (
              al_eq(sym_2, sym("u8-vec-copy-str"))
                ? true
                : (() => {
                  switch (sym_2) {
                    case sym("u8-vec-copy-str-2d"):
                    case sym("u8-vec-blit-2d"):
                    case sym("bytes-find-html-special"):
                    case sym("bytes-u16-at"):
                    case sym("bytes-u56-at"):
                    case sym("bytes-u16be-at"):
                    case sym("bytes-u32be-at"):
                    case sym("fxmulhi"):
                    case sym("strbuf-push-u16!"):
                    case sym("strbuf-push-u32!"):
                    case sym("strbuf-push-u56!"):
                    case sym("strbuf-push-u64!"):
                    case sym("bytes-f64-at"):
                    case sym("bytes-f32-at"):
                    case sym("bytes-f64be-at"):
                    case sym("bytes-ascii-upcase"):
                    case sym("bytes-ascii-downcase"):
                    case sym("bytes-xxh32"):
                    case sym("bytes-xxh64"):
                    case sym("bytes-xxh64-low"):
                    case sym("strbuf-push-f64!"):
                    case sym("strbuf-push-f32!"):
                    case sym("vec-make"):
                    case sym("f64->bits"):
                    case sym("bits->f64"):
                    case sym("f64-fma"):
                    case sym("f32-fma"):
                    case sym("f64-floor"):
                    case sym("f64-ceil"):
                    case sym("f64-trunc"):
                    case sym("f16-bits->f32"):
                    case sym("f32->f16-bits"):
                    case sym("i64-popcnt"):
                    case sym("i64-ctz"):
                    case sym("i64-clz"):
                    case sym("crc32-ieee-str"):
                    case sym("crc32-ieee-u8-vec"):
                    case sym("adler32-update"):
                    case sym("adler32-combine"):
                    case sym("u8-vec-u16-at"):
                    case sym("u8-vec-u32-at"):
                    case sym("u8-vec-u56-at"):
                    case sym("u8-vec-set-u16"):
                    case sym("u8-vec-set-u32"):
                    case sym("u8-vec-set-u56"):
                    case sym("u8-vec-copy"):
                    case sym("u8-vec-fill"):
                    case sym("u8-vec-eq-range"):
                    {
                      return true;
                    }
                    default:
                    {
                      return null;
                    }
                  }
                })()
            )
        )
      )
    )
  );
}

/**
 * Module name validation & flattening
 * Validate the leading ASCII letter or underscore of a module-name path segment.
 */
export function xanModSegStartP(c: unknown): unknown {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_bool((c === 95n)))
  );
}

/** Validate subsequent characters (letter, digit, underscore, hyphen) in a module-name segment. */
export function xanModSegCharP(c: unknown): unknown {
  return al_or(
    xanModSegStartP(c),
    () => ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 45n)))
  );
}

/** Validate dot-separated module name segments (up to 8 segments, no empty segments). */
export function xanModValidNameLoop(s: unknown, i: unknown, n: unknown, segLen: unknown, segCnt: unknown): unknown {
  if ((i >= n)) {
    return (al_bool((segLen > 0n)) && al_bool((segCnt <= 8n)));
  } else {
    const c = al_at(s, i);
    if ((c === 46n)) {
      if (((segLen === 0n) || (segCnt >= 8n))) {
        return null;
      } else {
        return xanModValidNameLoop(s, al_wrap((i + 1n)), n, 0n, al_wrap((segCnt + 1n)));
      }
    } else if ((segLen === 0n)) {
      if (al_truthy(xanModSegStartP(c))) {
        return xanModValidNameLoop(s, al_wrap((i + 1n)), n, 1n, segCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xanModSegCharP(c))) {
      return xanModValidNameLoop(s, al_wrap((i + 1n)), n, al_wrap((segLen + 1n)), segCnt);
    } else {
      return null;
    }
  }
}

/** Validate module name syntax (1..64 chars, valid dot-separated segments, no path traversal). */
export function xanModValidNameP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        (al_len(s) >= 1n)
          ? ((al_len(s) <= 64n) ? xanModValidNameLoop(s, 0n, al_len(s), 0n, 1n) : null)
          : null
      )
      : null
  );
}

/** Find the index of the final '/' byte in a symbol/module string, or -1 if none. */
export function xanLastSlashLoop(s: unknown, i: unknown, last: unknown): unknown {
  if ((i >= al_len(s))) {
    return last;
  } else {
    return xanLastSlashLoop(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Return true if a string contains a '/' qualified-reference separator. */
export function xanHasSlashP(s: unknown): unknown {
  return al_bool((xanLastSlashLoop(s, 0n, -1n) >= 0n));
}

/** Construct the flattened module-qualified symbol <module>__<name>. */
export function xanModQualSym(mname: unknown, name: unknown): unknown {
  return stringToSymbol((mname + "__" + name));
}

/** Fast-path check for whether a program contains any top-level module or import forms. */
export function xanModHasFormsP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (al_eq(head(f), sym("module")) || al_eq(head(f), sym("import"))))) {
      return true;
    } else {
      return xanModHasFormsP(tail(forms));
    }
  }
}

/** Parse a plain or parameterized struct/data/type header into (name . type-params). */
export function xanParseTypeHeader(hdr: unknown): unknown {
  if (al_truthy(xanNameSymP(hdr))) {
    return cons(hdr, null);
  } else if ((pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) >= 2n) &&
    al_truthy(xanNameSymP(head(hdr))) &&
    al_truthy(xanAllSymbolsP(tail(hdr))))) {
    return hdr;
  } else {
    return null;
  }
}

/**
 * Every entry of a def header's parameter list is a bare type or effect parameter, or a Wave-T9C
 * `(tyvar Trait ...)` trait-constraint entry; anything else leaves the header unreadable.
 */
export function xanHdrParamsOkP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if ((xanHdrParamTv(head(ps)) === null)) {
    return null;
  } else {
    return xanHdrParamsOkP(tail(ps));
  }
}

/**
 * Parse a plain or polymorphic def/defun/def- header into (name . type-params). Unlike a struct or data
 * header, a def header may also bind a constrained type parameter, so `(mx (a Ord))` is read here.
 */
export function xanParseDefHeader(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true))))) {
    return cons(hdr, null);
  } else if ((pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) >= 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    (!(al_eq(head(hdr), true))) &&
    al_truthy(xanHdrParamsOkP(tail(hdr))))) {
    return hdr;
  } else {
    return null;
  }
}

/**
 * Split a def header's parameter tail at a Wave-T15 `:where` keyword into `(cons pre post)`: `post` is nil
 * without one and the `(:where c ...)` tail with one, so module flattening can read both halves.
 */
export function xanModWhereSplit(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(reverse(acc), null);
  } else if (al_eq(head(ps), sym(":where"))) {
    return cons(reverse(acc), ps);
  } else {
    return xanModWhereSplit(tail(ps), cons(head(ps), acc));
  }
}

/**
 * Read a def header that may carry a `:where` tail: `(cons hdr post)` with `hdr` the pre-`:where` header as
 * xan-parse-def-header reads it (nil when unreadable) and `post` the `(:where ...)` tail or nil.
 */
export function xanModParseWhereHdr(h: unknown): unknown {
  if ((pairp(h) && al_truthy(xanProperListP(h)))) {
    const sp = xanModWhereSplit(tail(h), null);
    return cons(xanParseDefHeader(((head(sp) === null) ? head(h) : cons(head(h), head(sp)))), tail(sp));
  } else {
    return cons(xanParseDefHeader(h), null);
  }
}

/**
 * Tail-recursively validate generic/function type parameters against builtins, sigils, slashes, and duplicates,
 * admitting Wave-T9B effect binders (!e) alongside value type parameters.
 */
export function xanValidateTparamsLoop(tps: unknown, seen: unknown, ctx: unknown): unknown {
  if ((tps === null)) {
    return cons(true, null);
  } else {
    const tp = head(tps);
    if (((!symbolp(tp)) || (tp === null) || al_eq(tp, true))) {
      return cons(null, ("Invalid type parameter in " + ctx + ": " + al_str(tp)));
    } else {
      const raw = al_str(tp);
      const low = stringDowncase(raw);
      if (((al_len(raw) > 0n) && (al_at(raw, 0n) === 33n))) {
        if ((!al_truthy(xanEffVarP(tp)))) {
          return cons(null, ("Invalid effect parameter '" + raw + "' in " + ctx));
        } else if (seen.has(low)) {
          return cons(null, ("Duplicate effect parameter '" + low + "' in " + ctx));
        } else {
          return xanValidateTparamsLoop(tail(tps), mapPut(seen, low, true), ctx);
        }
      } else if (((al_len(raw) === 0n) || al_truthy(xanHasSlashP(raw)) || al_truthy(xanBuiltinTypeNameP(low)))) {
        return cons(null, ("Invalid type parameter '" + raw + "' in " + ctx));
      } else if (seen.has(low)) {
        return cons(null, ("Duplicate type parameter '" + low + "' in " + ctx));
      } else {
        return xanValidateTparamsLoop(tail(tps), mapPut(seen, low, true), ctx);
      }
    }
  }
}

/** Validate a list of type parameter symbols for struct, data, or type alias declarations. */
export function xanValidateTparams(tps: unknown, ctx: unknown): unknown {
  return xanValidateTparamsLoop(tps, new Map(), ctx);
}

/** Build the positional effect-binder flag list of a struct/data/type header, or nil when it binds no effects. */
export function xanTparamEpflagsLoop(tps: unknown, any: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    if (al_truthy(any)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const e = xanSymBangP(head(tps));
    return xanTparamEpflagsLoop(tail(tps), (al_truthy(any) ? any : e), cons(e, acc));
  }
}

/** Return the positional effect-binder flags of a type header so use sites can check each argument's position. */
export function xanTparamEpflags(tps: unknown): unknown {
  return xanTparamEpflagsLoop(tps, null, null);
}

/** Encode a declared type's arity, folding in positional effect flags only when the header binds effect parameters. */
export function xanTmapEntry(tps: unknown): unknown {
  const fl = xanTparamEpflags(tps);
  if ((fl === null)) {
    return xanProperListLen(tps);
  } else {
    return cons(xanProperListLen(tps), fl);
  }
}

/**
 * Encode a declared `data` type's arity and effect flags with a `'data` tag so type resolution can distinguish
 * generic ADTs from structs, containers and type aliases before `dmap` is built.
 */
export function xanTmapEntryData(tps: unknown): unknown {
  return [sym("data"), xanProperListLen(tps), xanTparamEpflags(tps)];
}

/** Read the declared arity of a type name whose tmap entry may be a bare count, a pair, or a tagged data vector. */
export function xanTmapArity(tmap: unknown, tn: unknown): unknown {
  const v = (tmap.get(tn) ?? null);
  if (vecp(v)) {
    return al_at(v, 1n);
  } else if (pairp(v)) {
    return head(v);
  } else {
    return v;
  }
}

/** Read the positional effect-binder flags of a declared type name, or nil when it binds only value parameters. */
export function xanTmapEpflags(tmap: unknown, tn: unknown): unknown {
  const v = (tmap.get(tn) ?? null);
  if (vecp(v)) {
    return al_at(v, 2n);
  } else if (pairp(v)) {
    return tail(v);
  } else {
    return null;
  }
}

/** True when `tn` is registered in `tmap` as a declared `data` (ADT) type. */
export function xanTmapDataP(tmap: unknown, tn: unknown): unknown {
  return (
    al_bool((!(tmap === null))) &&
    (
      al_bool(tmap.has(tn)) &&
      (vecp((tmap.get(tn) ?? null)) && al_eq(al_at((tmap.get(tn) ?? null), 0n), sym("data")))
    )
  );
}

/**
 * Type variable one def-header parameter binds: a bare symbol, or the head of a Wave-T9C trait-constraint
 * entry `(tyvar Trait ...)`. Anything else yields nil, which fails the header closed.
 */
export function xanHdrParamTv(p: unknown): unknown {
  if (symbolp(p)) {
    return p;
  } else if ((pairp(p) &&
    al_truthy(xanProperListP(p)) &&
    (xanProperListLen(p) >= 2n) &&
    symbolp(head(p)) &&
    al_truthy(xanAllSymbolsP(tail(p))))) {
    return head(p);
  } else {
    return null;
  }
}

/** Tail-recursively split and validate polymorphic function header params into value type params and !e effect params. */
export function xanSplitDefParamsLoop(ps: unknown, seenTp: unknown, seenEp: unknown, tps: unknown, eps: unknown, ctx: unknown): unknown {
  if ((ps === null)) {
    return cons(true, cons(reverse(tps), reverse(eps)));
  } else {
    const p = xanHdrParamTv(head(ps));
    if (((!symbolp(p)) || (p === null) || al_eq(p, true))) {
      return cons(null, ("Invalid parameter in " + ctx + ": " + al_str(head(ps))));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if (((al_len(raw) > 0n) && (al_at(raw, 0n) === 33n))) {
        if ((!al_truthy(xanEffVarP(p)))) {
          return cons(null, ("Invalid effect parameter '" + raw + "' in " + ctx));
        } else if (seenEp.has(low)) {
          return cons(null, ("Duplicate effect parameter '" + low + "' in " + ctx));
        } else {
          return xanSplitDefParamsLoop(tail(ps), seenTp, mapPut(seenEp, low, true), tps, cons(p, eps), ctx);
        }
      } else if (((al_len(raw) === 0n) || al_truthy(xanHasSlashP(raw)) || al_truthy(xanBuiltinTypeNameP(low)))) {
        return cons(null, ("Invalid type parameter '" + raw + "' in " + ctx));
      } else if (seenTp.has(low)) {
        return cons(null, ("Duplicate type parameter '" + low + "' in " + ctx));
      } else {
        return xanSplitDefParamsLoop(tail(ps), mapPut(seenTp, low, true), seenEp, cons(p, tps), eps, ctx);
      }
    }
  }
}

/** Split and validate def/def-/defun/defun-local header parameters into (tparams . eparams). */
export function xanSplitDefParams(ps: unknown, ctx: unknown): unknown {
  return xanSplitDefParamsLoop(ps, new Map(), new Map(), null, null, ctx);
}

/** Return true if a token is the '&rest' variadic parameter keyword. */
export function xanRestKwP(x: unknown): unknown {
  return (symbolp(x) && al_equal(stringDowncase(al_str(x)), "&rest"));
}

/** Validate that an alias-expanded &rest parameter type is bare list or parameterized (list T). */
export function xanRestTypeValidP(ty: unknown): unknown {
  if (symbolp(ty)) {
    return al_equal(stringDowncase(al_str(ty)), "list");
  } else if ((pairp(ty) &&
    al_truthy(xanProperListP(ty)) &&
    (xanProperListLen(ty) === 2n) &&
    symbolp(head(ty)))) {
    return al_equal(stringDowncase(al_str(head(ty))), "list");
  } else {
    return null;
  }
}

/** Parse mixed bare symbol and typed (sym T) binder items for bind/mv-let, rejecting duplicates and malformed entries. */
export function xanParseBindSpecsLoop(specs: unknown, seen: unknown, names: unknown, hasT: unknown, acc: unknown, ctx: unknown): unknown {
  if ((specs === null)) {
    return cons(true, [reverse(names), reverse(acc), hasT]);
  } else {
    const s = head(specs);
    if ((al_truthy(xanNameSymP(s)) && (!al_truthy(xanRestKwP(s))))) {
      if (seen.has(s)) {
        return cons(null, ("Duplicate binder '" + al_str(s) + "' in " + ctx));
      } else {
        return xanParseBindSpecsLoop(tail(specs), mapPut(seen, s, true), cons(s, names), hasT, cons([s, null, null], acc), ctx);
      }
    } else if ((pairp(s) &&
      al_truthy(xanProperListP(s)) &&
      (xanProperListLen(s) === 2n) &&
      al_truthy(xanNameSymP(head(s))) &&
      (!al_truthy(xanRestKwP(head(s)))))) {
      const nm = head(s);
      const ty = head(tail(s));
      if (seen.has(nm)) {
        return cons(null, ("Duplicate binder '" + al_str(nm) + "' in " + ctx));
      } else {
        return xanParseBindSpecsLoop(tail(specs), mapPut(seen, nm, true), cons(nm, names), true, cons([nm, true, ty], acc), ctx);
      }
    } else {
      return cons(null, ("Malformed binder in " + ctx + ": " + al_str(s)));
    }
  }
}

/** Parse a non-empty bind/mv-let binder list into (vec names parsed-specs has-typed). */
export function xanParseBindSpecs(specs: unknown, ctx: unknown): unknown {
  if (((!al_truthy(xanProperListP(specs))) || (specs === null))) {
    return cons(null, ("Malformed binder list in " + ctx));
  } else {
    return xanParseBindSpecsLoop(specs, new Map(), null, null, null, ctx);
  }
}

/** Parse one trailing &rest lambda parameter (bare xs or typed (xs T)), rejecting duplicates and extra items. */
export function xanParseLambdaRest(tail_2: unknown, seen: unknown, names: unknown, hasT: unknown, acc: unknown, ctx: unknown): unknown {
  if (((tail_2 === null) || (!pairp(tail_2)) || (!(tail(tail_2) === null)))) {
    return cons(null, ("Malformed &rest parameter in " + ctx + ": expected exactly one trailing parameter"));
  } else {
    const p = head(tail_2);
    if ((al_truthy(xanNameSymP(p)) && (!al_truthy(xanRestKwP(p))))) {
      if (seen.has(p)) {
        return cons(null, ("Duplicate lambda parameter '" + al_str(p) + "' in " + ctx));
      } else {
        return cons(true, [reverse(cons(p, names)), reverse(acc), hasT, true, [p, null, null]]);
      }
    } else if ((pairp(p) &&
      al_truthy(xanProperListP(p)) &&
      (xanProperListLen(p) === 2n) &&
      al_truthy(xanNameSymP(head(p))) &&
      (!al_truthy(xanRestKwP(head(p)))))) {
      const nm = head(p);
      const ty = head(tail(p));
      if (seen.has(nm)) {
        return cons(null, ("Duplicate lambda parameter '" + al_str(nm) + "' in " + ctx));
      } else {
        return cons(true, [reverse(cons(nm, names)), reverse(acc), true, true, [nm, true, ty]]);
      }
    } else {
      return cons(null, ("Malformed &rest lambda parameter in " + ctx + ": " + al_str(p)));
    }
  }
}

/** Parse mixed bare symbol, typed (sym T), and trailing &rest lambda params into (vec pnames pspecs has-typed has-rest rest-spec). */
export function xanParseLambdaParamsLoop(ps: unknown, seen: unknown, names: unknown, hasT: unknown, acc: unknown, ctx: unknown): unknown {
  if ((ps === null)) {
    return cons(true, [reverse(names), reverse(acc), hasT, null, null]);
  } else {
    const p = head(ps);
    if (al_truthy(xanRestKwP(p))) {
      return xanParseLambdaRest(tail(ps), seen, names, hasT, acc, ctx);
    } else if (al_truthy(xanNameSymP(p))) {
      if (seen.has(p)) {
        return cons(null, ("Duplicate lambda parameter '" + al_str(p) + "' in " + ctx));
      } else {
        return xanParseLambdaParamsLoop(tail(ps), mapPut(seen, p, true), cons(p, names), hasT, cons([p, null, null], acc), ctx);
      }
    } else if ((pairp(p) &&
      al_truthy(xanProperListP(p)) &&
      (xanProperListLen(p) === 2n) &&
      al_truthy(xanNameSymP(head(p))) &&
      (!al_truthy(xanRestKwP(head(p)))))) {
      const nm = head(p);
      const ty = head(tail(p));
      if (seen.has(nm)) {
        return cons(null, ("Duplicate lambda parameter '" + al_str(nm) + "' in " + ctx));
      } else {
        return xanParseLambdaParamsLoop(tail(ps), mapPut(seen, nm, true), cons(nm, names), true, cons([nm, true, ty], acc), ctx);
      }
    } else {
      return cons(null, ("Malformed lambda parameter in " + ctx + ": " + al_str(p)));
    }
  }
}

/** Parse (lambda params [-> RetType] body...) into (vec pnames pspecs has-typed has-ret ret-ty body has-rest rest-spec). */
export function xanSplitLambda(expr: unknown, ctx: unknown): unknown {
  if (((!pairp(expr)) ||
    (!al_truthy(xanProperListP(expr))) ||
    (xanProperListLen(expr) < 3n) ||
    (!al_truthy(xanProperListP(head(tail(expr))))))) {
    return cons(null, ("Malformed lambda in " + ctx));
  } else {
    return xanLetOk((pv(xanParseLambdaParamsLoop(head(tail(expr)), new Map(), null, null, null, ctx)))(), (() => {
      const rest = tail(tail(expr));
      if ((pairp(rest) && al_truthy(xanArrowSymP(head(rest))))) {
        if (((!pairp(tail(rest))) || (!pairp(tail(tail(rest)))))) {
          return cons(null, ("Malformed lambda return annotation or empty body in " + ctx));
        } else {
          return cons(
            true,
            [
              al_at(pv, 0n),
              al_at(pv, 1n),
              al_at(pv, 2n),
              true,
              head(tail(rest)),
              tail(tail(rest)),
              al_at(pv, 3n),
              al_at(pv, 4n)
            ]
          );
        }
      } else if ((rest === null)) {
        return cons(null, ("Empty lambda body in " + ctx));
      } else {
        return cons(
          true,
          [al_at(pv, 0n), al_at(pv, 1n), al_at(pv, 2n), null, null, rest, al_at(pv, 3n), al_at(pv, 4n)]
        );
      }
    })());
  }
}

/** Non-failing extractor collecting bound symbol names from mixed bare, typed (sym T), and &rest binder lists. */
export function xanExtractBinderNames(specs: unknown, acc: unknown): unknown {
  if ((!pairp(specs))) {
    return reverse(acc);
  } else if (al_truthy(xanRestKwP(head(specs)))) {
    return xanExtractBinderNames(tail(specs), acc);
  } else if (symbolp(head(specs))) {
    return xanExtractBinderNames(tail(specs), cons(head(specs), acc));
  } else if ((pairp(head(specs)) && symbolp(head(head(specs))))) {
    return xanExtractBinderNames(tail(specs), cons(head(head(specs)), acc));
  } else {
    return xanExtractBinderNames(tail(specs), acc);
  }
}

/** Register module-local struct field accessors and updaters while forbidding builtin shadowing. */
export function xanModAddStructNames(nstr: unknown, fields: unknown, defmap: unknown): unknown {
  if ((fields === null)) {
    return cons(true, defmap);
  } else {
    const f0 = head(fields);
    const fsym = (pairp(f0) ? head(f0) : f0);
    if (((!symbolp(fsym)) ||
      (fsym === null) ||
      al_eq(fsym, true) ||
      al_truthy(xanHasSlashP(al_str(fsym))))) {
      return xanErrCat("Module error: invalid struct field in ", nstr);
    } else {
      const fnm = stringDowncase(al_str(fsym));
      const getNm = (nstr + "-" + fnm);
      const withNm = (nstr + "-with-" + fnm);
      if ((al_truthy(xanReservedOpP(stringToSymbol(getNm))) ||
        al_truthy(xanReservedOpP(stringToSymbol(withNm))))) {
        return xanErrCat("Module error: struct accessor/updater shadows builtin in ", nstr);
      } else {
        const d1 = mapPut(defmap, getNm, true);
        const d2 = mapPut(d1, withNm, true);
        return xanModAddStructNames(nstr, tail(fields), d2);
      }
    }
  }
}

/** Register module-local ADT variant field accessors while forbidding builtin shadowing. */
export function xanModAddDataVarFields(vn: unknown, fspecs: unknown, defmap: unknown): unknown {
  if ((fspecs === null)) {
    return cons(true, defmap);
  } else {
    const f0 = head(fspecs);
    const fsym = (pairp(f0) ? head(f0) : f0);
    if (((!symbolp(fsym)) ||
      (fsym === null) ||
      al_eq(fsym, true) ||
      al_truthy(xanHasSlashP(al_str(fsym))))) {
      return xanErrCat("Module error: invalid field in variant ", vn);
    } else {
      const accNm = (vn + "-" + stringDowncase(al_str(fsym)));
      if (al_truthy(xanReservedOpP(stringToSymbol(accNm)))) {
        return cons(null, ("Module error: variant accessor '" + accNm + "' shadows builtin"));
      } else {
        return xanModAddDataVarFields(vn, tail(fspecs), mapPut(defmap, accNm, true));
      }
    }
  }
}

/** Register module-local ADT variant constructors, predicates, and nullary/ctor tags. */
export function xanModAddDataVars(tname: unknown, vars: unknown, defmap: unknown, adtset: unknown): unknown {
  if ((vars === null)) {
    return cons(true, cons(defmap, adtset));
  } else {
    const v = head(vars);
    const vsym = (symbolp(v) ? v : (pairp(v) ? head(v) : null));
    if (((!symbolp(vsym)) ||
      (vsym === null) ||
      al_eq(vsym, true) ||
      al_truthy(xanHasSlashP(al_str(vsym))))) {
      return xanErrCat("Module error: invalid variant in ", tname);
    } else {
      const vn = stringDowncase(al_str(vsym));
      const fspecs = (symbolp(v) ? null : (al_truthy(xanProperListP(tail(v))) ? tail(v) : null));
      if ((al_truthy(xanReservedOpP(vsym)) || al_truthy(xanReservedOpP(stringToSymbol((vn + "-p")))))) {
        return cons(null, ("Module error: variant '" + vn + "' shadows builtin/special op"));
      } else {
        const d1 = mapPut(mapPut(defmap, (vn + "-p"), true), vn, true);
        return xanLetOk((fr(xanModAddDataVarFields(vn, fspecs, d1)))(), (() => {
          const a1 = mapPut(adtset, vn, ((fspecs === null) ? sym("nullary") : sym("ctor")));
          return xanModAddDataVars(tname, tail(vars), fr, a1);
        })());
      }
    }
  }
}

/** Collect and validate symbol names from an (export ...) declaration, keeping each distinct name once. */
export function xanModCollectExps(syms: unknown, mname: unknown, exps: unknown, seen: unknown): unknown {
  if ((syms === null)) {
    return cons(true, cons(exps, seen));
  } else {
    const s = head(syms);
    if (((!symbolp(s)) || (s === null) || al_eq(s, true) || al_truthy(xanHasSlashP(al_str(s))))) {
      return xanErrCat("Module error: invalid export in module ", mname);
    } else {
      const nm = stringDowncase(al_str(s));
      if (seen.has(nm)) {
        return xanModCollectExps(tail(syms), mname, exps, seen);
      } else {
        return xanModCollectExps(tail(syms), mname, cons(nm, exps), mapPut(seen, nm, true));
      }
    }
  }
}

/** A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body. */
export function xanModAssocEntryP(e: unknown): unknown {
  return (
    pairp(e) &&
    (
      symbolp(head(e)) &&
      (al_bool((!(head(e) === null))) && al_equal(stringDowncase(al_str(head(e))), ":type"))
    )
  );
}

/**
 * Lowercased name an associated type declaration `(:type Name Bound ...)` introduces into its module's type
 * scope (exported and imported as `m/Name`, like the compiler); a missing, qualified or builtin name fails.
 */
export function xanModAssocName(e: unknown, mname: unknown): unknown {
  const nm = (pairp(tail(e)) ? head(tail(e)) : null);
  if (((!symbolp(nm)) || (nm === null) || al_eq(nm, true) || al_truthy(xanHasSlashP(al_str(nm))))) {
    return xanErrCat("Module error: malformed associated type in module ", mname);
  } else if (al_truthy(xanDeclReservedTypeNameP(stringDowncase(al_str(nm))))) {
    return cons(
      null,
      ("Module error: associated type '" + stringDowncase(al_str(nm)) + "' shadows a builtin type name in module " + mname)
    );
  } else {
    return cons(true, stringDowncase(al_str(nm)));
  }
}

/**
 * Register the names a module-scoped trait declaration introduces: the trait name itself, so an impl and a
 * bound can resolve it like a type, and every method name, so a call inside the module qualifies to it.
 */
export function xanModScanTraitItems(items: unknown, mname: unknown, defmap: unknown, typmap: unknown): unknown {
  if ((items === null)) {
    return cons(true, cons(defmap, typmap));
  } else if ((symbolp(head(items)) &&
    al_equal(stringDowncase(al_str(head(items))), ":super") &&
    pairp(tail(items)))) {
    return xanModScanTraitItems(tail(tail(items)), mname, defmap, typmap);
  } else if ((!(pairp(head(items)) && al_truthy(xanProperListP(head(items))) && symbolp(head(head(items)))))) {
    return xanErrCat("Module error: malformed trait member in module ", mname);
  } else if (al_truthy(xanModAssocEntryP(head(items)))) {
    return xanLetOk((an(xanModAssocName(head(items), mname)))(), xanModScanTraitItems(tail(items), mname, defmap, mapPut(typmap, an, true)));
  } else {
    const it = head(items);
    const msym = (al_truthy(xanDefHeadP(head(it))) ? (pairp(tail(it)) ? head(tail(it)) : null) : head(it));
    if (((!symbolp(msym)) ||
      (msym === null) ||
      al_eq(msym, true) ||
      al_truthy(xanHasSlashP(al_str(msym))) ||
      al_truthy(xanReservedOpP(msym)))) {
      return xanErrCat("Module error: invalid trait method name in module ", mname);
    } else {
      return xanModScanTraitItems(tail(items), mname, mapPut(defmap, stringDowncase(al_str(msym)), true), typmap);
    }
  }
}

/**
 * True when every entry of a trait header's parameter list is a non-nil symbol; the Wave-T15 trait pass still
 * checks distinctness, keywords and reserved spellings after flattening, as it does for a top-level trait.
 */
export function xanModTyvarListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!(pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null)) && (!(al_eq(head(xs), true)))))) {
    return null;
  } else {
    return xanModTyvarListP(tail(xs));
  }
}

/** Validate a module-scoped trait header and index the names it contributes to its module's scope. */
export function xanModScanTrait(f: unknown, mname: unknown, defmap: unknown, typmap: unknown): unknown {
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  if ((!(pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) >= 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    (!(al_eq(head(hdr), true))) &&
    (!al_truthy(xanHasSlashP(al_str(head(hdr))))) &&
    al_truthy(xanModTyvarListP(tail(hdr)))))) {
    return xanErrCat("Module error: malformed trait header in module ", mname);
  } else {
    const tn = stringDowncase(al_str(head(hdr)));
    if (al_truthy(xanDeclReservedTypeNameP(tn))) {
      return cons(null, ("Module error: trait '" + tn + "' shadows a builtin type name in module " + mname));
    } else {
      return xanModScanTraitItems(tail(tail(f)), mname, defmap, mapPut(typmap, tn, true));
    }
  }
}

/** Scan module body -> (cons t (vec exps defmap typmap adtset imps)) */
export function xanModScanBody(body: unknown, mname: unknown, exps: unknown, expseen: unknown, defmap: unknown, typmap: unknown, adtset: unknown, imps: unknown): unknown {
  if ((body === null)) {
    return cons(true, [reverse(exps), defmap, typmap, adtset, reverse(imps)]);
  } else {
    const f = head(body);
    if (((!pairp(f)) || (!al_truthy(xanProperListP(f))) || (!symbolp(head(f))))) {
      return xanErrCat("Module error: malformed form inside module ", mname);
    } else {
      const hd = head(f);
      if (al_eq(hd, sym("module"))) {
        return cons(null, "Module error: nested modules are not allowed");
      } else if (al_eq(hd, sym("import"))) {
        if (((tail(f) === null) ||
          (!symbolp(head(tail(f)))) ||
          (!al_truthy(xanModValidNameP(stringDowncase(al_str(head(tail(f))))))))) {
          return xanErrCat("Module error: invalid import inside module ", mname);
        } else {
          return xanModScanBody(tail(body), mname, exps, expseen, defmap, typmap, adtset, cons(f, imps));
        }
      } else if (al_eq(hd, sym("export"))) {
        return xanLetOk((er(xanModCollectExps(tail(f), mname, exps, expseen)))(), xanModScanBody(tail(body), mname, head(er), tail(er), defmap, typmap, adtset, imps));
      } else if (al_truthy(xanDefHeadP(hd))) {
        const hdr = (pairp(tail(f)) ? head(xanModParseWhereHdr(head(tail(f)))) : null);
        if (((xanProperListLen(f) < 4n) ||
          (hdr === null) ||
          al_truthy(xanHasSlashP(al_str(head(hdr)))) ||
          (!(al_truthy(xanProperListP(nth(2n, f))))))) {
          return xanErrCat("Module error: invalid def in module ", mname);
        } else if (al_truthy(xanReservedOpP(head(hdr)))) {
          return cons(
            null,
            ("Module error: cannot redefine builtin/special op '" + al_str(head(hdr)) + "' in module " + mname)
          );
        } else {
          return xanLetOk((_tchk(xanSplitDefParams(tail(hdr), ("def " + al_str(head(hdr)) + " in module " + mname))))(), xanModScanBody(tail(body), mname, exps, expseen, mapPut(defmap, stringDowncase(al_str(head(hdr))), true), typmap, adtset, imps));
        }
      } else if (al_eq(hd, sym("type"))) {
        const hdr = ((xanProperListLen(f) === 3n) ? xanParseTypeHeader(head(tail(f))) : null);
        if (((hdr === null) ||
          al_truthy(xanHasSlashP(al_str(head(hdr)))) ||
          al_truthy(xanSymBangP(head(hdr))))) {
          return xanErrCat("Module error: invalid type alias in module ", mname);
        } else {
          const tn = stringDowncase(al_str(head(hdr)));
          if ((al_truthy(xanReservedOpP(head(hdr))) || al_truthy(xanDeclReservedTypeNameP(tn)))) {
            return cons(
              null,
              ("Module error: type alias '" + tn + "' shadows reserved/builtin name in module " + mname)
            );
          } else {
            return xanLetOk((_tchk(xanValidateTparams(tail(hdr), ("type " + tn + " in module " + mname))))(), xanModScanBody(tail(body), mname, exps, expseen, defmap, mapPut(typmap, tn, true), adtset, imps));
          }
        }
      } else if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
        const hdr = (pairp(tail(f)) ? xanParseTypeHeader(head(tail(f))) : null);
        if (((hdr === null) || al_truthy(xanHasSlashP(al_str(head(hdr)))))) {
          return xanErrCat("Module error: invalid struct in module ", mname);
        } else {
          const tn = stringDowncase(al_str(head(hdr)));
          if ((al_truthy(xanReservedOpP(head(hdr))) ||
            al_truthy(xanReservedOpP(stringToSymbol(("make-" + tn)))) ||
            al_truthy(xanReservedOpP(stringToSymbol((tn + "-p")))))) {
            return cons(null, ("Module error: struct '" + tn + "' shadows builtin/special op in module " + mname));
          } else {
            return xanLetOk((_tchk(xanValidateTparams(tail(hdr), ("struct " + tn + " in module " + mname))))(), (() => {
              const d0 = mapPut(mapPut(mapPut(defmap, ("make-" + tn), true), (tn + "-p"), true), tn, true);
              return xanLetOk((sr(xanModAddStructNames(tn, tail(tail(f)), d0)))(), xanModScanBody(tail(body), mname, exps, expseen, sr, mapPut(typmap, tn, true), adtset, imps));
            })());
          }
        }
      } else if (al_eq(hd, sym("data"))) {
        const hdr = (pairp(tail(f)) ? xanParseTypeHeader(head(tail(f))) : null);
        if (((hdr === null) || al_truthy(xanHasSlashP(al_str(head(hdr)))))) {
          return xanErrCat("Module error: invalid data in module ", mname);
        } else {
          const tn = stringDowncase(al_str(head(hdr)));
          if ((al_truthy(xanReservedOpP(head(hdr))) || al_truthy(xanReservedOpP(stringToSymbol((tn + "-p")))))) {
            return cons(null, ("Module error: data '" + tn + "' shadows builtin/special op in module " + mname));
          } else {
            return xanLetOk((_tchk(xanValidateTparams(tail(hdr), ("data " + tn + " in module " + mname))))(vr(xanModAddDataVars(tn, tail(tail(f)), mapPut(defmap, (tn + "-p"), true), adtset))), xanModScanBody(tail(body), mname, exps, expseen, head(vr), mapPut(typmap, tn, true), tail(vr), imps));
          }
        }
      } else if ((al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem")))) {
        return xanModScanBody(tail(body), mname, exps, expseen, defmap, typmap, adtset, imps);
      } else if (al_eq(hd, sym("trait"))) {
        return xanLetOk((tr(xanModScanTrait(f, mname, defmap, typmap)))(), xanModScanBody(tail(body), mname, exps, expseen, head(tr), tail(tr), adtset, imps));
      } else if (al_eq(hd, sym("impl"))) {
        return xanModScanBody(tail(body), mname, exps, expseen, defmap, typmap, adtset, imps);
      } else {
        return cons(null, ("Module error: unsupported form (" + al_str(hd) + ") inside module " + mname));
      }
    }
  }
}

/** Verify that every symbol listed in a module's export set is actually defined in that module. */
export function xanModVerifyExports(exps: unknown, defmap: unknown, typmap: unknown, mname: unknown): unknown {
  if ((exps === null)) {
    return cons(true, null);
  } else {
    const nm = head(exps);
    if ((defmap.has(nm) || typmap.has(nm))) {
      return xanModVerifyExports(tail(exps), defmap, typmap, mname);
    } else {
      return cons(null, ("Module error: exported name '" + nm + "' not defined in module " + mname));
    }
  }
}

/** Parse :as alias and :only symbol-list options on an (import ...) form. */
export function xanModParseImportOpts(opts: unknown, alias: unknown, onlys: unknown, hasOnly: unknown): unknown {
  if ((opts === null)) {
    return cons(true, [alias, onlys, hasOnly]);
  } else {
    const kw = head(opts);
    if ((symbolp(kw) &&
      al_equal(stringDowncase(al_str(kw)), ":as") &&
      pairp(tail(opts)) &&
      symbolp(head(tail(opts))) &&
      (!al_truthy(xanHasSlashP(al_str(head(tail(opts)))))))) {
      return xanModParseImportOpts(tail(tail(opts)), stringDowncase(al_str(head(tail(opts)))), onlys, hasOnly);
    } else if ((symbolp(kw) &&
      al_equal(stringDowncase(al_str(kw)), ":only") &&
      pairp(tail(opts)) &&
      al_truthy(xanProperListP(head(tail(opts)))) &&
      al_truthy(xanAllSymbolsP(head(tail(opts)))))) {
      return xanModParseImportOpts(tail(tail(opts)), alias, head(tail(opts)), true);
    } else {
      return cons(null, "Module error: invalid import option");
    }
  }
}

/** Convert a list of symbols or strings into a lowercased string membership map. */
export function xanModListToStrSet<A>(syms: readonly A[], m: XanStrSet): XanStrSet {
  if ((syms === null)) {
    return m;
  } else {
    return xanModListToStrSet(tail(syms), mapPut(m, stringDowncase(al_str(head(syms))), true));
  }
}

/** Verify that every symbol requested in an import's :only list is exported by the target module. */
export function xanModCheckOnlyExported(onlys: XanSymList, expSet: XanStrSet, target: string): XanResPair {
  if ((onlys === null)) {
    return cons(true, null);
  } else {
    const nm = stringDowncase(al_str(head(onlys)));
    if (expSet.has(nm)) {
      return xanModCheckOnlyExported(tail(onlys), expSet, target);
    } else {
      return cons(null, ("Module error: '" + nm + "' is not exported by module " + target));
    }
  }
}

/** Check whether an imported symbol's (module . name) origin is a nullary ADT constructor. */
export function xanModIsNullaryOrigP(orig: unknown, mods: unknown): unknown {
  return (
    pairp(orig) &&
    (
      al_bool(mods.has(head(orig))) &&
      al_eq(((al_at((mods.get(head(orig)) ?? null), 3n)).get(tail(orig)) ?? null), sym("nullary"))
    )
  );
}

/** Merge a module's unqualified exports into an import environment, tracking ambiguities and nullary ADT origins. */
export function xanModAddUnqualExps(exps: unknown, target: unknown, onlySet: unknown, hasOnly: unknown, mods: unknown, umap: unknown, amb: unknown, uorig: unknown): unknown {
  if ((exps === null)) {
    return [umap, amb, uorig];
  } else {
    const nm = head(exps);
    if ((al_truthy(hasOnly) && (!onlySet.has(nm)))) {
      return xanModAddUnqualExps(tail(exps), target, onlySet, hasOnly, mods, umap, amb, uorig);
    } else {
      const q = xanModQualSym(target, nm);
      if ((umap.has(nm) && (!(al_eq((umap.get(nm) ?? null), q))))) {
        const oldO = al_map_get_or(uorig, nm, null);
        const anyNull = (
          al_eq(oldO, sym("amb-null"))
            ? true
            : al_or(xanModIsNullaryOrigP(oldO, mods), () => xanModIsNullaryOrigP(cons(target, nm), mods))
        );
        const uorig1 = (al_truthy(anyNull) ? mapPut(uorig, nm, sym("amb-null")) : mapDel(uorig, nm));
        return xanModAddUnqualExps(tail(exps), target, onlySet, hasOnly, mods, umap, mapPut(amb, nm, true), uorig1);
      } else {
        return xanModAddUnqualExps(tail(exps), target, onlySet, hasOnly, mods, mapPut(umap, nm, q), amb, mapPut(uorig, nm, cons(target, nm)));
      }
    }
  }
}

/** Build import resolution tables: (vec unqual-map ambig-map alias-map imported-set unqual-origin) */
export function xanModBuildImpenv(imps: unknown, curMod: unknown, mods: unknown, umap: unknown, amb: unknown, amap: unknown, iset: unknown, uorig: unknown): unknown {
  if ((imps === null)) {
    return cons(true, [umap, amb, amap, iset, uorig]);
  } else {
    const f = head(imps);
    const target = stringDowncase(al_str(head(tail(f))));
    if (((!(curMod === null)) && al_equal(target, curMod))) {
      return cons(null, ("Module error: circular import " + curMod + " -> " + curMod));
    } else if ((!mods.has(target))) {
      return cons(null, ("Module error: unknown imported module '" + target + "'"));
    } else {
      return xanLetOk((ov(xanModParseImportOpts(tail(tail(f)), null, null, null)))(), (() => {
        const alias = al_at(ov, 0n);
        const onlys = al_at(ov, 1n);
        const hasOnly = al_at(ov, 2n);
        const minfo = (mods.get(target) ?? null);
        const exps = al_at(minfo, 0n);
        const expset = al_at(minfo, 5n);
        return xanLetOk((cr((al_truthy(hasOnly) ? xanModCheckOnlyExported(onlys, expset, target) : cons(true, null))))(), (() => {
          const onlySet = (al_truthy(hasOnly) ? xanModListToStrSet(onlys, new Map()) : new Map());
          const amap1 = ((!(alias === null)) ? mapPut(amap, alias, target) : amap);
          const iset1 = mapPut(iset, target, true);
          if ((!(alias === null))) {
            return xanModBuildImpenv(tail(imps), curMod, mods, umap, amb, amap1, iset1, uorig);
          } else {
            const ur = xanModAddUnqualExps(exps, target, onlySet, hasOnly, mods, umap, amb, uorig);
            return xanModBuildImpenv(tail(imps), curMod, mods, al_at(ur, 0n), al_at(ur, 1n), amap1, iset1, al_at(ur, 2n));
          }
        })());
      })());
    }
  }
}

/** DFS cycle detection across modules */
export function xanModCycleDfs(mname: unknown, mods: unknown, visiting: unknown, visited: unknown): unknown {
  if (visiting.has(mname)) {
    return xanErrCat("Module error: circular import involving ", mname);
  } else if (visited.has(mname)) {
    return cons(true, visited);
  } else {
    const minfo = (mods.get(mname) ?? null);
    const imps = al_at(minfo, 4n);
    const vis1 = mapPut(visiting, mname, true);
    return xanModCycleImps(imps, mods, vis1, visited, mname);
  }
}

/** Traverse a module's import edges during DFS import-cycle detection. */
export function xanModCycleImps(imps: unknown, mods: unknown, visiting: unknown, visited: unknown, cur: unknown): unknown {
  if ((imps === null)) {
    return cons(true, mapPut(visited, cur, true));
  } else {
    const target = stringDowncase(al_str(head(tail(head(imps)))));
    if ((!mods.has(target))) {
      return xanErrCat("Module error: unknown module ", target);
    } else {
      return xanLetOk((r(xanModCycleDfs(target, mods, visiting, visited)))(), xanModCycleImps(tail(imps), mods, visiting, r, cur));
    }
  }
}

/** Rewrite identifier in module/top-level scope */
export function xanModRewriteSym(sym_2: unknown, curMod: unknown, localDefs: unknown, localTyps: unknown, impenv: unknown, mods: unknown, bnd: unknown): unknown {
  if (((!symbolp(sym_2)) || (sym_2 === null) || al_eq(sym_2, true) || bnd.has(sym_2))) {
    return cons(true, sym_2);
  } else {
    const s = stringDowncase(al_str(sym_2));
    const sl = xanLastSlashLoop(s, 0n, -1n);
    if ((sl >= 0n)) {
      const pfx = al_sub(s, 0n, sl);
      const nm = al_sub(s, al_wrap((sl + 1n)), al_len(s));
      const amap = al_at(impenv, 2n);
      const iset = al_at(impenv, 3n);
      const target = (amap.has(pfx) ? (amap.get(pfx) ?? null) : (iset.has(pfx) ? pfx : null));
      if ((target === null)) {
        return cons(null, ("Module error: unimported qualified reference '" + s + "'"));
      } else {
        const minfo = (mods.get(target) ?? null);
        const expset = al_at(minfo, 5n);
        if (expset.has(nm)) {
          return cons(true, xanModQualSym(target, nm));
        } else {
          return cons(null, ("Module error: '" + nm + "' is not exported by module " + target));
        }
      }
    } else if (((!(curMod === null)) && (localDefs.has(s) || localTyps.has(s)))) {
      return cons(true, xanModQualSym(curMod, s));
    } else if (((curMod === null) && (localDefs.has(s) || localTyps.has(s)))) {
      return cons(true, sym_2);
    } else if ((al_at(impenv, 1n)).has(s)) {
      return cons(null, ("Module error: ambiguous unqualified import '" + s + "'"));
    } else if ((al_at(impenv, 0n)).has(s)) {
      return cons(true, ((al_at(impenv, 0n)).get(s) ?? null));
    } else {
      return cons(true, sym_2);
    }
  }
}

/** Qualify user-defined type references inside a type expression during module flattening. */
export function xanModRwType(ty: unknown, curMod: unknown, localTyps: unknown, impenv: unknown, mods: unknown, tparams: unknown): unknown {
  if (symbolp(ty)) {
    if ((tparams.has(ty) ||
      al_truthy(xanSymBangP(ty)) ||
      al_truthy(xanKnownPrimTypeP(ty)) ||
      al_truthy((() => {
        const s = stringDowncase(al_str(ty));
        return (
          al_equal(s, "fn") ||
          (
            al_equal(s, "function") ||
            (
              al_equal(s, "values") ||
              (
                al_equal(s, "struct") ||
                (
                  al_equal(s, "?") ||
                  (
                    al_equal(s, "or") ||
                    (
                      al_equal(s, "nil") ||
                      (al_equal(s, "tuple") || (al_equal(s, "future") || (al_equal(s, "dyn") || al_equal(s, "="))))
                    )
                  )
                )
              )
            )
          )
        );
      })()))) {
      return cons(true, ty);
    } else {
      return xanModRewriteSym(ty, curMod, new Map(), localTyps, impenv, mods, tparams);
    }
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)))) {
    if ((symbolp(head(ty)) &&
      al_equal(stringDowncase(al_str(head(ty))), "fn") &&
      ((xanProperListLen(ty) === 3n) || (xanProperListLen(ty) === 4n)) &&
      al_truthy(xanProperListP(head(tail(ty)))))) {
      return xanLetOk((pr(xanModRwTypeList(head(tail(ty)), curMod, localTyps, impenv, mods, tparams, null)))(rr(xanModRwType(nth(2n, ty), curMod, localTyps, impenv, mods, tparams))), (
        (xanProperListLen(ty) === 4n)
          ? cons(true, [head(ty), pr, rr, nth(3n, ty)])
          : cons(true, [head(ty), pr, rr])
      ));
    } else {
      return xanModRwTypeList(ty, curMod, localTyps, impenv, mods, tparams, null);
    }
  } else {
    return cons(true, ty);
  }
}

/** Qualify a list of type argument expressions during module flattening. */
export function xanModRwTypeList(xs: unknown, curMod: unknown, localTyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk((r(xanModRwType(head(xs), curMod, localTyps, impenv, mods, tparams)))(), xanModRwTypeList(tail(xs), curMod, localTyps, impenv, mods, tparams, cons(r, acc)));
  }
}

/** Rewrite symbol references across a list of expressions in module scope. */
export function xanModRwExprList(xs: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk((r(xanModRwExpr(head(xs), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)))(), xanModRwExprList(tail(xs), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(r, acc)));
  }
}

/** Parse a let/let* /par-let binding LHS as either a bare symbol or a typed `(sym type)` pair, rejecting `&rest`. */
export function xanLetLhsParts(lhs: unknown): unknown {
  if ((al_truthy(xanNameSymP(lhs)) && (!al_truthy(xanRestKwP(lhs))))) {
    return cons(lhs, null);
  } else if ((pairp(lhs) &&
    (xanProperListLen(lhs) === 2n) &&
    (!(head(tail(lhs)) === null)) &&
    symbolp(head(lhs)) &&
    (!(head(lhs) === null)) &&
    (!(al_eq(head(lhs), true))) &&
    (!al_truthy(xanRestKwP(head(lhs)))))) {
    return cons(head(lhs), head(tail(lhs)));
  } else {
    return null;
  }
}

/** Rewrite let/let* /par-let binding RHSes and optional type annotations, extending the local binder mask. */
export function xanModRwLetBinds(binds: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, evalBnd: unknown, bodyBnd: unknown, seqP: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return cons(true, cons(reverse(acc), bodyBnd));
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xanProperListLen(b) === 2n)) ? xanLetLhsParts(head(b)) : null);
    if ((lp === null)) {
      return cons(null, "Module error: malformed let binding");
    } else {
      return xanLetOk((nlhs(
        (
          (tail(lp) === null)
            ? cons(true, head(lp))
            : xanLetOk((nty(xanModRwType(tail(lp), curMod, ltyps, impenv, mods, tparams)))(), cons(true, [head(lp), nty]))
        )
      ))(vr(xanModRwExpr(head(tail(b)), curMod, ldefs, ltyps, impenv, mods, tparams, evalBnd))), (() => {
        const nbnd = mapPut(bodyBnd, head(lp), true);
        const neval = (al_truthy(seqP) ? nbnd : evalBnd);
        return xanModRwLetBinds(tail(binds), curMod, ldefs, ltyps, impenv, mods, tparams, neval, nbnd, seqP, cons([nlhs, vr], acc));
      })());
    }
  }
}

/** Rewrite mixed bare/typed binder lists (for bind/mv-let and lambda) in module scope. */
export function xanModRwTypedSpecs(pspecs: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, acc: unknown): unknown {
  if ((pspecs === null)) {
    return cons(true, reverse(acc));
  } else {
    const sp = head(pspecs);
    if (al_truthy(al_at(sp, 1n))) {
      return xanLetOk((tr(xanModRwType(al_at(sp, 2n), curMod, ltyps, impenv, mods, tparams)))(), xanModRwTypedSpecs(tail(pspecs), curMod, ltyps, impenv, mods, tparams, cons([al_at(sp, 0n), tr], acc)));
    } else {
      return xanModRwTypedSpecs(tail(pspecs), curMod, ltyps, impenv, mods, tparams, cons(al_at(sp, 0n), acc));
    }
  }
}

/**
 * Rewrite match patterns in module scope, distinguishing nullary ADT constructors from pattern variables (patterns are
 * pre-normalized by `xan-mnorm-eval`, so an `else` left here is an ordinary binder).
 */
export function xanModRwPat(pat: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, bnd: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return cons(true, cons(pat, bnd));
  } else if (symbolp(pat)) {
    if (al_eq(pat, sym("_"))) {
      return cons(true, cons(pat, bnd));
    } else {
      const s = stringDowncase(al_str(pat));
      const isLocNull = (
        (!(curMod === null))
          ? (
            ldefs.has(s)
              ? (() => {
                const minfo = (mods.get(curMod) ?? null);
                return al_eq(((al_at(minfo, 3n)).get(s) ?? null), sym("nullary"));
              })()
              : null
          )
          : null
      );
      const impOrig = al_map_get_or(al_at(impenv, 4n), s, null);
      if (((!al_truthy(isLocNull)) &&
        (!((!(curMod === null)) && ldefs.has(s))) &&
        al_eq(impOrig, sym("amb-null")))) {
        return cons(
          null,
          ("Module error: ambiguous imported nullary ADT constructor '" + s + "' in match pattern")
        );
      } else if ((al_truthy(isLocNull) ||
        al_truthy(xanModIsNullaryOrigP(impOrig, mods)) ||
        al_truthy(xanHasSlashP(s)))) {
        return xanLetOk((rr(xanModRewriteSym(pat, curMod, ldefs, ltyps, impenv, mods, new Map())))(), cons(true, cons(rr, bnd)));
      } else {
        return cons(true, cons(pat, mapPut(bnd, pat, true)));
      }
    }
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && symbolp(head(pat)))) {
    const hd = head(pat);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return cons(true, cons(pat, bnd));
    } else if ((al_eq(hd, sym("cons")) || al_eq(hd, sym("or")))) {
      return xanLetOk((ar(xanModRwPatList(tail(pat), curMod, ldefs, ltyps, impenv, mods, bnd, null)))(), cons(true, cons(cons(hd, head(ar)), tail(ar))));
    } else {
      return xanLetOk((hr(xanModRewriteSym(hd, curMod, ldefs, ltyps, impenv, mods, new Map())))(ar(xanModRwPatList(tail(pat), curMod, ldefs, ltyps, impenv, mods, bnd, null))), cons(true, cons(cons(hr, head(ar)), tail(ar))));
    }
  } else {
    return cons(true, cons(pat, bnd));
  }
}

/** Rewrite a list of nested match sub-patterns while threading newly bound pattern variables. */
export function xanModRwPatList(ps: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, bnd: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, cons(reverse(acc), bnd));
  } else {
    return xanLetOk((r(xanModRwPat(head(ps), curMod, ldefs, ltyps, impenv, mods, bnd)))(), xanModRwPatList(tail(ps), curMod, ldefs, ltyps, impenv, mods, tail(r), cons(head(r), acc)));
  }
}

/** Rewrite match clause patterns, :when guards, and bodies in module scope. */
export function xanModRwMatchClauses(cls: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_at(sr, 0n) === null)) {
      return cons(null, "Module error: malformed match clause");
    } else {
      return xanLetOk((pr(xanModRwPat(al_at(sr, 1n), curMod, ldefs, ltyps, impenv, mods, bnd)))(
        g1(
          (
            al_truthy(al_at(sr, 2n))
              ? xanModRwExpr(al_at(sr, 3n), curMod, ldefs, ltyps, impenv, mods, tparams, tail(pr))
              : cons(true, null)
          )
        ),
        b1(xanModRwExprList(al_at(sr, 4n), curMod, ldefs, ltyps, impenv, mods, tparams, tail(pr), null))
      ), (() => {
        const cl1 = (
          al_truthy(al_at(sr, 2n))
            ? cons(head(pr), cons(sym(":when"), cons(g1, b1)))
            : cons(head(pr), b1)
        );
        return xanModRwMatchClauses(tail(cls), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cl1, acc));
      })());
    }
  }
}

/** Rewrite all test and body expressions in cond clauses within module scope. */
export function xanModRwCondClauses(cls: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl))))) {
      return cons(null, "Module error: malformed cond clause");
    } else {
      return xanLetOk((e1(xanModRwExprList(cl, curMod, ldefs, ltyps, impenv, mods, tparams, bnd, null)))(), xanModRwCondClauses(tail(cls), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(e1, acc)));
    }
  }
}

/** Rewrite case branch bodies while keeping literal dispatch keys untouched. */
export function xanModRwCaseClauses(cls: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl)) && pairp(tail(cl))))) {
      return cons(null, "Module error: malformed case clause");
    } else {
      return xanLetOk((e1(xanModRwExprList(tail(cl), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, null)))(), xanModRwCaseClauses(tail(cls), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cons(head(cl), e1), acc)));
    }
  }
}

/** Rewrite an expression in module or top-level scope, resolving qualified/imported names and rejecting builtin shadowing. */
export function xanModRwExpr(expr: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown): unknown {
  if (symbolp(expr)) {
    return xanModRewriteSym(expr, curMod, ldefs, ((curMod === null) ? new Map() : ltyps), impenv, mods, bnd);
  } else if ((!pairp(expr))) {
    return cons(true, expr);
  } else if ((!al_truthy(xanProperListP(expr)))) {
    return cons(true, expr);
  } else {
    const hd = head(expr);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return cons(true, expr);
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*")))) {
      if (((xanProperListLen(expr) < 3n) || (!al_truthy(xanProperListP(head(tail(expr))))))) {
        return xanErrCat("Module error: malformed ", al_str(hd));
      } else {
        return xanLetOk((br(xanModRwLetBinds(head(tail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, bnd, al_eq(hd, sym("let*")), null)))(bd(xanModRwExprList(tail(tail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, tail(br), null))), cons(true, cons(hd, cons(head(br), bd))));
      }
    } else if (((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) && (!bnd.has(hd)))) {
      if ((xanProperListLen(expr) < 4n)) {
        return xanErrCat("Module error: malformed ", al_str(hd));
      } else {
        return xanLetOk((bv(xanParseBindSpecs(head(tail(expr)), ("module " + al_str(hd)))))(
          bs1(xanModRwTypedSpecs(al_at(bv, 1n), curMod, ltyps, impenv, mods, tparams, null)),
          p1(xanModRwExpr(nth(2n, expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)),
          bd(xanModRwExprList(tail(tail(tail(expr))), curMod, ldefs, ltyps, impenv, mods, tparams, xanModBindSyms(al_at(bv, 0n), bnd), null))
        ), cons(true, cons(hd, cons(bs1, cons(p1, bd)))));
      }
    } else if ((al_eq(hd, sym("lambda")) && (!bnd.has(hd)))) {
      return xanLetOk((lv(xanSplitLambda(expr, "module lambda")))(
        ps1(xanModRwTypedSpecs(al_at(lv, 1n), curMod, ltyps, impenv, mods, tparams, null)),
        rps(
          (
            al_truthy(al_at(lv, 6n))
              ? (() => {
                const rsp = al_at(lv, 7n);
                if (al_truthy(al_at(rsp, 1n))) {
                  return xanLetOk((rtr(xanModRwType(al_at(rsp, 2n), curMod, ltyps, impenv, mods, tparams)))(), cons(true, append(ps1, [sym("&rest"), [al_at(rsp, 0n), rtr]])));
                } else {
                  return cons(true, append(ps1, [sym("&rest"), al_at(rsp, 0n)]));
                }
              })()
              : cons(true, ps1)
          )
        ),
        rr(
          (
            al_truthy(al_at(lv, 3n))
              ? xanModRwType(al_at(lv, 4n), curMod, ltyps, impenv, mods, tparams)
              : cons(true, null)
          )
        ),
        bd(xanModRwExprList(al_at(lv, 5n), curMod, ldefs, ltyps, impenv, mods, tparams, xanModBindSyms(al_at(lv, 0n), bnd), null))
      ), (() => {
        const tail_2 = (al_truthy(al_at(lv, 3n)) ? cons(sym("->"), cons(rr, bd)) : bd);
        return cons(true, cons(sym("lambda"), cons(rps, tail_2)));
      })());
    } else if (al_eq(hd, sym("cond"))) {
      return xanLetOk((c1(xanModRwCondClauses(tail(expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, null)))(), cons(true, cons(sym("cond"), c1)));
    } else if (al_eq(hd, sym("case"))) {
      if ((xanProperListLen(expr) < 2n)) {
        return cons(null, "Module error: malformed case");
      } else {
        return xanLetOk((s1(xanModRwExpr(head(tail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)))(c1(xanModRwCaseClauses(tail(tail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, null))), cons(true, cons(sym("case"), cons(s1, c1))));
      }
    } else if (al_eq(hd, sym("match"))) {
      if ((xanProperListLen(expr) < 2n)) {
        return cons(null, "Module error: malformed match");
      } else {
        return xanLetOk((s1(xanModRwExpr(head(tail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)))(c1(xanModRwMatchClauses(tail(tail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, null))), cons(true, cons(sym("match"), cons(s1, c1))));
      }
    } else if ((al_eq(hd, sym("pack-dyn")) && (!bnd.has(hd)) && (xanProperListLen(expr) === 3n))) {
      return xanLetOk((sp(xanModRwType(head(tail(expr)), curMod, ltyps, impenv, mods, tparams)))(v1(xanModRwExpr(nth(2n, expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd))), cons(true, [sym("pack-dyn"), sp, v1]));
    } else {
      const hs = stringDowncase(al_str(hd));
      const shadowRes = (
        al_truthy(xanReservedOpP(hd))
          ? (
            (al_bool((!(curMod === null))) && al_bool(ldefs.has(hs))) ||
            al_bool((al_at(impenv, 0n)).has(hs))
          )
          : null
      );
      if (al_truthy(shadowRes)) {
        return cons(null, ("Module error: cannot shadow builtin/special op '" + hs + "'"));
      } else {
        return xanLetOk((h1(
          (
            al_truthy(xanReservedOpP(hd))
              ? cons(true, hd)
              : xanModRewriteSym(hd, curMod, ldefs, ((curMod === null) ? new Map() : ltyps), impenv, mods, bnd)
          )
        ))(a1(xanModRwExprList(tail(expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, null))), cons(true, cons(h1, a1)));
      }
    }
  }
}

/** Insert a list of bound local variable symbols into a lexical binder set. */
export function xanModBindSyms(syms: unknown, bnd: unknown): unknown {
  if ((syms === null)) {
    return bnd;
  } else {
    return xanModBindSyms(tail(syms), mapPut(bnd, head(syms), true));
  }
}

/** Rewrite function parameter types and inline refinement predicates in module scope, preserving trailing &rest syntax. */
export function xanModRwParams(ps: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, cons(reverse(acc), bnd));
  } else if ((!pairp(ps))) {
    return cons(null, "Module error: malformed parameter list");
  } else {
    const p = head(ps);
    if (al_truthy(xanRestKwP(p))) {
      if (((tail(ps) === null) || (!pairp(tail(ps))) || (!(tail(tail(ps)) === null)))) {
        return cons(null, "Module error: malformed &rest parameter");
      } else {
        const rp = head(tail(ps));
        if ((al_truthy(xanNameSymP(rp)) && (!al_truthy(xanRestKwP(rp))))) {
          return cons(true, cons(reverse(cons(rp, cons(p, acc))), mapPut(bnd, rp, true)));
        } else if ((pairp(rp) &&
          (xanProperListLen(rp) === 2n) &&
          symbolp(head(rp)) &&
          (!(head(rp) === null)) &&
          (!(al_eq(head(rp), true))) &&
          (!al_truthy(xanRestKwP(head(rp)))))) {
          return xanLetOk((tr(xanModRwType(head(tail(rp)), curMod, ltyps, impenv, mods, tparams)))(), cons(true, cons(reverse(cons([head(rp), tr], cons(p, acc))), mapPut(bnd, head(rp), true))));
        } else if ((pairp(rp) &&
          (xanProperListLen(rp) === 3n) &&
          symbolp(head(rp)) &&
          (!(head(rp) === null)) &&
          (!(al_eq(head(rp), true))) &&
          (!al_truthy(xanRestKwP(head(rp)))))) {
          return xanLetOk((tr(xanModRwType(head(tail(rp)), curMod, ltyps, impenv, mods, tparams)))(), (() => {
            const nbnd = mapPut(bnd, head(rp), true);
            return xanLetOk((pr(xanModRwExpr(nth(2n, rp), curMod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(), cons(true, cons(reverse(cons([head(rp), tr, pr], cons(p, acc))), nbnd)));
          })());
        } else {
          return cons(null, "Module error: malformed &rest parameter");
        }
      }
    } else if (symbolp(p)) {
      return xanModRwParams(tail(ps), curMod, ldefs, ltyps, impenv, mods, tparams, mapPut(bnd, p, true), cons(p, acc));
    } else if ((pairp(p) && (xanProperListLen(p) === 2n) && symbolp(head(p)))) {
      return xanLetOk((tr(xanModRwType(head(tail(p)), curMod, ltyps, impenv, mods, tparams)))(), xanModRwParams(tail(ps), curMod, ldefs, ltyps, impenv, mods, tparams, mapPut(bnd, head(p), true), cons([head(p), tr], acc)));
    } else if ((pairp(p) && (xanProperListLen(p) === 3n) && symbolp(head(p)))) {
      return xanLetOk((tr(xanModRwType(head(tail(p)), curMod, ltyps, impenv, mods, tparams)))(), (() => {
        const nbnd = mapPut(bnd, head(p), true);
        return xanLetOk((pr(xanModRwExpr(nth(2n, p), curMod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(), xanModRwParams(tail(ps), curMod, ldefs, ltyps, impenv, mods, tparams, nbnd, cons([head(p), tr, pr], acc)));
      })());
    } else {
      return cons(null, "Module error: malformed parameter");
    }
  }
}

/** Rewrite field type expressions in a struct declaration during module flattening. */
export function xanModRwStructFields(fs: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(fs);
    if ((pairp(f) && (xanProperListLen(f) === 2n) && symbolp(head(f)))) {
      return xanLetOk((tr(xanModRwType(head(tail(f)), curMod, ltyps, impenv, mods, tparams)))(), xanModRwStructFields(tail(fs), curMod, ltyps, impenv, mods, tparams, cons([head(f), tr], acc)));
    } else {
      return xanModRwStructFields(tail(fs), curMod, ltyps, impenv, mods, tparams, cons(f, acc));
    }
  }
}

/** Qualify ADT variant names and rewrite variant field types during module flattening. */
export function xanModRwDataVars(vs: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return cons(true, reverse(acc));
  } else {
    const v = head(vs);
    if (symbolp(v)) {
      const nv = ((curMod === null) ? v : xanModQualSym(curMod, stringDowncase(al_str(v))));
      return xanModRwDataVars(tail(vs), curMod, ltyps, impenv, mods, tparams, cons(nv, acc));
    } else if ((pairp(v) && al_truthy(xanProperListP(v)) && symbolp(head(v)))) {
      const nv = ((curMod === null) ? head(v) : xanModQualSym(curMod, stringDowncase(al_str(head(v)))));
      return xanLetOk((fr(xanModRwStructFields(tail(v), curMod, ltyps, impenv, mods, tparams, null)))(), xanModRwDataVars(tail(vs), curMod, ltyps, impenv, mods, tparams, cons(cons(nv, fr), acc)));
    } else {
      return cons(null, "Module error: malformed data variant");
    }
  }
}

/** Check whether a symbol is a type name or type constructor to disambiguate return refinements from parameterized types. */
export function xanModIsTypeHeadP(sym_2: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const s = stringDowncase(al_str(sym_2));
    return al_or(
      xanKnownPrimTypeP(sym_2),
      () => (
        al_equal(s, "fn")
          ? true
          : (
            al_equal(s, "function")
              ? true
              : (
                al_equal(s, "values")
                  ? true
                  : (
                    al_equal(s, "struct")
                      ? true
                      : (
                        al_equal(s, "?")
                          ? true
                          : (
                            al_equal(s, "tuple")
                              ? true
                              : (
                                al_equal(s, "future")
                                  ? true
                                  : (
                                    ltyps.has(s)
                                      ? true
                                      : al_or(
                                        (
                                          (al_at(impenv, 4n)).has(s)
                                            ? (() => {
                                              const orig = ((al_at(impenv, 4n)).get(s) ?? null);
                                              return (pairp(orig) && al_bool((al_at((mods.get(head(orig)) ?? null), 2n)).has(tail(orig))));
                                            })()
                                            : null
                                        ),
                                        () => (() => {
                                          const sl = xanLastSlashLoop(s, 0n, -1n);
                                          if ((sl >= 0n)) {
                                            const pfx = al_sub(s, 0n, sl);
                                            const nm = al_sub(s, al_wrap((sl + 1n)), al_len(s));
                                            const amap = al_at(impenv, 2n);
                                            const iset = al_at(impenv, 3n);
                                            const tgt = (amap.has(pfx) ? (amap.get(pfx) ?? null) : (iset.has(pfx) ? pfx : null));
                                            return (al_bool((!(tgt === null))) && al_bool((al_at((mods.get(tgt) ?? null), 2n)).has(nm)));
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
    );
  }
}

/**
 * Explicit-stack walk checking whether an expression contains an unquoted value reference to 'result',
 * skipping declared type heads like (Result i64 str) so ADT/type names named Result are not confused with 'result'.
 */
export function xanRetMentionsResultLoop(stk: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      if (al_equal(stringDowncase(al_str(e)), "result")) {
        return true;
      } else {
        return xanRetMentionsResultLoop(rem, curMod, ltyps, impenv, mods);
      }
    } else if (pairp(e)) {
      const hd = head(e);
      if ((symbolp(hd) &&
        (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))))) {
        return xanRetMentionsResultLoop(rem, curMod, ltyps, impenv, mods);
      } else if ((symbolp(hd) && al_truthy(xanModIsTypeHeadP(hd, curMod, ltyps, impenv, mods)))) {
        return xanRetMentionsResultLoop(cons(tail(e), rem), curMod, ltyps, impenv, mods);
      } else {
        return xanRetMentionsResultLoop(cons(hd, cons(tail(e), rem)), curMod, ltyps, impenv, mods);
      }
    } else {
      return xanRetMentionsResultLoop(rem, curMod, ltyps, impenv, mods);
    }
  }
}

/** Detect whether a return-annotation subform mentions 'result' as a value, distinguishing refinements from type args. */
export function xanRetMentionsResultP(expr: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  return xanRetMentionsResultLoop([expr], curMod, ltyps, impenv, mods);
}

/** Check whether every member of an (or ...) subform looks like a type expression rather than a boolean predicate in module scope. */
export function xanModOrMembersTypeP(xs: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    const m = head(xs);
    return (
      al_truthy(((m === null) ? true : (symbolp(m) ? (tparams.has(m) ? true : xanModIsTypeHeadP(m, curMod, ltyps, impenv, mods)) : ((pairp(m) && al_truthy(xanProperListP(m)) && symbolp(head(m))) ? (
        al_equal(stringDowncase(al_str(head(m))), "or")
          ? xanModOrTypeP(m, curMod, ltyps, impenv, mods, tparams)
          : xanModIsTypeHeadP(head(m), curMod, ltyps, impenv, mods)
      ) : null))))
        ? xanModOrMembersTypeP(tail(xs), curMod, ltyps, impenv, mods, tparams)
        : null
    );
  } else {
    return null;
  }
}

/** Return true if expr is a type-shaped (or T1 T2 ...) union rather than a boolean predicate expression. */
export function xanModOrTypeP(expr: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown): unknown {
  return (
    pairp(expr)
      ? (
        al_truthy(xanProperListP(expr))
          ? (
            (xanProperListLen(expr) >= 3n)
              ? (
                symbolp(head(expr))
                  ? (
                    al_equal(stringDowncase(al_str(head(expr))), "or")
                      ? xanModOrMembersTypeP(tail(expr), curMod, ltyps, impenv, mods, tparams)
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

/** Rewrite a return type or inline refined return spec (with 'result bound) during module flattening. */
export function xanModRwRetSpec(spec: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown): unknown {
  if ((pairp(spec) &&
    (xanProperListLen(spec) === 2n) &&
    pairp(head(tail(spec))) &&
    (!(symbolp(head(spec)) &&
      al_truthy((() => {
        const s0 = stringDowncase(al_str(head(spec)));
        return (
          al_equal(s0, "?") ||
          (
            al_equal(s0, "or") ||
            (
              al_equal(s0, "tuple") ||
              (al_equal(s0, "values") || (al_equal(s0, "fn") || al_equal(s0, "struct")))
            )
          )
        );
      })()))) &&
    (!(symbolp(head(spec)) &&
      al_truthy((() => {
        const s0 = stringDowncase(al_str(head(spec)));
        return (
          al_equal(s0, "list")
            ? true
            : (
              al_equal(s0, "vec")
                ? true
                : (
                  al_equal(s0, "pvec")
                    ? true
                    : (
                      al_equal(s0, "!vec")
                        ? true
                        : (
                          al_equal(s0, "future")
                            ? true
                            : (
                              al_equal(s0, "pid")
                                ? true
                                : (
                                  (!al_truthy(xanKnownPrimTypeP(head(spec))))
                                    ? xanModIsTypeHeadP(head(spec), curMod, ltyps, impenv, mods)
                                    : null
                                )
                            )
                        )
                    )
                )
            )
        );
      })()) &&
      al_truthy(xanModOrTypeP(head(tail(spec)), curMod, ltyps, impenv, mods, tparams)) &&
      (!(al_truthy(xanRetMentionsResultP(head(tail(spec)), curMod, ltyps, impenv, mods)))))) &&
    (al_truthy(xanRetMentionsResultP(head(tail(spec)), curMod, ltyps, impenv, mods)) ||
      (!(al_truthy(xanModIsTypeHeadP(head(head(tail(spec))), curMod, ltyps, impenv, mods))))))) {
    return xanLetOk((tr(xanModRwType(head(spec), curMod, ltyps, impenv, mods, tparams)))(er(xanModRwExpr(head(tail(spec)), curMod, ldefs, ltyps, impenv, mods, tparams, mapPut(bnd, sym("result"), true)))), cons(true, [tr, er]));
  } else {
    return xanModRwType(spec, curMod, ltyps, impenv, mods, tparams);
  }
}

/** Rewrite leading requires/ensures/decreases contract clauses and body expressions in module scope. */
export function xanModRwClausesAndBody(rest: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tparams: unknown, bnd: unknown, acc: unknown): unknown {
  if ((rest === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(rest);
    if ((pairp(f) &&
      al_truthy(xanProperListP(f)) &&
      symbolp(head(f)) &&
      (al_eq(head(f), sym("requires")) ||
        al_eq(head(f), sym("ensures")) ||
        al_eq(head(f), sym("decreases"))))) {
      const ebnd = (al_eq(head(f), sym("ensures")) ? mapPut(bnd, sym("result"), true) : bnd);
      return xanLetOk((er(xanModRwExprList(tail(f), curMod, ldefs, ltyps, impenv, mods, tparams, ebnd, null)))(), xanModRwClausesAndBody(tail(rest), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cons(head(f), er), acc)));
    } else {
      return xanLetOk((br(xanModRwExprList(rest, curMod, ldefs, ltyps, impenv, mods, tparams, bnd, null)))(), cons(true, xanRevAppend(acc, br)));
    }
  }
}

/** Base name of a possibly `mod/name` qualified source reference: everything after the last `/`. */
export function xanModBaseName(s: unknown): unknown {
  const sl = xanLastSlashLoop(s, 0n, -1n);
  if ((sl < 0n)) {
    return s;
  } else {
    return al_sub(s, al_wrap((sl + 1n)), al_len(s));
  }
}

/**
 * Module prefix a resolved trait name carries, found by stripping the trait's own base name off the
 * flattened symbol. An impl's methods take that same prefix, so an impl written in one module still defines
 * the methods of the trait another module declares, exactly as the shared naming contract requires.
 */
export function xanModTraitPrefix(resolved: unknown, raw: unknown): unknown {
  const r = stringDowncase(al_str(resolved));
  const b = xanModBaseName(stringDowncase(al_str(raw)));
  const n = al_len(r);
  const m = al_len(b);
  if (((n > m) && al_equal(al_sub(r, al_wrap((n - m)), n), b))) {
    return al_sub(r, 0n, al_wrap((n - m)));
  } else {
    return "";
  }
}

/**
 * Qualify one list of trait names (a `:super` list or a header bound) through the module's local and
 * imported scopes, so a bound written inside a module names that module's own flattened trait.
 */
export function xanModRwTraitNames(ts: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk((r(xanModRewriteSym(head(ts), curMod, new Map(), ltyps, impenv, mods, new Map())))(), xanModRwTraitNames(tail(ts), curMod, ltyps, impenv, mods, cons(r, acc)));
  }
}

/** Qualify the trait names a constrained generic header binds, leaving plain type and effect parameters alone. */
export function xanModRwHdrParams(ps: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, reverse(acc));
  } else {
    const p = head(ps);
    if ((!(pairp(p) && al_truthy(xanProperListP(p)) && (xanProperListLen(p) >= 2n) && symbolp(head(p))))) {
      return xanModRwHdrParams(tail(ps), curMod, ltyps, impenv, mods, cons(p, acc));
    } else {
      return xanLetOk((trs(xanModRwTraitNames(tail(p), curMod, ltyps, impenv, mods, null)))(), xanModRwHdrParams(tail(ps), curMod, ltyps, impenv, mods, cons(cons(head(p), trs), acc)));
    }
  }
}

/**
 * Qualify the supertrait list of a `:super` option, accepting both the single `(Eq a)` and the
 * `((Eq a) (Show a))` spellings so a supertrait declared in another module resolves through its import.
 */
export function xanModRwSupers(sv: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  if ((!(pairp(sv) && al_truthy(xanProperListP(sv))))) {
    return cons(null, "Module error: malformed :super list in trait");
  } else if (symbolp(head(sv))) {
    return xanLetOk((hr(xanModRewriteSym(head(sv), curMod, new Map(), ltyps, impenv, mods, new Map())))(), cons(true, cons(hr, tail(sv))));
  } else {
    return xanModRwSupersList(sv, curMod, ltyps, impenv, mods, null);
  }
}

/** Qualify each `(Trait tyvar)` entry of a multi-supertrait `:super` list. */
export function xanModRwSupersList(svs: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, acc: unknown): unknown {
  if ((svs === null)) {
    return cons(true, reverse(acc));
  } else {
    const e = head(svs);
    if ((!(pairp(e) && al_truthy(xanProperListP(e)) && symbolp(head(e))))) {
      return cons(null, "Module error: malformed :super entry in trait");
    } else {
      return xanLetOk((hr(xanModRewriteSym(head(e), curMod, new Map(), ltyps, impenv, mods, new Map())))(), xanModRwSupersList(tail(svs), curMod, ltyps, impenv, mods, cons(cons(hr, tail(e)), acc)));
    }
  }
}

/**
 * Flatten one bodyless trait method spec `(m ((x a) ...) -> R contract...)`: qualify the method name and the
 * types it mentions, keeping the trait's own type variables unqualified, and rewrite its contract clauses.
 */
export function xanModRwMethodSpec(m: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tps: unknown): unknown {
  if ((!((xanProperListLen(m) >= 4n) &&
    symbolp(head(m)) &&
    al_truthy(xanProperListP(head(tail(m)))) &&
    al_truthy(xanArrowSymP(nth(2n, m)))))) {
    return cons(null, "Module error: malformed trait method spec");
  } else {
    return xanLetOk((nm(xanModRewriteSym(head(m), curMod, ldefs, new Map(), impenv, mods, new Map())))(pr(xanModRwParams(head(tail(m)), curMod, ldefs, ltyps, impenv, mods, tps, new Map(), null))), (() => {
      const bnd = tail(pr);
      const tail0 = tail(tail(tail(tail(m))));
      const hasCap = (pairp(tail0) ? xanCapFormP(head(tail0)) : null);
      const tail1 = (al_truthy(hasCap) ? tail(tail0) : tail0);
      return xanLetOk((rr(xanModRwRetSpec(nth(3n, m), curMod, ldefs, ltyps, impenv, mods, tps, bnd)))(cr(xanModRwClausesAndBody(tail1, curMod, ldefs, ltyps, impenv, mods, tps, bnd, null))), (() => {
        const tail2 = (al_truthy(hasCap) ? cons(head(tail0), cr) : cr);
        return cons(true, cons(nm, cons(head(pr), cons(sym("->"), cons(rr, tail2)))));
      })());
    })());
  }
}

/**
 * Flatten one trait member carrying a body: a Wave-T11 default method `(def m ((x a) ...) -> R body...)`.
 * It is rewritten like an ordinary def except that the trait's type variables stay unqualified.
 */
export function xanModRwTraitDef(d: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tps: unknown, nmfx: unknown): unknown {
  if ((!((xanProperListLen(d) >= 4n) && symbolp(head(tail(d))) && al_truthy(xanProperListP(nth(2n, d)))))) {
    return cons(null, "Module error: malformed default trait method");
  } else {
    return xanLetOk((nm(
      (al_truthy(xanHasSlashP(al_str(head(tail(d))))) ? cons(
        null,
        ("Module error: an impl or trait method name may not be qualified: " + al_str(head(tail(d))))
      ) : ((!(nmfx === null)) ? cons(true, stringToSymbol((nmfx + stringDowncase(al_str(head(tail(d))))))) : xanModRewriteSym(head(tail(d)), curMod, ldefs, new Map(), impenv, mods, new Map())))
    ))(pr(xanModRwParams(nth(2n, d), curMod, ldefs, ltyps, impenv, mods, tps, new Map(), null))), (() => {
      const bnd = tail(pr);
      const rest0 = tail(tail(tail(d)));
      const hasRet = (pairp(rest0) ? (al_truthy(xanArrowSymP(head(rest0))) ? pairp(tail(rest0)) : null) : null);
      const rest1 = (al_truthy(hasRet) ? tail(tail(rest0)) : rest0);
      const hasCap = (pairp(rest1) ? (al_truthy(xanCapFormP(head(rest1))) ? pairp(tail(rest1)) : null) : null);
      const rest2 = (al_truthy(hasCap) ? tail(rest1) : rest1);
      return xanLetOk((rr(
        (
          al_truthy(hasRet)
            ? xanModRwRetSpec(head(tail(rest0)), curMod, ldefs, ltyps, impenv, mods, tps, bnd)
            : cons(true, null)
        )
      ))(br(xanModRwClausesAndBody(rest2, curMod, ldefs, ltyps, impenv, mods, tps, bnd, null))), (() => {
        const br2 = (al_truthy(hasCap) ? cons(head(rest1), br) : br);
        return cons(
          true,
          cons(head(d), cons(nm, cons(head(pr), (al_truthy(hasRet) ? cons(sym("->"), cons(rr, br2)) : br2))))
        );
      })());
    })());
  }
}

/**
 * Flatten every member of a trait declaration in order: `:super` options, bodyless method specs and
 * Wave-T11 default methods. An unreadable member fails the module closed rather than passing through.
 */
export function xanModRwTraitItems(items: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tps: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(true, reverse(acc));
  } else if ((symbolp(head(items)) &&
    al_equal(stringDowncase(al_str(head(items))), ":super") &&
    pairp(tail(items)))) {
    return xanLetOk((sr(xanModRwSupers(head(tail(items)), curMod, ltyps, impenv, mods)))(), xanModRwTraitItems(tail(tail(items)), curMod, ldefs, ltyps, impenv, mods, tps, cons(sr, cons(head(items), acc))));
  } else if ((!(pairp(head(items)) && al_truthy(xanProperListP(head(items))) && symbolp(head(head(items)))))) {
    return cons(null, "Module error: malformed trait member");
  } else if (al_truthy(xanModAssocEntryP(head(items)))) {
    return xanLetOk((ar(xanModRwAssocDecl(head(items), curMod, ltyps, impenv, mods)))(), xanModRwTraitItems(tail(items), curMod, ldefs, ltyps, impenv, mods, tps, cons(ar, acc)));
  } else if (al_truthy(xanDefHeadP(head(head(items))))) {
    return xanLetOk((dr(xanModRwTraitDef(head(items), curMod, ldefs, ltyps, impenv, mods, tps, null)))(), xanModRwTraitItems(tail(items), curMod, ldefs, ltyps, impenv, mods, tps, cons(dr, acc)));
  } else {
    return xanLetOk((sr(xanModRwMethodSpec(head(items), curMod, ldefs, ltyps, impenv, mods, tps)))(), xanModRwTraitItems(tail(items), curMod, ldefs, ltyps, impenv, mods, tps, cons(sr, acc)));
  }
}

/**
 * Flatten a trait's `(:type Name Bound ...)` declaration: the name becomes the module member `m__name` (the
 * spelling every reference in the module's type scope resolves to) and each bound resolves as a trait name.
 */
export function xanModRwAssocDecl(e: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  return xanLetOk((an(xanModAssocName(e, ((curMod === null) ? "<top>" : curMod))))(bs(xanModRwTraitNames(tail(tail(e)), curMod, ltyps, impenv, mods, null))), cons(true, cons(head(e), cons(((curMod === null) ? head(tail(e)) : xanModQualSym(curMod, an)), bs))));
}

/**
 * Flatten an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports to
 * the trait's own `m__name` member (an unresolvable name stays bare, so the trait pass refuses it) and `T` is
 * rewritten as a type with the impl's own type parameters kept.
 */
export function xanModRwAssocBind(e: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tps: unknown): unknown {
  if ((!(al_truthy(xanProperListP(e)) &&
    (xanProperListLen(e) === 3n) &&
    symbolp(head(tail(e))) &&
    (!(head(tail(e)) === null))))) {
    return cons(null, "Module error: malformed associated type binding, expected (:type Name T)");
  } else {
    return xanLetOk((nr(xanModRewriteSym(head(tail(e)), curMod, new Map(), ltyps, impenv, mods, tps)))(tr(xanModRwType(nth(2n, e), curMod, ltyps, impenv, mods, tps))), cons(true, [head(e), nr, tr]));
  }
}

/**
 * Flatten a module-scoped `(trait (Name tv ...) ...)` into a qualified top-level trait, so a trait declared in
 * module m becomes m's own trait with m's own method and associated type names and no two modules collide.
 * A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
 */
export function xanModRwTrait(f: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  if ((!(pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) >= 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    al_truthy(xanModTyvarListP(tail(hdr)))))) {
    return cons(null, "Module error: malformed trait header, expected (trait (Name a ...) method ...)");
  } else {
    const tn = head(hdr);
    const tvs = tail(hdr);
    const ntn = ((curMod === null) ? tn : xanModQualSym(curMod, stringDowncase(al_str(tn))));
    const tps = xanModBindSyms(tvs, new Map());
    return xanLetOk((mr(xanModRwTraitItems(tail(tail(f)), curMod, ldefs, ltyps, impenv, mods, tps, null)))(), cons(true, [cons(sym("trait"), cons(cons(ntn, tvs), mr))]));
  }
}

/**
 * Flatten every member of an impl block, qualifying each method name through the same scope the trait's own
 * declaration used, so an impl's lowered method is the one its trait declares; a Wave-T15 `(:type Name T)`
 * binding resolves its name in the type scope instead.
 */
export function xanModRwImplDefs(ds: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tps: unknown, nmfx: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk((dr(
      (
        al_truthy(xanModAssocEntryP(head(ds)))
          ? xanModRwAssocBind(head(ds), curMod, ltyps, impenv, mods, tps)
          : xanModRwTraitDef(head(ds), curMod, ldefs, ltyps, impenv, mods, tps, nmfx)
      )
    ))(), xanModRwImplDefs(tail(ds), curMod, ldefs, ltyps, impenv, mods, tps, nmfx, cons(dr, acc)));
  }
}

/**
 * Flatten a module-scoped `(impl (Trait T ...) def ...)`, including the parameterized
 * `(impl ((a Ord)) (Ord (list a)) def ...)` and bare `(impl (a b) (C a (list b)) ...)` shapes, into a qualified
 * top-level impl block. The parameterized shape is told apart by the trait pass's own rule (`xan-t15-pimpl-p`),
 * so flattening and trait lowering never disagree about a form, and an N-ary header rewrites every type.
 */
export function xanModRwImpl(f: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  const parm = xanT15PimplP(f);
  const a1 = (pairp(tail(f)) ? head(tail(f)) : null);
  const hdr = (al_truthy(parm) ? nth(2n, f) : a1);
  const consPs = (al_truthy(parm) ? a1 : null);
  const ds = (al_truthy(parm) ? tail(tail(tail(f))) : (pairp(tail(f)) ? tail(tail(f)) : null));
  if ((!(pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) >= 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    al_truthy(xanProperListP(ds)) &&
    ((!al_truthy(parm)) || al_truthy(xanProperListP(consPs)))))) {
    return cons(null, "Module error: malformed impl header, expected (impl (Trait Type ...) def ...)");
  } else {
    const sw = xanModWhereSplit(consPs, null);
    const prePs = head(sw);
    const wtail = tail(sw);
    const tps = xanModBindSyms(xanModImplTyvars(prePs, null), new Map());
    return xanLetOk((trn(xanModRewriteSym(head(hdr), curMod, new Map(), ltyps, impenv, mods, new Map())))(
      cps0(xanModRwHdrParams(prePs, curMod, ltyps, impenv, mods, null)),
      wcs(
        (
          (wtail === null)
            ? cons(true, null)
            : xanModRwWhereCons(tail(wtail), curMod, ltyps, impenv, mods, tps, null)
        )
      ),
      tyr(xanModRwTypeList(tail(hdr), curMod, ltyps, impenv, mods, tps, null)),
      dr(xanModRwImplDefs(ds, curMod, ldefs, ltyps, impenv, mods, tps, xanModTraitPrefix(trn, head(hdr)), null))
    ), (() => {
      const cps = ((wtail === null) ? cps0 : xanAppendFast(cps0, cons(head(wtail), wcs)));
      return cons(
        true,
        [
          cons(
            sym("impl"),
            (al_truthy(parm) ? cons(cps, cons(cons(trn, tyr), dr)) : cons(cons(trn, tyr), dr))
          )
        ]
      );
    })());
  }
}

/** Type variables a parameterized impl's constraint list binds, which its implemented type may mention. */
export function xanModImplTyvars(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const tv = xanHdrParamTv(head(ps));
    return xanModImplTyvars(tail(ps), ((tv === null) ? acc : cons(tv, acc)));
  }
}

/** Qualify a type/struct/data header name into the current module, keeping its type parameters. */
// local
function xanModQualTypeHdr(tn: unknown, tps: unknown, curMod: unknown): unknown {
  const ntn = ((curMod === null) ? tn : xanModQualSym(curMod, stringDowncase(al_str(tn))));
  if ((tps === null)) {
    return ntn;
  } else {
    return cons(ntn, tps);
  }
}

/**
 * Qualify the constraints of a Wave-T15 `:where` tail in module scope, exactly as the compiler's module pass
 * does: each trait name resolves through the module's own declarations and imports, and every type argument
 * and both sides of an `(= (m/Elem c) T)` equality are rewritten as types with the header's parameters `tps` kept.
 */
export function xanModRwWhereCons(cs: unknown, curMod: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tps: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(cs))) {
    return cons(null, "Module error: malformed :where constraint list");
  } else {
    const c = head(cs);
    if ((pairp(c) && al_truthy(xanProperListP(c)) && al_eq(head(c), sym("=")))) {
      return xanLetOk((r(xanModRwTypeList(tail(c), curMod, ltyps, impenv, mods, tps, null)))(), xanModRwWhereCons(tail(cs), curMod, ltyps, impenv, mods, tps, cons(cons(head(c), r), acc)));
    } else if ((pairp(c) && al_truthy(xanProperListP(c)) && symbolp(head(c)) && (!(head(c) === null)))) {
      return xanLetOk((tn(xanModRewriteSym(head(c), curMod, new Map(), ltyps, impenv, mods, new Map())))(r(xanModRwTypeList(tail(c), curMod, ltyps, impenv, mods, tps, null))), xanModRwWhereCons(tail(cs), curMod, ltyps, impenv, mods, tps, cons(cons(tn, r), acc)));
    } else {
      return xanModRwWhereCons(tail(cs), curMod, ltyps, impenv, mods, tps, cons(c, acc));
    }
  }
}

/**
 * Flatten one def/defun/def-/defun-local form into qualified top-level form: its name, its generic header (the
 * Wave-T9C constraint entries and a Wave-T15 `:where` tail alike), its parameters, return spec and body.
 */
export function xanModRwDefForm(f: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  const hd = head(f);
  const hw = (pairp(tail(f)) ? xanModParseWhereHdr(head(tail(f))) : cons(null, null));
  const hdr = head(hw);
  const wtail = tail(hw);
  if (((xanProperListLen(f) < 4n) || (hdr === null) || (!(al_truthy(xanProperListP(nth(2n, f))))))) {
    return cons(null, "Module error: malformed def/defun form");
  } else {
    const nm = head(hdr);
    const rawPs = tail(hdr);
    const nnm = ((curMod === null) ? nm : xanModQualSym(curMod, stringDowncase(al_str(nm))));
    const ps = nth(2n, f);
    return xanLetOk((sp(xanSplitDefParams(rawPs, ("def " + al_str(nm)))))(rps(xanModRwHdrParams(rawPs, curMod, ltyps, impenv, mods, null))), (() => {
      const tpSet = xanModBindSyms(head(sp), new Map());
      return xanLetOk((wr(xanModRwWhereCons(tail(wtail), curMod, ltyps, impenv, mods, tpSet, null)))(), (() => {
        const nhdr = ((!(wtail === null)) ? cons(nnm, xanAppendFast(rps, cons(head(wtail), wr))) : ((rawPs === null) ? nnm : cons(nnm, rps)));
        return xanLetOk((pr(xanModRwParams(ps, curMod, ldefs, ltyps, impenv, mods, tpSet, new Map(), null)))(), xanModRwDefTail(f, hd, nhdr, head(pr), tail(pr), curMod, ldefs, ltyps, impenv, mods, tpSet));
      })());
    })());
  }
}

/** Rewrite the `-> R [cap] contracts... body...` tail of a def being flattened and assemble the qualified form. */
export function xanModRwDefTail(f: unknown, hd: unknown, nhdr: unknown, ps1: unknown, bnd: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, tpSet: unknown): unknown {
  const rest0 = tail(tail(tail(f)));
  const hasRet = (pairp(rest0) ? (al_truthy(xanArrowSymP(head(rest0))) ? pairp(tail(rest0)) : null) : null);
  return xanLetOk((rr(
    (
      al_truthy(hasRet)
        ? xanModRwRetSpec(head(tail(rest0)), curMod, ldefs, ltyps, impenv, mods, tpSet, bnd)
        : cons(true, null)
    )
  ))(), (() => {
    const rest1 = (al_truthy(hasRet) ? tail(tail(rest0)) : rest0);
    const hasCap = (pairp(rest1) ? (al_truthy(xanCapFormP(head(rest1))) ? pairp(tail(rest1)) : null) : null);
    const capTok = (al_truthy(hasCap) ? head(rest1) : null);
    const rest2 = (al_truthy(hasCap) ? tail(rest1) : rest1);
    return xanLetOk((br(xanModRwClausesAndBody(rest2, curMod, ldefs, ltyps, impenv, mods, tpSet, bnd, null)))(), (() => {
      const tail1 = (al_truthy(hasCap) ? cons(capTok, br) : br);
      const tail2 = (al_truthy(hasRet) ? cons(sym("->"), cons(rr, tail1)) : tail1);
      return cons(true, [cons(hd, cons(nhdr, cons(ps1, tail2)))]);
    })());
  })());
}

/** Flatten one top-level or module-body declaration (def, struct, data, law) into qualified top-level form. */
export function xanModRwForm(f: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown): unknown {
  if (((!pairp(f)) || (!al_truthy(xanProperListP(f))) || (!symbolp(head(f))))) {
    return cons(true, [f]);
  } else {
    const hd = head(f);
    if ((al_eq(hd, sym("import")) || al_eq(hd, sym("export")))) {
      return cons(true, null);
    } else if (al_eq(hd, sym("trait"))) {
      return xanModRwTrait(f, curMod, ldefs, ltyps, impenv, mods);
    } else if (al_eq(hd, sym("impl"))) {
      return xanModRwImpl(f, curMod, ldefs, ltyps, impenv, mods);
    } else if (al_truthy(xanDefHeadP(hd))) {
      return xanModRwDefForm(f, curMod, ldefs, ltyps, impenv, mods);
    } else if (al_eq(hd, sym("type"))) {
      const hdr = ((xanProperListLen(f) === 3n) ? xanParseTypeHeader(head(tail(f))) : null);
      if ((hdr === null)) {
        return cons(null, "Module error: malformed type alias");
      } else {
        const tn = head(hdr);
        const tps = tail(hdr);
        const nhdr = xanModQualTypeHdr(tn, tps, curMod);
        const tpSet = xanModBindSyms(tps, new Map());
        return xanLetOk((_tchk(xanValidateTparams(tps, ("type " + al_str(tn)))))(tr(xanModRwType(nth(2n, f), curMod, ltyps, impenv, mods, tpSet))), cons(true, [[sym("type"), nhdr, tr]]));
      }
    } else if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
      const hdr = (pairp(tail(f)) ? xanParseTypeHeader(head(tail(f))) : null);
      if ((hdr === null)) {
        return cons(null, "Module error: malformed struct");
      } else {
        const tn = head(hdr);
        const tps = tail(hdr);
        const nhdr = xanModQualTypeHdr(tn, tps, curMod);
        const tpSet = xanModBindSyms(tps, new Map());
        return xanLetOk((_tchk(xanValidateTparams(tps, ("struct " + al_str(tn)))))(fr(xanModRwStructFields(tail(tail(f)), curMod, ltyps, impenv, mods, tpSet, null))), cons(true, [cons(hd, cons(nhdr, fr))]));
      }
    } else if (al_eq(hd, sym("data"))) {
      const hdr = (pairp(tail(f)) ? xanParseTypeHeader(head(tail(f))) : null);
      if ((hdr === null)) {
        return cons(null, "Module error: malformed data");
      } else {
        const tn = head(hdr);
        const tps = tail(hdr);
        const nhdr = xanModQualTypeHdr(tn, tps, curMod);
        const tpSet = xanModBindSyms(tps, new Map());
        return xanLetOk((_tchk(xanValidateTparams(tps, ("data " + al_str(tn)))))(vr(xanModRwDataVars(tail(tail(f)), curMod, ltyps, impenv, mods, tpSet, null))), cons(true, [cons(sym("data"), cons(nhdr, vr))]));
      }
    } else if ((al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem")))) {
      if ((!al_truthy(xanLawFormValidP(f)))) {
        return cons(null, "Module error: malformed law form");
      } else {
        const lnm = head(tail(f));
        const nlnm = ((curMod === null) ? lnm : xanModQualSym(curMod, stringDowncase(al_str(lnm))));
        const lvars = nth(2n, f);
        return xanLetOk((_vchk(xanCheckUniqueSyms(lvars, new Map(), ("law " + al_str(nlnm)))))(), (() => {
          const lbnd = xanModBindSyms(lvars, new Map());
          return xanLetOk((lr(xanModRwExpr(nth(3n, f), curMod, ldefs, ltyps, impenv, mods, new Map(), lbnd)))(rr(xanModRwExpr(nth(4n, f), curMod, ldefs, ltyps, impenv, mods, new Map(), lbnd))), cons(true, [[hd, nlnm, lvars, lr, rr]]));
        })());
      }
    } else {
      return xanLetOk((er(xanModRwExpr(f, curMod, ldefs, ltyps, impenv, mods, new Map(), new Map())))(), cons(true, [er]));
    }
  }
}

/** Flatten a list of module or top-level forms into a single flat form stream. */
export function xanModRwFormList(fs: unknown, curMod: unknown, ldefs: unknown, ltyps: unknown, impenv: unknown, mods: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk((r(xanModRwForm(head(fs), curMod, ldefs, ltyps, impenv, mods)))(), xanModRwFormList(tail(fs), curMod, ldefs, ltyps, impenv, mods, xanRevAppend(r, acc)));
  }
}

/** Collect and scan all module declarations, top-level imports, and top-level forms before flattening. */
export function xanModCollectAll(forms: unknown, mods: unknown, modOrder: unknown, topImps: unknown, topForms: unknown): unknown {
  if ((forms === null)) {
    return cons(true, [mods, reverse(modOrder), reverse(topImps), reverse(topForms)]);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xanProperListP(f)) && al_eq(head(f), sym("module")))) {
      if (((xanProperListLen(f) < 2n) || (!symbolp(head(tail(f)))))) {
        return cons(null, "Module error: malformed module declaration");
      } else {
        const mname = stringDowncase(al_str(head(tail(f))));
        if ((!al_truthy(xanModValidNameP(mname)))) {
          return cons(null, ("Module error: invalid module name '" + mname + "'"));
        } else if (mods.has(mname)) {
          return cons(null, ("Module error: duplicate module '" + mname + "'"));
        } else {
          return xanLetOk((mv(xanModScanBody(tail(tail(f)), mname, null, new Map(), new Map(), new Map(), new Map(), null)))(vr(xanModVerifyExports(al_at(mv, 0n), al_at(mv, 1n), al_at(mv, 2n), mname))), (() => {
            const exps1 = xanModExpandTraitExports(tail(tail(f)), al_at(mv, 0n), xanModListToStrSet(al_at(mv, 0n), new Map()), null);
            const expset = xanModListToStrSet(exps1, new Map());
            const rec = [exps1, al_at(mv, 1n), al_at(mv, 2n), al_at(mv, 3n), al_at(mv, 4n), expset, tail(tail(f))];
            return xanModCollectAll(tail(forms), mapPut(mods, mname, rec), cons(mname, modOrder), topImps, topForms);
          })());
        }
      }
    } else if ((pairp(f) && al_truthy(xanProperListP(f)) && al_eq(head(f), sym("import")))) {
      if (((tail(f) === null) ||
        (!symbolp(head(tail(f)))) ||
        (!al_truthy(xanModValidNameP(stringDowncase(al_str(head(tail(f))))))))) {
        return cons(null, "Module error: invalid top-level import");
      } else {
        return xanModCollectAll(tail(forms), mods, modOrder, cons(f, topImps), topForms);
      }
    } else {
      return xanModCollectAll(tail(forms), mods, modOrder, topImps, cons(f, topForms));
    }
  }
}

/**
 * Member names one trait declaration introduces, in declaration order: its methods and, as in the compiler's
 * module pass, its associated types, so exporting a trait exports `m/Elem` with it.
 */
export function xanModTraitMethodNames(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else if ((symbolp(head(items)) &&
    al_equal(stringDowncase(al_str(head(items))), ":super") &&
    pairp(tail(items)))) {
    return xanModTraitMethodNames(tail(tail(items)), acc);
  } else if ((!(pairp(head(items)) && al_truthy(xanProperListP(head(items))) && symbolp(head(head(items)))))) {
    return reverse(acc);
  } else {
    const it = head(items);
    const msym = (
      (al_truthy(xanDefHeadP(head(it))) || al_truthy(xanModAssocEntryP(it)))
        ? (pairp(tail(it)) ? head(tail(it)) : null)
        : head(it)
    );
    return xanModTraitMethodNames(tail(items), (symbolp(msym) ? cons(stringDowncase(al_str(msym)), acc) : acc));
  }
}

/**
 * Append the method names of every exported trait to a module's export list: exporting a trait exports the
 * methods it declares, so an importer can call them, exactly as the compiler's own trait pass does.
 */
export function xanModExpandTraitExports(body: unknown, exps: unknown, seen: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return xanAppendFast(exps, reverse(acc));
  } else {
    const f = head(body);
    if ((!(pairp(f) &&
      al_truthy(xanProperListP(f)) &&
      symbolp(head(f)) &&
      al_eq(head(f), sym("trait")) &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      symbolp(head(head(tail(f)))) &&
      seen.has(stringDowncase(al_str(head(head(tail(f))))))))) {
      return xanModExpandTraitExports(tail(body), exps, seen, acc);
    } else {
      return xanModExpandTraitExports(tail(body), exps, seen, xanModAddNewExports(xanModTraitMethodNames(tail(tail(f)), null), exps, acc));
    }
  }
}

/** Add the method names a trait contributes, skipping any the module already exports by name. */
export function xanModAddNewExports(ms: unknown, exps: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xanModAddNewExports(tail(ms), exps, (
      (al_truthy(xanTypeMemberP(head(ms), exps)) || al_truthy(xanTypeMemberP(head(ms), acc)))
        ? acc
        : cons(head(ms), acc)
    ));
  }
}

/** Run DFS cycle detection across all declared modules to reject circular imports. */
export function xanModCheckCycles(morder: unknown, mods: unknown, visited: unknown): unknown {
  if ((morder === null)) {
    return cons(true, null);
  } else {
    return xanLetOk((r(xanModCycleDfs(head(morder), mods, new Map(), visited)))(), xanModCheckCycles(tail(morder), mods, r));
  }
}

/** Flatten every module's body in declaration order using its resolved import environment. */
export function xanModFlattenMods(morder: unknown, mods: unknown, acc: unknown): unknown {
  if ((morder === null)) {
    return cons(true, reverse(acc));
  } else {
    const mn = head(morder);
    const minfo = (mods.get(mn) ?? null);
    return xanLetOk((ier(xanModBuildImpenv(al_at(minfo, 4n), mn, mods, new Map(), new Map(), new Map(), new Map(), new Map())))(fr(xanModRwFormList(al_at(minfo, 6n), mn, al_at(minfo, 1n), al_at(minfo, 2n), ier, mods, null))), xanModFlattenMods(tail(morder), mods, xanRevAppend(fr, acc)));
  }
}

/** Add the associated type names a top-level trait body declares to the top-level type scope. */
export function xanModTopAssocTyps(items: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return acc;
  } else if ((al_truthy(xanModAssocEntryP(head(items))) &&
    pairp(tail(head(items))) &&
    symbolp(head(tail(head(items)))) &&
    (!(head(tail(head(items))) === null)))) {
    return xanModTopAssocTyps(tail(items), mapPut(acc, stringDowncase(al_str(head(tail(head(items))))), true));
  } else {
    return xanModTopAssocTyps(tail(items), acc);
  }
}

/**
 * Collect top-level struct, data, type alias and associated type names so top-level signatures recognize local
 * type heads, and an unqualified import never captures a name the program itself declares.
 */
export function xanModCollectTopTyps(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xanProperListP(f)) && al_eq(head(f), sym("trait")))) {
      return xanModCollectTopTyps(tail(forms), xanModTopAssocTyps(tail(tail(f)), acc));
    } else if ((pairp(f) &&
      al_truthy(xanProperListP(f)) &&
      pairp(tail(f)) &&
      symbolp(head(f)) &&
      (al_eq(head(f), sym("struct")) ||
        al_eq(head(f), sym("defstruct")) ||
        al_eq(head(f), sym("data")) ||
        al_eq(head(f), sym("type"))))) {
      const hdr = xanParseTypeHeader(head(tail(f)));
      if ((hdr === null)) {
        return xanModCollectTopTyps(tail(forms), acc);
      } else {
        return xanModCollectTopTyps(tail(forms), mapPut(acc, stringDowncase(al_str(head(hdr))), true));
      }
    } else {
      return xanModCollectTopTyps(tail(forms), acc);
    }
  }
}

/** Collect top-level def/defun/def-/defun-local names so top-level value definitions are not hijacked by unqualified imports. */
export function xanModCollectTopDefs(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_truthy(xanProperListP(f)) &&
      pairp(tail(f)) &&
      symbolp(head(f)) &&
      al_truthy(xanDefHeadP(head(f))))) {
      const hdr = head(xanModParseWhereHdr(head(tail(f))));
      if ((hdr === null)) {
        return xanModCollectTopDefs(tail(forms), acc);
      } else {
        return xanModCollectTopDefs(tail(forms), mapPut(acc, stringDowncase(al_str(head(hdr))), true));
      }
    } else {
      return xanModCollectTopDefs(tail(forms), acc);
    }
  }
}

/**
 * True when a lowercased symbol spells `<mod>__<name>` for one of the program's declared modules, which is
 * exactly the name module flattening gives that module's members. Source may not spell one: it would reach a
 * module's private definitions, traits and trait methods from outside, straight past its export list.
 */
export function xanModForgedNameP(s: unknown, mnames: unknown): unknown {
  if ((mnames === null)) {
    return null;
  } else if (((al_len(s) > al_wrap((al_len(head(mnames)) + 2n))) &&
    al_truthy(stringEqAt(s, 0n, (head(mnames) + "__"))))) {
    return true;
  } else {
    return xanModForgedNameP(s, tail(mnames));
  }
}

/** Scan every symbol of a program for a forged flattened module member name. */
export function xanModScanForged(stk: unknown, mnames: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if (pairp(e)) {
      return xanModScanForged(cons(head(e), cons(tail(e), tail(stk))), mnames);
    } else if (vecp(e)) {
      return xanModScanForged(xanT9cPushVec(e, al_wrap((al_len(e) - 1n)), tail(stk)), mnames);
    } else if ((symbolp(e) &&
      (!(e === null)) &&
      al_truthy(xanModForgedNameP(stringDowncase(al_str(e)), mnames)))) {
      return al_str(e);
    } else {
      return xanModScanForged(tail(stk), mnames);
    }
  }
}

/** Validate exports, imports, and acyclic module dependencies and flatten all modules into top-level forms. */
export function xanFlattenModules(forms: unknown): unknown {
  if ((!al_truthy(xanModHasFormsP(forms)))) {
    return cons(true, forms);
  } else {
    return xanLetOk((cv(xanModCollectAll(forms, new Map(), null, null, null)))(), (() => {
      const mods = al_at(cv, 0n);
      const morder = al_at(cv, 1n);
      const topImps = al_at(cv, 2n);
      const topForms = al_at(cv, 3n);
      const topDefs = xanModCollectTopDefs(topForms, new Map());
      const topTyps = xanModCollectTopTyps(topForms, new Map());
      return xanLetOk((cycr(xanModCheckCycles(morder, mods, new Map())))(
        _fg(
          (() => {
            const bad = xanModScanForged([forms], morder);
            if ((bad === null)) {
              return cons(true, null);
            } else {
              return cons(null, ("Module error: reserved flattened module name is not allowed in source: " + bad));
            }
          })()
        )
      ), xanLetOk((mr(xanModFlattenMods(morder, mods, null)))(
        tier(xanModBuildImpenv(topImps, null, mods, new Map(), new Map(), new Map(), new Map(), new Map())),
        tfr(xanModRwFormList(topForms, null, topDefs, topTyps, tier, mods, null))
      ), cons(true, xanAppendFast(mr, tfr))));
    })());
  }
}

/**
 * Built-in ->> (thread-last) macro expansion (hygienic, runs after module flattening)
 * Reject special forms, keywords, and booleans as step heads inside ->> pipelines.
 */
export function xanThreadBadHeadP(hn: unknown): unknown {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "__xa_vec_lit") ||
      (
        al_equal(hn, "__xan_float") ||
        (
          al_equal(hn, "if") ||
          (
            al_equal(hn, "cond") ||
            (
              al_equal(hn, "case") ||
              (
                al_equal(hn, "match") ||
                (
                  al_equal(hn, "recv-match") ||
                  (
                    al_equal(hn, "if-some") ||
                    (
                      al_equal(hn, "when-some") ||
                      (
                        al_equal(hn, "if-match") ||
                        (
                          al_equal(hn, "when-match") ||
                          (
                            al_equal(hn, "pack-dyn") ||
                            (
                              al_equal(hn, "let") ||
                              (
                                al_equal(hn, "let*") ||
                                (
                                  al_equal(hn, "par-let") ||
                                  (
                                    al_equal(hn, "mv-let") ||
                                    (
                                      al_equal(hn, "bind") ||
                                      (
                                        al_equal(hn, "lambda") ||
                                        (
                                          al_equal(hn, "progn") ||
                                          (
                                            al_equal(hn, "and") ||
                                            (
                                              al_equal(hn, "or") ||
                                              (
                                                al_equal(hn, "def") ||
                                                (
                                                  al_equal(hn, "defun") ||
                                                  (
                                                    al_equal(hn, "def-") ||
                                                    (
                                                      al_equal(hn, "defun-local") ||
                                                      (
                                                        al_equal(hn, "struct") ||
                                                        (
                                                          al_equal(hn, "defstruct") ||
                                                          (
                                                            al_equal(hn, "newtype") ||
                                                            (
                                                              al_equal(hn, "data") ||
                                                              (
                                                                al_equal(hn, "module") ||
                                                                (
                                                                  al_equal(hn, "import") ||
                                                                  (
                                                                    al_equal(hn, "export") ||
                                                                    (
                                                                      al_equal(hn, "setq") ||
                                                                      (
                                                                        al_equal(hn, "defvar") ||
                                                                        (
                                                                          al_equal(hn, "while") ||
                                                                          (
                                                                            al_equal(hn, "with-arena") ||
                                                                            (
                                                                              al_equal(hn, "catch-return") ||
                                                                              (
                                                                                al_equal(hn, "return-val") ||
                                                                                (
                                                                                  al_equal(hn, "values") ||
                                                                                  (
                                                                                    al_equal(hn, "future") ||
                                                                                    (
                                                                                      al_equal(hn, "map") ||
                                                                                      (
                                                                                        al_equal(hn, "->>") ||
                                                                                        (
                                                                                          al_equal(hn, "quasiquote") ||
                                                                                          (
                                                                                            al_equal(hn, "unquote") ||
                                                                                            (
                                                                                              al_equal(hn, "unquote-splicing") ||
                                                                                              (
                                                                                                al_equal(hn, "defmacro") ||
                                                                                                (
                                                                                                  al_equal(hn, "requires") ||
                                                                                                  (
                                                                                                    al_equal(hn, "ensures") ||
                                                                                                    (
                                                                                                      al_equal(hn, "decreases") ||
                                                                                                      (
                                                                                                        al_equal(hn, "law") ||
                                                                                                        (
                                                                                                          al_equal(hn, "bidi-law") ||
                                                                                                          (al_equal(hn, "verify-theorem") || (al_equal(hn, "nil") || al_equal(hn, "t")))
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

/** Fast-path scan checking whether any form in the AST mentions the ->> thread-last macro. */
export function xanHasThreadLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (al_eq(e, sym("->>"))) {
      return true;
    } else if (pairp(e)) {
      return xanHasThreadLoop(cons(head(e), cons(tail(e), rem)));
    } else if (vecp(e)) {
      return xanHasThreadLoop(cons(xanVecToList(e), rem));
    } else {
      return xanHasThreadLoop(rem);
    }
  }
}

/** Collect all existing lowercase symbol names in the program so ->> generates collision-free __th_N binders. */
export function xanThreadUsedLoop(stk: unknown, used: unknown): unknown {
  if ((stk === null)) {
    return used;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      return xanThreadUsedLoop(rem, mapPut(used, stringDowncase(al_str(e)), true));
    } else if (pairp(e)) {
      return xanThreadUsedLoop(cons(head(e), cons(tail(e), rem)), used);
    } else if (vecp(e)) {
      return xanThreadUsedLoop(cons(xanVecToList(e), rem), used);
    } else {
      return xanThreadUsedLoop(rem, used);
    }
  }
}

/** Allocate the next fresh hygienic __th_N temporary symbol not present in the source AST. */
export function xanThreadFresh(n: unknown, used: unknown): unknown {
  const nm = ("__th_" + al_str(n));
  if (used.has(nm)) {
    return xanThreadFresh(al_wrap((n + 1n)), used);
  } else {
    return [stringToSymbol(nm), al_wrap((n + 1n)), mapPut(used, nm, true)];
  }
}

/** Thread a temporary variable into the final argument position of one ->> pipeline step. */
export function xanThreadApplyStep(st: unknown, tsym: unknown): unknown {
  if (symbolp(st)) {
    if (((st === null) || al_eq(st, true) || al_truthy(xanThreadBadHeadP(stringDowncase(al_str(st)))))) {
      return xanErrCat("Invalid ->> step: ", formatSexp(st));
    } else {
      return cons(true, [st, tsym]);
    }
  } else if ((pairp(st) && al_truthy(xanProperListP(st)))) {
    const shd = head(st);
    if ((al_truthy(xanNameSymP(shd)) && (!al_truthy(xanThreadBadHeadP(stringDowncase(al_str(shd))))))) {
      return cons(true, xanAppendFast(st, [tsym]));
    } else {
      return xanErrCat("Invalid ->> step: ", formatSexp(st));
    }
  } else {
    return xanErrCat("Invalid ->> step: ", formatSexp(st));
  }
}

/** Lower a multi-step ->> pipeline into a sequential let* binding chain. */
export function xanThreadBuildLetstar(steps: unknown, prevSym: unknown, n: unknown, used: unknown, acc: unknown): unknown {
  const ar = xanThreadApplyStep(head(steps), prevSym);
  if ((head(ar) === null)) {
    return [null, tail(ar), n, used];
  } else if ((tail(steps) === null)) {
    return [true, [sym("let*"), reverse(acc), tail(ar)], n, used];
  } else {
    const [nsym, n1, u1] = xanThreadFresh(n, used);
    return xanThreadBuildLetstar(tail(steps), nsym, n1, u1, cons([nsym, tail(ar)], acc));
  }
}

/** Extend the lexical binder map across a list of match sub-patterns during ->> expansion. */
export function xanThreadPatBindList(ps: unknown, bnd: unknown): unknown {
  if ((ps === null)) {
    return bnd;
  } else {
    return xanThreadPatBindList(tail(ps), xanThreadPatBind(head(ps), bnd));
  }
}

/** Record variables bound by a match pattern so shadowed ->> calls are rejected as hygiene errors. */
export function xanThreadPatBind(pat: unknown, bnd: unknown): unknown {
  if (symbolp(pat)) {
    if (((pat === null) || al_eq(pat, true) || al_eq(pat, sym("_")))) {
      return bnd;
    } else {
      return mapPut(bnd, pat, true);
    }
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)))) {
    const hd = head(pat);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return bnd;
    } else {
      return xanThreadPatBindList(tail(pat), bnd);
    }
  } else {
    return bnd;
  }
}

/** Hygienically expand ->> pipelines across a list of expressions. */
export function xanThreadExpandList(xs: unknown, n: unknown, used: unknown, bnd: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const [ok, v, n1, u1] = xanThreadExpandExpr(head(xs), n, used, bnd);
    if ((ok === null)) {
      return [null, v, n1, u1];
    } else {
      return xanThreadExpandList(tail(xs), n1, u1, bnd, cons(v, acc));
    }
  }
}

/** Expand ->> in let/let* /par-let binding RHSes while tracking shadowed local binders. */
export function xanThreadExpandBnds(bnds: unknown, n: unknown, used: unknown, evalBnd: unknown, bodyBnd: unknown, seqP: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [true, reverse(acc), n, used, bodyBnd];
  } else {
    const b = head(bnds);
    const lp = (
      (pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) === 2n))
        ? xanLetLhsParts(head(b))
        : null
    );
    if ((!(lp === null))) {
      const [ok, rv, n1, u1] = xanThreadExpandExpr(head(tail(b)), n, used, evalBnd);
      if ((ok === null)) {
        return [null, rv, n1, u1, bodyBnd];
      } else {
        const nbnd = mapPut(bodyBnd, head(lp), true);
        const neval = (al_truthy(seqP) ? nbnd : evalBnd);
        return xanThreadExpandBnds(tail(bnds), n1, u1, neval, nbnd, seqP, cons([head(b), rv], acc));
      }
    } else {
      return xanThreadExpandBnds(tail(bnds), n, used, evalBnd, bodyBnd, seqP, cons(b, acc));
    }
  }
}

/** Expand ->> pipelines inside cond clause tests and bodies. */
export function xanThreadExpandCond(cls: unknown, n: unknown, used: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xanProperListP(cl)))) {
      const [ok, cl2, n1, u1] = xanThreadExpandList(cl, n, used, bnd, null);
      if ((ok === null)) {
        return [null, cl2, n1, u1];
      } else {
        return xanThreadExpandCond(tail(cls), n1, u1, bnd, cons(cl2, acc));
      }
    } else {
      return xanThreadExpandCond(tail(cls), n, used, bnd, cons(cl, acc));
    }
  }
}

/** Expand ->> pipelines inside case branch bodies while keeping literal keys intact. */
export function xanThreadExpandCase(cls: unknown, n: unknown, used: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xanProperListP(cl)))) {
      const [ok, b2, n1, u1] = xanThreadExpandList(tail(cl), n, used, bnd, null);
      if ((ok === null)) {
        return [null, b2, n1, u1];
      } else {
        return xanThreadExpandCase(tail(cls), n1, u1, bnd, cons(cons(head(cl), b2), acc));
      }
    } else {
      return xanThreadExpandCase(tail(cls), n, used, bnd, cons(cl, acc));
    }
  }
}

/** Expand ->> pipelines inside match :when guards and bodies with pattern variables shadowed. */
export function xanThreadExpandMatch(cls: unknown, n: unknown, used: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xanProperListP(cl)) && pairp(tail(cl)))) {
      const pat = head(cl);
      const rest = tail(cl);
      const abnd = xanThreadPatBind(pat, bnd);
      if ((al_truthy(xanWhenKwP(head(rest))) && pairp(tail(rest)) && pairp(tail(tail(rest))))) {
        const [ok, g2, n1, u1] = xanThreadExpandExpr(head(tail(rest)), n, used, abnd);
        if ((ok === null)) {
          return [null, g2, n1, u1];
        } else {
          const [ok2, b2, n2, u2] = xanThreadExpandList(tail(tail(rest)), n1, u1, abnd, null);
          if ((ok2 === null)) {
            return [null, b2, n2, u2];
          } else {
            return xanThreadExpandMatch(tail(cls), n2, u2, bnd, cons(cons(pat, cons(head(rest), cons(g2, b2))), acc));
          }
        }
      } else {
        const [ok, b2, n1, u1] = xanThreadExpandList(rest, n, used, abnd, null);
        if ((ok === null)) {
          return [null, b2, n1, u1];
        } else {
          return xanThreadExpandMatch(tail(cls), n1, u1, bnd, cons(cons(pat, b2), acc));
        }
      }
    } else {
      return xanThreadExpandMatch(tail(cls), n, used, bnd, cons(cl, acc));
    }
  }
}

/** Hygienically expand ->> pipelines within an expression, enforcing syntax and shadowing rules. */
export function xanThreadExpandExpr(expr: unknown, n: unknown, used: unknown, bnd: unknown): unknown {
  if ((!pairp(expr))) {
    return [true, expr, n, used];
  } else if ((!al_truthy(xanProperListP(expr)))) {
    if ((symbolp(head(expr)) && al_eq(head(expr), sym("->>")))) {
      return [null, "Malformed ->>: improper argument list", n, used];
    } else {
      return [true, expr, n, used];
    }
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return xanThreadExpandList(expr, n, used, bnd, null);
    } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return [true, expr, n, used];
    } else if (al_eq(hd, sym("->>"))) {
      if (bnd.has(sym("->>"))) {
        return [null, "Hygiene violation: cannot call local variable '->>' in call-head position", n, used];
      } else if ((args === null)) {
        return [null, "Syntax error: ->> requires at least 1 argument", n, used];
      } else if ((tail(args) === null)) {
        return xanThreadExpandExpr(head(args), n, used, bnd);
      } else {
        const [tsym, n1, u1] = xanThreadFresh(n, used);
        const [ok, built, n2, u2] = xanThreadBuildLetstar(tail(args), tsym, n1, u1, [[tsym, head(args)]]);
        if ((ok === null)) {
          return [null, built, n2, u2];
        } else {
          return xanThreadExpandExpr(built, n2, u2, bnd);
        }
      }
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
      pairp(args) &&
      al_truthy(xanProperListP(head(args))))) {
      const [ok, b2, n1, u1, nbnd] = xanThreadExpandBnds(head(args), n, used, bnd, bnd, al_eq(hd, sym("let*")), null);
      if ((ok === null)) {
        return [null, b2, n1, u1];
      } else {
        const [ok2, bd2, n2, u2] = xanThreadExpandList(tail(args), n1, u1, nbnd, null);
        if ((ok2 === null)) {
          return [null, bd2, n2, u2];
        } else {
          return [true, cons(hd, cons(b2, bd2)), n2, u2];
        }
      }
    } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
      (!bnd.has(hd)) &&
      pairp(args) &&
      pairp(tail(args)))) {
      const [ok, p2, n1, u1] = xanThreadExpandExpr(head(tail(args)), n, used, bnd);
      if ((ok === null)) {
        return [null, p2, n1, u1];
      } else {
        const nbnd = (
          al_truthy(xanProperListP(head(args)))
            ? xanModBindSyms(xanExtractBinderNames(head(args), null), bnd)
            : bnd
        );
        const [ok2, bd2, n2, u2] = xanThreadExpandList(tail(tail(args)), n1, u1, nbnd, null);
        if ((ok2 === null)) {
          return [null, bd2, n2, u2];
        } else {
          return [true, cons(hd, cons(head(args), cons(p2, bd2))), n2, u2];
        }
      }
    } else if ((al_eq(hd, sym("lambda")) && (!bnd.has(hd)) && pairp(args))) {
      const nbnd = (
        al_truthy(xanProperListP(head(args)))
          ? xanModBindSyms(xanExtractBinderNames(head(args), null), bnd)
          : bnd
      );
      const lrest = tail(args);
      if ((pairp(lrest) &&
        al_truthy(xanArrowSymP(head(lrest))) &&
        pairp(tail(lrest)) &&
        pairp(tail(tail(lrest))))) {
        const [ok, bd2, n1, u1] = xanThreadExpandList(tail(tail(lrest)), n, used, nbnd, null);
        if ((ok === null)) {
          return [null, bd2, n1, u1];
        } else {
          return [true, cons(hd, cons(head(args), cons(head(lrest), cons(head(tail(lrest)), bd2)))), n1, u1];
        }
      } else {
        const [ok, bd2, n1, u1] = xanThreadExpandList(lrest, n, used, nbnd, null);
        if ((ok === null)) {
          return [null, bd2, n1, u1];
        } else {
          return [true, cons(hd, cons(head(args), bd2)), n1, u1];
        }
      }
    } else if (al_eq(hd, sym("cond"))) {
      const [ok, c2, n1, u1] = xanThreadExpandCond(args, n, used, bnd, null);
      if ((ok === null)) {
        return [null, c2, n1, u1];
      } else {
        return [true, cons(hd, c2), n1, u1];
      }
    } else if ((al_eq(hd, sym("case")) && pairp(args))) {
      const [ok, k2, n1, u1] = xanThreadExpandExpr(head(args), n, used, bnd);
      if ((ok === null)) {
        return [null, k2, n1, u1];
      } else {
        const [ok2, c2, n2, u2] = xanThreadExpandCase(tail(args), n1, u1, bnd, null);
        if ((ok2 === null)) {
          return [null, c2, n2, u2];
        } else {
          return [true, cons(hd, cons(k2, c2)), n2, u2];
        }
      }
    } else if ((al_eq(hd, sym("match")) && pairp(args))) {
      const [ok, s2, n1, u1] = xanThreadExpandExpr(head(args), n, used, bnd);
      if ((ok === null)) {
        return [null, s2, n1, u1];
      } else {
        const [ok2, c2, n2, u2] = xanThreadExpandMatch(tail(args), n1, u1, bnd, null);
        if ((ok2 === null)) {
          return [null, c2, n2, u2];
        } else {
          return [true, cons(hd, cons(s2, c2)), n2, u2];
        }
      }
    } else {
      const [ok, a2, n1, u1] = xanThreadExpandList(args, n, used, bnd, null);
      if ((ok === null)) {
        return [null, a2, n1, u1];
      } else {
        return [true, cons(hd, a2), n1, u1];
      }
    }
  }
}

/** Expand ->> pipelines inside inline parameter refinement predicates while binding parameter names. */
export function xanThreadExpandParams(ps: unknown, n: unknown, used: unknown, bnd: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return [true, reverse(acc), n, used, bnd];
  } else {
    const p = head(ps);
    if (al_truthy(xanRestKwP(p))) {
      return xanThreadExpandParams(tail(ps), n, used, bnd, cons(p, acc));
    } else if (symbolp(p)) {
      return xanThreadExpandParams(tail(ps), n, used, mapPut(bnd, p, true), cons(p, acc));
    } else if ((pairp(p) && al_truthy(xanProperListP(p)) && (xanProperListLen(p) === 2n) && symbolp(head(p)))) {
      return xanThreadExpandParams(tail(ps), n, used, mapPut(bnd, head(p), true), cons(p, acc));
    } else if ((pairp(p) && al_truthy(xanProperListP(p)) && (xanProperListLen(p) === 3n) && symbolp(head(p)))) {
      const nbnd = mapPut(bnd, head(p), true);
      const [ok, pr2, n1, u1] = xanThreadExpandExpr(nth(2n, p), n, used, nbnd);
      if ((ok === null)) {
        return [null, pr2, n1, u1, nbnd];
      } else {
        return xanThreadExpandParams(tail(ps), n1, u1, nbnd, cons([head(p), head(tail(p)), pr2], acc));
      }
    } else {
      return xanThreadExpandParams(tail(ps), n, used, bnd, cons(p, acc));
    }
  }
}

/** Expand ->> pipelines in return refinements, contract clauses, and function body expressions. */
export function xanThreadExpandRest(rest: unknown, n: unknown, used: unknown, bnd: unknown): unknown {
  if ((pairp(rest) &&
    al_truthy(xanArrowSymP(head(rest))) &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest))))) {
    const rt = head(tail(rest));
    const after = tail(tail(rest));
    const [ok, rt2, n1, u1] = (
  (pairp(rt) &&
    al_truthy(xanProperListP(rt)) &&
    (xanProperListLen(rt) === 2n) &&
    pairp(head(tail(rt))) &&
    (!(symbolp(head(rt)) &&
      al_truthy((() => {
        const s0 = stringDowncase(al_str(head(rt)));
        return (
          al_equal(s0, "?") ||
          (
            al_equal(s0, "or") ||
            (
              al_equal(s0, "tuple") ||
              (al_equal(s0, "values") || (al_equal(s0, "fn") || al_equal(s0, "struct")))
            )
          )
        );
      })()))))
    ? (() => {
      const [okp, pr2, np, up] = xanThreadExpandExpr(head(tail(rt)), n, used, mapPut(bnd, sym("result"), true));
      if ((okp === null)) {
        return [null, pr2, np, up];
      } else {
        return [true, [head(rt), pr2], np, up];
      }
    })()
    : [true, rt, n, used]
);
    if ((ok === null)) {
      return [null, rt2, n1, u1];
    } else if ((pairp(after) && al_truthy(xanCapFormP(head(after))) && pairp(tail(after)))) {
      const [ok2, b2, n2, u2] = xanThreadExpandList(tail(after), n1, u1, bnd, null);
      if ((ok2 === null)) {
        return [null, b2, n2, u2];
      } else {
        return [true, cons(head(rest), cons(rt2, cons(head(after), b2))), n2, u2];
      }
    } else {
      const [ok2, b2, n2, u2] = xanThreadExpandList(after, n1, u1, bnd, null);
      if ((ok2 === null)) {
        return [null, b2, n2, u2];
      } else {
        return [true, cons(head(rest), cons(rt2, b2)), n2, u2];
      }
    }
  } else if ((pairp(rest) && al_truthy(xanCapFormP(head(rest))) && pairp(tail(rest)))) {
    const [ok, b2, n1, u1] = xanThreadExpandList(tail(rest), n, used, bnd, null);
    if ((ok === null)) {
      return [null, b2, n1, u1];
    } else {
      return [true, cons(head(rest), b2), n1, u1];
    }
  } else {
    return xanThreadExpandList(rest, n, used, bnd, null);
  }
}

/** Expand ->> pipelines across all top-level definitions, laws, and expressions. */
export function xanThreadExpandTopLoop(forms: unknown, n: unknown, used: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xanProperListP(f)) && symbolp(head(f)))) {
      const hd = head(f);
      if ((al_eq(hd, sym("struct")) ||
        al_eq(hd, sym("defstruct")) ||
        al_eq(hd, sym("data")) ||
        al_eq(hd, sym("type")) ||
        al_eq(hd, sym("export")) ||
        al_eq(hd, sym("extern-c")) ||
        al_eq(hd, sym("export-c")))) {
        return xanThreadExpandTopLoop(tail(forms), n, used, cons(f, acc));
      } else if ((al_truthy(xanDefHeadP(hd)) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        al_truthy(xanProperListP(nth(2n, f))))) {
        const [ok, ps2, n1, u1, bnd] = xanThreadExpandParams(nth(2n, f), n, used, new Map(), null);
        if ((ok === null)) {
          return cons(null, ps2);
        } else {
          const [ok2, r2, n2, u2] = xanThreadExpandRest(tail(tail(tail(f))), n1, u1, bnd);
          if ((ok2 === null)) {
            return cons(null, r2);
          } else {
            return xanThreadExpandTopLoop(tail(forms), n2, u2, cons(cons(hd, cons(head(tail(f)), cons(ps2, r2))), acc));
          }
        }
      } else if (((al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem"))) &&
        (xanProperListLen(f) >= 5n) &&
        symbolp(head(tail(f))) &&
        al_truthy(xanProperListP(nth(2n, f))))) {
        const lbnd = (al_truthy(xanAllSymbolsP(nth(2n, f))) ? xanModBindSyms(nth(2n, f), new Map()) : new Map());
        const [ok1, l2, n1, u1] = xanThreadExpandExpr(nth(3n, f), n, used, lbnd);
        if ((ok1 === null)) {
          return cons(null, l2);
        } else {
          const [ok2, r2, n2, u2] = xanThreadExpandExpr(nth(4n, f), n1, u1, lbnd);
          if ((ok2 === null)) {
            return cons(null, r2);
          } else {
            return xanThreadExpandTopLoop(tail(forms), n2, u2, cons(
              cons(hd, cons(head(tail(f)), cons(nth(2n, f), cons(l2, cons(r2, tail(tail(tail(tail(tail(f)))))))))),
              acc
            ));
          }
        }
      } else {
        const [ok, f2, n1, u1] = xanThreadExpandExpr(f, n, used, new Map());
        if ((ok === null)) {
          return cons(null, f2);
        } else {
          return xanThreadExpandTopLoop(tail(forms), n1, u1, cons(f2, acc));
        }
      }
    } else if ((pairp(f) && symbolp(head(f)) && al_eq(head(f), sym("->>")))) {
      return cons(null, "Malformed ->>: improper argument list");
    } else {
      return xanThreadExpandTopLoop(tail(forms), n, used, cons(f, acc));
    }
  }
}

/** Hygienically desugar all ->> thread-last forms across a flattened program. */
export function xanExpandThreadForms(forms: unknown): unknown {
  if ((!al_truthy(xanHasThreadLoop([forms])))) {
    return cons(true, forms);
  } else {
    const used = xanThreadUsedLoop([forms], new Map());
    return xanThreadExpandTopLoop(forms, 1n, used, null);
  }
}

