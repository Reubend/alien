// [Alien pure view (ts) | 77 fns, 0 structs | 0 effectful]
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
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Return 4-space indentation for a Swift nesting level, fast-pathing depths 0..6. */
export function xarSwIndent(lvl: bigint): string {
  return xarIndent(lvl);
}

/** Format a byte as a Swift `\u{NN}` scalar escape for ASCII control bytes or invalid UTF-8 bytes. */
// local
function xarSwUByte(cc: bigint): string {
  return ("\\u{" + xarHexNibble(((cc >> 4n) & 15n)) + xarHexNibble((cc & 15n)) + "}");
}

/** Map ASCII control characters, quotes, and backslashes to canonical Swift string escapes. */
// local
function xarSwEscAscii(cc: bigint): string {
  switch (cc) {
    case 0n:
    {
      return "\\0";
    }
    case 9n:
    {
      return "\\t";
    }
    case 10n:
    {
      return "\\n";
    }
    case 13n:
    {
      return "\\r";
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
      return xarSwUByte(cc);
    }
  }
}

/** Tail-recursively build a Swift double-quoted string literal preserving valid UTF-8 and escaping control/raw bytes. */
// local
function xarSwEscapeStrLoop(s: string, i: bigint, n: bigint, seg: bigint, acc: unknown): string {
  if ((i >= n)) {
    return bytesConcat(cons("\"", reverse(cons("\"", xarCgeFlush(s, seg, i, acc)))));
  } else {
    const cc = al_at(s, i);
    if ((cc < 128n)) {
      if (((cc === 34n) || (cc === 92n) || (cc < 32n) || (cc === 127n))) {
        return xarSwEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarSwEscAscii(cc), xarCgeFlush(s, seg, i, acc)));
      } else {
        return xarSwEscapeStrLoop(s, al_wrap((i + 1n)), n, seg, acc);
      }
    } else {
      const k = xarUtf8SeqLen(s, i, n);
      if ((k > 0n)) {
        return xarSwEscapeStrLoop(s, al_wrap((i + k)), n, seg, acc);
      } else {
        return xarSwEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarSwUByte(cc), xarCgeFlush(s, seg, i, acc)));
      }
    }
  }
}

/** Wrap a byte string in a Swift double-quoted string literal safe against interpolation and raw bytes. */
export function xarSwEscapeStr(s: string): string {
  return xarSwEscapeStrLoop(s, 0n, al_len(s), 0n, null);
}

/** Neutralize both `* /` and `/ *` (plus NUL/newlines/bad UTF-8) inside nested Swift/Kotlin block comments. */
// local
function xarSkSanitizeBlkLoop(s: string, i: bigint, n: bigint, seg: bigint, acc: unknown): string {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(xarCgeFlush(s, seg, i, acc)));
    }
  } else {
    const cc = al_at(s, i);
    if (((cc === 0n) || (cc === 10n) || (cc === 13n))) {
      return xarSkSanitizeBlkLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(" ", xarCgeFlush(s, seg, i, acc)));
    } else if (((al_wrap((i + 1n)) < n) &&
      al_truthy((() => {
        const d = al_at(s, al_wrap((i + 1n)));
        return (
          (al_bool((cc === 42n)) && al_bool((d === 47n))) ||
          (al_bool((cc === 47n)) && al_bool((d === 42n)))
        );
      })()))) {
      return xarSkSanitizeBlkLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(" ", xarCgeFlush(s, seg, al_wrap((i + 1n)), acc)));
    } else if (al_truthy(xarCoreMLsPsP(s, i, n, cc))) {
      return xarSkSanitizeBlkLoop(s, al_wrap((i + 3n)), n, al_wrap((i + 3n)), cons(" ", xarCgeFlush(s, seg, i, acc)));
    } else if ((cc >= 128n)) {
      const bk = xarCppBidiLen(s, i, n);
      if ((bk > 0n)) {
        return xarSkSanitizeBlkLoop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons("?", xarCgeFlush(s, seg, i, acc)));
      } else {
        const k = xarUtf8SeqLen(s, i, n);
        if ((k > 0n)) {
          return xarSkSanitizeBlkLoop(s, al_wrap((i + k)), n, seg, acc);
        } else {
          return xarSkSanitizeBlkLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("?", xarCgeFlush(s, seg, i, acc)));
        }
      }
    } else {
      return xarSkSanitizeBlkLoop(s, al_wrap((i + 1n)), n, seg, acc);
    }
  }
}

/** Make text safe inside a Swift or Kotlin block comment (where `/ *` nests). */
export function xarSkSanitizeBlkCmt(s: string): string {
  return xarSkSanitizeBlkLoop(s, 0n, al_len(s), 0n, null);
}

/** Skip a Swift/Kotlin nested `/ * ... * /` block comment starting right after its opening `/ *`. */
// local
function xarSkSkipBlkCmt(s: string, i: bigint, n: bigint, cdepth: bigint): bigint {
  if (((cdepth <= 0n) || (i >= n))) {
    return i;
  } else if (((al_wrap((i + 2n)) <= n) && al_truthy(stringEqAt(s, i, "/*")))) {
    return xarSkSkipBlkCmt(s, al_wrap((i + 2n)), n, al_wrap((cdepth + 1n)));
  } else if (((al_wrap((i + 2n)) <= n) && al_truthy(stringEqAt(s, i, "*/")))) {
    return xarSkSkipBlkCmt(s, al_wrap((i + 2n)), n, al_wrap((cdepth - 1n)));
  } else {
    return xarSkSkipBlkCmt(s, al_wrap((i + 1n)), n, cdepth);
  }
}

/**
 * Index of the first top-level ` / * ` trailing comment outside every `[...]`, `<...>`, and `(...)`
 * of rendered Swift/Kotlin type `s` (ignoring `->` and nested `/ * ... * /`), or -1.
 */
// local
function xarSkTopCmt(s: string, i: bigint, n: bigint, depth: bigint): bigint {
  if ((i >= n)) {
    return -1n;
  } else if (((depth === 0n) && (al_wrap((i + 4n)) <= n) && al_truthy(stringEqAt(s, i, " /* ")))) {
    return i;
  } else if (((al_wrap((i + 2n)) <= n) && al_truthy(stringEqAt(s, i, "/*")))) {
    return xarSkTopCmt(s, xarSkSkipBlkCmt(s, al_wrap((i + 2n)), n, 1n), n, depth);
  } else if (((al_wrap((i + 2n)) <= n) && al_truthy(stringEqAt(s, i, "->")))) {
    return xarSkTopCmt(s, al_wrap((i + 2n)), n, depth);
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c === 91n)) || (al_bool((c === 60n)) || al_bool((c === 40n))));
  })())) {
    return xarSkTopCmt(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)));
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c === 93n)) || (al_bool((c === 62n)) || al_bool((c === 41n))));
  })())) {
    return xarSkTopCmt(s, al_wrap((i + 1n)), n, ((depth > 0n) ? al_wrap((depth - 1n)) : 0n));
  } else {
    return xarSkTopCmt(s, al_wrap((i + 1n)), n, depth);
  }
}

/** True when `->` appears at top level (outside `[...]`, `<...>`, `(...)`, and `/ * ... * /`) in Swift/Kotlin type `s`. */
// local
function xarSkTopArrowP(s: string, i: bigint, n: bigint, depth: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else if (((al_wrap((i + 2n)) <= n) && al_truthy(stringEqAt(s, i, "/*")))) {
    return xarSkTopArrowP(s, xarSkSkipBlkCmt(s, al_wrap((i + 2n)), n, 1n), n, depth);
  } else if (((al_wrap((i + 2n)) <= n) && al_truthy(stringEqAt(s, i, "->")))) {
    if ((depth === 0n)) {
      return true;
    } else {
      return xarSkTopArrowP(s, al_wrap((i + 2n)), n, depth);
    }
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c === 91n)) || (al_bool((c === 60n)) || al_bool((c === 40n))));
  })())) {
    return xarSkTopArrowP(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)));
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c === 93n)) || (al_bool((c === 62n)) || al_bool((c === 41n))));
  })())) {
    return xarSkTopArrowP(s, al_wrap((i + 1n)), n, ((depth > 0n) ? al_wrap((depth - 1n)) : 0n));
  } else {
    return xarSkTopArrowP(s, al_wrap((i + 1n)), n, depth);
  }
}

/** Insert `?` on a rendered Swift/Kotlin type before any top-level trailing ` / * ... * /` comment, avoiding `??`. */
export function xarSkMakeOptional(inner: string): string {
  const n = al_len(inner);
  const cp = xarSkTopCmt(inner, 0n, n, 0n);
  const base = ((cp >= 0n) ? al_sub(inner, 0n, cp) : inner);
  const tail_2 = ((cp >= 0n) ? al_sub(inner, cp, n) : "");
  const blen = al_len(base);
  const opt = (al_truthy(xarSkTopArrowP(base, 0n, blen, 0n)) ? ("(" + base + ")?") : (((blen > 0n) && (al_at(base, al_wrap((blen - 1n))) === 63n)) ? base : (base + "?")));
  return (opt + tail_2);
}

/** Format a Swift/Kotlin `/ * 'a | 'b * /` singleton symbol comment with nested `/ *` and `* /` neutralized. */
export function xarSkSymCmt(names: unknown): string {
  const joined = stringJoin(
    xarMapList(
      names,
      ((n) => {
        return ("'" + n);
      })
    ),
    " | "
  );
  return (" /* " + xarSkSanitizeBlkCmt(joined) + " */");
}

