// [Alien pure view (ts) | 215 fns, 0 structs | 0 effectful]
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

/** True when symbol `x` is a concrete builtin capability token (`!io`, `!fs`, ..., `!ffi`). */
// local
function xalT18bCapTokP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (() => {
            const s = al_str(x);
            return (
              (al_len(s) > 1n)
                ? ((al_at(s, 0n) === 33n) ? xalCapNameValidP(stringDowncase(al_sub(s, 1n, al_len(s)))) : null)
                : null
            );
          })()
          : null
      )
      : null
  );
}

/** True when symbol `x` is the explicit empty effect token `!pure`. */
// local
function xalT18bPureTokP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), "!pure")));
}

/** True when `x` is a syntactically valid effect argument: `()`, `!pure`, `!cap`, `!e`, or a list of effect args. */
export function xalT18bEffArgP(x: unknown): boolean {
  if ((x === null)) {
    return true;
  } else if (symbolp(x)) {
    return al_or(xalT18bPureTokP(x), () => al_or(xalT18bCapTokP(x), () => xalEffVarSymP(x)));
  } else if ((pairp(x) && al_truthy(xalProperListP(x)))) {
    return xalT18bEffArgListP(x);
  } else {
    return null;
  }
}

/** True when every element of list `xs` is an effect argument. */
// local
function xalT18bEffArgListP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xalT18bEffArgP(head(xs)))) {
    return xalT18bEffArgListP(tail(xs));
  } else {
    return null;
  }
}

/** Take the first `n` elements of list `xs`. */
// local
function xalT18bTaken(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return null;
  } else {
    return cons(head(xs), xalT18bTaken(tail(xs), al_wrap((n - 1n))));
  }
}

/** Insert string `s` into sorted deduplicated list `xs` in ascending lexicographic order. */
// local
function xalT18bInsStr(s: string, xs: unknown): unknown {
  if ((xs === null)) {
    return [s];
  } else if (al_equal(s, head(xs))) {
    return xs;
  } else if (al_truthy(xalT15StrLt(s, head(xs), 0n))) {
    return cons(s, xs);
  } else {
    return cons(head(xs), xalT18bInsStr(s, tail(xs)));
  }
}

/** Sort and deduplicate a list of lowercase effect strings. */
// local
function xalT18bSortStrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xalT18bSortStrs(tail(xs), xalT18bInsStr(head(xs), acc));
  }
}

/** Flatten an effect spec under substitution map `em` (`"!e" -> list-of-strs`), allowing symbolic vars in `eps`. */
// local
function xalT18bEffFlat(e: unknown, em: unknown, eps: unknown, acc: unknown): unknown {
  if ((e === null)) {
    return cons(true, acc);
  } else if (symbolp(e)) {
    const low = stringDowncase(al_str(e));
    if (al_equal(low, "!pure")) {
      return cons(true, acc);
    } else if (al_truthy(xalT18bCapTokP(e))) {
      return cons(true, cons(low, acc));
    } else if ((al_truthy(xalEffVarSymP(e)) && em.has(low))) {
      return cons(true, xalAppendFast((em.get(low) ?? null), acc));
    } else if ((al_truthy(xalEffVarSymP(e)) && (!(member(low, eps) === null)))) {
      return cons(true, cons(low, acc));
    } else if (al_truthy(xalEffVarSymP(e))) {
      return cons(null, low);
    } else {
      return cons(null, low);
    }
  } else if ((pairp(e) && al_truthy(xalProperListP(e)))) {
    return xalT18bEffFlatList(e, em, eps, acc);
  } else {
    return cons(null, formatSexp(e));
  }
}

/** Flatten every element of a list effect spec. */
// local
function xalT18bEffFlatList(xs: unknown, em: unknown, eps: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, acc);
  } else {
    const r = xalT18bEffFlat(head(xs), em, eps, acc);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalT18bEffFlatList(tail(xs), em, eps, tail(r));
    }
  }
}

/** Normalize an effect spec to a sorted deduplicated list of lowercase effect strings (`nil` means `!pure`). */
export function xalT18bEffNorm(e: unknown, em: unknown, eps: unknown): unknown {
  const r = xalT18bEffFlat(e, em, eps, null);
  if ((head(r) === null)) {
    return r;
  } else {
    return cons(true, xalT18bSortStrs(tail(r), null));
  }
}

/** Format a normalized effect list (`nil` -> `"!pure"`, single -> `"!fs"`, multiple -> `"(!fs !io)"`). */
export function xalT18bEffFmt(eff: unknown): string {
  if ((eff === null)) {
    return "!pure";
  } else if ((tail(eff) === null)) {
    return head(eff);
  } else {
    return ("(" + xalT18bJoinSp(eff, "") + ")");
  }
}

/** Join a list of strings with single spaces in O(N) time. */
// local
function xalT18bJoinSp(xs: unknown, acc: string): string {
  const joined = stringJoin(xs, " ");
  if ((al_len(acc) === 0n)) {
    return joined;
  } else if ((al_len(joined) === 0n)) {
    return acc;
  } else {
    return (acc + " " + joined);
  }
}

/** Convert a normalized effect list back into an AST capability clause (nil for pure, symbol, or list). */
// local
function xalT18bEffToAst(eff: unknown): unknown {
  if ((eff === null)) {
    return null;
  } else if ((tail(eff) === null)) {
    return stringToSymbol(head(eff));
  } else {
    return xalT18bSyms(eff);
  }
}

/** Convert a list of strings into symbols. */
// local
function xalT18bSyms(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(stringToSymbol(head(xs)), xalT18bSyms(tail(xs)));
  }
}

/** True when single capability string `c` is covered by normalized effect list `b` (`!fs` subsumes `!fs-ro`/`!fs-rw`). */
// local
function xalT18bCapInP(c: string, b: unknown): boolean {
  return (
    al_bool((!(member(c, b) === null))) ||
    ((al_equal(c, "!fs-ro") || al_equal(c, "!fs-rw")) && al_bool((!(member("!fs", b) === null))))
  );
}

/** True when normalized effect list `a` is a subset of normalized effect list `b`. */
export function xalT18bEffSubsetP(a: unknown, b: unknown): boolean {
  if ((a === null)) {
    return true;
  } else if (al_truthy(xalT18bCapInP(head(a), b))) {
    return xalT18bEffSubsetP(tail(a), b);
  } else {
    return null;
  }
}

/** Union two normalized effect lists into a sorted deduplicated list. */
export function xalT18bEffUnion(a: unknown, b: unknown): unknown {
  return xalT18bSortStrs(xalAppendFast(a, b), null);
}

/** Check variance-directed effect satisfaction: covariant (`actual <= req`), contravariant (`req <= actual`), invariant (`=`). */
export function xalT18bEffCompatP(var_: unknown, actual: unknown, req: unknown): boolean {
  if (al_eq(var_, sym("co"))) {
    return xalT18bEffSubsetP(actual, req);
  } else if (al_eq(var_, sym("contra"))) {
    return xalT18bEffSubsetP(req, actual);
  } else {
    return al_equal(actual, req);
  }
}

/** Human-readable variance name for Section 3.2 rule 12 diagnostics. */
// local
function xalT18bVarName(v: unknown): string {
  if (al_eq(v, sym("co"))) {
    return "covariant";
  } else if (al_eq(v, sym("contra"))) {
    return "contravariant";
  } else {
    return "invariant";
  }
}

/** First effect variable occurring anywhere inside an effect arg `e`, or nil if concrete. */
// local
function xalT18bFirstEvar(e: unknown): unknown {
  if ((e === null)) {
    return null;
  } else if (al_truthy(xalEffVarSymP(e))) {
    return stringDowncase(al_str(e));
  } else if (pairp(e)) {
    const h = xalT18bFirstEvar(head(e));
    if ((h === null)) {
      return xalT18bFirstEvar(tail(e));
    } else {
      return h;
    }
  } else {
    return null;
  }
}

/** True when symbol `x` spells `name` case-insensitively. */
// local
function xalT18bIs(x: unknown, name: string): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), name)));
}

/** True when any symbol in `xs` starts with `!` or is a `(!e ...)` list. */
// local
function xalT18bHdrHasBangP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalSymBangP(head(xs)))) {
    return true;
  } else if ((pairp(head(xs)) && al_truthy(xalSymBangP(head(head(xs)))))) {
    return true;
  } else {
    return xalT18bHdrHasBangP(tail(xs));
  }
}

/** True when any list headed by `dyn` or `pack-dyn` occurs outside quoted data. */
// local
function xalT18bHasDynP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else if ((!pairp(head(stk)))) {
    return xalT18bHasDynP(tail(stk));
  } else if (al_eq(head(head(stk)), sym("quote"))) {
    return xalT18bHasDynP(tail(stk));
  } else if ((al_truthy(xalT18bIs(head(head(stk)), "dyn")) ||
    al_truthy(xalT18bIs(head(head(stk)), "pack-dyn")))) {
    return true;
  } else {
    return xalT18bHasDynP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  }
}

/** True when any trait method carries an effect variable `!e` in its signature. */
// local
function xalT18bTraitHasEvarP(ms: unknown): boolean {
  if ((!pairp(ms))) {
    return null;
  } else if ((!pairp(head(ms)))) {
    return xalT18bTraitHasEvarP(tail(ms));
  } else if ((!(xalT18bFirstEvarUnquoted([head(ms)]) === null))) {
    return true;
  } else {
    return xalT18bTraitHasEvarP(tail(ms));
  }
}

/** First effect variable occurring anywhere in a form worklist outside `quote`. */
// local
function xalT18bFirstEvarUnquoted(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (al_truthy(xalEffVarSymP(head(stk)))) {
    return stringDowncase(al_str(head(stk)));
  } else if ((!pairp(head(stk)))) {
    return xalT18bFirstEvarUnquoted(tail(stk));
  } else if (al_eq(head(head(stk)), sym("quote"))) {
    return xalT18bFirstEvarUnquoted(tail(stk));
  } else {
    return xalT18bFirstEvarUnquoted(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  }
}

/** Fast presence check: true when a program uses Wave-T18B effect traits, `dyn`/`pack-dyn`, or pimpl `:where`. */
export function xalT18bPresentP(forms: unknown): boolean {
  if ((forms === null)) {
    return null;
  } else if (al_truthy(xalT18bHasDynP([head(forms)]))) {
    return true;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("trait")) &&
    pairp(tail(head(forms))) &&
    pairp(head(tail(head(forms)))) &&
    (al_truthy(xalT18bHdrHasBangP(tail(head(tail(head(forms)))))) ||
      al_truthy(xalT18bTraitHasEvarP(tail(tail(head(forms)))))))) {
    return true;
  } else if ((al_truthy(xalT15PimplP(head(forms))) &&
    pairp(head(tail(head(forms)))) &&
    (!(member(sym(":where"), head(tail(head(forms)))) === null)))) {
    return true;
  } else {
    return xalT18bPresentP(tail(forms));
  }
}

/** First symbol in `stk` containing substring `needle`, or nil. */
// local
function xalT18bFindSym(stk: unknown, needle: string): unknown {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (stringFind(stringDowncase(al_str(head(stk))), needle, 0n) >= 0n))) {
    return head(stk);
  } else if (pairp(head(stk))) {
    return xalT18bFindSym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle);
  } else {
    return xalT18bFindSym(tail(stk), needle);
  }
}

/** Extract the lowercased trait name from a `(dyn spec)` or `(pack-dyn spec expr)` specification. */
export function xalT18bDynTraitOf(spec: unknown): string {
  if ((symbolp(spec) && (!(spec === null)))) {
    return stringDowncase(al_str(spec));
  } else if ((pairp(spec) && symbolp(head(spec)) && (!(head(spec) === null)))) {
    return stringDowncase(al_str(head(spec)));
  } else {
    return "unknown";
  }
}

/** Scan a type expression for `(dyn spec)` or a type name recorded in `dyn-types`, returning the trait name or nil. */
// local
function xalT18bDynInType(ty: unknown, dynTypes: unknown): unknown {
  if ((ty === null)) {
    return null;
  } else if (symbolp(ty)) {
    return al_map_get_or(dynTypes, stringDowncase(al_str(ty)), null);
  } else if ((!pairp(ty))) {
    return null;
  } else if (al_eq(head(ty), sym("quote"))) {
    return null;
  } else if ((al_truthy(xalT18bIs(head(ty), "dyn")) && pairp(tail(ty)))) {
    return xalT18bDynTraitOf(head(tail(ty)));
  } else if ((symbolp(head(ty)) && dynTypes.has(stringDowncase(al_str(head(ty)))))) {
    return (dynTypes.get(stringDowncase(al_str(head(ty)))) ?? null);
  } else {
    const a = xalT18bDynInType(head(ty), dynTypes);
    if ((a === null)) {
      return xalT18bDynInType(tail(ty), dynTypes);
    } else {
      return a;
    }
  }
}

/** One pass collecting type aliases, structs, and data types that mention `(dyn ...)` or an already-marked dyn type. */
// local
function xalT18bDynTypesPass(forms: unknown, dts: unknown): unknown {
  if ((forms === null)) {
    return dts;
  } else {
    const f = head(forms);
    return xalT18bDynTypesPass(tail(forms), ((!(pairp(f) && al_truthy(xalProperListP(f)) && pairp(tail(f)))) ? dts : ((al_eq(head(f), sym("type")) && (xalProperListLen(f) === 3n)) ? (() => {
      const nm = stringDowncase(al_str((pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)))));
      const hit = xalT18bDynInType(nth(2n, f), dts);
      if (((!(hit === null)) && (!dts.has(nm)))) {
        return mapPut(dts, nm, hit);
      } else {
        return dts;
      }
    })() : ((al_eq(head(f), sym("struct")) ||
      al_eq(head(f), sym("defstruct")) ||
      al_eq(head(f), sym("data"))) ? (() => {
      const nm = stringDowncase(al_str((pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)))));
      const hit = xalT18bDynInType(tail(tail(f)), dts);
      if (((!(hit === null)) && (!dts.has(nm)))) {
        return mapPut(mapPut(dts, nm, hit), ("make-" + nm), hit);
      } else {
        return dts;
      }
    })() : dts))));
  }
}

/** Fixpoint map of every type alias, struct, or data name that carries a `(dyn ...)` value (bounded). */
// local
function xalT18bCollectDynTypes(forms: unknown, dts: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return dts;
  } else {
    const dts2 = xalT18bDynTypesPass(forms, dts);
    if ((al_len(dts2) === al_len(dts))) {
      return dts2;
    } else {
      return xalT18bCollectDynTypes(forms, dts2, al_wrap((fuel - 1n)));
    }
  }
}

/** First `(dyn <t>)` or `(pack-dyn <t> ...)` or dyn-carrying type reference in a worklist (skipping `quote`). */
// local
function xalT18bFindDynWork(stk: unknown, dts: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)) && dts.has(stringDowncase(al_str(head(stk)))))) {
    return (dts.get(stringDowncase(al_str(head(stk)))) ?? null);
  } else if ((!pairp(head(stk)))) {
    return xalT18bFindDynWork(tail(stk), dts);
  } else if (al_eq(head(head(stk)), sym("quote"))) {
    return xalT18bFindDynWork(tail(stk), dts);
  } else if (((al_truthy(xalT18bIs(head(head(stk)), "dyn")) ||
      al_truthy(xalT18bIs(head(head(stk)), "pack-dyn"))) &&
    pairp(tail(head(stk))))) {
    return xalT18bDynTraitOf(head(tail(head(stk))));
  } else {
    return xalT18bFindDynWork(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), dts);
  }
}

/** Partition a trait header parameter list into `(cons type-param-syms eff-param-strs)` per Section 3.2 rule 1. */
// local
function xalT18bSplitTraitHdr(ps: unknown, tn: string, tps: unknown, eps: unknown, seen: ReadonlyMap<string, boolean>): unknown {
  if ((ps === null)) {
    return cons(true, cons(reverse(tps), reverse(eps)));
  } else if ((pairp(head(ps)) && al_truthy(xalSymBangP(head(head(ps)))))) {
    return cons(
      null,
      ("Trait error: effect parameter " + stringDowncase(al_str(head(head(ps)))) + " of trait " + tn + " cannot carry trait constraints")
    );
  } else if (al_truthy(xalSymBangP(head(ps)))) {
    const low = stringDowncase(al_str(head(ps)));
    if ((!al_truthy(xalEffVarSymP(head(ps))))) {
      return cons(null, ("Trait error: invalid effect parameter " + low + " in the header of trait " + tn));
    } else if (seen.has(low)) {
      return cons(null, ("Trait error: trait " + tn + " declares effect parameter " + low + " twice"));
    } else {
      return xalT18bSplitTraitHdr(tail(ps), tn, tps, cons(low, eps), mapPut(seen, low, true));
    }
  } else {
    return xalT18bSplitTraitHdr(tail(ps), tn, cons(head(ps), tps), eps, seen);
  }
}

/** Extract the optional effect clause directly after `-> R` in a method tail, returning `(cons eff-raw rest)`. */
// local
function xalT18bMethodEffTail(rest: unknown): unknown {
  const after = (
    (pairp(rest) && al_truthy(xalArrowSymP(head(rest))) && pairp(tail(rest)))
      ? tail(tail(rest))
      : rest
  );
  if ((pairp(after) && al_truthy(xalT18bMethodCapP(head(after))))) {
    return cons(head(after), tail(after));
  } else {
    return cons(null, after);
  }
}

/** True when `x` is a method effect clause (`!pure`, `!cap`, `!e`, or non-empty list of effect tokens, never a contract). */
// local
function xalT18bMethodCapP(x: unknown): boolean {
  if (symbolp(x)) {
    return (
      (!(x === null))
        ? al_or(xalT18bPureTokP(x), () => al_or(xalT18bCapTokP(x), () => xalEffVarSymP(x)))
        : null
    );
  } else if ((pairp(x) && al_truthy(xalProperListP(x)) && al_truthy(xalSymBangP(head(x))))) {
    return xalT18bEffArgListP(x);
  } else {
    return null;
  }
}

/** First undeclared effect variable inside a `(fn (...) R eff)` type or nested type expression, or nil. */
// local
function xalT18bUndeclInType(ty: unknown, eps: unknown): unknown {
  if ((!pairp(ty))) {
    return null;
  } else if (al_eq(head(ty), sym("quote"))) {
    return null;
  } else if (((al_truthy(xalT18bIs(head(ty), "fn")) || al_truthy(xalT18bIs(head(ty), "function"))) &&
    al_truthy(xalProperListP(ty)) &&
    (xalProperListLen(ty) === 4n))) {
    const ev = xalT18bFirstUndeclEff(nth(3n, ty), eps);
    if ((!(ev === null))) {
      return ev;
    } else {
      const p = xalT18bUndeclInList(head(tail(ty)), eps);
      if ((!(p === null))) {
        return p;
      } else {
        return xalT18bUndeclInType(nth(2n, ty), eps);
      }
    }
  } else {
    return xalT18bUndeclInList(tail(ty), eps);
  }
}

/** Scan a list of types for an undeclared effect variable. */
// local
function xalT18bUndeclInList(xs: unknown, eps: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    const r = xalT18bUndeclInType(head(xs), eps);
    if ((!(r === null))) {
      return r;
    } else {
      return xalT18bUndeclInList(tail(xs), eps);
    }
  }
}

