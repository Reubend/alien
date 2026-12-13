// [Alien pure view (ts) | 193 fns, 0 structs | 0 effectful]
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

/** Reject invalid uniqueness prefixes like !i64 (only vec/map/typed-vecs allowed) */
export function xanValidBangTypeP(sym_2: unknown): unknown {
  const s = stringDowncase(al_str(sym_2));
  if (((al_len(s) > 0n) && (al_at(s, 0n) === 33n))) {
    return ((al_len(s) > 1n) ? xanBangBaseP(al_sub(s, 1n, al_len(s))) : null);
  } else {
    return true;
  }
}

/** Return true if a resolved type expression carries a top-level '!' uniqueness sigil. */
export function xanTypeIsUniqueP(ty: unknown): unknown {
  return al_or(
    (symbolp(ty) ? xanSymBangP(ty) : null),
    () => (pairp(ty) ? (symbolp(head(ty)) ? xanSymBangP(head(ty)) : null) : null)
  );
}

/** Construct (? inner) while collapsing nested (? (? T)) into (? T). */
export function xanCollapseOptType(inner: unknown): unknown {
  if ((pairp(inner) &&
    al_truthy(xanProperListP(inner)) &&
    (xanProperListLen(inner) === 2n) &&
    symbolp(head(inner)) &&
    al_equal(stringDowncase(al_str(head(inner))), "?"))) {
    return inner;
  } else {
    return [sym("?"), inner];
  }
}

/**
 * Canonicalize built-in primitive type synonym symbols (fixnum -> i64, integer -> int, number -> num, string -> str,
 * etc.) for structural deduplication. Wave-T11 keeps `int` apart from `i64`: `int` is the exact unbounded integer.
 */
export function xanCanonPrimSym(s: unknown): unknown {
  const low = stringDowncase(al_str(s));
  if (al_equal(low, "fixnum")) {
    return sym("i64");
  } else if (al_equal(low, "integer")) {
    return sym("int");
  } else if (al_equal(low, "number")) {
    return sym("num");
  } else if (al_equal(low, "float")) {
    return sym("f64");
  } else if (al_equal(low, "boolean")) {
    return sym("bool");
  } else if (al_equal(low, "string")) {
    return sym("str");
  } else if (al_equal(low, "symbol")) {
    return sym("sym");
  } else if (al_equal(low, "vector")) {
    return sym("vec");
  } else if (al_equal(low, "function")) {
    return sym("fn");
  } else if (al_equal(low, "val")) {
    return sym("any");
  } else {
    return s;
  }
}

/** Recursively canonicalize primitive type synonyms across a list of type expressions. */
export function xanCanonPrimTypeList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xanCanonPrimTypeList(tail(xs), cons(xanCanonPrimTypeExpr(head(xs)), acc));
  }
}

/** Recursively canonicalize built-in primitive type synonyms inside a type expression for union member deduplication. */
export function xanCanonPrimTypeExpr(ty: unknown): unknown {
  if (((ty === null) || al_eq(ty, true))) {
    return ty;
  } else if (symbolp(ty)) {
    return xanCanonPrimSym(ty);
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const hs = stringDowncase(al_str(hd));
    const n = xanProperListLen(ty);
    if (al_eq(hd, sym("quote"))) {
      return ty;
    } else if ((al_eq(hd, sym("__xan_nom")) || al_equal(hs, "struct"))) {
      return ty;
    } else if ((al_equal(hs, "fn") && ((n === 3n) || (n === 4n)) && al_truthy(xanProperListP(head(tail(ty)))))) {
      const ps = xanCanonPrimTypeList(head(tail(ty)), null);
      const rt = xanCanonPrimTypeExpr(nth(2n, ty));
      if ((n === 4n)) {
        return [sym("fn"), ps, rt, nth(3n, ty)];
      } else {
        return [sym("fn"), ps, rt];
      }
    } else {
      return cons(xanCanonPrimSym(hd), xanCanonPrimTypeList(tail(ty), null));
    }
  } else {
    return ty;
  }
}

/** Return true if a type expression equals an element already present in a list. */
export function xanTypeMemberP(ty: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(ty, head(xs))) {
    return true;
  } else {
    return xanTypeMemberP(ty, tail(xs));
  }
}

/** Flatten nested (or ...), extract nil and (? T) nullability, reject !unique members, and deduplicate union members. */
export function xanFlattenOrTypes(xs: unknown, hasNil: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, cons(hasNil, reverse(acc)));
  } else {
    const m = head(xs);
    if ((m === null)) {
      return xanFlattenOrTypes(tail(xs), true, acc);
    } else if (al_truthy(xanTypeIsUniqueP(m))) {
      return cons(null, ("Unique '!' type is not allowed inside (or ...) union: " + al_str(m)));
    } else if ((pairp(m) &&
      al_truthy(xanProperListP(m)) &&
      symbolp(head(m)) &&
      al_equal(stringDowncase(al_str(head(m))), "or"))) {
      return xanFlattenOrTypes(append(tail(m), tail(xs)), hasNil, acc);
    } else if ((pairp(m) &&
      al_truthy(xanProperListP(m)) &&
      (xanProperListLen(m) === 2n) &&
      symbolp(head(m)) &&
      al_equal(stringDowncase(al_str(head(m))), "?"))) {
      return xanFlattenOrTypes(cons(head(tail(m)), tail(xs)), true, acc);
    } else {
      const cm = xanCanonPrimTypeExpr(m);
      if (al_truthy(xanTypeMemberP(cm, acc))) {
        return xanFlattenOrTypes(tail(xs), hasNil, acc);
      } else {
        return xanFlattenOrTypes(tail(xs), hasNil, cons(cm, acc));
      }
    }
  }
}

/** Normalize a union's member type list: flatten nested (or ...), dedupe members, collapse (or T nil) -> (? T) and (or T T) -> T. */
export function xanNormalizeOrType(args: unknown): unknown {
  return xanLetOk(
    (fr(xanFlattenOrTypes(args, null, null)))(),
    (() => {
      const hasNil = head(fr);
      const ms = tail(fr);
      if ((ms === null)) {
        return cons(null, "Union type (or ...) must contain at least one non-nil type");
      } else if ((tail(ms) === null)) {
        if (al_truthy(hasNil)) {
          return cons(true, xanCollapseOptType(head(ms)));
        } else {
          return cons(true, head(ms));
        }
      } else {
        const u = cons(sym("or"), ms);
        if (al_truthy(hasNil)) {
          return cons(true, xanCollapseOptType(u));
        } else {
          return cons(true, u);
        }
      }
    })()
  );
}

/** Validate (or ...) syntactic arguments: each is either nil or a non-unique type expression, with at least one non-nil member. */
export function xanOrTypeArgsP(xs: unknown, tmap: unknown, tparams: unknown, epSet: unknown, allowNom: unknown, seenNonnull: unknown): unknown {
  if ((xs === null)) {
    return seenNonnull;
  } else if (pairp(xs)) {
    const a = head(xs);
    if ((a === null)) {
      return xanOrTypeArgsP(tail(xs), tmap, tparams, epSet, allowNom, seenNonnull);
    } else if (al_truthy(xanTypeExprPIn(a, tmap, tparams, epSet, true, allowNom, null))) {
      return xanOrTypeArgsP(tail(xs), tmap, tparams, epSet, allowNom, true);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Return true if any element in a list of type expressions mentions future or (future T) directly or via struct/data fields. */
export function xanTypeListMentionsFutureP(xs: unknown, smap: unknown, dmap: unknown, visited: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xanTypeMentionsFutureP(head(xs), smap, dmap, visited))) {
    return true;
  } else {
    return xanTypeListMentionsFutureP(tail(xs), smap, dmap, visited);
  }
}

/** Return true if any (field-name . field-type) spec mentions future or (future T) directly or transitively. */
export function xanFieldsMentionFutureP(fspecs: unknown, smap: unknown, dmap: unknown, visited: unknown): unknown {
  if ((fspecs === null)) {
    return null;
  } else if (al_truthy(xanTypeMentionsFutureP(tail(head(fspecs)), smap, dmap, visited))) {
    return true;
  } else {
    return xanFieldsMentionFutureP(tail(fspecs), smap, dmap, visited);
  }
}

/** Return true if any ADT variant field spec mentions future or (future T) directly or transitively. */
export function xanVariantsMentionFutureP(vs: unknown, smap: unknown, dmap: unknown, visited: unknown): unknown {
  if ((vs === null)) {
    return null;
  } else if (al_truthy(xanFieldsMentionFutureP(tail(head(vs)), smap, dmap, visited))) {
    return true;
  } else {
    return xanVariantsMentionFutureP(tail(vs), smap, dmap, visited);
  }
}

/** Return true if a resolved type expression mentions future or (future T) directly or through referenced struct/data fields. */
export function xanTypeMentionsFutureP(ty: unknown, smap: unknown, dmap: unknown, visited: unknown): unknown {
  if (symbolp(ty)) {
    if (al_equal(stringDowncase(al_str(ty)), "future")) {
      return true;
    } else if (((!(smap === null)) && smap.has(ty) && (!visited.has(ty)))) {
      return xanFieldsMentionFutureP(al_at((smap.get(ty) ?? null), 1n), smap, dmap, mapPut(visited, ty, true));
    } else if (((!(dmap === null)) && dmap.has(ty) && (!visited.has(ty)))) {
      return xanVariantsMentionFutureP(al_at((dmap.get(ty) ?? null), 1n), smap, dmap, mapPut(visited, ty, true));
    } else {
      return null;
    }
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const s = stringDowncase(al_str(hd));
    if (al_equal(s, "future")) {
      return true;
    } else if ((al_eq(hd, sym("__xan_ref")) && (xanProperListLen(ty) >= 4n))) {
      return xanTypeMentionsFutureP(head(tail(ty)), smap, dmap, visited);
    } else if (((al_eq(hd, sym("__xan_nom")) || al_equal(s, "struct")) &&
      (xanProperListLen(ty) === 2n) &&
      symbolp(head(tail(ty))))) {
      return xanTypeMentionsFutureP(head(tail(ty)), smap, dmap, visited);
    } else if ((al_equal(s, "fn") &&
      ((xanProperListLen(ty) === 3n) || (xanProperListLen(ty) === 4n)) &&
      al_truthy(xanProperListP(head(tail(ty)))))) {
      return al_or(
        xanTypeListMentionsFutureP(head(tail(ty)), smap, dmap, visited),
        () => xanTypeMentionsFutureP(nth(2n, ty), smap, dmap, visited)
      );
    } else if (((!(smap === null)) && smap.has(hd))) {
      return al_or(
        xanTypeListMentionsFutureP(tail(ty), smap, dmap, visited),
        () => (
          (!visited.has(hd))
            ? xanFieldsMentionFutureP(al_at((smap.get(hd) ?? null), 1n), smap, dmap, mapPut(visited, hd, true))
            : null
        )
      );
    } else if (((!(dmap === null)) && dmap.has(hd))) {
      return al_or(
        xanTypeListMentionsFutureP(tail(ty), smap, dmap, visited),
        () => (
          (!visited.has(hd))
            ? xanVariantsMentionFutureP(al_at((dmap.get(hd) ?? null), 1n), smap, dmap, mapPut(visited, hd, true))
            : null
        )
      );
    } else {
      return xanTypeListMentionsFutureP(tail(ty), smap, dmap, visited);
    }
  } else {
    return null;
  }
}

/** Validate that every type argument in a parameterized type list is a well-formed type expression. */
export function xanTypeExprListP(xs: unknown, tmap: unknown, tparams: unknown, epSet: unknown, intarg: unknown, allowNom: unknown, allowVal: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return (
      al_truthy(xanTypeExprPIn(head(xs), tmap, tparams, epSet, intarg, allowNom, allowVal))
        ? xanTypeExprListP(tail(xs), tmap, tparams, epSet, intarg, allowNom, allowVal)
        : null
    );
  } else {
    return null;
  }
}

/** Check syntactic well-formedness and arity of a type expression, enforcing top-level-only '!', effect scope, and return-only (values ...). */
export function xanTypeExprPIn(expr: unknown, tmap: unknown, tparams: unknown, epSet: unknown, intarg: unknown, allowNom: unknown, allowVal: unknown): unknown {
  if (symbolp(expr)) {
    if (((expr === null) || al_eq(expr, true))) {
      return null;
    } else if (al_truthy(xanSymBangP(expr))) {
      return ((intarg === null) ? xanValidBangTypeP(expr) : null);
    } else {
      return (
        ((!(tparams === null)) && tparams.has(expr))
          ? true
          : al_or(
            xanKnownPrimTypeP(expr),
            () => (
              al_bool((!(tmap === null))) &&
              (al_bool(tmap.has(expr)) && al_bool((xanTmapArity(tmap, expr) === 0n)))
            )
          )
      );
    }
  } else if ((pairp(expr) &&
    al_truthy(xanProperListP(expr)) &&
    symbolp(head(expr)) &&
    (!(head(expr) === null)) &&
    (!(al_eq(head(expr), true))))) {
    const hd = head(expr);
    const args = tail(expr);
    const s = stringDowncase(al_str(hd));
    const bs = xanUnbangTypeStr(hd);
    const n = xanProperListLen(args);
    if ((al_eq(hd, sym("quote")) && (n === 1n))) {
      return ((intarg === null) ? xanT12SymlitP(expr) : null);
    } else if (al_eq(hd, sym("__xan_ref"))) {
      return (
        al_truthy(allowNom)
          ? ((n >= 3n) ? xanTypeExprPIn(head(args), tmap, tparams, epSet, intarg, allowNom, null) : null)
          : null
      );
    } else if ((al_truthy(allowNom) && al_eq(hd, sym("__xan_nom")))) {
      return (
        (n === 1n)
          ? (
            al_truthy(xanNameSymP(head(args)))
              ? (
                al_bool((!(tmap === null))) &&
                (al_bool(tmap.has(head(args))) && al_bool((xanTmapArity(tmap, head(args)) === 0n)))
              )
              : null
          )
          : null
      );
    } else if (al_truthy(xanSymBangP(hd))) {
      if ((!(intarg === null))) {
        return null;
      } else if (al_equal(s, "!vec")) {
        return (
          al_truthy(((n === 1n) ? true : ((n === 2n) ? xanT12TylenSlotP(head(tail(args)), tparams) : null)))
            ? xanTypeExprPIn(head(args), tmap, tparams, epSet, true, allowNom, null)
            : null
        );
      } else if (al_equal(s, "!map")) {
        return ((n === 2n) ? xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, null) : null);
      } else if (al_truthy(xanPackedVecBaseP(bs))) {
        return ((n === 1n) ? xanT12TylenSlotP(head(args), tparams) : null);
      } else {
        return null;
      }
    } else if (al_truthy(xanPackedVecBaseP(s))) {
      return ((n === 1n) ? xanT12TylenSlotP(head(args), tparams) : null);
    } else if (al_equal(s, "vec")) {
      return (
        al_truthy(((n === 1n) ? true : ((n === 2n) ? xanT12TylenSlotP(head(tail(args)), tparams) : null)))
          ? xanTypeExprPIn(head(args), tmap, tparams, epSet, true, allowNom, null)
          : null
      );
    } else if ((al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "pid"))) {
      return ((n === 1n) ? xanTypeExprPIn(head(args), tmap, tparams, epSet, true, allowNom, null) : null);
    } else if (al_equal(s, "or")) {
      return (
        (n >= 2n)
          ? (
            al_truthy(xanT12OrSymlitsOkP(args, al_bool((intarg === null))))
              ? xanOrTypeArgsP(xanT12DropQuoted(args, null), tmap, tparams, epSet, allowNom, xanT12AnyQuotedP(args))
              : null
          )
          : null
      );
    } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
      return ((n === 2n) ? xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, null) : null);
    } else if (al_equal(s, "tuple")) {
      return ((n >= 1n) ? xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, null) : null);
    } else if (al_equal(s, "values")) {
      return (
        al_truthy(allowVal)
          ? ((n >= 1n) ? xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, null) : null)
          : null
      );
    } else if (al_equal(s, "struct")) {
      return (
        (n === 1n)
          ? (
            al_truthy(xanNameSymP(head(args)))
              ? (
                al_bool((!al_truthy(xanSymBangP(head(args))))) &&
                (
                  al_bool((!(tmap === null))) &&
                  (al_bool(tmap.has(head(args))) && al_bool((xanTmapArity(tmap, head(args)) === 0n)))
                )
              )
              : null
          )
          : null
      );
    } else if (al_equal(s, "fn")) {
      return (
        ((n === 2n) || (n === 3n))
          ? (
            al_truthy(xanProperListP(head(args)))
              ? (
                al_truthy(xanTypeExprListP(head(args), tmap, tparams, epSet, true, allowNom, null))
                  ? (
                    al_truthy(xanTypeExprPIn(head(tail(args)), tmap, tparams, epSet, true, allowNom, true))
                      ? ((n === 2n) ? true : xanValidFnEffP(nth(2n, args), epSet))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    } else if (((!(tmap === null)) && tmap.has(hd) && (xanTmapArity(tmap, hd) > 0n))) {
      return (
        (n === xanTmapArity(tmap, hd))
          ? xanTypeArgsP(args, xanTmapEpflags(tmap, hd), tmap, tparams, epSet, allowNom, ((intarg === null) ? xanTmapDataP(tmap, hd) : null))
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Validate the arguments of a declared parameterized type, checking effect binder positions as effects
 * (an in-scope !e, a concrete capability, a capability list, or nil for pure), admitting closed singleton symbol
 * unions directly as top-level `data` type arguments when `allow-data-arg` is true, and all others as nested types.
 */
export function xanTypeArgsP(args: unknown, flags: unknown, tmap: unknown, tparams: unknown, epSet: unknown, allowNom: unknown, allowDataArg: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if ((!pairp(args))) {
    return null;
  } else if ((pairp(flags) && al_truthy(head(flags)))) {
    return (
      al_truthy(xanValidFnEffP(head(args), epSet))
        ? xanTypeArgsP(tail(args), tail(flags), tmap, tparams, epSet, allowNom, allowDataArg)
        : null
    );
  } else {
    return (
      al_truthy(al_or(
        (al_truthy(allowDataArg) ? xanT12ClosedSymsetTypeP(head(args)) : null),
        () => xanTypeExprPIn(head(args), tmap, tparams, epSet, true, allowNom, null)
      ))
        ? xanTypeArgsP(tail(args), (pairp(flags) ? tail(flags) : null), tmap, tparams, epSet, allowNom, allowDataArg)
        : null
    );
  }
}

/** Check whether a raw top-level syntactic type expression is well-formed (forbidding internal __xan_nom wrappers). */
export function xanTypeExprP(expr: unknown, tmap: unknown, tparams: unknown, epSet: unknown, allowVal: unknown): unknown {
  return xanTypeExprPIn(expr, tmap, tparams, epSet, null, null, allowVal);
}

/** Check whether an alias-expanded type expression is well-formed, permitting internal __xan_nom nominal wrappers. */
export function xanTypeExprExpandedP(expr: unknown, tmap: unknown, tparams: unknown, epSet: unknown, allowVal: unknown): unknown {
  return xanTypeExprPIn(expr, tmap, tparams, epSet, null, true, allowVal);
}

/**
 * Canonicalize type expression into internal kind representation:
 * 'int | 'float | 'bool | 'null | 'str | 'sym | 'slice | 'pid | (cons 'pid msg-k) | 'i64vec | 'i32vec | 'u8vec | 'f32vec | 'f64vec
 * | 'vec | (cons 'vec ek) | 'pvec | (cons 'pvec ek) | 'map | (cons 'map (cons kk vk))
 * | 'pair | (cons 'pair (cons ak bk)) | 'fn | (cons 'fn (cons aks rk))
 * | (cons 'fn-eff (cons eff-list (cons aks rk))) | (cons 'opt inner) | (cons 'union member-ks)
 * | (cons 'tuple elem-ks) | (cons 'values slot-ks)
 * | 'list | (cons 'list elem-k) | (cons 'struct (cons sname args))
 * | (cons 'data (cons dname args)) | (cons 'tparam sym) | 'any
 * Canonicalize a list of type argument expressions into internal semantic kinds with intarg context.
 */
export function xanTypeKindListIn(xs: unknown, smap: unknown, dmap: unknown, tpBind: unknown, intarg: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const k = xanTypeKindIn(head(xs), smap, dmap, tpBind, intarg);
    if ((k === null)) {
      return cons(null, null);
    } else {
      return xanTypeKindListIn(tail(xs), smap, dmap, tpBind, intarg, cons(k, acc));
    }
  }
}

/** Flatten and deduplicate union member kinds, pulling nullability into has-nil so (? T) and (or T nil) share one canonical form. */
export function xanFlattenUnionKinds(ks: unknown, hasNil: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return cons(hasNil, reverse(acc));
  } else {
    const k = head(ks);
    if (al_eq(k, sym("null"))) {
      return xanFlattenUnionKinds(tail(ks), true, acc);
    } else if ((pairp(k) && al_eq(head(k), sym("opt")))) {
      return xanFlattenUnionKinds(cons(tail(k), tail(ks)), true, acc);
    } else if ((pairp(k) && al_eq(head(k), sym("union")))) {
      return xanFlattenUnionKinds(append(tail(k), tail(ks)), hasNil, acc);
    } else if (al_truthy(xanTypeMemberP(k, acc))) {
      return xanFlattenUnionKinds(tail(ks), hasNil, acc);
    } else {
      return xanFlattenUnionKinds(tail(ks), hasNil, cons(k, acc));
    }
  }
}

/** Build a canonical union, optional, or collapsed singleton semantic kind from a non-empty list of member kinds. */
export function xanMakeUnionKind(ks: unknown): unknown {
  const fr = xanFlattenUnionKinds(ks, null, null);
  const hasNil = head(fr);
  const ms = xanT12MergeSymsets(tail(fr));
  if ((ms === null)) {
    if (al_truthy(hasNil)) {
      return sym("null");
    } else {
      return null;
    }
  } else if ((tail(ms) === null)) {
    if (al_truthy(hasNil)) {
      return cons(sym("opt"), head(ms));
    } else {
      return head(ms);
    }
  } else {
    const u = cons(sym("union"), ms);
    if (al_truthy(hasNil)) {
      return cons(sym("opt"), u);
    } else {
      return u;
    }
  }
}

/** Canonicalize raw (or ...) member expressions (permitting nil members) into internal kinds for union formation. */
export function xanOrMemberKindsIn(xs: unknown, smap: unknown, dmap: unknown, tpBind: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const x = head(xs);
    if ((x === null)) {
      return xanOrMemberKindsIn(tail(xs), smap, dmap, tpBind, cons(sym("null"), acc));
    } else if (al_truthy(xanT12SymlitP(x))) {
      return xanOrMemberKindsIn(tail(xs), smap, dmap, tpBind, cons(cons(sym("symset"), [xanT12SymlitName(x)]), acc));
    } else {
      const k = xanTypeKindIn(x, smap, dmap, tpBind, true);
      if ((k === null)) {
        return cons(null, null);
      } else {
        return xanOrMemberKindsIn(tail(xs), smap, dmap, tpBind, cons(k, acc));
      }
    }
  }
}

/**
 * Canonicalize a bare type NAME: a bound type parameter, a '!'-unique container, a builtin scalar or container,
 * or a 0-arity declared struct or data type. A user declaration of `num`/`number` shadows the numeric builtin.
 */
// local
function xanTypeKindName(expr: unknown, smap: unknown, dmap: unknown): unknown {
  const s = stringDowncase(al_str(expr));
  if (((al_equal(s, "num") || al_equal(s, "number")) &&
    (!(smap === null)) &&
    smap.has(expr) &&
    (xanProperListLen(al_at((smap.get(expr) ?? null), 0n)) === 0n))) {
    return cons(sym("struct"), cons(expr, null));
  } else if (((al_equal(s, "num") || al_equal(s, "number")) &&
    (!(dmap === null)) &&
    dmap.has(expr) &&
    (xanProperListLen(al_at((dmap.get(expr) ?? null), 0n)) === 0n))) {
    return cons(sym("data"), cons(expr, null));
  } else if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return sym("int");
  } else if ((al_equal(s, "int") || al_equal(s, "integer"))) {
    return sym("exint");
  } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
    return sym("num");
  } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
    return sym("float");
  } else if ((al_equal(s, "bool") || al_equal(s, "boolean"))) {
    return sym("bool");
  } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
    return sym("str");
  } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
    return sym("sym");
  } else if (al_equal(s, "slice")) {
    return sym("slice");
  } else if (al_equal(s, "strbuf")) {
    return sym("strbuf");
  } else if (al_equal(s, "ext-bytes")) {
    return sym("ext-bytes");
  } else if (al_equal(s, "mut-bytes")) {
    return sym("mut-bytes");
  } else if (al_equal(s, "pid")) {
    return sym("pid");
  } else if (al_equal(s, "i64-vec")) {
    return sym("i64vec");
  } else if (al_equal(s, "i32-vec")) {
    return sym("i32vec");
  } else if (al_equal(s, "u8-vec")) {
    return sym("u8vec");
  } else if (al_equal(s, "f32-vec")) {
    return sym("f32vec");
  } else if (al_equal(s, "f64-vec")) {
    return sym("f64vec");
  } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
    return sym("vec");
  } else if (al_equal(s, "pvec")) {
    return sym("pvec");
  } else if (al_equal(s, "map")) {
    return sym("map");
  } else if (al_equal(s, "list")) {
    return sym("list");
  } else if (al_equal(s, "pair")) {
    return sym("pair");
  } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
    return sym("fn");
  } else if ((al_equal(s, "any") || al_equal(s, "val"))) {
    return sym("any");
  } else if (al_equal(s, "future")) {
    return null;
  } else if (((!(smap === null)) &&
    smap.has(expr) &&
    (xanProperListLen(al_at((smap.get(expr) ?? null), 0n)) === 0n))) {
    return cons(sym("struct"), cons(expr, null));
  } else if (((!(dmap === null)) &&
    dmap.has(expr) &&
    (xanProperListLen(al_at((dmap.get(expr) ?? null), 0n)) === 0n))) {
    return cons(sym("data"), cons(expr, null));
  } else {
    return null;
  }
}