/** Pre-scan an AST form list to collect every `(setq sym ...)` target symbol string into a map for mutability checks. */
export function xarSkCollectMuts(forms: unknown, acc: unknown): ReadonlyMap<unknown, unknown> {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const a = head(forms);
    if (symbolp(a)) {
      if (al_eq(a, sym("quote"))) {
        return acc;
      } else if ((al_eq(a, sym("setq")) && pairp(tail(forms)) && symbolp(head(tail(forms))))) {
        const s = al_str(head(tail(forms)));
        const acc1 = (acc.has(s) ? acc : mapPut(acc, s, true));
        return xarSkCollectMuts(tail(tail(forms)), acc1);
      } else {
        return xarSkCollectMuts(tail(forms), acc);
      }
    } else if (pairp(a)) {
      return xarSkCollectMuts(tail(forms), xarSkCollectMuts(a, acc));
    } else {
      return xarSkCollectMuts(tail(forms), acc);
    }
  }
}

/** Check whether a local symbol is mutated by `setq` in `scope-forms`, using `stbl[key]` as an O(1) fast-path filter. */
export function xarSkSymMutP(sym_2: unknown, scopeForms: unknown, key: string, stbl: unknown): boolean {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const m = ((stbl === null) ? null : (stbl.get(key) ?? null));
    if ((m === null)) {
      return al_bool((xarSkCollectMuts(scopeForms, new Map())).has(al_str(sym_2)));
    } else {
      return (
        al_bool(m.has(al_str(sym_2))) &&
        al_bool((xarSkCollectMuts(scopeForms, new Map())).has(al_str(sym_2)))
      );
    }
  }
}

/** Return the set of Swift reserved keywords escaped with backticks when used as identifiers. */
export function xarSwKwMap(): ReadonlyMap<unknown, unknown> {
  return xarListToSet(
    [
      "associatedtype",
      "await",
      "class",
      "deinit",
      "enum",
      "extension",
      "fileprivate",
      "func",
      "import",
      "init",
      "inout",
      "internal",
      "let",
      "open",
      "operator",
      "private",
      "precedencegroup",
      "protocol",
      "public",
      "rethrows",
      "static",
      "struct",
      "subscript",
      "typealias",
      "var",
      "break",
      "case",
      "catch",
      "continue",
      "default",
      "defer",
      "do",
      "else",
      "fallthrough",
      "for",
      "guard",
      "if",
      "in",
      "repeat",
      "return",
      "throw",
      "switch",
      "where",
      "while",
      "Any",
      "as",
      "false",
      "is",
      "nil",
      "self",
      "Self",
      "super",
      "throws",
      "true",
      "try"
    ]
  );
}

/** Ensure a Swift identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes keywords. */
// local
function xarSwFixHead(s: string, kw: unknown): string {
  const s1 = (((al_len(s) === 0n) || al_truthy(xarGoAllUnderP(s, 0n, al_len(s)))) ? "v_" : s);
  const c0 = al_at(s1, 0n);
  const s2 = (((c0 >= 48n) && (c0 <= 57n)) ? ("_" + s1) : s1);
  if (kw.has(s2)) {
    return ("`" + s2 + "`");
  } else {
    return s2;
  }
}

/** Sanitize each dot-separated segment of a module path into Swift PascalCase namespace segments. */
// local
function xarSwModPascalSegs(segs: unknown, kw: unknown, acc: unknown): string {
  if ((segs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarSwModPascalSegs(tail(segs), kw, cons(xarSwPascalIdent(head(segs), kw), acc));
  }
}

/** Convert a dotted Alien module name into its Swift PascalCase enum namespace identifier. */
export function xarSwModNs(mlow: string, kw: unknown): string {
  return xarSwModPascalSegs(xarSplitDotLoop(mlow, 0n, al_len(mlow), 0n, null), kw, null);
}

/** Compute the base lowerCamelCase Swift identifier for a raw symbol, preserving qualified `mod/member` paths. */
// local
function xarSwSanitizeIdentBase(raw: string, kw: unknown): string {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const n = al_len(raw);
    const sl = (
      (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        (bytesFindByte(raw, 0n, 47n) < 0n))
        ? -1n
        : xarLastSlashLoop(raw, 0n, n, -1n)
    );
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < n) &&
      al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)))) {
      const pfx = al_sub(raw, 0n, sl);
      const mem = al_sub(raw, al_wrap((sl + 1n)), n);
      return (xarSwModNs(stringDowncase(pfx), kw) + "." + xarSwSanitizeIdent(mem, kw));
    } else {
      return xarSwFixHead(xarGoSanLoop(raw, 0n, n, null, null), kw);
    }
  }
}

/** Look up the injective mangled Swift identifier via `scache`, `mg:` override, or base camelCase sanitization. */
export function xarSwSanitizeIdent(raw: string, kw: unknown): string {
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
        return xarSwSanitizeIdentBase(raw, kw);
      }
    }
  }
}

/** Convert a raw Alien name into a keyword-safe PascalCase Swift type or generic parameter name. */
export function xarSwPascalIdent(raw: string, kw: unknown): string {
  return xarSwFixHead(xarPascalLoop(raw, 0n, al_len(raw), true, null), kw);
}

/** Convert a raw Alien identifier into a clean lowerCamelCase Swift enum case or field name. */
export function xarSwMemberIdent(raw: string, kw: unknown): string {
  const s = xarGoSanLoop(stringDowncase(raw), 0n, al_len(raw), null, null);
  return xarSwFixHead(s, kw);
}

/** Strip surrounding backticks from a Swift identifier before appending a numeric disambiguation suffix. */
// local
function xarSwUnquoteIdent(s: string): string {
  const n = al_len(s);
  if (((n >= 2n) && (al_at(s, 0n) === 96n) && (al_at(s, al_wrap((n - 1n))) === 96n))) {
    return al_sub(s, 1n, al_wrap((n - 1n)));
  } else {
    return s;
  }
}

/** Precompute base Swift identifiers and a raw-to-base map in one pass for collision assignment. */
// local
function xarSwMangleBases(names: unknown, kw: unknown, bases: unknown, bmap: unknown): unknown {
  if ((names === null)) {
    return [bases, bmap];
  } else {
    const raw = head(names);
    const b = xarSwSanitizeIdentBase(raw, kw);
    return xarSwMangleBases(tail(names), kw, mapPut(bases, b, true), mapPut(bmap, raw, b));
  }
}

/** Assign unique Swift identifiers across all program symbols while populating the `scache` memo table. */
// local
function xarSwMangleAssign(names: unknown, kw: unknown, bases: unknown, bmap: unknown, taken: unknown, ov: unknown, scache: unknown): unknown {
  if ((names === null)) {
    return [taken, ov, scache];
  } else {
    const raw = head(names);
    const b = (bmap.get(raw) ?? null);
    const cacheable = al_bool((bytesFindByte(raw, 0n, 47n) < 0n));
    if ((al_equal(raw, "_") || (!taken.has(b)))) {
      return xarSwMangleAssign(tail(names), kw, bases, bmap, mapPut(taken, b, raw), ov, (al_truthy(cacheable) ? mapPut(scache, raw, b) : scache));
    } else {
      const stem = xarSwUnquoteIdent(b);
      const cand = xarMangleFresh(stem, 2n, taken, bases);
      return xarSwMangleAssign(tail(names), kw, bases, bmap, mapPut(taken, cand, raw), mapPut(ov, ("mg: " + raw), cand), (al_truthy(cacheable) ? mapPut(scache, raw, cand) : scache));
    }
  }
}

/** Build the per-program Swift keyword, `scache`, and injective mangling table. */
export function xarSwBuildMangle(forms: unknown, stbl: unknown): ReadonlyMap<unknown, unknown> {
  const kw00 = mapPut(xarSwKwMap(), "qm-on", true);
  const kw0 = xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, new Map())));
  const names = xarCollectSyms(forms, null, new Map(), null);
  const taken0 = mapPut(new Map(), "_", true);
  const [bases, bmap] = xarSwMangleBases(names, kw0, new Map(), new Map());
  const [taken, ov, scache] = xarSwMangleAssign(names, kw0, bases, bmap, taken0, new Map(), new Map());
  return mapPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw0, ov)), sym("scache"), scache);
}

/** Fetch the prebuilt Swift mangling/keyword table from `stbl`, falling back to the base keyword set. */
export function xarSwStblKw(stbl: unknown): ReadonlyMap<unknown, unknown> {
  const k = ((stbl === null) ? null : (stbl.get("__kw_swift") ?? null));
  if ((k === null)) {
    return xarSwKwMap();
  } else {
    return k;
  }
}

/** Create a fresh Swift lexical scope environment backed by the symbol table's mangling map. */
export function xarSwEnvEmpty(stbl: unknown): unknown {
  return [new Map(), new Map(), xarSwStblKw(stbl), null, new Map(), new Map()];
}

/** Allocate a collision-free Swift local variable name, appending numeric suffixes on shadowing collisions. */
export function xarSwEnvAlloc(rawSym: unknown, env: unknown): unknown {
  const raw = (symbolp(rawSym) ? al_str(rawSym) : "_v");
  const kw = xarEnvKw(env);
  const base = xarSwSanitizeIdent(raw, kw);
  const rmap = xarEnvRmap(env);
  const used = xarEnvUsed(env);
  const chosen = (used.has(base) ? xarEnvFreshLoop(xarSwUnquoteIdent(base), 2n, used, kw) : base);
  const nrmap = mapPut(rmap, raw, chosen);
  const nused = mapPut(used, chosen, true);
  return [chosen, [nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)]];
}

