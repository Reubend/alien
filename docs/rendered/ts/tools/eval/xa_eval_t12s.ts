// [Alien pure view (ts) | 127 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Lowercase name of a non-nil symbol, or nil for every other value. */
export function xaeT12sNm(x: unknown): unknown {
  if ((symbolp(x) && (!(x === null)))) {
    return stringDowncase(al_str(x));
  } else {
    return null;
  }
}

/** Lowercase head name of a form whose head is a non-nil symbol, else nil. */
export function xaeT12sHd(e: unknown): unknown {
  if (pairp(e)) {
    return xaeT12sNm(head(e));
  } else {
    return null;
  }
}

/** Tag of a static type record (`sym`, `syms`, `vn`, `bare`, `pid`, `lst`), or nil for an unknown type. */
export function xaeT12sTag(s: unknown): unknown {
  if (vecp(s)) {
    return al_at(s, 0n);
  } else {
    return null;
  }
}

/** Wraps a known inner type in a `pid` / `lst` record; an unknown inner type leaves the whole type unknown. */
export function xaeT12sWrap(tag: unknown, inner: unknown): unknown {
  if ((inner === null)) {
    return null;
  } else {
    return [tag, inner];
  }
}

/** Seed a string membership map from a list of lowercase member names for O(N) set queries. */
// local
function xaeT12sStrSet(xs: unknown, m: unknown): unknown {
  if ((!pairp(xs))) {
    return m;
  } else {
    return xaeT12sStrSet(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Map-backed O(N) helper for `xae-t12s-uniq`. */
// local
function xaeT12sUniqSeen(ms: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else if (seen.has(head(ms))) {
    return xaeT12sUniqSeen(tail(ms), seen, acc);
  } else {
    return xaeT12sUniqSeen(tail(ms), mapPut(seen, head(ms), true), cons(head(ms), acc));
  }
}

/** Drops repeated member names from a singleton member list, keeping first occurrences in order. */
export function xaeT12sUniq(ms: unknown, acc: unknown): unknown {
  return xaeT12sUniqSeen(ms, xaeT12sStrSet(acc, new Map()), acc);
}

/** Map-backed O(N) subset loop for `xae-t12s-subset-p`. */
// local
function xaeT12sSubsetMapP(a: unknown, bset: unknown): boolean {
  if ((!pairp(a))) {
    return true;
  } else if (bset.has(head(a))) {
    return xaeT12sSubsetMapP(tail(a), bset);
  } else {
    return null;
  }
}

/** True when every member of `a` is also a member of `b`. */
export function xaeT12sSubsetP(a: unknown, b: unknown): boolean {
  if ((!pairp(a))) {
    return true;
  } else {
    return xaeT12sSubsetMapP(a, xaeT12sStrSet(b, new Map()));
  }
}

/**
 * Length slot of a declared length-indexed type: an integer literal stays a count, a header parameter becomes its
 * lowercase name (a rigid length inside its own definition, a flexible one at a call site), anything else nil.
 */
export function xaeT12sLenSlot(x: unknown, tpset: unknown): unknown {
  if ((numberp(x) && (!f64p(x)) && (x >= 0n) && (x <= 1048576n))) {
    return x;
  } else if ((al_truthy(xaeT12LenSymP(x)) && tpset.has(stringDowncase(al_str(x))))) {
    return stringDowncase(al_str(x));
  } else {
    return null;
  }
}

/**
 * Length-indexed vector record #(vn kind elem-display len elem-type) for a declared `(vec T L)` / `(f64-vec L)`,
 * or nil when the length is unusable.
 */
export function xaeT12sVnSty(kind: string, edisp: unknown, lx: unknown, tpset: unknown, esty: unknown): unknown {
  const l = xaeT12sLenSlot(lx, tpset);
  if ((l === null)) {
    return null;
  } else {
    return [sym("vn"), kind, edisp, l, esty];
  }
}

/**
 * Static type of an annotation: `sym`, a closed singleton set, a length-indexed or unindexed vector, a typed
 * actor handle or a typed list, after resolving its outer alias layers; every other annotation is unknown (nil).
 */
export function xaeT12sEtySty(te: unknown, smap: unknown, tpset: unknown): unknown {
  const et = xaeT12sResolve(te, smap, tpset, 32n);
  const nm = xaeT12sNm(et);
  if ((!(nm === null))) {
    if ((al_equal(nm, "sym") || al_equal(nm, "symbol"))) {
      return [sym("sym")];
    } else if (al_equal(nm, "vec")) {
      return [sym("bare"), "vec", "vec"];
    } else if (al_truthy(xaeTypedVecHeadP(nm))) {
      return [sym("bare"), nm, nm];
    } else {
      return null;
    }
  } else if (al_truthy(xaeT12QuoteTypeP(et))) {
    const s = xaeT12SingletonName(et);
    if ((s === null)) {
      return null;
    } else {
      return [sym("syms"), [s]];
    }
  } else if ((!(pairp(et) && al_truthy(xaeCaseProperP(et))))) {
    return null;
  } else {
    return xaeT12sEtyApp(et, xaeT12sHd(et), smap, tpset);
  }
}

/** Static type of a type constructor application (the parameterized half of `xae-t12s-ety-sty`). */
export function xaeT12sEtyApp(et: unknown, hd: unknown, smap: unknown, tpset: unknown): unknown {
  const args = tail(et);
  const n = xaeProperListLenLoop(tail(et), 0n);
  if ((hd === null)) {
    return null;
  } else if (al_equal(hd, "or")) {
    const ms = xaeT12SingletonMembers(xaeT12sResolveAll(args, smap, tpset, null), null);
    if ((ms === null)) {
      return null;
    } else {
      return [sym("syms"), xaeT12sUniq(ms, null)];
    }
  } else if ((al_equal(hd, "vec") && (n === 2n))) {
    return xaeT12sVnSty("vec", cons(sym("raw"), head(args)), head(tail(args)), tpset, xaeT12sEtySty(head(args), smap, tpset));
  } else if ((al_equal(hd, "vec") && (n === 1n))) {
    return [sym("bare"), cons(sym("vec"), head(args)), "vec", xaeT12sEtySty(head(args), smap, tpset)];
  } else if ((al_truthy(xaeTypedVecHeadP(hd)) && (n === 1n))) {
    return xaeT12sVnSty(hd, null, head(args), tpset, null);
  } else if ((al_equal(hd, "pid") && (n === 1n))) {
    return xaeT12sWrap(sym("pid"), xaeT12sEtySty(head(args), smap, tpset));
  } else if ((al_equal(hd, "list") && (n === 1n))) {
    return xaeT12sWrap(sym("lst"), xaeT12sEtySty(head(args), smap, tpset));
  } else {
    return xaeT12eAppSty(et, hd, smap, tpset);
  }
}

/**
 * Substitutes alias type parameters (lowercase name -> argument) throughout an alias body, leaving quoted
 * singletons untouched.
 */
export function xaeT12sSubst(e: unknown, sub: unknown): unknown {
  if (symbolp(e)) {
    const k = xaeT12sNm(e);
    if (((!(k === null)) && sub.has(k))) {
      return (sub.get(k) ?? null);
    } else {
      return e;
    }
  } else if (al_truthy(xaeT12QuoteTypeP(e))) {
    return e;
  } else if (pairp(e)) {
    return cons(xaeT12sSubst(head(e), sub), xaeT12sSubst(tail(e), sub));
  } else {
    return e;
  }
}

/** Pairs alias type parameter names with the arguments of one alias application. */
export function xaeT12sSubMap(tps: unknown, args: unknown, acc: unknown): unknown {
  if (((!pairp(tps)) || (!pairp(args)))) {
    return acc;
  } else {
    return xaeT12sSubMap(tail(tps), tail(args), mapPut(acc, head(tps), head(args)));
  }
}

/**
 * Resolves the outer alias layers of an annotation WITHOUT ever raising: an alias applied to the wrong number of
 * arguments, or a chain deeper than `depth` (a cycle), yields nil so the annotation stays unknown and the
 * evaluator's own validation reports it in its usual order. Non-alias heads are returned unchanged.
 */
export function xaeT12sResolve(te: unknown, smap: unknown, tpset: unknown, depth: bigint): unknown {
  if ((depth <= 0n)) {
    return null;
  } else if (symbolp(te)) {
    const s = xaeT12sNm(te);
    if (((s === null) || tpset.has(s) || al_truthy(xaeSymBangP(te)))) {
      return te;
    } else {
      const arec = xaeLookupAlias(s, smap);
      if ((arec === null)) {
        return te;
      } else if ((!(al_at(arec, 0n) === null))) {
        return null;
      } else {
        return xaeT12sResolve(al_at(arec, 1n), smap, tpset, al_wrap((depth - 1n)));
      }
    }
  } else if ((pairp(te) &&
    al_truthy(xaeT12sNm(head(te))) &&
    al_truthy(xaeCaseProperP(te)) &&
    (!al_truthy(xaeSymBangP(head(te)))))) {
    const s = xaeT12sNm(head(te));
    const arec = (tpset.has(s) ? null : xaeLookupAlias(s, smap));
    if ((arec === null)) {
      return te;
    } else if ((!(xaeProperListLenLoop(al_at(arec, 0n), 0n) === xaeProperListLenLoop(tail(te), 0n)))) {
      return null;
    } else {
      return xaeT12sResolve(xaeT12sSubst(al_at(arec, 1n), xaeT12sSubMap(al_at(arec, 0n), tail(te), new Map())), smap, tpset, al_wrap((depth - 1n)));
    }
  } else {
    return te;
  }
}

/** Resolves every member of a type list (an unresolvable member stays nil, so the list is not all singletons). */
export function xaeT12sResolveAll(xs: unknown, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT12sResolveAll(tail(xs), smap, tpset, cons(xaeT12sResolve(head(xs), smap, tpset, 32n), acc));
  }
}

/** Static type of a surface annotation in a declaration scope (`tpset` holds the header's type parameters). */
export function xaeT12sDeclSty(texpr: unknown, smap: unknown, tpset: unknown): unknown {
  return xaeT12sEtySty(texpr, smap, tpset);
}

/** Tail-recursively push reversed elements of XS onto STK with space separators for O(N) O(1)-stack formatting. */
// local
function xaeT12sFmtPushRev(rxs: unknown, stk: unknown): unknown {
  if ((!pairp(rxs))) {
    return stk;
  } else {
    const s1 = cons(cons(1n, head(rxs)), stk);
    const s2 = (pairp(tail(rxs)) ? cons(cons(0n, " "), s1) : s1);
    return xaeT12sFmtPushRev(tail(rxs), s2);
  }
}

/** Iterative O(N) chunk builder for `xae-t12s-fmt`: work items are `(0 . literal-str)` or `(1 . type-expr)`. */
// local
function xaeT12sFmtWork(stk: unknown, acc: unknown): string {
  if ((!pairp(stk))) {
    return bytesConcat(reverse(acc));
  } else {
    const item = head(stk);
    const rem = tail(stk);
    if ((head(item) === 0n)) {
      return xaeT12sFmtWork(rem, cons(tail(item), acc));
    } else {
      const t0 = tail(item);
      if (al_truthy(xaeT12QuoteTypeP(t0))) {
        return xaeT12sFmtWork(rem, cons(stringDowncase(xaeFormatSexp(head(tail(t0)))), cons("'", acc)));
      } else if (symbolp(t0)) {
        const s = (
          (t0 === null)
            ? "nil"
            : (() => {
              const d = stringDowncase(al_str(t0));
              if (al_equal(d, "!pure")) {
                return "()";
              } else {
                return d;
              }
            })()
        );
        return xaeT12sFmtWork(rem, cons(s, acc));
      } else if ((!(pairp(t0) && al_truthy(xaeCaseProperP(t0))))) {
        return xaeT12sFmtWork(rem, cons(stringDowncase(xaeFormatSexp(t0)), acc));
      } else if ((al_equal(xaeT12sHd(t0), "fn") &&
        (xaeProperListLenLoop(t0, 0n) === 4n) &&
        al_truthy(xaeT12sPureEffP(nth(3n, t0))))) {
        return xaeT12sFmtWork(xaeT12sFmtPushRev([nth(2n, t0), head(tail(t0)), head(t0)], cons(cons(0n, ")"), rem)), cons("(", acc));
      } else {
        return xaeT12sFmtWork(xaeT12sFmtPushRev(reverse(t0), cons(cons(0n, ")"), rem)), cons("(", acc));
      }
    }
  }
}

/** Space-separated display of a list of type expressions. */
export function xaeT12sFmtList(xs: unknown, acc: string): string {
  const joined = xaeT12sFmtWork(xaeT12sFmtPushRev(reverse(xs), null), null);
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return (acc + " " + joined);
  }
}

/** True for an effect clause that constrains nothing (`!pure` or `()`), which the compiler's display omits. */
export function xaeT12sPureEffP(x: unknown): boolean {
  return (al_bool((x === null)) || al_equal(xaeT12sNm(x), "!pure"));
}

/**
 * Compiler-style display of a type expression: lowercase names, `'s` singletons, `()` for a `!pure` effect
 * argument and no effect clause on a pure `fn` type, so diagnostics read like the compiler's.
 */
export function xaeT12sFmt(t0: unknown): string {
  return xaeT12sFmtWork([cons(1n, t0)], null);
}

/** Lazily format a `'bare` display slot (string or deferred `(vec . elem-ast)`). */
// local
function xaeT12sBareDisp(d: unknown): string {
  if (stringp(d)) {
    return d;
  } else {
    return ("(vec " + xaeT12sFmt(tail(d)) + ")");
  }
}

/** Lazily format a `'vn` element display slot (nil, string, or deferred `(raw . elem-ast)`). */
// local
function xaeT12sVnEdisp(d: unknown): unknown {
  if ((d === null)) {
    return null;
  } else if (stringp(d)) {
    return d;
  } else {
    return xaeT12sFmt(tail(d));
  }
}

/** Display of one length slot: a count, a rigid parameter name, or `_` for an unbound flexible one. */
export function xaeT12sLenDisp(l: unknown): string {
  if ((l === null)) {
    return "_";
  } else if (stringp(l)) {
    return l;
  } else {
    return al_str(l);
  }
}

/** Display of a length-indexed vector type with an explicit length slot. */
export function xaeT12sVnDisp(s: unknown, l: unknown): string {
  const ed = xaeT12sVnEdisp(al_at(s, 2n));
  if ((ed === null)) {
    return ("(" + al_at(s, 1n) + " " + xaeT12sLenDisp(l) + ")");
  } else {
    return ("(" + al_at(s, 1n) + " " + ed + " " + xaeT12sLenDisp(l) + ")");
  }
}

/** Display of a closed singleton member list: `'get` for one member, `(or 'get 'post)` for several. */
export function xaeT12sSymsDisp(ms: unknown): string {
  if ((tail(ms) === null)) {
    return ("'" + head(ms));
  } else {
    return ("(or" + xaeT12sSymsJoin(ms, "") + ")");
  }
}

/** Collect ` 'member` chunks in O(N) time for `xae-t12s-syms-join`. */
// local
function xaeT12sSymsParts(ms: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else {
    return xaeT12sSymsParts(tail(ms), cons(head(ms), cons(" '", acc)));
  }
}

/** Appends ` 'member` for every singleton member. */
export function xaeT12sSymsJoin(ms: unknown, acc: string): string {
  if ((!pairp(ms))) {
    return acc;
  } else {
    return (acc + bytesConcat(xaeT12sSymsParts(ms, null)));
  }
}

/** Compiler-style display of a static type record. */
export function xaeT12sDisp(s: unknown): string {
  const tg = xaeT12sTag(s);
  if (al_eq(tg, sym("sym"))) {
    return "sym";
  } else if (al_eq(tg, sym("syms"))) {
    return xaeT12sSymsDisp(al_at(s, 1n));
  } else if (al_eq(tg, sym("vn"))) {
    return xaeT12sVnDisp(s, al_at(s, 3n));
  } else if (al_eq(tg, sym("bare"))) {
    return xaeT12sBareDisp(al_at(s, 1n));
  } else if (al_eq(tg, sym("pid"))) {
    return ("(pid " + xaeT12sDisp(al_at(s, 1n)) + ")");
  } else if (al_eq(tg, sym("lst"))) {
    return ("(list " + xaeT12sDisp(al_at(s, 1n)) + ")");
  } else {
    return "any";
  }
}

/**
 * Display of the source type when it cannot flow into closed singleton members `tms`, or nil when it flows (or
 * is unknown): a plain `sym` never narrows to a singleton, and a set with an extra member is refused whole.
 */
export function xaeT12sSymBad(tms: unknown, s: unknown): unknown {
  const tg = xaeT12sTag(s);
  if (al_eq(tg, sym("sym"))) {
    return "sym";
  } else if ((al_eq(tg, sym("syms")) && (!(al_truthy(xaeT12sSubsetP(al_at(s, 1n), tms)))))) {
    return xaeT12sDisp(s);
  } else {
    return null;
  }
}

/**
 * Join of two branch types: equal types stay, two singleton sets form their union, a singleton set and `sym`
 * widen to `sym`, and two nominal effect types of one struct (or two function references) union their effect lower
 * bounds, as the compiler's covariant effect join does; every other pairing is unknown.
 */
export function xaeT12sJoin(a: unknown, b: unknown): unknown {
  const ta = xaeT12sTag(a);
  const tb = xaeT12sTag(b);
  if (((ta === null) || (tb === null))) {
    return null;
  } else if (al_equal(a, b)) {
    return a;
  } else if ((al_eq(ta, sym("bare")) &&
    al_eq(tb, sym("bare")) &&
    al_equal(al_at(a, 2n), al_at(b, 2n)) &&
    al_equal(xaeT12sBareDisp(al_at(a, 1n)), xaeT12sBareDisp(al_at(b, 1n))))) {
    return a;
  } else if ((al_eq(ta, sym("syms")) && al_eq(tb, sym("syms")))) {
    return [sym("syms"), xaeT12sUniq(append(al_at(a, 1n), al_at(b, 1n)), null)];
  } else if ((al_eq(ta, sym("syms")) && al_eq(tb, sym("sym")))) {
    return b;
  } else if ((al_eq(ta, sym("sym")) && al_eq(tb, sym("syms")))) {
    return a;
  } else if ((al_eq(ta, sym("nom")) && al_eq(tb, sym("nom")) && al_equal(al_at(a, 1n), al_at(b, 1n)))) {
    return [sym("nom"), al_at(a, 1n), xaeT12eUnion(al_at(a, 2n), al_at(b, 2n))];
  } else if ((al_eq(ta, sym("fnref")) && al_eq(tb, sym("fnref")))) {
    return [sym("fnref"), xaeT12eUnion(al_at(a, 1n), al_at(b, 1n))];
  } else {
    return null;
  }
}

/** True when a type mentions a header length parameter by name (as opposed to a literal count) anywhere. */
export function xaeT12sHasVarP(s: unknown): boolean {
  const tg = xaeT12sTag(s);
  if (al_eq(tg, sym("vn"))) {
    return stringp(al_at(s, 3n));
  } else if ((al_eq(tg, sym("pid")) || al_eq(tg, sym("lst")))) {
    return xaeT12sHasVarP(al_at(s, 1n));
  } else {
    return null;
  }
}

/**
 * Length-mismatch clause the compiler appends to an argument error (`length mismatch: n vs 2` when a rigid
 * parameter is involved, `vector length mismatch: expected 2, got 3` for two counts).
 */
export function xaeT12sLenMsg(want: unknown, got: unknown): string {
  if ((stringp(want) || stringp(got))) {
    return ("length mismatch: " + xaeT12sLenDisp(want) + " vs " + xaeT12sLenDisp(got));
  } else {
    return ("vector length mismatch: expected " + xaeT12sLenDisp(want) + ", got " + xaeT12sLenDisp(got));
  }
}

/**
 * Flow of one argument type `s` into length-indexed parameter `p` under the call's flexible length bindings.
 * Returns (values error-text-or-nil bindings): an unindexed vector of the same kind is refused, and a length
 * that disagrees with the parameter's literal or already-bound flexible length is a mismatch.
 */
export function xaeT12sVnArg(p: unknown, s: unknown, binds: unknown): unknown {
  const tg = xaeT12sTag(s);
  const pl = al_at(p, 3n);
  if ((al_eq(tg, sym("bare")) && al_equal(al_at(s, 2n), al_at(p, 1n)))) {
    return [("expected " + xaeT12sVnDisp(p, (stringp(pl) ? (binds.get(pl) ?? null) : pl)) + ", got " + xaeT12sBareDisp(al_at(s, 1n))), binds];
  } else if ((al_eq(tg, sym("vn")) && al_equal(al_at(s, 1n), al_at(p, 1n)))) {
    const cur = (stringp(pl) ? (binds.get(pl) ?? null) : pl);
    const sl = al_at(s, 3n);
    if ((cur === null)) {
      return [null, mapPut(binds, pl, sl)];
    } else if (al_equal(cur, sl)) {
      return [null, binds];
    } else {
      return [("expected " + xaeT12sVnDisp(p, cur) + ", got " + xaeT12sDisp(s) + "; " + xaeT12sLenMsg(cur, sl)), binds];
    }
  } else {
    return [null, binds];
  }
}

/**
 * Error text when a returned type `s` cannot flow into declared return type `r`, else nil. Inside its own
 * definition a length parameter is rigid, so only the identical length (or count) is accepted.
 */
export function xaeT12sRetBad(r: unknown, s: unknown): unknown {
  const tr = xaeT12sTag(r);
  const ts = xaeT12sTag(s);
  if (al_eq(tr, sym("syms"))) {
    const bad = xaeT12sSymBad(al_at(r, 1n), s);
    if ((bad === null)) {
      return null;
    } else {
      return ("expected " + xaeT12sDisp(r) + ", got " + bad);
    }
  } else if ((!(al_eq(tr, sym("vn"))))) {
    return null;
  } else if ((al_eq(ts, sym("bare")) && al_equal(al_at(s, 2n), al_at(r, 1n)))) {
    return ("expected " + xaeT12sDisp(r) + ", got " + xaeT12sBareDisp(al_at(s, 1n)));
  } else if ((al_eq(ts, sym("vn")) &&
    al_equal(al_at(s, 1n), al_at(r, 1n)) &&
    (!(al_equal(al_at(s, 3n), al_at(r, 3n)))))) {
    return ("expected " + xaeT12sDisp(r) + ", got " + xaeT12sDisp(s));
  } else {
    return null;
  }
}

/**
 * True when a parameter list is not a fixed positional list (an `&rest`-style marker or a dotted tail), so
 * positional argument checks are skipped for it.
 */
export function xaeT12sVariadicP(ps: unknown): boolean {
  if ((ps === null)) {
    return null;
  } else if ((!pairp(ps))) {
    return true;
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    (al_len(al_str(head(ps))) > 0n) &&
    (al_at(al_str(head(ps)), 0n) === 38n))) {
    return true;
  } else {
    return xaeT12sVariadicP(tail(ps));
  }
}