/** First effect variable in effect spec `e` that is not in `eps`, or nil. */
// local
function xalT18bFirstUndeclEff(e: unknown, eps: unknown): unknown {
  if ((e === null)) {
    return null;
  } else if (al_truthy(xalEffVarSymP(e))) {
    const low = stringDowncase(al_str(e));
    if ((member(low, eps) === null)) {
      return low;
    } else {
      return null;
    }
  } else if (pairp(e)) {
    const a = xalT18bFirstUndeclEff(head(e), eps);
    if ((!(a === null))) {
      return a;
    } else {
      return xalT18bFirstUndeclEff(tail(e), eps);
    }
  } else {
    return null;
  }
}

/** Parse a trait method spec or default def into `#(name params ret eff-raw rest default-form)`. */
// local
function xalT18bParseMethod(m: unknown): unknown {
  const isDef = xalT15cDefHeadP(head(m));
  const nm = (al_truthy(isDef) ? head(tail(m)) : head(m));
  const ps = (al_truthy(isDef) ? nth(2n, m) : head(tail(m)));
  const rest = (al_truthy(isDef) ? tail(tail(tail(m))) : tail(tail(m)));
  const rt = (
    (pairp(rest) && al_truthy(xalArrowSymP(head(rest))) && pairp(tail(rest)))
      ? head(tail(rest))
      : null
  );
  const et = xalT18bMethodEffTail(rest);
  return [stringDowncase(al_str(nm)), ps, rt, head(et), tail(et), (al_truthy(isDef) ? m : null)];
}

/** Check every method of a trait for undeclared effect variables (Section 3.2 rule 2, all traits). */
// local
function xalT18bChkMethodEffs(ms: unknown, eps: unknown, tn: string): unknown {
  if ((ms === null)) {
    return cons(true, null);
  } else {
    const m = head(ms);
    const mn = al_at(m, 0n);
    const ptys = xalT18bParamTys(al_at(m, 1n), null);
    const bad = al_or(
      xalT18bFirstUndeclEff(al_at(m, 3n), eps),
      () => al_or(xalT18bUndeclInList(ptys, eps), () => xalT18bUndeclInType(al_at(m, 2n), eps))
    );
    if ((!(bad === null))) {
      return cons(
        null,
        ("Trait error: undeclared effect variable " + bad + " in method " + mn + " of trait " + tn)
      );
    } else {
      return xalT18bChkMethodEffs(tail(ms), eps, tn);
    }
  }
}

/** Extract declared parameter types from a parameter list (nil for untyped parameters). */
// local
function xalT18bParamTys(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xalT18bParamTys(tail(ps), cons(((pairp(p) && pairp(tail(p))) ? head(tail(p)) : null), acc));
  }
}

/** Record polarity occurrences (`pos` = t for positive, nil for negative) of effect vars in an effect spec. */
// local
function xalT18bPolEff(e: unknown, pos: boolean, eps: unknown, pmap: unknown): unknown {
  if ((e === null)) {
    return pmap;
  } else if (al_truthy(xalEffVarSymP(e))) {
    const low = stringDowncase(al_str(e));
    if ((member(low, eps) === null)) {
      return pmap;
    } else {
      const cur = al_map_get_or(pmap, low, 0n);
      const bit = (al_truthy(pos) ? 1n : 2n);
      return mapPut(pmap, low, ((cur === 0n) ? bit : ((cur === bit) ? cur : 3n)));
    }
  } else if (pairp(e)) {
    return xalT18bPolEff(tail(e), pos, eps, xalT18bPolEff(head(e), pos, eps, pmap));
  } else {
    return pmap;
  }
}

/** Record polarity occurrences of effect vars inside a type expression (`fn` flips polarity for params). */
// local
function xalT18bPolType(ty: unknown, pos: boolean, eps: unknown, pmap: unknown): unknown {
  if ((!pairp(ty))) {
    return pmap;
  } else if (al_eq(head(ty), sym("quote"))) {
    return pmap;
  } else if (((al_truthy(xalT18bIs(head(ty), "fn")) || al_truthy(xalT18bIs(head(ty), "function"))) &&
    al_truthy(xalProperListP(ty)) &&
    (xalProperListLen(ty) >= 3n))) {
    const m1 = xalT18bPolList(head(tail(ty)), al_bool((!al_truthy(pos))), eps, pmap);
    const m2 = xalT18bPolType(nth(2n, ty), pos, eps, m1);
    if ((xalProperListLen(ty) >= 4n)) {
      return xalT18bPolEff(nth(3n, ty), pos, eps, m2);
    } else {
      return m2;
    }
  } else {
    return xalT18bPolList(tail(ty), pos, eps, pmap);
  }
}

/** Apply `xal-t18b-pol-type` across a list of types. */
// local
function xalT18bPolList(xs: unknown, pos: boolean, eps: unknown, pmap: unknown): unknown {
  if ((!pairp(xs))) {
    return pmap;
  } else {
    return xalT18bPolList(tail(xs), pos, eps, xalT18bPolType(head(xs), pos, eps, pmap));
  }
}

/** Accumulate polarity occurrences across all trait methods (params negative, return and method effect positive). */
// local
function xalT18bPolMethods(ms: unknown, eps: unknown, pmap: unknown): unknown {
  if ((ms === null)) {
    return pmap;
  } else {
    const m = head(ms);
    const ptys = xalT18bParamTys(al_at(m, 1n), null);
    const __th_1 = pmap;
    const __th_2 = xalT18bPolList(ptys, null, eps, __th_1);
    const __th_3 = xalT18bPolType(al_at(m, 2n), true, eps, __th_2);
    const __th_4 = xalT18bPolEff(al_at(m, 3n), true, eps, __th_3);
    return xalT18bPolMethods(tail(ms), eps, __th_4);
  }
}

/** Validate that every effect parameter is used (Rule 4) and convert polarity masks into `'co`/`'contra`/`'inv` (Rule 5). */
// local
function xalT18bBuildVarmap(eps: unknown, pmap: unknown, tn: string, acc: unknown): unknown {
  if ((eps === null)) {
    return cons(true, acc);
  } else {
    const ep = head(eps);
    const bits = al_map_get_or(pmap, ep, 0n);
    if ((bits === 0n)) {
      return cons(
        null,
        ("Trait error: effect parameter " + ep + " of trait " + tn + " is not used by any method")
      );
    } else if ((bits === 1n)) {
      return xalT18bBuildVarmap(tail(eps), pmap, tn, mapPut(acc, ep, sym("co")));
    } else if ((bits === 2n)) {
      return xalT18bBuildVarmap(tail(eps), pmap, tn, mapPut(acc, ep, sym("contra")));
    } else {
      return xalT18bBuildVarmap(tail(eps), pmap, tn, mapPut(acc, ep, sym("inv")));
    }
  }
}

/** Parse a trait body into `#(assocs methods supers)`. */
// local
function xalT18bTraitBody(ms: unknown, assocs: unknown, methods: unknown, supers: unknown): unknown {
  if ((!pairp(ms))) {
    return cons(true, [assocs, reverse(methods), supers]);
  } else if (al_truthy(xalT18bIs(head(ms), ":super"))) {
    if ((!pairp(tail(ms)))) {
      return cons(null, "Trait error: :super needs a supertrait");
    } else {
      const sv = head(tail(ms));
      return xalT18bTraitBody(tail(tail(ms)), assocs, methods, ((pairp(sv) && pairp(head(sv))) ? sv : (pairp(sv) ? [sv] : [[sv]])));
    }
  } else if ((pairp(head(ms)) && al_truthy(xalT18bIs(head(head(ms)), ":type")))) {
    const d = head(ms);
    if ((!(pairp(tail(d)) && symbolp(head(tail(d))) && (!(head(tail(d)) === null))))) {
      return cons(null, "Trait error: malformed associated type");
    } else if (al_truthy(xalT15SpaceSymP(head(tail(d))))) {
      return cons(
        null,
        ("Type error: type name |" + al_str(head(tail(d))) + "| is reserved: names may not start with a space")
      );
    } else if (assocs.has(al_str(head(tail(d))))) {
      return cons(null, ("Trait error: associated type " + al_str(head(tail(d))) + " declared twice"));
    } else {
      return xalT18bTraitBody(tail(ms), mapPut(assocs, al_str(head(tail(d))), xalT18bStrs(tail(tail(d)))), methods, supers);
    }
  } else if ((pairp(head(ms)) && symbolp(head(head(ms))) && al_truthy(xalProperListP(head(ms))))) {
    return xalT18bTraitBody(tail(ms), assocs, cons(xalT18bParseMethod(head(ms)), methods), supers);
  } else {
    return cons(null, "Trait error: malformed trait entry");
  }
}

/** Convert a list of symbols into strings. */
// local
function xalT18bStrs(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(al_str(head(xs)), xalT18bStrs(tail(xs)));
  }
}

/** True when symbol string `v` occurs in type `ty` outside associated-type projections. */
// local
function xalT18bMentionsP(ty: unknown, v: string, assocs: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_equal(al_str(ty), v);
  } else if ((!pairp(ty))) {
    return null;
  } else if ((symbolp(head(ty)) && assocs.has(al_str(head(ty))))) {
    return null;
  } else {
    return xalT18bMentionsListP(tail(ty), v, assocs);
  }
}

/** Apply `xal-t18b-mentions-p` across a list of types. */
// local
function xalT18bMentionsListP(xs: unknown, v: string, assocs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT18bMentionsP(head(xs), v, assocs))) {
    return true;
  } else {
    return xalT18bMentionsListP(tail(xs), v, assocs);
  }
}

/** Validate that every method has a non-reserved name and mentions every trait type parameter. */
// local
function xalT18bChkMethods(ms: unknown, tps: unknown, assocs: unknown, tn: string): unknown {
  if ((ms === null)) {
    return cons(true, null);
  } else if ((al_truthy(xalPureBuiltinP(stringToSymbol(al_at(head(ms), 0n)))) ||
    al_truthy(xalPureSpecialP(stringToSymbol(al_at(head(ms), 0n)))))) {
    return cons(null, ("Trait error: method name " + al_at(head(ms), 0n) + " is reserved"));
  } else {
    const miss = xalT18bFirstUnmentioned(tps, head(ms), assocs);
    if ((miss === null)) {
      return xalT18bChkMethods(tail(ms), tps, assocs, tn);
    } else {
      return cons(
        null,
        ("Trait error: method " + al_at(head(ms), 0n) + " of trait " + tn + " does not mention type parameter " + miss)
      );
    }
  }
}

/** First trait type parameter never mentioned by method `m`. */
// local
function xalT18bFirstUnmentioned(tps: unknown, m: unknown, assocs: unknown): unknown {
  if ((tps === null)) {
    return null;
  } else if ((al_truthy(xalT18bMentionsListP(xalT18bParamTys(al_at(m, 1n), null), head(tps), assocs)) ||
    al_truthy(xalT18bMentionsP(al_at(m, 2n), head(tps), assocs)))) {
    return xalT18bFirstUnmentioned(tail(tps), m, assocs);
  } else {
    return head(tps);
  }
}

/** Register all method names of trait `tn` into `mmap`, rejecting cross-trait clashes. */
// local
function xalT18bRegMethods(ms: unknown, tn: string, mmap: unknown): unknown {
  if ((ms === null)) {
    return cons(true, mmap);
  } else {
    const mn = al_at(head(ms), 0n);
    if (mmap.has(mn)) {
      return cons(
        null,
        ("Trait error: method " + mn + " is declared by traits " + (mmap.get(mn) ?? null) + " and " + tn)
      );
    } else {
      return xalT18bRegMethods(tail(ms), tn, mapPut(mmap, mn, tn));
    }
  }
}

/** Register all associated type names of trait `tn` into `amap`, rejecting cross-trait clashes. */
// local
function xalT18bRegAssocs(ks: unknown, tn: string, amap: unknown): unknown {
  if ((ks === null)) {
    return cons(true, amap);
  } else {
    const an = head(ks);
    if (amap.has(an)) {
      return cons(
        null,
        ("Trait error: associated type " + an + " is declared by traits " + (amap.get(an) ?? null) + " and " + tn)
      );
    } else {
      return xalT18bRegAssocs(tail(ks), tn, mapPut(amap, an, tn));
    }
  }
}

/**
 * Validate one `(trait ...)` form: checks Rule 2 on every trait and registers effect-parameterized traits in `st`.
 * Context `st` = `#(etraits mmap insts pimpls gens other-impls assocs sigs)`.
 */
// local
function xalT18bAddTrait(f: unknown, st: unknown): unknown {
  const hdr = head(tail(f));
  const tn = stringDowncase(al_str(head(hdr)));
  return xalLetOk(
    (sp(xalT18bSplitTraitHdr(tail(hdr), tn, null, null, new Map())))(body(xalT18bTraitBody(tail(tail(f)), new Map(), null, null))),
    (() => {
      const tps = head(sp);
      const eps = tail(sp);
      const assocs = al_at(body, 0n);
      const methods = al_at(body, 1n);
      const supers = al_at(body, 2n);
      return xalLetOk(
        (_me(xalT18bChkMethodEffs(methods, eps, tn)))(),
        ((eps === null) ? cons(true, st) : ((tps === null) ? cons(null, ("Trait error: trait " + tn + " needs at least one type parameter")) : (() => {
          const tpStrs = xalT18bStrs(tps);
          return xalLetOk(
            (_dup(
              (
                (al_at(st, 0n)).has(tn)
                  ? cons(null, ("Trait error: duplicate trait " + tn))
                  : cons(true, null)
              )
            ))(
              _ms(xalT18bChkMethods(methods, tpStrs, assocs, tn)),
              vm(xalT18bBuildVarmap(eps, xalT18bPolMethods(methods, eps, new Map()), tn, new Map())),
              mm2(xalT18bRegMethods(methods, tn, al_at(st, 1n))),
              am2(xalT18bRegAssocs(mapKeys(assocs), tn, al_at(st, 6n)))
            ),
            (() => {
              const trec = [tn, tpStrs, eps, vm, assocs, methods, supers];
              return cons(
                true,
                [
                  mapPut(al_at(st, 0n), tn, trec),
                  mm2,
                  al_at(st, 2n),
                  al_at(st, 3n),
                  al_at(st, 4n),
                  al_at(st, 5n),
                  am2,
                  al_at(st, 7n)
                ]
              );
            })()
          );
        })()))
      );
    })()
  );
}

/** Collect all traits in `forms`, validating Rule 2 on every trait and indexing effect-parameterized traits. */
// local
function xalT18bCollectTraits(forms: unknown, st: unknown): unknown {
  if ((forms === null)) {
    return cons(true, st);
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("trait")) &&
    al_truthy(xalProperListP(head(forms))) &&
    pairp(tail(head(forms))) &&
    pairp(head(tail(head(forms)))) &&
    symbolp(head(head(tail(head(forms))))))) {
    return xalLetOk((st2(xalT18bAddTrait(head(forms), st)))(), xalT18bCollectTraits(tail(forms), st2));
  } else {
    return xalT18bCollectTraits(tail(forms), st);
  }
}

/** Reject shorthand `(a Trait)` constraints when `Trait` is an effect-parameterized trait (Section 3.2 rule 10). */
// local
function xalT18bChkShorthandList(ps: unknown, etraits: unknown, ctx: string): unknown {
  if ((!pairp(ps))) {
    return cons(true, null);
  } else if (al_eq(head(ps), sym(":where"))) {
    return cons(true, null);
  } else if ((pairp(head(ps)) &&
    al_truthy(xalProperListP(head(ps))) &&
    (xalProperListLen(head(ps)) >= 2n) &&
    symbolp(head(head(ps))))) {
    const bad = xalT18bFirstEtrait(tail(head(ps)), etraits);
    if ((!(bad === null))) {
      return cons(
        null,
        ("Type error: constraint (" + al_str(head(head(ps))) + " " + bad + ") in " + ctx + " must give the effect arguments of trait " + bad + "; write :where (" + bad + " " + al_str(head(head(ps))) + " !e)")
      );
    } else {
      return xalT18bChkShorthandList(tail(ps), etraits, ctx);
    }
  } else {
    return xalT18bChkShorthandList(tail(ps), etraits, ctx);
  }
}

/** First symbol in `ts` naming an effect-parameterized trait in `etraits`, or nil. */
// local
function xalT18bFirstEtrait(ts: unknown, etraits: unknown): unknown {
  if ((!pairp(ts))) {
    return null;
  } else if ((symbolp(head(ts)) && etraits.has(stringDowncase(al_str(head(ts)))))) {
    return stringDowncase(al_str(head(ts)));
  } else {
    return xalT18bFirstEtrait(tail(ts), etraits);
  }
}

/** Check every constrained generic and parameterized impl header in `forms` against Rule 10 shorthand. */
// local
function xalT18bChkAllShorthand(forms: unknown, etraits: unknown): unknown {
  if ((forms === null)) {
    return cons(true, null);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_truthy(xalT15cDefHeadP(head(f))) &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      al_truthy(xalProperListP(head(tail(f)))))) {
      return xalLetOk(
        (_r(xalT18bChkShorthandList(tail(head(tail(f))), etraits, stringDowncase(al_str(head(head(tail(f))))))))(),
        xalT18bChkAllShorthand(tail(forms), etraits)
      );
    } else if ((al_truthy(xalT15PimplP(f)) && pairp(head(tail(f))))) {
      return xalLetOk(
        (_r(xalT18bChkShorthandList(head(tail(f)), etraits, ("impl of " + stringDowncase(al_str(head(nth(2n, f))))))))(),
        xalT18bChkAllShorthand(tail(forms), etraits)
      );
    } else {
      return xalT18bChkAllShorthand(tail(forms), etraits);
    }
  }
}

/** Split impl head args `(T1 ... Tn [E1 ... Ek])` into `(cons types effs)` given `n` type params and `m` effect params. */
// local
function xalT18bSplitImplArgs(raw: unknown, n: bigint, m: bigint, tn: string): unknown {
  const lenR = xalProperListLen(raw);
  if ((lenR < n)) {
    return cons(
      null,
      ("Type error: trait " + tn + " expects " + al_str(n) + " type arguments, got " + al_str(lenR))
    );
  } else if ((lenR > al_wrap((n + m)))) {
    return cons(
      null,
      ("Impl error: too many effect arguments for trait " + tn + " (expected at most " + al_str(m) + ")")
    );
  } else {
    const tys = xalT18bTaken(raw, n);
    const effs = xalT15Dropn(raw, n);
    if ((!al_truthy(xalT18bEffArgListP(effs)))) {
      return cons(null, ("Impl error: invalid effect argument in impl of trait " + tn));
    } else {
      return cons(true, cons(tys, xalT18bPadEffs(effs, m)));
    }
  }
}

/** Pad an effect argument list to length `m` with `nil` (`!pure`). */
// local
function xalT18bPadEffs(es: unknown, m: bigint): unknown {
  if ((m <= 0n)) {
    return null;
  } else if (pairp(es)) {
    return cons(head(es), xalT18bPadEffs(tail(es), al_wrap((m - 1n))));
  } else {
    return cons(null, xalT18bPadEffs(null, al_wrap((m - 1n))));
  }
}