/**
 * Canonicalize a symbolic type expression, resolving a bound type parameter and the top-level-only '!' sigil
 * before falling back to the ordinary type-name table. A refined or closed-symbol-union type parameter strips to
 * its runtime base at top-level field position and fails closed inside unchecked nested containers (`intarg` true).
 */
// local
function xanTypeKindSym(expr: unknown, smap: unknown, dmap: unknown, tpBind: unknown, intarg: unknown): unknown {
  if (((!(tpBind === null)) && tpBind.has(expr))) {
    const k = (tpBind.get(expr) ?? null);
    if (al_truthy(xanT12RefKP(k))) {
      if (al_truthy(intarg)) {
        return null;
      } else {
        return xanT12RefKBase(k);
      }
    } else if ((al_truthy(intarg) && al_truthy(xanT12SymsetKP(k)))) {
      return null;
    } else {
      return k;
    }
  } else if (al_truthy(xanSymBangP(expr))) {
    if ((al_truthy(intarg) || (!al_truthy(xanValidBangTypeP(expr))))) {
      return null;
    } else {
      const s = xanUnbangTypeStr(expr);
      if (al_equal(s, "vec")) {
        return sym("vec");
      } else if (al_equal(s, "map")) {
        return sym("map");
      } else if (al_equal(s, "strbuf")) {
        return sym("strbuf");
      } else {
        return xanPackedVecKind(s);
      }
    }
  } else {
    return xanTypeKindName(expr, smap, dmap);
  }
}

/** Canonicalize a validated type expression into internal kind representation while enforcing top-level-only '!'. */
export function xanTypeKindIn(expr: unknown, smap: unknown, dmap: unknown, tpBind: unknown, intarg: unknown): unknown {
  if ((expr === null)) {
    return null;
  } else if (symbolp(expr)) {
    return xanTypeKindSym(expr, smap, dmap, tpBind, intarg);
  } else if ((pairp(expr) && al_truthy(xanProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const args = tail(expr);
    const s = stringDowncase(al_str(hd));
    const n = xanProperListLen(args);
    if ((al_eq(hd, sym("quote")) && (n === 1n) && (intarg === null) && al_truthy(xanT12SymlitP(expr)))) {
      return cons(sym("symset"), [xanT12SymlitName(expr)]);
    } else if ((al_eq(hd, sym("__xan_ref")) && (n >= 3n))) {
      if (al_truthy(intarg)) {
        return null;
      } else {
        return xanTypeKindIn(head(args), smap, dmap, tpBind, intarg);
      }
    } else if ((al_eq(hd, sym("__xan_nom")) && (n === 1n) && symbolp(head(args)))) {
      const nm = head(args);
      if (((!(smap === null)) &&
        smap.has(nm) &&
        (xanProperListLen(al_at((smap.get(nm) ?? null), 0n)) === 0n))) {
        return cons(sym("struct"), cons(nm, null));
      } else if (((!(dmap === null)) &&
        dmap.has(nm) &&
        (xanProperListLen(al_at((dmap.get(nm) ?? null), 0n)) === 0n))) {
        return cons(sym("data"), cons(nm, null));
      } else {
        return null;
      }
    } else if (al_truthy(xanSymBangP(hd))) {
      if ((!(intarg === null))) {
        return null;
      } else if ((al_equal(s, "!vec") &&
        ((n === 1n) || ((n === 2n) && al_truthy(xanT12TylenSlotKP(head(tail(args)))))))) {
        const ek = xanT18TypeKindContainerElem(head(args), smap, dmap, tpBind, intarg);
        if ((ek === null)) {
          return null;
        } else {
          return cons(sym("vec"), ek);
        }
      } else if ((al_equal(s, "!map") && (n === 2n))) {
        const kk = xanTypeKindIn(nth(0n, args), smap, dmap, tpBind, true);
        const vk = xanT18TypeKindContainerElem(nth(1n, args), smap, dmap, tpBind, intarg);
        if (((kk === null) || (vk === null))) {
          return null;
        } else {
          return cons(sym("map"), cons(kk, vk));
        }
      } else if ((al_truthy(xanPackedVecBaseP(xanUnbangTypeStr(hd))) &&
        (n === 1n) &&
        al_truthy(xanT12TylenSlotKP(head(args))))) {
        return xanPackedVecKind(xanUnbangTypeStr(hd));
      } else {
        return null;
      }
    } else if ((al_truthy(xanPackedVecBaseP(s)) && (n === 1n) && al_truthy(xanT12TylenSlotKP(head(args))))) {
      return xanPackedVecKind(s);
    } else if ((al_equal(s, "?") && (n === 1n))) {
      const ik = xanTypeKindIn(head(args), smap, dmap, tpBind, true);
      if ((ik === null)) {
        return null;
      } else if ((pairp(ik) && al_eq(head(ik), sym("opt")))) {
        return ik;
      } else {
        return cons(sym("opt"), ik);
      }
    } else if ((al_equal(s, "or") && (n >= 2n))) {
      const kr = xanOrMemberKindsIn(args, smap, dmap, tpBind, null);
      if ((head(kr) === null)) {
        return null;
      } else {
        const uk = xanMakeUnionKind(tail(kr));
        if (al_eq(uk, sym("null"))) {
          return null;
        } else {
          return uk;
        }
      }
    } else if ((al_equal(s, "pid") && (n === 1n))) {
      const mk = xanTypeKindIn(head(args), smap, dmap, tpBind, true);
      if ((mk === null)) {
        return null;
      } else {
        return cons(sym("pid"), mk);
      }
    } else if ((al_equal(s, "tuple") && (n >= 1n))) {
      const kr = xanTypeKindListIn(args, smap, dmap, tpBind, true, null);
      if ((head(kr) === null)) {
        return null;
      } else {
        return cons(sym("tuple"), tail(kr));
      }
    } else if ((al_equal(s, "values") && (n >= 1n))) {
      const kr = xanTypeKindListIn(args, smap, dmap, tpBind, true, null);
      if ((head(kr) === null)) {
        return null;
      } else {
        return cons(sym("values"), tail(kr));
      }
    } else if (al_equal(s, "future")) {
      return null;
    } else if ((al_equal(s, "list") && (n === 1n))) {
      const ek = xanT18TypeKindContainerElem(head(args), smap, dmap, tpBind, intarg);
      if ((ek === null)) {
        return null;
      } else {
        return cons(sym("list"), ek);
      }
    } else if ((al_equal(s, "vec") &&
      ((n === 1n) || ((n === 2n) && al_truthy(xanT12TylenSlotKP(head(tail(args)))))))) {
      const ek = xanT18TypeKindContainerElem(head(args), smap, dmap, tpBind, intarg);
      if ((ek === null)) {
        return null;
      } else {
        return cons(sym("vec"), ek);
      }
    } else if ((al_equal(s, "pvec") && (n === 1n))) {
      const ek = xanT18TypeKindContainerElem(head(args), smap, dmap, tpBind, intarg);
      if ((ek === null)) {
        return null;
      } else {
        return cons(sym("pvec"), ek);
      }
    } else if ((al_equal(s, "map") && (n === 2n))) {
      const kk = xanTypeKindIn(nth(0n, args), smap, dmap, tpBind, true);
      const vk = xanT18TypeKindContainerElem(nth(1n, args), smap, dmap, tpBind, intarg);
      if (((kk === null) || (vk === null))) {
        return null;
      } else {
        return cons(sym("map"), cons(kk, vk));
      }
    } else if ((al_equal(s, "pair") && (n === 2n))) {
      const ak = xanTypeKindIn(nth(0n, args), smap, dmap, tpBind, true);
      const bk = xanTypeKindIn(nth(1n, args), smap, dmap, tpBind, true);
      if (((ak === null) || (bk === null))) {
        return null;
      } else {
        return cons(sym("pair"), cons(ak, bk));
      }
    } else if ((al_equal(s, "fn") && ((n === 2n) || (n === 3n)) && al_truthy(xanProperListP(head(args))))) {
      const akr = xanTypeKindListIn(head(args), smap, dmap, tpBind, true, null);
      const rk = xanTypeKindIn(head(tail(args)), smap, dmap, tpBind, true);
      const er = ((n === 3n) ? xanNormFnEffBound(nth(2n, args), tpBind) : cons(true, null));
      if (((head(akr) === null) || (rk === null) || (head(er) === null))) {
        return null;
      } else {
        const enorm = tail(er);
        if ((enorm === null)) {
          return cons(sym("fn"), cons(tail(akr), rk));
        } else {
          return cons(sym("fn-eff"), cons(enorm, cons(tail(akr), rk)));
        }
      }
    } else if ((al_equal(s, "struct") &&
      (n === 1n) &&
      symbolp(head(args)) &&
      (!(smap === null)) &&
      smap.has(head(args)) &&
      (xanProperListLen(al_at((smap.get(head(args)) ?? null), 0n)) === 0n))) {
      return cons(sym("struct"), cons(head(args), null));
    } else if (((!(smap === null)) &&
      smap.has(hd) &&
      (n > 0n) &&
      (n === xanProperListLen(al_at((smap.get(hd) ?? null), 0n))))) {
      const kr = xanTypeKindArgsIn(args, xanTparamEpflags(al_at((smap.get(hd) ?? null), 0n)), smap, dmap, tpBind, null, null);
      if ((head(kr) === null)) {
        return null;
      } else {
        return cons(sym("struct"), cons(hd, tail(kr)));
      }
    } else if (((!(dmap === null)) &&
      dmap.has(hd) &&
      (n > 0n) &&
      (n === xanProperListLen(al_at((dmap.get(hd) ?? null), 0n))))) {
      const kr = xanTypeKindArgsIn(args, xanTparamEpflags(al_at((dmap.get(hd) ?? null), 0n)), smap, dmap, tpBind, al_bool((intarg === null)), null);
      if ((head(kr) === null)) {
        return null;
      } else {
        return cons(sym("data"), cons(hd, tail(kr)));
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Canonicalize a declared type's arguments, turning effect binder positions into opaque `(eff . names)` kinds,
 * preserving refined and closed-symbol-union arguments on top-level `data` types (`allow-data-arg`), and keeping
 * ordinary value arguments as plain kinds.
 */
export function xanTypeKindArgsIn(args: unknown, flags: unknown, smap: unknown, dmap: unknown, tpBind: unknown, allowDataArg: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(acc));
  } else if ((pairp(flags) && al_truthy(head(flags)))) {
    const er = xanNormFnEffBound(head(args), tpBind);
    if ((head(er) === null)) {
      return cons(null, null);
    } else {
      return xanTypeKindArgsIn(tail(args), tail(flags), smap, dmap, tpBind, allowDataArg, cons(cons(sym("eff"), tail(er)), acc));
    }
  } else {
    const a = head(args);
    const k = ((al_truthy(allowDataArg) && symbolp(a) && (!(tpBind === null)) && tpBind.has(a)) ? (tpBind.get(a) ?? null) : ((al_truthy(allowDataArg) && (!(xanT12FtyRef(a) === null))) ? (() => {
      const bk = xanTypeKindIn(head(tail(a)), smap, dmap, tpBind, null);
      const ref = xanT12FtyRef(a);
      if ((bk === null)) {
        return null;
      } else {
        return xanT12RefKMake(bk, al_at(ref, 0n), al_at(ref, 1n));
      }
    })() : ((al_truthy(allowDataArg) && al_truthy(xanT12ClosedSymsetTypeP(a))) ? xanT12SymsetKind(xanT12ClosedSymsetNames(a)) : xanTypeKindIn(a, smap, dmap, tpBind, true))));
    if ((k === null)) {
      return cons(null, null);
    } else {
      return xanTypeKindArgsIn(tail(args), (pairp(flags) ? tail(flags) : null), smap, dmap, tpBind, allowDataArg, cons(k, acc));
    }
  }
}

/** Map a packed vector base name to its internal semantic kind. */
export function xanPackedVecKind(s: unknown): unknown {
  if (al_equal(s, "i64-vec")) {
    return sym("i64vec");
  } else if (al_equal(s, "i32-vec")) {
    return sym("i32vec");
  } else if (al_equal(s, "u8-vec")) {
    return sym("u8vec");
  } else if (al_equal(s, "f32-vec")) {
    return sym("f32vec");
  } else if (al_equal(s, "f64-vec")) {
    return sym("f64vec");
  } else {
    return null;
  }
}

/**
 * Normalize one effect token under the active type-parameter bindings: a bound effect parameter contributes the
 * effects it was instantiated with, an unbound one keeps its own name, and a non-effect binding fails closed.
 */
export function xanNormFnEffTok(c: unknown, tpBind: unknown, acc: unknown): unknown {
  if (((!(tpBind === null)) && tpBind.has(c))) {
    const k = (tpBind.get(c) ?? null);
    if ((pairp(k) && al_eq(head(k), sym("eff")))) {
      return cons(true, xanNormFnEffList(tail(k), acc));
    } else {
      return cons(null, null);
    }
  } else {
    return cons(true, xanInsertStrSorted(stringDowncase(al_str(c)), acc));
  }
}

/** Fold a validated effect-token list into a canonical effect-name list, resolving bound effect parameters. */
export function xanNormFnEffBoundList(xs: unknown, tpBind: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, acc);
  } else {
    const r = xanNormFnEffTok(head(xs), tpBind, acc);
    if ((head(r) === null)) {
      return cons(null, null);
    } else {
      return xanNormFnEffBoundList(tail(xs), tpBind, tail(r));
    }
  }
}

/**
 * Canonicalize a (fn ...) effect annotation while substituting instantiated effect parameters, returning
 * (ok . effect-names) so an effect parameter bound to a non-effect kind leaves the whole type unmodelled.
 */
export function xanNormFnEffBound(eff: unknown, tpBind: unknown): unknown {
  if ((eff === null)) {
    return cons(true, null);
  } else if (symbolp(eff)) {
    if (al_equal(stringDowncase(al_str(eff)), "!pure")) {
      return cons(true, null);
    } else {
      return xanNormFnEffTok(eff, tpBind, null);
    }
  } else if (pairp(eff)) {
    return xanNormFnEffBoundList(eff, tpBind, null);
  } else {
    return cons(true, null);
  }
}

/** Canonicalize a validated top-level syntactic type expression into the verifier's internal kind representation. */
export function xanTypeKind(expr: unknown, smap: unknown, dmap: unknown, tpBind: unknown): unknown {
  return xanTypeKindIn(expr, smap, dmap, tpBind, null);
}

/** Return true if a semantic kind represents any tagged vector type ('vec or (vec . elem)), excluding pvec. */
export function xanVecKindP(k: unknown): unknown {
  return (al_eq(k, sym("vec")) || (pairp(k) && al_eq(head(k), sym("vec"))));
}

/** Return true if a semantic kind represents any list type ('list, 'empty-list, or (list . elem)). */
export function xanListKindP(k: unknown): unknown {
  return (
    al_eq(k, sym("list")) ||
    (al_eq(k, sym("empty-list")) || (pairp(k) && al_eq(head(k), sym("list"))))
  );
}

/** Return true if a semantic kind represents a nullable (? T) type. */
export function xanOptKindP(k: unknown): unknown {
  return (pairp(k) && al_eq(head(k), sym("opt")));
}

/** Return true if a semantic kind represents a bare or parameterized pid type ('pid or (pid . M)). */
export function xanPidKindP(k: unknown): unknown {
  return (al_eq(k, sym("pid")) || (pairp(k) && al_eq(head(k), sym("pid"))));
}

/** Return true if a semantic kind represents a normalized union (union k1 k2 ...) type. */
export function xanUnionKindP(k: unknown): unknown {
  return (pairp(k) && al_eq(head(k), sym("union")));
}

/** Return true if any member kind in a list is 'bool or recursively contains a top-level 'bool alternative. */
export function xanKindListHasBoolP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xanBoolOrOptBoolP(head(ks)))) {
    return true;
  } else {
    return xanKindListHasBoolP(tail(ks));
  }
}

/**
 * True for an exact-integer semantic kind. Wave-T11 splits the two integer kinds: `int` is the fix61-bounded
 * `i64` boundary kind and `exint` is the source type `int`, an exact unbounded mathematical integer. They
 * reason identically; they differ only at a runtime boundary, where only `int` assumes or discharges fix61.
 */
export function xanIntKP(k: unknown): unknown {
  return (al_eq(k, sym("int")) || al_eq(k, sym("exint")));
}

/**
 * True for the numeric union kind of the source type `num`, which widens from `i64`, `int` and `f64`. No
 * arithmetic is modelled over it: a `num` operand may be a float, so every numeric op on one fails closed.
 */
export function xanNumKP(k: unknown): unknown {
  return al_eq(k, sym("num"));
}

/** Return true if any member kind in a list is 'int or contains 'int as a union/nullable alternative. */
export function xanKindListHasIntP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if ((al_eq(head(ks), sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(head(ks))))) {
    return true;
  } else {
    return xanKindListHasIntP(tail(ks));
  }
}

/** Return true if a nullable (? ...) or union (union ...) kind admits 'int values requiring fix61 bounds at boundaries. */
export function xanKindOptOrUnionHasIntP(k: unknown): unknown {
  if (al_truthy(xanOptKindP(k))) {
    return (al_eq(tail(k), sym("int")) ? true : xanKindOptOrUnionHasIntP(tail(k)));
  } else if (al_truthy(xanUnionKindP(k))) {
    return xanKindListHasIntP(tail(k));
  } else {
    return null;
  }
}

/** Return true if a semantic kind represents a fixed-arity (tuple T1 ... TN) type. */
export function xanTupleKindP(k: unknown): unknown {
  return (pairp(k) && al_eq(head(k), sym("tuple")));
}

/** Return true if a semantic kind represents a multi-value (values T1 ... TN) return type. */
export function xanValuesKindP(k: unknown): unknown {
  return (pairp(k) && al_eq(head(k), sym("values")));
}

/** Return true if any semantic kind in a list is 'any or nests 'any inside a compound type. */
export function xanKindHasAnyListP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xanKindHasAnyP(head(ks)))) {
    return true;
  } else {
    return xanKindHasAnyListP(tail(ks));
  }
}