/** Static types of a parameter list's annotations in positional order (nil for an untyped parameter). */
export function xaeT12sParamStys(ps: unknown, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaeT12sParamStys(tail(ps), smap, tpset, cons(((pairp(p) && pairp(tail(p))) ? xaeT12sDeclSty(head(tail(p)), smap, tpset) : null), acc));
  }
}

/** Declared return annotation following `->` at the head of a definition tail, or nil. */
export function xaeT12sRetTexpr(rest: unknown): unknown {
  if ((pairp(rest) && al_equal(xaeT12sNm(head(rest)), "->") && pairp(tail(rest)))) {
    return head(tail(rest));
  } else {
    return null;
  }
}

/**
 * Static type of a declared return annotation. The evaluator reads a 2-element `(T pred)` whose second element
 * is a predicate (it mentions `result` or has a predicate head) as a return contract, not a type application,
 * so such an annotation is left unknown here; nil when absent.
 */
export function xaeT12sRetSty(rt: unknown, smap: unknown, tpset: unknown): unknown {
  if (((rt === null) || al_truthy(xaeT12sRetContractP(rt)))) {
    return null;
  } else {
    return xaeT12sDeclSty(rt, smap, tpset);
  }
}

/** True for a 2-element return annotation the evaluator reads as a `(T pred)` return contract. */
export function xaeT12sRetContractP(rt: unknown): boolean {
  return (
    pairp(rt)
      ? (
        (xaeProperListLenLoop(rt, 0n) === 2n)
          ? (
            al_equal(xaeT12sNm(head(tail(rt))), "result")
              ? true
              : (
                pairp(head(tail(rt)))
                  ? al_or(xaeRetMentionsResultP(head(tail(rt))), () => xaeRetPredHeadP(head(tail(rt))))
                  : null
              )
          )
          : null
      )
      : null
  );
}

