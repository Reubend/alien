// [Alien pure view (ts) | 280 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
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

/**
 * Lowercased head name of a record type form (`"record"`, `"!record"` or the Wave-T18 borrow `"&record"`), else nil, so callers can test a raw
 * annotation without parsing it.
 */
export function xaRecHeadName(typ: unknown): unknown {
  if ((pairp(typ) && symbolp(head(typ)) && (!(head(typ) === null)))) {
    const s = stringDowncase(al_str(head(typ)));
    if ((al_equal(s, "record") || al_equal(s, "!record") || al_equal(s, "&record"))) {
      return s;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when a raw type annotation is a `(record ...)`, `(!record ...)` or `(&record ...)` form. */
export function xaRecTypeP(typ: unknown): unknown {
  return al_bool((!(xaRecHeadName(typ) === null)));
}

/** True when a raw type annotation is the unique (FBIP) record form `(!record ...)`. */
export function xaRecUniqueP(typ: unknown): unknown {
  return al_equal(xaRecHeadName(typ), "!record");
}

/**
 * True for every byte a record key may carry: printable, and none of the reader's delimiters, so a key always
 * survives the canonical `format-sexp` round trip unchanged.
 */
export function xaRecKeyByteOkP(c: unknown): unknown {
  return (
    al_bool((c > 32n)) &&
    (
      al_bool((c < 127n)) &&
      (
        al_bool((!(al_equal(c, 40n)))) &&
        (
          al_bool((!(al_equal(c, 41n)))) &&
          (
            al_bool((!(al_equal(c, 124n)))) &&
            (
              al_bool((!(al_equal(c, 34n)))) &&
              (
                al_bool((!(al_equal(c, 39n)))) &&
                (
                  al_bool((!(al_equal(c, 59n)))) &&
                  (al_bool((!(al_equal(c, 96n)))) && al_bool((!(al_equal(c, 92n)))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Scans the bytes of a key name from index `i`, failing on the first byte `xa-rec-key-byte-ok-p` rejects. */
export function xaRecKeyCharsOkP(s: unknown, i: unknown): unknown {
  if ((i >= al_len(s))) {
    return true;
  } else if (al_truthy(xaRecKeyByteOkP(al_at(s, i)))) {
    return xaRecKeyCharsOkP(s, (i + 1n));
  } else {
    return null;
  }
}

/**
 * Print name of a keyword symbol usable as a record key (`:host`), else nil. The reader already folded the
 * case, so the name is the exact runtime key.
 */
export function xaRecKwName(x: unknown): unknown {
  if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    const s = al_str(x);
    if (((al_len(s) >= 2n) && al_equal(al_at(s, 0n), 58n) && al_truthy(xaRecKeyCharsOkP(s, 1n)))) {
      return s;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when symbol `x` is spelled `nm` (case-insensitively), used for the `&open` and `:opt` markers. */
export function xaRecSymIsP(x: unknown, nm: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), nm)));
}

/**
 * Byte-wise lexicographic `<` on strings, the canonical field order (no string comparison builtin exists in
 * Stage-0).
 */
export function xaRecStrLt(a: unknown, b: unknown): unknown {
  return xaRecStrLtAt(a, b, 0n);
}

/** Worker of `xa-rec-str-lt` comparing from byte `i`. */
export function xaRecStrLtAt(a: unknown, b: unknown, i: unknown): unknown {
  if ((i >= al_len(b))) {
    return null;
  } else if ((i >= al_len(a))) {
    return true;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xaRecStrLtAt(a, b, (i + 1n));
  }
}

/** Inserts field `f` (`(key req rawT)`) into the key-sorted field list `xs`, rebuilding the prefix in `pre`. */
export function xaRecInsertField(f: unknown, xs: unknown, pre: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(pre, [f]);
  } else if (al_truthy(xaRecStrLt(head(f), head(head(xs))))) {
    return xaRevPrepend(pre, cons(f, xs));
  } else {
    return xaRecInsertField(f, tail(xs), cons(head(xs), pre));
  }
}

/** Raises the malformed-field diagnostic of Section 4.8 for record field item `it`. */
export function xaRecMalformed(it: unknown): unknown {
  throw new Error(("Type error: malformed record field " + (formatSexp(it) + ", expected (:key T) or (:key :opt T)")));
}

/** Parses one field item into `(key req rawT)`, rejecting malformed shapes and non-keyword keys. */
export function xaRecParseField(it: unknown): unknown {
  if (((pairp(it) === null) || (xaProperListP(it) === null))) {
    return xaRecMalformed(it);
  } else {
    const n = xaListLen(it);
    const k = head(it);
    if (((!(al_equal(n, 2n))) && (!(al_equal(n, 3n) && al_truthy(xaRecSymIsP(nth(1n, it), ":opt")))))) {
      return xaRecMalformed(it);
    } else if ((xaRecKwName(k) === null)) {
      throw new Error(("Type error: record key must be a keyword symbol, got " + formatSexp(k)));
    } else if (al_equal(n, 2n)) {
      return [xaRecKwName(k), true, nth(1n, it)];
    } else {
      return [xaRecKwName(k), null, nth(2n, it)];
    }
  }
}

/** Validates the tail after `&open`: nothing, or one plain row-variable symbol, and nothing after it. */
export function xaRecParseOpenTail(rest: unknown): unknown {
  if ((rest === null)) {
    return null;
  } else if (((tail(rest) === null) &&
    symbolp(head(rest)) &&
    (!(head(rest) === null)) &&
    (!(al_eq(head(rest), true))) &&
    (xaRecKwName(head(rest)) === null) &&
    (al_len(al_str(head(rest))) > 0n) &&
    (!(al_equal(al_at(al_str(head(rest)), 0n), 38n))) &&
    (!(al_equal(al_at(al_str(head(rest)), 0n), 33n))))) {
    return stringDowncase(al_str(head(rest)));
  } else {
    throw new Error("Type error: &open must end a record type");
  }
}

/**
 * Adds field `f` to the key-descending field list `rfs`: one `cons` when its key follows every key so far (the
 * canonical, already sorted order every record code is printed in), else an insertion at its place.
 */
export function xaRecPushField(f: unknown, rfs: unknown): unknown {
  if (((rfs === null) || al_truthy(xaRecStrLt(head(head(rfs)), head(f))))) {
    return cons(f, rfs);
  } else {
    return reverse(xaRecInsertField(f, reverse(rfs), null));
  }
}

/**
 * Walks the items of a record form into sorted fields, rejecting duplicate keys and a misplaced `&open`;
 * returns `(fields open-p rowvar)`. `rfs` holds the fields in descending key order, so a canonical record code
 * parses in one pass instead of an insertion per field.
 */
export function xaRecParseItems(items: unknown, rfs: unknown, seen: unknown): unknown {
  if ((items === null)) {
    return [reverse(rfs), null, null];
  } else if ((pairp(items) === null)) {
    throw new Error("Type error: malformed record type");
  } else if (al_truthy(xaRecSymIsP(head(items), "&open"))) {
    return [reverse(rfs), true, xaRecParseOpenTail(tail(items))];
  } else {
    const f = xaRecParseField(head(items));
    const k = head(f);
    if ((!(xaSbHasP(k, seen) === null))) {
      throw new Error(("Type error: duplicate record key " + k));
    } else {
      return xaRecParseItems(tail(items), xaRecPushField(f, rfs), xaAvlPut(k, true, seen));
    }
  }
}

/**
 * Parses a record type form into `(fields open-p rowvar unique-p)`; `fields` is sorted by key and each field is
 * `(key required-p raw-type)`.
 */
export function xaRecParse(typ: unknown): unknown {
  const r = xaRecParseItems(tail(typ), null, null);
  return [nth(0n, r), nth(1n, r), nth(2n, r), xaRecUniqueP(typ)];
}

/** Field list of a parsed record. */
export function xaRecPFields(pr: unknown): unknown {
  return nth(0n, pr);
}

/** Open flag of a parsed record. */
export function xaRecPOpen(pr: unknown): unknown {
  return nth(1n, pr);
}

/** Row variable name (lowercase) of a parsed record, or nil. */
export function xaRecPRow(pr: unknown): unknown {
  return nth(2n, pr);
}

/** Maximum record nesting depth (Section 4.1). */
export function xaRecDepthLim(): unknown {
  return 16n;
}

/** Raises the nesting-depth diagnostic once `depth` exceeds the limit. */
export function xaRecChkDepth(depth: unknown): unknown {
  if ((depth > xaRecDepthLim())) {
    throw new Error("Type error: record type nests deeper than 16 levels");
  } else {
    return true;
  }
}

/** Key names of a field list, in order. */
export function xaRecFieldKeys(fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    return xaRecFieldKeys(tail(fields), cons(head(head(fields)), acc));
  }
}

/** Joins key names with `", "` for diagnostics (`:host, :port`). */
export function xaRecJoinKeys(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (al_equal(acc, "")) {
    return xaRecJoinKeys(tail(ks), head(ks));
  } else {
    return xaRecJoinKeys(tail(ks), (acc + (", " + head(ks))));
  }
}

/** Lowercased symbol of `x` (nil and `t` kept), the spelling every declaration table is keyed by. */
export function xaRecLowSym(x: unknown): unknown {
  if ((x === null)) {
    return null;
  } else if (al_eq(x, true)) {
    return true;
  } else {
    return stringToSymbol(stringDowncase(al_str(x)));
  }
}

/**
 * True when a lowercase type name is a type parameter in the normalization context `tpctx`
 * (`(stbl isstypes tpset allow_alltp)`), so the canonical form erases it to `any`.
 */
export function xaRecTparamP(low: unknown, tpctx: unknown): unknown {
  return (
    (!(tpctx === null))
      ? (
        ((!(nth(2n, tpctx) === null)) && (!(xaSbHasP(low, nth(2n, tpctx)) === null)))
          ? true
          : (al_truthy(nth(3n, tpctx)) ? xaAllTparamsTypeP(low, nth(0n, tpctx), nth(1n, tpctx)) : null)
      )
      : null
  );
}

/** Canonical form of a type symbol: lowercased, a type parameter erased to `any`. */
export function xaRecCanonSym(x: unknown, tpctx: unknown): unknown {
  if (((x === null) || al_eq(x, true))) {
    return x;
  } else {
    const low = stringDowncase(al_str(x));
    if (al_truthy(xaRecTparamP(low, tpctx))) {
      return sym("any");
    } else {
      return stringToSymbol(low);
    }
  }
}

/**
 * Canonical form of any type expression: records canonicalized (sorted fields, row erased to `&open`),
 * symbols lowercased, `(struct X)` unwrapped, quoted singletons kept, other applications mapped.
 */
export function xaRecCanon(typ: unknown, tpctx: unknown, depth: unknown): unknown {
  if (al_truthy(xaRecTypeP(typ))) {
    return xaRecCanonRec(typ, tpctx, (depth + 1n));
  } else if (symbolp(typ)) {
    return xaRecCanonSym(typ, tpctx);
  } else if ((pairp(typ) &&
    symbolp(head(typ)) &&
    al_truthy(xaRecSymIsP(head(typ), "quote")) &&
    pairp(tail(typ)))) {
    return [sym("quote"), xaRecLowSym(nth(1n, typ))];
  } else if ((pairp(typ) &&
    al_truthy(xaRecSymIsP(head(typ), "struct")) &&
    pairp(tail(typ)) &&
    symbolp(nth(1n, typ)))) {
    return xaRecCanonSym(nth(1n, typ), tpctx);
  } else if ((!(xaVecnParse(typ) === null))) {
    const pr = xaVecnParse(typ);
    if (al_equal(nth(0n, pr), "vec")) {
      return [
        xaRecLowSym(head(typ)),
        head(xaRecCanonList([nth(1n, pr)], tpctx, depth, null)),
        xaRecLowSymOr(nth(2n, pr))
      ];
    } else {
      return [xaRecLowSym(head(typ)), xaRecLowSymOr(nth(2n, pr))];
    }
  } else if ((pairp(typ) && al_truthy(xaProperListP(typ)))) {
    return xaRecCanonList(typ, tpctx, depth, null);
  } else {
    return typ;
  }
}

/**
 * A length argument kept verbatim (lowercased when it is a symbolic length parameter, never erased: the shared
 * length guard needs its name).
 */
export function xaRecLowSymOr(x: unknown): unknown {
  if (symbolp(x)) {
    return xaRecLowSym(x);
  } else {
    return x;
  }
}

/** Maps `xa-rec-canon` over the elements of a type application. */
export function xaRecCanonList(xs: unknown, tpctx: unknown, depth: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaRecCanonList(tail(xs), tpctx, depth, cons(xaRecCanon(head(xs), tpctx, depth), acc));
  }
}

/** Canonical field entries `(:k T)` / `(:k :opt T)` of a sorted field list. */
export function xaRecCanonFields(fields: unknown, tpctx: unknown, depth: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const f = head(fields);
    const k = stringToSymbol(head(f));
    const ct = xaRecCanon(nth(2n, f), tpctx, depth);
    return xaRecCanonFields(tail(fields), tpctx, depth, cons((al_truthy(nth(1n, f)) ? [k, ct] : [k, sym(":opt"), ct]), acc));
  }
}

/**
 * Canonical form of one record type at nesting `depth`: `(record <sorted fields> [&open])`, uniqueness dropped
 * (ownership is tracked separately) and the row variable erased.
 */
export function xaRecCanonRec(typ: unknown, tpctx: unknown, depth: unknown): unknown {
  const _d = xaRecChkDepth(depth);
  const pr = xaRecParse(typ);
  const fs = xaRecCanonFields(xaRecPFields(pr), tpctx, depth, null);
  return cons(sym("record"), (al_truthy(xaRecPOpen(pr)) ? xaAppendFast(fs, [sym("&open")]) : fs));
}

/** Mono code `"rec:<canon>"` of a record type under normalization context `tpctx`. */
export function xaRecCode(typ: unknown, tpctx: unknown): unknown {
  return ("rec:" + formatSexp(xaRecCanonRec(typ, tpctx, 1n)));
}

/** True for a mono code naming a record (`"rec:<canon>"`). */
export function xaTypRecCodeP(c: unknown): unknown {
  return (stringp(c) ? ((al_len(c) >= 4n) ? stringEqAt(c, 0n, "rec:") : null) : null);
}

/** True for mono codes every map operation accepts: plain `"map"` and any record code (records are maps). */
export function xaTypMapLikeP(c: unknown): unknown {
  return (al_equal(c, "map") ? true : xaTypRecCodeP(c));
}

/** Canonical text of a record code (the part after `"rec:"`). */
export function xaRecCodeCanon(c: unknown): unknown {
  return al_sub(c, 4n, al_len(c));
}

/** True for a byte that ends a canonical token. */
export function xaRecRdDelimP(c: unknown): unknown {
  return (
    al_equal(c, 32n) ||
    (al_equal(c, 40n) || (al_equal(c, 41n) || (al_equal(c, 10n) || al_equal(c, 9n))))
  );
}

/** Index just past the token starting at `i` (a `|...|` token runs to its closing bar). */
export function xaRecRdTokEnd(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else if (al_truthy(xaRecRdDelimP(al_at(s, i)))) {
    return i;
  } else {
    return xaRecRdTokEnd(s, (i + 1n), n);
  }
}

/** Index just past the closing `|` of a barred symbol whose opening bar is at `i - 1`. */
export function xaRecRdBarEnd(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else if (al_equal(al_at(s, i), 124n)) {
    return (i + 1n);
  } else {
    return xaRecRdBarEnd(s, (i + 1n), n);
  }
}

/** True when token text is an optionally signed decimal integer. */
export function xaRecRdIntP(tk: unknown, i: unknown): unknown {
  if ((i >= al_len(tk))) {
    return al_bool((i > (al_equal(al_at(tk, 0n), 45n) ? 1n : 0n)));
  } else if ((al_equal(i, 0n) && al_equal(al_at(tk, 0n), 45n))) {
    return xaRecRdIntP(tk, 1n);
  } else if (((al_at(tk, i) >= 48n) && (al_at(tk, i) <= 57n))) {
    return xaRecRdIntP(tk, (i + 1n));
  } else {
    return null;
  }
}

/** Datum of one canonical token: an integer, `nil`, `t`, or a symbol. */
export function xaRecRdAtom(tk: unknown): unknown {
  if (al_equal(tk, "nil")) {
    return null;
  } else if (al_equal(tk, "t")) {
    return true;
  } else if (al_truthy(xaRecRdIntP(tk, 0n))) {
    if (al_equal(al_at(tk, 0n), 45n)) {
      return (0n - xaParseUintStr(al_sub(tk, 1n, al_len(tk)), 0n, 0n));
    } else {
      return xaParseUintStr(tk, 0n, 0n);
    }
  } else {
    return stringToSymbol(tk);
  }
}

/** Reads the token at `i` into `(datum . next-index)`, handling `|...|` symbols. */
export function xaRecRdToken(s: unknown, i: unknown, n: unknown): unknown {
  if (al_equal(al_at(s, i), 124n)) {
    const e = xaRecRdBarEnd(s, (i + 1n), n);
    return cons(stringToSymbol(al_sub(s, (i + 1n), (e - 1n))), e);
  } else {
    const e = xaRecRdTokEnd(s, i, n);
    return cons(xaRecRdAtom(al_sub(s, i, e)), e);
  }
}

/**
 * Explicit-stack reader of a canonical type string printed by `format-sexp` (lists, symbols, integers and
 * `'sym` singletons): `cur` is the reversed current list and `stk` the enclosing ones.
 */
export function xaRecRdLoop(s: unknown, i: unknown, n: unknown, cur: unknown, stk: unknown): unknown {
  if ((i >= n)) {
    return head(cur);
  } else if (al_truthy(xaRecRdDelimP(al_at(s, i)))) {
    if (al_equal(al_at(s, i), 40n)) {
      return xaRecRdLoop(s, (i + 1n), n, null, cons(cur, stk));
    } else if (al_equal(al_at(s, i), 41n)) {
      return xaRecRdLoop(s, (i + 1n), n, cons(reverse(cur), head(stk)), tail(stk));
    } else {
      return xaRecRdLoop(s, (i + 1n), n, cur, stk);
    }
  } else if (al_equal(al_at(s, i), 39n)) {
    const tr = xaRecRdToken(s, (i + 1n), n);
    return xaRecRdLoop(s, tail(tr), n, cons([sym("quote"), head(tr)], cur), stk);
  } else {
    const tr = xaRecRdToken(s, i, n);
    return xaRecRdLoop(s, tail(tr), n, cons(head(tr), cur), stk);
  }
}

/** Canonical record tree `(record ...)` of a record mono code. */
export function xaRecCodeTree(c: unknown): unknown {
  const s = xaRecCodeCanon(c);
  return xaRecRdLoop(s, 0n, al_len(s), null, null);
}

/**
 * Mono code of a canonical field type: records become their own `"rec:"` code, everything else normalizes
 * through `xa-norm-type-in` without a declaration table (canonical types carry no aliases or parameters).
 */
export function xaRecFieldCode(ct: unknown): unknown {
  return xaNormTypeIn(ct, null, null, xaRecLenNames([ct], null), null);
}

/**
 * Set of the symbolic length names a canonical type mentions (every length slot of a length-indexed vector),
 * declared for `xa-norm-type-in` so a field's `(f64-vec n)` keeps its shared-length descriptor.
 */
export function xaRecLenNames(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((pairp(head(stk)) === null)) {
    return xaRecLenNames(tail(stk), acc);
  } else {
    const x = head(stk);
    const pr = xaVecnParse(x);
    const nm = ((pr === null) ? null : xaVecnLenSymName(nth(2n, pr)));
    return xaRecLenNames(xaRevPrependSafe(x, tail(stk)), ((nm === null) ? acc : xaAvlPut(nm, true, acc)));
  }
}

/**
 * FNV-1a 32-bit hash of string `s` from byte `i`, in pure fixnum arithmetic (no runtime hash builtin is
 * involved, so cold bootstrap is unaffected).
 */
export function xaRecFnv32Loop(s: unknown, i: unknown, h: unknown): unknown {
  if ((i >= al_len(s))) {
    return h;
  } else {
    return xaRecFnv32Loop(s, (i + 1n), (((h ^ al_at(s, i)) * 16777619n) & 4294967295n));
  }
}

/** FNV-1a 32 of `s`. */
export function xaRecFnv32(s: unknown): unknown {
  return xaRecFnv32Loop(s, 0n, 2166136261n);
}

/** Lowercase hex digit of nibble `d`. */
export function xaRecHexDigit(d: unknown): unknown {
  if ((d < 10n)) {
    return al_str(d);
  } else {
    return al_sub("abcdef", (d - 10n), (d - 9n));
  }
}

/** Eight lowercase hex digits of a 32-bit value. */
export function xaRecHex8(h: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= 8n)) {
    return acc;
  } else {
    return xaRecHex8((h >> 4n), (i + 1n), (xaRecHexDigit((h & 15n)) + acc));
  }
}

/** Default unit-local predicate name `__xa_recg_<8 hex FNV-1a of canon>` of a record code. */
export function xaRecDefaultPredName(c: unknown): unknown {
  return ("__xa_recg_" + xaRecHex8(xaRecFnv32(xaRecCodeCanon(c)), 0n, ""));
}

/**
 * Predicate name of record code `c` in this unit: the collision-resolved name `xa-rec-cmod-add-preds` recorded in
 * the struct-type table, else the default name.
 */
export function xaRecPredName(c: unknown, cmod: unknown): unknown {
  const tt = ((cmod === null) ? null : xaCmodTyptbl(cmod));
  const st = ((tt === null) ? null : head(tail(tt)));
  const hit = ((st === null) ? null : xaSbGetVal((" ?recg:" + c), st));
  if (stringp(hit)) {
    return hit;
  } else {
    return xaRecDefaultPredName(c);
  }
}

/**
 * Guard of one field value bound to `__air_rv`, or nil when the field type carries no runtime check. Mode
 * `'inline` (lambda guards, built before module lowering) expands nested records inline; mode `'cmod` calls the
 * unit's predicates for nested records.
 */
export function xaRecFieldGuard(fc: unknown, mode: unknown, ctx: unknown): unknown {
  if ((al_equal(fc, 0n) || (fc === null) || al_equal(fc, "bool"))) {
    return null;
  } else if (al_eq(mode, sym("inline"))) {
    return xaInlineTypeGuardCore(sym("__air_rv"), fc, ctx);
  } else {
    return al_or(
      xaAirLCmodStructGuardExpr(sym("__air_rv"), fc, ctx),
      () => xaAirLCmodMemberGuardExpr(sym("__air_rv"), fc, ctx)
    );
  }
}

/** `(let ((__air_rv (__xa_b_map-get v 'k))) g)`: reads field `k` once for its value guard. */
export function xaRecFieldRead(v: unknown, qk: unknown, g: unknown): unknown {
  return [sym("let"), [[sym("__air_rv"), [sym("__xa_b_map-get"), v, qk]]], g];
}

/**
 * Builds the conjuncts of a record guard over `v` for the sorted canonical fields, then the closed-record
 * exactness test; `nreq` counts required keys and `opts` collects optional quoted keys.
 */
export function xaRecGuardFields(fields: unknown, v: unknown, mode: unknown, ctx: unknown, acc: unknown, nreq: unknown, opts: unknown, openP: unknown): unknown {
  if ((fields === null)) {
    return reverse((al_truthy(openP) ? acc : cons(xaRecExactGuard(v, nreq, opts), acc)));
  } else {
    const f = head(fields);
    const qk = [sym("quote"), stringToSymbol(head(f))];
    const req = nth(1n, f);
    const fc = xaRecFieldCode(nth(2n, f));
    const g = xaRecFieldGuard(fc, mode, ctx);
    if (al_truthy(req)) {
      return xaRecGuardFields(tail(fields), v, mode, ctx, ((g === null) ? cons([sym("__xa_b_map-has"), v, qk], acc) : (al_truthy(xaRecNonnilCodeP(fc)) ? cons(xaRecFieldRead(v, qk, g), acc) : cons(xaRecFieldRead(v, qk, g), cons([sym("__xa_b_map-has"), v, qk], acc)))), (nreq + 1n), opts, openP);
    } else {
      return xaRecGuardFields(tail(fields), v, mode, ctx, (
        (g === null)
          ? acc
          : cons([sym("if"), [sym("__xa_b_map-has"), v, qk], xaRecFieldRead(v, qk, g), true], acc)
      ), nreq, cons(qk, opts), openP);
    }
  }
}

/**
 * True for a field type code whose runtime guard rejects `nil` (so a missing key, which `map-get` reads as `nil`, fails
 * it): the non-nullable primitive kinds, records, and the plain-vector shapes (structs, tuples, `pvec`, length-indexed
 * vectors), each of whose checks starts with a kind test `nil` never passes. `sym`, `list`, `bool`, `any`, symbol
 * literals, `opt:` codes and unions may accept `nil` and keep their separate `map-has` presence test.
 */
export function xaRecNonnilCodeP(fc: unknown): unknown {
  if (al_equal(fc, 1n)) {
    return true;
  } else if ((!stringp(fc))) {
    return null;
  } else if (al_truthy(xaTypRecCodeP(fc))) {
    return true;
  } else if ((((al_len(fc) >= 7n) && al_truthy(stringEqAt(fc, 0n, "struct:"))) ||
    ((al_len(fc) >= 4n) && al_truthy(stringEqAt(fc, 0n, "tup:"))) ||
    al_equal(fc, "pvec"))) {
    return true;
  } else if ((!(xaAirLVnSpec(fc) === null))) {
    return true;
  } else {
    return xaAirLCmodInStrListP(
      fc,
      [
        "i64",
        "int",
        "integer",
        "num",
        "number",
        "f64",
        "str",
        "pair",
        "fn",
        "vec",
        "map",
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "pid",
        "future",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec"
      ]
    );
  }
}

/** Exactness conjunct of a closed record: the map holds exactly the required keys plus the present optional ones. */
export function xaRecExactGuard(v: unknown, nreq: unknown, opts: unknown): unknown {
  return [sym("__xa_b_fx="), [sym("__xa_b_map-len"), v], xaRecExactCount(v, nreq, opts)];
}

/** Expected `map-len` expression: `nreq` plus one for every present optional key. */
export function xaRecExactCount(v: unknown, acc: unknown, opts: unknown): unknown {
  if ((opts === null)) {
    return acc;
  } else {
    return xaRecExactCount(v, [sym("__xa_b_fx+"), acc, [sym("if"), [sym("__xa_b_map-has"), v, head(opts)], 1n, 0n]], tail(opts));
  }
}

/**
 * Mono-pass type of `(get r ':k)` on a record-coded `r`: the field's code when it is a required singleton symbol
 * or closed symbol union (what Wave-T12 exhaustive `case` reads), else `0`. Other field codes are not trusted
 * here, since `-O2` reads mono types and an unguarded binder could hold an unvalidated map under
 * `--no-typecheck`; symbol types enable no unchecked operation.
 */
export function xaRecMonoGet(c: unknown, k: unknown): unknown {
  if ((xaTypRecCodeP(c) === null)) {
    return 0n;
  } else {
    const f = xaRecFieldOf(xaRecCodeFields(c), k);
    if (((f === null) || (nth(1n, f) === null))) {
      return 0n;
    } else {
      const fc = xaRecFieldCode(nth(2n, f));
      if ((xaSymMembersMono(fc) === null)) {
        return 0n;
      } else {
        return fc;
      }
    }
  }
}

/** Field of key `k` in a parsed field list, or nil. */
export function xaRecFieldOf(fields: unknown, k: unknown): unknown {
  if ((fields === null)) {
    return null;
  } else if (al_equal(head(head(fields)), k)) {
    return head(fields);
  } else {
    return xaRecFieldOf(tail(fields), k);
  }
}

/**
 * Parsed record `(fields open-p rowvar unique-p)` of a record code: one canonical read and one in-order field pass
 * (xa-rec-push-field), shared by the field, open-flag and guard readers below.
 */
export function xaRecCodeParse(c: unknown): unknown {
  return xaRecParse(xaRecCodeTree(c));
}

/** Parsed field list `((key req canonT) ...)` of a record code (already sorted canonically). */
export function xaRecCodeFields(c: unknown): unknown {
  return xaRecPFields(xaRecCodeParse(c));
}

/** Open flag of a record code. */
export function xaRecCodeOpenP(c: unknown): unknown {
  return xaRecPOpen(xaRecCodeParse(c));
}

/**
 * Runtime guard AST of record code `c` over variable `v` (Section 4.6): `mapp`, each required key present with
 * a valid value, each present optional key valid, and exactness for closed records. Only shadow-proof
 * `__xa_b_*` aliases and the reserved `__air_rv` temporary are referenced.
 */
export function xaRecGuardAst(v: unknown, c: unknown, mode: unknown, ctx: unknown): unknown {
  const pr = xaRecCodeParse(c);
  return cons(
    sym("and"),
    cons(
      [sym("__xa_b_mapp"), v],
      xaRecGuardFields(xaRecPFields(pr), v, mode, ctx, null, 0n, null, xaRecPOpen(pr))
    )
  );
}

/** Parameter or field guard of record code `c` in a lowered unit: one call to the unit's predicate. */
export function xaRecPredCall(v: unknown, c: unknown, cmod: unknown): unknown {
  return [stringToSymbol(xaRecPredName(c, cmod)), v];
}

/**
 * Pushes every record code reachable inside a mono code (`"rec:"`, `"opt:rec:"`, unions, nullable descriptors)
 * onto worklist `stk`.
 */
export function xaRecCodesPush(c: unknown, stk: unknown): unknown {
  if (al_truthy(xaTypRecCodeP(c))) {
    return cons(c, stk);
  } else if ((stringp(c) && (al_len(c) >= 8n) && al_truthy(stringEqAt(c, 0n, "opt:rec:")))) {
    return cons(al_sub(c, 4n, al_len(c)), stk);
  } else if ((pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf"))))) {
    if (al_truthy(xaProperListP(tail(c)))) {
      return xaRecCodesPushList(tail(c), stk);
    } else {
      return stk;
    }
  } else if ((pairp(c) && al_eq(head(c), sym("opt")))) {
    const d = tail(c);
    if ((pairp(d) && (tail(d) === null) && (!symbolp(head(d))))) {
      return xaRecCodesPush(head(d), stk);
    } else {
      return xaRecCodesPush(d, stk);
    }
  } else {
    return stk;
  }
}

/** `xa-rec-codes-push` over a list of mono codes. */
export function xaRecCodesPushList(cs: unknown, stk: unknown): unknown {
  if ((cs === null)) {
    return stk;
  } else {
    return xaRecCodesPushList(tail(cs), xaRecCodesPush(head(cs), stk));
  }
}

/** Pushes the record codes of every field type of record code `c`. */
export function xaRecCodesPushFields(fields: unknown, stk: unknown): unknown {
  if ((fields === null)) {
    return stk;
  } else {
    return xaRecCodesPushFields(tail(fields), xaRecCodesPush(xaRecFieldCode(nth(2n, head(fields))), stk));
  }
}

/** Closes a worklist of record codes under nested field records, returning the distinct codes in a set. */
export function xaRecCodesClose(stk: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return seen;
  } else if ((!(xaSbHasP(head(stk), seen) === null))) {
    return xaRecCodesClose(tail(stk), seen);
  } else {
    return xaRecCodesClose(xaRecCodesPushFields(xaRecCodeFields(head(stk)), tail(stk)), xaAvlPut(head(stk), true, seen));
  }
}

/** Pushes the record codes of every signature `(ptypes . rtype)` of the named functions. */
export function xaRecSigCodes(names: unknown, ft: unknown, stk: unknown): unknown {
  if ((names === null)) {
    return stk;
  } else {
    const hit = xaSbGetVal(head(names), ft);
    return xaRecSigCodes(tail(names), ft, (
      pairp(hit)
        ? xaRecCodesPush(tail(hit), (al_truthy(xaProperListP(head(hit))) ? xaRecCodesPushList(head(hit), stk) : stk))
        : stk
    ));
  }
}

/** Inserts string `s` into sorted list `xs`. */
export function xaRecInsertStr(s: unknown, xs: unknown, pre: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(pre, [s]);
  } else if (al_truthy(xaRecStrLt(s, head(xs)))) {
    return xaRevPrepend(pre, cons(s, xs));
  } else {
    return xaRecInsertStr(s, tail(xs), cons(head(xs), pre));
  }
}

/** Sorts a list of strings. */
export function xaRecSortStrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaRecSortStrs(tail(xs), xaRecInsertStr(head(xs), acc, null));
  }
}

/**
 * Assigns unit-local predicate names to sorted codes: the default FNV name, with a `_2`, `_3` ... suffix when an
 * earlier code (in sorted order) already took it. Returns `(name-table . names-in-order)`.
 */
export function xaRecAssignNames(codes: unknown, used: unknown, st: unknown, acc: unknown): unknown {
  if ((codes === null)) {
    return cons(st, reverse(acc));
  } else {
    const base = xaRecDefaultPredName(head(codes));
    const nm = xaRecUniqueName(base, used, 2n);
    return xaRecAssignNames(tail(codes), xaAvlPut(nm, true, used), xaSbPut((" ?recg:" + head(codes)), nm, st), cons(nm, acc));
  }
}

/** First of `base`, `base_2`, `base_3` ... not yet in `used`. */
export function xaRecUniqueName(base: unknown, used: unknown, i: unknown): unknown {
  const nm = (al_equal(i, 2n) ? base : (base + ("_" + al_str((i - 1n)))));
  if ((xaSbHasP(nm, used) === null)) {
    return nm;
  } else {
    return xaRecUniqueName(base, used, (i + 1n));
  }
}

/** Builds the predicate function records `(id arity (v) (guard))` of the codes, keyed by name into `funs`. */
export function xaRecPredFrecs(codes: unknown, names: unknown, cmod: unknown, funs: unknown, locs: unknown): unknown {
  if ((codes === null)) {
    return cons(funs, locs);
  } else {
    const frec = [0n, 1n, [sym("v")], [xaRecGuardAst(sym("v"), head(codes), sym("cmod"), cmod)]];
    return xaRecPredFrecs(tail(codes), tail(names), cmod, xaSbPut(head(names), frec, funs), xaSbPut(head(names), true, locs));
  }
}

/**
 * Adds one pure, unit-local predicate definition `__xa_recg_<h>` per distinct record code reachable from the
 * unit's function signatures (struct constructors included), so record parameter, return and nested field
 * guards are single calls. Predicates take one untyped parameter, carry no capability and are never exported.
 */
export function xaRecCmodAddPreds(cmod: unknown): unknown {
  const tt = xaCmodTyptbl(cmod);
  const ft = ((tt === null) ? null : head(tt));
  const names = xaCmodXcmfunord(cmod);
  const stk = ((ft === null) ? null : xaRecSigCodes(names, ft, null));
  if ((stk === null)) {
    return cmod;
  } else {
    const set_2 = xaRecCodesClose(stk, null);
    const codes = xaRecSortStrs(mapKeys(set_2), null);
    const st0 = ((tt === null) ? new Map() : head(tail(tt)));
    const an = xaRecAssignNames(codes, null, ((st0 === null) ? new Map() : st0), null);
    const cmod1 = xaCmodSetTyptbl(cmod, [ft, head(an)]);
    const fr = xaRecPredFrecs(codes, tail(an), cmod1, xaCmodXcmfuns(cmod1), xaCmodXcmlocals(cmod1));
    const v = tail(tail(tail(cmod1)));
    return xaCmodWithV(
      cmod1,
      mapPut(mapPut(mapPut(v, 0n, head(fr)), 1n, xaAppendFast(names, tail(an))), 15n, tail(fr))
    );
  }
}

/**
 * Symbolic-length occurrences `(expr name nullable)` of the fields of record code `pt` read from `base` (Wave-T12
 * shared lengths across parameters and record fields). Nested records are walked with an explicit worklist; a
 * field below an optional key or a nullable record is read nil-tolerantly and is itself nullable.
 */
export function xaRecLenOccs(base: unknown, pt: unknown): unknown {
  if (al_truthy(xaTypRecCodeP(pt))) {
    return xaRecLenOccsLoop([[xaRecCodeFields(pt), base, null]], null);
  } else if ((stringp(pt) && (al_len(pt) >= 8n) && al_truthy(stringEqAt(pt, 0n, "opt:rec:")))) {
    return xaRecLenOccsLoop([[xaRecCodeFields(al_sub(pt, 4n, al_len(pt))), base, true]], null);
  } else {
    return null;
  }
}

/** Worker of `xa-rec-len-occs` over `(fields base ancestor-optional)` items. */
export function xaRecLenOccsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else if ((nth(0n, head(stk)) === null)) {
    return xaRecLenOccsLoop(tail(stk), acc);
  } else {
    const it = head(stk);
    const f = head(nth(0n, it));
    const base = nth(1n, it);
    const anc = nth(2n, it);
    const qk = [sym("quote"), stringToSymbol(head(f))];
    const rd = (
      al_truthy(anc)
        ? [sym("if"), [sym("__xa_b_null"), base], null, [sym("__xa_b_map-get"), base, qk]]
        : [sym("__xa_b_map-get"), base, qk]
    );
    const fc = xaRecFieldCode(nth(2n, f));
    const opt = (
      al_truthy(anc)
        ? anc
        : (
          (nth(1n, f) === null)
            ? true
            : (stringp(fc) ? ((al_len(fc) >= 4n) ? stringEqAt(fc, 0n, "opt:") : null) : null)
        )
    );
    const rest = cons([tail(nth(0n, it)), base, anc], tail(stk));
    const nm = xaVecnPtypeSym(fc);
    if ((!(nm === null))) {
      return xaRecLenOccsLoop(rest, cons([rd, nm, opt], acc));
    } else if (al_truthy(xaTypRecCodeP(fc))) {
      return xaRecLenOccsLoop(cons([xaRecCodeFields(fc), rd, opt], rest), acc);
    } else if ((stringp(fc) && (al_len(fc) >= 8n) && al_truthy(stringEqAt(fc, 0n, "opt:rec:")))) {
      return xaRecLenOccsLoop(cons([xaRecCodeFields(al_sub(fc, 4n, al_len(fc))), rd, true], rest), acc);
    } else {
      return xaRecLenOccsLoop(rest, acc);
    }
  }
}

/**
 * Pushes a record form's items onto the vecn role-scan worklist: field types as value types, the row variable after
 * `&open` tagged `'row`, so one signature cannot use a header name both as a row variable and as a type.
 */
export function xaRecRolesPush(items: unknown, rem: unknown): unknown {
  if ((pairp(items) === null)) {
    return rem;
  } else if ((symbolp(head(items)) &&
    (!(head(items) === null)) &&
    al_equal(stringDowncase(al_str(head(items))), "&open"))) {
    if ((pairp(tail(items)) && symbolp(head(tail(items))))) {
      return cons(cons(head(tail(items)), sym("row")), rem);
    } else {
      return rem;
    }
  } else if ((pairp(head(items)) && al_truthy(xaProperListP(head(items))) && pairp(tail(head(items))))) {
    return xaRecRolesPush(tail(items), cons(cons(xaRecListLast(head(items)), null), rem));
  } else {
    return xaRecRolesPush(tail(items), rem);
  }
}

/** Last element of a non-empty proper list. */
export function xaRecListLast(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaRecListLast(tail(xs));
  }
}

/**
 * Raises when a header name is used both as a row variable (`" row:<n>"` entries of the role scan) and as a value
 * type or a vector length in one signature.
 */
export function xaRecChkRowRoles(keys: unknown, lens: unknown, vals: unknown, fname: unknown): unknown {
  if ((keys === null)) {
    return true;
  } else if (((al_len(head(keys)) >= 5n) && al_truthy(stringEqAt(head(keys), 0n, " row:")))) {
    const nm = al_sub(head(keys), 5n, al_len(head(keys)));
    if ((al_truthy(xaSbHasP(nm, vals)) || al_truthy(xaSbHasP(nm, lens)))) {
      throw new Error(("Type error in " + (al_str(fname) + (": " + (nm + " cannot be both a row variable and a type")))));
    } else {
      return xaRecChkRowRoles(tail(keys), lens, vals, fname);
    }
  } else {
    return xaRecChkRowRoles(tail(keys), lens, vals, fname);
  }
}

/**
 * Bounded scan for a `record` / `!record` head anywhere in the forms, the fast-path gate of the record hooks
 * (like `xa-ta-has-alias-p` for aliases); past the node budget it answers t, which only costs speed.
 */
export function xaRecFormsUseP(forms: unknown): unknown {
  return xaRecFormsUseLoop([forms], 0n);
}

/** Worker of `xa-rec-forms-use-p`. */
export function xaRecFormsUseLoop(stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((n > 2000000n)) {
    return true;
  } else {
    const x = head(stk);
    if ((symbolp(x) && (!(x === null)))) {
      if (al_truthy(xaStrIn(stringDowncase(al_str(x)), "record", "!record", "&record"))) {
        return true;
      } else {
        return xaRecFormsUseLoop(tail(stk), (n + 1n));
      }
    } else if (pairp(x)) {
      return xaRecFormsUseLoop(cons(head(x), cons(tail(x), tail(stk))), (n + 1n));
    } else {
      return xaRecFormsUseLoop(tail(stk), (n + 1n));
    }
  }
}

/** True for a quoted keyword literal `':k`, the only key spelling record literal inference accepts. */
export function xaRecKwLitP(x: unknown): unknown {
  return (
    pairp(x)
      ? (
        al_truthy(xaRecSymIsP(head(x), "quote"))
          ? (
            pairp(tail(x)) &&
            (al_bool((tail(tail(x)) === null)) && al_bool((!(xaRecKwName(nth(1n, x)) === null))))
          )
          : null
      )
      : null
  );
}

/**
 * True for an expanded keyword-key map literal step `(map-put m ':k v)` (the reader expands `(map ':k v ...)` into
 * a `map-put` chain), so the pre-scans route the unit through the generic checker that infers literal records.
 */
export function xaRecKwPutP(hn: unknown, args: unknown): unknown {
  return (
    al_equal(hn, "map-put")
      ? (pairp(args) ? (pairp(tail(args)) ? xaRecKwLitP(nth(1n, args)) : null) : null)
      : null
  );
}

/**
 * Rejects a declared type name that starts with a space: `|...|` symbols can spell one, and names starting with
 * `" rec"` are reserved for the checker's record encoding.
 */
export function xaRecChkDeclName(nm: unknown): unknown {
  if ((stringp(nm) && (al_len(nm) > 0n) && al_equal(al_at(nm, 0n), 32n))) {
    throw new Error(("Type error: type name |" + (nm + "| is reserved: names may not start with a space")));
  } else {
    return true;
  }
}

/** Raw field types of a record form, in canonical order (used by the surface walkers). */
export function xaRecRawFieldTypes(typ: unknown): unknown {
  return xaRecRawFieldTypesLoop(xaRecPFields(xaRecParse(typ)), null);
}

/** Worker of `xa-rec-raw-field-types`. */
export function xaRecRawFieldTypesLoop(fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    return xaRecRawFieldTypesLoop(tail(fields), cons(nth(2n, head(fields)), acc));
  }
}

