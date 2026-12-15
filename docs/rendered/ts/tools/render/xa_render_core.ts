// [Alien pure view (ts) | 202 fns, 0 structs | 7 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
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

/** Hygienic 3-way language dispatch (evaluates lang once): py | js/ts | rust. */
// macro
export function xarLangCase(lang: unknown, pyExpr: unknown, jsExpr: unknown, rsExpr: unknown): unknown {
  return [sym("let"), [[sym("lang#"), lang]], [sym("if"), [sym("equal"), sym("lang#"), "py"], pyExpr, [sym("if"), [sym("or"), [sym("equal"), sym("lang#"), "js"], [sym("equal"), sym("lang#"), "ts"]], jsExpr, rsExpr]]];
}

/**
 * Discovered pure macro (via alien-fmt --discover-macros)
 * Two-way string-equality shorthand used across dispatch checks to avoid repeating `equal`.
 */
// macro
export function xarStrEq2(x: unknown, a: unknown, b: unknown): unknown {
  return [sym("or"), [sym("equal"), x, a], [sym("equal"), x, b]];
}

/** Flush the pending source span [seg, i) of a byte-slicing scanner onto its reversed output list. */
// macro
export function xarCoreMFlush(s: unknown, seg: unknown, i: unknown, acc: unknown): unknown {
  return [sym("if"), [sym("fx>"), i, seg], [sym("cons"), [sym("sub"), s, seg, i], acc], acc];
}

/** Hygienic multi-substring assertion helper (evaluates hay once). */
// macro
export function xarHasAllIn(h: unknown, ...needles: readonly unknown[]): unknown {
  if ((needles === null)) {
    return [sym("not"), null];
  } else if ((tail(needles) === null)) {
    return [sym("xar-str-contains-p"), h, head(needles)];
  } else {
    return [sym("and"), [sym("xar-str-contains-p"), h, head(needles)], [sym("xar-has-all-in"), h, ...tail(needles)]];
  }
}

/** Evaluate the haystack once and assert that every listed substring appears in it. */
// macro
export function xarHasAll(hay: unknown, ...needles: readonly unknown[]): unknown {
  if ((needles === null)) {
    return [sym("progn"), hay, [sym("not"), null]];
  } else {
    return [sym("let"), [[sym("h#"), hay]], [sym("xar-has-all-in"), sym("h#"), ...needles]];
  }
}

/** Self-test parse-and-report wrapper (single-eval, 0-body safe). */
// macro
export function xarWithParsed(label: unknown, formsVar: unknown, srcExpr: unknown, ...body: readonly unknown[]): unknown {
  const bforms = ((body === null) ? [null] : body);
  return [sym("let"), [[sym("lbl#"), label], [sym("pres#"), [sym("xar-parse-lisp"), srcExpr]]], [sym("if"), [sym("null"), [sym("car"), sym("pres#")]], [sym("xar-st-report"), sym("lbl#"), null, [sym("cdr"), sym("pres#")]], [sym("let"), [[formsVar, [sym("cdr"), sym("pres#")]]], ...bforms]]];
}

/** Write rendered py/js to temp dir, validate with python3/node, unlink, run body. */
// macro
export function xarWithPyJsCheck(td: unknown, stem: unknown, pyOut: unknown, jsOut: unknown, pyOk: unknown, pyErr: unknown, jsOk: unknown, jsErr: unknown, ...body: readonly unknown[]): unknown {
  const bforms = ((body === null) ? [null] : body);
  return [sym("let*"), [[sym("td#"), td], [sym("stem#"), stem], [sym("pyo#"), pyOut], [sym("jso#"), jsOut], [sym("pyp#"), [sym("xar-path-join"), sym("td#"), [sym("cat"), sym("stem#"), ".py"]]], [sym("jsp#"), [sym("xar-path-join"), sym("td#"), [sym("cat"), sym("stem#"), ".js"]]]], [sym("progn"), [sym("write-file"), sym("pyp#"), sym("pyo#")], [sym("write-file"), sym("jsp#"), sym("jso#")], [sym("bind"), [pyOk, pyErr], [sym("xar-validate-py"), sym("pyp#")], [sym("bind"), [jsOk, jsErr], [sym("xar-validate-js"), sym("jsp#")], [sym("progn"), [sym("xar-safe-unlink"), sym("pyp#")], [sym("xar-safe-unlink"), sym("jsp#")], ...bforms]]]]];
}

/** Shared type aliases for common renderer containers and pure higher-order callbacks. */
export type XarStrList = readonly string[];

export type XarStrSet = ReadonlyMap<string, boolean>;

export type XarStrMap = ReadonlyMap<string, string>;

export type XarParseRes = [boolean, unknown];

export type XarMapFn<A, B> = ((a0: A) => B);

export type XarPred<A> = ((a0: A) => boolean);

/** Write rendered output bytes directly to stdout (fd 1) without appending an extraneous trailing newline. */
/** @caps !io */
export function xarWriteStdout(s: string): unknown {
  if ((al_len(s) === 0n)) {
    return null;
  } else {
    return writeStdout(s);
  }
}

/** Write a diagnostic directly to stderr (fd 2), never falling back to stdout. */
/** @caps !io */
export function xarWriteStderr(s: string): unknown {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else if ((al_at(s, -1n) === 10n)) {
    return printErr(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return printErr(s);
  }
}

/** Emit a prefixed `alien-render: error:` message to stderr and return CLI exit code 1. */
/** @caps (!io !fs) */
export function xarErr(msg: string): bigint {
  xarWriteStderr(("alien-render: error: " + msg + "\n"));
  return 1n;
}

/**
 * Tail-recursive `rev-append` prepending reversed list elements onto an existing tail without stack
 * growth.
 */
export function xarRevAppend<A>(rxs: readonly A[], tail_2: unknown): unknown {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xarRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Tail-recursive list concatenation built on `xar-rev-append` for pure-by-default stack safety. */
export function xarAppendFast<A>(xs: readonly A[], ys: readonly A[]): readonly A[] {
  return xarRevAppend(reverse(xs), ys);
}

/** Tail-recursively apply a pure transform function to every element of a list. */
export function xarMapListLoop<A, B>(xs: readonly A[], f: XarMapFn<A, B>, acc: readonly B[]): readonly B[] {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xarMapListLoop(tail(xs), f, cons(f(head(xs)), acc));
  }
}

/** Map a pure checked function over a list preserving element order. */
export function xarMapList<A, B>(xs: readonly A[], f: XarMapFn<A, B>): readonly B[] {
  return xarMapListLoop(xs, f, null);
}

/** Check whether a pure predicate holds for every element of a list. */
export function xarAllP<A>(xs: readonly A[], pred: XarPred<A>): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xarAllP(tail(xs), pred);
  } else {
    return null;
  }
}

/** Tail-recursive accumulator keeping only the list elements a pure predicate accepts. */
export function xarFilterLoop<A>(xs: readonly A[], pred: XarPred<A>, acc: readonly A[]): readonly A[] {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarFilterLoop(tail(xs), pred, (al_truthy(pred(head(xs))) ? cons(head(xs), acc) : acc));
  } else {
    return reverse(acc);
  }
}

/** Keep the elements of a list a pure predicate accepts, preserving order and tolerating a dotted tail. */
export function xarFilter<A>(xs: readonly A[], pred: XarPred<A>): readonly A[] {
  return xarFilterLoop(xs, pred, null);
}

/**
 * Tail-recursive accumulator measuring a proper list's length, returning -1 if a dotted tail is
 * encountered.
 */
export function xarProperListLenLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xarProperListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Return the length of a proper list, or -1 for improper/dotted lists. */
export function xarProperListLen(xs: unknown): unknown {
  return xarProperListLenLoop(xs, 0n);
}

/** Predicate checking that a value is nil or a nil-terminated proper list. */
export function xarProperListP(xs: unknown): unknown {
  return al_bool((xarProperListLen(xs) >= 0n));
}

/** Tail-recursively collect the proper-list prefix of a possibly dotted list. */
// local
function xarProperPrefixLoop(xs: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xarProperPrefixLoop(tail(xs), cons(head(xs), acc));
  } else {
    return reverse(acc);
  }
}

/** Return the proper-list prefix of a possibly dotted list (preserving proper lists without allocation). */
export function xarProperPrefix(xs: unknown): unknown {
  if (al_truthy(xarProperListP(xs))) {
    return xs;
  } else {
    return xarProperPrefixLoop(xs, null);
  }
}

/** Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp. */
/** @caps !io */
export function xarMsSince(t0: unknown): unknown {
  const dt = (sysTimeNs() - t0);
  if ((dt < 0n)) {
    return 0n;
  } else {
    return al_div(dt, 1000000n);
  }
}

/** Format a nanosecond duration as rounded milliseconds with one decimal digit (e.g. `12.3`). */
export function xarFormatMs(dtNs: unknown): unknown {
  const safeDt = ((dtNs < 0n) ? 0n : dtNs);
  const tenths = al_div((safeDt + 50000n), 100000n);
  const whole = al_div(tenths, 10n);
  const frac = al_mod(tenths, 10n);
  return (al_str(whole) + "." + al_str(frac));
}

/** Return true if a path exists on disk and is not a directory. */
/** @caps !fs-ro */
export function xarRegularFileP(path: unknown): unknown {
  const st = sysStat(path);
  return (al_bool((!(st === null))) && al_bool((!(al_truthy(nth(3n, st))))));
}