/**
 * Signature record #(tpset param-types return-type arity raw-param-annotations) of one top-level definition, or
 * `dup` for a definition whose parameter list is not positional.
 */
export function xaeT12sSig(f: unknown, smap: unknown): unknown {
  const hinfo = xaeParseFnHdr(head(tail(f)));
  const tpset = al_at(hinfo, 2n);
  const ps = nth(2n, f);
  const rt = xaeT12sRetTexpr(tail(tail(tail(f))));
  if (al_truthy(xaeT12sVariadicP(ps))) {
    return sym("dup");
  } else {
    return [
      tpset,
      xaeT12sParamStys(ps, smap, tpset, null),
      xaeT12sRetSty(rt, smap, tpset),
      xaeProperListLenLoop(ps, 0n),
      xaeT12RawParamTys(ps, null)
    ];
  }
}

/** True for the four function definition heads. */
export function xaeT12sDefHeadP(hn: unknown): boolean {
  return (
    al_equal(hn, "def") ||
    (al_equal(hn, "def-") || (al_equal(hn, "defun") || al_equal(hn, "defun-local")))
  );
}

/** Name a definition form binds, or nil when its header is malformed. */
export function xaeT12sDefName(f: unknown): unknown {
  if ((pairp(tail(f)) && pairp(tail(tail(f))))) {
    const h = head(tail(f));
    if (al_truthy(xaeT12sNm(h))) {
      return xaeT12sNm(h);
    } else if (pairp(h)) {
      return xaeT12sNm(head(h));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Counts every definition name anywhere in the program (nested bodies, `impl` blocks and data included), so a
 * name bound more than once is never checked against one of its signatures.
 */
export function xaeT12sCountDefs(stk: unknown, acc: unknown): unknown {
  if ((!pairp(stk))) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaeT12sCountDefs(rem, acc);
    } else if ((al_truthy(xaeT12sDefHeadP(xaeT12sHd(x))) && (!(xaeT12sDefName(x) === null)))) {
      const nm = xaeT12sDefName(x);
      return xaeT12sCountDefs(cons(tail(x), rem), mapPut(acc, nm, al_wrap((1n + al_map_get_or(acc, nm, 0n)))));
    } else if ((al_equal(xaeT12sHd(x), "data") && pairp(tail(x)))) {
      return xaeT12sCountDefs(rem, xaeT12sCountVariants(tail(tail(x)), acc));
    } else {
      return xaeT12sCountDefs(cons(head(x), cons(tail(x), rem)), acc);
    }
  }
}

/**
 * Counts the constructor name of every variant of a `data` form like a definition, so a struct constructor
 * signature never stands in for a same-named ADT constructor.
 */
export function xaeT12sCountVariants(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else {
    const nm = (pairp(head(vs)) ? xaeT12sNm(head(head(vs))) : xaeT12sNm(head(vs)));
    return xaeT12sCountVariants(tail(vs), ((nm === null) ? acc : mapPut(acc, nm, al_wrap((1n + al_map_get_or(acc, nm, 0n))))));
  }
}

/** Collects the signature of every top-level definition (inside `progn`, `module` and `__xa_mod_top` wrappers). */
export function xaeT12sCollect(forms: unknown, smap: unknown, counts: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const hn = xaeT12sHd(f);
    if (((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xaeCaseProperP(f)))) {
      return xaeT12sCollect(tail(forms), smap, counts, xaeT12sCollect(tail(f), smap, counts, acc));
    } else if ((al_equal(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0n) >= 3n))) {
      return xaeT12sCollect(tail(forms), smap, counts, xaeT12sCollect([nth(2n, f)], smap, counts, acc));
    } else if ((al_truthy(xaeT12sDefHeadP(hn)) && (!(xaeT12sDefName(f) === null)))) {
      const nm = xaeT12sDefName(f);
      return xaeT12sCollect(tail(forms), smap, counts, mapPut(acc, nm, ((al_map_get_or(counts, nm, 0n) > 1n) ? sym("dup") : xaeT12sSig(f, smap))));
    } else {
      return xaeT12sCollect(tail(forms), smap, counts, acc);
    }
  }
}

/** Context record: #(enclosing-function-name-or-nil tpset fsigs smap def-counts effmap). A nil name (top-level code) disables checks. */
export function xaeT12sCxFn(cx: unknown): unknown {
  return al_at(cx, 0n);
}

/** Header type parameters in scope. */
export function xaeT12sCxTps(cx: unknown): unknown {
  return al_at(cx, 1n);
}

/** Collected top-level signatures. */
export function xaeT12sCxSigs(cx: unknown): unknown {
  return al_at(cx, 2n);
}

/** Declaration map for alias expansion. */
export function xaeT12sCxSmap(cx: unknown): unknown {
  return al_at(cx, 3n);
}

/** Definition name -> number of definitions of that name anywhere in the program. */
export function xaeT12sCxCounts(cx: unknown): unknown {
  return al_at(cx, 4n);
}

/** Top-level function name -> lower bound on the effects its body performs (`xa_eval_t12e.aln`). */
export function xaeT12sCxEffmap(cx: unknown): unknown {
  return al_at(cx, 5n);
}

/** Usable signature of an unshadowed call head with `argc` arguments, or nil. */
export function xaeT12sCallSig(hn: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  if (env.has(hn)) {
    return null;
  } else {
    const sig = (xaeT12sCxSigs(cx).get(hn) ?? null);
    if ((vecp(sig) && (al_at(sig, 3n) === xaeProperListLenLoop(args, 0n)))) {
      return sig;
    } else {
      return null;
    }
  }
}

/** True when an unshadowed builtin head is in effect: no local binding and no user definition of that name. */
export function xaeT12sBiP(hn: unknown, env: unknown, cx: unknown): boolean {
  return (al_bool((!env.has(hn))) && al_bool((!xaeT12sCxSigs(cx).has(hn))));
}

/**
 * Element count of a literal list argument (`nil`, `'(...)`, an unshadowed `(list ...)`), mirroring the
 * compiler's `xa-gtyp-lit-list-len`, or nil.
 */
export function xaeT12sLitListLen(x: unknown, env: unknown, cx: unknown): unknown {
  if ((x === null)) {
    return 0n;
  } else if ((!pairp(x))) {
    return null;
  } else if (al_truthy(xaeT12QuoteTypeP(x))) {
    const q = head(tail(x));
    if ((q === null)) {
      return 0n;
    } else if ((pairp(q) && al_truthy(xaeCaseProperP(q)))) {
      return xaeProperListLenLoop(q, 0n);
    } else {
      return null;
    }
  } else if ((al_equal(xaeT12sHd(x), "list") &&
    al_truthy(xaeCaseProperP(x)) &&
    al_truthy(xaeT12sBiP("list", env, cx)))) {
    return xaeProperListLenLoop(tail(x), 0n);
  } else {
    return null;
  }
}

/** Packed kind constructed by a 1-argument `<kind>-from-list`, or nil. */
export function xaeT12sFromlistKind(hn: string): unknown {
  const n = al_len(hn);
  if (((n > 10n) &&
    al_equal(al_sub(hn, al_wrap((n - 10n)), n), "-from-list") &&
    al_truthy(xaeTypedVecHeadP(al_sub(hn, 0n, al_wrap((n - 10n))))))) {
    return al_sub(hn, 0n, al_wrap((n - 10n)));
  } else {
    return null;
  }
}