/** Return true if a semantic kind is 'any or nests 'any inside a container, pair, fn, opt, union, pid, tuple, values, struct, or data kind. */
export function xanKindHasAnyP(k: unknown): unknown {
  if (al_eq(k, sym("any"))) {
    return true;
  } else if ((!pairp(k))) {
    return null;
  } else {
    const tag = head(k);
    if ((al_eq(tag, sym("list")) ||
      al_eq(tag, sym("vec")) ||
      al_eq(tag, sym("pvec")) ||
      al_eq(tag, sym("opt")) ||
      al_eq(tag, sym("pid")))) {
      return xanKindHasAnyP(tail(k));
    } else if ((al_eq(tag, sym("tuple")) || al_eq(tag, sym("values")) || al_eq(tag, sym("union")))) {
      return xanKindHasAnyListP(tail(k));
    } else if ((al_eq(tag, sym("map")) || al_eq(tag, sym("pair")))) {
      return al_or(xanKindHasAnyP(head(tail(k))), () => xanKindHasAnyP(tail(tail(k))));
    } else if (al_eq(tag, sym("fn"))) {
      return al_or(xanKindHasAnyListP(head(tail(k))), () => xanKindHasAnyP(tail(tail(k))));
    } else if (al_eq(tag, sym("fn-eff"))) {
      return al_or(xanKindHasAnyListP(head(tail(tail(k)))), () => xanKindHasAnyP(tail(tail(tail(k)))));
    } else if (al_eq(tag, sym("ref"))) {
      return xanKindHasAnyP(head(tail(k)));
    } else if ((al_eq(tag, sym("struct")) || al_eq(tag, sym("data")))) {
      return xanKindHasAnyListP(tail(tail(k)));
    } else {
      return null;
    }
  }
}

/** Pointwise strict semantic kind compatibility over two equal-length lists of kinds. */
export function xanKindListCompatP(as: unknown, es: unknown): unknown {
  if (((as === null) && (es === null))) {
    return true;
  } else if (((as === null) || (es === null))) {
    return null;
  } else if (al_truthy(xanKindCompatP(head(as), head(es)))) {
    return xanKindListCompatP(tail(as), tail(es));
  } else {
    return null;
  }
}

/** Return true if every member kind in actual-members is compatible with expected. */
export function xanKindAllCompatP(actualMembers: unknown, expected: unknown): unknown {
  if ((actualMembers === null)) {
    return true;
  } else if (al_truthy(xanKindCompatP(head(actualMembers), expected))) {
    return xanKindAllCompatP(tail(actualMembers), expected);
  } else {
    return null;
  }
}

/** Return true if actual is compatible with at least one member kind in expected-members. */
export function xanKindAnyCompatP(actual: unknown, expectedMembers: unknown): unknown {
  if ((expectedMembers === null)) {
    return null;
  } else if (al_truthy(xanKindCompatP(actual, head(expectedMembers)))) {
    return true;
  } else {
    return xanKindAnyCompatP(actual, tail(expectedMembers));
  }
}

/** Check strict semantic kind compatibility (rejecting any/nested-any, supporting null, (? T), (or ...), (pid M), (tuple ...), (values ...), and pure->eff fn). */
export function xanKindCompatP(actual: unknown, expected: unknown): unknown {
  if ((al_truthy(xanKindHasAnyP(expected)) || al_truthy(xanKindHasAnyP(actual)))) {
    return null;
  } else if (al_equal(actual, expected)) {
    return true;
  } else if ((al_eq(actual, sym("int")) && al_eq(expected, sym("exint")))) {
    return true;
  } else if ((al_eq(expected, sym("num")) && (al_truthy(xanIntKP(actual)) || al_eq(actual, sym("float"))))) {
    return true;
  } else if ((al_truthy(xanT12SymsetKP(actual)) && al_eq(expected, sym("sym")))) {
    return true;
  } else if ((al_truthy(xanT12SymsetKP(actual)) && al_truthy(xanT12SymsetKP(expected)))) {
    return xanT12NamesSubsetP(tail(actual), tail(expected));
  } else if (al_truthy(xanUnionKindP(actual))) {
    return xanKindAllCompatP(tail(actual), expected);
  } else if ((al_truthy(xanOptKindP(actual)) && al_truthy(xanUnionKindP(expected)))) {
    return (
      al_truthy(xanKindCompatP(tail(actual), expected))
        ? xanKindCompatP(sym("null"), expected)
        : null
    );
  } else if (al_truthy(xanUnionKindP(expected))) {
    return xanKindAnyCompatP(actual, tail(expected));
  } else if ((pairp(actual) &&
    al_eq(head(actual), sym("pid")) &&
    pairp(expected) &&
    al_eq(head(expected), sym("pid")))) {
    return (
      al_truthy(xanKindCompatP(tail(actual), tail(expected)))
        ? xanKindCompatP(tail(expected), tail(actual))
        : null
    );
  } else if ((al_eq(actual, sym("empty-list")) && al_truthy(xanListKindP(expected)))) {
    return true;
  } else if ((al_eq(actual, sym("null")) &&
    (al_eq(expected, sym("bool")) ||
      al_truthy(xanListKindP(expected)) ||
      al_truthy(xanOptKindP(expected))))) {
    return true;
  } else if ((al_truthy(xanOptKindP(expected)) && al_truthy(xanOptKindP(actual)))) {
    return xanKindCompatP(tail(actual), tail(expected));
  } else if ((al_truthy(xanOptKindP(expected)) && (!al_truthy(xanOptKindP(actual))))) {
    return xanKindCompatP(actual, tail(expected));
  } else if ((al_truthy(xanTupleKindP(actual)) && al_truthy(xanTupleKindP(expected)))) {
    return xanKindListCompatP(tail(actual), tail(expected));
  } else if ((al_truthy(xanValuesKindP(actual)) && al_truthy(xanValuesKindP(expected)))) {
    return xanKindListCompatP(tail(actual), tail(expected));
  } else if ((al_truthy(xanValuesKindP(actual)) && (xanProperListLen(tail(actual)) === 1n))) {
    return xanKindCompatP(head(tail(actual)), expected);
  } else if ((al_truthy(xanValuesKindP(expected)) && (xanProperListLen(tail(expected)) === 1n))) {
    return xanKindCompatP(actual, head(tail(expected)));
  } else if ((pairp(actual) &&
    al_eq(head(actual), sym("fn")) &&
    pairp(expected) &&
    al_eq(head(expected), sym("fn-eff")))) {
    return al_equal(tail(actual), tail(tail(expected)));
  } else if (al_truthy(xanT18ContainerWidenCompatP(actual, expected))) {
    return true;
  } else {
    return null;
  }
}

/** True for an unvalidated (utd . K) kind. */
export function xanUtdP(k: unknown): unknown {
  return (pairp(k) && al_eq(head(k), sym("utd")));
}

/** Strip a top-level unvalidated wrapper, leaving validated kinds unchanged. */
export function xanStripUtd(k: unknown): unknown {
  if (al_truthy(xanUtdP(k))) {
    return tail(k);
  } else {
    return k;
  }
}

/** Kind of a value read from an unchecked position; opaque type parameters and 'any are left unchanged. */
export function xanUtdKind(k: unknown): unknown {
  if (((k === null) || al_eq(k, sym("any")) || al_truthy(xanUtdP(k)))) {
    return k;
  } else if ((pairp(k) && al_eq(head(k), sym("tparam")))) {
    return k;
  } else {
    return cons(sym("utd"), k);
  }
}

/** True for an unvalidated int, which may hold a BigInt, a float, nil or any other value at runtime. */
export function xanUtdIntP(k: unknown): unknown {
  return (al_truthy(xanUtdP(k)) ? xanIntKP(tail(k)) : null);
}

/** True for a canonical bool, literal nil, or unvalidated bool, usable only in truthiness positions. */
export function xanBoolishKindP(k: unknown): unknown {
  return (
    al_eq(k, sym("bool"))
      ? true
      : (al_eq(k, sym("null")) ? true : (al_truthy(xanUtdP(k)) ? al_eq(tail(k), sym("bool")) : null))
  );
}

/** True for bool, (? bool), or any union/nullable containing bool, none of which are canonicalized at runtime boundaries (V-04). */
export function xanBoolOrOptBoolP(k: unknown): unknown {
  if (al_eq(k, sym("bool"))) {
    return true;
  } else if (al_truthy(xanOptKindP(k))) {
    return xanBoolOrOptBoolP(tail(k));
  } else if (al_truthy(xanUnionKindP(k))) {
    return xanKindListHasBoolP(tail(k));
  } else {
    return null;
  }
}

/** Unwrap a 1-arg (values T) kind to T while leaving multi-value (values T1 T2 ...) and non-values kinds intact. */
export function xanUnwrapSingleVal(k: unknown): unknown {
  if ((al_truthy(xanValuesKindP(k)) && (xanProperListLen(tail(k)) === 1n))) {
    return head(tail(k));
  } else {
    return k;
  }
}

/** True for a multi-value (values T1 T2 ...) kind with 2 or more slots. */
export function xanMultiValuesKindP(k: unknown): unknown {
  return (al_truthy(xanValuesKindP(k)) ? al_bool((xanProperListLen(tail(k)) >= 2n)) : null);
}

/** Pointwise runtime-guarded kind compatibility across equal-length lists of slot kinds. */
export function xanKindGuardListCompatP(as: unknown, es: unknown, allowBool: unknown): unknown {
  if (((as === null) && (es === null))) {
    return true;
  } else if (((as === null) || (es === null))) {
    return null;
  } else if (al_truthy(xanKindGuardCompatP(head(as), head(es), allowBool))) {
    return xanKindGuardListCompatP(tail(as), tail(es), allowBool);
  } else {
    return null;
  }
}

/**
 * Kind compatibility at a runtime-checked boundary (call arg, ctor/updater field, result): the guard re-validates
 * the top-level shape, so (utd . K) passes where K is expected; unvalidated bool/(? bool) pass only with allow-bool,
 * and unvalidated tuples or non-bool values into (? T) fail closed to prevent V-01/V-02/V-05 laundering.
 */
export function xanKindGuardCompatP(actual: unknown, expected: unknown, allowBool: unknown): unknown {
  if (al_truthy(xanKindCompatP(actual, expected))) {
    return true;
  } else if ((al_truthy(xanValuesKindP(actual)) && al_truthy(xanValuesKindP(expected)))) {
    return xanKindGuardListCompatP(tail(actual), tail(expected), allowBool);
  } else if ((al_truthy(xanValuesKindP(actual)) && (xanProperListLen(tail(actual)) === 1n))) {
    return xanKindGuardCompatP(head(tail(actual)), expected, allowBool);
  } else if ((al_truthy(xanValuesKindP(expected)) && (xanProperListLen(tail(expected)) === 1n))) {
    return xanKindGuardCompatP(actual, head(tail(expected)), allowBool);
  } else if ((al_truthy(xanUtdP(actual)) && (!al_truthy(xanUtdP(expected))))) {
    const inner = tail(actual);
    if (al_truthy(xanT18RefContainerKindP(expected))) {
      return null;
    } else if (al_truthy(xanTupleKindP(inner))) {
      return null;
    } else if (al_truthy(xanOptKindP(expected))) {
      return (
        al_truthy(allowBool)
          ? (
            al_truthy(xanBoolOrOptBoolP(expected))
              ? (
                al_truthy((al_eq(inner, sym("bool")) ? true : xanBoolOrOptBoolP(inner)))
                  ? xanKindCompatP(inner, expected)
                  : null
              )
              : null
          )
          : null
      );
    } else if (al_truthy(xanUnionKindP(expected))) {
      return (
        al_truthy(allowBool)
          ? (
            al_truthy(xanBoolOrOptBoolP(expected))
              ? (
                al_truthy((al_eq(inner, sym("bool")) ? true : xanBoolOrOptBoolP(inner)))
                  ? xanKindCompatP(inner, expected)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return (
        al_truthy((al_truthy(allowBool) ? allowBool : al_bool((!(al_eq(inner, sym("bool")))))))
          ? xanKindCompatP(inner, expected)
          : null
      );
    }
  } else {
    return null;
  }
}

/** Reject a reserved or already-declared struct/data/type name (case-insensitively), then validate its type parameters. */
// local
function xanCheckTypeDecl(tn: unknown, tps: unknown, tlow: unknown, tmap: unknown, seenLow: unknown, ctx: unknown): unknown {
  if ((al_truthy(xanSymBangP(tn)) ||
    al_truthy(xanHasSlashP(al_str(tn))) ||
    al_truthy(xanReservedOpP(tn)) ||
    al_truthy(xanDeclReservedTypeNameP(tlow)))) {
    return cons(null, ("Cannot redefine reserved type/op '" + al_str(tn) + "'"));
  } else if ((tmap.has(tn) || seenLow.has(tlow))) {
    return cons(null, ("Duplicate type declaration '" + al_str(tn) + "'"));
  } else {
    return xanValidateTparams(tps, ctx);
  }
}

/**
 * First pass: collect type arities (tmap: sym -> arity) and raw type aliases (amap: sym -> (vec tparams target)),
 * rejecting case-insensitive duplicate type names across struct, data, and type declarations.
 */
export function xanCollectTypeArities(forms: unknown, tmap: unknown, amap: unknown, anames: unknown, seenLow: unknown): unknown {
  if ((forms === null)) {
    return cons(true, [tmap, amap, reverse(anames)]);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xanProperListP(f)) && symbolp(head(f)))) {
      const hd = head(f);
      if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")) || al_eq(hd, sym("data")))) {
        if ((xanProperListLen(f) < 2n)) {
          return cons(null, ("Malformed " + al_str(hd) + " declaration"));
        } else {
          const hdr = xanParseTypeHeader(head(tail(f)));
          if ((hdr === null)) {
            return xanErrCat("Malformed header in ", al_str(hd));
          } else {
            const tn = head(hdr);
            const tps = tail(hdr);
            const tlow = stringDowncase(al_str(tn));
            return xanLetOk(
              (_tc(xanCheckTypeDecl(tn, tps, tlow, tmap, seenLow, (al_str(hd) + " " + al_str(tn)))))(),
              xanCollectTypeArities(tail(forms), mapPut(tmap, tn, (al_eq(hd, sym("data")) ? xanTmapEntryData(tps) : xanTmapEntry(tps))), amap, anames, mapPut(seenLow, tlow, true))
            );
          }
        }
      } else if (al_eq(hd, sym("type"))) {
        if ((!(xanProperListLen(f) === 3n))) {
          return cons(null, "Malformed type alias declaration");
        } else {
          const hdr = xanParseTypeHeader(head(tail(f)));
          if ((hdr === null)) {
            return cons(null, "Malformed header in type alias");
          } else {
            const tn = head(hdr);
            const tps = tail(hdr);
            const tlow = stringDowncase(al_str(tn));
            return xanLetOk(
              (_tc(xanCheckTypeDecl(tn, tps, tlow, tmap, seenLow, ("type " + al_str(tn)))))(),
              xanCollectTypeArities(tail(forms), mapPut(tmap, tn, xanTmapEntry(tps)), mapPut(amap, tn, [tps, nth(2n, f)]), cons(tn, anames), mapPut(seenLow, tlow, true))
            );
          }
        }
      } else {
        return xanCollectTypeArities(tail(forms), tmap, amap, anames, seenLow);
      }
    } else {
      return xanCollectTypeArities(tail(forms), tmap, amap, anames, seenLow);
    }
  }
}

/** Tail-recursively count AST nodes in a type expression up to a cap to prevent exponential alias blowup. */
export function xanTypeNodeCountLoop(stk: unknown, cnt: unknown, cap: unknown): unknown {
  if ((cnt > cap)) {
    return cnt;
  } else if ((stk === null)) {
    return cnt;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (pairp(e)) {
      return xanTypeNodeCountLoop(cons(head(e), cons(tail(e), rem)), al_wrap((cnt + 1n)), cap);
    } else {
      return xanTypeNodeCountLoop(rem, al_wrap((cnt + 1n)), cap);
    }
  }
}

/** Return true if a type expression stays within the 2048-node expansion size bound. */
export function xanTypeSizeOkP(ty: unknown): unknown {
  return al_bool((xanTypeNodeCountLoop([ty], 0n, 2048n) <= 2048n));
}

/** Substitute formal type parameters across a list of type expressions. */
export function xanSubstTypeList(xs: unknown, subst: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xanSubstTypeList(tail(xs), subst, cons(xanSubstType(head(xs), subst), acc));
  }
}

/**
 * Substitute effect parameters inside a (fn ... eff) annotation, splicing a capability list and dropping a pure
 * argument (`()` or `!pure`), so instantiating an effect-parameterized alias rewrites !e to its actual effects.
 */
export function xanSubstEffList(xs: unknown, subst: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const e = head(xs);
    const r = (symbolp(e) ? al_map_get_or(subst, e, e) : e);
    if (((r === null) || (symbolp(r) && al_equal(stringDowncase(al_str(r)), "!pure")))) {
      return xanSubstEffList(tail(xs), subst, acc);
    } else if ((pairp(r) && al_truthy(xanProperListP(r)))) {
      return xanSubstEffList(tail(xs), subst, xanRevAppend(r, acc));
    } else {
      return xanSubstEffList(tail(xs), subst, cons(r, acc));
    }
  }
}

/** Substitute effect parameters in a function type's effect annotation (a bare token or a capability list). */
export function xanSubstEff(eff: unknown, subst: unknown): unknown {
  if ((eff === null)) {
    return null;
  } else if (symbolp(eff)) {
    return al_map_get_or(subst, eff, eff);
  } else if ((pairp(eff) && al_truthy(xanProperListP(eff)))) {
    return xanSubstEffList(eff, subst, null);
  } else {
    return eff;
  }
}

/** Capture-avoiding substitution of type parameter bindings into a normalized alias target expression. */
export function xanSubstType(ty: unknown, subst: unknown): unknown {
  if (symbolp(ty)) {
    return al_map_get_or(subst, ty, ty);
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const hs = stringDowncase(al_str(hd));
    const n = xanProperListLen(ty);
    if (al_eq(hd, sym("quote"))) {
      return ty;
    } else if ((al_eq(hd, sym("__xan_nom")) || al_equal(hs, "struct"))) {
      return ty;
    } else if ((al_truthy(xanSymBangP(hd)) &&
      (!(al_equal(hs, "!vec"))) &&
      (!(al_equal(hs, "!map"))) &&
      (!al_truthy(xanPackedVecBaseP(xanUnbangTypeStr(hd)))))) {
      return xanSubstEff(ty, subst);
    } else if ((al_equal(hs, "?") && (n === 2n))) {
      return xanCollapseOptType(xanSubstType(head(tail(ty)), subst));
    } else if ((al_equal(hs, "or") && (n >= 3n))) {
      const sargs = xanSubstTypeList(tail(ty), subst, null);
      const nr = xanNormalizeOrType(sargs);
      if (al_truthy(head(nr))) {
        return tail(nr);
      } else {
        return cons(sym("or"), sargs);
      }
    } else if ((al_equal(hs, "fn") && ((n === 3n) || (n === 4n)) && al_truthy(xanProperListP(head(tail(ty)))))) {
      const ps = xanSubstTypeList(head(tail(ty)), subst, null);
      const rt = xanSubstType(nth(2n, ty), subst);
      if ((n === 4n)) {
        return [sym("fn"), ps, rt, xanSubstEff(nth(3n, ty), subst)];
      } else {
        return [sym("fn"), ps, rt];
      }
    } else {
      return cons(hd, xanSubstTypeList(tail(ty), subst, null));
    }
  } else {
    return ty;
  }
}

/** Normalize a list of type argument expressions against the alias DAG during cycle detection. */
export function xanNormTypeExprList(xs: unknown, tmap: unknown, amap: unknown, tpSet: unknown, visiting: unknown, normMap: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, cons(reverse(acc), normMap));
  } else {
    return xanLetOk(
      (r(xanNormTypeExpr(head(xs), tmap, amap, tpSet, visiting, normMap)))(),
      xanNormTypeExprList(tail(xs), tmap, amap, tpSet, visiting, tail(r), cons(head(r), acc))
    );
  }
}

/** Expand a nullary use of a normalized alias record (vec tparams target), rejecting a missing type argument list. */
// local
function xanAliasNullary(an: unknown, narec: unknown): unknown {
  const atps = al_at(narec, 0n);
  if ((!(atps === null))) {
    return cons(
      null,
      ("Type alias '" + al_str(an) + "' expects " + al_str(xanProperListLen(atps)) + " type argument(s)")
    );
  } else {
    return cons(true, al_at(narec, 1n));
  }
}

/** Instantiate a normalized parameterized alias record with expanded arguments, enforcing arity and the size cap. */
// local
function xanAliasInstantiate(an: unknown, narec: unknown, expArgs: unknown): unknown {
  const atps = al_at(narec, 0n);
  if ((!(xanProperListLen(expArgs) === xanProperListLen(atps)))) {
    return cons(null, ("Type alias '" + al_str(an) + "' arity mismatch"));
  } else {
    const inst = xanSubstType(al_at(narec, 1n), xanBindTparams(atps, expArgs, new Map()));
    if ((!al_truthy(xanTypeSizeOkP(inst)))) {
      return cons(null, ("Type alias expansion size limit exceeded for '" + al_str(an) + "'"));
    } else {
      return cons(true, inst);
    }
  }
}

/** Unwrap a (__xan_nom T) nominal marker to T so (struct T) names the struct itself; other types pass through. */
// local
function xanStripNom(ty: unknown): unknown {
  if ((pairp(ty) && (xanProperListLen(ty) === 2n) && al_eq(head(ty), sym("__xan_nom")))) {
    return head(tail(ty));
  } else {
    return ty;
  }
}

/**
 * Expand all type alias references within a type expression while detecting alias cycles via DFS,
 * wrapping 0-arity nominal struct/data references in (__xan_nom S) so outer type parameters never capture them.
 */