/** Return true if a path exists on disk and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES). */
/** @caps (!fs-ro !try) */
export function xarTryRegularFileP(path: string): boolean {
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

/** Unlink a temporary file only if the path is non-nil and refers to an existing regular file. */
/** @caps !fs */
export function xarSafeUnlink(path: unknown): unknown {
  if (((!(path === null)) && al_truthy(xarRegularFileP(path)))) {
    return sysUnlink(path);
  } else {
    return null;
  }
}

/** Join a directory prefix and child path with `/`, avoiding duplicate slashes. */
export function xarPathJoin(dir: string, name: string): string {
  if ((al_len(dir) === 0n)) {
    return name;
  } else if ((al_at(dir, al_wrap((al_len(dir) - 1n))) === 47n)) {
    return (dir + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Tail-recursively count newline bytes in a buffer using SSE2 `bytes-find-byte`. */
export function xarCountLinesLoop(s: string, i: bigint, n: bigint, acc: bigint): bigint {
  const hit = bytesFindByte(s, i, 10n);
  if ((hit < 0n)) {
    return acc;
  } else {
    return xarCountLinesLoop(s, al_wrap((hit + 1n)), n, al_wrap((acc + 1n)));
  }
}

/** Count logical lines in a rendered source string, counting a final unterminated line as one. */
export function xarCountLines(s: string): bigint {
  const n = al_len(s);
  if ((n === 0n)) {
    return 0n;
  } else {
    const nls = xarCountLinesLoop(s, 0n, n, 0n);
    if ((al_at(s, al_wrap((n - 1n))) === 10n)) {
      return nls;
    } else {
      return al_wrap((nls + 1n));
    }
  }
}

/** Return true if a haystack byte string contains the given substring. */
export function xarStrContainsP(hay: string, needle: string): boolean {
  if ((al_len(needle) === 0n)) {
    return true;
  } else {
    return al_bool((stringFind(hay, needle, 0n) >= 0n));
  }
}

/** Build a run of spaces in 8-space chunks for deep indentation levels beyond the precomputed cache. */
export function xarSpacesLoop(n: bigint, acc: XarStrList): string {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else if ((n >= 8n)) {
    return xarSpacesLoop(al_wrap((n - 8n)), cons("        ", acc));
  } else {
    return xarSpacesLoop(al_wrap((n - 1n)), cons(" ", acc));
  }
}

/** Return 4-space indentation for Python and Rust output, fast-pathing depths 0..6 and capping at 256 levels. */
export function xarIndent(lvl: bigint): string {
  const clvl = ((lvl > 256n) ? 256n : lvl);
  switch (clvl) {
    case 0n:
    {
      return "";
    }
    case 1n:
    {
      return "    ";
    }
    case 2n:
    {
      return "        ";
    }
    case 3n:
    {
      return "            ";
    }
    case 4n:
    {
      return "                ";
    }
    case 5n:
    {
      return "                    ";
    }
    case 6n:
    {
      return "                        ";
    }
    default:
    {
      return xarSpacesLoop(al_wrap((clvl * 4n)), null);
    }
  }
}

/** Return 2-space indentation for JS/TS output, fast-pathing depths 0..6 and capping at 256 levels. */
export function xarIndent2(lvl: bigint): string {
  const clvl = ((lvl > 256n) ? 256n : lvl);
  switch (clvl) {
    case 0n:
    {
      return "";
    }
    case 1n:
    {
      return "  ";
    }
    case 2n:
    {
      return "    ";
    }
    case 3n:
    {
      return "      ";
    }
    case 4n:
    {
      return "        ";
    }
    case 5n:
    {
      return "          ";
    }
    case 6n:
    {
      return "            ";
    }
    default:
    {
      return xarSpacesLoop(al_wrap((clvl * 2n)), null);
    }
  }
}

/** Select 2-space indentation for JS/TS and 4-space indentation for Python/Rust. */
export function xarLangIndent(lang: string, lvl: bigint): string {
  if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return xarIndent2(lvl);
  } else {
    return xarIndent(lvl);
  }
}

/** Return one indentation step string for any supported human target language. */
export function xarLangUnit(lang: string): string {
  if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return "  ";
  } else if (al_equal(lang, "go")) {
    return "\t";
  } else {
    return "    ";
  }
}

/** Tail-recursively prepend PAD after every non-trailing newline that is not followed by another newline. */
export function xarIndentContLoop(s: string, i: bigint, n: bigint, pad: string, seg: bigint, acc: XarStrList): string {
  const pos = stringFind(s, "\n", i);
  if ((pos < 0n)) {
    return bytesConcat(reverse(xarCoreMFlush(s, seg, n, acc)));
  } else {
    const nxt = al_wrap((pos + 1n));
    if (((nxt >= n) || (al_at(s, nxt) === 10n))) {
      return xarIndentContLoop(s, nxt, n, pad, nxt, cons(al_sub(s, seg, nxt), acc));
    } else {
      return xarIndentContLoop(s, nxt, n, pad, nxt, cons(pad, cons(al_sub(s, seg, nxt), acc)));
    }
  }
}

/** Align continuation lines (lines 2..N) of a multi-line expression string S to indent prefix PAD. */
export function xarIndentCont(s: string, pad: string): string {
  if (((al_len(pad) === 0n) || (stringFind(s, "\n", 0n) < 0n))) {
    return s;
  } else {
    return xarIndentContLoop(s, 0n, al_len(s), pad, 0n, null);
  }
}

/** Tail-recursively prepend elements of REVS in reverse order onto TAIL. */
export function xarChainRevAppend(revs: XarStrList, tail_2: XarStrList): XarStrList {
  if ((revs === null)) {
    return tail_2;
  } else {
    return xarChainRevAppend(tail(revs), cons(head(revs), tail_2));
  }
}

/** Return DEPTH copies of LANG's indent unit, capped at CAP units to prevent O(N^2) space DoS. */
export function xarChainPad(lang: string, depth: bigint, cap: bigint): string {
  const d = ((depth > cap) ? cap : depth);
  if ((d <= 0n)) {
    return "";
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return xarSpacesLoop(al_wrap((d * 2n)), null);
  } else if (al_equal(lang, "cpp")) {
    return xarSpacesLoop(al_wrap((d * 2n)), null);
  } else {
    return xarSpacesLoop(al_wrap((d * 4n)), null);
  }
}

/** Format one inline candidate for a chained `and`/`or`/conditional frame around ACC. */
// local
function xarAndorFrameInline(kind: unknown, a: string, b: string, acc: string, lang: string): string {
  if (al_eq(kind, sym("bool"))) {
    return ("(" + a + " " + b + " " + acc + ")");
  } else if (al_eq(kind, sym("or-fn"))) {
    return ("al_or(" + a + ", " + b + acc + ")");
  } else if (al_eq(kind, sym("and"))) {
    return xarLangCase(lang, ("(" + acc + " if " + a + " else " + b + ")"), ("(" + a + " ? " + acc + " : " + b + ")"), ("(if " + a + " { " + acc + " } else { " + b + " })"));
  } else {
    return xarLangCase(lang, ("(" + b + " if " + a + " else " + acc + ")"), ("(" + a + " ? " + b + " : " + acc + ")"), ("(if " + a + " { " + b + " } else { " + acc + " })"));
  }
}

/** Build multiline prefix, suffix, and next indent depth for one outer `and`/`or`/conditional frame. */
// local
function xarAndorFrameMl(kind: unknown, a: string, b: string, lang: string, depth: bigint): unknown {
  const isJs = xarStrEq2(lang, "js", "ts");
  const p0 = xarChainPad(lang, depth, 200n);
  const p1 = xarChainPad(lang, al_wrap((depth + 1n)), 200n);
  const p2 = xarChainPad(lang, al_wrap((depth + 2n)), 200n);
  if (al_eq(kind, sym("bool"))) {
    return [("(\n" + p1 + xarIndentCont(a, p1) + " " + b + "\n" + p1), ("\n" + p0 + ")"), al_wrap((depth + 1n))];
  } else if (al_eq(kind, sym("or-fn"))) {
    return [("al_or(\n" + p1 + xarIndentCont(a, p1) + ",\n" + p1 + b), ("\n" + p0 + ")"), al_wrap((depth + 1n))];
  } else if (al_eq(kind, sym("and"))) {
    return xarLangCase(lang, [("(\n" + p1), ("\n" + p1 + "if " + xarIndentCont(a, p1) + "\n" + p1 + "else " + xarIndentCont(b, p1) + "\n" + p0 + ")"), al_wrap((depth + 1n))], [("(\n" + p1 + xarIndentCont(a, p1) + "\n" + p2 + "? "), ("\n" + p2 + ": " + xarIndentCont(b, p2) + "\n" + p0 + ")"), al_wrap((depth + 2n))], [("if " + xarIndentCont(a, p1) + " {\n" + p1), ("\n" + p0 + "} else {\n" + p1 + xarIndentCont(b, p1) + "\n" + p0 + "}"), al_wrap((depth + 1n))]);
  } else {
    return xarLangCase(lang, [("(\n" + p1 + xarIndentCont(b, p1) + "\n" + p1 + "if " + xarIndentCont(a, p1) + "\n" + p1 + "else "), ("\n" + p0 + ")"), al_wrap((depth + 1n))], [("(\n" + p1 + xarIndentCont(a, p1) + "\n" + p2 + "? " + xarIndentCont(b, p2) + "\n" + p2 + ": "), ("\n" + p0 + ")"), al_wrap((depth + 2n))], [("if " + xarIndentCont(a, p1) + " {\n" + p1 + xarIndentCont(b, p1) + "\n" + p0 + "} else {\n" + p1), ("\n" + p0 + "}"), (al_truthy(isJs) ? al_wrap((depth + 2n)) : al_wrap((depth + 1n)))]);
  }
}

/** Assemble outer multiline `and`/`or`/conditional frames in O(N) with a single `bytes-concat`. */
// local
function xarAndorChainMl(frames: unknown, acc: string, lang: string, depth: bigint, revPfxs: XarStrList, sfxs: XarStrList): string {
  if ((frames === null)) {
    const mid = xarIndentCont(acc, xarChainPad(lang, depth, 200n));
    return bytesConcat(xarChainRevAppend(revPfxs, cons(mid, sfxs)));
  } else {
    const fr = head(frames);
    const [pfx, sfx, nxtD] = xarAndorFrameMl(al_vec_ref(fr, 0n), al_vec_ref(fr, 1n), al_vec_ref(fr, 2n), lang, depth);
    return xarAndorChainMl(tail(frames), acc, lang, nxtD, cons(pfx, revPfxs), cons(sfx, sfxs));
  }
}

/** Fold inner `and`/`or`/conditional frames inline while <= 96 chars with no newline, then assemble outer frames in O(N). */
export function xarAndorChain(frames: unknown, acc: string, lang: string): string {
  if ((frames === null)) {
    return acc;
  } else {
    const fr = head(frames);
    const canIn = (al_bool((al_len(acc) <= 96n)) && al_bool((stringFind(acc, "\n", 0n) < 0n)));
    const inline = (
      al_truthy(canIn)
        ? xarAndorFrameInline(al_vec_ref(fr, 0n), al_vec_ref(fr, 1n), al_vec_ref(fr, 2n), acc, lang)
        : ""
    );
    if ((al_truthy(canIn) && (al_len(inline) <= 96n) && (stringFind(inline, "\n", 0n) < 0n))) {
      return xarAndorChain(tail(frames), inline, lang);
    } else {
      return xarAndorChainMl(reverse(frames), acc, lang, 0n, null, null);
    }
  }
}

/** Assemble outer multiline Python IIFE lambda frames in O(N) with a single `bytes-concat`, capping at 512 4-space units. */
// local
function xarPyIifeChainMl(frames: unknown, acc: string, depth: bigint, revPfxs: XarStrList, sfxs: XarStrList): string {
  if ((frames === null)) {
    const mid = xarIndentCont(acc, xarChainPad("py", depth, 512n));
    return bytesConcat(xarChainRevAppend(revPfxs, cons(mid, sfxs)));
  } else {
    const fr = head(frames);
    const psS = al_vec_ref(fr, 0n);
    const argS = al_vec_ref(fr, 1n);
    const p0 = xarChainPad("py", depth, 512n);
    const p1 = xarChainPad("py", al_wrap((depth + 1n)), 512n);
    const p2 = xarChainPad("py", al_wrap((depth + 2n)), 512n);
    const pfx = ("(\n" + p1 + "lambda " + psS + ":\n" + p2);
    const sfx = ("\n" + p0 + ")(" + xarIndentCont(argS, p1) + ")");
    return xarPyIifeChainMl(tail(frames), acc, al_wrap((depth + 2n)), cons(pfx, revPfxs), cons(sfx, sfxs));
  }
}

/** Fold Python expression-mode IIFE lambda frames inline while <= 96 chars with no newline, then assemble in O(N). */
export function xarPyIifeChain(frames: unknown, acc: string): string {
  if ((frames === null)) {
    return acc;
  } else {
    const fr = head(frames);
    const psS = al_vec_ref(fr, 0n);
    const argS = al_vec_ref(fr, 1n);
    const canIn = (al_bool((al_len(acc) <= 96n)) && al_bool((stringFind(acc, "\n", 0n) < 0n)));
    const inline = (al_truthy(canIn) ? ("(lambda " + psS + ": " + acc + ")(" + argS + ")") : "");
    if ((al_truthy(canIn) && (al_len(inline) <= 96n) && (stringFind(inline, "\n", 0n) < 0n))) {
      return xarPyIifeChain(tail(frames), inline);
    } else {
      return xarPyIifeChainMl(reverse(frames), acc, 0n, null, null);
    }
  }
}

/** Check whether a sequence of rendered items contains any newline or exceeds LIMIT columns on one line. */
export function xarListNeedsWrapP(items: XarStrList, total: bigint, limit: bigint): boolean {
  if ((items === null)) {
    return al_bool((total > limit));
  } else {
    const it = head(items);
    if ((stringFind(it, "\n", 0n) >= 0n)) {
      return true;
    } else {
      const nextTot = al_wrap((total + al_wrap((al_len(it) + ((tail(items) === null) ? 0n : 2n)))));
      if ((nextTot > limit)) {
        return true;
      } else {
        return xarListNeedsWrapP(tail(items), nextTot, limit);
      }
    }
  }
}

/** Render wrapped delimited items one per indented line, optionally omitting the trailing comma on the last item. */
export function xarFmtDelimItemsLoop(items: XarStrList, unit: string, trail: boolean, acc: XarStrList): string {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const it = xarIndentCont(head(items), unit);
    const rem = tail(items);
    const endS = (((!(rem === null)) || al_truthy(trail)) ? ",\n" : "\n");
    return xarFmtDelimItemsLoop(rem, unit, trail, cons((unit + it + endS), acc));
  }
}

/** Return true when any rendered item exceeds `cap` bytes (preventing O(D^3) repeated indentation on deep trees). */
// local
function xarAnyItemOverP(items: XarStrList, cap: bigint): boolean {
  if ((items === null)) {
    return null;
  } else if ((al_len(head(items)) > cap)) {
    return true;
  } else {
    return xarAnyItemOverP(tail(items), cap);
  }
}

/** Format OPEN + ITEMS + CLOSE inline when short and single-line, or wrapped across indented lines when long. */
export function xarFmtDelim(open: string, close: string, items: XarStrList, unit: string, trail: boolean, limit: bigint): string {
  if ((items === null)) {
    return (open + close);
  } else if (((tail(items) === null) && (stringFind(head(items), "\n", 0n) < 0n))) {
    return (open + head(items) + close);
  } else if (al_truthy(xarAnyItemOverP(items, 8192n))) {
    return (open + stringJoin(items, ", ") + close);
  } else if (al_truthy(xarListNeedsWrapP(items, al_wrap((al_len(open) + al_len(close))), limit))) {
    return (open + "\n" + xarFmtDelimItemsLoop(items, unit, trail, null) + close);
  } else {
    return (open + stringJoin(items, ", ") + close);
  }
}

/** Scan bytes of a rendered token to reject whitespace, commas, semicolons, and bracket delimiters. */
// local
function xarSimpleScalarAtomLoop(s: string, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const cc = al_at(s, i);
    if (((cc === 10n) ||
      (cc === 13n) ||
      (cc === 9n) ||
      (cc === 32n) ||
      (cc === 40n) ||
      (cc === 41n) ||
      (cc === 44n) ||
      (cc === 59n) ||
      (cc === 91n) ||
      (cc === 93n) ||
      (cc === 123n) ||
      (cc === 125n))) {
      return null;
    } else {
      return xarSimpleScalarAtomLoop(s, al_wrap((i + 1n)), n);
    }
  }
}

/** True when S is a short (1..24 byte), single-line scalar token free of delimiters and whitespace. */
export function xarSimpleScalarAtomP(s: string): boolean {
  const n = al_len(s);
  return ((n > 0n) ? ((n <= 24n) ? xarSimpleScalarAtomLoop(s, 0n, n) : null) : null);
}

/** True when every rendered item in ITEMS satisfies `xar-simple-scalar-atom-p`. */
// local
function xarAllSimpleScalarAtomsP(items: XarStrList): boolean {
  if ((items === null)) {
    return true;
  } else if (al_truthy(xarSimpleScalarAtomP(head(items)))) {
    return xarAllSimpleScalarAtomsP(tail(items));
  } else {
    return null;
  }
}

/** Pack short scalar items onto indented lines up to PLIM columns per line, preserving commas and trailing-comma policy. */
// local
function xarFmtDelimPackedLoop(items: XarStrList, unit: string, trail: boolean, plim: bigint, ulen: bigint, cur: XarStrList, curLen: bigint, lines: XarStrList): string {
  if ((items === null)) {
    if ((cur === null)) {
      return bytesConcat(reverse(lines));
    } else {
      const lastLine = (unit + stringJoin(reverse(cur), ", ") + (al_truthy(trail) ? ",\n" : "\n"));
      return bytesConcat(reverse(cons(lastLine, lines)));
    }
  } else {
    const it = head(items);
    const rem = tail(items);
    const ilen = al_len(it);
    const commaLen = (((!(rem === null)) || al_truthy(trail)) ? 1n : 0n);
    if ((cur === null)) {
      return xarFmtDelimPackedLoop(rem, unit, trail, plim, ulen, cons(it, null), al_wrap((ulen + ilen)), lines);
    } else {
      const candLen = al_wrap((curLen + al_wrap((2n + ilen))));
      if ((al_wrap((candLen + commaLen)) <= plim)) {
        return xarFmtDelimPackedLoop(rem, unit, trail, plim, ulen, cons(it, cur), candLen, lines);
      } else {
        const line = (unit + stringJoin(reverse(cur), ", ") + ",\n");
        return xarFmtDelimPackedLoop(rem, unit, trail, plim, ulen, cons(it, null), al_wrap((ulen + ilen)), cons(line, lines));
      }
    }
  }
}

/** Format OPEN + ITEMS + CLOSE like `xar-fmt-delim`, packing 4+ short scalar items onto compact wrapped lines. */
export function xarFmtDelimPacked(open: string, close: string, items: XarStrList, unit: string, trail: boolean, limit: bigint): string {
  if ((items === null)) {
    return (open + close);
  } else if (((tail(items) === null) && (stringFind(head(items), "\n", 0n) < 0n))) {
    return (open + head(items) + close);
  } else if (al_truthy(xarAnyItemOverP(items, 8192n))) {
    return (open + stringJoin(items, ", ") + close);
  } else if ((!(al_truthy(xarListNeedsWrapP(items, al_wrap((al_len(open) + al_len(close))), limit))))) {
    return (open + stringJoin(items, ", ") + close);
  } else if (((xarProperListLen(items) >= 4n) && al_truthy(xarAllSimpleScalarAtomsP(items)))) {
    const plim = ((limit > 80n) ? 80n : limit);
    return (open + "\n" + xarFmtDelimPackedLoop(items, unit, trail, plim, al_len(unit), null, 0n, null) + close);
  } else {
    return (open + "\n" + xarFmtDelimItemsLoop(items, unit, trail, null) + close);
  }
}

/** Render wrapped binary-operator operands with trailing OP and no newline before `)` so Go ASI, JS/TS, Rust, Python, and Erlang all parse cleanly. */
export function xarFmtBinChainLoop(parts: XarStrList, op: string, unit: string, first: boolean, acc: XarStrList): string {
  if ((parts === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const it = xarIndentCont(head(parts), unit);
    const rem = tail(parts);
    const pfx = (al_truthy(first) ? "(" : unit);
    const endS = ((rem === null) ? ")" : (" " + op + "\n"));
    return xarFmtBinChainLoop(rem, op, unit, null, cons((pfx + it + endS), acc));
  }
}

/** Format an n-ary logical operator chain inline when short, or wrapped inside parens with trailing operators when long. */
export function xarFmtBinChain(parts: XarStrList, op: string, unit: string, limit: bigint): string {
  const sep = (" " + op + " ");
  const np = xarProperListLen(parts);
  const gaps = ((np > 1n) ? al_wrap((np - 1n)) : 0n);
  if ((!(al_truthy(xarListNeedsWrapP(parts, al_wrap((2n + al_wrap((al_len(op) * gaps)))), limit))))) {
    return ("(" + stringJoin(parts, sep) + ")");
  } else {
    return xarFmtBinChainLoop(parts, op, unit, true, null);
  }
}

/** Scan string S for any newline occurring at delimiter depth 0 outside quoted string literals. */
export function xarHasDepth0NlLoop(s: string, i: bigint, n: bigint, depth: bigint, inStr: bigint, esc: boolean): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const cc = al_at(s, i);
    if ((!(inStr === 0n))) {
      if (al_truthy(esc)) {
        return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, depth, inStr, null);
      } else if ((cc === 92n)) {
        return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, depth, inStr, true);
      } else if ((cc === inStr)) {
        return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, depth, 0n, null);
      } else {
        return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, depth, inStr, null);
      }
    } else if (((cc === 34n) || (cc === 39n))) {
      return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, depth, cc, null);
    } else if (((cc === 40n) || (cc === 91n) || (cc === 123n))) {
      return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), 0n, null);
    } else if (((cc === 41n) || (cc === 93n) || (cc === 125n))) {
      return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, ((depth > 0n) ? al_wrap((depth - 1n)) : 0n), 0n, null);
    } else if (((cc === 10n) && (depth === 0n))) {
      return true;
    } else {
      return xarHasDepth0NlLoop(s, al_wrap((i + 1n)), n, depth, 0n, null);
    }
  }
}

/** Parenthesize a multi-line Python condition whenever a newline occurs at delimiter depth 0 so `if`/`elif`/`case` headers stay syntax-valid. */
export function xarWrapPyCond(c: string): string {
  if ((stringFind(c, "\n", 0n) < 0n)) {
    return c;
  } else if (al_truthy(xarHasDepth0NlLoop(c, 0n, al_len(c), 0n, 0n, null))) {
    return ("(\n    " + xarIndentCont(c, "    ") + "\n)");
  } else {
    return c;
  }
}

/** Convert a 0..15 nibble into its lowercase ASCII hexadecimal byte. */
export function xarHexNibble(v: bigint): string {
  if ((v < 10n)) {
    return bytesByte(al_wrap((48n + v)));
  } else {
    return bytesByte(al_wrap((87n + v)));
  }
}

/** Escape quotes, backslashes, and ASCII control bytes for double-quoted target string literals. */
export function xarEscapeCtrl(cc: bigint): string {
  switch (cc) {
    case 10n:
    {
      return "\\n";
    }
    case 13n:
    {
      return "\\r";
    }
    case 9n:
    {
      return "\\t";
    }
    case 34n:
    {
      return "\\\"";
    }
    case 92n:
    {
      return "\\\\";
    }
    default:
    {
      return ("\\x" + xarHexNibble(((cc >> 4n) & 15n)) + xarHexNibble((cc & 15n)));
    }
  }
}

/** Tail-recursively slice and escape a byte string into a double-quoted host string literal. */
export function xarEscapeStrLoop(s: string, i: bigint, n: bigint, seg: bigint, acc: XarStrList): string {
  if ((i >= n)) {
    const acc2 = xarCoreMFlush(s, seg, i, acc);
    return bytesConcat(cons("\"", reverse(cons("\"", acc2))));
  } else {
    const cc = al_at(s, i);
    if (((cc === 34n) || (cc === 92n) || (cc < 32n) || (cc === 127n))) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      return xarEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarEscapeCtrl(cc), acc2));
    } else {
      return xarEscapeStrLoop(s, al_wrap((i + 1n)), n, seg, acc);
    }
  }
}

/**
 * Render an Alien string as a double-quoted literal with standard escapes for quotes, backslashes,
 * and control bytes.
 */
export function xarEscapeStr(s: string): string {
  return xarEscapeStrLoop(s, 0n, al_len(s), 0n, null);
}

