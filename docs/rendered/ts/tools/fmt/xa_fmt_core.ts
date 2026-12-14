// [Alien pure view (ts) | 146 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Rebuild CST item replacing its node while preserving lead-triv & eol-cmt (single-eval). */
// macro
export function xafItemWithNode(it: unknown, nd: unknown): unknown {
  return [sym("let"), [[sym("it#"), it]], [sym("xaf-mk-item"), [sym("xaf-item-triv"), sym("it#")], nd, [sym("xaf-item-eol"), sym("it#")]]];
}

/** Return (values t (xaf-mk-list-node items trail)) if chg, else (values nil orig). */
// macro
export function xafRetListIf(chg: unknown, items: unknown, trail: unknown, orig: unknown): unknown {
  return [sym("if"), chg, [sym("values"), [sym("not"), null], [sym("xaf-mk-list-node"), items, trail]], [sym("values"), null, orig]];
}

/** Eager self-test runner (runs every form without short-circuiting) + unchanged helper. */
// macro
export function xafAllPass(...forms: readonly unknown[]): unknown {
  if ((forms === null)) {
    return [sym("not"), null];
  } else if ((tail(forms) === null)) {
    return head(forms);
  } else {
    return [sym("let"), [[sym("ok#"), head(forms)], [sym("rest#"), [sym("xaf-all-pass"), ...tail(forms)]]], [sym("and"), sym("ok#"), sym("rest#")]];
  }
}

/** Self-test helper asserting that formatting leaves a source snippet byte-identical. */
// macro
export function xafStUnchanged(name: unknown, src: unknown, flags: unknown): unknown {
  return [sym("let"), [[sym("s#"), src]], [sym("xaf-st-case"), name, sym("s#"), sym("s#"), flags]];
}

/** Shared type aliases for common formatter containers and pure higher-order callbacks. */
export type XafStrList = readonly string[];

export type XafStrSet = ReadonlyMap<string, boolean>;

export type XafStrMap = ReadonlyMap<string, string>;

export type XafParseRes = [boolean, unknown];

export type XafPred<A> = ((a0: A) => boolean);

export type XafCmp<A> = ((a0: A, a1: A) => boolean);

/** Classify ASCII whitespace bytes (space, tab, LF, CR) for tokenization. */
export function xafWsP(cc: bigint): boolean {
  return (
    al_bool((cc === 32n)) ||
    (al_bool((cc === 9n)) || (al_bool((cc === 10n)) || al_bool((cc === 13n))))
  );
}

/** Identify delimiter bytes that terminate plain atoms in the Alien reader grammar. */
export function xafDelimP(cc: bigint): boolean {
  return al_or(
    xafWsP(cc),
    () => (
      al_bool((cc === 40n)) ||
      (
        al_bool((cc === 41n)) ||
        (
          al_bool((cc === 59n)) ||
          (
            al_bool((cc === 34n)) ||
            (al_bool((cc === 39n)) || (al_bool((cc === 44n)) || al_bool((cc === 96n))))
          )
        )
      )
    )
  );
}

/** Tail-recursive accumulator measuring list length without stack growth. */
export function xafListLenLoop<A>(xs: readonly A[], n: bigint): bigint {
  if ((xs === null)) {
    return n;
  } else {
    return xafListLenLoop(tail(xs), al_wrap((n + 1n)));
  }
}

/** Compute proper list length for AST/CST arity and bounds checks. */
export function xafListLen<A>(xs: readonly A[]): bigint {
  return xafListLenLoop(xs, 0n);
}

/** Prepend reversed elements onto a tail list in linear time. */
export function xafRevAppend<A>(rxs: readonly A[], tail_2: readonly A[]): readonly A[] {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xafRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Non-destructively concatenate two lists for trivia and AST item splicing. */
export function xafAppend<A>(xs: readonly A[], ys: readonly A[]): readonly A[] {
  return xafRevAppend(reverse(xs), ys);
}

/** Check whether a pure predicate holds for at least one element of a list. */
export function xafAnyP<A>(xs: readonly A[], pred: XafPred<A>): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return true;
  } else {
    return xafAnyP(tail(xs), pred);
  }
}

/** Check whether a pure predicate holds for every element of a list. */
export function xafAllP<A>(xs: readonly A[], pred: XafPred<A>): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(pred(head(xs)))) {
    return xafAllP(tail(xs), pred);
  } else {
    return null;
  }
}

/** Build an indentation string using 16-, 4-, and 1-space chunks to cut allocations. */
export function xafSpacesLoop(n: bigint, acc: XafStrList): string {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else if ((n >= 16n)) {
    return xafSpacesLoop(al_wrap((n - 16n)), cons("                ", acc));
  } else if ((n >= 4n)) {
    return xafSpacesLoop(al_wrap((n - 4n)), cons("    ", acc));
  } else {
    return xafSpacesLoop(al_wrap((n - 1n)), cons(" ", acc));
  }
}

/** Produce an indentation prefix of ASCII spaces for emitted lines. */
export function xafSpaces(n: bigint): string {
  if ((n <= 0n)) {
    return "";
  } else {
    return xafSpacesLoop(n, null);
  }
}

/** Scan backward from a byte offset to the preceding newline to find its column. */
export function xafLineColLoop(src: string, pos: bigint, i: bigint): bigint {
  if ((i < 0n)) {
    return pos;
  } else if ((al_at(src, i) === 10n)) {
    return al_wrap((pos - al_wrap((i + 1n))));
  } else {
    return xafLineColLoop(src, pos, al_wrap((i - 1n)));
  }
}

/** Compute the 0-based source column of a token for span-preserving reindentation. */
export function xafLineCol(src: string, pos: bigint): bigint {
  return xafLineColLoop(src, pos, al_wrap((pos - 1n)));
}

/** Check whether a rendered fragment spans multiple lines to decide inline vs. block layout. */
export function xafHasNl(s: string): boolean {
  return al_bool((bytesFindByte(s, 0n, 10n) >= 0n));
}

/** Strip trailing horizontal whitespace and CR bytes from the end of a comment slice. */
export function xafTrimRightLoop(s: string, i: bigint): string {
  if ((i <= 0n)) {
    return "";
  } else {
    const c = al_at(s, al_wrap((i - 1n)));
    if (((c === 32n) || (c === 9n) || (c === 13n))) {
      return xafTrimRightLoop(s, al_wrap((i - 1n)));
    } else {
      return al_sub(s, 0n, i);
    }
  }
}

/** Normalize captured comment text by removing trailing spaces, tabs, and CR. */
export function xafTrimRight(s: string): string {
  return xafTrimRightLoop(s, al_len(s));
}

/** Locate the first newline byte in a string, or -1 if single-line. */
export function xafFirstNlPos(s: string): bigint {
  return bytesFindByte(s, 0n, 10n);
}

/**
 * Scanner state shared by every raw-text scanner below; it mirrors the builtin reader's tokenizer (parse-lisp) exactly.
 * Mode: nil = at a token start (after whitespace, a delimiter or a closed literal), 1 = inside a plain atom (a `|` there is an
 * ordinary byte), 34 = inside "string", 124 = inside |symbol|. Inside a literal a backslash escapes the next byte and only the
 * matching unescaped terminator closes it (`;` `(` `"` ... are ordinary bytes there). `esc` = previous byte was an escaping
 * backslash.
 * Check whether the raw-text scanner is currently inside a string or |symbol| literal.
 */
export function xafLitP(m: unknown): unknown {
  return (al_truthy(m) ? (al_bool((m === 34n)) || al_bool((m === 124n))) : null);
}

/** Advance the raw-text scanner mode on one non-literal, non-comment byte. */
export function xafStepMode(c: unknown): unknown {
  if ((c === 34n)) {
    return 34n;
  } else if ((c === 124n)) {
    return 124n;
  } else if (al_truthy(xafDelimP(c))) {
    return null;
  } else {
    return 1n;
  }
}

/**
 * True when s[i] starts the two-byte `,@` reader token before `end`. Like parse-lisp, the scanners consume it whole and
 * stay at a token start, so `,@|a b|` opens a |symbol| literal (a lone `@` would instead begin a plain atom).
 */
export function xafSpliceAtP(s: string, i: bigint, end: bigint): boolean {
  return (
    al_bool((al_at(s, i) === 44n)) &&
    (al_bool((al_wrap((i + 1n)) < end)) && al_bool((al_at(s, al_wrap((i + 1n))) === 64n)))
  );
}

/** True when a `|` at offset `lit` in `s[i..end)` starts a `|symbol|` literal rather than sitting mid-atom. */
// local
function xafBarOpensLitP(s: string, i: bigint, lit: bigint, m: unknown): boolean {
  if ((lit === i)) {
    return al_bool((!(al_eq(m, 1n))));
  } else {
    return al_or(
      xafDelimP(al_at(s, al_wrap((lit - 1n)))),
      () => (
        al_bool((al_wrap((lit - 2n)) >= i)) &&
        (
          al_bool((al_at(s, al_wrap((lit - 2n))) === 44n)) &&
          al_bool((al_at(s, al_wrap((lit - 1n))) === 64n))
        )
      )
    );
  }
}

/** SIMD-accelerated mode after consuming s[i,end). A `;` outside a literal skips to `\n`; mode 1 never survives `end`. */
export function xafScanMode(s: unknown, i: unknown, end: unknown, m: unknown, esc: unknown): unknown {
  if ((i >= end)) {
    if (al_eq(m, 1n)) {
      return null;
    } else {
      return m;
    }
  } else if (al_truthy(xafLitP(m))) {
    const start = (al_truthy(esc) ? al_wrap((i + 1n)) : i);
    if ((start >= end)) {
      return m;
    } else {
      const [ok, nxt, _ls] = xafSkipLitLoopQ(s, start, end, m, -1n, -1n);
      if (al_truthy(ok)) {
        return xafScanMode(s, nxt, end, null, null);
      } else {
        return m;
      }
    }
  } else {
    const q = bytesFindByteIn(s, i, end, 34n);
    const b = bytesFindByteIn(s, i, end, 124n);
    if (((q < 0n) && (b < 0n))) {
      return null;
    } else {
      const lit = ((q < 0n) ? b : ((b < 0n) ? q : ((q < b) ? q : b)));
      const sc = bytesFindByteIn(s, i, lit, 59n);
      if ((sc >= 0n)) {
        const nl = bytesFindByteIn(s, sc, end, 10n);
        if ((nl < 0n)) {
          return null;
        } else {
          return xafScanMode(s, al_wrap((nl + 1n)), end, null, null);
        }
      } else if ((lit === q)) {
        const [ok, nxt, _ls] = xafSkipLitLoopQ(s, al_wrap((lit + 1n)), end, 34n, -1n, -1n);
        if (al_truthy(ok)) {
          return xafScanMode(s, nxt, end, null, null);
        } else {
          return 34n;
        }
      } else if (al_truthy(xafBarOpensLitP(s, i, lit, m))) {
        const [ok, nxt, _ls] = xafSkipLitLoopQ(s, al_wrap((lit + 1n)), end, 124n, -1n, -1n);
        if (al_truthy(ok)) {
          return xafScanMode(s, nxt, end, null, null);
        } else {
          return 124n;
        }
      } else {
        return xafScanMode(s, al_wrap((lit + 1n)), end, 1n, null);
      }
    }
  }
}

/** Does s[i,n) (one line, starting in mode m) contain a `;` comment outside any literal? */
export function xafLineHasCmtLoop(s: unknown, i: unknown, n: unknown, m: unknown, esc: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if (al_truthy(xafLitP(m))) {
      if (al_truthy(esc)) {
        return xafLineHasCmtLoop(s, al_wrap((i + 1n)), n, m, null);
      } else if ((c === 92n)) {
        return xafLineHasCmtLoop(s, al_wrap((i + 1n)), n, m, true);
      } else if ((c === m)) {
        return xafLineHasCmtLoop(s, al_wrap((i + 1n)), n, null, null);
      } else {
        return xafLineHasCmtLoop(s, al_wrap((i + 1n)), n, m, null);
      }
    } else if ((c === 59n)) {
      return true;
    } else if (al_truthy(xafSpliceAtP(s, i, n))) {
      return xafLineHasCmtLoop(s, al_wrap((i + 2n)), n, null, null);
    } else if ((al_eq(m, 1n) && (c === 124n))) {
      return xafLineHasCmtLoop(s, al_wrap((i + 1n)), n, 1n, null);
    } else {
      return xafLineHasCmtLoop(s, al_wrap((i + 1n)), n, xafStepMode(c), null);
    }
  }
}

/**
 * Detect a live `;` comment on a rendered block's final line so closing parens break safely.
 * Checks the final line for `;` first so deeply nested forms with earlier `;` bytes stay O(1).
 */
export function xafHasTrailingLineCmt(s: unknown): unknown {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    const ls = xafFindLastNl(s, al_wrap((n - 1n)));
    const st = al_wrap((ls + 1n));
    if (((st >= n) || (bytesFindByte(s, st, 59n) < 0n))) {
      return null;
    } else {
      const m0 = xafScanMode(s, 0n, st, null, null);
      return xafLineHasCmtLoop(s, st, n, m0, null);
    }
  }
}

/** Scan backward for the final newline byte to isolate a string's last line. */
export function xafFindLastNl(s: string, i: bigint): bigint {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 10n)) {
    return i;
  } else {
    return xafFindLastNl(s, al_wrap((i - 1n)));
  }
}

/** Construct a CST item pairing a node with its leading trivia and end-of-line comment. */
// macro
export function xafMkItem(triv: unknown, node: unknown, eol: unknown): unknown {
  return [sym("vec"), [sym("quote"), sym("item")], triv, node, eol];
}

/** Access the leading comments and blank-line markers attached to a CST item. */
// macro
export function xafItemTriv(it: unknown): unknown {
  return [sym("at"), it, 1n];
}

/** Access the underlying CST node wrapped by an item. */
// macro
export function xafItemNode(it: unknown): unknown {
  return [sym("at"), it, 2n];
}

/** Access the trailing same-line comment string attached to a CST item. */
// macro
export function xafItemEol(it: unknown): unknown {
  return [sym("at"), it, 3n];
}

/** Read the structural tag ('atom, 'quote, 'list, 'vec, or 'dot) of a CST node. */
// macro
export function xafNodeKind(nd: unknown): unknown {
  return [sym("at"), nd, 0n];
}

/** Read a CST node's original source start offset (-1 for rewritten synthetic nodes). */
export function xafNodeStart(nd: readonly unknown[]): bigint {
  if (al_eq(al_at(nd, 0n), sym("dot"))) {
    return al_at(nd, 4n);
  } else {
    return al_at(nd, 3n);
  }
}

/** Read a CST node's original source end offset for verbatim span emission. */
export function xafNodeEnd(nd: readonly unknown[]): bigint {
  if (al_eq(al_at(nd, 0n), sym("dot"))) {
    return al_at(nd, 5n);
  } else {
    return al_at(nd, 4n);
  }
}

/** Read a CST node's original starting column to compute reindentation deltas. */
export function xafNodeCol(nd: readonly unknown[]): bigint {
  if (al_eq(al_at(nd, 0n), sym("dot"))) {
    return al_at(nd, 6n);
  } else {
    return al_at(nd, 5n);
  }
}

/** Distinguish symbol atoms (including |...| escapes) from strings and numeric literals. */
// macro
export function xafIsSymNode(nd: unknown): unknown {
  return [sym("let"), [[sym("nd#"), nd]], [sym("and"), [sym("eq"), [sym("at"), sym("nd#"), 0n], [sym("quote"), sym("atom")]], [sym("at"), sym("nd#"), 6n]]];
}

/**
 * Exactly parse-lisp's number grammar (xa-std-is-int-str / xa-std-fl-lit-p): an integer is -?DIGITS; an f64 literal is
 * [+-]?DIGITS(.DIGITS)?([eE][+-]?DIGITS)? with a fraction or an exponent and nothing left over. Everything else (`+5`, `1.`,
 * `.5`, `1e`, `1abc`, `0x1f`, `-`) is a symbol.
 * Scan past a contiguous ASCII digit run for reader-exact number classification.
 */
export function xafDigitsEnd(s: string, i: bigint, n: bigint): bigint {
  if ((i >= n)) {
    return i;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xafDigitsEnd(s, al_wrap((i + 1n)), n);
    } else {
      return i;
    }
  }
}

/** Validate and advance past an optional float exponent (`e`/`E` with sign and digits). */
export function xafExpEnd(s: string, i: bigint, n: bigint): bigint {
  if (((i < n) &&
    al_truthy((() => {
      const c = al_at(s, i);
      return (al_bool((c === 101n)) || al_bool((c === 69n)));
    })()))) {
    const j = (
      ((al_wrap((i + 1n)) < n) &&
        al_truthy((() => {
          const c1 = al_at(s, al_wrap((i + 1n)));
          return (al_bool((c1 === 45n)) || al_bool((c1 === 43n)));
        })()))
        ? al_wrap((i + 2n))
        : al_wrap((i + 1n))
    );
    const k = xafDigitsEnd(s, j, n);
    if ((k === j)) {
      return -1n;
    } else {
      return k;
    }
  } else {
    return i;
  }
}

/** Classify whether an unquoted atom token parses as an integer or f64 literal in parse-lisp. */
export function xafAtomIsNumP(raw: string): boolean {
  const n = al_len(raw);
  if ((n === 0n)) {
    return null;
  } else {
    const c0 = al_at(raw, 0n);
    if (((c0 > 57n) || (!((c0 >= 48n) || (c0 === 45n) || (c0 === 43n))))) {
      return null;
    } else {
      const i1 = (((c0 === 45n) || (c0 === 43n)) ? 1n : 0n);
      const e1 = xafDigitsEnd(raw, i1, n);
      if ((e1 === i1)) {
        return null;
      } else {
        const dot = (al_bool((e1 < n)) && al_bool((al_at(raw, e1) === 46n)));
        const e2 = (al_truthy(dot) ? xafDigitsEnd(raw, al_wrap((e1 + 1n)), n) : e1);
        if ((al_truthy(dot) && (e2 === al_wrap((e1 + 1n))))) {
          return null;
        } else if (((!al_truthy(dot)) && (e1 === n))) {
          return al_bool((!(c0 === 43n)));
        } else {
          const e3 = xafExpEnd(raw, e2, n);
          return ((e3 === n) ? (al_truthy(dot) ? dot : al_bool((e3 > e2))) : null);
        }
      }
    }
  }
}