export function xanNormTypeExpr(ty: unknown, tmap: unknown, amap: unknown, tpSet: unknown, visiting: unknown, normMap: unknown): unknown {
  if (symbolp(ty)) {
    if (((!(tpSet === null)) && tpSet.has(ty))) {
      return cons(true, cons(ty, normMap));
    } else if (amap.has(ty)) {
      return xanLetOk(
        (nm1(xanNormOneAlias(ty, tmap, amap, visiting, normMap)))(anorm(xanAliasNullary(ty, (nm1.get(ty) ?? null)))),
        cons(true, cons(anorm, nm1))
      );
    } else if (((!(tmap === null)) && tmap.has(ty) && (xanTmapArity(tmap, ty) === 0n))) {
      return cons(true, cons([sym("__xan_nom"), ty], normMap));
    } else {
      return cons(true, cons(ty, normMap));
    }
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const hs = stringDowncase(al_str(hd));
    const args = tail(ty);
    const n = xanProperListLen(ty);
    if (al_eq(hd, sym("quote"))) {
      return cons(true, cons(ty, normMap));
    } else if ((al_equal(hs, "?") && (n === 2n))) {
      return xanLetOk(
        (ir(xanNormTypeExpr(head(args), tmap, amap, tpSet, visiting, normMap)))(),
        cons(true, cons(xanCollapseOptType(head(ir)), tail(ir)))
      );
    } else if ((al_equal(hs, "or") && (n >= 3n))) {
      return xanLetOk(
        (ar(xanNormTypeExprList(args, tmap, amap, tpSet, visiting, normMap, null)))(nr(xanNormalizeOrType(head(ar)))),
        cons(true, cons(nr, tail(ar)))
      );
    } else if ((al_equal(hs, "fn") && ((n === 3n) || (n === 4n)) && al_truthy(xanProperListP(head(args))))) {
      return xanLetOk(
        (pr(xanNormTypeExprList(head(args), tmap, amap, tpSet, visiting, normMap, null)))(rr(xanNormTypeExpr(head(tail(args)), tmap, amap, tpSet, visiting, tail(pr)))),
        cons(
          true,
          cons(
            ((n === 4n) ? [sym("fn"), head(pr), head(rr), nth(3n, ty)] : [sym("fn"), head(pr), head(rr)]),
            tail(rr)
          )
        )
      );
    } else if ((al_equal(hs, "struct") && (n === 2n) && symbolp(head(args)))) {
      return xanLetOk(
        (sr(xanNormTypeExpr(head(args), tmap, amap, null, visiting, normMap)))(),
        cons(true, cons([sym("struct"), xanStripNom(head(sr))], tail(sr)))
      );
    } else if (amap.has(hd)) {
      return xanLetOk(
        (nm1(xanNormOneAlias(hd, tmap, amap, visiting, normMap)))(
          ar(xanNormTypeExprList(args, tmap, amap, tpSet, visiting, nm1, null)),
          inst(xanAliasInstantiate(hd, (tail(ar).get(hd) ?? null), head(ar)))
        ),
        cons(true, cons(inst, tail(ar)))
      );
    } else {
      return xanLetOk(
        (ar(xanNormTypeExprList(args, tmap, amap, tpSet, visiting, normMap, null)))(),
        cons(true, cons(cons(hd, head(ar)), tail(ar)))
      );
    }
  } else {
    return cons(true, cons(ty, normMap));
  }
}

/** Normalize one type alias via memoized DFS, rejecting direct, mutual, parameterized, and nested cycles. */
export function xanNormOneAlias(an: unknown, tmap: unknown, amap: unknown, visiting: unknown, normMap: unknown): unknown {
  if (visiting.has(an)) {
    return cons(null, ("Cyclic type alias involving '" + al_str(an) + "'"));
  } else if (normMap.has(an)) {
    return cons(true, normMap);
  } else {
    const arec = (amap.get(an) ?? null);
    const tps = al_at(arec, 0n);
    const target = al_at(arec, 1n);
    const tpSet = xanModBindSyms(tps, new Map());
    return xanLetOk(
      (er(xanNormTypeExpr(target, tmap, amap, tpSet, mapPut(visiting, an, true), normMap)))(),
      (() => {
        const ntgt = head(er);
        const nm1 = tail(er);
        if ((!al_truthy(xanTypeSizeOkP(ntgt)))) {
          return cons(null, ("Type alias expansion size limit exceeded for '" + al_str(an) + "'"));
        } else if ((!(al_truthy(xanTypeExprExpandedP(ntgt, tmap, tpSet, tpSet, true))))) {
          return cons(null, ("Invalid expanded target type in type alias '" + al_str(an) + "': " + al_str(ntgt)));
        } else {
          return cons(true, mapPut(nm1, an, [tps, ntgt]));
        }
      })()
    );
  }
}

/** Verify syntactic well-formedness and arity of every declared type alias target before DAG normalization. */
export function xanCheckAliasTargets(anames: unknown, tmap: unknown, amap: unknown): unknown {
  if ((anames === null)) {
    return cons(true, null);
  } else {
    const an = head(anames);
    const arec = (amap.get(an) ?? null);
    const tps = al_at(arec, 0n);
    const target = al_at(arec, 1n);
    const tpSet = xanModBindSyms(tps, new Map());
    if ((!(al_truthy(xanTypeExprP(target, tmap, tpSet, tpSet, true))))) {
      return cons(null, ("Invalid target type in type alias '" + al_str(an) + "': " + al_str(target)));
    } else {
      return xanCheckAliasTargets(tail(anames), tmap, amap);
    }
  }
}

/** Normalize all declared type aliases into an alias-free DAG map, rejecting any cycle. */
export function xanNormAllAliases(anames: unknown, tmap: unknown, amap: unknown, normMap: unknown): unknown {
  if ((anames === null)) {
    return cons(true, normMap);
  } else {
    return xanLetOk(
      (nm1(xanNormOneAlias(head(anames), tmap, amap, new Map(), normMap)))(),
      xanNormAllAliases(tail(anames), tmap, amap, nm1)
    );
  }
}

/** Validate all type alias targets, reject all cycles, and return the normalized alias-expansion map. */
export function xanValidateAndNormAliases(anames: unknown, tmap: unknown, amap: unknown): unknown {
  if ((anames === null)) {
    return cons(true, new Map());
  } else {
    return xanLetOk(
      (_chk(xanCheckAliasTargets(anames, tmap, amap)))(),
      xanNormAllAliases(anames, tmap, amap, new Map())
    );
  }
}

/** Expand normalized type aliases across a list of type expressions. */
export function xanExpandTypeList(xs: unknown, normAmap: unknown, tpSet: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (r(xanExpandType(head(xs), normAmap, tpSet)))(),
      xanExpandTypeList(tail(xs), normAmap, tpSet, cons(r, acc))
    );
  }
}

/** Expand all normalized type aliases in a type expression with capture-avoiding substitution and size cap. */
export function xanExpandType(ty: unknown, normAmap: unknown, tpSet: unknown): unknown {
  if (symbolp(ty)) {
    if (((!(tpSet === null)) && tpSet.has(ty))) {
      return cons(true, ty);
    } else if (normAmap.has(ty)) {
      return xanAliasNullary(ty, (normAmap.get(ty) ?? null));
    } else {
      return cons(true, ty);
    }
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const hs = stringDowncase(al_str(hd));
    const args = tail(ty);
    const n = xanProperListLen(ty);
    if (al_eq(hd, sym("__xan_nom"))) {
      return cons(true, ty);
    } else if (al_eq(hd, sym("quote"))) {
      return cons(true, ty);
    } else if ((al_equal(hs, "?") && (n === 2n))) {
      return xanLetOk((ir(xanExpandType(head(args), normAmap, tpSet)))(), cons(true, xanCollapseOptType(ir)));
    } else if ((al_equal(hs, "or") && (n >= 3n))) {
      return xanLetOk(
        (eargs(xanExpandTypeList(args, normAmap, tpSet, null)))(nr(xanNormalizeOrType(eargs))),
        cons(true, nr)
      );
    } else if ((al_equal(hs, "fn") && ((n === 3n) || (n === 4n)) && al_truthy(xanProperListP(head(args))))) {
      return xanLetOk(
        (pr(xanExpandTypeList(head(args), normAmap, tpSet, null)))(rr(xanExpandType(head(tail(args)), normAmap, tpSet))),
        cons(true, ((n === 4n) ? [sym("fn"), pr, rr, nth(3n, ty)] : [sym("fn"), pr, rr]))
      );
    } else if ((al_equal(hs, "struct") && (n === 2n) && symbolp(head(args)))) {
      return xanLetOk(
        (sr(xanExpandType(head(args), normAmap, null)))(),
        cons(true, [sym("struct"), xanStripNom(sr)])
      );
    } else if (normAmap.has(hd)) {
      return xanLetOk(
        (expArgs(xanExpandTypeList(args, normAmap, tpSet, null)))(),
        xanAliasInstantiate(hd, (normAmap.get(hd) ?? null), expArgs)
      );
    } else {
      return xanLetOk((expArgs(xanExpandTypeList(args, normAmap, tpSet, null)))(), cons(true, cons(hd, expArgs)));
    }
  } else {
    return cons(true, ty);
  }
}

/**
 * Return true if a type expression is a length-indexed vector form such as (i64-vec N), (!u8-vec N) or (vec T N).
 * The index is today's literal or, since Wave-T12, a length VARIABLE bound by the enclosing generic header.
 */
export function xanTylenIndexedP(ty: unknown, tpSet: unknown): unknown {
  return (
    pairp(ty)
      ? (
        al_truthy(xanProperListP(ty))
          ? (
            symbolp(head(ty))
              ? (() => {
                const bs = xanUnbangTypeStr(head(ty));
                const n = xanProperListLen(tail(ty));
                return al_or(
                  (al_equal(bs, "vec") ? ((n === 2n) ? xanT12TylenSlotP(nth(2n, ty), tpSet) : null) : null),
                  () => (
                    al_truthy(xanPackedVecBaseP(bs))
                      ? ((n === 1n) ? xanT12TylenSlotP(head(tail(ty)), tpSet) : null)
                      : null
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Walk every cons cell of a type expression looking for a length index the verifier would not discharge. */
export function xanTylenFreeLoop(stk: unknown, tpSet: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xanTylenFreeLoop(rem, tpSet);
    } else if ((al_eq(head(e), sym("__xan_ref")) && pairp(tail(e)))) {
      return xanTylenFreeLoop(cons(head(tail(e)), rem), tpSet);
    } else if (al_truthy(xanTylenIndexedP(e, tpSet))) {
      return null;
    } else {
      return xanTylenFreeLoop(cons(head(e), cons(tail(e), rem)), tpSet);
    }
  }
}

/**
 * Recognize a length index whose base carries no modelled length builtin, which today is exactly the float-lane
 * packed vectors (`(f64-vec N)`, `(f32-vec N)`, and their `!`-unique spellings). The verifier models no float lanes,
 * so such an index can never become a checked obligation and must fail closed instead of passing vacuously.
 * A SYMBOLIC index on a float lane is a well-formed annotation that simply contributes nothing (Wave-T12 #5),
 * so only a LITERAL index on an unmodelled lane keeps today's hard rejection and its exact message.
 */
export function xanTylenUnmodelledP(ty: unknown, tpSet: unknown): unknown {
  return (
    al_truthy(xanTylenIndexedP(ty, tpSet))
      ? (
        al_truthy(xanT12TylenLiteralIndexP(ty))
          ? al_bool((xanTylenLenOp(xanUnbangTypeStr(head(ty))) === null))
          : null
      )
      : null
  );
}

/**
 * Walk every cons cell of a type expression looking for a length index on unmodelled float lanes, so the rejection
 * names its real cause instead of the generic unchecked-index message.
 */
export function xanTylenUnmodelledLoop(stk: unknown, tpSet: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xanTylenUnmodelledLoop(rem, tpSet);
    } else if ((al_eq(head(e), sym("__xan_ref")) && pairp(tail(e)))) {
      return xanTylenUnmodelledLoop(cons(head(tail(e)), rem), tpSet);
    } else if (al_truthy(xanTylenUnmodelledP(e, tpSet))) {
      return true;
    } else {
      return xanTylenUnmodelledLoop(cons(head(e), cons(tail(e), rem)), tpSet);
    }
  }
}

/** True when a type expression nowhere carries a length index the verifier cannot model. */
export function xanTylenModelledOkP(ty: unknown, tpSet: unknown): unknown {
  return al_bool((xanTylenUnmodelledLoop([ty], tpSet) === null));
}

/**
 * Enforce that a length index appears only where the verifier turns it into a checked obligation: the top level of
 * a parameter type (implicit requires) or of a def return type (implicit ensures), and only on a base whose length
 * the verifier models. Everywhere else it fails closed, so no field, variant, binder, nested annotation or
 * unmodelled float lane can assert a length nothing proves. In an effectful signature the index is inert:
 * effectful bodies raise no VCs and pure code cannot call them, so nothing assumes it.
 */
export function xanTylenPosOkP(ty: unknown, allowTop: unknown, tpSet: unknown): unknown {
  if ((al_truthy(allowTop) &&
    al_truthy(xanTylenIndexedP(ty, tpSet)) &&
    (!(al_truthy(xanTylenUnmodelledP(ty, tpSet)))))) {
    return xanTylenFreeLoop([tail(ty)], tpSet);
  } else {
    return xanTylenFreeLoop([ty], tpSet);
  }
}

/** Admit an expanded type only if every length index is on a modelled base and sits where the caller discharges it. */
// local
function xanCheckTylenExp(exp: unknown, ctx: unknown, allowLen: unknown, tpSet: unknown): unknown {
  if ((!(al_truthy(xanTylenModelledOkP(exp, tpSet))))) {
    return cons(null, ("Unmodelled float-lane length index in " + ctx + ": " + al_str(exp)));
  } else if ((!(al_truthy(xanTylenPosOkP(exp, allowLen, tpSet))))) {
    return cons(null, ("Unchecked vector length index in " + ctx + ": " + al_str(exp)));
  } else {
    return cons(true, exp);
  }
}

/**
 * Validate a raw value-position type expression (forbidding top-level (values ...)), expand aliases, and re-validate,
 * admitting a top-level length index only where the caller discharges it.
 */
export function xanResolveTypeExprIn(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, allowLen: unknown): unknown {
  if ((!(al_truthy(xanTypeExprP(ty, tmap, tpSet, epSet, null))))) {
    const diag = xanT21cDiagnoseBadVecLen(ty, tpSet);
    return cons(null, ((!(diag === null)) ? diag : ("Invalid type in " + ctx + ": " + al_str(ty))));
  } else {
    return xanLetOk(
      (_rf(xanT12CheckRefinePosIn(ty, tmap, normAmap, tpSet, ctx, allowLen)))(exp(xanT12ExpandType(ty, tmap, normAmap, tpSet, allowLen))),
      (
        (!(al_truthy(xanTypeExprExpandedP(exp, tmap, tpSet, epSet, null))))
          ? cons(null, ("Invalid expanded type in " + ctx + ": " + al_str(exp)))
          : xanCheckTylenExp(exp, ctx, allowLen, tpSet)
      )
    );
  }
}

/** Validate a value-position type expression, rejecting every length index because nothing discharges it here. */
export function xanResolveTypeExpr(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown): unknown {
  return xanResolveTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, null);
}

/** Validate a function parameter type, where a top-level length index becomes an implicit requires. */
export function xanResolveParamTypeExpr(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown): unknown {
  return xanResolveTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, true);
}

/**
 * Validate a raw return-position type expression (permitting top-level (values ...)), expand aliases, and re-validate,
 * admitting a top-level length index only where the caller discharges it.
 */
export function xanResolveRetTypeExprIn(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, allowLen: unknown): unknown {
  if ((!(al_truthy(xanTypeExprP(ty, tmap, tpSet, epSet, true))))) {
    const diag = xanT21cDiagnoseBadVecLen(ty, tpSet);
    return cons(null, ((!(diag === null)) ? diag : ("Invalid return type in " + ctx + ": " + al_str(ty))));
  } else {
    return xanLetOk(
      (_rf(xanT12CheckRefinePosIn(ty, tmap, normAmap, tpSet, ctx, allowLen)))(exp(xanT12ExpandType(ty, tmap, normAmap, tpSet, allowLen))),
      (
        (!(al_truthy(xanTypeExprExpandedP(exp, tmap, tpSet, epSet, true))))
          ? cons(null, ("Invalid expanded return type in " + ctx + ": " + al_str(exp)))
          : xanCheckTylenExp(exp, ctx, allowLen, tpSet)
      )
    );
  }
}

/** Validate a return-position type expression, rejecting every length index because nothing discharges it here. */
export function xanResolveRetTypeExpr(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown): unknown {
  return xanResolveRetTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, null);
}

/** Validate a def/defun return type, where a top-level length index becomes an implicit ensures on result. */
export function xanResolveDefRetTypeExpr(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown): unknown {
  return xanResolveRetTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, true);
}

/** Verify that a list of binder/parameter/type-param symbols contains only valid, non-duplicate identifiers. */
export function xanCheckUniqueSyms(syms: unknown, seen: unknown, ctx: unknown): unknown {
  if ((syms === null)) {
    return cons(true, null);
  } else {
    const s = head(syms);
    if (((!symbolp(s)) || (s === null) || al_eq(s, true))) {
      return cons(null, ("Invalid binder in " + ctx + ": " + al_str(s)));
    } else if (seen.has(s)) {
      return cons(null, ("Duplicate binder '" + al_str(s) + "' in " + ctx));
    } else {
      return xanCheckUniqueSyms(tail(syms), mapPut(seen, s, true), ctx);
    }
  }
}

/** Parse and validate (name type) field specifications for a struct or ADT variant, expanding type aliases. */
export function xanParseFieldSpecs(fs: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, ctx: unknown, seen: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(fs);
    if ((!(pairp(f) && (xanProperListLen(f) === 2n) && al_truthy(xanNameSymP(head(f)))))) {
      return xanErrCat("Malformed field spec in ", ctx);
    } else {
      const fnm = head(f);
      const fty = head(tail(f));
      if (seen.has(fnm)) {
        return cons(null, ("Duplicate field '" + al_str(fnm) + "' in " + ctx));
      } else {
        return xanLetOk(
          (ef(xanT12ResolveFieldType(fty, tmap, normAmap, tpSet, ctx)))(),
          xanParseFieldSpecs(tail(fs), tmap, normAmap, tpSet, ctx, mapPut(seen, fnm, true), cons(cons(fnm, ef), acc))
        );
      }
    }
  }
}

/** Parse ADT variant declarations, checking uniqueness, builtin shadowing, and alias-expanded field types. */
export function xanParseDataVariants(dname: unknown, vs: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, vmap: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return cons(true, cons(reverse(acc), vmap));
  } else {
    const v = head(vs);
    if (al_truthy(xanNameSymP(v))) {
      if (al_truthy(xanReservedOpP(v))) {
        return cons(null, ("Data variant cannot shadow builtin '" + al_str(v) + "'"));
      } else if (vmap.has(v)) {
        return cons(null, ("Duplicate data variant '" + al_str(v) + "'"));
      } else {
        const vrec = [dname, v, null];
        return xanParseDataVariants(dname, tail(vs), tmap, normAmap, tpSet, mapPut(vmap, v, vrec), cons(cons(v, null), acc));
      }
    } else if ((pairp(v) &&
      al_truthy(xanProperListP(v)) &&
      symbolp(head(v)) &&
      (!(head(v) === null)) &&
      (!(al_eq(head(v), true))))) {
      const vn = head(v);
      if (al_truthy(xanReservedOpP(vn))) {
        return cons(null, ("Data variant cannot shadow builtin '" + al_str(vn) + "'"));
      } else if (vmap.has(vn)) {
        return cons(null, ("Duplicate data variant '" + al_str(vn) + "'"));
      } else {
        return xanLetOk(
          (fr(xanParseFieldSpecs(tail(v), tmap, normAmap, tpSet, ("variant " + al_str(vn)), new Map(), null)))(),
          (() => {
            const vrec = [dname, vn, fr];
            return xanParseDataVariants(dname, tail(vs), tmap, normAmap, tpSet, mapPut(vmap, vn, vrec), cons(cons(vn, fr), acc));
          })()
        );
      }
    } else {
      return xanErrCat("Malformed variant in data ", al_str(dname));
    }
  }
}

/** Detect cyclic struct definitions (struct A -> struct B -> struct A), respecting bound type parameters and __xan_nom refs. */
export function xanTypeStructRefs(ty: unknown, smap: unknown, tpSet: unknown, acc: unknown): unknown {
  if (symbolp(ty)) {
    if ((((tpSet === null) || (!tpSet.has(ty))) && smap.has(ty))) {
      return cons(ty, acc);
    } else {
      return acc;
    }
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)))) {
    const hd = head(ty);
    if (al_eq(hd, sym("__xan_ref"))) {
      return xanTypeStructRefs(xanT12FtyBase(ty), smap, tpSet, acc);
    } else if ((symbolp(hd) && (al_eq(hd, sym("__xan_nom")) || al_equal(stringDowncase(al_str(hd)), "struct")))) {
      return xanTypeStructRefsList(tail(ty), smap, null, acc);
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "fn") &&
      ((xanProperListLen(ty) === 3n) || (xanProperListLen(ty) === 4n)) &&
      al_truthy(xanProperListP(head(tail(ty)))))) {
      return xanTypeStructRefs(nth(2n, ty), smap, tpSet, xanTypeStructRefsList(head(tail(ty)), smap, tpSet, acc));
    } else {
      const acc1 = ((symbolp(hd) && smap.has(hd)) ? cons(hd, acc) : acc);
      return xanTypeStructRefsList(tail(ty), smap, tpSet, acc1);
    }
  } else {
    return acc;
  }
}

/** Collect struct names referenced across a list of type expressions for cycle detection. */
export function xanTypeStructRefsList(xs: unknown, smap: unknown, tpSet: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xanTypeStructRefsList(tail(xs), smap, tpSet, xanTypeStructRefs(head(xs), smap, tpSet, acc));
  }
}

/** Collect all struct names referenced in a struct's field types. */
export function xanStructFieldsRefs(fields: unknown, smap: unknown, tpSet: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else {
    return xanStructFieldsRefs(tail(fields), smap, tpSet, xanTypeStructRefs(tail(head(fields)), smap, tpSet, acc));
  }
}

/** DFS cycle detector rejecting mutually recursive or self-referential struct definitions. */
export function xanCheckStructCycleDfs(sn: unknown, smap: unknown, visiting: unknown, visited: unknown): unknown {
  if (visiting.has(sn)) {
    return cons(null, ("Cyclic struct definition involving '" + al_str(sn) + "'"));
  } else if (visited.has(sn)) {
    return cons(true, visited);
  } else {
    const srec = (smap.get(sn) ?? null);
    const tpSet = xanModBindSyms(al_at(srec, 0n), new Map());
    const refs = xanStructFieldsRefs(al_at(srec, 1n), smap, tpSet, null);
    return xanCheckStructCycleRefs(refs, smap, mapPut(visiting, sn, true), visited, sn);
  }
}

/** Traverse outgoing struct-type reference edges during struct cycle DFS. */
export function xanCheckStructCycleRefs(refs: unknown, smap: unknown, visiting: unknown, visited: unknown, cur: unknown): unknown {
  if ((refs === null)) {
    return cons(true, mapPut(visited, cur, true));
  } else {
    return xanLetOk(
      (r(xanCheckStructCycleDfs(head(refs), smap, visiting, visited)))(),
      xanCheckStructCycleRefs(tail(refs), smap, visiting, r, cur)
    );
  }
}

/** Verify that no struct definition in the program participates in a value-type cycle. */
export function xanCheckAllStructCycles(snames: unknown, smap: unknown, visited: unknown): unknown {
  if ((snames === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (r(xanCheckStructCycleDfs(head(snames), smap, new Map(), visited)))(),
      xanCheckAllStructCycles(tail(snames), smap, r)
    );
  }
}