/**
 * Interface spelling of a raw type: every record form inside it gets its fields sorted by key (row variable and
 * field spellings kept), so reordering a record's fields in the source leaves the export interface text unchanged.
 */
export function xaRecSortRaw(typ: unknown): unknown {
  if (al_truthy(xaRecTypeP(typ))) {
    const pr = xaRecParse(typ);
    return cons(
      head(typ),
      xaAppendFast(
        xaRecSortRawFields(xaRecPFields(pr), null),
        ((!(xaRecPRow(pr) === null)) ? [sym("&open"), stringToSymbol(xaRecPRow(pr))] : (al_truthy(xaRecPOpen(pr)) ? [sym("&open")] : null))
      )
    );
  } else if ((pairp(typ) && al_truthy(xaProperListP(typ)) && (!(al_truthy(xaRecSymIsP(head(typ), "quote")))))) {
    return xaRecSortRawList(typ, null);
  } else {
    return typ;
  }
}

/** Maps `xa-rec-sort-raw` over a type application. */
export function xaRecSortRawList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaRecSortRawList(tail(xs), cons(xaRecSortRaw(head(xs)), acc));
  }
}

/** Sorted raw field entries of a parsed record. */
export function xaRecSortRawFields(fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const f = head(fields);
    const k = stringToSymbol(head(f));
    const rt = xaRecSortRaw(nth(2n, f));
    return xaRecSortRawFields(tail(fields), cons((al_truthy(nth(1n, f)) ? [k, rt] : [k, sym(":opt"), rt]), acc));
  }
}

/** Interface parameter list with record types in sorted spelling (`xa-rec-sort-raw`); markers kept verbatim. */
export function xaRecSortRawParams(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    return xaRevPrepend(acc, ps);
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return xaRecSortRawParams(tail(ps), cons(cons(head(head(ps)), cons(xaRecSortRaw(nth(1n, head(ps))), tail(tail(head(ps))))), acc));
  } else {
    return xaRecSortRawParams(tail(ps), cons(head(ps), acc));
  }
}

/**
 * Collects the unit's record-valued aliases `(type Name (record ...))` (and plain aliases of them) into a table
 * name -> record form, so the refinement desugar can read a parameter typed `Config` as its record. A
 * parameterized alias `(type (Cfg a) T)` records `(" ?palias" params T)`, instantiated at each `(Cfg X)` use.
 */
export function xaRecCollectAliases(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "type") &&
      al_truthy(xaProperListP(f)) &&
      al_equal(xaListLen(f), 3n))) {
      return xaRecCollectAliases(tail(forms), xaRecAliasEntry(nth(1n, f), nth(2n, f), acc));
    } else {
      return xaRecCollectAliases(tail(forms), acc);
    }
  }
}

/**
 * Adds one `type` declaration (header `hdr`, target `tgt`) to the record alias table when it can denote a
 * record: a plain alias of a record form or a name, or a parameterized alias of a record form, name or application.
 */
export function xaRecAliasEntry(hdr: unknown, tgt: unknown, acc: unknown): unknown {
  if ((symbolp(hdr) &&
    (!(hdr === null)) &&
    (al_truthy(xaRecTypeP(tgt)) || (symbolp(tgt) && (!(tgt === null)))))) {
    return xaAvlPut(stringDowncase(al_str(hdr)), tgt, acc);
  } else if ((pairp(hdr) &&
    al_truthy(xaProperListP(hdr)) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    pairp(tail(hdr)) &&
    (al_truthy(xaRecTypeP(tgt)) ||
      (symbolp(tgt) && (!(tgt === null))) ||
      (pairp(tgt) && al_truthy(xaProperListP(tgt)))))) {
    return xaAvlPut(stringDowncase(al_str(head(hdr))), [" ?palias", xaRecHdrParams(tail(hdr), null), tgt], acc);
  } else {
    return acc;
  }
}

/** Lowercased parameter names of a parameterized alias header (a constrained `(a Trait)` parameter by its name). */
export function xaRecHdrParams(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))))) {
    return xaRecHdrParams(tail(ps), cons(stringDowncase(al_str(head(head(ps)))), acc));
  } else if (symbolp(head(ps))) {
    return xaRecHdrParams(tail(ps), cons(stringDowncase(al_str(head(ps))), acc));
  } else {
    return xaRecHdrParams(tail(ps), cons("", acc));
  }
}

/**
 * Record form a raw annotation denotes for refinement purposes: the form itself, or the target of a
 * record-valued alias; nil otherwise.
 */
export function xaRecRefineTarget(rawt: unknown, ratab: unknown): unknown {
  return xaRecRefineTargetLoop(rawt, ratab, 0n);
}

/**
 * Follows plain alias chains (`(type Cfg2 Cfg1)`) and parameterized alias applications (`(Cfg str)`, its
 * parameters substituted) up to 16 hops to the record form they name, else nil.
 */
export function xaRecRefineTargetLoop(x: unknown, ratab: unknown, n: unknown): unknown {
  if (al_truthy(xaRecTypeP(x))) {
    return x;
  } else if (((ratab === null) || (n >= 16n))) {
    return null;
  } else if ((symbolp(x) && (!(x === null)))) {
    const e = xaSbGetVal(stringDowncase(al_str(x)), ratab);
    if (al_truthy(xaRecPaliasP(e))) {
      return null;
    } else {
      return xaRecRefineTargetLoop(e, ratab, (n + 1n));
    }
  } else if ((pairp(x) && al_truthy(xaProperListP(x)) && symbolp(head(x)) && (!(head(x) === null)))) {
    return xaRecRefineTargetLoop(xaRecPaliasApp(xaSbGetVal(stringDowncase(al_str(head(x))), ratab), tail(x)), ratab, (n + 1n));
  } else {
    return null;
  }
}

/** True for a parameterized alias entry of the record alias table. */
export function xaRecPaliasP(e: unknown): unknown {
  return (pairp(e) && al_equal(head(e), " ?palias"));
}

/**
 * Body of parameterized alias entry `e` instantiated with type arguments `args`, or nil when `e` is no such
 * entry or the arity differs.
 */
export function xaRecPaliasApp(e: unknown, args: unknown): unknown {
  if ((al_truthy(xaRecPaliasP(e)) && al_equal(xaListLen(nth(1n, e)), xaListLen(args)))) {
    return xaRecPsubst(nth(2n, e), xaRecZipEnv(nth(1n, e), args, null));
  } else {
    return null;
  }
}

/** Lookup table parameter name -> type argument. */
export function xaRecZipEnv(ps: unknown, args: unknown, acc: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return acc;
  } else {
    return xaRecZipEnv(tail(ps), tail(args), xaAvlPut(head(ps), head(args), acc));
  }
}

/**
 * Raw type `x` with every parameter symbol bound in `env` replaced by its argument (a row name after `&open`
 * stays verbatim, so the record form always parses).
 */
export function xaRecPsubst(x: unknown, env: unknown): unknown {
  if ((symbolp(x) &&
    (!(x === null)) &&
    (!(al_eq(x, true))) &&
    (!(xaSbHasP(stringDowncase(al_str(x)), env) === null)))) {
    return xaSbGetVal(stringDowncase(al_str(x)), env);
  } else if ((pairp(x) && al_truthy(xaProperListP(x)))) {
    return xaRecPsubstList(x, env, null);
  } else {
    return x;
  }
}

/** Maps `xa-rec-psubst` over the elements of a raw type application. */
export function xaRecPsubstList(xs: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaRecSymIsP(head(xs), "&open"))) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaRecPsubstList(tail(xs), env, cons(xaRecPsubst(head(xs), env), acc));
  }
}

/**
 * Base spelling of a raw type for the record refinement lowering: an inline refinement `(i64 p (> p 0))` on a
 * record field (at any record depth, also under `(? ...)`) is replaced by its base, its predicate going to the
 * synthesized contract; every other type is kept verbatim.
 */
export function xaRecStripRef(typ: unknown, tnames: unknown, tpset: unknown): unknown {
  const uw = xaRefUnwrapOpt(typ, 0n);
  if (al_equal(tail(uw), 0n)) {
    return xaRecStripRefCore(typ, tnames, tpset);
  } else {
    return xaRefRewrapOpt(xaRecStripRefCore(head(uw), tnames, tpset), tail(uw));
  }
}

/** `xa-rec-strip-ref` of a type with its `(? ...)` wrappers already peeled. */
export function xaRecStripRefCore(typ: unknown, tnames: unknown, tpset: unknown): unknown {
  if (al_truthy(xaRecTypeP(typ))) {
    return cons(head(typ), xaRecStripRefItems(tail(typ), tnames, tpset, null));
  } else if ((!(xaRefCtrParts(typ, tnames) === null))) {
    return xaRefCtrStrip(typ, tnames, tpset);
  } else if (al_equal(xaRefSpecKind(typ, tnames, tpset), 2n)) {
    return head(typ);
  } else {
    return typ;
  }
}

/** Strips the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row. */
export function xaRecStripRefItems(items: unknown, tnames: unknown, tpset: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return xaRevPrepend(acc, items);
  } else if (al_truthy(xaRecSymIsP(head(items), "&open"))) {
    return xaRevPrepend(acc, items);
  } else if ((pairp(head(items)) &&
    al_truthy(xaProperListP(head(items))) &&
    al_equal(xaListLen(head(items)), 2n))) {
    return xaRecStripRefItems(tail(items), tnames, tpset, cons([head(head(items)), xaRecStripRef(nth(1n, head(items)), tnames, tpset)], acc));
  } else if ((pairp(head(items)) &&
    al_truthy(xaProperListP(head(items))) &&
    al_equal(xaListLen(head(items)), 3n))) {
    return xaRecStripRefItems(tail(items), tnames, tpset, cons(
      [head(head(items)), nth(1n, head(items)), xaRecStripRef(nth(2n, head(items)), tnames, tpset)],
      acc
    ));
  } else {
    return xaRecStripRefItems(tail(items), tnames, tpset, cons(head(items), acc));
  }
}

/**
 * Fresh local naming a field read below value `to`: distinct from every enclosing one (it extends `to`'s own
 * name), so a nested `null` / `has` test narrows a variable, never a `map-get` expression.
 */
export function xaRecRfVar(to: unknown): unknown {
  if ((symbolp(to) && (!(to === null)) && al_truthy(xaRefPrefixP(al_str(to), "__xa_rf")))) {
    return stringToSymbol((al_str(to) + "_"));
  } else {
    return stringToSymbol("__xa_rf");
  }
}

/**
 * Conjoins the field predicates of a record over local `to`. Each field is read with the shadow-proof
 * `__xa_b_map-get` into a fresh `let` local the field predicate tests; an optional field only checks when its
 * key is present (`(or (not (__xa_b_map-has to ...)) pred)`, which narrows `to`), so an absent field never traps.
 */