/**
 * ---- non-UTF-8 string bytes -------------------------------------------------------------------------------------
 * Alien strings are byte strings. Python/JS/TS/Rust source must be valid UTF-8, so every byte of the rendered text that
 * is not part of a well-formed UTF-8 sequence is written as an escape: Python/JS/TS use the surrogateescape convention
 * the views' al_* helpers already assume (byte 0xB -> U+DC<B>, `\udcXX`); Rust (str literals cannot hold raw bytes)
 * uses U+FFFD (`\u{FFFD}`), a documented lossy view. Well-formed sequences pass through untouched.
 * Verify that a byte at the given index is in bounds and within an inclusive UTF-8 byte range.
 */
export function xarContP(s: unknown, i: unknown, n: unknown, lo: unknown, hi: unknown): unknown {
  return (al_bool((i < n)) && (al_bool((al_at(s, i) >= lo)) && al_bool((al_at(s, i) <= hi))));
}

/**
 * Return the valid UTF-8 sequence length (1..4) starting at the current offset, or 0 for
 * ill-formed/surrogate/overlong bytes.
 */
export function xarUtf8SeqLen(s: unknown, i: unknown, n: unknown): unknown {
  const c = al_at(s, i);
  if ((c < 128n)) {
    return 1n;
  } else if (((c >= 194n) && (c <= 223n))) {
    if (al_truthy(xarContP(s, al_wrap((i + 1n)), n, 128n, 191n))) {
      return 2n;
    } else {
      return 0n;
    }
  } else if ((c === 224n)) {
    if ((al_truthy(xarContP(s, al_wrap((i + 1n)), n, 160n, 191n)) &&
      al_truthy(xarContP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 237n)) {
    if ((al_truthy(xarContP(s, al_wrap((i + 1n)), n, 128n, 159n)) &&
      al_truthy(xarContP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if (((c >= 225n) && (c <= 239n))) {
    if ((al_truthy(xarContP(s, al_wrap((i + 1n)), n, 128n, 191n)) &&
      al_truthy(xarContP(s, al_wrap((i + 2n)), n, 128n, 191n)))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((c === 240n)) {
    if ((al_truthy(xarContP(s, al_wrap((i + 1n)), n, 144n, 191n)) &&
      al_truthy(xarContP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xarContP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (((c >= 241n) && (c <= 243n))) {
    if ((al_truthy(xarContP(s, al_wrap((i + 1n)), n, 128n, 191n)) &&
      al_truthy(xarContP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xarContP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if ((c === 244n)) {
    if ((al_truthy(xarContP(s, al_wrap((i + 1n)), n, 128n, 143n)) &&
      al_truthy(xarContP(s, al_wrap((i + 2n)), n, 128n, 191n)) &&
      al_truthy(xarContP(s, al_wrap((i + 3n)), n, 128n, 191n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Format an isolated non-UTF-8 byte as `\udcXX` surrogateescape (Py/JS/TS) or `\u{FFFD}` (Rust). */
export function xarBadByteEsc(c: unknown, lang: unknown): unknown {
  if (al_equal(lang, "rust")) {
    return "\\u{FFFD}";
  } else {
    return ("\\udc" + xarHexNibble(((c >> 4n) & 15n)) + xarHexNibble((c & 15n)));
  }
}

/** Format a 2- or 3-byte UTF-8 bidi control sequence as a Rust `\u{XXXX}` or Py/JS/TS `\uXXXX` escape. */
// local
function xarBidiEsc(s: string, i: bigint, bk: bigint, lang: string): string {
  const c0 = al_at(s, i);
  const c1 = al_at(s, al_wrap((i + 1n)));
  const cp = (
    (bk === 2n)
      ? (al_wrap(((c0 & 31n) << 6n)) | (c1 & 63n))
      : ((al_wrap(((c0 & 15n) << 12n)) | al_wrap(((c1 & 63n) << 6n))) | (al_at(s, al_wrap((i + 2n))) & 63n))
  );
  const h = (xarHexNibble(((cp >> 12n) & 15n)) + xarHexNibble(((cp >> 8n) & 15n)) + xarHexNibble(((cp >> 4n) & 15n)) + xarHexNibble((cp & 15n)));
  if (al_equal(lang, "rust")) {
    return ("\\u{" + h + "}");
  } else {
    return ("\\u" + h);
  }
}

/** SWAR fast-path scanning 4 bytes at a time with `0x80808080` to skip pure-ASCII spans in string literals. */
export function xarAsciiScan4(s: unknown, i: unknown, lim: unknown): unknown {
  if ((i > lim)) {
    return i;
  } else if (((bytesU32At(s, i) & 2155905152n) === 0n)) {
    return xarAsciiScan4(s, al_wrap((i + 4n)), lim);
  } else {
    return i;
  }
}

/** Find the first non-ASCII byte (>= 128) at or after `i` by combining 4-byte SWAR scanning with a scalar tail scan. */
export function xarFindNonAscii(s: unknown, i: unknown, n: unknown): unknown {
  const i0 = xarAsciiScan4(s, i, al_wrap((n - 4n)));
  return xarFindNonAsciiTail(s, i0, n);
}

/** Finish scanning for a byte >= 128 one byte at a time after `xar-ascii-scan4` stops at a high bit or the final <4 bytes. */
export function xarFindNonAsciiTail(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else if ((al_at(s, i) >= 128n)) {
    return i;
  } else {
    return xarFindNonAsciiTail(s, al_wrap((i + 1n)), n);
  }
}

/** Find the next NUL once per span; n is the sentinel when no more remain. */
// local
function xarFindNul(s: string, i: bigint, n: bigint): bigint {
  const p = bytesFindByte(s, i, 0n);
  if ((p < 0n)) {
    return n;
  } else {
    return p;
  }
}

/** Preserve valid UTF-8, escaping malformed bytes and replacing raw NULs without rescanning the suffix. */
// local
function xarFixBytesLoop(s: string, i: bigint, n: bigint, seg: bigint, nul: bigint, lang: string, acc: XarStrList): string {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(xarCoreMFlush(s, seg, n, acc)));
    }
  } else {
    const c = al_at(s, i);
    if ((c === 0n)) {
      const next = al_wrap((i + 1n));
      return xarFixBytesLoop(s, next, n, next, xarFindNul(s, next, n), lang, cons("?", xarCoreMFlush(s, seg, i, acc)));
    } else if ((c < 128n)) {
      return xarFixBytesLoop(s, xarFindNonAscii(s, al_wrap((i + 1n)), nul), n, seg, nul, lang, acc);
    } else {
      const bk = xarCppBidiLen(s, i, n);
      if ((bk > 0n)) {
        return xarFixBytesLoop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), nul, lang, cons(xarBidiEsc(s, i, bk, lang), xarCoreMFlush(s, seg, i, acc)));
      } else {
        const k = xarUtf8SeqLen(s, i, n);
        if ((k > 0n)) {
          return xarFixBytesLoop(s, al_wrap((i + k)), n, seg, nul, lang, acc);
        } else {
          return xarFixBytesLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), nul, lang, cons(xarBadByteEsc(c, lang), xarCoreMFlush(s, seg, i, acc)));
        }
      }
    }
  }
}

/**
 * Sanitize rendered target source so every non-UTF-8 byte becomes a valid host escape sequence and
 * zero raw NUL bytes remain.
 */
export function xarFixBytes(s: string, lang: string): string {
  const n = al_len(s);
  const nul = xarFindNul(s, 0n, n);
  const p = xarFindNonAscii(s, 0n, nul);
  if ((p >= n)) {
    return s;
  } else {
    return xarFixBytesLoop(s, p, n, 0n, nul, lang, null);
  }
}

/** Tail-recursively populate a unique map-backed membership set from a list of keys. */
/** @unique m: (!map a bool), -> (!map a bool) */
export function xarListToSetLoop<A>(xs: readonly A[], m: ReadonlyMap<A, boolean>): ReadonlyMap<A, boolean> {
  if ((xs === null)) {
    return m;
  } else {
    return xarListToSetLoop(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Convert a list of keys into an O(1)-lookup map set. */
export function xarListToSet<A>(xs: readonly A[]): ReadonlyMap<A, boolean> {
  return xarListToSetLoop(xs, new Map());
}

/** Tail-recursively copy vector elements from back to front into a cons list. */
export function xarVecToListLoop<A>(v: readonly A[], i: bigint, acc: readonly A[]): readonly A[] {
  if ((i < 0n)) {
    return acc;
  } else {
    return xarVecToListLoop(v, al_wrap((i - 1n)), cons(al_at(v, i), acc));
  }
}

/** Convert a vector into a proper list preserving element order. */
export function xarVecToList<A>(v: readonly A[]): readonly A[] {
  return xarVecToListLoop(v, al_wrap((al_len(v) - 1n)), null);
}

/** Detect the 3-byte UTF-8 U+2028/U+2029 line/paragraph separators (E2 80 A8/A9) that start at byte I. */
// local
function xarCoreMLsPsP(s: unknown, i: unknown, n: unknown, cc: unknown): boolean {
  return (
    al_bool((cc === 226n)) &&
    (
      al_bool((al_wrap((i + 2n)) < n)) &&
      (
        al_bool((al_at(s, al_wrap((i + 1n))) === 128n)) &&
        (
          al_bool((al_at(s, al_wrap((i + 2n))) === 168n)) ||
          al_bool((al_at(s, al_wrap((i + 2n))) === 169n))
        )
      )
    )
  );
}

/**
 * Collapse whitespace (including UTF-8 U+2028/U+2029), replace NUL and ill-formed UTF-8 bytes, and
 * truncate to 120 bytes for `--annotate` comments.
 */
export function xarCompactStrLoop(s: unknown, i: unknown, n: unknown, seg: unknown, acc: unknown, lastWs: unknown): unknown {
  if (((i >= n) || (i >= 120n))) {
    const acc2 = xarCoreMFlush(s, seg, i, acc);
    const out = (((acc === null) && (seg === 0n) && (i >= n)) ? s : bytesConcat(reverse(acc2)));
    if ((i < n)) {
      return (out + "...");
    } else {
      return out;
    }
  } else {
    const cc = al_at(s, i);
    if ((cc === 0n)) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      return xarCompactStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("?", acc2), null);
    } else if (al_truthy(xarCoreMLsPsP(s, i, n, cc))) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      return xarCompactStrLoop(s, al_wrap((i + 3n)), n, al_wrap((i + 3n)), (al_truthy(lastWs) ? acc2 : cons(" ", acc2)), true);
    } else if (((cc === 10n) || (cc === 13n) || (cc === 9n) || (cc === 32n))) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      return xarCompactStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), (al_truthy(lastWs) ? acc2 : cons(" ", acc2)), true);
    } else if ((cc >= 128n)) {
      const bk = xarCppBidiLen(s, i, n);
      if ((bk > 0n)) {
        const acc2 = xarCoreMFlush(s, seg, i, acc);
        return xarCompactStrLoop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons("?", acc2), null);
      } else {
        const k = xarUtf8SeqLen(s, i, n);
        if ((k > 0n)) {
          return xarCompactStrLoop(s, al_wrap((i + k)), n, seg, acc, null);
        } else {
          const acc2 = xarCoreMFlush(s, seg, i, acc);
          return xarCompactStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("?", acc2), null);
        }
      }
    } else {
      return xarCompactStrLoop(s, al_wrap((i + 1n)), n, seg, acc, null);
    }
  }
}

/**
 * Strip line breaks (including U+2028/U+2029), NUL bytes, bidi control characters, and ill-formed UTF-8 bytes, and break `* /`
 * and `/ *` inside block comments so rendered comments stay syntactically safe across all targets (including Rust nested comments).
 */
export function xarSanitizeCommentLoop(s: unknown, i: unknown, n: unknown, seg: unknown, isBlock: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(xarCoreMFlush(s, seg, i, acc)));
    }
  } else {
    const cc = al_at(s, i);
    if ((cc === 0n)) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      return xarSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons("?", acc2));
    } else if (((cc === 10n) || (cc === 13n))) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      return xarSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons(" ", acc2));
    } else if (al_truthy(xarCoreMLsPsP(s, i, n, cc))) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      return xarSanitizeCommentLoop(s, al_wrap((i + 3n)), n, al_wrap((i + 3n)), isBlock, cons(" ", acc2));
    } else if ((al_truthy(isBlock) &&
      (al_wrap((i + 1n)) < n) &&
      al_truthy((() => {
        const d = al_at(s, al_wrap((i + 1n)));
        return (
          (al_bool((cc === 42n)) && al_bool((d === 47n))) ||
          (al_bool((cc === 47n)) && al_bool((d === 42n)))
        );
      })()))) {
      const acc2 = xarCoreMFlush(s, seg, al_wrap((i + 1n)), acc);
      return xarSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons(" ", acc2));
    } else if ((cc >= 128n)) {
      const bk = xarCppBidiLen(s, i, n);
      if ((bk > 0n)) {
        const acc2 = xarCoreMFlush(s, seg, i, acc);
        return xarSanitizeCommentLoop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), isBlock, cons("?", acc2));
      } else {
        const k = xarUtf8SeqLen(s, i, n);
        if ((k > 0n)) {
          return xarSanitizeCommentLoop(s, al_wrap((i + k)), n, seg, isBlock, acc);
        } else {
          const acc2 = xarCoreMFlush(s, seg, i, acc);
          return xarSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons("?", acc2));
        }
      }
    } else {
      return xarSanitizeCommentLoop(s, al_wrap((i + 1n)), n, seg, isBlock, acc);
    }
  }
}

/** Make arbitrary text safe to embed inside a single-line or block comment in any target language. */
export function xarSanitizeComment(s: unknown, isBlock: unknown): unknown {
  return xarSanitizeCommentLoop(s, 0n, al_len(s), 0n, isBlock, null);
}

/**
 * Format a single-line source annotation comment showing the original Alien S-expression for
 * `--annotate`.
 */
export function xarAnnotateLine(form: unknown, lang: unknown): unknown {
  if (al_truthy(xarT11SynthDefP(form))) {
    return "";
  } else {
    const pfx = (al_equal(lang, "py") ? "# Alien: " : (al_equal(lang, "erl") ? "% Alien: " : (al_equal(lang, "compact") ? "; Alien: " : "// Alien: ")));
    const raw = formatSexp(xarT11SrcView(form));
    const cmp = xarCompactStrLoop(raw, 0n, al_len(raw), 0n, null, null);
    return (pfx + cmp + "\n");
  }
}

/**
 * True for a shared default function the Wave-T11 desugaring synthesized (a `def-` whose name has the
 * `-default-` stem), which `--annotate` must never present as user source.
 */