/** Packed kind constructed by a 2-argument `<kind>-make`, or nil. */
export function xaeT12sMakeKind(hn: string): unknown {
  const n = al_len(hn);
  if (((n > 5n) &&
    al_equal(al_sub(hn, al_wrap((n - 5n)), n), "-make") &&
    al_truthy(xaeTypedVecHeadP(al_sub(hn, 0n, al_wrap((n - 5n))))))) {
    return al_sub(hn, 0n, al_wrap((n - 5n)));
  } else {
    return null;
  }
}

/** Packed kind of a length-preserving elementwise builtin, whose result has its first argument's length. */
export function xaeT12sKeeplenKind(hn: string): unknown {
  if ((al_equal(hn, "f64-vec-add") || al_equal(hn, "f64-vec-mul") || al_equal(hn, "f64-vec-scale"))) {
    return "f64-vec";
  } else if ((al_equal(hn, "f32-vec-add") || al_equal(hn, "f32-vec-scale"))) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-add")) {
    return "i32-vec";
  } else {
    return null;
  }
}

/**
 * Type of a packed-vector builtin result: a literal length infers `(kind N)`, a non-literal one the unindexed
 * kind, and an elementwise op keeps its first argument's length; nil for every other call.
 */
export function xaeT12sPackedSty(hn: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  const n = xaeProperListLenLoop(args, 0n);
  const fk = xaeT12sFromlistKind(hn);
  const mk = xaeT12sMakeKind(hn);
  const kk = xaeT12sKeeplenKind(hn);
  if (((!(fk === null)) && (n === 1n))) {
    const l = xaeT12sLitListLen(head(args), env, cx);
    if (((!(l === null)) && (l <= 1048576n))) {
      return [sym("vn"), fk, null, l];
    } else {
      return [sym("bare"), fk, fk];
    }
  } else if (((!(mk === null)) && (n === 2n))) {
    const l = head(args);
    if ((numberp(l) && (!f64p(l)) && (l >= 0n) && (l <= 1048576n))) {
      return [sym("vn"), mk, null, l];
    } else if (al_truthy(xaeT21MaybeLenExprP(l))) {
      return null;
    } else {
      return [sym("bare"), mk, mk];
    }
  } else if (((!(kk === null)) && (n === 2n))) {
    const s0 = xaeT12sSty(head(args), env, cx);
    if ((al_eq(xaeT12sTag(s0), sym("vn")) && al_equal(al_at(s0, 1n), kk))) {
      return [sym("vn"), kk, null, al_at(s0, 3n)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Flexible length bindings a call establishes, ignoring mismatches (the walker reports those). */
export function xaeT12sCallBinds(pstys: unknown, args: unknown, env: unknown, cx: unknown, binds: unknown): unknown {
  if (((!pairp(pstys)) || (!pairp(args)))) {
    return binds;
  } else {
    const p = head(pstys);
    if (al_eq(xaeT12sTag(p), sym("vn"))) {
      const [_err, b2] = xaeT12sVnArg(p, xaeT12sSty(head(args), env, cx), binds);
      return xaeT12sCallBinds(tail(pstys), tail(args), env, cx, b2);
    } else {
      return xaeT12sCallBinds(tail(pstys), tail(args), env, cx, binds);
    }
  }
}

/**
 * Result type of a call to a user definition: its declared return type, with a returned length parameter
 * resolved through the call's bindings; a type that still mentions a parameter is unknown, and so is a declared
 * `any` result (the compiler types such a call from the definition's body, not as gradual `any`).
 */
export function xaeT12sCallRet(sig: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  const r = al_at(sig, 2n);
  if (al_eq(xaeT12sTag(r), sym("any"))) {
    return null;
  } else if ((!al_truthy(xaeT12sHasVarP(r)))) {
    return r;
  } else if ((al_eq(xaeT12sTag(r), sym("vn")) && stringp(al_at(r, 3n)))) {
    const l = ((xaeT12sCallBinds(al_at(sig, 1n), args, env, cx, new Map())).get(al_at(r, 3n)) ?? null);
    if ((l === null)) {
      return null;
    } else {
      return [sym("vn"), al_at(r, 1n), al_at(r, 2n), l];
    }
  } else {
    return null;
  }
}

/**
 * Common element type of a homogeneous `(list ...)` literal, or nil when any element differs or is unknown: the
 * compiler keeps a heterogeneous literal's element types positionally, so `car` of one is its FIRST element's
 * type, never a join of all of them.
 */
export function xaeT12sJoinAll(xs: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else if (al_equal(acc, xaeT12sSty(head(xs), env, cx))) {
    return xaeT12sJoinAll(tail(xs), env, cx, acc);
  } else {
    return null;
  }
}

/** Last element of a non-empty proper list. */
export function xaeT12sLast(xs: unknown): unknown {
  if (pairp(tail(xs))) {
    return xaeT12sLast(tail(xs));
  } else {
    return head(xs);
  }
}

/** Static type of a compound expression with an unshadowed symbol head. */
export function xaeT12sStyForm(hn: string, args: unknown, env: unknown, cx: unknown): unknown {
  const sig = xaeT12sCallSig(hn, args, env, cx);
  if ((!(sig === null))) {
    return xaeT12sCallRet(sig, args, env, cx);
  } else if (xaeT12sCxSigs(cx).has(hn)) {
    return null;
  } else if (al_equal(hn, "if")) {
    if ((pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
      return xaeT12sJoin(xaeT12sSty(head(tail(args)), xaeT12sNarrow(head(args), true, env, cx), cx), xaeT12sSty(nth(2n, args), xaeT12sNarrow(head(args), null, env, cx), cx));
    } else {
      return null;
    }
  } else if (al_equal(hn, "progn")) {
    if (pairp(args)) {
      return xaeT12sSty(xaeT12sLast(args), env, cx);
    } else {
      return null;
    }
  } else if (al_equal(hn, "cond")) {
    return xaeT12sCondSty(args, env, cx, null);
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      return xaeT12sSty(xaeT12sLast(tail(args)), xaeT12sLetEnv(hn, head(args), env, cx), cx);
    } else {
      return null;
    }
  } else if ((al_equal(hn, "list") && pairp(args))) {
    const l = xaeT12sWrap(sym("lst"), xaeT12sJoinAll(tail(args), env, cx, xaeT12sSty(head(args), env, cx)));
    if ((l === null)) {
      return xaeT12eLitSty(hn, args, env, cx);
    } else {
      return l;
    }
  } else if ((al_equal(hn, "car") && pairp(args) && (tail(args) === null))) {
    const s = xaeT12sSty(head(args), env, cx);
    if (al_eq(xaeT12sTag(s), sym("lst"))) {
      return al_at(s, 1n);
    } else {
      return null;
    }
  } else if (al_equal(hn, "lambda")) {
    return xaeT12eLambdaSty(args, env, cx);
  } else if (al_equal(hn, "vec")) {
    return xaeT12eLitSty(hn, args, env, cx);
  } else {
    const c = xaeT12eCtorSty(hn, args, env, cx);
    if ((c === null)) {
      return xaeT12sPackedSty(hn, args, env, cx);
    } else {
      return c;
    }
  }
}

/** True for a `cond` test that always holds: an unshadowed `t` or `else`, or a number or string literal. */
export function xaeT12sUncondP(c: unknown, env: unknown): boolean {
  return (
    numberp(c) ||
    (
      stringp(c) ||
      (
        (al_eq(c, true) || (al_equal(xaeT12sNm(c), "t") || al_equal(xaeT12sNm(c), "else"))) &&
        al_bool((!env.has(xaeT12sNm(c))))
      )
    )
  );
}

/**
 * Join of the returned arms of a `cond` up to its first unconditional clause, narrowing each arm by its test and
 * later arms by the negation of earlier ones; unknown when no unconditional clause ends it (the value may be nil).
 */
export function xaeT12sCondSty(cls: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else if ((!(pairp(head(cls)) && pairp(tail(head(cls)))))) {
    return null;
  } else {
    const cl = head(cls);
    const s = xaeT12sSty(xaeT12sLast(tail(cl)), xaeT12sNarrow(head(cl), true, env, cx), cx);
    const j = ((acc === null) ? s : xaeT12sJoin(acc, s));
    if ((j === null)) {
      return null;
    } else if (al_truthy(xaeT12sUncondP(head(cl), env))) {
      return j;
    } else {
      return xaeT12sCondSty(tail(cls), xaeT12sNarrow(head(cl), null, env, cx), cx, j);
    }
  }
}

/** Static type of an expression under scope `env` (lowercase name -> type or nil), or nil when unknown. */
export function xaeT12sSty(e: unknown, env: unknown, cx: unknown): unknown {
  if (symbolp(e)) {
    if ((e === null)) {
      return null;
    } else if (env.has(stringDowncase(al_str(e)))) {
      return (env.get(stringDowncase(al_str(e))) ?? null);
    } else {
      return xaeT12eSymSty(stringDowncase(al_str(e)), cx);
    }
  } else if ((!pairp(e))) {
    return null;
  } else if ((al_truthy(xaeT12QuoteTypeP(e)) && (!env.has("quote")))) {
    const s = xaeT12SingletonName(e);
    if ((s === null)) {
      return null;
    } else {
      return [sym("syms"), [s]];
    }
  } else {
    const hn = xaeT12sHd(e);
    if (((hn === null) || env.has(hn))) {
      return null;
    } else {
      return xaeT12sStyForm(hn, tail(e), env, cx);
    }
  }
}

/**
 * Forgets the static type of every scoped name an expression mentions (names it never binds are left alone),
 * the conservative fallback for a test this audit does not model: the compiler may narrow those names there.
 */
export function xaeT12sDropMentioned(stk: unknown, env: unknown): unknown {
  if (((!pairp(stk)) || (al_len(env) === 0n))) {
    return env;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const k = xaeT12sNm(x);
      return xaeT12sDropMentioned(rem, (((!(k === null)) && (!((env.get(k) ?? null) === null))) ? mapPut(env, k, null) : env));
    } else if (pairp(x)) {
      return xaeT12sDropMentioned(cons(head(x), cons(tail(x), rem)), env);
    } else if (vecp(x)) {
      return xaeT12sDropMentioned(append(xaeVecToList(x, 0n, al_len(x), null), rem), env);
    } else {
      return xaeT12sDropMentioned(rem, env);
    }
  }
}

/**
 * Marks a scope as possibly unreachable: the compiler may prove a branch dead (its narrowed local becomes the
 * bottom type) and then accepts anything there, so every check under a marked scope is skipped. The key is a
 * string no source symbol can spell.
 */
export function xaeT12sDead(env: unknown): unknown {
  return mapPut(env, " dead", true);
}

/** True when a scope is marked possibly unreachable. */
export function xaeT12sDeadP(env: unknown): boolean {
  return al_bool(env.has(" dead"));
}

/** True when an expression mentions any name bound in the local scope (a parameter or binder of any type). */
export function xaeT12sMentionsLocalP(stk: unknown, env: unknown): boolean {
  if (((!pairp(stk)) || (al_len(env) === 0n))) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (((!(x === null)) && env.has(stringDowncase(al_str(x))))) {
        return true;
      } else {
        return xaeT12sMentionsLocalP(rem, env);
      }
    } else if (pairp(x)) {
      return xaeT12sMentionsLocalP(cons(head(x), cons(tail(x), rem)), env);
    } else if (vecp(x)) {
      return xaeT12sMentionsLocalP(append(xaeVecToList(x, 0n, al_len(x), null), rem), env);
    } else {
      return xaeT12sMentionsLocalP(rem, env);
    }
  }
}

/**
 * Narrowing of a local through `(eq x 's)` / `(equal x 's)`, mirroring the compiler's `xa-sym-narrow-eq`: the
 * true branch keeps only `'s`, the false branch drops it from a closed set, and a plain `sym` becomes `'s` on the
 * true branch only. A branch the test proves unreachable is marked dead, as is either branch of a test on a local
 * whose type this audit does not track (a nullable or otherwise unmodeled closed set may make it dead).
 */
export function xaeT12sNarrowEq(c: unknown, pol: boolean, env: unknown): unknown {
  const pr = xaeT12EqPair(tail(c));
  if ((pr === null)) {
    if (al_truthy(xaeT12sMentionsLocalP([c], env))) {
      return xaeT12sDead(env);
    } else {
      return env;
    }
  } else if ((!env.has(head(pr)))) {
    return env;
  } else {
    const k = head(pr);
    const nm = tail(pr);
    const ty = (env.get(k) ?? null);
    const tg = xaeT12sTag(ty);
    if ((ty === null)) {
      return xaeT12sDead(env);
    } else if (al_eq(tg, sym("sym"))) {
      if (al_truthy(pol)) {
        return mapPut(env, k, [sym("syms"), [nm]]);
      } else {
        return env;
      }
    } else if ((al_eq(tg, sym("syms")) && al_truthy(pol))) {
      if (al_truthy(xaeT12MemP(nm, al_at(ty, 1n)))) {
        return mapPut(env, k, [sym("syms"), [nm]]);
      } else {
        return xaeT12sDead(env);
      }
    } else if (al_eq(tg, sym("syms"))) {
      const rest = xaeT12DropMem(nm, al_at(ty, 1n), null);
      if ((rest === null)) {
        return xaeT12sDead(env);
      } else {
        return mapPut(env, k, [sym("syms"), rest]);
      }
    } else {
      return mapPut(env, k, null);
    }
  }
}

/** Comparison builtins: their result says nothing about any argument's type, so the compiler never narrows on them. */
export function xaeT12sCmpHeadP(hn: string): boolean {
  return (
    al_equal(hn, "<") ||
    (
      al_equal(hn, ">") ||
      (
        al_equal(hn, "<=") ||
        (
          al_equal(hn, ">=") ||
          (
            al_equal(hn, "=") ||
            (
              al_equal(hn, "fx<") ||
              (
                al_equal(hn, "fx>") ||
                (
                  al_equal(hn, "fx<=") ||
                  (
                    al_equal(hn, "fx>=") ||
                    (
                      al_equal(hn, "fx=") ||
                      (
                        al_equal(hn, "f64<") ||
                        (
                          al_equal(hn, "f64>") ||
                          (al_equal(hn, "f64<=") || (al_equal(hn, "f64>=") || al_equal(hn, "f64=")))
                        )
                      )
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
 * True for a test the compiler cannot narrow on: a comparison, or a call to a local or user-defined function
 * (only builtin type predicates, `null`, equality and generated struct/ADT predicates narrow).
 */
export function xaeT12sInertTestP(hn: string, env: unknown, cx: unknown): boolean {
  return (env.has(hn) ? true : (xaeT12sCxSigs(cx).has(hn) ? true : xaeT12sCmpHeadP(hn)));
}

/** Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists. */
// local
function xaeT12sRevPrefix(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return acc;
  } else {
    return xaeT12sRevPrefix(tail(cs), cons(head(cs), acc));
  }
}

/** Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`. */
// local
function xaeT12sPushPol(rcs: unknown, pol: boolean, stk: unknown): unknown {
  if ((rcs === null)) {
    return stk;
  } else {
    return xaeT12sPushPol(tail(rcs), pol, cons(cons(head(rcs), pol), stk));
  }
}

/** Explicit-stack worker narrowing a branch scope across `eq`/`equal`, `not`, `and`, `or`, and inert/constant tests. */
// local
function xaeT12sNarrowWork(stk: unknown, env: unknown, cx: unknown): unknown {
  if (((stk === null) || al_truthy(xaeT12sDeadP(env)))) {
    return env;
  } else {
    const c = head(head(stk));
    const pol = tail(head(stk));
    const rest = tail(stk);
    const hn = xaeT12sHd(c);
    if ((c === null)) {
      return xaeT12sNarrowWork(rest, (al_truthy(pol) ? xaeT12sDead(env) : env), cx);
    } else if (symbolp(c)) {
      return xaeT12sNarrowWork(rest, (env.has(stringDowncase(al_str(c))) ? xaeT12sDropMentioned([c], env) : (al_truthy(pol) ? env : xaeT12sDead(env))), cx);
    } else if ((!pairp(c))) {
      return xaeT12sNarrowWork(rest, (al_truthy(pol) ? env : xaeT12sDead(env)), cx);
    } else if ((hn === null)) {
      return xaeT12sNarrowWork(rest, xaeT12sDead(env), cx);
    } else if (al_truthy(xaeT12sInertTestP(hn, env, cx))) {
      return xaeT12sNarrowWork(rest, xaeT12sDropMentioned([c], env), cx);
    } else if ((al_equal(hn, "eq") || al_equal(hn, "equal"))) {
      return xaeT12sNarrowWork(rest, xaeT12sNarrowEq(c, pol, env), cx);
    } else if ((al_equal(hn, "not") && pairp(tail(c)) && (tail(tail(c)) === null))) {
      return xaeT12sNarrowWork(cons(cons(head(tail(c)), al_bool((!al_truthy(pol)))), rest), env, cx);
    } else if ((al_equal(hn, "and") && al_truthy(pol))) {
      return xaeT12sNarrowWork(xaeT12sPushPol(xaeT12sRevPrefix(tail(c), null), true, rest), env, cx);
    } else if ((al_equal(hn, "or") && (!al_truthy(pol)))) {
      return xaeT12sNarrowWork(xaeT12sPushPol(xaeT12sRevPrefix(tail(c), null), null, rest), env, cx);
    } else if (al_truthy(xaeT12sMentionsLocalP([c], env))) {
      return xaeT12sNarrowWork(rest, xaeT12sDead(env), cx);
    } else {
      return xaeT12sNarrowWork(rest, env, cx);
    }
  }
}

/**
 * Scope of one branch of a test. `eq`/`equal` against a quoted symbol, `not`, a conjunction on its true branch
 * and a disjunction on its false branch are modeled; an inert test forgets the names it mentions; any other test
 * (a type predicate, `null`, a struct predicate, ...) that mentions a local may prove the branch dead, so the
 * branch is marked dead. A constant test marks its never-taken branch dead.
 */
export function xaeT12sNarrow(c: unknown, pol: boolean, env: unknown, cx: unknown): unknown {
  if (al_truthy(xaeT12sDeadP(env))) {
    return env;
  } else {
    return xaeT12sNarrowWork([cons(c, pol)], env, cx);
  }
}

/** Binds one parameter or typed binder: a bare name is unknown, `(x T ...)` takes its declared type. */
export function xaeT12sBindParam(p: unknown, env: unknown, cx: unknown): unknown {
  if (al_truthy(xaeT12sNm(p))) {
    return mapPut(env, xaeT12sNm(p), null);
  } else if ((pairp(p) && al_truthy(xaeT12sNm(head(p))) && pairp(tail(p)))) {
    return mapPut(env, xaeT12sNm(head(p)), xaeT12sDeclSty(head(tail(p)), xaeT12sCxSmap(cx), xaeT12sCxTps(cx)));
  } else {
    return env;
  }
}

/**
 * Scope of a definition's parameters: as `xae-t12s-bind-params`, except that a parameter of a positional parameter
 * list that is untyped or declared `any` is gradual `any` (the compiler types it so; a `let` binder or a return
 * annotated `any` keeps its initializer's type instead), which the effect-claim checks rely on.
 */
export function xaeT12sBindDefParams(ps: unknown, env: unknown, cx: unknown): unknown {
  if (al_truthy(xaeT12sVariadicP(ps))) {
    return xaeT12sBindParams(ps, env, cx);
  } else {
    return xaeT12sBindDefLoop(ps, env, cx);
  }
}

/** Worker of `xae-t12s-bind-def-params`. */
export function xaeT12sBindDefLoop(ps: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else if (al_truthy(xaeT12sNm(head(ps)))) {
    return xaeT12sBindDefLoop(tail(ps), mapPut(env, xaeT12sNm(head(ps)), [sym("any")]), cx);
  } else if ((pairp(head(ps)) &&
    al_truthy(xaeT12sNm(head(head(ps)))) &&
    pairp(tail(head(ps))) &&
    al_equal(xaeT12sNm(xaeT12sResolve(head(tail(head(ps))), xaeT12sCxSmap(cx), xaeT12sCxTps(cx), 32n)), "any"))) {
    return xaeT12sBindDefLoop(tail(ps), mapPut(env, xaeT12sNm(head(head(ps))), [sym("any")]), cx);
  } else {
    return xaeT12sBindDefLoop(tail(ps), xaeT12sBindParam(head(ps), env, cx), cx);
  }
}

/** Extends a scope with every entry of a parameter or binder list. */
export function xaeT12sBindParams(ps: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    return xaeT12sBindParams(tail(ps), xaeT12sBindParam(head(ps), env, cx), cx);
  }
}

/**
 * Type one `let` / `let*` binding gives its name: the declared type when annotated, else the initializer's
 * inferred type (the compiler infers an unannotated `let` binder from its initializer).
 */
export function xaeT12sBndTy(b: unknown, ienv: unknown, cx: unknown): unknown {
  const lhs = head(b);
  if (pairp(lhs)) {
    if (pairp(tail(lhs))) {
      return xaeT12sDeclSty(head(tail(lhs)), xaeT12sCxSmap(cx), xaeT12sCxTps(cx));
    } else {
      return null;
    }
  } else if (pairp(tail(b))) {
    return xaeT12sSty(head(tail(b)), ienv, cx);
  } else {
    return null;
  }
}

/** Name a `let` binding introduces, or nil. */
export function xaeT12sBndName(b: unknown): unknown {
  if ((!pairp(b))) {
    return xaeT12sNm(b);
  } else if (pairp(head(b))) {
    return xaeT12sNm(head(head(b)));
  } else {
    return xaeT12sNm(head(b));
  }
}

/** Scope after a `let` (parallel: initializers see `env0`) or `let*` (sequential) binding list. */
export function xaeT12sLetEnv(hn: unknown, bnds: unknown, env: unknown, cx: unknown): unknown {
  return xaeT12sLetEnvLoop(al_equal(hn, "let*"), bnds, env, env, cx);
}

/** Accumulates `let` / `let*` bindings into `env`, typing each initializer in `env0` or the growing scope. */
export function xaeT12sLetEnvLoop(seq: boolean, bnds: unknown, env0: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(bnds))) {
    return env;
  } else {
    const b = head(bnds);
    const nm = xaeT12sBndName(b);
    return xaeT12sLetEnvLoop(seq, tail(bnds), env0, (
      (nm === null)
        ? env
        : mapPut(env, nm, (pairp(b) ? xaeT12sBndTy(b, (al_truthy(seq) ? env : env0), cx) : null))
    ), cx);
  }
}

/**
 * Binds every symbol of a `match` pattern as an unknown local, so a pattern variable never resolves to an outer
 * binding or a top-level definition of the same name.
 */
export function xaeT12sBindAllSyms(stk: unknown, env: unknown): unknown {
  if ((!pairp(stk))) {
    return env;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      return xaeT12sBindAllSyms(rem, ((x === null) ? env : mapPut(env, stringDowncase(al_str(x)), null)));
    } else if (pairp(x)) {
      return xaeT12sBindAllSyms(cons(head(x), cons(tail(x), rem)), env);
    } else if (vecp(x)) {
      return xaeT12sBindAllSyms(append(xaeVecToList(x, 0n, al_len(x), null), rem), env);
    } else {
      return xaeT12sBindAllSyms(rem, env);
    }
  }
}

/** Raises the compiler's `Type error in <fn>: <what>` diagnostic. */
export function xaeT12sFail(cx: unknown, what: string): unknown {
  return xaeRaise(("Type error in " + xaeT12sCxFn(cx) + ": " + what));
}

/**
 * Checks each argument of a call to a user definition against its parameter's singleton or length-indexed
 * type, threading the call's flexible length bindings left to right, and against its effect claims.
 */
export function xaeT12sChkArgs(callee: unknown, pstys: unknown, ptes: unknown, tps: unknown, args: unknown, env: unknown, cx: unknown, binds: unknown): unknown {
  if (((!pairp(pstys)) || (!pairp(args)))) {
    return true;
  } else {
    const p = head(pstys);
    const tg = xaeT12sTag(p);
    const s = xaeT12sSty(head(args), env, cx);
    if (al_eq(tg, sym("syms"))) {
      const bad = xaeT12sSymBad(al_at(p, 1n), s);
      if ((bad === null)) {
        xaeT12eChkArg(callee, (pairp(ptes) ? head(ptes) : null), tps, s, cx);
        return xaeT12sChkArgs(callee, tail(pstys), (pairp(ptes) ? tail(ptes) : null), tps, tail(args), env, cx, binds);
      } else {
        return xaeT12sFail(cx, ("argument to " + callee + " expected " + xaeT12sDisp(p) + ", got " + bad));
      }
    } else if (al_eq(tg, sym("vn"))) {
      const [err, b2] = xaeT12sVnArg(p, s, binds);
      if ((err === null)) {
        xaeT12eChkArg(callee, (pairp(ptes) ? head(ptes) : null), tps, s, cx);
        return xaeT12sChkArgs(callee, tail(pstys), (pairp(ptes) ? tail(ptes) : null), tps, tail(args), env, cx, b2);
      } else {
        return xaeT12sFail(cx, ("argument to " + callee + " " + err));
      }
    } else {
      xaeT12eChkArg(callee, (pairp(ptes) ? head(ptes) : null), tps, s, cx);
      return xaeT12sChkArgs(callee, tail(pstys), (pairp(ptes) ? tail(ptes) : null), tps, tail(args), env, cx, binds);
    }
  }
}

/**
 * Checks `(send p msg)` on a typed actor handle: the protocol of `(pid T)` is invariant, so a message outside
 * a singleton protocol is refused wherever the handle came from.
 */
export function xaeT12sChkSend(args: unknown, env: unknown, cx: unknown): unknown {
  const ps = xaeT12sSty(head(args), env, cx);
  if ((al_eq(xaeT12sTag(ps), sym("pid")) && al_eq(xaeT12sTag(al_at(ps, 1n)), sym("syms")))) {
    const bad = xaeT12sSymBad(al_at(al_at(ps, 1n), 1n), xaeT12sSty(head(tail(args)), env, cx));
    if ((bad === null)) {
      return true;
    } else {
      return xaeT12sFail(cx, ("argument to send expected " + xaeT12sDisp(al_at(ps, 1n)) + ", got " + bad));
    }
  } else {
    return true;
  }
}

/** Checks one call inside a definition body (top-level code is left to evaluation). */
export function xaeT12sChkCall(hn: string, args: unknown, env: unknown, cx: unknown): unknown {
  if (((xaeT12sCxFn(cx) === null) || al_truthy(xaeT12sDeadP(env)))) {
    return true;
  } else {
    const sig = xaeT12sCallSig(hn, args, env, cx);
    if ((!(sig === null))) {
      return xaeT12sChkArgs(hn, al_at(sig, 1n), al_at(sig, 4n), al_at(sig, 0n), args, env, cx, new Map());
    } else if ((al_equal(hn, "send") &&
      al_truthy(xaeT12sBiP(hn, env, cx)) &&
      (xaeProperListLenLoop(args, 0n) === 2n))) {
      return xaeT12sChkSend(args, env, cx);
    } else if ((al_equal(hn, "funcall") && al_truthy(xaeT12sBiP(hn, env, cx)) && pairp(args))) {
      return xaeT12eChkFuncall("funcall", head(args), tail(args), env, cx);
    } else if ((al_equal(hn, "apply") &&
      al_truthy(xaeT12sBiP(hn, env, cx)) &&
      pairp(args) &&
      pairp(tail(args)))) {
      return xaeT12eChkApply(head(args), tail(args), env, cx);
    } else {
      return true;
    }
  }
}

/** Checks a typed `let` / `let*` binder against its initializer: a closed singleton set, and the effect claims. */
export function xaeT12sChkBnd(b: unknown, ienv: unknown, cx: unknown): unknown {
  if (((!(xaeT12sCxFn(cx) === null)) &&
    (!al_truthy(xaeT12sDeadP(ienv))) &&
    pairp(b) &&
    pairp(head(b)) &&
    pairp(tail(head(b))) &&
    pairp(tail(b)))) {
    const d = xaeT12sDeclSty(head(tail(head(b))), xaeT12sCxSmap(cx), xaeT12sCxTps(cx));
    const s = xaeT12sSty(head(tail(b)), ienv, cx);
    const bad = (al_eq(xaeT12sTag(d), sym("syms")) ? xaeT12sSymBad(al_at(d, 1n), s) : null);
    const ebad = ((bad === null) ? xaeT12eFlowBad(head(tail(head(b))), xaeT12sCxTps(cx), s, cx, null) : null);
    if ((!(bad === null))) {
      return xaeT12sFail(cx, ("let binding expected " + xaeT12sDisp(d) + ", got " + bad));
    } else if ((!(ebad === null))) {
      return xaeT12sFail(cx, ("let binding " + ebad));
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/**
 * Checks every returned arm of a definition body against its declared return type, descending through `if`,
 * `cond`, `progn`, `let` and `let*` tails with the same narrowing the walker applies.
 */
export function xaeT12sChkTail(e: unknown, env: unknown, cx: unknown, r: unknown): unknown {
  const hn = xaeT12sHd(e);
  if (((hn === null) || env.has(hn))) {
    return xaeT12sChkRetOne(e, env, cx, r);
  } else if (al_equal(hn, "if")) {
    if ((pairp(tail(e)) && pairp(tail(tail(e))))) {
      xaeT12sChkTail(nth(2n, e), xaeT12sNarrow(head(tail(e)), true, env, cx), cx, r);
      if (pairp(tail(tail(tail(e))))) {
        return xaeT12sChkTail(nth(3n, e), xaeT12sNarrow(head(tail(e)), null, env, cx), cx, r);
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if (al_equal(hn, "progn")) {
    if (pairp(tail(e))) {
      return xaeT12sChkTail(xaeT12sLast(tail(e)), env, cx, r);
    } else {
      return true;
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
    if ((pairp(tail(e)) && pairp(tail(tail(e))))) {
      return xaeT12sChkTail(xaeT12sLast(tail(tail(e))), xaeT12sLetEnv(hn, head(tail(e)), env, cx), cx, r);
    } else {
      return true;
    }
  } else if (al_equal(hn, "cond")) {
    return xaeT12sChkCondTails(tail(e), env, cx, r);
  } else {
    return xaeT12sChkRetOne(e, env, cx, r);
  }
}

/** Checks the returned arm of each `cond` clause, narrowing later clauses by the negation of earlier tests. */
export function xaeT12sChkCondTails(cls: unknown, env: unknown, cx: unknown, r: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && pairp(tail(cl)))) {
      xaeT12sChkTail(xaeT12sLast(tail(cl)), xaeT12sNarrow(head(cl), true, env, cx), cx, r);
      return xaeT12sChkCondTails(tail(cls), xaeT12sNarrow(head(cl), null, env, cx), cx, r);
    } else {
      return xaeT12sChkCondTails(tail(cls), (pairp(cl) ? xaeT12sNarrow(head(cl), null, env, cx) : env), cx, r);
    }
  }
}

/** Checks one returned expression against the declared return record #(type annotation). */
export function xaeT12sChkRetOne(e: unknown, env: unknown, cx: unknown, r: unknown): unknown {
  if (al_truthy(xaeT12sDeadP(env))) {
    return true;
  } else {
    const s = xaeT12sSty(e, env, cx);
    const bad = ((al_at(r, 0n) === null) ? null : xaeT12sRetBad(al_at(r, 0n), s));
    const ebad = ((bad === null) ? xaeT12eFlowBad(al_at(r, 1n), xaeT12sCxTps(cx), s, cx, null) : null);
    if ((!(bad === null))) {
      return xaeT12sFail(cx, ("return " + bad));
    } else if ((!(ebad === null))) {
      return xaeT12sFail(cx, ("return " + ebad));
    } else {
      return true;
    }
  }
}

/**
 * Parses a length-indexed vector type `(vec T L)` / `(!vec T L)` / `(f64-vec L)` into #(kind elem len), mirroring
 * the compiler's `xa-vecn-parse` (the length still unvalidated), or nil.
 */
export function xaeT12sVecnParse(typ: unknown): unknown {
  if ((!(pairp(typ) && al_truthy(xaeT12sNm(head(typ))) && al_truthy(xaeCaseProperP(typ))))) {
    return null;
  } else {
    const raw = xaeT12sNm(head(typ));
    const kind = (((al_len(raw) > 1n) && (al_at(raw, 0n) === 33n)) ? al_sub(raw, 1n, al_len(raw)) : raw);
    const args = tail(typ);
    const n = xaeProperListLenLoop(args, 0n);
    if ((al_equal(kind, "vec") && (n === 2n) && al_truthy(xaeT12sLenArgP(head(tail(args)))))) {
      return [kind, head(args), head(tail(args))];
    } else if ((al_truthy(xaeTypedVecHeadP(kind)) && (n === 1n) && al_truthy(xaeT12sLenArgP(head(args))))) {
      return [kind, null, head(args)];
    } else {
      return null;
    }
  }
}

/** True for an integer literal, a plausible length parameter name, or a compound length form. */
export function xaeT12sLenArgP(x: unknown): boolean {
  return (pairp(x) ? true : ((numberp(x) && (!f64p(x))) ? true : xaeT12LenSymP(x)));
}

/** Pushes a list of type arguments onto the role-scan worklist, all in value-type position. */
export function xaeT12sRolesPushArgs(xs: unknown, rem: unknown): unknown {
  if ((!pairp(xs))) {
    return rem;
  } else {
    return xaeT12sRolesPushArgs(tail(xs), cons(cons(head(xs), null), rem));
  }
}

/** Pushes the value type of each `(key T)` field of a record type (an `&open` row variable plays neither role). */
export function xaeT12sRecRolesPush(items: unknown, rem: unknown): unknown {
  if ((!pairp(items))) {
    return rem;
  } else if (al_equal(xaeT12sNm(head(items)), "&open")) {
    return rem;
  } else if ((pairp(head(items)) && al_truthy(xaeCaseProperP(head(items))) && pairp(tail(head(items))))) {
    return xaeT12sRecRolesPush(tail(items), cons(cons(xaeT12sLast(head(items)), null), rem));
  } else {
    return xaeT12sRecRolesPush(tail(items), rem);
  }
}

/**
 * Pushes the type arguments of one type expression, tagging a vector length slot, mirroring the compiler's
 * `xa-vecn-roles-push`: a `(fn ...)` parameter list is a list of types, not a constructor application.
 */
export function xaeT12sRolesPush(typ: unknown, rem: unknown): unknown {
  const pr = xaeT12sVecnParse(typ);
  const hn = xaeT12sHd(typ);
  if ((!(pr === null))) {
    const l = al_at(pr, 2n);
    const rem1 = (pairp(l) ? xaeT21RolesPushLen(l, rem) : cons(cons(l, true), rem));
    if ((al_at(pr, 1n) === null)) {
      return rem1;
    } else {
      return cons(cons(al_at(pr, 1n), null), rem1);
    }
  } else if ((!(pairp(typ) && al_truthy(xaeCaseProperP(typ))))) {
    return rem;
  } else if ((al_equal(hn, "record") || al_equal(hn, "!record"))) {
    return xaeT12sRecRolesPush(tail(typ), rem);
  } else if ((al_equal(hn, "fn") && pairp(tail(typ)))) {
    return xaeT12sRolesPushArgs(head(tail(typ)), xaeT12sRolesPushArgs(tail(tail(typ)), rem));
  } else if (symbolp(head(typ))) {
    return xaeT12sRolesPushArgs(tail(typ), rem);
  } else {
    return xaeT12sRolesPushArgs(typ, rem);
  }
}

/**
 * Worklist walk collecting the header parameters used as vector lengths (in discovery order) and as value
 * types; returns (values lens vals).
 */
export function xaeT12sRolesLoop(stk: unknown, tpset: unknown, lens: unknown, vals: unknown): unknown {
  if ((!pairp(stk))) {
    return [reverse(lens), vals];
  } else {
    const it = head(stk);
    const typ = head(it);
    const rem = tail(stk);
    if ((al_truthy(tail(it)) && symbolp(typ))) {
      if ((al_truthy(xaeT12LenSymP(typ)) && tpset.has(stringDowncase(al_str(typ))))) {
        return xaeT12sRolesLoop(rem, tpset, cons(stringDowncase(al_str(typ)), lens), vals);
      } else {
        return xaeT12sRolesLoop(rem, tpset, lens, vals);
      }
    } else if (symbolp(typ)) {
      const s = xaeT12sNm(typ);
      if (((!(s === null)) && tpset.has(s))) {
        return xaeT12sRolesLoop(rem, tpset, lens, mapPut(vals, s, true));
      } else {
        return xaeT12sRolesLoop(rem, tpset, lens, vals);
      }
    } else if ((pairp(typ) && al_truthy(xaeCaseProperP(typ)))) {
      return xaeT12sRolesLoop(xaeT12sRolesPush(typ, rem), tpset, lens, vals);
    } else {
      return xaeT12sRolesLoop(rem, tpset, lens, vals);
    }
  }
}

/** Signature type annotations in role-scan form: every typed parameter, then every `-> T` in the definition tail. */
export function xaeT12sSigTypes(ps: unknown, rest: unknown, acc: unknown): unknown {
  if (pairp(ps)) {
    return xaeT12sSigTypes(tail(ps), rest, (
      (pairp(head(ps)) && al_truthy(xaeCaseProperP(head(ps))) && pairp(tail(head(ps))))
        ? cons(cons(head(tail(head(ps))), null), acc)
        : acc
    ));
  } else if ((!pairp(rest))) {
    return acc;
  } else if ((al_equal(xaeT12sNm(head(rest)), "->") && pairp(tail(rest)))) {
    return xaeT12sSigTypes(null, tail(tail(rest)), cons(cons(head(tail(rest)), null), acc));
  } else {
    return xaeT12sSigTypes(null, tail(rest), acc);
  }
}

/**
 * Rejects a generic header that uses one parameter as BOTH a vector length and a value type, mirroring the
 * compiler's `xa-vecn-chk-sig-roles`: no instantiation could satisfy both roles.
 */
export function xaeT12sChkRoles(fname: string, tpset: unknown, ps: unknown, rest: unknown): unknown {
  if ((al_len(tpset) === 0n)) {
    return true;
  } else {
    const [lens, vals] = xaeT12sRolesLoop(xaeT12sSigTypes(ps, rest, null), tpset, null, new Map());
    const bad = xaeT12HyFirstHit(lens, vals);
    if ((bad === null)) {
      return true;
    } else {
      return xaeRaise(("Type error in " + fname + ": parameter " + bad + " is used both as a vector length and as a value type; use two separate parameters"));
    }
  }
}

/** Walks a list of expressions. */
export function xaeT12sWalkList(xs: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(xs))) {
    return true;
  } else {
    xaeT12sWalk(head(xs), env, cx);
    return xaeT12sWalkList(tail(xs), env, cx);
  }
}

/** Body of a definition or `lambda` tail without its leading `-> RetType` annotation. */
export function xaeT12sBody(rest: unknown): unknown {
  if ((pairp(rest) && al_equal(xaeT12sNm(head(rest)), "->") && pairp(tail(rest)))) {
    return tail(tail(rest));
  } else {
    return rest;
  }
}

/**
 * Audits one definition: the header role check, every body form under the typed-parameter scope, and the
 * returned arms against the declared return type. A name defined more than once is audited under a dead scope,
 * since only one of its bodies is the program's (the compiler checks the definition that survives).
 */
export function xaeT12sWalkDef(args: unknown, env: unknown, cx: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return true;
  } else {
    const hinfo = xaeParseFnHdr(head(args));
    const fname = al_str(al_at(hinfo, 0n));
    const tpset = al_at(hinfo, 2n);
    const _rc = (
      (pairp(head(args)) && pairp(tail(tail(args))))
        ? xaeT12sChkRoles(fname, tpset, head(tail(args)), tail(tail(args)))
        : true
    );
    const _dc = xaeT12cChkDef(
      fname,
      head(tail(args)),
      tail(tail(args)),
      al_at(hinfo, 4n),
      ((!(xaeT12sRetTexpr(tail(tail(args))) === null)) ? true : xaeCapsTypedParamsP(head(tail(args)))),
      cx
    );
    const cx2 = [fname, tpset, xaeT12sCxSigs(cx), xaeT12sCxSmap(cx), xaeT12sCxCounts(cx), xaeT12sCxEffmap(cx)];
    const env1 = xaeT12sBindDefParams(head(tail(args)), env, cx2);
    const env2 = (
      (al_map_get_or(xaeT12sCxCounts(cx), stringDowncase(fname), 0n) > 1n)
        ? xaeT12sDead(env1)
        : env1
    );
    const rt = xaeT12sRetTexpr(tail(tail(args)));
    const body = xaeT12sBody(tail(tail(args)));
    xaeT12sWalkList(body, env2, cx2);
    if (((!(rt === null)) && pairp(body) && (!al_truthy(xaeT12sRetContractP(rt))))) {
      return xaeT12sChkTail(xaeT12sLast(body), env2, cx2, [xaeT12sRetSty(rt, xaeT12sCxSmap(cx2), tpset), rt]);
    } else {
      return true;
    }
  }
}

/** Audits a `lambda` body under its binders (the enclosing definition's type parameters stay in scope). */
export function xaeT12sWalkLambda(args: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    return xaeT12sWalkList(xaeT12sBody(tail(args)), xaeT12sBindParams(head(args), env, cx), cx);
  }
}

/** Walks each binding's initializer, checking typed singleton binders, in parallel or sequential scope. */
export function xaeT12sWalkBnds(bnds: unknown, seq: boolean, env0: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(bnds))) {
    return true;
  } else {
    const b = head(bnds);
    const ienv = (al_truthy(seq) ? env : env0);
    if (pairp(b)) {
      xaeT12sWalkList(tail(b), ienv, cx);
    } else {
      true;
    }
    xaeT12sChkBnd(b, ienv, cx);
    return xaeT12sWalkBnds(tail(bnds), seq, env0, (al_truthy(seq) ? xaeT12sLetEnvLoop(true, [b], env0, env, cx) : env), cx);
  }
}

/** Audits `let` / `let*`: initializers, then the body under the binders' declared or inferred types. */
export function xaeT12sWalkLet(hn: string, args: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    xaeT12sWalkBnds(head(args), al_equal(hn, "let*"), env, env, cx);
    return xaeT12sWalkList(tail(args), xaeT12sLetEnv(hn, head(args), env, cx), cx);
  }
}

/** Audits `par-let`: initializers in the outer scope, the body with only the binders' declared types. */
export function xaeT12sWalkParLet(args: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    xaeT12sWalkBnds(head(args), null, env, env, cx);
    return xaeT12sWalkList(tail(args), xaeT12sParEnv(head(args), env, cx), cx);
  }
}

/** Scope after a `par-let` binding list: annotated binders keep their declared type, the rest are unknown. */
export function xaeT12sParEnv(bnds: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(bnds))) {
    return env;
  } else {
    return xaeT12sParEnv(tail(bnds), (pairp(head(bnds)) ? xaeT12sBindParam(head(head(bnds)), env, cx) : env), cx);
  }
}

/** Audits `bind` / `mv-let`: the producer in the outer scope, the body under the binders. */
export function xaeT12sWalkBind(args: unknown, env: unknown, cx: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return true;
  } else {
    xaeT12sWalk(head(tail(args)), env, cx);
    return xaeT12sWalkList(tail(tail(args)), xaeT12sBindParams(head(args), env, cx), cx);
  }
}

