// [Alien pure view (ts) | 189 fns, 0 structs | 7 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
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

/** Hygienic Result short-circuiting binders for (cons t val) / (cons nil err) */
// macro
export function xalLetOk(bnds: unknown, ...body: readonly unknown[]): unknown {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xal-let-ok"), tail(bnds), ...body]]]];
  }
}

/** Short-circuiting Result binder that maps the first error through err-fn before aborting. */
// macro
export function xalLetOkOr(errFn: unknown, bnds: unknown, ...body: readonly unknown[]): unknown {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], [errFn, [sym("cdr"), sym("res#")]], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xal-let-ok-or"), errFn, tail(bnds), ...body]]]];
  }
}

/** Short-circuiting Result binder that collapses any error pair into nil for optional parsers. */
// macro
export function xalLetOkNil(bnds: unknown, ...body: readonly unknown[]): unknown {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], null, [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xal-let-ok-nil"), tail(bnds), ...body]]]];
  }
}

/**
 * Discovered pure macros (via alien-fmt --discover-macros)
 * Checks whether an AST/IR node pair starts with the given tag symbol.
 */
// macro
export function xalnTagP(node: unknown, tag: unknown): unknown {
  return [sym("eq"), [sym("car"), node], tag];
}

/** Emits a typed Lean binary-operator application when both operands match expected scalar types. */
// macro
export function xalnEmitBinop(e0: unknown, e1: unknown, t0: unknown, t1: unknown, retTy: unknown, pfx: unknown): unknown {
  return [sym("let*"), [[sym("v0#"), e0], [sym("v1#"), e1]], [sym("if"), [sym("and"), [sym("not"), [sym("null"), sym("v0#")]], [sym("not"), [sym("null"), sym("v1#")]], [sym("xaln-tag-p"), sym("v0#"), t0], [sym("xaln-tag-p"), sym("v1#"), t1]], [sym("cons"), retTy, [sym("cat"), pfx, [sym("cdr"), sym("v0#")], " ", [sym("cdr"), sym("v1#")], ")"]], null]];
}

/** Type aliases for common Alien-to-Lean extractor container, result, and predicate shapes. */
export type XalStrList = readonly string[];

export type XalSymList = readonly string[];

export type XalStrMap = ReadonlyMap<string, string>;

export type XalStrSet = ReadonlyMap<string, boolean>;

export type XalSymSet = ReadonlyMap<string, boolean>;

export type XalSymUSet = ReadonlyMap<string, boolean>;

export type XalSymIntUMap = ReadonlyMap<string, bigint>;

export type XalSymAnyUMap = ReadonlyMap<string, unknown>;

export type XalSymListUMap = ReadonlyMap<string, readonly string[]>;

export type XalStrPair = [string, string];

export type XalResPair = [boolean, unknown];

export type XalRes<A> = [boolean, A];

export type XalPred<A> = ((a0: A) => boolean);

/** Discards an error message and returns the empty failure sentinel (nil . nil). */
export function xalFailCons(_msg: unknown): [boolean, unknown] {
  return cons(null, null);
}

/** Packs an extraction failure message into a 3-slot result vector for callers expecting a triple. */
export function xalFailVec3(msg: string): readonly unknown[] {
  return [null, msg, null];
}

/** Writes a string to stdout, stripping a trailing newline because Alien's print appends one. */
/** @caps !io */
export function xalWriteStdout(s: string): unknown {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(s, -1n) === 10n)) {
    return print(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return print(s);
  }
}

/** Writes diagnostics to stderr when /dev/stderr exists, falling back to stdout otherwise. */
/** @caps (!io !fs) */
export function xalWriteStderr(s: string): unknown {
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
    return xalWriteStdout(s);
  }
}

/** Prints a prefixed alien-lean error diagnostic to stderr and returns the specified exit status. */
/** @caps (!io !fs) */
export function xalErrCode(msg: string, code: bigint): bigint {
  xalWriteStderr(("alien-lean: error: " + msg + "\n"));
  return code;
}

/** Prints a prefixed alien-lean error diagnostic to stderr and returns exit code 1. */
/** @caps (!io !fs) */
export function xalErr(msg: string): bigint {
  return xalErrCode(msg, 1n);
}

/** Returns the smaller of two fixnums. */
export function xalMin2(a: bigint, b: bigint): bigint {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** Tail-recursively prepends a reversed list onto a tail list without stack growth. */
export function xalRevAppend<A>(rxs: readonly A[], tail_2: readonly A[]): readonly A[] {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xalRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Concatenates two lists in linear time using tail-recursive reversal. */
export function xalAppendFast<A>(xs: readonly A[], ys: readonly A[]): readonly A[] {
  return xalRevAppend(reverse(xs), ys);
}

/** Tail-recursively checks that every element of a list satisfies a predicate function. */
export function xalListAllP<A>(pred: XalPred<A>, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xalListAllP(pred, tail(xs));
  } else {
    return null;
  }
}

/** Tail-recursively maps a function over a list into a reversed accumulator. */
export function xalListMapRev<A, B>(f: ((a0: A) => B), xs: readonly A[], acc: readonly B[]): readonly B[] {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalListMapRev(f, tail(xs), cons(f(head(xs)), acc));
  }
}

/** Maps a pure function over a list in linear time preserving element order. */
export function xalListMap<A, B>(f: ((a0: A) => B), xs: readonly A[]): readonly B[] {
  return xalListMapRev(f, xs, null);
}

/** Tail-recursively counts elements of a proper list, returning -1 if an improper tail is encountered. */
export function xalProperListLenLoop(xs: unknown, acc: bigint): bigint {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xalProperListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Returns the length of a proper list, or -1 for dotted/non-list values. */
export function xalProperListLen(xs: unknown): bigint {
  return xalProperListLenLoop(xs, 0n);
}

/** Tests whether a value is a nil-terminated proper list. */
export function xalProperListP(xs: unknown): boolean {
  return al_bool((xalProperListLen(xs) >= 0n));
}

/** Validates that a value is a proper list whose elements are all symbols (e.g. law binder lists). */
export function xalAllSymbolsP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && symbolp(head(xs)))) {
    return xalAllSymbolsP(tail(xs));
  } else {
    return null;
  }
}

/** Checks the 5-element syntactic shape of law/bidi-law/verify-theorem forms before purity checking. */
export function xalLawFormValidP(f: unknown): unknown {
  return (
    (xalProperListLen(f) === 5n)
      ? (
        symbolp(head(tail(f)))
          ? (
            (!(head(tail(f)) === null))
              ? ((!(al_eq(head(tail(f)), true))) ? xalAllSymbolsP(nth(2n, f)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Builds a uniform error result for syntactically invalid law or verify-theorem declarations. */
export function xalMalformedLaw(f: unknown): unknown {
  return cons(null, ("Malformed " + al_str(head(f)) + ": expected (name (vars...) lhs rhs)"));
}

/** Computes non-negative elapsed milliseconds since a monotonic nanosecond timestamp. */
/** @caps !io */
export function xalMsSince(t0: unknown): unknown {
  const dt = (sysTimeNs() - t0);
  if ((dt < 0n)) {
    return 0n;
  } else {
    return al_div(dt, 1000000n);
  }
}

/** Formats a nanosecond duration as rounded milliseconds with one decimal digit for CLI timing logs. */
export function xalFormatMs(dtNs: unknown): unknown {
  const safeDt = ((dtNs < 0n) ? 0n : dtNs);
  const tenths = al_div((safeDt + 50000n), 100000n);
  const whole = al_div(tenths, 10n);
  const frac = al_mod(tenths, 10n);
  return (al_str(whole) + "." + al_str(frac));
}

/** Checks via guarded sys-stat that a path exists and is a regular file (S_IFREG), failing closed on EACCES/ELOOP/FIFO. */
/** @caps (!fs-ro !try) */
export function xalRegularFileP(path: string): boolean {
  const sr = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  const st = ((vecp(sr) && al_eq(al_at(sr, 0n), sym("ok"))) ? al_at(sr, 1n) : null);
  return (al_bool((!(st === null))) && al_bool(((nth(2n, st) & 61440n) === 32768n)));
}

/** Checks via guarded sys-stat that a path is a regular file (S_IFREG) with any POSIX execute permission bit (0o111) set. */
/** @caps (!fs-ro !try) */
export function xalExecutableP(path: string): boolean {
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

/** Scans backwards to strip trailing ASCII space, tab, CR, and LF bytes from a string. */
export function xalTrimWsRight(s: string, i: bigint): string {
  if ((i <= 0n)) {
    return "";
  } else {
    const c = al_at(s, al_wrap((i - 1n)));
    if (((c === 32n) || (c === 10n) || (c === 13n) || (c === 9n))) {
      return xalTrimWsRight(s, al_wrap((i - 1n)));
    } else {
      return al_sub(s, 0n, i);
    }
  }
}

/** Trims trailing ASCII whitespace from a string. */
export function xalTrimRight(s: string): string {
  return xalTrimWsRight(s, al_len(s));
}

/** Tail-recursively counts newline bytes in a string using fast byte-search scans. */
export function xalCountLinesLoop(s: string, i: bigint, n: bigint, acc: bigint): bigint {
  const hit = bytesFindByte(s, i, 10n);
  if ((hit < 0n)) {
    return acc;
  } else {
    return xalCountLinesLoop(s, al_wrap((hit + 1n)), n, al_wrap((acc + 1n)));
  }
}

/** Counts display lines in emitted Lean source, counting a non-newline-terminated final line. */
export function xalCountLines(s: string): bigint {
  const n = al_len(s);
  if ((n === 0n)) {
    return 0n;
  } else {
    const nls = xalCountLinesLoop(s, 0n, n, 0n);
    if ((al_at(s, al_wrap((n - 1n))) === 10n)) {
      return nls;
    } else {
      return al_wrap((nls + 1n));
    }
  }
}

/** Reports whether a string contains a literal byte substring. */
export function xalStrContainsP(hay: string, needle: string): boolean {
  return al_bool((stringFind(hay, needle, 0n) >= 0n));
}

/** Reports whether a string starts with a given literal byte prefix. */
export function xalStrStartsWithP(s: string, pfx: string): boolean {
  return stringEqAt(s, 0n, pfx);
}

/** Joins Lean source fragments in one allocation without building an interleaved list. */
export function xalJoin(items: XalStrList, sep: string): string {
  return stringJoin(items, sep);
}

/** Walks a vector backwards to construct its element list in original order. */
export function xalVecToListLoop<A>(v: readonly A[], i: bigint, acc: readonly A[]): readonly A[] {
  if ((i < 0n)) {
    return acc;
  } else {
    return xalVecToListLoop(v, al_wrap((i - 1n)), cons(al_at(v, i), acc));
  }
}

/** Converts a vector into a proper list for uniform AST traversal. */
export function xalVecToList<A>(v: readonly A[]): readonly A[] {
  return xalVecToListLoop(v, al_wrap((al_len(v) - 1n)), null);
}

/**
 * Source reader.  The extractor MUST read a program exactly as the compiler does, so it uses the builtin `parse-lisp`
 * (the compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, dotted tails,
 * ASCII case folding of symbols) instead of a private re-implementation; a re-implementation drifted (it did not know
 * `|"|`, so `(quote |"|)` read as two atoms and a one-argument `eq` was extracted).  Guarded parsing uses pure `try-parse-lisp`.
 * f64 values have no faithful Lean model (a Lean Float is not the runtime's IEEE double under every operation and the
 * printed form is only opaque), so a float literal anywhere in a program -- code or quoted data -- is rejected here
 * rather than modelled as exact.  (`|1.5|` is a symbol, not a float literal, and is accepted.)
 * Checks that every byte in a string slice is an ASCII decimal digit.
 */
export function xalAllDigits(s: string, idx: bigint, n: bigint): boolean {
  if ((idx >= n)) {
    return true;
  } else {
    const cc = al_at(s, idx);
    if (((cc < 48n) || (cc > 57n))) {
      return null;
    } else {
      return xalAllDigits(s, al_wrap((idx + 1n)), n);
    }
  }
}

/** Recognizes signed or unsigned base-10 integer spellings to distinguish exact ints from floats. */
export function xalIsIntStr(s: string): boolean {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 === 45n) && (n > 1n))) {
      return xalAllDigits(s, 1n, n);
    } else {
      return xalAllDigits(s, 0n, n);
    }
  }
}

/** Iteratively walks parsed S-expressions and vectors to detect any unmodelled f64 literal. */
export function xalHasF64P(stk: readonly unknown[]): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (f64p(x)) {
      return true;
    } else if (pairp(x)) {
      return xalHasF64P(cons(head(x), cons(tail(x), rest)));
    } else if (vecp(x)) {
      return xalHasF64P(xalRevAppend(reverse(xalVecToList(x)), rest));
    } else {
      return xalHasF64P(rest);
    }
  }
}

/** Tests whether a byte is a UTF-8 continuation byte (0x80..0xBF). */
export function xalUtf8ContP(b: bigint): boolean {
  return (al_bool((b >= 128n)) && al_bool((b <= 191n)));
}

/**
 * Lean reads its source as UTF-8 and silently turns every invalid byte sequence into U+FFFD, so a literal is
 * modelled faithfully only when bytes [i, n) are strict RFC 3629 UTF-8 (no overlongs, surrogates or > U+10FFFF).
 */
export function xalUtf8ValidP(s: string, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const b0 = al_at(s, i);
    if ((b0 < 128n)) {
      return xalUtf8ValidP(s, al_wrap((i + 1n)), n);
    } else if (((b0 >= 194n) && (b0 <= 223n))) {
      if (((al_wrap((i + 1n)) < n) && al_truthy(xalUtf8ContP(al_at(s, al_wrap((i + 1n))))))) {
        return xalUtf8ValidP(s, al_wrap((i + 2n)), n);
      } else {
        return null;
      }
    } else if (((b0 >= 224n) && (b0 <= 239n))) {
      if (((al_wrap((i + 2n)) < n) &&
        al_truthy((() => {
          const b1 = al_at(s, al_wrap((i + 1n)));
          if ((b0 === 224n)) {
            return (al_bool((b1 >= 160n)) && al_bool((b1 <= 191n)));
          } else if ((b0 === 237n)) {
            return (al_bool((b1 >= 128n)) && al_bool((b1 <= 159n)));
          } else {
            return xalUtf8ContP(b1);
          }
        })()) &&
        al_truthy(xalUtf8ContP(al_at(s, al_wrap((i + 2n))))))) {
        return xalUtf8ValidP(s, al_wrap((i + 3n)), n);
      } else {
        return null;
      }
    } else if (((b0 >= 240n) && (b0 <= 244n))) {
      if (((al_wrap((i + 3n)) < n) &&
        al_truthy((() => {
          const b1 = al_at(s, al_wrap((i + 1n)));
          if ((b0 === 240n)) {
            return (al_bool((b1 >= 144n)) && al_bool((b1 <= 191n)));
          } else if ((b0 === 244n)) {
            return (al_bool((b1 >= 128n)) && al_bool((b1 <= 143n)));
          } else {
            return xalUtf8ContP(b1);
          }
        })()) &&
        al_truthy(xalUtf8ContP(al_at(s, al_wrap((i + 2n))))) &&
        al_truthy(xalUtf8ContP(al_at(s, al_wrap((i + 3n))))))) {
        return xalUtf8ValidP(s, al_wrap((i + 4n)), n);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Iteratively walks parsed S-expressions and vectors for any string or symbol name whose bytes are not valid UTF-8
 * (a runtime byte string that no Lean `String` can represent); returns t when one is found.
 */
export function xalHasNonUtf8P(stk: readonly unknown[]): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (stringp(x)) {
      if (al_truthy(xalUtf8ValidP(x, 0n, al_len(x)))) {
        return xalHasNonUtf8P(rest);
      } else {
        return true;
      }
    } else if (symbolp(x)) {
      const nm = symbolToString(x);
      if (al_truthy(xalUtf8ValidP(nm, 0n, al_len(nm)))) {
        return xalHasNonUtf8P(rest);
      } else {
        return true;
      }
    } else if (pairp(x)) {
      return xalHasNonUtf8P(cons(head(x), cons(tail(x), rest)));
    } else if (vecp(x)) {
      return xalHasNonUtf8P(xalRevAppend(reverse(xalVecToList(x)), rest));
    } else {
      return xalHasNonUtf8P(rest);
    }
  }
}

/** Fail-closed message for a string or symbol whose bytes Lean would read back as a different (U+FFFD) value. */
export function xalNonUtf8Msg(): string {
  return "string literal or symbol name is not valid UTF-8 (Lean would decode it as a different string; extraction fails closed)";
}

/** Parses Alien source via the compiler's own parse-lisp reader and fails closed on any f64 or non-UTF-8 literal. */
export function xalParseLisp(src: string): XalResPair {
  const forms = parseLisp(src);
  if (al_truthy(xalHasF64P([forms]))) {
    return cons(
      null,
      "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
    );
  } else if (al_truthy(xalHasNonUtf8P([forms]))) {
    return cons(null, xalNonUtf8Msg());
  } else {
    return cons(true, forms);
  }
}

/** Parses Alien source with pure `try-parse-lisp`, returning `(t . forms)` or `(nil . msg)` without `!try`. */
export function xalParseLispGuarded(src: string): XalResPair {
  const r = tryParseLisp(src);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return cons(null, ("parse error: " + al_str(al_at(r, 1n))));
  } else if (al_truthy(xalHasF64P([al_at(r, 1n)]))) {
    return cons(
      null,
      "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
    );
  } else if (al_truthy(xalHasNonUtf8P([al_at(r, 1n)]))) {
    return cons(null, xalNonUtf8Msg());
  } else {
    return cons(true, al_at(r, 1n));
  }
}

/** Pushes right-hand-side expressions of let-style bindings onto a traversal worklist. */
export function xalPushBindVals(binds: unknown, stk: unknown): unknown {
  if ((binds === null)) {
    return stk;
  } else {
    const b = head(binds);
    if ((pairp(b) && pairp(tail(b)))) {
      return xalPushBindVals(tail(binds), cons(head(tail(b)), stk));
    } else {
      return xalPushBindVals(tail(binds), stk);
    }
  }
}

/** Pushes all test and body expressions from cond clauses onto a traversal worklist. */
export function xalPushCondClauses(clauses: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return stk;
  } else {
    const cl = head(clauses);
    if (pairp(cl)) {
      return xalPushCondClauses(tail(clauses), xalRevAppend(cl, stk));
    } else {
      return xalPushCondClauses(tail(clauses), stk);
    }
  }
}