export function xaRecRefineFields(fields: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown, ratab: unknown, depth: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else {
    const f = head(fields);
    const qk = [sym("quote"), stringToSymbol(head(f))];
    const v = xaRecRfVar(to);
    const p0 = xaRecRefineOne(nth(2n, f), v, rtab, tnames, tpset, ctx, ratab, depth);
    const p = ((p0 === null) ? null : [sym("let"), [[v, [sym("__xa_b_map-get"), to, qk]]], p0]);
    const gp = ((p === null) ? null : (al_truthy(nth(1n, f)) ? p : [sym("or"), [sym("__xa_b_not"), [sym("__xa_b_map-has"), to, qk]], p]));
    return xaRecRefineFields(tail(fields), to, rtab, tnames, tpset, ctx, ratab, depth, xaRefConj(acc, gp));
  }
}

/**
 * Predicate a field type contributes over `to`: a nested record recurses (bounded by the depth limit), any
 * other type goes through the ordinary refinement split `xa-ref-type-pred`.
 */
export function xaRecRefineOne(ftype: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown, ratab: unknown, depth: unknown): unknown {
  const rt = xaRecRefineTarget(ftype, ratab);
  if ((!(rt === null))) {
    const _d = xaRecChkDepth((depth + 1n));
    return xaRecRefineFields(xaRecPFields(xaRecParse(rt)), to, rtab, tnames, tpset, ctx, ratab, (depth + 1n), null);
  } else {
    const r = xaRefTypePred(ftype, to, rtab, tnames, tpset, ctx);
    if ((r === null)) {
      return null;
    } else {
      return tail(r);
    }
  }
}

/**
 * Binder contract of a record-typed parameter or return (`(base . pred)`), or nil when no field is refined (or the
 * name is a generic type parameter of `tpset`, which shadows a record alias of the same spelling);
 * the base type keeps its spelling with inline field refinements stripped (`xa-rec-strip-ref`), and alias
 * expansion reduces refined field aliases to their base later.
 */
export function xaRecRefinePred(rawt: unknown, to: unknown, rtab: unknown, tnames: unknown, tpset: unknown, ctx: unknown, ratab: unknown): unknown {
  const rt = xaRefRecalTgt(rawt, ratab, tpset);
  if ((rt === null)) {
    return null;
  } else {
    const p = xaRecRefineFields(xaRecPFields(xaRecParse(rt)), to, rtab, tnames, tpset, ctx, ratab, 1n, null);
    if ((p === null)) {
      return null;
    } else {
      return cons(xaRecStripRef(rawt, tnames, tpset), p);
    }
  }
}

/**
 * True when a record type (directly, under `(? ...)`, or nested in a field) has a field type that may be an
 * inline refinement spec (a list of 3+ items), so the refinement desugar's shallow scan runs on its unit.
 */
export function xaRecRefScanP(typ: unknown): unknown {
  return xaRecRefScanLoop([typ], 0n);
}

/** Worklist worker of `xa-rec-ref-scan-p`, bounded by a node budget. */
export function xaRecRefScanLoop(stk: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 4096n))) {
    return null;
  } else {
    const x = head(stk);
    if (al_truthy(xaRecTypeP(x))) {
      return xaRecRefScanLoop(xaRecRefScanItems(tail(x), tail(stk)), (n + 1n));
    } else if ((pairp(x) &&
      al_truthy(xaProperListP(x)) &&
      al_equal(xaListLen(x), 2n) &&
      al_truthy(xaRecSymIsP(head(x), "?")))) {
      return xaRecRefScanLoop(cons(nth(1n, x), tail(stk)), (n + 1n));
    } else if (((n > 0n) && al_truthy(xaRefSpecMaybeP(x)))) {
      return true;
    } else {
      return xaRecRefScanLoop(tail(stk), (n + 1n));
    }
  }
}

/** Pushes the field type of every `(:k T)` / `(:k :opt T)` item of a record form onto `stk`. */
export function xaRecRefScanItems(items: unknown, stk: unknown): unknown {
  if ((pairp(items) === null)) {
    return stk;
  } else if ((pairp(head(items)) && al_truthy(xaProperListP(head(items))) && (xaListLen(head(items)) >= 2n))) {
    return xaRecRefScanItems(tail(items), cons(head(reverse(head(items))), stk));
  } else {
    return xaRecRefScanItems(tail(items), stk);
  }
}

/**
 * Body-wrapping guard `g` of record-typed parameter `p` prefixed by an inline `mapp` test: the predicate call proves
 * nothing to AIR lowering, while the `mapp` conjunct refines `p` to kind `map` for the whole guarded body, so every
 * `get`/`put` on the parameter takes the inline HAMT path. Any other guard is returned unchanged.
 */
export function xaRecParamGuardRefine(p: unknown, pt: unknown, g: unknown): unknown {
  if (((!(g === null)) && al_truthy(xaTypRecCodeP(pt)))) {
    return [sym("and"), [sym("__xa_b_mapp"), p], g];
  } else {
    return g;
  }
}

/**
 * True for a closed-world record kind (see `xa-air-l-cw-*`): `(M "<canon>")` for a value that passed, or provably
 * satisfies, the record predicate of canonical text `canon`, or `(L (key . kind) ...)` for a map built by a literal
 * `(map)` / keyword `map-put` chain holding exactly those distinct keys. Both are maps; a guard is never `L`.
 */
export function xaRecCwKP(k: unknown): unknown {
  return (pairp(k) && (al_eq(head(k), sym("m")) || al_eq(head(k), sym("l"))));
}

/**
 * Closed-world kind every value passing the record field guard of field type code `fc` has (mirroring
 * `xa-rec-field-guard`): `'any` when the field has no guard, the AIR kind of a primitive guard, `(M canon)` for a
 * nested record, `(O . k)` for a nullable one, and `'none` (never provable) for every other code. `num`/`number` stay
 * `'none`: a user `Num`/`Number` struct, ADT or alias may shadow them, and the field guard then checks that type.
 */
export function xaRecCwFkind(fc: unknown): unknown {
  if ((stringp(fc) && (al_len(fc) >= 5n) && al_truthy(stringEqAt(fc, 0n, "opt:")))) {
    const ik = xaRecCwFkindNonopt(xaAirLStripOptPfx(fc));
    if ((al_eq(ik, sym("any")) || al_eq(ik, sym("none")) || al_equal(ik, "list"))) {
      return ik;
    } else {
      return cons(sym("o"), ik);
    }
  } else {
    return xaRecCwFkindNonopt(fc);
  }
}

/** `xa-rec-cw-fkind` of a code without an `opt:` prefix. */
export function xaRecCwFkindNonopt(fc: unknown): unknown {
  if ((al_equal(fc, 0n) || (fc === null) || al_equal(fc, "bool"))) {
    return sym("any");
  } else if (al_equal(fc, 1n)) {
    return "fix";
  } else if (al_truthy(xaTypRecCodeP(fc))) {
    return [sym("m"), xaRecCodeCanon(fc)];
  } else if ((!stringp(fc))) {
    return sym("none");
  } else if (al_truthy(xaAirLCmodInStrListP(
    fc,
    [
      "i64",
      "int",
      "integer",
      "f64",
      "str",
      "sym",
      "pair",
      "list",
      "map",
      "fn",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    ]
  ))) {
    return xaAirLGuardKindSym(fc);
  } else {
    return sym("none");
  }
}

/** Closed-world field table `(open-p (key required-p fkind) ...)` of a record's canonical text. */
export function xaRecCwFields(canon: unknown): unknown {
  const pr = xaRecCodeParse(("rec:" + canon));
  return cons(xaRecPOpen(pr), xaRecCwFieldsLoop(xaRecPFields(pr), null));
}

/** Worker of `xa-rec-cw-fields` over parsed `(key req canonT)` fields. */
export function xaRecCwFieldsLoop(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    return xaRecCwFieldsLoop(tail(fs), cons([head(f), nth(1n, f), xaRecCwFkind(xaRecFieldCode(nth(2n, f)))], acc));
  }
}

/** True when a value of kind `vk` passes a field guard of closed-world kind `fk`. */
export function xaRecCwValOkP(vk: unknown, fk: unknown): unknown {
  if (al_eq(fk, sym("any"))) {
    return true;
  } else if (al_eq(fk, sym("none"))) {
    return null;
  } else {
    return xaAirLCwSatP(vk, fk);
  }
}

/** Entry `(key . kind)` of key `k` in a literal kind's entry list, else nil. */
export function xaRecCwEnt(k: unknown, ents: unknown): unknown {
  if ((ents === null)) {
    return null;
  } else if (al_equal(head(head(ents)), k)) {
    return head(ents);
  } else {
    return xaRecCwEnt(k, tail(ents));
  }
}

/** Field `(key req fkind)` of key `k` in a closed-world field list, else nil. */
export function xaRecCwField(k: unknown, fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(head(head(fs)), k)) {
    return head(fs);
  } else {
    return xaRecCwField(k, tail(fs));
  }
}

/**
 * True when the literal entries `ents` satisfy every field of `fs`: a required field present, and each present field's
 * value kind passing its guard.
 */
export function xaRecCwLitFieldsOkP(fs: unknown, ents: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else {
    const f = head(fs);
    const hit = xaRecCwEnt(head(f), ents);
    if ((hit === null)) {
      if (al_truthy(nth(1n, f))) {
        return null;
      } else {
        return xaRecCwLitFieldsOkP(tail(fs), ents);
      }
    } else if (al_truthy(xaRecCwValOkP(tail(hit), nth(2n, f)))) {
      return xaRecCwLitFieldsOkP(tail(fs), ents);
    } else {
      return null;
    }
  }
}

/** True when every literal key is a declared field (the exactness a closed record's predicate checks). */
export function xaRecCwLitKeysInP(ents: unknown, fs: unknown): unknown {
  if ((ents === null)) {
    return true;
  } else if ((xaRecCwField(head(head(ents)), fs) === null)) {
    return null;
  } else {
    return xaRecCwLitKeysInP(tail(ents), fs);
  }
}

/** True when every map of literal kind `lk` passes the record predicate of `canon`. */
export function xaRecCwLitSatP(lk: unknown, canon: unknown): unknown {
  const tb = xaRecCwFields(canon);
  return (
    al_truthy(xaRecCwLitFieldsOkP(tail(tb), tail(lk)))
      ? al_or(head(tb), () => xaRecCwLitKeysInP(tail(lk), tail(tb)))
      : null
  );
}

/**
 * True when every value of kind `k` passes record guard kind `g` (`(M canon)`): the same canonical record, or a literal
 * satisfying it. Distinct canonical texts are never related, so any other shape keeps its guard.
 */
export function xaRecCwSatP(k: unknown, g: unknown): unknown {
  if (al_equal(k, g)) {
    return true;
  } else if ((!(al_eq(head(g), sym("m"))))) {
    return null;
  } else if ((pairp(k) && al_eq(head(k), sym("l")))) {
    return xaRecCwLitSatP(k, nth(1n, g));
  } else {
    return null;
  }
}

/**
 * Upper bound of two closed-world kinds at least one of which is a record kind: a literal joins the record it
 * satisfies, and every other mix widens to plain `map` (joined on with the other side).
 */
export function xaRecCwJoinAny(a: unknown, b: unknown): unknown {
  if ((!al_truthy(xaRecCwKP(b)))) {
    return xaAirLCwJoinNonopt("map", b);
  } else if ((!al_truthy(xaRecCwKP(a)))) {
    return xaAirLCwJoinNonopt(a, "map");
  } else if (al_equal(a, b)) {
    return a;
  } else if ((al_eq(head(a), sym("m")) &&
    al_eq(head(b), sym("l")) &&
    al_truthy(xaRecCwLitSatP(b, nth(1n, a))))) {
    return a;
  } else if ((al_eq(head(b), sym("m")) &&
    al_eq(head(a), sym("l")) &&
    al_truthy(xaRecCwLitSatP(a, nth(1n, b))))) {
    return b;
  } else {
    return "map";
  }
}

/** Keyword name of a quoted keyword literal argument AST (`':k` -> `":k"`), else nil. */
export function xaRecCwQkey(x: unknown): unknown {
  if (al_truthy(xaRecKwLitP(x))) {
    return xaRecKwName(nth(1n, x));
  } else {
    return null;
  }
}

/**
 * Closed-world frame of a builtin call: `(rput key bn)` for `put`/`map-put` with a quoted keyword key, `(rget key bn)`
 * for a 2-argument `get`/`map-get` with one, `(rlit keys)` for a keyword-keyed `map` literal (or the empty
 * `(make-map)` its sugar expands from), else `(bi bn argc)`.
 */
export function xaRecCwBiFrame(bn: unknown, args: unknown, argc: unknown): unknown {
  if ((al_equal(argc, 3n) &&
    (al_equal(bn, "put") || al_equal(bn, "map-put")) &&
    (!(xaRecCwQkey(nth(1n, args)) === null)))) {
    return [sym("rput"), xaRecCwQkey(nth(1n, args)), bn];
  } else if ((al_equal(argc, 2n) &&
    (al_equal(bn, "get") || al_equal(bn, "map-get")) &&
    (!(xaRecCwQkey(nth(1n, args)) === null)))) {
    return [sym("rget"), xaRecCwQkey(nth(1n, args)), bn];
  } else if ((al_equal(argc, 0n) && al_equal(bn, "make-map"))) {
    return [sym("rlit"), null];
  } else if ((al_equal(bn, "map") && (!(al_eq(xaRecCwLitKeys(args, null), sym("bad")))))) {
    return [sym("rlit"), xaRecCwLitKeys(args, null)];
  } else {
    const vf = xaVlinSvCwFrame(bn, args, argc);
    if ((vf === null)) {
      return [sym("bi"), bn, argc];
    } else {
      return vf;
    }
  }
}

/**
 * Keys of a `(map ':k1 v1 ...)` literal's argument ASTs in order, or `'bad` unless every key is a quoted keyword and
 * the arguments pair up.
 */
export function xaRecCwLitKeys(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else if (((!pairp(args)) || (!pairp(tail(args))) || (xaRecCwQkey(head(args)) === null))) {
    return sym("bad");
  } else {
    return xaRecCwLitKeys(tail(tail(args)), cons(xaRecCwQkey(head(args)), acc));
  }
}

/**
 * Literal kind of the entries `keys` with value kinds at the odd positions of `kinds` (push order), inserted in order
 * like the `map-put` chain the literal lowers to, so a repeated key keeps its last value.
 */
export function xaRecCwLitKind(keys: unknown, kinds: unknown, ents: unknown): unknown {
  if (((keys === null) || (!pairp(kinds)) || (!pairp(tail(kinds))))) {
    return cons(sym("l"), ents);
  } else {
    return xaRecCwLitKind(tail(keys), tail(tail(kinds)), xaAppendFast(xaRecCwDropEnt(head(keys), ents, null), [cons(head(keys), xaAirLCwK1(nth(1n, kinds)))]));
  }
}

/**
 * Kind of a keyword `put` of a value of kind `kv` under key `k` into a map of kind `k0`: a record stays itself when the
 * value passes the field's guard (or the key is an extra key of an open record), a literal records the entry, and
 * anything else takes the builtin's own result kind.
 */
export function xaRecCwPutKind(k: unknown, bn: unknown, ks: unknown, ctx: unknown): unknown {
  const k0 = head(ks);
  const kv = nth(2n, ks);
  if (al_eq(k0, sym("bot"))) {
    return sym("bot");
  } else if ((pairp(k0) && al_eq(head(k0), sym("m")))) {
    const tb = xaRecCwFieldsMemo(nth(1n, k0), ctx);
    const f = xaRecCwField(k, tail(tb));
    if ((f === null)) {
      if (al_truthy(head(tb))) {
        return k0;
      } else {
        return "map";
      }
    } else if (al_truthy(xaRecCwValOkP(kv, nth(2n, f)))) {
      return k0;
    } else {
      return "map";
    }
  } else if ((pairp(k0) && al_eq(head(k0), sym("l")))) {
    return cons(sym("l"), xaAppendFast(xaRecCwDropEnt(k, tail(k0), null), [cons(k, kv)]));
  } else {
    return xaAirLCwBiKind(bn, 3n, ks);
  }
}

/** Literal entries without key `k`. */
export function xaRecCwDropEnt(k: unknown, ents: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return reverse(acc);
  } else if (al_equal(head(head(ents)), k)) {
    return xaRecCwDropEnt(k, tail(ents), acc);
  } else {
    return xaRecCwDropEnt(k, tail(ents), cons(head(ents), acc));
  }
}

/**
 * Kind of a keyword `get` of key `k` from a map of kind `k0`: a required record field's guard kind (nullable for an
 * optional field), a literal entry's kind (`nil` when absent), else the builtin's own result kind.
 */
export function xaRecCwGetKind(k: unknown, bn: unknown, ks: unknown, ctx: unknown): unknown {
  const k0 = head(ks);
  if (al_eq(k0, sym("bot"))) {
    return sym("bot");
  } else if ((pairp(k0) && al_eq(head(k0), sym("m")))) {
    const f = xaRecCwField(k, tail(xaRecCwFieldsMemo(nth(1n, k0), ctx)));
    if (((f === null) || al_eq(nth(2n, f), sym("any")) || al_eq(nth(2n, f), sym("none")))) {
      return sym("none");
    } else if (al_truthy(nth(1n, f))) {
      return nth(2n, f);
    } else {
      return xaAirLCwJoin("nil", nth(2n, f));
    }
  } else if ((pairp(k0) && al_eq(head(k0), sym("l")))) {
    const e = xaRecCwEnt(k, tail(k0));
    if ((e === null)) {
      return "nil";
    } else {
      return tail(e);
    }
  } else {
    return xaAirLCwBiKind(bn, 2n, ks);
  }
}

/**
 * Run one closed-world record frame (`rput`, `rget`, `rlit`) over kind stack `vs`, returning `(new-stack . ctx)` (the
 * context's field-table memo slot 9 is filled for the record a `put`/`get` reads).
 */
export function xaRecCwStep(fr: unknown, vs: unknown, ctx: unknown): unknown {
  if (al_eq(head(fr), sym("vop"))) {
    return xaVlinSvCwStep(fr, vs, ctx);
  } else if (al_eq(head(fr), sym("rlit"))) {
    const pr = xaAirLCwTake(vs, al_wrap((2n * xaListLen(nth(1n, fr)))), null);
    return cons(cons(xaRecCwLitKind(nth(1n, fr), head(pr), null), tail(pr)), ctx);
  } else {
    const putP = al_eq(head(fr), sym("rput"));
    const pr = xaAirLCwTake(vs, (al_truthy(putP) ? 3n : 2n), null);
    const ks = xaAirLCwK1All(head(pr), null);
    const k0 = head(ks);
    const ctx1 = ((pairp(k0) && al_eq(head(k0), sym("m"))) ? xaRecCwMemoFill(nth(1n, k0), ctx) : ctx);
    return cons(
      cons(
        (
          al_truthy(putP)
            ? xaRecCwPutKind(nth(1n, fr), nth(2n, fr), ks, ctx1)
            : xaRecCwGetKind(nth(1n, fr), nth(2n, fr), ks, ctx1)
        ),
        tail(pr)
      ),
      ctx1
    );
  }
}

/** Closed-world field table of `canon` from the context memo (slot 9), parsing it when absent. */
export function xaRecCwFieldsMemo(canon: unknown, ctx: unknown): unknown {
  const hit = xaSbGetVal(canon, al_vec_ref(ctx, 9n));
  if ((hit === null)) {
    return xaRecCwFields(canon);
  } else {
    return hit;
  }
}

/** Context with `canon`'s closed-world field table memoized in slot 9 (field tables are never nil). */
export function xaRecCwMemoFill(canon: unknown, ctx: unknown): unknown {
  if (al_truthy(xaSbHasP(canon, al_vec_ref(ctx, 9n)))) {
    return ctx;
  } else {
    return xaAirLCwCtxSet(ctx, 9n, xaSbPut(canon, xaRecCwFields(canon), al_vec_ref(ctx, 9n)));
  }
}

/**
 * Struct kind of a raw struct constructor `(__xa_raw_{f64,i64}_struct 'tag f1 ... fn)`: its `n` fields and tag are
 * exactly what the struct guard checks (the plain raw kind when the tag is not a symbol).
 */
export function xaAirLCwRawCtorKind(f64P: unknown, args: unknown, argc: unknown): unknown {
  const tg = (pairp(args) ? xaAirLUnwrapTagSym(head(args)) : null);
  if ((symbolp(tg) && (!(tg === null)) && (argc >= 2n))) {
    return [
      sym("s"),
      (al_truthy(f64P) ? sym("raw-f64-struct") : sym("raw-i64-struct")),
      al_wrap((argc - 1n)),
      symbolToString(tg)
    ];
  } else if (al_truthy(f64P)) {
    return "raw-f64-struct";
  } else {
    return "raw-i64-struct";
  }
}

/**
 * Struct/tuple kind of a builtin `(vec x0 ...)` call: boxed struct when `x0` is a quoted non-nil symbol, ADT tag range
 * with exact length when `x0` is a fixnum literal, else plain tuple `(S tup argc)`.
 */
export function xaAirLCwVecLitKind(args: unknown, argc: unknown): unknown {
  const a0 = (pairp(args) ? head(args) : null);
  if ((argc < 1n)) {
    return [sym("s"), sym("tup"), 0n];
  } else if ((pairp(a0) &&
    al_truthy(xaAirProperListP(a0)) &&
    (xaListLen(a0) === 2n) &&
    al_truthy(xaAirLSymEq(head(a0), "quote")) &&
    symbolp(nth(1n, a0)) &&
    (!(nth(1n, a0) === null)))) {
    return [sym("s"), sym("struct"), al_wrap((argc - 1n)), symbolToString(nth(1n, a0))];
  } else if ((numberp(a0) && (!f64p(a0)) && al_truthy(xaAirLFixnumFits(a0)))) {
    return [sym("r"), a0, a0, argc];
  } else {
    return [sym("s"), sym("tup"), argc];
  }
}

/** The kind a verified plain-vector hypothesis assumes: a plain boxed vector of unknown length. */
export function xaCwhPlainKind(): unknown {
  return [sym("s"), sym("tup"), null];
}

/**
 * True when every value of closed-world kind `k` is a plain tag-5 boxed vector (subtag 104): a plain vector or tuple,
 * a boxed struct, a `pvec` root, or an ADT value (`(R lo hi ...)`, which also types a vector literal whose first
 * element is a fixnum).
 */
export function xaCwhPlainKP(k: unknown): unknown {
  return (
    pairp(k) &&
    (
      pairp(tail(k)) &&
      (
        al_eq(head(k), sym("r")) ||
        (
          al_eq(head(k), sym("s")) &&
          (
            al_eq(nth(1n, k), sym("tup")) ||
            (al_eq(nth(1n, k), sym("struct")) || al_eq(nth(1n, k), sym("pvec")))
          )
        )
      )
    )
  );
}

/** True when an argument of kind `k` satisfies hypothesis `h` (`'bot`, a value that never arrives, satisfies all). */
export function xaCwhSatP(k: unknown, h: unknown): unknown {
  if (al_eq(k, sym("bot"))) {
    return true;
  } else if (al_truthy(xaCwhPlainKP(h))) {
    return xaCwhPlainKP(k);
  } else {
    return xaAirLCwSatP(k, h);
  }
}

/**
 * Hypothesis-eligible helpers: non-entry `def-` definitions that are neither hook names nor explicitly exported,
 * mapped to their def records (a name defined twice maps to `'dup` and is never eligible). A unit record predicate
 * `__xa_recg_*` never is: synthesized guards call it before their parameter's guard kind holds, which the walk (binding
 * each parameter to its guard kind throughout the body) would otherwise count as a proof.
 */
export function xaCwhElig(defs: unknown, locals: unknown, exports: unknown, tfn: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    return xaCwhElig(tail(defs), locals, exports, tfn, ((!(stringp(nm) && al_truthy(xaSbGetVal(nm, locals)))) ? acc : (al_truthy(xaSbHasP(nm, acc)) ? xaSbPut(nm, sym("dup"), acc) : (((!(nth(5n, d) === null)) ||
      al_equal(nm, tfn) ||
      al_truthy(xaAirLCwHookNameP(nm)) ||
      al_truthy(xaSbHasP(nm, exports)) ||
      al_truthy(stringEqAt(nm, 0n, "__xa_recg_"))) ? acc : xaSbPut(nm, d, acc)))));
  }
}

/** True when `nm` is a hypothesis-eligible helper of the closed-world context `ctx`. */
export function xaCwhEligP(nm: unknown, ctx: unknown): unknown {
  const eh = al_vec_ref(ctx, 10n);
  return (pairp(eh) && pairp(xaSbGetVal(nm, head(eh))));
}

/** Guard kinds of `nm`'s parameters with each hypothesis of `nm` in force taking its slot's place. */
export function xaCwhGuards(nm: unknown, gs: unknown, ctx: unknown): unknown {
  const eh = al_vec_ref(ctx, 10n);
  const hs = (pairp(eh) ? xaSbGetVal(nm, tail(eh)) : null);
  if ((hs === null)) {
    return gs;
  } else {
    return xaCwhZipGuards(hs, gs, null);
  }
}

/** Worker of `xa-cwh-guards`: a hypothesis wins over the guard kind of its slot. */
export function xaCwhZipGuards(hs: unknown, gs: unknown, acc: unknown): unknown {
  if (((!pairp(hs)) && (!pairp(gs)))) {
    return reverse(acc);
  } else {
    return xaCwhZipGuards((pairp(hs) ? tail(hs) : null), (pairp(gs) ? tail(gs) : null), cons(((pairp(hs) && (!(head(hs) === null))) ? head(hs) : (pairp(gs) ? head(gs) : null)), acc));
  }
}

/** Track one direct call of eligible helper `nm` with argument kinds `kinds` in context slot 11. */
export function xaCwhNote(nm: unknown, kinds: unknown, ctx: unknown): unknown {
  const eh = al_vec_ref(ctx, 10n);
  if (((!pairp(eh)) || (!(pairp(xaSbGetVal(nm, head(eh))))))) {
    return ctx;
  } else {
    const tr = al_vec_ref(ctx, 11n);
    const old = xaSbGetVal(nm, tr);
    const n = xaListLen(nth(1n, xaSbGetVal(nm, head(eh))));
    return xaAirLCwCtxSet(
      ctx,
      11n,
      xaSbPut(
        nm,
        xaCwhMerge(xaAirLNthOrNil(old, 0n), xaAirLNthOrNil(old, 1n), xaAirLNthOrNil(old, 2n), al_bool((old === null)), kinds, xaSbGetVal(nm, tail(eh)), n, null, null, null),
        tr
      )
    );
  }
}

/**
 * Per-parameter call tracking `(recs plains oks)`: the record kind every call passing one passed (`'mix` for two
 * different ones), whether some call passed a plain vector, and whether every call satisfied the slot's hypothesis.
 */