/** True when `e` is an unshadowed, non-inert `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form. */
// local
function xaeT12sScMatchP(e: unknown, pol: boolean, env: unknown, cx: unknown): boolean {
  const hn = xaeT12sHd(e);
  return (
    al_bool((!(hn === null))) &&
    (
      al_equal(hn, (al_truthy(pol) ? "and" : "or")) &&
      al_bool((!(al_truthy(xaeT12sInertTestP(hn, env, cx)))))
    )
  );
}

/** Audits `e` and returns its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`. */
// local
function xaeT12sWalkNarrow(e: unknown, pol: boolean, env: unknown, cx: unknown): unknown {
  if (al_truthy(xaeT12sScMatchP(e, pol, env, cx))) {
    return xaeT12sWalkScEnv(tail(e), pol, env, cx, true);
  } else {
    xaeT12sWalk(e, env, cx);
    return xaeT12sNarrow(e, pol, env, cx);
  }
}

/** Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true. */
// local
function xaeT12sWalkScEnv(args: unknown, pol: boolean, env: unknown, cx: unknown, needEnv: boolean): unknown {
  if ((!pairp(args))) {
    return env;
  } else if ((!pairp(tail(args)))) {
    if (al_truthy(needEnv)) {
      return xaeT12sWalkNarrow(head(args), pol, env, cx);
    } else {
      xaeT12sWalk(head(args), env, cx);
      return env;
    }
  } else {
    return xaeT12sWalkScEnv(tail(args), pol, xaeT12sWalkNarrow(head(args), pol, env, cx), cx, needEnv);
  }
}