export function xarT11SynthDefP(form: unknown): boolean {
  return (
    pairp(form)
      ? (
        symbolp(head(form))
          ? (
            al_equal(al_str(head(form)), "def-")
              ? (
                pairp(tail(form))
                  ? (() => {
                    const h = head(tail(form));
                    return al_bool((stringFind(stringDowncase(al_str((pairp(h) ? head(h) : h))), "-default-", 0n) >= 0n));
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

/**
 * Source view of a prepared form for `--annotate`: drop internal markers and synthesized default
 * stubs, and spell checked numeric helper calls back as the arithmetic they stand for.
 */
export function xarT11SrcView(form: unknown): unknown {
  if ((!pairp(form))) {
    return form;
  } else if ((al_truthy(xarProperListP(form)) &&
    al_truthy(xarImplFormP(form)) &&
    (!(xarImplDefaultStubLows(form) === null)))) {
    return xarT11SrcViewList(xarFilter(form, ((d) => {
      return al_bool((!(al_truthy(xarT11MarkerP(d)) ||
        (pairp(d) && al_truthy(xarNpDefP(d)) && al_truthy(xarImplMemberStubP(form, d))))));
    })), null);
  } else if ((symbolp(head(form)) && al_truthy(xarT11HelperOp(al_str(head(form)))))) {
    const op = xarT11HelperOp(al_str(head(form)));
    const args = xarT11SrcViewList(tail(form), null);
    if ((al_equal(op, "from") && pairp(args))) {
      return head(args);
    } else if ((pairp(args) &&
      pairp(head(args)) &&
      symbolp(head(head(args))) &&
      al_equal(al_str(head(head(args))), op) &&
      al_truthy(xarStrInListP(op, ["+", "-", "*"])))) {
      return cons(head(head(args)), xarAppendFast(tail(head(args)), tail(args)));
    } else {
      return cons(stringToSymbol(op), args);
    }
  } else {
    return xarT11SrcViewList(form, null);
  }
}

/** Map `xar-t11-src-view` over a proper or dotted list while dropping internal Wave-T11 markers. */
// local
function xarT11SrcViewList(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return xarRevAppend(acc, xarT11SrcView(xs));
  } else if (al_truthy(xarT11MarkerP(head(xs)))) {
    return xarT11SrcViewList(tail(xs), acc);
  } else {
    return xarT11SrcViewList(tail(xs), cons(xarT11SrcView(head(xs)), acc));
  }
}

/** Source operator of a checked numeric helper name (`al-int-add` -> `+`), or `nil`. */
// local
function xarT11HelperOp(nm: string): unknown {
  if (al_truthy(xarStrEq2(nm, "al-int-add", "al-num-add"))) {
    return "+";
  } else if (al_truthy(xarStrEq2(nm, "al-int-sub", "al-num-sub"))) {
    return "-";
  } else if (al_truthy(xarStrEq2(nm, "al-int-mul", "al-num-mul"))) {
    return "*";
  } else if (al_equal(nm, "al-num-from")) {
    return "from";
  } else if (al_equal(nm, "al-num-lt")) {
    return "<";
  } else if (al_equal(nm, "al-num-gt")) {
    return ">";
  } else if (al_equal(nm, "al-num-le")) {
    return "<=";
  } else if (al_equal(nm, "al-num-ge")) {
    return ">=";
  } else {
    return null;
  }
}

/** Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent). */
export function xarSkipShebang(s: unknown, n: unknown): unknown {
  if (((n >= 2n) && (al_at(s, 0n) === 35n) && (al_at(s, 1n) === 33n))) {
    const nl = bytesFindByte(s, 2n, 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return al_wrap((nl + 1n));
    }
  } else {
    return 0n;
  }
}

/** Advance past ASCII whitespace and `;`-to-newline comments during raw-source scanning. */
export function xarSkipWs(s: unknown, idx: unknown, n: unknown): unknown {
  const p = bytesSkipWs(s, idx);
  if ((p >= n)) {
    return n;
  } else if ((al_at(s, p) === 59n)) {
    const nl = bytesFindByte(s, al_wrap((p + 1n)), 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return xarSkipWs(s, al_wrap((nl + 1n)), n);
    }
  } else {
    return p;
  }
}

/**
 * Locate the first backslash before a closing quote, or return -1 when the string needs no
 * unescaping.
 */
export function xarFindBsBefore(s: unknown, idx: unknown, end: unknown): unknown {
  if ((idx >= end)) {
    return -1n;
  } else if ((al_at(s, idx) === 92n)) {
    return idx;
  } else {
    return xarFindBsBefore(s, al_wrap((idx + 1n)), end);
  }
}

/**
 * |...| raw-text token scanner for the span-preserving rewriters below: at a token start `|` the token runs to the matching
 * unescaped `|` (backslash escapes the next byte), exactly like the compiler's reader; elsewhere `|` is an ordinary atom byte.
 */
export function xarBarEnd(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else {
    const c = al_at(s, i);
    if ((c === 92n)) {
      return xarBarEnd(s, al_wrap((i + 2n)), n);
    } else if ((c === 124n)) {
      return al_wrap((i + 1n));
    } else {
      return xarBarEnd(s, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Return the end offset of an atom token, matching `|...|` escaped symbols identically to the
 * compiler reader.
 */
export function xarAtomEnd(s: unknown, i: unknown, n: unknown, from: unknown): unknown {
  if ((al_at(s, i) === 124n)) {
    return xarBarEnd(s, al_wrap((i + 1n)), n);
  } else {
    return bytesScanAtom(s, from);
  }
}

/** Skip a balanced S-expression body (starting with `depth >= 1` inside `(`) using native scanners. */
// local
function xarFastSkipSexpr(src: string, idx: bigint, n: bigint, depth: bigint): bigint {
  const p = bytesSkipWs(src, idx);
  if ((p >= n)) {
    return n;
  } else {
    const cc = al_at(src, p);
    if ((cc === 41n)) {
      if ((depth <= 1n)) {
        return al_wrap((p + 1n));
      } else {
        return xarFastSkipSexpr(src, al_wrap((p + 1n)), n, al_wrap((depth - 1n)));
      }
    } else if ((cc === 40n)) {
      return xarFastSkipSexpr(src, al_wrap((p + 1n)), n, al_wrap((depth + 1n)));
    } else if ((cc === 59n)) {
      const nl = bytesFindByte(src, al_wrap((p + 1n)), 10n);
      if ((nl < 0n)) {
        return n;
      } else {
        return xarFastSkipSexpr(src, al_wrap((nl + 1n)), n, depth);
      }
    } else if ((cc === 34n)) {
      return xarFastSkipSexpr(src, xarCsSkipStr(src, al_wrap((p + 1n)), n), n, depth);
    } else if ((cc === 124n)) {
      return xarFastSkipSexpr(src, xarBarEnd(src, al_wrap((p + 1n)), n), n, depth);
    } else if (((cc === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
      return xarFastSkipSexpr(src, al_wrap((p + 2n)), n, al_wrap((depth + 1n)));
    } else if (((cc === 39n) || (cc === 96n))) {
      return xarFastSkipSexpr(src, al_wrap((p + 1n)), n, depth);
    } else if ((cc === 44n)) {
      const step = (((al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 64n)) ? 2n : 1n);
      return xarFastSkipSexpr(src, al_wrap((p + step)), n, depth);
    } else {
      const end = bytesScanAtom(src, al_wrap((p + 1n)));
      return xarFastSkipSexpr(src, ((end <= p) ? al_wrap((p + 1n)) : end), n, depth);
    }
  }
}

/**
 * Reader: the compiler's own builtin parse-lisp (authoritative). The only adaptation is the renderer's AST convention for
 * vector literals: #(a b) is carried as (__xa_vec_lit a b).
 * Tail-recursively rewrite vector literals inside a cons list (preserving dotted tails) into
 * `(__xa_vec_lit ...)` forms.
 */
export function xarVlList(x: unknown, acc: unknown): unknown {
  if (pairp(x)) {
    return xarVlList(tail(x), cons(xarVl(head(x)), acc));
  } else {
    return xarRevAppend(acc, xarVl(x));
  }
}

/** Rewrite a parsed vector literal into the renderer's `(__xa_vec_lit elem ...)` AST representation. */
export function xarVlVec(v: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return cons(sym("__xa_vec_lit"), acc);
  } else {
    return xarVlVec(v, al_wrap((i - 1n)), cons(xarVl(al_at(v, i)), acc));
  }
}

/**
 * Recursively adapt `parse-lisp` output by converting vector literals into `(__xa_vec_lit ...)` AST
 * nodes.
 */
export function xarVl(x: unknown): unknown {
  if (pairp(x)) {
    return xarVlList(x, null);
  } else if (vecp(x)) {
    return xarVlVec(x, al_wrap((al_len(x) - 1n)), null);
  } else {
    return x;
  }
}

/** the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording) */
export function xarLcFirst(msg: unknown): unknown {
  if ((stringp(msg) && (al_len(msg) > 0n))) {
    return (stringDowncase(al_sub(msg, 0n, 1n)) + al_sub(msg, 1n, al_len(msg)));
  } else {
    return msg;
  }
}

/** Zero-allocation check: does parsed AST contain any vector literal #( ... )? */
export function xarHasVecLoop(x: unknown): unknown {
  if (pairp(x)) {
    const a = head(x);
    if ((vecp(a) || (pairp(a) && al_truthy(xarHasVecLoop(a))))) {
      return true;
    } else {
      return xarHasVecLoop(tail(x));
    }
  } else if (vecp(x)) {
    return true;
  } else {
    return null;
  }
}

/** Push vector elements onto an explicit `#(expr call-depth total-depth)` worklist in O(1) stack. */
// local
function xarAstDepthPushVec(v: unknown, i: bigint, d: bigint, t1: bigint, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    const el = al_at(v, i);
    return xarAstDepthPushVec(v, al_wrap((i - 1n)), d, t1, ((pairp(el) || vecp(el)) ? cons([el, d, t1], stk) : stk));
  }
}

/** Push compound child `x` onto worklist `stk` at `(d, tot)` if it is a list or vector. */
// local
function xarAstDepthPush(x: unknown, d: bigint, tot: bigint, stk: unknown): unknown {
  if ((pairp(x) || vecp(x))) {
    return cons([x, d, tot], stk);
  } else {
    return stk;
  }
}

/** Push every `(cond ...)` clause onto worklist `stk`: tests increment call depth, clause bodies stay tail-flattened. */
// local
function xarAstDepthPushCond(cs: unknown, d: bigint, t1: bigint, stk: unknown): unknown {
  if ((!pairp(cs))) {
    return xarAstDepthPush(cs, al_wrap((d + 1n)), t1, stk);
  } else {
    const cl = head(cs);
    return xarAstDepthPushCond(tail(cs), d, t1, (
      pairp(cl)
        ? xarAstDepthPush(head(cl), al_wrap((d + 1n)), t1, xarAstDepthPush(tail(cl), d, t1, stk))
        : xarAstDepthPush(cl, al_wrap((d + 1n)), t1, stk)
    ));
  }
}

/**
 * Return true when non-flattened AST call depth exceeds `cap` (2048) or total nesting exceeds `tot-cap` (8192) (O(1) stack).
 * Tail-flattened `if`/`cond` bodies, `cons` tails, `quote` payloads, and `#(...)` vectors count against `tot-cap` only.
 */
// local
function xarAstDepthExceedsP(stk: unknown, cap: bigint, totCap: bigint): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const item = head(stk);
    const x = al_at(item, 0n);
    const d = al_at(item, 1n);
    const tot = al_at(item, 2n);
    const rest = tail(stk);
    if (((d > cap) || (tot > totCap))) {
      return true;
    } else if (pairp(x)) {
      const a = head(x);
      const b = tail(x);
      if ((al_eq(a, sym("if")) &&
        pairp(b) &&
        pairp(tail(b)) &&
        ((tail(tail(b)) === null) || (pairp(tail(tail(b))) && (tail(tail(tail(b))) === null))))) {
        const s1 = (
          pairp(tail(tail(b)))
            ? xarAstDepthPush(head(tail(tail(b))), d, al_wrap((tot + 1n)), rest)
            : rest
        );
        const s2 = xarAstDepthPush(head(tail(b)), d, al_wrap((tot + 1n)), s1);
        const s3 = xarAstDepthPush(head(b), al_wrap((d + 1n)), al_wrap((tot + 1n)), s2);
        return xarAstDepthExceedsP(s3, cap, totCap);
      } else if ((al_eq(a, sym("cond")) && pairp(b))) {
        return xarAstDepthExceedsP(xarAstDepthPushCond(b, d, al_wrap((tot + 1n)), rest), cap, totCap);
      } else if ((al_eq(a, sym("cons")) && pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
        const s1 = xarAstDepthPush(head(tail(b)), d, al_wrap((tot + 1n)), rest);
        const s2 = xarAstDepthPush(head(b), al_wrap((d + 1n)), al_wrap((tot + 1n)), s1);
        return xarAstDepthExceedsP(s2, cap, totCap);
      } else if ((al_eq(a, sym("quote")) && pairp(b) && (tail(b) === null))) {
        return xarAstDepthExceedsP(xarAstDepthPush(head(b), d, al_wrap((tot + 1n)), rest), cap, totCap);
      } else {
        const s1 = xarAstDepthPush(b, d, tot, rest);
        const s2 = xarAstDepthPush(a, al_wrap((d + 1n)), al_wrap((tot + 1n)), s1);
        return xarAstDepthExceedsP(s2, cap, totCap);
      }
    } else if (vecp(x)) {
      return xarAstDepthExceedsP(xarAstDepthPushVec(x, al_wrap((al_len(x) - 1n)), d, al_wrap((tot + 1n)), rest), cap, totCap);
    } else {
      return xarAstDepthExceedsP(rest, cap, totCap);
    }
  }
}

/**
 * Parse Alien source via pure `try-parse-lisp`, enforcing AST nesting caps (2048 call / 8192 total), normalizing vector literals, and
 * lower-casing error text.
 */
export function xarParseLisp(src: string): XarParseRes {
  const r = tryParseLisp(src);
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    const ast = al_at(r, 1n);
    if (al_truthy(xarAstDepthExceedsP([[ast, 0n, 0n]], 2048n, 8192n))) {
      return cons(null, "AST nesting depth exceeds maximum (2048)");
    } else {
      return cons(
        true,
        (((stringFind(src, "#(", 0n) < 0n) || (!al_truthy(xarHasVecLoop(ast)))) ? ast : xarVl(ast))
      );
    }
  } else {
    return cons(null, xarLcFirst(al_at(r, 1n)));
  }
}

/**
 * Reserved Python 3 keywords (including soft keywords `match`/`case`/`type`) that cannot be emitted
 * as bare identifiers.
 */
export function xarKwPy(): ReadonlyMap<unknown, unknown> {
  return xarListToSet([
    "False",
    "None",
    "True",
    "and",
    "as",
    "assert",
    "async",
    "await",
    "break",
    "class",
    "continue",
    "def",
    "del",
    "elif",
    "else",
    "except",
    "finally",
    "for",
    "from",
    "global",
    "if",
    "import",
    "in",
    "is",
    "lambda",
    "nonlocal",
    "not",
    "or",
    "pass",
    "raise",
    "return",
    "try",
    "while",
    "with",
    "yield",
    "match",
    "case",
    "type"
  ]);
}

/** Reserved JavaScript/TypeScript keywords and strict-mode forbidden identifiers. */
export function xarKwJs(): ReadonlyMap<unknown, unknown> {
  return xarListToSet([
    "var",
    "let",
    "const",
    "function",
    "return",
    "class",
    "new",
    "delete",
    "in",
    "of",
    "default",
    "switch",
    "case",
    "break",
    "continue",
    "try",
    "catch",
    "finally",
    "throw",
    "typeof",
    "void",
    "this",
    "super",
    "import",
    "export",
    "null",
    "true",
    "false",
    "do",
    "while",
    "for",
    "if",
    "else",
    "with",
    "yield",
    "await",
    "async",
    "enum",
    "interface",
    "package",
    "private",
    "protected",
    "public",
    "static",
    "implements",
    "debugger",
    "arguments",
    "eval",
    "extends",
    "instanceof"
  ]);
}

/** Reserved Rust keywords (including strict and reserved-for-future keywords). */
export function xarKwRust(): ReadonlyMap<unknown, unknown> {
  return xarListToSet([
    "fn",
    "let",
    "mut",
    "match",
    "if",
    "else",
    "loop",
    "while",
    "for",
    "in",
    "return",
    "struct",
    "enum",
    "impl",
    "trait",
    "pub",
    "use",
    "mod",
    "type",
    "const",
    "static",
    "ref",
    "move",
    "self",
    "Self",
    "super",
    "crate",
    "where",
    "as",
    "break",
    "continue",
    "true",
    "false",
    "async",
    "await",
    "dyn",
    "box",
    "extern",
    "unsafe",
    "abstract",
    "become",
    "do",
    "final",
    "macro",
    "override",
    "priv",
    "try",
    "typeof",
    "unsized",
    "virtual",
    "yield"
  ]);
}

/** Return the reserved-keyword map for the selected target language. */
export function xarKwMap(lang: string): ReadonlyMap<unknown, unknown> {
  if (al_equal(lang, "py")) {
    return xarKwPy();
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return xarKwJs();
  } else {
    return xarKwRust();
  }
}

/** Test whether an ASCII byte is alphanumeric or an underscore. */
export function xarIsAlnumOrUnder(cc: unknown): unknown {
  return (
    (al_bool((cc >= 97n)) && al_bool((cc <= 122n))) ||
    (
      (al_bool((cc >= 65n)) && al_bool((cc <= 90n))) ||
      ((al_bool((cc >= 48n)) && al_bool((cc <= 57n))) || al_bool((cc === 95n)))
    )
  );
}

/** Uppercase an ASCII lowercase letter byte while leaving other bytes unchanged. */
export function xarCapCc(cc: unknown): unknown {
  if (((cc >= 97n) && (cc <= 122n))) {
    return bytesByte(al_wrap((cc - 32n)));
  } else {
    return bytesByte(cc);
  }
}

/** Return true for targets that use camelCase identifier sanitization (JS and TS). */
export function xarIsCamel(lang: unknown): unknown {
  return xarStrEq2(lang, "js", "ts");
}

/**
 * Map Lisp punctuation (`?`, `!`, `+`, `*`, `/`, `<`, `>`, `=`, `.`, `:`) to valid snake_case or
 * camelCase identifier tokens.
 */
export function xarSanSpecial(cc: unknown, camel: unknown, hasOut: unknown): unknown {
  switch (cc) {
    case 63n:
    {
      if (al_truthy(camel)) {
        return "P";
      } else {
        return "_p";
      }
    }
    case 33n:
    {
      if (al_truthy(camel)) {
        return "Bang";
      } else {
        return "_bang";
      }
    }
    case 43n:
    {
      if (al_truthy(camel)) {
        return "Plus";
      } else {
        return "_plus_";
      }
    }
    case 42n:
    {
      if (al_truthy(camel)) {
        return "Star";
      } else {
        return "_star_";
      }
    }
    case 47n:
    {
      if (al_truthy(camel)) {
        return "Div";
      } else {
        return "_div_";
      }
    }
    case 60n:
    {
      if (al_truthy(camel)) {
        return "Lt";
      } else {
        return "_lt_";
      }
    }
    case 62n:
    {
      if (al_truthy(camel)) {
        return "Gt";
      } else {
        return "_gt_";
      }
    }
    case 61n:
    {
      if (al_truthy(camel)) {
        return "Eq";
      } else {
        return "_eq_";
      }
    }
    case 46n:
    {
      if (al_truthy(camel)) {
        return "Dot";
      } else {
        return "_dot_";
      }
    }
    case 58n:
    {
      return "_";
    }
    default:
    {
      if (al_truthy(hasOut)) {
        return "_";
      } else {
        return "_";
      }
    }
  }
}

/**
 * Tail-recursively sanitize an Alien symbol into a valid snake_case or camelCase identifier, turning
 * `->` into `to`/`_to_`.
 */
export function xarSanLoop(s: unknown, i: unknown, n: unknown, seg: unknown, camel: unknown, capNext: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(xarCoreMFlush(s, seg, i, acc)));
    }
  } else {
    const cc = al_at(s, i);
    if (((cc === 45n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 62n))) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      const tok = (al_truthy(camel) ? ((acc2 === null) ? "to" : "To") : "_to_");
      return xarSanLoop(s, al_wrap((i + 2n)), n, al_wrap((i + 2n)), camel, camel, cons(tok, acc2));
    } else if ((cc === 45n)) {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      if (al_truthy(camel)) {
        return xarSanLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), camel, al_bool((!(acc2 === null))), ((acc2 === null) ? cons("_", acc2) : acc2));
      } else {
        return xarSanLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), camel, null, cons("_", acc2));
      }
    } else if (al_truthy(xarIsAlnumOrUnder(cc))) {
      if ((al_truthy(capNext) && (cc >= 97n) && (cc <= 122n))) {
        const acc2 = xarCoreMFlush(s, seg, i, acc);
        return xarSanLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), camel, null, cons(xarCapCc(cc), acc2));
      } else {
        return xarSanLoop(s, al_wrap((i + 1n)), n, seg, camel, null, acc);
      }
    } else {
      const acc2 = xarCoreMFlush(s, seg, i, acc);
      const tok = xarSanSpecial(cc, camel, al_bool((!(acc2 === null))));
      return xarSanLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), camel, null, cons(tok, acc2));
    }
  }
}

