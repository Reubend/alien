// [Alien pure view (ts) | 69 fns, 0 structs | 0 effectful]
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

/** Return 4-space indentation for a Kotlin nesting level, fast-pathing depths 0..6. */
export function xarKtIndent(lvl: bigint): string {
  return xarIndent(lvl);
}

/** Format a byte as a Kotlin `\u00NN` escape for ASCII control bytes or invalid UTF-8 bytes. */
// local
function xarKtUByte(cc: bigint): string {
  return ("\\u00" + xarHexNibble(((cc >> 4n) & 15n)) + xarHexNibble((cc & 15n)));
}

/** Map ASCII control characters, quotes, backslashes, and `$` to canonical Kotlin string escapes. */
// local
function xarKtEscAscii(cc: bigint): string {
  switch (cc) {
    case 8n:
    {
      return "\\b";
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
    case 36n:
    {
      return "\\$";
    }
    case 92n:
    {
      return "\\\\";
    }
    default:
    {
      return xarKtUByte(cc);
    }
  }
}

/** Tail-recursively build a Kotlin double-quoted string literal escaping `$` interpolation triggers and raw bytes. */
// local
function xarKtEscapeStrLoop(s: string, i: bigint, n: bigint, seg: bigint, acc: unknown): string {
  if ((i >= n)) {
    return bytesConcat(cons("\"", reverse(cons("\"", xarCgeFlush(s, seg, i, acc)))));
  } else {
    const cc = al_at(s, i);
    if ((cc < 128n)) {
      if (((cc === 34n) || (cc === 36n) || (cc === 92n) || (cc < 32n) || (cc === 127n))) {
        return xarKtEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarKtEscAscii(cc), xarCgeFlush(s, seg, i, acc)));
      } else {
        return xarKtEscapeStrLoop(s, al_wrap((i + 1n)), n, seg, acc);
      }
    } else {
      const k = xarUtf8SeqLen(s, i, n);
      if ((k > 0n)) {
        return xarKtEscapeStrLoop(s, al_wrap((i + k)), n, seg, acc);
      } else {
        return xarKtEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarKtUByte(cc), xarCgeFlush(s, seg, i, acc)));
      }
    }
  }
}

/** Wrap a byte string in a Kotlin double-quoted string literal safe against `$` interpolation and raw bytes. */
export function xarKtEscapeStr(s: string): string {
  return xarKtEscapeStrLoop(s, 0n, al_len(s), 0n, null);
}

/** Return the set of Kotlin hard reserved keywords escaped with backticks when used as identifiers. */
export function xarKtKwMap(): ReadonlyMap<unknown, unknown> {
  return xarListToSet(
    [
      "as",
      "break",
      "class",
      "continue",
      "do",
      "else",
      "false",
      "for",
      "fun",
      "if",
      "in",
      "interface",
      "is",
      "null",
      "object",
      "package",
      "return",
      "super",
      "this",
      "throw",
      "true",
      "try",
      "typealias",
      "typeof",
      "val",
      "var",
      "when",
      "while"
    ]
  );
}

/** Ensure a Kotlin identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes hard keywords. */
// local
function xarKtFixHead(s: string, kw: unknown): string {
  const s1 = (((al_len(s) === 0n) || al_truthy(xarGoAllUnderP(s, 0n, al_len(s)))) ? "v_" : s);
  const c0 = al_at(s1, 0n);
  const s2 = (((c0 >= 48n) && (c0 <= 57n)) ? ("_" + s1) : s1);
  if (kw.has(s2)) {
    return ("`" + s2 + "`");
  } else {
    return s2;
  }
}

/** Sanitize dot-separated module segments into a Kotlin PascalCase `object` namespace identifier. */
// local
function xarKtModPascalSegs(segs: unknown, kw: unknown, acc: unknown): string {
  if ((segs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarKtModPascalSegs(tail(segs), kw, cons(xarKtPascalIdent(head(segs), kw), acc));
  }
}

/** Convert a dotted Alien module name into its Kotlin PascalCase `object` namespace name. */
export function xarKtModNs(mlow: string, kw: unknown): string {
  return xarKtModPascalSegs(xarSplitDotLoop(mlow, 0n, al_len(mlow), 0n, null), kw, null);
}

/** Compute the base lowerCamelCase Kotlin identifier for a raw symbol, preserving qualified `mod/member` paths. */
// local
function xarKtSanitizeIdentBase(raw: string, kw: unknown): string {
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
      return (xarKtModNs(stringDowncase(pfx), kw) + "." + xarKtSanitizeIdent(mem, kw));
    } else {
      return xarKtFixHead(xarGoSanLoop(raw, 0n, n, null, null), kw);
    }
  }
}

/** Look up the injective mangled Kotlin identifier via `scache`, `mg:` override, or base camelCase sanitization. */
export function xarKtSanitizeIdent(raw: string, kw: unknown): string {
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
        return xarKtSanitizeIdentBase(raw, kw);
      }
    }
  }
}

/** Convert a raw Alien name into a keyword-safe PascalCase Kotlin class, interface, or type-parameter name. */
export function xarKtPascalIdent(raw: string, kw: unknown): string {
  return xarKtFixHead(xarPascalLoop(raw, 0n, al_len(raw), true, null), kw);
}

/** Convert a raw Alien field name into a keyword-safe lowerCamelCase Kotlin property name. */
export function xarKtFieldIdent(raw: string, kw: unknown): string {
  return xarKtFixHead(xarGoSanLoop(stringDowncase(raw), 0n, al_len(raw), null, null), kw);
}

/** Strip surrounding backticks from a Kotlin identifier before appending a numeric disambiguation suffix. */
// local
function xarKtUnquoteIdent(s: string): string {
  const n = al_len(s);
  if (((n >= 2n) && (al_at(s, 0n) === 96n) && (al_at(s, al_wrap((n - 1n))) === 96n))) {
    return al_sub(s, 1n, al_wrap((n - 1n)));
  } else {
    return s;
  }
}

/** Precompute base Kotlin identifiers and a raw-to-base map in one pass for collision assignment. */
// local
function xarKtMangleBases(names: unknown, kw: unknown, bases: unknown, bmap: unknown): unknown {
  if ((names === null)) {
    return [bases, bmap];
  } else {
    const raw = head(names);
    const b = xarKtSanitizeIdentBase(raw, kw);
    return xarKtMangleBases(tail(names), kw, mapPut(bases, b, true), mapPut(bmap, raw, b));
  }
}

/** Assign unique Kotlin identifiers across all program symbols while populating the `scache` memo table. */
// local
function xarKtMangleAssign(names: unknown, kw: unknown, bases: unknown, bmap: unknown, taken: unknown, ov: unknown, scache: unknown): unknown {
  if ((names === null)) {
    return [taken, ov, scache];
  } else {
    const raw = head(names);
    const b = (bmap.get(raw) ?? null);
    const cacheable = al_bool((bytesFindByte(raw, 0n, 47n) < 0n));
    if ((al_equal(raw, "_") || (!taken.has(b)))) {
      return xarKtMangleAssign(tail(names), kw, bases, bmap, mapPut(taken, b, raw), ov, (al_truthy(cacheable) ? mapPut(scache, raw, b) : scache));
    } else {
      const stem = xarKtUnquoteIdent(b);
      const cand = xarMangleFresh(stem, 2n, taken, bases);
      return xarKtMangleAssign(tail(names), kw, bases, bmap, mapPut(taken, cand, raw), mapPut(ov, ("mg: " + raw), cand), (al_truthy(cacheable) ? mapPut(scache, raw, cand) : scache));
    }
  }
}

/** Build the per-program Kotlin keyword, `scache`, and injective mangling table. */
export function xarKtBuildMangle(forms: unknown, stbl: unknown): ReadonlyMap<unknown, unknown> {
  const kw00 = mapPut(xarKtKwMap(), "qm-on", true);
  const kw0 = xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, new Map())));
  const names = xarCollectSyms(forms, null, new Map(), null);
  const taken0 = mapPut(new Map(), "_", true);
  const [bases, bmap] = xarKtMangleBases(names, kw0, new Map(), new Map());
  const [taken, ov, scache] = xarKtMangleAssign(names, kw0, bases, bmap, taken0, new Map(), new Map());
  return mapPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw0, ov)), sym("scache"), scache);
}