export function xaCwhMerge(rs: unknown, ps: unknown, oks: unknown, fresh: unknown, ks: unknown, hs: unknown, n: unknown, racc: unknown, pacc: unknown, oacc: unknown): unknown {
  if ((n <= 0n)) {
    return [reverse(racc), reverse(pacc), reverse(oacc)];
  } else {
    const k = (pairp(ks) ? xaAirLCwK1(head(ks)) : sym("none"));
    const r0 = (pairp(rs) ? head(rs) : null);
    const h = (pairp(hs) ? head(hs) : null);
    const r1 = ((!al_truthy(xaRecCwKP(k))) ? r0 : (((r0 === null) || al_equal(r0, k)) ? k : sym("mix")));
    const p1 = (((pairp(ps) && al_truthy(head(ps))) || al_truthy(xaCwhPlainKP(k))) ? true : null);
    const o1 = (
      ((al_truthy(fresh) || (pairp(oks) && al_truthy(head(oks)))) &&
        ((h === null) || al_truthy(xaCwhSatP(k, h))))
        ? true
        : null
    );
    return xaCwhMerge((pairp(rs) ? tail(rs) : null), (pairp(ps) ? tail(ps) : null), (pairp(oks) ? tail(oks) : null), fresh, (pairp(ks) ? tail(ks) : null), (pairp(hs) ? tail(hs) : null), al_wrap((n - 1n)), cons(r1, racc), cons(p1, pacc), cons(o1, oacc));
  }
}

/**
 * One closed-world walk under hypotheses `hyps`, returning `(list sr ctx1 logs)` so `xa-cwh-solve` can reuse the base
 * pass's converged return kinds, caller graph, and logs for incremental hypothesis iterations.
 */
// local
function xaCwhPassRaw(defs: unknown, sqs: unknown, ir: unknown, cands: unknown, fnSigs: unknown, elig: unknown, hyps: unknown): unknown {
  const names = tail(ir);
  const bottoms = xaAirLCwBotKinds(names, new Map());
  const eh = cons(elig, hyps);
  const ctx0 = [
    cands,
    fnSigs,
    new Map(),
    new Map(),
    bottoms,
    new Map(),
    null,
    null,
    new Map(),
    new Map(),
    eh,
    new Map(),
    new Map()
  ];
  const fx_2 = xaAirLCwFix(
    names,
    bottoms,
    head(ir),
    ctx0,
    al_wrap((al_wrap((8n * xaListLen(names))) + 64n)),
    new Map()
  );
  const ctx1 = head(fx_2);
  const sctx = [
    cands,
    fnSigs,
    xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
    new Map(),
    al_vec_ref(ctx1, 4n),
    new Map(),
    null,
    null,
    al_vec_ref(ctx1, 8n),
    al_vec_ref(ctx1, 9n),
    eh,
    new Map(),
    new Map()
  ];
  const sr = (
    (tail(fx_2) === null)
      ? xaAirLCwScanDefs(defs, sqs, sctx, new Map())
      : xaAirLCwScanLogged(defs, sqs, head(ir), tail(fx_2), sctx, new Map())
  );
  return [sr, ctx1, tail(fx_2)];
}

/**
 * One closed-world walk under hypotheses `hyps` (the return-kind fixpoint, then the final scan), returning its
 * `(ctx . body-kinds)`; `ir` is xa-air-l-cw-infer-defs of `defs`.
 */
export function xaCwhPass(defs: unknown, sqs: unknown, ir: unknown, cands: unknown, fnSigs: unknown, elig: unknown, hyps: unknown): unknown {
  return nth(0n, xaCwhPassRaw(defs, sqs, ir, cands, fnSigs, elig, hyps));
}

/** Seeds the backward BFS queue and seen set with every hypothesis target in `dm`, then runs `xa-cwh-aff-bfs`. */
// local
/** @unique seen: !map */
function xaCwhAffSeed(ks: unknown, callers: unknown, dm: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>): unknown {
  if ((ks === null)) {
    return xaCwhAffBfs(wl, null, callers, dm, seen, wl);
  } else {
    const nm = head(ks);
    if ((al_truthy(xaSbHasP(nm, dm)) && (!seen.has(nm)))) {
      return xaCwhAffSeed(tail(ks), callers, dm, cons(nm, wl), mapPut(seen, nm, true));
    } else {
      return xaCwhAffSeed(tail(ks), callers, dm, wl, seen);
    }
  }
}

/**
 * Backward BFS over caller graph `callers`: collects every inferred def in `dm` that is in `hyps` or transitively calls
 * one, returning `(aff-list . aff-set)`.
 */
// local
/** @unique seen: !map */
function xaCwhAffBfs(wl: unknown, csRem: unknown, callers: unknown, dm: unknown, seen: ReadonlyMap<unknown, unknown>, acc: unknown): unknown {
  if (pairp(csRem)) {
    const c = head(csRem);
    if ((al_truthy(xaSbHasP(c, dm)) && (!seen.has(c)))) {
      return xaCwhAffBfs(cons(c, wl), tail(csRem), callers, dm, mapPut(seen, c, true), cons(c, acc));
    } else {
      return xaCwhAffBfs(wl, tail(csRem), callers, dm, seen, acc);
    }
  } else if ((wl === null)) {
    return cons(acc, seen);
  } else {
    const nm = head(wl);
    const cs = xaSbGetVal(nm, callers);
    return xaCwhAffBfs(tail(wl), ((cs === null) ? null : mapKeys(cs)), callers, dm, seen, acc);
  }
}

/** Resets return kinds of affected defs `xs` to `'bot` while leaving all unaffected entries of `rk` intact. */
// local
function xaCwhResetRk(xs: unknown, rk: unknown): unknown {
  if ((xs === null)) {
    return rk;
  } else {
    return xaCwhResetRk(tail(xs), xaSbPut(head(xs), sym("bot"), rk));
  }
}

/**
 * Incremental closed-world walk under `hyps`: re-runs `xa-air-l-cw-fix` only on the backward-reachable affected subset
 * from `hyps` (reusing `base`'s converged return kinds, caller graph, memo caches, and logs for all unaffected defs).
 */
// local
function xaCwhPassInc(defs: unknown, sqs: unknown, ir: unknown, cands: unknown, fnSigs: unknown, elig: unknown, hyps: unknown, base: unknown): unknown {
  const logs0 = nth(2n, base);
  if ((logs0 === null)) {
    return xaCwhPass(defs, sqs, ir, cands, fnSigs, elig, hyps);
  } else {
    const dm = head(ir);
    const names = tail(ir);
    const ctxB = nth(1n, base);
    const rk0 = al_vec_ref(ctxB, 4n);
    const callers0 = al_vec_ref(ctxB, 5n);
    const bcache0 = al_vec_ref(ctxB, 8n);
    const rcache0 = al_vec_ref(ctxB, 9n);
    const aff = xaCwhAffSeed(mapKeys(hyps), callers0, dm, null, new Map());
    const affList = head(aff);
    const affSet = tail(aff);
    const eh = cons(elig, hyps);
    if ((affList === null)) {
      const sctx = [
        cands,
        fnSigs,
        xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
        new Map(),
        rk0,
        new Map(),
        null,
        null,
        bcache0,
        rcache0,
        eh,
        new Map(),
        new Map()
      ];
      return xaAirLCwScanLogged(defs, sqs, dm, logs0, sctx, new Map());
    } else {
      const rkSeed = xaCwhResetRk(affList, rk0);
      const ctx0 = [
        cands,
        fnSigs,
        new Map(),
        new Map(),
        rkSeed,
        callers0,
        null,
        null,
        bcache0,
        rcache0,
        eh,
        new Map(),
        new Map()
      ];
      const fx_2 = xaAirLCwFix(affList, affSet, dm, ctx0, al_wrap((al_wrap((8n * xaListLen(names))) + 64n)), logs0);
      const ctx1 = head(fx_2);
      const sctx = [
        cands,
        fnSigs,
        xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
        new Map(),
        al_vec_ref(ctx1, 4n),
        new Map(),
        null,
        null,
        al_vec_ref(ctx1, 8n),
        al_vec_ref(ctx1, 9n),
        eh,
        new Map(),
        new Map()
      ];
      if ((tail(fx_2) === null)) {
        return xaAirLCwScanDefs(defs, sqs, sctx, new Map());
      } else {
        return xaAirLCwScanLogged(defs, sqs, dm, tail(fx_2), sctx, new Map());
      }
    }
  }
}

/**
 * Closed-world analysis with verified parameter kind hypotheses: the walk without hypotheses when no helper seeds one,
 * else the first walk under which every remaining hypothesis holds (at most 5 rounds, then none).
 */
export function xaCwhSolve(defs: unknown, sqs: unknown, cands: unknown, fnSigs: unknown, elig: unknown): unknown {
  const ir = xaAirLCwInferDefs(defs, sqs, new Map(), null);
  const b0 = xaCwhPassRaw(defs, sqs, ir, cands, fnSigs, elig, new Map());
  const sr0 = nth(0n, b0);
  const seeds = xaCwhSeeds(defs, sqs, elig, head(sr0), new Map());
  if ((al_len(seeds) === 0n)) {
    return sr0;
  } else {
    return xaCwhIterInc(defs, sqs, ir, cands, fnSigs, elig, seeds, sr0, b0, 0n);
  }
}

/** Incremental re-walk under `hyps` until no hypothesis fails; `sr0`/`b0` hold the base walk without hypotheses. */
// local
function xaCwhIterInc(defs: unknown, sqs: unknown, ir: unknown, cands: unknown, fnSigs: unknown, elig: unknown, hyps: unknown, sr0: unknown, b0: unknown, round: unknown): unknown {
  const sr = xaCwhPassInc(defs, sqs, ir, cands, fnSigs, elig, hyps, b0);
  const pr = xaCwhPrune(mapKeys(hyps), hyps, al_vec_ref(head(sr), 11n), al_vec_ref(head(sr), 3n), null);
  if ((!al_truthy(tail(pr)))) {
    return sr;
  } else if (((round >= 4n) || (al_len(head(pr)) === 0n))) {
    return sr0;
  } else {
    return xaCwhIterInc(defs, sqs, ir, cands, fnSigs, elig, head(pr), sr0, b0, al_wrap((round + 1n)));
  }
}

/** Hypotheses without the ones a call failed (all of a helper that escaped or was never called); `(hyps . changed)`. */
export function xaCwhPrune(names: unknown, hyps: unknown, tr: unknown, esc: unknown, changed: unknown): unknown {
  if ((names === null)) {
    return cons(hyps, changed);
  } else {
    const nm = head(names);
    const te = xaSbGetVal(nm, tr);
    const hs = xaSbGetVal(nm, hyps);
    const nhs = (((te === null) || al_truthy(xaSbHasP(nm, esc))) ? null : xaCwhKeep(hs, nth(2n, te), null));
    if (al_equal(nhs, hs)) {
      return xaCwhPrune(tail(names), hyps, tr, esc, changed);
    } else if (al_truthy(xaAirLHasNonnilP(nhs))) {
      return xaCwhPrune(tail(names), xaSbPut(nm, nhs, hyps), tr, esc, true);
    } else {
      return xaCwhPrune(tail(names), mapDel(hyps, nm), tr, esc, true);
    }
  }
}

/** Hypotheses `hs` with each slot every call did not satisfy (`oks`) cleared. */
export function xaCwhKeep(hs: unknown, oks: unknown, acc: unknown): unknown {
  if ((!pairp(hs))) {
    return reverse(acc);
  } else {
    return xaCwhKeep(tail(hs), (pairp(oks) ? tail(oks) : null), cons((((!(head(hs) === null)) && pairp(oks) && al_truthy(head(oks))) ? head(hs) : null), acc));
  }
}

/**
 * Seed hypotheses from the tracking of a walk without them: per eligible, non-escaped helper, its parameters' seeds. A
 * plain-vector seed needs a single-form, setq-free, self-tail loop body: the shape whose entry guards the self-tail
 * bypass (xa-air-l-s1-plan) skips on every iteration.
 */
export function xaCwhSeeds(defs: unknown, sqs: unknown, elig: unknown, ctx: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const te = (
      (stringp(nm) &&
        al_eq(xaSbGetVal(nm, elig), d) &&
        (!(al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 3n))))))
        ? xaSbGetVal(nm, al_vec_ref(ctx, 11n))
        : null
    );
    const body = nth(4n, d);
    const sq = head(sqs);
    const loopP = (
      pairp(te)
        ? (
          pairp(body)
            ? (
              (tail(body) === null)
                ? (
                  ((sq === null) || (al_len(sq) === 0n))
                    ? (
                      al_truthy(xaAirLCwTailSelfP(nm, body))
                        ? xaAirLS1MentionsP([head(body)], stringToSymbol(nm))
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
    const hs = (
      (te === null)
        ? null
        : xaCwhSeedParams(nth(9n, d), xaAirLCwGuards(d), nth(0n, te), nth(1n, te), sq, loopP, null)
    );
    return xaCwhSeeds(tail(defs), tail(sqs), elig, ctx, (al_truthy(xaAirLHasNonnilP(hs)) ? xaSbPut(nm, hs, acc) : acc));
  }
}

/**
 * Per-parameter seeds: the record kind every record-passing call agreed on, for an unguarded or `map`-guarded
 * parameter, or the plain-vector kind for an unguarded or `vec`-guarded loop parameter some call passes one; never a
 * parameter the body reassigns (`sq`).
 */
export function xaCwhSeedParams(rnames: unknown, gs: unknown, rs: unknown, ps: unknown, sq: unknown, loopP: unknown, acc: unknown): unknown {
  if ((!pairp(rnames))) {
    return reverse(acc);
  } else {
    const pn = head(rnames);
    const g = (pairp(gs) ? head(gs) : null);
    const r = (pairp(rs) ? head(rs) : null);
    const h = (((!stringp(pn)) || ((!(sq === null)) && al_truthy(xaSbHasP(pn, sq)))) ? null : ((((g === null) || al_equal(g, "map")) && al_truthy(xaRecCwKP(r))) ? r : (al_equal(g, "list") ? "plist" : ((al_truthy(loopP) && pairp(ps) && al_truthy(head(ps)) && ((g === null) || al_equal(g, "vec"))) ? xaCwhPlainKind() : null))));
    return xaCwhSeedParams(tail(rnames), (pairp(gs) ? tail(gs) : null), (pairp(rs) ? tail(rs) : null), (pairp(ps) ? tail(ps) : null), sq, loopP, cons(h, acc));
  }
}

/**
 * Apply verified hypotheses (`eh`, context slot 10) to the rewritten definitions: a `(kind map)` fact on each record
 * parameter, and a never-failing `__xa_plain_vec_p` guard around the body for each plain-vector one.
 */
export function xaCwhApplyDefs(defs: unknown, sqs: unknown, eh: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const hs = ((pairp(eh) && stringp(nth(0n, d))) ? xaSbGetVal(nth(0n, d), tail(eh)) : null);
    return xaCwhApplyDefs(tail(defs), tail(sqs), eh, cons(
      (
        (hs === null)
          ? d
          : xaDwsDefKeep(
            d,
            cons(
              nth(0n, d),
              cons(
                xaCwhMapFacts(nth(1n, d), hs, null),
                cons(
                  nth(2n, d),
                  cons(nth(3n, d), cons(xaCwhWrapPlain(nth(4n, d), nth(9n, d), hs), xaAirLDefTail(d, 5n)))
                )
              )
            )
          )
      ),
      acc
    ));
  }
}

/** Parameter specs with `(kind map)` / `(kind list)` added for verified record / proper-list hypotheses. */
export function xaCwhMapFacts(ps: unknown, hs: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const f0 = ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) ? nth(2n, p) : null);
    const h = (pairp(hs) ? head(hs) : null);
    const nf = (al_truthy(xaRecCwKP(h)) ? ["kind", "map"] : (al_equal(h, "plist") ? ["kind", "list"] : null));
    const addP = (
      al_bool((!(nf === null))) &&
      (pairp(p) && (pairp(tail(p)) && al_bool((!(al_truthy(xaAirH2lBceMemFactP(nf, f0)))))))
    );
    return xaCwhMapFacts(tail(ps), (pairp(hs) ? tail(hs) : null), cons((al_truthy(addP) ? [nth(0n, p), nth(1n, p), cons(nf, f0)] : p), acc));
  }
}

/**
 * Single-form body wrapped in one `(if (__xa_plain_vec_p p) ... (__xa_b_error ...))` guard per plain-vector parameter,
 * the synthesized guard shape xa-air-l-s1-plan peels.
 */
export function xaCwhWrapPlain(body: unknown, rnames: unknown, hs: unknown): unknown {
  if (((!pairp(body)) || (!(tail(body) === null)))) {
    return body;
  } else {
    return [xaCwhWrapPlainLoop(head(body), rnames, hs)];
  }
}

/** Worker of `xa-cwh-wrap-plain`. */
export function xaCwhWrapPlainLoop(core: unknown, rnames: unknown, hs: unknown): unknown {
  if (((!pairp(rnames)) || (!pairp(hs)))) {
    return core;
  } else {
    return xaCwhWrapPlainLoop((
      (al_truthy(xaCwhPlainKP(head(hs))) && stringp(head(rnames)))
        ? [
          sym("if"),
          [sym("__xa_plain_vec_p"), stringToSymbol(head(rnames))],
          core,
          [sym("__xa_b_error"), "Runtime type error\n"]
        ]
        : core
    ), tail(rnames), tail(hs));
  }
}

// local
function xaAirOptGvnValElStoreP(op: unknown, args: unknown, valtbl: unknown): unknown {
  if ((al_equal(op, "l.storex") &&
    pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    pairp(tail(tail(tail(args)))) &&
    pairp(tail(tail(tail(tail(args))))))) {
    const base = nth(1n, args);
    const idx = nth(2n, args);
    const off = nth(4n, args);
    return (
      al_eq(xaAirVOpTag(base), sym("var"))
        ? (
          al_truthy(xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(base), valtbl), "val"))
            ? (
              al_eq(xaAirVOpTag(off), sym("imm-i")) &&
              (
                numberp(xaAirVOpArg1(off)) &&
                (
                  al_bool((xaAirVOpArg1(off) >= 11n)) &&
                  al_bool((!(al_eq(xaAirVOpTag(idx), sym("imm-i")) &&
                    numberp(xaAirVOpArg1(idx)) &&
                    (xaAirVOpArg1(idx) < 0n))))
                )
              )
            )
            : null
        )
        : null
    );
  } else if ((al_equal(op, "l.store") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
    const base = nth(1n, args);
    const off = nth(2n, args);
    return (
      al_eq(xaAirVOpTag(base), sym("var"))
        ? (
          al_truthy(xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(base), valtbl), "val"))
            ? (
              al_eq(xaAirVOpTag(off), sym("imm-i")) &&
              (numberp(xaAirVOpArg1(off)) && al_bool((xaAirVOpArg1(off) >= 11n)))
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

// local
function xaAirOptGvnStoreKeepKeyP(k: unknown, valElP: unknown, valtbl: unknown): unknown {
  if ((!al_truthy(xaAirOptGvnKeyMemP(k)))) {
    return true;
  } else if ((!al_truthy(valElP))) {
    return null;
  } else if (al_equal(k, "l.tc.load:sandbox")) {
    return true;
  } else if (al_truthy(stringEqAt(k, 0n, "l.load.imm:"))) {
    return true;
  } else if (al_truthy(stringEqAt(k, 0n, "l.load:var:-5:i64:"))) {
    return true;
  } else if ((al_truthy(stringEqAt(k, 0n, "l.load:var:3:i64:")) && (al_len(k) > 17n))) {
    return xaAirOptLicmPvecKindP(xaAirVValFacts(al_sub(k, 17n, al_len(k)), valtbl));
  } else {
    return null;
  }
}

/** Filter GVN state across a plain store via O(1) safe-pm check + unordered `map-fold` (zero `map-keys` sort). */
export function xaAirOptGvnFilterStore(av: unknown, op: unknown, args: unknown, valtbl: unknown): unknown {
  const m = al_vec_ref(av, 0n);
  const spm = xaAirOptGvnAvSafe(av);
  if (((al_len(m) === 0n) || al_eq(al_vec_ref(spm, 0n), m))) {
    return av;
  } else {
    const valElP = xaAirOptGvnValElStoreP(op, args, valtbl);
    const pm = al_map_fold(((acc, k, ent) => {
      if (((!(ent === null)) && al_truthy(xaAirOptGvnStoreKeepKeyP(k, valElP, valtbl)))) {
        return xaAirOptPmapAdd(acc, k, ent);
      } else {
        return acc;
      }
    }), xaAirOptPmapEmpty(), m);
    if ((al_vec_ref(pm, 2n) === al_len(m))) {
      return av;
    } else {
      return [al_vec_ref(pm, 0n), al_vec_ref(pm, 1n), al_vec_ref(pm, 2n), spm];
    }
  }
}

// local
function xaAirPtwKindOkP(k: unknown): unknown {
  return (
    al_eq(k, sym("i64")) ||
    (
      al_eq(k, sym("f64")) ||
      (al_eq(k, sym("i32")) || (al_eq(k, sym("f32")) || al_eq(k, sym("u8"))))
    )
  );
}

// local
function xaAirPtwKindStr(k: unknown): unknown {
  if (al_eq(k, sym("i64"))) {
    return "i64-vec";
  } else if (al_eq(k, sym("f64"))) {
    return "f64-vec";
  } else if (al_eq(k, sym("i32"))) {
    return "i32-vec";
  } else if (al_eq(k, sym("f32"))) {
    return "f32-vec";
  } else if (al_eq(k, sym("u8"))) {
    return "u8-vec";
  } else {
    return null;
  }
}

// local
function xaAirPtwTrapRtP(rtn: unknown): unknown {
  return (
    stringp(rtn)
      ? (
        (!(al_equal(rtn, "rt_err_i64_msg")))
          ? al_or(
            stringEqAt(rtn, 0n, "rt_err_"),
            () => al_or(
              stringEqAt(rtn, 0n, "rt_prim_oob"),
              () => al_or(stringEqAt(rtn, 0n, "rt_w1d_err_"), () => al_equal(rtn, "rt_sb_stack_err"))
            )
          )
          : null
      )
      : null
  );
}

/**
 * Pure read-only zero-alloc-on-return runtime callees safe inside `<fn>__pwf` twins (cannot allocate or trigger GC on
 * any returning path, so the entry `rt_w1d_vec_writable` proof holds; `rt_b_vec_ref` is excluded because raw-f64
 * structs box via `rt_f64_box`; `rt_b_u8_vec_eq_range` never charges sandbox fuel since twin entry proves `sandbox != 2`).
 */
// local
function xaAirPtwRoRtP(rtn: unknown): unknown {
  return (
    stringp(rtn) &&
    (
      al_equal(rtn, "rt_b_u8_vec_ref") ||
      (
        al_equal(rtn, "rt_b_i32_vec_ref") ||
        (
          al_equal(rtn, "rt_b_u8_vec_u16_at") ||
          (
            al_equal(rtn, "rt_b_u8_vec_u32_at") ||
            (
              al_equal(rtn, "rt_b_u8_vec_u56_at") ||
              (
                al_equal(rtn, "rt_b_char_code_at") ||
                (
                  al_equal(rtn, "rt_b_u8_vec_eq_range") ||
                  (al_equal(rtn, "rt_b_car") || al_equal(rtn, "rt_b_cdr"))
                )
              )
            )
          )
        )
      )
    )
  );
}

// local
function xaAirPtwFbipRtP(rtn: unknown): unknown {
  const k = xaAirPwfRtKind(rtn);
  return ((!(k === null)) ? xaAirPtwKindOkP(k) : null);
}

// local
function xaAirPtwSitesKindOkP(sites: unknown): unknown {
  if ((sites === null)) {
    return true;
  } else if ((!(al_truthy(xaAirPtwKindOkP(nth(5n, head(sites))))))) {
    return null;
  } else {
    return xaAirPtwSitesKindOkP(tail(sites));
  }
}

// local
function xaAirPtwHasPfxP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if ((stringp(head(ks)) && al_truthy(stringEqAt(head(ks), 0n, "ptw_")))) {
    return true;
  } else {
    return xaAirPtwHasPfxP(tail(ks));
  }
}

// local
function xaAirPtwInIntsP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((x === head(xs))) {
    return true;
  } else {
    return xaAirPtwInIntsP(x, tail(xs));
  }
}

/** True when every predecessor edge of block `f` originates inside `guards` (making `f` 100% dead in `<fn>__pwf`). */
// local
function xaAirPtwFpredsAllGuardsP(es: unknown, guards: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((!(al_truthy(xaAirPtwInIntsP(nth(0n, head(es)), guards))))) {
    return null;
  } else {
    return xaAirPtwFpredsAllGuardsP(tail(es), guards);
  }
}

/** Collect fail blocks of `sites` whose every predecessor is in `guards` (dead after PTW skips `guards`). */
// local
function xaAirPtwCollectDeadf(sites: unknown, preds: unknown, acc: unknown): unknown {
  if ((sites === null)) {
    return acc;
  } else {
    const s = head(sites);
    const f = nth(3n, s);
    const es = (preds.get(f) ?? null);
    return xaAirPtwCollectDeadf(tail(sites), preds, (
      (pairp(es) && al_truthy(xaAirPtwFpredsAllGuardsP(es, nth(6n, s))))
        ? mapPut(acc, f, true)
        : acc
    ));
  }
}

/** Collect cold 4-inst fbox fail blocks belonging strictly to recognized sites whose vector & kind match. */
// local
function xaAirPtwCollectFbox(sites: unknown, blocks: unknown, acc: unknown): unknown {
  if ((sites === null)) {
    return acc;
  } else {
    const s = head(sites);
    const f = nth(3n, s);
    const m = xaAirPtwMatchFboxCold(al_vec_ref(blocks, f));
    return xaAirPtwCollectFbox(tail(sites), blocks, (
      ((!(m === null)) &&
        al_eq(nth(0n, m), nth(5n, s)) &&
        al_equal(xaAirPwfVar(nth(1n, m)), nth(4n, s)))
        ? mapPut(acc, f, true)
        : acc
    ));
  }
}

// local
function xaAirPtwOvfAluP(op: unknown): unknown {
  return (al_equal(op, "l.add.ovf") || (al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf")));
}

// local
function xaAirPtwMatchFboxCold(blk: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const term = xaAirBlkTerm(blk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if ((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
    (xaAirBlkParams(blk) === null) &&
    (xaAirVNinsts(insts) === 4n) &&
    (!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "jump") &&
    pairp(targs) &&
    (tail(targs) === null) &&
    al_eq(xaAirVOpTag(head(targs)), sym("blk-ref"))))) {
    return null;
  } else {
    const i0 = xaAirVInstAt(insts, 0n);
    const i1 = xaAirVInstAt(insts, 1n);
    const i2 = xaAirVInstAt(insts, 2n);
    const i3 = xaAirVInstAt(insts, 3n);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const a3 = xaAirInstArgs(i3);
    const p0 = xaAirPwfDst(i0);
    const bx = xaAirPwfDst(i2);
    const dst = xaAirPwfDst(i3);
    const rtn = (
      (al_equal(xaAirPwfOp(i3), "call.rt") && (xaListLen(a3) === 4n) && (!(dst === null)))
        ? xaAirVCalleeName(a3)
        : null
    );
    const kind = (al_equal(rtn, "rt_fbip_f64_vec_set") ? sym("f64") : (al_equal(rtn, "rt_fbip_f32_vec_set") ? sym("f32") : null));
    if (((!(kind === null)) &&
      (!(p0 === null)) &&
      (!(bx === null)) &&
      (xaAirInstAttrs(i0) === null) &&
      (xaAirInstAttrs(i1) === null) &&
      (xaAirInstAttrs(i2) === null) &&
      (xaAirInstAttrs(i3) === null) &&
      al_equal(xaAirPwfOp(i0), "l.alloc") &&
      al_equal(a0, [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]]) &&
      al_equal(xaAirPwfOp(i1), "l.store") &&
      (xaListLen(a1) === 4n) &&
      al_equal(nth(0n, a1), [sym("imm-type"), "f64"]) &&
      al_equal(xaAirPwfVar(nth(1n, a1)), p0) &&
      al_equal(nth(2n, a1), [sym("imm-i"), 8n]) &&
      al_equal(xaAirPwfOp(i2), "l.tag") &&
      (xaListLen(a2) === 2n) &&
      al_equal(xaAirPwfVar(nth(0n, a2)), p0) &&
      al_equal(nth(1n, a2), [sym("imm-i"), 5n]) &&
      al_equal(xaAirPwfVar(nth(3n, a3)), bx))) {
      return [
        kind,
        nth(1n, a3),
        nth(2n, a3),
        nth(3n, a1),
        dst,
        xaAirVOpArg1(head(targs)),
        xaAirVOpArg2(head(targs)),
        p0,
        bx
      ];
    } else {
      return null;
    }
  }
}

/**
 * Scan instructions of one block for strict no-alloc/no-GC/no-sandbox eligibility; returns (ok . callees).
 * Direct calls are tagged `'call`; tailcalls are tagged `'tc` in `xa-air-ptw-scan-blks`.
 */
// local
function xaAirPtwScanInsts(insts: unknown, i: unknown, n: unknown, callees: unknown): unknown {
  if ((i >= n)) {
    return cons(true, callees);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    if ((al_truthy(xaAirPwfSafeInstP(ins)) || al_truthy(xaAirPtwOvfAluP(op)))) {
      return xaAirPtwScanInsts(insts, al_wrap((i + 1n)), n, callees);
    } else if (al_equal(op, "call.rt")) {
      const rtn = xaAirVCalleeName(args);
      if ((al_truthy(xaAirPtwTrapRtP(rtn)) ||
        al_truthy(xaAirPtwFbipRtP(rtn)) ||
        al_truthy(xaAirPtwRoRtP(rtn)))) {
        return xaAirPtwScanInsts(insts, al_wrap((i + 1n)), n, callees);
      } else {
        return cons(null, null);
      }
    } else if ((al_equal(op, "call") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "wproof")))))) {
      return xaAirPtwScanInsts(insts, al_wrap((i + 1n)), n, cons(cons(sym("call"), cons(al_str(xaAirVOpArg1(head(args))), tail(args))), callees));
    } else {
      return cons(null, null);
    }
  }
}