/** Normalize a list of effect args under `em` and allowed `eps`, failing if any effect var is disallowed. */
// local
function xalT18bNormEffList(es: unknown, em: unknown, eps: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return cons(true, reverse(acc));
  } else {
    const r = xalT18bEffNorm(head(es), em, eps);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalT18bNormEffList(tail(es), em, eps, cons(tail(r), acc));
    }
  }
}

/** Extract the declared effect clause from an impl member `def` form, returning `(cons ok norm-eff)`. */
// local
function xalT18bDefEff(d: unknown, em: unknown, eps: unknown): unknown {
  const rest0 = tail(tail(tail(d)));
  const rest1 = (
    (pairp(rest0) && al_truthy(xalArrowSymP(head(rest0))) && pairp(tail(rest0)))
      ? tail(tail(rest0))
      : rest0
  );
  const rawEff = (
    (pairp(rest1) && al_truthy(xalT18bMethodCapP(head(rest1))) && pairp(tail(rest1)))
      ? head(rest1)
      : null
  );
  return xalT18bEffNorm(rawEff, em, eps);
}

/** Check that every impl method's declared effect clause matches `norm(sigma(trait_method_eff))` (Rule 8). */
// local
function xalT18bChkImplEffs(ms: unknown, defs: unknown, em: unknown, eps: unknown, tn: string, ty: string): unknown {
  if ((ms === null)) {
    return cons(true, null);
  } else {
    const m = head(ms);
    const mn = al_at(m, 0n);
    const d = al_map_get_or(defs, mn, null);
    if ((d === null)) {
      return xalT18bChkImplEffs(tail(ms), defs, em, eps, tn, ty);
    } else {
      const exp = xalT18bEffNorm(al_at(m, 3n), em, eps);
      const got = xalT18bDefEff(d, em, eps);
      if (((head(exp) === null) || (head(got) === null) || (!(al_equal(tail(exp), tail(got)))))) {
        return cons(
          null,
          ("Impl error: method " + mn + " of trait " + tn + " for " + ty + " declares effects that differ from the trait")
        );
      } else {
        return xalT18bChkImplEffs(tail(ms), defs, em, eps, tn, ty);
      }
    }
  }
}

/** Find the first impure `(ep . eff)` binding of a concrete instance (or method with concrete cap), or nil if all pure. */
// local
function xalT18bImpureInfo(tr: unknown, ty: string, normEffs: unknown): unknown {
  const hit = xalT18bFirstImpureEp(al_at(tr, 2n), normEffs);
  if ((!(hit === null))) {
    return [al_at(tr, 0n), ty, head(hit), xalT18bEffFmt(tail(hit))];
  } else {
    const mhit = xalT18bFirstImpureMethod(al_at(tr, 5n), xalT15ZipMap(al_at(tr, 2n), normEffs, new Map()));
    if ((mhit === null)) {
      return null;
    } else {
      return [al_at(tr, 0n), ty, head(al_at(tr, 2n)), xalT18bEffFmt(mhit)];
    }
  }
}

/** First `(ep . eff)` pair where `eff` is non-empty, or nil. */
// local
function xalT18bFirstImpureEp(eps: unknown, effs: unknown): unknown {
  if (((eps === null) || (effs === null))) {
    return null;
  } else if ((!(head(effs) === null))) {
    return cons(head(eps), head(effs));
  } else {
    return xalT18bFirstImpureEp(tail(eps), tail(effs));
  }
}

/** First method whose normalized substituted effect is non-empty, or nil. */
// local
function xalT18bFirstImpureMethod(ms: unknown, em: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else {
    const r = xalT18bEffNorm(al_at(head(ms), 3n), em, null);
    if ((al_truthy(head(r)) && (!(tail(r) === null)))) {
      return tail(r);
    } else {
      return xalT18bFirstImpureMethod(tail(ms), em);
    }
  }
}

/** Format a concrete type tuple as space-separated canonical keys. */
// local
function xalT18bTupleText(tup: unknown): string {
  if ((tup === null)) {
    return "";
  } else if ((tail(tup) === null)) {
    return formatSexp(head(tup));
  } else {
    return (formatSexp(head(tup)) + " " + xalT18bTupleText(tail(tup)));
  }
}

/** Substitute effect map `em` (`"!e" -> norm-cap-list`) inside `(fn (...) R eff)` annotations of type `ty`. */
// local
function xalT18bSubstEffTy(ty: unknown, em: unknown): unknown {
  if ((!pairp(ty))) {
    return ty;
  } else if (al_eq(head(ty), sym("quote"))) {
    return ty;
  } else if (((al_truthy(xalT18bIs(head(ty), "fn")) || al_truthy(xalT18bIs(head(ty), "function"))) &&
    al_truthy(xalProperListP(ty)) &&
    (xalProperListLen(ty) === 4n))) {
    const ps = xalT18bSubstEffTyList(head(tail(ty)), em);
    const rt = xalT18bSubstEffTy(nth(2n, ty), em);
    const nr = xalT18bEffNorm(nth(3n, ty), em, null);
    const ne = (
      al_truthy(head(nr))
        ? ((tail(nr) === null) ? sym("!pure") : xalT18bEffToAst(tail(nr)))
        : nth(3n, ty)
    );
    return [head(ty), ps, rt, ne];
  } else {
    return cons(xalT18bSubstEffTy(head(ty), em), xalT18bSubstEffTyList(tail(ty), em));
  }
}

/** Apply `xal-t18b-subst-eff-ty` across a list of types. */
// local
function xalT18bSubstEffTyList(xs: unknown, em: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xalT18bSubstEffTy(head(xs), em), xalT18bSubstEffTyList(tail(xs), em));
  }
}

/** Substitute type bindings `bm` and effect bindings `em` in def `d`, updating its capability clause cleanly. */
// local
function xalT18bSubstDef(d: unknown, bm: unknown, em: unknown): unknown {
  const d1 = xalT15MapAnnots(
    d,
    ((ty) => {
      return xalT18bSubstEffTy(xalT15Tsubst(ty, bm), em);
    })
  );
  const rest0 = tail(tail(tail(d1)));
  const hasRet = (pairp(rest0) ? (al_truthy(xalArrowSymP(head(rest0))) ? pairp(tail(rest0)) : null) : null);
  const rest1 = (al_truthy(hasRet) ? tail(tail(rest0)) : rest0);
  const hasCap = (pairp(rest1) ? (al_truthy(xalT18bMethodCapP(head(rest1))) ? pairp(tail(rest1)) : null) : null);
  const body = (al_truthy(hasCap) ? tail(rest1) : rest1);
  const nr = (al_truthy(hasCap) ? xalT18bEffNorm(head(rest1), em, null) : cons(true, null));
  const ncap = (
    (al_truthy(hasCap) && al_truthy(head(nr)) && (!(tail(nr) === null)))
      ? xalT18bEffToAst(tail(nr))
      : null
  );
  const tail1 = ((ncap === null) ? body : cons(ncap, body));
  const tail2 = (al_truthy(hasRet) ? cons(head(rest0), cons(head(tail(rest0)), tail1)) : tail1);
  return cons(head(d1), cons(head(tail(d1)), cons(nth(2n, d1), tail2)));
}

/** Split impl member forms into `#(defs binds)`. */
// local
function xalT18bImplMembers(ms: unknown, defs: unknown, binds: unknown, tn: string): unknown {
  if ((!pairp(ms))) {
    return cons(true, [defs, binds]);
  } else if ((pairp(head(ms)) &&
    al_truthy(xalT15cDefHeadP(head(head(ms)))) &&
    pairp(tail(head(ms))) &&
    symbolp(head(tail(head(ms)))))) {
    const mn = stringDowncase(al_str(head(tail(head(ms)))));
    if (defs.has(mn)) {
      return cons(null, ("Impl error: method " + mn + " defined twice in an impl of " + tn));
    } else {
      return xalT18bImplMembers(tail(ms), mapPut(defs, mn, head(ms)), binds, tn);
    }
  } else if ((pairp(head(ms)) &&
    al_truthy(xalT18bIs(head(head(ms)), ":type")) &&
    (xalProperListLen(head(ms)) === 3n) &&
    symbolp(head(tail(head(ms)))))) {
    const an = al_str(head(tail(head(ms))));
    if (binds.has(an)) {
      return cons(null, ("Impl error: associated type " + an + " bound twice in an impl of " + tn));
    } else {
      return xalT18bImplMembers(tail(ms), defs, mapPut(binds, an, nth(2n, head(ms))), tn);
    }
  } else {
    return cons(null, ("Impl error: malformed impl member in an impl of " + tn));
  }
}

/** Check impl completeness: all methods defined or defaulted, no unknown methods, all associated types bound. */
// local
function xalT18bChkImplComplete(tr: unknown, defs: unknown, binds: unknown, what: string): unknown {
  const miss = xalT18bMissingMethod(al_at(tr, 5n), defs);
  const unk = xalT18bUnknownKey(mapKeys(defs), xalT18bMset(al_at(tr, 5n), new Map()));
  const unb = xalT18bUnknownKey(mapKeys(al_at(tr, 4n)), binds);
  const stray = xalT18bUnknownKey(mapKeys(binds), al_at(tr, 4n));
  if ((!(miss === null))) {
    return cons(
      null,
      ("Impl error: impl of trait " + al_at(tr, 0n) + " for " + what + " does not define method " + miss)
    );
  } else if ((!(unk === null))) {
    return cons(null, ("Impl error: " + unk + " is not a method of trait " + al_at(tr, 0n)));
  } else if ((!(unb === null))) {
    return cons(
      null,
      ("Impl error: impl of trait " + al_at(tr, 0n) + " for " + what + " does not bind associated type " + unb)
    );
  } else if ((!(stray === null))) {
    return cons(null, ("Impl error: " + stray + " is not an associated type of trait " + al_at(tr, 0n)));
  } else {
    return cons(true, null);
  }
}

/** First method with neither an impl def nor a default body. */
// local
function xalT18bMissingMethod(ms: unknown, defs: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((defs.has(al_at(head(ms), 0n)) || (!(al_at(head(ms), 5n) === null)))) {
    return xalT18bMissingMethod(tail(ms), defs);
  } else {
    return al_at(head(ms), 0n);
  }
}

/** Method names as a lookup map. */
// local
function xalT18bMset(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xalT18bMset(tail(ms), mapPut(acc, al_at(head(ms), 0n), true));
  }
}

/** First key in `ks` absent from map `m`. */
// local
function xalT18bUnknownKey(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (m.has(head(ks))) {
    return xalT18bUnknownKey(tail(ks), m);
  } else {
    return head(ks);
  }
}

/** Parse and register one concrete impl of an effect-parameterized trait. */
// local
function xalT18bAddCimpl(f: unknown, st: unknown): unknown {
  const head_2 = head(tail(f));
  const tn = stringDowncase(al_str(head(head_2)));
  const tr = ((al_at(st, 0n)).get(tn) ?? null);
  return xalLetOk(
    (sp(xalT18bSplitImplArgs(tail(head_2), xalProperListLen(al_at(tr, 1n)), xalProperListLen(al_at(tr, 2n)), tn)))(),
    (() => {
      const tup = head(sp);
      const effRaw = tail(sp);
      const ty = xalT18bTupleText(tup);
      const ev = xalT18bFirstEvar(effRaw);
      if ((!(ev === null))) {
        return cons(
          null,
          ("Impl error: concrete impl of trait " + tn + " for " + ty + " cannot use effect variable " + ev)
        );
      } else {
        return xalLetOk(
          (ne(xalT18bNormEffList(effRaw, new Map(), null, null)))(
            mb(xalT18bImplMembers(tail(tail(f)), new Map(), new Map(), tn)),
            _c(xalT18bChkImplComplete(tr, al_at(mb, 0n), al_at(mb, 1n), ty)),
            _e(xalT18bChkImplEffs(al_at(tr, 5n), al_at(mb, 0n), xalT15ZipMap(al_at(tr, 2n), ne, new Map()), null, tn, ty))
          ),
          (() => {
            const imp = xalT18bImpureInfo(tr, ty, ne);
            const inst = [tn, tup, ne, al_at(mb, 0n), al_at(mb, 1n), sym("concrete"), al_bool((imp === null)), imp];
            return cons(
              true,
              [
                al_at(st, 0n),
                al_at(st, 1n),
                mapPut(al_at(st, 2n), tn, xalAppendFast(al_map_get_or(al_at(st, 2n), tn, null), [inst])),
                al_at(st, 3n),
                al_at(st, 4n),
                al_at(st, 5n),
                al_at(st, 6n),
                al_at(st, 7n)
              ]
            );
          })()
        );
      }
    })()
  );
}

/** Split a parameterized impl parameter list `(iparam ... [:where c ...])` into `#(tdecls ieps wcs)`. */
// local
function xalT18bParsePimplHdr(ps: unknown, tdecls: unknown, ieps: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(true, [reverse(tdecls), reverse(ieps), null]);
  } else if (al_eq(head(ps), sym(":where"))) {
    if ((tail(ps) === null)) {
      return cons(null, "Type error: :where needs at least one constraint");
    } else {
      return cons(true, [reverse(tdecls), reverse(ieps), tail(ps)]);
    }
  } else if (al_truthy(xalSymBangP(head(ps)))) {
    if (al_truthy(xalEffVarSymP(head(ps)))) {
      return xalT18bParsePimplHdr(tail(ps), tdecls, cons(stringDowncase(al_str(head(ps))), ieps));
    } else {
      return cons(null, ("Impl error: invalid effect parameter " + stringDowncase(al_str(head(ps)))));
    }
  } else if (pairp(head(ps))) {
    return xalT18bParsePimplHdr(tail(ps), cons(xalT18bStrs(head(ps)), tdecls), ieps);
  } else {
    return xalT18bParsePimplHdr(tail(ps), cons([al_str(head(ps))], tdecls), ieps);
  }
}

/** First impl effect parameter in `ieps` not occurring in effect position of any `:where` constraint in `wcs`. */
// local
function xalT18bUndeterminedIep(ieps: unknown, wcs: unknown, etraits: unknown): unknown {
  if ((ieps === null)) {
    return null;
  } else if (al_truthy(xalT18bIepInWhereP(head(ieps), wcs, etraits))) {
    return xalT18bUndeterminedIep(tail(ieps), wcs, etraits);
  } else {
    return head(ieps);
  }
}

/** True when effect var `ep` appears in the effect argument position of at least one trait constraint in `wcs`. */
// local
function xalT18bIepInWhereP(ep: string, wcs: unknown, etraits: unknown): boolean {
  if ((!pairp(wcs))) {
    return null;
  } else {
    const c = head(wcs);
    if ((pairp(c) && symbolp(head(c)) && etraits.has(stringDowncase(al_str(head(c)))))) {
      const tr = (etraits.get(stringDowncase(al_str(head(c)))) ?? null);
      const ea = xalT15Dropn(tail(c), xalProperListLen(al_at(tr, 1n)));
      if (al_truthy(xalT18bEffMentionsP(ea, ep))) {
        return true;
      } else {
        return xalT18bIepInWhereP(ep, tail(wcs), etraits);
      }
    } else {
      return xalT18bIepInWhereP(ep, tail(wcs), etraits);
    }
  }
}

/** True when effect var string `ep` occurs inside effect list/atom `e`. */
// local
function xalT18bEffMentionsP(e: unknown, ep: string): boolean {
  if ((e === null)) {
    return null;
  } else if (symbolp(e)) {
    return al_equal(stringDowncase(al_str(e)), ep);
  } else if (pairp(e)) {
    return al_or(xalT18bEffMentionsP(head(e), ep), () => xalT18bEffMentionsP(tail(e), ep));
  } else {
    return null;
  }
}

/** Parse and register one parameterized impl of an effect-parameterized trait. */
// local
function xalT18bAddPimpl(f: unknown, st: unknown): unknown {
  const head_2 = nth(2n, f);
  const tn = stringDowncase(al_str(head(head_2)));
  const tr = ((al_at(st, 0n)).get(tn) ?? null);
  return xalLetOk(
    (ph(xalT18bParsePimplHdr(head(tail(f)), null, null)))(
      sp(xalT18bSplitImplArgs(tail(head_2), xalProperListLen(al_at(tr, 1n)), xalProperListLen(al_at(tr, 2n)), tn)),
      mb(xalT18bImplMembers(xalT15Dropn(f, 3n), new Map(), new Map(), tn))
    ),
    (() => {
      const tdecls = al_at(ph, 0n);
      const ieps = al_at(ph, 1n);
      const wcs = al_at(ph, 2n);
      const pats = head(sp);
      const peffs = tail(sp);
      const undet = xalT18bUndeterminedIep(ieps, wcs, al_at(st, 0n));
      if ((!(undet === null))) {
        return cons(
          null,
          ("Impl error: effect parameter " + undet + " of impl of trait " + tn + " is not determined by a :where constraint")
        );
      } else {
        return xalLetOk(
          (ne(xalT18bNormEffList(peffs, new Map(), ieps, null)))(
            _c(xalT18bChkImplComplete(tr, al_at(mb, 0n), al_at(mb, 1n), xalT18bTupleText(pats))),
            _e(xalT18bChkImplEffs(al_at(tr, 5n), al_at(mb, 0n), xalT15ZipMap(al_at(tr, 2n), ne, new Map()), ieps, tn, xalT18bTupleText(pats)))
          ),
          (() => {
            const pi = [tn, tdecls, ieps, wcs, pats, peffs, al_at(mb, 0n), al_at(mb, 1n)];
            return cons(
              true,
              [
                al_at(st, 0n),
                al_at(st, 1n),
                al_at(st, 2n),
                mapPut(al_at(st, 3n), tn, cons(pi, al_map_get_or(al_at(st, 3n), tn, null))),
                al_at(st, 4n),
                al_at(st, 5n),
                al_at(st, 6n),
                al_at(st, 7n)
              ]
            );
          })()
        );
      }
    })()
  );
}