/** Fetch the prebuilt Kotlin mangling/keyword table from `stbl`, falling back to the base keyword set. */
export function xarKtStblKw(stbl: unknown): ReadonlyMap<unknown, unknown> {
  const k = ((stbl === null) ? null : (stbl.get("__kw_kotlin") ?? null));
  if ((k === null)) {
    return xarKtKwMap();
  } else {
    return k;
  }
}

/** Create a fresh Kotlin lexical scope environment backed by the symbol table's mangling map. */
export function xarKtEnvEmpty(stbl: unknown): unknown {
  return [new Map(), new Map(), xarKtStblKw(stbl), null, new Map(), new Map()];
}

/** Allocate a collision-free Kotlin local variable name, appending numeric suffixes on shadowing collisions. */
export function xarKtEnvAlloc(rawSym: unknown, env: unknown): unknown {
  const raw = (symbolp(rawSym) ? al_str(rawSym) : "_v");
  const kw = xarEnvKw(env);
  const base = xarKtSanitizeIdent(raw, kw);
  const rmap = xarEnvRmap(env);
  const used = xarEnvUsed(env);
  const chosen = (used.has(base) ? xarEnvFreshLoop(xarKtUnquoteIdent(base), 2n, used, kw) : base);
  const nrmap = mapPut(rmap, raw, chosen);
  const nused = mapPut(used, chosen, true);
  return [chosen, [nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)]];
}

/** Allocate a fresh Kotlin local name while keeping `_` intact for destructuring discards. */
export function xarKtEnvAllocWild(rawSym: unknown, env: unknown): unknown {
  const raw = (symbolp(rawSym) ? al_str(rawSym) : "_");
  if (al_equal(raw, "_")) {
    return ["_", env];
  } else {
    return xarKtEnvAlloc(rawSym, env);
  }
}

/** Mark sanitized imported symbol names as used in the Kotlin scope environment. */
// local
function xarKtAddUsedIdents(ks: unknown, kw: unknown, used: unknown): unknown {
  if ((ks === null)) {
    return used;
  } else {
    return xarKtAddUsedIdents(tail(ks), kw, mapPut(used, xarKtSanitizeIdent(head(ks), kw), true));
  }
}

/** Update Kotlin scope aliases and unqualified imports from an `(import ...)` form. */
export function xarKtEnvApplyImport(env: unknown, f: unknown, stbl: unknown): unknown {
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
    const u1 = xarKtAddUsedIdents(mapKeys(uq1), kw, xarEnvUsed(env));
    return xarEnvWithMod(xarEnvWithUsed(env, u1), xarEnvCurmod(env), al1, uq1);
  }
}

/** Seed top-level or module-local function names into the Kotlin rename map. */
// local
function xarKtSeedDefNames(forms: unknown, rmap: unknown, kw: unknown): unknown {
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
      return xarKtSeedDefNames(tail(forms), mapPut(rmap, raw, xarKtSanitizeIdent(raw, kw)), kw);
    } else {
      return xarKtSeedDefNames(tail(forms), rmap, kw);
    }
  }
}

/** Seed a Kotlin scope environment with definition names in the current top-level or module scope. */
export function xarKtEnvSeedTopDefs(forms: unknown, env: unknown, stbl: unknown): unknown {
  const kw = xarEnvKw(env);
  const rm = xarKtSeedDefNames(forms, xarEnvRmap(env), kw);
  return [rm, xarEnvUsed(env), kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)];
}

/** Resolve a type or ADT name to its Kotlin PascalCase identifier, qualifying cross-module references with `ModNs.`. */
export function xarKtLookupPascal(raw: string, env: unknown, stbl: unknown, kw: unknown): string {
  const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
  if ((!(tmod === null))) {
    const qlow = (tmod + "/" + stringDowncase(mem));
    const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + qlow)) ?? null));
    const mbase = xarKtFixHead(((hit === null) ? xarPascalLoop(mem, 0n, al_len(mem), true, null) : hit), kw);
    const cm = xarEnvCurmod(env);
    if (((!(cm === null)) && al_equal(cm, tmod))) {
      return mbase;
    } else {
      return (xarKtModNs(tmod, kw) + "." + mbase);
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
      const mbase = xarKtFixHead(((hit === null) ? xarPascalLoop(mem_2, 0n, al_len(mem_2), true, null) : hit), kw);
      return (xarKtModNs(stringDowncase(pfx), kw) + "." + mbase);
    } else {
      const low = stringDowncase(raw);
      const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + low)) ?? null));
      const base = ((hit === null) ? xarPascalLoop(raw, 0n, al_len(raw), true, null) : hit);
      return xarKtFixHead(base, kw);
    }
  }
}

/** Resolve a value/function symbol reference in Kotlin, honoring locals, module qualifiers, and mangling. */
export function xarKtEnvLookup(raw: string, env: unknown, stbl: unknown): string {
  const hit = (xarEnvRmap(env).get(raw) ?? null);
  if (al_truthy(hit)) {
    return hit;
  } else {
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const [tmod, mem] = xarResolveModSym(raw, null, env, stbl);
    if ((!(tmod === null))) {
      if (((!(cm === null)) && al_equal(cm, tmod))) {
        return xarKtSanitizeIdent(mem, kw);
      } else {
        return (xarKtModNs(tmod, kw) + "." + xarKtSanitizeIdent(mem, kw));
      }
    } else {
      return xarKtSanitizeIdent(raw, kw);
    }
  }
}

/** Map a packed Alien primitive vector head name to its native Kotlin primitive array type. */
// local
function xarKtPrimVecType(hn: string): string {
  if (al_equal(hn, "f64-vec")) {
    return "DoubleArray";
  } else if (al_equal(hn, "i64-vec")) {
    return "LongArray";
  } else if (al_equal(hn, "f32-vec")) {
    return "FloatArray";
  } else if (al_equal(hn, "i32-vec")) {
    return "IntArray";
  } else if (al_equal(hn, "u8-vec")) {
    return "ByteArray";
  } else {
    return "List<Any?>";
  }
}

/** Translate a list of Alien type expressions into Kotlin type strings. */
export function xarKtRenderTypeList(tys: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(tys))) {
    return reverse(acc);
  } else {
    return xarKtRenderTypeList(tail(tys), kw, env, stbl, tpset, cons(xarKtRenderTypeTp(head(tys), kw, env, stbl, tpset), acc));
  }
}