/** Scan all blocks of fn for no-alloc/no-GC eligibility (`deadf` & cold fbox blocks are replaced in `<fn>__pwf`). */
// local
function xaAirPtwScanBlks(blocks: unknown, b: unknown, nb: unknown, deadf: unknown, fboxm: unknown, callees: unknown): unknown {
  if ((b >= nb)) {
    return cons(true, callees);
  } else if ((deadf.has(b) || fboxm.has(b))) {
    return xaAirPtwScanBlks(blocks, al_wrap((b + 1n)), nb, deadf, fboxm, callees);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) {
      return cons(null, null);
    } else {
      const ir = xaAirPtwScanInsts(insts, 0n, xaAirVNinsts(insts), callees);
      if ((!al_truthy(head(ir)))) {
        return cons(null, null);
      } else if ((al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "ret") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable"))) {
        return xaAirPtwScanBlks(blocks, al_wrap((b + 1n)), nb, deadf, fboxm, tail(ir));
      } else if ((al_equal(top, "tailcall") &&
        pairp(targs) &&
        al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirTermAttrs(term), "wproof")))))) {
        return xaAirPtwScanBlks(blocks, al_wrap((b + 1n)), nb, deadf, fboxm, cons(cons(sym("tc"), cons(al_str(xaAirVOpArg1(head(targs))), tail(targs))), tail(ir)));
      } else {
        return cons(null, null);
      }
    }
  }
}

// local
function xaAirPtwHasLoopP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else {
    return xaAirPtwHasLoopP(blocks, al_wrap((b + 1n)), nb);
  }
}

// local
function xaAirPtwSitesKind(sites: unknown, k: unknown): unknown {
  if ((sites === null)) {
    return k;
  } else {
    const sk = nth(5n, head(sites));
    if ((k === null)) {
      return xaAirPtwSitesKind(tail(sites), sk);
    } else if (al_eq(k, sk)) {
      return xaAirPtwSitesKind(tail(sites), k);
    } else {
      return sym("mix");
    }
  }
}

// local
function xaAirPtwAllNames(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirPtwAllNames(tail(fns), mapPut(acc, xaAirFnName(head(fns)), true));
  }
}

/** Analyze one function into `#(fn plist avail-ps kind sites callees blkidx rr preds deadf)` or nil. */
// local
function xaAirPtwAnalyzeFn(fn: unknown, allNames: unknown): unknown {
  const fname = xaAirFnName(fn);
  const flen = al_len(fname);
  const attrs = xaAirFnAttrs(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const elig = (
    (nb >= 2n)
      ? (
        al_truthy(xaAirVHasAttrP(attrs, "loop-opt"))
          ? (
            al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "entry"))))) &&
            (
              al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "acr-preempt"))))) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "wproof-calls"))))) &&
                (
                  al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "ffi-export"))))) &&
                  (
                    al_bool((!((flen >= 5n) && al_truthy(stringEqAt(fname, al_wrap((flen - 5n)), "__pwf"))))) &&
                    (
                      al_bool((!(allNames.has((fname + "__pwf"))))) &&
                      (
                        al_bool((!al_truthy(xaAirPtwHasPfxP(mapKeys(xaAirFnBlkidx(fn)))))) &&
                        al_bool((!al_truthy(xaAirPtwHasPfxP(mapKeys(xaAirFnValtbl(fn))))))
                      )
                    )
                  )
                )
              )
            )
          )
          : null
      )
      : null
  );
  if ((!al_truthy(elig))) {
    return null;
  } else {
    const vps = xaAirPtwPickParams(xaAirBlkParams(al_vec_ref(blocks, 0n)), 0n, 2n, null);
    if ((vps === null)) {
      return null;
    } else {
      const blkidx = xaAirFnBlkidx(fn);
      const cfg = xaAirPwfCfg(blocks, 0n, nb, blkidx, new Map(), new Map());
      const preds = head(cfg);
      const defs = xaAirPwfDefs(blocks, 0n, nb, null, 0n, new Map());
      const uses = xaAirPwfUses(blocks, 0n, nb, new Map());
      const sites = xaAirPwfSites(blocks, 0n, nb, preds, defs, uses, blkidx, null);
      if ((!al_truthy(xaAirPtwSitesKindOkP(sites)))) {
        return null;
      } else {
        const sk = xaAirPtwSitesKind(sites, null);
        if (al_eq(sk, sym("mix"))) {
          return null;
        } else {
          const deadf = xaAirPtwCollectDeadf(sites, preds, new Map());
          const fboxm = xaAirPtwCollectFbox(sites, blocks, new Map());
          const sr = xaAirPtwScanBlks(blocks, 0n, nb, deadf, fboxm, null);
          if ((!al_truthy(head(sr)))) {
            return null;
          } else {
            const rr = xaAirOptBlksRpo(blocks, blkidx);
            const p1 = [head(vps)];
            const p2 = (pairp(tail(vps)) ? [head(tail(vps))] : null);
            const plist = (((sites === null) || (p2 === null)) ? p1 : (al_truthy(xaAirPtwLocalSitesOkP(head(rr), blocks, preds, deadf, sites, p1, sk)) ? p1 : (al_truthy(xaAirPtwLocalSitesOkP(head(rr), blocks, preds, deadf, sites, p2, sk)) ? p2 : vps)));
            return [fn, plist, vps, sk, sites, tail(sr), blkidx, rr, preds, deadf];
          }
        }
      }
    }
  }
}

// local
function xaAirPtwCollect(fns: unknown, allNames: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const r = xaAirPtwAnalyzeFn(head(fns), allNames);
    return xaAirPtwCollect(tail(fns), allNames, ((r === null) ? acc : mapPut(acc, xaAirFnName(head(fns)), r)));
  }
}

// local
function xaAirPtwPropKindCallees(cs: unknown, cands: unknown, k: unknown, maxnp: unknown): unknown {
  if ((cs === null)) {
    return cons(k, maxnp);
  } else {
    const cn = head(tail(head(cs)));
    const cr = (cands.get(cn) ?? null);
    const ck = ((cr === null) ? null : al_vec_ref(cr, 3n));
    const cnp = ((cr === null) ? 1n : xaListLen(al_vec_ref(cr, 1n)));
    const nnp = ((cnp > maxnp) ? cnp : maxnp);
    if ((ck === null)) {
      return xaAirPtwPropKindCallees(tail(cs), cands, k, nnp);
    } else if ((k === null)) {
      return xaAirPtwPropKindCallees(tail(cs), cands, ck, nnp);
    } else if (al_eq(k, ck)) {
      return xaAirPtwPropKindCallees(tail(cs), cands, k, nnp);
    } else {
      return cons(sym("mix"), nnp);
    }
  }
}

// local
function xaAirPtwPropKindsStep(ks: unknown, cands: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(cands, chg);
  } else {
    const nm = head(ks);
    const r = (cands.get(nm) ?? null);
    const k0 = al_vec_ref(r, 3n);
    const pl0 = al_vec_ref(r, 1n);
    const vps = al_vec_ref(r, 2n);
    const pr = xaAirPtwPropKindCallees(al_vec_ref(r, 5n), cands, k0, xaListLen(pl0));
    const nk = head(pr);
    const nnp = tail(pr);
    const newK = (((k0 === null) && (!(nk === null)) && (!(al_eq(nk, sym("mix"))))) ? nk : k0);
    const newPl = xaAirPtwInferCallerPl(al_vec_ref(r, 5n), cands, vps, pl0, al_vec_ref(r, 4n), nnp);
    if (((!(al_eq(newK, k0))) || (!(al_equal(newPl, pl0))))) {
      return xaAirPtwPropKindsStep(tail(ks), mapPut(cands, nm, [
        al_vec_ref(r, 0n),
        newPl,
        vps,
        newK,
        al_vec_ref(r, 4n),
        al_vec_ref(r, 5n),
        al_vec_ref(r, 6n),
        al_vec_ref(r, 7n),
        al_vec_ref(r, 8n),
        al_vec_ref(r, 9n)
      ]), true);
    } else {
      return xaAirPtwPropKindsStep(tail(ks), cands, chg);
    }
  }
}

// local
function xaAirPtwPropKinds(cands: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return cands;
  } else {
    const pr = xaAirPtwPropKindsStep(mapKeys(cands), cands, null);
    if (al_truthy(tail(pr))) {
      return xaAirPtwPropKinds(head(pr), al_wrap((rounds - 1n)));
    } else {
      return head(pr);
    }
  }
}

/** Direct `call` callees must be in `cands` without external tailcall exits, or in `ro-fns`; `tailcall` may exit anywhere. */
// local
function xaAirPtwCalleesInP(cs: unknown, cands: unknown, roFns: unknown, extTc: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else {
    const c = head(cs);
    const tag = head(c);
    const cn = head(tail(c));
    if (al_eq(tag, sym("tc"))) {
      return xaAirPtwCalleesInP(tail(cs), cands, roFns, extTc);
    } else if (((cands.has(cn) && (!extTc.has(cn))) || roFns.has(cn))) {
      return xaAirPtwCalleesInP(tail(cs), cands, roFns, extTc);
    } else {
      return null;
    }
  }
}

// local
function xaAirPtwPruneCallees(ks: unknown, cands: unknown, roFns: unknown, extTc: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(cands, chg);
  } else {
    const nm = head(ks);
    const r = (cands.get(nm) ?? null);
    if (((!(al_vec_ref(r, 3n) === null)) &&
      al_truthy(xaAirPtwCalleesInP(al_vec_ref(r, 5n), cands, roFns, extTc)))) {
      return xaAirPtwPruneCallees(tail(ks), cands, roFns, extTc, chg);
    } else {
      return xaAirPtwPruneCallees(tail(ks), mapDel(cands, nm), roFns, extTc, true);
    }
  }
}

/**
 * True when every required writable param `(idx . _)` in `plist` has its call-site arg proven of kind `sk` in `st`.
 * For multi-param twins (`multi-p`), requires every writable arg to carry a non-nil, pairwise-distinct object provenance
 * root (so `v` and `v2 = l.copy v`, or unknown-origin call returns, cannot bypass disjointness on twin-to-twin calls).
 */
// local
function xaAirPtwCallArgsOkLoop(plist: unknown, cargs: unknown, st: unknown, sk: unknown, multiP: unknown, seen: unknown): unknown {
  if ((plist === null)) {
    return true;
  } else {
    const ca = nth(head(head(plist)), cargs);
    const cv = ((ca === null) ? null : xaAirPwfVar(ca));
    const ve = ((cv === null) ? null : (st.get(cv) ?? null));
    const vr = xaAirPtwVroot(ve);
    if (((!(cv === null)) &&
      al_eq(xaAirPtwVk(ve), sk) &&
      ((!al_truthy(multiP)) || ((!(vr === null)) && (!seen.has(vr)))))) {
      return xaAirPtwCallArgsOkLoop(tail(plist), cargs, st, sk, multiP, (al_truthy(multiP) ? mapPut(seen, vr, true) : seen));
    } else {
      return null;
    }
  }
}

export function xaAirPtwCallArgsOkP(plist: unknown, cargs: unknown, st: unknown, sk: unknown): unknown {
  return xaAirPtwCallArgsOkLoop(plist, cargs, st, sk, (pairp(plist) && pairp(tail(plist))), new Map());
}

// local
function xaAirPtwXferInsts(insts: unknown, i: unknown, n: unknown, st: unknown, cands: unknown, roFns: unknown, retp: unknown): unknown {
  if ((i >= n)) {
    return cons(true, st);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    const dst = xaAirPwfDst(ins);
    if ((al_equal(op, "l.copy") || al_equal(op, "h.refine"))) {
      const v = (pairp(args) ? xaAirPwfVar(head(args)) : null);
      const vk = ((v === null) ? null : (st.get(v) ?? null));
      const st1 = ((dst === null) ? st : ((vk === null) ? xaAirPwfKill(st, dst) : mapPut(st, dst, vk)));
      return xaAirPtwXferInsts(insts, al_wrap((i + 1n)), n, st1, cands, roFns, retp);
    } else if (al_equal(op, "call")) {
      const cn = al_str(xaAirVOpArg1(head(args)));
      const cr = (cands.get(cn) ?? null);
      if ((!(cr === null))) {
        if ((!(al_truthy(xaAirPtwCallArgsOkP(al_vec_ref(cr, 1n), tail(args), st, al_vec_ref(cr, 3n)))))) {
          return cons(null, st);
        } else {
          const rk = (retp.get(cn) ?? null);
          const st1 = ((dst === null) ? st : ((rk === null) ? xaAirPwfKill(st, dst) : mapPut(st, dst, cons(rk, null))));
          return xaAirPtwXferInsts(insts, al_wrap((i + 1n)), n, st1, cands, roFns, retp);
        }
      } else if (roFns.has(cn)) {
        return xaAirPtwXferInsts(insts, al_wrap((i + 1n)), n, xaAirPtwKillDsts(xaAirInstDsts(ins), st), cands, roFns, retp);
      } else {
        return cons(null, st);
      }
    } else if ((al_equal(op, "call.rt") && al_truthy(xaAirPtwFbipRtP(xaAirVCalleeName(args))))) {
      const fk = xaAirPwfRtKind(xaAirVCalleeName(args));
      const v = ((pairp(args) && pairp(tail(args))) ? xaAirPwfVar(nth(1n, args)) : null);
      const ve = ((v === null) ? null : (st.get(v) ?? null));
      const ok = (al_bool((!(v === null))) && al_eq(xaAirPtwVk(ve), fk));
      if ((!al_truthy(ok))) {
        return cons(null, st);
      } else {
        const st1 = ((dst === null) ? st : mapPut(st, dst, ve));
        return xaAirPtwXferInsts(insts, al_wrap((i + 1n)), n, st1, cands, roFns, retp);
      }
    } else {
      return xaAirPtwXferInsts(insts, al_wrap((i + 1n)), n, xaAirPtwKillDsts(xaAirInstDsts(ins), st), cands, roFns, retp);
    }
  }
}

// local
function xaAirPtwKillDsts(ds: unknown, st: unknown): unknown {
  if ((ds === null)) {
    return st;
  } else {
    return xaAirPtwKillDsts(tail(ds), xaAirPwfKill(st, xaAirVDstName(head(ds))));
  }
}

// local
function xaAirPtwMeetTwo(ks: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const mv = xaAirPtwMeetVal((m1.get(k) ?? null), (m2.get(k) ?? null));
    return xaAirPtwMeetTwo(tail(ks), m1, m2, ((mv === null) ? acc : mapPut(acc, k, mv)));
  }
}

// local
function xaAirPtwJoinEdges(es: unknown, exits: unknown, params: unknown, pacc: unknown, stAcc: unknown, firstP: unknown, strictP: unknown, deadf: unknown): unknown {
  if ((es === null)) {
    return cons(stAcc, pacc);
  } else {
    const e = head(es);
    const pr = nth(0n, e);
    if (deadf.has(pr)) {
      return xaAirPtwJoinEdges(tail(es), exits, params, pacc, stAcc, firstP, strictP, deadf);
    } else {
      const pst0 = (exits.get(pr) ?? null);
      if (((pst0 === null) && (!al_truthy(strictP)))) {
        return xaAirPtwJoinEdges(tail(es), exits, params, pacc, stAcc, firstP, strictP, deadf);
      } else {
        const pst = ((pst0 === null) ? new Map() : pst0);
        const nst = (al_truthy(firstP) ? pst : xaAirPtwMeetTwo(mapKeys(stAcc), stAcc, pst, new Map()));
        const eargs = nth(2n, e);
        const np = xaAirPtwJoinPargs(params, eargs, pst, pacc, firstP, 0n);
        return xaAirPtwJoinEdges(tail(es), exits, params, np, nst, null, strictP, deadf);
      }
    }
  }
}

// local
function xaAirPtwJoinPargs(params: unknown, eargs: unknown, pst: unknown, pacc: unknown, firstP: unknown, idx: unknown): unknown {
  if (((params === null) || (eargs === null))) {
    return pacc;
  } else {
    const pn = xaAirVParamName(head(params));
    const av = xaAirPwfVar(head(eargs));
    const ak = ((av === null) ? null : (pst.get(av) ?? null));
    const mv = (al_truthy(firstP) ? ak : xaAirPtwMeetVal((pacc.get(pn) ?? null), ak));
    const np = ((mv === null) ? xaAirPwfKill(pacc, pn) : mapPut(pacc, pn, mv));
    return xaAirPtwJoinPargs(tail(params), tail(eargs), pst, np, firstP, al_wrap((idx + 1n)));
  }
}

/** Remove every block parameter name from `st` before merging incoming edge-argument provenance. */
// local
function xaAirPtwKillParams(params: unknown, st: unknown): unknown {
  if ((params === null)) {
    return st;
  } else {
    return xaAirPtwKillParams(tail(params), xaAirPwfKill(st, xaAirVParamName(head(params))));
  }
}

// local
function xaAirPtwMergeParams(ks: unknown, pm: unknown, st: unknown): unknown {
  if ((ks === null)) {
    return st;
  } else {
    return xaAirPtwMergeParams(tail(ks), pm, mapPut(st, head(ks), (pm.get(head(ks)) ?? null)));
  }
}

// local
function xaAirPtwWalkPass(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, cands: unknown, roFns: unknown, retp: unknown, exits: unknown, entrySt: unknown, strictP: unknown, okP: unknown, retK: unknown, retSeen: unknown): unknown {
  if (((rpo === null) || (!al_truthy(okP)))) {
    return [okP, exits, retK, retSeen];
  } else {
    const b = head(rpo);
    if (deadf.has(b)) {
      return xaAirPtwWalkPass(tail(rpo), blocks, preds, deadf, cands, roFns, retp, exits, entrySt, strictP, okP, retK, retSeen);
    } else {
      const blk = al_vec_ref(blocks, b);
      const es = (preds.get(b) ?? null);
      const bps = xaAirBlkParams(blk);
      const st0 = (((b === 0n) && (es === null)) ? entrySt : ((b === 0n) ? tail(xaAirPtwJoinEdges(es, exits, bps, entrySt, new Map(), null, strictP, deadf)) : (() => {
        const jr = xaAirPtwJoinEdges(es, exits, bps, new Map(), new Map(), true, strictP, deadf);
        return xaAirPtwMergeParams(mapKeys(tail(jr)), tail(jr), xaAirPtwKillParams(bps, head(jr)));
      })()));
      const insts = xaAirBlkInsts(blk);
      const xr = xaAirPtwXferInsts(insts, 0n, xaAirVNinsts(insts), st0, cands, roFns, retp);
      if ((!al_truthy(head(xr)))) {
        return [null, exits, null, null];
      } else {
        const st1 = tail(xr);
        const term = xaAirBlkTerm(blk);
        const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
        const targs = ((term === null) ? null : xaAirTermArgs(term));
        if (al_equal(top, "tailcall")) {
          const cn = al_str(xaAirVOpArg1(head(targs)));
          const cr = (cands.get(cn) ?? null);
          const tok = (
            (cr === null)
              ? true
              : xaAirPtwCallArgsOkP(al_vec_ref(cr, 1n), tail(targs), st1, al_vec_ref(cr, 3n))
          );
          const rk = (((!(cr === null)) && al_truthy(tok)) ? (retp.get(cn) ?? null) : null);
          const nrk = ((!al_truthy(retSeen)) ? rk : (al_eq(retK, rk) ? retK : null));
          return xaAirPtwWalkPass(tail(rpo), blocks, preds, deadf, cands, roFns, retp, mapPut(exits, b, st1), entrySt, strictP, tok, nrk, true);
        } else if (al_equal(top, "ret")) {
          const rv = ((pairp(targs) && (tail(targs) === null)) ? xaAirPwfVar(head(targs)) : null);
          const rk = ((rv === null) ? null : xaAirPtwVk((st1.get(rv) ?? null)));
          const nrk = ((!al_truthy(retSeen)) ? rk : (al_eq(retK, rk) ? retK : null));
          return xaAirPtwWalkPass(tail(rpo), blocks, preds, deadf, cands, roFns, retp, mapPut(exits, b, st1), entrySt, strictP, true, nrk, true);
        } else {
          return xaAirPtwWalkPass(tail(rpo), blocks, preds, deadf, cands, roFns, retp, mapPut(exits, b, st1), entrySt, strictP, true, retK, retSeen);
        }
      }
    }
  }
}

// local
function xaAirPtwSitesOkP(sites: unknown, exits: unknown): unknown {
  if ((sites === null)) {
    return true;
  } else {
    const s = head(sites);
    const st = (exits.get(nth(0n, s)) ?? null);
    if (((!(st === null)) && al_eq(xaAirPtwVk((st.get(nth(4n, s)) ?? null)), nth(5n, s)))) {
      return xaAirPtwSitesOkP(tail(sites), exits);
    } else {
      return null;
    }
  }
}

// local
function xaAirPtwVerifyFp(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, sites: unknown, cands: unknown, roFns: unknown, retp: unknown, est: unknown, exits: unknown, prevExits: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return cons(null, null);
  } else {
    const pr = xaAirPtwWalkPass(rpo, blocks, preds, deadf, cands, roFns, retp, exits, est, al_bool((!(prevExits === null))), true, null, null);
    if ((!(al_truthy(nth(0n, pr))))) {
      return cons(null, null);
    } else {
      const nex = nth(1n, pr);
      if (((!(prevExits === null)) && al_equal(nex, prevExits))) {
        if (al_truthy(xaAirPtwSitesOkP(sites, nex))) {
          return [true, nth(2n, pr), nex];
        } else {
          return cons(null, null);
        }
      } else {
        return xaAirPtwVerifyFp(rpo, blocks, preds, deadf, sites, cands, roFns, retp, est, nex, nex, al_wrap((rounds - 1n)));
      }
    }
  }
}

// local
function xaAirPtwVerifyRec(rec: unknown, cands: unknown, roFns: unknown, retp: unknown): unknown {
  const fn = al_vec_ref(rec, 0n);
  const blocks = xaAirFnBlocks(fn);
  const rpo = head(al_vec_ref(rec, 7n));
  const preds = al_vec_ref(rec, 8n);
  const deadf = al_vec_ref(rec, 9n);
  const sites = al_vec_ref(rec, 4n);
  const est = xaAirPtwSeedEst(al_vec_ref(rec, 1n), al_vec_ref(rec, 3n), new Map());
  return xaAirPtwVerifyFp(rpo, blocks, preds, deadf, sites, cands, roFns, retp, est, new Map(), null, 16n);
}

// local
function xaAirPtwGfpStep(ks: unknown, cands: unknown, roFns: unknown, retp: unknown, ncands: unknown, nretp: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return [ncands, nretp, chg];
  } else {
    const nm = head(ks);
    const r = (cands.get(nm) ?? null);
    const vr = xaAirPtwVerifyRec(r, cands, roFns, retp);
    if ((!al_truthy(head(vr)))) {
      return xaAirPtwGfpStep(tail(ks), cands, roFns, retp, mapDel(ncands, nm), xaAirPwfKill(nretp, nm), true);
    } else {
      const oldRk = (retp.get(nm) ?? null);
      const newRk = nth(1n, vr);
      const rkChg = al_bool((!(al_eq(oldRk, newRk))));
      const nr2 = ((newRk === null) ? xaAirPwfKill(nretp, nm) : mapPut(nretp, nm, newRk));
      return xaAirPtwGfpStep(tail(ks), cands, roFns, retp, ncands, nr2, (al_truthy(chg) ? chg : rkChg));
    }
  }
}

// local
function xaAirPtwInitRetp(ks: unknown, cands: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const nm = head(ks);
    const r = (cands.get(nm) ?? null);
    const rets = xaAirFnRets(al_vec_ref(r, 0n));
    return xaAirPtwInitRetp(tail(ks), cands, (
      (pairp(rets) && (tail(rets) === null) && al_equal(al_str(head(rets)), "val"))
        ? mapPut(acc, nm, al_vec_ref(r, 3n))
        : acc
    ));
  }
}