/** True when `f` is an `(impl ...)` targeting a trait in `etraits`. */
// local
function xalT18bImplOfEtraitP(f: unknown, etraits: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            al_truthy(xalProperListP(f))
              ? (
                (xalProperListLen(f) >= 2n)
                  ? (() => {
                    const h = (al_truthy(xalT15PimplP(f)) ? nth(2n, f) : head(tail(f)));
                    return (pairp(h) && (symbolp(head(h)) && al_bool(etraits.has(stringDowncase(al_str(head(h)))))));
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

/** Collect all impls of effect-parameterized traits and index non-effect concrete impls for mixed constraints. */
// local
function xalT18bCollectImpls(forms: unknown, st: unknown): unknown {
  if ((forms === null)) {
    return cons(true, st);
  } else if (al_truthy(xalT18bImplOfEtraitP(head(forms), al_at(st, 0n)))) {
    return xalLetOk(
      (st2(
        (
          al_truthy(xalT15PimplP(head(forms)))
            ? xalT18bAddPimpl(head(forms), st)
            : xalT18bAddCimpl(head(forms), st)
        )
      ))(),
      xalT18bCollectImpls(tail(forms), st2)
    );
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("impl")) &&
    al_truthy(xalProperListP(head(forms))) &&
    (!al_truthy(xalT15PimplP(head(forms)))) &&
    pairp(head(tail(head(forms)))) &&
    symbolp(head(head(tail(head(forms))))) &&
    pairp(tail(head(tail(head(forms))))))) {
    const h = head(tail(head(forms)));
    const tn = stringDowncase(al_str(head(h)));
    const k = formatSexp(tail(h));
    return xalT18bCollectImpls(tail(forms), [
      al_at(st, 0n),
      al_at(st, 1n),
      al_at(st, 2n),
      al_at(st, 3n),
      al_at(st, 4n),
      mapPut(al_at(st, 5n), tn, cons(k, al_map_get_or(al_at(st, 5n), tn, null))),
      al_at(st, 6n),
      al_at(st, 7n)
    ]);
  } else {
    return xalT18bCollectImpls(tail(forms), st);
  }
}

/** First elements of a list of lists. */
// local
function xalT18bMapCar(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(head(head(xs)), xalT18bMapCar(tail(xs)));
  }
}

/** Two impl target patterns unify (ignoring effect arguments, per Rule 11). */
// local
function xalT18bUnifyPos(p: unknown, q: unknown, vp: unknown, vq: unknown): boolean {
  if ((symbolp(p) && (!(p === null)) && (!(member(al_str(p), vp) === null)))) {
    return true;
  } else if ((symbolp(q) && (!(q === null)) && (!(member(al_str(q), vq) === null)))) {
    return true;
  } else if ((pairp(p) &&
    pairp(q) &&
    al_eq(head(p), head(q)) &&
    (xalProperListLen(p) === xalProperListLen(q)))) {
    return xalT18bUnifyList(tail(p), tail(q), vp, vq);
  } else {
    return al_equal(formatSexp(p), formatSexp(q));
  }
}

/** Apply `xal-t18b-unify-pos` across equal-length pattern lists. */
// local
function xalT18bUnifyList(ps: unknown, qs: unknown, vp: unknown, vq: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else if (al_truthy(xalT18bUnifyPos(head(ps), head(qs), vp, vq))) {
    return xalT18bUnifyList(tail(ps), tail(qs), vp, vq);
  } else {
    return null;
  }
}

/** Coherence check (Rule 11): no two impls of one effect trait may have unifying target tuples (effects excluded). */
// local
function xalT18bChkOverlap(tns: unknown, st: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    const tn = head(tns);
    const cPats = xalT18bInstPats(al_map_get_or(al_at(st, 2n), tn, null), null);
    const pPats = xalT18bPimplPats(al_map_get_or(al_at(st, 3n), tn, null), null);
    const bad = xalT18bFirstOverlap(xalAppendFast(cPats, pPats));
    if ((bad === null)) {
      return xalT18bChkOverlap(tail(tns), st);
    } else {
      return cons(null, ("Impl error: overlapping impls of trait " + tn + " for " + bad));
    }
  }
}

/** Extract `(tuple . nil)` pairs for concrete instances. */
// local
function xalT18bInstPats(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else if (al_eq(al_at(head(is), 5n), sym("concrete"))) {
    return xalT18bInstPats(tail(is), cons(cons(al_at(head(is), 1n), null), acc));
  } else {
    return xalT18bInstPats(tail(is), acc);
  }
}

/** Extract `(pats . vars)` pairs for parameterized impls. */
// local
function xalT18bPimplPats(pis: unknown, acc: unknown): unknown {
  if ((pis === null)) {
    return acc;
  } else {
    return xalT18bPimplPats(tail(pis), cons(cons(al_at(head(pis), 4n), xalT18bMapCar(al_at(head(pis), 1n))), acc));
  }
}

/** First overlapping pair of `(pats . vars)` entries, formatted as `(<t1>) and (<t2>)`. */
// local
function xalT18bFirstOverlap(pats: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else {
    const hit = xalT18bOverlapWith(head(pats), tail(pats));
    if ((hit === null)) {
      return xalT18bFirstOverlap(tail(pats));
    } else {
      return hit;
    }
  }
}

/** Check one pattern against all later patterns. */
// local
function xalT18bOverlapWith(p: unknown, qs: unknown): unknown {
  if ((qs === null)) {
    return null;
  } else if (al_truthy(xalT18bUnifyList(head(p), head(head(qs)), tail(p), tail(head(qs))))) {
    return ("(" + xalT18bTupleText(head(p)) + ") and (" + xalT18bTupleText(head(head(qs))) + ")");
  } else {
    return xalT18bOverlapWith(p, tail(qs));
  }
}

/** Look up an instance of effect trait `tn` at exact concrete type tuple `tup`, or nil. */
export function xalT18bFindInst(tn: string, tup: unknown, st: unknown): unknown {
  return xalT18bFindInstLoop(al_map_get_or(al_at(st, 2n), tn, null), formatSexp(tup));
}

/** Loop helper of `xal-t18b-find-inst`. */
// local
function xalT18bFindInstLoop(is: unknown, k: string): unknown {
  if ((is === null)) {
    return null;
  } else if (al_equal(formatSexp(al_at(head(is), 1n)), k)) {
    return head(is);
  } else {
    return xalT18bFindInstLoop(tail(is), k);
  }
}

/** Check whether a concrete tuple `tup` satisfies plain trait `tn` in `other-impls`. */
// local
function xalT18bOtherImplP(tn: string, tup: unknown, st: unknown): boolean {
  return al_bool((!(member(formatSexp(tup), al_map_get_or(al_at(st, 5n), tn, null)) === null)));
}

/** Match a list of pattern types against concrete types over `vars`. */
// local
function xalT18bMatchList(ps: unknown, as: unknown, vars: unknown, bm: unknown, assocs: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(true, bm);
  } else {
    const r = xalT15Match(head(ps), head(as), vars, bm, assocs);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalT18bMatchList(tail(ps), tail(as), vars, tail(r), assocs);
    }
  }
}

/** True when every variable in `vars` is bound in `bm`. */
// local
function xalT18bAllBound(vars: unknown, bm: unknown): boolean {
  if ((vars === null)) {
    return true;
  } else if (bm.has(head(vars))) {
    return xalT18bAllBound(tail(vars), bm);
  } else {
    return null;
  }
}

/** Substitute `bm` across a list of types. */
// local
function xalT18bTsubstList(xs: unknown, bm: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xalT15Tsubst(head(xs), bm), xalT18bTsubstList(tail(xs), bm));
  }
}

/** Bind or variance-check effect arguments `eas` against concrete instance effects `ieffs` of trait `tr`. */
// local
function xalT18bMatchEffArgs(eas: unknown, ieffs: unknown, eps: unknown, varmap: unknown, em: unknown, iepSet: unknown, tn: string, ty: string): unknown {
  if (((eas === null) || (ieffs === null) || (eps === null))) {
    return cons(true, em);
  } else {
    const ea = head(eas);
    const actual = head(ieffs);
    const ep = head(eps);
    if ((al_truthy(xalEffVarSymP(ea)) && (!(member(stringDowncase(al_str(ea)), iepSet) === null)))) {
      const ev = stringDowncase(al_str(ea));
      const u = xalT18bEffUnion(al_map_get_or(em, ev, null), actual);
      return xalT18bMatchEffArgs(tail(eas), tail(ieffs), tail(eps), varmap, mapPut(em, ev, u), iepSet, tn, ty);
    } else {
      const nr = xalT18bEffNorm(ea, new Map(), null);
      if ((al_truthy(head(nr)) &&
        al_truthy(xalT18bEffCompatP((varmap.get(ep) ?? null), actual, tail(nr))))) {
        return xalT18bMatchEffArgs(tail(eas), tail(ieffs), tail(eps), varmap, em, iepSet, tn, ty);
      } else {
        return cons(
          null,
          [
            tn,
            ty,
            ep,
            xalT18bEffFmt(actual),
            xalT18bEffFmt((al_truthy(head(nr)) ? tail(nr) : null)),
            xalT18bVarName((varmap.get(ep) ?? null))
          ]
        );
      }
    }
  }
}

/** Check `:where` constraints `wcs` of a parameterized impl under `bm`, returning `(cons ok em)`. */
// local
function xalT18bPimplCheckCs(wcs: unknown, bm: unknown, em: unknown, ieps: unknown, st: unknown): unknown {
  if ((wcs === null)) {
    return cons(true, em);
  } else {
    const c = head(wcs);
    if ((!(pairp(c) && symbolp(head(c))))) {
      return cons(null, null);
    } else if ((al_at(st, 0n)).has(stringDowncase(al_str(head(c))))) {
      const tn2 = stringDowncase(al_str(head(c)));
      const tr2 = ((al_at(st, 0n)).get(tn2) ?? null);
      const n2 = xalProperListLen(al_at(tr2, 1n));
      const m2 = xalProperListLen(al_at(tr2, 2n));
      const tup2 = xalT18bTsubstList(xalT18bTaken(tail(c), n2), bm);
      const ea2 = xalT18bPadEffs(xalT15Dropn(tail(c), n2), m2);
      const inst2 = xalT18bFindInst(tn2, tup2, st);
      if ((inst2 === null)) {
        return cons(null, null);
      } else {
        const mr = xalT18bMatchEffArgs(ea2, al_at(inst2, 2n), al_at(tr2, 2n), al_at(tr2, 3n), em, ieps, tn2, xalT18bTupleText(tup2));
        if ((head(mr) === null)) {
          return cons(null, null);
        } else {
          return xalT18bPimplCheckCs(tail(wcs), bm, tail(mr), ieps, st);
        }
      }
    } else {
      const tn2 = stringDowncase(al_str(head(c)));
      const tup2 = xalT18bTsubstList(tail(c), bm);
      if (al_truthy(xalT18bOtherImplP(tn2, tup2, st))) {
        return xalT18bPimplCheckCs(tail(wcs), bm, em, ieps, st);
      } else {
        return cons(null, null);
      }
    }
  }
}

/** Check legacy single-parameter shorthand bounds in `tdecls`. */
// local
function xalT18bPimplShorthandOk(tdecls: unknown, bm: unknown, st: unknown): boolean {
  if ((tdecls === null)) {
    return true;
  } else if (al_truthy(xalT18bHasAllOther(tail(head(tdecls)), (bm.get(head(head(tdecls))) ?? null), st))) {
    return xalT18bPimplShorthandOk(tail(tdecls), bm, st);
  } else {
    return null;
  }
}

/** True when type `ty` implements every plain trait in `trs`. */
// local
function xalT18bHasAllOther(trs: unknown, ty: unknown, st: unknown): boolean {
  if ((trs === null)) {
    return true;
  } else if (al_truthy(xalT18bOtherImplP(stringDowncase(head(trs)), [ty], st))) {
    return xalT18bHasAllOther(tail(trs), ty, st);
  } else {
    return null;
  }
}

/** Try instantiating parameterized impl `pi` at concrete tuple `tup`; returns concrete instance vec or nil. */
// local
function xalT18bPimplTry(pi: unknown, tup: unknown, st: unknown): unknown {
  const vars = xalT18bMapCar(al_at(pi, 1n));
  const m = xalT18bMatchList(al_at(pi, 4n), tup, vars, new Map(), new Map());
  if (((head(m) === null) ||
    (!(al_truthy(xalT18bAllBound(vars, tail(m))))) ||
    (!(al_truthy(xalT18bPimplShorthandOk(al_at(pi, 1n), tail(m), st)))))) {
    return null;
  } else {
    const cr = xalT18bPimplCheckCs(al_at(pi, 3n), tail(m), new Map(), al_at(pi, 2n), st);
    if ((head(cr) === null)) {
      return null;
    } else {
      const em = tail(cr);
      const nr = xalT18bNormEffList(al_at(pi, 5n), em, null, null);
      if ((head(nr) === null)) {
        return null;
      } else {
        const tr = ((al_at(st, 0n)).get(al_at(pi, 0n)) ?? null);
        const ty = xalT18bTupleText(tup);
        const sdefs = xalT18bSubstDefs(mapKeys(al_at(pi, 6n)), al_at(pi, 6n), tail(m), em, new Map());
        const sbinds = xalT18bSubstBinds(mapKeys(al_at(pi, 7n)), al_at(pi, 7n), tail(m), new Map());
        const imp = xalT18bImpureInfo(tr, ty, tail(nr));
        return [al_at(pi, 0n), tup, tail(nr), sdefs, sbinds, sym("param"), al_bool((imp === null)), imp];
      }
    }
  }
}

/** Substitute type bindings `bm` and effect bindings `em` into every member def map entry. */
// local
function xalT18bSubstDefs(ks: unknown, defs: unknown, bm: unknown, em: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xalT18bSubstDefs(tail(ks), defs, bm, em, mapPut(acc, head(ks), xalT18bSubstDef((defs.get(head(ks)) ?? null), bm, em)));
  }
}

/** Substitute type bindings `bm` into associated-type binding map entries. */
// local
function xalT18bSubstBinds(ks: unknown, binds: unknown, bm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xalT18bSubstBinds(tail(ks), binds, bm, mapPut(acc, head(ks), xalT15Tsubst((binds.get(head(ks)) ?? null), bm)));
  }
}

/** Add instance `inst` to `st` if not already present. */
// local
function xalT18bAddInst(inst: unknown, st: unknown): unknown {
  if (((inst === null) || (!(xalT18bFindInst(al_at(inst, 0n), al_at(inst, 1n), st) === null)))) {
    return st;
  } else {
    return [
      al_at(st, 0n),
      al_at(st, 1n),
      mapPut(al_at(st, 2n), al_at(inst, 0n), xalAppendFast(al_map_get_or(al_at(st, 2n), al_at(inst, 0n), null), [inst])),
      al_at(st, 3n),
      al_at(st, 4n),
      al_at(st, 5n),
      al_at(st, 6n),
      al_at(st, 7n)
    ];
  }
}

/** Collect closed type annotations from defs and impl targets as demand for parameterized impls. */
// local
function xalT18bDemand(forms: unknown, st: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return xalT18bDemandInsts(mapKeys(al_at(st, 2n)), st, acc);
  } else if ((pairp(head(forms)) &&
    al_truthy(xalT15cDefHeadP(head(head(forms)))) &&
    al_truthy(xalProperListP(head(forms))) &&
    (xalProperListLen(head(forms)) >= 4n) &&
    symbolp(head(tail(head(forms)))))) {
    const d = head(forms);
    const rest0 = tail(tail(tail(d)));
    const rt = (
      (pairp(rest0) && al_truthy(xalArrowSymP(head(rest0))) && pairp(tail(rest0)))
        ? [head(tail(rest0))]
        : null
    );
    return xalT18bDemand(tail(forms), st, xalT18bSubterms(xalAppendFast(xalT18bParamTys(nth(2n, d), null), rt), acc));
  } else {
    return xalT18bDemand(tail(forms), st, acc);
  }
}

/** Add concrete instance tuple types to the demand list. */
// local
function xalT18bDemandInsts(tns: unknown, st: unknown, acc: unknown): unknown {
  if ((tns === null)) {
    return acc;
  } else {
    return xalT18bDemandInsts(tail(tns), st, xalT18bDemandInstList(((al_at(st, 2n)).get(head(tns)) ?? null), acc));
  }
}

/** Add each instance's tuple types to demand. */
// local
function xalT18bDemandInstList(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    return xalT18bDemandInstList(tail(is), xalT18bSubterms(al_at(head(is), 1n), acc));
  }
}

/** Extract key-deduplicated type subterms from a type stack. */
// local
function xalT18bSubterms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((pairp(head(stk)) && al_truthy(xalProperListP(head(stk))) && symbolp(head(head(stk))))) {
    return xalT18bSubterms(xalAppendFast(tail(head(stk)), tail(stk)), xalT18bAddTy(head(stk), acc));
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (!al_truthy(xalT15KwP(head(stk)))) &&
    (!al_truthy(xalSymBangP(head(stk)))))) {
    return xalT18bSubterms(tail(stk), xalT18bAddTy(head(stk), acc));
  } else {
    return xalT18bSubterms(tail(stk), acc);
  }
}

/** Add `ty` to `acc` if its key is absent. */
// local
function xalT18bAddTy(ty: unknown, acc: unknown): unknown {
  if (al_truthy(xalT18bTyMem(formatSexp(ty), acc))) {
    return acc;
  } else {
    return cons(ty, acc);
  }
}

/** True when key `k` matches some type in `tys`. */
// local
function xalT18bTyMem(k: string, tys: unknown): boolean {
  if ((tys === null)) {
    return null;
  } else if (al_equal(formatSexp(head(tys)), k)) {
    return true;
  } else {
    return xalT18bTyMem(k, tail(tys));
  }
}

/** Run bounded fixpoint instantiation of parameterized impls against demanded types. */
// local
function xalT18bInstFix(dem: unknown, st: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return st;
  } else {
    const st2 = xalT18bInstRound(mapKeys(al_at(st, 3n)), dem, st);
    if ((xalT18bInstCount(mapKeys(al_at(st2, 2n)), st2, 0n) === xalT18bInstCount(mapKeys(al_at(st, 2n)), st, 0n))) {
      return st2;
    } else {
      return xalT18bInstFix(dem, st2, al_wrap((fuel - 1n)));
    }
  }
}

/** Count total concrete instances in `st`. */
// local
function xalT18bInstCount(tns: unknown, st: unknown, n: bigint): bigint {
  if ((tns === null)) {
    return n;
  } else {
    return xalT18bInstCount(tail(tns), st, al_wrap((n + xalProperListLen(((al_at(st, 2n)).get(head(tns)) ?? null)))));
  }
}

/** One round trying every parameterized impl over matching demanded tuples. */
// local
function xalT18bInstRound(tns: unknown, dem: unknown, st: unknown): unknown {
  if ((tns === null)) {
    return st;
  } else {
    return xalT18bInstRound(tail(tns), dem, xalT18bInstPimpls(((al_at(st, 3n)).get(head(tns)) ?? null), dem, st));
  }
}

/** Try each parameterized impl in `pis`. */
// local
function xalT18bInstPimpls(pis: unknown, dem: unknown, st: unknown): unknown {
  if ((pis === null)) {
    return st;
  } else {
    return xalT18bInstPimpls(tail(pis), dem, xalT18bInstTuples(head(pis), xalT18bPimplCands(al_at(head(pis), 4n), xalT18bMapCar(al_at(head(pis), 1n)), dem), st));
  }
}

/** Candidate tuples for parameterized impl patterns from demanded types. */
// local
function xalT18bPimplCands(pats: unknown, vars: unknown, dem: unknown): unknown {
  if ((pats === null)) {
    return [null];
  } else {
    return xalT18bCross(xalT18bPosCands(head(pats), vars, dem, null), xalT18bPimplCands(tail(pats), vars, dem), null);
  }
}

/** Demanded types matching one pattern position. */
// local
function xalT18bPosCands(p: unknown, vars: unknown, dem: unknown, acc: unknown): unknown {
  if ((dem === null)) {
    return acc;
  } else if (al_truthy(head(xalT15Match(p, head(dem), vars, new Map(), new Map())))) {
    return xalT18bPosCands(p, vars, tail(dem), cons(head(dem), acc));
  } else {
    return xalT18bPosCands(p, vars, tail(dem), acc);
  }
}