/** Allocate a fresh Swift local name while preserving `_` as the discard wildcard. */
export function xarSwEnvAllocWild(rawSym: unknown, env: unknown): unknown {
  const raw = (symbolp(rawSym) ? al_str(rawSym) : "_");
  if (al_equal(raw, "_")) {
    return ["_", env];
  } else {
    return xarSwEnvAlloc(rawSym, env);
  }
}

/** Mark sanitized imported symbol names as used in the Swift scope environment. */
// local
function xarSwAddUsedIdents(ks: unknown, kw: unknown, used: unknown): unknown {
  if ((ks === null)) {
    return used;
  } else {
    return xarSwAddUsedIdents(tail(ks), kw, mapPut(used, xarSwSanitizeIdent(head(ks), kw), true));
  }
}

/** Update Swift scope aliases and unqualified imports from an `(import ...)` form. */
export function xarSwEnvApplyImport(env: unknown, f: unknown, stbl: unknown): unknown {
  if ((!(pairp(tail(f)) && symbolp(head(tail(f)))))) {
    return env;
  } else {
    const tm = stringDowncase(al_str(head(tail(f))));
    const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
    const apfx = (al_truthy(hasAl) ? stringDowncase(al_str(alias)) : tm);
    const al0 = xarEnvAliases(env);
    const al1 = mapPut(((al0 === null) ? new Map() : al0), apfx, tm);
    const uq0 = (() => {
      const m = xarEnvUnqual(env);
      if ((m === null)) {
        return new Map();
      } else {
        return m;
      }
    })();
    const uq1 = ((al_truthy(hasOn) && al_truthy(xarProperListP(onlys))) ? xarEnvAddOnly(uq0, tm, onlys) : (al_truthy(hasAl) ? uq0 : (() => {
      const expAll = ((stbl === null) ? null : (stbl.get(("__mod_exp_all_" + tm)) ?? null));
      const exps = ((stbl === null) ? null : (stbl.get(("__mod_exps_" + tm)) ?? null));
      if (((!al_truthy(expAll)) && (!(exps === null)))) {
        return xarEnvAddKeys(uq0, tm, mapKeys(exps));
      } else {
        const defs = ((stbl === null) ? null : (stbl.get(("__mod_defs_" + tm)) ?? null));
        if ((defs === null)) {
          return uq0;
        } else {
          return xarEnvAddKeys(uq0, tm, mapKeys(defs));
        }
      }
    })()));
    const kw = xarEnvKw(env);
    const u1 = xarSwAddUsedIdents(mapKeys(uq1), kw, xarEnvUsed(env));
    return xarEnvWithMod(xarEnvWithUsed(env, u1), xarEnvCurmod(env), al1, uq1);
  }
}

/** Seed top-level or module-local function names into the Swift rename map so calls resolve cleanly. */
// local
function xarSwSeedDefNames(forms: unknown, rmap: unknown, kw: unknown): unknown {
  if ((forms === null)) {
    return rmap;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (xarProperListLen(f) >= 3n) &&
      (((al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("def-")) ||
            al_eq(head(f), sym("defun-local"))) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))))) {
      const [_fsym, raw, _tps] = xarSplitFnHdr(head(tail(f)));
      return xarSwSeedDefNames(tail(forms), mapPut(rmap, raw, xarSwSanitizeIdent(raw, kw)), kw);
    } else {
      return xarSwSeedDefNames(tail(forms), rmap, kw);
    }
  }
}

/** Seed a Swift scope environment with definition names in the current top-level or module scope. */
export function xarSwEnvSeedTopDefs(forms: unknown, env: unknown, stbl: unknown): unknown {
  const kw = xarEnvKw(env);
  const rm = xarSwSeedDefNames(forms, xarEnvRmap(env), kw);
  return [rm, xarEnvUsed(env), kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)];
}

/** Resolve a type or ADT name to its Swift PascalCase identifier, qualifying cross-module references with `ModNs.`. */
export function xarSwLookupPascal(raw: string, env: unknown, stbl: unknown, kw: unknown): string {
  const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
  if ((!(tmod === null))) {
    const qlow = (tmod + "/" + stringDowncase(mem));
    const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + qlow)) ?? null));
    const mbase = xarSwFixHead(((hit === null) ? xarPascalLoop(mem, 0n, al_len(mem), true, null) : hit), kw);
    const cm = xarEnvCurmod(env);
    if (((!(cm === null)) && al_equal(cm, tmod))) {
      return mbase;
    } else {
      return (xarSwModNs(tmod, kw) + "." + mbase);
    }
  } else {
    const n = al_len(raw);
    const sl = (
      (al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/"))
        ? -1n
        : xarLastSlashLoop(raw, 0n, n, -1n)
    );
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < n) &&
      al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)) &&
      (!(al_truthy(xarTopTypeP(raw, stbl)))))) {
      const pfx = al_sub(raw, 0n, sl);
      const mem_2 = al_sub(raw, al_wrap((sl + 1n)), n);
      const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + stringDowncase(raw))) ?? null));
      const mbase = xarSwFixHead(((hit === null) ? xarPascalLoop(mem_2, 0n, al_len(mem_2), true, null) : hit), kw);
      return (xarSwModNs(stringDowncase(pfx), kw) + "." + mbase);
    } else {
      const low = stringDowncase(raw);
      const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + low)) ?? null));
      const base = ((hit === null) ? xarPascalLoop(raw, 0n, al_len(raw), true, null) : hit);
      return xarSwFixHead(base, kw);
    }
  }
}

/** Resolve a value/function symbol reference in Swift, honoring locals, module qualifiers, and mangling. */
export function xarSwEnvLookup(raw: string, env: unknown, stbl: unknown): string {
  const hit = (xarEnvRmap(env).get(raw) ?? null);
  if (al_truthy(hit)) {
    return hit;
  } else {
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const [tmod, mem] = xarResolveModSym(raw, null, env, stbl);
    if ((!(tmod === null))) {
      if (((!(cm === null)) && al_equal(cm, tmod))) {
        return xarSwSanitizeIdent(mem, kw);
      } else {
        return (xarSwModNs(tmod, kw) + "." + xarSwSanitizeIdent(mem, kw));
      }
    } else {
      return xarSwSanitizeIdent(raw, kw);
    }
  }
}

/** Map a packed Alien primitive vector head name to its Swift element type. */
// local
function xarSwPrimVecElem(hn: string): string {
  if (al_equal(hn, "f64-vec")) {
    return "Double";
  } else if (al_equal(hn, "i64-vec")) {
    return "Int64";
  } else if (al_equal(hn, "f32-vec")) {
    return "Float";
  } else if (al_equal(hn, "i32-vec")) {
    return "Int32";
  } else if (al_equal(hn, "u8-vec")) {
    return "UInt8";
  } else {
    return "Any";
  }
}

/** Translate a list of Alien type expressions into Swift type strings. */
export function xarSwRenderTypeList(tys: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(tys))) {
    return reverse(acc);
  } else {
    return xarSwRenderTypeList(tail(tys), kw, env, stbl, tpset, cons(xarSwRenderTypeTp(head(tys), kw, env, stbl, tpset), acc));
  }
}

/** Translate an atomic Alien type symbol into its idiomatic Swift type spelling. */
// local
function xarSwRenderAtomType(ty: unknown, kw: unknown, env: unknown, stbl: unknown, effTp: unknown): string {
  const [isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
  const rawSym = (al_truthy(isb) ? al_sub(al_str(ty), 1n, al_len(al_str(ty))) : al_str(ty));
  if (((!(effTp === null)) && effTp.has(nm))) {
    const hit = (effTp.get(nm) ?? null);
    if (stringp(hit)) {
      return hit;
    } else {
      return xarSwPascalIdent(nm, kw);
    }
  } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return "Int64";
  } else if (al_equal(nm, "int")) {
    return "Int";
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return "Double";
  } else if (al_equal(nm, "f32")) {
    return "Float";
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return "Bool";
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return "String";
  } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
    return "String";
  } else if (al_equal(nm, "f64-vec")) {
    return "[Double]";
  } else if (al_equal(nm, "i64-vec")) {
    return "[Int64]";
  } else if (al_equal(nm, "f32-vec")) {
    return "[Float]";
  } else if (al_equal(nm, "i32-vec")) {
    return "[Int32]";
  } else if (al_equal(nm, "u8-vec")) {
    return "[UInt8]";
  } else if ((al_equal(nm, "any") ||
    al_equal(nm, "val") ||
    al_equal(nm, "t") ||
    al_equal(nm, "num") ||
    al_equal(nm, "number"))) {
    return "Any";
  } else if ((al_equal(nm, "list") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "vector") ||
    al_equal(nm, "pvec") ||
    al_equal(nm, "tuple"))) {
    return "[Any]";
  } else if (al_equal(nm, "map")) {
    return "[AnyHashable: Any]";
  } else if (al_equal(nm, "pair")) {
    return "(Any, Any)";
  } else if (al_equal(nm, "pid")) {
    return "Any /* pid */";
  } else if (al_equal(nm, "future")) {
    return "Any /* future */";
  } else {
    return xarSwLookupPascal(rawSym, env, stbl, kw);
  }
}