/** Audits `if` with narrowing on both branches without re-traversing nested `and`/`or` tests. */
export function xaeT12sWalkIf(args: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    const c = head(args);
    const hasT = pairp(tail(args));
    const hasF = pairp(tail(tail(args)));
    const mT = (al_truthy(hasT) ? xaeT12sScMatchP(c, true, env, cx) : null);
    const mF = ((!al_truthy(mT)) ? (al_truthy(hasF) ? xaeT12sScMatchP(c, null, env, cx) : null) : null);
    if (al_truthy(mT)) {
      const et = xaeT12sWalkNarrow(c, true, env, cx);
      xaeT12sWalk(head(tail(args)), et, cx);
      if (al_truthy(hasF)) {
        return xaeT12sWalkList(tail(tail(args)), xaeT12sNarrow(c, null, env, cx), cx);
      } else {
        return true;
      }
    } else if (al_truthy(mF)) {
      const ef = xaeT12sWalkNarrow(c, null, env, cx);
      if (al_truthy(hasT)) {
        xaeT12sWalk(head(tail(args)), xaeT12sNarrow(c, true, env, cx), cx);
      } else {
        true;
      }
      return xaeT12sWalkList(tail(tail(args)), ef, cx);
    } else {
      xaeT12sWalk(c, env, cx);
      if (al_truthy(hasT)) {
        xaeT12sWalk(head(tail(args)), xaeT12sNarrow(c, true, env, cx), cx);
      } else {
        true;
      }
      if (al_truthy(hasF)) {
        return xaeT12sWalkList(tail(tail(args)), xaeT12sNarrow(c, null, env, cx), cx);
      } else {
        return true;
      }
    }
  }
}