/** Recognizes the case-insensitive :when guard keyword inside match clauses. */
export function xalWhenKwP(x: unknown): unknown {
  return (symbolp(x) && al_equal(stringDowncase(al_str(x)), ":when"));
}

/** Returns (vec ok pat has-guard guard body-list) */
export function xalSplitMatchClause(cl: unknown): unknown {
  if (((!pairp(cl)) || (!al_truthy(xalProperListP(cl))))) {
    return [null, null, null, null, null];
  } else {
    const pat = head(cl);
    const rest = tail(cl);
    if ((pairp(rest) && al_truthy(xalWhenKwP(head(rest))))) {
      if ((pairp(tail(rest)) && pairp(tail(tail(rest))))) {
        return [true, pat, true, nth(1n, rest), tail(tail(rest))];
      } else {
        return [null, null, null, null, null];
      }
    } else {
      return [true, pat, null, true, rest];
    }
  }
}

/** Pushes body expressions of case clauses (skipping datum key lists) onto a traversal worklist. */
export function xalPushCaseClauses(clauses: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return stk;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && pairp(tail(cl)))) {
      return xalPushCaseClauses(tail(clauses), xalRevAppend(tail(cl), stk));
    } else {
      return xalPushCaseClauses(tail(clauses), stk);
    }
  }
}

/** Validates match clause structure and pushes each arm's optional :when guard and body onto the stack. */
export function xalPushMatchClauses(clauses: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return cons(true, stk);
  } else {
    const sr = xalSplitMatchClause(head(clauses));
    if ((al_at(sr, 0n) === null)) {
      return cons(null, null);
    } else {
      const hasg = al_at(sr, 2n);
      const guard = al_at(sr, 3n);
      const body = al_at(sr, 4n);
      const __th_1 = (al_truthy(hasg) ? cons(guard, stk) : stk);
      const __th_2 = xalRevAppend(body, __th_1);
      return xalPushMatchClauses(tail(clauses), __th_2);
    }
  }
}