/** Parse a single trailing &rest parameter (bare xs, typed (xs (list T)), or refined (xs (list T) pred)) for def/defun. */
export function xanParseRestParam(tail_2: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, seen: unknown, names: unknown, types: unknown, hasT: unknown, reqs: unknown): unknown {
  if (((tail_2 === null) || (!pairp(tail_2)) || (!(tail(tail_2) === null)))) {
    return cons(null, ("Malformed &rest parameter in " + ctx + ": expected exactly one trailing parameter"));
  } else {
    const p = head(tail_2);
    if (symbolp(p)) {
      if (((p === null) || al_eq(p, true) || al_truthy(xanRestKwP(p)))) {
        return xanErrCat("Invalid &rest parameter name in ", ctx);
      } else if (seen.has(p)) {
        return cons(null, ("Duplicate parameter '" + al_str(p) + "' in " + ctx));
      } else {
        return cons(true, [reverse(cons(p, names)), reverse(cons(null, types)), hasT, reverse(reqs), true]);
      }
    } else if ((pairp(p) &&
      ((xanProperListLen(p) === 2n) || (xanProperListLen(p) === 3n)) &&
      al_truthy(xanNameSymP(head(p))) &&
      (!al_truthy(xanRestKwP(head(p)))))) {
      const pn = head(p);
      const pt = head(tail(p));
      if (seen.has(pn)) {
        return cons(null, ("Duplicate parameter '" + al_str(pn) + "' in " + ctx));
      } else {
        return xanLetOk(
          (ept(xanResolveTypeExpr(pt, tmap, normAmap, tpSet, epSet, ctx)))(),
          (
            (!al_truthy(xanRestTypeValidP(ept)))
              ? cons(
                null,
                ("Invalid &rest parameter type for '" + al_str(pn) + "' in " + ctx + ": expected list or (list T), got " + al_str(ept))
              )
              : (() => {
                const nreqs = ((xanProperListLen(p) === 3n) ? cons(nth(2n, p), reqs) : reqs);
                return cons(true, [reverse(cons(pn, names)), reverse(cons(ept, types)), true, reverse(nreqs), true]);
              })()
          )
        );
      }
    } else {
      return xanErrCat("Malformed &rest parameter spec in ", ctx);
    }
  }
}

/**
 * Parse parameters (with optional inline type, inline refinement, and trailing &rest), expanding type aliases.
 * Returns (cons t (vec pnames ptypes has-typed inline-reqs has-rest))
 */
export function xanParseParams(ps: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, seen: unknown, names: unknown, types: unknown, hasT: unknown, reqs: unknown): unknown {
  if ((ps === null)) {
    return cons(true, [reverse(names), reverse(types), hasT, reverse(reqs), null]);
  } else if ((!pairp(ps))) {
    return xanErrCat("Malformed parameter list in ", ctx);
  } else {
    const p = head(ps);
    if (al_truthy(xanRestKwP(p))) {
      return xanParseRestParam(tail(ps), tmap, normAmap, tpSet, epSet, ctx, seen, names, types, hasT, reqs);
    } else if (symbolp(p)) {
      if (((p === null) || al_eq(p, true))) {
        return xanErrCat("Invalid parameter name in ", ctx);
      } else if (seen.has(p)) {
        return cons(null, ("Duplicate parameter '" + al_str(p) + "' in " + ctx));
      } else {
        return xanParseParams(tail(ps), tmap, normAmap, tpSet, epSet, ctx, mapPut(seen, p, true), cons(p, names), cons(null, types), hasT, reqs);
      }
    } else if ((pairp(p) &&
      ((xanProperListLen(p) === 2n) || (xanProperListLen(p) === 3n)) &&
      al_truthy(xanNameSymP(head(p))) &&
      (!al_truthy(xanRestKwP(head(p)))))) {
      const pn = head(p);
      const pt = head(tail(p));
      if (seen.has(pn)) {
        return cons(null, ("Duplicate parameter '" + al_str(pn) + "' in " + ctx));
      } else {
        return xanLetOk(
          (ept(xanResolveParamTypeExpr(pt, tmap, normAmap, tpSet, epSet, ctx)))(),
          (() => {
            const nreqs = ((xanProperListLen(p) === 3n) ? cons(nth(2n, p), reqs) : reqs);
            return xanParseParams(tail(ps), tmap, normAmap, tpSet, epSet, ctx, mapPut(seen, pn, true), cons(pn, names), cons(ept, types), true, nreqs);
          })()
        );
      }
    } else {
      return xanErrCat("Malformed parameter spec in ", ctx);
    }
  }
}

/** Resolve annotations now, retaining them on binders for the symbolic RHS check. */
export function xanNormLetBinds(binds: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(binds))) {
    return xanErrCat("Malformed let bindings in ", ctx);
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xanProperListLen(b) === 2n)) ? xanLetLhsParts(head(b)) : null);
    if ((lp === null)) {
      return xanErrCat("Malformed let binding in ", ctx);
    } else {
      return xanLetOk(
        (nlhs(
          (
            symbolp(head(b))
              ? cons(true, head(lp))
              : xanLetOk(
                (ty(xanResolveTypeExpr(tail(lp), tmap, normAmap, tpSet, epSet, ctx)))(),
                cons(true, [head(lp), ty])
              )
          )
        ))(nrhs(xanNormLetExpr(head(tail(b)), tmap, normAmap, tpSet, epSet, ctx))),
        xanNormLetBinds(tail(binds), tmap, normAmap, tpSet, epSet, ctx, cons([nlhs, nrhs], acc))
      );
    }
  }
}

/** Resolve annotations on typed let/let* /par-let bindings across a list of expressions. */
export function xanNormLetList(xs: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (r(xanNormLetExpr(head(xs), tmap, normAmap, tpSet, epSet, ctx)))(),
      xanNormLetList(tail(xs), tmap, normAmap, tpSet, epSet, ctx, cons(r, acc))
    );
  }
}

/** Resolve annotations on typed let bindings inside cond clauses. */
export function xanNormLetCond(cls: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xanProperListP(cl)))) {
      return xanLetOk(
        (r(xanNormLetList(cl, tmap, normAmap, tpSet, epSet, ctx, null)))(),
        xanNormLetCond(tail(cls), tmap, normAmap, tpSet, epSet, ctx, cons(r, acc))
      );
    } else {
      return xanNormLetCond(tail(cls), tmap, normAmap, tpSet, epSet, ctx, cons(cl, acc));
    }
  }
}

/** Resolve annotations on typed let bindings inside case clause bodies while preserving literal keys. */
export function xanNormLetCase(cls: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xanProperListP(cl)) && pairp(tail(cl)))) {
      return xanLetOk(
        (r(xanNormLetList(tail(cl), tmap, normAmap, tpSet, epSet, ctx, null)))(),
        xanNormLetCase(tail(cls), tmap, normAmap, tpSet, epSet, ctx, cons(cons(head(cl), r), acc))
      );
    } else {
      return xanNormLetCase(tail(cls), tmap, normAmap, tpSet, epSet, ctx, cons(cl, acc));
    }
  }
}

/** Resolve annotations on typed let bindings inside match :when guards and clause bodies while preserving patterns. */
export function xanNormLetMatch(cls: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    const sr = xanSplitMatchClause(cl);
    if ((al_at(sr, 0n) === null)) {
      return xanNormLetMatch(tail(cls), tmap, normAmap, tpSet, epSet, ctx, cons(cl, acc));
    } else {
      return xanLetOk(
        (ng(
          (
            al_truthy(al_at(sr, 2n))
              ? xanNormLetExpr(al_at(sr, 3n), tmap, normAmap, tpSet, epSet, ctx)
              : cons(true, null)
          )
        ))(nb(xanNormLetList(al_at(sr, 4n), tmap, normAmap, tpSet, epSet, ctx, null))),
        (() => {
          const ncl = (
            al_truthy(al_at(sr, 2n))
              ? cons(al_at(sr, 1n), cons(sym(":when"), cons(ng, nb)))
              : cons(al_at(sr, 1n), nb)
          );
          return xanNormLetMatch(tail(cls), tmap, normAmap, tpSet, epSet, ctx, cons(ncl, acc));
        })()
      );
    }
  }
}

/** Recursively resolve typed let/let* /par-let binding annotations in an expression, skipping quotes/patterns. */
export function xanNormLetExpr(expr: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, epSet: unknown, ctx: unknown): unknown {
  if ((!(pairp(expr) && al_truthy(xanProperListP(expr))))) {
    return cons(true, expr);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return xanNormLetList(expr, tmap, normAmap, tpSet, epSet, ctx, null);
    } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return cons(true, expr);
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) && pairp(args))) {
      return xanLetOk(
        (nb(xanNormLetBinds(head(args), tmap, normAmap, tpSet, epSet, ctx, null)))(nbody(xanNormLetList(tail(args), tmap, normAmap, tpSet, epSet, ctx, null))),
        cons(true, cons(hd, cons(nb, nbody)))
      );
    } else if (((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) && pairp(args) && pairp(tail(args)))) {
      return xanLetOk(
        (np(xanNormLetExpr(head(tail(args)), tmap, normAmap, tpSet, epSet, ctx)))(nbody(xanNormLetList(tail(tail(args)), tmap, normAmap, tpSet, epSet, ctx, null))),
        cons(true, cons(hd, cons(head(args), cons(np, nbody))))
      );
    } else if ((al_eq(hd, sym("cond")) && pairp(args))) {
      return xanLetOk(
        (nc(xanNormLetCond(args, tmap, normAmap, tpSet, epSet, ctx, null)))(),
        cons(true, cons(hd, nc))
      );
    } else if ((al_eq(hd, sym("case")) && pairp(args))) {
      return xanLetOk(
        (ns(xanNormLetExpr(head(args), tmap, normAmap, tpSet, epSet, ctx)))(nc(xanNormLetCase(tail(args), tmap, normAmap, tpSet, epSet, ctx, null))),
        cons(true, cons(hd, cons(ns, nc)))
      );
    } else if ((al_eq(hd, sym("match")) && pairp(args))) {
      return xanLetOk(
        (ns(xanNormLetExpr(head(args), tmap, normAmap, tpSet, epSet, ctx)))(nc(xanNormLetMatch(tail(args), tmap, normAmap, tpSet, epSet, ctx, null))),
        cons(true, cons(hd, cons(ns, nc)))
      );
    } else if ((al_eq(hd, sym("lambda")) && pairp(args))) {
      if ((pairp(tail(args)) && al_truthy(xanArrowSymP(head(tail(args)))) && pairp(tail(tail(args))))) {
        return xanLetOk(
          (nbody(xanNormLetList(tail(tail(tail(args))), tmap, normAmap, tpSet, epSet, ctx, null)))(),
          cons(true, cons(hd, cons(head(args), cons(head(tail(args)), cons(nth(2n, args), nbody)))))
        );
      } else {
        return xanLetOk(
          (nbody(xanNormLetList(tail(args), tmap, normAmap, tpSet, epSet, ctx, null)))(),
          cons(true, cons(hd, cons(head(args), nbody)))
        );
      }
    } else {
      return xanLetOk(
        (na(xanNormLetList(args, tmap, normAmap, tpSet, epSet, ctx, null)))(),
        cons(true, cons(hd, na))
      );
    }
  }
}

/** Parse contract clauses (requires / ensures / decreases) before function body */
export function xanParseClauses(rest: unknown, reqs: unknown, ens: unknown, decs: unknown): unknown {
  if ((rest === null)) {
    return [reverse(reqs), reverse(ens), reverse(decs), null];
  } else {
    const f = head(rest);
    if ((pairp(f) && al_truthy(xanProperListP(f)) && symbolp(head(f)))) {
      if (al_eq(head(f), sym("requires"))) {
        return xanParseClauses(tail(rest), xanRevAppend(tail(f), reqs), ens, decs);
      } else if (al_eq(head(f), sym("ensures"))) {
        return xanParseClauses(tail(rest), reqs, xanRevAppend(tail(f), ens), decs);
      } else if (al_eq(head(f), sym("decreases"))) {
        return xanParseClauses(tail(rest), reqs, ens, xanRevAppend(tail(f), decs));
      } else {
        return [reverse(reqs), reverse(ens), reverse(decs), rest];
      }
    } else {
      return [reverse(reqs), reverse(ens), reverse(decs), rest];
    }
  }
}

/**
 * Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` symbol occur
 * anywhere in a form, call heads included (quote and __xa_vec_lit subforms skipped)?
 */
export function xanCcRetMentionsResultLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      if (al_equal(stringDowncase(al_str(e)), "result")) {
        return true;
      } else {
        return xanCcRetMentionsResultLoop(rem);
      }
    } else if (pairp(e)) {
      const hd = head(e);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
        return xanCcRetMentionsResultLoop(rem);
      } else {
        return xanCcRetMentionsResultLoop(cons(head(e), cons(tail(e), rem)));
      }
    } else {
      return xanCcRetMentionsResultLoop(rem);
    }
  }
}

/** Mirror of the compiler's xa-ret-pred-head-p (second return-spec item starts with a refinement predicate). */
export function xanCcRetPredHeadP(p0: unknown): unknown {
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
            );
          })()
          : null
      )
      : null
  );
}

/**
 * Decide exactly like the compiler's return splitter whether `(T0 P0)` is a refinement (type T0 plus runtime
 * ensures P0), so no contract the compiler emits is dropped (e.g. `(list (fail result))`, V-03).
 */
export function xanCcRetSplitP(rawret: unknown, tmap: unknown, tpSet: unknown, epSet: unknown): unknown {
  if ((!(pairp(rawret) && (xanProperListLen(rawret) === 2n) && pairp(head(tail(rawret)))))) {
    return null;
  } else {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    const ment = ((!tpSet.has(sym("result"))) ? xanCcRetMentionsResultLoop([p0]) : null);
    if ((!symbolp(t0))) {
      return true;
    } else {
      const ts = stringDowncase(al_str(t0));
      if ((al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "or") ||
        al_equal(ts, "tuple"))) {
        return null;
      } else if (((!(tmap === null)) && tmap.has(t0))) {
        if ((xanTmapArity(tmap, t0) > 0n)) {
          return ment;
        } else {
          return true;
        }
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid"))) {
        if (((!al_truthy(ment)) &&
          symbolp(head(p0)) &&
          al_equal(stringDowncase(al_str(head(p0))), "or") &&
          al_truthy(xanTypeExprP(p0, tmap, tpSet, epSet, null)))) {
          return null;
        } else {
          return (al_truthy(ment) ? ment : xanCcRetPredHeadP(p0));
        }
      } else if (al_truthy(xanPackedVecBaseP(xanUnbangTypeStr(t0)))) {
        return (al_truthy(ment) ? ment : xanCcRetPredHeadP(p0));
      } else {
        return true;
      }
    }
  }
}

/**
 * Build the implicit length invariant contributed by a length-indexed vector type, or nil when the type carries
 * no length or its element lanes are unmodelled floats (f32-vec/f64-vec stay fail-closed).
 */
export function xanTylenFact(ty: unknown, subj: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty))))) {
    return null;
  } else {
    const hd = head(ty);
    const bs = xanUnbangTypeStr(hd);
    const n = xanProperListLen(tail(ty));
    if ((al_equal(bs, "vec") && (n === 2n) && al_truthy(xanTylenLitP(nth(2n, ty))))) {
      return [sym("="), [sym("vec-len"), subj], nth(2n, ty)];
    } else if ((al_truthy(xanPackedVecBaseP(bs)) && (n === 1n) && al_truthy(xanTylenLitP(head(tail(ty)))))) {
      const op = xanTylenLenOp(bs);
      if ((op === null)) {
        return null;
      } else {
        return [sym("="), [op, subj], head(tail(ty))];
      }
    } else {
      return null;
    }
  }
}

/** Collect, in parameter order, the implicit length invariants a function's length-indexed parameter types assume. */
export function xanTylenParamFacts(names: unknown, types: unknown, acc: unknown): unknown {
  if (((names === null) || (types === null))) {
    return reverse(acc);
  } else {
    const f = xanTylenFact(head(types), head(names));
    return xanTylenParamFacts(tail(names), tail(types), ((f === null) ? acc : cons(f, acc)));
  }
}

/** Build the proof obligation a length-indexed return type adds, so the length is checked rather than assumed. */
export function xanTylenRetEns(ty: unknown): unknown {
  const f = xanTylenFact(ty, sym("result"));
  if ((f === null)) {
    return null;
  } else {
    return [f];
  }
}

/**
 * Parse a plain or polymorphic def/defun/def-/defun-local form ->
 * (cons t (vec nm pnames ptypes ret-ty cap-mode cap-spec reqs ens decs body fn-tparams fn-eparams has-rest))
 */
export function xanParseDefun(f: unknown, tmap: unknown, normAmap: unknown): unknown {
  if ((xanProperListLen(f) < 4n)) {
    return cons(null, "Malformed def/defun form");
  } else {
    const hdr = xanParseDefHeader(head(tail(f)));
    const ps = nth(2n, f);
    if ((hdr === null)) {
      return cons(null, "Invalid function header");
    } else if (al_truthy(xanReservedOpP(head(hdr)))) {
      return cons(null, ("Cannot redefine builtin/special op '" + al_str(head(hdr)) + "'"));
    } else if ((!al_truthy(xanProperListP(ps)))) {
      return xanErrCat("Malformed parameter list in ", al_str(head(hdr)));
    } else {
      const nm = head(hdr);
      const rawPs = tail(hdr);
      return xanLetOk(
        (sp(xanSplitDefParams(rawPs, ("function " + al_str(nm)))))(),
        (() => {
          const tps = head(sp);
          const eps = tail(sp);
          const tpSet = xanModBindSyms(tps, new Map());
          const epSet = xanModBindSyms(eps, new Map());
          return xanLetOk(
            (pv(xanParseParams(ps, tmap, normAmap, tpSet, epSet, al_str(nm), new Map(), null, null, null, null)))(),
            (() => {
              const pnames = al_at(pv, 0n);
              const ptypes = al_at(pv, 1n);
              const ireqs = al_at(pv, 3n);
              const hasRest = al_at(pv, 4n);
              const rest0 = tail(tail(tail(f)));
              const hasRet = (pairp(rest0) ? (al_truthy(xanArrowSymP(head(rest0))) ? pairp(tail(rest0)) : null) : null);
              const retSpec = (al_truthy(hasRet) ? head(tail(rest0)) : null);
              const retIsRef = (al_truthy(hasRet) ? xanCcRetSplitP(retSpec, tmap, tpSet, epSet) : null);
              const rawRetTy = (al_truthy(hasRet) ? (al_truthy(retIsRef) ? head(retSpec) : retSpec) : null);
              const iens = (al_truthy(retIsRef) ? [head(tail(retSpec))] : null);
              return xanLetOk(
                (_amb(
                  (
                    (al_truthy(retIsRef) && al_truthy(xanTypeExprP(retSpec, tmap, tpSet, epSet, true)))
                      ? cons(
                        null,
                        ("Ambiguous return spec in " + al_str(nm) + ": the compiler treats it as a refinement because it mentions `result`" + " (rename the `result`/`Result` type or alias)")
                      )
                      : cons(true, null)
                  )
                ))(
                  retTy(
                    (
                      al_truthy(hasRet)
                        ? xanResolveDefRetTypeExpr(rawRetTy, tmap, normAmap, tpSet, epSet, ("return type of " + al_str(nm)))
                        : cons(true, null)
                    )
                  )
                ),
                (() => {
                  const rest1 = (al_truthy(hasRet) ? tail(tail(rest0)) : rest0);
                  const hasCap = (pairp(rest1) ? (al_truthy(xanCapFormP(head(rest1))) ? pairp(tail(rest1)) : null) : null);
                  const cinfo = (al_truthy(hasCap) ? xanParseFnCapSpec(head(rest1), epSet) : [sym("pure"), null, ""]);
                  if ((!(al_at(cinfo, 1n) === null))) {
                    return cons(null, al_at(cinfo, 1n));
                  } else {
                    return xanLetOk(
                      (vlr(xanT12VlenSigFacts(pnames, ptypes, retTy, tps, al_str(nm))))(
                        rfp(xanT12RefineParamFactsIn(ps, normAmap, tpSet, al_str(nm), null)),
                        rfr(xanT12RefineRetEnsIn(rawRetTy, normAmap, tpSet, al_str(nm)))
                      ),
                      (() => {
                        const rest2 = (al_truthy(hasCap) ? tail(rest1) : rest1);
                        const pureP = al_eq(al_at(cinfo, 0n), sym("pure"));
                        const lreqs = (
                          al_truthy(pureP)
                            ? xanAppendFast(xanT12ImplicitParamFacts(pnames, ptypes), xanAppendFast(head(vlr), rfp))
                            : null
                        );
                        const lens = xanAppendFast(
                          (al_truthy(pureP) ? xanAppendFast(xanT12ImplicitRetEns(retTy), tail(vlr)) : null),
                          rfr
                        );
                        const clv = xanParseClauses(rest2, reverse(xanAppendFast(lreqs, ireqs)), reverse(xanAppendFast(iens, lens)), null);
                        const reqs = al_at(clv, 0n);
                        const ens = al_at(clv, 1n);
                        const decs = al_at(clv, 2n);
                        const body = al_at(clv, 3n);
                        if ((body === null)) {
                          return cons(null, ("Empty function body in " + al_str(nm)));
                        } else {
                          return xanLetOk(
                            (reqs1(xanNormLetList(reqs, tmap, normAmap, tpSet, epSet, al_str(nm), null)))(
                              ens1(xanNormLetList(ens, tmap, normAmap, tpSet, epSet, al_str(nm), null)),
                              decs1(xanNormLetList(decs, tmap, normAmap, tpSet, epSet, al_str(nm), null)),
                              body1(xanNormLetList(body, tmap, normAmap, tpSet, epSet, al_str(nm), null))
                            ),
                            cons(
                              true,
                              [
                                nm,
                                pnames,
                                ptypes,
                                retTy,
                                al_at(cinfo, 0n),
                                al_at(cinfo, 2n),
                                reqs1,
                                ens1,
                                decs1,
                                body1,
                                tps,
                                eps,
                                hasRest
                              ]
                            )
                          );
                        }
                      })()
                    );
                  }
                })()
              );
            })()
          );
        })()
      );
    }
  }
}

/**
 * Collect all declarations: structs, datas, defuns, laws
 * Returns (cons t (vec smap snames dmap vmap defuns dmap-fns laws effects allowed))
 * Generate module-flattened constructor aliases (mod__make-S) when a struct name contains '__'.
 */