/** Translate an atomic Alien type symbol into its idiomatic Kotlin type spelling. */
// local
function xarKtRenderAtomType(ty: unknown, kw: unknown, env: unknown, stbl: unknown, effTp: unknown): string {
  const [isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
  const rawSym = (al_truthy(isb) ? al_sub(al_str(ty), 1n, al_len(al_str(ty))) : al_str(ty));
  if (((!(effTp === null)) && effTp.has(nm))) {
    const hit = (effTp.get(nm) ?? null);
    if (stringp(hit)) {
      return hit;
    } else {
      return xarKtPascalIdent(nm, kw);
    }
  } else if ((al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int"))) {
    return "Long";
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return "Double";
  } else if (al_equal(nm, "f32")) {
    return "Float";
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return "Boolean";
  } else if ((al_equal(nm, "str") ||
    al_equal(nm, "string") ||
    al_equal(nm, "slice") ||
    al_equal(nm, "sym") ||
    al_equal(nm, "symbol"))) {
    return "String";
  } else if (al_equal(nm, "f64-vec")) {
    return "DoubleArray";
  } else if (al_equal(nm, "i64-vec")) {
    return "LongArray";
  } else if (al_equal(nm, "f32-vec")) {
    return "FloatArray";
  } else if (al_equal(nm, "i32-vec")) {
    return "IntArray";
  } else if (al_equal(nm, "u8-vec")) {
    return "ByteArray";
  } else if ((al_equal(nm, "any") ||
    al_equal(nm, "val") ||
    al_equal(nm, "t") ||
    al_equal(nm, "num") ||
    al_equal(nm, "number"))) {
    return "Any?";
  } else if ((al_equal(nm, "list") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "vector") ||
    al_equal(nm, "pvec") ||
    al_equal(nm, "tuple"))) {
    return "List<Any?>";
  } else if (al_equal(nm, "map")) {
    return "Map<Any?, Any?>";
  } else if (al_equal(nm, "pair")) {
    return "Pair<Any?, Any?>";
  } else if (al_equal(nm, "pid")) {
    return "Any? /* pid */";
  } else if (al_equal(nm, "future")) {
    return "Any? /* future */";
  } else {
    return xarKtLookupPascal(rawSym, env, stbl, kw);
  }
}

/** Render a Kotlin tuple/values type: `Pair<A, B>` for 2, `Triple<A, B, C>` for 3, and `List<Any?>` with comment for 4+. */
// local
function xarKtRenderTupleType(ts: unknown): string {
  const n = xarProperListLen(ts);
  if ((n === 0n)) {
    return "Unit";
  } else if ((n === 1n)) {
    return head(ts);
  } else if ((n === 2n)) {
    return ("Pair<" + head(ts) + ", " + head(tail(ts)) + ">");
  } else if ((n === 3n)) {
    return ("Triple<" + head(ts) + ", " + head(tail(ts)) + ", " + nth(2n, ts) + ">");
  } else {
    return ("List<Any?> /* (" + xarSkSanitizeBlkCmt(stringJoin(xarStripBlkCmtsList(ts, null), ", ")) + ") */");
  }
}

/** Translate a compound Alien type form (nullable, List, Map, Pair/Triple, function, union, generic) into Kotlin. */
// local
function xarKtRenderCompoundType(ty: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, effTp: unknown): string {
  const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
  const args = xarStripEffTypeArgs(tail(ty), hn, stbl, xarEnvToModCtx(env));
  if (al_equal(hn, "?")) {
    const inner = (pairp(args) ? xarKtRenderTypeTp(head(args), kw, env, stbl, tpset) : "Any?");
    return xarSkMakeOptional(inner);
  } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
    const elem = (pairp(args) ? xarKtRenderTypeTp(head(args), kw, env, stbl, tpset) : "Any?");
    const vlen = (al_equal(hn, "list") ? -1n : xarVecTailLen(args));
    const slen = xarT12LenIdent((al_equal(hn, "list") ? "" : xarT12VecTailLenSym(args, stbl, effTp)), kw);
    if ((al_len(slen) > 0n)) {
      return ("List<" + elem + ">" + xarT12LenCmtS(slen));
    } else if ((vlen < 0n)) {
      return ("List<" + elem + ">");
    } else {
      return ("List<" + elem + ">" + xarLenCmt(vlen));
    }
  } else if (al_truthy(xarPrimVecHeadP(hn))) {
    const vlen = xarPrimVecLen(args);
    const slen = xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw);
    if ((al_len(slen) > 0n)) {
      return (xarKtPrimVecType(hn) + xarT12LenCmtS(slen));
    } else if ((vlen < 0n)) {
      return xarKtPrimVecType(hn);
    } else {
      return (xarKtPrimVecType(hn) + xarLenCmt(vlen));
    }
  } else if (al_equal(hn, "map")) {
    const kt = (pairp(args) ? xarKtRenderTypeTp(head(args), kw, env, stbl, tpset) : "Any?");
    const vt = (
      (pairp(args) && pairp(tail(args)))
        ? xarKtRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
        : "Any?"
    );
    return ("Map<" + kt + ", " + vt + ">");
  } else if (al_equal(hn, "pair")) {
    const at = (pairp(args) ? xarKtRenderTypeTp(head(args), kw, env, stbl, tpset) : "Any?");
    const bt = (
      (pairp(args) && pairp(tail(args)))
        ? xarKtRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
        : "Any?"
    );
    return ("Pair<" + at + ", " + bt + ">");
  } else if ((al_equal(hn, "tuple") || al_equal(hn, "values"))) {
    return xarKtRenderTupleType(xarKtRenderTypeList(args, kw, env, stbl, tpset, null));
  } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
    const ps = (
      (pairp(args) && al_truthy(xarProperListP(head(args))))
        ? xarKtRenderTypeList(head(args), kw, env, stbl, tpset, null)
        : null
    );
    const rt = (
      (pairp(args) && pairp(tail(args)))
        ? xarKtRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
        : "Any?"
    );
    return ("(" + stringJoin(ps, ", ") + ") -> " + rt);
  } else if (al_equal(hn, "or")) {
    const sn = xarT12SymUnionNames(xarFlattenOrArgs(args));
    if ((!(sn === null))) {
      return ("String" + xarSkSymCmt(sn));
    } else {
      const ts = xarDedupStrs(xarStripBlkCmtsList(xarKtRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, null), null));
      if ((ts === null)) {
        return "Any?";
      } else if ((tail(ts) === null)) {
        return head(ts);
      } else {
        return ("Any? /* " + xarSkSanitizeBlkCmt(stringJoin(ts, " | ")) + " */");
      }
    }
  } else if (al_equal(hn, "struct")) {
    if ((pairp(args) && (tail(args) === null))) {
      return xarKtRenderTypeTp(head(args), kw, env, stbl, tpset);
    } else {
      return "Any?";
    }
  } else if (al_truthy(xarStrEq2(hn, "pid", "future"))) {
    if (pairp(args)) {
      const inner = xarSkSanitizeBlkCmt(xarStripBlkCmts(xarKtRenderTypeTp(head(args), kw, env, stbl, tpset)));
      return ("Any? /* " + hn + "<" + inner + "> */");
    } else {
      return ("Any? /* " + hn + " */");
    }
  } else {
    const cname = xarKtLookupPascal(al_str(head(ty)), env, stbl, kw);
    const ts = xarKtRenderTypeList(args, kw, env, stbl, effTp, null);
    if ((ts === null)) {
      return cname;
    } else {
      return (cname + "<" + stringJoin(ts, ", ") + ">");
    }
  }
}

/** Translate any Alien gradual type expression into Kotlin type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections. */
export function xarKtRenderTypeTp(ty0: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const ty = xarCanonOrNilTy(ty0);
  const effTp = xarEffTpset(tpset, stbl);
  if (al_truthy(xarT15RecordP(ty))) {
    return xarT15RenderRecord(ty, "kotlin", kw, env, stbl, effTp);
  } else if (al_truthy(xarT18bDynTypeP(ty))) {
    return xarT18bRenderDynType(ty, "kotlin", kw, env, stbl, effTp);
  } else if (al_truthy(xarT15ProjectionTrait(ty, stbl))) {
    return xarT15KtRenderProjection(ty, kw, env, stbl, effTp);
  } else if (al_truthy(xarT12SymLitP(ty))) {
    return ("String" + xarSkSymCmt([xarT12SymLitName(ty)]));
  } else if (al_truthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env)))) {
    return (xarKtRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset) + " /* " + xarSkSanitizeBlkCmt(xarT12RefineNote(ty)) + " */");
  } else if (symbolp(ty)) {
    return xarKtRenderAtomType(ty, kw, env, stbl, effTp);
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    return xarKtRenderCompoundType(ty, kw, env, stbl, tpset, effTp);
  } else {
    return "Any?";
  }
}

/** Translate an Alien type expression into Kotlin without active generic type parameters. */
export function xarKtRenderType(ty: unknown, kw: unknown, env: unknown, stbl: unknown): string {
  return xarKtRenderTypeTp(ty, kw, env, stbl, null);
}

/** Render a Kotlin 64-bit `Long` literal (`123L`), using `BigInteger("...")` when outside signed 64-bit range. */
export function xarKtIntLit(q: unknown): string {
  if (((q > 9223372036854775807n) || (q < -9223372036854775808n))) {
    return ("java.math.BigInteger(\"" + al_str(q) + "\")");
  } else {
    return (al_str(q) + "L");
  }
}