/** Audits `cond` clauses, narrowing each body by its test and later clauses by earlier tests' negation in O(N). */
export function xaeT12sWalkCond(cls: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    const more = pairp(tail(cls));
    if ((!pairp(cl))) {
      return xaeT12sWalkCond(tail(cls), env, cx);
    } else {
      const test = head(cl);
      const hasB = pairp(tail(cl));
      const mT = (al_truthy(hasB) ? xaeT12sScMatchP(test, true, env, cx) : null);
      const mF = ((!al_truthy(mT)) ? (al_truthy(more) ? xaeT12sScMatchP(test, null, env, cx) : null) : null);
      if (al_truthy(mT)) {
        const et = xaeT12sWalkNarrow(test, true, env, cx);
        xaeT12sWalkList(tail(cl), et, cx);
        if (al_truthy(more)) {
          return xaeT12sWalkCond(tail(cls), xaeT12sNarrow(test, null, env, cx), cx);
        } else {
          return true;
        }
      } else if (al_truthy(mF)) {
        const ef = xaeT12sWalkNarrow(test, null, env, cx);
        if (al_truthy(hasB)) {
          xaeT12sWalkList(tail(cl), xaeT12sNarrow(test, true, env, cx), cx);
        } else {
          true;
        }
        return xaeT12sWalkCond(tail(cls), ef, cx);
      } else {
        xaeT12sWalk(test, env, cx);
        if (al_truthy(hasB)) {
          xaeT12sWalkList(tail(cl), xaeT12sNarrow(test, true, env, cx), cx);
        } else {
          true;
        }
        if (al_truthy(more)) {
          return xaeT12sWalkCond(tail(cls), xaeT12sNarrow(test, null, env, cx), cx);
        } else {
          return true;
        }
      }
    }
  }
}