export function xanStructMakeSymsLoop(nstr: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((al_wrap((i + 1n)) >= n)) {
    return acc;
  } else if (((al_at(nstr, i) === 95n) && (al_at(nstr, al_wrap((i + 1n))) === 95n))) {
    const cand = stringToSymbol((al_sub(nstr, 0n, i) + "__make-" + al_sub(nstr, al_wrap((i + 2n)), n)));
    return xanStructMakeSymsLoop(nstr, al_wrap((i + 1n)), n, cons(cand, acc));
  } else {
    return xanStructMakeSymsLoop(nstr, al_wrap((i + 1n)), n, acc);
  }
}

/** Return all valid make-S constructor symbol spellings for a struct (plain and module-flattened). */
export function xanStructMakeSyms(sn: unknown): unknown {
  const nstr = stringDowncase(al_str(sn));
  const mk1 = stringToSymbol(("make-" + nstr));
  return cons(mk1, xanStructMakeSymsLoop(nstr, 0n, al_len(nstr), null));
}

/** Collect generated accessor (S-f) and functional updater (S-with-f) symbols for a struct's fields. */
export function xanStructFieldOpSyms(nstr: unknown, fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const fn = stringDowncase(al_str(head(head(fields))));
    return xanStructFieldOpSyms(nstr, tail(fields), cons(stringToSymbol((nstr + "-with-" + fn)), cons(stringToSymbol((nstr + "-" + fn)), acc)));
  }
}

/** Collect all auto-generated predicate, constructor, accessor, and updater symbols for a struct. */
export function xanStructOpSyms(sn: unknown, fields: unknown): unknown {
  const nstr = stringDowncase(al_str(sn));
  const mks = xanStructMakeSyms(sn);
  const pr = stringToSymbol((nstr + "-p"));
  return xanAppendFast(cons(pr, mks), xanStructFieldOpSyms(nstr, fields, null));
}

/** Collect generated field accessor (V-f) symbols for one ADT variant. */
export function xanDataVarFieldOpSyms(vstr: unknown, fspecs: unknown, acc: unknown): unknown {
  if ((fspecs === null)) {
    return reverse(acc);
  } else {
    const fn = stringDowncase(al_str(head(head(fspecs))));
    return xanDataVarFieldOpSyms(vstr, tail(fspecs), cons(stringToSymbol((vstr + "-" + fn)), acc));
  }
}

/** Collect constructor, predicate, and field-accessor symbols for all variants of an ADT. */
export function xanDataVarOpSyms(vars: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return acc;
  } else {
    const v = head(vars);
    const vn = head(v);
    const vstr = stringDowncase(al_str(vn));
    const fops = xanDataVarFieldOpSyms(vstr, tail(v), null);
    return xanDataVarOpSyms(tail(vars), xanAppendFast(acc, cons(vn, cons(stringToSymbol((vstr + "-p")), fops))));
  }
}

/** Collect all auto-generated predicate, constructor, and accessor symbols for a data declaration. */
export function xanDataOpSyms(dname: unknown, vars: unknown): unknown {
  return cons(stringToSymbol((stringDowncase(al_str(dname)) + "-p")), xanDataVarOpSyms(vars, null));
}

/** Reserve generated struct/ADT operator symbols, failing closed on builtin or user-definition collisions. */
export function xanClaimOpSyms(ops: unknown, used: unknown, allowed: unknown, ctx: unknown): unknown {
  if ((ops === null)) {
    return cons(true, cons(used, allowed));
  } else {
    const op = head(ops);
    if (al_truthy(xanReservedOpP(op))) {
      return cons(
        null,
        ("Name collision in " + ctx + ": generated op '" + al_str(op) + "' collides with reserved/builtin op")
      );
    } else if (used.has(op)) {
      return cons(
        null,
        ("Name collision in " + ctx + ": generated op '" + al_str(op) + "' collides with existing definition")
      );
    } else {
      return xanClaimOpSyms(tail(ops), mapPut(used, op, true), mapPut(allowed, op, true), ctx);
    }
  }
}

/** Collect and validate all top-level struct, data, type, defun, and law declarations and check struct acyclicity. */
export function xanCollectDecls(forms: unknown, tmap: unknown, normAmap: unknown, smap: unknown, snames: unknown, dmap: unknown, vmap: unknown, defuns: unknown, fnmap: unknown, laws: unknown, effects: unknown, allowed: unknown, used: unknown): unknown {
  if ((forms === null)) {
    return xanLetOk(
      (cr(xanCheckAllStructCycles(reverse(snames), smap, new Map())))(),
      cons(
        true,
        [smap, reverse(snames), dmap, vmap, reverse(defuns), fnmap, reverse(laws), effects, allowed]
      )
    );
  } else {
    const f = head(forms);
    if (((!pairp(f)) || (!al_truthy(xanProperListP(f))) || (!symbolp(head(f))))) {
      return cons(null, "Unsupported non-list top-level form in verified program");
    } else {
      const hd = head(f);
      if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
        const hdr = xanParseTypeHeader(head(tail(f)));
        const sn = head(hdr);
        const tps = tail(hdr);
        const tchk = xanValidateTparams(tps, ("struct " + al_str(sn)));
        if ((smap.has(sn) || dmap.has(sn))) {
          return cons(null, ("Duplicate type definition '" + al_str(sn) + "'"));
        } else if ((head(tchk) === null)) {
          return tchk;
        } else {
          const tpSet = xanModBindSyms(tps, new Map());
          return xanLetOk(
            (fr(xanParseFieldSpecs(tail(tail(f)), tmap, normAmap, tpSet, ("struct " + al_str(sn)), new Map(), null)))(cl(xanClaimOpSyms(xanStructOpSyms(sn, fr), used, allowed, ("struct " + al_str(sn))))),
            (() => {
              const srec = [tps, fr];
              return xanCollectDecls(tail(forms), tmap, normAmap, mapPut(smap, sn, srec), cons(sn, snames), dmap, vmap, defuns, fnmap, laws, effects, tail(cl), head(cl));
            })()
          );
        }
      } else if (al_eq(hd, sym("data"))) {
        const hdr = xanParseTypeHeader(head(tail(f)));
        const dn = head(hdr);
        const tps = tail(hdr);
        const tchk = xanValidateTparams(tps, ("data " + al_str(dn)));
        if ((smap.has(dn) || dmap.has(dn))) {
          return cons(null, ("Duplicate type definition '" + al_str(dn) + "'"));
        } else if ((head(tchk) === null)) {
          return tchk;
        } else {
          const tpSet = xanModBindSyms(tps, new Map());
          return xanLetOk(
            (vr(xanParseDataVariants(dn, tail(tail(f)), tmap, normAmap, tpSet, vmap, null)))(),
            (() => {
              const vlist = head(vr);
              const vmap1 = tail(vr);
              const drec = [tps, vlist];
              if ((vlist === null)) {
                return cons(null, ("Data type '" + al_str(dn) + "' must have at least one variant"));
              } else {
                return xanLetOk(
                  (cl(xanClaimOpSyms(xanDataOpSyms(dn, vlist), used, allowed, ("data " + al_str(dn)))))(),
                  xanCollectDecls(tail(forms), tmap, normAmap, smap, snames, mapPut(dmap, dn, drec), vmap1, defuns, fnmap, laws, effects, tail(cl), head(cl))
                );
              }
            })()
          );
        }
      } else if (al_eq(hd, sym("type"))) {
        return xanCollectDecls(tail(forms), tmap, normAmap, smap, snames, dmap, vmap, defuns, fnmap, laws, effects, allowed, used);
      } else if (al_truthy(xanDefHeadP(hd))) {
        return xanLetOk(
          (d(xanParseDefun(f, tmap, normAmap)))(),
          (() => {
            const nm = al_at(d, 0n);
            const capMode = al_at(d, 4n);
            if ((fnmap.has(nm) || used.has(nm))) {
              return cons(
                null,
                ("Name collision: function '" + al_str(nm) + "' collides with existing function or struct/data op")
              );
            } else if ((al_eq(capMode, sym("effect")) &&
              ((!(al_at(d, 6n) === null)) || (!(al_at(d, 7n) === null)) || (!(al_at(d, 8n) === null))))) {
              return cons(
                null,
                ("Verification error in " + al_str(nm) + ": effectful function cannot have requires/ensures/decreases contracts")
              );
            } else {
              const eff1 = (al_eq(capMode, sym("effect")) ? mapPut(effects, nm, al_at(d, 5n)) : effects);
              const all1 = (al_eq(capMode, sym("pure")) ? mapPut(allowed, nm, true) : allowed);
              return xanCollectDecls(tail(forms), tmap, normAmap, smap, snames, dmap, vmap, cons(d, defuns), mapPut(fnmap, nm, d), laws, eff1, all1, mapPut(used, nm, true));
            }
          })()
        );
      } else if ((al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem")))) {
        if ((!al_truthy(xanLawFormValidP(f)))) {
          return cons(null, "Malformed law/verify-theorem form");
        } else {
          const lctx = ("law " + al_str(head(tail(f))));
          return xanLetOk(
            (vchk(xanCheckUniqueSyms(nth(2n, f), new Map(), lctx)))(
              nlhs(xanNormLetExpr(nth(3n, f), tmap, normAmap, new Map(), new Map(), lctx)),
              nrhs(xanNormLetExpr(nth(4n, f), tmap, normAmap, new Map(), new Map(), lctx))
            ),
            (() => {
              const nf = [head(f), head(tail(f)), nth(2n, f), nlhs, nrhs];
              return xanCollectDecls(tail(forms), tmap, normAmap, smap, snames, dmap, vmap, defuns, fnmap, cons(nf, laws), effects, allowed, used);
            })()
          );
        }
      } else if ((al_eq(hd, sym("export")) || al_eq(hd, sym("export-c")))) {
        return xanCollectDecls(tail(forms), tmap, normAmap, smap, snames, dmap, vmap, defuns, fnmap, laws, effects, allowed, used);
      } else if (al_eq(hd, sym("extern-c"))) {
        const eff1 = ((pairp(tail(f)) && symbolp(head(tail(f)))) ? mapPut(effects, head(tail(f)), "!ffi") : effects);
        return xanCollectDecls(tail(forms), tmap, normAmap, smap, snames, dmap, vmap, defuns, fnmap, laws, eff1, allowed, used);
      } else {
        return cons(null, ("Unsupported top-level form (" + al_str(hd) + ") in verified program"));
      }
    }
  }
}

/**
 * Static Purity + Lexical Shadowing + Duplicate Binder + Match Exhaustiveness Auditor
 * Validate match pattern structure, arities, and (or ...) branch consistency while detecting duplicate binders.
 */
export function xanPatCollectVars(pat: unknown, vmap: unknown, smap: unknown, seen: unknown, ctx: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return cons(true, seen);
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) || (vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null)))) {
      return cons(true, seen);
    } else if (seen.has(pat)) {
      return cons(null, ("Match error: duplicate pattern variable '" + al_str(pat) + "' in " + ctx));
    } else {
      return cons(true, mapPut(seen, pat, true));
    }
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && symbolp(head(pat)))) {
    const hd = head(pat);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return cons(true, seen);
    } else if (al_truthy(xanT18aPatHeadP(hd))) {
      return xanPatCollectVarsList(tail(pat), vmap, smap, seen, ctx);
    } else if (al_eq(hd, sym("or"))) {
      if ((tail(pat) === null)) {
        return xanErrCat("Match error: empty (or) pattern in ", ctx);
      } else {
        return xanPatCheckOrAlts(tail(pat), vmap, smap, seen, ctx, null);
      }
    } else if (al_eq(hd, sym("cons"))) {
      if ((!(xanProperListLen(tail(pat)) === 2n))) {
        return xanErrCat("Match error: cons pattern expects 2 args in ", ctx);
      } else {
        return xanPatCollectVarsList(tail(pat), vmap, smap, seen, ctx);
      }
    } else if (vmap.has(hd)) {
      const nf = xanProperListLen(al_at((vmap.get(hd) ?? null), 2n));
      if ((!(xanProperListLen(tail(pat)) === nf))) {
        return cons(
          null,
          ("Match error: variant '" + al_str(hd) + "' expects " + al_str(nf) + " fields in " + ctx)
        );
      } else {
        return xanPatCollectVarsList(tail(pat), vmap, smap, seen, ctx);
      }
    } else if (smap.has(hd)) {
      const nf = xanProperListLen(al_at((smap.get(hd) ?? null), 1n));
      if ((!(xanProperListLen(tail(pat)) === nf))) {
        return cons(null, ("Match error: struct '" + al_str(hd) + "' expects " + al_str(nf) + " fields in " + ctx));
      } else {
        return xanPatCollectVarsList(tail(pat), vmap, smap, seen, ctx);
      }
    } else {
      return cons(null, ("Match error: unknown pattern constructor '" + al_str(hd) + "' in " + ctx));
    }
  } else {
    return xanErrCat("Match error: invalid pattern in ", ctx);
  }
}

/** Validate a sequence of nested match sub-patterns while accumulating bound variables. */
export function xanPatCollectVarsList(ps: unknown, vmap: unknown, smap: unknown, seen: unknown, ctx: unknown): unknown {
  if ((ps === null)) {
    return cons(true, seen);
  } else {
    return xanLetOk(
      (r(xanPatCollectVars(head(ps), vmap, smap, seen, ctx)))(),
      xanPatCollectVarsList(tail(ps), vmap, smap, r, ctx)
    );
  }
}

/** Check that every key in a list is present in a comparison map. */
export function xanMapSameKeysLoop<K, V>(ks: readonly K[], m2: ReadonlyMap<K, V>): boolean {
  return xanListAllP(
    ((x) => {
      return al_bool(m2.has(x));
    }),
    ks
  );
}

/** Extract the list of variables bound by a match pattern (excluding wildcards, literals, and nullary ADTs). */
export function xanPatVarList(pat: unknown, vmap: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) || (vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null)))) {
      return acc;
    } else {
      return cons(pat, acc);
    }
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && symbolp(head(pat)))) {
    if ((al_eq(head(pat), sym("quote")) ||
      al_eq(head(pat), sym("__xa_vec_lit")) ||
      al_eq(head(pat), sym("__xan_float")))) {
      return acc;
    } else if (al_eq(head(pat), sym("or"))) {
      if (pairp(tail(pat))) {
        return xanPatVarList(head(tail(pat)), vmap, acc);
      } else {
        return acc;
      }
    } else {
      return xanPatVarListLoop(tail(pat), vmap, acc);
    }
  } else {
    return acc;
  }
}

/** Collect pattern-bound variables across a list of sub-patterns. */
export function xanPatVarListLoop(ps: unknown, vmap: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xanPatVarListLoop(tail(ps), vmap, xanPatVarList(head(ps), vmap, acc));
  }
}

/** Verify that every branch of an (or ...) pattern binds the exact same set of pattern variables. */
export function xanPatCheckOrAlts(alts: unknown, vmap: unknown, smap: unknown, outerSeen: unknown, ctx: unknown, refInfo: unknown): unknown {
  if ((alts === null)) {
    return cons(true, ((refInfo === null) ? outerSeen : tail(refInfo)));
  } else {
    return xanLetOk(
      (r(xanPatCollectVars(head(alts), vmap, smap, outerSeen, ctx)))(),
      (() => {
        const altVars = xanPatVarList(head(alts), vmap, null);
        const altMap = r;
        if ((refInfo === null)) {
          return xanPatCheckOrAlts(tail(alts), vmap, smap, outerSeen, ctx, cons(altVars, altMap));
        } else {
          const refVars = head(refInfo);
          const refMap = tail(refInfo);
          if ((al_truthy(xanMapSameKeysLoop(refVars, altMap)) &&
            al_truthy(xanMapSameKeysLoop(altVars, refMap)))) {
            return xanPatCheckOrAlts(tail(alts), vmap, smap, outerSeen, ctx, refInfo);
          } else {
            return cons(null, ("Match error: (or ...) alternatives bind different variables in " + ctx));
          }
        }
      })()
    );
  }
}

/** Return true if a match pattern always succeeds (wildcard or a variable that is not a nullary ADT constructor). */
export function xanPatIrrefutableP(pat: unknown, vmap: unknown): unknown {
  if (al_eq(pat, sym("_"))) {
    return true;
  } else if (al_eq(pat, sym("__xt18a_end"))) {
    return null;
  } else if (al_truthy(xanNameSymP(pat))) {
    return al_bool((!(vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))));
  } else {
    return null;
  }
}

/** Return the owning ADT name if a pattern matches a declared ADT constructor, else nil. */
export function xanPatAdtType(pat: unknown, vmap: unknown): unknown {
  if ((symbolp(pat) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))) {
    return al_at((vmap.get(pat) ?? null), 0n);
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && symbolp(head(pat)) && vmap.has(head(pat)))) {
    return al_at((vmap.get(head(pat)) ?? null), 0n);
  } else {
    return null;
  }
}

/** Return the constructor name if a pattern unconditionally covers that variant (nullary or all-irrefutable subpats). */
export function xanPatTopCtorCovered(pat: unknown, vmap: unknown): unknown {
  if ((symbolp(pat) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))) {
    return pat;
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && symbolp(head(pat)) && vmap.has(head(pat)))) {
    if (al_truthy(xanAllIrrefPatsP(tail(pat), vmap))) {
      return head(pat);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check that every sub-pattern in a constructor pattern is irrefutable. */
export function xanAllIrrefPatsP(ps: unknown, vmap: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    return (al_truthy(xanPatIrrefutableP(head(ps), vmap)) ? xanAllIrrefPatsP(tail(ps), vmap) : null);
  }
}

/** Distribute nested `(or ...)` patterns inside constructor arguments into a list of flat patterns (bounded by cap). */
export function xanDistPatOr(pat: unknown, cap: unknown): unknown {
  if ((cap <= 0n)) {
    return [pat];
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && al_eq(head(pat), sym("or")))) {
    return xanDistPatOrAlts(tail(pat), cap, null);
  } else if ((pairp(pat) &&
    al_truthy(xanProperListP(pat)) &&
    symbolp(head(pat)) &&
    (!(al_eq(head(pat), sym("quote")))))) {
    const argLists = xanDistPatArgs(tail(pat), cap);
    return xanWrapCtorArgLists(head(pat), argLists, null);
  } else {
    return [pat];
  }
}

/** Flatten alternatives of an `(or ...)` pattern for nested exhaustiveness distribution. */
export function xanDistPatOrAlts(alts: unknown, cap: unknown, acc: unknown): unknown {
  if (((alts === null) || (cap <= 0n))) {
    return reverse(acc);
  } else {
    const xs = xanDistPatOr(head(alts), cap);
    const n = xanProperListLen(xs);
    return xanDistPatOrAlts(tail(alts), al_wrap((cap - n)), xanRevAppend(xs, acc));
  }
}

/** Cartesian-expand constructor argument lists that may contain nested `(or ...)` patterns, bounded by cap. */
export function xanDistPatArgs(args: unknown, cap: unknown): unknown {
  if ((args === null)) {
    return [null];
  } else {
    const heads = xanDistPatOr(head(args), cap);
    const tails = xanDistPatArgs(tail(args), cap);
    return xanCartConsPats(heads, tails, cap, null);
  }
}

/** Prepend each head pattern onto every tail pattern list up to cap total combinations. */
export function xanCartConsPats(heads: unknown, tails: unknown, cap: unknown, acc: unknown): unknown {
  if (((heads === null) || (cap <= 0n))) {
    return reverse(acc);
  } else {
    const row = xanConsEachTail(head(heads), tails, cap, null);
    const n = xanProperListLen(row);
    return xanCartConsPats(tail(heads), tails, al_wrap((cap - n)), xanRevAppend(row, acc));
  }
}

/** Prepend one head pattern onto each tail list up to cap entries. */
export function xanConsEachTail(h: unknown, tails: unknown, cap: unknown, acc: unknown): unknown {
  if (((tails === null) || (cap <= 0n))) {
    return reverse(acc);
  } else {
    return xanConsEachTail(h, tail(tails), al_wrap((cap - 1n)), cons(cons(h, head(tails)), acc));
  }
}

/** Wrap each expanded constructor argument list back with its constructor head symbol. */
export function xanWrapCtorArgLists(hd: unknown, argLists: unknown, acc: unknown): unknown {
  if ((argLists === null)) {
    return reverse(acc);
  } else {
    return xanWrapCtorArgLists(hd, tail(argLists), cons(cons(hd, head(argLists)), acc));
  }
}

/** Push each distributed pattern as a coverage item into acc. */
export function xanPushOrItems(pats: unknown, hasg: unknown, fromOr: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    return xanPushOrItems(tail(pats), hasg, fromOr, cons([head(pats), hasg, fromOr], acc));
  }
}

/** Flatten top-level and nested (or ...) match patterns into individual (pat has-guard from-or) coverage items. */
export function xanExpandOrItems(pat: unknown, hasg: unknown, fromOr: unknown, acc: unknown): unknown {
  if ((pairp(pat) && al_truthy(xanProperListP(pat)) && al_eq(head(pat), sym("or")))) {
    return xanExpandOrAlts(tail(pat), hasg, acc);
  } else {
    const dpats = xanDistPatOr(pat, 64n);
    return xanPushOrItems(dpats, hasg, (al_truthy(fromOr) ? fromOr : al_bool((!(tail(dpats) === null)))), acc);
  }
}

/** Flatten each alternative of an (or ...) pattern into the coverage item list. */
export function xanExpandOrAlts(alts: unknown, hasg: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    return xanExpandOrAlts(tail(alts), hasg, xanExpandOrItems(head(alts), hasg, true, acc));
  }
}

/** Expand all clauses of a match expression into a flat list of coverage items for exhaustiveness checking. */
export function xanExpandMatchClauses(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_at(sr, 0n) === null)) {
      return cons(null, "Match error: malformed match clause");
    } else {
      return xanExpandMatchClauses(tail(cls), xanExpandOrItems(al_at(sr, 1n), xanT18aRealGuardP(al_at(sr, 2n), al_at(sr, 3n)), null, acc));
    }
  }
}

/** Return true if every variant of an ADT is present in the covered-variant map. */
export function xanAllVariantsCovP(vlist: unknown, covMap: unknown): unknown {
  if ((vlist === null)) {
    return true;
  } else if (covMap.has(head(head(vlist)))) {
    return xanAllVariantsCovP(tail(vlist), covMap);
  } else {
    return null;
  }
}

/** Return true if any pattern item in a match expression references an ADT constructor. */
export function xanItemsHasAdtP(items: unknown, vmap: unknown): unknown {
  if ((items === null)) {
    return null;
  } else if ((!(xanPatAdtType(al_at(head(items), 0n), vmap) === null))) {
    return true;
  } else {
    return xanItemsHasAdtP(tail(items), vmap);
  }
}