/** Render a Kotlin floating-point literal, mapping NaN and +/-Inf to standard Kotlin `Double` constants. */
export function xarKtF64Lit(x: unknown): string {
  const t0 = al_str(x);
  if ((!(x === x))) {
    return "Double.NaN";
  } else if (al_equal(t0, "inf")) {
    return "Double.POSITIVE_INFINITY";
  } else if (al_equal(t0, "-inf")) {
    return "Double.NEGATIVE_INFINITY";
  } else {
    return t0;
  }
}

/** Fold reversed element expressions into nested Kotlin `Pair(...)` calls for dotted quoted lists. */
// local
function xarKtFoldCons(ritems: unknown, tailStr: unknown): string {
  if ((ritems === null)) {
    return tailStr;
  } else {
    return xarKtFoldCons(tail(ritems), ("Pair(" + head(ritems) + ", " + tailStr + ")"));
  }
}

/** Render a quoted list as a Kotlin `listOf(...)` / `emptyList()` call, falling back to nested `Pair` on dotted tails. */
// local
function xarKtRenderQuoteList(xs: unknown, acc: unknown): string {
  if ((xs === null)) {
    if ((acc === null)) {
      return "emptyList()";
    } else {
      return xarFmtDelimPacked("listOf(", ")", reverse(acc), "    ", null, 96n);
    }
  } else if ((pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit")))))) {
    return xarKtRenderQuoteList(tail(xs), cons(xarKtRenderQuote(head(xs)), acc));
  } else {
    return xarKtFoldCons(acc, xarKtRenderQuote(xs));
  }
}

/** Render quoted Alien data into idiomatic Kotlin literals (`null`, `true`, numbers, strings, `listOf`). */
export function xarKtRenderQuote(q: unknown): string {
  if ((q === null)) {
    return "null";
  } else if (al_eq(q, true)) {
    return "true";
  } else if (numberp(q)) {
    return xarKtIntLit(q);
  } else if (f64p(q)) {
    return xarKtF64Lit(q);
  } else if (stringp(q)) {
    return xarKtEscapeStr(q);
  } else if (symbolp(q)) {
    return xarKtEscapeStr(al_str(q));
  } else if (vecp(q)) {
    return xarKtRenderQuoteList(xarVecToList(q), null);
  } else if (pairp(q)) {
    if ((symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit")))) {
      return xarKtRenderQuoteList(tail(q), null);
    } else {
      return xarKtRenderQuoteList(q, null);
    }
  } else {
    return xarKtEscapeStr(formatSexp(q));
  }
}

/** Parenthesize a Kotlin receiver expression when spaces or a leading unary minus could change precedence. */
export function xarKtWrapRecv(s: string): string {
  const n = al_len(s);
  if ((n === 0n)) {
    return "null";
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 === 45n) ||
      (al_truthy(xarStrContainsP(s, " ")) && (!(al_truthy(xarBalancedWrapP(s, 40n, 41n))))))) {
      return ("(" + s + ")");
    } else {
      return s;
    }
  }
}

/** Render a list of expressions into Kotlin expression strings. */
export function xarKtRenderExprList(xs: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarKtRenderExprList(tail(xs), env, stbl, cons(xarKtRenderExpr(head(xs), env, stbl), acc));
  } else {
    return reverse(cons(xarKtRenderExpr(xs, env, stbl), acc));
  }
}

/** Render each operand of a Kotlin boolean condition chain. */
// local
function xarKtRenderCondList(xs: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xarKtRenderCondList(tail(xs), env, stbl, cons(xarKtRenderCond(head(xs), env, stbl), acc));
  }
}