/** Name of a |...| symbol token: the bytes between the bars with `\n` `\t` `\r` unescaped and any other `\x` read as x. */
export function xafBarNameLoop(raw: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= al_wrap((n - 1n)))) {
    return bytesConcat(reverse(acc));
  } else if ((al_at(raw, i) === 92n)) {
    const e = al_at(raw, al_wrap((i + 1n)));
    return xafBarNameLoop(raw, al_wrap((i + 2n)), n, cons(
      ((e === 110n) ? "\n" : ((e === 116n) ? "\t" : ((e === 114n) ? "\r" : al_sub(raw, al_wrap((i + 1n)), al_wrap((i + 2n)))))),
      acc
    ));
  } else {
    return xafBarNameLoop(raw, al_wrap((i + 1n)), n, cons(al_sub(raw, i, al_wrap((i + 1n))), acc));
  }
}

/**
 * Matching key of a symbol token. A plain atom is its lower-cased text; |name| is the SAME symbol as the plain atom `name`
 * (so it keys like it, including |t| / |T| -> "t"), except that names the reader would not read back as a symbol (nil,
 * numbers, `.`, `"`-leading names, the empty name) or names already starting with "|" get a "|" prefix so the map is
 * bijective and no plain atom, string literal, or distinct bar symbol can ever alias another.
 */
export function xafBarLow(raw: unknown): unknown {
  const name = xafBarNameLoop(raw, 1n, al_len(raw), null);
  const low = stringDowncase(name);
  if ((al_equal(low, "nil") ||
    al_equal(name, ".") ||
    (al_len(name) === 0n) ||
    (al_at(low, 0n) === 124n) ||
    (al_at(low, 0n) === 34n) ||
    al_truthy(xafAtomIsNumP(name)))) {
    return ("|" + low);
  } else {
    return low;
  }
}

/** Return the canonical lowercased matching key of a symbol node, or nil for non-symbols. */
// macro
export function xafSymLow(nd: unknown): unknown {
  return [sym("let"), [[sym("nd#"), nd]], [sym("if"), [sym("and"), [sym("eq"), [sym("at"), sym("nd#"), 0n], [sym("quote"), sym("atom")]], [sym("at"), sym("nd#"), 6n]], [sym("at"), sym("nd#"), 2n], null]];
}

/** Extract the lowercased head symbol name of a non-empty list node for form dispatch. */
export function xafListHeadLow(nd: readonly unknown[]): unknown {
  if (al_eq(al_at(nd, 0n), sym("list"))) {
    const hd = al_list_head_or(al_at(nd, 1n), null);
    if ((hd === null)) {
      return null;
    } else {
      return xafSymLow(xafItemNode(hd));
    }
  } else {
    return null;
  }
}

/** Advance line-start offset `ls` to the byte immediately after the last `\n` in `[i, end)` using SIMD byte search. */
// local
function xafLastNlIn(src: string, i: bigint, end: bigint, ls: bigint): bigint {
  const nl = bytesFindByteIn(src, i, end, 10n);
  if ((nl < 0n)) {
    return ls;
  } else {
    return xafLastNlIn(src, al_wrap((nl + 1n)), end, al_wrap((nl + 1n)));
  }
}

/**
 * Scan an escaped string or |symbol| using SIMD delimiter/escape search, caching the closing delimiter `q0` across
 * non-delimiter escapes so escape-heavy literals stay O(n) instead of O(n^2).
 */
// local
function xafSkipLitLoopQ(src: string, i: bigint, n: bigint, term: bigint, ls: bigint, q0: bigint): unknown {
  if ((i >= n)) {
    return [null, ((term === 34n) ? "Unterminated string literal" : "Unterminated |symbol|"), ls];
  } else {
    const q = ((q0 < i) ? bytesFindByteIn(src, i, n, term) : q0);
    if ((q < 0n)) {
      return [null, ((term === 34n) ? "Unterminated string literal" : "Unterminated |symbol|"), ls];
    } else {
      const bs = bytesFindByteIn(src, i, q, 92n);
      if ((bs < 0n)) {
        return [true, al_wrap((q + 1n)), ((ls < 0n) ? ls : xafLastNlIn(src, i, q, ls))];
      } else {
        const after = al_wrap((bs + 2n));
        if ((after >= n)) {
          return [null, ((term === 34n) ? "Unterminated string literal" : "Unterminated |symbol|"), ls];
        } else {
          return xafSkipLitLoopQ(src, after, n, term, ((ls < 0n) ? ls : xafLastNlIn(src, i, after, ls)), q);
        }
      }
    }
  }
}

/** Scan an escaped string or |symbol| using SIMD delimiter/escape search, carrying the last line start (skip when `ls < 0`). */
export function xafSkipLitLoop(src: string, i: bigint, n: bigint, term: bigint, ls: bigint): unknown {
  return xafSkipLitLoopQ(src, i, n, term, ls, -1n);
}

/** Return `s` lowercased via the runtime SWAR zero-alloc fast path (returns `s` directly when already lowercase). */
// macro
export function xafFastDowncase(s: unknown): unknown {
  return [sym("string-downcase"), s];
}

/** Advance past contiguous horizontal ASCII whitespace (` `, `\t`, `\r`) in a tight loop. */
// local
function xafSkipHorizWs(src: string, i: bigint, n: bigint): bigint {
  if ((i >= n)) {
    return n;
  } else {
    const c = al_at(src, i);
    if (((c === 32n) || (c === 9n) || (c === 13n))) {
      return xafSkipHorizWs(src, al_wrap((i + 1n)), n);
    } else {
      return i;
    }
  }
}

/** Consume horizontal whitespace and an optional trailing `;` comment on the same line. */
export function xafScanEolCmt(src: string, i: bigint, n: bigint): unknown {
  const p = xafSkipHorizWs(src, i, n);
  if (((p < n) && (al_at(src, p) === 59n))) {
    const nl = bytesFindByte(src, p, 10n);
    const end = ((nl < 0n) ? n : nl);
    const txt = xafTrimRight(al_sub(src, p, end));
    return [txt, end];
  } else {
    return ["", p];
  }
}

/**
 * Advance past leading trivia, also tracking current line-start offset ls in O(1) via SIMD newline checks.
 * Collect leading comments and blank-line separators preceding the next token.
 */
export function xafScanTriviaLoop(src: string, i: bigint, n: bigint, nls: bigint, ls: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return [((acc === null) ? null : reverse(acc)), i, ls];
  } else {
    const c = al_at(src, i);
    if (((c === 32n) || (c === 9n) || (c === 13n))) {
      return xafScanTriviaLoop(src, xafSkipHorizWs(src, al_wrap((i + 1n)), n), n, nls, ls, acc);
    } else if ((c === 10n)) {
      const i1 = al_wrap((i + 1n));
      const next = bytesSkipWs(src, i1);
      const nl2 = bytesFindByteIn(src, i1, next, 10n);
      if ((nl2 < 0n)) {
        if (((nls === 0n) && (acc === null) && (next < n) && (!(al_at(src, next) === 59n)))) {
          return [null, next, i1];
        } else {
          const blank = al_bool((nls > 0n));
          return xafScanTriviaLoop(src, next, n, (al_truthy(blank) ? 2n : 1n), i1, ((al_truthy(blank) && (nls < 2n)) ? cons(cons(sym("blank"), 1n), acc) : acc));
        }
      } else {
        const ls2 = xafLastNlIn(src, al_wrap((nl2 + 1n)), next, al_wrap((nl2 + 1n)));
        return xafScanTriviaLoop(src, next, n, 2n, ls2, ((nls < 2n) ? cons(cons(sym("blank"), 1n), acc) : acc));
      }
    } else if ((c === 59n)) {
      const nl = bytesFindByte(src, i, 10n);
      const end = ((nl < 0n) ? n : nl);
      const txt = xafTrimRight(al_sub(src, i, end));
      const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
      const ls2 = ((nl < 0n) ? ls : al_wrap((nl + 1n)));
      return xafScanTriviaLoop(src, nxt, n, 1n, ls2, cons(cons(sym("cmt"), txt), acc));
    } else {
      return [((acc === null) ? null : reverse(acc)), i, ls];
    }
  }
}

/** Wrap pending quote prefixes inside-out, scanning for trailing comments only on the complete item. */
// local
function xafAttachNode(src: string, node: readonly unknown[], endPos: bigint, quotes: readonly (readonly unknown[])[], triv: readonly [unknown, unknown][]): unknown {
  if ((quotes === null)) {
    const [eol, nxt] = xafScanEolCmt(src, endPos, al_len(src));
    return [nxt, xafMkItem(triv, node, eol)];
  } else {
    const q = head(quotes);
    const inner = xafMkItem(triv, node, "");
    const wrapped = [sym("quote"), al_at(q, 0n), inner, al_at(q, 1n), endPos, al_at(q, 2n)];
    return xafAttachNode(src, wrapped, endPos, tail(quotes), al_at(q, 3n));
  }
}

/**
 * Dotted pairs follow parse-lisp exactly: a bare unquoted `.` token is a normal item until its list closes; it is the
 * dotted-pair marker only when it is the PENULTIMATE item and at least one item precedes it (so `(. a)`, `(a . b c)` and
 * `#(. 1)` keep `.` as an ordinary symbol, while `(a . b)` is dotted and `#(a . b)` is rejected). A quoted dot (`'.`) or
 * the symbol |.| is never a marker (those are quote / bar nodes, not the bare atom ".").
 * Recognize a bare unquoted `.` atom that may serve as a dotted-pair separator on list close.
 */
export function xafBareDotItemP(it: unknown): unknown {
  const nd = xafItemNode(it);
  return (al_eq(al_at(nd, 0n), sym("atom")) && al_equal(al_at(nd, 1n), "."));
}

/** Check whether a reversed list's penultimate item is a bare `.` with at least one head element. */
export function xafDotPenultP(ritems: unknown): unknown {
  return (
    pairp(ritems)
      ? (
        pairp(tail(ritems))
          ? (pairp(tail(tail(ritems))) ? xafBareDotItemP(head(tail(ritems))) : null)
          : null
      )
      : null
  );
}

/** Fold any leading/EOL comments on the `.` separator into the dotted tail item so none are lost. */
export function xafMergeDotTail(dotIt: unknown, tailIt: unknown): unknown {
  const eol = xafItemEol(dotIt);
  const extra = ((al_len(eol) > 0n) ? [cons(sym("cmt"), eol)] : null);
  return xafMkItem(xafAppend(xafItemTriv(dotIt), xafAppend(extra, xafItemTriv(tailIt))), xafItemNode(tailIt), xafItemEol(tailIt));
}

/** Constant 94-entry printable ASCII 1-byte string table (bytes 33..126) stored in read-only data so 1-char atoms avoid `sub` and allocation. */
// local
function xafAscii33(): readonly unknown[] {
  return [
    "!",
    "\"",
    "#",
    "$",
    "%",
    "&",
    "'",
    "(",
    ")",
    "*",
    "+",
    ",",
    "-",
    ".",
    "/",
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    ":",
    ";",
    "<",
    "=",
    ">",
    "?",
    "@",
    "A",
    "B",
    "C",
    "D",
    "E",
    "F",
    "G",
    "H",
    "I",
    "J",
    "K",
    "L",
    "M",
    "N",
    "O",
    "P",
    "Q",
    "R",
    "S",
    "T",
    "U",
    "V",
    "W",
    "X",
    "Y",
    "Z",
    "[",
    "\\",
    "]",
    "^",
    "_",
    "`",
    "a",
    "b",
    "c",
    "d",
    "e",
    "f",
    "g",
    "h",
    "i",
    "j",
    "k",
    "l",
    "m",
    "n",
    "o",
    "p",
    "q",
    "r",
    "s",
    "t",
    "u",
    "v",
    "w",
    "x",
    "y",
    "z",
    "{",
    "|",
    "}",
    "~"
  ];
}

/** Finish one streaming item at top level; otherwise tail-call the specialized reader. */
// macro
export function xafParseNext(single: unknown, loop: unknown, src: unknown, pos: unknown, n: unknown, ls: unknown, frames: unknown, item: unknown, ritems: unknown): unknown {
  const resume = [loop, src, pos, n, ls, frames, null, [sym("cons"), item, ritems]];
  if (al_truthy(single)) {
    return [sym("if"), [sym("null"), frames], [sym("values"), [sym("quote"), sym("ok")], item, pos, ls], resume];
  } else {
    return resume;
  }
}

/** Preserve the two reader result protocols without branching on mode at runtime. */
// macro
export function xafParseError(single: unknown, msg: unknown, pos: unknown, ls: unknown): unknown {
  if (al_truthy(single)) {
    return [sym("values"), [sym("quote"), sym("err")], msg, pos, ls];
  } else {
    return [sym("values"), null, msg, null];
  }
}