/** Classify a literal match pattern as 'bool_true (t/'t), 'bool_false (nil/'nil), or nil. */
export function xanPatBoolLit(pat: unknown): unknown {
  if (al_eq(pat, true)) {
    return sym("bool_true");
  } else if ((pat === null)) {
    return sym("bool_false");
  } else if ((pairp(pat) && (xanProperListLen(pat) === 2n) && al_eq(head(pat), sym("quote")))) {
    if (al_eq(head(tail(pat)), true)) {
      return sym("bool_true");
    } else if ((head(tail(pat)) === null)) {
      return sym("bool_false");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Recursive nested-ADT exhaustiveness checker over unguarded pattern matrix
 * Filter expanded match coverage items down to unguarded patterns for nested-ADT exhaustiveness analysis.
 */
export function xanUnguardedPats(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    if (al_truthy(al_at(it, 1n))) {
      return xanUnguardedPats(tail(items), acc);
    } else {
      return xanUnguardedPats(tail(items), cons(al_at(it, 0n), acc));
    }
  }
}

/** Recursively verify whether a column of unguarded patterns exhausts an ADT (up to nesting depth 12). */
export function xanPatListExhaustiveP(pats: unknown, dmap: unknown, vmap: unknown, depth: unknown): unknown {
  if (((depth > 12n) || (pats === null))) {
    return null;
  } else if (al_truthy(xanAnyIrrefInPatsP(pats, vmap, al_bool((depth === 0n))))) {
    return true;
  } else {
    const dname = xanFirstAdtInPats(pats, vmap);
    if (((dname === null) || (!dmap.has(dname)))) {
      return null;
    } else {
      return xanAllVariantsNestedCovP(al_at((dmap.get(dname) ?? null), 1n), pats, dmap, vmap, depth);
    }
  }
}

/** Return true if any pattern in a column is irrefutable (or top-level t wildcard). */
export function xanAnyIrrefInPatsP(pats: unknown, vmap: unknown, allowTWild: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else {
    const p = head(pats);
    if ((al_truthy(xanPatIrrefutableP(p, vmap)) || (al_truthy(allowTWild) && al_eq(p, true)))) {
      return true;
    } else {
      return xanAnyIrrefInPatsP(tail(pats), vmap, allowTWild);
    }
  }
}

/** Find the first ADT type referenced in a pattern column to split nested exhaustiveness by constructor. */
export function xanFirstAdtInPats(pats: unknown, vmap: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else {
    const a = xanPatAdtType(head(pats), vmap);
    if ((!(a === null))) {
      return a;
    } else {
      return xanFirstAdtInPats(tail(pats), vmap);
    }
  }
}

/** Specialize a pattern column to the sub-pattern rows matching one ADT variant constructor. */
export function xanCollectCtorSubpats(vn: unknown, nf: unknown, pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return reverse(acc);
  } else {
    const p = head(pats);
    if (((nf === 0n) && al_eq(p, vn))) {
      return xanCollectCtorSubpats(vn, nf, tail(pats), cons(null, acc));
    } else if ((pairp(p) && al_eq(head(p), vn) && (xanProperListLen(tail(p)) === nf))) {
      return xanCollectCtorSubpats(vn, nf, tail(pats), cons(tail(p), acc));
    } else {
      return xanCollectCtorSubpats(vn, nf, tail(pats), acc);
    }
  }
}

/** Specialize a multi-column pattern matrix on column-0 ADT constructor `vn` (arity `nf`). */
export function xanSpecRowsCtor(vn: unknown, nf: unknown, rows: unknown, vmap: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    const p0 = head(row);
    const rest = tail(row);
    if (((nf === 0n) && al_eq(p0, vn))) {
      return xanSpecRowsCtor(vn, nf, tail(rows), vmap, cons(rest, acc));
    } else if ((pairp(p0) && al_eq(head(p0), vn) && (xanProperListLen(tail(p0)) === nf))) {
      return xanSpecRowsCtor(vn, nf, tail(rows), vmap, cons(xanAppendFast(tail(p0), rest), acc));
    } else if (al_truthy(xanPatIrrefutableP(p0, vmap))) {
      return xanSpecRowsCtor(vn, nf, tail(rows), vmap, cons(xanAppendFast(xanRepeatKind(nf, sym("_"), null), rest), acc));
    } else {
      return xanSpecRowsCtor(vn, nf, tail(rows), vmap, acc);
    }
  }
}

/** Keep only matrix rows whose column-0 pattern is irrefutable, dropping column 0. */
export function xanFilterIrrefCol0(rows: unknown, vmap: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    if (al_truthy(xanPatIrrefutableP(head(row), vmap))) {
      return xanFilterIrrefCol0(tail(rows), vmap, cons(tail(row), acc));
    } else {
      return xanFilterIrrefCol0(tail(rows), vmap, acc);
    }
  }
}

/** Verify that every variant of an ADT has an exhaustive specialized sub-pattern matrix. */
export function xanAllVariantsRowsCovP(vlist: unknown, rows: unknown, dmap: unknown, vmap: unknown, depth: unknown): unknown {
  if ((vlist === null)) {
    return true;
  } else {
    const v = head(vlist);
    const vn = head(v);
    const nf = xanProperListLen(tail(v));
    const srows = xanSpecRowsCtor(vn, nf, rows, vmap, null);
    if (al_truthy(xanSubpatRowsExhaustiveP(srows, dmap, vmap, al_wrap((depth + 1n))))) {
      return xanAllVariantsRowsCovP(tail(vlist), rows, dmap, vmap, depth);
    } else {
      return null;
    }
  }
}

/** Check whether specialized sub-pattern rows for one ADT constructor are exhaustive (supports multi-column nested ADTs). */
export function xanSubpatRowsExhaustiveP(rows: unknown, dmap: unknown, vmap: unknown, depth: unknown): unknown {
  if (((depth > 12n) || (rows === null))) {
    return null;
  } else if ((head(rows) === null)) {
    return true;
  } else if ((tail(head(rows)) === null)) {
    return xanPatListExhaustiveP(xanMapCar(rows, null), dmap, vmap, al_wrap((depth + 1n)));
  } else if (al_truthy(xanAnyAllIrrefRowP(rows, vmap))) {
    return true;
  } else {
    const col0 = xanMapCar(rows, null);
    const dname = xanFirstAdtInPats(col0, vmap);
    if (((!(dname === null)) && dmap.has(dname))) {
      return xanAllVariantsRowsCovP(al_at((dmap.get(dname) ?? null), 1n), rows, dmap, vmap, depth);
    } else {
      return xanSubpatRowsExhaustiveP(xanFilterIrrefCol0(rows, vmap, null), dmap, vmap, al_wrap((depth + 1n)));
    }
  }
}

/** Extract the first element from each sub-pattern row for single-field nested ADT recursion. */
export function xanMapCar(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xanMapCar(tail(xs), cons(head(head(xs)), acc));
  }
}

/** Check whether at least one multi-field constructor row has exclusively irrefutable field patterns. */
export function xanAnyAllIrrefRowP(rows: unknown, vmap: unknown): unknown {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xanAllIrrefPatsP(head(rows), vmap))) {
    return true;
  } else {
    return xanAnyAllIrrefRowP(tail(rows), vmap);
  }
}

/** Verify that every variant of an ADT has exhaustive specialized sub-pattern rows. */
export function xanAllVariantsNestedCovP(vlist: unknown, pats: unknown, dmap: unknown, vmap: unknown, depth: unknown): unknown {
  if ((vlist === null)) {
    return true;
  } else {
    const v = head(vlist);
    const vn = head(v);
    const nf = xanProperListLen(tail(v));
    const rows = xanCollectCtorSubpats(vn, nf, pats, null);
    if (al_truthy(xanSubpatRowsExhaustiveP(rows, dmap, vmap, depth))) {
      return xanAllVariantsNestedCovP(tail(vlist), pats, dmap, vmap, depth);
    } else {
      return null;
    }
  }
}

/** Entrypoint for static match exhaustiveness auditing over ADT, Bool, and guarded match arms. */
export function xanCheckMatchExhaust(items: unknown, hasAdt: unknown, covWild: unknown, ungBt: unknown, ungBf: unknown, sawGuard: unknown, prevCov: unknown, adtTy: unknown, mixedAdt: unknown, ungAdts: unknown, onlyBool: unknown, dmap: unknown, vmap: unknown, ctx: unknown): unknown {
  return xanCheckMatchExhaustLoop(items, items, hasAdt, covWild, ungBt, ungBf, sawGuard, prevCov, adtTy, mixedAdt, ungAdts, onlyBool, dmap, vmap, ctx);
}

/** Walk expanded match items enforcing guard fallbacks, forbidding t in (or ...), and checking ADT/Bool coverage. */
export function xanCheckMatchExhaustLoop(allItems: unknown, items: unknown, hasAdt: unknown, covWild: unknown, ungBt: unknown, ungBf: unknown, sawGuard: unknown, prevCov: unknown, adtTy: unknown, mixedAdt: unknown, ungAdts: unknown, onlyBool: unknown, dmap: unknown, vmap: unknown, ctx: unknown): unknown {
  if ((items === null)) {
    const adtCov = (
      (!(adtTy === null))
        ? (
          (!al_truthy(mixedAdt))
            ? (
              dmap.has(adtTy)
                ? al_or(
                  xanAllVariantsCovP(al_at((dmap.get(adtTy) ?? null), 1n), ungAdts),
                  () => xanPatListExhaustiveP(xanUnguardedPats(allItems, null), dmap, vmap, 0n)
                )
                : null
            )
            : null
        )
        : null
    );
    const boolCov = (al_truthy(onlyBool) ? (al_truthy(ungBt) ? ungBf : null) : null);
    if ((al_truthy(sawGuard) && (!al_truthy(covWild)) && (!al_truthy(adtCov)) && (!al_truthy(boolCov)))) {
      return cons(
        null,
        ("Match error in " + ctx + ": non-exhaustive match (guarded arm requires unguarded fallback)")
      );
    } else if ((al_truthy(hasAdt) && (!al_truthy(covWild)) && (!al_truthy(adtCov)))) {
      return cons(null, ("Match error in " + ctx + ": non-exhaustive ADT match"));
    } else if ((al_truthy(onlyBool) &&
      (al_truthy(ungBt) || al_truthy(ungBf)) &&
      (!al_truthy(covWild)) &&
      (!al_truthy(boolCov)))) {
      return cons(null, ("Match error in " + ctx + ": non-exhaustive Bool match"));
    } else {
      return cons(true, null);
    }
  } else {
    const it = head(items);
    const pat = al_at(it, 0n);
    const hasg = al_at(it, 1n);
    const fromOr = al_at(it, 2n);
    const isOrTe = (al_truthy(fromOr) ? al_eq(pat, true) : null);
    if ((al_truthy(hasAdt) && al_truthy(isOrTe))) {
      return cons(null, ("Match error in " + ctx + ": t inside (or ...) is not an ADT wildcard"));
    } else {
      const isLast = al_bool((tail(items) === null));
      const irref = (al_truthy(isOrTe) ? null : xanPatIrrefutableP(pat, vmap));
      const atp = xanPatAdtType(pat, vmap);
      const nadt = ((adtTy === null) ? atp : adtTy);
      const nmixed = (
        al_truthy(mixedAdt)
          ? mixedAdt
          : (
            al_bool((!(adtTy === null))) &&
            (al_bool((!(atp === null))) && al_bool((!(al_eq(adtTy, atp)))))
          )
      );
      const adtDone = (
        (!(nadt === null))
          ? (
            (!al_truthy(nmixed))
              ? (dmap.has(nadt) ? xanAllVariantsCovP(al_at((dmap.get(nadt) ?? null), 1n), ungAdts) : null)
              : null
          )
          : null
      );
      const nowPrev = (
        al_truthy(prevCov)
          ? prevCov
          : (
            al_truthy(covWild)
              ? covWild
              : (
                al_truthy(adtDone)
                  ? adtDone
                  : (al_truthy(onlyBool) ? (al_truthy(ungBt) ? ungBf : null) : null)
              )
          )
      );
      if (al_truthy(hasg)) {
        if ((al_truthy(isLast) && (!al_truthy(nowPrev)))) {
          return cons(
            null,
            ("Match error in " + ctx + ": non-exhaustive match (guarded arm requires unguarded fallback)")
          );
        } else {
          const nb = (
            al_truthy(onlyBool)
              ? (al_truthy(irref) ? irref : al_bool((!(xanPatBoolLit(pat) === null))))
              : null
          );
          return xanCheckMatchExhaustLoop(allItems, tail(items), hasAdt, covWild, ungBt, ungBf, true, nowPrev, nadt, nmixed, ungAdts, nb, dmap, vmap, ctx);
        }
      } else {
        const isWc = (
          al_truthy(irref)
            ? irref
            : (al_truthy(hasAdt) ? (al_bool((!al_truthy(fromOr))) && al_eq(pat, true)) : null)
        );
        const bl = xanPatBoolLit(pat);
        const nbt = (al_truthy(ungBt) ? ungBt : al_eq(bl, sym("bool_true")));
        const nbf = (al_truthy(ungBf) ? ungBf : al_eq(bl, sym("bool_false")));
        const cv = xanPatTopCtorCovered(pat, vmap);
        const nuadts = ((cv === null) ? ungAdts : mapPut(ungAdts, cv, true));
        const nb = (al_truthy(onlyBool) ? (al_truthy(isWc) ? isWc : al_bool((!(bl === null)))) : null);
        return xanCheckMatchExhaustLoop(allItems, tail(items), hasAdt, (al_truthy(covWild) ? covWild : isWc), nbt, nbf, sawGuard, nowPrev, nadt, nmixed, nuadts, nb, dmap, vmap, ctx);
      }
    }
  }
}

/**
 * Pure expression auditor: purity, value leaks, binder uniqueness, typed bind/lambda validation, builtin shadow, match exhaustiveness
 * Validate typed binder/lambda parameter specs against tmap/norm-amap/tp-set/ep-set, rejecting unique '!' types (even via aliases).
 */
export function xanAuditTypedSpecs(pspecs: unknown, tctx: unknown, role: unknown, ctx: unknown): unknown {
  if ((pspecs === null)) {
    return cons(true, null);
  } else {
    const sp = head(pspecs);
    if ((!(al_truthy(al_at(sp, 1n))))) {
      return xanAuditTypedSpecs(tail(pspecs), tctx, role, ctx);
    } else {
      return xanLetOk(
        (exp(xanResolveTypeExpr(al_at(sp, 2n), al_at(tctx, 0n), al_at(tctx, 1n), al_at(tctx, 2n), al_at(tctx, 3n), (role + " '" + al_str(al_at(sp, 0n)) + "' in " + ctx))))(),
        (
          al_truthy(xanTypeIsUniqueP(exp))
            ? cons(
              null,
              ("Unique '!' type is forbidden in " + role + " '" + al_str(al_at(sp, 0n)) + "' in " + ctx + ": " + al_str(exp))
            )
            : xanAuditTypedSpecs(tail(pspecs), tctx, role, ctx)
        )
      );
    }
  }
}

/** Validate a typed &rest lambda parameter spec against tctx, enforcing list / (list T) shape and non-unique elements. */
export function xanAuditRestSpec(hasRest: unknown, rsp: unknown, tctx: unknown, ctx: unknown): unknown {
  if (((!al_truthy(hasRest)) || (rsp === null) || (!(al_truthy(al_at(rsp, 1n)))))) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (exp(xanResolveTypeExpr(al_at(rsp, 2n), al_at(tctx, 0n), al_at(tctx, 1n), al_at(tctx, 2n), al_at(tctx, 3n), ("&rest lambda parameter '" + al_str(al_at(rsp, 0n)) + "' in " + ctx))))(),
      (al_truthy(xanTypeIsUniqueP(exp)) ? cons(
        null,
        ("Unique '!' type is forbidden in &rest lambda parameter '" + al_str(al_at(rsp, 0n)) + "' in " + ctx + ": " + al_str(exp))
      ) : ((!al_truthy(xanRestTypeValidP(exp))) ? cons(
        null,
        ("Invalid &rest lambda parameter type for '" + al_str(al_at(rsp, 0n)) + "' in " + ctx + ": expected list or (list T), got " + al_str(exp))
      ) : cons(true, null)))
    );
  }
}

/** Split a lambda and audit its parameter, &rest, and return annotations (no unique '!' return), yielding the split vec. */
// local
function xanAuditLambdaSig(expr: unknown, tctx: unknown, ctx: unknown): unknown {
  return xanLetOk(
    (lv(xanSplitLambda(expr, ctx)))(
      _pt(xanAuditTypedSpecs(al_at(lv, 1n), tctx, "lambda parameter", ctx)),
      _rst(xanAuditRestSpec(al_at(lv, 6n), al_at(lv, 7n), tctx, ctx)),
      _rt(
        (
          al_truthy(al_at(lv, 3n))
            ? xanLetOk(
              (rexp(xanResolveRetTypeExpr(al_at(lv, 4n), al_at(tctx, 0n), al_at(tctx, 1n), al_at(tctx, 2n), al_at(tctx, 3n), ("lambda return type in " + ctx))))(),
              (
                al_truthy(xanTypeIsUniqueP(rexp))
                  ? cons(null, ("Unique '!' type is forbidden in lambda return type in " + ctx + ": " + al_str(rexp)))
                  : cons(true, rexp)
              )
            )
            : cons(true, null)
        )
      )
    ),
    cons(true, lv)
  );
}

/** Validate embedded typed bind/mv-let, let annotations, and lambda annotations inside let/let* /par-let bindings of effectful bodies. */
export function xanAuditEffLetBinds(binds: unknown, bnd: unknown, seqP: unknown, tctx: unknown, ctx: unknown): unknown {
  if ((!pairp(binds))) {
    return cons(true, bnd);
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xanProperListLen(b) === 2n)) ? xanLetLhsParts(head(b)) : null);
    if ((!(lp === null))) {
      const nm = head(lp);
      return xanLetOk(
        (_t(
          (
            (tail(lp) === null)
              ? cons(true, null)
              : xanResolveTypeExpr(tail(lp), al_at(tctx, 0n), al_at(tctx, 1n), al_at(tctx, 2n), al_at(tctx, 3n), ("let binder '" + al_str(nm) + "' in " + ctx))
          )
        ))(_r(xanAuditEffExpr(head(tail(b)), bnd, tctx, ctx))),
        (() => {
          const nbnd = mapPut(bnd, nm, true);
          if (al_truthy(seqP)) {
            return xanAuditEffLetBinds(tail(binds), nbnd, true, tctx, ctx);
          } else {
            return xanLetOk(
              (rr(xanAuditEffLetBinds(tail(binds), bnd, null, tctx, ctx)))(),
              cons(true, mapPut(rr, nm, true))
            );
          }
        })()
      );
    } else {
      return xanAuditEffLetBinds(tail(binds), bnd, seqP, tctx, ctx);
    }
  }
}

/** Validate embedded typed bind/mv-let and lambda annotations across match clauses of effectful bodies. */
export function xanAuditEffMatch(cls: unknown, bnd: unknown, tctx: unknown, ctx: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_at(sr, 0n) === null)) {
      return xanAuditEffMatch(tail(cls), bnd, tctx, ctx);
    } else {
      const abnd = xanThreadPatBind(al_at(sr, 1n), bnd);
      return xanLetOk(
        (_gr((al_truthy(al_at(sr, 2n)) ? xanAuditEffExpr(al_at(sr, 3n), abnd, tctx, ctx) : cons(true, null))))(_br(xanAuditEffExprList(al_at(sr, 4n), abnd, tctx, ctx))),
        xanAuditEffMatch(tail(cls), bnd, tctx, ctx)
      );
    }
  }
}

/** Validate embedded typed bind/mv-let and lambda annotations across case branch bodies of effectful functions. */
export function xanAuditEffCase(cls: unknown, bnd: unknown, tctx: unknown, ctx: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xanProperListP(cl)) && pairp(tail(cl)))) {
      return xanLetOk(
        (_r(xanAuditEffExprList(tail(cl), bnd, tctx, ctx)))(),
        xanAuditEffCase(tail(cls), bnd, tctx, ctx)
      );
    } else {
      return xanAuditEffCase(tail(cls), bnd, tctx, ctx);
    }
  }
}

/** Validate embedded typed bind/mv-let and lambda annotations across cond clauses of effectful functions. */
export function xanAuditEffCond(cls: unknown, bnd: unknown, tctx: unknown, ctx: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xanProperListP(cl)))) {
      return xanLetOk(
        (_r(xanAuditEffExprList(cl, bnd, tctx, ctx)))(),
        xanAuditEffCond(tail(cls), bnd, tctx, ctx)
      );
    } else {
      return xanAuditEffCond(tail(cls), bnd, tctx, ctx);
    }
  }
}

/** Validate type annotations inside bind/mv-let and lambda forms within effectful function bodies without restricting effects. */
export function xanAuditEffExprList(xs: unknown, bnd: unknown, tctx: unknown, ctx: unknown): unknown {
  if ((xs === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (_r(xanAuditEffExpr(head(xs), bnd, tctx, ctx)))(),
      xanAuditEffExprList(tail(xs), bnd, tctx, ctx)
    );
  }
}