/** Return true when any rendered Swift union arm is optional (ends with `?`). */
// local
function xarSwAnyOptP(ts: XarStrlist): boolean {
  if ((ts === null)) {
    return null;
  } else if (al_truthy((() => {
    const s = head(ts);
    return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, al_wrap((al_len(s) - 1n))) === 63n)));
  })())) {
    return true;
  } else {
    return xarSwAnyOptP(tail(ts));
  }
}

/** Translate a compound Alien type form (optional, array, dictionary, tuple, function, union, generic) into Swift. */
// local
function xarSwRenderCompoundType(ty: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, effTp: unknown): string {
  const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
  const args = xarStripEffTypeArgs(tail(ty), hn, stbl, xarEnvToModCtx(env));
  if (al_equal(hn, "?")) {
    const inner = (pairp(args) ? xarSwRenderTypeTp(head(args), kw, env, stbl, tpset) : "Any?");
    return xarSkMakeOptional(inner);
  } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
    const elem = (pairp(args) ? xarSwRenderTypeTp(head(args), kw, env, stbl, tpset) : "Any");
    const vlen = (al_equal(hn, "list") ? -1n : xarVecTailLen(args));
    const slen = xarT12LenIdent((al_equal(hn, "list") ? "" : xarT12VecTailLenSym(args, stbl, effTp)), kw);
    if ((al_len(slen) > 0n)) {
      return ("[" + elem + "]" + xarT12LenCmtS(slen));
    } else if ((vlen < 0n)) {
      return ("[" + elem + "]");
    } else {
      return ("[" + elem + "]" + xarLenCmt(vlen));
    }
  } else if (al_truthy(xarPrimVecHeadP(hn))) {
    const vlen = xarPrimVecLen(args);
    const slen = xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw);
    if ((al_len(slen) > 0n)) {
      return ("[" + xarSwPrimVecElem(hn) + "]" + xarT12LenCmtS(slen));
    } else if ((vlen < 0n)) {
      return ("[" + xarSwPrimVecElem(hn) + "]");
    } else {
      return ("[" + xarSwPrimVecElem(hn) + "]" + xarLenCmt(vlen));
    }
  } else if (al_equal(hn, "map")) {
    const kt = (pairp(args) ? xarSwRenderTypeTp(head(args), kw, env, stbl, tpset) : "AnyHashable");
    const vt = (
      (pairp(args) && pairp(tail(args)))
        ? xarSwRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
        : "Any"
    );
    return ("[" + kt + ": " + vt + "]");
  } else if (al_equal(hn, "pair")) {
    const at = (pairp(args) ? xarSwRenderTypeTp(head(args), kw, env, stbl, tpset) : "Any");
    const bt = (
      (pairp(args) && pairp(tail(args)))
        ? xarSwRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
        : "Any"
    );
    return ("(" + at + ", " + bt + ")");
  } else if ((al_equal(hn, "tuple") || al_equal(hn, "values"))) {
    const ts = xarSwRenderTypeList(args, kw, env, stbl, tpset, null);
    if ((ts === null)) {
      return "Void";
    } else if ((tail(ts) === null)) {
      return head(ts);
    } else {
      return ("(" + stringJoin(ts, ", ") + ")");
    }
  } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
    const ps = (
      (pairp(args) && al_truthy(xarProperListP(head(args))))
        ? xarSwRenderTypeList(head(args), kw, env, stbl, tpset, null)
        : null
    );
    const rt = (
      (pairp(args) && pairp(tail(args)))
        ? xarSwRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
        : "Any"
    );
    return ("(" + stringJoin(ps, ", ") + ") -> " + rt);
  } else if (al_equal(hn, "or")) {
    const sn = xarT12SymUnionNames(xarFlattenOrArgs(args));
    if ((!(sn === null))) {
      return ("String" + xarSkSymCmt(sn));
    } else {
      const ts = xarDedupStrs(xarStripBlkCmtsList(xarSwRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, null), null));
      if ((ts === null)) {
        return "Any?";
      } else if ((tail(ts) === null)) {
        return head(ts);
      } else {
        return ((al_truthy(xarSwAnyOptP(ts)) ? "Any? /* " : "Any /* ") + xarSkSanitizeBlkCmt(stringJoin(ts, " | ")) + " */");
      }
    }
  } else if (al_equal(hn, "struct")) {
    if ((pairp(args) && (tail(args) === null))) {
      return xarSwRenderTypeTp(head(args), kw, env, stbl, tpset);
    } else {
      return "Any?";
    }
  } else if (al_truthy(xarStrEq2(hn, "pid", "future"))) {
    if (pairp(args)) {
      const inner = xarSkSanitizeBlkCmt(xarStripBlkCmts(xarSwRenderTypeTp(head(args), kw, env, stbl, tpset)));
      return ("Any /* " + hn + "<" + inner + "> */");
    } else {
      return ("Any /* " + hn + " */");
    }
  } else {
    const cname = xarSwLookupPascal(al_str(head(ty)), env, stbl, kw);
    const ts = xarSwRenderTypeList(args, kw, env, stbl, effTp, null);
    if ((ts === null)) {
      return cname;
    } else {
      return (cname + "<" + stringJoin(ts, ", ") + ">");
    }
  }
}

/** Translate any Alien gradual type expression into Swift type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections. */
export function xarSwRenderTypeTp(ty0: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const ty = xarCanonOrNilTy(ty0);
  const effTp = xarEffTpset(tpset, stbl);
  if (al_truthy(xarT15RecordP(ty))) {
    return xarT15RenderRecord(ty, "swift", kw, env, stbl, effTp);
  } else if (al_truthy(xarT18bDynTypeP(ty))) {
    return xarT18bRenderDynType(ty, "swift", kw, env, stbl, effTp);
  } else if (al_truthy(xarT15ProjectionTrait(ty, stbl))) {
    return xarT15SwRenderProjection(ty, kw, env, stbl, effTp);
  } else if (al_truthy(xarT12SymLitP(ty))) {
    return ("String" + xarSkSymCmt([xarT12SymLitName(ty)]));
  } else if (al_truthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env)))) {
    return (xarSwRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset) + " /* " + xarSkSanitizeBlkCmt(xarT12RefineNote(ty)) + " */");
  } else if (symbolp(ty)) {
    return xarSwRenderAtomType(ty, kw, env, stbl, effTp);
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    return xarSwRenderCompoundType(ty, kw, env, stbl, tpset, effTp);
  } else {
    return "Any?";
  }
}

/** Translate an Alien type expression into Swift without active generic type parameters. */
export function xarSwRenderType(ty: unknown, kw: unknown, env: unknown, stbl: unknown): string {
  return xarSwRenderTypeTp(ty, kw, env, stbl, null);
}

/** Render a Swift integer literal, preserving large values with a comment when outside 64-bit signed range. */
export function xarSwIntLit(q: unknown): string {
  if (((q > 9223372036854775807n) || (q < -9223372036854775808n))) {
    return ("\"" + al_str(q) + "\" /* BigInt */");
  } else {
    return al_str(q);
  }
}

/** Render a Swift floating-point literal, mapping NaN and +/-Inf to standard Swift `Double` properties. */
export function xarSwF64Lit(x: unknown): string {
  const t0 = al_str(x);
  if ((!(x === x))) {
    return "Double.nan";
  } else if (al_equal(t0, "inf")) {
    return "Double.infinity";
  } else if (al_equal(t0, "-inf")) {
    return "-Double.infinity";
  } else {
    return t0;
  }
}

/** Fold reversed element expressions into nested Swift 2-tuples for dotted quoted lists. */
// local
function xarSwFoldCons(ritems: unknown, tailStr: unknown): string {
  if ((ritems === null)) {
    return tailStr;
  } else {
    return xarSwFoldCons(tail(ritems), ("(" + head(ritems) + ", " + tailStr + ")"));
  }
}

/** Render a quoted list as a Swift array literal `[...]`, falling back to nested tuples on dotted tails. */
// local
function xarSwRenderQuoteList(xs: unknown, acc: unknown): string {
  if ((xs === null)) {
    return xarFmtDelim("[", "]", reverse(acc), "    ", null, 96n);
  } else if ((pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit")))))) {
    return xarSwRenderQuoteList(tail(xs), cons(xarSwRenderQuote(head(xs)), acc));
  } else {
    return xarSwFoldCons(acc, xarSwRenderQuote(xs));
  }
}

/** Render a scalar quoted Alien datum into Swift syntax. */
// local
function xarSwRenderQuoteAtom(q: unknown): string {
  if ((q === null)) {
    return "nil";
  } else if (al_eq(q, true)) {
    return "true";
  } else if (numberp(q)) {
    return xarSwIntLit(q);
  } else if (f64p(q)) {
    return xarSwF64Lit(q);
  } else if (stringp(q)) {
    return xarSwEscapeStr(q);
  } else if (symbolp(q)) {
    return xarSwEscapeStr(al_str(q));
  } else {
    return xarSwEscapeStr(formatSexp(q));
  }
}

/** Render quoted Alien data into idiomatic Swift literals iteratively without stack overflow or O(D^3) blowup. */
export function xarSwRenderQuote(q: unknown): string {
  const cfg = ["[", "]", "[", "]", "[]", sym("cons"), "(", ", ", ")"];
  return xarRenderQuoteIter(
    q,
    xarSwRenderQuoteAtom,
    ((items, _isVec) => {
      return xarFmtDelim("[", "]", items, "    ", null, 96n);
    }),
    cfg
  );
}

/** Parenthesize a Swift subexpression when spaces or a leading unary minus could change operator precedence. */
export function xarSwWrapRecv(s: string): string {
  const n = al_len(s);
  if ((n === 0n)) {
    return "nil";
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 === 45n) ||
      (al_truthy(xarStrContainsP(s, " ")) &&
        (!(al_truthy(xarBalancedWrapP(s, 40n, 41n)))) &&
        (!(al_truthy(xarBalancedWrapP(s, 91n, 93n))))))) {
      return ("(" + s + ")");
    } else {
      return s;
    }
  }
}