/** Check whether an expression statically produces a Kotlin `Boolean` (so conditions avoid bogus `!= null`). */
export function xarKtBoolExprP(expr: unknown, env: unknown, stbl: unknown): boolean {
  if (al_truthy(xarStaticBoolP(expr, env))) {
    return true;
  } else if (symbolp(expr)) {
    return (
      (!(stbl === null))
        ? (() => {
          const bm = (stbl.get("__kt_lbools") ?? null);
          return (al_bool((!(bm === null))) && al_bool(bm.has(xarKtEnvLookup(al_str(expr), env, stbl))));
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
      return (pairp(args) ? xarKtBoolExprP(xarListLast(args), env, stbl) : null);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      return xarKtBoolExprP(xarListLast(tail(args)), env, stbl);
    } else if ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      pairp(tail(tail(args))))) {
      return xarKtBoolExprP(xarListLast(tail(tail(args))), env, stbl);
    } else if ((al_equal(hn, "if") && (xarProperListLen(args) >= 3n))) {
      return (
        al_truthy(xarKtBoolExprP(head(tail(args)), env, stbl))
          ? xarKtBoolExprP(head(tail(tail(args))), env, stbl)
          : null
      );
    } else if (((xarProperListLen(args) === 1n) &&
      (!(xarKtPrescanLookup("__kt_preds", hn, env, stbl) === null)))) {
      return true;
    } else if ((!(xarKtPrescanLookup("__kt_bfns", hn, env, stbl) === null))) {
      return true;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check whether a rendered Kotlin type spelling represents a `String` (including refined or nullable strings). */
export function xarKtIsStringTyP(ty: string): boolean {
  return (
    al_equal(ty, "String")
      ? true
      : (
        (al_len(ty) >= 7n)
          ? al_or(stringEqAt(ty, 0n, "String "), () => stringEqAt(ty, 0n, "String?"))
          : null
      )
  );
}

/** Check whether a built-in Alien operation always returns a `String` in Kotlin. */
// local
function xarKtStrBuiltinP(hn: string): boolean {
  return (
    al_equal(hn, "cat") ||
    (
      al_equal(hn, "string-append") ||
      (
        al_equal(hn, "str-cat") ||
        (
          al_equal(hn, "str") ||
          (
            al_equal(hn, "sub") ||
            (
              al_equal(hn, "substring") ||
              (
                al_equal(hn, "slice") ||
                (
                  al_equal(hn, "string-downcase") ||
                  (
                    al_equal(hn, "string-upcase") ||
                    (
                      al_equal(hn, "int->str") ||
                      (
                        al_equal(hn, "f64->str") ||
                        (
                          al_equal(hn, "sym->str") ||
                          (
                            al_equal(hn, "number-to-string") ||
                            (
                              al_equal(hn, "string-join") ||
                              (
                                al_equal(hn, "bytes-concat") ||
                                (
                                  al_equal(hn, "string-trim") ||
                                  (
                                    al_equal(hn, "string-replace") ||
                                    (
                                      al_equal(hn, "format-sexp") ||
                                      (al_equal(hn, "char->str") || (al_equal(hn, "read-file") || al_equal(hn, "read-line")))
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Check whether an expression statically produces a Kotlin `String` (so `len` emits `.length` instead of `.size`). */
export function xarKtStrExprP(expr: unknown, env: unknown, stbl: unknown): boolean {
  if (stringp(expr)) {
    return true;
  } else if (symbolp(expr)) {
    return (
      (!(stbl === null))
        ? (() => {
          const sm = (stbl.get("__kt_lstrs") ?? null);
          return (al_bool((!(sm === null))) && al_bool(sm.has(xarKtEnvLookup(al_str(expr), env, stbl))));
        })()
        : null
    );
  } else if ((pairp(expr) && symbolp(head(expr)))) {
    const hn = al_str(head(expr));
    const args = tail(expr);
    if ((al_equal(hn, "__xar_t15_call") && pairp(args))) {
      return xarKtAlienStrTyP(nth(5n, head(args)));
    } else if (((al_equal(hn, "get") ||
        al_equal(hn, "map-get") ||
        al_equal(hn, "get-or") ||
        al_equal(hn, "map-get-or")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      const fld = xarT15SkRecordFieldFor(head(args), head(tail(args)), env, stbl);
      return ((!(fld === null)) ? xarKtAlienStrTyP(xarT15RecordFieldType(fld)) : null);
    } else if ((((xarEnvRmap(env).get(hn) ?? null) === null) && al_truthy(xarKtStrBuiltinP(hn)))) {
      return true;
    } else if ((al_equal(hn, "quote") && pairp(args))) {
      return (stringp(head(args)) || symbolp(head(args)));
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
      return (pairp(args) ? xarKtStrExprP(xarListLast(args), env, stbl) : null);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      return xarKtStrExprP(xarListLast(tail(args)), env, stbl);
    } else if ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      pairp(tail(tail(args))))) {
      return xarKtStrExprP(xarListLast(tail(tail(args))), env, stbl);
    } else if ((al_equal(hn, "if") && (xarProperListLen(args) >= 3n))) {
      return (
        al_truthy(xarKtStrExprP(head(tail(args)), env, stbl))
          ? xarKtStrExprP(head(tail(tail(args))), env, stbl)
          : null
      );
    } else if (((xarProperListLen(args) === 1n) &&
      (!(xarKtPrescanLookup("__kt_saccs", hn, env, stbl) === null)))) {
      return true;
    } else if ((!(xarKtPrescanLookup("__kt_sfns", hn, env, stbl) === null))) {
      return true;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Render an expression in Kotlin boolean context using native `!`, `&&`, `||`, and `!= null` only for non-booleans. */
export function xarKtRenderCond(expr: unknown, env: unknown, stbl: unknown): string {
  const hn = ((pairp(expr) && symbolp(head(expr))) ? al_str(head(expr)) : "");
  const local = al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)));
  const args = (pairp(expr) ? tail(expr) : null);
  const n = xarProperListLen(args);
  if (al_truthy(xarT18PredicateP(expr))) {
    return xarT18Expr(expr, env, stbl, "kotlin");
  } else if (((!al_truthy(local)) && al_equal(hn, "not") && (n === 1n))) {
    const inner = head(args);
    if ((pairp(inner) &&
      symbolp(head(inner)) &&
      al_equal(al_str(head(inner)), "null") &&
      (xarProperListLen(tail(inner)) === 1n) &&
      ((xarEnvRmap(env).get("null") ?? null) === null))) {
      return (xarKtWrapRecv(xarKtRenderExpr(head(tail(inner)), env, stbl)) + " != null");
    } else {
      return ("!" + xarKtWrapRecv(xarKtRenderCond(inner, env, stbl)));
    }
  } else if (((!al_truthy(local)) && al_truthy(xarStrEq2(hn, "and", "or")) && (n >= 2n))) {
    return xarFmtBinChain(
      xarKtRenderCondList(args, env, stbl, null),
      (al_equal(hn, "and") ? "&&" : "||"),
      "    ",
      96n
    );
  } else {
    const s = xarKtRenderExpr(expr, env, stbl);
    if (al_truthy(xarKtBoolExprP(expr, env, stbl))) {
      return s;
    } else {
      return (xarKtWrapRecv(s) + " != null");
    }
  }
}

/** Map Alien arithmetic, bitwise, and comparison primitives to Kotlin infix operator tokens. */
// local
function xarKtInfixOp(hn: string): unknown {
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
    return "and";
  } else if (al_equal(hn, "fxor")) {
    return "or";
  } else if (al_equal(hn, "fxxor")) {
    return "xor";
  } else if (al_equal(hn, "fxshl")) {
    return "shl";
  } else if (al_equal(hn, "fxshr")) {
    return "shr";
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

/** Check whether a Kotlin infix operator is a comparison requiring chained `&&` for 3+ operands. */
// local
function xarKtCmpOpP(op: string): boolean {
  return (
    al_equal(op, "<") ||
    (al_equal(op, "<=") || (al_equal(op, ">") || (al_equal(op, ">=") || al_equal(op, "=="))))
  );
}

/** Expand variadic comparisons into pairwise Kotlin `&&` conjunctions. */
// local
function xarKtRenderCmpChain(op: string, vals: unknown, acc: unknown): string {
  if (((vals === null) || (tail(vals) === null))) {
    return stringJoin(reverse(acc), " && ");
  } else {
    return xarKtRenderCmpChain(op, tail(vals), cons((head(vals) + " " + op + " " + head(tail(vals))), acc));
  }
}

/** Render an infix operand in Kotlin, parenthesizing nested binary or inline conditional subexpressions. */
// local
function xarKtRenderInfixArg(arg: unknown, env: unknown, stbl: unknown): string {
  const s = xarKtRenderExpr(arg, env, stbl);
  if ((pairp(arg) &&
    symbolp(head(arg)) &&
    (!((al_len(s) >= 5n) && al_truthy(stringEqAt(s, 0n, "run {")))) &&
    al_truthy((() => {
      const h = al_str(head(arg));
      return (
        (!(xarKtInfixOp(h) === null))
          ? true
          : al_or(xarStrEq2(h, "and", "or"), () => (al_equal(h, "if") || al_equal(h, "null")))
      );
    })()))) {
    return ("(" + s + ")");
  } else {
    return s;
  }
}

/** Render a list of infix operands in Kotlin with precedence-safe parenthesization. */
// local
function xarKtRenderInfixArgs(xs: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xarKtRenderInfixArgs(tail(xs), env, stbl, cons(xarKtRenderInfixArg(head(xs), env, stbl), acc));
  }
}

/** Render an Alien infix call in Kotlin, handling 0-ary identities, unary negation, and comparison chains. */
// local
function xarKtRenderInfix(hn: string, args: unknown, env: unknown, stbl: unknown): string {
  const op = xarKtInfixOp(hn);
  const n = xarProperListLen(args);
  if ((n === 0n)) {
    if ((al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+"))) {
      return "0L";
    } else if ((al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*"))) {
      return "1L";
    } else {
      return (xarKtSanitizeIdent(hn, xarEnvKw(env)) + "()");
    }
  } else if ((n === 1n)) {
    const a0 = xarKtRenderExpr(head(args), env, stbl);
    if ((al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-"))) {
      return ("-" + xarKtWrapRecv(a0));
    } else if ((al_equal(hn, "+") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "f64+") ||
      al_equal(hn, "*") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "f64*"))) {
      return a0;
    } else {
      return (xarKtSanitizeIdent(hn, xarEnvKw(env)) + "(" + a0 + ")");
    }
  } else if ((al_truthy(xarKtCmpOpP(op)) && (n >= 3n))) {
    return xarKtRenderCmpChain(op, xarKtRenderInfixArgs(args, env, stbl, null), null);
  } else {
    const vals = xarKtRenderInfixArgs(args, env, stbl, null);
    return stringJoin(vals, (" " + op + " "));
  }
}

/** Pair alternating key/value expressions into Kotlin `k to v` map entries. */
// local
function xarKtMapPairs(vals: unknown, acc: unknown): unknown {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const k = head(vals);
    const v = al_list_head_or(tail(vals), "null");
    const rem = (pairp(tail(vals)) ? tail(tail(vals)) : null);
    return xarKtMapPairs(rem, cons((k + " to " + v), acc));
  }
}

/** Render `(map k1 v1 ...)` as Kotlin `emptyMap()` or `mapOf(k1 to v1, ...)`. */
// local
function xarKtRenderMapExpr(args: unknown, env: unknown, stbl: unknown): string {
  if ((args === null)) {
    return "emptyMap()";
  } else {
    return xarFmtDelim(
      "mapOf(",
      ")",
      xarKtMapPairs(xarKtRenderExprList(args, env, stbl, null), null),
      "    ",
      null,
      96n
    );
  }
}

/** Look up a prescanned Kotlin helper table entry using both module-resolved and bare lowercase keys. */
export function xarKtPrescanLookup(tbl: string, hn: string, env: unknown, stbl: unknown): unknown {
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

/** Qualify a prescanned Kotlin type name with its `object` namespace when referenced from outside that module. */
export function xarKtQualType(ownerMod: unknown, tname: string, env: unknown, kw: unknown): string {
  const cm = xarEnvCurmod(env);
  if (((ownerMod === null) || ((!(cm === null)) && al_equal(cm, ownerMod)))) {
    return tname;
  } else {
    return (xarKtModNs(ownerMod, kw) + "." + tname);
  }
}

/** Try rendering a prescanned struct constructor, property accessor, `.copy(...)` updater, predicate, or ADT constructor in Kotlin. */
// local
function xarKtTryStructOrAdtCall(hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown): unknown {
  const kw = xarEnvKw(env);
  const ctor = xarKtPrescanLookup("__kt_ctors", hn, env, stbl);
  const acc = (((ctor === null) && (n === 1n)) ? xarKtPrescanLookup("__kt_accs", hn, env, stbl) : null);
  const upd = (
    ((ctor === null) && (acc === null) && (n === 2n))
      ? xarKtPrescanLookup("__kt_upds", hn, env, stbl)
      : null
  );
  const pred = (
    ((ctor === null) && (acc === null) && (upd === null) && (n === 1n))
      ? xarKtPrescanLookup("__kt_preds", hn, env, stbl)
      : null
  );
  const vinfo = (
    ((ctor === null) && (acc === null) && (upd === null) && (pred === null))
      ? xarKtPrescanLookup("__kt_adts", hn, env, stbl)
      : null
  );
  if ((!(ctor === null))) {
    const sname = xarKtQualType(al_at(ctor, 0n), al_at(ctor, 1n), env, kw);
    const vals = xarKtRenderExprList(args, env, stbl, null);
    return (sname + "(" + stringJoin(vals, ", ") + ")");
  } else if ((!(acc === null))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + "." + acc);
  } else if ((!(upd === null))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".copy(" + upd + " = " + xarKtRenderExpr(head(tail(args)), env, stbl) + ")");
  } else if ((!(pred === null))) {
    return ("(" + xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + " is " + xarKtQualType(al_at(pred, 0n), al_at(pred, 1n), env, kw) + ")");
  } else if ((!(vinfo === null))) {
    const owner = xarKtQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, kw);
    const vcls = al_at(vinfo, 2n);
    const isObj = al_at(vinfo, 4n);
    const vals = xarKtRenderExprList(args, env, stbl, null);
    if (((vals === null) && al_truthy(isObj))) {
      return (owner + "." + vcls);
    } else {
      return (owner + "." + vcls + "(" + stringJoin(vals, ", ") + ")");
    }
  } else {
    return null;
  }
}

/** Wrap a statement-oriented Alien form in a Kotlin `run { ... }` expression block. */
export function xarKtRenderIife(expr: unknown, env: unknown, stbl: unknown): string {
  const bstr = xarKtRenderStmts([expr], "expr", 1n, env, stbl, null);
  return ("run {\n" + bstr + "}");
}

/** Format Kotlin lambda parameters (`x: Long, y: String` or bare `x, y` when untyped). */
// local
function xarKtFmtLambdaParams(pnames: unknown, ptypes: unknown, acc: unknown): string {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const entry = (al_equal(ty, "Any?") ? nm : (nm + ": " + ty));
    return xarKtFmtLambdaParams(tail(pnames), tail(ptypes), cons(entry, acc));
  }
}

/** Render a Kotlin lambda expression `{ x -> ... }`, keeping simple 1-expression lambdas inline. */
// local
function xarKtRenderLambdaExpr(params: unknown, rest: unknown, env: unknown, stbl: unknown): string {
  const [_hasRet, _rawRet, body] = xarSplitDefunBody(rest);
  const [pnames, ptypes, _hr, _preqs, _uniqs, env2] = xarKtBindParams(params, null, env, stbl);
  const stbl2 = xarKtRecordParamTypes(pnames, ptypes, stbl);
  const pstr = xarKtFmtLambdaParams(pnames, ptypes, null);
  const hdr = ((pnames === null) ? "" : (pstr + " ->"));
  const b1 = ((body === null) ? [null] : body);
  if (((tail(b1) === null) && (!al_truthy(xarGoCompoundFormP(head(b1)))))) {
    const es = xarKtRenderExpr(head(b1), env2, stbl2);
    if (((stringFind(es, "\n", 0n) < 0n) && (al_wrap((al_len(hdr) + al_len(es))) <= 84n))) {
      if ((al_len(hdr) === 0n)) {
        return ("{ " + es + " }");
      } else {
        return ("{ " + hdr + " " + es + " }");
      }
    } else {
      return ("{" + ((al_len(hdr) === 0n) ? "" : (" " + hdr)) + "\n" + xarKtRenderStmts(b1, "expr", 1n, env2, stbl2, null) + "}");
    }
  } else {
    return ("{" + ((al_len(hdr) === 0n) ? "" : (" " + hdr)) + "\n" + xarKtRenderStmts(b1, "expr", 1n, env2, stbl2, null) + "}");
  }
}

/** Render a Kotlin multi-value constructor (`Pair`, `Triple`, or `listOf`). */
export function xarKtRenderValuesExpr(vals: unknown): string {
  const n = xarProperListLen(vals);
  if ((n === 0n)) {
    return "Unit";
  } else if ((n === 1n)) {
    return head(vals);
  } else if ((n === 2n)) {
    return ("Pair(" + head(vals) + ", " + head(tail(vals)) + ")");
  } else if ((n === 3n)) {
    return ("Triple(" + head(vals) + ", " + head(tail(vals)) + ", " + nth(2n, vals) + ")");
  } else {
    return xarFmtDelimPacked("listOf(", ")", vals, "    ", null, 96n);
  }
}

/** Render a Kotlin array/list index expression as `Int` (`0` for literals, `idx.toInt()` for expressions). */
// local
function xarKtRenderIdxExpr(e: unknown, env: unknown, stbl: unknown): string {
  if ((numberp(e) && (e >= -2147483648n) && (e <= 2147483647n))) {
    return al_str(e);
  } else {
    return (xarKtWrapRecv(xarKtRenderExpr(e, env, stbl)) + ".toInt()");
  }
}

/** Render a typed-vector or generic `vec-make` call as an idiomatic Kotlin array/list constructor. */
// local
function xarKtRenderVecMake(hn: string, cnt: unknown, fill: unknown, env: unknown, stbl: unknown): string {
  const nstr = xarKtRenderIdxExpr(cnt, env, stbl);
  if (al_equal(hn, "i64-vec-make")) {
    return ("LongArray(" + nstr + ") { " + xarKtRenderExpr(fill, env, stbl) + " }");
  } else if (al_equal(hn, "f64-vec-make")) {
    return ("DoubleArray(" + nstr + ") { " + xarKtRenderExpr(fill, env, stbl) + " }");
  } else if (al_equal(hn, "i32-vec-make")) {
    return ("IntArray(" + nstr + ") { " + xarKtRenderIdxExpr(fill, env, stbl) + " }");
  } else if (al_equal(hn, "f32-vec-make")) {
    return ("FloatArray(" + nstr + ") { " + xarKtWrapRecv(xarKtRenderExpr(fill, env, stbl)) + ".toFloat() }");
  } else if (al_equal(hn, "u8-vec-make")) {
    return ("ByteArray(" + nstr + ") { " + xarKtWrapRecv(xarKtRenderExpr(fill, env, stbl)) + ".toByte() }");
  } else {
    return ("List(" + nstr + ") { " + xarKtRenderExpr(fill, env, stbl) + " }");
  }
}

/** Render a quasiquoted list into a Kotlin `listOf(...)` or `Pair` chain while threading quasiquote depth. */
// local
function xarKtRenderQqList(xs: unknown, env: unknown, stbl: unknown, depth: bigint, acc: unknown): string {
  if ((xs === null)) {
    if ((acc === null)) {
      return "emptyList()";
    } else {
      return xarFmtDelimPacked("listOf(", ")", reverse(acc), "    ", null, 96n);
    }
  } else if (pairp(xs)) {
    return xarKtRenderQqList(tail(xs), env, stbl, depth, cons(xarKtRenderQq(head(xs), env, stbl, depth), acc));
  } else {
    return xarKtFoldCons(acc, xarKtRenderQq(xs, env, stbl, depth));
  }
}

/** Render a quasiquoted template into Kotlin data expressions, evaluating `,x` / `,@x` only at depth 1. */
export function xarKtRenderQq(q: unknown, env: unknown, stbl: unknown, depth: bigint): string {
  if ((q === null)) {
    return "null";
  } else if (al_eq(q, true)) {
    return "true";
  } else if (numberp(q)) {
    return xarKtIntLit(q);
  } else if (f64p(q)) {
    return xarKtF64Lit(q);
  } else if (stringp(q)) {
    return xarKtEscapeStr(q);
  } else if (symbolp(q)) {
    return xarKtEscapeStr(al_str(q));
  } else if (vecp(q)) {
    return xarKtRenderQqList(xarVecToList(q), env, stbl, depth, null);
  } else if (pairp(q)) {
    if ((symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q)))) {
      if ((depth === 1n)) {
        return xarKtRenderExpr(head(tail(q)), env, stbl);
      } else {
        return ("listOf(\"unquote\", " + xarKtRenderQq(head(tail(q)), env, stbl, al_wrap((depth - 1n))) + ")");
      }
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q)))) {
      if ((depth === 1n)) {
        return ("alUnquoteSplice(" + xarKtRenderExpr(head(tail(q)), env, stbl) + ")");
      } else {
        return ("listOf(\"unquote-splicing\", " + xarKtRenderQq(head(tail(q)), env, stbl, al_wrap((depth - 1n))) + ")");
      }
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q)))) {
      return ("listOf(\"quasiquote\", " + xarKtRenderQq(head(tail(q)), env, stbl, al_wrap((depth + 1n))) + ")");
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit")))) {
      return xarKtRenderQqList(tail(q), env, stbl, depth, null);
    } else {
      return xarKtRenderQqList(q, env, stbl, depth, null);
    }
  } else {
    return xarKtEscapeStr(formatSexp(q));
  }
}

/** Render Kotlin collection, string, and conversion builtin expressions, returning nil if unhandled. */
// local
function xarKtRenderStdBuiltin(hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarStrEq2(hn, "and", "or"))) {
    if ((!pairp(args))) {
      if (al_equal(hn, "and")) {
        return "true";
      } else {
        return "false";
      }
    } else if (((n === 1n) || (!pairp(tail(args))))) {
      return xarKtRenderExpr(head(args), env, stbl);
    } else {
      return xarFmtBinChain(
        xarKtRenderCondList(args, env, stbl, null),
        (al_equal(hn, "and") ? "&&" : "||"),
        "    ",
        96n
      );
    }
  } else if ((al_equal(hn, "not") && (n === 1n))) {
    return xarKtRenderCond(cons(sym("not"), args), env, stbl);
  } else if ((al_equal(hn, "null") && (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + " == null");
  } else if ((al_equal(hn, "string-append") || al_equal(hn, "cat") || al_equal(hn, "str-cat"))) {
    if ((!pairp(args))) {
      return "\"\"";
    } else if ((!pairp(tail(args)))) {
      return xarKtRenderExpr(head(args), env, stbl);
    } else {
      return stringJoin(xarKtRenderInfixArgs(args, env, stbl, null), " + ");
    }
  } else if (((al_equal(hn, "str") || al_equal(hn, "int->str") || al_equal(hn, "number-to-string")) &&
    (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".toString()");
  } else if ((al_equal(hn, "string-to-number") && (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".toLong()");
  } else if ((al_equal(hn, "int") && (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".toLong()");
  } else if ((al_equal(hn, "f64") && (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".toDouble()");
  } else if ((al_equal(hn, "f64-floor") && (n === 1n))) {
    return ("kotlin.math.floor(" + xarKtRenderExpr(head(args), env, stbl) + ")");
  } else if ((al_equal(hn, "f64-ceil") && (n === 1n))) {
    return ("kotlin.math.ceil(" + xarKtRenderExpr(head(args), env, stbl) + ")");
  } else if ((al_equal(hn, "f64-trunc") && (n === 1n))) {
    return ("kotlin.math.truncate(" + xarKtRenderExpr(head(args), env, stbl) + ")");
  } else if ((al_equal(hn, "cons") && (n === 2n))) {
    return ("Pair(" + xarKtRenderExpr(head(args), env, stbl) + ", " + xarKtRenderExpr(head(tail(args)), env, stbl) + ")");
  } else if ((al_equal(hn, "car") && (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".first");
  } else if ((al_equal(hn, "cdr") && (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".second");
  } else if (((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "__xa_vec_lit")) && (n === 0n))) {
    return "emptyList()";
  } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "__xa_vec_lit"))) {
    return xarFmtDelimPacked("listOf(", ")", xarKtRenderExprList(args, env, stbl, null), "    ", null, 96n);
  } else if ((al_equal(hn, "make-map") && (n === 0n))) {
    return "emptyMap()";
  } else if (al_equal(hn, "map")) {
    return xarKtRenderMapExpr(args, env, stbl);
  } else if (((al_equal(hn, "vec-make") ||
      al_equal(hn, "i64-vec-make") ||
      al_equal(hn, "f64-vec-make") ||
      al_equal(hn, "i32-vec-make") ||
      al_equal(hn, "f32-vec-make") ||
      al_equal(hn, "u8-vec-make")) &&
    (n === 2n))) {
    return xarKtRenderVecMake(hn, head(args), head(tail(args)), env, stbl);
  } else if (((al_equal(hn, "vec-ref") ||
      al_equal(hn, "at") ||
      al_equal(hn, "i64-vec-ref") ||
      al_equal(hn, "f64-vec-ref") ||
      al_equal(hn, "i32-vec-ref") ||
      al_equal(hn, "f32-vec-ref") ||
      al_equal(hn, "u8-vec-ref")) &&
    (n === 2n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + "[" + xarKtRenderIdxExpr(head(tail(args)), env, stbl) + "]");
  } else if (((al_equal(hn, "map-get") || al_equal(hn, "get")) && (n === 2n))) {
    return al_or(
      xarT15KtRecordGet(head(args), head(tail(args)), env, stbl),
      () => (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + "[" + xarKtRenderExpr(head(tail(args)), env, stbl) + "]")
    );
  } else if (((al_equal(hn, "map-get-or") || al_equal(hn, "get-or")) && (n === 3n))) {
    return al_or(
      xarT15KtRecordGetOr(head(args), head(tail(args)), head(tail(tail(args))), env, stbl),
      () => (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".getOrDefault(" + xarKtRenderExpr(head(tail(args)), env, stbl) + ", " + xarKtRenderExpr(head(tail(tail(args))), env, stbl) + ")")
    );
  } else if ((al_truthy(xarStrEq2(hn, "has", "map-has")) && (n === 2n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".containsKey(" + xarKtRenderExpr(head(tail(args)), env, stbl) + ")");
  } else if ((al_truthy(xarStrEq2(hn, "put", "map-put")) && (n === 3n))) {
    return ("(" + xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + " + (" + xarKtRenderExpr(head(tail(args)), env, stbl) + " to " + xarKtRenderExpr(head(tail(tail(args))), env, stbl) + "))");
  } else if ((al_truthy(xarStrEq2(hn, "del", "map-del")) && (n === 2n))) {
    return ("(" + xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + " - " + xarKtRenderExpr(head(tail(args)), env, stbl) + ")");
  } else if ((al_equal(hn, "map-fold") && (n === 3n))) {
    const [fnNm, e1] = xarKtEnvAlloc(sym("mf_fn"), env);
    const [initNm, e2] = xarKtEnvAlloc(sym("mf_init"), e1);
    const [mapNm, e3] = xarKtEnvAlloc(sym("mf_map"), e2);
    const [accNm, e4] = xarKtEnvAlloc(sym("mf_acc"), e3);
    const [kvNm, _e5] = xarKtEnvAlloc(sym("mf_kv"), e4);
    return ("run { val " + fnNm + " = " + xarKtRenderExpr(head(args), env, stbl) + "; val " + initNm + " = " + xarKtRenderExpr(head(tail(args)), env, stbl) + "; val " + mapNm + " = " + xarKtRenderExpr(head(tail(tail(args))), env, stbl) + "; " + mapNm + ".entries.fold(" + initNm + ") { " + accNm + ", " + kvNm + " -> " + fnNm + "(" + accNm + ", " + kvNm + ".key, " + kvNm + ".value) } }");
  } else if ((al_equal(hn, "string-length") && (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".length");
  } else if ((al_equal(hn, "len") && (n === 1n))) {
    const a0 = head(args);
    return (xarKtWrapRecv(xarKtRenderExpr(a0, env, stbl)) + (al_truthy(xarKtStrExprP(a0, env, stbl)) ? ".length" : ".size"));
  } else if (((al_equal(hn, "vec-len") ||
      al_equal(hn, "map-len") ||
      al_equal(hn, "length") ||
      al_equal(hn, "i64-vec-len") ||
      al_equal(hn, "f64-vec-len") ||
      al_equal(hn, "i32-vec-len") ||
      al_equal(hn, "f32-vec-len") ||
      al_equal(hn, "u8-vec-len")) &&
    (n === 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + ".size");
  } else if ((al_equal(hn, "print") && (n === 1n))) {
    return ("println(" + xarKtRenderExpr(head(args), env, stbl) + ")");
  } else if ((al_equal(hn, "print") && (n > 1n))) {
    return ("println(listOf(" + stringJoin(xarKtRenderExprList(args, env, stbl, null), ", ") + ").joinToString(\" \"))");
  } else {
    return null;
  }
}

/** Dispatch symbol-headed call expressions to Kotlin special forms, builtins, struct/ADT ops, or user calls. */
// local
function xarKtRenderBuiltinExpr(expr: unknown, env: unknown, stbl: unknown): string {
  const hd = head(expr);
  const args = tail(expr);
  const hn = al_str(hd);
  const n = xarProperListLen(args);
  if (al_equal(hn, "__xar_t15_call")) {
    return xarT15KtRenderCall(args, env, stbl);
  } else if (al_equal(hn, "__xar_t15_generic")) {
    return xarT15KtRenderGenericCall(args, env, stbl);
  } else if (al_equal(hn, "__xar_t18b_dyn_pack")) {
    return xarT18bKtDynPack(args, env, stbl);
  } else if (al_equal(hn, "__xar_t18b_dyn_call")) {
    return xarT18bKtDynCall(args, env, stbl);
  } else if (al_equal(hn, "__xar_t21_vecop")) {
    return xarT21RenderKotlin(args, env, stbl);
  } else if (((!al_truthy(xarGoSpecialHeadP(hn))) && (!((xarEnvRmap(env).get(hn) ?? null) === null)))) {
    return xarFmtDelimPacked(
      (xarKtEnvLookup(hn, env, stbl) + "("),
      ")",
      xarKtRenderExprList(args, env, stbl, null),
      "    ",
      null,
      96n
    );
  } else if (al_equal(hn, "quote")) {
    if (pairp(args)) {
      return xarKtRenderQuote(head(args));
    } else {
      return "null";
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (pairp(args)) {
      return xarKtRenderQq(head(args), env, stbl, 1n);
    } else {
      return "null";
    }
  } else if ((al_equal(hn, "unquote") && (n === 1n))) {
    return xarKtRenderExpr(head(args), env, stbl);
  } else if ((al_equal(hn, "unquote-splicing") && (n === 1n))) {
    return ("alUnquoteSplice(" + xarKtRenderExpr(head(args), env, stbl) + ")");
  } else if (al_equal(hn, "catch-return")) {
    return ("alCatchReturn {\n" + xarKtRenderStmts(((args === null) ? [null] : args), "expr", 1n, env, stbl, null) + "}");
  } else if (al_equal(hn, "return-val")) {
    return ("alReturnVal(" + ((args === null) ? "null" : xarKtRenderExpr(head(args), env, stbl)) + ")");
  } else if (al_equal(hn, "->>")) {
    return xarKtRenderExpr(xarDesugarThread(args, env), env, stbl);
  } else if (al_truthy(xarKtInfixOp(hn))) {
    return xarKtRenderInfix(hn, args, env, stbl);
  } else if ((al_equal(hn, "if") && (n >= 2n))) {
    const c = xarKtStripOuterParens(xarKtRenderCond(head(args), env, stbl));
    const th = xarKtRenderExpr(head(tail(args)), env, stbl);
    const el = ((n >= 3n) ? xarKtRenderExpr(head(tail(tail(args))), env, stbl) : "null");
    if ((al_truthy(xarStrContainsP(c, "\n")) ||
      al_truthy(xarStrContainsP(th, "\n")) ||
      al_truthy(xarStrContainsP(el, "\n")))) {
      return xarKtRenderIife(expr, env, stbl);
    } else {
      return ("if (" + c + ") " + th + " else " + el);
    }
  } else if ((al_equal(hn, "funcall") && (n >= 1n))) {
    return (xarKtWrapRecv(xarKtRenderExpr(head(args), env, stbl)) + "(" + stringJoin(xarKtRenderExprList(tail(args), env, stbl, null), ", ") + ")");
  } else if (al_equal(hn, "values")) {
    return xarKtRenderValuesExpr(xarKtRenderExprList(args, env, stbl, null));
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      return xarKtRenderLambdaExpr(head(args), tail(args), env, stbl);
    } else {
      return xarKtRenderLambdaExpr(null, null, env, stbl);
    }
  } else if (al_equal(hn, "error")) {
    const vals = xarKtRenderExprList(args, env, stbl, null);
    return ("error(" + al_list_head_or(vals, "\"error\"") + ")");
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
    return xarKtRenderIife(expr, env, stbl);
  } else {
    const std = xarKtRenderStdBuiltin(hn, args, n, env, stbl);
    if ((!(std === null))) {
      return std;
    } else if (al_truthy(xarT21aCallP(hn, env, stbl))) {
      return xarT21aKtCall(hn, args, env, stbl);
    } else {
      const sa = xarKtTryStructOrAdtCall(hn, args, n, env, stbl);
      if ((!(sa === null))) {
        return sa;
      } else {
        return xarFmtDelimPacked(
          (xarKtEnvLookup(hn, env, stbl) + "("),
          ")",
          xarKtRenderExprList(args, env, stbl, null),
          "    ",
          null,
          96n
        );
      }
    }
  }
}

/** Render any Alien expression in value position to an idiomatic Kotlin expression string. */
export function xarKtRenderExpr(expr: unknown, env: unknown, stbl: unknown): string {
  if (al_truthy(xarT18MarkerP(expr))) {
    return xarT18Expr(expr, env, stbl, "kotlin");
  } else if ((expr === null)) {
    return "null";
  } else if ((al_eq(expr, true) && ((xarEnvRmap(env).get("t") ?? null) === null))) {
    return "true";
  } else if (numberp(expr)) {
    return xarKtIntLit(expr);
  } else if (f64p(expr)) {
    return xarKtF64Lit(expr);
  } else if (stringp(expr)) {
    return xarKtEscapeStr(expr);
  } else if (symbolp(expr)) {
    const raw = al_str(expr);
    if (((xarEnvRmap(env).get(raw) ?? null) === null)) {
      const vinfo = xarKtPrescanLookup("__kt_adts", raw, env, stbl);
      if (((!(vinfo === null)) && al_truthy(al_at(vinfo, 3n)))) {
        const owner = xarKtQualType(al_at(vinfo, 0n), al_at(vinfo, 1n), env, xarEnvKw(env));
        const vcls = al_at(vinfo, 2n);
        if (al_truthy(al_at(vinfo, 4n))) {
          return (owner + "." + vcls);
        } else {
          return (owner + "." + vcls + "()");
        }
      } else {
        return xarKtEnvLookup(raw, env, stbl);
      }
    } else {
      return xarKtEnvLookup(raw, env, stbl);
    }
  } else if (vecp(expr)) {
    const vals = xarKtRenderExprList(xarVecToList(expr), env, stbl, null);
    if ((vals === null)) {
      return "emptyList()";
    } else {
      return xarFmtDelimPacked("listOf(", ")", vals, "    ", null, 96n);
    }
  } else if (pairp(expr)) {
    if (symbolp(head(expr))) {
      return xarKtRenderBuiltinExpr(expr, env, stbl);
    } else {
      return xarFmtDelimPacked(
        (xarKtWrapRecv(xarKtRenderExpr(head(expr), env, stbl)) + "("),
        ")",
        xarKtRenderExprList(tail(expr), env, stbl, null),
        "    ",
        null,
        96n
      );
    }
  } else {
    return "null";
  }
}