/** Bounded Cartesian product. */
// local
function xalT18bCross(xs: unknown, rest: unknown, acc: unknown): unknown {
  if (((xs === null) || (xalProperListLen(acc) > 256n))) {
    return acc;
  } else {
    return xalT18bCross(tail(xs), rest, xalAppendFast(xalT18bConsEach(head(xs), rest, null), acc));
  }
}

/** Prefix `x` onto each tuple in `ts`. */
// local
function xalT18bConsEach(x: unknown, ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xalT18bConsEach(x, tail(ts), cons(cons(x, head(ts)), acc));
  }
}

/** Try `pi` on every candidate tuple in `tuples`. */
// local
function xalT18bInstTuples(pi: unknown, tuples: unknown, st: unknown): unknown {
  if ((tuples === null)) {
    return st;
  } else {
    return xalT18bInstTuples(pi, tail(tuples), xalT18bAddInst(xalT18bPimplTry(pi, head(tuples), st), st));
  }
}

/** Try serving an on-demand missing instance `(tn . tup)` from parameterized impls. */
// local
function xalT18bServeNeed(need: unknown, st: unknown): unknown {
  return xalT18bServeLoop(al_map_get_or(al_at(st, 3n), head(need), null), tail(need), st);
}

/** Loop helper of `xal-t18b-serve-need`. */
// local
function xalT18bServeLoop(pis: unknown, tup: unknown, st: unknown): unknown {
  if ((pis === null)) {
    return null;
  } else {
    const i = xalT18bPimplTry(head(pis), tup, st);
    if ((i === null)) {
      return xalT18bServeLoop(tail(pis), tup, st);
    } else {
      return i;
    }
  }
}

/** Split generic header `(g ... [:where c ...])` into `#(name tvars geps cs)`. */
// local
function xalT18bParseGenHdr(hdr: unknown): unknown {
  const g = stringDowncase(al_str(head(hdr)));
  const sw = xalT18bSplitWhere(tail(hdr), null);
  return xalT18bSplitGenPre(head(sw), g, null, null, (al_eq(tail(sw), sym("none")) ? null : tail(sw)));
}

/** Split a list at `:where` into `(cons pre post)` (`'none` if absent). */
// local
function xalT18bSplitWhere(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(reverse(acc), sym("none"));
  } else if (al_eq(head(xs), sym(":where"))) {
    return cons(reverse(acc), tail(xs));
  } else {
    return xalT18bSplitWhere(tail(xs), cons(head(xs), acc));
  }
}

/** Partition generic pre-`:where` params into type vars, shorthand constraints, and effect vars. */
// local
function xalT18bSplitGenPre(ps: unknown, g: string, tvs: unknown, eps: unknown, cs: unknown): unknown {
  if ((!pairp(ps))) {
    return [g, reverse(tvs), reverse(eps), cs];
  } else if (al_truthy(xalSymBangP(head(ps)))) {
    return xalT18bSplitGenPre(tail(ps), g, tvs, cons(stringDowncase(al_str(head(ps))), eps), cs);
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))))) {
    return xalT18bSplitGenPre(tail(ps), g, cons(al_str(head(head(ps))), tvs), eps, xalT18bShorthandCs(tail(head(ps)), head(head(ps)), cs));
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xalT18bSplitGenPre(tail(ps), g, cons(al_str(head(ps)), tvs), eps, cs);
  } else {
    return xalT18bSplitGenPre(tail(ps), g, tvs, eps, cs);
  }
}

/** Expand `(a T1 T2)` into `(T1 a)` and `(T2 a)` constraints. */
// local
function xalT18bShorthandCs(trs: unknown, v: unknown, cs: unknown): unknown {
  if ((!pairp(trs))) {
    return cs;
  } else {
    return xalT18bShorthandCs(tail(trs), v, cons([head(trs), v], cs));
  }
}

/** True when constraint list `cs` mentions at least one trait in `etraits`. */
// local
function xalT18bCsUsesEtraitP(cs: unknown, etraits: unknown): boolean {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    etraits.has(stringDowncase(al_str(head(head(cs))))))) {
    return true;
  } else {
    return xalT18bCsUsesEtraitP(tail(cs), etraits);
  }
}

/** Validate every constraint of an effect-trait constrained generic `g`. */
// local
function xalT18bChkGenCs(cs: unknown, geps: unknown, st: unknown, g: string): unknown {
  if ((cs === null)) {
    return cons(true, null);
  } else if ((!(pairp(head(cs)) && al_truthy(xalProperListP(head(cs))) && symbolp(head(head(cs)))))) {
    return cons(null, ("Type error: malformed constraint in " + g));
  } else if (al_eq(head(head(cs)), sym("="))) {
    if (((xalProperListLen(head(cs)) === 3n) &&
      pairp(head(tail(head(cs)))) &&
      symbolp(head(head(tail(head(cs))))) &&
      (al_at(st, 6n)).has(al_str(head(head(tail(head(cs)))))))) {
      return xalT18bChkGenCs(tail(cs), geps, st, g);
    } else {
      return cons(null, ("Type error: malformed equality constraint in " + g));
    }
  } else if ((al_at(st, 0n)).has(stringDowncase(al_str(head(head(cs)))))) {
    const tn = stringDowncase(al_str(head(head(cs))));
    const tr = ((al_at(st, 0n)).get(tn) ?? null);
    const n = xalProperListLen(al_at(tr, 1n));
    const m = xalProperListLen(al_at(tr, 2n));
    const argc = xalProperListLen(tail(head(cs)));
    if (((argc < n) || (argc > al_wrap((n + m))))) {
      return cons(
        null,
        ("Type error: trait " + tn + " expects " + al_str(n) + " type arguments, got " + al_str(argc))
      );
    } else {
      const ea = xalT15Dropn(tail(head(cs)), n);
      const bad = xalT18bFirstUndeclEff(ea, geps);
      if ((!(bad === null))) {
        return cons(null, ("Type error: undeclared effect variable " + bad + " in :where of " + g));
      } else {
        return xalT18bChkGenCs(tail(cs), geps, st, g);
      }
    }
  } else {
    return xalT18bChkGenCs(tail(cs), geps, st, g);
  }
}

/** Solve a constraint list over all instances (pure and impure), returning a list of `#(tm em imp)` solutions. */
// local
function xalT18bSolveCs(cs: unknown, tvars: unknown, geps: unknown, sols: unknown, st: unknown): unknown {
  if (((sols === null) || (cs === null))) {
    return sols;
  } else if ((xalProperListLen(sols) > 64n)) {
    return sols;
  } else {
    return xalT18bSolveCs(tail(cs), tvars, geps, xalT18bSolveOne(head(cs), tvars, geps, sols, st, null), st);
  }
}

/** Extend every partial solution by one constraint `c`. */
// local
function xalT18bSolveOne(c: unknown, tvars: unknown, geps: unknown, sols: unknown, st: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return acc;
  } else {
    return xalT18bSolveOne(c, tvars, geps, tail(sols), st, xalAppendFast(xalT18bExtSol(c, tvars, geps, head(sols), st), acc));
  }
}

/** All extensions of one partial solution `#(tm em imp)` by constraint `c`. */
// local
function xalT18bExtSol(c: unknown, tvars: unknown, geps: unknown, sol: unknown, st: unknown): unknown {
  const tn = stringDowncase(al_str(head(c)));
  const tm = al_at(sol, 0n);
  const em = al_at(sol, 1n);
  const imp = al_at(sol, 2n);
  if (al_eq(head(c), sym("="))) {
    const a = xalT18bNormProj(xalT15Tsubst(head(tail(c)), tm), st);
    const b = xalT18bNormProj(xalT15Tsubst(nth(2n, c), tm), st);
    if ((al_truthy(head(a)) && al_truthy(head(b)) && al_equal(formatSexp(tail(a)), formatSexp(tail(b))))) {
      return [sol];
    } else {
      return null;
    }
  } else if ((al_at(st, 0n)).has(tn)) {
    const tr = ((al_at(st, 0n)).get(tn) ?? null);
    const n = xalProperListLen(al_at(tr, 1n));
    const m = xalProperListLen(al_at(tr, 2n));
    const targs = xalT18bTaken(tail(c), n);
    const eargs = xalT18bPadEffs(xalT15Dropn(tail(c), n), m);
    return xalT18bExtEtrait(tr, targs, eargs, tvars, geps, tm, em, imp, al_map_get_or(al_at(st, 2n), tn, null), null);
  } else {
    const tup = xalT18bTsubstList(tail(c), tm);
    if (al_truthy(xalT18bOtherImplP(tn, tup, st))) {
      return [sol];
    } else {
      return null;
    }
  }
}

/** Extend a solution over every instance of effect trait `tr` matching `targs` and `eargs`. */
// local
function xalT18bExtEtrait(tr: unknown, targs: unknown, eargs: unknown, tvars: unknown, geps: unknown, tm: unknown, em: unknown, imp: unknown, is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    const inst = head(is);
    const m = xalT18bMatchList(targs, al_at(inst, 1n), tvars, tm, new Map());
    if ((head(m) === null)) {
      return xalT18bExtEtrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is), acc);
    } else {
      const er = xalT18bMatchEffArgs(eargs, al_at(inst, 2n), al_at(tr, 2n), al_at(tr, 3n), em, geps, al_at(tr, 0n), xalT18bTupleText(al_at(inst, 1n)));
      if ((head(er) === null)) {
        return xalT18bExtEtrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is), acc);
      } else {
        const imp2 = ((!(imp === null)) ? imp : al_at(inst, 7n));
        return xalT18bExtEtrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is), cons([tail(m), tail(er), imp2], acc));
      }
    }
  }
}

/** Normalize an associated-type projection `(Assoc T ...)` through the effect-trait instance table. */
// local
function xalT18bNormProj(ty: unknown, st: unknown): unknown {
  if ((!pairp(ty))) {
    return cons(true, ty);
  } else if (al_eq(head(ty), sym("quote"))) {
    return cons(true, ty);
  } else if ((symbolp(head(ty)) && (al_at(st, 6n)).has(al_str(head(ty))))) {
    const an = al_str(head(ty));
    const tn = ((al_at(st, 6n)).get(an) ?? null);
    const inst = xalT18bFindInst(tn, tail(ty), st);
    if ((inst === null)) {
      return cons(null, ("Type error: projection (" + an + " " + xalT18bTupleText(tail(ty)) + ") has no impl"));
    } else {
      return cons(true, al_map_get_or(al_at(inst, 4n), an, null));
    }
  } else {
    return cons(true, ty);
  }
}

/** Collect constrained type variables appearing in `cs`. */
// local
function xalT18bCsVars(cs: unknown, tvars: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xalT18bCsVars(tail(cs), tvars, xalT18bVarsIn([head(cs)], tvars, acc));
  }
}

/** Collect variables from `tvars` occurring in `stk`. */
// local
function xalT18bVarsIn(stk: unknown, tvars: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    return xalT18bVarsIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tvars, acc);
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (!(member(al_str(head(stk)), tvars) === null)) &&
    (member(al_str(head(stk)), acc) === null))) {
    return xalT18bVarsIn(tail(stk), tvars, cons(al_str(head(stk)), acc));
  } else {
    return xalT18bVarsIn(tail(stk), tvars, acc);
  }
}

/** Deduplicate full solutions and mark each with `pure-p` (checking the generic's own substituted effect clause too). */
// local
function xalT18bFinishSols(sols: unknown, cvars: unknown, f: unknown, geps: unknown, acc: unknown, seen: unknown): unknown {
  if ((sols === null)) {
    return reverse(acc);
  } else {
    const s = head(sols);
    const tm = al_at(s, 0n);
    const em = al_at(s, 1n);
    const imp = al_at(s, 2n);
    if ((!(al_truthy(xalT18bAllBound(cvars, tm))))) {
      return xalT18bFinishSols(tail(sols), cvars, f, geps, acc, seen);
    } else {
      const k = formatSexp(xalT18bSolTuple(tm, cvars));
      if (seen.has(k)) {
        return xalT18bFinishSols(tail(sols), cvars, f, geps, acc, seen);
      } else {
        const de = xalT18bDefEff(f, em, null);
        const pureP = ((imp === null) ? (al_truthy(head(de)) ? al_bool((tail(de) === null)) : null) : null);
        return xalT18bFinishSols(tail(sols), cvars, f, geps, cons([tm, em, pureP, imp], acc), mapPut(seen, k, true));
      }
    }
  }
}

/** Tuple of bound types for `cvars` in order. */
// local
function xalT18bSolTuple(tm: unknown, cvars: unknown): unknown {
  if ((cvars === null)) {
    return null;
  } else {
    return cons((tm.get(head(cvars)) ?? null), xalT18bSolTuple(tm, tail(cvars)));
  }
}

/** Collect and solve every constrained generic in `forms` whose constraints mention an effect trait. */
// local
function xalT18bCollectGens(forms: unknown, st: unknown, gens: unknown): unknown {
  if ((forms === null)) {
    return cons(true, gens);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_truthy(xalT15cDefHeadP(head(f))) &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      al_truthy(xalProperListP(head(tail(f)))))) {
      const gh = xalT18bParseGenHdr(head(tail(f)));
      const g = al_at(gh, 0n);
      const tvars = al_at(gh, 1n);
      const geps = al_at(gh, 2n);
      const cs = al_at(gh, 3n);
      if ((!(al_truthy(xalT18bCsUsesEtraitP(cs, al_at(st, 0n)))))) {
        return xalT18bCollectGens(tail(forms), st, gens);
      } else {
        return xalLetOk(
          (_c(xalT18bChkGenCs(cs, geps, st, g)))(),
          (() => {
            const cvars = xalT18bCsVars(cs, tvars, null);
            const raw = xalT18bSolveCs(cs, tvars, geps, [[new Map(), new Map(), null]], st);
            const sols = xalT18bFinishSols(raw, cvars, f, geps, null, new Map());
            return xalT18bCollectGens(tail(forms), st, mapPut(gens, g, [g, tvars, geps, cvars, cs, f, sols]));
          })()
        );
      }
    } else {
      return xalT18bCollectGens(tail(forms), st, gens);
    }
  }
}

/** Index of last `/` in string `s`, or -1 if absent (used for module-flattened `m/make-s` constructors). */
// local
function xalT18bLastSlash(s: string, i: bigint, last: bigint): bigint {
  if ((i >= al_len(s))) {
    return last;
  } else if ((al_at(s, i) === 47n)) {
    return xalT18bLastSlash(s, al_wrap((i + 1n)), i);
  } else {
    return xalT18bLastSlash(s, al_wrap((i + 1n)), last);
  }
}

/** Register struct constructor (`make-s` and module-flattened `m/make-s`) and field-accessor signatures into `sigs`. */
// local
function xalT18bStructSigs(f: unknown, sigs: unknown): unknown {
  const hdr = head(tail(f));
  const isP = (pairp(hdr) ? xalProperListP(hdr) : null);
  const sn = (al_truthy(isP) ? head(hdr) : hdr);
  const rawTps = (al_truthy(isP) ? tail(hdr) : null);
  const tvs = xalT18bStructTvs(rawTps, null);
  const selfTy = (al_truthy(isP) ? hdr : sn);
  const fs = (
    (pairp(tail(tail(f))) && pairp(head(tail(tail(f)))) && pairp(head(head(tail(tail(f))))))
      ? head(tail(tail(f)))
      : tail(tail(f))
  );
  const ftys = xalT18bParamTys(fs, null);
  const sstr = stringDowncase(al_str(sn));
  const sl = xalT18bLastSlash(sstr, 0n, -1n);
  const ctorSig = [tvs, ftys, selfTy];
  const s1 = mapPut(sigs, ("make-" + sstr), ctorSig);
  const s2 = (
    (sl >= 0n)
      ? mapPut(s1, (al_sub(sstr, 0n, al_wrap((sl + 1n))) + "make-" + al_sub(sstr, al_wrap((sl + 1n)), al_len(sstr))), ctorSig)
      : s1
  );
  return xalT18bStructAccSigs(sstr, tvs, selfTy, fs, s2);
}

/** Extract type-variable names (excluding effect variables) from a struct header tail. */
// local
function xalT18bStructTvs(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)) && (!al_truthy(xalSymBangP(head(ps)))))) {
    return xalT18bStructTvs(tail(ps), cons(al_str(head(ps)), acc));
  } else {
    return xalT18bStructTvs(tail(ps), acc);
  }
}

/** Register `struct-field` accessor and `struct-with-field` updater signatures for each field. */
// local
function xalT18bStructAccSigs(sstr: string, tvs: unknown, selfTy: unknown, fs: unknown, sigs: unknown): unknown {
  if ((!pairp(fs))) {
    return sigs;
  } else {
    const fl = head(fs);
    if ((pairp(fl) && symbolp(head(fl)) && pairp(tail(fl)))) {
      const fn = stringDowncase(al_str(head(fl)));
      const ft = head(tail(fl));
      const s1 = mapPut(sigs, (sstr + "-" + fn), [tvs, [selfTy], ft]);
      const s2 = mapPut(s1, (sstr + "-with-" + fn), [tvs, [selfTy, ft], selfTy]);
      return xalT18bStructAccSigs(sstr, tvs, selfTy, tail(fs), s2);
    } else {
      return xalT18bStructAccSigs(sstr, tvs, selfTy, tail(fs), sigs);
    }
  }
}

/** Collect plain def and struct constructor/accessor signatures `(tvars ptys ret)` for local type inference. */
// local
function xalT18bCollectPsigs(forms: unknown, gens: unknown, sigs: unknown): unknown {
  if ((forms === null)) {
    return sigs;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) &&
      al_truthy(xalProperListP(f)) &&
      pairp(tail(f)))) {
      return xalT18bCollectPsigs(tail(forms), gens, xalT18bStructSigs(f, sigs));
    } else if ((pairp(f) &&
      al_truthy(xalT15cDefHeadP(head(f))) &&
      al_truthy(xalProperListP(f)) &&
      (xalProperListLen(f) >= 4n) &&
      al_truthy(xalProperListP(nth(2n, f))))) {
      const hdr = head(tail(f));
      const nm = (pairp(hdr) ? head(hdr) : hdr);
      const low = (symbolp(nm) ? stringDowncase(al_str(nm)) : "");
      const rest0 = tail(tail(tail(f)));
      const rt = (
        (pairp(rest0) && al_truthy(xalArrowSymP(head(rest0))) && pairp(tail(rest0)))
          ? head(tail(rest0))
          : null
      );
      return xalT18bCollectPsigs(tail(forms), gens, (
        (symbolp(nm) && (!gens.has(low)))
          ? mapPut(sigs, low, [(pairp(hdr) ? al_at(xalT18bParseGenHdr(hdr), 1n) : null), xalT18bParamTys(nth(2n, f), null), rt])
          : sigs
      ));
    } else {
      return xalT18bCollectPsigs(tail(forms), gens, sigs);
    }
  }
}