/** Render a list of expressions into Swift expression strings. */
export function xarSwRenderExprList(xs: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarSwRenderExprList(tail(xs), env, stbl, cons(xarSwRenderExpr(head(xs), env, stbl), acc));
  } else {
    return reverse(cons(xarSwRenderExpr(xs, env, stbl), acc));
  }
}

/** Render each operand of a Swift boolean condition chain. */
// local
function xarSwRenderCondList(xs: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xarSwRenderCondList(tail(xs), env, stbl, cons(xarSwRenderCond(head(xs), env, stbl), acc));
  }
}

/** Check whether an expression statically produces a Swift `Bool` (so conditions avoid bogus `!= nil`). */
export function xarSwBoolExprP(expr: unknown, env: unknown, stbl: unknown): boolean {
  if (al_truthy(xarStaticBoolP(expr, env))) {
    return true;
  } else if (symbolp(expr)) {
    return (
      (!(stbl === null))
        ? (() => {
          const bm = (stbl.get("__sw_lbools") ?? null);
          return (al_bool((!(bm === null))) && al_bool(bm.has(xarSwEnvLookup(al_str(expr), env, stbl))));
        })()
        : null
    );
  } else if ((pairp(expr) && symbolp(head(expr)))) {
    const hn = al_str(head(expr));
    const args = tail(expr);
    if ((al_equal(hn, "__xar_t15_call") && pairp(args))) {
      const rt = nth(5n, head(args));
      return (symbolp(rt) ? xarStrEq2(stringDowncase(al_str(rt)), "bool", "boolean") : null);
    } else if ((al_truthy(xarStrEq2(hn, "has", "map-has")) && (xarProperListLen(args) === 2n))) {
      return true;
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
      return (pairp(args) ? xarSwBoolExprP(xarListLast(args), env, stbl) : null);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      return xarSwBoolExprP(xarListLast(tail(args)), env, stbl);
    } else if ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      pairp(tail(tail(args))))) {
      return xarSwBoolExprP(xarListLast(tail(tail(args))), env, stbl);
    } else if ((al_equal(hn, "if") && (xarProperListLen(args) >= 3n))) {
      return (
        al_truthy(xarSwBoolExprP(head(tail(args)), env, stbl))
          ? xarSwBoolExprP(head(tail(tail(args))), env, stbl)
          : null
      );
    } else if (((xarProperListLen(args) === 1n) &&
      (!(xarSwPrescanLookup("__sw_preds", hn, env, stbl) === null)))) {
      return true;
    } else if ((!(xarSwPrescanLookup("__sw_bfns", hn, env, stbl) === null))) {
      return true;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Render an expression in Swift boolean context using native `!`, `&&`, `||`, and `!= nil` only for non-booleans. */
export function xarSwRenderCond(expr: unknown, env: unknown, stbl: unknown): string {
  const hn = ((pairp(expr) && symbolp(head(expr))) ? al_str(head(expr)) : "");
  const local = al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)));
  const args = (pairp(expr) ? tail(expr) : null);
  const n = xarProperListLen(args);
  if (al_truthy(xarT18PredicateP(expr))) {
    return xarT18Expr(expr, env, stbl, "swift");
  } else if (((!al_truthy(local)) && al_equal(hn, "not") && (n === 1n))) {
    const inner = head(args);
    if ((pairp(inner) &&
      symbolp(head(inner)) &&
      al_equal(al_str(head(inner)), "null") &&
      (xarProperListLen(tail(inner)) === 1n) &&
      ((xarEnvRmap(env).get("null") ?? null) === null))) {
      return (xarSwWrapRecv(xarSwRenderExpr(head(tail(inner)), env, stbl)) + " != nil");
    } else {
      return ("!" + xarSwWrapRecv(xarSwRenderCond(inner, env, stbl)));
    }
  } else if (((!al_truthy(local)) && al_truthy(xarStrEq2(hn, "and", "or")) && (n >= 2n))) {
    return xarFmtBinChain(
      xarSwRenderCondList(xarFlattenAndorArgs(hn, args, env), env, stbl, null),
      (al_equal(hn, "and") ? "&&" : "||"),
      "    ",
      96n
    );
  } else {
    const s = xarSwRenderExpr(expr, env, stbl);
    if (al_truthy(xarSwBoolExprP(expr, env, stbl))) {
      return s;
    } else {
      return (xarSwWrapRecv(s) + " != nil");
    }
  }
}