// local
function xaAirPtwGfpPair(cands: unknown, roFns: unknown, retp: unknown, rounds: unknown): unknown {
  if ((al_len(cands) === 0n)) {
    return cons(cands, retp);
  } else if ((rounds <= 0n)) {
    return cons(new Map(), new Map());
  } else {
    const extTc = xaAirPtwExtTcSet(cands, roFns, new Map(), 16n);
    const p0 = xaAirPtwPruneCallees(mapKeys(cands), cands, roFns, extTc, null);
    const c1 = head(p0);
    const st = xaAirPtwGfpStep(mapKeys(c1), c1, roFns, retp, c1, retp, tail(p0));
    if (al_truthy(nth(2n, st))) {
      return xaAirPtwGfpPair(nth(0n, st), roFns, nth(1n, st), al_wrap((rounds - 1n)));
    } else {
      return cons(nth(0n, st), nth(1n, st));
    }
  }
}

// local
function xaAirPtwCalledSet(ks: unknown, cands: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirPtwCalledSet(tail(ks), cands, xaAirPtwAddCs(al_vec_ref((cands.get(head(ks)) ?? null), 5n), acc));
  }
}

// local
function xaAirPtwAddCs(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xaAirPtwAddCs(tail(cs), mapPut(acc, head(tail(head(cs))), true));
  }
}

// local
function xaAirPtwSelectTwins(ks: unknown, cands: unknown, called: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const nm = head(ks);
    const r = (cands.get(nm) ?? null);
    const fn = al_vec_ref(r, 0n);
    const blks = xaAirFnBlocks(fn);
    const worth = (
      called.has(nm)
        ? true
        : (pairp(al_vec_ref(r, 5n)) ? true : xaAirPtwHasLoopP(blks, 0n, al_len(blks)))
    );
    return xaAirPtwSelectTwins(tail(ks), cands, called, (al_truthy(worth) ? mapPut(acc, nm, r) : acc));
  }
}

/**
 * Inline a cold 1-inst `rt_fbip_{i32,u8}_vec_set` fallback block inside `<fn>__pwf` into zero-alloc `nogc` AIR-L
 * matching `rt_fbip_i32_vec_set` (lines 1640-1658) and `rt_fbip_u8_vec_set` (lines 2021-2038) bit-for-bit.
 */
// local
function xaAirPtwNm(s: unknown, fs: unknown): unknown {
  return ("ptw_" + (s + ("_" + fs)));
}

/** Count occurrences of `(var vnm)` inside flat operand list `ops`. */
// local
function xaAirPtwCountVarOps(ops: unknown, vnm: unknown, n: unknown): unknown {
  if ((ops === null)) {
    return n;
  } else {
    return xaAirPtwCountVarOps(tail(ops), vnm, (al_equal(xaAirPwfVar(head(ops)), vnm) ? al_wrap((n + 1n)) : n));
  }
}

/** Return the integer use count of SSA name `vnm` in `uses`, or 0 when absent. */
// local
function xaAirPtwUseCnt(uses: unknown, vnm: unknown): unknown {
  const c = (uses.get(vnm) ?? null);
  if ((c === null)) {
    return 0n;
  } else {
    return c;
  }
}