/** Generate the shared EOL fast path, with the appropriate top-level continuation. */
// macro
export function xafDefineParseAdd(single: unknown, name: unknown, loop: unknown): unknown {
  return [sym("def-"), name, [[sym("src"), sym("str")], [sym("end-pos"), sym("i64")], [sym("n"), sym("i64")], [sym("ls"), sym("i64")], [sym("frames"), [sym("list"), sym("vec")]], [sym("quotes"), [sym("list"), sym("vec")]], [sym("triv"), [sym("list"), sym("pair")]], [sym("ritems"), [sym("list"), sym("vec")]], [sym("node"), sym("vec")]], [sym("cond"), [[sym("not"), [sym("null"), sym("quotes")]], [sym("bind"), [sym("next"), sym("item")], [sym("xaf-attach-node"), sym("src"), sym("node"), sym("end-pos"), sym("quotes"), sym("triv")], [sym("xaf-parse-next"), single, loop, sym("src"), sym("next"), sym("n"), sym("ls"), sym("frames"), sym("item"), sym("ritems")]]], [[sym("fx>="), sym("end-pos"), sym("n")], [sym("xaf-parse-next"), single, loop, sym("src"), sym("n"), sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], [true, [sym("let"), [[sym("c1"), [sym("byte"), sym("src"), sym("end-pos")]]], [sym("cond"), [[sym("or"), [sym("fx="), sym("c1"), 41n], [sym("fx="), sym("c1"), 10n]], [sym("xaf-parse-next"), single, loop, sym("src"), sym("end-pos"), sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], [[sym("and"), [sym("fx="), sym("c1"), 32n], [sym("fx<"), [sym("fx+"), sym("end-pos"), 1n], sym("n")], [sym("let"), [[sym("c2"), [sym("byte"), sym("src"), [sym("fx+"), sym("end-pos"), 1n]]]], [sym("and"), [sym("fx>"), sym("c2"), 32n], [sym("not"), [sym("fx="), sym("c2"), 59n]]]]], [sym("xaf-parse-next"), single, loop, sym("src"), [sym("fx+"), sym("end-pos"), 1n], sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], [true, [sym("bind"), [sym("eol"), sym("next")], [sym("xaf-scan-eol-cmt"), sym("src"), sym("end-pos"), sym("n")], [sym("xaf-parse-next"), single, loop, sym("src"), sym("next"), sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), sym("eol")], sym("ritems")]]]]]]]];
}

/** Inline common-case attach when `quotes` is nil and next byte is `)` or ` ` + non-comment token, skipping the call to `attach`. */
// macro
export function xafParseAttachFast(single: unknown, loop: unknown, attach: unknown, src: unknown, endPos: unknown, n: unknown, ls: unknown, frames: unknown, quotes: unknown, triv: unknown, ritems: unknown, node: unknown): unknown {
  return [sym("let"), [[sym("ep#"), endPos], [sym("nd#"), node]], [sym("if"), [sym("and"), [sym("null"), quotes], [sym("fx<"), sym("ep#"), n]], [sym("let"), [[sym("c1#"), [sym("byte"), src, sym("ep#")]]], [sym("cond"), [[sym("or"), [sym("fx="), sym("c1#"), 41n], [sym("fx="), sym("c1#"), 10n]], [sym("xaf-parse-next"), single, loop, src, sym("ep#"), n, ls, frames, [sym("vec"), [sym("quote"), sym("item")], triv, sym("nd#"), ""], ritems]], [[sym("and"), [sym("fx="), sym("c1#"), 32n], [sym("fx<"), [sym("fx+"), sym("ep#"), 1n], n], [sym("let"), [[sym("c2#"), [sym("byte"), src, [sym("fx+"), sym("ep#"), 1n]]]], [sym("and"), [sym("fx>"), sym("c2#"), 32n], [sym("not"), [sym("fx="), sym("c2#"), 59n]]]]], [sym("xaf-parse-next"), single, loop, src, [sym("fx+"), sym("ep#"), 1n], n, ls, frames, [sym("vec"), [sym("quote"), sym("item")], triv, sym("nd#"), ""], ritems]], [true, [attach, src, sym("ep#"), n, ls, frames, quotes, triv, ritems, sym("nd#")]]]], [attach, src, sym("ep#"), n, ls, frames, quotes, triv, ritems, sym("nd#")]]];
}

/** Generate both readers from one scanner so full and streaming mode recognize identical tokens. */
// macro
export function xafDefineParseLoop(single: unknown, loop: unknown, attach: unknown): unknown {
  return [sym("def-"), loop, [[sym("src"), sym("str")], [sym("i"), sym("i64")], [sym("n"), sym("i64")], [sym("ls"), sym("i64")], [sym("frames"), [sym("list"), sym("vec")]], [sym("quotes"), [sym("list"), sym("vec")]], [sym("ritems"), [sym("list"), sym("vec")]]], [sym("bind"), [sym("triv"), sym("p"), sym("ls1")], [sym("if"), [sym("and"), [sym("fx<"), sym("i"), sym("n")], [sym("let"), [[sym("c0"), [sym("byte"), sym("src"), sym("i")]]], [sym("and"), [sym("fx>"), sym("c0"), 32n], [sym("not"), [sym("fx="), sym("c0"), 59n]]]]], [sym("values"), null, sym("i"), sym("ls")], [sym("xaf-scan-trivia-loop"), sym("src"), sym("i"), sym("n"), 0n, sym("ls"), null]], [sym("if"), [sym("fx>="), sym("p"), sym("n")], [sym("if"), [sym("or"), [sym("pairp"), sym("frames")], [sym("pairp"), sym("quotes")]], [sym("xaf-parse-error"), single, "Unclosed '(' or '#(' or dangling quote", sym("n"), sym("ls1")], (
    al_truthy(single)
      ? [sym("values"), [sym("quote"), sym("eof")], null, sym("n"), sym("ls1")]
      : [
        sym("values"),
        true,
        [
          sym("if"),
          [sym("or"), [sym("null"), sym("ritems")], [sym("null"), [sym("cdr"), sym("ritems")]]],
          sym("ritems"),
          [sym("reverse"), sym("ritems")]
        ],
        sym("triv")
      ]
  )], [sym("let"), [[sym("c"), [sym("byte"), sym("src"), sym("p")]]], [sym("cond"), [[sym("or"), [sym("fx="), sym("c"), 39n], [sym("fx="), sym("c"), 96n], [sym("fx="), sym("c"), 44n]], [sym("let*"), [[sym("splice"), [sym("and"), [sym("fx="), sym("c"), 44n], [sym("fx<"), [sym("fx+"), sym("p"), 1n], sym("n")], [sym("fx="), [sym("byte"), sym("src"), [sym("fx+"), sym("p"), 1n]], 64n]]], [sym("qstr"), [sym("cond"), [[sym("fx="), sym("c"), 39n], "'"], [[sym("fx="), sym("c"), 96n], "`"], [sym("splice"), ",@"], [true, ","]]], [sym("next"), [sym("fx+"), sym("p"), [sym("if"), sym("splice"), 2n, 1n]]]], [loop, sym("src"), sym("next"), sym("n"), sym("ls1"), sym("frames"), [sym("cons"), [sym("vec"), sym("qstr"), sym("p"), [sym("fx-"), sym("p"), sym("ls1")], sym("triv")], sym("quotes")], sym("ritems")]]], [[sym("or"), [sym("fx="), sym("c"), 40n], [sym("and"), [sym("fx="), sym("c"), 35n], [sym("fx<"), [sym("fx+"), sym("p"), 1n], sym("n")], [sym("fx="), [sym("byte"), sym("src"), [sym("fx+"), sym("p"), 1n]], 40n]]], [sym("let"), [[sym("fr"), [sym("vec"), [sym("if"), [sym("fx="), sym("c"), 40n], [sym("quote"), sym("list")], [sym("quote"), sym("vec")]], sym("p"), [sym("fx-"), sym("p"), sym("ls1")], sym("ritems"), sym("quotes"), sym("triv")]]], [loop, sym("src"), [sym("fx+"), sym("p"), [sym("if"), [sym("fx="), sym("c"), 40n], 1n, 2n]], sym("n"), sym("ls1"), [sym("cons"), sym("fr"), sym("frames")], null, null]]], [[sym("fx="), sym("c"), 41n], [sym("if"), [sym("or"), [sym("null"), sym("frames")], [sym("pairp"), sym("quotes")]], [sym("xaf-parse-error"), single, "Unexpected ')'", sym("p"), sym("ls1")], [sym("let*"), [[sym("fr"), [sym("car"), sym("frames")]], [sym("kind"), [sym("at"), sym("fr"), 0n]], [sym("start"), [sym("at"), sym("fr"), 1n]], [sym("col"), [sym("at"), sym("fr"), 2n]], [sym("end-pos"), [sym("fx+"), sym("p"), 1n]], [sym("dotted"), [sym("and"), [sym("pairp"), sym("ritems")], [sym("pairp"), [sym("cdr"), sym("ritems")]], [sym("pairp"), [sym("cddr"), sym("ritems")]], [sym("let"), [[sym("dnd"), [sym("at"), [sym("cadr"), sym("ritems")], 2n]]], [sym("and"), [sym("eq"), [sym("at"), sym("dnd"), 0n], [sym("quote"), sym("atom")]], [sym("let"), [[sym("draw"), [sym("at"), sym("dnd"), 1n]]], [sym("and"), [sym("fx="), [sym("len"), sym("draw")], 1n], [sym("fx="), [sym("byte"), sym("draw"), 0n], 46n]]]]]]]], [sym("if"), [sym("and"), sym("dotted"), [sym("eq"), sym("kind"), [sym("quote"), sym("vec")]]], [sym("xaf-parse-error"), single, "Dotted pair syntax not allowed inside vector literal", sym("p"), sym("ls1")], [sym("let"), [[sym("node"), [sym("if"), sym("dotted"), [sym("vec"), [sym("quote"), sym("dot")], [sym("reverse"), [sym("cddr"), sym("ritems")]], [sym("xaf-merge-dot-tail"), [sym("cadr"), sym("ritems")], [sym("car"), sym("ritems")]], sym("triv"), sym("start"), sym("end-pos"), sym("col")], [sym("vec"), sym("kind"), [sym("if"), [sym("or"), [sym("null"), sym("ritems")], [sym("null"), [sym("cdr"), sym("ritems")]]], sym("ritems"), [sym("reverse"), sym("ritems")]], sym("triv"), sym("start"), sym("end-pos"), sym("col")]]]], [sym("xaf-parse-attach-fast"), single, loop, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), [sym("cdr"), sym("frames")], [sym("at"), sym("fr"), 4n], [sym("at"), sym("fr"), 5n], [sym("at"), sym("fr"), 3n], sym("node")]]]]]], [[sym("or"), [sym("fx="), sym("c"), 34n], [sym("fx="), sym("c"), 124n]], [sym("bind"), [sym("ok"), sym("end-pos"), sym("ls2")], [sym("xaf-skip-lit-loop"), sym("src"), [sym("fx+"), sym("p"), 1n], sym("n"), sym("c"), sym("ls1")], [sym("if"), [sym("null"), sym("ok")], [sym("xaf-parse-error"), single, sym("end-pos"), sym("p"), sym("ls1")], [sym("let*"), [[sym("raw"), [sym("sub"), sym("src"), sym("p"), sym("end-pos")]], [sym("node"), [sym("vec"), [sym("quote"), sym("atom")], sym("raw"), [sym("if"), [sym("fx="), sym("c"), 34n], sym("raw"), [sym("xaf-bar-low"), sym("raw")]], sym("p"), sym("end-pos"), [sym("fx-"), sym("p"), sym("ls1")], [sym("not"), [sym("fx="), sym("c"), 34n]]]]], [attach, sym("src"), sym("end-pos"), sym("n"), sym("ls2"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]]]]], [true, [sym("let"), [[sym("end-pos"), [sym("bytes-scan-atom"), sym("src"), sym("p")]]], [sym("if"), [sym("and"), [sym("fx="), [sym("fx-"), sym("end-pos"), sym("p")], 1n], [sym("fx>="), sym("c"), 33n], [sym("fx<="), sym("c"), 126n]], [sym("let*"), [[sym("tbl"), [sym("xaf-ascii33")]], [sym("raw"), [sym("at"), sym("tbl"), [sym("fx-"), sym("c"), 33n]]], [sym("low"), [sym("if"), [sym("and"), [sym("fx>="), sym("c"), 65n], [sym("fx<="), sym("c"), 90n]], [sym("at"), sym("tbl"), [sym("fx-"), sym("c"), 1n]], sym("raw")]], [sym("symp"), [sym("not"), [sym("and"), [sym("fx>="), sym("c"), 48n], [sym("fx<="), sym("c"), 57n]]]], [sym("node"), [sym("vec"), [sym("quote"), sym("atom")], sym("raw"), sym("low"), sym("p"), sym("end-pos"), [sym("fx-"), sym("p"), sym("ls1")], sym("symp")]]], [sym("xaf-parse-attach-fast"), single, loop, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]], [sym("let*"), [[sym("raw"), [sym("sub"), sym("src"), sym("p"), sym("end-pos")]], [sym("numeric"), [sym("and"), [sym("fx<="), sym("c"), 57n], [sym("or"), [sym("fx>="), sym("c"), 48n], [sym("fx="), sym("c"), 45n], [sym("fx="), sym("c"), 43n]], [sym("xaf-atom-is-num-p"), sym("raw")]]], [sym("node"), [sym("vec"), [sym("quote"), sym("atom")], sym("raw"), [sym("string-downcase"), sym("raw")], sym("p"), sym("end-pos"), [sym("fx-"), sym("p"), sym("ls1")], [sym("not"), sym("numeric")]]]], [sym("xaf-parse-attach-fast"), single, loop, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]]]]]]]]]];
}

xafDefineParseAdd(null, xafParseAddFast, xafParseLoop);

xafDefineParseLoop(null, xafParseLoop, xafParseAddFast);

xafDefineParseAdd(true, xafParseOneAdd, xafParseOneLoop);

xafDefineParseLoop(true, xafParseOneLoop, xafParseOneAdd);

/** Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent). */
export function xafShebangEnd(src: string): bigint {
  const n = al_len(src);
  if (((n >= 2n) && (al_at(src, 0n) === 35n) && (al_at(src, 1n) === 33n))) {
    const nl = bytesFindByte(src, 2n, 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return al_wrap((nl + 1n));
    }
  } else {
    return 0n;
  }
}

/** Parse Alien source text into top-level CST items plus trailing end-of-file trivia. */
export function xafParseCst(src: unknown): unknown {
  const n = al_len(src);
  const sbEnd = xafShebangEnd(src);
  const start = (((sbEnd > 0n) && (al_at(src, al_wrap((sbEnd - 1n))) === 10n)) ? al_wrap((sbEnd - 1n)) : sbEnd);
  return xafParseLoop(src, start, n, sbEnd, null, null, null);
}

/** Reject special forms and control constructs that cannot be safely rewritten into `->>` steps. */
export function xafThreadBadHeadP(hn: unknown): unknown {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "quasiquote") ||
      (
        al_equal(hn, "unquote") ||
        (
          al_equal(hn, "unquote-splicing") ||
          (
            al_equal(hn, "defmacro") ||
            (
              al_equal(hn, "__xa_vec_lit") ||
              (
                al_equal(hn, "if") ||
                (
                  al_equal(hn, "cond") ||
                  (
                    al_equal(hn, "pack-dyn") ||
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
                                                                  al_equal(hn, "data") ||
                                                                  (
                                                                    al_equal(hn, "newtype") ||
                                                                    (
                                                                      al_equal(hn, "module") ||
                                                                      (
                                                                        al_equal(hn, "trait") ||
                                                                        (
                                                                          al_equal(hn, "impl") ||
                                                                          (
                                                                            al_equal(hn, "import") ||
                                                                            (
                                                                              al_equal(hn, "export") ||
                                                                              (
                                                                                al_equal(hn, "extern-c") ||
                                                                                (
                                                                                  al_equal(hn, "export-c") ||
                                                                                  (
                                                                                    al_equal(hn, "ffi-callback") ||
                                                                                    (
                                                                                      al_equal(hn, "c-fn") ||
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
                                                                                                    (al_equal(hn, "future") || (al_equal(hn, "map") || al_equal(hn, "->>")))
                                                                                                  )
                                                                                                )
                                                                                              )
                                                                                            )
                                                                                          )
                                                                                        )
                                                                                      )
                                                                                    )
                                                                                  )
                                                                                )
                                                                              )
                                                                            )
                                                                          )
                                                                        )
                                                                      )
                                                                    )
                                                                  )
                                                                )
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Check whether a node is a colon-prefixed keyword symbol (e.g., `:field`). */
export function xafIsKwSymP(nd: unknown): unknown {
  return (
    al_truthy(xafIsSymNode(nd))
      ? (() => {
        const s = al_at(nd, 2n);
        return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 58n)));
      })()
      : null
  );
}

/** Detect keyword arguments in a call so keyword-macro invocations are never threaded. */
export function xafHasKwArgP(items: readonly (readonly unknown[])[]): boolean {
  return xafAnyP(items, ((it) => {
    return xafIsKwSymP(xafItemNode(it));
  }));
}

/** Test whether `name` is registered in `bound`'s macro set without allocating a prefixed lookup key. */
// local
function xafHasMacP(name: string, bound: ReadonlyMap<unknown, unknown>): boolean {
  const ms = al_map_get_or(bound, sym("__xaf_mac_set__"), null);
  return (al_bool((!(ms === null))) && al_bool(ms.has(name)));
}

/** Record one macro name into `bound`'s `'__xaf_mac_set__` sub-map. */
// local
function xafPutMac(bmap: ReadonlyMap<unknown, unknown>, name: string): ReadonlyMap<unknown, unknown> {
  const ms = al_map_get_or(bmap, sym("__xaf_mac_set__"), null);
  return mapPut(bmap, sym("__xaf_mac_set__"), mapPut(((ms === null) ? new Map() : ms), name, true));
}

/** Record one local top-level def name into `bound`'s `"__xaf_ldef_set__"` sub-map. */
// local
function xafPutLdef(bmap: ReadonlyMap<unknown, unknown>, name: string): ReadonlyMap<unknown, unknown> {
  const ls = (bmap.get("__xaf_ldef_set__") ?? null);
  return mapPut(bmap, "__xaf_ldef_set__", mapPut(((ls === null) ? new Map() : ls), name, true));
}

/** Identify calls to user-defined, compiler-internal, or opaque imported macros to block unsafe rewrites. */
export function xafIsUserMacP(hn: unknown, bound: unknown): unknown {
  return (
    (!(hn === null))
      ? (
        ((al_len(hn) > 2n) &&
          (al_at(hn, 0n) === 120n) &&
          (al_equal(hn, "xa-asm") ||
            al_equal(hn, "xa-emit") ||
            al_equal(hn, "xa-cmod-upd") ||
            al_equal(hn, "xa-fnctx-upd")))
          ? true
          : al_or(
            xafHasMacP(hn, bound),
            () => (
              (!(al_map_get_or(bound, sym("__xaf_ext_imp__"), null) === null))
                ? (
                  al_truthy((() => {
                    const ls = (bound.get("__xaf_ldef_set__") ?? null);
                    return (al_bool((ls === null)) || al_bool((!ls.has(hn))));
                  })())
                    ? (al_bool((!al_truthy(xafThreadBadHeadP(hn)))) && al_bool((!al_truthy(xafIsCoreFnP(hn)))))
                    : null
                )
                : null
            )
          )
      )
      : null
  );
}