/** Map Alien arithmetic, bitwise, and comparison primitives to Swift infix operators. */
// local
function xarSwInfixOp(hn: string): unknown {
  if ((al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+"))) {
    return "+";
  } else if ((al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-"))) {
    return "-";
  } else if ((al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*"))) {
    return "*";
  } else if ((al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/"))) {
    return "/";
  } else if ((al_equal(hn, "mod") || al_equal(hn, "fxmod"))) {
    return "%";
  } else if (al_equal(hn, "fxand")) {
    return "&";
  } else if (al_equal(hn, "fxor")) {
    return "|";
  } else if (al_equal(hn, "fxxor")) {
    return "^";
  } else if (al_equal(hn, "fxshl")) {
    return "<<";
  } else if (al_equal(hn, "fxshr")) {
    return ">>";
  } else if ((al_equal(hn, "<") || al_equal(hn, "fx<") || al_equal(hn, "f64<"))) {
    return "<";
  } else if ((al_equal(hn, "<=") || al_equal(hn, "fx<=") || al_equal(hn, "f64<="))) {
    return "<=";
  } else if ((al_equal(hn, ">") || al_equal(hn, "fx>") || al_equal(hn, "f64>"))) {
    return ">";
  } else if ((al_equal(hn, ">=") || al_equal(hn, "fx>=") || al_equal(hn, "f64>="))) {
    return ">=";
  } else if ((al_equal(hn, "=") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "f64=") ||
    al_equal(hn, "eq") ||
    al_equal(hn, "equal"))) {
    return "==";
  } else {
    return null;
  }
}

/** Check whether a Swift infix operator is a comparison requiring chained `&&` for 3+ operands. */
// local
function xarSwCmpOpP(op: string): boolean {
  return (
    al_equal(op, "<") ||
    (al_equal(op, "<=") || (al_equal(op, ">") || (al_equal(op, ">=") || al_equal(op, "=="))))
  );
}

/** Expand variadic comparisons into pairwise Swift `&&` conjunctions. */
// local
function xarSwRenderCmpChain(op: string, vals: unknown, acc: unknown): string {
  if (((vals === null) || (tail(vals) === null))) {
    return stringJoin(reverse(acc), " && ");
  } else {
    return xarSwRenderCmpChain(op, tail(vals), cons((head(vals) + " " + op + " " + head(tail(vals))), acc));
  }
}

/** Render an infix operand in Swift, parenthesizing nested binary or ternary subexpressions for safe precedence. */
// local
function xarSwRenderInfixArg(arg: unknown, env: unknown, stbl: unknown): string {
  const s = xarSwRenderExpr(arg, env, stbl);
  if ((pairp(arg) &&
    symbolp(head(arg)) &&
    al_truthy((() => {
      const h = al_str(head(arg));
      return (
        (!(xarSwInfixOp(h) === null))
          ? true
          : al_or(xarStrEq2(h, "and", "or"), () => (al_equal(h, "if") || al_equal(h, "null")))
      );
    })()))) {
    return ("(" + s + ")");
  } else {
    return s;
  }
}

/** Render a list of infix operands in Swift with precedence-safe parenthesization. */
// local
function xarSwRenderInfixArgs(xs: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xarSwRenderInfixArgs(tail(xs), env, stbl, cons(xarSwRenderInfixArg(head(xs), env, stbl), acc));
  }
}

/** Render an Alien infix call in Swift, handling 0-ary identities, unary negation, and comparison chains. */
// local
function xarSwRenderInfix(hn: string, args: unknown, env: unknown, stbl: unknown): string {
  const op = xarSwInfixOp(hn);
  const n = xarProperListLen(args);
  if ((n === 0n)) {
    if ((al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+"))) {
      return "0";
    } else if ((al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*"))) {
      return "1";
    } else {
      return (xarSwSanitizeIdent(hn, xarEnvKw(env)) + "()");
    }
  } else if ((n === 1n)) {
    const a0 = xarSwRenderExpr(head(args), env, stbl);
    if ((al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-"))) {
      return ("-" + xarSwWrapRecv(a0));
    } else if ((al_equal(hn, "+") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "f64+") ||
      al_equal(hn, "*") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "f64*"))) {
      return a0;
    } else {
      return (xarSwSanitizeIdent(hn, xarEnvKw(env)) + "(" + a0 + ")");
    }
  } else if ((al_truthy(xarSwCmpOpP(op)) && (n >= 3n))) {
    return xarSwRenderCmpChain(op, xarSwRenderInfixArgs(args, env, stbl, null), null);
  } else {
    const vals = xarSwRenderInfixArgs(args, env, stbl, null);
    return stringJoin(vals, (" " + op + " "));
  }
}

/** Pair alternating key/value expressions into Swift `k: v` dictionary literal entries, boxing `nil` for `[AnyHashable: Any]`. */
// local
function xarSwMapPairs(vals: unknown, acc: unknown): unknown {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const k = head(vals);
    const v0 = al_list_head_or(tail(vals), "nil");
    const v = (al_equal(v0, "nil") ? "Optional<Any>.none as Any" : v0);
    const rem = (pairp(tail(vals)) ? tail(tail(vals)) : null);
    return xarSwMapPairs(rem, cons((k + ": " + v), acc));
  }
}

/** Render `(map k1 v1 ...)` as a Swift dictionary literal `[:]` or `[k1: v1, ...]`. */
// local
function xarSwRenderMapExpr(args: unknown, env: unknown, stbl: unknown): string {
  if ((args === null)) {
    return "[:]";
  } else {
    return xarFmtDelim(
      "[",
      "]",
      xarSwMapPairs(xarSwRenderExprList(args, env, stbl, null), null),
      "    ",
      null,
      96n
    );
  }
}

/** Format labeled Swift memberwise struct initializer arguments (`field: value`). */
// local
function xarSwLabeledArgs(fnames: unknown, vals: unknown, acc: unknown): string {
  if (((fnames === null) || (vals === null))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarSwLabeledArgs(tail(fnames), tail(vals), cons((head(fnames) + ": " + head(vals)), acc));
  }
}

/** Build a Swift struct constructor call replacing a single field for `S-with-field` pure updates. */
// local
function xarSwUpdaterArgs(fnames: unknown, recv: string, target: string, newVal: string, acc: unknown): string {
  if ((fnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const fn = head(fnames);
    const v = (al_equal(fn, target) ? newVal : (recv + "." + fn));
    return xarSwUpdaterArgs(tail(fnames), recv, target, newVal, cons((fn + ": " + v), acc));
  }
}

/** Look up a prescanned Swift helper table entry using both module-resolved and bare lowercase keys. */
export function xarSwPrescanLookup(tbl: string, hn: string, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    const m = (stbl.get(tbl) ?? null);
    if ((m === null)) {
      return null;
    } else {
      const [tmod, mem] = xarResolveModSym(hn, null, env, stbl);
      const k1 = ((tmod === null) ? stringDowncase(hn) : (tmod + "/" + stringDowncase(mem)));
      const h1 = (m.get(k1) ?? null);
      if ((!(h1 === null))) {
        return h1;
      } else {
        const cm = xarEnvCurmod(env);
        const h2 = ((cm === null) ? null : (m.get((cm + "/" + stringDowncase(hn))) ?? null));
        if ((!(h2 === null))) {
          return h2;
        } else {
          return (m.get(stringDowncase(hn)) ?? null);
        }
      }
    }
  }
}

/** Qualify a prescanned Swift type name with its module enum prefix when referenced from outside that module. */
export function xarSwQualType(ownerMod: unknown, tname: string, env: unknown, kw: unknown): string {
  const cm = xarEnvCurmod(env);
  if (((ownerMod === null) || ((!(cm === null)) && al_equal(cm, ownerMod)))) {
    return tname;
  } else {
    return (xarSwModNs(ownerMod, kw) + "." + tname);
  }
}

/** Try rendering a prescanned struct constructor, field accessor, updater, predicate, or ADT constructor in Swift. */
// local
function xarSwTryStructOrAdtCall(hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown): unknown {
  const kw = xarEnvKw(env);
  const ctor = xarSwPrescanLookup("__sw_ctors", hn, env, stbl);
  const acc = (((ctor === null) && (n === 1n)) ? xarSwPrescanLookup("__sw_accs", hn, env, stbl) : null);
  const upd = (
    ((ctor === null) && (acc === null) && (n === 2n))
      ? xarSwPrescanLookup("__sw_upds", hn, env, stbl)
      : null
  );
  const pred = (
    ((ctor === null) && (acc === null) && (upd === null) && (n === 1n))
      ? xarSwPrescanLookup("__sw_preds", hn, env, stbl)
      : null
  );
  const vinfo = (
    ((ctor === null) && (acc === null) && (upd === null) && (pred === null))
      ? xarSwPrescanLookup("__sw_adts", hn, env, stbl)
      : null
  );
  if ((!(ctor === null))) {
    const sname = xarSwQualType(al_at(ctor, 0n), al_at(ctor, 1n), env, kw);
    const fnames = al_at(ctor, 2n);
    const vals = xarSwRenderExprList(args, env, stbl, null);
    if ((xarProperListLen(vals) === xarProperListLen(fnames))) {
      return (sname + "(" + xarSwLabeledArgs(fnames, vals, null) + ")");
    } else {
      return (sname + "(" + stringJoin(vals, ", ") + ")");
    }
  } else if ((!(acc === null))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + "." + acc);
  } else if ((!(upd === null))) {
    const sname = xarSwQualType(al_at(upd, 0n), al_at(upd, 1n), env, kw);
    const fnames = al_at(upd, 2n);
    const target = al_at(upd, 3n);
    const recv = xarSwRenderExpr(head(args), env, stbl);
    const nval = xarSwRenderExpr(head(tail(args)), env, stbl);
    if ((symbolp(head(args)) && (xarProperListLen(fnames) <= 4n))) {
      return (sname + "(" + xarSwUpdaterArgs(fnames, xarSwWrapRecv(recv), target, nval, null) + ")");
    } else {
      return (xarSwEnvLookup(hn, env, stbl) + "(" + recv + ", " + nval + ")");
    }
  } else if ((!(pred === null))) {
    return ("(" + xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + " is " + xarSwQualType(al_at(pred, 0n), al_at(pred, 1n), env, kw) + ")");
  } else if ((!(vinfo === null))) {
    const owner = xarSwQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw);
    const cname = al_at(vinfo, 2n);
    const vals = xarSwRenderExprList(args, env, stbl, null);
    if ((vals === null)) {
      return (owner + "." + cname);
    } else {
      return (owner + "." + cname + "(" + stringJoin(vals, ", ") + ")");
    }
  } else {
    return null;
  }
}

/** Render a quasiquoted list into a Swift array literal or tuple chain while threading quasiquote depth. */
// local
function xarSwRenderQqList(xs: unknown, env: unknown, stbl: unknown, depth: bigint, acc: unknown): string {
  if ((xs === null)) {
    return xarFmtDelim("[", "]", reverse(acc), "    ", null, 96n);
  } else if (pairp(xs)) {
    return xarSwRenderQqList(tail(xs), env, stbl, depth, cons(xarSwRenderQq(head(xs), env, stbl, depth), acc));
  } else {
    return xarSwFoldCons(acc, xarSwRenderQq(xs, env, stbl, depth));
  }
}

/** Render a quasiquoted template into Swift data expressions, evaluating `,x` / `,@x` only at depth 1. */
export function xarSwRenderQq(q: unknown, env: unknown, stbl: unknown, depth: bigint): string {
  if ((q === null)) {
    return "nil";
  } else if (al_eq(q, true)) {
    return "true";
  } else if (numberp(q)) {
    return xarSwIntLit(q);
  } else if (f64p(q)) {
    return xarSwF64Lit(q);
  } else if (stringp(q)) {
    return xarSwEscapeStr(q);
  } else if (symbolp(q)) {
    return xarSwEscapeStr(al_str(q));
  } else if (vecp(q)) {
    return xarSwRenderQqList(xarVecToList(q), env, stbl, depth, null);
  } else if (pairp(q)) {
    if ((symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q)))) {
      if ((depth === 1n)) {
        return xarSwRenderExpr(head(tail(q)), env, stbl);
      } else {
        return ("[\"unquote\", " + xarSwRenderQq(head(tail(q)), env, stbl, al_wrap((depth - 1n))) + "]");
      }
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q)))) {
      if ((depth === 1n)) {
        return ("alUnquoteSplice(" + xarSwRenderExpr(head(tail(q)), env, stbl) + ")");
      } else {
        return ("[\"unquote-splicing\", " + xarSwRenderQq(head(tail(q)), env, stbl, al_wrap((depth - 1n))) + "]");
      }
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q)))) {
      return ("[\"quasiquote\", " + xarSwRenderQq(head(tail(q)), env, stbl, al_wrap((depth + 1n))) + "]");
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit")))) {
      return xarSwRenderQqList(tail(q), env, stbl, depth, null);
    } else {
      return xarSwRenderQqList(q, env, stbl, depth, null);
    }
  } else {
    return xarSwEscapeStr(formatSexp(q));
  }
}

/** Wrap a statement-oriented Alien form in a parenthesized Swift immediately invoked closure `({ ... }())`. */
export function xarSwRenderIife(expr: unknown, env: unknown, stbl: unknown): string {
  const bstr = xarSwRenderStmts([expr], "ret", 1n, env, stbl, null);
  return ("({\n" + bstr + "}())");
}