/**
 * Ensure a sanitized identifier is non-empty, does not start with a digit, and does not collide with
 * a target keyword.
 */
export function xarFixIdentHead(s: unknown, kw: unknown): unknown {
  const s1 = ((al_len(s) === 0n) ? "_" : s);
  const c0 = al_at(s1, 0n);
  const s2 = (((c0 >= 48n) && (c0 <= 57n)) ? ("_" + s1) : s1);
  if (kw.has(s2)) {
    return (s2 + "_");
  } else {
    return s2;
  }
}

/** Find the byte index of the last `/` in a symbol name, or -1 if none exists. */
export function xarLastSlashLoop(s: unknown, i: unknown, n: unknown, last: unknown): unknown {
  if ((i >= n)) {
    return last;
  } else {
    return xarLastSlashLoop(s, al_wrap((i + 1n)), n, ((al_at(s, i) === 47n) ? i : last));
  }
}

/**
 * Return the `mod/member` split index of a symbol name (its last `/`), or -1 for slash-free names and
 * the division operators `/`, `fx/` and `f64/`.
 */
// local
function xarCoreMSymSlash(raw: unknown, n: unknown): unknown {
  if ((al_equal(raw, "/") ||
    al_equal(raw, "fx/") ||
    al_equal(raw, "f64/") ||
    (bytesFindByte(raw, 0n, 47n) < 0n))) {
    return -1n;
  } else {
    return xarLastSlashLoop(raw, 0n, n, -1n);
  }
}

/** Split an optional `alias/` qualifier from head symbol HN, returning `(values prefix bare)` with `""` when unqualified. */
export function xarBareHead(hn: string): unknown {
  const n = al_len(hn);
  const sl = xarCoreMSymSlash(hn, n);
  if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
    return [al_sub(hn, 0n, sl), al_sub(hn, al_wrap((sl + 1n)), n)];
  } else {
    return ["", hn];
  }
}

/** Split a dotted module path (e.g. `a.b.c`) into its component segment strings. */
export function xarSplitDotLoop(s: string, i: bigint, n: bigint, start: bigint, acc: XarStrList): XarStrList {
  if ((i >= n)) {
    return reverse(cons(al_sub(s, start, n), acc));
  } else if ((al_at(s, i) === 46n)) {
    return xarSplitDotLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(al_sub(s, start, i), acc));
  } else {
    return xarSplitDotLoop(s, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Sanitize each segment of a dotted module path into a target-valid identifier. */
export function xarFmtModSegs(segs: XarStrList, lang: string, kw: ReadonlyMap<unknown, unknown>, acc: XarStrList): XarStrList {
  if ((acc === null)) {
    return xarMapList(segs, ((seg) => {
      return xarSanitizeIdent(seg, lang, kw);
    }));
  } else {
    return xarAppendFast(reverse(acc), xarMapList(segs, ((seg) => {
      return xarSanitizeIdent(seg, lang, kw);
    })));
  }
}

/** Render a dotted Alien module path using `::` in Rust and `.` in Python/JS/TS. */
export function xarFmtModPath(modraw: string, lang: string, kw: ReadonlyMap<unknown, unknown>): string {
  const sep = (al_equal(lang, "rust") ? "::" : ".");
  const segs = xarSplitDotLoop(modraw, 0n, al_len(modraw), 0n, null);
  const fsegs = xarFmtModSegs(segs, lang, kw, null);
  return stringJoin(fsegs, sep);
}

/** Infer the target language (`rust`, `py`, or `ts`) from sentinel keys present in a keyword map. */
export function xarKwLangFromMap(kw: unknown): unknown {
  if (kw.has("mut")) {
    return "rust";
  } else if (kw.has("elif")) {
    return "py";
  } else {
    return "ts";
  }
}

/**
 * Sanitize a raw symbol using the precomputed injective mangling override (`mg:`) when available,
 * preserving `_`.
 */
export function xarSanitizeIdent(raw: unknown, lang: unknown, kw: unknown): unknown {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const sc = (kw.get(sym("scache")) ?? null);
    const hit = ((sc === null) ? null : (sc.get(raw) ?? null));
    if ((!(hit === null))) {
      return hit;
    } else {
      const mg = (kw.get(("mg: " + raw)) ?? null);
      if ((!(mg === null))) {
        return mg;
      } else {
        return xarSanitizeIdentBase(raw, lang, kw);
      }
    }
  }
}

/**
 * `p/m` is a module-qualified reference only when p names a module or import alias declared by the program
 * (the keyword map built by xar-build-mangle carries "qm: <lowercase name>") and the whole symbol is not itself
 * a top-level declaration or one of its helpers ("tl: <lowercase name>", e.g. accessor `|m/s-x|` of struct `|m/s|`).
 * Any other name containing `/` (a def, let or lambda binder such as `a/b`) is an ordinary symbol: `/` is sanitized
 * like every other special char, never turned into `a.b` / `a::b`. Without a mangling table the legacy rule applies.
 */
export function xarQualPrefixOk(raw: unknown, pfx: unknown, kw: unknown): unknown {
  return (
    al_bool((!(al_truthy(xarTopSlashSymP(raw, kw))))) &&
    (al_bool((!kw.has("qm-on"))) || al_bool(kw.has(("qm: " + stringDowncase(pfx)))))
  );
}

/**
 * Test whether a whole symbol was marked as a top-level slash-bearing declaration (or a derived
 * helper of one), so splitting it at the slash would resolve it to the wrong entity.
 */
export function xarTopSlashSymP(raw: unknown, kw: unknown): unknown {
  return (al_bool((!(kw === null))) && al_bool(kw.has(("tl: " + stringDowncase(raw)))));
}

/**
 * Base non-injective identifier sanitizer that splits declared `mod/member` paths and sanitizes bare
 * Lisp names.
 */
export function xarSanitizeIdentBase(raw: unknown, lang: unknown, kw: unknown): unknown {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const n = al_len(raw);
    const sl = xarCoreMSymSlash(raw, n);
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < n) &&
      al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)))) {
      const pfx = al_sub(raw, 0n, sl);
      const mem = al_sub(raw, al_wrap((sl + 1n)), n);
      const sep = (al_equal(lang, "rust") ? "::" : ".");
      return (xarFmtModPath(pfx, lang, kw) + sep + xarSanitizeIdent(mem, lang, kw));
    } else {
      const camel = xarIsCamel(lang);
      const base = xarSanLoop(raw, 0n, n, 0n, camel, null, null);
      const fixed = xarFixIdentHead(base, kw);
      if ((al_equal(lang, "rust") && al_equal(fixed, "_"))) {
        return "_wild";
      } else {
        return fixed;
      }
    }
  }
}

/** Tail-recursively convert an Alien type or variant name into PascalCase, expanding `->` to `To`. */
export function xarPascalLoop(s: unknown, i: unknown, n: unknown, capNext: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const cc = al_at(s, i);
    if (((cc === 45n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 62n))) {
      return xarPascalLoop(s, al_wrap((i + 2n)), n, true, cons("To", acc));
    } else if (((cc === 45n) || (cc === 95n))) {
      return xarPascalLoop(s, al_wrap((i + 1n)), n, true, acc);
    } else if (al_truthy(xarIsAlnumOrUnder(cc))) {
      const ch = (al_truthy(capNext) ? xarCapCc(cc) : bytesByte(cc));
      return xarPascalLoop(s, al_wrap((i + 1n)), n, null, cons(ch, acc));
    } else {
      const tok = xarSanSpecial(cc, true, al_bool((!(acc === null))));
      return xarPascalLoop(s, al_wrap((i + 1n)), n, true, cons(tok, acc));
    }
  }
}

/** Sanitize a raw type or variant name into a keyword-safe PascalCase identifier. */
export function xarPascalIdent(raw: unknown, kw: unknown): unknown {
  const base = xarPascalLoop(raw, 0n, al_len(raw), true, null);
  return xarFixIdentHead(base, kw);
}

/** Sanitize dotted module segments and join them with `_` for flattened single-file Py/JS prefixes. */
export function xarModFlatSegsLoop(segs: XarStrList, lang: string, kw: ReadonlyMap<unknown, unknown>, acc: XarStrList): string {
  if ((segs === null)) {
    return stringJoin(reverse(acc), "_");
  } else {
    return xarModFlatSegsLoop(tail(segs), lang, kw, cons(xarSanitizeIdent(head(segs), lang, kw), acc));
  }
}

/**
 * Convert dotted module segments into concatenated PascalCase tokens for flattened Py/JS type
 * prefixes.
 */
export function xarModPascalSegsLoop(segs: XarStrList, kw: ReadonlyMap<unknown, unknown>, acc: XarStrList): string {
  if ((segs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const p = xarPascalLoop(head(segs), 0n, al_len(head(segs)), true, null);
    return xarModPascalSegsLoop(tail(segs), kw, cons(xarFixIdentHead(p, kw), acc));
  }
}

/**
 * Build the flattened `mod_sub` value prefix used when lowering inline modules into top-level Py/JS
 * code.
 */
export function xarModFlatPfx(mlow: string, lang: string, kw: ReadonlyMap<unknown, unknown>): string {
  const segs = xarSplitDotLoop(mlow, 0n, al_len(mlow), 0n, null);
  return xarModFlatSegsLoop(segs, lang, kw, null);
}

/** Build the flattened PascalCase type prefix used when lowering inline module types into Py/JS. */
export function xarModPascalPfx(mlow: string, kw: ReadonlyMap<unknown, unknown>): string {
  const segs = xarSplitDotLoop(mlow, 0n, al_len(mlow), 0n, null);
  return xarModPascalSegsLoop(segs, kw, null);
}

/** Check whether a lowercased module name was declared inline in the current file's symbol table. */
export function xarInlineModP(mlow: unknown, stbl: unknown): unknown {
  return (
    al_bool((!(stbl === null))) &&
    (al_bool((!(mlow === null))) && al_bool(stbl.has(("__inline_mod_" + mlow))))
  );
}

/** Check whether a lowercased alias name collides with the root namespace segment of any inline module. */
export function xarInlineModRootP(alow: unknown, stbl: unknown): unknown {
  return (
    al_bool((!(stbl === null))) &&
    (al_bool((!(alow === null))) && al_bool(stbl.has(("__inline_mod_root_" + alow))))
  );
}

/**
 * Resolve a TypeScript qualified `alias/member` reference to its effective prefix (`alias` rename for
 * disambiguated external ES imports, or full `a.b` namespace path when an inline alias collides with
 * an inline module root).
 */
export function xarTsResolveAliasPfx(raw: unknown, env: unknown, stbl: unknown): unknown {
  if (((env === null) || (stbl === null))) {
    return [null, null];
  } else {
    const n = al_len(raw);
    const sl = xarCoreMSymSlash(raw, n);
    if (((sl > 0n) && (al_wrap((sl + 1n)) < n) && (!(al_truthy(xarTopSlashSymP(raw, xarEnvKw(env))))))) {
      const pfx = stringDowncase(al_sub(raw, 0n, sl));
      const mem = al_sub(raw, al_wrap((sl + 1n)), n);
      const al = xarEnvAliases(env);
      const tsAl = ((al === null) ? null : (al.get(("__ts_alias_" + pfx)) ?? null));
      if ((!(tsAl === null))) {
        return [tsAl, mem];
      } else {
        const tm = ((al === null) ? null : (al.get(pfx) ?? null));
        if (((!(tm === null)) &&
          al_truthy(xarInlineModP(tm, stbl)) &&
          al_truthy(xarInlineModRootP(pfx, stbl)))) {
          return [xarFmtModPath(tm, "ts", xarEnvKw(env)), mem];
        } else {
          return [null, null];
        }
      }
    } else {
      return [null, null];
    }
  }
}

/** Check whether an inline module defines a given value/function/accessor symbol. */
export function xarModHasDefP(mlow: unknown, syml: unknown, stbl: unknown): unknown {
  return (
    (!(stbl === null))
      ? (
        (!(mlow === null))
          ? (() => {
            const md = (stbl.get(("__mod_defs_" + mlow)) ?? null);
            return (al_bool((!(md === null))) && al_bool(md.has(syml)));
          })()
          : null
      )
      : null
  );
}

/** Check whether an inline module declares a given struct, type alias, or algebraic data type/variant. */
export function xarModHasTypeP(mlow: unknown, syml: unknown, stbl: unknown): unknown {
  return (
    al_bool((!(stbl === null))) &&
    (al_bool((!(mlow === null))) && al_bool(stbl.has(("__mod_type_" + mlow + "/" + syml))))
  );
}

/** Return true when a raw type/variant name was declared directly at top level (never a module member). */
export function xarTopTypeP(raw: unknown, stbl: unknown): unknown {
  return (al_bool((!(stbl === null))) && al_bool(stbl.has(("__top_type_" + stringDowncase(raw)))));
}

/**
 * Resolve a qualified, module-local, or unqualified-imported symbol to its owning inline module and
 * bare member name.
 */
export function xarResolveModSym(raw: unknown, isType: unknown, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return [null, null];
  } else {
    const low = stringDowncase(raw);
    const cm = xarEnvCurmod(env);
    if ((al_truthy(isType) && al_truthy(xarModHasTypeP(cm, low, stbl)))) {
      return [cm, raw];
    } else {
      const n = al_len(raw);
      const sl = xarCoreMSymSlash(raw, n);
      if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
        const pfx = stringDowncase(al_sub(raw, 0n, sl));
        const mem = al_sub(raw, al_wrap((sl + 1n)), n);
        const al = xarEnvAliases(env);
        const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
        if ((al_truthy(xarInlineModP(tm, stbl)) &&
          (!(al_truthy(xarTopSlashSymP(raw, xarEnvKw(env))))) &&
          (!(al_truthy(isType) &&
            (!(al_truthy(xarModHasTypeP(tm, stringDowncase(mem), stbl)))) &&
            al_truthy(xarTopTypeP(raw, stbl)))))) {
          return [tm, mem];
        } else {
          return [null, null];
        }
      } else {
        const hitCm = (al_truthy(isType) ? xarModHasTypeP(cm, low, stbl) : xarModHasDefP(cm, low, stbl));
        if (al_truthy(hitCm)) {
          return [cm, raw];
        } else {
          const uq = xarEnvUnqual(env);
          const tm = ((uq === null) ? null : (uq.get(low) ?? null));
          if (al_truthy(xarInlineModP(tm, stbl))) {
            return [tm, raw];
          } else {
            return [null, null];
          }
        }
      }
    }
  }
}

/**
 * Return the collision-resolved `__pascal_<key>` base recorded by the pre-scan, or NAME's plain
 * PascalCase spelling when the symbol table has no entry.
 */
// local
function xarCoreMPascalBase(stbl: unknown, key: unknown, name: unknown): unknown {
  const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + key)) ?? null));
  if ((hit === null)) {
    return xarPascalLoop(name, 0n, al_len(name), true, null);
  } else {
    return hit;
  }
}

/**
 * Look up the PascalCase base the enclosing inline module declared for a type name, or nil outside a
 * module or when the module declares no such type.
 */