/** Whitelist built-in core functions known not to be macros even when opaque imports are present. */
export function xafIsCoreFnP(hn: unknown): unknown {
  return (
    al_equal(hn, "+") ||
    (
      al_equal(hn, "-") ||
      (
        al_equal(hn, "*") ||
        (
          al_equal(hn, "/") ||
          (
            al_equal(hn, "mod") ||
            (
              al_equal(hn, "=") ||
              (
                al_equal(hn, "<") ||
                (
                  al_equal(hn, ">") ||
                  (
                    al_equal(hn, "<=") ||
                    (
                      al_equal(hn, ">=") ||
                      (
                        al_equal(hn, "fx+") ||
                        (
                          al_equal(hn, "fx-") ||
                          (
                            al_equal(hn, "fx*") ||
                            (
                              al_equal(hn, "fx/") ||
                              (
                                al_equal(hn, "fxmod") ||
                                (
                                  al_equal(hn, "fx=") ||
                                  (
                                    al_equal(hn, "fx<") ||
                                    (
                                      al_equal(hn, "fx>") ||
                                      (
                                        al_equal(hn, "fx<=") ||
                                        (
                                          al_equal(hn, "fx>=") ||
                                          (
                                            al_equal(hn, "cons") ||
                                            (
                                              al_equal(hn, "car") ||
                                              (
                                                al_equal(hn, "cdr") ||
                                                (
                                                  al_equal(hn, "cadr") ||
                                                  (
                                                    al_equal(hn, "cddr") ||
                                                    (
                                                      al_equal(hn, "list") ||
                                                      (
                                                        al_equal(hn, "null") ||
                                                        (
                                                          al_equal(hn, "not") ||
                                                          (
                                                            al_equal(hn, "eq") ||
                                                            (
                                                              al_equal(hn, "equal") ||
                                                              (
                                                                al_equal(hn, "pairp") ||
                                                                (
                                                                  al_equal(hn, "symbolp") ||
                                                                  (
                                                                    al_equal(hn, "stringp") ||
                                                                    (
                                                                      al_equal(hn, "numberp") ||
                                                                      (
                                                                        al_equal(hn, "append") ||
                                                                        (
                                                                          al_equal(hn, "reverse") ||
                                                                          (
                                                                            al_equal(hn, "nth") ||
                                                                            (
                                                                              al_equal(hn, "len") ||
                                                                              (
                                                                                al_equal(hn, "at") ||
                                                                                (
                                                                                  al_equal(hn, "put") ||
                                                                                  (
                                                                                    al_equal(hn, "get") ||
                                                                                    (
                                                                                      al_equal(hn, "has") ||
                                                                                      (
                                                                                        al_equal(hn, "del") ||
                                                                                        (
                                                                                          al_equal(hn, "cat") ||
                                                                                          (
                                                                                            al_equal(hn, "sub") ||
                                                                                            (
                                                                                              al_equal(hn, "str") ||
                                                                                              (
                                                                                                al_equal(hn, "sym") ||
                                                                                                (
                                                                                                  al_equal(hn, "int") ||
                                                                                                  (
                                                                                                    al_equal(hn, "vec") ||
                                                                                                    (
                                                                                                      al_equal(hn, "map-get-or") ||
                                                                                                      (
                                                                                                        al_equal(hn, "get-or") ||
                                                                                                        (
                                                                                                          al_equal(hn, "vec-get-or") ||
                                                                                                          (
                                                                                                            al_equal(hn, "pvec-get-or") ||
                                                                                                            (
                                                                                                              al_equal(hn, "list-head-or") ||
                                                                                                              (al_equal(hn, "try-parse-lisp") || (al_equal(hn, "print") || al_equal(hn, "error")))
                                                                                                            )
                                                                                                          )
                                                                                                        )
                                                                                                      )
                                                                                                    )
                                                                                                  )
                                                                                                )
                                                                                              )
                                                                                            )
                                                                                          )
                                                                                        )
                                                                                      )
                                                                                    )
                                                                                  )
                                                                                )
                                                                              )
                                                                            )
                                                                          )
                                                                        )
                                                                      )
                                                                    )
                                                                  )
                                                                )
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Register macro names (bare or module-prefixed) into the lexical bound/macro tracking map. */
export function xafAddMacNames(pfx: unknown, mns: unknown, acc: unknown): unknown {
  if ((mns === null)) {
    return acc;
  } else {
    return xafAddMacNames(pfx, tail(mns), xafPutMac(acc, ((pfx === null) ? head(mns) : (pfx + "/" + head(mns)))));
  }
}

/** Gather `defmacro` names declared directly inside a `(module ...)` body. */
export function xafCollectModMacs(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "defmacro") && pairp(tail(xs)))) {
        const mn = xafSymLow(xafItemNode(head(tail(xs))));
        return xafCollectModMacs(tail(items), ((mn === null) ? acc : cons(mn, acc)));
      } else {
        return xafCollectModMacs(tail(items), acc);
      }
    } else {
      return xafCollectModMacs(tail(items), acc);
    }
  }
}

/** Collect exported symbol names listed inside an `(export ...)` clause. */
export function xafCollectExportSyms(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const s = xafSymLow(xafItemNode(head(items)));
    return xafCollectExportSyms(tail(items), ((s === null) ? acc : cons(s, acc)));
  }
}

/** Aggregate all symbols exported by a `(module ...)` body for import resolution. */
export function xafCollectModExports(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if (al_equal(hn, "export")) {
        return xafCollectModExports(tail(items), xafCollectExportSyms(tail(xs), acc));
      } else {
        return xafCollectModExports(tail(items), acc);
      }
    } else {
      return xafCollectModExports(tail(items), acc);
    }
  }
}

/** First-pass scope scan indexing top-level macros, local defs, and in-file module definitions. */
export function xafCollectTopPass1(items: unknown, bmap: unknown, mmods: unknown, mexports: unknown): unknown {
  if ((items === null)) {
    return [bmap, mmods, mexports];
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "defmacro") && pairp(tail(xs)))) {
        const mn = xafSymLow(xafItemNode(head(tail(xs))));
        return xafCollectTopPass1(tail(items), ((mn === null) ? bmap : xafPutMac(bmap, mn)), mmods, mexports);
      } else if ((al_truthy(xafDefunHeadP(hn)) && pairp(tail(xs)))) {
        const fn = xafTypeHdrName(xafItemNode(head(tail(xs))));
        return xafCollectTopPass1(tail(items), ((fn === null) ? bmap : xafPutLdef(bmap, fn)), mmods, mexports);
      } else if ((al_equal(hn, "module") && pairp(tail(xs)))) {
        const modn = xafSymLow(xafItemNode(head(tail(xs))));
        if ((modn === null)) {
          return xafCollectTopPass1(tail(items), bmap, mmods, mexports);
        } else {
          const mmacs = xafCollectModMacs(tail(tail(xs)), null);
          const mexps = xafCollectModExports(tail(tail(xs)), null);
          const b2 = xafAddMacNames(modn, mmacs, bmap);
          return xafCollectTopPass1(tail(items), b2, mapPut(mmods, modn, mmacs), mapPut(mexports, modn, mexps));
        }
      } else {
        return xafCollectTopPass1(tail(items), bmap, mmods, mexports);
      }
    } else {
      return xafCollectTopPass1(tail(items), bmap, mmods, mexports);
    }
  }
}

/** Second-pass scan resolving `(import ...)` forms to propagate module macro visibility and external-import flags. */
// local
function xafCollectImportsPass2In(items: unknown, mmods: unknown, bmap: unknown, inMod: boolean): unknown {
  if ((items === null)) {
    return bmap;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "import") && pairp(tail(xs)))) {
        const modn = xafSymLow(xafItemNode(head(tail(xs))));
        if ((modn === null)) {
          return xafCollectImportsPass2In(tail(items), mmods, bmap, inMod);
        } else if ((!mmods.has(modn))) {
          return xafCollectImportsPass2In(tail(items), mmods, mapPut(bmap, sym("__xaf_ext_imp__"), true), inMod);
        } else {
          const mmacs = al_map_get_or(mmods, modn, null);
          const rest = tail(tail(xs));
          const r0 = al_list_head_or(rest, null);
          const kw = ((r0 === null) ? null : xafSymLow(xafItemNode(r0)));
          const b2 = ((al_equal(kw, ":as") && pairp(tail(rest))) ? (() => {
            const al = xafSymLow(xafItemNode(head(tail(rest))));
            if ((al === null)) {
              return bmap;
            } else {
              return xafAddMacNames(al, mmacs, bmap);
            }
          })() : xafAddMacNames(null, mmacs, bmap));
          return xafCollectImportsPass2In(tail(items), mmods, b2, inMod);
        }
      } else if (((!al_truthy(inMod)) && al_equal(hn, "module") && pairp(tail(xs)) && pairp(tail(tail(xs))))) {
        return xafCollectImportsPass2In(tail(items), mmods, xafCollectImportsPass2In(tail(tail(xs)), mmods, bmap, true), null);
      } else {
        return xafCollectImportsPass2In(tail(items), mmods, bmap, inMod);
      }
    } else {
      return xafCollectImportsPass2In(tail(items), mmods, bmap, inMod);
    }
  }
}

/** Second-pass scan resolving top-level and direct module `(import ...)` forms without unbounded nested-module recursion. */
export function xafCollectImportsPass2(items: unknown, mmods: unknown, bmap: unknown): unknown {
  return xafCollectImportsPass2In(items, mmods, bmap, null);
}

/** Collect direct `(type ...)` alias definitions and nominal `struct`/`data` declarations in one scope. */
export function xafCollectScopeTypes(items: unknown, owner: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "type") && (xafListLen(xs) === 3n))) {
        const hdrNd = xafItemNode(head(tail(xs)));
        const tname = xafTypeHdrName(hdrNd);
        return xafCollectScopeTypes(tail(items), owner, (
          (tname === null)
            ? acc
            : mapPut(acc, tname, [xafTypeHdrTparams(hdrNd), xafItemNode(nth(2n, xs)), owner, tname])
        ));
      } else if (((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "newtype")) &&
        pairp(tail(xs)))) {
        const hdrNd = xafItemNode(head(tail(xs)));
        const sname = xafTypeHdrName(hdrNd);
        const tag = (
          (al_eq(al_at(hdrNd, 0n), sym("list")) &&
            pairp(al_at(hdrNd, 1n)) &&
            pairp(tail(al_at(hdrNd, 1n))))
            ? sym("nominal-param")
            : sym("nominal")
        );
        return xafCollectScopeTypes(tail(items), owner, (((sname === null) || acc.has(sname)) ? acc : mapPut(acc, sname, tag)));
      } else {
        return xafCollectScopeTypes(tail(items), owner, acc);
      }
    } else {
      return xafCollectScopeTypes(tail(items), owner, acc);
    }
  }
}

/** Collect raw local type and struct/data tables for every top-level `(module ...)` body in the file. */
export function xafCollectModRawTypes(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "module") && pairp(tail(xs)))) {
        const modn = xafSymLow(xafItemNode(head(tail(xs))));
        if ((modn === null)) {
          return xafCollectModRawTypes(tail(items), acc);
        } else {
          const mt = xafCollectScopeTypes(tail(tail(xs)), modn, new Map());
          return xafCollectModRawTypes(tail(items), ((al_len(mt) > 0n) ? mapPut(acc, modn, mt) : acc));
        }
      } else {
        return xafCollectModRawTypes(tail(items), acc);
      }
    } else {
      return xafCollectModRawTypes(tail(items), acc);
    }
  }
}

/** Overlay all key-value entries from one scope map onto another. */
export function xafMergeMapKeys(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    return xafMergeMapKeys(tail(ks), src, mapPut(dst, k, (src.get(k) ?? null)));
  }
}

/** Bind exported module type aliases and nominal types into an importing scope map respecting `:as` and `:only`. */
export function xafBindImpTypesLoop(exps: unknown, mt: unknown, pfx: unknown, alias: unknown, onlymap: unknown, hasOnly: unknown, tmap: unknown): unknown {
  if ((exps === null)) {
    return tmap;
  } else {
    const tn = head(exps);
    if ((!mt.has(tn))) {
      return xafBindImpTypesLoop(tail(exps), mt, pfx, alias, onlymap, hasOnly, tmap);
    } else {
      const ent = (mt.get(tn) ?? null);
      const inOnly = (al_bool((!al_truthy(hasOnly))) || al_bool(onlymap.has(tn)));
      const t1 = (((alias === null) || al_truthy(inOnly)) ? mapPut(tmap, (pfx + "/" + tn), ent) : tmap);
      const t2 = (((alias === null) && al_truthy(inOnly)) ? mapPut(t1, tn, ent) : t1);
      return xafBindImpTypesLoop(tail(exps), mt, pfx, alias, onlymap, hasOnly, t2);
    }
  }
}

/** Apply in-file `(import ...)` clauses in one scope to bring exported module type aliases into view. */
export function xafApplyTypeImports(items: unknown, rawMtypes: unknown, mexports: unknown, tmap: unknown): unknown {
  if ((items === null)) {
    return tmap;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "import") && pairp(tail(xs)))) {
        const modn = xafSymLow(xafItemNode(head(tail(xs))));
        if (((modn === null) || (!rawMtypes.has(modn)))) {
          return xafApplyTypeImports(tail(items), rawMtypes, mexports, tmap);
        } else {
          const [ok, alias, onlymap, onlykeys, hasOnly] = xafParseMacrosImpOpts(tail(tail(xs)), null, new Map(), null, null);
          if ((ok === null)) {
            return xafApplyTypeImports(tail(items), rawMtypes, mexports, tmap);
          } else {
            const pfx = ((alias === null) ? modn : alias);
            const exps = al_map_get_or(mexports, modn, null);
            const mt = (rawMtypes.get(modn) ?? null);
            return xafApplyTypeImports(tail(items), rawMtypes, mexports, xafBindImpTypesLoop(exps, mt, pfx, alias, onlymap, hasOnly, tmap));
          }
        }
      } else {
        return xafApplyTypeImports(tail(items), rawMtypes, mexports, tmap);
      }
    } else {
      return xafApplyTypeImports(tail(items), rawMtypes, mexports, tmap);
    }
  }
}

/** Build per-module effective type maps combining top-level types, module imports, and local overrides. */
export function xafBuildModTypeMaps(items: unknown, topRaw: unknown, rawMtypes: unknown, mexports: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "module") && pairp(tail(xs)))) {
        const modn = xafSymLow(xafItemNode(head(tail(xs))));
        if ((modn === null)) {
          return xafBuildModTypeMaps(tail(items), topRaw, rawMtypes, mexports, acc);
        } else {
          const mRaw = al_map_get_or(rawMtypes, modn, new Map());
          const mImp = xafApplyTypeImports(tail(tail(xs)), rawMtypes, mexports, topRaw);
          const mTmap = xafMergeMapKeys(mapKeys(mRaw), mRaw, mImp);
          return xafBuildModTypeMaps(tail(items), topRaw, rawMtypes, mexports, mapPut(acc, modn, mTmap));
        }
      } else {
        return xafBuildModTypeMaps(tail(items), topRaw, rawMtypes, mexports, acc);
      }
    } else {
      return xafBuildModTypeMaps(tail(items), topRaw, rawMtypes, mexports, acc);
    }
  }
}

/** Collect the `!`-prefixed effect-variable names of one parameterized header `(Name !e ...)`. */
export function xafCollectHdrEvars(pitems: unknown, acc: unknown): unknown {
  if ((pitems === null)) {
    return acc;
  } else {
    const pn = xafItemNode(head(pitems));
    if ((al_truthy(xafIsSymNode(pn)) &&
      al_truthy((() => {
        const s = al_at(pn, 2n);
        return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
      })()))) {
      return xafCollectHdrEvars(tail(pitems), mapPut(acc, al_at(pn, 2n), true));
    } else {
      return xafCollectHdrEvars(tail(pitems), acc);
    }
  }
}

/**
 * Scan a scope's `type`/`struct`/`data`/`def` headers (descending into inline modules) for declared
 * effect variables, so `!e` in a type argument is never mistaken for a unique `!Type` marker.
 */
export function xafCollectEvarsItems(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(items));
    if ((!(al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n))))) {
      return xafCollectEvarsItems(tail(items), acc);
    } else {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "module") && pairp(tail(xs)))) {
        return xafCollectEvarsItems(tail(items), xafCollectEvarsItems(tail(tail(xs)), acc));
      } else if ((al_truthy(xafTraitImplHeadP(hn)) && pairp(tail(xs)))) {
        const [hdr, members] = xafSplitTraitImplHdr(hn, tail(xs));
        const h0 = xafItemNode(head(hdr));
        const acc1 = ((al_equal(hn, "trait") && al_eq(al_at(h0, 0n), sym("list")) && pairp(al_at(h0, 1n))) ? xafCollectHdrEvars(tail(al_at(h0, 1n)), acc) : ((al_equal(hn, "impl") &&
          pairp(tail(hdr)) &&
          al_eq(al_at(h0, 0n), sym("list")) &&
          pairp(al_at(h0, 1n))) ? xafCollectHdrEvars(al_at(h0, 1n), acc) : acc));
        return xafCollectEvarsItems(tail(items), xafCollectEvarsItems(members, acc1));
      } else if (((al_equal(hn, "type") ||
          al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "newtype") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        pairp(tail(xs)))) {
        const hdr = xafItemNode(head(tail(xs)));
        return xafCollectEvarsItems(tail(items), (
          (al_eq(al_at(hdr, 0n), sym("list")) && pairp(al_at(hdr, 1n)))
            ? xafCollectHdrEvars(tail(al_at(hdr, 1n)), acc)
            : acc
        ));
      } else {
        return xafCollectEvarsItems(tail(items), acc);
      }
    }
  }
}

/** Attach top-level and per-module type-alias maps onto the scope map when any type declarations exist. */
export function xafAttachTypeMaps(items: unknown, mexports: unknown, bmap: unknown): unknown {
  const topRaw = xafCollectScopeTypes(items, "", new Map());
  const rawMtypes = xafCollectModRawTypes(items, new Map());
  if (((al_len(topRaw) === 0n) && (al_len(rawMtypes) === 0n))) {
    return bmap;
  } else {
    const topTmap = xafApplyTypeImports(items, rawMtypes, mexports, topRaw);
    const allTmaps = xafBuildModTypeMaps(items, topRaw, rawMtypes, mexports, mapPut(new Map(), "", topTmap));
    return mapPut(mapPut(bmap, "__xaf_types__", topTmap), "__xaf_mtypes__", allTmaps);
  }
}

/** Run both collection passes to build the macro/def/type-alias map alongside per-module macro and export tables. */
export function xafCollectMacrosWithMods(items: unknown, acc: unknown): unknown {
  const [b1, mmods, mexports] = xafCollectTopPass1(items, acc, new Map(), new Map());
  const b2 = xafCollectImportsPass2(items, mmods, b1);
  const evars = xafCollectEvarsItems(items, new Map());
  const b2e = ((al_len(evars) === 0n) ? b2 : mapPut(b2, "__xaf_evars__", evars));
  const b3 = xafAttachTypeMaps(items, mexports, b2e);
  return [b3, mmods, mexports];
}

/** Convenience wrapper returning the collected macro map and per-module macro table. */
export function xafCollectMacrosWithMmods(items: unknown, acc: unknown): unknown {
  const [b2, mmods, mexports] = xafCollectMacrosWithMods(items, acc);
  return [b2, mmods];
}

/** Convenience wrapper returning only the collected macro/def visibility map. */
export function xafCollectMacrosLoop(items: unknown, acc: unknown): unknown {
  const [b2, mmods, mexports] = xafCollectMacrosWithMods(items, acc);
  return b2;
}

/** Push the CST nodes of an item list onto an explicit traversal stack. */
export function xafPushItemNodes(items: unknown, stk: unknown): unknown {
  if ((items === null)) {
    return stk;
  } else {
    return xafPushItemNodes(tail(items), cons(xafItemNode(head(items)), stk));
  }
}

/** Push CST nodes paired with their current quasiquote nesting depth onto a traversal stack. */
export function xafPushItemNodesQq(items: unknown, qq: unknown, stk: unknown): unknown {
  if ((items === null)) {
    return stk;
  } else {
    return xafPushItemNodesQq(tail(items), qq, cons(cons(xafItemNode(head(items)), qq), stk));
  }
}