/** Render a Swift closure expression `{ (params) -> Ret in ... }`, keeping simple 1-expression lambdas inline. */
// local
function xarSwRenderLambdaExpr(params: unknown, rest: unknown, env: unknown, stbl: unknown): string {
  const [hasRet, rawRet, body] = xarSplitDefunBody(rest);
  const [pnames, ptypes, _hr, _preqs, _uniqs, env2] = xarSwBindParams(params, null, env, stbl);
  const [retTyExpr, _hrp, _rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stbl, xarEffTpset(null, stbl), xarEnvToModCtx(env))
    : [null, null, null]
);
  const kw = xarEnvKw(env);
  const pstr = xarSwFmtClosureParams(pnames, ptypes, null);
  const retS = (al_truthy(hasRet) ? (" -> " + xarSwRenderType(retTyExpr, kw, env2, stbl)) : "");
  const hdr = (((pnames === null) && (al_len(retS) === 0n)) ? "" : ("(" + pstr + ")" + retS + " in"));
  const b1 = ((body === null) ? [null] : body);
  if (((tail(b1) === null) && (!al_truthy(xarGoCompoundFormP(head(b1)))))) {
    const es = xarSwRenderExpr(head(b1), env2, stbl);
    if (((stringFind(es, "\n", 0n) < 0n) && (al_wrap((al_len(hdr) + al_len(es))) <= 84n))) {
      if ((al_len(hdr) === 0n)) {
        return ("{ " + es + " }");
      } else {
        return ("{ " + hdr + " " + es + " }");
      }
    } else {
      return ("{" + ((al_len(hdr) === 0n) ? "" : (" " + hdr)) + "\n" + "    return " + xarIndentCont(es, "    ") + "\n}");
    }
  } else {
    return ("{" + ((al_len(hdr) === 0n) ? "" : (" " + hdr)) + "\n" + xarSwRenderStmts(b1, "ret", 1n, env2, stbl, null) + "}");
  }
}

/** Format closure parameter signatures for Swift (`x: Int64, y: String` or bare `x, y` when all untyped). */
// local
function xarSwFmtClosureParams(pnames: unknown, ptypes: unknown, acc: unknown): string {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const entry = ((al_equal(ty, "Any") || al_equal(ty, "Any?")) ? nm : (nm + ": " + ty));
    return xarSwFmtClosureParams(tail(pnames), tail(ptypes), cons(entry, acc));
  }
}

/** Render a Swift array index expression as `Int` (bare integer literal or `Int(expr)`). */
// local
function xarSwRenderIdxExpr(e: unknown, env: unknown, stbl: unknown): string {
  if (numberp(e)) {
    return al_str(e);
  } else {
    return ("Int(" + xarSwRenderExpr(e, env, stbl) + ")");
  }
}

/** Render a typed-vector or generic `vec-make` call as an idiomatic Swift repeating array initializer. */
// local
function xarSwRenderVecMake(hn: string, cnt: unknown, fill: unknown, env: unknown, stbl: unknown): string {
  const nstr = xarSwRenderIdxExpr(cnt, env, stbl);
  const fstr = xarSwRenderExpr(fill, env, stbl);
  if (al_equal(hn, "i64-vec-make")) {
    return ("[Int64](repeating: " + fstr + ", count: " + nstr + ")");
  } else if (al_equal(hn, "f64-vec-make")) {
    return ("[Double](repeating: " + fstr + ", count: " + nstr + ")");
  } else if (al_equal(hn, "i32-vec-make")) {
    return ("[Int32](repeating: " + (numberp(fill) ? fstr : ("Int32(" + fstr + ")")) + ", count: " + nstr + ")");
  } else if (al_equal(hn, "f32-vec-make")) {
    return ("[Float](repeating: " + (f64p(fill) ? fstr : ("Float(" + fstr + ")")) + ", count: " + nstr + ")");
  } else if (al_equal(hn, "u8-vec-make")) {
    return ("[UInt8](repeating: " + (numberp(fill) ? fstr : ("UInt8(" + fstr + ")")) + ", count: " + nstr + ")");
  } else {
    return ("Array(repeating: " + fstr + ", count: " + nstr + ")");
  }
}