/** Audits short-circuit `and` / `or` operands, narrowing each by the operands before it. */
export function xaeT12sWalkSc(args: unknown, pol: boolean, env: unknown, cx: unknown): unknown {
  xaeT12sWalkScEnv(args, pol, env, cx, null);
  return true;
}

/** Audits `case`: arm bodies forget the scrutinee's names (the compiler may narrow them per arm). */
export function xaeT12sWalkCase(args: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    xaeT12sWalk(head(args), env, cx);
    return xaeT12sWalkArms(tail(args), xaeT12sDropMentioned([head(args)], env), cx, null);
  }
}

/** Walks the bodies of `case` / `match` clauses; with `pats`, each clause's pattern symbols are bound unknown. */
export function xaeT12sWalkArms(cls: unknown, env: unknown, cx: unknown, pats: boolean): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeT12sWalkList(tail(head(cls)), (al_truthy(pats) ? xaeT12sBindAllSyms([head(head(cls))], env) : env), cx);
    } else {
      true;
    }
    return xaeT12sWalkArms(tail(cls), env, cx, pats);
  }
}

/**
 * Audits `match` / `recv-match`: the scrutinee, then each arm under its pattern binders. Patterns, ADT tags and
 * `:when` guards narrow (and may prove an arm dead, or narrow a later arm by a failed guard) in ways this audit
 * does not model, so the arms are walked under a scope marked dead: nested definitions keep their role check.
 */
export function xaeT12sWalkMatch(hn: string, args: unknown, env: unknown, cx: unknown): unknown {
  if (al_equal(hn, "recv-match")) {
    return xaeT12sWalkArms(args, xaeT12sDead(env), cx, true);
  } else if ((!pairp(args))) {
    return true;
  } else {
    xaeT12sWalk(head(args), env, cx);
    return xaeT12sWalkArms(tail(args), xaeT12sDead(env), cx, true);
  }
}

/** Forms whose operands are data, declarations or constructs this audit does not model; they are not walked. */
export function xaeT12sOpaqueP(hn: string): boolean {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "quasiquote") ||
      (
        al_equal(hn, "__xa_vec_lit") ||
        (
          al_equal(hn, "->>") ||
          (
            al_equal(hn, "struct") ||
            (
              al_equal(hn, "defstruct") ||
              (
                al_equal(hn, "data") ||
                (
                  al_equal(hn, "type") ||
                  (
                    al_equal(hn, "trait") ||
                    (
                      al_equal(hn, "impl") ||
                      (
                        al_equal(hn, "export") ||
                        (
                          al_equal(hn, "import") ||
                          (al_equal(hn, "defmacro") || (al_equal(hn, "extern-c") || al_equal(hn, "export-c")))
                        )
                      )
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

/** Dispatches one compound form with a symbol head. */
export function xaeT12sWalkForm(hn: string, args: unknown, env: unknown, cx: unknown): unknown {
  if (al_equal(hn, "impl")) {
    return xaeT12cChkImpl(args, cx);
  } else if (al_truthy(xaeT12sOpaqueP(hn))) {
    return true;
  } else if (al_truthy(xaeT12sDefHeadP(hn))) {
    return xaeT12sWalkDef(args, env, cx);
  } else if (al_equal(hn, "lambda")) {
    return xaeT12sWalkLambda(args, env, cx);
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
    return xaeT12sWalkLet(hn, args, env, cx);
  } else if (al_equal(hn, "par-let")) {
    return xaeT12sWalkParLet(args, env, cx);
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    return xaeT12sWalkBind(args, env, cx);
  } else if (al_equal(hn, "if")) {
    return xaeT12sWalkIf(args, env, cx);
  } else if (al_equal(hn, "cond")) {
    return xaeT12sWalkCond(args, env, cx);
  } else if ((al_equal(hn, "and") && (!env.has("and")))) {
    return xaeT12sWalkSc(args, true, env, cx);
  } else if ((al_equal(hn, "or") && (!env.has("or")))) {
    return xaeT12sWalkSc(args, null, env, cx);
  } else if (al_equal(hn, "case")) {
    return xaeT12sWalkCase(args, env, cx);
  } else if ((al_equal(hn, "match") || al_equal(hn, "recv-match"))) {
    return xaeT12sWalkMatch(hn, args, env, cx);
  } else {
    xaeT12sWalkList(args, env, cx);
    return xaeT12sChkCall(hn, args, env, cx);
  }
}

/** Walks one expression for the static singleton and length checks. */
export function xaeT12sWalk(e: unknown, env: unknown, cx: unknown): unknown {
  if ((!pairp(e))) {
    return true;
  } else if ((xaeT12sHd(e) === null)) {
    return xaeT12sWalkList(e, env, cx);
  } else {
    return xaeT12sWalkForm(xaeT12sHd(e), tail(e), env, cx);
  }
}

/** Runs the static singleton-symbol and length-variable checks over a whole expanded program. */
export function xaeT12sProgram(forms: unknown, smap0: unknown): unknown {
  const counts = xaeT12sCountDefs([forms], new Map());
  const structs = xaeT12eCollectStructs(forms, new Map());
  const smap = mapPut(smap0, xaeT12eSkey(), structs);
  const sigs0 = xaeT12sCollect(forms, smap, counts, new Map());
  const sigs = xaeT12eCtorSigs(mapKeys(structs), smap, counts, sigs0);
  const cx0 = [null, new Map(), sigs, smap, counts, new Map()];
  const effmap = xaeT12eEffmap(xaeT12eTopDefs(forms, null), cx0, new Map(), 16n);
  return xaeT12sWalkList(forms, new Map(), [null, new Map(), sigs, smap, counts, effmap]);
}