// local
function xarCoreMCurmodPascal(raw: unknown, env: unknown, stbl: unknown): unknown {
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  if (((!(cm === null)) && (!(stbl === null)))) {
    return (stbl.get(("__pascal_" + cm + "/" + stringDowncase(raw))) ?? null);
  } else {
    return null;
  }
}

/**
 * Resolve a type/variant name to its collision-free PascalCase identifier, prefixing inline-module
 * types in Py/JS and honoring module-local declaration casing and colliding TS namespace aliases.
 */
export function xarLookupPascalIn(raw: unknown, env: unknown, stbl: unknown, kw: unknown, lang: unknown): unknown {
  if (al_truthy(xarStrEq2(lang, "py", "js"))) {
    const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
    if ((!(tmod === null))) {
      const mbase = xarCoreMPascalBase(stbl, (tmod + "/" + stringDowncase(mem)), mem);
      return xarFixIdentHead((xarModPascalPfx(tmod, kw) + "__" + mbase), kw);
    } else {
      return xarLookupPascal(raw, stbl, kw);
    }
  } else if (al_equal(lang, "ts")) {
    const hitCm = xarCoreMCurmodPascal(raw, env, stbl);
    if ((!(hitCm === null))) {
      return xarFixIdentHead(hitCm, kw);
    } else if (al_truthy(xarTopTypeP(raw, stbl))) {
      return xarLookupPascal(raw, stbl, kw);
    } else {
      const [tpfx, mem] = xarTsResolveAliasPfx(raw, env, stbl);
      if ((!(tpfx === null))) {
        const al = xarEnvAliases(env);
        const sl = xarLastSlashLoop(raw, 0n, al_len(raw), -1n);
        const pfxLow = stringDowncase(al_sub(raw, 0n, sl));
        const tm = ((al === null) ? null : (al.get(pfxLow) ?? null));
        const qlow = ((tm === null) ? stringDowncase(mem) : (tm + "/" + stringDowncase(mem)));
        const mbase = xarCoreMPascalBase(stbl, qlow, mem);
        return (tpfx + "." + xarFixIdentHead(mbase, kw));
      } else {
        return xarLookupPascal(raw, stbl, kw);
      }
    }
  } else {
    const hitCm = xarCoreMCurmodPascal(raw, env, stbl);
    if ((!(hitCm === null))) {
      return xarFixIdentHead(hitCm, kw);
    } else {
      return xarLookupPascal(raw, stbl, kw);
    }
  }
}

/**
 * Look up a type or variant's collision-resolved PascalCase name in the symbol table, supporting
 * `mod/Type` paths only when the prefix is a declared module/alias and the name is not a top-level bare type.
 */
export function xarLookupPascal(raw: unknown, stbl: unknown, kw: unknown): unknown {
  const n = al_len(raw);
  const sl = xarCoreMSymSlash(raw, n);
  if (((sl > 0n) &&
    (al_wrap((sl + 1n)) < n) &&
    al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)) &&
    (!(al_truthy(xarTopTypeP(raw, stbl)))))) {
    const pfx = al_sub(raw, 0n, sl);
    const mem = al_sub(raw, al_wrap((sl + 1n)), n);
    const lang = xarKwLangFromMap(kw);
    const sep = (al_equal(lang, "rust") ? "::" : ".");
    const mbase = xarCoreMPascalBase(stbl, stringDowncase(raw), mem);
    return (xarFmtModPath(pfx, lang, kw) + sep + xarFixIdentHead(mbase, kw));
  } else {
    return xarFixIdentHead(xarCoreMPascalBase(stbl, stringDowncase(raw), raw), kw);
  }
}

/**
 * Scope env: (vec rmap used kw curmod aliases unqual)
 * Create a fresh scope environment initialized with the target language's plain keyword map.
 */
export function xarEnvEmpty(lang: unknown): unknown {
  return [new Map(), new Map(), xarKwMap(lang), null, new Map(), new Map()];
}

/**
 * Create a fresh scope environment initialized with the program's injective-mangled keyword map from
 * the symbol table.
 */
export function xarEnvEmptyS(lang: unknown, stbl: unknown): unknown {
  return [new Map(), new Map(), xarStblKw(stbl, lang), null, new Map(), new Map()];
}

/** Read the raw-symbol-to-rendered-identifier rename map from a scope environment vector. */
export function xarEnvRmap(env: readonly unknown[]): unknown {
  return al_at(env, 0n);
}

/** Read the set of rendered identifiers already bound in the current lexical scope. */
export function xarEnvUsed(env: readonly unknown[]): unknown {
  return al_at(env, 1n);
}

/** Read the keyword and injective-mangling table from a scope environment vector. */
export function xarEnvKw(env: readonly unknown[]): unknown {
  return al_at(env, 2n);
}

/** Read the enclosing inline module name (or nil at top level) from a scope environment. */
export function xarEnvCurmod(env: readonly unknown[]): unknown {
  return al_vec_get_or(env, 3n, null);
}

/** Read the import-alias map (`alias -> module`) from a scope environment. */
export function xarEnvAliases(env: readonly unknown[]): unknown {
  return al_vec_get_or(env, 4n, null);
}

/** Read the unqualified-import map (`member -> module`) from a scope environment. */
export function xarEnvUnqual(env: readonly unknown[]): unknown {
  return al_vec_get_or(env, 5n, null);
}

/**
 * Return a copy of the scope environment updated with a new module context, import aliases, and
 * unqualified imports.
 */
export function xarEnvWithMod(env: readonly unknown[], curmod: unknown, aliases: unknown, unqual: unknown): readonly unknown[] {
  return [xarEnvRmap(env), xarEnvUsed(env), xarEnvKw(env), curmod, aliases, unqual];
}

/** Return a copy of the scope environment with an updated set of used rendered names. */
export function xarEnvWithUsed(env: readonly unknown[], used: unknown): readonly unknown[] {
  return [xarEnvRmap(env), used, xarEnvKw(env), xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)];
}

/** Merge a list of rendered identifier names into a `used` set to prevent inner shadow collisions. */
export function xarMergeUsedLoop(ks: XarStrList, dst: XarStrSet): XarStrSet {
  if ((ks === null)) {
    return dst;
  } else {
    return xarMergeUsedLoop(tail(ks), mapPut(dst, head(ks), true));
  }
}

/**
 * Pick the lowest unused `base_N` suffix that collides with neither local bindings nor program-wide
 * mangled names.
 */
export function xarEnvFreshLoop(base: unknown, k: unknown, used: unknown, kw: unknown): unknown {
  const cand = (base + "_" + al_str(k));
  if ((used.has(cand) || kw.has(("out: " + cand)))) {
    return xarEnvFreshLoop(base, al_wrap((k + 1n)), used, kw);
  } else {
    return cand;
  }
}

/**
 * Allocate a lexical binder in the scope environment, deduplicating shadows and renaming away from
 * renderer-internal names.
 */
export function xarEnvAlloc(rawSym: unknown, env: unknown, lang: unknown, dedupAlways: unknown): unknown {
  const raw = (symbolp(rawSym) ? al_str(rawSym) : "_v");
  const kw = xarEnvKw(env);
  const base = xarSanitizeIdent(raw, lang, kw);
  const rmap = xarEnvRmap(env);
  const used = xarEnvUsed(env);
  const needFresh = al_or(
    (al_truthy(al_or(xarIsCamel(lang), () => dedupAlways)) ? al_bool(used.has(base)) : null),
    () => al_or(
      (al_truthy(dedupAlways) ? al_bool(used.has(base)) : null),
      () => al_bool(kw.has(("int: " + base)))
    )
  );
  const chosen = (al_truthy(needFresh) ? xarEnvFreshLoop(base, 2n, used, kw) : base);
  const nrmap = mapPut(rmap, raw, chosen);
  const nused = mapPut(mapPut(used, chosen, true), ("__xar_loc_" + raw), true);
  return [chosen, [nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)]];
}

/**
 * Collect the `__xar_loc_*` shadow markers from a `used` map so a rebuilt body scope keeps knowing
 * which raw names a binder masks.
 */
export function xarEnvLocMarksLoop(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (((al_len(head(ks)) >= 10n) && al_equal(al_sub(head(ks), 0n, 10n), "__xar_loc_"))) {
    return xarEnvLocMarksLoop(tail(ks), cons(head(ks), acc));
  } else {
    return xarEnvLocMarksLoop(tail(ks), acc);
  }
}

/** Return the `__xar_loc_*` marker keys of a `used` map. */
export function xarEnvLocMarks(used: unknown): unknown {
  if ((used === null)) {
    return null;
  } else {
    return xarEnvLocMarksLoop(mapKeys(used), null);
  }
}

/**
 * Allocate a binder like `xar-env-alloc`, keeping wildcard `_` unrenamed unless deduplication is
 * forced.
 */
export function xarEnvAllocWild(rawSym: unknown, env: unknown, lang: unknown, dedupAlways: unknown): unknown {
  const raw = (symbolp(rawSym) ? al_str(rawSym) : "_");
  if ((al_equal(raw, "_") && (!al_truthy(dedupAlways)))) {
    return ["_", env];
  } else {
    return xarEnvAlloc(rawSym, env, lang, dedupAlways);
  }
}

/**
 * Resolve a symbol reference through lexical renames and module scoping, optionally qualifying a
 * bare Rust trait method with an unambiguous bound in scope.
 */
export function xarEnvLookupInOpt(raw: unknown, env: unknown, stbl: unknown, lang: unknown, qualBound: boolean): unknown {
  const hit = (xarEnvRmap(env).get(raw) ?? null);
  if ((al_truthy(hit) && (!(al_equal(lang, "rust") && al_equal(hit, "_"))))) {
    return hit;
  } else if (al_truthy(xarStrEq2(lang, "py", "js"))) {
    const [tmod, mem] = xarResolveModSym(raw, null, env, stbl);
    if ((!(tmod === null))) {
      const kw = xarEnvKw(env);
      return xarFixIdentHead((xarModFlatPfx(tmod, lang, kw) + "__" + xarSanitizeIdent(mem, lang, kw)), kw);
    } else {
      return xarSanitizeIdent(raw, lang, xarEnvKw(env));
    }
  } else if (al_equal(lang, "ts")) {
    const [tpfx, mem] = xarTsResolveAliasPfx(raw, env, stbl);
    if ((!(tpfx === null))) {
      const kw = xarEnvKw(env);
      return (tpfx + "." + xarSanitizeIdent(mem, "ts", kw));
    } else {
      const kw = xarEnvKw(env);
      const low = stringDowncase(raw);
      const cm = xarEnvCurmod(env);
      const uq = xarEnvUnqual(env);
      const hasTr = (al_bool((!(stbl === null))) && al_bool(stbl.has("__has_traits")));
      const tm = (((uq === null) || (!al_truthy(hasTr))) ? null : (uq.get(low) ?? null));
      const cmTkey = ((al_truthy(hasTr) && (!(cm === null))) ? xarMethodTrait((cm + "/" + low), stbl) : null);
      const cmExtFwd = (
        (!(cmTkey === null))
          ? (() => {
            const recs = xarTraitImplRecs(cmTkey, stbl);
            return (al_bool((!(recs === null))) && al_bool((!(al_equal(xarImplRecMod(xarListLast(recs)), cm)))));
          })()
          : null
      );
      if (((!(tm === null)) && al_truthy(xarInlineModP(tm, stbl)))) {
        return (xarFmtModPath(tm, "ts", kw) + "." + xarSanitizeIdent(raw, "ts", kw));
      } else if (al_truthy(cmExtFwd)) {
        return (xarFmtModPath(cm, "ts", kw) + "." + xarSanitizeIdent(raw, "ts", kw));
      } else {
        return xarSanitizeIdent(raw, lang, kw);
      }
    }
  } else if (al_equal(lang, "rust")) {
    const kw = xarEnvKw(env);
    const id = xarSanitizeIdent(raw, lang, kw);
    const tv = (al_truthy(qualBound) ? xarCurBoundTvIn(raw, env, stbl) : null);
    const cm = xarEnvCurmod(env);
    if ((!(tv === null))) {
      return (tv + "::" + xarSanitizeIdent(xarKeyBase(raw), lang, kw));
    } else if (al_equal(id, "_")) {
      return "_wild";
    } else if (((!(cm === null)) &&
      (!(stbl === null)) &&
      stbl.has("__has_traits") &&
      (bytesFindByte(raw, 0n, 47n) < 0n) &&
      (!(al_truthy(xarModHasDefP(cm, stringDowncase(raw), stbl)))) &&
      al_truthy((() => {
        const [tl, mlow] = xarMethodTraitIn(raw, env, stbl);
        return (
          (!(tl === null))
            ? ((xarTraitKeyMod(tl, stbl) === null) ? xarTraitOwnsMethodP(tl, mlow, stbl) : null)
            : null
        );
      })()))) {
      return ("crate::" + id);
    } else {
      return id;
    }
  } else {
    return xarSanitizeIdent(raw, lang, xarEnvKw(env));
  }
}

/**
 * Resolve a symbol reference through lexical renames first, then inline-module flattening (Py/JS) or
 * colliding TS namespace alias expansion, then base sanitization.
 */
export function xarEnvLookupIn(raw: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  return xarEnvLookupInOpt(raw, env, stbl, lang, true);
}

/**
 * Look up a symbol's rendered identifier in the current lexical environment without inline-module
 * resolution.
 */
export function xarEnvLookup(sym_2: unknown, env: unknown, lang: unknown): unknown {
  return xarEnvLookupIn(al_str(sym_2), env, null, lang);
}

/** Look up a raw symbol string's rendered identifier in the current lexical environment. */
export function xarEnvLookupStr(raw: unknown, env: unknown, lang: unknown): unknown {
  return xarEnvLookupIn(raw, env, null, lang);
}

/** Exclude the reader's two distinguished constants from identifier mangling. */
// local
function xarMangleSymbolP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_bool((!(al_eq(x, true))))));
}

/** Walk list spines directly, saving a continuation only for a compound child with remaining siblings. */
// local
/** @unique seen: (!map any bool) */
function xarCollectSyms(x: unknown, stk: readonly unknown[], seen: ReadonlyMap<unknown, boolean>, acc: XarStrList): XarStrList {
  if (pairp(x)) {
    const head_2 = head(x);
    const tail_2 = tail(x);
    if ((pairp(head_2) || vecp(head_2))) {
      return xarCollectSyms(head_2, ((tail_2 === null) ? stk : cons(tail_2, stk)), seen, acc);
    } else if ((al_truthy(xarMangleSymbolP(head_2)) && (!seen.has(head_2)))) {
      return xarCollectSyms(tail_2, stk, mapPut(seen, head_2, true), cons(al_str(head_2), acc));
    } else {
      return xarCollectSyms(tail_2, stk, seen, acc);
    }
  } else if (vecp(x)) {
    return xarCollectSyms(xarVecToList(x), stk, seen, acc);
  } else {
    const found = (al_truthy(xarMangleSymbolP(x)) ? al_bool((!seen.has(x))) : null);
    if ((stk === null)) {
      return reverse((al_truthy(found) ? cons(al_str(x), acc) : acc));
    } else if (al_truthy(found)) {
      return xarCollectSyms(head(stk), tail(stk), mapPut(seen, x, true), cons(al_str(x), acc));
    } else {
      return xarCollectSyms(head(stk), tail(stk), seen, acc);
    }
  }
}

/**
 * Find the lowest `base_N` candidate unused by both already-assigned names and every symbol's base
 * form.
 */
export function xarMangleFresh(base: string, k: bigint, taken: ReadonlyMap<unknown, unknown>, bases: XarStrSet): string {
  const cand = (base + "_" + al_str(k));
  if ((taken.has(cand) || bases.has(cand))) {
    return xarMangleFresh(base, al_wrap((k + 1n)), taken, bases);
  } else {
    return cand;
  }
}

/**
 * Seed the taken-name table with all `al_*` runtime helper names so user identifiers never shadow
 * emitted helpers.
 */
export function xarMangleReserved(lang: string): ReadonlyMap<unknown, unknown> {
  return xarListToSet(xarHelperNames());
}

/**
 * Identifiers the renderer itself emits (quote/cons helpers, prelude names, host-language builtins it calls). A user
 * name that sanitizes onto one of them is renamed (`sym` -> `sym_2`), so user code can never capture or forge a helper;
 * the builtin that legitimately owns the name (not defined by the program) keeps it.
 */
export function xarInternalNames(): XarStrSet {
  return xarListToSet([
    "sym",
    "cons",
    "head",
    "tail",
    "concat",
    "apply",
    "isStruct",
    "raise_err",
    "catch_return",
    "return_val",
    "string_to_symbol",
    "map_put",
    "map_del",
    "force",
    "par_let",
    "parLet",
    "print",
    "str",
    "int",
    "list",
    "sum",
    "max",
    "min",
    "abs",
    "len",
    "isinstance",
    "float",
    "bool",
    "range",
    "dict",
    "set",
    "tuple",
    "String",
    "Number",
    "BigInt",
    "Math",
    "Array",
    "Map",
    "Error",
    "Object",
    "TextEncoder",
    "TextDecoder",
    "Float32Array",
    "Float64Array",
    "Int32Array",
    "Uint8Array",
    "Infinity",
    "NaN",
    "undefined",
    "vec",
    "Vec",
    "Some",
    "None",
    "Ok",
    "Err",
    "Box",
    "Val",
    "Option",
    "Result",
    "String",
    "f64",
    "i64",
    "AlienTruthy",
    "is_alien_truthy",
    "alien_truthy_always"
  ]);
}