/** Walk an effectful expression solely to validate embedded typed bind/mv-let and lambda annotations. */
export function xanAuditEffExpr(expr: unknown, bnd: unknown, tctx: unknown, ctx: unknown): unknown {
  if (((!pairp(expr)) || (!al_truthy(xanProperListP(expr))))) {
    return cons(true, null);
  } else {
    const hd = head(expr);
    if ((!symbolp(hd))) {
      return xanAuditEffExprList(expr, bnd, tctx, ctx);
    } else if ((al_eq(hd, sym("quote")) ||
      al_eq(hd, sym("__xa_vec_lit")) ||
      al_eq(hd, sym("__xan_float")) ||
      bnd.has(hd))) {
      if (bnd.has(hd)) {
        return xanAuditEffExprList(tail(expr), bnd, tctx, ctx);
      } else {
        return cons(true, null);
      }
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
      (xanProperListLen(expr) >= 3n))) {
      return xanLetOk(
        (nbnd(xanAuditEffLetBinds(head(tail(expr)), bnd, al_eq(hd, sym("let*")), tctx, ctx)))(),
        xanAuditEffExprList(tail(tail(expr)), nbnd, tctx, ctx)
      );
    } else if (al_eq(hd, sym("cond"))) {
      return xanAuditEffCond(tail(expr), bnd, tctx, ctx);
    } else if ((al_eq(hd, sym("case")) && (xanProperListLen(expr) >= 2n))) {
      return xanLetOk(
        (_dk(xanCaseValidateClauses(tail(tail(expr)), null, null)))(_sr(xanAuditEffExpr(head(tail(expr)), bnd, tctx, ctx))),
        xanAuditEffCase(tail(tail(expr)), bnd, tctx, ctx)
      );
    } else if ((al_eq(hd, sym("match")) && (xanProperListLen(expr) >= 2n))) {
      return xanLetOk(
        (_sr(xanAuditEffExpr(head(tail(expr)), bnd, tctx, ctx)))(),
        xanAuditEffMatch(tail(tail(expr)), bnd, tctx, ctx)
      );
    } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let")))) {
      if ((xanProperListLen(expr) < 4n)) {
        return cons(null, ("Malformed " + al_str(hd) + " in " + ctx));
      } else {
        return xanLetOk(
          (bv(xanParseBindSpecs(head(tail(expr)), (al_str(hd) + " in " + ctx))))(
            _bt(xanAuditTypedSpecs(al_at(bv, 1n), tctx, (al_str(hd) + " binder"), ctx)),
            _pr(xanAuditEffExpr(nth(2n, expr), bnd, tctx, ctx))
          ),
          xanAuditEffExprList(tail(tail(tail(expr))), xanModBindSyms(al_at(bv, 0n), bnd), tctx, ctx)
        );
      }
    } else if (al_eq(hd, sym("lambda"))) {
      return xanLetOk(
        (lv(xanAuditLambdaSig(expr, tctx, ctx)))(),
        xanAuditEffExprList(al_at(lv, 5n), xanModBindSyms(al_at(lv, 0n), bnd), tctx, ctx)
      );
    } else {
      return xanAuditEffExprList(tail(expr), bnd, tctx, ctx);
    }
  }
}

/** Audit let/par-let/let* bindings for purity, well-formedness, and duplicate parallel binders. */
export function xanAuditLetBinds(binds: unknown, bnd: unknown, seqP: unknown, seen: unknown, ctx: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, tctx: unknown): unknown {
  if ((binds === null)) {
    return cons(true, bnd);
  } else if ((!pairp(binds))) {
    return xanErrCat("Malformed let bindings in ", ctx);
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xanProperListLen(b) === 2n)) ? xanLetLhsParts(head(b)) : null);
    if ((lp === null)) {
      return xanErrCat("Malformed let binding in ", ctx);
    } else {
      const nm = head(lp);
      if (((!al_truthy(seqP)) && seen.has(nm))) {
        return cons(null, ("Duplicate binder '" + al_str(nm) + "' in parallel let/par-let in " + ctx));
      } else {
        return xanLetOk(
          (vr(xanAuditExpr(head(tail(b)), (al_truthy(seqP) ? bnd : bnd), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
          (() => {
            const nbnd = mapPut(bnd, nm, true);
            if (al_truthy(seqP)) {
              return xanAuditLetBinds(tail(binds), nbnd, true, seen, ctx, allowed, effects, dmap, smap, vmap, tctx);
            } else {
              return xanLetOk(
                (rr(xanAuditLetBinds(tail(binds), bnd, null, mapPut(seen, nm, true), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                cons(true, mapPut(rr, nm, true))
              );
            }
          })()
        );
      }
    }
  }
}

/** Run the static purity, hygiene, and exhaustiveness audit over every expression in a list. */
export function xanAuditExprList(xs: unknown, bnd: unknown, ctx: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, tctx: unknown): unknown {
  if ((xs === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (r(xanAuditExpr(head(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
      xanAuditExprList(tail(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
    );
  }
}

/** Audit cond clauses, rejecting unbound 'else (Alien cond uses t) and auditing tests/bodies. */
export function xanAuditCondClauses(cls: unknown, bnd: unknown, ctx: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, tctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl)) && (xanProperListLen(cl) >= 2n)))) {
      return xanErrCat("Malformed cond clause in ", ctx);
    } else if ((al_eq(head(cl), sym("else")) && (!bnd.has(sym("else"))))) {
      return cons(null, ("Invalid cond clause in " + ctx + ": cond uses t, not unbound else"));
    } else {
      return xanLetOk(
        (r(xanAuditExprList(cl, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
        xanAuditCondClauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
      );
    }
  }
}

/** Audit case branch bodies for purity and hygiene. */
export function xanAuditCaseClauses(cls: unknown, bnd: unknown, ctx: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, tctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl)) && (xanProperListLen(cl) >= 2n)))) {
      return xanErrCat("Malformed case clause in ", ctx);
    } else {
      return xanLetOk(
        (r(xanAuditExprList(tail(cl), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
        xanAuditCaseClauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
      );
    }
  }
}

/** Audit match clause patterns, :when guards, and bodies with pattern variables in scope. */
export function xanAuditMatchClauses(cls: unknown, bnd: unknown, ctx: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, tctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_at(sr, 0n) === null)) {
      return xanErrCat("Match error: malformed match clause in ", ctx);
    } else {
      return xanLetOk(
        (pr(xanPatCollectVars(al_at(sr, 1n), vmap, smap, new Map(), ctx)))(),
        (() => {
          const pvars = xanPatVarList(al_at(sr, 1n), vmap, null);
          const abnd = xanModBindSyms(pvars, bnd);
          return xanLetOk(
            (gr(
              (
                al_truthy(al_at(sr, 2n))
                  ? xanAuditExpr(al_at(sr, 3n), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                  : cons(true, null)
              )
            ))(br(xanAuditExprList(al_at(sr, 4n), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
            xanAuditMatchClauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
          );
        })()
      );
    }
  }
}

/** Static purity and hygiene auditor rejecting impure ops, effectful/special value leaks, local-var calls, and non-exhaustive matches. */
export function xanAuditExpr(expr: unknown, bnd: unknown, ctx: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, tctx: unknown): unknown {
  if (vecp(expr)) {
    return cons(true, null);
  } else if ((!pairp(expr))) {
    if ((al_truthy(xanNameSymP(expr)) && (!bnd.has(expr)))) {
      if ((al_truthy(xanImpureOpP(expr)) || effects.has(expr))) {
        return cons(
          null,
          ("Purity violation in " + ctx + ": effectful op/function cannot be used as value: " + al_str(expr))
        );
      } else if (al_truthy(xanSpecialHeadP(expr))) {
        return cons(
          null,
          ("Purity violation in " + ctx + ": special form cannot be used as bare value: " + al_str(expr))
        );
      } else if ((vmap.has(expr) || allowed.has(expr))) {
        return cons(true, null);
      } else {
        return cons(true, null);
      }
    } else {
      return cons(true, null);
    }
  } else if ((!al_truthy(xanProperListP(expr)))) {
    return xanErrCat("Improper call form in ", ctx);
  } else {
    const hd = head(expr);
    if ((!symbolp(hd))) {
      return cons(null, ("Purity violation in " + ctx + ": non-symbol call head"));
    } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return cons(true, null);
    } else if (al_truthy(xanT18aExprHeadP(hd))) {
      return xanAuditExprList(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
    } else if (al_truthy(xanImpureOpP(hd))) {
      return cons(null, ("Purity violation in " + ctx + ": forbidden impure form (" + al_str(hd) + " ...)"));
    } else if (bnd.has(hd)) {
      return cons(
        null,
        ("Hygiene violation in " + ctx + ": cannot call local variable '" + al_str(hd) + "' in call-head position")
      );
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*")))) {
      if ((xanProperListLen(expr) < 3n)) {
        return cons(null, ("Malformed " + al_str(hd) + " in " + ctx));
      } else {
        return xanLetOk(
          (br(xanAuditLetBinds(head(tail(expr)), bnd, al_eq(hd, sym("let*")), new Map(), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
          xanAuditExprList(tail(tail(expr)), br, ctx, allowed, effects, dmap, smap, vmap, tctx)
        );
      }
    } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let")))) {
      if ((xanProperListLen(expr) < 4n)) {
        return cons(null, ("Malformed " + al_str(hd) + " in " + ctx));
      } else {
        return xanLetOk(
          (bv(xanParseBindSpecs(head(tail(expr)), (al_str(hd) + " in " + ctx))))(_bt(xanAuditTypedSpecs(al_at(bv, 1n), tctx, (al_str(hd) + " binder"), ctx))),
          (() => {
            const prod = nth(2n, expr);
            return xanLetOk(
              (pr(
                (
                  (pairp(prod) && al_eq(head(prod), sym("values")) && al_truthy(xanProperListP(prod)))
                    ? (
                      (tail(prod) === null)
                        ? cons(null, ("Malformed (values) in " + ctx + ": requires at least 1 argument"))
                        : xanAuditExprList(tail(prod), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                    )
                    : xanAuditExpr(prod, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                )
              ))(),
              (() => {
                const nbnd = xanModBindSyms(al_at(bv, 0n), bnd);
                return xanAuditExprList(tail(tail(tail(expr))), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
              })()
            );
          })()
        );
      }
    } else if (al_eq(hd, sym("lambda"))) {
      return xanLetOk(
        (lv(xanAuditLambdaSig(expr, tctx, ctx)))(),
        (
          al_truthy(al_at(lv, 6n))
            ? cons(
              null,
              ("Verification error in " + ctx + ": variadic &rest lambda is not modeled in pure verification (fails closed)")
            )
            : (() => {
              const nbnd = xanModBindSyms(al_at(lv, 0n), bnd);
              return xanAuditExprList(al_at(lv, 5n), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
            })()
        )
      );
    } else if (al_eq(hd, sym("values"))) {
      if ((xanProperListLen(tail(expr)) < 1n)) {
        return cons(null, ("Malformed (values) in " + ctx + ": requires at least 1 argument"));
      } else {
        return xanAuditExprList(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
      }
    } else if (al_eq(hd, sym("cond"))) {
      return xanAuditCondClauses(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
    } else if (al_eq(hd, sym("case"))) {
      if ((xanProperListLen(expr) < 2n)) {
        return xanErrCat("Malformed case in ", ctx);
      } else {
        return xanLetOk(
          (dk(xanCaseValidateClauses(tail(tail(expr)), null, null)))(sr(xanAuditExpr(head(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
          xanAuditCaseClauses(tail(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        );
      }
    } else if (al_eq(hd, sym("match"))) {
      if ((xanProperListLen(expr) < 2n)) {
        return xanErrCat("Malformed match in ", ctx);
      } else {
        return xanLetOk(
          (sr(xanAuditExpr(head(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(items(xanExpandMatchClauses(tail(tail(expr)), null))),
          (() => {
            const hasAdt = xanItemsHasAdtP(items, vmap);
            return xanLetOk(
              (exr(
                (
                  al_truthy(xanT18aTypedClsP(tail(tail(expr))))
                    ? cons(true, null)
                    : xanCheckMatchExhaust(items, hasAdt, null, null, null, null, null, null, null, new Map(), true, dmap, vmap, ctx)
                )
              ))(),
              xanAuditMatchClauses(tail(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
            );
          })()
        );
      }
    } else if (effects.has(hd)) {
      return cons(
        null,
        ("Purity violation in " + ctx + ": pure code cannot call effectful function " + al_str(hd))
      );
    } else if ((al_eq(hd, sym("ffi-callback")) && (!bnd.has(hd)))) {
      return cons(
        null,
        ("Purity violation in " + ctx + ": ffi-callback is an opaque !ffi effect (static C callback address) and is not modeled in pure verification; annotate the function !ffi")
      );
    } else if ((al_eq(hd, sym("__xan_nt_bool_id")) ||
      al_truthy(xanPureSpecialP(hd)) ||
      al_truthy(xanPureBuiltinP(hd)) ||
      allowed.has(hd))) {
      return xanAuditExprList(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
    } else {
      return cons(
        null,
        ("Purity/verification error in " + ctx + ": disallowed or unknown op (" + al_str(hd) + " ...)")
      );
    }
  }
}

/**
 * Call Graph & Recursion / Mutual-Cycle Analysis
 * Collect user-defined function calls within an expression for call-graph and recursion analysis.
 */
export function xanCollectCallsExpr(expr: unknown, fnmap: unknown, bnd: unknown, acc: unknown): unknown {
  if ((!pairp(expr))) {
    return acc;
  } else if ((!al_truthy(xanProperListP(expr)))) {
    return acc;
  } else {
    const hd = head(expr);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return acc;
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*")))) {
      const bs = head(tail(expr));
      const a1 = xanCollectCallsBinds(bs, fnmap, bnd, al_eq(hd, sym("let*")), acc);
      const nb = xanBindLetNames(bs, bnd);
      return xanCollectCallsList(tail(tail(expr)), fnmap, nb, a1);
    } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let")))) {
      const a1 = xanCollectCallsExpr(nth(2n, expr), fnmap, bnd, acc);
      const nb = xanModBindSyms(xanExtractBinderNames(head(tail(expr)), null), bnd);
      return xanCollectCallsList(tail(tail(tail(expr))), fnmap, nb, a1);
    } else if (al_eq(hd, sym("lambda"))) {
      const nb = xanModBindSyms(xanExtractBinderNames(head(tail(expr)), null), bnd);
      const lrest = tail(tail(expr));
      const lbody = (
        (pairp(lrest) && al_truthy(xanArrowSymP(head(lrest))) && pairp(tail(lrest)))
          ? tail(tail(lrest))
          : lrest
      );
      return xanCollectCallsList(lbody, fnmap, nb, acc);
    } else if (al_eq(hd, sym("cond"))) {
      return xanCollectCallsCond(tail(expr), fnmap, bnd, acc);
    } else if (al_eq(hd, sym("case"))) {
      return xanCollectCallsCase(tail(tail(expr)), fnmap, bnd, xanCollectCallsExpr(head(tail(expr)), fnmap, bnd, acc));
    } else if (al_eq(hd, sym("match"))) {
      return xanCollectCallsMatch(tail(tail(expr)), fnmap, bnd, xanCollectCallsExpr(head(tail(expr)), fnmap, bnd, acc));
    } else {
      const a1 = ((symbolp(hd) && (!bnd.has(hd)) && fnmap.has(hd)) ? cons(hd, acc) : acc);
      return xanCollectCallsList(tail(expr), fnmap, bnd, a1);
    }
  }
}

/** Add all variable names from a let binding list into the lexical shadow map during call collection. */
export function xanBindLetNames(bs: unknown, bnd: unknown): unknown {
  if ((bs === null)) {
    return bnd;
  } else {
    return xanBindLetNames(tail(bs), mapPut(bnd, head(xanLetLhsParts(head(head(bs)))), true));
  }
}

/** Collect user function calls inside let/let* /par-let binding RHS expressions. */
export function xanCollectCallsBinds(bs: unknown, fnmap: unknown, bnd: unknown, seqP: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    const b = head(bs);
    const a1 = xanCollectCallsExpr(head(tail(b)), fnmap, bnd, acc);
    const nb = (al_truthy(seqP) ? mapPut(bnd, head(xanLetLhsParts(head(b))), true) : bnd);
    return xanCollectCallsBinds(tail(bs), fnmap, nb, seqP, a1);
  }
}

/** Collect user function calls across a list of expressions. */
export function xanCollectCallsList(xs: unknown, fnmap: unknown, bnd: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xanCollectCallsList(tail(xs), fnmap, bnd, xanCollectCallsExpr(head(xs), fnmap, bnd, acc));
  }
}

/** Collect user function calls across all cond clause tests and bodies. */
export function xanCollectCallsCond(cls: unknown, fnmap: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    return xanCollectCallsCond(tail(cls), fnmap, bnd, xanCollectCallsList(head(cls), fnmap, bnd, acc));
  }
}

/** Collect user function calls across all case branch bodies. */
export function xanCollectCallsCase(cls: unknown, fnmap: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    return xanCollectCallsCase(tail(cls), fnmap, bnd, xanCollectCallsList(tail(head(cls)), fnmap, bnd, acc));
  }
}

/** Collect user function calls across match :when guards and bodies. */
export function xanCollectCallsMatch(cls: unknown, fnmap: unknown, bnd: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const sr = xanSplitMatchClause(head(cls));
    const __th_1 = (al_truthy(al_at(sr, 2n)) ? xanCollectCallsExpr(al_at(sr, 3n), fnmap, bnd, acc) : acc);
    const __th_2 = xanCollectCallsList(al_at(sr, 4n), fnmap, bnd, __th_1);
    return xanCollectCallsMatch(tail(cls), fnmap, bnd, __th_2);
  }
}

/** Deduplicate a list of callee symbols while preserving order. */
export function xanDedupSyms(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (seen.has(head(xs))) {
    return xanDedupSyms(tail(xs), seen, acc);
  } else {
    return xanDedupSyms(tail(xs), mapPut(seen, head(xs), true), cons(head(xs), acc));
  }
}

/**
 * The purity audit already rejected calls from pure functions into effectful
 * functions. Verification also skips effectful bodies, so their edges cannot
 * affect pure recursion or contract checks.
 */
export function xanBuildCg(defuns: unknown, fnmap: unknown, cg: unknown): unknown {
  if ((defuns === null)) {
    return cg;
  } else {
    const d = head(defuns);
    if (al_eq(al_at(d, 4n), sym("effect"))) {
      return xanBuildCg(tail(defuns), fnmap, cg);
    } else {
      const nm = al_at(d, 0n);
      const bnd = xanModBindSyms(al_at(d, 1n), new Map());
      const reqs = al_at(d, 6n);
      const ens = al_at(d, 7n);
      const decs = al_at(d, 8n);
      const c0 = xanCollectCallsList(al_at(d, 9n), fnmap, bnd, null);
      const c1 = ((reqs === null) ? c0 : xanCollectCallsList(reqs, fnmap, bnd, c0));
      const c2 = ((ens === null) ? c1 : xanCollectCallsList(ens, fnmap, mapPut(bnd, sym("result"), true), c1));
      const c3 = ((decs === null) ? c2 : xanCollectCallsList(decs, fnmap, bnd, c2));
      const cs = ((tail(c3) === null) ? c3 : xanDedupSyms(c3, new Map(), null));
      return xanBuildCg(tail(defuns), fnmap, ((cs === null) ? cg : mapPut(cg, nm, cs)));
    }
  }
}

/**
 * Gabow's path-based SCC pass uses an explicit DFS stack with pending
 * edge lists and function-name finish markers. The active path holds vertices
 * awaiting a component and candidates holds possible component roots.
 */
export function xanCgTrimRoots(candidates: unknown, preorder: unknown): unknown {
  if ((cdar(candidates) > preorder)) {
    return xanCgTrimRoots(tail(candidates), preorder);
  } else {
    return candidates;
  }
}

/** Pop an entire multi-node SCC off Gabow's active stack and classify every member as 'mutual. */
export function xanCgClose(active: unknown, root: unknown, seen: unknown): unknown {
  const fn = caar(active);
  const rest = tail(active);
  const newSeen = mapPut(seen, fn, sym("mutual"));
  if (al_eq(fn, root)) {
    return cons(rest, newSeen);
  } else {
    return xanCgClose(rest, root, newSeen);
  }
}

/** Skip Gabow DFS when a function's outgoing edges all point to leaf functions with no outgoing edges. */
export function xanCgNonterminalEdgeP(edges: unknown, cg: unknown): unknown {
  return (
    (!(edges === null))
      ? (cg.has(head(edges)) ? true : xanCgNonterminalEdgeP(tail(edges), cg))
      : null
  );
}

/**
 * A positive preorder is live only within this scan. Finished vertices
 * remain memoized as 'acyclic, 'self, or 'mutual for subsequent roots.
 */
export function xanCgScan(stack: unknown, cg: unknown, seen: unknown, active: unknown, candidates: unknown, preorder: unknown): unknown {
  if ((stack === null)) {
    return seen;
  } else if ((head(stack) === null)) {
    return xanCgScan(tail(stack), cg, seen, active, candidates, preorder);
  } else if (symbolp(head(stack))) {
    const fn = head(stack);
    if ((!(al_eq(fn, caar(candidates))))) {
      return xanCgScan(tail(stack), cg, seen, active, candidates, preorder);
    } else if (al_eq(fn, caar(active))) {
      return xanCgScan(tail(stack), cg, mapPut(seen, fn, (al_truthy(member(fn, (cg.get(fn) ?? null))) ? sym("self") : sym("acyclic"))), tail(active), tail(candidates), preorder);
    } else {
      const closed = xanCgClose(active, fn, seen);
      return xanCgScan(tail(stack), cg, tail(closed), head(closed), tail(candidates), preorder);
    }
  } else {
    const edges = head(stack);
    const fn = head(edges);
    const rest = cons(tail(edges), tail(stack));
    const index = (seen.get(fn) ?? null);
    if (numberp(index)) {
      return xanCgScan(rest, cg, seen, active, xanCgTrimRoots(candidates, index), preorder);
    } else if ((index === null)) {
      const outgoing = (cg.get(fn) ?? null);
      if ((outgoing === null)) {
        return xanCgScan(rest, cg, seen, active, candidates, preorder);
      } else {
        const entry = cons(fn, preorder);
        return xanCgScan(cons(outgoing, cons(fn, rest)), cg, mapPut(seen, fn, preorder), cons(entry, active), cons(entry, candidates), al_wrap((preorder + 1n)));
      }
    } else {
      return xanCgScan(rest, cg, seen, active, candidates, preorder);
    }
  }
}

/** Launch Gabow's path-based SCC scan from one unvisited call-graph root function. */
export function xanCgScanRoot(fn: unknown, outgoing: unknown, cg: unknown, seen: unknown): unknown {
  if ((!(al_truthy(xanCgNonterminalEdgeP(outgoing, cg))))) {
    return seen;
  } else {
    const entry = cons(fn, 1n);
    return xanCgScan([outgoing, fn], cg, mapPut(seen, fn, 1n), [entry], [entry], 2n);
  }
}

/**
 * Valid typed signatures always have a return annotation. Untyped functions
 * are classified on demand when verification reaches them in source order.
 */
export function xanCgScanTyped(defuns: unknown, cg: unknown, seen: unknown): unknown {
  if ((defuns === null)) {
    return seen;
  } else {
    const d = head(defuns);
    const fn = al_at(d, 0n);
    const next = (
      (al_eq(al_at(d, 4n), sym("effect")) || (al_at(d, 3n) === null) || seen.has(fn))
        ? seen
        : xanCgScanRoot(fn, (cg.get(fn) ?? null), cg, seen)
    );
    return xanCgScanTyped(tail(defuns), cg, next);
  }
}