// local
function xaAirPtwExpandColdFbip(blk: unknown, b: unknown, sk: unknown, bSt: unknown, uses: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const term = xaAirBlkTerm(blk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if ((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
    (xaAirBlkParams(blk) === null) &&
    (xaAirVNinsts(insts) === 1n) &&
    (!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "jump") &&
    pairp(targs) &&
    (tail(targs) === null) &&
    al_eq(xaAirVOpTag(head(targs)), sym("blk-ref"))))) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, 0n);
    const args = xaAirInstArgs(ins);
    const dst = xaAirPwfDst(ins);
    const rtn = (
      (al_equal(xaAirPwfOp(ins), "call.rt") &&
        (xaAirInstAttrs(ins) === null) &&
        (xaListLen(args) === 4n) &&
        (!(dst === null)))
        ? xaAirVCalleeName(args)
        : null
    );
    const isI32 = (al_eq(sk, sym("i32")) && al_equal(rtn, "rt_fbip_i32_vec_set"));
    const isU8 = (al_eq(sk, sym("u8")) && al_equal(rtn, "rt_fbip_u8_vec_set"));
    const vnm = ((al_truthy(isI32) || al_truthy(isU8)) ? xaAirPwfVar(nth(1n, args)) : null);
    const jops = xaAirVOpArg2(head(targs));
    if ((!((al_truthy(isI32) || al_truthy(isU8)) &&
      (!(vnm === null)) &&
      (!(bSt === null)) &&
      al_eq(xaAirPtwVk((bSt.get(vnm) ?? null)), sk) &&
      (xaAirPtwUseCnt(uses, dst) === xaAirPtwCountVarOps(jops, dst, 0n))))) {
      return null;
    } else {
      const vOp = nth(1n, args);
      const idxOp = nth(2n, args);
      const valOp = nth(3n, args);
      const jbn = xaAirVOpArg1(head(targs));
      const jargs = xaAirOptSubstOps(jops, mapPut(new Map(), dst, vOp), null);
      const fs = al_str(b);
      const bIdx = xaAirPtwNm("idx", fs);
      const bNeg = xaAirPtwNm("neg", fs);
      const bCv = xaAirPtwNm("cv", fs);
      const bNv = xaAirPtwNm("nv", fs);
      const bRg = xaAirPtwNm("rg", fs);
      const bSt_2 = xaAirPtwNm("st", fs);
      const bOob = xaAirPtwNm("oob", fs);
      const bTi = xaAirPtwNm("ti", fs);
      const bRng = xaAirPtwNm("rng", fs);
      const vWi = xaAirPtwNm("wi", fs);
      const vItg = xaAirPtwNm("itg", fs);
      const vIok = xaAirPtwNm("iok", fs);
      const vI = xaAirPtwNm("i", fs);
      const vN = xaAirPtwNm("n", fs);
      const vIc = xaAirPtwNm("ic", fs);
      const vI2 = xaAirPtwNm("i2", fs);
      const vLt0 = xaAirPtwNm("lt0", fs);
      const vU2 = xaAirPtwNm("u2", fs);
      const vOk2 = xaAirPtwNm("ok2", fs);
      const vBi = xaAirPtwNm("bi", fs);
      const vWv = xaAirPtwNm("wv", fs);
      const vVtg = xaAirPtwNm("vtg", fs);
      const vVok = xaAirPtwNm("vok", fs);
      const vBig = xaAirPtwNm("big", fs);
      const vIv = xaAirPtwNm("iv", fs);
      const vTr = xaAirPtwNm("tr", fs);
      const vSx = xaAirPtwNm("sx", fs);
      const vRok = xaAirPtwNm("rok", fs);
      const b0 = xaAirMkBlk(
        b,
        xaAirBlkName(blk),
        null,
        xaAirListToVec(
          [
            xaAirMkInst([[vWi, "i64"]], "l.val.bits", [idxOp], null, null, null),
            xaAirMkInst([[vItg, "i64"]], "l.and", [[sym("var"), vWi], [sym("imm-i"), 7n]], null, null, null),
            xaAirMkInst([[vIok, "b1"]], "l.eq", [[sym("var"), vItg], [sym("imm-i"), 0n]], null, null, null)
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vIok], [sym("blk-ref"), bIdx, null], [sym("blk-ref"), bOob, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b1 = xaAirMkBlk(
        0n,
        bIdx,
        null,
        xaAirListToVec(
          [
            xaAirMkInst([[vI, "i64"]], "l.sar", [[sym("var"), vWi], [sym("imm-i"), 3n]], null, null, null),
            xaAirMkInst(
              [[vN, "i64"]],
              "l.load",
              [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]],
              null,
              null,
              null
            ),
            xaAirMkInst([[vIc, "b1"]], "l.ult", [[sym("var"), vI], [sym("var"), vN]], null, null, null)
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vIc], [sym("blk-ref"), bCv, [[sym("var"), vI]]], [sym("blk-ref"), bNeg, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b2 = xaAirMkBlk(
        0n,
        bNeg,
        null,
        xaAirListToVec([xaAirMkInst([[vLt0, "b1"]], "l.lt", [[sym("var"), vI], [sym("imm-i"), 0n]], null, null, null)]),
        xaAirMkTerm(
          "br",
          [[sym("var"), vLt0], [sym("blk-ref"), xaAirPtwNm("ng2", fs), null], [sym("blk-ref"), bOob, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b2b = xaAirMkBlk(
        0n,
        xaAirPtwNm("ng2", fs),
        null,
        xaAirListToVec(
          [
            xaAirMkInst([[vI2, "i64"]], "l.add", [[sym("var"), vI], [sym("var"), vN]], null, null, null),
            xaAirMkInst([[vU2, "b1"]], "l.ult", [[sym("var"), vI2], [sym("var"), vN]], null, null, null)
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vU2], [sym("blk-ref"), bCv, [[sym("var"), vI2]]], [sym("blk-ref"), bOob, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b3 = xaAirMkBlk(
        0n,
        bCv,
        [[vBi, "i64", null]],
        xaAirListToVec(
          [
            xaAirMkInst([[vWv, "i64"]], "l.val.bits", [valOp], null, null, null),
            xaAirMkInst([[vVtg, "i64"]], "l.and", [[sym("var"), vWv], [sym("imm-i"), 7n]], null, null, null),
            xaAirMkInst([[vVok, "b1"]], "l.eq", [[sym("var"), vVtg], [sym("imm-i"), 0n]], null, null, null)
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vVok], [sym("blk-ref"), bRg, null], [sym("blk-ref"), bNv, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b4 = xaAirMkBlk(
        0n,
        bNv,
        null,
        xaAirListToVec([xaAirMkInst([[vBig, "b1"]], "l.eq", [[sym("var"), vVtg], [sym("imm-i"), 6n]], null, null, null)]),
        xaAirMkTerm(
          "br",
          [[sym("var"), vBig], [sym("blk-ref"), bRng, null], [sym("blk-ref"), bTi, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b5 = xaAirMkBlk(
        0n,
        bRg,
        null,
        xaAirListToVec(
          (
            al_truthy(isI32)
              ? [
                xaAirMkInst([[vIv, "i64"]], "l.sar", [[sym("var"), vWv], [sym("imm-i"), 3n]], null, null, null),
                xaAirMkInst(
                  [[vTr, "i32"]],
                  "l.trunc",
                  [[sym("imm-type"), "i32"], [sym("var"), vIv]],
                  null,
                  null,
                  null
                ),
                xaAirMkInst(
                  [[vSx, "i64"]],
                  "l.sext",
                  [[sym("imm-type"), "i64"], [sym("var"), vTr]],
                  null,
                  null,
                  null
                ),
                xaAirMkInst([[vRok, "b1"]], "l.eq", [[sym("var"), vSx], [sym("var"), vIv]], null, null, null)
              ]
              : [
                xaAirMkInst([[vIv, "i64"]], "l.sar", [[sym("var"), vWv], [sym("imm-i"), 3n]], null, null, null),
                xaAirMkInst([[vRok, "b1"]], "l.ule", [[sym("var"), vIv], [sym("imm-i"), 255n]], null, null, null)
              ]
          )
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vRok], [sym("blk-ref"), bSt_2, null], [sym("blk-ref"), bRng, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b6 = xaAirMkBlk(
        0n,
        bSt_2,
        null,
        xaAirListToVec(
          (
            al_truthy(isI32)
              ? [
                xaAirMkInst(
                  null,
                  "l.storex",
                  [
                    [sym("imm-type"), "i32"],
                    vOp,
                    [sym("var"), vBi],
                    [sym("imm-i"), 4n],
                    [sym("imm-i"), 11n],
                    [sym("var"), vTr]
                  ],
                  null,
                  null,
                  null
                )
              ]
              : [
                xaAirMkInst(
                  [[vTr, "i8"]],
                  "l.trunc",
                  [[sym("imm-type"), "i8"], [sym("var"), vIv]],
                  null,
                  null,
                  null
                ),
                xaAirMkInst(
                  null,
                  "l.storex",
                  [
                    [sym("imm-type"), "i8"],
                    vOp,
                    [sym("var"), vBi],
                    [sym("imm-i"), 1n],
                    [sym("imm-i"), 11n],
                    [sym("var"), vTr]
                  ],
                  null,
                  null,
                  null
                )
              ]
          )
        ),
        xaAirMkTerm("jump", [[sym("blk-ref"), jbn, jargs]], null, null),
        ["cold"]
      );
      const b7 = xaAirMkBlk(
        0n,
        bOob,
        null,
        xaAirListToVec(null),
        xaAirMkTerm("trap", [[sym("imm-sym"), "bounds"]], null, null),
        ["cold"]
      );
      const b8 = xaAirMkBlk(
        0n,
        bTi,
        null,
        xaAirListToVec(null),
        xaAirMkTerm("trap", [[sym("imm-sym"), "int"]], null, null),
        ["cold"]
      );
      const b9 = xaAirMkBlk(
        0n,
        bRng,
        null,
        xaAirListToVec(
          [
            xaAirMkInst(
              null,
              "call.rt",
              [[sym("imm-sym"), (al_truthy(isI32) ? "rt_err_i32_rng" : "rt_err_u8_rng")]],
              null,
              null,
              null
            )
          ]
        ),
        xaAirMkTerm("unreachable", null, null, null),
        ["cold"]
      );
      return cons(b0, [b1, b2, b2b, b3, b4, b5, b6, b7, b8, b9]);
    }
  }
}

// local
function xaAirPtwExpandColdFbox(blk: unknown, b: unknown, sk: unknown, bSt: unknown, uses: unknown): unknown {
  const m = xaAirPtwMatchFboxCold(blk);
  const vnm = ((m === null) ? null : xaAirPwfVar(nth(1n, m)));
  if (((m === null) ||
    (!(al_eq(nth(0n, m), sk))) ||
    (vnm === null) ||
    (bSt === null) ||
    (!(al_eq(xaAirPtwVk((bSt.get(vnm) ?? null)), sk))) ||
    (!(xaAirPtwUseCnt(uses, nth(7n, m)) === 2n)) ||
    (!(xaAirPtwUseCnt(uses, nth(8n, m)) === 1n)) ||
    (!(xaAirPtwUseCnt(uses, nth(4n, m)) === xaAirPtwCountVarOps(nth(6n, m), nth(4n, m), 0n))))) {
    return null;
  } else {
    const isF64 = al_eq(nth(0n, m), sym("f64"));
    const vOp = nth(1n, m);
    const idxOp = nth(2n, m);
    const fvOp = nth(3n, m);
    const dst = nth(4n, m);
    const jbn = nth(5n, m);
    const jargs = xaAirOptSubstOps(nth(6n, m), mapPut(new Map(), dst, vOp), null);
    const fs = al_str(b);
    const bIdx = xaAirPtwNm("fidx", fs);
    const bNeg = xaAirPtwNm("fneg", fs);
    const bNg2 = xaAirPtwNm("fng2", fs);
    const bSt_2 = xaAirPtwNm("fst", fs);
    const bOob = xaAirPtwNm("foob", fs);
    const vWi = xaAirPtwNm("fwi", fs);
    const vItg = xaAirPtwNm("fitg", fs);
    const vIok = xaAirPtwNm("fiok", fs);
    const vI = xaAirPtwNm("fi", fs);
    const vN = xaAirPtwNm("fn", fs);
    const vIc = xaAirPtwNm("fic", fs);
    const vLt0 = xaAirPtwNm("flt0", fs);
    const vI2 = xaAirPtwNm("fi2", fs);
    const vU2 = xaAirPtwNm("fu2", fs);
    const vBi = xaAirPtwNm("fbi", fs);
    const vF32 = xaAirPtwNm("ff32", fs);
    const b0 = xaAirMkBlk(
      b,
      xaAirBlkName(blk),
      null,
      xaAirListToVec(
        [
          xaAirMkInst([[vWi, "i64"]], "l.val.bits", [idxOp], null, null, null),
          xaAirMkInst([[vItg, "i64"]], "l.and", [[sym("var"), vWi], [sym("imm-i"), 7n]], null, null, null),
          xaAirMkInst([[vIok, "b1"]], "l.eq", [[sym("var"), vItg], [sym("imm-i"), 0n]], null, null, null)
        ]
      ),
      xaAirMkTerm(
        "br",
        [[sym("var"), vIok], [sym("blk-ref"), bIdx, null], [sym("blk-ref"), bOob, null]],
        null,
        null
      ),
      ["cold"]
    );
    const b1 = xaAirMkBlk(
      0n,
      bIdx,
      null,
      xaAirListToVec(
        [
          xaAirMkInst([[vI, "i64"]], "l.sar", [[sym("var"), vWi], [sym("imm-i"), 3n]], null, null, null),
          xaAirMkInst(
            [[vN, "i64"]],
            "l.load",
            [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]],
            null,
            null,
            null
          ),
          xaAirMkInst([[vIc, "b1"]], "l.ult", [[sym("var"), vI], [sym("var"), vN]], null, null, null)
        ]
      ),
      xaAirMkTerm(
        "br",
        [[sym("var"), vIc], [sym("blk-ref"), bSt_2, [[sym("var"), vI]]], [sym("blk-ref"), bNeg, null]],
        null,
        null
      ),
      ["cold"]
    );
    const b2 = xaAirMkBlk(
      0n,
      bNeg,
      null,
      xaAirListToVec([xaAirMkInst([[vLt0, "b1"]], "l.lt", [[sym("var"), vI], [sym("imm-i"), 0n]], null, null, null)]),
      xaAirMkTerm(
        "br",
        [[sym("var"), vLt0], [sym("blk-ref"), bNg2, null], [sym("blk-ref"), bOob, null]],
        null,
        null
      ),
      ["cold"]
    );
    const b2b = xaAirMkBlk(
      0n,
      bNg2,
      null,
      xaAirListToVec(
        [
          xaAirMkInst([[vI2, "i64"]], "l.add", [[sym("var"), vI], [sym("var"), vN]], null, null, null),
          xaAirMkInst([[vU2, "b1"]], "l.ult", [[sym("var"), vI2], [sym("var"), vN]], null, null, null)
        ]
      ),
      xaAirMkTerm(
        "br",
        [[sym("var"), vU2], [sym("blk-ref"), bSt_2, [[sym("var"), vI2]]], [sym("blk-ref"), bOob, null]],
        null,
        null
      ),
      ["cold"]
    );
    const b3 = xaAirMkBlk(
      0n,
      bSt_2,
      [[vBi, "i64", null]],
      xaAirListToVec(
        (
          al_truthy(isF64)
            ? [
              xaAirMkInst(
                null,
                "l.storex",
                [[sym("imm-type"), "f64"], vOp, [sym("var"), vBi], [sym("imm-i"), 8n], [sym("imm-i"), 11n], fvOp],
                null,
                null,
                null
              )
            ]
            : [
              xaAirMkInst([[vF32, "f32"]], "l.cvt.f32.f64", [fvOp], null, null, null),
              xaAirMkInst(
                null,
                "l.storex",
                [
                  [sym("imm-type"), "f32"],
                  vOp,
                  [sym("var"), vBi],
                  [sym("imm-i"), 4n],
                  [sym("imm-i"), 11n],
                  [sym("var"), vF32]
                ],
                null,
                null,
                null
              )
            ]
        )
      ),
      xaAirMkTerm("jump", [[sym("blk-ref"), jbn, jargs]], null, null),
      ["cold"]
    );
    const b4 = xaAirMkBlk(
      0n,
      bOob,
      null,
      xaAirListToVec(null),
      xaAirMkTerm("trap", [[sym("imm-sym"), "bounds"]], null, null),
      ["cold"]
    );
    return cons(b0, [b1, b2, b2b, b3, b4]);
  }
}

/**
 * Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
 * AIR-L matching `rt_w1f_u8_set_word` bit-for-bit (unsigned bounds -> `bounds` trap, non-fixnum val -> `int` trap).
 */
// local
function xaAirPtwU8wStoreInsts(width: unknown, vOp: unknown, vBi: unknown, vIv: unknown, fs: unknown): unknown {
  const vT1 = xaAirPtwNm("wt1", fs);
  const vS1 = xaAirPtwNm("ws1", fs);
  const vT2 = xaAirPtwNm("wt2", fs);
  const vS2 = xaAirPtwNm("ws2", fs);
  const vT3 = xaAirPtwNm("wt3", fs);
  if ((width === 2n)) {
    return [
      xaAirMkInst(
        [[vT1, "i16"]],
        "l.trunc",
        [[sym("imm-type"), "i16"], [sym("var"), vIv]],
        null,
        null,
        null
      ),
      xaAirMkInst(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i16"],
          vOp,
          [sym("var"), vBi],
          [sym("imm-i"), 1n],
          [sym("imm-i"), 11n],
          [sym("var"), vT1]
        ],
        null,
        null,
        null
      )
    ];
  } else if ((width === 4n)) {
    return [
      xaAirMkInst(
        [[vT1, "i32"]],
        "l.trunc",
        [[sym("imm-type"), "i32"], [sym("var"), vIv]],
        null,
        null,
        null
      ),
      xaAirMkInst(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i32"],
          vOp,
          [sym("var"), vBi],
          [sym("imm-i"), 1n],
          [sym("imm-i"), 11n],
          [sym("var"), vT1]
        ],
        null,
        null,
        null
      )
    ];
  } else {
    return [
      xaAirMkInst(
        [[vT1, "i32"]],
        "l.trunc",
        [[sym("imm-type"), "i32"], [sym("var"), vIv]],
        null,
        null,
        null
      ),
      xaAirMkInst(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i32"],
          vOp,
          [sym("var"), vBi],
          [sym("imm-i"), 1n],
          [sym("imm-i"), 11n],
          [sym("var"), vT1]
        ],
        null,
        null,
        null
      ),
      xaAirMkInst([[vS1, "i64"]], "l.shr", [[sym("var"), vIv], [sym("imm-i"), 32n]], null, null, null),
      xaAirMkInst(
        [[vT2, "i16"]],
        "l.trunc",
        [[sym("imm-type"), "i16"], [sym("var"), vS1]],
        null,
        null,
        null
      ),
      xaAirMkInst(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i16"],
          vOp,
          [sym("var"), vBi],
          [sym("imm-i"), 1n],
          [sym("imm-i"), 15n],
          [sym("var"), vT2]
        ],
        null,
        null,
        null
      ),
      xaAirMkInst([[vS2, "i64"]], "l.shr", [[sym("var"), vIv], [sym("imm-i"), 48n]], null, null, null),
      xaAirMkInst(
        [[vT3, "i8"]],
        "l.trunc",
        [[sym("imm-type"), "i8"], [sym("var"), vS2]],
        null,
        null,
        null
      ),
      xaAirMkInst(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i8"],
          vOp,
          [sym("var"), vBi],
          [sym("imm-i"), 1n],
          [sym("imm-i"), 17n],
          [sym("var"), vT3]
        ],
        null,
        null,
        null
      )
    ];
  }
}

/**
 * Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
 * AIR-L matching `rt_w1f_u8_set_word` error kinds/order (`bounds` on non-fix/OOB `off`, `int` on non-fix `val`).
 */
// local
function xaAirPtwExpandColdU8w(blk: unknown, b: unknown, sk: unknown, bSt: unknown, uses: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const term = xaAirBlkTerm(blk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if ((!(al_eq(sk, sym("u8")) &&
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
    (xaAirBlkParams(blk) === null) &&
    (xaAirVNinsts(insts) === 1n) &&
    (!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "jump") &&
    pairp(targs) &&
    (tail(targs) === null) &&
    al_eq(xaAirVOpTag(head(targs)), sym("blk-ref"))))) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, 0n);
    const args = xaAirInstArgs(ins);
    const dst = xaAirPwfDst(ins);
    const rtn = (
      (al_equal(xaAirPwfOp(ins), "call.rt") &&
        (xaAirInstAttrs(ins) === null) &&
        (xaListLen(args) === 4n) &&
        (!(dst === null)))
        ? xaAirVCalleeName(args)
        : null
    );
    const w = (al_equal(rtn, "rt_fbip_u8_vec_set_u16") ? 2n : (al_equal(rtn, "rt_fbip_u8_vec_set_u32") ? 4n : (al_equal(rtn, "rt_fbip_u8_vec_set_u56") ? 7n : 0n)));
    const vnm = ((w > 0n) ? xaAirPwfVar(nth(1n, args)) : null);
    const jops = xaAirVOpArg2(head(targs));
    if ((!((w > 0n) &&
      (!(vnm === null)) &&
      (!(bSt === null)) &&
      al_eq(xaAirPtwVk((bSt.get(vnm) ?? null)), sym("u8")) &&
      (xaAirPtwUseCnt(uses, dst) === xaAirPtwCountVarOps(jops, dst, 0n))))) {
      return null;
    } else {
      const vOp = nth(1n, args);
      const idxOp = nth(2n, args);
      const valOp = nth(3n, args);
      const jbn = xaAirVOpArg1(head(targs));
      const jargs = xaAirOptSubstOps(jops, mapPut(new Map(), dst, vOp), null);
      const fs = al_str(b);
      const bI1 = xaAirPtwNm("wi1", fs);
      const bI2 = xaAirPtwNm("wi2", fs);
      const bCv = xaAirPtwNm("wcv", fs);
      const bStN = xaAirPtwNm("wst", fs);
      const bOob = xaAirPtwNm("woob", fs);
      const bTi = xaAirPtwNm("wti", fs);
      const vWi = xaAirPtwNm("wwi", fs);
      const vItg = xaAirPtwNm("wit", fs);
      const vIok = xaAirPtwNm("wik", fs);
      const vI = xaAirPtwNm("wi", fs);
      const vN = xaAirPtwNm("wn", fs);
      const vOkn = xaAirPtwNm("won", fs);
      const vLim = xaAirPtwNm("wlm", fs);
      const vIc = xaAirPtwNm("wic", fs);
      const vWv = xaAirPtwNm("wwv", fs);
      const vVtg = xaAirPtwNm("wvt", fs);
      const vVok = xaAirPtwNm("wvk", fs);
      const vIv = xaAirPtwNm("wiv", fs);
      const b0 = xaAirMkBlk(
        b,
        xaAirBlkName(blk),
        null,
        xaAirListToVec(
          [
            xaAirMkInst([[vWi, "i64"]], "l.val.bits", [idxOp], null, null, null),
            xaAirMkInst([[vItg, "i64"]], "l.and", [[sym("var"), vWi], [sym("imm-i"), 7n]], null, null, null),
            xaAirMkInst([[vIok, "b1"]], "l.eq", [[sym("var"), vItg], [sym("imm-i"), 0n]], null, null, null)
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vIok], [sym("blk-ref"), bI1, null], [sym("blk-ref"), bOob, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b1 = xaAirMkBlk(
        0n,
        bI1,
        null,
        xaAirListToVec(
          [
            xaAirMkInst([[vI, "i64"]], "l.sar", [[sym("var"), vWi], [sym("imm-i"), 3n]], null, null, null),
            xaAirMkInst(
              [[vN, "i64"]],
              "l.load",
              [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]],
              null,
              null,
              null
            ),
            xaAirMkInst(
              [[vOkn, "b1"]],
              "l.ule",
              [[sym("imm-i"), al_wrap((w - 1n))], [sym("var"), vN]],
              null,
              null,
              null
            )
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vOkn], [sym("blk-ref"), bI2, null], [sym("blk-ref"), bOob, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b2 = xaAirMkBlk(
        0n,
        bI2,
        null,
        xaAirListToVec(
          [
            xaAirMkInst(
              [[vLim, "i64"]],
              "l.sub",
              [[sym("var"), vN], [sym("imm-i"), al_wrap((w - 1n))]],
              null,
              null,
              null
            ),
            xaAirMkInst([[vIc, "b1"]], "l.ult", [[sym("var"), vI], [sym("var"), vLim]], null, null, null)
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vIc], [sym("blk-ref"), bCv, null], [sym("blk-ref"), bOob, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b3 = xaAirMkBlk(
        0n,
        bCv,
        null,
        xaAirListToVec(
          [
            xaAirMkInst([[vWv, "i64"]], "l.val.bits", [valOp], null, null, null),
            xaAirMkInst([[vVtg, "i64"]], "l.and", [[sym("var"), vWv], [sym("imm-i"), 7n]], null, null, null),
            xaAirMkInst([[vVok, "b1"]], "l.eq", [[sym("var"), vVtg], [sym("imm-i"), 0n]], null, null, null)
          ]
        ),
        xaAirMkTerm(
          "br",
          [[sym("var"), vVok], [sym("blk-ref"), bStN, null], [sym("blk-ref"), bTi, null]],
          null,
          null
        ),
        ["cold"]
      );
      const b4 = xaAirMkBlk(
        0n,
        bStN,
        null,
        xaAirListToVec(
          cons(
            xaAirMkInst([[vIv, "i64"]], "l.sar", [[sym("var"), vWv], [sym("imm-i"), 3n]], null, null, null),
            xaAirPtwU8wStoreInsts(w, vOp, vI, vIv, fs)
          )
        ),
        xaAirMkTerm("jump", [[sym("blk-ref"), jbn, jargs]], null, null),
        ["cold"]
      );
      const b5 = xaAirMkBlk(
        0n,
        bOob,
        null,
        xaAirListToVec(null),
        xaAirMkTerm("trap", [[sym("imm-sym"), "bounds"]], null, null),
        ["cold"]
      );
      const b6 = xaAirMkBlk(
        0n,
        bTi,
        null,
        xaAirListToVec(null),
        xaAirMkTerm("trap", [[sym("imm-sym"), "int"]], null, null),
        ["cold"]
      );
      return cons(b0, [b1, b2, b3, b4, b5, b6]);
    }
  }
}

// local
function xaAirPtwInlineColdBlks(blocks: unknown, b: unknown, nb: unknown, sk: unknown, nameSt: unknown, uses: unknown, acc: unknown, extra: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(xaAppendFast(reverse(acc), extra));
  } else {
    const blk = al_vec_ref(blocks, b);
    const bSt = (nameSt.get(xaAirBlkName(blk)) ?? null);
    const er0 = xaAirPtwExpandColdFbip(blk, b, sk, bSt, uses);
    const er1 = ((er0 === null) ? xaAirPtwExpandColdU8w(blk, b, sk, bSt, uses) : er0);
    const er = ((er1 === null) ? xaAirPtwExpandColdFbox(blk, b, sk, bSt, uses) : er1);
    if ((er === null)) {
      return xaAirPtwInlineColdBlks(blocks, al_wrap((b + 1n)), nb, sk, nameSt, uses, cons(blk, acc), extra);
    } else {
      return xaAirPtwInlineColdBlks(blocks, al_wrap((b + 1n)), nb, sk, nameSt, uses, cons(head(er), acc), xaAppendFast(extra, tail(er)));
    }
  }
}

/** Compute converged block-name -> proven-writable-vars map for `rec` on final `twins` (strictly fail-closed). */
// local
function xaAirPtwNameExits(blocks: unknown, i: unknown, nb: unknown, exits: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return acc;
  } else {
    const st = (exits.get(i) ?? null);
    return xaAirPtwNameExits(blocks, al_wrap((i + 1n)), nb, exits, ((st === null) ? acc : mapPut(acc, xaAirBlkName(al_vec_ref(blocks, i)), st)));
  }
}

// local
function xaAirPtwRetargetInsts(insts: unknown, i: unknown, n: unknown, twins: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    const nins = (
      (al_equal(op, "call") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        twins.has(al_str(xaAirVOpArg1(head(args)))))
        ? xaAirMkInst(
          xaAirInstDsts(ins),
          "call",
          cons([sym("imm-sym"), (al_str(xaAirVOpArg1(head(args))) + "__pwf")], tail(args)),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
        : ins
    );
    return xaAirPtwRetargetInsts(insts, al_wrap((i + 1n)), n, twins, cons(nins, acc));
  }
}

// local
function xaAirPtwRetargetBlks(blocks: unknown, b: unknown, nb: unknown, twins: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ninsts = xaAirPtwRetargetInsts(insts, 0n, xaAirVNinsts(insts), twins, null);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const nterm = (
      (al_equal(top, "tailcall") &&
        pairp(targs) &&
        al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")) &&
        twins.has(al_str(xaAirVOpArg1(head(targs)))))
        ? xaAirMkTerm(
          "tailcall",
          cons([sym("imm-sym"), (al_str(xaAirVOpArg1(head(targs))) + "__pwf")], tail(targs)),
          xaAirTermSrc(term),
          xaAirTermAttrs(term)
        )
        : term
    );
    return xaAirPtwRetargetBlks(blocks, al_wrap((b + 1n)), nb, twins, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, nterm, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirPtwAllDecs(sites: unknown, acc: unknown): unknown {
  if ((sites === null)) {
    return acc;
  } else {
    return xaAirPtwAllDecs(tail(sites), cons(cons(head(sites), true), acc));
  }
}

// local
function xaAirPtwHasKindFactP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) && al_equal(al_str(head(head(fs))), "kind"))) {
    return true;
  } else {
    return xaAirPtwHasKindFactP(tail(fs));
  }
}

// local
function xaAirPtwTagParam(ps: unknown, idx: unknown, pidx: unknown, kstr: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaAirPtwTagParam(tail(ps), al_wrap((idx + 1n)), pidx, kstr, cons(
      (
        ((idx === pidx) &&
          (!(kstr === null)) &&
          (!al_truthy(xaAirPtwHasKindFactP(xaAirVParamFacts(p)))))
          ? [xaAirVParamName(p), xaAirVParamType(p), cons(["kind", kstr], xaAirVParamFacts(p))]
          : p
      ),
      acc
    ));
  }
}

// local
function xaAirPtwTagB0(blocks: unknown, pidx: unknown, kstr: unknown): unknown {
  const b0 = al_vec_ref(blocks, 0n);
  const nb0 = xaAirMkBlk(
    0n,
    xaAirBlkName(b0),
    xaAirPtwTagParam(xaAirBlkParams(b0), 0n, pidx, kstr, null),
    xaAirBlkInsts(b0),
    xaAirBlkTerm(b0),
    xaAirBlkAttrs(b0)
  );
  return xaAirPtwReplaceB0(blocks, 0n, al_len(blocks), nb0, null);
}

// local
function xaAirPtwReplaceB0(blocks: unknown, i: unknown, nb: unknown, nb0: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirPtwReplaceB0(blocks, al_wrap((i + 1n)), nb, nb0, cons(((i === 0n) ? nb0 : al_vec_ref(blocks, i)), acc));
  }
}

// local
function xaAirPtwTwinAttrs(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    const res = reverse(acc);
    if (al_truthy(xaAirVHasAttrP(res, "mod-local"))) {
      return res;
    } else {
      return cons("mod-local", res);
    }
  } else {
    const a = head(attrs);
    if ((al_equal(a, "entry") || al_equal(a, "ffi-export"))) {
      return xaAirPtwTwinAttrs(tail(attrs), acc);
    } else {
      return xaAirPtwTwinAttrs(tail(attrs), cons(a, acc));
    }
  }
}

/** True when twin entry parameter `pname` holds proven kind `sk` on entry and every non-dead back-edge into `b0`. */
// local
function xaAirPtwB0KindOkP(rec: unknown, pname: unknown, exits: unknown): unknown {
  const es = ((al_vec_ref(rec, 8n)).get(0n) ?? null);
  const sk = al_vec_ref(rec, 3n);
  if ((es === null)) {
    return true;
  } else {
    const b0 = al_vec_ref(xaAirFnBlocks(al_vec_ref(rec, 0n)), 0n);
    const est = xaAirPtwSeedEst(al_vec_ref(rec, 1n), sk, new Map());
    const pm = tail(xaAirPtwJoinEdges(es, exits, xaAirBlkParams(b0), est, new Map(), null, true, al_vec_ref(rec, 9n)));
    return al_eq(xaAirPtwVk((pm.get(pname) ?? null)), sk);
  }
}

/**
 * Inside a `<fn>__pwf` twin's `lv-wdisp` loop-versioning dispatch block, fold `l.tc.load sandbox` to `0` and
 * `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits V) 5))` to `1` when `V` is proven writable at block entry (`b-st`).
 */
// local
function xaAirPtwElideWdispInsts(insts: unknown, i: unknown, n: unknown, bSt: unknown, bitsM: unknown, obM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    const dst = xaAirPwfDst(ins);
    const bitsM1 = (
      (al_equal(op, "l.val.bits") &&
        pairp(args) &&
        (!(dst === null)) &&
        (!(xaAirPwfVar(head(args)) === null)))
        ? mapPut(bitsM, dst, xaAirPwfVar(head(args)))
        : bitsM
    );
    const obM1 = (
      (al_equal(op, "l.sub") &&
        (xaListLen(args) === 2n) &&
        (!(dst === null)) &&
        al_equal(nth(1n, args), [sym("imm-i"), 5n]) &&
        (!(xaAirPwfVar(head(args)) === null)) &&
        bitsM1.has(xaAirPwfVar(head(args))))
        ? mapPut(obM, dst, (bitsM1.get(xaAirPwfVar(head(args))) ?? null))
        : obM
    );
    const nins = ((al_equal(op, "l.tc.load") &&
      (xaListLen(args) === 2n) &&
      al_equal(nth(1n, args), [sym("imm-sym"), "sandbox"]) &&
      (!(dst === null))) ? xaAirMkInst(xaAirInstDsts(ins), "l.add", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], null, null, null) : ((al_equal(op, "call.rt") &&
      (xaListLen(args) === 2n) &&
      al_equal(xaAirVCalleeName(args), "rt_w1d_vec_writable") &&
      (!(dst === null)) &&
      (!(xaAirPwfVar(nth(1n, args)) === null)) &&
      al_truthy((() => {
        const vn = (obM1.get(xaAirPwfVar(nth(1n, args))) ?? null);
        return (al_bool((!(vn === null))) && al_bool(bSt.has(vn)));
      })())) ? xaAirMkInst(xaAirInstDsts(ins), "l.add", [[sym("imm-i"), 1n], [sym("imm-i"), 0n]], null, null, null) : ins));
    return xaAirPtwElideWdispInsts(insts, al_wrap((i + 1n)), n, bSt, bitsM1, obM1, cons(nins, acc));
  }
}

/** Apply `xa-air-ptw-elide-wdisp-insts` to every `lv-wdisp` block of a `<fn>__pwf` twin. */
// local
function xaAirPtwElideLvWdisp(blocks: unknown, i: unknown, nb: unknown, nst: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, i);
    const bSt = (
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "lv-wdisp"))
        ? (nst.get(xaAirBlkName(blk)) ?? null)
        : null
    );
    const nblk = (
      (bSt === null)
        ? blk
        : (() => {
          const insts = xaAirBlkInsts(blk);
          return xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirPtwElideWdispInsts(insts, 0n, xaAirVNinsts(insts), bSt, new Map(), new Map(), null),
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          );
        })()
    );
    return xaAirPtwElideLvWdisp(blocks, al_wrap((i + 1n)), nb, nst, cons(nblk, acc));
  }
}

// local
function xaAirPtwTagPlist(plist: unknown, rec: unknown, exits: unknown, kstr: unknown, bv: unknown, nparams: unknown): unknown {
  if (((plist === null) || (kstr === null))) {
    return cons(bv, nparams);
  } else {
    const p = head(plist);
    const pidx = head(p);
    const pnm = tail(p);
    if (al_truthy(xaAirPtwB0KindOkP(rec, pnm, exits))) {
      return xaAirPtwTagPlist(tail(plist), rec, exits, kstr, xaAirPtwTagB0(bv, pidx, kstr), xaAirPtwTagParam(nparams, 0n, pidx, kstr, null));
    } else {
      return xaAirPtwTagPlist(tail(plist), rec, exits, kstr, bv, nparams);
    }
  }
}

// local
function xaAirPtwBuildTwin(rec: unknown, twins: unknown, conv: unknown, roFns: unknown, retp: unknown): unknown {
  const fn = al_vec_ref(rec, 0n);
  const vr = xaAirPtwVerifyRec(rec, conv, roFns, retp);
  const kstr = (al_truthy(head(vr)) ? xaAirPtwKindStr(al_vec_ref(rec, 3n)) : null);
  const blocks0 = xaAirFnBlocks(fn);
  const nb = al_len(blocks0);
  const sites = al_vec_ref(rec, 4n);
  const uses = xaAirPwfUses(blocks0, 0n, nb, new Map());
  const bv1 = (
    (sites === null)
      ? blocks0
      : (() => {
        const decs = xaAirPtwAllDecs(sites, null);
        const sr = xaAirPwfRwSites(
          decs,
          blocks0,
          uses,
          [0n, null, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), new Map()],
          new Map(),
          null,
          nb
        );
        return xaAirPwfAssemble(blocks0, 0n, nb, nth(1n, sr), nth(2n, sr), null);
      })()
  );
  const bv2 = xaAirPtwRetargetBlks(bv1, 0n, al_len(bv1), twins, null);
  const tr = (
    (kstr === null)
      ? cons(bv2, xaAirFnParams(fn))
      : xaAirPtwTagPlist(al_vec_ref(rec, 1n), rec, nth(2n, vr), kstr, bv2, xaAirFnParams(fn))
  );
  const bv3 = head(tr);
  const nparams = tail(tr);
  const tfn0 = xaAirMkFn(
    (xaAirFnName(fn) + "__pwf"),
    nparams,
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    bv3,
    new Map(),
    null,
    new Map(),
    xaAirPtwTwinAttrs(xaAirFnAttrs(fn), null)
  );
  const tfn1 = xaAirOptLCfgDce(xaAirOptRebuildFn(tfn0, bv3));
  const nst = (al_truthy(head(vr)) ? xaAirPtwNameExits(blocks0, 0n, nb, nth(2n, vr), new Map()) : new Map());
  const b1 = xaAirFnBlocks(tfn1);
  const b1b = xaAirPtwElideLvWdisp(b1, 0n, al_len(b1), nst, null);
  const uses1 = xaAirPwfUses(b1b, 0n, al_len(b1b), new Map());
  const b2 = xaAirPtwInlineColdBlks(b1b, 0n, al_len(b1b), al_vec_ref(rec, 3n), nst, uses1, null, null);
  const tfn2 = xaAirOptLFnCore(xaAirOptRebuildFn(tfn1, b2));
  return xaAirOptLCfgDce(xaAirOptBwFn(xaAirOptLicmFn(xaAirOptLFnCore(xaAirOptLCfgDce(tfn2)))));
}

// local
function xaAirPtwFreshParams(ps: unknown, idx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaAirPtwFreshParams(tail(ps), al_wrap((idx + 1n)), cons([("ptw_p" + al_str(idx)), xaAirVParamType(p), xaAirVParamFacts(p)], acc));
  }
}

// local
function xaAirPtwParamVars(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirPtwParamVars(tail(ps), cons([sym("var"), xaAirVParamName(head(ps))], acc));
  }
}

// local
function xaAirPtwShiftBlks(blocks: unknown, i: unknown, nb: unknown, off: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const b = al_vec_ref(blocks, i);
    return xaAirPtwShiftBlks(blocks, al_wrap((i + 1n)), nb, off, cons(
      xaAirMkBlk(
        al_wrap((i + off)),
        xaAirBlkName(b),
        xaAirBlkParams(b),
        xaAirBlkInsts(b),
        xaAirBlkTerm(b),
        xaAirBlkAttrs(b)
      ),
      acc
    ));
  }
}

// local
function xaAirPtwWrapOrig(rec: unknown): unknown {
  const fn = al_vec_ref(rec, 0n);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const b0 = al_vec_ref(blocks, 0n);
  const b0n = xaAirBlkName(b0);
  const wps = xaAirPtwFreshParams(xaAirBlkParams(b0), 0n, null);
  const wvs = xaAirPtwParamVars(wps, null);
  const plist = al_vec_ref(rec, 1n);
  const sub = xaAirPwfSubtag(al_vec_ref(rec, 3n));
  const fbref = [sym("blk-ref"), b0n, wvs];
  const bSb = xaAirMkBlk(
    0n,
    "ptw_sb",
    wps,
    xaAirListToVec(
      [
        xaAirMkInst(
          [["ptw_sbv", "i64"]],
          "l.tc.load",
          [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
          null,
          null,
          null
        ),
        xaAirMkInst(
          [["ptw_sbc", "b1"]],
          "l.ne",
          [[sym("var"), "ptw_sbv"], [sym("imm-i"), 2n]],
          null,
          null,
          null
        )
      ]
    ),
    xaAirMkTerm("br", [[sym("var"), "ptw_sbc"], [sym("blk-ref"), "ptw_tg", null], fbref], null, null),
    null
  );
  const chks = xaAirPtwWrapChecks(plist, 0n, 1n, wvs, sub, fbref, null);
  const goId = al_wrap((1n + al_wrap((3n * xaListLen(plist)))));
  const bGo = xaAirMkBlk(
    goId,
    "ptw_go",
    null,
    xaAirListToVec(null),
    xaAirMkTerm("tailcall", cons([sym("imm-sym"), (xaAirFnName(fn) + "__pwf")], wvs), null, null),
    null
  );
  const hdr = cons(bSb, xaAppendFast(chks, [bGo]));
  const nblks = xaAirListToVec(xaAppendFast(hdr, xaAirPtwShiftBlks(blocks, 0n, nb, al_wrap((goId + 1n)), null)));
  const fn1 = xaAirMkFn(
    xaAirFnName(fn),
    wps,
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    nblks,
    new Map(),
    null,
    new Map(),
    cons("ptw-wrap", xaAirFnAttrs(fn))
  );
  return xaAirOptRebuildFn(fn1, nblks);
}

/** Parallel-safe per-function PTW rewrite returning `(orig . twin-or-nil)`. */
// local
function xaAirPtwApplyOne(t0: unknown): unknown {
  const fn = nth(0n, t0);
  const twins = nth(1n, t0);
  const r = (twins.get(xaAirFnName(fn)) ?? null);
  if ((r === null)) {
    return cons(fn, null);
  } else {
    return cons(xaAirPtwWrapOrig(r), xaAirPtwBuildTwin(r, twins, nth(2n, t0), nth(3n, t0), nth(4n, t0)));
  }
}

// local
function xaAirPtwMkTasks(fns: unknown, twins: unknown, conv: unknown, roFns: unknown, retp: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirPtwMkTasks(tail(fns), twins, conv, roFns, retp, cons([head(fns), twins, conv, roFns, retp], acc));
  }
}

// local
function xaAirPtwUnp(v: readonly unknown[], i: bigint, n: bigint, acc: unknown, extra: unknown): unknown {
  if ((i >= n)) {
    return xaAppendFast(reverse(acc), reverse(extra));
  } else {
    const p = al_vec_ref(v, i);
    return xaAirPtwUnp(v, al_wrap((i + 1n)), n, cons(head(p), acc), ((tail(p) === null) ? extra : cons(tail(p), extra)));
  }
}

// local
function xaAirPtwApplyFns(fns: unknown, twins: unknown, conv: unknown, roFns: unknown, retp: unknown, acc: unknown, extra: unknown): unknown {
  if (((acc === null) && (al_len(twins) >= 2n))) {
    const rv = pmapVec(xaAirPtwApplyOne, xaAirPtwMkTasks(fns, twins, conv, roFns, retp, null));
    return xaAirPtwUnp(rv, 0n, al_len(rv), null, null);
  } else if ((fns === null)) {
    return xaAppendFast(reverse(acc), reverse(extra));
  } else {
    const fn = head(fns);
    const r = (twins.get(xaAirFnName(fn)) ?? null);
    if ((r === null)) {
      return xaAirPtwApplyFns(tail(fns), twins, conv, roFns, retp, cons(fn, acc), extra);
    } else {
      return xaAirPtwApplyFns(tail(fns), twins, conv, roFns, retp, cons(xaAirPtwWrapOrig(r), acc), cons(xaAirPtwBuildTwin(r, twins, conv, roFns, retp), extra));
    }
  }
}

/** True when `fn` is a large (>= 120 blks) PTW fallback wrapper whose `ptw_go` block still tail-calls `<fn>__pwf`. */
export function xaAirPtwColdWrapP(fn: unknown): boolean {
  return (
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "ptw-wrap"))
      ? (() => {
        const blks = xaAirFnBlocks(fn);
        return (
          vecp(blks)
            ? (
              (al_len(blks) >= 120n)
                ? (() => {
                  const gid = (xaAirFnBlkidx(fn).get("ptw_go") ?? null);
                  return (
                    numberp(gid)
                      ? (
                        (gid >= 0n)
                          ? (
                            (gid < al_len(blks))
                              ? (() => {
                                const tm = xaAirBlkTerm(al_vec_ref(blks, gid));
                                const as = ((tm === null) ? null : xaAirTermArgs(tm));
                                return (
                                  al_bool((!(tm === null))) &&
                                  (
                                    al_equal(al_str(xaAirTermOp(tm)), "tailcall") &&
                                    (
                                      pairp(as) &&
                                      (
                                        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
                                        al_equal(al_str(xaAirVOpArg1(head(as))), (al_str(xaAirFnName(fn)) + "__pwf"))
                                      )
                                    )
                                  )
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
            )
            : null
        );
      })()
      : null
  );
}

/** Stamp `"pwf-reopt-done"` so repeated `xa-air-opt-l-fn-post-ro` calls skip re-running heavy `l-pwf-reopt` on >= 120-blk fns. */
// local
function xaAirMarkPwfReoptDone(fn: unknown): unknown {
  const at = xaAirFnAttrs(fn);
  if (al_truthy(xaAirVHasAttrP(at, "pwf-reopt-done"))) {
    return fn;
  } else {
    return xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      xaAirFnBlocks(fn),
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      cons("pwf-reopt-done", at)
    );
  }
}

// local
function xaAirOptLPwfReopt(fn: unknown): unknown {
  const at = xaAirFnAttrs(fn);
  const nm = xaAirFnName(fn);
  const nl = al_len(nm);
  const blks = xaAirFnBlocks(fn);
  if ((al_truthy(xaAirPtwColdWrapP(fn)) ||
    (al_truthy(xaAirVHasAttrP(at, "pwf-reopt-done")) && vecp(blks) && (al_len(blks) >= 120n)))) {
    return fn;
  } else if (((nl > 5n) &&
    al_equal(al_sub(nm, al_wrap((nl - 5n)), nl), "__pwf") &&
    al_truthy(xaAirOptLoopEnabledP(fn)))) {
    const f0 = xaAirOptLFnCore(xaAirOptBrSelectFn(fn));
    const f1 = xaAirOptLicmFn(f0);
    const f1b = (al_eq(f1, f0) ? f1 : xaAirOptLicmFn(xaAirOptLFnCore(f1)));
    const f2 = xaAirOptBwFn(xaAirOptLoopFn(f1b));
    const f3 = xaAirOptBrSelectFn(f2);
    const f4a = ((al_eq(f2, f1b) && al_eq(f3, f2)) ? f3 : xaAirOptLFnCore(f3));
    const f4 = (al_eq(f4a, f3) ? f3 : xaAirOptLicmFn(xaAirOptLFnCore(f4a)));
    return xaAirMarkPwfReoptDone(xaAirOptLO2Post(f4));
  } else if (al_truthy(xaAirOptLoopEnabledP(fn))) {
    const r = xaAirOptLShlFactorFn(fn);
    return xaAirMarkPwfReoptDone((al_eq(r, fn) ? fn : xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(r)))));
  } else {
    return fn;
  }
}

/** True when a dominator of block `b` (up to `n` steps) proves `k <=u len(vr)` via `(br (l.ule (i k2) N) ...)` with `k2 >= k`. */
export function xaAirOptBwUleDomP(vr: unknown, k: bigint, b: bigint, cx: unknown, n: bigint): unknown {
  const p = ((al_vec_ref(cx, 5n)).get(b) ?? null);
  const tm = (((p === null) || (p === b)) ? null : xaAirBlkTerm(xaAirOptBwBlk(p, cx)));
  const as = ((tm === null) ? null : xaAirTermArgs(tm));
  if (((tm === null) || (n <= 0n))) {
    return null;
  } else if ((al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
    (xaListLen(as) === 3n) &&
    al_equal(xaAirOptBwRid(nth(1n, as), cx), b) &&
    (!(al_equal(xaAirOptBwRid(nth(2n, as), cx), b))) &&
    al_equal(((al_vec_ref(cx, 3n)).get(b) ?? null), [p]) &&
    al_equal(xaAirOptLoopDefOp(nth(0n, as), cx), "l.ule") &&
    al_truthy((() => {
      const ca = xaAirOptLoopDefArgs(nth(0n, as), cx);
      const k2 = ((xaListLen(ca) === 2n) ? xaAirOptLoopImm(nth(0n, ca)) : null);
      return (
        numberp(k2)
          ? (
            (k2 >= k)
              ? (
                al_truthy(xaAirOptLicmVarP(nth(1n, ca)))
                  ? al_equal(xaAirOptBwCount(nth(1n, ca), p, cx), vr)
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    return true;
  } else {
    return xaAirOptBwUleDomP(vr, k, p, cx, al_wrap((n - 1n)));
  }
}

export function xaAirAnyO2NonSizeP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_truthy((() => {
    const at = xaAirFnAttrs(head(fns));
    return (
      al_truthy(xaAirVHasAttrP(at, "loop-opt"))
        ? al_bool((!(al_truthy(xaAirVHasAttrP(at, "opt-size")))))
        : null
    );
  })())) {
    return true;
  } else {
    return xaAirAnyO2NonSizeP(tail(fns));
  }
}

// local
function xaAirFnsX64TgtP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else {
    const at = xaAirFnAttrs(head(fns));
    return (
      al_bool((!(al_truthy(xaAirVHasAttrP(at, "tgt-a64"))))) &&
      al_bool((!(al_truthy(xaAirVHasAttrP(at, "tgt-wasm")))))
    );
  }
}

export function xaAirOptLFnPostRo(fn: unknown, roFns: unknown): unknown {
  const f0 = xaAirOptBrSelectFn(xaAirOptSbBatchFn(xaAirOptLvIdTrampFn(xaAirOptLPwfReopt(xaAirOptPwfFnRo(fn, roFns)))));
  if (((!al_truthy(xaAirOptLoopEnabledP(f0))) || al_truthy(xaAirPtwColdWrapP(f0)))) {
    return xaAirWproofLCheck(f0);
  } else {
    const f1 = xaAirOptR1Sar3Fn(xaAirOptR1DedupPhiFn(f0));
    const f2 = xaAirOptR1UltAddFn(xaAirOptR1UnboxLhFn(f1));
    const f2b = (al_eq(f2, f1) ? f2 : xaAirOptR1Sar3Fn(f2));
    const f3 = xaAirOptR1UntagUseFn(xaAirOptR1BceWinFn(f2b));
    const f3b = (al_eq(f3, f2b) ? f3 : xaAirOptR1Sar3Fn(f3));
    const f4 = xaAirOptR1SinkBrFn(xaAirOptR2PostDomFn(f3b));
    const f5 = xaAirOptR1Load2WinFn(f4);
    const f6 = (al_eq(f5, f4) ? f5 : xaAirOptR1SinkBrFn(f5));
    return xaAirWproofLCheck(xaAirOptR1SinkColdFn(f6));
  }
}

export function xaAirOptLFnPost(fn: unknown): unknown {
  return xaAirOptLFnPostRo(fn, null);
}

export function xaAirOptLFnsPreLoop(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLFnsPreLoop(tail(fns), cons(xaAirOptLFnPre(head(fns)), acc));
  }
}

// local
function xaAirWproofLCheckPreIpa(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    return xaAirWproofLCheckPreIpa(tail(fns), cons(((xaAirWproofCallsOf(fn) === null) ? fn : xaAirWproofLCheck(fn)), acc));
  }
}

export function xaAirPtwPostFnsData(fns: unknown, modData: unknown): unknown {
  const fns0 = xaAirWproofLCheckPreIpa(fns, null);
  const o2P = xaAirAnyO2NonSizeP(fns0);
  const fns1 = xaAirOptLInlineRoLoopFns(xaAirIpaLenRangeLMod(fns0, modData));
  const fns2 = ((al_truthy(o2P) && al_truthy(xaAirFnsX64TgtP(fns1))) ? xaAirIpaSvnmPromoteX64(fns1) : fns1);
  const p1 = xaAirOptLInlineStraightMod(xaAirPtwPostFnsRo(fns2, xaAirPwfRoFns(fns2, new Map()), null));
  return xaAirWproofLCheckPreIpa((al_truthy(o2P) ? xaAirOptR2PostModData(p1, modData) : p1), null);
}

// local
function xaAirPtwPostParTask(t0: unknown): unknown {
  return xaAirOptLFnPostRo(head(t0), tail(t0));
}

// local
function xaAirPtwPostMkTasks(fns: unknown, roFns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirPtwPostMkTasks(tail(fns), roFns, cons(cons(head(fns), roFns), acc));
  }
}

export function xaAirPtwPostFnsRo(fns: unknown, roFns: unknown, acc: unknown): unknown {
  if (((acc === null) && (xaListLen(fns) >= 8n))) {
    return xaBeX64VecToList(pmapVec(xaAirPtwPostParTask, xaAirPtwPostMkTasks(fns, roFns, null)));
  } else if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirPtwPostFnsRo(tail(fns), roFns, cons(xaAirOptLFnPostRo(head(fns), roFns), acc));
  }
}

export function xaAirPtwPostFns(fns: unknown, acc: unknown): unknown {
  return xaAirPtwPostFnsRo(fns, null, acc);
}

/** Exact floor arithmetic right shift of signed 64-bit `w` by `k` in `0..63` (safe for negative BigInts). */
export function xaAirDpSarExact(w: unknown, k: bigint): unknown {
  if ((k === 0n)) {
    return w;
  } else if ((w >= 0n)) {
    return al_div(w, xaAirOptKbPow2(k));
  } else {
    const p2 = xaAirOptKbPow2(k);
    return (0n - al_div(((0n - w) + (p2 - 1n)), p2));
  }
}

/** Extract signed lower bound from a `(range lo hi)` fact list, or nil. */
// local
function xaAirOptLoopRangeLo(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    pairp(tail(head(fs))) &&
    numberp(nth(1n, head(fs))) &&
    (!(f64p(nth(1n, head(fs))))))) {
    return nth(1n, head(fs));
  } else {
    return xaAirOptLoopRangeLo(tail(fs));
  }
}

/** True when constant loop limit `lim` minus known IV lower bound is statically `< mt * c` (versioned loop is dead). */
export function xaAirOptLoopShortTripP(lim: unknown, iv: unknown, fx_2: unknown, c: bigint, mt: bigint): unknown {
  const lv = xaAirOptLoopImm(lim);
  if ((lv === null)) {
    return null;
  } else {
    const pnm = al_vec_ref(iv, 1n);
    const pval = al_vec_ref(iv, 2n);
    const lo0 = xaAirOptLoopRangeLo(xaAirVValFacts(pnm, al_vec_ref(fx_2, 2n)));
    const lo = ((lo0 === null) ? null : (al_truthy(pval) ? (lo0 * 8n) : lo0));
    return (al_bool((!(lo === null))) && al_bool(((lv - lo) < al_wrap((mt * c)))));
  }
}

/** Module-wide Proven-Writable Fast Twin pass on finalized AIR-L functions. */
export function xaAirPtwModPass(fns: unknown, modData: unknown): unknown {
  const allNames = xaAirPtwAllNames(fns, new Map());
  const roFns = xaAirPtwCollectLeafs(fns, xaAirPwfRoFns(fns, new Map()));
  const c0 = xaAirPtwCollect(fns, allNames, new Map());
  if ((al_len(c0) === 0n)) {
    return fns;
  } else {
    const c1 = xaAirPtwPropKinds(c0, 6n);
    const retp0 = xaAirPtwInitRetp(mapKeys(c1), c1, new Map());
    const gp = xaAirPtwGfpPair(c1, roFns, retp0, 12n);
    const conv = head(gp);
    const retp = tail(gp);
    const called = xaAirPtwCalledSet(mapKeys(conv), conv, new Map());
    const twins = xaAirPtwSelectTwins(mapKeys(conv), conv, called, new Map());
    if ((al_len(twins) === 0n)) {
      return fns;
    } else {
      return xaAirPtwApplyFns(fns, twins, conv, roFns, retp, null, null);
    }
  }
}

// local
function xaBeX64SwFtProPureP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_equal(ins, [18n, 5n]) ||
      al_equal(ins, [1n, 5n, 4n]) ||
      ((op === 20n) && numberp(nth(1n, ins))) ||
      ((op === 18n) && al_truthy(xaBeX64SwCsRegP(nth(1n, ins)))) ||
      ((op === 12n) && (nth(1n, ins) === 4n)) ||
      ((op === 3n) &&
        (nth(1n, ins) === 5n) &&
        (nth(2n, ins) < -8n) &&
        al_truthy(xaBeX64SwCsRegP(nth(3n, ins)))) ||
      ((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < -8n) && al_equal(nth(3n, ins), 7n)))) {
      return xaBeX64SwFtProPureP(tail(xs));
    } else {
      return null;
    }
  }
}