/**
 * Record every final program-wide mangled identifier under `out: <name>` so local fresh-name
 * allocation avoids them.
 */
export function xarMangleMarks(ks: XarStrList, kw: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return kw;
  } else {
    return xarMangleMarks(tail(ks), mapPut(kw, ("out: " + head(ks)), true));
  }
}

/** Names of top-level defs (raw), anywhere in the program including module bodies. */
export function xarUserDefsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const f = head(stk);
    const rest = tail(stk);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarUserDefsLoop(rest, acc);
    } else if (((al_eq(head(f), sym("def")) ||
        al_eq(head(f), sym("defun")) ||
        al_eq(head(f), sym("def-")) ||
        al_eq(head(f), sym("defun-local"))) &&
      pairp(tail(f)) &&
      al_truthy(xarFnHdrP(head(tail(f)))))) {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      return xarUserDefsLoop(rest, mapPut(acc, fraw, true));
    } else if ((al_eq(head(f), sym("defmacro")) && pairp(tail(f)) && symbolp(head(tail(f))))) {
      return xarUserDefsLoop(rest, mapPut(acc, al_str(head(tail(f))), true));
    } else if ((al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      return xarUserDefsLoop(xarAppendFast(tail(tail(f)), rest), acc);
    } else {
      return xarUserDefsLoop(rest, acc);
    }
  }
}

/** Declared module names and import aliases (lowercase), for the `p/m` qualification rule. */
export function xarQualModsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const f = head(stk);
    const rest = tail(stk);
    if ((!(pairp(f) && symbolp(head(f)) && pairp(tail(f)) && symbolp(head(tail(f)))))) {
      return xarQualModsLoop(rest, acc);
    } else if (al_eq(head(f), sym("module"))) {
      return xarQualModsLoop(xarAppendFast(tail(tail(f)), rest), mapPut(acc, ("qm: " + stringDowncase(al_str(head(tail(f))))), true));
    } else if (al_eq(head(f), sym("import"))) {
      const [hasAl, alias, _ho, _on] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
      const a1 = mapPut(acc, ("qm: " + stringDowncase(al_str(head(tail(f))))), true);
      return xarQualModsLoop(rest, (
        (al_truthy(hasAl) && symbolp(alias))
          ? mapPut(a1, ("qm: " + stringDowncase(al_str(alias))), true)
          : a1
      ));
    } else {
      return xarQualModsLoop(rest, acc);
    }
  }
}

/** Insert a list of keys into a map under a shared string prefix (e.g. `int: ` for internal names). */
export function xarMangleMarksPfx(ks: XarStrList, pfx: string, kw: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return kw;
  } else {
    return xarMangleMarksPfx(tail(ks), pfx, mapPut(kw, (pfx + head(ks)), true));
  }
}

/** Precompute sanitized target-language base identifiers in one pass, returning both the occupied base set and raw-to-base map for collision avoidance. */
export function xarMangleBasesAndMap(names: XarStrList, lang: string, kw: ReadonlyMap<unknown, unknown>, bases: XarStrSet, bmap: XarStrMap): unknown {
  if ((names === null)) {
    return [bases, bmap];
  } else {
    const raw = head(names);
    const b = xarSanitizeIdentBase(raw, lang, kw);
    return xarMangleBasesAndMap(tail(names), lang, kw, mapPut(bases, b, true), mapPut(bmap, raw, b));
  }
}

/**
 * Assign injective `mg:` renames across all program symbols while allowing non-redefined builtins to
 * keep internal host names.
 */
export function xarMangleAssign2(names: XarStrList, lang: string, kw: ReadonlyMap<unknown, unknown>, bases: XarStrSet, bmap: XarStrMap, taken: ReadonlyMap<unknown, unknown>, ov: XarStrMap, scache: XarStrMap, udefs: XarStrSet, inames: XarStrSet): unknown {
  if ((names === null)) {
    return [taken, ov, scache];
  } else {
    const raw = head(names);
    const b = (bmap.get(raw) ?? null);
    const ownerOk = (
      al_equal((taken.get(b) ?? null), sym("internal")) &&
      al_bool(((udefs.get(raw) ?? null) === null))
    );
    const cacheable = al_bool((bytesFindByte(raw, 0n, 47n) < 0n));
    if ((al_equal(raw, "_") || (!taken.has(b)) || al_truthy(ownerOk))) {
      return xarMangleAssign2(tail(names), lang, kw, bases, bmap, mapPut(taken, b, raw), ov, (al_truthy(cacheable) ? mapPut(scache, raw, b) : scache), udefs, inames);
    } else {
      const cand = xarMangleFresh(b, 2n, taken, bases);
      return xarMangleAssign2(tail(names), lang, kw, bases, bmap, mapPut(taken, cand, raw), mapPut(ov, ("mg: " + raw), cand), (al_truthy(cacheable) ? mapPut(scache, raw, cand) : scache), udefs, inames);
    }
  }
}

/**
 * Tag renderer-internal and host-builtin names in the taken map so user defs colliding with them get
 * renamed.
 */
export function xarMarkInternal(ks: XarStrList, taken: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return taken;
  } else {
    return xarMarkInternal(tail(ks), mapPut(taken, head(ks), sym("internal")));
  }
}

/**
 * Record one `tl:` mark for a slash-bearing top-level name, unless the module its prefix names
 * defines that exact member itself, so genuine `module/member` references keep splitting.
 */
export function xarTopSlashMarkOne(nm: unknown, stbl: unknown, kw: unknown): unknown {
  const low = stringDowncase(nm);
  const n = al_len(low);
  const sl = xarLastSlashLoop(low, 0n, n, -1n);
  if (((sl > 0n) &&
    (al_wrap((sl + 1n)) < n) &&
    (!(al_truthy(xarModHasDefP(al_sub(low, 0n, sl), al_sub(low, al_wrap((sl + 1n)), n), stbl)))) &&
    (!(al_truthy(xarModHasTypeP(al_sub(low, 0n, sl), al_sub(low, al_wrap((sl + 1n)), n), stbl)))))) {
    return mapPut(kw, ("tl: " + low), true);
  } else {
    return kw;
  }
}

/**
 * Mark a top-level struct's field accessors and updaters (`X-field`, `X-with-field`) so they stay
 * whole names when the struct's own name contains a slash.
 */
export function xarTopSlashFieldMarks(base: unknown, fields: unknown, stbl: unknown, kw: unknown): unknown {
  if ((fields === null)) {
    return kw;
  } else {
    const f = stringDowncase(al_str(head(fields)));
    return xarTopSlashFieldMarks(base, tail(fields), stbl, xarTopSlashMarkOne((base + "-with-" + f), stbl, xarTopSlashMarkOne((base + "-" + f), stbl, kw)));
  }
}

/**
 * Walk the symbol table and mark every slash-bearing top-level declaration plus its derived
 * `make-`/`-p`/field helpers, so `|m/s-x|` reads as an accessor of top-level `|m/s|`, not module `m`.
 */
export function xarTopSlashMarksLoop(ks: unknown, stbl: unknown, kw: unknown): unknown {
  if ((ks === null)) {
    return kw;
  } else {
    const k = head(ks);
    if (((al_len(k) > 11n) &&
      al_equal(al_sub(k, 0n, 11n), "__top_type_") &&
      (xarLastSlashLoop(k, 11n, al_len(k), -1n) > 0n))) {
      const base = al_sub(k, 11n, al_len(k));
      const kw1 = xarTopSlashMarkOne(base, stbl, kw);
      const kw2 = xarTopSlashMarkOne(("make-" + base), stbl, kw1);
      const kw3 = xarTopSlashMarkOne((base + "-p"), stbl, kw2);
      return xarTopSlashMarksLoop(tail(ks), stbl, xarTopSlashFieldMarks(base, (stbl.get(base) ?? null), stbl, kw3));
    } else {
      return xarTopSlashMarksLoop(tail(ks), stbl, kw);
    }
  }
}

/**
 * Seed a keyword table with the program's top-level slash-name marks before any identifier is
 * sanitized, so mangling and rendering agree on which names are module-qualified.
 */
export function xarTopSlashMarks(stbl: unknown, kw: unknown): unknown {
  if ((stbl === null)) {
    return kw;
  } else {
    return xarTopSlashMarksLoop(mapKeys(stbl), stbl, kw);
  }
}

/**
 * Collect the raw `make-<struct>` constructor names the Rust backend synthesizes. They never appear as symbols in
 * the source, so without them the mangling table is not injective over the names actually emitted: `(struct a-b ...)`
 * beside `(struct a_b ...)`, or `(struct point ...)` beside a user `make_point` def, would collide on one `pub fn`.
 */
export function xarSynthCtorNames(stk: unknown, seen: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const f = head(stk);
    const rest = tail(stk);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarSynthCtorNames(rest, seen, acc);
    } else if ((al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      return xarSynthCtorNames(xarAppendFast(tail(tail(f)), rest), seen, acc);
    } else if (((al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) && pairp(tail(f)))) {
      const [_ssym, sraw, _tps] = xarSplitTypeHdr(head(tail(f)));
      const nm = ("make-" + sraw);
      if (((al_len(sraw) === 0n) || seen.has(nm))) {
        return xarSynthCtorNames(rest, seen, acc);
      } else {
        return xarSynthCtorNames(rest, mapPut(seen, nm, true), cons(nm, acc));
      }
    } else {
      return xarSynthCtorNames(rest, seen, acc);
    }
  }
}

/** Build the seen-set of already-collected program symbols so a synthesized constructor name is never mangled twice. */
export function xarNameSet(names: XarStrList, acc: XarStrSet): XarStrSet {
  if ((names === null)) {
    return acc;
  } else {
    return xarNameSet(tail(names), mapPut(acc, head(names), true));
  }
}

/**
 * Build the per-target keyword + injective-mangling table (`qm:`, `tl:`, `int:`, `mg:`, `out:`) for
 * an entire parsed program.
 */
export function xarBuildMangle(forms: unknown, lang: string, stbl: unknown): ReadonlyMap<unknown, unknown> {
  const kw00 = mapPut(xarKwMap(lang), "qm-on", true);
  const kw0 = xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, new Map())));
  const names0 = xarCollectSyms(forms, null, new Map(), null);
  const names = (
    al_equal(lang, "rust")
      ? xarAppendFast(names0, xarSynthCtorNames(forms, xarNameSet(names0, new Map()), null))
      : names0
  );
  const udefs = xarUserDefsLoop(forms, new Map());
  const inames = xarInternalNames();
  const taken0 = xarMarkInternal(mapKeys(inames), xarMangleReserved(lang));
  const kw1 = xarMangleMarksPfx(mapKeys(inames), "int: ", kw0);
  const [bases, bmap] = xarMangleBasesAndMap(names, lang, kw0, new Map(), new Map());
  const [taken, ov, scache] = xarMangleAssign2(names, lang, kw0, bases, bmap, taken0, new Map(), new Map(), udefs, inames);
  return mapPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw1, ov)), sym("scache"), scache);
}

/** Return a map containing all entries of the base map overlaid with entries from an extra map. */
export function xarMergeMap<K, V>(m: ReadonlyMap<K, V>, extra: ReadonlyMap<K, V>): ReadonlyMap<K, V> {
  return xarMergeKeys(m, extra, mapKeys(extra));
}

/** Tail-recursively copy a key list from an overlay map into a target map. */
export function xarMergeKeys<K, V>(m: ReadonlyMap<K, V>, extra: ReadonlyMap<K, V>, ks: readonly K[]): ReadonlyMap<K, V> {
  if ((ks === null)) {
    return m;
  } else {
    return xarMergeKeys(mapPut(m, head(ks), (extra.get(head(ks)) ?? null)), extra, tail(ks));
  }
}

/** Keyword map for LANG that carries the program's mangling table (falls back to plain). */
export function xarStblKw(stbl: unknown, lang: string): ReadonlyMap<unknown, unknown> {
  const k = ((stbl === null) ? null : (stbl.get(("__kw_" + lang)) ?? null));
  if ((k === null)) {
    return xarKwMap(lang);
  } else {
    return k;
  }
}

/**
 * Type / variant names go through PascalCase, which is not injective either
 * (`foo-bar` and `foo_bar` -> FooBar).  Disambiguate with a numeric suffix.
 * Check whether a symbol-table key is a recorded PascalCase type or variant entry (`__pascal_*`).
 */
export function xarPascalKeyP(k: string): boolean {
  return (al_bool((al_len(k) > 9n)) && al_equal(al_sub(k, 0n, 9n), "__pascal_"));
}

/**
 * Extract the unqualified lowercased type/variant name from a `__pascal_*` symbol-table key,
 * preserving slashes inside top-level bare symbols while stripping inline module prefixes.
 */
export function xarPascalUlow(k: string, stbl: ReadonlyMap<unknown, unknown>): string {
  const low = al_sub(k, 9n, al_len(k));
  if (stbl.has(("__top_type_" + low))) {
    return low;
  } else {
    const sl = bytesFindByte(low, 0n, 47n);
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < al_len(low)) &&
      al_truthy(xarInlineModP(al_sub(low, 0n, sl), stbl)))) {
      return al_sub(low, al_wrap((sl + 1n)), al_len(low));
    } else {
      return low;
    }
  }
}

/**
 * Collect unique unqualified PascalCase keys and their base rendered names to detect case-folding
 * collisions.
 */
export function xarPascalCollect(ks: XarStrList, stbl: ReadonlyMap<unknown, unknown>, bases: ReadonlyMap<unknown, unknown>, order: XarStrList): unknown {
  if ((ks === null)) {
    return [bases, reverse(order)];
  } else {
    const k = head(ks);
    if ((al_truthy(xarPascalKeyP(k)) && (!(bases.has(("low: " + xarPascalUlow(k, stbl))))))) {
      const ul = xarPascalUlow(k, stbl);
      return xarPascalCollect(tail(ks), stbl, mapPut(mapPut(bases, ("low: " + ul), (stbl.get(k) ?? null)), ("all: " + (stbl.get(k) ?? null)), true), cons(ul, order));
    } else {
      return xarPascalCollect(tail(ks), stbl, bases, order);
    }
  }
}

/**
 * Pick the first unused numeric suffix (`Name2`, `Name3`, ...) that avoids both assigned and base
 * PascalCase names.
 */
export function xarPascalFresh(b: string, k: bigint, taken: XarStrSet, all: ReadonlyMap<unknown, unknown>): string {
  const cand = (b + al_str(k));
  if ((taken.has(cand) || all.has(("all: " + cand)))) {
    return xarPascalFresh(b, al_wrap((k + 1n)), taken, all);
  } else {
    return cand;
  }
}

/**
 * Assign disambiguated PascalCase names for any distinct Alien types/variants that collapse to the
 * same PascalCase spelling.
 */
export function xarPascalAssign(lows: XarStrList, bases: ReadonlyMap<unknown, unknown>, taken: XarStrSet, final: XarStrMap): XarStrMap {
  if ((lows === null)) {
    return final;
  } else {
    const low = head(lows);
    const b = (bases.get(("low: " + low)) ?? null);
    if (taken.has(b)) {
      const cand = xarPascalFresh(b, 2n, taken, bases);
      return xarPascalAssign(tail(lows), bases, mapPut(taken, cand, true), mapPut(final, low, cand));
    } else {
      return xarPascalAssign(tail(lows), bases, mapPut(taken, b, true), final);
    }
  }
}

/** Rewrite colliding `__pascal_*` entries in the symbol table with their disambiguated names. */
export function xarPascalApply(ks: XarStrList, stbl: ReadonlyMap<unknown, unknown>, final: XarStrMap): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return stbl;
  } else {
    const k = head(ks);
    const hit = (al_truthy(xarPascalKeyP(k)) ? (final.get(xarPascalUlow(k, stbl)) ?? null) : null);
    return xarPascalApply(tail(ks), ((hit === null) ? stbl : mapPut(stbl, k, hit)), final);
  }
}

/**
 * Make PascalCase type and variant rendering injective across the whole file so distinct types never
 * share a class/enum name.
 */
export function xarFixPascalCollisions(stbl: unknown): unknown {
  const ks = mapKeys(stbl);
  const [bases, lows] = xarPascalCollect(ks, stbl, new Map(), null);
  const final = xarPascalAssign(lows, bases, new Map(), new Map());
  return xarPascalApply(ks, stbl, final);
}

/**
 * Strip a leading `!` uniqueness sigil from a type-name string, returning `(values had-bang
 * base-name)`.
 */
export function xarStripBang(s: unknown): unknown {
  if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
    return [true, al_sub(s, 1n, al_len(s))];
  } else if (al_truthy(xarT18cBorHeadP(s))) {
    return [null, al_sub(s, 1n, al_len(s))];
  } else {
    return [null, s];
  }
}