/** Render Swift collection, string, and conversion builtin expressions, returning nil if unhandled. */
// local
function xarSwRenderStdBuiltin(hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarStrEq2(hn, "and", "or"))) {
    const fargs = xarFlattenAndorArgs(hn, args, env);
    if ((!pairp(fargs))) {
      if (al_equal(hn, "and")) {
        return "true";
      } else {
        return "false";
      }
    } else if ((!pairp(tail(fargs)))) {
      return xarSwRenderExpr(head(fargs), env, stbl);
    } else {
      return xarFmtBinChain(
        xarSwRenderCondList(fargs, env, stbl, null),
        (al_equal(hn, "and") ? "&&" : "||"),
        "    ",
        96n
      );
    }
  } else if ((al_equal(hn, "not") && (n === 1n))) {
    return xarSwRenderCond(cons(sym("not"), args), env, stbl);
  } else if ((al_equal(hn, "null") && (n === 1n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + " == nil");
  } else if ((al_equal(hn, "string-append") || al_equal(hn, "cat") || al_equal(hn, "str-cat"))) {
    if ((!pairp(args))) {
      return "\"\"";
    } else if ((!pairp(tail(args)))) {
      return xarSwRenderExpr(head(args), env, stbl);
    } else {
      return stringJoin(xarSwRenderInfixArgs(args, env, stbl, null), " + ");
    }
  } else if (((al_equal(hn, "str") || al_equal(hn, "int->str") || al_equal(hn, "number-to-string")) &&
    (n === 1n))) {
    return ("String(" + xarSwRenderExpr(head(args), env, stbl) + ")");
  } else if ((al_equal(hn, "string-to-number") && (n === 1n))) {
    return ("(Int64(" + xarSwRenderExpr(head(args), env, stbl) + ") ?? 0)");
  } else if ((al_equal(hn, "int") && (n === 1n))) {
    return ("Int64(" + xarSwRenderExpr(head(args), env, stbl) + ")");
  } else if ((al_equal(hn, "f64") && (n === 1n))) {
    return ("Double(" + xarSwRenderExpr(head(args), env, stbl) + ")");
  } else if ((al_equal(hn, "f64-floor") && (n === 1n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".rounded(.down)");
  } else if ((al_equal(hn, "f64-ceil") && (n === 1n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".rounded(.up)");
  } else if ((al_equal(hn, "f64-trunc") && (n === 1n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".rounded(.towardZero)");
  } else if ((al_equal(hn, "cons") && (n === 2n))) {
    const [cnt, hs, tail_2] = xarPeelConsChain(cons(sym("cons"), args), env, null, 0n);
    if ((cnt >= 16n)) {
      return xarWrapConsChain(
        "(",
        ", ",
        ")",
        xarSwRenderExprList(hs, env, stbl, null),
        xarSwRenderExpr(tail_2, env, stbl)
      );
    } else {
      return ("(" + xarSwRenderExpr(head(args), env, stbl) + ", " + xarSwRenderExpr(head(tail(args)), env, stbl) + ")");
    }
  } else if ((al_equal(hn, "car") && (n === 1n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".0");
  } else if ((al_equal(hn, "cdr") && (n === 1n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".1");
  } else if ((al_equal(hn, "list") && (n === 0n))) {
    return "[]";
  } else if (al_equal(hn, "__xa_vec_lit")) {
    const [cnt, inner] = xarPeelSingletonVec(cons(sym("__xa_vec_lit"), args), 0n);
    if ((cnt >= 2n)) {
      return xarRepeatWrap("[", "]", cnt, xarSwRenderExpr(inner, env, stbl));
    } else {
      return xarFmtDelim("[", "]", xarSwRenderExprList(args, env, stbl, null), "    ", null, 96n);
    }
  } else if ((al_equal(hn, "list") || al_equal(hn, "vec"))) {
    return xarFmtDelim("[", "]", xarSwRenderExprList(args, env, stbl, null), "    ", null, 96n);
  } else if ((al_equal(hn, "make-map") && (n === 0n))) {
    return "[:]";
  } else if (al_equal(hn, "map")) {
    return xarSwRenderMapExpr(args, env, stbl);
  } else if (((al_equal(hn, "vec-make") ||
      al_equal(hn, "i64-vec-make") ||
      al_equal(hn, "f64-vec-make") ||
      al_equal(hn, "i32-vec-make") ||
      al_equal(hn, "f32-vec-make") ||
      al_equal(hn, "u8-vec-make")) &&
    (n === 2n))) {
    return xarSwRenderVecMake(hn, head(args), head(tail(args)), env, stbl);
  } else if (((al_equal(hn, "vec-ref") ||
      al_equal(hn, "at") ||
      al_equal(hn, "i64-vec-ref") ||
      al_equal(hn, "f64-vec-ref") ||
      al_equal(hn, "i32-vec-ref") ||
      al_equal(hn, "f32-vec-ref") ||
      al_equal(hn, "u8-vec-ref")) &&
    (n === 2n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + "[" + xarSwRenderIdxExpr(head(tail(args)), env, stbl) + "]");
  } else if (((al_equal(hn, "map-get") || al_equal(hn, "get")) && (n === 2n))) {
    return al_or(
      xarT15SwRecordGet(head(args), head(tail(args)), env, stbl),
      () => (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + "[" + xarSwRenderExpr(head(tail(args)), env, stbl) + "]")
    );
  } else if (((al_equal(hn, "map-get-or") || al_equal(hn, "get-or")) && (n === 3n))) {
    return al_or(
      xarT15SwRecordGetOr(head(args), head(tail(args)), head(tail(tail(args))), env, stbl),
      () => (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + "[" + xarSwRenderExpr(head(tail(args)), env, stbl) + ", default: " + xarSwRenderExpr(head(tail(tail(args))), env, stbl) + "]")
    );
  } else if ((al_truthy(xarStrEq2(hn, "has", "map-has")) && (n === 2n))) {
    return ("(" + xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".index(forKey: " + xarSwRenderExpr(head(tail(args)), env, stbl) + ") != nil)");
  } else if ((al_truthy(xarStrEq2(hn, "put", "map-put")) && (n === 3n))) {
    const v0 = xarSwRenderExpr(head(tail(tail(args))), env, stbl);
    const v = (al_equal(v0, "nil") ? "Optional<Any>.none as Any" : v0);
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".merging([" + xarSwRenderExpr(head(tail(args)), env, stbl) + ": " + v + "]) { _, new in new }");
  } else if ((al_truthy(xarStrEq2(hn, "del", "map-del")) && (n === 2n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".filter { $0.key != " + xarSwRenderExpr(head(tail(args)), env, stbl) + " }");
  } else if ((al_equal(hn, "map-fold") && (n === 3n))) {
    const [fnNm, e1] = xarSwEnvAlloc(sym("mf_fn"), env);
    const [initNm, e2] = xarSwEnvAlloc(sym("mf_init"), e1);
    const [mapNm, e3] = xarSwEnvAlloc(sym("mf_map"), e2);
    const [accNm, e4] = xarSwEnvAlloc(sym("mf_acc"), e3);
    const [kvNm, _e5] = xarSwEnvAlloc(sym("mf_kv"), e4);
    return ("({ let " + fnNm + " = " + xarSwRenderExpr(head(args), env, stbl) + "; let " + initNm + " = " + xarSwRenderExpr(head(tail(args)), env, stbl) + "; let " + mapNm + " = " + xarSwRenderExpr(head(tail(tail(args))), env, stbl) + "; return " + mapNm + ".reduce(" + initNm + ") { " + accNm + ", " + kvNm + " in " + fnNm + "(" + accNm + ", " + kvNm + ".key, " + kvNm + ".value) } }())");
  } else if (((al_equal(hn, "string-length") ||
      al_equal(hn, "vec-len") ||
      al_equal(hn, "map-len") ||
      al_equal(hn, "length") ||
      al_equal(hn, "i64-vec-len") ||
      al_equal(hn, "f64-vec-len") ||
      al_equal(hn, "i32-vec-len") ||
      al_equal(hn, "f32-vec-len") ||
      al_equal(hn, "u8-vec-len") ||
      al_equal(hn, "len")) &&
    (n === 1n))) {
    return ("Int64(" + xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + ".count)");
  } else if ((al_equal(hn, "print") && (n >= 1n))) {
    return ("print(" + stringJoin(xarSwRenderExprList(args, env, stbl, null), ", ") + ")");
  } else {
    return null;
  }
}

/** Dispatch symbol-headed call expressions to Swift special forms, builtins, struct/ADT ops, or user calls. */
// local
function xarSwRenderBuiltinExpr(expr: unknown, env: unknown, stbl: unknown): string {
  const hd = head(expr);
  const args = tail(expr);
  const hn = al_str(hd);
  const n = xarProperListLen(args);
  if (al_equal(hn, "__xar_t15_call")) {
    return xarT15SwRenderCall(args, env, stbl);
  } else if (al_equal(hn, "__xar_t15_generic")) {
    return xarT15SwRenderGenericCall(args, env, stbl);
  } else if (al_equal(hn, "__xar_t18b_dyn_pack")) {
    return xarT18bSwDynPack(args, env, stbl);
  } else if (al_equal(hn, "__xar_t18b_dyn_call")) {
    return xarT18bSwDynCall(args, env, stbl);
  } else if (al_equal(hn, "__xar_t21_vecop")) {
    return xarT21RenderSwift(args, env, stbl);
  } else if (((!al_truthy(xarGoSpecialHeadP(hn))) && (!((xarEnvRmap(env).get(hn) ?? null) === null)))) {
    return xarFmtDelim(
      (xarSwEnvLookup(hn, env, stbl) + "("),
      ")",
      xarSwRenderExprList(args, env, stbl, null),
      "    ",
      null,
      96n
    );
  } else if (al_equal(hn, "quote")) {
    if (pairp(args)) {
      return xarSwRenderQuote(head(args));
    } else {
      return "nil";
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (pairp(args)) {
      return xarSwRenderQq(head(args), env, stbl, 1n);
    } else {
      return "nil";
    }
  } else if ((al_equal(hn, "unquote") && (n === 1n))) {
    return xarSwRenderExpr(head(args), env, stbl);
  } else if ((al_equal(hn, "unquote-splicing") && (n === 1n))) {
    return ("alUnquoteSplice(" + xarSwRenderExpr(head(args), env, stbl) + ")");
  } else if (al_equal(hn, "catch-return")) {
    return ("alCatchReturn({\n" + xarSwRenderStmts(((args === null) ? [null] : args), "ret", 1n, env, stbl, null) + "})");
  } else if (al_equal(hn, "return-val")) {
    return ("alReturnVal(" + ((args === null) ? "nil" : xarSwRenderExpr(head(args), env, stbl)) + ")");
  } else if (al_equal(hn, "->>")) {
    return xarSwRenderExpr(xarDesugarThread(args, env), env, stbl);
  } else if (al_truthy(xarSwInfixOp(hn))) {
    return xarSwRenderInfix(hn, args, env, stbl);
  } else if ((al_equal(hn, "if") && (n >= 2n))) {
    const c = xarSwRenderCond(head(args), env, stbl);
    const th = xarSwRenderExpr(head(tail(args)), env, stbl);
    const el = ((n >= 3n) ? xarSwRenderExpr(head(tail(tail(args))), env, stbl) : "nil");
    if ((al_truthy(xarStrContainsP(c, "\n")) ||
      al_truthy(xarStrContainsP(th, "\n")) ||
      al_truthy(xarStrContainsP(el, "\n")))) {
      return xarSwRenderIife(expr, env, stbl);
    } else {
      return ("(" + c + " ? " + th + " : " + el + ")");
    }
  } else if ((al_equal(hn, "funcall") && (n >= 1n))) {
    return (xarSwWrapRecv(xarSwRenderExpr(head(args), env, stbl)) + "(" + stringJoin(xarSwRenderExprList(tail(args), env, stbl, null), ", ") + ")");
  } else if (al_equal(hn, "values")) {
    const vals = xarSwRenderExprList(args, env, stbl, null);
    if ((vals === null)) {
      return "()";
    } else if ((tail(vals) === null)) {
      return head(vals);
    } else {
      return ("(" + stringJoin(vals, ", ") + ")");
    }
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      return xarSwRenderLambdaExpr(head(args), tail(args), env, stbl);
    } else {
      return xarSwRenderLambdaExpr(null, null, env, stbl);
    }
  } else if (al_equal(hn, "error")) {
    const vals = xarSwRenderExprList(args, env, stbl, null);
    return ("fatalError(" + al_list_head_or(vals, "\"error\"") + ")");
  } else if ((al_equal(hn, "let") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "while"))) {
    return xarSwRenderIife(expr, env, stbl);
  } else {
    const std = xarSwRenderStdBuiltin(hn, args, n, env, stbl);
    if ((!(std === null))) {
      return std;
    } else if (al_truthy(xarT21aCallP(hn, env, stbl))) {
      return xarT21aSwCall(hn, args, env, stbl);
    } else {
      const sa = xarSwTryStructOrAdtCall(hn, args, n, env, stbl);
      if ((!(sa === null))) {
        return sa;
      } else {
        return xarFmtDelim(
          (xarSwEnvLookup(hn, env, stbl) + "("),
          ")",
          xarSwRenderExprList(args, env, stbl, null),
          "    ",
          null,
          96n
        );
      }
    }
  }
}

/** Render any Alien expression in value position to an idiomatic Swift expression string. */
export function xarSwRenderExpr(expr: unknown, env: unknown, stbl: unknown): string {
  if (al_truthy(xarT18MarkerP(expr))) {
    return xarT18Expr(expr, env, stbl, "swift");
  } else if ((expr === null)) {
    return "nil";
  } else if ((al_eq(expr, true) && ((xarEnvRmap(env).get("t") ?? null) === null))) {
    return "true";
  } else if (numberp(expr)) {
    return xarSwIntLit(expr);
  } else if (f64p(expr)) {
    return xarSwF64Lit(expr);
  } else if (stringp(expr)) {
    return xarSwEscapeStr(expr);
  } else if (symbolp(expr)) {
    const raw = al_str(expr);
    if (((xarEnvRmap(env).get(raw) ?? null) === null)) {
      const vinfo = xarSwPrescanLookup("__sw_adts", raw, env, stbl);
      if (((!(vinfo === null)) && al_truthy(al_at(vinfo, 3n)))) {
        return (xarSwQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, xarEnvKw(env)) + "." + al_at(vinfo, 2n));
      } else {
        return xarSwEnvLookup(raw, env, stbl);
      }
    } else {
      return xarSwEnvLookup(raw, env, stbl);
    }
  } else if (vecp(expr)) {
    const [cnt, inner] = xarPeelSingletonVec(expr, 0n);
    if ((cnt >= 2n)) {
      return xarRepeatWrap("[", "]", cnt, xarSwRenderExpr(inner, env, stbl));
    } else {
      return xarFmtDelim("[", "]", xarSwRenderExprList(xarVecToList(expr), env, stbl, null), "    ", null, 96n);
    }
  } else if (pairp(expr)) {
    if (symbolp(head(expr))) {
      return xarSwRenderBuiltinExpr(expr, env, stbl);
    } else {
      return xarFmtDelim(
        (xarSwWrapRecv(xarSwRenderExpr(head(expr), env, stbl)) + "("),
        ")",
        xarSwRenderExprList(tail(expr), env, stbl, null),
        "    ",
        null,
        96n
      );
    }
  } else {
    return "nil";
  }
}