// local
function xaBeX64SwFtInstOkP(ins: unknown): unknown {
  const op = head(ins);
  if ((((op === 3n) || (op === 136n)) && (xaListLen(ins) === 4n))) {
    const b = nth(1n, ins);
    const d = nth(2n, ins);
    const src = nth(3n, ins);
    return (
      numberp(b) &&
      (
        numberp(d) &&
        (
          numberp(src) &&
          (
            al_bool((!(b === 4n))) &&
            (
              al_bool((!(b === 5n))) &&
              (
                al_bool((!al_truthy(xaBeX64SwCsRegP(b)))) &&
                (
                  al_bool((!(src === 4n))) &&
                  (al_bool((!(src === 5n))) && al_bool((!al_truthy(xaBeX64SwCsRegP(src)))))
                )
              )
            )
          )
        )
      )
    );
  } else {
    const pi = xaBeX64SwPureInfo(ins, null);
    return (
      al_bool((!(pi === null))) &&
      (al_bool(((head(pi) & 61496n) === 0n)) && al_bool(((tail(pi) & 61496n) === 0n)))
    );
  }
}

// local
function xaBeX64SwFtFlagsDeadP(xs: unknown, tails: unknown, depth: unknown): unknown {
  if (((xs === null) || (depth <= 0n))) {
    return null;
  } else if (al_truthy(xaBeX64PeepFlagsDeadNextP(xs, null, 16n))) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) || (op === 50n) || (op === 51n) || (op === 191n))) {
      return xaBeX64SwFtFlagsDeadP(tail(xs), tails, depth);
    } else if (((op === 7n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))) {
      const t2 = (tails.get(nth(1n, ins)) ?? null);
      if ((t2 === null)) {
        return null;
      } else {
        return xaBeX64PeepFlagsDeadNextP(t2, null, 16n);
      }
    } else if (((!(xaBeX64SwPureInfo(ins, null) === null)) && (!(op === 76n)) && (!(op === 140n)))) {
      return xaBeX64SwFtFlagsDeadP(tail(xs), tails, al_wrap((depth - 1n)));
    } else {
      return null;
    }
  }
}

/** True when no branch, jump, RIP-relative label reference, or indirect switch jump in `xs` can reach `lbls`. */
// local
function xaBeX64SwFtNoRefP(xs: unknown, lbls: unknown): unknown {
  if (((xs === null) || (al_len(lbls) === 0n))) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 60n)) {
      return null;
    } else if ((((op === 5n) || (op === 6n) || (op === 15n) || (op === 16n)) && lbls.has(nth(2n, ins)))) {
      return null;
    } else if ((((op === 7n) || (op === 8n) || (op === 17n)) && lbls.has(nth(1n, ins)))) {
      return null;
    } else {
      return xaBeX64SwFtNoRefP(tail(xs), lbls);
    }
  }
}

// local
function xaBeX64SwFtSkipEpi(xs: unknown, nrest: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((nrest < 5n) &&
    (head(head(xs)) === 2n) &&
    (nth(2n, head(xs)) === 5n) &&
    (nth(3n, head(xs)) < 0n) &&
    al_truthy(xaBeX64SwCsRegP(nth(1n, head(xs)))))) {
    return xaBeX64SwFtSkipEpi(tail(xs), al_wrap((nrest + 1n)));
  } else if ((al_equal(head(xs), [1n, 4n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(nth(1n, xs), [19n, 5n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(nth(2n, xs), [21n]))) {
    return tail(tail(tail(xs)));
  } else {
    return null;
  }
}

/** True when neither `lslow` nor any `ft-br` target in `xs` points to a label inside `pfx-lbls`. */
// local
function xaBeX64SwFtBrsOutsideP(xs: unknown, lslow: unknown, pfxLbls: unknown): unknown {
  if (pfxLbls.has(lslow)) {
    return null;
  } else if ((xs === null)) {
    return true;
  } else if ((al_eq(head(head(xs)), sym("ft-br")) && pfxLbls.has(nth(2n, head(xs))))) {
    return null;
  } else {
    return xaBeX64SwFtBrsOutsideP(tail(xs), lslow, pfxLbls);
  }
}

// local
function xaBeX64SwFtScan(xs: unknown, k: unknown, tails: unknown, pfxAcc: unknown, pfxLbls: unknown): unknown {
  if (((xs === null) || (k >= 32n))) {
    return null;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if (((op === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))) {
      return xaBeX64SwFtScan(r1, k, tails, cons(ins, pfxAcc), mapPut(pfxLbls, nth(1n, ins), true));
    } else if (((op === 5n) && al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) {
      const tgt = nth(2n, ins);
      const hasLbl = (pairp(r1) && al_bool((head(head(r1)) === 0n)));
      const e0 = (al_truthy(hasLbl) ? tail(r1) : r1);
      const hasMv = (pairp(e0) && al_equal(head(e0), [150n, 224n, 0n]));
      const epiIn = (al_truthy(hasMv) ? tail(e0) : e0);
      const remAfterEpi = xaBeX64SwFtSkipEpi(epiIn, 0n);
      const ttail = (tails.get(tgt) ?? null);
      if (((!(remAfterEpi === null)) &&
        (!(ttail === null)) &&
        al_truthy(xaBeX64SwFtFlagsDeadP(ttail, tails, 4n)) &&
        al_truthy(xaBeX64SwFtNoRefP((al_truthy(hasLbl) ? r1 : remAfterEpi), pfxLbls)) &&
        al_truthy(xaBeX64SwFtBrsOutsideP(pfxAcc, tgt, pfxLbls)))) {
        return [reverse(pfxAcc), nth(1n, ins), tgt, (al_truthy(hasLbl) ? r1 : remAfterEpi), hasMv];
      } else if (((!(ttail === null)) && al_truthy(xaBeX64SwFtFlagsDeadP(ttail, tails, 4n)))) {
        return xaBeX64SwFtScan(r1, al_wrap((k + 1n)), tails, cons([sym("ft-br"), nth(1n, ins), tgt], pfxAcc), pfxLbls);
      } else {
        return null;
      }
    } else if (al_truthy(xaBeX64SwFtInstOkP(ins))) {
      return xaBeX64SwFtScan(r1, al_wrap((k + 1n)), tails, cons(ins, pfxAcc), pfxLbls);
    } else {
      return null;
    }
  }
}

// local
function xaBeX64SwFtEmit(xs: unknown, pro: unknown, cmod: unknown, pfxAcc: unknown, stubsAcc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(pfxAcc), stubsAcc, cmod];
  } else {
    const ins = head(xs);
    if (al_eq(head(ins), sym("ft-br"))) {
      const lp = xaCmodLabel(".Lswf_", cmod);
      const slbl = head(lp);
      const st1 = cons([7n, nth(2n, ins)], xaRevPrepend(pro, cons([0n, slbl], stubsAcc)));
      return xaBeX64SwFtEmit(tail(xs), pro, tail(lp), cons([5n, nth(1n, ins), slbl], pfxAcc), st1);
    } else {
      return xaBeX64SwFtEmit(tail(xs), pro, cmod, cons(ins, pfxAcc), stubsAcc);
    }
  }
}

export function xaBeX64SwFallthroughRet(ir: unknown, prePro: unknown, pro: unknown, rest: unknown, fr: unknown, spillM: unknown, cmod: unknown): unknown {
  if ((al_truthy(xaBeX64FrCountedP(fr)) ||
    (!(spillM === 0n)) ||
    (xaListLen(pro) > 16n) ||
    (!al_truthy(xaBeX64SwFtProPureP(pro))))) {
    return cons(ir, cmod);
  } else {
    const tails = xaBeX64SwLocalTails(rest, new Map());
    const sc = xaBeX64SwFtScan(rest, 0n, tails, null, new Map());
    if ((sc === null)) {
      return cons(ir, cmod);
    } else {
      const em = xaBeX64SwFtEmit(nth(0n, sc), pro, cmod, null, null);
      const pfx = nth(0n, em);
      const stubs = reverse(nth(1n, em));
      const cmod1 = nth(2n, em);
      const win64P = ((!(cmod === null)) ? xaTgtWin64AbiP(xaCmodTargetDesc(cmod)) : null);
      if ((al_truthy(win64P) && (!(stubs === null)))) {
        return cons(ir, cmod);
      } else {
        const cc = nth(1n, sc);
        const lslow = nth(2n, sc);
        const rem = nth(3n, sc);
        const hasMv = nth(4n, sc);
        const lp = xaCmodLabel(".Lswp_", cmod1);
        const plbl = head(lp);
        const cmod2 = tail(lp);
        const fallOk = (pairp(rem) && al_equal(head(rem), [0n, lslow]));
        const slowHdr = (al_truthy(fallOk) ? cons([0n, plbl], pro) : xaAppendFast(cons([0n, plbl], pro), [[7n, lslow]]));
        const retSeq = (al_truthy(hasMv) ? [[5n, cc, plbl], [150n, 224n, 0n], [21n]] : [[5n, cc, plbl], [21n]]);
        const tail1 = ((stubs === null) ? rem : xaAppendFast(rem, stubs));
        const ir1 = xaAppendFast(prePro, xaAppendFast(pfx, xaAppendFast(retSeq, xaAppendFast(slowHdr, tail1))));
        return cons(ir1, cmod2);
      }
    }
  }
}

/**
 * Match `(l.add (l.shl x 3) 8*k)` where `x` is a narrow `l.sext`/`l.zext` to `i64` (source width <= 32, so |x| <= 2^32)
 * and |8*k| <= 2^40, so `(x << 3) + 8*k` cannot wrap signed 64-bit and `(l.sar ... 3)` folds cleanly to `(l.add x k)`.
 */
export function xaAirOptLMatchSar3Add(a0: unknown, defM: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(a0), sym("var"))))) {
    return null;
  } else {
    const da = (defM.get(xaAirVOpArg1(a0)) ?? null);
    if ((!(pairp(da) && al_eq(head(da), sym("add-imm")) && al_eq(xaAirVOpTag(nth(1n, da)), sym("var"))))) {
      return null;
    } else {
      const k8 = nth(2n, da);
      const ds = (defM.get(xaAirVOpArg1(nth(1n, da))) ?? null);
      if ((numberp(k8) &&
        (!f64p(k8)) &&
        (al_mod(k8, 8n) === 0n) &&
        (k8 >= -1099511627776n) &&
        (k8 <= 1099511627775n) &&
        pairp(ds) &&
        al_eq(head(ds), sym("shl")) &&
        (nth(2n, ds) === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, ds)), sym("var")))) {
        const xnm = xaAirVOpArg1(nth(1n, ds));
        const ent = (valtbl.get(xnm) ?? null);
        const dty = ((pairp(ent) && (!(nth(1n, ent) === null))) ? al_str(nth(1n, ent)) : "");
        const dop = ((pairp(ent) && (!(nth(5n, ent) === null))) ? al_str(nth(5n, ent)) : "");
        const site = (
          (al_equal(dty, "i64") && (al_equal(dop, "l.sext") || al_equal(dop, "l.zext")))
            ? xaAirOptLicmSite(xnm, valtbl, blocks)
            : null
        );
        const sargs = (((!(site === null)) && (!(nth(1n, site) === null))) ? xaAirInstArgs(nth(1n, site)) : null);
        const srcOp = ((pairp(sargs) && al_eq(xaAirVOpTag(head(sargs)), sym("imm-type")) && pairp(tail(sargs))) ? nth(1n, sargs) : (pairp(sargs) ? head(sargs) : null));
        const sw = ((srcOp === null) ? 0n : xaAirOptKbWidth(xaAirVOpType(srcOp, valtbl)));
        if (((sw > 0n) && (sw <= 32n))) {
          return cons(nth(1n, ds), al_div(k8, 8n));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/**
 * True when `a` is defined by `(l.add x y)` where one operand equals `b` and `srng` proves both `x, y >= 0`
 * with `hi(x) + hi(y) <= 2^63 - 1` (no unsigned 64-bit wrap), so `(l.ult a b)` is statically `'false`.
 */
export function xaAirDpUltNonnegAddP(a: unknown, b: unknown, srng: unknown, blocks: unknown, valtbl: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(a), sym("var")) && al_eq(xaAirVOpTag(b), sym("var"))))) {
    return null;
  } else {
    const site = xaAirOptLicmSite(xaAirVOpArg1(a), valtbl, blocks);
    if (((site === null) || (nth(1n, site) === null))) {
      return null;
    } else {
      const ins = nth(1n, site);
      const args = xaAirInstArgs(ins);
      if ((!(al_equal(al_str(xaAirInstOp(ins)), "l.add") && pairp(args) && pairp(tail(args))))) {
        return null;
      } else {
        const x = nth(0n, args);
        const y = nth(1n, args);
        const other = (al_equal(x, b) ? y : (al_equal(y, b) ? x : null));
        if ((other === null)) {
          return null;
        } else {
          const ro = xaAirOptLDpOpSrng(other, srng);
          const rb = xaAirOptLDpOpSrng(b, srng);
          return (
            pairp(ro) &&
            (
              pairp(rb) &&
              (
                al_bool((!(head(ro) === null))) &&
                (
                  al_bool((head(ro) >= 0n)) &&
                  (
                    al_bool((!(tail(ro) === null))) &&
                    (
                      al_bool((!(head(rb) === null))) &&
                      (
                        al_bool((head(rb) >= 0n)) &&
                        (al_bool((!(tail(rb) === null))) && al_bool(((tail(ro) + tail(rb)) <= 9223372036854775807n)))
                      )
                    )
                  )
                )
              )
            )
          );
        }
      }
    }
  }
}

/** Shared R2 fresh suffix allocator and memory-forwarding table helpers (placed here to keep `xa_air_fmt` < 3000 LOC). */
export function xaAirR2SfxFreeP(keys: unknown, sfx: unknown, tbl: unknown): unknown {
  if ((keys === null)) {
    return true;
  } else if (tbl.has((head(keys) + sfx))) {
    return null;
  } else {
    return xaAirR2SfxFreeP(tail(keys), sfx, tbl);
  }
}

export function xaAirR2PickSfx(pfx: unknown, vkeys: unknown, bkeys: unknown, vt: unknown, bi: unknown, k: bigint): unknown {
  const sfx = (pfx + (numberToString(k) + "_"));
  if ((al_truthy(xaAirR2SfxFreeP(vkeys, sfx, vt)) && al_truthy(xaAirR2SfxFreeP(bkeys, sfx, bi)))) {
    return sfx;
  } else {
    return xaAirR2PickSfx(pfx, vkeys, bkeys, vt, bi, al_wrap((k + 1n)));
  }
}

export function xaAirR2mTySz(ty: unknown): bigint {
  if ((pairp(ty) &&
    al_equal(head(ty), sym("vec")) &&
    al_equal(nth(1n, ty), "f64") &&
    al_equal(nth(2n, ty), 2n))) {
    return 16n;
  } else if ((al_equal(ty, "f64") || al_equal(ty, "i64") || al_equal(ty, "val"))) {
    return 8n;
  } else if ((al_equal(ty, "i32") || al_equal(ty, "f32"))) {
    return 4n;
  } else if (al_equal(ty, "i16")) {
    return 2n;
  } else if (al_equal(ty, "i8")) {
    return 1n;
  } else {
    return 0n;
  }
}

export function xaAirR2mTyKey(ty: unknown): string {
  if (pairp(ty)) {
    return ("v:" + (al_str(nth(1n, ty)) + (":" + numberToString(nth(2n, ty)))));
  } else {
    return al_str(ty);
  }
}

/**
 * Keep ONLY entries on the EXACT SAME base SSA name whose byte range `[ed, ed+es)` is strictly disjoint from `[d, d+sz)`.
 * Every entry on any different base SSA name (may alias!) and every overlapping entry on the same base is DROPPED.
 */
export function xaAirR2mKill(entList: unknown, base: unknown, d: bigint, sz: bigint, acc: unknown): unknown {
  if ((entList === null)) {
    return acc;
  } else {
    const e = head(entList);
    const eb = nth(0n, e);
    const ed = nth(2n, e);
    const es = nth(3n, e);
    const keep = (
      al_equal(eb, base) &&
      (al_bool((ed >= al_wrap((d + sz)))) || al_bool((d >= al_wrap((ed + es)))))
    );
    return xaAirR2mKill(tail(entList), base, d, sz, (al_truthy(keep) ? cons(e, acc) : acc));
  }
}

/** Transitively chase `sub-m` with cycle detection (fail-closed -> nil). */
// local
function xaAirR2mChase(op: unknown, sm: unknown, seen: unknown, fuel: bigint): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return op;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const vn = xaAirVOpArg1(op);
    if (seen.has(vn)) {
      return null;
    } else {
      const nx = (sm.get(vn) ?? null);
      if ((nx === null)) {
        return op;
      } else {
        return xaAirR2mChase(nx, sm, mapPut(seen, vn, true), al_wrap((fuel - 1n)));
      }
    }
  }
}

export function xaAirR2mFlatten(ks: unknown, sm: unknown, lim: bigint, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const v = xaAirR2mChase((sm.get(head(ks)) ?? null), sm, mapPut(new Map(), head(ks), true), lim);
    if ((v === null)) {
      return null;
    } else {
      return xaAirR2mFlatten(tail(ks), sm, lim, mapPut(acc, head(ks), v));
    }
  }
}

export function xaAirR2mFind(entList: unknown, base: unknown, ty: unknown, d: bigint): unknown {
  if ((entList === null)) {
    return null;
  } else if ((al_equal(nth(0n, head(entList)), base) &&
    al_equal(nth(1n, head(entList)), ty) &&
    (nth(2n, head(entList)) === d))) {
    return head(entList);
  } else {
    return xaAirR2mFind(tail(entList), base, ty, d);
  }
}

/** True when `attrs` contains only harmless fixnum-kind hints (`k0`/`k1`) or is nil. */
export function xaAirR2jtAttrsOkP(attrs: unknown): unknown {
  if ((attrs === null)) {
    return true;
  } else if ((pairp(head(attrs)) &&
    (al_equal(al_str(head(head(attrs))), "k0") || al_equal(al_str(head(head(attrs))), "k1")))) {
    return xaAirR2jtAttrsOkP(tail(attrs));
  } else {
    return null;
  }
}

export function xaAirR2vDefPos(insts: readonly unknown[], i: bigint, n: bigint, defM: unknown, posM: unknown): unknown {
  if ((i >= n)) {
    return cons(defM, posM);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && (tail(ds) === null))) {
      const dn = xaAirVDstName(head(ds));
      return xaAirR2vDefPos(insts, al_wrap((i + 1n)), n, mapPut(defM, dn, ins), mapPut(posM, dn, i));
    } else {
      return xaAirR2vDefPos(insts, al_wrap((i + 1n)), n, defM, posM);
    }
  }
}

export function xaAirR2vRoPureP(op: unknown): unknown {
  return (
    al_equal(op, "l.fadd") ||
    (
      al_equal(op, "l.fsub") ||
      (
        al_equal(op, "l.fmul") ||
        (
          al_equal(op, "l.fdiv") ||
          (
            al_equal(op, "l.fsqrt") ||
            (
              al_equal(op, "l.ffloor") ||
              (
                al_equal(op, "l.fceil") ||
                (
                  al_equal(op, "l.ftrunc") ||
                  (
                    al_equal(op, "l.add") ||
                    (
                      al_equal(op, "l.sub") ||
                      (
                        al_equal(op, "l.mul") ||
                        (
                          al_equal(op, "l.bitcast") ||
                          (
                            al_equal(op, "l.val.bits") ||
                            (
                              al_equal(op, "l.fix.word") ||
                              (
                                al_equal(op, "h.const") ||
                                (
                                  al_equal(op, "v.add") ||
                                  (
                                    al_equal(op, "v.sub") ||
                                    (
                                      al_equal(op, "v.mul") ||
                                      (
                                        al_equal(op, "v.broadcast") ||
                                        (al_equal(op, "v.pack") || (al_equal(op, "v.packh") || al_equal(op, "v.extract")))
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