/** Expand a compound CST node onto the mention-search stack while updating quasiquote depth accurately. */
export function xafMentionsPushChildren(nd: unknown, qq: unknown, rem: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("quote"))) {
    const qstr = al_at(nd, 1n);
    const inner = xafItemNode(al_at(nd, 2n));
    if (al_equal(qstr, "'")) {
      if ((qq === 0n)) {
        return rem;
      } else {
        return cons(cons(inner, qq), rem);
      }
    } else if (al_equal(qstr, "`")) {
      return cons(cons(inner, al_wrap((qq + 1n))), rem);
    } else if ((al_equal(qstr, ",") || al_equal(qstr, ",@"))) {
      return cons(cons(inner, ((qq > 0n) ? al_wrap((qq - 1n)) : 0n)), rem);
    } else {
      return cons(cons(inner, qq), rem);
    }
  } else if (al_eq(k, sym("vec"))) {
    return xafPushItemNodesQq(al_at(nd, 1n), qq, rem);
  } else if (al_eq(k, sym("dot"))) {
    return cons(cons(xafItemNode(al_at(nd, 2n)), qq), xafPushItemNodesQq(al_at(nd, 1n), qq, rem));
  } else if (al_eq(k, sym("list"))) {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return rem;
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (al_equal(hn, "quote")) {
        if ((qq === 0n)) {
          return rem;
        } else {
          return xafPushItemNodesQq(tail(items), qq, rem);
        }
      } else if (al_equal(hn, "quasiquote")) {
        return xafPushItemNodesQq(tail(items), al_wrap((qq + 1n)), rem);
      } else if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
        return xafPushItemNodesQq(tail(items), ((qq > 0n) ? al_wrap((qq - 1n)) : 0n), rem);
      } else {
        return xafPushItemNodesQq(items, qq, rem);
      }
    }
  } else {
    return rem;
  }
}

/** Explicit-stack search checking whether a target symbol appears evaluated (qq=0) in a subtree. */
export function xafMentionsSymLoop(stk: unknown, target: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ent = head(stk);
    const nd = head(ent);
    const qq = tail(ent);
    const rem = tail(stk);
    if (al_eq(al_at(nd, 0n), sym("atom"))) {
      if (((qq === 0n) && al_truthy(xafIsSymNode(nd)) && al_equal(al_at(nd, 2n), target))) {
        return true;
      } else {
        return xafMentionsSymLoop(rem, target);
      }
    } else {
      return xafMentionsSymLoop(xafMentionsPushChildren(nd, qq, rem), target);
    }
  }
}

/** Determine if a CST subtree references a symbol in evaluated position (guarding against capture). */
export function xafMentionsSym(nd: unknown, target: unknown): unknown {
  return xafMentionsSymLoop([cons(nd, 0n)], target);
}

/** Explicit-stack search checking if any symbol from a map appears evaluated in a subtree. */
export function xafMentionsAnyLoop(stk: unknown, tmap: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ent = head(stk);
    const nd = head(ent);
    const qq = tail(ent);
    const rem = tail(stk);
    if (al_eq(al_at(nd, 0n), sym("atom"))) {
      if (((qq === 0n) && al_truthy(xafIsSymNode(nd)) && tmap.has(al_at(nd, 2n)))) {
        return true;
      } else {
        return xafMentionsAnyLoop(rem, tmap);
      }
    } else {
      return xafMentionsAnyLoop(xafMentionsPushChildren(nd, qq, rem), tmap);
    }
  }
}

/** Determine if a CST subtree references any symbol in a set (used for parallel-let safety). */
export function xafMentionsAny(nd: unknown, tmap: unknown): unknown {
  if ((al_len(tmap) === 0n)) {
    return null;
  } else {
    return xafMentionsAnyLoop([cons(nd, 0n)], tmap);
  }
}

/**
 * t if nd contains (at quasiquote depth 0, outside quotes) a call whose head is a user/opaque macro.
 * Such calls may expand to arbitrary symbols, so textual capture checks are unsound.
 */
export function xafHasUserMacCallLoop(stk: unknown, bound: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ent = head(stk);
    const nd = head(ent);
    const qq = tail(ent);
    const rem = tail(stk);
    const k = al_at(nd, 0n);
    if ((al_eq(k, sym("list")) && (qq === 0n))) {
      const items = al_at(nd, 1n);
      const hn = (pairp(items) ? xafSymLow(xafItemNode(head(items))) : null);
      if (al_equal(hn, "quote")) {
        return xafHasUserMacCallLoop(rem, bound);
      } else if (al_truthy(xafIsUserMacP(hn, bound))) {
        return true;
      } else {
        return xafHasUserMacCallLoop(xafMentionsPushChildren(nd, qq, rem), bound);
      }
    } else if ((al_eq(k, sym("quote")) ||
      al_eq(k, sym("vec")) ||
      al_eq(k, sym("dot")) ||
      al_eq(k, sym("list")))) {
      return xafHasUserMacCallLoop(xafMentionsPushChildren(nd, qq, rem), bound);
    } else {
      return xafHasUserMacCallLoop(rem, bound);
    }
  }
}

/** Check whether an expression contains an unquoted user/opaque macro call whose expansion could capture variables. */
export function xafHasUserMacCallP(nd: unknown, bound: unknown): unknown {
  return xafHasUserMacCallLoop([cons(nd, 0n)], bound);
}

/** Check whether any item in a list contains an unquoted user or opaque macro call. */
export function xafItemsHaveUserMacCallP(items: unknown, bound: unknown): unknown {
  if ((items === null)) {
    return null;
  } else if (al_truthy(xafHasUserMacCallP(xafItemNode(head(items)), bound))) {
    return true;
  } else {
    return xafItemsHaveUserMacCallP(tail(items), bound);
  }
}

/** t if nd contains (anywhere, including inside quotes) a compiler-internal __xa* /__xam* symbol. */
export function xafHasInternalSymLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const nd = head(stk);
    const rem = tail(stk);
    const k = al_at(nd, 0n);
    if (al_eq(k, sym("atom"))) {
      const low = al_at(nd, 2n);
      if ((al_truthy(xafIsSymNode(nd)) && (al_len(low) >= 4n) && al_truthy(stringEqAt(low, 0n, "__xa")))) {
        return true;
      } else {
        return xafHasInternalSymLoop(rem);
      }
    } else if (al_eq(k, sym("quote"))) {
      return xafHasInternalSymLoop(cons(xafItemNode(al_at(nd, 2n)), rem));
    } else if ((al_eq(k, sym("list")) || al_eq(k, sym("vec")))) {
      return xafHasInternalSymLoop(xafPushItemNodes(al_at(nd, 1n), rem));
    } else if (al_eq(k, sym("dot"))) {
      return xafHasInternalSymLoop(cons(xafItemNode(al_at(nd, 2n)), xafPushItemNodes(al_at(nd, 1n), rem)));
    } else {
      return xafHasInternalSymLoop(rem);
    }
  }
}

/** Check whether any item in a list references compiler-internal `__xa*` symbols. */
export function xafItemsHaveInternalSymP(items: unknown): unknown {
  return xafHasInternalSymLoop(xafPushItemNodes(items, null));
}

/** Test whether any item in a list references a given symbol in evaluated position. */
export function xafItemsMentionSym(items: unknown, target: unknown): unknown {
  if ((items === null)) {
    return null;
  } else if (al_truthy(xafMentionsSym(xafItemNode(head(items)), target))) {
    return true;
  } else {
    return xafItemsMentionSym(tail(items), target);
  }
}

/** Check whether a node is an atom or simple quote that cannot have evaluation side effects. */
export function xafPureAtomP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return true;
  } else if (al_eq(k, sym("quote"))) {
    return al_equal(al_at(nd, 1n), "'");
  } else if ((al_eq(k, sym("list")) && al_equal(xafListHeadLow(nd), "quote"))) {
    return true;
  } else {
    return null;
  }
}

/** Verify that all intermediate arguments in a nested call are pure atoms so unwrapping preserves evaluation order. */
export function xafAllPureAtomsP(items: readonly (readonly unknown[])[]): boolean {
  return xafAllP(items, ((it) => {
    return xafPureAtomP(xafItemNode(it));
  }));
}

/** Recognize pure constant literals (nil, t, numbers, strings, quoted atoms) safe to deduplicate in guards. */
export function xafPureLiteralP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    const raw = al_at(nd, 1n);
    const low = al_at(nd, 2n);
    return (
      al_equal(low, "nil")
        ? true
        : (
          al_equal(low, "t")
            ? true
            : (((al_len(raw) > 0n) && (al_at(raw, 0n) === 34n)) ? true : xafAtomIsNumP(raw))
        )
    );
  } else if (al_eq(k, sym("quote"))) {
    return (al_equal(al_at(nd, 1n), "'") && al_eq(al_at(xafItemNode(al_at(nd, 2n)), 0n), sym("atom")));
  } else if ((al_eq(k, sym("list")) &&
    al_equal(xafListHeadLow(nd), "quote") &&
    (xafListLen(al_at(nd, 1n)) === 2n))) {
    return al_eq(al_at(xafItemNode(head(tail(al_at(nd, 1n)))), 0n), sym("atom"));
  } else {
    return null;
  }
}

/** Recursively compare two item lists for structural AST equality ignoring comments and spans. */
export function xafNodeStructEqList(xs: unknown, ys: unknown): unknown {
  if (((xs === null) && (ys === null))) {
    return true;
  } else if (((xs === null) || (ys === null))) {
    return null;
  } else if (al_truthy(xafNodeStructEq(xafItemNode(head(xs)), xafItemNode(head(ys))))) {
    return xafNodeStructEqList(tail(xs), tail(ys));
  } else {
    return null;
  }
}

/** Compare two CST nodes for canonical structural equality (using lowercased symbol keys and atom-kind parity). */
export function xafNodeStructEq(a: unknown, b: unknown): unknown {
  const ka = al_at(a, 0n);
  const kb = al_at(b, 0n);
  if ((!(al_eq(ka, kb)))) {
    return null;
  } else if (al_eq(ka, sym("atom"))) {
    return (al_eq(xafIsSymNode(a), xafIsSymNode(b)) && al_equal(al_at(a, 2n), al_at(b, 2n)));
  } else if (al_eq(ka, sym("quote"))) {
    return (
      al_equal(al_at(a, 1n), al_at(b, 1n))
        ? xafNodeStructEq(xafItemNode(al_at(a, 2n)), xafItemNode(al_at(b, 2n)))
        : null
    );
  } else if ((al_eq(ka, sym("list")) || al_eq(ka, sym("vec")))) {
    return xafNodeStructEqList(al_at(a, 1n), al_at(b, 1n));
  } else if (al_eq(ka, sym("dot"))) {
    return (
      al_truthy(xafNodeStructEqList(al_at(a, 1n), al_at(b, 1n)))
        ? xafNodeStructEq(xafItemNode(al_at(a, 2n)), xafItemNode(al_at(b, 2n)))
        : null
    );
  } else {
    return null;
  }
}