/** Identifies stateful, I/O, actor, FFI, JIT, or unmodelled float-vector primitives forbidden in pure code. */
export function xalImpureOpP(sym_2: unknown): unknown {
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
                                          al_equal(s, "future") ||
                                          (
                                            al_equal(s, "force") ||
                                            (
                                              al_equal(s, "futurep") ||
                                              (
                                                al_equal(s, "self") ||
                                                (
                                                  al_equal(s, "send") ||
                                                  (
                                                    al_equal(s, "recv") ||
                                                    (
                                                      al_equal(s, "recv-timeout") ||
                                                      (
                                                        al_equal(s, "monitor") ||
                                                        (
                                                          al_equal(s, "make-pid") ||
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
    );
  }
}

/** Recognizes pure core special forms accepted by the Lean extractor. */
export function xalPureSpecialP(op: unknown): unknown {
  switch (op) {
    case sym("quote"):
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
    case sym("lambda"):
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
    default:
    {
      return null;
    }
  }
}

/**
 * Builtin argument-count ranges, mirrored from the compiler (xa-builtin-info / xa-builtin-arity-range in
 * src/xa_comp_mac.aln): (min . max), max -1 = unbounded; nil = not checked here (+ * list append vec cat
 * string-append and map accept any count).
 */
export function xalBuiltinArityRange(op: unknown): unknown {
  switch (op) {
    case sym("/"):
    case sym("mod"):
    case sym("fx+"):
    case sym("fx*"):
    case sym("fx/"):
    case sym("fxmod"):
    case sym("fxand"):
    case sym("fxor"):
    case sym("fxxor"):
    case sym("fxshl"):
    case sym("fxshr"):
    case sym("fxmulhi"):
    case sym("<"):
    case sym(">"):
    case sym("<="):
    case sym(">="):
    case sym("="):
    case sym("fx<"):
    case sym("fx>"):
    case sym("fx<="):
    case sym("fx>="):
    case sym("fx="):
    case sym("eq"):
    case sym("equal"):
    case sym("cons"):
    case sym("nth"):
    case sym("assoc"):
    case sym("member"):
    case sym("vec-ref"):
    case sym("vec-append"):
    case sym("vec-push"):
    case sym("vec-take"):
    case sym("vec-drop"):
    case sym("i64-vec-make"):
    case sym("i64-vec-ref"):
    case sym("f32-vec-make"):
    case sym("f32-vec-ref"):
    case sym("f32-vec-add"):
    case sym("f32-vec-scale"):
    case sym("i32-vec-make"):
    case sym("i32-vec-ref"):
    case sym("i32-vec-add"):
    case sym("i32-vec-dot"):
    case sym("u8-vec-make"):
    case sym("u8-vec-ref"):
    case sym("map-get"):
    case sym("map-has"):
    case sym("map-del"):
    case sym("get"):
    case sym("has"):
    case sym("del"):
    case sym("char-code-at"):
    case sym("byte"):
    case sym("at"):
    case sym("list-head-or"):
    {
      return cons(2n, 2n);
    }
    case sym("car"):
    case sym("cdr"):
    case sym("cadr"):
    case sym("cddr"):
    case sym("caar"):
    case sym("cdar"):
    case sym("reverse"):
    case sym("length"):
    case sym("null"):
    case sym("not"):
    case sym("pairp"):
    case sym("numberp"):
    case sym("fixnump"):
    case sym("symbolp"):
    case sym("stringp"):
    case sym("vecp"):
    case sym("mapp"):
    case sym("pidp"):
    case sym("i64-vecp"):
    case sym("f64-vecp"):
    case sym("f32-vecp"):
    case sym("i32-vecp"):
    case sym("u8-vecp"):
    case sym("vec-len"):
    case sym("vec-tail"):
    case sym("i64-vec-from-list"):
    case sym("i64-vec-len"):
    case sym("i64-vec-sum"):
    case sym("i64-popcnt"):
    case sym("i64-ctz"):
    case sym("i64-clz"):
    case sym("f32-vec-from-list"):
    case sym("f32-vec-len"):
    case sym("i32-vec-from-list"):
    case sym("i32-vec-len"):
    case sym("i32-vec-sum"):
    case sym("u8-vec-from-list"):
    case sym("u8-vec-len"):
    case sym("u8-vec-sum"):
    case sym("map-len"):
    case sym("string-length"):
    case sym("symbol-to-string"):
    case sym("string-to-symbol"):
    case sym("sym"):
    case sym("number-to-string"):
    case sym("str"):
    case sym("string-to-number"):
    case sym("int"):
    case sym("len"):
    {
      return cons(1n, 1n);
    }
    case sym("vec-set"):
    case sym("vec-sub"):
    case sym("i64-vec-set"):
    case sym("f32-vec-set"):
    case sym("i32-vec-set"):
    case sym("u8-vec-set"):
    case sym("u8-vec-find"):
    case sym("map-put"):
    case sym("put"):
    case sym("substring"):
    case sym("sub"):
    case sym("map-get-or"):
    case sym("get-or"):
    case sym("vec-get-or"):
    {
      return cons(3n, 3n);
    }
    case sym("make-map"):
    {
      return cons(0n, 0n);
    }
    case sym("-"):
    {
      return cons(1n, -1n);
    }
    case sym("fx-"):
    {
      return cons(1n, 2n);
    }
    default:
    {
      return xalBytesBuiltinArity(op);
    }
  }
}

/** Formats a compiler-compatible arity mismatch diagnostic from a builtin's (min . max) range. */
export function xalArityErrorText(name: string, rng: [bigint, bigint], argc: bigint): string {
  return ("Arity mismatch: " + name + " expects " + ((rng[0] === rng[1]) ? (al_str(rng[0]) + ((rng[0] === 1n) ? " argument" : " arguments")) : ((rng[1] < 0n) ? ("at least " + al_str(rng[0]) + ((rng[0] === 1n) ? " argument" : " arguments")) : (al_str(rng[0]) + " to " + al_str(rng[1]) + " arguments"))) + ", got " + al_str(argc));
}

/** nil when the call is fine (or not a checked builtin), else the compiler's error text */
export function xalBuiltinArityProblem(hd: unknown, args: unknown): unknown {
  const rng = xalBuiltinArityRange(hd);
  if ((rng === null)) {
    return null;
  } else {
    const n = xalProperListLen(args);
    if (((n >= head(rng)) && ((tail(rng) < 0n) || (n <= tail(rng))))) {
      return null;
    } else {
      return xalArityErrorText(al_str(hd), rng, n);
    }
  }
}

/**
 * Reserve native byte and word primitives without admitting them to the Lean model: the float loads and appends,
 * ASCII case maps, range hashes, back-references, the boxed vec-make fill and the IEEE-754 bit casts have no AVal
 * definition yet (the integer word loads and appends are modelled byte-exactly in xa_lean_prelude_bytes.aln).
 */
// local
function xalUnmodeledBytesP(op: string): boolean {
  return (
    al_eq(op, sym("bytes-find-non-ascii"))
      ? true
      : (
        al_eq(op, sym("u8-vec-copy-str"))
          ? true
          : (
            al_eq(op, sym("strbuf-push-backref!"))
              ? true
              : (() => {
                switch (op) {
                  case sym("u8-vec-copy-str-2d"):
                  case sym("u8-vec-blit-2d"):
                  case sym("bytes-find-html-special"):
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
  );
}

/** Whitelists every pure Alien builtin that has a faithful definition in the Lean AVal prelude. */
export function xalPureBuiltinP(op: unknown): unknown {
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
    case sym("fxmulhi"):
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
    case sym("list-head-or"):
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
    case sym("fixnump"):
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
    case sym("vecp"):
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
      return xalBytesBuiltinP(op);
    }
  }
}

/** Recognizes the variadic `&rest` parameter delimiter symbol (case-insensitively). */
export function xalRestSymP(x: unknown): unknown {
  return (
    symbolp(x) &&
    (
      al_bool((!(x === null))) &&
      (al_bool((!(al_eq(x, true)))) && al_equal(stringDowncase(al_str(x)), "&rest"))
    )
  );
}

/** Parses a let/bind/lambda target into `(vec sym has-ty ty)` (or nil on nil/t/&rest rebinding or bad shape). */
export function xalLetLhsParts(lhs: unknown): unknown {
  if ((symbolp(lhs) && (!(lhs === null)) && (!(al_eq(lhs, true))) && (!al_truthy(xalRestSymP(lhs))))) {
    return [lhs, null, null];
  } else if ((pairp(lhs) &&
    (xalProperListLen(lhs) === 2n) &&
    symbolp(head(lhs)) &&
    (!(head(lhs) === null)) &&
    (!(al_truthy(xalnTagP(lhs, true)))) &&
    (!al_truthy(xalRestSymP(head(lhs)))))) {
    return [head(lhs), true, head(tail(lhs))];
  } else {
    return null;
  }
}

/** Extracts the bound variable symbol from a possibly type-annotated let binding target. */
export function xalLetLhsSym(lhs: unknown): unknown {
  const lp = xalLetLhsParts(lhs);
  if ((lp === null)) {
    return null;
  } else {
    return al_at(lp, 0n);
  }
}

/** Rejects duplicate binding names (case-insensitively) within parallel let/par-let headers. */
export function xalLetBindsNoDupP(binds: unknown, seen: unknown): unknown {
  if ((binds === null)) {
    return true;
  } else {
    const b = head(binds);
    const vs = ((pairp(b) && (xalProperListLen(b) === 2n)) ? xalLetLhsSym(head(b)) : null);
    if ((vs === null)) {
      return null;
    } else {
      const key = stringDowncase(al_str(vs));
      if (seen.has(key)) {
        return null;
      } else {
        return xalLetBindsNoDupP(tail(binds), mapPut(seen, key, true));
      }
    }
  }
}

/** Checks whether an Alien type expression has a faithful `AVal` runtime type guard (failing closed on unmodeled types). */
export function xalAvalGuardSupportedP(ty: unknown): unknown {
  if ((ty === null)) {
    return true;
  } else if (symbolp(ty)) {
    const s = xalUnbangTypeStr(ty);
    return al_bool((!(al_equal(s, "fn") || al_equal(s, "function") || al_equal(s, "slice") || al_equal(s, "future"))));
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)))) {
    const s = xalUnbangTypeStr(head(ty));
    const args = tail(ty);
    if ((al_equal(s, "fn") || al_equal(s, "function") || al_equal(s, "values") || al_equal(s, "future"))) {
      return null;
    } else if (al_equal(s, "?")) {
      return (pairp(args) ? xalAvalGuardSupportedP(head(args)) : null);
    } else if (al_equal(s, "pid")) {
      return (pairp(args) ? ((tail(args) === null) ? xalAvalGuardSupportedP(head(args)) : null) : null);
    } else if (al_equal(s, "or")) {
      return ((xalProperListLen(args) >= 2n) ? xalOptTypesAvalGuardSupportedP(args) : null);
    } else if (al_equal(s, "tuple")) {
      return true;
    } else if (al_equal(s, "struct")) {
      return (pairp(args) ? xalAvalGuardSupportedP(head(args)) : null);
    } else {
      return true;
    }
  } else {
    return null;
  }
}

/** Checks `AVal` runtime type-guard coverage across a list of optional type expressions. */
export function xalOptTypesAvalGuardSupportedP(tys: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if (((head(tys) === null) || al_truthy(xalAvalGuardSupportedP(head(tys))))) {
    return xalOptTypesAvalGuardSupportedP(tail(tys));
  } else {
    return null;
  }
}

/** Validates the shape, type annotations (including effect vars), and purity of all bindings in a let/let* /par-let form. */
export function xalValidLetBindsEffP(binds: unknown, tmap: unknown, epset: unknown): unknown {
  if ((binds === null)) {
    return true;
  } else if ((!pairp(binds))) {
    return null;
  } else {
    const b = head(binds);
    if ((pairp(b) && (xalProperListLen(b) === 2n))) {
      const lp = xalLetLhsParts(head(b));
      if (((!(lp === null)) &&
        ((al_at(lp, 1n) === null) ||
          (al_truthy(xalTypeExprPWithEff(al_at(lp, 2n), tmap, epset, true, true)) &&
            al_truthy(xalTypePureOkP(al_at(lp, 2n))) &&
            (!(al_truthy(xalT21cTypeHasLinP(al_at(lp, 2n))))))))) {
        return xalValidLetBindsEffP(tail(binds), tmap, epset);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Extracts bound variable symbols in order from a bind/mv-let binder list supporting bare sym and typed (sym T). */
export function xalMvBinderSyms(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return reverse(acc);
  } else {
    const vs = xalLetLhsSym(head(bnds));
    return xalMvBinderSyms(tail(bnds), ((vs === null) ? acc : cons(vs, acc)));
  }
}

/** Validates every binder in a bind/mv-let header, rejecting duplicates, `!` unique types, and invalid/nil annotations. */
export function xalValidMvBindersP(bnds: unknown, tmap: unknown, epset: unknown, seen: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((!pairp(bnds))) {
    return null;
  } else {
    const lp = xalLetLhsParts(head(bnds));
    if ((lp === null)) {
      return null;
    } else {
      const key = stringDowncase(al_str(al_at(lp, 0n)));
      if (((!seen.has(key)) &&
        ((al_at(lp, 1n) === null) ||
          (al_truthy(xalTypeExprPWithEff(al_at(lp, 2n), tmap, epset, null, true)) &&
            al_truthy(xalTypePureOkP(al_at(lp, 2n))) &&
            (!(al_truthy(xalT21cTypeHasLinP(al_at(lp, 2n))))))))) {
        return xalValidMvBindersP(tail(bnds), tmap, epset, mapPut(seen, key, true));
      } else {
        return null;
      }
    }
  }
}

/** Parses a lambda parameter list of bare or typed (sym T) binders plus optional trailing `&rest` param, rejecting duplicates and invalid types. */
export function xalParseLambdaParamsLoop(ps: unknown, seen: unknown, names: unknown, types: unknown): unknown {
  if ((ps === null)) {
    return cons(true, [reverse(names), reverse(types), null, null, null]);
  } else if ((!pairp(ps))) {
    return cons(null, null);
  } else if (al_truthy(xalRestSymP(head(ps)))) {
    if ((pairp(tail(ps)) && (tail(tail(ps)) === null))) {
      const lp = xalLetLhsParts(head(tail(ps)));
      if (((lp === null) ||
        (al_truthy(al_at(lp, 1n)) &&
          ((al_at(lp, 2n) === null) || al_eq(al_at(lp, 2n), true) || al_eq(al_at(lp, 2n), sym("_")))))) {
        return cons(null, null);
      } else {
        const key = stringDowncase(al_str(al_at(lp, 0n)));
        if (seen.has(key)) {
          return cons(null, null);
        } else {
          return cons(
            true,
            [
              reverse(names),
              reverse(types),
              true,
              al_at(lp, 0n),
              (al_truthy(al_at(lp, 1n)) ? al_at(lp, 2n) : null)
            ]
          );
        }
      }
    } else {
      return cons(null, null);
    }
  } else {
    const lp = xalLetLhsParts(head(ps));
    if (((lp === null) ||
      (al_truthy(al_at(lp, 1n)) &&
        ((al_at(lp, 2n) === null) || al_eq(al_at(lp, 2n), true) || al_eq(al_at(lp, 2n), sym("_")))))) {
      return cons(null, null);
    } else {
      const key = stringDowncase(al_str(al_at(lp, 0n)));
      if (seen.has(key)) {
        return cons(null, null);
      } else {
        return xalParseLambdaParamsLoop(tail(ps), mapPut(seen, key, true), cons(al_at(lp, 0n), names), cons((al_truthy(al_at(lp, 1n)) ? al_at(lp, 2n) : null), types));
      }
    }
  }
}

/** Parses `(lambda ((x T1) y [&rest (xs (list T))]) [-> RetType] body...)` into an 8-slot vector or nil on bad syntax. */
export function xalParseLambdaForm(expr: unknown): unknown {
  if ((pairp(expr) &&
    al_truthy(xalProperListP(expr)) &&
    al_eq(head(expr), sym("lambda")) &&
    (xalProperListLen(expr) >= 3n) &&
    al_truthy(xalProperListP(head(tail(expr)))))) {
    const pr = xalParseLambdaParamsLoop(head(tail(expr)), new Map(), null, null);
    if ((head(pr) === null)) {
      return null;
    } else {
      const pi = tail(pr);
      const params = al_at(pi, 0n);
      const ptypes = al_at(pi, 1n);
      const hasRest = al_at(pi, 2n);
      const rname = al_at(pi, 3n);
      const rty = al_at(pi, 4n);
      const rest = tail(tail(expr));
      if ((pairp(rest) && al_truthy(xalArrowSymP(head(rest))))) {
        if ((pairp(tail(rest)) && pairp(tail(tail(rest))))) {
          return [params, ptypes, true, head(tail(rest)), tail(tail(rest)), hasRest, rname, rty];
        } else {
          return null;
        }
      } else if (pairp(rest)) {
        return [params, ptypes, null, null, rest, hasRest, rname, rty];
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Ensures every clause in a cond form is a non-empty proper list. */
export function xalValidClausesP(clauses: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xalProperListP(cl)))) {
      return xalValidClausesP(tail(clauses));
    } else {
      return null;
    }
  }
}

/** Records a bindable symbol in the lexical-scope map while ignoring nil and t constants. */
export function xalPureAddSym(s: unknown, bnd: XalSymSet): XalSymSet {
  if ((symbolp(s) && (!(s === null)) && (!(al_eq(s, true))))) {
    return mapPut(bnd, s, true);
  } else {
    return bnd;
  }
}

/** Inserts a list of parameter or binder symbols into the purity checker's lexical environment. */
export function xalPureAddSyms(syms: readonly unknown[], bnd: XalSymSet): XalSymSet {
  if ((syms === null)) {
    return bnd;
  } else {
    return xalPureAddSyms(tail(syms), xalPureAddSym(head(syms), bnd));
  }
}

/** Extends the lexical environment with pattern variables from a list of match sub-patterns. */
export function xalPureAddPatVarsList(pats: unknown, bnd: unknown, vmap: unknown): unknown {
  if ((pats === null)) {
    return bnd;
  } else {
    return xalPureAddPatVarsList(tail(pats), xalPureAddPatVars(head(pats), bnd, vmap), vmap);
  }
}

/**
 * Adds variables bound by a match pattern (excluding wildcards, quotes, and nullary data ctors) to scope; patterns
 * are pre-normalized by `xal-mnorm-pat`, so any `else` left in a pattern is an ordinary binder.
 */
export function xalPureAddPatVars(pat: unknown, bnd: unknown, vmap: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return bnd;
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) ||
      ((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null)))) {
      return bnd;
    } else {
      return mapPut(bnd, pat, true);
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    if ((al_truthy(xalnTagP(pat, sym("quote"))) || al_eq(head(pat), sym("__xa_vec_lit")))) {
      return bnd;
    } else {
      return xalPureAddPatVarsList(tail(pat), bnd, vmap);
    }
  } else {
    return bnd;
  }
}

/** Pushes a list of expressions paired with a shared lexical environment onto the purity worklist. */
export function xalPurePush(exprs: unknown, bnd: unknown, stk: unknown): unknown {
  if ((exprs === null)) {
    return stk;
  } else {
    return xalPurePush(tail(exprs), bnd, cons(cons(head(exprs), bnd), stk));
  }
}

/**
 * The native comparator first checks object identity and raises on deep trees.
 * A bounded query with only exact scalar leaves is independent of either case.
 * Store a size bound in lexical bindings. Ordinary bindings carry the symbol t.
 * Sums bounded structural sizes across compound key constructor arguments, aborting if budget runs out.
 */
export function xalKeyPartsSize(args: unknown, bnd: unknown, budget: unknown): unknown {
  if ((args === null)) {
    return 0n;
  } else if (((budget <= 0n) || (!pairp(args)))) {
    return null;
  } else {
    const n = xalKeySize(head(args), bnd, budget);
    if ((n === null)) {
      return null;
    } else {
      const rest = xalKeyPartsSize(tail(args), bnd, al_wrap((budget - n)));
      if ((rest === null)) {
        return null;
      } else {
        return al_wrap((n + rest));
      }
    }
  }
}

/** Bounds the structural size of a map/member/assoc key expression to guarantee identity-independent equality. */
export function xalKeySize(expr: unknown, bnd: unknown, budget: unknown): unknown {
  if ((budget <= 0n)) {
    return null;
  } else if (((expr === null) || al_eq(expr, true) || stringp(expr))) {
    return 1n;
  } else if (numberp(expr)) {
    if (al_truthy(xalIsIntStr(al_str(expr)))) {
      return 1n;
    } else {
      return null;
    }
  } else if (symbolp(expr)) {
    const n = (bnd.get(expr) ?? null);
    if ((numberp(n) && (n <= budget))) {
      return n;
    } else {
      return null;
    }
  } else if ((!pairp(expr))) {
    return null;
  } else if ((al_truthy(xalnTagP(expr, sym("quote"))) &&
    (xalProperListLen(expr) === 2n) &&
    (symbolp(head(tail(expr))) || stringp(head(tail(expr))) || (head(tail(expr)) === null)))) {
    return 1n;
  } else if (((!bnd.has(head(expr))) &&
    al_truthy(member(head(expr), [sym("map"), sym("vec"), sym("list"), sym("cons")])))) {
    const n = xalKeyPartsSize(tail(expr), bnd, al_wrap((budget - 1n)));
    if ((n === null)) {
      return null;
    } else {
      return al_wrap((n + 1n));
    }
  } else {
    return null;
  }
}

/** Verifies that every key position in a (map k v ...) literal satisfies the bounded scalar-leaf key check. */
export function xalMapLiteralKeysOk(args: unknown, bnd: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    return (
      pairp(args)
        ? (
          pairp(tail(args))
            ? (
              al_truthy(xalKeySize(head(args), bnd, 64n))
                ? xalMapLiteralKeysOk(tail(tail(args)), bnd)
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Enforces bounded, identity-independent keys on map, member, and assoc calls so Lean and runtime agree. */
export function xalVerifiedKeysP(expr: unknown, bnd: unknown): unknown {
  const hd = head(expr);
  if (al_eq(hd, sym("map"))) {
    return xalMapLiteralKeysOk(tail(expr), bnd);
  } else if (al_truthy(member(
    hd,
    [
      sym("get"),
      sym("map-get"),
      sym("get-or"),
      sym("map-get-or"),
      sym("put"),
      sym("map-put"),
      sym("has"),
      sym("map-has"),
      sym("del"),
      sym("map-del")
    ]
  ))) {
    return (pairp(tail(tail(expr))) ? xalKeySize(nth(2n, expr), bnd, 64n) : null);
  } else if (al_truthy(member(hd, [sym("member"), sym("assoc")]))) {
    return (pairp(tail(expr)) ? xalKeySize(head(tail(expr)), bnd, 64n) : null);
  } else {
    return true;
  }
}

/** Refines a lexical variable's key size to 1 in the then-branch of (symbolp x) or (stringp x) guards. */
export function xalKeyRefineThen(test: unknown, bnd: unknown): unknown {
  if ((pairp(test) &&
    (xalProperListLen(test) === 2n) &&
    al_truthy(member(head(test), [sym("symbolp"), sym("stringp")])) &&
    (!bnd.has(head(test))) &&
    symbolp(head(tail(test))) &&
    bnd.has(head(tail(test))))) {
    return mapPut(bnd, head(tail(test)), 1n);
  } else {
    return bnd;
  }
}

/** Queues let/let* initializer expressions and propagates bounded key sizes into the body scope. */
export function xalPurePushLetLoop(binds: unknown, evalBnd: unknown, bodyBnd: unknown, seqP: unknown, rvals: unknown): unknown {
  if ((binds === null)) {
    return cons(rvals, bodyBnd);
  } else {
    const b = head(binds);
    const vsym = xalLetLhsSym(head(b));
    const rvals1 = cons(cons(head(tail(b)), evalBnd), rvals);
    const size = xalKeySize(head(tail(b)), evalBnd, 64n);
    const bodyBnd1 = (
      (symbolp(vsym) && (!(vsym === null)) && (!(al_eq(vsym, true))))
        ? mapPut(bodyBnd, vsym, (al_truthy(size) ? size : true))
        : bodyBnd
    );
    return xalPurePushLetLoop(tail(binds), (al_truthy(seqP) ? bodyBnd1 : evalBnd), bodyBnd1, seqP, rvals1);
  }
}

/** Schedules let/let* /par-let initializers and body forms in evaluation order for the purity verifier. */
export function xalPurePushLet(binds: unknown, body: unknown, bnd: unknown, seqP: unknown, rem: unknown): unknown {
  const lr = xalPurePushLetLoop(binds, bnd, bnd, seqP, null);
  const rvals = head(lr);
  const bodyBnd = tail(lr);
  const stk1 = xalPurePush(reverse(body), bodyBnd, rem);
  return xalRevAppend(rvals, stk1);
}

/** Pushes reversed cond clauses onto the purity stack so clauses are checked left-to-right. */
export function xalPurePushCondClausesRev(rclauses: unknown, bnd: unknown, stk: unknown): unknown {
  if ((rclauses === null)) {
    return stk;
  } else {
    const cl = head(rclauses);
    return xalPurePushCondClausesRev(tail(rclauses), bnd, (pairp(cl) ? xalPurePush(reverse(cl), bnd, stk) : stk));
  }
}

/** Pushes reversed case clause bodies onto the purity stack without treating key datums as expressions. */
export function xalPurePushCaseClausesRev(rclauses: unknown, bnd: unknown, stk: unknown): unknown {
  if ((rclauses === null)) {
    return stk;
  } else {
    const cl = head(rclauses);
    return xalPurePushCaseClausesRev(tail(rclauses), bnd, ((pairp(cl) && pairp(tail(cl))) ? xalPurePush(reverse(tail(cl)), bnd, stk) : stk));
  }
}

/** Validates reversed match arms and queues each arm's :when guard and body under its pattern bindings. */
export function xalPurePushMatchClausesRev(rclauses: unknown, bnd: unknown, vmap: unknown, stk: unknown): unknown {
  if ((rclauses === null)) {
    return cons(true, stk);
  } else {
    const sr = xalSplitMatchClause(head(rclauses));
    if ((al_at(sr, 0n) === null)) {
      return cons(null, null);
    } else {
      const armBnd = xalPureAddPatVars(al_at(sr, 1n), bnd, vmap);
      const stk1 = xalPurePush(reverse(al_at(sr, 4n)), armBnd, stk);
      const stk2 = (al_truthy(al_at(sr, 2n)) ? cons(cons(al_at(sr, 3n), armBnd), stk1) : stk1);
      return xalPurePushMatchClausesRev(tail(rclauses), bnd, vmap, stk2);
    }
  }
}

/** Check lambda applications and special call heads before inspecting the argument worklist. */
// local
function xalCheckPureCallHead(hd: unknown, expr: unknown, bnd: unknown, rem: unknown, ctx: unknown, allowed: unknown, effects: unknown, vmap: unknown, tmap: unknown, epset: unknown): unknown {
  if ((pairp(hd) && al_eq(head(hd), sym("lambda")))) {
    const li = xalParseLambdaForm(hd);
    if ((li === null)) {
      return cons(null, ("purity violation in " + ctx + ": malformed or invalid lambda application"));
    } else if (al_truthy(al_at(li, 5n))) {
      if (((!(al_at(li, 7n) === null)) && (!(al_truthy(xalRestListTypeP(al_at(li, 7n), tmap, epset)))))) {
        return cons(null, ("Type error: invalid &rest parameter type in lambda in " + ctx));
      } else {
        return cons(
          null,
          ("Lean verify error: variadic &rest parameter in lambda in " + ctx + " is unsupported in pure Lean extraction")
        );
      }
    } else if ((al_truthy(xalProperListP(tail(expr))) &&
      (xalProperListLen(tail(expr)) === xalProperListLen(al_at(li, 0n))) &&
      al_truthy(xalCheckOptTypesValidEffP(al_at(li, 1n), tmap, epset, null, true)) &&
      al_truthy(xalOptTypesPureOkP(al_at(li, 1n))) &&
      al_truthy(xalOptTypesAvalGuardSupportedP(al_at(li, 1n))) &&
      ((al_at(li, 2n) === null) ||
        (al_truthy(xalTypeExprPWithEff(al_at(li, 3n), tmap, epset, null, true)) &&
          al_truthy(xalTypePureOkP(al_at(li, 3n))) &&
          al_truthy(xalAvalGuardSupportedP(al_at(li, 3n))))))) {
      const bodyBnd = xalPureAddSyms(al_at(li, 0n), bnd);
      const stk1 = xalPurePush(reverse(al_at(li, 4n)), bodyBnd, rem);
      const stk2 = xalPurePush(reverse(tail(expr)), bnd, stk1);
      return xalCheckExprPureLoop(stk2, ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return cons(null, ("purity violation in " + ctx + ": malformed or invalid lambda application"));
    }
  } else if ((!symbolp(hd))) {
    return cons(null, ("purity violation in " + ctx + ": non-symbol call head"));
  } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
    return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset);
  } else if (al_truthy(xalImpureOpP(hd))) {
    return cons(null, ("purity violation in " + ctx + ": forbidden impure form (" + al_str(hd) + " ...)"));
  } else if (al_eq(hd, sym("lambda"))) {
    const li = xalParseLambdaForm(expr);
    if ((li === null)) {
      return cons(null, ("purity violation in " + ctx + ": malformed or invalid lambda form"));
    } else if (al_truthy(al_at(li, 5n))) {
      if (((!(al_at(li, 7n) === null)) && (!(al_truthy(xalRestListTypeP(al_at(li, 7n), tmap, epset)))))) {
        return cons(null, ("Type error: invalid &rest parameter type in lambda in " + ctx));
      } else {
        return cons(
          null,
          ("Lean verify error: variadic &rest parameter in lambda in " + ctx + " is unsupported in pure Lean extraction")
        );
      }
    } else if ((al_truthy(xalCheckOptTypesValidEffP(al_at(li, 1n), tmap, epset, null, true)) &&
      al_truthy(xalOptTypesPureOkP(al_at(li, 1n))) &&
      al_truthy(xalOptTypesAvalGuardSupportedP(al_at(li, 1n))) &&
      ((al_at(li, 2n) === null) ||
        (al_truthy(xalTypeExprPWithEff(al_at(li, 3n), tmap, epset, null, true)) &&
          al_truthy(xalTypePureOkP(al_at(li, 3n))) &&
          al_truthy(xalAvalGuardSupportedP(al_at(li, 3n))))))) {
      const bodyBnd = xalPureAddSyms(al_at(li, 0n), bnd);
      const stk1 = xalPurePush(reverse(al_at(li, 4n)), bodyBnd, rem);
      return xalCheckExprPureLoop(stk1, ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return cons(null, ("purity violation in " + ctx + ": malformed or invalid lambda form"));
    }
  } else {
    return xalCheckPureCallForms(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset);
  }
}

/** Validate structured forms and extend the worklist with their scoped subexpressions. */
// local
function xalCheckPureCallForms(hd: unknown, expr: unknown, bnd: unknown, rem: unknown, ctx: unknown, allowed: unknown, effects: unknown, vmap: unknown, tmap: unknown, epset: unknown): unknown {
  if ((al_eq(hd, sym("if")) && (xalProperListLen(expr) === 4n))) {
    const test = head(tail(expr));
    return xalCheckExprPureLoop(cons(
      cons(test, bnd),
      cons(cons(nth(2n, expr), xalKeyRefineThen(test, bnd)), cons(cons(nth(3n, expr), bnd), rem))
    ), ctx, allowed, effects, vmap, tmap, epset);
  } else if ((al_eq(hd, sym("map")) &&
    (bnd.has(sym("make-map")) ||
      bnd.has(sym("map-put")) ||
      ((!(effects === null)) && effects.has(sym("make-map"))) ||
      ((!(effects === null)) && effects.has(sym("map-put")))))) {
    return cons(null, ("Lean verify error: shadowed map constructor in " + ctx));
  } else if ((!(al_truthy(xalVerifiedKeysP(expr, bnd))))) {
    return cons(
      null,
      ("Lean verify error: unbounded or identity-sensitive key in " + ctx + " (" + al_str(hd) + ")")
    );
  } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*")))) {
    if ((al_truthy(xalProperListP(expr)) &&
      (xalProperListLen(expr) >= 3n) &&
      al_truthy(xalValidLetBindsEffP(head(tail(expr)), tmap, epset)) &&
      (al_eq(hd, sym("let*")) || al_truthy(xalLetBindsNoDupP(head(tail(expr)), new Map()))))) {
      return xalCheckExprPureLoop(xalPurePushLet(head(tail(expr)), tail(tail(expr)), bnd, al_eq(hd, sym("let*")), rem), ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return cons(null, ("purity violation in " + ctx + ": malformed or duplicate " + al_str(hd) + " bindings"));
    }
  } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind")))) {
    if ((al_truthy(xalProperListP(expr)) &&
      (xalProperListLen(expr) >= 4n) &&
      al_truthy(xalProperListP(head(tail(expr)))) &&
      al_truthy(xalValidMvBindersP(head(tail(expr)), tmap, epset, new Map())))) {
      const prod = nth(2n, expr);
      const bodyBnd = xalPureAddSyms(xalMvBinderSyms(head(tail(expr)), null), bnd);
      const stk1 = xalPurePush(reverse(tail(tail(tail(expr)))), bodyBnd, rem);
      const stk2 = (
        (pairp(prod) && al_truthy(xalnTagP(prod, sym("values"))) && al_truthy(xalProperListP(prod)))
          ? xalPurePush(reverse(tail(prod)), bnd, stk1)
          : cons(cons(prod, bnd), stk1)
      );
      return xalCheckExprPureLoop(stk2, ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return cons(null, ("purity violation in " + ctx + ": malformed " + al_str(hd) + " form"));
    }
  } else if ((al_eq(hd, sym("values")) && (!(xalProperListLen(tail(expr)) === 1n)))) {
    return cons(
      null,
      ("unsupported in verified model in " + ctx + ": (values ...) with " + al_str(xalProperListLen(tail(expr))) + " value(s) is only modelled as the direct producer of bind/mv-let (the runtime returns only the first value in every other context)")
    );
  } else if (al_eq(hd, sym("cond"))) {
    if ((al_truthy(xalProperListP(expr)) && al_truthy(xalValidClausesP(tail(expr))))) {
      return xalCheckExprPureLoop(xalPurePushCondClausesRev(reverse(tail(expr)), bnd, rem), ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return cons(null, ("purity violation in " + ctx + ": malformed cond clauses"));
    }
  } else if ((al_eq(hd, sym("case")) &&
    al_truthy(xalProperListP(expr)) &&
    al_truthy(xalCaseBareVecKeyP(tail(expr))))) {
    return cons(
      null,
      ("Lean verify error: bare vector case key in " + ctx + " (the compiler reads #(a ...) as the key list (__xa_vec_lit a ...), so it matches each element" + " and the symbol __xa_vec_lit, never the vector; write ((#(a ...)) ...) to match the vector)")
    );
  } else if (al_eq(hd, sym("case"))) {
    if ((al_truthy(xalProperListP(expr)) &&
      (xalProperListLen(expr) >= 2n) &&
      al_truthy(xalValidCaseClausesP(tail(tail(expr)), null)))) {
      const scrut = head(tail(expr));
      const stk1 = xalPurePushCaseClausesRev(reverse(tail(tail(expr))), bnd, rem);
      return xalCheckExprPureLoop(cons(cons(scrut, bnd), stk1), ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return cons(null, ("purity violation in " + ctx + ": malformed case form"));
    }
  } else if (al_eq(hd, sym("match"))) {
    if ((al_truthy(xalProperListP(expr)) &&
      (xalProperListLen(expr) >= 2n) &&
      al_truthy(xalProperListP(tail(tail(expr)))))) {
      const scrut = head(tail(expr));
      const mr = xalPurePushMatchClausesRev(reverse(tail(tail(expr))), bnd, vmap, rem);
      if ((head(mr) === null)) {
        return cons(null, ("purity violation in " + ctx + ": malformed match clause (check :when guard and body)"));
      } else {
        return xalCheckExprPureLoop(cons(cons(scrut, bnd), tail(mr)), ctx, allowed, effects, vmap, tmap, epset);
      }
    } else {
      return cons(null, ("purity violation in " + ctx + ": malformed match form"));
    }
  } else {
    return xalCheckPureRegularCall(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset);
  }
}

/** Reject unmodelled or effectful calls and enqueue arguments of recognized calls. */
// local
function xalCheckPureRegularCall(hd: unknown, expr: unknown, bnd: unknown, rem: unknown, ctx: unknown, allowed: unknown, effects: unknown, vmap: unknown, tmap: unknown, epset: unknown): unknown {
  if (((!(effects === null)) && effects.has(hd))) {
    return cons(
      null,
      ("purity violation in " + ctx + ": pure code cannot call effectful function " + al_str(hd) + " (" + (effects.get(hd) ?? null) + ")")
    );
  } else if ((al_truthy(xalUnmodeledBytesP(hd)) && (!bnd.has(hd)))) {
    return cons(null, ("No Lean model for native primitive " + al_str(hd) + " in " + ctx));
  } else if ((al_eq(hd, sym("ffi-callback")) && (!bnd.has(hd)))) {
    return cons(
      null,
      ("purity violation in " + ctx + ": ffi-callback is an opaque !ffi effect (static C callback address) with no Lean 4 model; annotate the function !ffi")
    );
  } else if ((al_truthy(xalProperListP(tail(expr))) &&
    al_truthy(xalPureBuiltinP(hd)) &&
    (!bnd.has(hd)) &&
    (!((!(allowed === null)) && allowed.has(hd))) &&
    al_truthy(xalBuiltinArityProblem(hd, tail(expr))))) {
    return cons(null, xalBuiltinArityProblem(hd, tail(expr)));
  } else if ((al_truthy(xalPureSpecialP(hd)) ||
    al_truthy(xalPureBuiltinP(hd)) ||
    al_truthy(xalT18ContractHeadP(hd)) ||
    al_truthy(xalT18aExprHeadP(hd)) ||
    ((!(allowed === null)) && allowed.has(hd)))) {
    if (al_truthy(xalProperListP(tail(expr)))) {
      return xalCheckExprPureLoop(xalPurePush(reverse(tail(expr)), bnd, rem), ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return cons(null, ("purity violation in " + ctx + ": improper call form (" + al_str(hd) + " ...)"));
    }
  } else {
    return cons(null, ("purity violation in " + ctx + ": disallowed or unmodeled op (" + al_str(hd) + " ...)"));
  }
}

/** Tail-recursive static purity, arity, key-safety, and model-coverage verifier over an expression worklist. */
export function xalCheckExprPureLoop(stk: unknown, ctx: unknown, allowed: unknown, effects: unknown, vmap: unknown, tmap: unknown, epset: unknown): unknown {
  if ((stk === null)) {
    return cons(true, null);
  } else {
    const item = head(stk);
    const expr = head(item);
    const bnd = tail(item);
    const rem = tail(stk);
    if (vecp(expr)) {
      return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset);
    } else if ((!pairp(expr))) {
      if (((!symbolp(expr)) || (expr === null) || al_eq(expr, true) || bnd.has(expr))) {
        return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset);
      } else if (((!(vmap === null)) && vmap.has(expr) && (al_at((vmap.get(expr) ?? null), 2n) === null))) {
        return cons(
          null,
          ("Lean verify error: bare nullary constructor " + al_str(expr) + " is a function value at runtime (write (" + al_str(expr) + ") to construct it)")
        );
      } else if ((al_truthy(xalImpureOpP(expr)) || ((!(effects === null)) && effects.has(expr)))) {
        return cons(null, ("Lean verify error: effectful op/function cannot be used as value: " + al_str(expr)));
      } else if (al_truthy(xalPureSpecialP(expr))) {
        return cons(null, ("Lean verify error: special form cannot be used as value: " + al_str(expr)));
      } else if (al_truthy(xalUnmodeledBytesP(expr))) {
        return cons(null, ("No Lean model for native primitive " + al_str(expr) + " in " + ctx));
      } else if (((((!(allowed === null)) && allowed.has(expr)) || al_truthy(xalPureBuiltinP(expr))) &&
        (!((!(vmap === null)) && vmap.has(expr) && (al_at((vmap.get(expr) ?? null), 2n) === null))))) {
        return cons(null, ("Lean verify error: first-class function value is unsupported: " + al_str(expr)));
      } else if (al_truthy(xalKnownTypeSymP(expr))) {
        return cons(
          null,
          ("Lean verify error: unbound variable " + al_str(expr) + " in " + ctx + " (a type name used as a value, e.g. a return type written after the parameter list; the compiler rejects it with Unbound variable)")
        );
      } else {
        return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset);
      }
    } else {
      const hd = head(expr);
      return xalCheckPureCallHead(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset);
    }
  }
}

/** Lists collection type names that permit Alien's linear-ownership '!' prefix (e.g. !map, !vec). */
export function xalBangBaseP(s: unknown): unknown {
  return (
    al_equal(s, "vec") ||
    (
      al_equal(s, "map") ||
      (
        al_equal(s, "i64-vec") ||
        (
          al_equal(s, "f64-vec") ||
          (
            al_equal(s, "f32-vec") ||
            (al_equal(s, "i32-vec") || (al_equal(s, "u8-vec") || al_equal(s, "strbuf")))
          )
        )
      )
    )
  );
}

/** Recognizes packed numeric vector base type names supporting length-indexed `(T N)` syntax. */
// local
function xalPackedVecBaseP(s: string): boolean {
  return (
    al_equal(s, "i64-vec") ||
    (
      al_equal(s, "i32-vec") ||
      (al_equal(s, "u8-vec") || (al_equal(s, "f64-vec") || al_equal(s, "f32-vec")))
    )
  );
}

/** Validates a length-indexed vector bound: exact non-negative integer literal <= 1048576. */
// local
function xalVecLenLitP(n: unknown): boolean {
  return (
    numberp(n)
      ? (
        (!f64p(n))
          ? (al_truthy(xalIsIntStr(al_str(n))) ? (al_bool((n >= 0n)) && al_bool((n <= 1048576n))) : null)
          : null
      )
      : null
  );
}

/** Returns the exact length literal of a length-indexed packed numeric vector type, or nil otherwise. */
// local
function xalPackedVecTypeLen(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    (xalProperListLen(ty) === 2n) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    (!(al_eq(head(ty), true))) &&
    al_truthy(xalPackedVecBaseP(xalUnbangTypeStr(head(ty)))) &&
    al_truthy(xalVecLenLitP(head(tail(ty)))))) {
    return head(tail(ty));
  } else {
    return null;
  }
}

/** Returns the exact length literal of any length-indexed vector type (`(vec T N)` or packed), or nil otherwise. */
// local
function xalVecTypeLen(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    (xalProperListLen(ty) === 3n) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    (!(al_eq(head(ty), true))) &&
    al_equal(xalUnbangTypeStr(head(ty)), "vec") &&
    al_truthy(xalVecLenLitP(nth(2n, ty))))) {
    return nth(2n, ty);
  } else {
    return xalPackedVecTypeLen(ty);
  }
}

/** Lowercases a type name and strips a valid leading linear-ownership '!' sigil. */
export function xalUnbangTypeStr(sym_2: unknown): unknown {
  const s = stringDowncase((symbolp(sym_2) ? al_str(sym_2) : sym_2));
  if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
    const base = al_sub(s, 1n, al_len(s));
    if (al_truthy(xalBangBaseP(base))) {
      return base;
    } else {
      return s;
    }
  } else {
    return s;
  }
}

/** Recognizes built-in Alien type keywords (scalars, vectors, maps, lists, pairs, pids, futures). */
export function xalKnownTypeSymP(sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const s = xalUnbangTypeStr(sym_2);
    return (
      al_equal(s, "i64")
        ? true
        : (
          al_equal(s, "int")
            ? true
            : (
              al_equal(s, "integer")
                ? true
                : (
                  al_equal(s, "fixnum")
                    ? true
                    : (
                      al_equal(s, "num")
                        ? true
                        : (
                          al_equal(s, "number")
                            ? true
                            : (
                              al_equal(s, "f64")
                                ? true
                                : (
                                  al_equal(s, "float")
                                    ? true
                                    : (
                                      al_equal(s, "bool")
                                        ? true
                                        : (
                                          al_equal(s, "boolean")
                                            ? true
                                            : (
                                              al_equal(s, "str")
                                                ? true
                                                : (
                                                  al_equal(s, "string")
                                                    ? true
                                                    : (
                                                      al_equal(s, "sym")
                                                        ? true
                                                        : (
                                                          al_equal(s, "symbol")
                                                            ? true
                                                            : (
                                                              al_equal(s, "slice")
                                                                ? true
                                                                : (
                                                                  al_equal(s, "f64-vec")
                                                                    ? true
                                                                    : (
                                                                      al_equal(s, "i64-vec")
                                                                        ? true
                                                                        : (
                                                                          al_equal(s, "f32-vec")
                                                                            ? true
                                                                            : (
                                                                              al_equal(s, "i32-vec")
                                                                                ? true
                                                                                : (
                                                                                  al_equal(s, "u8-vec")
                                                                                    ? true
                                                                                    : (
                                                                                      al_equal(s, "vec")
                                                                                        ? true
                                                                                        : (
                                                                                          al_equal(s, "vector")
                                                                                            ? true
                                                                                            : (
                                                                                              al_equal(s, "pvec")
                                                                                                ? true
                                                                                                : (
                                                                                                  al_equal(s, "map")
                                                                                                    ? true
                                                                                                    : (
                                                                                                      al_equal(s, "pid")
                                                                                                        ? true
                                                                                                        : (
                                                                                                          al_equal(s, "any")
                                                                                                            ? true
                                                                                                            : (
                                                                                                              al_equal(s, "val")
                                                                                                                ? true
                                                                                                                : (
                                                                                                                  al_equal(s, "strbuf")
                                                                                                                    ? true
                                                                                                                    : (
                                                                                                                      al_equal(s, "list")
                                                                                                                        ? true
                                                                                                                        : (
                                                                                                                          al_equal(s, "pair")
                                                                                                                            ? true
                                                                                                                            : (
                                                                                                                              al_equal(s, "fn")
                                                                                                                                ? true
                                                                                                                                : (al_equal(s, "function") ? true : (al_equal(s, "future") ? true : xalT15RecSymOkP(s)))
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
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
 * Typed runtime guards of the AVal model (see the SOUNDNESS POLICY): AOT enforces runtime parameter, return,
 * and struct/data constructor field guards across i64 (61-bit fixnum, 64-bit for raw all-i64 structs), nullable
 * `(? T)`, length-only `(tuple ...)`, `pvec`, primitives, structs, and ADTs.
 * Tests whether a type annotation denotes a 61-bit fixnum-checked integer (Wave-T11: `i64`/`fixnum` only, never
 * the exact arbitrary-precision `int`, which carries no fix61 range).
 */
export function xalI64TypeP(ty: unknown): unknown {
  if (((ty === null) || (!symbolp(ty)))) {
    return null;
  } else {
    const s = xalUnbangTypeStr(ty);
    return (al_equal(s, "i64") || al_equal(s, "fixnum"));
  }
}

/** Tests whether a type annotation denotes the exact arbitrary-precision integer type `int` (alias `integer`). */
export function xalIntExactTypeP(ty: unknown): unknown {
  if (((ty === null) || (!symbolp(ty)))) {
    return null;
  } else {
    const s = xalUnbangTypeStr(ty);
    return (al_equal(s, "int") || al_equal(s, "integer"));
  }
}

/** Tests whether a type annotation denotes the numeric union `num` (alias `number`), which widens i64, int and f64. */
export function xalNumTypeP(ty: unknown): unknown {
  if (((ty === null) || (!symbolp(ty)))) {
    return null;
  } else {
    const s = xalUnbangTypeStr(ty);
    return (al_equal(s, "num") || al_equal(s, "number"));
  }
}

/** Tests whether a type annotation denotes an IEEE-754 float (f64 or float). */
export function xalF64TypeP(ty: unknown): unknown {
  if (((ty === null) || (!symbolp(ty)))) {
    return null;
  } else {
    const s = xalUnbangTypeStr(ty);
    return (al_equal(s, "f64") || al_equal(s, "float"));
  }
}

/** Detects all-i64 field type lists used for raw-i64 struct detection. */
export function xalAllI64TypesP(ftypes: readonly unknown[]): boolean {
  return xalListAllP(((ty) => {
    return xalI64TypeP(ty);
  }), ftypes);
}

/** Detects whether a struct declaration qualifies for AOT's unboxed raw-i64 layout (non-generic, 1..6 i64 fields). */
export function xalStructRawI64P(srec: unknown): unknown {
  const ftypes = al_at(srec, 2n);
  const hasT = al_at(srec, 3n);
  const tparams = al_at(srec, 4n);
  const eparams = ((al_len(srec) >= 6n) ? al_at(srec, 5n) : null);
  return (
    al_truthy(hasT)
      ? (
        (tparams === null)
          ? (
            (eparams === null)
              ? (pairp(ftypes) ? ((xalProperListLen(ftypes) <= 6n) ? xalAllI64TypesP(ftypes) : null) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Detects whether a struct declaration qualifies for AOT's unboxed raw-f64 layout (non-generic, 1..6 f64 fields). */
export function xalStructRawF64P(srec: unknown): unknown {
  const ftypes = al_at(srec, 2n);
  const hasT = al_at(srec, 3n);
  const tparams = al_at(srec, 4n);
  const eparams = ((al_len(srec) >= 6n) ? al_at(srec, 5n) : null);
  return (
    al_truthy(hasT)
      ? (
        (tparams === null)
          ? (
            (eparams === null)
              ? (
                pairp(ftypes)
                  ? (
                    (xalProperListLen(ftypes) <= 6n)
                      ? xalListAllP(((ty) => {
                        return xalF64TypeP(ty);
                      }), ftypes)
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

/** Emits the Lean `AVal -> Bool` runtime type-guard predicate matching AOT's subtag check for struct `sn` (152/120/104). */
export function xalStructGuardPred(sn: unknown, srec: unknown): unknown {
  if (al_truthy(xalT21aNtSrecP(srec))) {
    return xalT21aNtGuardPred(srec);
  } else {
    const tag = xalLeanStr(("__struct_" + al_str(sn)));
    const nf = al_str(xalProperListLen(al_at(srec, 1n)));
    if (al_truthy(xalStructRawI64P(srec))) {
      return ("(aIsRawStruct 0 " + tag + " " + nf + ")");
    } else if (al_truthy(xalStructRawF64P(srec))) {
      return ("(aIsRawStruct 1 " + tag + " " + nf + ")");
    } else {
      return ("(aIsBoxedStruct " + tag + " " + nf + ")");
    }
  }
}

/** Strips one or more leading `(? ...)` nullable wrappers, returning `(cons is-opt inner-type)`. */
export function xalUnwrapOptType(ty: unknown, isOpt: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_equal(xalUnbangTypeStr(head(ty)), "?") &&
    pairp(tail(ty)) &&
    (tail(tail(ty)) === null))) {
    return xalUnwrapOptType(head(tail(ty)), true);
  } else {
    return cons(isOpt, ty);
  }
}

/** Unwraps `(struct Name)` to `Name` only when `Name` is a declared struct or ADT in `tenv`. */
export function xalUnwrapStructType(ty: unknown, tenv: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_equal(xalUnbangTypeStr(head(ty)), "struct") &&
    pairp(tail(ty)) &&
    (tail(tail(ty)) === null) &&
    symbolp(head(tail(ty))) &&
    al_truthy((() => {
      const nm = head(tail(ty));
      const smap = xalTenvSmap(tenv);
      const dmap = xalTenvDmap(tenv);
      return (
        (al_bool((!(smap === null))) && al_bool(smap.has(nm))) ||
        (al_bool((!(dmap === null))) && al_bool(dmap.has(nm)))
      );
    })()))) {
    return head(tail(ty));
  } else {
    return ty;
  }
}

/** Wraps an emitted AVal function body with AOT-faithful parameter and return runtime type guards. */
export function xalFnI64Guard(d: unknown, bstr: unknown, tenv: unknown): unknown {
  const pnames = xalListMap(((p) => {
    return xalLeanVar(p);
  }), al_at(d, 1n));
  const rbody = xalAvalWrapRetGuardDef(al_at(d, 4n), bstr, tenv);
  return xalAvalWrapParamsGuards(pnames, al_at(d, 3n), rbody, tenv, null);
}

/** Wraps a constructor or struct body expression with AOT-faithful runtime field type guards. */
export function xalFieldConds(ftypes: unknown, names: unknown, body: unknown, tenv: unknown, allowBig: unknown): unknown {
  return xalAvalWrapParamsGuards(names, ftypes, body, tenv, allowBig);
}

/** data-constructor application: bind the already-emitted arguments so the guard and the value share one evaluation. */
export function xalDataCtorWrap(tag: string, ftypes: readonly unknown[], es: XalStrList, tenv: unknown): string {
  const names = xalDataCtorNames(xalProperListLen(es), 1n, null);
  const elems = cons(("AVal.err " + xalLeanStr(tag)), names);
  const vecs = ("(AVal.vec [" + xalJoin(elems, ", ") + "])");
  const inner = xalFieldConds(ftypes, names, vecs, tenv, null);
  return ("(" + xalDataCtorLets(names, es) + inner + ")");
}

/** Generates temporary Lean let-binder names (__xg1, __xg2, ...) to evaluate constructor args once. */
export function xalDataCtorNames(n: bigint, i: bigint, acc: XalStrList): XalStrList {
  if ((i > n)) {
    return reverse(acc);
  } else {
    return xalDataCtorNames(n, al_wrap((i + 1n)), cons(("__xg" + al_str(i)), acc));
  }
}

/** Formats chained Lean `let __xgN := expr;` bindings preceding a guarded data constructor vector. */
export function xalDataCtorLets(names: XalStrList, es: XalStrList): string {
  if ((names === null)) {
    return "";
  } else {
    return ("let " + head(names) + " := " + head(es) + "; " + xalDataCtorLets(tail(names), tail(es)));
  }
}

/** Tail-recursively parses bare, typed (x ty), refined (x ty pred), and optional trailing `&rest` parameter declarations. */
export function xalParseParamListLoop(ps: unknown, allowRest: unknown, names: unknown, types: unknown, hasT: unknown, preqs: unknown): unknown {
  if ((ps === null)) {
    return cons(true, [reverse(names), reverse(types), hasT, reverse(preqs), null, null, null]);
  } else if ((!pairp(ps))) {
    return cons(null, null);
  } else {
    const p = head(ps);
    if (al_truthy(xalRestSymP(p))) {
      if ((al_truthy(allowRest) && pairp(tail(ps)) && (tail(tail(ps)) === null))) {
        const rp = head(tail(ps));
        if ((symbolp(rp) && (!(rp === null)) && (!(al_eq(rp, true))) && (!al_truthy(xalRestSymP(rp))))) {
          return cons(true, [reverse(names), reverse(types), hasT, reverse(preqs), true, rp, null]);
        } else if ((pairp(rp) &&
          al_truthy(xalProperListP(rp)) &&
          (xalProperListLen(rp) === 2n) &&
          symbolp(head(rp)) &&
          (!(head(rp) === null)) &&
          (!(al_eq(head(rp), true))) &&
          (!al_truthy(xalRestSymP(head(rp)))) &&
          (!(head(tail(rp)) === null)) &&
          (!(al_eq(head(tail(rp)), true))) &&
          (!(al_eq(head(tail(rp)), sym("_")))))) {
          return cons(true, [reverse(names), reverse(types), true, reverse(preqs), true, head(rp), head(tail(rp))]);
        } else {
          return cons(null, null);
        }
      } else {
        return cons(null, null);
      }
    } else if (symbolp(p)) {
      return xalParseParamListLoop(tail(ps), allowRest, cons(p, names), cons(null, types), hasT, preqs);
    } else if ((pairp(p) &&
      (xalProperListLen(p) === 2n) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      (!al_truthy(xalRestSymP(head(p)))))) {
      return xalParseParamListLoop(tail(ps), allowRest, cons(head(p), names), cons(head(tail(p)), types), true, preqs);
    } else if ((pairp(p) &&
      (xalProperListLen(p) === 3n) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      (!al_truthy(xalRestSymP(head(p)))))) {
      return xalParseParamListLoop(tail(ps), allowRest, cons(head(p), names), cons(head(tail(p)), types), true, cons(nth(2n, p), preqs));
    } else {
      return cons(null, null);
    }
  }
}

/** Parses a parameter list with explicit control over whether a trailing `&rest` parameter is permitted. */
export function xalParseParamListWith(ps: unknown, allowRest: unknown): unknown {
  return xalParseParamListLoop(ps, allowRest, null, null, null, null);
}

/** Parses a struct/variant field list (disallowing `&rest`) into names, type annotations, typed-flag, and preconditions. */
export function xalParseParamList(ps: unknown): unknown {
  return xalParseParamListWith(ps, null);
}

/** Recognizes the `->` return-type delimiter symbol in function headers. */
export function xalArrowSymP(x: unknown): unknown {
  return (symbolp(x) && al_equal(al_str(x), "->"));
}

/** Checks whether a form is a symbol starting with `!`, identifying capability annotations. */
export function xalSymBangP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Validates a normalized capability name against Alien's supported effect capabilities. */
export function xalCapNameValidP(low: unknown): unknown {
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

/** Tests whether a symbol is a valid effect variable (`!e` where `e` is not a builtin cap, `pure`, or unique base). */
export function xalEffVarSymP(sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const raw = al_str(sym_2);
    if (((al_len(raw) < 2n) || (!(al_at(raw, 0n) === 33n)))) {
      return null;
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      return (
        al_bool((xalLastSlashLoop(low, 0n, -1n) < 0n)) &&
        (
          al_bool((!(al_equal(low, "pure")))) &&
          (al_bool((!al_truthy(xalCapNameValidP(low)))) && al_bool((!al_truthy(xalBangBaseP(low)))))
        )
      );
    }
  }
}

/** Tests whether an effect specifier contains any concrete impure capability (`!io`, `!fs`, ..., `!dyn`). */
export function xalEffHasConcreteCapP(eff: unknown): unknown {
  if ((eff === null)) {
    return null;
  } else if (symbolp(eff)) {
    const raw = al_str(eff);
    return (
      (al_len(raw) >= 2n)
        ? (
          (al_at(raw, 0n) === 33n)
            ? xalCapNameValidP(stringDowncase(al_sub(raw, 1n, al_len(raw))))
            : null
        )
        : null
    );
  } else if (pairp(eff)) {
    return al_or(xalEffHasConcreteCapP(head(eff)), () => xalEffHasConcreteCapP(tail(eff)));
  } else {
    return null;
  }
}

/** Detects whether a type expression mentions `future` or `(future T)` anywhere (impure concurrency). */
export function xalTypeHasFutureP(ty: unknown): unknown {
  if ((ty === null)) {
    return null;
  } else if (symbolp(ty)) {
    return al_equal(xalUnbangTypeStr(ty), "future");
  } else if (pairp(ty)) {
    return al_or(xalTypeHasFutureP(head(ty)), () => xalTypeHasFutureP(tail(ty)));
  } else {
    return null;
  }
}

/** Detects whether a type expression contains any 3-arg `(fn (...) R eff)` with a concrete impure capability. */
export function xalTypeHasImpureFnP(ty: unknown): unknown {
  if (((ty === null) || (!pairp(ty)))) {
    return null;
  } else if ((al_truthy(xalProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_truthy((() => {
      const s = xalUnbangTypeStr(head(ty));
      return (al_equal(s, "fn") || al_equal(s, "function"));
    })()) &&
    (xalProperListLen(tail(ty)) === 3n))) {
    return al_or(
      xalEffHasConcreteCapP(nth(3n, ty)),
      () => al_or(xalTypeHasImpureFnP(nth(1n, ty)), () => xalTypeHasImpureFnP(nth(2n, ty)))
    );
  } else {
    return al_or(xalTypeHasImpureFnP(head(ty)), () => xalTypeHasImpureFnP(tail(ty)));
  }
}

/** Checks that a type expression is admissible in pure Lean extraction (no `future`, concrete impure `fn` caps, or impure effect instantiations). */
export function xalTypePureOkP(ty: unknown): unknown {
  return (
    al_bool((!al_truthy(xalTypeHasFutureP(ty)))) &&
    (
      al_bool((!al_truthy(xalTypeHasImpureFnP(ty)))) &&
      al_bool((!al_truthy(xalEffHasConcreteCapP(ty))))
    )
  );
}

/** Verifies pure-type admissibility across a list of optional type expressions (nil entries are untyped). */
export function xalOptTypesPureOkP(tys: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if (((head(tys) === null) || al_truthy(xalTypePureOkP(head(tys))))) {
    return xalOptTypesPureOkP(tail(tys));
  } else {
    return null;
  }
}

/** Verifies pure-type admissibility across all variant field types of a `data` declaration. */
export function xalVariantsTypesPureOkP(vs: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if (al_truthy(xalOptTypesPureOkP(al_at(head(vs), 2n)))) {
    return xalVariantsTypesPureOkP(tail(vs));
  } else {
    return null;
  }
}

/** Validates each capability or effect variable inside a parenthesized `(fn (...) R (!c1 !e))` effect list. */
export function xalFnEffListValidP(xs: unknown, epset: unknown, allowAnyEff: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const el = head(xs);
    if ((!symbolp(el))) {
      return null;
    } else {
      const raw = al_str(el);
      if (((al_len(raw) < 2n) || (!(al_at(raw, 0n) === 33n)))) {
        return null;
      } else {
        const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
        if ((al_truthy(xalCapNameValidP(low)) ||
          (al_truthy(xalEffVarSymP(el)) &&
            (al_truthy(allowAnyEff) || ((!(epset === null)) && epset.has(stringDowncase(raw))))))) {
          return xalFnEffListValidP(tail(xs), epset, allowAnyEff);
        } else {
          return null;
        }
      }
    }
  }
}

/** Validates the 3rd effect argument of `(fn (A ...) R eff)`: `()`, `!pure`, `!cap`, declared `!e`, or `(!c1 !e)`. */
export function xalFnEffSpecValidWithP(eff: unknown, epset: unknown, allowAnyEff: unknown): unknown {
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
            xalCapNameValidP(low),
            () => (
              al_truthy(xalEffVarSymP(eff))
                ? (
                  al_truthy(allowAnyEff)
                    ? allowAnyEff
                    : (al_bool((!(epset === null))) && al_bool(epset.has(stringDowncase(raw))))
                )
                : null
            )
          )
      );
    }
  } else if ((pairp(eff) && al_truthy(xalProperListP(eff)))) {
    return xalFnEffListValidP(eff, epset, allowAnyEff);
  } else {
    return null;
  }
}

/** Validates a `(fn (...) R eff)` effect argument against the function's declared effect-variable set. */
export function xalFnEffSpecValidP(eff: unknown, epset: unknown): unknown {
  return xalFnEffSpecValidWithP(eff, epset, null);
}

/** Checks syntactic validity of a `(fn (...) R eff)` effect argument before per-definition effect-scope binding. */
export function xalFnEffSpecShapeP(eff: unknown): unknown {
  return xalFnEffSpecValidWithP(eff, null, true);
}

/** Tests whether a header token is a single `!cap` symbol or a `(!cap1 !cap2 ...)` capability list. */
export function xalCapFormP(c0: unknown): unknown {
  return al_or(xalSymBangP(c0), () => (pairp(c0) ? xalSymBangP(head(c0)) : null));
}

/** Parses one `!cap` or declared `!e` annotation on a `def` header, rejecting `!pure` and undeclared effect vars. */
export function xalParseOneCapWith(sym_2: unknown, epset: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return cons(null, ("Unknown capability annotation: " + al_str(sym_2)));
  } else {
    const raw = al_str(sym_2);
    if (((al_len(raw) < 2n) || (!(al_at(raw, 0n) === 33n)))) {
      return cons(null, ("Unknown capability annotation: " + raw));
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      const fullLow = stringDowncase(raw);
      if (al_equal(low, "pure")) {
        return cons(null, "Capability error: functions are pure by default; !pure is removed");
      } else if (al_truthy(xalCapNameValidP(low))) {
        return cons(true, cons(sym("concrete"), low));
      } else if ((al_truthy(xalEffVarSymP(sym_2)) && (!(epset === null)) && epset.has(fullLow))) {
        return cons(true, cons(sym("evar"), fullLow));
      } else if (al_truthy(xalEffVarSymP(sym_2))) {
        return cons(null, ("Capability error: undeclared effect variable " + raw));
      } else {
        return cons(null, ("Unknown capability annotation: " + raw));
      }
    }
  }
}

/** Validates every capability or effect variable in a parenthesized cap list, marking `'effect` if any concrete cap appears. */
export function xalParseCapListLoopWith(xs: unknown, epset: unknown, hasother: unknown, hasConcrete: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((hasother === null)) {
      return cons(null, "Unknown capability annotation: empty capability list");
    } else {
      return cons(
        true,
        [(al_truthy(hasConcrete) ? sym("effect") : sym("pure")), null, bytesConcat(reverse(cons(")", acc)))]
      );
    }
  } else if ((!pairp(xs))) {
    return cons(null, "Unknown capability annotation: invalid capability list");
  } else {
    return xalLetOk((pr(xalParseOneCapWith(head(xs), epset)))(), (() => {
      const sep = ((tail(acc) === null) ? "" : " ");
      const nacc = cons(al_str(head(xs)), cons(sep, acc));
      const nc = (al_truthy(hasConcrete) ? hasConcrete : al_eq(head(pr), sym("concrete")));
      return xalParseCapListLoopWith(tail(xs), epset, true, nc, nacc);
    })());
  }
}

/** Parses a `def` capability spec with declared effect variables, returning `(vec cap-mode cap-err cap-spec)`. */
export function xalParseFnCapSpecWith(c0: unknown, epset: unknown): unknown {
  if (symbolp(c0)) {
    const pr = xalParseOneCapWith(c0, epset);
    if ((head(pr) === null)) {
      return [sym("effect"), tail(pr), al_str(c0)];
    } else {
      return [(al_eq(head(tail(pr)), sym("concrete")) ? sym("effect") : sym("pure")), null, al_str(c0)];
    }
  } else if ((pairp(c0) && al_truthy(xalProperListP(c0)))) {
    const res = xalParseCapListLoopWith(c0, epset, null, null, ["("]);
    if ((head(res) === null)) {
      return [sym("effect"), tail(res), ""];
    } else {
      return tail(res);
    }
  } else {
    return [sym("effect"), "Unknown capability annotation: invalid capability spec", ""];
  }
}

/** Returns `(vec cap-mode cap-err cap-spec)` for a `def` capability spec with no effect variables in scope. */
export function xalParseFnCapSpec(c0: unknown): unknown {
  return xalParseFnCapSpecWith(c0, null);
}

/** Validates that every element of a type-argument list is a well-formed Alien type expression under `epset`. */
export function xalTypeExprListEffP(xs: unknown, tmap: unknown, epset: unknown, allowBang: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xalTypeExprPWithEff(head(xs), tmap, epset, allowBang, true)))) {
    return xalTypeExprListEffP(tail(xs), tmap, epset, allowBang);
  } else {
    return null;
  }
}

/** Validates union `(or T1 T2 ...)` members: forbids `!unique`, rejects all-nil unions, allows `nil` beside non-nil types. */
export function xalOrMemberListEffP(xs: unknown, tmap: unknown, epset: unknown, hasNonNil: unknown, inArg: unknown): unknown {
  if ((xs === null)) {
    return hasNonNil;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((head(xs) === null)) {
    return xalOrMemberListEffP(tail(xs), tmap, epset, hasNonNil, inArg);
  } else if ((!(xalT12SymlitName(head(xs)) === null))) {
    return ((inArg === null) ? xalOrMemberListEffP(tail(xs), tmap, epset, true, inArg) : null);
  } else if (al_truthy(xalTypeExprPWithEff(head(xs), tmap, epset, null, true))) {
    return xalOrMemberListEffP(tail(xs), tmap, epset, true, inArg);
  } else {
    return null;
  }
}

/** Converts a header's ordered parameter list into a `tmap` entry (`0` for arity-0, else `'type`/`'eff` kind list). */
// local
function xalTmapEntryFromParamsLoop(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xalTmapEntryFromParamsLoop(tail(ps), cons((al_truthy(xalEffVarSymP(head(ps))) ? sym("eff") : sym("type")), acc));
  }
}

/** Encodes a type declaration's header parameter list as `0` or an ordered `'type`/`'eff` kind list. */
// local
function xalTmapEntryFromParams(allParams: unknown): unknown {
  if ((allParams === null)) {
    return 0n;
  } else {
    return xalTmapEntryFromParamsLoop(allParams, null);
  }
}

/** Tests whether a `tmap` entry denotes an arity-0 type or bound type parameter. */
// local
function xalTmapEntryIsZeroP(ent: unknown): unknown {
  return (numberp(ent) && al_bool((ent === 0n)));
}

/** Returns the total parameter arity of a `tmap` entry (`0` for arity-0, list length for generic, `-1` if absent). */
// local
function xalTmapEntryArity(ent: unknown): unknown {
  if (numberp(ent)) {
    return ent;
  } else if (pairp(ent)) {
    return xalProperListLen(ent);
  } else {
    return -1n;
  }
}

/** Validates positional type and effect arguments against a generic declaration's `'type`/`'eff` kind list. */
// local
function xalCheckTypeAppArgsEffP(args: unknown, kinds: unknown, tmap: unknown, epset: unknown): unknown {
  if (((args === null) && (kinds === null))) {
    return true;
  } else if (((args === null) || (kinds === null) || (!pairp(args)) || (!pairp(kinds)))) {
    return null;
  } else if (al_eq(head(kinds), sym("eff"))) {
    if (al_truthy(xalFnEffSpecValidP(head(args), epset))) {
      return xalCheckTypeAppArgsEffP(tail(args), tail(kinds), tmap, epset);
    } else {
      return null;
    }
  } else if (al_truthy(xalTypeExprPWithEff(head(args), tmap, epset, null, true))) {
    return xalCheckTypeAppArgsEffP(tail(args), tail(kinds), tmap, epset);
  } else {
    return null;
  }
}

/** Filters only value-type arguments from a use-site argument list matching a declaration's ordered header params. */
// local
function xalFilterTypeArgs(targs: unknown, allParams: unknown, acc: unknown): unknown {
  if (((targs === null) || (allParams === null))) {
    return reverse(acc);
  } else if (al_truthy(xalEffVarSymP(head(allParams)))) {
    return xalFilterTypeArgs(tail(targs), tail(allParams), acc);
  } else {
    return xalFilterTypeArgs(tail(targs), tail(allParams), cons(head(targs), acc));
  }
}

/** Verifies that no effect-position argument in a generic type application contains a concrete impure capability. */
// local
function xalEffArgsPureP(targs: unknown, allParams: unknown): unknown {
  if (((targs === null) || (allParams === null))) {
    return true;
  } else if (al_truthy(xalEffVarSymP(head(allParams)))) {
    if (al_truthy(xalEffHasConcreteCapP(head(targs)))) {
      return null;
    } else {
      return xalEffArgsPureP(tail(targs), tail(allParams));
    }
  } else {
    return xalEffArgsPureP(tail(targs), tail(allParams));
  }
}

/** Recognizes valid built-in, nullable, union, parameterized pid, length-indexed vec, tuple, future, effect-annotated fn, and user Alien type expressions. */
export function xalTypeExprPWithEff(expr: unknown, tmap: unknown, epset: unknown, allowBang: unknown, inArg: unknown): unknown {
  if (al_truthy(xalT14RefTypeP(expr))) {
    return xalTypeExprPWithEff(head(tail(expr)), tmap, epset, null, null);
  } else if (al_truthy(xalT18CtrTypeP(expr))) {
    return true;
  } else if ((expr === null)) {
    return al_bool((inArg === null));
  } else if (symbolp(expr)) {
    if ((al_eq(expr, true) || al_eq(expr, sym("_")))) {
      return al_bool((inArg === null));
    } else if (al_truthy(xalSymBangP(expr))) {
      return (al_truthy(allowBang) ? xalKnownTypeSymP(expr) : null);
    } else {
      return al_or(
        xalKnownTypeSymP(expr),
        () => (
          (!(tmap === null))
            ? (tmap.has(expr) ? xalTmapEntryIsZeroP((tmap.get(expr) ?? null)) : null)
            : null
        )
      );
    }
  } else if ((pairp(expr) &&
    al_truthy(xalProperListP(expr)) &&
    symbolp(head(expr)) &&
    (!(head(expr) === null)) &&
    (!(al_truthy(xalnTagP(expr, true)))))) {
    const hd = head(expr);
    const args = tail(expr);
    const hasBang = xalSymBangP(hd);
    const s = xalUnbangTypeStr(hd);
    const n = xalProperListLen(args);
    if (al_eq(hd, sym("quote"))) {
      return (al_bool((inArg === null)) && al_bool((!(xalT12SymlitName(expr) === null))));
    } else if (al_truthy(hasBang)) {
      return (
        al_truthy(allowBang)
          ? (al_equal(s, "vec") ? ((n === 1n) ? xalTypeExprPWithEff(head(args), tmap, epset, null, true) : ((n === 2n) ? (
            al_truthy(xalTypeExprPWithEff(head(args), tmap, epset, null, true))
              ? xalT12VlenSlotOkP(head(tail(args)), tmap)
              : null
          ) : null)) : (al_truthy(xalPackedVecBaseP(s)) ? ((n === 1n) ? xalT12VlenSlotOkP(head(args), tmap) : null) : (al_equal(s, "map") ? ((n === 2n) ? xalTypeExprListEffP(args, tmap, epset, null) : null) : null)))
          : null
      );
    } else if (al_equal(s, "vec")) {
      if ((n === 1n)) {
        return xalTypeExprPWithEff(head(args), tmap, epset, null, true);
      } else if ((n === 2n)) {
        return (
          al_truthy(xalTypeExprPWithEff(head(args), tmap, epset, null, true))
            ? xalT12VlenSlotOkP(head(tail(args)), tmap)
            : null
        );
      } else {
        return null;
      }
    } else if (al_truthy(xalPackedVecBaseP(s))) {
      return ((n === 1n) ? xalT12VlenSlotOkP(head(args), tmap) : null);
    } else if ((al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "pid"))) {
      return ((n === 1n) ? xalTypeExprPWithEff(head(args), tmap, epset, null, true) : null);
    } else if (al_equal(s, "or")) {
      return ((n >= 2n) ? xalOrMemberListEffP(args, tmap, epset, null, inArg) : null);
    } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
      return ((n === 2n) ? xalTypeExprListEffP(args, tmap, epset, null) : null);
    } else if (al_equal(s, "tuple")) {
      return ((n >= 1n) ? xalTypeExprListEffP(args, tmap, epset, null) : null);
    } else if (al_equal(s, "values")) {
      return ((inArg === null) ? ((n >= 1n) ? xalTypeExprListEffP(args, tmap, epset, null) : null) : null);
    } else if (al_equal(s, "struct")) {
      return (
        (n === 1n)
          ? (
            symbolp(head(args))
              ? (
                (!(head(args) === null))
                  ? (
                    (!(al_eq(head(args), true)))
                      ? (
                        (!al_truthy(xalKnownTypeSymP(head(args))))
                          ? (
                            (!(tmap === null))
                              ? (tmap.has(head(args)) ? xalTmapEntryIsZeroP((tmap.get(head(args)) ?? null)) : null)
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
    } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
      return (
        ((n === 2n) || (n === 3n))
          ? (
            al_truthy(xalProperListP(head(args)))
              ? (
                al_truthy(xalTypeExprListEffP(head(args), tmap, epset, null))
                  ? (
                    al_truthy(xalTypeExprPWithEff(head(tail(args)), tmap, epset, null, true))
                      ? ((n === 2n) ? true : xalFnEffSpecValidP(nth(2n, args), epset))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    } else {
      const ent = ((tmap === null) ? null : (tmap.get(hd) ?? null));
      return (
        pairp(ent)
          ? ((n === xalProperListLen(ent)) ? xalCheckTypeAppArgsEffP(args, ent, tmap, epset) : null)
          : null
      );
    }
  } else {
    return null;
  }
}

/** Validates that a `&rest` parameter's expanded type annotation is `list` or `(list T)` with a valid non-unique element type. */
export function xalRestListTypeP(ty: unknown, tmap: unknown, epset: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && (!(al_eq(ty, true))) && (!al_truthy(xalSymBangP(ty))))) {
    return al_equal(stringDowncase(al_str(ty)), "list");
  } else if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    (xalProperListLen(ty) === 2n) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    (!al_truthy(xalSymBangP(head(ty)))) &&
    al_equal(stringDowncase(al_str(head(ty))), "list"))) {
    return xalTypeExprPWithEff(head(tail(ty)), tmap, epset, null, true);
  } else {
    return null;
  }
}

/**
 * Tail-recursive worklist mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` occur
 * anywhere in a return-refinement candidate, call heads included (V-03: the compiler splits on any mention)?
 */
export function xalRetMentionsResultLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (symbolp(expr)) {
      if (al_equal(stringDowncase(al_str(expr)), "result")) {
        return true;
      } else {
        return xalRetMentionsResultLoop(rem);
      }
    } else if (pairp(expr)) {
      const hd = head(expr);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
        return xalRetMentionsResultLoop(rem);
      } else {
        return xalRetMentionsResultLoop(cons(hd, cons(tail(expr), rem)));
      }
    } else {
      return xalRetMentionsResultLoop(rem);
    }
  }
}

/** Detects whether a candidate return refinement mentions `result` (skipping quoted datums). */
export function xalRetMentionsResultP(expr: unknown): unknown {
  return xalRetMentionsResultLoop([expr]);
}

/** Checks whether a 2-element return spec's second item starts with a known refinement predicate head. */
export function xalRetPredHeadP(p0: unknown): unknown {
  return (
    pairp(p0)
      ? (
        symbolp(head(p0))
          ? (() => {
            const s = stringDowncase(al_str(head(p0)));
            return (
              al_equal(s, "=") ||
              (
                al_equal(s, "<") ||
                (
                  al_equal(s, ">") ||
                  (
                    al_equal(s, "<=") ||
                    (
                      al_equal(s, ">=") ||
                      (
                        al_equal(s, "fx=") ||
                        (
                          al_equal(s, "fx<") ||
                          (
                            al_equal(s, "fx>") ||
                            (
                              al_equal(s, "fx<=") ||
                              (
                                al_equal(s, "fx>=") ||
                                (
                                  al_equal(s, "f64=") ||
                                  (
                                    al_equal(s, "f64<") ||
                                    (
                                      al_equal(s, "f64>") ||
                                      (
                                        al_equal(s, "f64<=") ||
                                        (
                                          al_equal(s, "f64>=") ||
                                          (
                                            al_equal(s, "and") ||
                                            (
                                              al_equal(s, "or") ||
                                              (
                                                al_equal(s, "not") ||
                                                (
                                                  al_equal(s, "eq") ||
                                                  (
                                                    al_equal(s, "equal") ||
                                                    (
                                                      al_equal(s, "null") ||
                                                      (
                                                        al_equal(s, "pairp") ||
                                                        (
                                                          al_equal(s, "vecp") ||
                                                          (
                                                            al_equal(s, "pvecp") ||
                                                            (
                                                              al_equal(s, "mapp") ||
                                                              (
                                                                al_equal(s, "pidp") ||
                                                                (al_equal(s, "numberp") || (al_equal(s, "stringp") || al_equal(s, "symbolp")))
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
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
          })()
          : null
      )
      : null
  );
}

/** Checks whether a list of type-parameter symbols contains a given lowercased name (e.g. `"result"`). */
export function xalTparamsHasNameP(tps: unknown, name: unknown): unknown {
  if ((tps === null)) {
    return null;
  } else if (al_equal(stringDowncase(al_str(head(tps))), name)) {
    return true;
  } else {
    return xalTparamsHasNameP(tail(tps), name);
  }
}

/**
 * Splits a return type `(ty pred)` into base type and postcondition exactly like the compiler's return splitter
 * (xa-split-ret-refinement-tp), so a refinement the compiler checks at runtime is never read as a type (V-03).
 */
export function xalSplitRetRefinementIn(rawret: unknown, tmap: unknown, epset: unknown, resIsTp: unknown): unknown {
  if ((pairp(rawret) && (xalProperListLen(rawret) === 2n))) {
    const t0 = head(rawret);
    const p0 = nth(1n, rawret);
    const mres = ((!al_truthy(resIsTp)) ? xalRetMentionsResultP(p0) : null);
    if ((!pairp(p0))) {
      return cons(rawret, null);
    } else if ((!symbolp(t0))) {
      return cons(t0, p0);
    } else {
      const ts = stringDowncase(al_str(t0));
      const ent = (((tmap === null) || (!tmap.has(t0))) ? null : (tmap.get(t0) ?? null));
      const nt = xalTmapEntryArity(ent);
      if ((al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple") ||
        al_equal(ts, "or"))) {
        return cons(rawret, null);
      } else if ((nt > 0n)) {
        if (((nt === 1n) &&
          (!al_truthy(mres)) &&
          pairp(ent) &&
          al_truthy((
            al_eq(head(ent), sym("eff"))
              ? xalFnEffSpecValidP(p0, epset)
              : xalTypeExprPWithEff(p0, tmap, epset, null, true)
          )))) {
          return cons(rawret, null);
        } else if (al_truthy(mres)) {
          return cons(t0, p0);
        } else {
          return cons(rawret, null);
        }
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid"))) {
        if (((!al_truthy(mres)) &&
          symbolp(head(p0)) &&
          al_equal(stringDowncase(al_str(head(p0))), "or") &&
          al_truthy(xalTypeExprPWithEff(p0, tmap, epset, null, true)))) {
          return cons(rawret, null);
        } else if ((al_truthy(mres) || al_truthy(xalRetPredHeadP(p0)))) {
          return cons(t0, p0);
        } else {
          return cons(rawret, null);
        }
      } else if (al_truthy(xalPackedVecBaseP(xalUnbangTypeStr(t0)))) {
        if ((al_truthy(mres) || al_truthy(xalRetPredHeadP(p0)))) {
          return cons(t0, p0);
        } else {
          return cons(rawret, null);
        }
      } else {
        return cons(t0, p0);
      }
    }
  } else {
    return cons(rawret, null);
  }
}

/** Strips leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` clauses from a function body. */
export function xalSplitContractsLoop(forms: unknown, reqsRev: unknown, ensRev: unknown, decsRev: unknown): unknown {
  if ((pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms))))) {
    const hd = stringDowncase(al_str(head(head(forms))));
    const tail_2 = tail(head(forms));
    if ((al_equal(hd, "requires") && al_truthy(xalProperListP(tail_2)))) {
      return xalSplitContractsLoop(tail(forms), xalRevAppend(tail_2, reqsRev), ensRev, decsRev);
    } else if ((al_equal(hd, "ensures") && al_truthy(xalProperListP(tail_2)))) {
      return xalSplitContractsLoop(tail(forms), reqsRev, xalRevAppend(tail_2, ensRev), decsRev);
    } else if ((al_equal(hd, "decreases") && al_truthy(xalProperListP(tail_2)))) {
      return xalSplitContractsLoop(tail(forms), reqsRev, ensRev, xalRevAppend(tail_2, decsRev));
    } else {
      return [reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms];
    }
  } else {
    return [reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms];
  }
}

/** Recognizes reserved type/declaration names forbidden as generic type parameters or type alias names. */
export function xalReservedTypeNameP(sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const s = xalUnbangTypeStr(sym_2);
    return al_or(
      xalKnownTypeSymP(sym_2),
      () => (
        al_equal(s, "?") ||
        (
          al_equal(s, "tuple") ||
          (
            al_equal(s, "future") ||
            (
              al_equal(s, "or") ||
              (
                al_equal(s, "&rest") ||
                (
                  al_equal(s, "values") ||
                  (
                    al_equal(s, "struct") ||
                    (
                      al_equal(s, "data") ||
                      (al_equal(s, "type") || (al_equal(s, "module") || al_equal(s, "import")))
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
 * Reserved names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not among
 * them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
 * shadows the builtin cleanly, exactly as the compiler, `alien-eval`, `alien-verify` and
 * `lib/semver.aln` expect. Generic type PARAMETER positions keep using `xal-reserved-type-name-p`
 * and so keep rejecting both names outright.
 */
export function xalDeclReservedTypeNameP(sym_2: unknown): unknown {
  return (
    al_truthy(xalReservedTypeNameP(sym_2))
      ? (() => {
        const s = xalUnbangTypeStr(sym_2);
        return al_bool((!(al_equal(s, "num") || al_equal(s, "number"))));
      })()
      : null
  );
}

/** Validates a generic type parameter symbol, rejecting constants, wildcards, capabilities, slashes, and builtin types. */
export function xalTparamSymValidP(tp: unknown): unknown {
  return (
    symbolp(tp)
      ? (
        (!(tp === null))
          ? (
            (!(al_eq(tp, true)))
              ? (
                (!(al_eq(tp, sym("_"))))
                  ? (() => {
                    const s = stringDowncase(al_str(tp));
                    return (
                      al_bool((al_len(s) > 0n)) &&
                      (
                        al_bool((!(al_at(s, 0n) === 33n))) &&
                        (
                          al_bool((xalLastSlashLoop(s, 0n, -1n) < 0n)) &&
                          al_bool((!al_truthy(xalReservedTypeNameP(tp))))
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
  );
}

/** Validates a generic function header parameter list, partitioning value type params from `!e` effect params. */
export function xalParseDefunTparamsChecked(tps: unknown, nstr: unknown, seenTp: unknown, seenEp: unknown, tacc: unknown, eacc: unknown): unknown {
  if ((tps === null)) {
    return cons(true, cons(reverse(tacc), reverse(eacc)));
  } else if ((!pairp(tps))) {
    return cons(null, ("Type error: malformed type parameter list in " + nstr));
  } else {
    const tp = head(tps);
    if (al_truthy(xalTparamSymValidP(tp))) {
      const low = stringDowncase(al_str(tp));
      if (seenTp.has(low)) {
        return cons(null, ("Type error: duplicate type parameter " + low + " in " + nstr));
      } else {
        return xalParseDefunTparamsChecked(tail(tps), nstr, mapPut(seenTp, low, true), seenEp, cons(tp, tacc), eacc);
      }
    } else if (al_truthy(xalEffVarSymP(tp))) {
      const low = stringDowncase(al_str(tp));
      if (seenEp.has(low)) {
        return cons(null, ("Type error: duplicate effect parameter " + low + " in " + nstr));
      } else {
        return xalParseDefunTparamsChecked(tail(tps), nstr, seenTp, mapPut(seenEp, low, true), tacc, cons(tp, eacc));
      }
    } else {
      return cons(null, ("Type error: invalid type parameter " + al_str(tp) + " in " + nstr));
    }
  }
}

/** Parses a plain `name` or generic `(name a !e ...)` function header into `(t . (vec name tparams eparams))` or `(nil . "Type error: ...")`. */
export function xalParseDefunHeaderChecked(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true))))) {
    return cons(true, [hdr, null, null]);
  } else if (pairp(hdr)) {
    if ((!al_truthy(xalProperListP(hdr)))) {
      return cons(null, ("Type error: malformed function header " + formatSexp(hdr)));
    } else {
      const fn = head(hdr);
      if (((!symbolp(fn)) || (fn === null) || al_eq(fn, true))) {
        return cons(null, ("Type error: invalid function name in header " + formatSexp(hdr)));
      } else if ((tail(hdr) === null)) {
        return cons(null, ("Type error: generic function " + al_str(fn) + " expects at least 1 type parameter"));
      } else {
        return xalLetOk((te(xalParseDefunTparamsChecked(tail(hdr), al_str(fn), new Map(), new Map(), null, null)))(), cons(true, [fn, head(te), tail(te)]));
      }
    }
  } else {
    return cons(null, ("Type error: invalid function name " + formatSexp(hdr)));
  }
}

/** Parses a plain `Alias` or generic `(Alias tp1 !e ...)` type alias header, returning `(t . (vec name all-params tparams eparams))`. */
export function xalParseTypeAliasHeaderChecked(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true))) && (!(al_eq(hdr, sym("_")))))) {
    const s = stringDowncase(al_str(hdr));
    if (((al_len(s) === 0n) || (al_at(s, 0n) === 33n) || al_truthy(xalDeclReservedTypeNameP(hdr)))) {
      return cons(null, ("Type error: invalid type alias name " + al_str(hdr)));
    } else {
      return cons(true, [hdr, null, null, null]);
    }
  } else if (pairp(hdr)) {
    if ((!al_truthy(xalProperListP(hdr)))) {
      return cons(null, ("Type error: malformed type alias header " + formatSexp(hdr)));
    } else {
      const nm = head(hdr);
      if (((!symbolp(nm)) ||
        (nm === null) ||
        al_eq(nm, true) ||
        al_eq(nm, sym("_")) ||
        al_truthy((() => {
          const s = stringDowncase(al_str(nm));
          return ((al_len(s) === 0n) ? true : ((al_at(s, 0n) === 33n) ? true : xalDeclReservedTypeNameP(nm)));
        })()))) {
        return cons(null, ("Type error: invalid type alias name " + formatSexp(nm)));
      } else if ((tail(hdr) === null)) {
        return cons(null, ("Type error: generic type alias " + al_str(nm) + " expects at least 1 type parameter"));
      } else {
        return xalLetOk((te(xalParseDefunTparamsChecked(tail(hdr), al_str(nm), new Map(), new Map(), null, null)))(), cons(true, [nm, tail(hdr), head(te), tail(te)]));
      }
    }
  } else {
    return cons(null, ("Type error: invalid type alias header " + formatSexp(hdr)));
  }
}

/** Returns nil or (vec nm params body ptypes ret-ty has-t reqs ens decs cap-mode cap-err cap-spec tparams eparams has-rest rest-name rest-ty) */
export function xalParseDefunFormWith(f: unknown, tmap: unknown): unknown {
  if ((pairp(f) &&
    (al_truthy(xalnTagP(f, sym("defun"))) ||
      al_truthy(xalnTagP(f, sym("defun-local"))) ||
      al_truthy(xalnTagP(f, sym("def"))) ||
      al_truthy(xalnTagP(f, sym("def-")))) &&
    (xalProperListLen(f) >= 4n))) {
    return xalLetOkNil(hdr(xalParseDefunHeaderChecked(head(tail(f))))(info(xalParseParamListWith(nth(2n, f), true))), (() => {
      const fnm = al_at(hdr, 0n);
      const tparams = al_at(hdr, 1n);
      const eparams = al_at(hdr, 2n);
      const epset = ((eparams === null) ? null : xalModStrListToMap(eparams, new Map()));
      const tmap2 = ((tparams === null) ? tmap : xalTmapWithTparams(((tmap === null) ? new Map() : tmap), tparams));
      const params = al_at(info, 0n);
      const ptypes = al_at(info, 1n);
      const hasPt = al_at(info, 2n);
      const preqs = al_at(info, 3n);
      const hasRest = al_at(info, 4n);
      const restName = al_at(info, 5n);
      const restTy = al_at(info, 6n);
      const after = tail(tail(tail(f)));
      if ((pairp(after) && al_truthy(xalArrowSymP(head(after))))) {
        if ((xalProperListLen(after) >= 3n)) {
          const rr = xalSplitRetRefinementIn(head(tail(after)), tmap2, epset, xalTparamsHasNameP(tparams, "result"));
          const retTy = head(rr);
          const retPred = tail(rr);
          const rest1 = tail(tail(after));
          const hascap = (pairp(rest1) ? xalCapFormP(head(rest1)) : null);
          if ((al_truthy(hascap) && (tail(rest1) === null))) {
            return null;
          } else {
            const cvec = (al_truthy(hascap) ? xalParseFnCapSpecWith(head(rest1), epset) : [sym("pure"), null, ""]);
            const bforms = (al_truthy(hascap) ? tail(rest1) : rest1);
            const cinfo = xalSplitContractsLoop(bforms, null, null, null);
            const reqs = xalAppendFast(preqs, al_at(cinfo, 0n));
            const ens = ((retPred === null) ? al_at(cinfo, 1n) : cons(retPred, al_at(cinfo, 1n)));
            return [
              fnm,
              params,
              al_at(cinfo, 3n),
              ptypes,
              retTy,
              true,
              reqs,
              ens,
              al_at(cinfo, 2n),
              al_at(cvec, 0n),
              al_at(cvec, 1n),
              al_at(cvec, 2n),
              tparams,
              eparams,
              hasRest,
              restName,
              restTy
            ];
          }
        } else {
          return null;
        }
      } else {
        const hascap = (pairp(after) ? xalCapFormP(head(after)) : null);
        if ((al_truthy(hascap) && (tail(after) === null))) {
          return null;
        } else {
          const cvec = (al_truthy(hascap) ? xalParseFnCapSpecWith(head(after), epset) : [sym("pure"), null, ""]);
          const bforms = (al_truthy(hascap) ? tail(after) : after);
          const cinfo = xalSplitContractsLoop(bforms, null, null, null);
          const reqs = xalAppendFast(preqs, al_at(cinfo, 0n));
          return [
            fnm,
            params,
            al_at(cinfo, 3n),
            ptypes,
            null,
            hasPt,
            reqs,
            al_at(cinfo, 1n),
            al_at(cinfo, 2n),
            al_at(cvec, 0n),
            al_at(cvec, 1n),
            al_at(cvec, 2n),
            tparams,
            eparams,
            hasRest,
            restName,
            restTy
          ];
        }
      }
    })());
  } else {
    return null;
  }
}

/** Validates a struct or data declaration name, rejecting nil, t, `_`, empty symbols, `!`-prefixed names, and reserved type names. */
export function xalTypeDeclNameValidP(nm: unknown): unknown {
  return (
    symbolp(nm)
      ? (
        (!(nm === null))
          ? (
            (!(al_eq(nm, true)))
              ? (
                (!(al_eq(nm, sym("_"))))
                  ? (() => {
                    const s = stringDowncase(al_str(nm));
                    return (
                      al_bool((al_len(s) > 0n)) &&
                      (al_bool((!(al_at(s, 0n) === 33n))) && al_bool((!al_truthy(xalDeclReservedTypeNameP(nm)))))
                    );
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

/** Parses a struct or data header (`Name` or `(Name T1 !e ...)`) into `(vec name all-params tparams eparams)` or nil. */
export function xalParseTypeHeader(hdr: unknown): unknown {
  if (al_truthy(xalTypeDeclNameValidP(hdr))) {
    return [hdr, null, null, null];
  } else if ((pairp(hdr) &&
    al_truthy(xalProperListP(hdr)) &&
    (xalProperListLen(hdr) >= 2n) &&
    al_truthy(xalTypeDeclNameValidP(head(hdr))))) {
    const te = xalParseDefunTparamsChecked(tail(hdr), al_str(head(hdr)), new Map(), new Map(), null, null);
    if (al_truthy(head(te))) {
      return [head(hdr), tail(hdr), head(tail(te)), tail(tail(te))];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Pre-scans top-level struct/data forms to map each user type name to its generic param-kind entry. */
export function xalCollectTypeNamesLoop(forms: readonly unknown[], tmap: XalSymAnyUMap): XalSymAnyUMap {
  if ((forms === null)) {
    return tmap;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      (al_truthy(xalnTagP(f, sym("defstruct"))) ||
        al_truthy(xalnTagP(f, sym("struct"))) ||
        al_truthy(xalnTagP(f, sym("data")))) &&
      (xalProperListLen(f) >= 2n))) {
      const hdr = xalParseTypeHeader(head(tail(f)));
      if ((!(hdr === null))) {
        return xalCollectTypeNamesLoop(tail(forms), mapPut(tmap, al_at(hdr, 0n), xalTmapEntryFromParams(al_at(hdr, 1n))));
      } else {
        return xalCollectTypeNamesLoop(tail(forms), tmap);
      }
    } else {
      return xalCollectTypeNamesLoop(tail(forms), tmap);
    }
  }
}

/** Normalizes both parenthesized `((x i64) (y i64))` and flat `(x i64) (y i64)` defstruct field lists. */
export function xalDefstructRawFieldsWith(r2: unknown, tmap: unknown, tparams: unknown): unknown {
  if ((r2 === null)) {
    return null;
  } else if (((tail(r2) === null) && ((head(r2) === null) || pairp(head(r2))))) {
    const f0 = head(r2);
    if ((f0 === null)) {
      return null;
    } else if ((symbolp(head(f0)) &&
      pairp(tail(f0)) &&
      (tail(tail(f0)) === null) &&
      (al_truthy(xalKnownTypeSymP(head(tail(f0)))) ||
        al_truthy(xalSymBangP(head(tail(f0)))) ||
        al_truthy(xalReservedTypeNameP(head(tail(f0)))) ||
        pairp(head(tail(f0))) ||
        (symbolp(head(tail(f0))) && (xalLastSlashLoop(al_str(head(tail(f0))), 0n, -1n) >= 0n)) ||
        ((!(tparams === null)) && (!(member(head(tail(f0)), tparams) === null))) ||
        ((!(tmap === null)) && tmap.has(head(tail(f0))))))) {
      return [f0];
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/** Returns nil or (vec sname fields ftypes has-t tparams eparams all-params) */
export function xalParseDefstructFormWith(f: unknown, tmap: unknown): unknown {
  if ((pairp(f) &&
    (al_truthy(xalnTagP(f, sym("defstruct"))) || al_truthy(xalnTagP(f, sym("struct")))) &&
    (xalProperListLen(f) >= 2n))) {
    const hdr = xalParseTypeHeader(head(tail(f)));
    if ((hdr === null)) {
      return null;
    } else {
      const sn = al_at(hdr, 0n);
      const allParams = al_at(hdr, 1n);
      const tparams = al_at(hdr, 2n);
      const eparams = al_at(hdr, 3n);
      const r2 = tail(tail(f));
      const raw = xalDefstructRawFieldsWith(r2, tmap, tparams);
      const ntSr = xalT21aParseNtStruct(sn, raw, tparams, eparams, allParams);
      if ((!(ntSr === null))) {
        return ntSr;
      } else {
        const pres = xalParseParamList(raw);
        if (((head(pres) === null) || (!(al_at(tail(pres), 3n) === null)))) {
          return null;
        } else {
          const info = tail(pres);
          const hasT = al_or(al_at(info, 2n), () => al_bool((!(allParams === null))));
          return [sn, al_at(info, 0n), al_at(info, 1n), hasT, tparams, eparams, allParams];
        }
      }
    }
  } else {
    return null;
  }
}

/** Returns nil or (vec vname fields ftypes) */
export function xalParseDataVariant(v: unknown): unknown {
  if ((symbolp(v) && (!(al_eq(v, true))))) {
    return [v, null, null];
  } else if ((pairp(v) && al_truthy(xalProperListP(v)) && symbolp(head(v)))) {
    const pres = xalParseParamList(tail(v));
    if (((head(pres) === null) || (!(al_at(tail(pres), 3n) === null)))) {
      return null;
    } else {
      const info = tail(pres);
      return [head(v), al_at(info, 0n), al_at(info, 1n)];
    }
  } else {
    return null;
  }
}

/** Parses all variant clauses of a `data` ADT declaration into variant descriptor vectors. */
export function xalParseDataVariantsLoop(vs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return cons(true, reverse(acc));
  } else {
    const vr = xalParseDataVariant(head(vs));
    if ((vr === null)) {
      return cons(null, null);
    } else {
      return xalParseDataVariantsLoop(tail(vs), cons(vr, acc));
    }
  }
}

/** Returns nil or (vec tname variants tparams eparams all-params) where each variant is (vec vname fields ftypes) */
export function xalParseDataForm(f: unknown): unknown {
  if ((pairp(f) && al_truthy(xalnTagP(f, sym("data"))) && (xalProperListLen(f) >= 2n))) {
    const hdr = xalParseTypeHeader(head(tail(f)));
    if ((hdr === null)) {
      return null;
    } else {
      return xalLetOkNil((vres(xalParseDataVariantsLoop(tail(tail(f)), null)))(), [al_at(hdr, 0n), vres, al_at(hdr, 2n), al_at(hdr, 3n), al_at(hdr, 1n)]);
    }
  } else {
    return null;
  }
}

/** Finds the index of the final `/` byte in a module-qualified identifier string. */
export function xalLastSlashLoop(s: string, i: bigint, last: bigint): bigint {
  if ((i >= al_len(s))) {
    return last;
  } else {
    return xalLastSlashLoop(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Splits 'mod/name -> (cons "mod/" "name"), 'name -> (cons "" "name") */
export function xalModSplitPrefix(sym_2: unknown): XalStrPair {
  const s = al_str(sym_2);
  const sl = xalLastSlashLoop(s, 0n, -1n);
  if ((sl < 0n)) {
    return cons("", s);
  } else {
    return cons(al_sub(s, 0n, al_wrap((sl + 1n))), al_sub(s, al_wrap((sl + 1n)), al_len(s)));
  }
}

/** Interns a freshly sliced copy of a string as a permanent symbol safe across arena lifetimes. */
export function xalSymPerm(s: string): string {
  return stringToSymbol(al_sub(s, 0n, al_len(s)));
}

/** Synthesizes the module-preserving constructor symbol `mod/make-Name` for a struct. */
export function xalStructOpSymMake(sn: unknown): unknown {
  const sp = xalModSplitPrefix(sn);
  return xalSymPerm((head(sp) + "make-" + tail(sp)));
}

/** Synthesizes the module-preserving predicate symbol `mod/Name-p` for a struct. */
export function xalStructOpSymPred(sn: unknown): unknown {
  const sp = xalModSplitPrefix(sn);
  return xalSymPerm((head(sp) + tail(sp) + "-p"));
}

/** Synthesizes the module-preserving field accessor symbol `mod/Name-field` for a struct. */
export function xalStructOpSymGet(sn: unknown, fn: unknown): unknown {
  const sp = xalModSplitPrefix(sn);
  return xalSymPerm((head(sp) + tail(sp) + "-" + al_str(fn)));
}

/** Synthesizes the module-preserving functional updater symbol `mod/Name-with-field` for a struct. */
export function xalStructOpSymSet(sn: unknown, fn: unknown): unknown {
  const sp = xalModSplitPrefix(sn);
  return xalSymPerm((head(sp) + tail(sp) + "-with-" + al_str(fn)));
}

/** Registers all generated field getter and `-with-` setter symbols of a struct as allowed pure ops. */
export function xalAllowStructFields(sn: unknown, fields: unknown, allowed: unknown): unknown {
  if ((fields === null)) {
    return allowed;
  } else {
    const fn = head(fields);
    const m1 = mapPut(allowed, xalStructOpSymGet(sn, fn), true);
    const m2 = mapPut(m1, xalStructOpSymSet(sn, fn), true);
    return xalAllowStructFields(sn, tail(fields), m2);
  }
}

/** Registers all constructor symbols of a `data` declaration as allowed pure ops. */
export function xalAllowDataVariants(vs: unknown, allowed: unknown): unknown {
  if ((vs === null)) {
    return allowed;
  } else {
    return xalAllowDataVariants(tail(vs), mapPut(allowed, al_at(head(vs), 0n), true));
  }
}

/** Partitions top-level declarations into pure callable symbols (functions/structs/variants) and effectful fns. */
export function xalCollectAllowedOpsLoop(forms: unknown, tmap: unknown, allowed: unknown, effects: unknown, parsed: unknown): unknown {
  if ((forms === null)) {
    return [allowed, effects, reverse(parsed)];
  } else {
    const f = head(forms);
    const drec = xalParseDefunFormWith(f, tmap);
    const srec = ((drec === null) ? xalParseDefstructFormWith(f, tmap) : null);
    const darec = (((drec === null) && (srec === null)) ? xalParseDataForm(f) : null);
    if ((!(drec === null))) {
      const pitem = [sym("defun"), f, drec];
      if (al_eq(al_at(drec, 9n), sym("effect"))) {
        return xalCollectAllowedOpsLoop(tail(forms), tmap, allowed, mapPut(effects, al_at(drec, 0n), al_at(drec, 11n)), cons(pitem, parsed));
      } else {
        return xalCollectAllowedOpsLoop(tail(forms), tmap, mapPut(allowed, al_at(drec, 0n), true), effects, cons(pitem, parsed));
      }
    } else if ((!(srec === null))) {
      const sn = al_at(srec, 0n);
      const m1 = mapPut(allowed, xalStructOpSymMake(sn), true);
      const m2 = mapPut(m1, xalStructOpSymPred(sn), true);
      const m3 = xalAllowStructFields(sn, al_at(srec, 1n), m2);
      return xalCollectAllowedOpsLoop(tail(forms), tmap, m3, effects, cons([sym("struct"), f, srec], parsed));
    } else if ((!(darec === null))) {
      return xalCollectAllowedOpsLoop(tail(forms), tmap, xalAllowDataVariants(al_at(darec, 1n), allowed), effects, cons([sym("data"), f, darec], parsed));
    } else if ((pairp(f) &&
      al_truthy(xalnTagP(f, sym("extern-c"))) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))))) {
      return xalCollectAllowedOpsLoop(tail(forms), tmap, allowed, mapPut(effects, head(tail(f)), "!ffi"), cons([sym("other"), f, null], parsed));
    } else {
      return xalCollectAllowedOpsLoop(tail(forms), tmap, allowed, effects, cons([sym("other"), f, null], parsed));
    }
  }
}

/** Populate the ADT variant-constructor map from already-parsed `'data` entries so purity checks recognize constructors without re-parsing. */
export function xalCollectVmapFromParsed(parsed: readonly unknown[], acc: XalSymAnyUMap): XalSymAnyUMap {
  if ((parsed === null)) {
    return acc;
  } else {
    const it = head(parsed);
    if (al_eq(al_at(it, 0n), sym("data"))) {
      const darec = al_at(it, 2n);
      return xalCollectVmapFromParsed(tail(parsed), xalRegVariantsLoop(al_at(darec, 0n), al_at(darec, 1n), al_at(darec, 2n), acc));
    } else {
      return xalCollectVmapFromParsed(tail(parsed), acc);
    }
  }
}

/** Extends a type-arity map with generic type parameter symbols bound at arity 0. */
export function xalTmapWithTparams(tmap: unknown, tps: unknown): unknown {
  if ((tps === null)) {
    return tmap;
  } else {
    return xalTmapWithTparams(mapPut(tmap, head(tps), 0n), tail(tps));
  }
}

/** Validates a list of optional type expressions under declared effect vars with explicit `!` and `in-arg` control. */
export function xalCheckOptTypesValidEffP(tys: unknown, tmap: unknown, epset: unknown, allowBang: unknown, inArg: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if (((head(tys) === null) ||
    al_truthy(xalTypeExprPWithEff(head(tys), tmap, epset, allowBang, inArg)))) {
    return xalCheckOptTypesValidEffP(tail(tys), tmap, epset, allowBang, inArg);
  } else {
    return null;
  }
}

/** Validates all field type annotations across every variant of a parsed data declaration under declared effect vars (rejecting `!` fields). */
export function xalCheckVariantsTypesValidEffP(vs: unknown, tmap: unknown, epset: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if (al_truthy(xalCheckOptTypesValidEffP(al_at(head(vs), 2n), tmap, epset, null, null))) {
    return xalCheckVariantsTypesValidEffP(tail(vs), tmap, epset);
  } else {
    return null;
  }
}

/** Collects all type parameters declared by generic structs and data types into tmap for defun signature validation. */
export function xalCollectAllTparamsTmap(parsed: unknown, tmap: unknown): unknown {
  if ((parsed === null)) {
    return tmap;
  } else {
    const it = head(parsed);
    const tag = al_at(it, 0n);
    if (al_eq(tag, sym("struct"))) {
      return xalCollectAllTparamsTmap(tail(parsed), xalTmapWithTparams(tmap, al_at(al_at(it, 2n), 4n)));
    } else if (al_eq(tag, sym("data"))) {
      return xalCollectAllTparamsTmap(tail(parsed), xalTmapWithTparams(tmap, al_at(al_at(it, 2n), 2n)));
    } else {
      return xalCollectAllTparamsTmap(tail(parsed), tmap);
    }
  }
}

/** Builds an identity substitution map `{tp -> tp, "!e" -> !e}` so active generic type and effect parameters shadow globals. */
export function xalTaIdSubst(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    const p = head(tps);
    if (al_truthy(xalEffVarSymP(p))) {
      return xalTaIdSubst(tail(tps), mapPut(acc, stringDowncase(al_str(p)), p));
    } else {
      return xalTaIdSubst(tail(tps), mapPut(acc, p, p));
    }
  }
}

/** Zips alias type and effect parameters with expanded argument values into a substitution map. */
export function xalTaBindSubst(tps: unknown, args: unknown, acc: unknown): unknown {
  if (((tps === null) || (args === null))) {
    return acc;
  } else {
    const p = head(tps);
    if (al_truthy(xalEffVarSymP(p))) {
      return xalTaBindSubst(tail(tps), tail(args), mapPut(acc, stringDowncase(al_str(p)), head(args)));
    } else {
      return xalTaBindSubst(tail(tps), tail(args), mapPut(acc, p, head(args)));
    }
  }
}

/** Substitutes effect variables across elements of a parenthesized effect list, flattening nested lists and dropping pure identities. */
// local
function xalTaSubstEffList(xs: unknown, subst: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((acc === null)) {
      return null;
    } else {
      return reverse(acc);
    }
  } else {
    const sv = xalTaSubstEff(head(xs), subst);
    if (((sv === null) || (symbolp(sv) && al_equal(stringDowncase(al_str(sv)), "!pure")))) {
      return xalTaSubstEffList(tail(xs), subst, acc);
    } else if ((pairp(sv) && al_truthy(xalProperListP(sv)))) {
      return xalTaSubstEffList(tail(xs), subst, xalRevAppend(reverse(sv), acc));
    } else {
      return xalTaSubstEffList(tail(xs), subst, cons(sv, acc));
    }
  }
}

/** Substitutes bound effect variables inside an effect specifier (`()`, `!pure`, `!cap`, `!e`, or `(!c1 !e ...)`). */
// local
function xalTaSubstEff(eff: unknown, subst: unknown): unknown {
  if ((eff === null)) {
    return null;
  } else if (symbolp(eff)) {
    const low = stringDowncase(al_str(eff));
    if (((!(subst === null)) && subst.has(low))) {
      return (subst.get(low) ?? null);
    } else {
      return eff;
    }
  } else if ((pairp(eff) && al_truthy(xalProperListP(eff)))) {
    return xalTaSubstEffList(eff, subst, null);
  } else {
    return eff;
  }
}

/** Charges the node count of a substituted type tree against the expansion budget, returning -1 on exhaustion. */
export function xalTaChargeSize(stk: unknown, budget: unknown): unknown {
  if ((budget < 0n)) {
    return -1n;
  } else if ((stk === null)) {
    return budget;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      return xalTaChargeSize(cons(head(x), cons(tail(x), rem)), al_wrap((budget - 1n)));
    } else {
      return xalTaChargeSize(rem, al_wrap((budget - 1n)));
    }
  }
}

/** Expands positional type and effect arguments according to a declaration's `'type`/`'eff` kind list under a shared budget. */
// local
function xalTaExpandAppArgsBudget(args: unknown, kinds: unknown, taenv: unknown, subst: unknown, active: unknown, depth: unknown, budget: unknown, acc: unknown): unknown {
  if (((args === null) || (kinds === null))) {
    return cons(true, cons(reverse(acc), budget));
  } else if (al_eq(head(kinds), sym("eff"))) {
    const raw = head(args);
    if ((!al_truthy(xalFnEffSpecShapeP(raw)))) {
      return cons(null, ("Type error: invalid effect argument " + formatSexp(raw)));
    } else {
      const se = xalTaSubstEff(raw, subst);
      const b2 = xalTaChargeSize([se], budget);
      if ((b2 < 0n)) {
        return cons(null, "Type error: type alias expansion limit exceeded");
      } else {
        return xalTaExpandAppArgsBudget(tail(args), tail(kinds), taenv, subst, active, depth, b2, cons(se, acc));
      }
    }
  } else {
    return xalLetOk((er(xalTaExpandTypeBudget(head(args), taenv, subst, active, depth, budget)))(), xalTaExpandAppArgsBudget(tail(args), tail(kinds), taenv, subst, active, depth, tail(er), cons(head(er), acc)));
  }
}

/** Expands type aliases across a list of type expressions while threading the remaining expansion budget. */
export function xalTaExpandTypeListBudget(xs: unknown, amap: unknown, subst: unknown, active: unknown, depth: unknown, budget: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, cons(reverse(acc), budget));
  } else {
    return xalLetOk((er(xalTaExpandTypeBudget(head(xs), amap, subst, active, depth, budget)))(), xalTaExpandTypeListBudget(tail(xs), amap, subst, active, depth, tail(er), cons(head(er), acc)));
  }
}

/** Wraps a type in `(? ...)` while collapsing idempotent `(? (? T))` to `(? T)`. */
export function xalTaMakeOpt(inner: unknown): unknown {
  if ((pairp(inner) &&
    al_truthy(xalProperListP(inner)) &&
    symbolp(head(inner)) &&
    al_equal(stringDowncase(al_str(head(inner))), "?") &&
    (xalProperListLen(tail(inner)) === 1n))) {
    return inner;
  } else {
    return [sym("?"), inner];
  }
}

/** Canonicalizes built-in primitive type synonym symbols (int/fixnum -> i64, string -> str, etc.) for union deduplication. */
export function xalCanonPrimSym(s: unknown): unknown {
  const low = stringDowncase(al_str(s));
  if ((al_equal(low, "i64") || al_equal(low, "fixnum"))) {
    return sym("i64");
  } else if ((al_equal(low, "int") || al_equal(low, "integer"))) {
    return sym("int");
  } else if ((al_equal(low, "num") || al_equal(low, "number"))) {
    return sym("num");
  } else if ((al_equal(low, "f64") || al_equal(low, "float"))) {
    return sym("f64");
  } else if ((al_equal(low, "bool") || al_equal(low, "boolean"))) {
    return sym("bool");
  } else if ((al_equal(low, "str") || al_equal(low, "string"))) {
    return sym("str");
  } else if ((al_equal(low, "sym") || al_equal(low, "symbol"))) {
    return sym("sym");
  } else if ((al_equal(low, "vec") || al_equal(low, "vector"))) {
    return sym("vec");
  } else if ((al_equal(low, "fn") || al_equal(low, "function"))) {
    return sym("fn");
  } else if ((al_equal(low, "any") || al_equal(low, "val"))) {
    return sym("any");
  } else if (al_equal(low, "list")) {
    return sym("list");
  } else if (al_equal(low, "pair")) {
    return sym("pair");
  } else if (al_equal(low, "map")) {
    return sym("map");
  } else if (al_equal(low, "pvec")) {
    return sym("pvec");
  } else if (al_equal(low, "pid")) {
    return sym("pid");
  } else if (al_equal(low, "tuple")) {
    return sym("tuple");
  } else if (al_equal(low, "or")) {
    return sym("or");
  } else if (al_equal(low, "?")) {
    return sym("?");
  } else if (al_equal(low, "i64-vec")) {
    return sym("i64-vec");
  } else if (al_equal(low, "f64-vec")) {
    return sym("f64-vec");
  } else if (al_equal(low, "f32-vec")) {
    return sym("f32-vec");
  } else if (al_equal(low, "i32-vec")) {
    return sym("i32-vec");
  } else if (al_equal(low, "u8-vec")) {
    return sym("u8-vec");
  } else {
    return s;
  }
}

/** Recursively canonicalizes built-in primitive type synonyms across a list of type expressions. */
export function xalCanonPrimTypeList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalCanonPrimTypeList(tail(xs), cons(xalCanonPrimTypeExpr(head(xs)), acc));
  }
}

/** Recursively canonicalizes primitive type synonyms inside a type expression for union member deduplication. */
export function xalCanonPrimTypeExpr(ty: unknown): unknown {
  if (((ty === null) || al_eq(ty, true))) {
    return ty;
  } else if (symbolp(ty)) {
    return xalCanonPrimSym(ty);
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    const hd = head(ty);
    const hs = stringDowncase(al_str(hd));
    const n = xalProperListLen(ty);
    if (al_equal(hs, "struct")) {
      return ty;
    } else if (((al_equal(hs, "fn") || al_equal(hs, "function")) &&
      ((n === 3n) || (n === 4n)) &&
      al_truthy(xalProperListP(head(tail(ty)))))) {
      const ps = xalCanonPrimTypeList(head(tail(ty)), null);
      const rt = xalCanonPrimTypeExpr(nth(2n, ty));
      if ((n === 4n)) {
        return [sym("fn"), ps, rt, nth(3n, ty)];
      } else {
        return [sym("fn"), ps, rt];
      }
    } else {
      return cons(xalCanonPrimSym(hd), xalCanonPrimTypeList(tail(ty), null));
    }
  } else {
    return ty;
  }
}

/** Checks structural membership of a canonicalized type expression in a list. */
export function xalTypeMemberP(ty: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(ty, head(xs))) {
    return true;
  } else {
    return xalTypeMemberP(ty, tail(xs));
  }
}

/** Detects top-level `!unique` type forms (bare `!vec` or compound `(!vec T)` / `(!map K V)`) forbidden in unions. */
export function xalTypeIsUniqueP(ty: unknown): unknown {
  if (symbolp(ty)) {
    return ((!(ty === null)) ? ((!(al_eq(ty, true))) ? xalSymBangP(ty) : null) : null);
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return xalSymBangP(head(ty));
  } else {
    return null;
  }
}

/** Flattens nested `(or ...)` and `(? T)`, rejects `!unique`/`t`/`_`/`(values ...)`, canonicalizes synonyms, and deduplicates members. */
export function xalTaFlattenOr(xs: unknown, nonNilRev: unknown, hasNil: unknown): unknown {
  if ((xs === null)) {
    return cons(true, cons(hasNil, reverse(nonNilRev)));
  } else {
    const m = head(xs);
    if ((m === null)) {
      return xalTaFlattenOr(tail(xs), nonNilRev, true);
    } else if ((al_eq(m, true) || al_eq(m, sym("_")))) {
      return cons(null, ("Type error: invalid member " + al_str(m) + " in union type or"));
    } else if (al_truthy(xalTypeIsUniqueP(m))) {
      return cons(null, ("Type error: unique '!' type is not allowed inside (or ...) union: " + formatSexp(m)));
    } else if ((pairp(m) &&
      al_truthy(xalProperListP(m)) &&
      symbolp(head(m)) &&
      (!(head(m) === null)) &&
      (!al_truthy(xalSymBangP(head(m)))) &&
      al_equal(stringDowncase(al_str(head(m))), "values"))) {
      return cons(null, "Type error: (values ...) is not allowed inside (or ...) union");
    } else if ((pairp(m) &&
      al_truthy(xalProperListP(m)) &&
      symbolp(head(m)) &&
      (!(head(m) === null)) &&
      (!al_truthy(xalSymBangP(head(m)))) &&
      al_equal(stringDowncase(al_str(head(m))), "or"))) {
      return xalTaFlattenOr(xalAppendFast(tail(m), tail(xs)), nonNilRev, hasNil);
    } else if ((pairp(m) &&
      al_truthy(xalProperListP(m)) &&
      (xalProperListLen(m) === 2n) &&
      symbolp(head(m)) &&
      (!(head(m) === null)) &&
      (!al_truthy(xalSymBangP(head(m)))) &&
      al_equal(stringDowncase(al_str(head(m))), "?"))) {
      return xalTaFlattenOr(cons(head(tail(m)), tail(xs)), nonNilRev, true);
    } else {
      const cm = xalCanonPrimTypeExpr(m);
      if (al_truthy(xalTypeMemberP(cm, nonNilRev))) {
        return xalTaFlattenOr(tail(xs), nonNilRev, hasNil);
      } else {
        return xalTaFlattenOr(tail(xs), cons(cm, nonNilRev), hasNil);
      }
    }
  }
}