/** True when def form `f` declares a concrete capability clause (and no contracts). */
// local
function xalT18bUncontractedEffDefP(f: unknown): boolean {
  if ((!(pairp(f) &&
    al_truthy(xalT15cDefHeadP(head(f))) &&
    al_truthy(xalProperListP(f)) &&
    (xalProperListLen(f) >= 4n)))) {
    return null;
  } else {
    const rest0 = tail(tail(tail(f)));
    const rest1 = (
      (pairp(rest0) && al_truthy(xalArrowSymP(head(rest0))) && pairp(tail(rest0)))
        ? tail(tail(rest0))
        : rest0
    );
    return (
      pairp(rest1)
        ? (
          al_truthy(xalT15cCapFormP(head(rest1)))
            ? (pairp(tail(rest1)) && al_bool((!al_truthy(xalT18bHasContractP(tail(rest1))))))
            : null
        )
        : null
    );
  }
}

/** True when any leading clause of a def body is `requires`, `ensures`, or `decreases`. */
// local
function xalT18bHasContractP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) &&
    symbolp(head(head(xs))) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(xs))));
      return (al_equal(h, "requires") || (al_equal(h, "ensures") || al_equal(h, "decreases")));
    })()))) {
    return true;
  } else {
    return null;
  }
}

/** Map lowercased top-level def names to their forms and seed requested targets when `roots` is nil. */
// local
function xalT18bReachSeeds(forms: unknown, defs: unknown, seeds: unknown): unknown {
  if ((forms === null)) {
    return cons(defs, seeds);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xalT15cDefHeadP(head(f))) && pairp(tail(f)))) {
      const hdr = head(tail(f));
      const nm = (pairp(hdr) ? head(hdr) : hdr);
      const low = (symbolp(nm) ? stringDowncase(al_str(nm)) : "");
      const defs2 = ((al_len(low) > 0n) ? mapPut(defs, low, f) : defs);
      const effOnly = xalT18bUncontractedEffDefP(f);
      return xalT18bReachSeeds(tail(forms), defs2, (al_truthy(effOnly) ? seeds : cons(f, seeds)));
    } else if ((pairp(f) && al_truthy(member(head(f), [sym("law"), sym("bidi-law"), sym("verify-theorem")])))) {
      return xalT18bReachSeeds(tail(forms), defs, cons(f, seeds));
    } else if ((pairp(f) &&
      (!(al_truthy(member(
        head(f),
        [
          sym("trait"),
          sym("impl"),
          sym("struct"),
          sym("defstruct"),
          sym("data"),
          sym("type"),
          sym("export"),
          sym("export-c"),
          sym("extern-c")
        ]
      )))))) {
      return xalT18bReachSeeds(tail(forms), defs, cons(f, seeds));
    } else {
      return xalT18bReachSeeds(tail(forms), defs, seeds);
    }
  }
}

/** Match requested `--roots` names against lowercased def keys (exact or `m/root` suffix). */
// local
function xalT18bMatchRoot(r: string, keys: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const rl = stringDowncase(r);
    const hit = (
      al_equal(k, rl) ||
      (
        al_bool((al_len(k) > al_len(rl))) &&
        al_equal(al_sub(k, al_wrap((al_len(k) - al_wrap((al_len(rl) + 1n)))), al_len(k)), ("/" + rl))
      )
    );
    return xalT18bMatchRoot(r, tail(keys), (al_truthy(hit) ? cons(k, acc) : acc));
  }
}

/** Collect seed forms and initial reach map from explicit `--roots` names. */
// local
function xalT18bRootSeeds(roots: unknown, defs: unknown, seeds: unknown, reach: unknown): unknown {
  if ((roots === null)) {
    return cons(seeds, reach);
  } else {
    const ms = xalT18bMatchRoot(head(roots), mapKeys(defs), null);
    return xalT18bRootSeeds(tail(roots), defs, xalT18bAddRootForms(ms, defs, seeds), xalT18bAddRootKeys(ms, reach));
  }
}

/** Add matched root forms to seed worklist. */
// local
function xalT18bAddRootForms(ms: unknown, defs: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xalT18bAddRootForms(tail(ms), defs, cons((defs.get(head(ms)) ?? null), acc));
  }
}

/** Mark matched root keys in `reach`. */
// local
function xalT18bAddRootKeys(ms: unknown, reach: unknown): unknown {
  if ((ms === null)) {
    return reach;
  } else {
    return xalT18bAddRootKeys(tail(ms), mapPut(reach, head(ms), true));
  }
}

/** Compute conservative transitive call-graph closure of reachable top-level def names from `seeds`. */
// local
function xalT18bReachClose(stk: unknown, defs: unknown, reach: unknown): unknown {
  if ((stk === null)) {
    return reach;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      if (al_eq(head(x), sym("quote"))) {
        return xalT18bReachClose(rem, defs, reach);
      } else {
        return xalT18bReachClose(cons(head(x), cons(tail(x), rem)), defs, reach);
      }
    } else if ((symbolp(x) && (!(x === null)))) {
      const low = stringDowncase(al_str(x));
      if ((defs.has(low) && (!reach.has(low)))) {
        return xalT18bReachClose(cons((defs.get(low) ?? null), rem), defs, mapPut(reach, low, true));
      } else {
        return xalT18bReachClose(rem, defs, reach);
      }
    } else {
      return xalT18bReachClose(rem, defs, reach);
    }
  }
}

/** Compute reachable def names: from explicit `--roots` when non-nil, else from all pure/contracted defs, laws, and exprs. */
// local
function xalT18bComputeReach(forms: unknown, roots: unknown): unknown {
  const ds = xalT18bReachSeeds(forms, new Map(), null);
  const defs = head(ds);
  if ((roots === null)) {
    return xalT18bReachClose(tail(ds), defs, xalT18bMarkSeedDefs(tail(ds), new Map()));
  } else {
    const rs = xalT18bRootSeeds(roots, defs, null, new Map());
    return xalT18bReachClose(head(rs), defs, tail(rs));
  }
}

/** Mark every seed def's lowercased name in `reach`. */
// local
function xalT18bMarkSeedDefs(seeds: unknown, reach: unknown): unknown {
  if ((seeds === null)) {
    return reach;
  } else {
    const f = head(seeds);
    return xalT18bMarkSeedDefs(tail(seeds), (
      (pairp(f) && al_truthy(xalT15cDefHeadP(head(f))) && pairp(tail(f)))
        ? (() => {
          const nm = (pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)));
          if (symbolp(nm)) {
            return mapPut(reach, stringDowncase(al_str(nm)), true);
          } else {
            return reach;
          }
        })()
        : reach
    ));
  }
}

/** Fail closed on any `(dyn <t>)` or `(pack-dyn <t> ...)` in any requested/reachable form (Section 10.1 lean text). */
// local
function xalT18bChkReachDyn(forms: unknown, reach: unknown, dts: unknown, hasRoots: unknown): unknown {
  if ((forms === null)) {
    return cons(true, null);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xalT15cDefHeadP(head(f))) && pairp(tail(f)))) {
      const nm = (pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)));
      const low = (symbolp(nm) ? stringDowncase(al_str(nm)) : "");
      if ((!reach.has(low))) {
        return xalT18bChkReachDyn(tail(forms), reach, dts, hasRoots);
      } else {
        const hit = xalT18bFindDynWork([tail(tail(f))], dts);
        if ((!(hit === null))) {
          return cons(null, ("Unmodelled dyn type (dyn " + hit + ") in defun " + low));
        } else {
          return xalT18bChkReachDyn(tail(forms), reach, dts, hasRoots);
        }
      }
    } else if (((!al_truthy(hasRoots)) &&
      pairp(f) &&
      al_truthy(member(head(f), [sym("law"), sym("bidi-law"), sym("verify-theorem")])) &&
      pairp(tail(f)))) {
      const hit = xalT18bFindDynWork([tail(tail(f))], dts);
      if ((!(hit === null))) {
        return cons(
          null,
          ("Unmodelled dyn type (dyn " + hit + ") in law " + stringDowncase(al_str(head(tail(f)))))
        );
      } else {
        return xalT18bChkReachDyn(tail(forms), reach, dts, hasRoots);
      }
    } else if (((!al_truthy(hasRoots)) &&
      pairp(f) &&
      (!(al_truthy(member(
        head(f),
        [
          sym("trait"),
          sym("impl"),
          sym("struct"),
          sym("defstruct"),
          sym("data"),
          sym("type"),
          sym("export"),
          sym("export-c"),
          sym("extern-c")
        ]
      )))))) {
      const hit = xalT18bFindDynWork([f], dts);
      if ((!(hit === null))) {
        return cons(null, ("Unmodelled dyn type (dyn " + hit + ") in top-level"));
      } else {
        return xalT18bChkReachDyn(tail(forms), reach, dts, hasRoots);
      }
    } else {
      return xalT18bChkReachDyn(tail(forms), reach, dts, hasRoots);
    }
  }
}

/** Lowered name of an effect-trait method at concrete tuple `tup`. */
export function xalT18bImplName(tn: string, tup: unknown, m: string): unknown {
  return stringToSymbol(("__xt18_impl_" + xalT15cZenc(tn) + "_" + xalT18bComps(tup) + "_" + xalT15cZenc(m)));
}

/** Lowered name of an effect-trait constrained generic at solution tuple `tup`. */
export function xalT18bGenInstName(g: string, tup: unknown): unknown {
  return stringToSymbol((g + "__xt18_" + ((tup === null) ? "unit" : xalT18bComps(tup))));
}

/** Join z-encoded type keys of `tup` with `__`. */
// local
function xalT18bComps(tup: unknown): string {
  if ((tail(tup) === null)) {
    return xalT15cZenc(formatSexp(head(tup)));
  } else {
    return (xalT15cZenc(formatSexp(head(tup))) + "__" + xalT18bComps(tail(tup)));
  }
}

/** Format the exact Section 3.3 alien-lean diagnostic for an impure trait instance. */
// local
function xalT18bImpureErr(info: unknown): string {
  return ("Trait error: instance " + al_at(info, 0n) + " for " + al_at(info, 1n) + " is effectful (" + al_at(info, 3n) + ") and cannot be extracted");
}

/** Walker success/failure records: `#(ok expr ty need)`. */
// local
function xalT18bWok(e: unknown, ty: unknown): unknown {
  return [true, e, ty, null];
}

// local
function xalT18bWbad(msg: string, need: unknown): unknown {
  return [null, msg, null, need];
}

/** Resolve a trait method call to a pure monomorphic impl, failing closed with Section 3.3 text on impure instances. */
// local
function xalT18bResMethod(tr: unknown, mrec: unknown, atys: unknown, want: unknown, st: unknown): unknown {
  const tps = al_at(tr, 1n);
  const ptys = xalT18bParamTys(al_at(mrec, 1n), null);
  const m1 = xalT18bMatchList(ptys, atys, tps, new Map(), al_at(st, 6n));
  const m2 = (
    (al_truthy(head(m1)) && (!(want === null)) && (!(al_at(mrec, 2n) === null)))
      ? xalT15Match(al_at(mrec, 2n), want, tps, tail(m1), al_at(st, 6n))
      : m1
  );
  if ((head(m1) === null)) {
    return xalT18bWbad(("Type error: arguments of trait method " + al_at(mrec, 0n) + " do not match its declared types"), null);
  } else if ((head(m2) === null)) {
    return xalT18bWbad(("Type error: result of trait method " + al_at(mrec, 0n) + " does not match the expected type"), null);
  } else if ((!(al_truthy(xalT18bAllBound(tps, tail(m2)))))) {
    return xalT18bWbad(("Type error: cannot determine type parameter of trait " + al_at(tr, 0n) + " at call to " + al_at(mrec, 0n)), null);
  } else {
    const tup = xalT18bSolTuple(tail(m2), tps);
    const inst = xalT18bFindInst(al_at(tr, 0n), tup, st);
    if ((inst === null)) {
      return xalT18bWbad(("Type error: types (" + xalT18bTupleText(tup) + ") do not implement trait " + al_at(tr, 0n)), cons(al_at(tr, 0n), tup));
    } else if ((!(al_truthy(al_at(inst, 6n))))) {
      return xalT18bWbad(xalT18bImpureErr(al_at(inst, 7n)), null);
    } else {
      const bm = xalT15ZipMap(tps, tup, new Map());
      const rt0 = xalT15Tsubst(al_at(mrec, 2n), bm);
      const nr = xalT18bNormProj(rt0, st);
      return xalT18bWok(xalT18bImplName(al_at(tr, 0n), tup, al_at(mrec, 0n)), (al_truthy(head(nr)) ? tail(nr) : null));
    }
  }
}

/** Diagnose why concrete binding `bm` failed a constrained generic `gr`: check Rule 12 effect variance first. */
// local
function xalT18bGenMissMsg(gr: unknown, bm: unknown, st: unknown): string {
  const emiss = xalT18bFirstEffMiss(al_at(gr, 4n), al_at(gr, 2n), bm, st, al_at(gr, 0n));
  if ((!(emiss === null))) {
    return emiss;
  } else {
    return ("Type error: types (" + xalT18bTupleText(xalT18bSolTuple(bm, al_at(gr, 3n))) + ") do not satisfy the constraints of " + al_at(gr, 0n));
  }
}

/** First `:where` constraint failing due to effect variance mismatch, formatted per Section 3.2 rule 12. */
// local
function xalT18bFirstEffMiss(cs: unknown, geps: unknown, bm: unknown, st: unknown, g: string): unknown {
  if ((cs === null)) {
    return null;
  } else {
    const c = head(cs);
    if ((pairp(c) && symbolp(head(c)) && (al_at(st, 0n)).has(stringDowncase(al_str(head(c)))))) {
      const tn = stringDowncase(al_str(head(c)));
      const tr = ((al_at(st, 0n)).get(tn) ?? null);
      const n = xalProperListLen(al_at(tr, 1n));
      const m = xalProperListLen(al_at(tr, 2n));
      const tup = xalT18bTsubstList(xalT18bTaken(tail(c), n), bm);
      const ea = xalT18bPadEffs(xalT15Dropn(tail(c), n), m);
      const inst = xalT18bFindInst(tn, tup, st);
      if ((inst === null)) {
        return xalT18bFirstEffMiss(tail(cs), geps, bm, st, g);
      } else {
        const mr = xalT18bMatchEffArgs(ea, al_at(inst, 2n), al_at(tr, 2n), al_at(tr, 3n), new Map(), geps, tn, xalT18bTupleText(tup));
        if ((head(mr) === null)) {
          const v = tail(mr);
          return ("Type error: impl " + al_at(v, 0n) + " for " + al_at(v, 1n) + " has effects " + al_at(v, 3n) + " incompatible with " + al_at(v, 4n) + " required by " + g + " (" + al_at(v, 5n) + " effect parameter " + al_at(v, 2n) + ")");
        } else {
          return xalT18bFirstEffMiss(tail(cs), geps, bm, st, g);
        }
      }
    } else {
      return xalT18bFirstEffMiss(tail(cs), geps, bm, st, g);
    }
  }
}

/** Find a solution matching tuple key `k` in `sols`. */
// local
function xalT18bFindSol(sols: unknown, k: string, cvars: unknown): unknown {
  if ((sols === null)) {
    return null;
  } else if (al_equal(formatSexp(xalT18bSolTuple(al_at(head(sols), 0n), cvars)), k)) {
    return head(sols);
  } else {
    return xalT18bFindSol(tail(sols), k, cvars);
  }
}

/** Resolve a call to an effect-trait constrained generic `gr`, failing closed on impure specializations or variance mismatch. */
// local
function xalT18bResGen(gr: unknown, atys: unknown, want: unknown, st: unknown): unknown {
  const f = al_at(gr, 5n);
  const ptys = xalT18bParamTys(nth(2n, f), null);
  const rest0 = tail(tail(tail(f)));
  const rt = (
    (pairp(rest0) && al_truthy(xalArrowSymP(head(rest0))) && pairp(tail(rest0)))
      ? head(tail(rest0))
      : null
  );
  const m1 = xalT18bMatchList(ptys, atys, al_at(gr, 1n), new Map(), al_at(st, 6n));
  const m2 = (
    (al_truthy(head(m1)) && (!(want === null)) && (!(rt === null)))
      ? xalT15Match(rt, want, al_at(gr, 1n), tail(m1), al_at(st, 6n))
      : m1
  );
  if ((!(al_truthy(head(m1)) && al_truthy(head(m2))))) {
    return xalT18bWbad(("Type error: arguments of " + al_at(gr, 0n) + " do not match its declared types"), null);
  } else if ((!(al_truthy(xalT18bAllBound(al_at(gr, 3n), tail(m2)))))) {
    return xalT18bWbad(("Type error: cannot determine type parameter of " + al_at(gr, 0n) + " at this call"), null);
  } else {
    const tup = xalT18bSolTuple(tail(m2), al_at(gr, 3n));
    const sol = xalT18bFindSol(al_at(gr, 6n), formatSexp(tup), al_at(gr, 3n));
    if ((sol === null)) {
      return xalT18bWbad(xalT18bGenMissMsg(gr, tail(m2), st), null);
    } else if ((!(al_truthy(al_at(sol, 2n))))) {
      return xalT18bWbad((
        (al_at(sol, 3n) === null)
          ? ("Trait error: instance " + al_at(gr, 0n) + " for " + xalT18bTupleText(tup) + " is effectful and cannot be extracted")
          : xalT18bImpureErr(al_at(sol, 3n))
      ), null);
    } else {
      const nr = xalT18bNormProj(xalT15Tsubst(rt, tail(m2)), st);
      return xalT18bWok(xalT18bGenInstName(al_at(gr, 0n), tup), (al_truthy(head(nr)) ? tail(nr) : null));
    }
  }
}