/** Extract the bound variable name from either a plain `x` or typed `(x Type)` binding LHS. */
export function xafBndLhsSym(bndNd: unknown): unknown {
  if ((al_eq(al_at(bndNd, 0n), sym("list")) && (xafListLen(al_at(bndNd, 1n)) === 2n))) {
    const lhs = xafItemNode(head(al_at(bndNd, 1n)));
    if (al_truthy(xafIsSymNode(lhs))) {
      return al_at(lhs, 2n);
    } else if ((al_eq(al_at(lhs, 0n), sym("list")) &&
      pairp(al_at(lhs, 1n)) &&
      al_truthy(xafIsSymNode(xafItemNode(head(al_at(lhs, 1n))))))) {
      return al_at(xafItemNode(head(al_at(lhs, 1n))), 2n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extract the bound variable name only when the binding LHS is an untyped plain symbol. */
export function xafBndPlainSym(bndNd: unknown): unknown {
  if ((al_eq(al_at(bndNd, 0n), sym("list")) && (xafListLen(al_at(bndNd, 1n)) === 2n))) {
    const lhs = xafItemNode(head(al_at(bndNd, 1n)));
    if (al_truthy(xafIsSymNode(lhs))) {
      return al_at(lhs, 2n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Return the RHS expression item of a two-element `(lhs rhs)` let-binding node. */
export function xafBndRhsItem(bndNd: unknown): unknown {
  return head(tail(al_at(bndNd, 1n)));
}

/** Verify that a let-binding node is a well-formed 2-element list with a recognizable LHS symbol. */
export function xafBndValidP(bndNd: unknown): unknown {
  return (
    al_eq(al_at(bndNd, 0n), sym("list")) &&
    (al_bool((xafListLen(al_at(bndNd, 1n)) === 2n)) && al_bool((!(xafBndLhsSym(bndNd) === null))))
  );
}

/** Ensure every binding in a let/let* header is well-formed before attempting flattening. */
export function xafAllBndsValidP(bitems: readonly (readonly unknown[])[]): boolean {
  return xafAllP(bitems, ((it) => {
    return xafBndValidP(xafItemNode(it));
  }));
}

/** Walk parallel `let` bindings checking that no RHS or typed-binder annotation mentions an earlier binder in the same header. */
export function xafParLetSeqSafeLoop(bitems: unknown, seen: unknown, bound: unknown): unknown {
  if ((bitems === null)) {
    return true;
  } else {
    const bnd = xafItemNode(head(bitems));
    const nm = xafBndLhsSym(bnd);
    const lhs = xafItemNode(head(al_at(bnd, 1n)));
    const lhsTys = ((al_eq(al_at(lhs, 0n), sym("list")) && pairp(al_at(lhs, 1n))) ? tail(al_at(lhs, 1n)) : null);
    const rhs = xafItemNode(xafBndRhsItem(bnd));
    if ((al_truthy(xafMentionsAny(rhs, seen)) ||
      al_truthy(xafAnyP(lhsTys, ((it) => {
        return xafMentionsAny(xafItemNode(it), seen);
      }))) ||
      ((al_len(seen) > 0n) &&
        (al_truthy(xafHasUserMacCallP(rhs, bound)) ||
          al_truthy(xafItemsHaveUserMacCallP(lhsTys, bound)))))) {
      return null;
    } else {
      return xafParLetSeqSafeLoop(tail(bitems), ((nm === null) ? seen : mapPut(seen, nm, true)), bound);
    }
  }
}

/** Decide whether a parallel `let` can be safely converted to sequential `let*` without changing scoping. */
export function xafParLetSeqSafeP(bitems: unknown, bound: unknown): unknown {
  if (((bitems === null) || (tail(bitems) === null))) {
    return true;
  } else {
    return xafParLetSeqSafeLoop(bitems, new Map(), bound);
  }
}

/** Distinguish effect capability markers (`!io`, `!fs`, `!ffi`, etc.) from linear/unique `!Type` annotations. */
export function xafCapSymP(s: unknown): unknown {
  return (
    al_equal(s, "!io") ||
    (
      al_equal(s, "!fs") ||
      (
        al_equal(s, "!fs-ro") ||
        (
          al_equal(s, "!fs-rw") ||
          (
            al_equal(s, "!net") ||
            (
              al_equal(s, "!exec") ||
              (
                al_equal(s, "!actors") ||
                (
                  al_equal(s, "!jit") ||
                  (al_equal(s, "!try") || (al_equal(s, "!dyn") || (al_equal(s, "!ffi") || al_equal(s, "!pure"))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Recognize built-in Alien type names and keywords so unresolved external types can be distinguished. */
export function xafIsBuiltinTypeNameP(s: unknown): unknown {
  return (
    al_equal(s, "any") ||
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
                                        al_equal(s, "bytes") ||
                                        (
                                          al_equal(s, "chan") ||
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
                                                              al_equal(s, "record") ||
                                                              (
                                                                al_equal(s, "pid") ||
                                                                (
                                                                  al_equal(s, "pair") ||
                                                                  (
                                                                    al_equal(s, "list") ||
                                                                    (
                                                                      al_equal(s, "?") ||
                                                                      (
                                                                        al_equal(s, "or") ||
                                                                        (
                                                                          al_equal(s, "tuple") ||
                                                                          (
                                                                            al_equal(s, "future") ||
                                                                            (
                                                                              al_equal(s, "fn") ||
                                                                              (
                                                                                al_equal(s, "function") ||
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
                                                                    )
                                                                  )
                                                                )
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Test whether a symbol string is a non-capability linear/unique `!Type` marker. */
export function xafBangTypeSymP(s: unknown): unknown {
  return (
    al_bool((al_len(s) > 1n)) &&
    (al_bool((al_at(s, 0n) === 33n)) && al_bool((!al_truthy(xafCapSymP(s)))))
  );
}

/** Push type-argument CST nodes onto the uniqueness-resolution worklist under the caller's scope. */
export function xafPushTypeItems(items: unknown, tmap: unknown, tps: unknown, topP: unknown, stk: unknown): unknown {
  if ((items === null)) {
    return stk;
  } else {
    return xafPushTypeItems(tail(items), tmap, tps, topP, cons([xafItemNode(head(items)), tmap, tps, topP], stk));
  }
}

/** Recognize nominal `struct`/`data` entries (0-arity or parameterized) in a scope type table. */
export function xafNominalEntryP(ent: unknown): unknown {
  return (al_eq(ent, sym("nominal")) || al_eq(ent, sym("nominal-param")));
}

/** Recognize a singleton symbol literal type (`'ok` or `(quote ok)`). */
export function xafIsSingletonTypeP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("quote"))) {
    return (al_equal(al_at(nd, 1n), "'") ? xafIsSymNode(xafItemNode(al_at(nd, 2n))) : null);
  } else if (al_eq(k, sym("list"))) {
    const items = al_at(nd, 1n);
    return (
      pairp(items)
        ? (
          pairp(tail(items))
            ? (
              (tail(tail(items)) === null)
                ? (
                  al_equal(xafSymLow(xafItemNode(head(items))), "quote")
                    ? xafIsSymNode(xafItemNode(head(tail(items))))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Check whether any item in a union type arm list is a singleton symbol literal type. */
export function xafItemsHaveSingletonTypeP(items: readonly (readonly unknown[])[]): boolean {
  return xafAnyP(items, ((it) => {
    return xafIsSingletonTypeP(xafItemNode(it));
  }));
}

/** Recognize built-in non-parameterized atomic base types valid as refinement bases. */
export function xafIsAtomicBaseTypeP(s: unknown): unknown {
  return (
    al_equal(s, "i64") ||
    (
      al_equal(s, "int") ||
      (
        al_equal(s, "fixnum") ||
        (
          al_equal(s, "f64") ||
          (
            al_equal(s, "float") ||
            (
              al_equal(s, "num") ||
              (
                al_equal(s, "number") ||
                (
                  al_equal(s, "str") ||
                  (
                    al_equal(s, "string") ||
                    (
                      al_equal(s, "bool") ||
                      (
                        al_equal(s, "boolean") ||
                        (
                          al_equal(s, "sym") ||
                          (
                            al_equal(s, "symbol") ||
                            (al_equal(s, "bytes") || (al_equal(s, "slice") || al_equal(s, "any")))
                          )
                        )
                      )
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

/** Recognize built-in parameterized type constructor heads (used to reject non-predicate type arguments). */
export function xafIsTypeCtorHeadP(s: unknown): unknown {
  return (
    al_equal(s, "?") ||
    (
      al_equal(s, "list") ||
      (
        al_equal(s, "vec") ||
        (
          al_equal(s, "vector") ||
          (
            al_equal(s, "pvec") ||
            (
              al_equal(s, "map") ||
              (
                al_equal(s, "record") ||
                (
                  al_equal(s, "!record") ||
                  (
                    al_equal(s, "pair") ||
                    (
                      al_equal(s, "tuple") ||
                      (
                        al_equal(s, "future") ||
                        (
                          al_equal(s, "fn") ||
                          (
                            al_equal(s, "function") ||
                            (
                              al_equal(s, "values") ||
                              (
                                al_equal(s, "pid") ||
                                (
                                  al_equal(s, "chan") ||
                                  (
                                    al_equal(s, "f64-vec") ||
                                    (
                                      al_equal(s, "i64-vec") ||
                                      (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Reject parameterized type constructors, keywords, and parameterized user types as refinement bases. */
export function xafIsRefinementBaseSymP(s: unknown, tmap: unknown): unknown {
  return (
    (!(s === null))
      ? (
        (al_len(s) > 0n)
          ? (
            (!(al_at(s, 0n) === 58n))
              ? (
                (!(al_at(s, 0n) === 33n))
                  ? (
                    (!(al_at(s, 0n) === 38n))
                      ? (
                        (!(al_equal(s, "or") ||
                          al_equal(s, "+") ||
                          al_equal(s, "-") ||
                          al_equal(s, "*") ||
                          al_truthy(xafIsTypeCtorHeadP(s)) ||
                          al_equal(s, "quote") ||
                          al_equal(s, "quasiquote") ||
                          al_equal(s, "unquote") ||
                          al_equal(s, "unquote-splicing") ||
                          al_equal(s, "struct") ||
                          al_equal(s, "defstruct") ||
                          al_equal(s, "data") ||
                          al_equal(s, "type") ||
                          al_equal(s, "module") ||
                          al_equal(s, "import") ||
                          al_equal(s, "trait") ||
                          al_equal(s, "impl") ||
                          al_equal(s, "->") ||
                          al_equal(s, "nil") ||
                          al_equal(s, "t") ||
                          al_equal(s, "_")))
                          ? (
                            ((!(tmap === null)) && tmap.has(s))
                              ? (() => {
                                const ent = (tmap.get(s) ?? null);
                                if (al_eq(ent, sym("nominal"))) {
                                  return true;
                                } else if (al_eq(ent, sym("nominal-param"))) {
                                  return null;
                                } else {
                                  return al_bool((al_len(al_at(ent, 0n)) === 0n));
                                }
                              })()
                              : true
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
      )
      : null
  );
}

/**
 * Disambiguate a Wave-T12 refinement type `(Base b p1 p2 ...)`: length >= 3, allowed base symbol,
 * non-nil symbol binder, and all predicate elements are non-empty pair expressions; unknown imported
 * heads additionally require the binder to occur in the predicates and reject type-constructor arms.
 */
export function xafIsRefinementTypeP(nd: unknown, tmap: unknown): unknown {
  return (
    al_eq(al_at(nd, 0n), sym("list"))
      ? (() => {
        const items = al_at(nd, 1n);
        return (
          pairp(items)
            ? (
              pairp(tail(items))
                ? (
                  pairp(tail(tail(items)))
                    ? (() => {
                      const base = xafItemNode(head(items));
                      const binder = xafItemNode(head(tail(items)));
                      const preds = tail(tail(items));
                      return (
                        al_truthy(xafIsSymNode(base))
                          ? (() => {
                            const bs = al_at(base, 2n);
                            return (
                              al_truthy(xafIsRefinementBaseSymP(bs, tmap))
                                ? (
                                  al_truthy(xafIsSymNode(binder))
                                    ? (() => {
                                      const bnm = al_at(binder, 2n);
                                      return (
                                        (!(al_equal(bnm, "nil")))
                                          ? (
                                            (!al_truthy(xafIsKwSymP(binder)))
                                              ? (
                                                al_truthy(xafAllP(preds, ((it) => {
                                                  const pnd = xafItemNode(it);
                                                  return (al_eq(al_at(pnd, 0n), sym("list")) && pairp(al_at(pnd, 1n)));
                                                })))
                                                  ? al_or(
                                                    xafIsAtomicBaseTypeP(bs),
                                                    () => (
                                                      ((!(tmap === null)) && tmap.has(bs))
                                                        ? true
                                                        : (
                                                          al_truthy(xafItemsMentionSym(preds, bnm))
                                                            ? xafAllP(preds, ((it) => {
                                                              const ph = xafListHeadLow(xafItemNode(it));
                                                              return (al_bool((ph === null)) || al_bool((!al_truthy(xafIsTypeCtorHeadP(ph)))));
                                                            }))
                                                            : null
                                                        )
                                                    )
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      );
                                    })()
                                    : null
                                )
                                : null
                            );
                          })()
                          : null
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

/** Check whether an untouched single-line CST node extends past the given column budget. */
export function xafNodeOverColP(nd: unknown, src: unknown, limit: unknown): unknown {
  const st = xafNodeStart(nd);
  return (
    (st >= 0n)
      ? (
        (!(src === null))
          ? (() => {
            const en = xafNodeEnd(nd);
            const col = xafNodeCol(nd);
            const nl = bytesFindByte(src, st, 10n);
            return (
              (al_bool((nl < 0n)) || al_bool((nl >= en))) &&
              al_bool((al_wrap((col + al_wrap((en - st)))) > limit))
            );
          })()
          : null
      )
      : null
  );
}

/** Return true when a parameterized type alias body can expose a type argument at top-level position. */
export function xafTypeAliasArgTopP(ebody: unknown, etps: unknown, ntmap: unknown): unknown {
  if (al_truthy(xafIsSymNode(ebody))) {
    return al_bool(etps.has(al_at(ebody, 2n)));
  } else if ((al_eq(al_at(ebody, 0n), sym("list")) && pairp(al_at(ebody, 1n)))) {
    const hd = xafItemNode(head(al_at(ebody, 1n)));
    if ((!al_truthy(xafIsSymNode(hd)))) {
      return null;
    } else {
      const hs = al_at(hd, 2n);
      return (
        al_equal(hs, "or") ||
        (
          al_bool((!al_truthy(xafIsBuiltinTypeNameP(hs)))) &&
          al_bool((!((!(ntmap === null)) && al_truthy(xafNominalEntryP((ntmap.get(hs) ?? null))))))
        )
      );
    }
  } else {
    return null;
  }
}

/**
 * True when a `!`-prefixed type argument names an effect variable declared by a header in this file
 * (`(struct (Router !e) ...)`) rather than a linear/unique `!Type` ownership marker.
 */
export function xafEvarSymP(s: unknown, evars: unknown): boolean {
  return (al_bool((!(evars === null))) && al_bool(evars.has(s)));
}

/**
 * Search a type annotation AST (resolving local and module-scoped `(type ...)` aliases safely
 * with cycle/DAG memoization) for any linear/unique `!Type` ownership marker.
 */
export function xafNodeHasBangTypeLoop(stk: unknown, allTmaps: unknown, hasExtImp: unknown, evars: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const fr = head(stk);
    const rem = tail(stk);
    const nd = al_at(fr, 0n);
    const tmap = al_at(fr, 1n);
    const tps = al_at(fr, 2n);
    const topP = al_at(fr, 3n);
    const k = al_at(nd, 0n);
    if (al_truthy(xafIsSymNode(nd))) {
      const s = al_at(nd, 2n);
      if (al_truthy(xafBangTypeSymP(s))) {
        if (al_truthy(xafEvarSymP(s, evars))) {
          return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
        } else {
          return true;
        }
      } else if (((!(tps === null)) && tps.has(s))) {
        return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
      } else if (((!(tmap === null)) && tmap.has(s))) {
        const ent = (tmap.get(s) ?? null);
        if ((al_truthy(xafNominalEntryP(ent)) || (al_len(al_at(ent, 0n)) > 0n))) {
          return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
        } else {
          const eowner = al_at(ent, 2n);
          const ckey = (al_str(al_len(eowner)) + ":" + eowner + ":" + al_at(ent, 3n));
          if (seen.has(ckey)) {
            return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
          } else {
            const ntmap = ((allTmaps === null) ? tmap : al_map_get_or(allTmaps, eowner, tmap));
            return xafNodeHasBangTypeLoop(cons([al_at(ent, 1n), ntmap, al_at(ent, 0n), topP], rem), allTmaps, hasExtImp, evars, mapPut(seen, ckey, true));
          }
        }
      } else if ((al_truthy(topP) && al_truthy(hasExtImp) && (!al_truthy(xafIsBuiltinTypeNameP(s))))) {
        return true;
      } else {
        return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
      }
    } else if (al_eq(k, sym("list"))) {
      const items = al_at(nd, 1n);
      if ((items === null)) {
        return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
      } else {
        const hdNd = xafItemNode(head(items));
        const args = tail(items);
        if ((!al_truthy(xafIsSymNode(hdNd)))) {
          return xafNodeHasBangTypeLoop(xafPushTypeItems(items, tmap, tps, null, rem), allTmaps, hasExtImp, evars, seen);
        } else {
          const hs = al_at(hdNd, 2n);
          if (al_truthy(xafBangTypeSymP(hs))) {
            return true;
          } else if ((al_equal(hs, "struct") ||
            al_equal(hs, "fn") ||
            al_equal(hs, "function") ||
            al_equal(hs, "quote"))) {
            return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
          } else if (al_truthy(xafIsRefinementTypeP(nd, tmap))) {
            return xafNodeHasBangTypeLoop(cons([hdNd, tmap, tps, topP], rem), allTmaps, hasExtImp, evars, seen);
          } else if (((!((!(tps === null)) && tps.has(hs))) && (!(tmap === null)) && tmap.has(hs))) {
            const ent = (tmap.get(hs) ?? null);
            if (al_truthy(xafNominalEntryP(ent))) {
              return xafNodeHasBangTypeLoop(xafPushTypeItems(args, tmap, tps, null, rem), allTmaps, hasExtImp, evars, seen);
            } else {
              const etps = al_at(ent, 0n);
              const ebody = al_at(ent, 1n);
              const eowner = al_at(ent, 2n);
              const ntmap = ((allTmaps === null) ? tmap : al_map_get_or(allTmaps, eowner, tmap));
              const argTop = (al_truthy(topP) ? xafTypeAliasArgTopP(ebody, etps, ntmap) : null);
              const rem1 = xafPushTypeItems(args, tmap, tps, argTop, rem);
              const ckey = (al_str(al_len(eowner)) + ":" + eowner + ":" + al_at(ent, 3n));
              if (seen.has(ckey)) {
                return xafNodeHasBangTypeLoop(rem1, allTmaps, hasExtImp, evars, seen);
              } else {
                return xafNodeHasBangTypeLoop(cons([ebody, ntmap, etps, topP], rem1), allTmaps, hasExtImp, evars, mapPut(seen, ckey, true));
              }
            }
          } else if ((al_truthy(topP) &&
            al_truthy(hasExtImp) &&
            (!((!(tps === null)) && tps.has(hs))) &&
            (!al_truthy(xafIsBuiltinTypeNameP(hs))))) {
            return true;
          } else {
            return xafNodeHasBangTypeLoop(xafPushTypeItems(args, tmap, tps, (al_equal(hs, "or") ? topP : null), rem), allTmaps, hasExtImp, evars, seen);
          }
        }
      }
    } else {
      return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen);
    }
  }
}

/** Walk the CST list spines to find uniqueness annotations or imports without a work cell per token. */
// local
function xafItemsHaveUqOrImpLoop(items: readonly (readonly unknown[])[], stack: readonly (readonly (readonly unknown[])[])[]): boolean {
  if ((items === null)) {
    return (pairp(stack) ? xafItemsHaveUqOrImpLoop(head(stack), tail(stack)) : null);
  } else {
    const nd = xafItemNode(head(items));
    const rest = tail(items);
    const kind = al_at(nd, 0n);
    if (al_eq(kind, sym("list"))) {
      const children = al_at(nd, 1n);
      if ((children === null)) {
        return xafItemsHaveUqOrImpLoop(rest, stack);
      } else if (al_equal(xafSymLow(xafItemNode(head(children))), "import")) {
        return true;
      } else {
        return xafItemsHaveUqOrImpLoop(children, ((rest === null) ? stack : cons(rest, stack)));
      }
    } else if ((al_eq(kind, sym("atom")) &&
      al_truthy(al_at(nd, 6n)) &&
      al_truthy((() => {
        const name = al_at(nd, 2n);
        return (
          al_bool((al_len(name) > 1n)) &&
          (al_bool((al_at(name, 0n) === 33n)) && al_bool((!al_truthy(xafCapSymP(name)))))
        );
      })()))) {
      return true;
    } else {
      return xafItemsHaveUqOrImpLoop(rest, stack);
    }
  }
}

/** Check whether a typed binding or parameter carries (directly or via `(type ...)` aliases) a unique `!Type` annotation. */
export function xafLhsIsUniqP(lhsNd: unknown, bmap: unknown): unknown {
  return (
    al_eq(al_at(lhsNd, 0n), sym("list"))
      ? (
        pairp(al_at(lhsNd, 1n))
          ? (
            pairp(tail(al_at(lhsNd, 1n)))
              ? (() => {
                const tmap = ((bmap === null) ? null : (bmap.get("__xaf_types__") ?? null));
                const allTmaps = ((bmap === null) ? null : (bmap.get("__xaf_mtypes__") ?? null));
                const fnTps = ((bmap === null) ? null : (bmap.get("__xaf_fn_tparams__") ?? null));
                const evars = ((bmap === null) ? null : (bmap.get("__xaf_evars__") ?? null));
                const hasExt = (
                  al_bool((!(bmap === null))) &&
                  al_bool((!(al_map_get_or(bmap, sym("__xaf_ext_imp__"), null) === null)))
                );
                return xafNodeHasBangTypeLoop([[xafItemNode(head(tail(al_at(lhsNd, 1n)))), tmap, fnTps, true]], allTmaps, hasExt, evars, new Map());
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Record function/lambda/bind parameter names (tagging unique `!Type` and Wave-T18 `&` borrow params like unique ones,
 * so no `->>` fold threads through them, and skipping `&rest`) in the lexical scope map.
 */
export function xafBindParamsMap(pitems: unknown, bmap: unknown): unknown {
  if ((pitems === null)) {
    return bmap;
  } else {
    const pn = xafItemNode(head(pitems));
    if (al_truthy(xafIsSymNode(pn))) {
      const s = al_at(pn, 2n);
      return xafBindParamsMap(tail(pitems), (al_equal(s, "&rest") ? bmap : mapPut(bmap, s, true)));
    } else if ((al_eq(al_at(pn, 0n), sym("list")) &&
      pairp(al_at(pn, 1n)) &&
      al_truthy(xafIsSymNode(xafItemNode(head(al_at(pn, 1n))))))) {
      const nm = al_at(xafItemNode(head(al_at(pn, 1n))), 2n);
      if (al_equal(nm, "&rest")) {
        return xafBindParamsMap(tail(pitems), bmap);
      } else {
        const tag = ((al_truthy(xafLhsIsUniqP(pn, bmap)) || al_truthy(xafT18cBorParamP(pn))) ? sym("uniq") : true);
        return xafBindParamsMap(tail(pitems), mapPut(bmap, nm, tag));
      }
    } else {
      return xafBindParamsMap(tail(pitems), bmap);
    }
  }
}

/** Record let-binding LHS names (tagging unique `!Type` bindings) in the lexical scope map. */
export function xafBindLetBndsMap(bitems: unknown, bmap: unknown): unknown {
  if ((bitems === null)) {
    return bmap;
  } else {
    const bnd = xafItemNode(head(bitems));
    const nm = xafBndLhsSym(bnd);
    if ((nm === null)) {
      return xafBindLetBndsMap(tail(bitems), bmap);
    } else {
      const lhsNd = xafItemNode(head(al_at(bnd, 1n)));
      const tag = (al_truthy(xafLhsIsUniqP(lhsNd, bmap)) ? sym("uniq") : true);
      return xafBindLetBndsMap(tail(bitems), mapPut(bmap, nm, tag));
    }
  }
}

/** Record let-binding LHS names as shadowed in the lexical scope map. */
export function xafBindBndsMap(bitems: unknown, bmap: unknown): unknown {
  if ((bitems === null)) {
    return bmap;
  } else {
    const nm = xafBndLhsSym(xafItemNode(head(bitems)));
    return xafBindBndsMap(tail(bitems), ((nm === null) ? bmap : mapPut(bmap, nm, true)));
  }
}

/** Filter blank-line entries out of trivia lists, retaining only actual comment entries. */
export function xafStripBlankTriv(triv: unknown, acc: unknown): unknown {
  if ((triv === null)) {
    return reverse(acc);
  } else if (al_eq(head(head(triv)), sym("cmt"))) {
    return xafStripBlankTriv(tail(triv), cons(head(triv), acc));
  } else {
    return xafStripBlankTriv(tail(triv), acc);
  }
}

/** Attach relocated comments to the front of a CST item's leading trivia so comments survive rewrites. */
export function xafPrependTrivToItem(extra: unknown, it: unknown): unknown {
  if ((extra === null)) {
    return it;
  } else {
    return xafMkItem(xafAppend(extra, xafItemTriv(it)), xafItemNode(it), xafItemEol(it));
  }
}

/** Collect both leading and EOL comments from an absorbed wrapper item for lossless relocation. */
export function xafItemExtraCmts(it: unknown): unknown {
  const lead = xafStripBlankTriv(xafItemTriv(it), null);
  const eol = xafItemEol(it);
  if ((al_len(eol) > 0n)) {
    return xafAppend(lead, [cons(sym("cmt"), eol)]);
  } else {
    return lead;
  }
}

/** Create a synthetic symbol CST item with no trivia for newly synthesized form heads. */
export function xafMkSymItem(name: unknown): unknown {
  return xafMkItem(null, [sym("atom"), name, stringDowncase(name), -1n, -1n, -1n, true], "");
}

/** Create a synthetic list CST node (start=-1) that will be formatted by the emitter. */
export function xafMkListNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n];
}

/** Create a synthetic type-position singleton `(or ...)` list node tagged for 88-column layout. */
export function xafMkTypeOrNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n, sym("type-or")];
}

/** Split a non-empty list into its leading prefix elements and its final element. */
export function xafSplitLastLoop<A>(xs: readonly A[], acc: readonly A[]): unknown {
  if ((tail(xs) === null)) {
    return [reverse(acc), head(xs)];
  } else {
    return xafSplitLastLoop(tail(xs), cons(head(xs), acc));
  }
}

/** Check whether a CST item carries any leading or end-of-line comments. */
export function xafItemHasCmtsP(it: readonly unknown[]): boolean {
  return (
    al_bool((!(xafStripBlankTriv(xafItemTriv(it), null) === null))) ||
    al_bool((al_len(xafItemEol(it)) > 0n))
  );
}

/** Check whether any item in a list carries comments that would be lost or reordered by a rewrite. */
export function xafItemsHaveCmtsP(items: readonly (readonly unknown[])[]): boolean {
  return xafAnyP(items, xafItemHasCmtsP);
}

/**
 * Match call (fn a1 ... ak target) or nested pure-arg (fn1 a... (fn2 b... target))
 * where target does not occur in intermediate args and comments will not be dropped/reordered.
 * Returns (values t step-pairs-list) in execution order, or (values nil nil).
 */
export function xafMatchThreadStep(nd: unknown, target: unknown, allowUnwrap: unknown, bound: unknown): unknown {
  if (((!(al_eq(al_at(nd, 0n), sym("list")))) || (!(xafStripBlankTriv(al_at(nd, 2n), null) === null)))) {
    return [null, null];
  } else {
    const items = al_at(nd, 1n);
    if (((items === null) || (tail(items) === null))) {
      return [null, null];
    } else {
      const hdIt = head(items);
      const hdNd = xafItemNode(hdIt);
      const hn = xafSymLow(hdNd);
      if (((hn === null) ||
        al_equal(hn, target) ||
        al_truthy(xafThreadBadHeadP(hn)) ||
        al_truthy(xafIsUserMacP(hn, bound)) ||
        al_truthy(xafHasKwArgP(tail(items))) ||
        al_truthy(xafItemHasCmtsP(hdIt)))) {
        return [null, null];
      } else {
        const [mid, lastIt] = xafSplitLastLoop(tail(items), null);
        const lastNd = xafItemNode(lastIt);
        if ((al_truthy(xafItemsMentionSym(mid, target)) ||
          al_truthy(xafItemsHaveUserMacCallP(mid, bound)) ||
          al_truthy(xafItemHasCmtsP(lastIt)))) {
          return [null, null];
        } else if ((al_truthy(xafIsSymNode(lastNd)) && al_equal(al_at(lastNd, 2n), target))) {
          const stepNd = ((mid === null) ? hdNd : xafMkListNode(cons(xafMkItem(null, hdNd, ""), mid), null));
          return [true, [cons(null, stepNd)]];
        } else if ((al_truthy(allowUnwrap) &&
          (!(al_equal(hn, "f64-vec-axpy"))) &&
          al_eq(al_at(lastNd, 0n), sym("list")) &&
          al_truthy(xafAllPureAtomsP(mid)) &&
          (!al_truthy(xafItemsHaveCmtsP(mid))))) {
          const [ok, innerPairs] = xafMatchThreadStep(lastNd, target, allowUnwrap, bound);
          if ((ok === null)) {
            return [null, null];
          } else {
            const stepNd = ((mid === null) ? hdNd : xafMkListNode(cons(xafMkItem(null, hdNd, ""), mid), null));
            return [true, xafAppend(innerPairs, [cons(null, stepNd)])];
          }
        } else {
          return [null, null];
        }
      }
    }
  }
}

/** Convert matched thread-step nodes into CST items, attaching absorbed leading and EOL comments. */
export function xafPairsToStepItems(pairs: unknown, leadCmts: unknown, tailEol: unknown, firstp: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const p = head(pairs);
    const extra = head(p);
    const nd = tail(p);
    const triv = (al_truthy(firstp) ? xafAppend(leadCmts, extra) : extra);
    const eol = ((tail(pairs) === null) ? tailEol : "");
    const it = xafMkItem(triv, nd, eol);
    return xafPairsToStepItems(tail(pairs), leadCmts, tailEol, null, cons(it, acc));
  }
}

/**
 * Walk bindings backwards from body to find longest sound thread-last suffix.
 * rbitems: reversed list of binding items (b_N, b_{N-1}, ...)
 * cur-step-items: accumulated step items (in forward order)
 * absorbed: number of bindings absorbed so far
 * Returns (values prefix-bitems-rev init-item steps-items absorbed-cnt)
 */
export function xafThreadSuffixLoop(rbitems: unknown, curVar: unknown, curStepItems: unknown, absorbed: unknown, allowUnwrap: unknown, bound: unknown): unknown {
  if ((rbitems === null)) {
    return [null, null, curStepItems, absorbed];
  } else {
    const bi = head(rbitems);
    const bnd = xafItemNode(bi);
    const vnm = xafBndPlainSym(bnd);
    if (((vnm === null) || (!(al_equal(vnm, curVar))))) {
      return [rbitems, null, curStepItems, absorbed];
    } else {
      const lhsIt = head(al_at(bnd, 1n));
      const rhsIt = xafBndRhsItem(bnd);
      const rhsNd = xafItemNode(rhsIt);
      const remRb = tail(rbitems);
      const bPre = xafAppend(xafStripBlankTriv(xafItemTriv(bi), null), xafItemExtraCmts(lhsIt));
      const bPost = xafAppend(xafStripBlankTriv(al_at(bnd, 2n), null), ((al_len(xafItemEol(bi)) > 0n) ? [cons(sym("cmt"), xafItemEol(bi))] : null));
      const stepsPost = (
        (pairp(curStepItems) && (!(bPost === null)))
          ? cons(xafPrependTrivToItem(bPost, head(curStepItems)), tail(curStepItems))
          : curStepItems
      );
      if ((remRb === null)) {
        return [null, xafPrependTrivToItem(bPre, rhsIt), stepsPost, al_wrap((absorbed + 1n))];
      } else {
        const prevBnd = xafItemNode(head(remRb));
        const prevVar = xafBndPlainSym(prevBnd);
        if ((prevVar === null)) {
          return [remRb, xafPrependTrivToItem(bPre, rhsIt), stepsPost, al_wrap((absorbed + 1n))];
        } else {
          const [ok, stPairs] = xafMatchThreadStep(rhsNd, prevVar, allowUnwrap, bound);
          if (((ok === null) ||
            ((!(al_equal(prevVar, curVar))) &&
              (al_truthy(xafItemsMentionSym(stepsPost, prevVar)) ||
                al_truthy(xafItemsHaveUserMacCallP(stepsPost, bound)))))) {
            return [remRb, xafPrependTrivToItem(bPre, rhsIt), stepsPost, al_wrap((absorbed + 1n))];
          } else {
            const lead = xafAppend(bPre, xafStripBlankTriv(xafItemTriv(rhsIt), null));
            const newIts = xafPairsToStepItems(stPairs, lead, xafItemEol(rhsIt), true, null);
            return xafThreadSuffixLoop(remRb, prevVar, xafAppend(newIts, stepsPost), al_wrap((absorbed + 1n)), allowUnwrap, bound);
          }
        }
      }
    }
  }
}

/**
 * Return the peelable leaf symbol key if an initial call peels safely to a non-unique symbol
 * without reordering side effects, borrows, or comments; otherwise nil.
 */
export function xafPeelLeafSafeSym(nd: unknown, bound: unknown): unknown {
  if (al_truthy(xafIsSymNode(nd))) {
    const s = al_at(nd, 2n);
    if (al_eq((bound.get(s) ?? null), sym("uniq"))) {
      return null;
    } else {
      return s;
    }
  } else if ((al_eq(al_at(nd, 0n), sym("list")) &&
    (xafStripBlankTriv(al_at(nd, 2n), null) === null) &&
    pairp(al_at(nd, 1n)) &&
    pairp(tail(al_at(nd, 1n))))) {
    const items = al_at(nd, 1n);
    const hdIt = head(items);
    const hn = xafSymLow(xafItemNode(hdIt));
    if (((hn === null) ||
      al_equal(hn, "f64-vec-axpy") ||
      al_truthy(xafThreadBadHeadP(hn)) ||
      al_truthy(xafIsUserMacP(hn, bound)) ||
      al_truthy(xafHasKwArgP(tail(items))) ||
      al_truthy(xafItemHasCmtsP(hdIt)))) {
      return null;
    } else {
      const [mid, lastIt] = xafSplitLastLoop(tail(items), null);
      if ((al_truthy(xafAllPureAtomsP(mid)) &&
        (!al_truthy(xafItemsHaveCmtsP(mid))) &&
        (!al_truthy(xafItemHasCmtsP(lastIt))))) {
        const leaf = xafPeelLeafSafeSym(xafItemNode(lastIt), bound);
        if (((!(leaf === null)) && (!(al_truthy(xafItemsMentionSym(mid, leaf)))))) {
          return leaf;
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/**
 * Optionally peel init-item = (fn a1 ... ak init0) -> init0 + (fn a1 ... ak)
 * recursively while evaluation order, borrow/consume order, comment order, and !T uniqueness are preserved.
 */
export function xafMaybePeelInit(initIt: unknown, steps: unknown, bound: unknown, allowNested: unknown): unknown {
  const nd = xafItemNode(initIt);
  if (((!(al_eq(al_at(nd, 0n), sym("list")))) || (!(xafStripBlankTriv(al_at(nd, 2n), null) === null)))) {
    return [initIt, steps];
  } else {
    const items = al_at(nd, 1n);
    if (((items === null) || (tail(items) === null))) {
      return [initIt, steps];
    } else {
      const hdIt = head(items);
      const hdNd = xafItemNode(hdIt);
      const hn = xafSymLow(hdNd);
      if (((hn === null) ||
        al_equal(hn, "f64-vec-axpy") ||
        al_truthy(xafThreadBadHeadP(hn)) ||
        al_truthy(xafIsUserMacP(hn, bound)) ||
        al_truthy(xafHasKwArgP(tail(items))) ||
        al_truthy(xafItemHasCmtsP(hdIt)))) {
        return [initIt, steps];
      } else {
        const [mid, lastIt] = xafSplitLastLoop(tail(items), null);
        const lastNd = xafItemNode(lastIt);
        const okSym = (
          al_truthy(xafIsSymNode(lastNd))
            ? (
              al_bool((!(al_eq((bound.get(al_at(lastNd, 2n)) ?? null), sym("uniq"))))) &&
              (
                al_bool((!(al_truthy(xafItemsMentionSym(mid, al_at(lastNd, 2n)))))) &&
                al_bool((!(al_truthy(xafItemsHaveUserMacCallP(mid, bound)))))
              )
            )
            : null
        );
        const nestLeaf = (
          (al_truthy(allowNested) &&
            al_eq(al_at(lastNd, 0n), sym("list")) &&
            al_truthy(xafAllPureAtomsP(mid)))
            ? xafPeelLeafSafeSym(lastNd, bound)
            : null
        );
        const okNest = (al_bool((!(nestLeaf === null))) && al_bool((!(al_truthy(xafItemsMentionSym(mid, nestLeaf))))));
        if (((al_truthy(okSym) || al_truthy(okNest)) &&
          (!al_truthy(xafItemHasCmtsP(lastIt))) &&
          (!al_truthy(xafItemsHaveCmtsP(mid))))) {
          const initCmts = xafStripBlankTriv(xafItemTriv(initIt), null);
          const stNd = ((mid === null) ? hdNd : xafMkListNode(cons(xafMkItem(null, hdNd, ""), mid), null));
          const stIt = xafMkItem(null, stNd, xafItemEol(initIt));
          const newInit = xafMkItem(initCmts, lastNd, "");
          return xafMaybePeelInit(newInit, cons(stIt, steps), bound, allowNested);
        } else {
          return [initIt, steps];
        }
      }
    }
  }
}

/**
 * Match body against last-var: either a normal call (fn ... last-var) OR an existing (->> init s1 ...)
 * where init is last-var (or matches last-var) and last-var does not occur in s1...
 */
export function xafMatchThreadBody(bodyIt: unknown, lastVar: unknown, allowUnwrap: unknown, bound: unknown): unknown {
  const bnd = xafItemNode(bodyIt);
  if ((al_equal(xafListHeadLow(bnd), "->>") &&
    pairp(tail(al_at(bnd, 1n))) &&
    (!(al_truthy(xafItemHasCmtsP(head(al_at(bnd, 1n)))))))) {
    const args = tail(al_at(bnd, 1n));
    const initIt = head(args);
    const initNd = xafItemNode(initIt);
    const steps = tail(args);
    const blead = xafStripBlankTriv(xafItemTriv(bodyIt), null);
    const beol = ((al_len(xafItemEol(bodyIt)) > 0n) ? [cons(sym("cmt"), xafItemEol(bodyIt))] : null);
    const btr = xafAppend(xafStripBlankTriv(al_at(bnd, 2n), null), beol);
    if ((al_truthy(xafItemsMentionSym(steps, lastVar)) ||
      al_truthy(xafItemsHaveUserMacCallP(steps, bound)))) {
      return [null, null, null];
    } else if ((al_truthy(xafIsSymNode(initNd)) && al_equal(al_at(initNd, 2n), lastVar) && pairp(steps))) {
      const icmts = xafAppend(blead, xafItemExtraCmts(initIt));
      const steps2 = cons(xafPrependTrivToItem(icmts, head(steps)), tail(steps));
      return [true, steps2, btr];
    } else {
      const [ok, bpairs] = xafMatchThreadStep(initNd, lastVar, allowUnwrap, bound);
      if ((ok === null)) {
        return [null, null, null];
      } else {
        const ilead = xafAppend(blead, xafStripBlankTriv(xafItemTriv(initIt), null));
        const psteps = xafPairsToStepItems(bpairs, ilead, xafItemEol(initIt), true, null);
        return [true, xafAppend(psteps, steps), btr];
      }
    }
  } else {
    const [ok, bpairs] = xafMatchThreadStep(bnd, lastVar, allowUnwrap, bound);
    if ((ok === null)) {
      return [null, null, null];
    } else {
      const blead = xafStripBlankTriv(xafItemTriv(bodyIt), null);
      const firstSteps = xafPairsToStepItems(bpairs, blead, xafItemEol(bodyIt), true, null);
      return [true, firstSteps, null];
    }
  }
}

/**
 * Try turning suffix of (let* bnds-it body-it) into (->> ...)
 * Requires >= 2 chained bindings (i.e. >= 3 expressions) so trivial 1-let stays readable.
 */
export function xafTryThreadLetstar(hdIt: unknown, bndsIt: unknown, bodyIt: unknown, trail: unknown, bound: unknown): unknown {
  if (bound.has("->>")) {
    return [null, null];
  } else {
    const bndsNd = xafItemNode(bndsIt);
    const bitems = al_at(bndsNd, 1n);
    const allowUnwrap = al_bool(((bound.get("__xaf_uq_file__") ?? null) === null));
    if (((bitems === null) || (tail(bitems) === null))) {
      return [null, null];
    } else {
      const rbitems = reverse(bitems);
      const lastBnd = xafItemNode(head(rbitems));
      const lastVar = xafBndPlainSym(lastBnd);
      if ((lastVar === null)) {
        return [null, null];
      } else {
        const [ok, firstSteps0, btrail] = xafMatchThreadBody(bodyIt, lastVar, allowUnwrap, bound);
        if ((ok === null)) {
          return [null, null];
        } else {
          const bAfter = xafAppend(xafStripBlankTriv(al_at(bndsNd, 2n), null), ((al_len(xafItemEol(bndsIt)) > 0n) ? [cons(sym("cmt"), xafItemEol(bndsIt))] : null));
          const firstSteps = (
            (pairp(firstSteps0) && (!(bAfter === null)))
              ? cons(xafPrependTrivToItem(bAfter, head(firstSteps0)), tail(firstSteps0))
              : firstSteps0
          );
          const [remRb, initIt, steps, absorbed] = xafThreadSuffixLoop(rbitems, lastVar, firstSteps, 0n, allowUnwrap, bound);
          if ((absorbed < 2n)) {
            return [null, null];
          } else {
            const hdCmts = xafAppend(xafItemExtraCmts(hdIt), xafStripBlankTriv(xafItemTriv(bndsIt), null));
            const pfx = reverse(remRb);
            const initBound = xafBindLetBndsMap(pfx, bound);
            if ((initBound.has("->>") || ((!(pfx === null)) && (!(tail(pfx) === null)) && bound.has("let*")))) {
              return [null, null];
            } else {
              const [init2, steps2] = xafMaybePeelInit(initIt, steps, initBound, allowUnwrap);
              const init3 = (((pfx === null) && (!(hdCmts === null))) ? xafPrependTrivToItem(hdCmts, init2) : init2);
              const thNd = xafMkListNode(cons(xafMkSymItem("->>"), cons(init3, steps2)), xafAppend(btrail, trail));
              if ((pfx === null)) {
                return [true, thNd];
              } else {
                const hdSym = ((tail(pfx) === null) ? "let" : "let*");
                const pfx2 = ((hdCmts === null) ? pfx : cons(xafPrependTrivToItem(hdCmts, head(pfx)), tail(pfx)));
                return [true, xafMkListNode([xafMkSymItem(hdSym), xafMkItem(null, xafMkListNode(pfx2, null), ""), xafMkItem(null, thNd, "")], null)];
              }
            }
          }
        }
      }
    }
  }
}

/** Push CST item child nodes at `depth` onto the explicit depth-check worklist. */
// local
function xafDepthPushItems(items: readonly (readonly unknown[])[], depth: bigint, stk: readonly [unknown, unknown][]): readonly [unknown, unknown][] {
  if ((items === null)) {
    return stk;
  } else {
    return xafDepthPushItems(tail(items), depth, cons(cons(xafItemNode(head(items)), depth), stk));
  }
}

/** Explicit-stack O(1)-call-stack check returning true when any CST list, vec, dot, or quote nests deeper than `limit`. */
// local
function xafDepthGtLoop(stk: readonly [unknown, unknown][], limit: bigint): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const fr = head(stk);
    const nd = head(fr);
    const d = tail(fr);
    const rem = tail(stk);
    const k = al_at(nd, 0n);
    if ((d > limit)) {
      return true;
    } else if ((al_eq(k, sym("list")) || al_eq(k, sym("vec")))) {
      return xafDepthGtLoop(xafDepthPushItems(al_at(nd, 1n), al_wrap((d + 1n)), rem), limit);
    } else if (al_eq(k, sym("dot"))) {
      return xafDepthGtLoop(cons(
        cons(xafItemNode(al_at(nd, 2n)), al_wrap((d + 1n))),
        xafDepthPushItems(al_at(nd, 1n), al_wrap((d + 1n)), rem)
      ), limit);
    } else if (al_eq(k, sym("quote"))) {
      return xafDepthGtLoop(cons(cons(xafItemNode(al_at(nd, 2n)), al_wrap((d + 1n))), rem), limit);
    } else {
      return xafDepthGtLoop(rem, limit);
    }
  }
}

/** Return true when CST node `nd` exceeds safe recursive transform depth `limit` without using call-stack frames. */
export function xafNodeDepthGtP(nd: readonly unknown[], limit: bigint): boolean {
  return xafDepthGtLoop([cons(nd, 0n)], limit);
}

/**
 * Transform A: Flatten nested (let ...) / (let* ...) into a single (let* ...) in O(N) time.
 * Accumulates merged bindings in reverse (`racc-bnds`) and preserves every comment in exact source order.
 */
export function xafFlattenLetLoop(curNd: unknown, raccBnds: unknown, accTrail: unknown, anyMerged: unknown, bound: unknown): unknown {
  const items = al_at(curNd, 1n);
  const body = tail(tail(items));
  if (((anyMerged === null) &&
    ((body === null) ||
      (!(tail(body) === null)) ||
      al_truthy((() => {
        const b0Hn = xafListHeadLow(xafItemNode(head(body)));
        return al_bool((!(al_equal(b0Hn, "let") || al_equal(b0Hn, "let*"))));
      })())))) {
    return [null, curNd];
  } else {
    const hdIt = head(items);
    const hn = xafSymLow(xafItemNode(hdIt));
    const bndsIt = head(tail(items));
    const bndsNd = xafItemNode(bndsIt);
    const curTrail = xafStripBlankTriv(al_at(curNd, 2n), null);
    if (((!(al_eq(al_at(bndsNd, 0n), sym("list")))) ||
      (body === null) ||
      (!(al_truthy(xafAllBndsValidP(al_at(bndsNd, 1n))))))) {
      return [null, curNd];
    } else {
      const bitems = al_at(bndsNd, 1n);
      const isLet = al_equal(hn, "let");
      const seqOk = (al_truthy(isLet) ? xafParLetSeqSafeP(bitems, bound) : true);
      if (((anyMerged === null) && (!al_truthy(seqOk)))) {
        return [null, curNd];
      } else {
        const preBnds = xafAppend(xafItemExtraCmts(hdIt), xafStripBlankTriv(xafItemTriv(bndsIt), null));
        const bitems2 = (
          (pairp(bitems) && (!(preBnds === null)))
            ? cons(xafPrependTrivToItem(preBnds, head(bitems)), tail(bitems))
            : bitems
        );
        const nacc = xafRevAppend(bitems2, raccBnds);
        const afterBnds0 = xafAppend(((bitems === null) ? preBnds : null), xafStripBlankTriv(al_at(bndsNd, 2n), null));
        const afterBnds = (
          (al_len(xafItemEol(bndsIt)) > 0n)
            ? xafAppend(afterBnds0, [cons(sym("cmt"), xafItemEol(bndsIt))])
            : afterBnds0
        );
        const ntrail = xafAppend(curTrail, accTrail);
        if ((tail(body) === null)) {
          const b0It = head(body);
          const b0Nd = xafItemNode(b0It);
          const b0Hn = xafListHeadLow(b0Nd);
          if (((al_equal(b0Hn, "let") || al_equal(b0Hn, "let*")) &&
            (xafListLen(al_at(b0Nd, 1n)) >= 3n) &&
            al_truthy((() => {
              const ib = xafItemNode(head(tail(al_at(b0Nd, 1n))));
              return (
                al_eq(al_at(ib, 0n), sym("list"))
                  ? (
                    al_truthy(xafAllBndsValidP(al_at(ib, 1n)))
                      ? (al_equal(b0Hn, "let*") ? true : xafParLetSeqSafeP(al_at(ib, 1n), bound))
                      : null
                  )
                  : null
              );
            })()))) {
            const b0Lead = xafAppend(afterBnds, xafStripBlankTriv(xafItemTriv(b0It), null));
            const b0Eol = ((al_len(xafItemEol(b0It)) > 0n) ? [cons(sym("cmt"), xafItemEol(b0It))] : null);
            const iitems = al_at(b0Nd, 1n);
            const ihdIt = xafPrependTrivToItem(b0Lead, head(iitems));
            const nextNd = xafMkListNode(cons(ihdIt, tail(iitems)), al_at(b0Nd, 2n));
            return xafFlattenLetLoop(nextNd, nacc, xafAppend(b0Eol, ntrail), true, bound);
          } else if (al_truthy(anyMerged)) {
            const body2 = ((afterBnds === null) ? body : cons(xafPrependTrivToItem(afterBnds, head(body)), tail(body)));
            return [true, xafMkListNode(cons(xafMkSymItem("let*"), cons(xafMkItem(null, xafMkListNode(reverse(nacc), null), ""), body2)), ntrail)];
          } else {
            return [null, curNd];
          }
        } else if (al_truthy(anyMerged)) {
          const body2 = ((afterBnds === null) ? body : cons(xafPrependTrivToItem(afterBnds, head(body)), tail(body)));
          return [true, xafMkListNode(cons(xafMkSymItem("let*"), cons(xafMkItem(null, xafMkListNode(reverse(nacc), null), ""), body2)), ntrail)];
        } else {
          return [null, curNd];
        }
      }
    }
  }
}

/**
 * Transform C: Nested else-if chains -> (cond ...)
 * Reject `t`/`else`/`otherwise` as `if` tests when building `cond` so default clauses aren't misread.
 */
export function xafCondTestSafeP(tstNd: unknown): unknown {
  const low = xafSymLow(tstNd);
  return al_bool((!(al_equal(low, "t") || al_equal(low, "else") || al_equal(low, "otherwise"))));
}

/** Flatten a right-nested chain of 3-arg `if` forms (and trailing `cond`) into `cond` clauses while preserving comments. */
export function xafCollectElseifLoop(curNd: unknown, accCls: unknown, accTrail: unknown): unknown {
  const hn = xafListHeadLow(curNd);
  if ((al_equal(hn, "if") && (xafListLen(al_at(curNd, 1n)) === 4n))) {
    const items = al_at(curNd, 1n);
    const hdIt = head(items);
    const tstIt = head(tail(items));
    const thnIt = nth(2n, items);
    const elsIt = nth(3n, items);
    if ((!al_truthy(xafCondTestSafeP(xafItemNode(tstIt))))) {
      return [reverse(accCls), xafMkItem(null, curNd, ""), accTrail];
    } else {
      const clLead = xafAppend(xafItemExtraCmts(hdIt), xafStripBlankTriv(xafItemTriv(tstIt), null));
      const clNd = xafMkListNode([xafMkItem(null, xafItemNode(tstIt), xafItemEol(tstIt)), thnIt], null);
      const clIt = xafMkItem(clLead, clNd, "");
      const elsCmts = xafStripBlankTriv(xafItemTriv(elsIt), null);
      const elsEol = ((al_len(xafItemEol(elsIt)) > 0n) ? [cons(sym("cmt"), xafItemEol(elsIt))] : null);
      const elsNd = xafItemNode(elsIt);
      const curTr = xafStripBlankTriv(al_at(curNd, 2n), null);
      const ntrail = xafAppend(curTr, accTrail);
      if ((al_equal(xafListHeadLow(elsNd), "if") &&
        (xafListLen(al_at(elsNd, 1n)) === 4n) &&
        al_truthy(xafCondTestSafeP(xafItemNode(head(tail(al_at(elsNd, 1n)))))))) {
        const eitems = al_at(elsNd, 1n);
        const ehd = xafPrependTrivToItem(elsCmts, head(eitems));
        const nxt = xafMkListNode(cons(ehd, tail(eitems)), al_at(elsNd, 2n));
        return xafCollectElseifLoop(nxt, cons(clIt, accCls), xafAppend(elsEol, ntrail));
      } else if ((al_equal(xafListHeadLow(elsNd), "cond") && pairp(tail(al_at(elsNd, 1n))))) {
        const icls = tail(al_at(elsNd, 1n));
        const ihdCmts = xafAppend(elsCmts, xafItemExtraCmts(head(al_at(elsNd, 1n))));
        const icls2 = ((ihdCmts === null) ? icls : cons(xafPrependTrivToItem(ihdCmts, head(icls)), tail(icls)));
        const allCls = xafAppend(reverse(cons(clIt, accCls)), icls2);
        const innerTr = xafStripBlankTriv(al_at(elsNd, 2n), null);
        return [allCls, null, xafAppend(innerTr, xafAppend(elsEol, ntrail))];
      } else {
        return [reverse(cons(clIt, accCls)), elsIt, ntrail];
      }
    }
  } else {
    return [reverse(accCls), xafMkItem(null, curNd, ""), accTrail];
  }
}

/** Transform C: rewrite nested else-if chains into `(cond ...)` when `t` and `cond` are unshadowed. */
export function xafTryElseifToCond(nd: unknown, bound: unknown): unknown {
  if ((bound.has("t") || bound.has("cond"))) {
    return [null, nd];
  } else {
    const items = al_at(nd, 1n);
    if ((!(xafListLen(items) === 4n))) {
      return [null, nd];
    } else {
      const elsNd = xafItemNode(nth(3n, items));
      const ehn = xafListHeadLow(elsNd);
      if (((al_equal(ehn, "if") && (xafListLen(al_at(elsNd, 1n)) === 4n)) ||
        (al_equal(ehn, "cond") && pairp(tail(al_at(elsNd, 1n)))))) {
        const [cls, lastEls, trail] = xafCollectElseifLoop(nd, null, null);
        if (((cls === null) || ((!(lastEls === null)) && (tail(cls) === null)))) {
          return [null, nd];
        } else {
          const allCls = (
            (lastEls === null)
              ? cls
              : (() => {
                const tCl = xafMkItem(xafStripBlankTriv(xafItemTriv(lastEls), null), xafMkListNode([xafMkSymItem("t"), xafMkItem(null, xafItemNode(lastEls), xafItemEol(lastEls))], null), "");
                return xafAppend(cls, [tCl]);
              })()
          );
          return [true, xafMkListNode(cons(xafMkSymItem("cond"), allCls), trail)];
        }
      } else {
        return [null, nd];
      }
    }
  }
}

/**
 * Transform D: (if c1 (if c2 body alt) alt) -> (if (and c1 c2) body alt)
 * Check that an existing `(and ...)` test has no inner wrapper comments blocking argument splicing.
 */
export function xafAndSpliceOkP(nd: unknown): unknown {
  if ((al_equal(xafListHeadLow(nd), "and") && pairp(tail(al_at(nd, 1n))))) {
    return (
      al_bool((!(al_truthy(xafItemHasCmtsP(head(al_at(nd, 1n))))))) &&
      al_bool((xafStripBlankTriv(al_at(nd, 2n), null) === null))
    );
  } else {
    return true;
  }
}

/** Extract the operand list of an `(and ...)` node, or wrap a non-`and` test as a singleton list. */
export function xafAndParts(nd: unknown): unknown {
  if ((al_equal(xafListHeadLow(nd), "and") && pairp(tail(al_at(nd, 1n))))) {
    return tail(al_at(nd, 1n));
  } else {
    return [xafMkItem(null, nd, "")];
  }
}

/** Transform D: collapse `(if c1 (if c2 body alt) alt)` with identical pure-literal `alt` into `(if (and c1 c2) body alt)`. */
export function xafTryThenGuard(nd: unknown, bound: unknown): unknown {
  if (bound.has("and")) {
    return [null, nd];
  } else {
    const items = al_at(nd, 1n);
    if ((!(xafListLen(items) === 4n))) {
      return [null, nd];
    } else {
      const hd1It = head(items);
      const tst1It = head(tail(items));
      const thn1It = nth(2n, items);
      const els1It = nth(3n, items);
      const thn1Nd = xafItemNode(thn1It);
      const els1Nd = xafItemNode(els1It);
      if ((al_equal(xafListHeadLow(thn1Nd), "if") &&
        (xafListLen(al_at(thn1Nd, 1n)) === 4n) &&
        al_truthy(xafPureLiteralP(els1Nd)) &&
        al_truthy(xafNodeStructEq(els1Nd, xafItemNode(nth(3n, al_at(thn1Nd, 1n))))))) {
        const titems = al_at(thn1Nd, 1n);
        const hd2It = head(titems);
        const tst2It = head(tail(titems));
        const bodyIt = nth(2n, titems);
        const els2It = nth(3n, titems);
        if ((al_truthy(xafItemHasCmtsP(hd1It)) ||
          al_truthy(xafItemHasCmtsP(hd2It)) ||
          (al_len(xafItemEol(tst1It)) > 0n) ||
          (al_len(xafItemEol(tst2It)) > 0n) ||
          (al_len(xafItemEol(thn1It)) > 0n) ||
          al_truthy(xafItemHasCmtsP(els2It)) ||
          (!(xafStripBlankTriv(al_at(thn1Nd, 2n), null) === null)) ||
          (!al_truthy(xafAndSpliceOkP(xafItemNode(tst1It)))) ||
          (!al_truthy(xafAndSpliceOkP(xafItemNode(tst2It)))))) {
          return [null, nd];
        } else {
          const p1 = xafAndParts(xafItemNode(tst1It));
          const p2 = xafAndParts(xafItemNode(tst2It));
          const andNd = xafMkListNode(cons(xafMkSymItem("and"), xafAppend(p1, p2)), null);
          const cmts = xafAppend(xafStripBlankTriv(xafItemTriv(tst1It), null), xafAppend(xafStripBlankTriv(xafItemTriv(thn1It), null), xafStripBlankTriv(xafItemTriv(tst2It), null)));
          return [true, xafMkListNode([xafMkSymItem("if"), xafMkItem(cmts, andNd, ""), bodyIt, els1It], al_at(nd, 2n))];
        }
      } else {
        return [null, nd];
      }
    }
  }
}

/** True for an exact Wave-T18 borrow head name, never a prefix (`&rest` is not a borrow). */
export function xafT18cBorNameP(s: unknown): boolean {
  return (
    stringp(s)
      ? (() => {
        const l = stringDowncase(s);
        return (
          al_equal(l, "&vec") ||
          (
            al_equal(l, "&map") ||
            (
              al_equal(l, "&record") ||
              (
                al_equal(l, "&strbuf") ||
                (
                  al_equal(l, "&i64-vec") ||
                  (
                    al_equal(l, "&f64-vec") ||
                    (al_equal(l, "&f32-vec") || (al_equal(l, "&i32-vec") || al_equal(l, "&u8-vec")))
                  )
                )
              )
            )
          )
        );
      })()
      : null
  );
}

/** True when a `(name Type ...)` parameter node's type is a borrow type (`&strbuf` or `(&vec T)`). */
export function xafT18cBorParamP(pn: unknown): boolean {
  return (
    al_eq(al_at(pn, 0n), sym("list"))
      ? (
        pairp(al_at(pn, 1n))
          ? (
            pairp(tail(al_at(pn, 1n)))
              ? (() => {
                const tn = xafItemNode(head(tail(al_at(pn, 1n))));
                if (al_truthy(xafIsSymNode(tn))) {
                  return xafT18cBorNameP(al_at(tn, 2n));
                } else if ((al_eq(al_at(tn, 0n), sym("list")) &&
                  pairp(al_at(tn, 1n)) &&
                  al_truthy(xafIsSymNode(xafItemNode(head(al_at(tn, 1n))))))) {
                  return xafT18cBorNameP(al_at(xafItemNode(head(al_at(tn, 1n))), 2n));
                } else {
                  return null;
                }
              })()
              : null
          )
          : null
      )
      : null
  );
}