/** True for any `&`-prefixed borrow head (`&vec`, `&strbuf`, `&Buf`, ...), excluding `&rest` and `&open`. */
export function xarT18cBorHeadP(s: unknown): boolean {
  return (
    stringp(s) &&
    (
      al_bool((al_len(s) > 1n)) &&
      (
        al_bool((al_at(s, 0n) === 38n)) &&
        (al_bool((!(al_equal(s, "&rest")))) && al_bool((!(al_equal(s, "&open")))))
      )
    )
  );
}

/** Scan `s[i..last)` tracking double-quoted strings and `(open, close)` nesting depth to verify `s[0]` matches `s[last]`. */
export function xarBalancedWrapLoop(s: unknown, i: bigint, last: bigint, depth: bigint, open: bigint, close: bigint, inStr: unknown, esc: unknown): boolean {
  if ((i >= last)) {
    return al_bool((depth === 1n));
  } else {
    const c = al_at(s, i);
    if (al_truthy(inStr)) {
      if (al_truthy(esc)) {
        return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, depth, open, close, true, null);
      } else if ((c === 92n)) {
        return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, depth, open, close, true, true);
      } else if ((c === 34n)) {
        return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, depth, open, close, null, null);
      } else {
        return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, depth, open, close, true, null);
      }
    } else if ((c === 34n)) {
      return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, depth, open, close, true, null);
    } else if ((c === open)) {
      return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, al_wrap((depth + 1n)), open, close, null, null);
    } else if ((c === close)) {
      const nd = al_wrap((depth - 1n));
      if ((nd <= 0n)) {
        return null;
      } else {
        return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, nd, open, close, null, null);
      }
    } else {
      return xarBalancedWrapLoop(s, al_wrap((i + 1n)), last, depth, open, close, null, null);
    }
  }
}

/** True only when `s` is wrapped in one balanced `(open, close)` delimiter pair spanning `s[0]` to `s[n-1]`. */
export function xarBalancedWrapP(s: unknown, open: bigint, close: bigint): boolean {
  const n = al_len(s);
  return (
    (n >= 2n)
      ? (
        (al_at(s, 0n) === open)
          ? (
            (al_at(s, al_wrap((n - 1n))) === close)
              ? xarBalancedWrapLoop(s, 1n, al_wrap((n - 1n)), 1n, open, close, null, null)
              : null
          )
          : null
      )
      : null
  );
}

/** Split a quoted list into leading elements, improper-tail flag, and tail datum (stopping before `__xa_vec_lit`). */
// local
function xarQuoteSplitList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(acc), null, null];
  } else if ((pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit")))))) {
    return xarQuoteSplitList(tail(xs), cons(head(xs), acc));
  } else {
    return [reverse(acc), true, xs];
  }
}

/** Push `n` copies of `item` onto `ops` in O(n) tail-recursively. */
// local
function xarPushRepeat(n: bigint, item: unknown, ops: unknown): unknown {
  if ((n <= 0n)) {
    return ops;
  } else {
    return xarPushRepeat(al_wrap((n - 1n)), item, cons(item, ops));
  }
}

/** Push comma-separated `('val . e)` stream ops onto `tail-ops` from reversed elements `relems`. */
// local
function xarQuotePushSeq(relems: unknown, sep: string, tailOps: unknown, first: boolean): unknown {
  if ((relems === null)) {
    return tailOps;
  } else {
    const op1 = cons(sym("val"), head(relems));
    const ops1 = (al_truthy(first) ? cons(op1, tailOps) : cons(op1, cons(cons(sym("lit"), sep), tailOps)));
    return xarQuotePushSeq(tail(relems), sep, ops1, null);
  }
}

/** Push nested `dot-open e dot-sep ... tail dot-close...` stream ops onto `tail-ops` from reversed elements `relems`. */
// local
function xarQuotePushConsOps(relems: unknown, dopen: string, dsep: string, tailOps: unknown): unknown {
  if ((relems === null)) {
    return tailOps;
  } else {
    return xarQuotePushConsOps(tail(relems), dopen, dsep, cons(
      cons(sym("lit"), dopen),
      cons(cons(sym("val"), head(relems)), cons(cons(sym("lit"), dsep), tailOps))
    ));
  }
}

/**
 * Flat O(N) explicit-stack quote fragment streamer used beyond nesting depth 16 to avoid O(D^3) indentation blowup.
 * cfg = #(open close vopen vclose empty-list dot-mode dot-open dot-sep dot-close)
 */
// local
function xarQuoteStreamLoop(ops: unknown, atomFn: unknown, cfg: unknown, revFrags: XarStrList): string {
  if ((ops === null)) {
    return bytesConcat(reverse(revFrags));
  } else {
    const op = head(ops);
    const rem = tail(ops);
    const tag = head(op);
    const val = tail(op);
    if (al_eq(tag, sym("lit"))) {
      return xarQuoteStreamLoop(rem, atomFn, cfg, cons(val, revFrags));
    } else if (vecp(val)) {
      return xarQuoteStreamLoop(cons(cons(sym("lst"), cons(true, xarVecToList(val))), rem), atomFn, cfg, revFrags);
    } else if ((al_eq(tag, sym("val")) && pairp(val))) {
      const isVec = (symbolp(head(val)) && al_eq(head(val), sym("__xa_vec_lit")));
      return xarQuoteStreamLoop(cons(cons(sym("lst"), cons(isVec, (al_truthy(isVec) ? tail(val) : val))), rem), atomFn, cfg, revFrags);
    } else if (al_eq(tag, sym("val"))) {
      return xarQuoteStreamLoop(rem, atomFn, cfg, cons(atomFn(val), revFrags));
    } else {
      const isVec = head(val);
      const xs = tail(val);
      const [elems, imp, tail_2] = xarQuoteSplitList(xs, null);
      if (((!al_truthy(imp)) && (elems === null))) {
        const s = (al_truthy(isVec) ? (al_at(cfg, 2n) + al_at(cfg, 3n)) : al_at(cfg, 4n));
        return xarQuoteStreamLoop(rem, atomFn, cfg, cons(s, revFrags));
      } else if ((!al_truthy(imp))) {
        const opn = (al_truthy(isVec) ? al_at(cfg, 2n) : al_at(cfg, 0n));
        const cls = (al_truthy(isVec) ? al_at(cfg, 3n) : al_at(cfg, 1n));
        const ops1 = xarQuotePushSeq(reverse(elems), ", ", cons(cons(sym("lit"), cls), rem), true);
        return xarQuoteStreamLoop(cons(cons(sym("lit"), opn), ops1), atomFn, cfg, revFrags);
      } else if (al_eq(al_at(cfg, 5n), sym("erl-bar"))) {
        const ops0 = (al_truthy(isVec) ? cons(cons(sym("lit"), "}"), rem) : rem);
        const ops1 = cons(cons(sym("lit"), al_at(cfg, 8n)), ops0);
        const ops2 = cons(cons(sym("lit"), al_at(cfg, 7n)), cons(cons(sym("val"), tail_2), ops1));
        const ops3 = xarQuotePushSeq(reverse(elems), ", ", ops2, true);
        const ops4 = cons(cons(sym("lit"), al_at(cfg, 6n)), ops3);
        const ops5 = (al_truthy(isVec) ? cons(cons(sym("lit"), "{al_vec, "), ops4) : ops4);
        return xarQuoteStreamLoop(ops5, atomFn, cfg, revFrags);
      } else {
        const n = xarProperListLen(elems);
        const ops1 = xarPushRepeat(n, cons(sym("lit"), al_at(cfg, 8n)), rem);
        const ops2 = cons(cons(sym("val"), tail_2), ops1);
        const ops3 = xarQuotePushConsOps(reverse(elems), al_at(cfg, 6n), al_at(cfg, 7n), ops2);
        return xarQuoteStreamLoop(ops3, atomFn, cfg, revFrags);
      }
    }
  }
}

/** Fold reversed leading elements of a dotted quoted list onto `tail-s` according to `cfg`. */
// local
function xarQuoteFoldDot(cfg: unknown, isVec: boolean, racc: XarStrList, tailS: string): string {
  if (al_eq(al_at(cfg, 5n), sym("erl-bar"))) {
    const inner = (al_at(cfg, 6n) + stringJoin(reverse(racc), ", ") + al_at(cfg, 7n) + tailS + al_at(cfg, 8n));
    if (al_truthy(isVec)) {
      return ("{al_vec, " + inner + "}");
    } else {
      return inner;
    }
  } else {
    return xarWrapConsChain(al_at(cfg, 6n), al_at(cfg, 7n), al_at(cfg, 8n), reverse(racc), tailS);
  }
}

/** Explicit-stack iterative quote renderer: preserves exact `fmt-list-fn` formatting for depth < 16 and switches to O(N) streaming at depth >= 16. */
// local
function xarRenderQuoteLoop(mode: string, cur: unknown, stk: unknown, depth: bigint, atomFn: unknown, fmtListFn: unknown, cfg: unknown): string {
  if (al_eq(mode, sym("enter"))) {
    if ((depth >= 16n)) {
      return xarRenderQuoteLoop(sym("ret"), xarQuoteStreamLoop([cons(sym("val"), cur)], atomFn, cfg, null), stk, depth, atomFn, fmtListFn, cfg);
    } else if (vecp(cur)) {
      const elems = xarVecToList(cur);
      if ((elems === null)) {
        return xarRenderQuoteLoop(sym("ret"), fmtListFn(null, true), stk, depth, atomFn, fmtListFn, cfg);
      } else {
        return xarRenderQuoteLoop(sym("enter"), head(elems), cons([sym("qlist"), true, null, tail(elems), null, null], stk), al_wrap((depth + 1n)), atomFn, fmtListFn, cfg);
      }
    } else if (pairp(cur)) {
      const isVec = (symbolp(head(cur)) && al_eq(head(cur), sym("__xa_vec_lit")));
      const xs = (al_truthy(isVec) ? tail(cur) : cur);
      const [elems, imp, tail_2] = xarQuoteSplitList(xs, null);
      if (((!al_truthy(imp)) && (elems === null))) {
        return xarRenderQuoteLoop(sym("ret"), fmtListFn(null, isVec), stk, depth, atomFn, fmtListFn, cfg);
      } else if ((elems === null)) {
        return xarRenderQuoteLoop(sym("enter"), tail_2, stk, depth, atomFn, fmtListFn, cfg);
      } else {
        return xarRenderQuoteLoop(sym("enter"), head(elems), cons([sym("qlist"), isVec, imp, tail(elems), tail_2, null], stk), al_wrap((depth + 1n)), atomFn, fmtListFn, cfg);
      }
    } else {
      return xarRenderQuoteLoop(sym("ret"), atomFn(cur), stk, depth, atomFn, fmtListFn, cfg);
    }
  } else if ((stk === null)) {
    return cur;
  } else {
    const fr = head(stk);
    const rest = tail(stk);
    const tag = al_at(fr, 0n);
    if (al_eq(tag, sym("qtail"))) {
      return xarRenderQuoteLoop(sym("ret"), xarQuoteFoldDot(cfg, al_at(fr, 1n), al_at(fr, 2n), cur), rest, al_wrap((depth - 1n)), atomFn, fmtListFn, cfg);
    } else {
      const isVec = al_at(fr, 1n);
      const imp = al_at(fr, 2n);
      const rem = al_at(fr, 3n);
      const tail_2 = al_at(fr, 4n);
      const nacc = cons(cur, al_at(fr, 5n));
      if ((!(rem === null))) {
        return xarRenderQuoteLoop(sym("enter"), head(rem), cons([sym("qlist"), isVec, imp, tail(rem), tail_2, nacc], rest), depth, atomFn, fmtListFn, cfg);
      } else if (al_truthy(imp)) {
        return xarRenderQuoteLoop(sym("enter"), tail_2, cons([sym("qtail"), isVec, nacc], rest), depth, atomFn, fmtListFn, cfg);
      } else {
        return xarRenderQuoteLoop(sym("ret"), fmtListFn(reverse(nacc), isVec), rest, al_wrap((depth - 1n)), atomFn, fmtListFn, cfg);
      }
    }
  }
}

/** Entry point for O(N) stack-safe quoted-datum rendering across all target languages. */
export function xarRenderQuoteIter(q: unknown, atomFn: unknown, fmtListFn: unknown, cfg: unknown): string {
  return xarRenderQuoteLoop(sym("enter"), q, null, 0n, atomFn, fmtListFn, cfg);
}

/** Peel nested 1-element `#(...)` / `(__xa_vec_lit x)` wrappers iteratively in O(1) stack. */
export function xarPeelSingletonVec(expr: unknown, count: bigint): unknown {
  if ((vecp(expr) && (al_len(expr) === 1n))) {
    return xarPeelSingletonVec(al_vec_ref(expr, 0n), al_wrap((count + 1n)));
  } else if ((pairp(expr) &&
    symbolp(head(expr)) &&
    al_eq(head(expr), sym("__xa_vec_lit")) &&
    pairp(tail(expr)) &&
    (tail(tail(expr)) === null))) {
    return xarPeelSingletonVec(head(tail(expr)), al_wrap((count + 1n)));
  } else {
    return [count, expr];
  }
}

/** Wrap `inner` with `count` nested copies of `open` and `close` in one O(N) `bytes-concat`. */
export function xarRepeatWrap(open: string, close: string, count: bigint, inner: string): string {
  const sfxs = xarPushRepeat(count, close, null);
  const parts = xarPushRepeat(count, open, cons(inner, sfxs));
  return bytesConcat(parts);
}

/** Peel a right-nested unshadowed `(cons h1 (cons h2 ... tail))` chain iteratively in O(1) stack. */
export function xarPeelConsChain(expr: unknown, env: unknown, headsRev: unknown, count: bigint): unknown {
  if ((pairp(expr) &&
    symbolp(head(expr)) &&
    al_equal(al_str(head(expr)), "cons") &&
    ((xarEnvRmap(env).get("cons") ?? null) === null) &&
    (xarProperListLen(tail(expr)) === 2n))) {
    return xarPeelConsChain(head(tail(tail(expr))), env, cons(head(tail(expr)), headsRev), al_wrap((count + 1n)));
  } else {
    return [count, reverse(headsRev), expr];
  }
}

/** Assemble `open h1 sep open h2 sep ... tail-s close...` in O(N) with a single `bytes-concat`. */
// local
function xarWrapConsLoop(open: string, sep: string, close: string, hs: XarStrList, revPfxs: XarStrList, sfxs: XarStrList, tailS: string): string {
  if ((hs === null)) {
    return bytesConcat(xarChainRevAppend(revPfxs, cons(tailS, sfxs)));
  } else {
    return xarWrapConsLoop(open, sep, close, tail(hs), cons(sep, cons(head(hs), cons(open, revPfxs))), cons(close, sfxs), tailS);
  }
}

/** Render a peeled right-nested `cons` chain as one O(N) `bytes-concat`. */
export function xarWrapConsChain(open: string, sep: string, close: string, heads: XarStrList, tailS: string): string {
  return xarWrapConsLoop(open, sep, close, heads, null, null, tailS);
}

/** Check whether an unshadowed `and`/`or` expression nests the same head `limit` or more levels deep. */
// local
function xarAndorDeepLoop(hn: string, xs: unknown, limit: bigint): boolean {
  if ((limit <= 0n)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const lastE = xarListLast(xs);
    const firstE = head(xs);
    if ((pairp(lastE) &&
      symbolp(head(lastE)) &&
      al_equal(al_str(head(lastE)), hn) &&
      pairp(tail(lastE)))) {
      return xarAndorDeepLoop(hn, tail(lastE), al_wrap((limit - 1n)));
    } else if ((pairp(firstE) &&
      symbolp(head(firstE)) &&
      al_equal(al_str(head(firstE)), hn) &&
      pairp(tail(firstE)))) {
      return xarAndorDeepLoop(hn, tail(firstE), al_wrap((limit - 1n)));
    } else {
      return null;
    }
  }
}

/** Iteratively flatten associative nested `(hn ...)` operands via an explicit worklist in O(N) time and O(1) stack. */
// local
function xarFlattenAndorWl(hn: string, wl: unknown, acc: unknown): unknown {
  if ((wl === null)) {
    return reverse(acc);
  } else {
    const cur = head(wl);
    const rem = tail(wl);
    if ((pairp(cur) &&
      symbolp(head(cur)) &&
      al_equal(al_str(head(cur)), hn) &&
      pairp(tail(cur)) &&
      al_truthy(xarProperListP(tail(cur))))) {
      return xarFlattenAndorWl(hn, xarAppendFast(tail(cur), rem), acc);
    } else {
      return xarFlattenAndorWl(hn, rem, cons(cur, acc));
    }
  }
}

/** Flatten deeply nested unshadowed `(and ...)` / `(or ...)` trees (depth >= 8) to prevent O(D^3) indentation DoS. */
export function xarFlattenAndorArgs(hn: string, args: unknown, env: unknown): unknown {
  if ((((xarEnvRmap(env).get(hn) ?? null) === null) && al_truthy(xarAndorDeepLoop(hn, args, 8n)))) {
    return xarFlattenAndorWl(hn, args, null);
  } else {
    return args;
  }
}