/** Rewrite an expression, resolving effect-trait method and generic calls while threading local types. */
// local
function xalT18bTw(e: unknown, env: unknown, want: unknown, st: unknown): unknown {
  if (numberp(e)) {
    return xalT18bWok(e, (al_truthy(xalT15cBigintP(e)) ? sym("int") : sym("i64")));
  } else if (stringp(e)) {
    return xalT18bWok(e, sym("str"));
  } else if (al_eq(e, true)) {
    return xalT18bWok(e, sym("bool"));
  } else if (symbolp(e)) {
    return xalT18bWok(e, (
      ((!(e === null)) && env.has(e) && (!(al_eq((env.get(e) ?? null), sym("none")))))
        ? (env.get(e) ?? null)
        : null
    ));
  } else if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return xalT18bWok(e, null);
  } else if (al_eq(head(e), sym("quote"))) {
    return xalT18bWok(e, ((pairp(tail(e)) && symbolp(head(tail(e)))) ? sym("sym") : null));
  } else if ((!symbolp(head(e)))) {
    const r = xalT18bTwArgs(e, env, st, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bWok(al_at(r, 1n), null);
    }
  } else if (env.has(head(e))) {
    return xalT18bTwPlain(e, env, st);
  } else if (al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")]))) {
    return xalT18bTwLet(e, env, want, st);
  } else if (al_truthy(member(head(e), [sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
    return xalT18bTwScoped(e, env, st);
  } else if (al_eq(head(e), sym("lambda"))) {
    return xalT18bTwLambda(e, env, st);
  } else if (al_truthy(member(head(e), [sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
    return xalT18bTwCtl(e, env, want, st);
  } else if (al_eq(head(e), sym("cond"))) {
    return xalT18bTwCond(e, env, want, st);
  } else {
    return xalT18bTwCall(e, env, want, st);
  }
}

/** Rewrite an argument list, returning `#(ok exprs types need)`. */
// local
function xalT18bTwArgs(xs: unknown, env: unknown, st: unknown, acc: unknown, tacc: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), reverse(tacc), null];
  } else {
    const r = xalT18bTw(head(xs), env, null, st);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bTwArgs(tail(xs), env, st, cons(al_at(r, 1n), acc), cons(al_at(r, 2n), tacc));
    }
  }
}

/** Rewrite a non-trait call and infer builtin return types where known. */
// local
function xalT18bTwPlain(e: unknown, env: unknown, st: unknown): unknown {
  const r = xalT18bTwArgs(tail(e), env, st, null, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xalT18bWok(cons(head(e), al_at(r, 1n)), (env.has(head(e)) ? null : xalT18bPlainRet(head(e), al_at(r, 2n), st)));
  }
}

/** Return type of a builtin or known plain def / struct constructor or field accessor (instantiating type vars). */
// local
function xalT18bPlainRet(hd: unknown, atys: unknown, st: unknown): unknown {
  const s = stringDowncase(al_str(hd));
  if (al_truthy(xalT15cBoolOpP(s))) {
    return sym("bool");
  } else if (al_truthy(xalT15cIntOpP(s))) {
    return sym("i64");
  } else if (al_truthy(xalT15cStrOpP(s))) {
    return sym("str");
  } else if ((al_equal(s, "car") && pairp(atys))) {
    return xalT15cCarTy(head(atys));
  } else if ((al_equal(s, "cdr") && pairp(atys))) {
    return xalT15cCdrTy(head(atys));
  } else if ((al_at(st, 7n)).has(s)) {
    const sig = ((al_at(st, 7n)).get(s) ?? null);
    const tvs = head(sig);
    const ptys = head(tail(sig));
    const rt = nth(2n, sig);
    if ((rt === null)) {
      return null;
    } else if ((tvs === null)) {
      return rt;
    } else {
      const m = xalT18bMatchList(ptys, atys, tvs, new Map(), new Map());
      if (al_truthy(head(m))) {
        return xalT15Tsubst(rt, tail(m));
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Rewrite a call form: dispatch effect-trait methods, effect-trait generics, or plain calls. */
// local
function xalT18bTwCall(e: unknown, env: unknown, want: unknown, st: unknown): unknown {
  const h = stringDowncase(al_str(head(e)));
  if ((al_at(st, 1n)).has(h)) {
    const tr = ((al_at(st, 0n)).get(((al_at(st, 1n)).get(h) ?? null)) ?? null);
    const mrec = xalT18bFindMrec(al_at(tr, 5n), h);
    const r = xalT18bTwArgs(tail(e), env, st, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rr = xalT18bResMethod(tr, mrec, al_at(r, 2n), want, st);
      if ((al_at(rr, 0n) === null)) {
        return rr;
      } else {
        return xalT18bWok(cons(al_at(rr, 1n), al_at(r, 1n)), al_at(rr, 2n));
      }
    }
  } else if ((al_at(st, 4n)).has(h)) {
    const gr = ((al_at(st, 4n)).get(h) ?? null);
    const r = xalT18bTwArgs(tail(e), env, st, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rr = xalT18bResGen(gr, al_at(r, 2n), want, st);
      if ((al_at(rr, 0n) === null)) {
        return rr;
      } else {
        return xalT18bWok(cons(al_at(rr, 1n), al_at(r, 1n)), al_at(rr, 2n));
      }
    }
  } else {
    return xalT18bTwPlain(e, env, st);
  }
}

/** Look up method record `h` in trait method list `ms`. */
// local
function xalT18bFindMrec(ms: unknown, h: string): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_equal(al_at(head(ms), 0n), h)) {
    return head(ms);
  } else {
    return xalT18bFindMrec(tail(ms), h);
  }
}

/** Rewrite `let`/`let*`/`par-let`, extending `env` with annotated or inferred binder types. */
// local
function xalT18bTwLet(e: unknown, env: unknown, want: unknown, st: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xalProperListP(head(tail(e))))))) {
    return xalT18bTwPlain(e, env, st);
  } else {
    const br = xalT18bTwBinds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, st, null);
    if ((al_at(br, 0n) === null)) {
      return br;
    } else {
      const r = xalT18bTwTails(tail(tail(e)), al_at(br, 2n), want, st, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT18bWok(cons(head(e), cons(al_at(br, 1n), al_at(r, 1n))), al_at(r, 2n));
      }
    }
  }
}

/** Rewrite let bindings sequentially or in parallel. */
// local
function xalT18bTwBinds(bs: unknown, env: unknown, seq: boolean, outer: unknown, st: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [true, reverse(acc), env, null];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)))) {
      return xalT18bTwBinds(tail(bs), env, seq, outer, st, cons(b, acc));
    } else {
      const typed = pairp(head(b));
      const nm = (al_truthy(typed) ? head(head(b)) : head(b));
      const ty = (al_truthy(typed) ? head(tail(head(b))) : null);
      const r = xalT18bTw(head(tail(b)), (al_truthy(seq) ? env : outer), ty, st);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT18bTwBinds(tail(bs), (
          symbolp(nm)
            ? mapPut(env, nm, (al_truthy(typed) ? ty : ((al_at(r, 2n) === null) ? sym("none") : al_at(r, 2n))))
            : env
        ), seq, outer, st, cons([head(b), al_at(r, 1n)], acc));
      }
    }
  }
}

/** Rewrite body forms, passing `want` to the tail expression. */
// local
function xalT18bTwTails(xs: unknown, env: unknown, want: unknown, st: unknown, acc: unknown, ty: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), ty, null];
  } else {
    const r = xalT18bTw(head(xs), env, ((tail(xs) === null) ? want : null), st);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bTwTails(tail(xs), env, want, st, cons(al_at(r, 1n), acc), al_at(r, 2n));
    }
  }
}

/** Rewrite `bind`/`mv-let`/`match`/`case`, shadowing pattern variables. */
// local
function xalT18bTwScoped(e: unknown, env: unknown, st: unknown): unknown {
  if ((!(pairp(tail(e)) && pairp(tail(tail(e)))))) {
    return xalT18bTwPlain(e, env, st);
  } else {
    const bindP = member(head(e), [sym("bind"), sym("mv-let")]);
    const pr = xalT18bTw((al_truthy(bindP) ? nth(2n, e) : head(tail(e))), env, null, st);
    if ((al_at(pr, 0n) === null)) {
      return pr;
    } else if (al_truthy(bindP)) {
      const r = xalT18bTwTails(tail(tail(tail(e))), xalT15EnvNone(xalT15PatSyms(head(tail(e)), null), env), null, st, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT18bWok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1n), al_at(r, 1n)))), null);
      }
    } else {
      const r = xalT18bTwArms(tail(tail(e)), env, al_eq(head(e), sym("match")), st, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT18bWok(cons(head(e), cons(al_at(pr, 1n), al_at(r, 1n))), null);
      }
    }
  }
}

/** Rewrite `match`/`case` arms. */
// local
function xalT18bTwArms(cls: unknown, env: unknown, pat: boolean, st: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), null, null];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalT18bWbad("Trait error: malformed match or case clause", null);
    } else {
      const r = xalT18bTwTails(tail(cl), (al_truthy(pat) ? xalT15EnvNone(xalT15PatSyms(head(cl), null), env) : env), null, st, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT18bTwArms(tail(cls), env, pat, st, cons(cons(head(cl), al_at(r, 1n)), acc));
      }
    }
  }
}

/** Rewrite `lambda` bodies under parameter types. */
// local
function xalT18bTwLambda(e: unknown, env: unknown, st: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xalProperListP(head(tail(e))))))) {
    return xalT18bTwPlain(e, env, st);
  } else {
    const hasRet = (
      pairp(tail(tail(e)))
        ? (al_truthy(xalArrowSymP(nth(2n, e))) ? pairp(tail(tail(tail(e)))) : null)
        : null
    );
    const head_2 = (
      al_truthy(hasRet)
        ? [sym("lambda"), head(tail(e)), nth(2n, e), nth(3n, e)]
        : [sym("lambda"), head(tail(e))]
    );
    const body = (al_truthy(hasRet) ? tail(tail(tail(tail(e)))) : tail(tail(e)));
    const r = xalT18bTwTails(body, xalT18bParamEnv(head(tail(e)), env), (al_truthy(hasRet) ? nth(3n, e) : null), st, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bWok(xalAppendFast(head_2, al_at(r, 1n)), null);
    }
  }
}

/** Rewrite `if`/`progn`/`when`/`unless`. */
// local
function xalT18bTwCtl(e: unknown, env: unknown, want: unknown, st: unknown): unknown {
  if (al_eq(head(e), sym("progn"))) {
    const r = xalT18bTwTails(tail(e), env, want, st, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bWok(cons(sym("progn"), al_at(r, 1n)), al_at(r, 2n));
    }
  } else if ((!pairp(tail(e)))) {
    return xalT18bWok(e, null);
  } else {
    const c = xalT18bTw(head(tail(e)), env, null, st);
    if ((al_at(c, 0n) === null)) {
      return c;
    } else {
      const r = xalT18bTwBranches(tail(tail(e)), env, want, st, null, null, al_eq(head(e), sym("if")));
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT18bWok(cons(head(e), cons(al_at(c, 1n), al_at(r, 1n))), al_at(r, 2n));
      }
    }
  }
}

/** Rewrite `if`/`when`/`unless` branches. */
// local
function xalT18bTwBranches(xs: unknown, env: unknown, want: unknown, st: unknown, acc: unknown, tys: unknown, all: boolean): unknown {
  if ((!pairp(xs))) {
    return [
      true,
      reverse(acc),
      ((al_truthy(all) && pairp(tys) && (!(head(tys) === null))) ? head(tys) : null),
      null
    ];
  } else {
    const r = xalT18bTw(head(xs), env, ((al_truthy(all) || (tail(xs) === null)) ? want : null), st);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bTwBranches(tail(xs), env, want, st, cons(al_at(r, 1n), acc), cons(al_at(r, 2n), tys), all);
    }
  }
}

/** Rewrite `cond` clauses. */
// local
function xalT18bTwCond(e: unknown, env: unknown, want: unknown, st: unknown): unknown {
  const r = xalT18bTwCls(tail(e), env, want, st, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xalT18bWok(cons(sym("cond"), al_at(r, 1n)), null);
  }
}

/** Loop helper for `cond` clauses. */
// local
function xalT18bTwCls(cls: unknown, env: unknown, want: unknown, st: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), null, null];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalT18bTwCls(tail(cls), env, want, st, cons(cl, acc));
    } else {
      const r = xalT18bTwTails(cl, env, want, st, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT18bTwCls(tail(cls), env, want, st, cons(al_at(r, 1n), acc));
      }
    }
  }
}

/** Bind declared parameter types into `env`. */
// local
function xalT18bParamEnv(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xalT18bParamEnv(tail(ps), mapPut(env, head(ps), sym("none")));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    return xalT18bParamEnv(tail(ps), mapPut(env, head(head(ps)), head(tail(head(ps)))));
  } else {
    return xalT18bParamEnv(tail(ps), env);
  }
}

/**
 * Expected tail type of a declared return: an inline refined scalar return `(T pred)` over a builtin scalar
 * contributes its base `T`, since the predicate is a contract and never part of the type a trait method's
 * declared result must match (a scalar name takes no type arguments, so no applied type is unwrapped here).
 */
// local
function xalT18bWantRet(rt: unknown): unknown {
  if ((pairp(rt) &&
    al_truthy(xalProperListP(rt)) &&
    (xalProperListLen(rt) === 2n) &&
    symbolp(head(rt)) &&
    (!(head(rt) === null)) &&
    pairp(head(tail(rt))) &&
    al_truthy(xalT18bScalarTyP(stringDowncase(al_str(head(rt))))))) {
    return head(rt);
  } else {
    return rt;
  }
}

/** Builtin scalar type names, the only ones an inline refined return may wrap. */
// local
function xalT18bScalarTyP(s: string): boolean {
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
                      (al_equal(s, "str") || (al_equal(s, "string") || (al_equal(s, "sym") || al_equal(s, "symbol"))))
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

/** Rewrite one `def` form under its parameter types. */
// local
function xalT18bTwDef(d: unknown, st: unknown): unknown {
  if ((!(al_truthy(xalProperListP(d)) &&
    (xalProperListLen(d) >= 4n) &&
    al_truthy(xalProperListP(nth(2n, d)))))) {
    return xalT18bWok(d, null);
  } else {
    const rest0 = tail(tail(tail(d)));
    const hasRet = (pairp(rest0) ? (al_truthy(xalArrowSymP(head(rest0))) ? pairp(tail(rest0)) : null) : null);
    const rt = (al_truthy(hasRet) ? head(tail(rest0)) : null);
    const rest1 = (al_truthy(hasRet) ? tail(tail(rest0)) : rest0);
    const hasCap = (pairp(rest1) ? (al_truthy(xalT15cCapFormP(head(rest1))) ? pairp(tail(rest1)) : null) : null);
    const body = (al_truthy(hasCap) ? tail(rest1) : rest1);
    const r = xalT18bTwTails(body, xalT18bParamEnv(nth(2n, d), new Map()), xalT18bWantRet(rt), st, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const t1 = (al_truthy(hasCap) ? cons(head(rest1), al_at(r, 1n)) : al_at(r, 1n));
      const t2 = (al_truthy(hasRet) ? cons(head(rest0), cons(rt, t1)) : t1);
      return xalT18bWok(cons(head(d), cons(head(tail(d)), cons(nth(2n, d), t2))), null);
    }
  }
}

/** Scrub `(dyn ...)` annotations to `any` in an unreached effectful def. */
// local
function xalT18bScrubTy(ty: unknown, dts: unknown): unknown {
  if ((ty === null)) {
    return null;
  } else if (symbolp(ty)) {
    if (dts.has(stringDowncase(al_str(ty)))) {
      return sym("any");
    } else {
      return ty;
    }
  } else if ((!pairp(ty))) {
    return ty;
  } else if (al_eq(head(ty), sym("quote"))) {
    return ty;
  } else if (al_truthy(xalT18bIs(head(ty), "dyn"))) {
    return sym("any");
  } else if ((symbolp(head(ty)) && dts.has(stringDowncase(al_str(head(ty)))))) {
    return sym("any");
  } else {
    return cons(xalT18bScrubTy(head(ty), dts), xalT18bScrubTyList(tail(ty), dts));
  }
}

/** Scrub a list of type expressions. */
// local
function xalT18bScrubTyList(xs: unknown, dts: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xalT18bScrubTy(head(xs), dts), xalT18bScrubTyList(tail(xs), dts));
  }
}

/** Scrub an expression inside an unreached effectful def while preserving all non-dyn/non-etrait subexpressions. */
// local
function xalT18bScrubExpr(e: unknown, st: unknown, dts: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return e;
  } else if ((al_truthy(xalT18bIs(head(e), "pack-dyn")) && (xalProperListLen(e) === 3n))) {
    return [sym("progn"), xalT18bScrubExpr(nth(2n, e), st, dts), 0n];
  } else if ((symbolp(head(e)) &&
    ((al_at(st, 1n)).has(stringDowncase(al_str(head(e)))) ||
      (al_at(st, 4n)).has(stringDowncase(al_str(head(e))))))) {
    return cons(sym("progn"), xalAppendFast(xalT18bScrubExprList(tail(e), st, dts), [0n]));
  } else {
    return cons(head(e), xalT18bScrubExprList(tail(e), st, dts));
  }
}

/** Scrub a list of expressions in an unreached effectful def. */
// local
function xalT18bScrubExprList(xs: unknown, st: unknown, dts: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xalT18bScrubExpr(head(xs), st, dts), xalT18bScrubExprList(tail(xs), st, dts));
  }
}

/** Scrub an unreached effectful def so downstream parsing skips it cleanly without dropping other subexpressions. */
// local
function xalT18bScrubEffDef(d: unknown, st: unknown, dts: unknown): unknown {
  const d1 = xalT15MapAnnots(
    d,
    ((ty) => {
      return xalT18bScrubTy(ty, dts);
    })
  );
  const rest0 = tail(tail(tail(d1)));
  const hasRet = (pairp(rest0) ? (al_truthy(xalArrowSymP(head(rest0))) ? pairp(tail(rest0)) : null) : null);
  const rest1 = (al_truthy(hasRet) ? tail(tail(rest0)) : rest0);
  const hasCap = (pairp(rest1) ? (al_truthy(xalT15cCapFormP(head(rest1))) ? pairp(tail(rest1)) : null) : null);
  const body = (al_truthy(hasCap) ? tail(rest1) : rest1);
  const sb = xalT18bScrubExprList(body, st, dts);
  const t1 = (al_truthy(hasCap) ? cons(head(rest1), sb) : sb);
  const t2 = (al_truthy(hasRet) ? cons(head(rest0), cons(head(tail(rest0)), t1)) : t1);
  return cons(head(d1), cons(head(tail(d1)), cons(nth(2n, d1), t2)));
}

/** Emit monomorphic pure methods for every pure instance of every effect trait. */
// local
function xalT18bEmitPureInsts(tns: unknown, st: unknown, acc: unknown): unknown {
  if ((tns === null)) {
    return [true, acc, null, null];
  } else {
    const r = xalT18bEmitInstList(((al_at(st, 2n)).get(head(tns)) ?? null), st, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bEmitPureInsts(tail(tns), st, al_at(r, 1n));
    }
  }
}

/** Emit pure instances of one trait (skipping impure instances: reachable calls to them already fail closed). */
// local
function xalT18bEmitInstList(is: unknown, st: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return [true, acc, null, null];
  } else if ((!(al_truthy(al_at(head(is), 6n))))) {
    return xalT18bEmitInstList(tail(is), st, acc);
  } else {
    const inst = head(is);
    const tr = ((al_at(st, 0n)).get(al_at(inst, 0n)) ?? null);
    const r = xalT18bEmitInstMethods(al_at(tr, 5n), tr, inst, st, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bEmitInstList(tail(is), st, al_at(r, 1n));
    }
  }
}

/** Emit every method of one pure instance, substituting types, associated types, and pure effects. */
// local
function xalT18bEmitInstMethods(ms: unknown, tr: unknown, inst: unknown, st: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return [true, acc, null, null];
  } else {
    const m = head(ms);
    const own = al_map_get_or(al_at(inst, 3n), al_at(m, 0n), null);
    const bm0 = ((own === null) ? xalT15ZipMap(al_at(tr, 1n), al_at(inst, 1n), new Map()) : new Map());
    const bm = xalT18bBindAssocs(mapKeys(al_at(tr, 4n)), inst, bm0);
    const em = xalT15ZipMap(al_at(tr, 2n), al_at(inst, 2n), new Map());
    const d0 = xalT18bSubstDef(((own === null) ? al_at(m, 5n) : own), bm, em);
    const d1 = xalT15MapAnnots(
      d0,
      ((ty) => {
        const nr = xalT18bNormProj(ty, st);
        if (al_truthy(head(nr))) {
          return tail(nr);
        } else {
          return ty;
        }
      })
    );
    const d2 = cons(head(d1), cons(xalT18bImplName(al_at(tr, 0n), al_at(inst, 1n), al_at(m, 0n)), tail(tail(d1))));
    const r = xalT18bTwDef(d2, st);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bEmitInstMethods(tail(ms), tr, inst, st, cons(al_at(r, 1n), acc));
    }
  }
}

/** Bind bare associated type names to an instance's bound types. */
// local
function xalT18bBindAssocs(as: unknown, inst: unknown, bm: unknown): unknown {
  if ((as === null)) {
    return bm;
  } else {
    return xalT18bBindAssocs(tail(as), inst, mapPut(bm, head(as), al_map_get_or(al_at(inst, 4n), head(as), null)));
  }
}

/** Emit pure specializations of every effect-trait constrained generic. */
// local
function xalT18bEmitPureGens(gns: unknown, st: unknown, acc: unknown): unknown {
  if ((gns === null)) {
    return [true, acc, null, null];
  } else {
    const gr = ((al_at(st, 4n)).get(head(gns)) ?? null);
    const r = xalT18bEmitGenSols(gr, al_at(gr, 6n), st, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bEmitPureGens(tail(gns), st, al_at(r, 1n));
    }
  }
}

/** Emit pure specializations of one generic `gr`. */
// local
function xalT18bEmitGenSols(gr: unknown, sols: unknown, st: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return [true, acc, null, null];
  } else if ((!(al_truthy(al_at(head(sols), 2n))))) {
    return xalT18bEmitGenSols(gr, tail(sols), st, acc);
  } else {
    const s = head(sols);
    const tup = xalT18bSolTuple(al_at(s, 0n), al_at(gr, 3n));
    const nm = xalT18bGenInstName(al_at(gr, 0n), tup);
    const d0 = xalT18bSubstDef(al_at(gr, 5n), al_at(s, 0n), al_at(s, 1n));
    const d1 = xalT15MapAnnots(
      d0,
      ((ty) => {
        const nr = xalT18bNormProj(ty, st);
        if (al_truthy(head(nr))) {
          return tail(nr);
        } else {
          return ty;
        }
      })
    );
    const d2 = cons(head(d1), cons(nm, tail(tail(d1))));
    const r = xalT18bTwDef(d2, st);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18bEmitGenSols(gr, tail(sols), st, cons(al_at(r, 1n), acc));
    }
  }
}

/** Rewrite all top-level forms: drop consumed effect traits/impls/generics, rewrite reachable defs, scrub unreached eff defs. */
// local
function xalT18bEmitForms(forms: unknown, st: unknown, reach: unknown, dts: unknown, hasRoots: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return [true, reverse(acc), null, null];
  } else {
    const f = head(forms);
    if ((!pairp(f))) {
      return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, cons(f, acc));
    } else if ((al_eq(head(f), sym("trait")) &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      symbolp(head(head(tail(f)))) &&
      (al_at(st, 0n)).has(stringDowncase(al_str(head(head(tail(f)))))))) {
      return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, acc);
    } else if (al_truthy(xalT18bImplOfEtraitP(f, al_at(st, 0n)))) {
      return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, acc);
    } else if ((al_truthy(xalT15cDefHeadP(head(f))) &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      symbolp(head(head(tail(f)))) &&
      (al_at(st, 4n)).has(stringDowncase(al_str(head(head(tail(f)))))))) {
      return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, acc);
    } else if ((al_truthy(xalT15cDefHeadP(head(f))) && pairp(tail(f)))) {
      const nm = (pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)));
      const low = (symbolp(nm) ? stringDowncase(al_str(nm)) : "");
      if ((!reach.has(low))) {
        return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, cons(xalT18bScrubEffDef(f, st, dts), acc));
      } else {
        const r = xalT18bTwDef(f, st);
        if ((al_at(r, 0n) === null)) {
          return r;
        } else {
          return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, cons(al_at(r, 1n), acc));
        }
      }
    } else if (((!al_truthy(hasRoots)) &&
      al_truthy(member(head(f), [sym("law"), sym("bidi-law"), sym("verify-theorem")])) &&
      (xalProperListLen(f) === 5n))) {
      const rl = xalT18bTw(nth(3n, f), xalT18bParamEnv(nth(2n, f), new Map()), null, st);
      if ((al_at(rl, 0n) === null)) {
        return rl;
      } else {
        const rr = xalT18bTw(nth(4n, f), xalT18bParamEnv(nth(2n, f), new Map()), null, st);
        if ((al_at(rr, 0n) === null)) {
          return rr;
        } else {
          return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, cons([head(f), head(tail(f)), nth(2n, f), al_at(rl, 1n), al_at(rr, 1n)], acc));
        }
      }
    } else if ((al_eq(head(f), sym("type")) &&
      pairp(tail(f)) &&
      (!(xalT18bDynInType(nth(2n, f), dts) === null)))) {
      return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, acc);
    } else if ((al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data")])) &&
      pairp(tail(f)) &&
      (!(xalT18bDynInType(tail(tail(f)), dts) === null)))) {
      return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, acc);
    } else {
      return xalT18bEmitForms(tail(forms), st, reach, dts, hasRoots, cons(f, acc));
    }
  }
}

/** If `--roots` directly requested an effect-trait generic `g` that has an impure solution, fail closed with Section 3.3 text. */
// local
function xalT18bChkRootGens(gns: unknown, gens: unknown, reach: unknown): unknown {
  if ((gns === null)) {
    return cons(true, null);
  } else {
    const g = head(gns);
    const gr = (gens.get(g) ?? null);
    if ((!reach.has(g))) {
      return xalT18bChkRootGens(tail(gns), gens, reach);
    } else {
      const bad = xalT18bFirstImpureSol(al_at(gr, 6n));
      if ((!(bad === null))) {
        return cons(
          null,
          (
            (al_at(bad, 3n) === null)
              ? ("Trait error: instance " + g + " is effectful and cannot be extracted")
              : xalT18bImpureErr(al_at(bad, 3n))
          )
        );
      } else {
        return xalT18bChkRootGens(tail(gns), gens, reach);
      }
    }
  }
}

/** First impure solution in `sols`, or nil. */
// local
function xalT18bFirstImpureSol(sols: unknown): unknown {
  if ((sols === null)) {
    return null;
  } else if ((!(al_truthy(al_at(head(sols), 2n))))) {
    return head(sols);
  } else {
    return xalT18bFirstImpureSol(tail(sols));
  }
}

/** Zero-instance check: every target effect-trait constrained generic must have >= 1 pure instance. */
// local
function xalT18bChkZeroGens(gns: unknown, gens: unknown, reach: unknown, hasRoots: unknown): unknown {
  if ((gns === null)) {
    return cons(true, null);
  } else {
    const g = head(gns);
    const gr = (gens.get(g) ?? null);
    if ((al_truthy(hasRoots) && (!reach.has(g)))) {
      return xalT18bChkZeroGens(tail(gns), gens, reach, hasRoots);
    } else if ((xalT18bCountPureSols(al_at(gr, 6n), 0n) === 0n)) {
      return cons(
        null,
        ("Verification target " + al_at(gr, 0n) + " has zero checked instances: no pure impl satisfies its constraints")
      );
    } else {
      return xalT18bChkZeroGens(tail(gns), gens, reach, hasRoots);
    }
  }
}

/** Count pure solutions in `sols`. */
// local
function xalT18bCountPureSols(sols: unknown, n: bigint): bigint {
  if ((sols === null)) {
    return n;
  } else {
    return xalT18bCountPureSols(tail(sols), (al_truthy(al_at(head(sols), 2n)) ? al_wrap((n + 1n)) : n));
  }
}

/** Zero-instance check: every effect-trait parameterized impl must yield >= 1 pure instance (whole-file mode). */
// local
function xalT18bChkZeroPimpls(tns: unknown, st: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    const tn = head(tns);
    const pis = ((al_at(st, 3n)).get(tn) ?? null);
    const pureIs = xalT18bPureInsts(al_map_get_or(al_at(st, 2n), tn, null), null);
    const bad = xalT18bUnusedPimpl(pis, pureIs);
    if ((!(bad === null))) {
      return cons(
        null,
        ("Verification target impl of " + tn + " for (" + xalT18bTupleText(al_at(bad, 4n)) + ") has zero checked instances")
      );
    } else {
      return xalT18bChkZeroPimpls(tail(tns), st);
    }
  }
}

/** First parameterized impl with no pure generated instance matching its patterns. */
// local
function xalT18bUnusedPimpl(pis: unknown, is: unknown): unknown {
  if ((pis === null)) {
    return null;
  } else if (al_truthy(xalT18bPimplHasInstP(head(pis), is))) {
    return xalT18bUnusedPimpl(tail(pis), is);
  } else {
    return head(pis);
  }
}

/** True when some parameterized-origin pure instance in `is` matches `pi`'s patterns. */
// local
function xalT18bPimplHasInstP(pi: unknown, is: unknown): boolean {
  if ((is === null)) {
    return null;
  } else if ((al_eq(al_at(head(is), 5n), sym("param")) &&
    al_truthy(head(xalT18bMatchList(al_at(pi, 4n), al_at(head(is), 1n), xalT18bMapCar(al_at(pi, 1n)), new Map(), new Map()))))) {
    return true;
  } else {
    return xalT18bPimplHasInstP(pi, tail(is));
  }
}

/** Zero-instance check: every effect-trait default method must be inherited by >= 1 pure instance (whole-file mode). */
// local
function xalT18bChkZeroDefaults(tns: unknown, st: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    const tr = ((al_at(st, 0n)).get(head(tns)) ?? null);
    const is = xalT18bPureInsts(al_map_get_or(al_at(st, 2n), head(tns), null), null);
    const bad = xalT18bUnusedDefault(al_at(tr, 5n), is);
    if ((!(bad === null))) {
      return cons(
        null,
        ("Verification target default method " + bad + " of trait " + head(tns) + " has zero checked instances (no pure instance inherits it)")
      );
    } else {
      return xalT18bChkZeroDefaults(tail(tns), st);
    }
  }
}

/** Filter pure instances of a trait. */
// local
function xalT18bPureInsts(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return reverse(acc);
  } else if (al_truthy(al_at(head(is), 6n))) {
    return xalT18bPureInsts(tail(is), cons(head(is), acc));
  } else {
    return xalT18bPureInsts(tail(is), acc);
  }
}

/** First default method not inherited by any pure instance. */
// local
function xalT18bUnusedDefault(ms: unknown, is: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (((!(al_at(head(ms), 5n) === null)) && (!(al_truthy(xalT18bInheritsP(al_at(head(ms), 0n), is)))))) {
    return al_at(head(ms), 0n);
  } else {
    return xalT18bUnusedDefault(tail(ms), is);
  }
}

/** True when some instance in `is` does not override method `m`. */
// local
function xalT18bInheritsP(m: string, is: unknown): boolean {
  if ((is === null)) {
    return null;
  } else if ((!((al_at(head(is), 3n)).has(m)))) {
    return true;
  } else {
    return xalT18bInheritsP(m, tail(is));
  }
}

/** Check supertrait obligations on every concrete instance (including effect variance compatibility). */
// local
function xalT18bChkAllSupers(tns: unknown, st: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (_r(xalT18bChkInstListSupers(al_map_get_or(al_at(st, 2n), head(tns), null), st)))(),
      xalT18bChkAllSupers(tail(tns), st)
    );
  }
}

/** Check supertrait obligations for one trait's instance list. */
// local
function xalT18bChkInstListSupers(is: unknown, st: unknown): unknown {
  if ((is === null)) {
    return cons(true, null);
  } else {
    const inst = head(is);
    const tr = ((al_at(st, 0n)).get(al_at(inst, 0n)) ?? null);
    return xalLetOk(
      (_s(xalT18bChkInstSupers(al_at(tr, 6n), tr, inst, st)))(),
      xalT18bChkInstListSupers(tail(is), st)
    );
  }
}

/** Check every supertrait of instance `inst`. */
// local
function xalT18bChkInstSupers(ss: unknown, tr: unknown, inst: unknown, st: unknown): unknown {
  if ((ss === null)) {
    return cons(true, null);
  } else {
    const sup = stringDowncase(al_str(head(head(ss))));
    const bm = xalT15ZipMap(al_at(tr, 1n), al_at(inst, 1n), new Map());
    const em = xalT15ZipMap(al_at(tr, 2n), al_at(inst, 2n), new Map());
    if ((al_at(st, 0n)).has(sup)) {
      const str0 = ((al_at(st, 0n)).get(sup) ?? null);
      const n = xalProperListLen(al_at(str0, 1n));
      const m = xalProperListLen(al_at(str0, 2n));
      const tup = xalT18bTsubstList(xalT18bTaken(tail(head(ss)), n), bm);
      const ea = xalT18bPadEffs(xalT15Dropn(tail(head(ss)), n), m);
      const sinst = xalT18bFindInst(sup, tup, st);
      if ((sinst === null)) {
        return cons(
          null,
          ("Type error: types (" + xalT18bTupleText(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0n) + " for (" + xalT18bTupleText(al_at(inst, 1n)) + ")")
        );
      } else {
        const req = xalT18bNormEffList(ea, em, null, null);
        const ok = (
          al_truthy(head(req))
            ? xalT18bSuperEffsOk(al_at(sinst, 2n), tail(req), al_at(str0, 2n), al_at(str0, 3n))
            : null
        );
        if (al_truthy(ok)) {
          return xalT18bChkInstSupers(tail(ss), tr, inst, st);
        } else {
          return cons(
            null,
            ("Type error: supertrait " + sup + " for (" + xalT18bTupleText(tup) + ") has incompatible effects for impl of " + al_at(tr, 0n))
          );
        }
      }
    } else {
      const tup = xalT18bTsubstList(tail(head(ss)), bm);
      if (al_truthy(xalT18bOtherImplP(sup, tup, st))) {
        return xalT18bChkInstSupers(tail(ss), tr, inst, st);
      } else {
        return cons(
          null,
          ("Type error: types (" + xalT18bTupleText(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0n) + " for (" + xalT18bTupleText(al_at(inst, 1n)) + ")")
        );
      }
    }
  }
}

/** True when every supertrait effect argument satisfies its variance against `req`. */
// local
function xalT18bSuperEffsOk(actuals: unknown, reqs: unknown, eps: unknown, varmap: unknown): boolean {
  if (((actuals === null) || (reqs === null) || (eps === null))) {
    return true;
  } else if (al_truthy(xalT18bEffCompatP((varmap.get(head(eps)) ?? null), head(actuals), head(reqs)))) {
    return xalT18bSuperEffsOk(tail(actuals), tail(reqs), tail(eps), varmap);
  } else {
    return null;
  }
}

/** Emission round with bounded on-demand parameterized impl instantiation. */
// local
function xalT18bRounds(forms: unknown, st: unknown, reach: unknown, directRoots: unknown, dts: unknown, hasRoots: unknown, n: bigint): unknown {
  return xalLetOk(
    (_o(xalT18bChkOverlap(mapKeys(al_at(st, 0n)), st)))(
      _s(xalT18bChkAllSupers(mapKeys(al_at(st, 0n)), st)),
      gens(xalT18bCollectGens(forms, st, new Map())),
      _rg((al_truthy(hasRoots) ? xalT18bChkRootGens(mapKeys(gens), gens, directRoots) : cons(true, null)))
    ),
    (() => {
      const sigs = xalT18bCollectPsigs(forms, gens, new Map());
      const st2 = [
        al_at(st, 0n),
        al_at(st, 1n),
        al_at(st, 2n),
        al_at(st, 3n),
        gens,
        al_at(st, 5n),
        al_at(st, 6n),
        sigs
      ];
      const r = xalT18bEmitForms(forms, st2, reach, dts, hasRoots, null);
      const gi = (al_truthy(al_at(r, 0n)) ? xalT18bEmitPureInsts(mapKeys(al_at(st2, 2n)), st2, null) : r);
      const gg = (
        (al_truthy(al_at(r, 0n)) && al_truthy(al_at(gi, 0n)))
          ? xalT18bEmitPureGens(mapKeys(gens), st2, al_at(gi, 1n))
          : gi
      );
      if ((al_truthy(al_at(r, 0n)) && al_truthy(al_at(gi, 0n)) && al_truthy(al_at(gg, 0n)))) {
        return xalLetOk(
          (_zg(xalT18bChkZeroGens(mapKeys(gens), gens, reach, hasRoots)))(
            _zp((al_truthy(hasRoots) ? cons(true, null) : xalT18bChkZeroPimpls(mapKeys(al_at(st2, 3n)), st2))),
            _zd((al_truthy(hasRoots) ? cons(true, null) : xalT18bChkZeroDefaults(mapKeys(al_at(st2, 0n)), st2)))
          ),
          cons(true, xalAppendFast(al_at(r, 1n), reverse(al_at(gg, 1n))))
        );
      } else if (((!(al_at(gg, 3n) === null)) && (n < 8n) && (!(xalT18bServeNeed(al_at(gg, 3n), st) === null)))) {
        return xalT18bRounds(forms, xalT18bAddInst(xalT18bServeNeed(al_at(gg, 3n), st), st), reach, directRoots, dts, hasRoots, al_wrap((n + 1n)));
      } else {
        return cons(null, al_at(gg, 1n));
      }
    })()
  );
}

/** Entry point for Wave-T18B proof-tool parity in alien-lean (runs right before xal-t15-desugar). */
export function xalT18bDesugar(forms: unknown, roots: unknown): unknown {
  if ((!al_truthy(xalT18bPresentP(forms)))) {
    return cons(true, forms);
  } else {
    const rs = xalT18bFindSym([forms], "__xt18_");
    const re = xalT15RecImplErr(forms);
    if ((!(rs === null))) {
      return cons(null, ("Trait error: symbol " + al_str(rs) + " uses the reserved __xt18_ namespace"));
    } else if ((!(re === null))) {
      return cons(null, re);
    } else {
      const hasRoots = al_bool((!(roots === null)));
      const dts = xalT18bCollectDynTypes(forms, new Map(), 16n);
      const ds = xalT18bReachSeeds(forms, new Map(), null);
      const directRoots = (al_truthy(hasRoots) ? tail(xalT18bRootSeeds(roots, head(ds), null, new Map())) : new Map());
      const reach = xalT18bComputeReach(forms, roots);
      return xalLetOk(
        (_dn(xalT18bChkReachDyn(forms, reach, dts, hasRoots)))(
          _al(xalT15AliasTargets(forms, xalT15AliasNames(forms, new Map()), xalT15TraitNames(forms, new Map()))),
          st1(xalT18bCollectTraits(forms, [new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map()])),
          _sh(xalT18bChkAllShorthand(forms, al_at(st1, 0n))),
          st2(xalT18bCollectImpls(forms, st1))
        ),
        (
          (al_len(al_at(st2, 0n)) === 0n)
            ? (() => {
              const r = xalT18bEmitForms(forms, st2, reach, dts, hasRoots, null);
              if (al_truthy(al_at(r, 0n))) {
                return cons(true, al_at(r, 1n));
              } else {
                return cons(null, al_at(r, 1n));
              }
            })()
            : (() => {
              const st3 = xalT18bInstFix(xalT18bDemand(forms, st2, null), st2, 16n);
              return xalT18bRounds(forms, st3, reach, directRoots, dts, hasRoots, 0n);
            })()
        )
      );
    }
  }
}

