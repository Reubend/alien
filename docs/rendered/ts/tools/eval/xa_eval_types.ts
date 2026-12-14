// [Alien pure view (ts) | 196 fns, 0 structs | 1 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Parses a (type Alias ...) or (type (Alias tp1 ...) ...) header into #(name arity tparams), rejecting reserved or invalid names. */
export function xaeParseTypeAliasHdr(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    const raw = al_str(hdr);
    const _sp = xaeT15ChkNoLeadSpace(raw);
    const low = stringDowncase(raw);
    if (((al_len(raw) === 0n) ||
      al_truthy(xaeSymBangP(hdr)) ||
      al_truthy(xaeUserTypeNameClashP(hdr)) ||
      al_truthy(xaeT15KwSymP(low)))) {
      return xaeRaise(("Type error: invalid type alias name " + raw));
    } else {
      return [low, 0n, null];
    }
  } else if (pairp(hdr)) {
    if ((xaeProperListLenLoop(hdr, 0n) < 0n)) {
      return xaeRaise("Type error: malformed type alias header");
    } else if (((!symbolp(head(hdr))) || (head(hdr) === null))) {
      return xaeRaise("Type error: invalid type alias header");
    } else {
      const raw = al_str(head(hdr));
      const _sp = xaeT15ChkNoLeadSpace(raw);
      const low = stringDowncase(raw);
      if (((al_len(raw) === 0n) ||
        al_truthy(xaeSymBangP(head(hdr))) ||
        al_truthy(xaeUserTypeNameClashP(head(hdr))) ||
        al_truthy(xaeT15KwSymP(low)))) {
        return xaeRaise(("Type error: invalid type alias name " + raw));
      } else if ((!pairp(tail(hdr)))) {
        return xaeRaise(("Type error: generic " + low + " expects at least 1 type parameter"));
      } else {
        const tps = xaeParseTparamsLoop(tail(hdr), low, new Map(), null);
        return [low, xaeProperListLenLoop(tps, 0n), tps];
      }
    }
  } else {
    return xaeRaise("Type error: invalid type alias header");
  }
}

/** Scans for the rightmost '/' in a qualified name to separate module prefix from local type name. */
export function xaeSplitModPrefixLoop(s: string, i: bigint, last: bigint): XaeStrPair {
  if ((i >= al_len(s))) {
    if ((last < 0n)) {
      return cons("", s);
    } else {
      return cons(al_sub(s, 0n, al_wrap((last + 1n))), al_sub(s, al_wrap((last + 1n)), al_len(s)));
    }
  } else {
    return xaeSplitModPrefixLoop(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Splits a possibly module-qualified type name into (prefix-with-slash . base-name). */
export function xaeSplitModPrefix(s: string): XaeStrPair {
  return xaeSplitModPrefixLoop(s, 0n, -1n);
}

/** Queries the registered generic type-parameter arity for a declared struct, data type, or type alias. */
export function xaeLookupTdeclArity(nm: string, smap: XaeSymMap): unknown {
  const hit = (smap.get(stringToSymbol(("__typ_decl:" + nm))) ?? null);
  if ((!(hit === null))) {
    return hit;
  } else {
    return null;
  }
}

/** Queries the ordered formal parameter list (value type vars and `!e` effect vars) of a declared generic type. */
export function xaeLookupTdeclParams(nm: string, smap: XaeSymMap): unknown {
  return (smap.get(stringToSymbol(("__typ_params:" + nm))) ?? null);
}

/** Looks up a registered type alias record #(tparams rhs) by lowercase name, skipping symbol interning when no aliases exist. */
export function xaeLookupAlias(nm: string, smap: XaeSymMap): unknown {
  if (((smap.get(sym("__xae_has_alias")) ?? null) === null)) {
    return null;
  } else {
    return (smap.get(stringToSymbol(("__typ_alias:" + nm))) ?? null);
  }
}

/** Collects all alias names referenced across a list of type expressions for cycle detection. */
export function xaeAliasRefsList(xs: unknown, tpset: XaeStrSet, smap: XaeSymMap, acc: XaeStrList): XaeStrList {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xaeAliasRefsList(tail(xs), tpset, smap, xaeAliasRefsLoop(head(xs), tpset, smap, acc));
  }
}

/**
 * Walks a type expression collecting every referenced type alias name while ignoring bound type parameters.
 * A Wave-T12 singleton contributes nothing and a refinement contributes only its base: the binder is a local
 * binding and the predicates are ordinary value expressions, so neither names a type.
 */
export function xaeAliasRefsLoop(texpr: unknown, tpset: XaeStrSet, smap: XaeSymMap, acc: XaeStrList): XaeStrList {
  if ((texpr === null)) {
    return acc;
  } else if (symbolp(texpr)) {
    if (al_truthy(xaeSymBangP(texpr))) {
      return acc;
    } else {
      const s = stringDowncase(al_str(texpr));
      if ((tpset.has(s) || (xaeLookupAlias(s, smap) === null))) {
        return acc;
      } else {
        return cons(s, acc);
      }
    }
  } else if (al_truthy(xaeT12QuoteTypeP(texpr))) {
    return acc;
  } else if (al_truthy(xaeT18bDynFormP(texpr))) {
    return xaeT18bAliasRefsDyn(texpr, tpset, smap, acc);
  } else if (al_truthy(xaeT15RecordFormP(texpr))) {
    return xaeT15AliasRefsRecord(texpr, tpset, smap, acc);
  } else if (al_truthy(xaeT12RefineP(texpr, smap, tpset))) {
    return xaeAliasRefsLoop(head(texpr), tpset, smap, acc);
  } else if ((pairp(texpr) &&
    (xaeProperListLenLoop(texpr, 0n) >= 0n) &&
    symbolp(head(texpr)) &&
    (!(head(texpr) === null)))) {
    const hd = head(texpr);
    const hs = stringDowncase(al_str(hd));
    const args = tail(texpr);
    const acc1 = ((al_truthy(xaeSymBangP(hd)) || (xaeLookupAlias(hs, smap) === null)) ? acc : cons(hs, acc));
    if (((al_equal(hs, "fn") || al_equal(hs, "function")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      ((tail(tail(args)) === null) || (tail(tail(tail(args))) === null)))) {
      return xaeAliasRefsLoop(head(tail(args)), tpset, smap, xaeAliasRefsList(head(args), tpset, smap, acc1));
    } else {
      return xaeAliasRefsList(args, tpset, smap, acc1);
    }
  } else if (pairp(texpr)) {
    return xaeAliasRefsLoop(tail(texpr), tpset, smap, xaeAliasRefsLoop(head(texpr), tpset, smap, acc));
  } else {
    return acc;
  }
}

/** Runs DFS cycle detection over a list of alias dependency names, threading the completed-node set. */
export function xaeAliasCheckDfsList(refs: XaeStrList, visiting: XaeStrSet, done: XaeStrSet, smap: XaeSymMap): XaeStrSet {
  if ((refs === null)) {
    return done;
  } else {
    return xaeAliasCheckDfsList(tail(refs), visiting, xaeAliasCheckDfs(head(refs), visiting, done, smap), smap);
  }
}

/** Detects direct or mutual cycles in type alias definitions via DFS and raises a Type error on cycles. */
export function xaeAliasCheckDfs(nm: string, visiting: XaeStrSet, done: XaeStrSet, smap: XaeSymMap): XaeStrSet {
  if (visiting.has(nm)) {
    return xaeRaise(("Type error: cyclic type alias " + nm));
  } else if (done.has(nm)) {
    return done;
  } else {
    const arec = xaeLookupAlias(nm, smap);
    if ((arec === null)) {
      return mapPut(done, nm, true);
    } else {
      const tpset = xaeTparamSet(al_at(arec, 0n), new Map());
      const rhs = al_at(arec, 1n);
      const refs = xaeAliasRefsLoop(rhs, tpset, smap, null);
      const done1 = xaeAliasCheckDfsList(refs, mapPut(visiting, nm, true), done, smap);
      return mapPut(done1, nm, true);
    }
  }
}

/** Checks all registered type alias names in a batch for direct or mutual dependency cycles. */
export function xaeAliasCheckAll(names: XaeStrList, done: XaeStrSet, smap: XaeSymMap): XaeStrSet {
  if ((names === null)) {
    return done;
  } else {
    return xaeAliasCheckAll(tail(names), xaeAliasCheckDfs(head(names), new Map(), done, smap), smap);
  }
}

/**
 * True when a closed union's member list has a non-nil member: `nil` only spells nullability, so the
 * all-nil `(or nil nil)` names no type and is rejected exactly as the compiler rejects it.
 */
export function xaeUnionHasNonnilP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if ((!(head(xs) === null))) {
    return true;
  } else {
    return xaeUnionHasNonnilP(tail(xs));
  }
}

/**
 * Non-nil members of a closed union's member list, in order: a `nil` member only marks the union nullable, so a
 * type-shape test checks the other members alone (`(or nil i64)` is a type, exactly as in the compiler).
 */
export function xaeUnionNonnilMembers(xs: unknown, acc: unknown): readonly unknown[] {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if ((head(xs) === null)) {
    return xaeUnionNonnilMembers(tail(xs), acc);
  } else {
    return xaeUnionNonnilMembers(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Validates closed-union members: the nullable `nil` member is allowed, every other member is an ordinary
 * type argument (so a !unique member is rejected like any other nested uniqueness annotation).
 */
export function xaeValidateUnionMembers(xs: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if ((head(xs) === null)) {
      true;
    } else {
      xaeValidateTypeExpr(head(xs), smap, tpset, effset, true, null);
    }
    return xaeValidateUnionMembers(tail(xs), smap, tpset, effset);
  } else {
    return xaeRaise("Type error: malformed type argument list");
  }
}

/** Shape-only closed-union member check for the !-annotation pass, keeping the nullable `nil` member legal. */
export function xaeValidateUnionMembersShape(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if ((head(xs) === null)) {
      true;
    } else {
      xaeValidateTypeExprBangsIn(head(xs), null, null);
    }
    return xaeValidateUnionMembersShape(tail(xs));
  } else {
    return xaeRaise("Type error: malformed type argument list");
  }
}

/** Validates every element of a type argument list against declared types, arities, and in-scope type/effect parameters (forbidding nested (values ...)). */
export function xaeValidateTypeList(xs: unknown, smap: unknown, tpset: unknown, effset: unknown, intarg: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    xaeValidateTypeExpr(head(xs), smap, tpset, effset, intarg, null);
    return xaeValidateTypeList(tail(xs), smap, tpset, effset, intarg);
  } else {
    return xaeRaise("Type error: malformed type argument list");
  }
}

/** Strictly validates a surface type expression: !-uniqueness, return-only (values ...), builtin/user/alias arities, fn/eff types, and scoped type params. */
export function xaeValidateTypeExpr(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown, intarg: unknown, allowVal: unknown): unknown {
  if ((texpr === null)) {
    if (al_truthy(intarg)) {
      return xaeRaise("Type error: invalid type argument nil");
    } else {
      return true;
    }
  } else if (symbolp(texpr)) {
    const s = stringDowncase(al_str(texpr));
    if (al_truthy(xaeSymBangP(texpr))) {
      if (((al_len(s) > 1n) && smap.has(stringToSymbol(("__nt_erased:" + al_sub(s, 1n, al_len(s))))))) {
        return xaeT21aValidateQualSym(null, al_sub(s, 1n, al_len(s)), smap, intarg);
      } else if (al_truthy(intarg)) {
        return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level");
      } else if (al_equal(s, "!record")) {
        return xaeRaise("Type error: !record must be applied as (!record (:k T) ...)");
      } else {
        xaeCheckBangType(texpr);
        return true;
      }
    } else if ((al_truthy(xaeT21aSymAmpP(texpr)) &&
      smap.has(stringToSymbol(("__nt_erased:" + al_sub(s, 1n, al_len(s))))))) {
      return xaeT21aValidateQualSym(true, al_sub(s, 1n, al_len(s)), smap, intarg);
    } else if (al_truthy(xaeAtomicTypeSymP(texpr))) {
      if ((al_truthy(intarg) && (al_equal(s, "t") || al_equal(s, "nil") || al_equal(s, "_")))) {
        return xaeRaise(("Type error: invalid type argument " + s));
      } else {
        return true;
      }
    } else if (al_truthy(xaeKnownTypeSymP(texpr))) {
      return xaeRaise(("Type error: invalid type expression " + s));
    } else if (tpset.has(s)) {
      return true;
    } else {
      const ar = xaeLookupTdeclArity(s, smap);
      if ((ar === null)) {
        return xaeRaise(("Type error: unknown type " + s));
      } else if ((ar === 0n)) {
        return true;
      } else {
        return xaeRaise(("Type error: type " + s + " expects " + al_str(ar) + ((ar === 1n) ? " type argument, got 0" : " type arguments, got 0")));
      }
    }
  } else if (pairp(texpr)) {
    if ((!((xaeProperListLenLoop(texpr, 0n) >= 0n) && symbolp(head(texpr)) && (!(head(texpr) === null))))) {
      return xaeRaise(("Type error: invalid type expression " + xaeFormatSexp(texpr)));
    } else {
      const hd = head(texpr);
      const args = tail(texpr);
      const rawH = stringDowncase(al_str(hd));
      const isb = xaeSymBangP(hd);
      const isa = xaeT21aSymAmpP(hd);
      const isQnt = (
        al_truthy((al_truthy(isb) ? isb : isa))
          ? (
            al_bool((al_len(rawH) > 1n)) &&
            al_bool(smap.has(stringToSymbol(("__nt_erased:" + al_sub(rawH, 1n, al_len(rawH))))))
          )
          : null
      );
      const s = (al_truthy(isQnt) ? al_sub(rawH, 1n, al_len(rawH)) : (al_truthy(isb) ? xaeCheckBangType(hd) : rawH));
      const n = xaeProperListLenLoop(args, 0n);
      if (al_truthy(isQnt)) {
        return xaeT21aValidateQualApp(isa, s, args, smap, tpset, effset, intarg);
      } else if (al_truthy(xaeT12QuoteTypeP(texpr))) {
        xaeT12ChkSingleton(texpr);
        return true;
      } else if (al_truthy(xaeT15RecordHeadP(s))) {
        return xaeT15ValidateRecord(texpr, smap, tpset, effset, intarg, isb, 0n);
      } else if (al_truthy(xaeT12RefineP(texpr, smap, tpset))) {
        return xaeT12ValidateRefine(texpr, smap, tpset, effset);
      } else if ((al_truthy(isb) && al_truthy(intarg))) {
        return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level");
      } else if ((al_truthy(isb) && al_equal(s, "vec"))) {
        if ((n === 1n)) {
          return xaeValidateTypeExpr(head(args), smap, tpset, effset, true, null);
        } else if (al_truthy(xaeVecLenFormP(args, n, "!vec"))) {
          xaeT21ChkLenScope(head(tail(args)), tpset, texpr);
          return xaeValidateTypeExpr(head(args), smap, tpset, effset, true, null);
        } else {
          return xaeRaise("Type error: !vec expects 1 type argument");
        }
      } else if ((al_truthy(isb) && al_equal(s, "map"))) {
        if ((!(n === 2n))) {
          return xaeRaise("Type error: !map expects 2 type arguments");
        } else {
          return xaeValidateTypeList(args, smap, tpset, effset, true);
        }
      } else if ((al_truthy(isb) && al_truthy(xaeTypedVecHeadP(s)))) {
        if (al_truthy(xaeTypedVecLenFormP(args, n, ("!" + s)))) {
          return xaeT21ChkLenScope(head(args), tpset, texpr);
        } else {
          return xaeRaise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"));
        }
      } else if (al_truthy(isb)) {
        return xaeRaise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"));
      } else if (al_equal(s, "vec")) {
        if ((n === 1n)) {
          return xaeValidateTypeExpr(head(args), smap, tpset, effset, true, null);
        } else if (al_truthy(xaeVecLenFormP(args, n, "vec"))) {
          xaeT21ChkLenScope(head(tail(args)), tpset, texpr);
          return xaeValidateTypeExpr(head(args), smap, tpset, effset, true, null);
        } else {
          return xaeRaise("Type error: vec expects 1 type argument");
        }
      } else if (al_truthy(xaeTypedVecHeadP(s))) {
        if (al_truthy(xaeTypedVecLenFormP(args, n, s))) {
          return xaeT21ChkLenScope(head(args), tpset, texpr);
        } else {
          return xaeRaise(("Type error: type " + s + " expects 0 type arguments, got " + al_str(n)));
        }
      } else if ((al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future"))) {
        if ((!(n === 1n))) {
          return xaeRaise(("Type error: " + s + " expects 1 type argument"));
        } else {
          return xaeValidateTypeExpr(head(args), smap, tpset, effset, true, null);
        }
      } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
        if ((!(n === 2n))) {
          return xaeRaise(("Type error: " + s + " expects 2 type arguments"));
        } else {
          return xaeValidateTypeList(args, smap, tpset, effset, true);
        }
      } else if (al_equal(s, "pid")) {
        if ((!(n === 1n))) {
          return xaeRaise("Type error: pid expects 1 type argument");
        } else {
          return xaeValidateTypeExpr(head(args), smap, tpset, effset, true, null);
        }
      } else if (al_equal(s, "or")) {
        if ((n < 2n)) {
          return xaeRaise("Type error: or expects at least 2 type arguments");
        } else if ((!al_truthy(xaeUnionHasNonnilP(args)))) {
          return xaeRaise("Type error: union type or cannot contain only nil");
        } else {
          return xaeValidateUnionMembers(args, smap, tpset, effset);
        }
      } else if (al_equal(s, "values")) {
        if ((!al_truthy(allowVal))) {
          return xaeRaise(("Type error: (values ...) is only allowed as a return type, got " + xaeFormatSexp(texpr)));
        } else if ((n < 1n)) {
          return xaeRaise("Type error: values expects at least 1 type argument");
        } else {
          return xaeValidateTypeList(args, smap, tpset, effset, true);
        }
      } else if (al_equal(s, "tuple")) {
        if ((n < 1n)) {
          return xaeRaise("Type error: tuple expects at least 1 type argument");
        } else {
          return xaeValidateTypeList(args, smap, tpset, effset, true);
        }
      } else if (al_equal(s, "struct")) {
        if (((!(n === 1n)) || (!symbolp(head(args))) || (head(args) === null))) {
          return xaeRaise("Type error: invalid struct type specifier");
        } else {
          return true;
        }
      } else if (al_equal(s, "dyn")) {
        return xaeT18bValidateDynType(args, smap, tpset, effset);
      } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
        if ((((!(n === 2n)) && (!(n === 3n))) || (xaeProperListLenLoop(head(args), 0n) < 0n))) {
          return xaeRaise(("Type error: invalid " + s + " type specifier"));
        } else {
          xaeValidateTypeList(head(args), smap, tpset, effset, true);
          xaeValidateTypeExpr(head(tail(args)), smap, tpset, effset, true, true);
          if ((n === 3n)) {
            return xaeValidateFnEff(nth(2n, args), effset);
          } else {
            return true;
          }
        }
      } else {
        const ar = xaeLookupTdeclArity(s, smap);
        if ((!(ar === null))) {
          if ((!(n === ar))) {
            return xaeRaise(("Type error: type " + s + " expects " + al_str(ar) + ((ar === 1n) ? " type argument, got " : " type arguments, got ") + al_str(n)));
          } else {
            return xaeValidateTargListPos(
              args,
              xaeLookupTdeclParams(s, smap),
              al_bool((!(xaeLookupAlias(s, smap) === null))),
              s,
              smap,
              tpset,
              effset
            );
          }
        } else if (al_truthy(xaeT15AssocProjValidP(s, args, smap, tpset, effset))) {
          return true;
        } else if (al_truthy(xaeKnownTypeSymP(hd))) {
          return xaeRaise(("Type error: type " + s + " expects 0 type arguments, got " + al_str(n)));
        } else {
          return xaeRaise(("Type error: unknown parameterized type " + s));
        }
      }
    }
  } else {
    return xaeRaise(("Type error: invalid type expression " + xaeFormatSexp(texpr)));
  }
}

/** Builds a simultaneous type-parameter substitution map pairing each formal tparam string with (expanded-type . node-size). */
export function xaeBindTparamSub(tps: unknown, args: unknown, szs: unknown, acc: unknown): unknown {
  if (((tps === null) || (args === null))) {
    return acc;
  } else {
    return xaeBindTparamSub(tail(tps), tail(args), tail(szs), mapPut(acc, head(tps), cons(head(args), head(szs))));
  }
}

/** Expands all type aliases across a list of type expressions while threading expanded node sizes and the shared budget. */
export function xaeExpandTypeListIn(xs: unknown, smap: unknown, tpset: unknown, submap: unknown, visiting: unknown, budget: unknown, eacc: unknown, szacc: unknown, totSz: unknown): unknown {
  if ((xs === null)) {
    return [reverse(eacc), reverse(szacc), totSz, budget];
  } else {
    const [et, sz, b1] = xaeExpandTypeIn(head(xs), smap, tpset, submap, visiting, budget);
    return xaeExpandTypeListIn(tail(xs), smap, tpset, submap, visiting, b1, cons(et, eacc), cons(sz, szacc), al_wrap((totSz + sz)));
  }
}

/** Substitutes effect parameters across a parenthesized effect list, splicing substituted lists and dropping `()` / `!pure`. */
export function xaeSubstEffList(xs: unknown, submap: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((acc === null)) {
      return null;
    } else {
      return reverse(acc);
    }
  } else {
    const sv = xaeSubstEff(head(xs), submap);
    if (((sv === null) || (symbolp(sv) && al_equal(stringDowncase(al_str(sv)), "!pure")))) {
      return xaeSubstEffList(tail(xs), submap, acc);
    } else if ((pairp(sv) && (xaeProperListLenLoop(sv, 0n) >= 0n))) {
      return xaeSubstEffList(tail(xs), submap, xaeRevAppend(reverse(sv), acc));
    } else {
      return xaeSubstEffList(tail(xs), submap, cons(sv, acc));
    }
  }
}

/**
 * Substitutes effect arguments for declared effect parameters inside a `(fn (A ...) R eff)` effect clause or effect list,
 * flattening nested capability lists and dropping pure identities (`()`, `!pure`).
 */
export function xaeSubstEff(eff: unknown, submap: unknown): unknown {
  if ((eff === null)) {
    return null;
  } else if ((symbolp(eff) && al_truthy(xaeSymBangP(eff)))) {
    const s = stringDowncase(al_str(eff));
    if (submap.has(s)) {
      return head((submap.get(s) ?? null));
    } else {
      return eff;
    }
  } else if ((pairp(eff) && (xaeProperListLenLoop(eff, 0n) >= 0n))) {
    return xaeSubstEffList(eff, submap, null);
  } else {
    return eff;
  }
}

/**
 * True for one effect item the compiler's xa-fn-eff-syntax-p accepts: `!x` with no `/`, naming a capability, an
 * effect variable or (only when pure-ok) `!pure`, but never a `!vec`-style container sigil.
 */
export function xaeAliasEffItemOkP(x: unknown, pureOk: boolean): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (() => {
            const raw = al_str(x);
            const n = al_len(raw);
            return (
              (n > 1n)
                ? (
                  (al_at(raw, 0n) === 33n)
                    ? (
                      (stringFind(raw, "/", 0n) < 0n)
                        ? (() => {
                          const low = stringDowncase(al_sub(raw, 1n, n));
                          if (al_equal(low, "pure")) {
                            return pureOk;
                          } else {
                            return al_or(xaeCapNameValidP(low), () => al_bool((!al_truthy(xaeTypeFbipBaseP(low)))));
                          }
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
}

/** True when every element of an effect list is a non-`!pure` effect item (shape of `(!io !e)`). */
export function xaeAliasEffListOkP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    return (al_truthy(xaeAliasEffItemOkP(head(xs), null)) ? xaeAliasEffListOkP(tail(xs)) : null);
  }
}

/** Mirror of the compiler's xa-fn-eff-syntax-p: `()`, `!pure`, `!cap`, `!e`, or a proper list of `!cap`/`!e`. */
export function xaeAliasEffSyntaxP(eff: unknown): boolean {
  if ((eff === null)) {
    return true;
  } else if (symbolp(eff)) {
    return xaeAliasEffItemOkP(eff, true);
  } else if (pairp(eff)) {
    return xaeAliasEffListOkP(eff);
  } else {
    return null;
  }
}

/**
 * Substitutes a `(fn (A ...) R eff)` effect clause during alias expansion and, like the compiler's xa-ta-sub-eff,
 * rejects a substituted clause that is no longer effect syntax: `(Wrap2 !pure)` with
 * `(type (Wrap2 !e) (Handler (!io !e)))` leaves `(!io !pure)`, and `(Handler i64)` leaves `i64`.
 */
export function xaeSubstFnEff(eff: unknown, submap: unknown): unknown {
  const se = xaeSubstEff(eff, submap);
  if ((al_equal(se, eff) || al_truthy(xaeAliasEffSyntaxP(se)))) {
    return se;
  } else {
    return xaeRaise("Type error: a type alias effect parameter needs an effect argument");
  }
}

/**
 * Substitutes effect parameters element by element inside an effect-list type argument such as `(!io !e)`, keeping
 * each bound value verbatim (no splicing and no `!pure` dropping), exactly as the compiler expands alias arguments.
 */
export function xaeSubstEffElems(xs: unknown, submap: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    const x = head(xs);
    const k = ((symbolp(x) && (!(x === null)) && al_truthy(xaeSymBangP(x))) ? stringDowncase(al_str(x)) : "");
    return xaeSubstEffElems(tail(xs), submap, cons((((al_len(k) > 0n) && submap.has(k)) ? head((submap.get(k) ?? null)) : x), acc));
  }
}

/**
 * Hygienically expands type aliases with simultaneous substitution, cycle detection, and a shared 4096-node budget.
 * A form whose argument list (or `fn` parameter list) is not a proper list is left unexpanded for the caller's
 * validation to report, so an unvalidated annotation such as `(fn i64 str)` never crashes the walker.
 */
export function xaeExpandTypeIn(texpr: unknown, smap: unknown, tpset: unknown, submap: unknown, visiting: unknown, budget: unknown): unknown {
  if ((budget <= 0n)) {
    return xaeRaise("Type error: type alias expansion limit exceeded");
  } else {
    const b0 = al_wrap((budget - 1n));
    if ((texpr === null)) {
      return [null, 1n, b0];
    } else if (symbolp(texpr)) {
      if (al_truthy(xaeSymBangP(texpr))) {
        const bs = stringDowncase(al_str(texpr));
        if (submap.has(bs)) {
          const ent = (submap.get(bs) ?? null);
          const sz = tail(ent);
          if ((budget < sz)) {
            return xaeRaise("Type error: type alias expansion limit exceeded");
          } else {
            return [head(ent), sz, al_wrap((budget - sz))];
          }
        } else {
          return [texpr, 1n, b0];
        }
      } else {
        const s = stringDowncase(al_str(texpr));
        if (submap.has(s)) {
          const ent = (submap.get(s) ?? null);
          const sz = tail(ent);
          if ((budget < sz)) {
            return xaeRaise("Type error: type alias expansion limit exceeded");
          } else {
            return [head(ent), sz, al_wrap((budget - sz))];
          }
        } else if (tpset.has(s)) {
          return [texpr, 1n, b0];
        } else {
          const arec = xaeLookupAlias(s, smap);
          if ((arec === null)) {
            return [texpr, 1n, b0];
          } else {
            const tps = al_at(arec, 0n);
            const rhs = al_at(arec, 1n);
            if ((!(tps === null))) {
              const want = xaeProperListLenLoop(tps, 0n);
              return xaeRaise(("Type error: type " + s + " expects " + al_str(want) + ((want === 1n) ? " type argument, got 0" : " type arguments, got 0")));
            } else if (visiting.has(s)) {
              return xaeRaise(("Type error: cyclic type alias " + s));
            } else {
              return xaeExpandTypeIn(rhs, smap, new Map(), new Map(), mapPut(visiting, s, true), b0);
            }
          }
        }
      }
    } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
      const hd = head(texpr);
      const args = tail(texpr);
      const hs = stringDowncase(al_str(hd));
      if ((xaeProperListLenLoop(args, 0n) < 0n)) {
        return [texpr, 1n, b0];
      } else if (al_truthy(xaeT12QuoteTypeP(texpr))) {
        return [texpr, 1n, b0];
      } else if (al_truthy(xaeT15RecordFormP(texpr))) {
        return xaeT15ExpandRecordIn(texpr, smap, tpset, submap, visiting, b0);
      } else if (al_truthy(xaeT12RefineP(texpr, smap, tpset))) {
        const [eb, bsz, b1] = xaeExpandTypeIn(head(texpr), smap, tpset, submap, visiting, b0);
        return [xaeT12RefineMerge(eb, head(tail(texpr)), tail(tail(texpr)), smap, tpset), al_wrap((bsz + 1n)), b1];
      } else if ((al_equal(hs, "fn") || al_equal(hs, "function"))) {
        if ((!(pairp(args) && (xaeProperListLenLoop(head(args), 0n) >= 0n)))) {
          return [texpr, 1n, b0];
        } else if ((pairp(tail(args)) && (tail(tail(args)) === null))) {
          const [eparams, _pszs, psz, b1] = xaeExpandTypeListIn(head(args), smap, tpset, submap, visiting, b0, null, null, 0n);
          const [eret, rsz, b2] = xaeExpandTypeIn(head(tail(args)), smap, tpset, submap, visiting, b1);
          return [[hd, eparams, eret], al_wrap((1n + al_wrap((psz + rsz)))), b2];
        } else if ((pairp(tail(args)) && pairp(tail(tail(args))) && (tail(tail(tail(args))) === null))) {
          const [eparams, _pszs, psz, b1] = xaeExpandTypeListIn(head(args), smap, tpset, submap, visiting, b0, null, null, 0n);
          const [eret, rsz, b2] = xaeExpandTypeIn(head(tail(args)), smap, tpset, submap, visiting, b1);
          return [[hd, eparams, eret, xaeSubstFnEff(nth(2n, args), submap)], al_wrap((2n + al_wrap((psz + rsz)))), b2];
        } else {
          return [texpr, 1n, b0];
        }
      } else if (al_equal(hs, "?")) {
        if ((pairp(args) && (tail(args) === null))) {
          const [et, esz, b1] = xaeExpandTypeIn(head(args), smap, tpset, submap, visiting, b0);
          if ((pairp(et) && symbolp(head(et)) && al_equal(stringDowncase(al_str(head(et))), "?"))) {
            return [et, esz, b1];
          } else {
            return [[hd, et], al_wrap((1n + esz)), b1];
          }
        } else {
          return [texpr, 1n, b0];
        }
      } else if (al_equal(hs, "struct")) {
        if ((pairp(args) && (tail(args) === null) && symbolp(head(args)))) {
          const [et, esz, b1] = xaeExpandTypeIn(head(args), smap, tpset, submap, visiting, b0);
          return [(symbolp(et) ? [hd, et] : et), al_wrap((1n + esz)), b1];
        } else {
          return [texpr, 1n, b0];
        }
      } else if (al_equal(hs, "dyn")) {
        return xaeT18bExpandDynIn(texpr, smap, tpset, submap, visiting, b0);
      } else if ((al_truthy(xaeEffArgShapeP(hd)) && (!(al_truthy(xaeT21aQualNtHeadP(hd, smap)))))) {
        const se = xaeSubstEffElems(texpr, submap, null);
        const sz = (pairp(se) ? al_wrap((1n + xaeProperListLenLoop(se, 0n))) : 1n);
        if ((budget < sz)) {
          return xaeRaise("Type error: type alias expansion limit exceeded");
        } else {
          return [se, sz, al_wrap((budget - sz))];
        }
      } else {
        const arec = (al_truthy(xaeSymBangP(hd)) ? null : xaeLookupAlias(hs, smap));
        if ((arec === null)) {
          const [eargs, _szs, asz, b1] = xaeExpandTypeListIn(args, smap, tpset, submap, visiting, b0, null, null, 0n);
          return [cons(hd, eargs), al_wrap((1n + asz)), b1];
        } else {
          const tps = al_at(arec, 0n);
          const rhs = al_at(arec, 1n);
          const want = xaeProperListLenLoop(tps, 0n);
          const got = xaeProperListLenLoop(args, 0n);
          if ((!(want === got))) {
            return xaeRaise(("Type error: type " + hs + " expects " + al_str(want) + ((want === 1n) ? " type argument, got " : " type arguments, got ") + al_str(got)));
          } else {
            const [eargs, eszs, _asz, b1] = xaeExpandTypeListIn(args, smap, tpset, submap, visiting, b0, null, null, 0n);
            if (visiting.has(hs)) {
              return xaeRaise(("Type error: cyclic type alias " + hs));
            } else {
              return xaeExpandTypeIn(rhs, smap, new Map(), xaeBindTparamSub(tps, eargs, eszs, new Map()), mapPut(visiting, hs, true), b1);
            }
          }
        }
      }
    } else {
      return [texpr, 1n, b0];
    }
  }
}

/** Entry point expanding all type aliases in a type expression under a bounded 4096-node expansion budget. */
export function xaeExpandType(texpr: unknown, smap: unknown, tpset: unknown, submap: unknown, visiting: unknown): unknown {
  const [et, _sz, _rem] = xaeExpandTypeIn(texpr, smap, tpset, submap, visiting, 4096n);
  return et;
}

/**
 * Validates a surface type expression, expands all type aliases, and re-validates the expanded target type with `allow-val`.
 * The written annotation alone is also checked for a refinement binder naming a type parameter (`xae-t12-chk-binder-tp-own`).
 */
export function xaeValidateAndExpandTypeOpts(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown, allowVal: unknown): unknown {
  xaeT12ChkBinderTpOwn(texpr, smap, tpset);
  xaeValidateTypeExpr(texpr, smap, tpset, effset, null, allowVal);
  const et = xaeExpandType(texpr, smap, tpset, new Map(), new Map());
  xaeValidateTypeExpr(et, smap, tpset, effset, null, allowVal);
  return et;
}

/** Validates and expands a non-return surface type expression (forbidding top-level or nested `(values ...)`). */
export function xaeValidateAndExpandType(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  return xaeValidateAndExpandTypeOpts(texpr, smap, tpset, effset, null);
}

/** Validates and expands a return-position or type-alias RHS type expression (allowing top-level `(values ...)`). */
export function xaeValidateAndExpandRetType(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  return xaeValidateAndExpandTypeOpts(texpr, smap, tpset, effset, true);
}

/**
 * Rejects an alias-expanded top-level `(values ...)` type in a parameter, binding, binder, or field annotation (a slot
 * holds exactly one value) with the compiler's `xa-chk-not-values-type` message; returns `et` otherwise.
 */
export function xaeChkNotValuesType(et: unknown): unknown {
  if ((pairp(et) && symbolp(head(et)) && al_equal(stringDowncase(al_str(head(et))), "values"))) {
    return xaeRaise(("Type error: (values ...) is only allowed as a return type, got " + xaeFormatSexp(et)));
  } else {
    return et;
  }
}

/** Validates and expands a lambda/bind parameter type annotation while rejecting top-level ! uniqueness and `(values ...)`. */
export function xaeValidateTypeNobang(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if (al_truthy(xaeTypeHasTopBangP(texpr))) {
    return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind");
  } else {
    const et = xaeValidateAndExpandType(texpr, smap, tpset, effset);
    if (al_truthy(xaeTypeHasTopBangP(et))) {
      return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind");
    } else {
      return et;
    }
  }
}

/** Validates and expands a lambda return type annotation (allowing `(values ...)`, rejecting top-level ! uniqueness). */
export function xaeValidateRetTypeNobang(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if (al_truthy(xaeTypeHasTopBangP(texpr))) {
    return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind");
  } else {
    const et = xaeValidateAndExpandRetType(texpr, smap, tpset, effset);
    if (al_truthy(xaeTypeHasTopBangP(et))) {
      return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind");
    } else {
      return et;
    }
  }
}

/** Walks elements of a quasiquoted vector literal to validate typed annotations inside depth-0 unquote holes. */
export function xaeValidateQqVecTypes(v: unknown, i: unknown, n: unknown, depth: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    xaeValidateQqTypes(al_at(v, i), depth, smap, tpset, effset);
    return xaeValidateQqVecTypes(v, al_wrap((i + 1n)), n, depth, smap, tpset, effset);
  }
}

/** Walks quasiquote templates (lists and vectors) to validate typed annotations inside depth-0 unquote holes. */
export function xaeValidateQqTypes(form: unknown, depth: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if (vecp(form)) {
    return xaeValidateQqVecTypes(form, 0n, al_len(form), depth, smap, tpset, effset);
  } else if ((!pairp(form))) {
    return true;
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) &&
      al_truthy((() => {
        const hn = stringDowncase(al_str(hd));
        return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
      })()) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if ((depth === 0n)) {
        return xaeValidateExprTypes(head(tl), smap, tpset, effset);
      } else {
        return xaeValidateQqTypes(head(tl), al_wrap((depth - 1n)), smap, tpset, effset);
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return xaeValidateQqTypes(head(tl), al_wrap((depth + 1n)), smap, tpset, effset);
    } else {
      xaeValidateQqTypes(hd, depth, smap, tpset, effset);
      return xaeValidateQqTypes(tl, depth, smap, tpset, effset);
    }
  }
}

/** Validates typed annotations across both test and body expressions of every cond clause. */
export function xaeValidateCondTypes(cls: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      xaeValidateExprsTypes(cl, smap, tpset, effset);
    } else {
      xaeValidateExprTypes(cl, smap, tpset, effset);
    }
    return xaeValidateCondTypes(tail(cls), smap, tpset, effset);
  }
}

/** Validates type annotations and initializer expressions across a let/let* /par-let binding list. */
export function xaeValidateLetBndsTypes(bnds: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((!pairp(bnds))) {
    return true;
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
      const lhs = head(b);
      if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && (tail(tail(lhs)) === null))) {
        xaeChkNotValuesType(xaeValidateAndExpandType(head(tail(lhs)), smap, tpset, effset));
      } else {
        true;
      }
      xaeValidateExprTypes(head(tail(b)), smap, tpset, effset);
    } else {
      true;
    }
    return xaeValidateLetBndsTypes(tail(bnds), smap, tpset, effset);
  }
}

/** Validates typed annotations inside case clause bodies while skipping literal datum keys. */
export function xaeValidateCaseTypes(cls: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      xaeValidateExprsTypes(tail(cl), smap, tpset, effset);
    } else {
      true;
    }
    return xaeValidateCaseTypes(tail(cls), smap, tpset, effset);
  }
}

/** Validates typed annotations inside match/recv-match guards, bodies, and :after timeouts while skipping patterns. */
export function xaeValidateMatchTypes(cls: unknown, isrecv: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const pat = head(cl);
      const rem = tail(cl);
      if ((al_truthy(isrecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after") &&
        pairp(tail(pat)))) {
        xaeValidateExprTypes(head(tail(pat)), smap, tpset, effset);
        xaeValidateExprsTypes(rem, smap, tpset, effset);
      } else if ((pairp(rem) &&
        symbolp(head(rem)) &&
        al_equal(stringDowncase(al_str(head(rem))), ":when") &&
        pairp(tail(rem)))) {
        xaeT18WalkPatDflts(
          pat,
          ((e) => {
            return xaeValidateExprTypes(e, smap, tpset, effset);
          })
        );
        xaeValidateExprsTypes(tail(rem), smap, tpset, effset);
      } else {
        xaeT18WalkPatDflts(
          pat,
          ((e) => {
            return xaeValidateExprTypes(e, smap, tpset, effset);
          })
        );
        xaeValidateExprsTypes(rem, smap, tpset, effset);
      }
    } else {
      true;
    }
    return xaeValidateMatchTypes(tail(cls), isrecv, smap, tpset, effset);
  }
}

/** Recursively validates typed annotations across a list of expressions under the active function tpset and effset. */
export function xaeValidateExprsTypes(exprs: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((!pairp(exprs))) {
    return true;
  } else {
    xaeValidateExprTypes(head(exprs), smap, tpset, effset);
    return xaeValidateExprsTypes(tail(exprs), smap, tpset, effset);
  }
}

/** Walks an expression tree to enforce scoped type/effect parameter and alias validation on nested let/lambda/bind forms. */
export function xaeValidateExprTypes(expr: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((!pairp(expr))) {
    return true;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return xaeValidateExprsTypes(expr, smap, tpset, effset);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return true;
      } else if (al_equal(hn, "quasiquote")) {
        if ((pairp(args) && (tail(args) === null))) {
          return xaeValidateQqTypes(head(args), 0n, smap, tpset, effset);
        } else {
          return true;
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
        if (pairp(args)) {
          xaeValidateLetBndsTypes(head(args), smap, tpset, effset);
          return xaeValidateExprsTypes(tail(args), smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "lambda")) {
        if (pairp(args)) {
          const _ps = xaeParseLambdaBindParams(head(args), "lambda", smap, tpset, effset);
          const _pp = xaeT12eValidateLamPreds(head(args), smap, tpset, effset);
          const after = tail(args);
          const hasRet = (pairp(after) && (symbolp(head(after)) && al_equal(stringDowncase(al_str(head(after))), "->")));
          if (al_truthy(hasRet)) {
            if ((pairp(tail(after)) && pairp(tail(tail(after))))) {
              const rr = xaeT12eSplitLamRet(head(tail(after)), smap, tpset);
              xaeValidateRetTypeNobang(head(rr), smap, tpset, effset);
              xaeCheckRetValuesArity(head(rr), smap, tpset);
              if ((tail(rr) === null)) {
                true;
              } else {
                xaeValidateExprTypes(tail(rr), smap, tpset, effset);
              }
              return xaeValidateExprsTypes(tail(tail(after)), smap, tpset, effset);
            } else {
              return xaeRaise("lambda -> requires return type and body");
            }
          } else {
            return xaeValidateExprsTypes(after, smap, tpset, effset);
          }
        } else {
          return true;
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (pairp(args)) {
          xaeParseLambdaBindParams(head(args), hn, smap, tpset, effset);
          return xaeValidateExprsTypes(tail(args), smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "values")) {
        if ((xaeProperListLenLoop(args, 0n) > 8n)) {
          return xaeRaise("values: more than 8 return values not supported");
        } else {
          return xaeValidateExprsTypes(args, smap, tpset, effset);
        }
      } else if (al_equal(hn, "case")) {
        if (pairp(args)) {
          xaeValidateExprTypes(head(args), smap, tpset, effset);
          return xaeValidateCaseTypes(tail(args), smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "cond")) {
        return xaeValidateCondTypes(args, smap, tpset, effset);
      } else if (al_equal(hn, "match")) {
        if (pairp(args)) {
          xaeValidateExprTypes(head(args), smap, tpset, effset);
          return xaeValidateMatchTypes(tail(args), null, smap, tpset, effset);
        } else {
          return true;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xaeValidateMatchTypes(args, true, smap, tpset, effset);
      } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
        return xaeT18ValidateSomeTypes(hn, args, smap, tpset, effset);
      } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
        return xaeT18ValidateIfmatchTypes(hn, args, smap, tpset, effset);
      } else if (al_equal(hn, "pack-dyn")) {
        return xaeT18bValidatePackDynExpr(args, smap, tpset, effset);
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "impl") ||
        al_equal(hn, "export"))) {
        return true;
      } else {
        return xaeValidateExprsTypes(args, smap, tpset, effset);
      }
    }
  }
}

/** Validates typed annotations in top-level expressions (descending into top-level progn) using empty tpset and effset. */
export function xaeValidateTopTypes(forms: unknown, smap: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (!(head(f) === null)) &&
      al_equal(stringDowncase(al_str(head(f))), "progn") &&
      al_truthy(xaeProperListP(f)))) {
      xaeValidateTopTypes(tail(f), smap);
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      (!(head(f) === null)) &&
      al_equal(stringDowncase(al_str(head(f))), "type"))) {
      true;
    } else {
      xaeValidateExprTypes(f, smap, new Map(), new Map());
    }
    return xaeValidateTopTypes(tail(forms), smap);
  }
}

/** Lowercases a type symbol and strips any leading '!' uniqueness sigil. */
export function xaeUnbangTypeStr(sym_2: unknown): unknown {
  const s = stringDowncase(al_str(sym_2));
  if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
    return al_sub(s, 1n, al_len(s));
  } else {
    return s;
  }
}

/** Checks that every element of a list is a well-formed type expression. */
export function xaeTypeExprListP(xs: unknown, smap: unknown, tpset: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xaeTypeExprP(head(xs), smap, tpset)))) {
    return xaeTypeExprListP(tail(xs), smap, tpset);
  } else {
    return null;
  }
}

/** Recognizes valid type expressions so return-type refinements (T pred) are not confused with parameterized types. */
export function xaeTypeExprP(expr: unknown, smap: unknown, tpset: unknown): unknown {
  if (symbolp(expr)) {
    const s = (
      al_truthy(xaeT21aSymAmpP(expr))
        ? al_sub(stringDowncase(al_str(expr)), 1n, al_len(al_str(expr)))
        : xaeUnbangTypeStr(expr)
    );
    return al_or(
      xaeAtomicTypeSymP(expr),
      () => al_or(
        (al_truthy(xaeSymBangP(expr)) ? xaeTypeFbipBaseP(s) : null),
        () => (
          tpset.has(stringDowncase(al_str(expr)))
            ? true
            : (() => {
              const ar = xaeLookupTdeclArity(s, smap);
              return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
            })()
        )
      )
    );
  } else if ((pairp(expr) &&
    (xaeProperListLenLoop(expr, 0n) >= 0n) &&
    symbolp(head(expr)) &&
    (!(head(expr) === null)) &&
    (!(al_eq(head(expr), true))))) {
    const hd = head(expr);
    const args = tail(expr);
    const rawS = stringDowncase(al_str(hd));
    const isBang = xaeSymBangP(hd);
    const s = xaeUnbangTypeStr(hd);
    const n = xaeProperListLenLoop(args, 0n);
    if (al_truthy(xaeT12QuoteTypeP(expr))) {
      return al_bool((!(xaeT12SingletonName(expr) === null)));
    } else if (al_truthy(xaeT15RecordHeadP(s))) {
      return xaeT15RecordTypeExprP(expr, smap, tpset);
    } else if (al_truthy(xaeT12RefineP(expr, smap, tpset))) {
      return xaeTypeExprP(head(expr), smap, tpset);
    } else if ((al_truthy(isBang) && al_equal(s, "vec"))) {
      return (
        al_truthy(((n === 1n) ? true : ((n === 2n) ? xaeVecLenOkP(head(tail(args))) : null)))
          ? xaeTypeExprP(head(args), smap, tpset)
          : null
      );
    } else if ((al_truthy(isBang) && al_equal(s, "map"))) {
      return ((n === 2n) ? xaeTypeExprListP(args, smap, tpset) : null);
    } else if ((al_truthy(isBang) && al_truthy(xaeTypedVecHeadP(s)))) {
      return ((n === 1n) ? xaeVecLenOkP(head(args)) : null);
    } else if (((al_truthy(isBang) || al_truthy(xaeT21aSymAmpP(hd))) &&
      al_truthy(xaeT21aQualNtHeadP(hd, smap)))) {
      const nt = al_sub(rawS, 1n, al_len(rawS));
      const ar = xaeLookupTdeclArity(nt, smap);
      return (
        (!(ar === null))
          ? ((ar > 0n) ? ((n === ar) ? xaeTargListP(args, smap, tpset) : null) : null)
          : null
      );
    } else if (al_truthy(isBang)) {
      return null;
    } else if (al_equal(s, "vec")) {
      return (
        al_truthy(((n === 1n) ? true : ((n === 2n) ? xaeVecLenOkP(head(tail(args))) : null)))
          ? xaeTypeExprP(head(args), smap, tpset)
          : null
      );
    } else if (al_truthy(xaeTypedVecHeadP(s))) {
      return ((n === 1n) ? xaeVecLenOkP(head(args)) : null);
    } else if ((al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future"))) {
      return ((n === 1n) ? xaeTypeExprP(head(args), smap, tpset) : null);
    } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
      return ((n === 2n) ? xaeTypeExprListP(args, smap, tpset) : null);
    } else if (al_equal(s, "pid")) {
      return ((n === 1n) ? xaeTypeExprP(head(args), smap, tpset) : null);
    } else if (al_equal(s, "or")) {
      return (
        (n >= 2n)
          ? (
            al_truthy(xaeUnionHasNonnilP(args))
              ? xaeTypeExprListP(xaeUnionNonnilMembers(args, null), smap, tpset)
              : null
          )
          : null
      );
    } else if ((al_equal(s, "values") || al_equal(s, "tuple"))) {
      return ((n >= 1n) ? xaeTypeExprListP(args, smap, tpset) : null);
    } else if (al_equal(s, "struct")) {
      return ((n === 1n) ? xaeTypeExprP(head(args), smap, tpset) : null);
    } else if (al_equal(s, "dyn")) {
      return xaeT18bDynTypeExprP(args, smap, tpset);
    } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
      return (
        al_truthy(((n === 2n) ? true : ((n === 3n) ? xaeFnEffShapeP(nth(2n, args)) : null)))
          ? (
            (xaeProperListLenLoop(head(args), 0n) >= 0n)
              ? (
                al_truthy(xaeTypeExprListP(head(args), smap, tpset))
                  ? xaeTypeExprP(head(tail(args)), smap, tpset)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      const ar = xaeLookupTdeclArity(rawS, smap);
      return al_or(
        (
          (!(ar === null))
            ? ((ar > 0n) ? ((n === ar) ? xaeTargListP(args, smap, tpset) : null) : null)
            : null
        ),
        () => xaeT15AssocProjShapeP(rawS, args, smap, tpset)
      );
    }
  } else {
    return null;
  }
}

/**
 * Shape check for the arguments of a user-declared parameterized type, allowing effect arguments
 * (`!io`, `!pure`, `!e`, and on aliases `()` / `(!io !fs)`) in effect-parameter positions.
 */
export function xaeTargListP(xs: unknown, smap: unknown, tpset: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) &&
    ((head(xs) === null) ||
      al_truthy(xaeEffArgShapeP(head(xs))) ||
      al_truthy(xaeEffListShapeP(head(xs))) ||
      al_truthy(xaeTypeExprP(head(xs), smap, tpset))))) {
    return xaeTargListP(tail(xs), smap, tpset);
  } else {
    return null;
  }
}

/** Explicit-stack walk checking whether a return-annotation subform contains an unquoted reference to result. */
export function xaeRetMentionsResultLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((symbolp(expr) && (!(expr === null)))) {
      if (al_equal(stringDowncase(al_str(expr)), "result")) {
        return true;
      } else {
        return xaeRetMentionsResultLoop(rem);
      }
    } else if (pairp(expr)) {
      const hd = head(expr);
      if ((symbolp(hd) &&
        (!(hd === null)) &&
        al_truthy((() => {
          const hn = stringDowncase(al_str(hd));
          return (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"));
        })()))) {
        return xaeRetMentionsResultLoop(rem);
      } else {
        return xaeRetMentionsResultLoop(cons(hd, cons(tail(expr), rem)));
      }
    } else {
      return xaeRetMentionsResultLoop(rem);
    }
  }
}

/** Detects whether a return-annotation subform mentions result, distinguishing refinement predicates from type args. */
export function xaeRetMentionsResultP(expr: unknown): unknown {
  return xaeRetMentionsResultLoop([expr]);
}

/** Recognizes known refinement predicate head operators to distinguish (list (= x 999)) from invalid (vec (Bogus)). */
export function xaeRetPredHeadP(p0: unknown): unknown {
  return (
    pairp(p0)
      ? (
        symbolp(head(p0))
          ? (
            (!(head(p0) === null))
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
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** True when a form is headed by the symbol `or`, which spells both a closed union type and a predicate disjunction. */
export function xaeOrHeadP(p0: unknown): boolean {
  return (
    pairp(p0) &&
    (
      symbolp(head(p0)) &&
      (al_bool((!(head(p0) === null))) && al_equal(stringDowncase(al_str(head(p0))), "or"))
    )
  );
}

/**
 * True when every member of a closed union's member list reads as a union member type: `nil` (nullability), a
 * nested closed union per `xae-or-type-expr-p`, or a well-formed type expression.
 */
export function xaeOrMembersTypeP(xs: unknown, smap: unknown, tpset: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((head(xs) === null)) {
    return xaeOrMembersTypeP(tail(xs), smap, tpset);
  } else if (al_truthy(xaeOrHeadP(head(xs)))) {
    return (
      al_truthy(xaeOrTypeExprP(head(xs), smap, tpset))
        ? xaeOrMembersTypeP(tail(xs), smap, tpset)
        : null
    );
  } else if (al_truthy(xaeTypeExprP(head(xs), smap, tpset))) {
    return xaeOrMembersTypeP(tail(xs), smap, tpset);
  } else {
    return null;
  }
}

/**
 * True for a closed-union type expression, so a `-> (list (or i64 str))` annotation is never mistaken for a
 * `(T pred)` return refinement just because `or` also heads refinement predicates. As in the compiler, `nil` members
 * count, so an all-`nil` union such as `(or nil nil)` reads as a union type and type validation rejects it.
 */
export function xaeOrTypeExprP(p0: unknown, smap: unknown, tpset: unknown): boolean {
  return (
    al_truthy(xaeOrHeadP(p0))
      ? ((xaeProperListLenLoop(tail(p0), 0n) >= 2n) ? xaeOrMembersTypeP(tail(p0), smap, tpset) : null)
      : null
  );
}

/**
 * Separates a declared return type from an optional refinement predicate attached to a -> annotation: a Wave-T12
 * refinement (an alias such as `Port` or an inline `(i64 r (>= r 0))`) first, then the pre-T12 `(T pred)` shape,
 * whose refined alias base contributes its own predicates too.
 */
export function xaeSplitRetRefinement(rawret: unknown, smap: unknown, tpset: unknown): unknown {
  const t12 = xaeT12RetRefine(rawret, smap, tpset);
  if ((t12 === null)) {
    return xaeT12RetAlias2(xaeSplitRetRefinementTp(rawret, smap, tpset), smap, tpset);
  } else {
    return t12;
  }
}

/**
 * Separates a declared return type from an optional refinement predicate (T pred) attached to -> annotations. A quoted
 * datum is a singleton type, never a predicate, as the compiler's `xa-split-ret-refinement-tp` reads it, and neither is
 * an element type reaching a refinement spec (`xae-t12-ctr-spec-p`), even one reading `result`.
 */
export function xaeSplitRetRefinementTp(rawret: unknown, smap: unknown, tpset: unknown): unknown {
  if ((pairp(rawret) && (xaeProperListLenLoop(rawret, 0n) === 2n))) {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    const resTp = al_bool(tpset.has("result"));
    const resTy = (() => {
      const ar = xaeLookupTdeclArity("result", smap);
      return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
    })();
    const t0NonAtomic = (
      symbolp(t0)
        ? (
          (!(t0 === null))
            ? (() => {
              const ts = stringDowncase(al_str(t0));
              return (
                al_equal(ts, "values") ||
                (
                  al_equal(ts, "fn") ||
                  (
                    al_equal(ts, "function") ||
                    (al_equal(ts, "struct") || (al_equal(ts, "?") || al_equal(ts, "tuple")))
                  )
                )
              );
            })()
            : null
        )
        : null
    );
    const hasRes = ((!al_truthy(resTp)) ? xaeRetMentionsResultP(p0) : null);
    if (((!al_truthy(resTp)) &&
      (!al_truthy(resTy)) &&
      (!al_truthy(t0NonAtomic)) &&
      al_eq(p0, sym("result")))) {
      return cons(t0, p0);
    } else if (((!pairp(p0)) || al_truthy(xaeT12QuoteTypeP(p0)))) {
      return cons(rawret, null);
    } else if ((symbolp(t0) && (!(t0 === null)))) {
      const ts = stringDowncase(al_str(t0));
      if ((al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple"))) {
        return cons(rawret, null);
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "map") ||
        al_equal(ts, "!map") ||
        al_equal(ts, "pair") ||
        al_equal(ts, "future"))) {
        if (((al_truthy(hasRes) ||
            (al_truthy(xaeRetPredHeadP(p0)) && (!(al_truthy(xaeOrTypeExprP(p0, smap, tpset)))))) &&
          (!(al_truthy(xaeT12CtrSpecP(rawret, smap, tpset)))))) {
          return cons(t0, p0);
        } else {
          return cons(rawret, null);
        }
      } else {
        const ar = xaeLookupTdeclArity(ts, smap);
        if (((!(ar === null)) && (ar > 0n))) {
          if (((ar === 1n) && (!al_truthy(hasRes)) && al_truthy(xaeTypeExprP(p0, smap, tpset)))) {
            return cons(rawret, null);
          } else if (al_truthy(hasRes)) {
            return cons(t0, p0);
          } else {
            return cons(rawret, null);
          }
        } else if (al_truthy(xaeTypeExprP(rawret, smap, tpset))) {
          return cons(rawret, null);
        } else {
          return cons(t0, p0);
        }
      }
    } else {
      return cons(t0, p0);
    }
  } else {
    return cons(rawret, null);
  }
}

/** Validates lowercase capability names against Alien's supported capability set. */
export function xaeCapNameValidP(low: unknown): unknown {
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

/** Validates a single !cap or declared !e annotation on a def header, rejecting the removed !pure annotation. */
export function xaeCheckOneCap(sym_2: unknown, effset: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return xaeRaise(("Unknown capability annotation: " + xaeFormatSexp(sym_2)));
  } else {
    const raw = al_str(sym_2);
    if (((al_len(raw) < 2n) || (!(al_at(raw, 0n) === 33n)))) {
      return xaeRaise(("Unknown capability annotation: " + raw));
    } else {
      const lowFull = stringDowncase(raw);
      const low = al_sub(lowFull, 1n, al_len(lowFull));
      if (al_equal(low, "pure")) {
        return xaeRaise("Capability error: functions are pure by default; !pure is removed");
      } else if (al_truthy(xaeCapNameValidP(low))) {
        return low;
      } else if (effset.has(lowFull)) {
        return lowFull;
      } else {
        return xaeRaise(("Unknown capability annotation: " + raw));
      }
    }
  }
}

/** Validates every capability or declared effect-variable symbol inside a parenthesized (!cap1 !e ...) clause. */
export function xaeCheckCapListLoop(xs: unknown, effset: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return xaeRaise("Unknown capability annotation: invalid capability list");
  } else {
    xaeCheckOneCap(head(xs), effset);
    return xaeCheckCapListLoop(tail(xs), effset);
  }
}

/** Validates either a single capability/effect-var symbol or a list of them on a function definition. */
export function xaeCheckCapSpec(c0: unknown, effset: unknown): unknown {
  if (symbolp(c0)) {
    xaeCheckOneCap(c0, effset);
    return true;
  } else if (pairp(c0)) {
    return xaeCheckCapListLoop(c0, effset);
  } else {
    return xaeRaise("Unknown capability annotation: invalid capability spec");
  }
}

/** Consumes and validates an optional capability/effect-var specification immediately before a function's contracts/body. */
export function xaeSplitDefunCap(rest: unknown, effset: unknown): unknown {
  if ((pairp(rest) && pairp(tail(rest)))) {
    const c0 = head(rest);
    if ((al_truthy(xaeSymBangP(c0)) || (pairp(c0) && al_truthy(xaeSymBangP(head(c0)))))) {
      xaeCheckCapSpec(c0, effset);
      return tail(rest);
    } else {
      return rest;
    }
  } else {
    return rest;
  }
}

/** Tail-recursively prepends reversed list elements onto a target list. */
export function xaeRevAppend<A>(rxs: readonly A[], tail_2: readonly A[]): readonly A[] {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xaeRevAppend(tail(rxs), cons(head(rxs), tail_2));
  }
}

/** Peels leading (requires ...), (ensures ...), and (decreases ...) clauses off a function body. */
export function xaeSplitContractsLoop(forms: unknown, reqsRev: unknown, ensRev: unknown, decsRev: unknown): unknown {
  if ((pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms))))) {
    const hd = stringDowncase(al_str(head(head(forms))));
    const tail_2 = tail(head(forms));
    if ((al_equal(hd, "requires") || al_equal(hd, "ensures") || al_equal(hd, "decreases"))) {
      if ((!al_truthy(xaeProperListP(tail_2)))) {
        return xaeRaise("Malformed expression: improper argument list");
      } else if (al_equal(hd, "requires")) {
        return xaeSplitContractsLoop(tail(forms), xaeRevAppend(tail_2, reqsRev), ensRev, decsRev);
      } else if (al_equal(hd, "ensures")) {
        return xaeSplitContractsLoop(tail(forms), reqsRev, xaeRevAppend(tail_2, ensRev), decsRev);
      } else {
        return xaeSplitContractsLoop(tail(forms), reqsRev, ensRev, xaeRevAppend(tail_2, decsRev));
      }
    } else {
      return [reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms];
    }
  } else {
    return [reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms];
  }
}

/** Recognizes the &rest marker that introduces a function's rest parameter in a def/def-/lambda parameter list. */
export function xaeRestMarkerP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), "&rest")));
}

/** Checks whether an alias-expanded type expression is a list type, the only annotation a typed &rest binder accepts. */
export function xaeListTypeP(texpr: unknown): boolean {
  if (symbolp(texpr)) {
    return (al_bool((!(texpr === null))) && al_equal(stringDowncase(al_str(texpr)), "list"));
  } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    return (
      al_equal(stringDowncase(al_str(head(texpr))), "list") &&
      (pairp(tail(texpr)) && al_bool((tail(tail(texpr)) === null)))
    );
  } else {
    return null;
  }
}

/**
 * Validates a typed &rest binder's annotation: !unique is rejected outright and the expanded type must stay a list type,
 * so the collected rest arguments always keep their (list T) representation.
 */
export function xaeValidateRestType(texpr: unknown, nm: unknown, who: string, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if (al_truthy(xaeTypeHasTopBangP(texpr))) {
    return xaeRaise(("Type error: &rest parameter " + al_str(nm) + " in " + who + " cannot be a !unique type"));
  } else {
    const et = xaeValidateAndExpandType(texpr, smap, tpset, effset);
    if (al_truthy(xaeListTypeP(et))) {
      return et;
    } else {
      return xaeRaise(("Type error: &rest parameter annotation must be a list type (" + al_str(nm) + " in " + who + ")"));
    }
  }
}

/**
 * Extracts the single binder that must close a parameter list after &rest, validating a typed
 * (xs (list T)) annotation plus, where the caller admits inline refinements as AOT does, a trailing
 * (xs (list T) pred) predicate; returns the binder name and that predicate (nil when unrefined).
 */
export function xaeParseRestBinder(xs: unknown, who: string, smap: unknown, tpset: unknown, effset: unknown, allowPred: unknown): unknown {
  if (((!pairp(xs)) || (!(tail(xs) === null)))) {
    return xaeRaise(("Invalid &rest parameter in " + who + ": &rest expects exactly one trailing parameter"));
  } else {
    const p = head(xs);
    if ((symbolp(p) && (!(p === null)) && (!al_truthy(xaeRestMarkerP(p))))) {
      return [p, null];
    } else if ((pairp(p) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      pairp(tail(p)) &&
      (tail(tail(p)) === null) &&
      (!al_truthy(xaeRestMarkerP(head(p)))))) {
      xaeValidateRestType(head(tail(p)), head(p), who, smap, tpset, effset);
      return [head(p), null];
    } else if ((al_truthy(allowPred) &&
      pairp(p) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      pairp(tail(p)) &&
      pairp(tail(tail(p))) &&
      (tail(tail(tail(p))) === null) &&
      (!al_truthy(xaeRestMarkerP(head(p)))))) {
      xaeValidateRestType(head(tail(p)), head(p), who, smap, tpset, effset);
      return [head(p), nth(2n, p)];
    } else {
      return xaeRaise(("Invalid &rest parameter in " + who + ": expects symbol or (name (list T))" + (al_truthy(allowPred) ? " or (name (list T) pred)" : "")));
    }
  }
}

/** Strips type annotations from parameter or field declarations while validating and expanding types in scope. */
export function xaeStripParamTypesLoop(xs: unknown, who: string, smap: XaeSymMap, tpset: XaeStrSet, acc: XaeSymList): XaeSymList {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    const p = head(xs);
    if (symbolp(p)) {
      return xaeStripParamTypesLoop(tail(xs), who, smap, tpset, cons(p, acc));
    } else if ((pairp(p) && symbolp(head(p)) && pairp(tail(p)) && (tail(tail(p)) === null))) {
      xaeChkNotValuesType(xaeValidateAndExpandType(head(tail(p)), smap, tpset, tpset));
      return xaeStripParamTypesLoop(tail(xs), who, smap, tpset, cons(head(p), acc));
    } else {
      return xaeRaise((who + " expects symbol or (name type), got " + xaeFormatSexp(p)));
    }
  } else {
    return xaeRaise((who + " expects proper list"));
  }
}

/** Extracts bare parameter/field symbol names from an optionally typed declaration list. */
export function xaeStripParamTypes(xs: unknown, who: string, smap: XaeSymMap, tpset: XaeStrSet): XaeSymList {
  return xaeStripParamTypesLoop(xs, who, smap, tpset, null);
}

/**
 * Parses def parameters of shape x, (x T), or refined (x T pred), validating types/effects and collecting inline requires;
 * returns #(params reqs rest-idx) where rest-idx is the 0-based fixed-param count or -1 when non-variadic.
 */
export function xaeParseParamsWithReqsLoop(xs: unknown, who: unknown, smap: unknown, tpset: unknown, effset: unknown, pacc: unknown, racc: unknown, idx: bigint): unknown {
  if ((xs === null)) {
    return [reverse(pacc), reverse(racc), -1n];
  } else if (pairp(xs)) {
    const p = head(xs);
    if (al_truthy(xaeRestMarkerP(p))) {
      const [rnm, rpred] = xaeParseRestBinder(tail(xs), who, smap, tpset, effset, true);
      return [reverse(cons(rnm, pacc)), reverse(((rpred === null) ? racc : cons(rpred, racc))), idx];
    } else if (symbolp(p)) {
      return xaeParseParamsWithReqsLoop(tail(xs), who, smap, tpset, effset, cons(p, pacc), racc, al_wrap((idx + 1n)));
    } else if ((pairp(p) && symbolp(head(p)) && pairp(tail(p)) && (tail(tail(p)) === null))) {
      xaeChkNotValuesType(xaeValidateAndExpandType(head(tail(p)), smap, tpset, effset));
      return xaeParseParamsWithReqsLoop(tail(xs), who, smap, tpset, effset, cons(head(p), pacc), xaeRevAppend(xaeT12PredsFor(head(tail(p)), smap, tpset, head(p)), racc), al_wrap((idx + 1n)));
    } else if ((pairp(p) &&
      symbolp(head(p)) &&
      pairp(tail(p)) &&
      pairp(tail(tail(p))) &&
      (tail(tail(tail(p))) === null))) {
      xaeChkNotValuesType(xaeValidateAndExpandType(head(tail(p)), smap, tpset, effset));
      return xaeParseParamsWithReqsLoop(tail(xs), who, smap, tpset, effset, cons(head(p), pacc), cons(nth(2n, p), xaeRevAppend(xaeT12PredsFor(head(tail(p)), smap, tpset, head(p)), racc)), al_wrap((idx + 1n)));
    } else if ((pairp(p) && (!al_truthy(xaeProperListP(p))))) {
      return xaeRaise("Malformed expression: improper argument list");
    } else {
      return xaeRaise("Invalid parameter specification");
    }
  } else {
    return xaeRaise("Malformed argument list");
  }
}

/**
 * Parses lambda/bind/mv-let binders (bare non-nil symbol or (var Type)), rejecting duplicates, malformed entries, and ! unique types;
 * returns (params . rest-idx) where rest-idx is the fixed-param count before &rest or -1 when non-variadic.
 */
export function xaeParseLambdaBindParamsLoop(xs: unknown, who: unknown, smap: unknown, tpset: unknown, effset: unknown, seen: unknown, acc: unknown, idx: bigint): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), -1n);
  } else if (pairp(xs)) {
    const p = head(xs);
    if ((al_truthy(xaeRestMarkerP(p)) && al_equal(who, "lambda"))) {
      const [rnm, _rpred] = xaeParseRestBinder(tail(xs), who, smap, tpset, effset, null);
      const nm = rnm;
      const key = stringDowncase(al_str(nm));
      if (seen.has(key)) {
        return xaeRaise(("Duplicate parameter " + al_str(nm) + " in " + who));
      } else {
        return cons(reverse(cons(nm, acc)), idx);
      }
    } else if ((symbolp(p) && (!(p === null)))) {
      const key = stringDowncase(al_str(p));
      if (seen.has(key)) {
        return xaeRaise(("Duplicate " + (al_equal(who, "lambda") ? "parameter " : "variable ") + al_str(p) + " in " + who));
      } else {
        return xaeParseLambdaBindParamsLoop(tail(xs), who, smap, tpset, effset, mapPut(seen, key, true), cons(p, acc), al_wrap((idx + 1n)));
      }
    } else if ((pairp(p) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      pairp(tail(p)) &&
      ((tail(tail(p)) === null) ||
        (al_equal(who, "lambda") &&
          pairp(tail(tail(p))) &&
          (tail(tail(tail(p))) === null) &&
          pairp(nth(2n, p)))))) {
      const nm = head(p);
      const key = stringDowncase(al_str(nm));
      if (seen.has(key)) {
        return xaeRaise(("Duplicate " + (al_equal(who, "lambda") ? "parameter " : "variable ") + al_str(nm) + " in " + who));
      } else {
        xaeChkNotValuesType(xaeValidateTypeNobang(head(tail(p)), smap, tpset, effset));
        return xaeParseLambdaBindParamsLoop(tail(xs), who, smap, tpset, effset, mapPut(seen, key, true), cons(nm, acc), al_wrap((idx + 1n)));
      }
    } else {
      return xaeRaise((who + " expects symbol or (name type), got " + xaeFormatSexp(p)));
    }
  } else {
    return xaeRaise((who + " expects proper list"));
  }
}

/** Extracts validated bare binder symbol names plus the &rest fixed-param count (-1 when non-variadic) from a lambda param list. */
export function xaeParseLambdaParamsRest(xs: unknown, who: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  return xaeParseLambdaBindParamsLoop(xs, who, smap, tpset, effset, new Map(), null, 0n);
}

/** Extracts validated bare binder symbol names from a lambda, bind, or mv-let parameter list. */
export function xaeParseLambdaBindParams(xs: unknown, who: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  return head(xaeParseLambdaParamsRest(xs, who, smap, tpset, effset));
}

/** Extracts parameter names, inline refinement predicates, and &rest fixed-param count from a function parameter list. */
export function xaeParseParamsWithReqs(xs: unknown, who: unknown, smap: unknown, tpset: unknown, effset: unknown): unknown {
  return xaeParseParamsWithReqsLoop(xs, who, smap, tpset, effset, null, null, 0n);
}

/**
 * Runtime type descriptors (mirror of the compiler's normalised types):
 *   0 any / 1 i64 (fixnum) / "i64raw" (raw all-i64 struct field: any int64)
 *   "int" exact integer (fixnum or BigInt) / "num" any number (fixnum, BigInt or f64)
 *   "f64" "bool" "str" "sym" "slice" "f64-vec" "i64-vec" "f32-vec" "i32-vec"
 *   "u8-vec" "vec" "pvec" "map" "pid" "pair" "list" "fn" "future" "strbuf"
 *   "tup:<N>" fixed-length tuple / "opt:<inner>" nullable type
 *   (name-sym . dtype-key-sym)  struct / data type reference
 * Constructs the (name-sym . __dtype:name) runtime type descriptor pair for struct/ADT checks.
 */
export function xaeStructPt(s: string): [string, string] {
  return cons(stringToSymbol(s), stringToSymbol(("__dtype:" + s)));
}

/** Normalizes a lowercase atomic type name into the evaluator's compact runtime type descriptor. */
export function xaeNormSymType(s: unknown): unknown {
  if ((al_equal(s, "any") || al_equal(s, "t") || al_equal(s, "nil") || al_equal(s, "_"))) {
    return 0n;
  } else if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return 1n;
  } else if (al_equal(s, "int")) {
    return "int";
  } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
    return "num";
  } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
    return "f64";
  } else if ((al_equal(s, "bool") || al_equal(s, "boolean"))) {
    return "bool";
  } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
    return "str";
  } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
    return "sym";
  } else if ((al_equal(s, "slice") ||
    al_equal(s, "strbuf") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"))) {
    return s;
  } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
    return "vec";
  } else if ((al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "pid") ||
    al_equal(s, "pair") ||
    al_equal(s, "list") ||
    al_equal(s, "future"))) {
    return s;
  } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
    return "fn";
  } else {
    return xaeStructPt(s);
  }
}

/**
 * Normalizes an atomic type name in a program's declaration scope. An explicit user `struct` or `data`
 * declaration named `num` or `number` shadows the Wave-T11 numeric builtin, exactly as a `(type Num i64)`
 * alias already does and as the compiler and `lib/semver.aln` expect; every other name is unaffected.
 */
export function xaeNormSymTypeIn(s: string, smap: unknown): unknown {
  if (smap.has(stringToSymbol(("__nt_erased:" + s)))) {
    return (smap.get(stringToSymbol(("__nt_erased:" + s))) ?? null);
  } else if (((al_equal(s, "num") || al_equal(s, "number")) &&
    (!((smap.get(stringToSymbol(("__typ_decl:" + s))) ?? null) === null)))) {
    return xaeStructPt(s);
  } else {
    return xaeNormSymType(s);
  }
}

/** Checks whether a runtime descriptor value is a string starting with the given prefix (zero substring allocation). */
export function xaeStrPfxP(s: unknown, pfx: string): boolean {
  return (stringp(s) ? stringEqAt(s, 0n, pfx) : null);
}

/** Recovers the inner runtime descriptor of an "opt:<inner>" nullable descriptor, mirroring xae-type-ok-p's decoding. */
export function xaeOptInnerPt(pt: string): unknown {
  const inS = al_sub(pt, 4n, al_len(pt));
  if (al_equal(inS, "i64")) {
    return 1n;
  } else if (((al_len(inS) > 7n) && al_equal(al_sub(inS, 0n, 7n), "struct:"))) {
    return xaeStructPt(al_sub(inS, 7n, al_len(inS)));
  } else {
    return inS;
  }
}

/** Recognizes a closed-union (or m ...) runtime descriptor, distinct from (name . __dtype:name) struct pairs. */
export function xaeOrPtP(pt: unknown): boolean {
  return (pairp(pt) && (al_eq(head(pt), sym("or")) && pairp(tail(pt))));
}

/** Recognizes a nullable closed-union (opt or m ...) runtime descriptor. */
export function xaeOptPtP(pt: unknown): boolean {
  return (pairp(pt) && (al_eq(head(pt), sym("opt")) && pairp(tail(pt))));
}

/** Recognizes either union descriptor flavour so diagnostics can print a readable expected type. */
export function xaeUnionPtP(pt: unknown): boolean {
  return al_or(xaeOrPtP(pt), () => xaeOptPtP(pt));
}

/** Tests membership of a normalized descriptor in a member list by value equality (union deduplication). */
export function xaePtMemberP(pt: unknown, xs: unknown): boolean {
  return (pairp(xs) ? (al_equal(pt, head(xs)) ? true : xaePtMemberP(pt, tail(xs))) : null);
}

/** Map-backed O(N) union descriptor deduplication preserving first-occurrence declaration order. */
// local
function xaePtDedupSeen(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if (seen.has(x)) {
      return xaePtDedupSeen(tail(xs), seen, acc);
    } else {
      return xaePtDedupSeen(tail(xs), mapPut(seen, x, true), cons(x, acc));
    }
  }
}

/** Seed a deduplication map from an initial reversed accumulator list. */
// local
function xaePtSeedSeen(xs: unknown, seen: unknown): unknown {
  if ((xs === null)) {
    return seen;
  } else {
    return xaePtSeedSeen(tail(xs), mapPut(seen, head(xs), true));
  }
}

/** Deduplicates union member descriptors while preserving their declaration order. */
export function xaePtDedup(xs: unknown, acc: unknown): unknown {
  return xaePtDedupSeen(xs, xaePtSeedSeen(acc, new Map()), acc);
}

/** Detects a union member that imposes no runtime check, which makes the whole union unchecked. */
export function xaePtsAnyTrivialP(pts: unknown): boolean {
  return (pairp(pts) ? al_or(xaePtTrivialP(head(pts)), () => xaePtsAnyTrivialP(tail(pts))) : null);
}

/** Normalizes a (? T) inner descriptor into the union member list, reporting the hoisted nullability separately. */
export function xaeUnionAddMember(nt: unknown, opt: unknown, acc: unknown): unknown {
  if (al_truthy(xaeOrPtP(nt))) {
    return cons(opt, xaeRevAppend(tail(nt), acc));
  } else if (al_truthy(xaeOptPtP(nt))) {
    return cons(true, xaeRevAppend(tail(tail(nt)), acc));
  } else if ((stringp(nt) && al_truthy(xaeStrPfxP(nt, "opt:")))) {
    return cons(true, cons(xaeOptInnerPt(nt), acc));
  } else {
    return cons(opt, cons(nt, acc));
  }
}

/** Normalizes every closed-union member, flattening nested unions and hoisting nil/(? T) members into one optional flag. */
export function xaeNormUnionMembers(ms: unknown, tpset: unknown, smap: unknown, opt: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return cons(opt, reverse(acc));
  } else {
    const m = head(ms);
    if (((m === null) || (symbolp(m) && al_equal(stringDowncase(al_str(m)), "nil")))) {
      return xaeNormUnionMembers(tail(ms), tpset, smap, true, acc);
    } else {
      const pr = xaeUnionAddMember(xaeNormType(m, tpset, smap), opt, acc);
      return xaeNormUnionMembers(tail(ms), tpset, smap, head(pr), tail(pr));
    }
  }
}

/**
 * Builds the runtime descriptor of a closed union: an unchecked 0 when any member is unchecked, the bare member when
 * one survives deduplication, and an (or ...) / nullable (opt or ...) descriptor otherwise.
 */
export function xaeNormUnionType(ms: unknown, tpset: unknown, smap: unknown): unknown {
  const pr = xaeNormUnionMembers(ms, tpset, smap, null, null);
  const opt = head(pr);
  const mems = xaePtDedup(tail(pr), null);
  if ((mems === null)) {
    return 0n;
  } else if (al_truthy(xaePtsAnyTrivialP(mems))) {
    return 0n;
  } else if ((tail(mems) === null)) {
    if (al_truthy(opt)) {
      return xaeNormOptType(head(mems));
    } else {
      return head(mems);
    }
  } else if (al_truthy(opt)) {
    return cons(sym("opt"), cons(sym("or"), mems));
  } else {
    return cons(sym("or"), mems);
  }
}

/** Normalizes the inner runtime descriptor of an optional (? T) type, collapsing nested optionals and preserving nil-compatible types. */
export function xaeNormOptType(inner: unknown): unknown {
  if ((al_equal(inner, 0n) || al_equal(inner, "bool") || al_equal(inner, "list"))) {
    return inner;
  } else if (al_equal(inner, 1n)) {
    return "opt:i64";
  } else if (al_truthy(xaeStrPfxP(inner, "opt:"))) {
    return inner;
  } else if (stringp(inner)) {
    return ("opt:" + inner);
  } else if (al_truthy(xaeOrPtP(inner))) {
    return cons(sym("opt"), inner);
  } else if (al_truthy(xaeOptPtP(inner))) {
    return inner;
  } else if (pairp(inner)) {
    return ("opt:struct:" + al_str(head(inner)));
  } else {
    return 0n;
  }
}

/** Normalizes a surface type expression (expanding aliases, stripping !, and erasing generic type params) into a runtime descriptor. */
export function xaeNormType(typ0: unknown, tpset: unknown, smap: unknown): unknown {
  const typ = xaeExpandType(typ0, smap, tpset, new Map(), new Map());
  if ((typ === null)) {
    return 0n;
  } else if (symbolp(typ)) {
    const s = stringDowncase(al_str(typ));
    if (((al_len(s) > 1n) &&
      ((al_at(s, 0n) === 33n) ||
        ((al_at(s, 0n) === 38n) &&
          smap.has(stringToSymbol(("__nt_erased:" + al_sub(s, 1n, al_len(s))))))))) {
      return xaeNormSymTypeIn(al_sub(s, 1n, al_len(s)), smap);
    } else if (tpset.has(s)) {
      return 0n;
    } else {
      return xaeNormSymTypeIn(s, smap);
    }
  } else if ((pairp(typ) && symbolp(head(typ)))) {
    const hs = xaeUnbangTypeStr(head(typ));
    if (al_truthy(xaeT12QuoteTypeP(typ))) {
      return xaeT12SingletonPt(typ);
    } else if (al_equal(hs, "record")) {
      return xaeT15NormRecord(typ, tpset, smap);
    } else if (al_truthy(xaeT12RefineP(typ, smap, tpset))) {
      return xaeNormType(head(typ), tpset, smap);
    } else if (al_equal(hs, "vec")) {
      const as = tail(typ);
      if ((!(xaeProperListLenLoop(as, 0n) === 2n))) {
        return "vec";
      } else if (pairp(head(tail(as)))) {
        return xaeT21NormVecLen("vec", head(tail(as)));
      } else if (al_truthy(xaeT12LenSymP(head(tail(as))))) {
        return xaeT12LenvarPt("vec", head(tail(as)));
      } else if (al_truthy(xaeVecLenOkP(head(tail(as))))) {
        return ("vecn:" + al_str(head(tail(as))));
      } else {
        return "vec";
      }
    } else if (al_truthy(xaeTypedVecHeadP(hs))) {
      const as = tail(typ);
      if ((!(xaeProperListLenLoop(as, 0n) === 1n))) {
        return hs;
      } else if (pairp(head(as))) {
        return xaeT21NormVecLen(hs, head(as));
      } else if (al_truthy(xaeT12LenSymP(head(as)))) {
        return xaeT12LenvarPt(hs, head(as));
      } else if (al_truthy(xaeVecLenOkP(head(as)))) {
        return (xaeTypedVecPfx(hs) + al_str(head(as)));
      } else {
        return hs;
      }
    } else if ((al_equal(hs, "pvec") ||
      al_equal(hs, "list") ||
      al_equal(hs, "map") ||
      al_equal(hs, "pair") ||
      al_equal(hs, "future"))) {
      return hs;
    } else if (al_equal(hs, "pid")) {
      return "pid";
    } else if (al_equal(hs, "or")) {
      return xaeNormUnionType(tail(typ), tpset, smap);
    } else if ((al_equal(hs, "fn") || al_equal(hs, "function"))) {
      return "fn";
    } else if (al_equal(hs, "values")) {
      return 0n;
    } else if (al_equal(hs, "tuple")) {
      const n = xaeProperListLenLoop(tail(typ), 0n);
      if ((n >= 1n)) {
        return ("tup:" + al_str(n));
      } else {
        return 0n;
      }
    } else if (al_equal(hs, "?")) {
      return xaeNormOptType((pairp(tail(typ)) ? xaeNormType(head(tail(typ)), tpset, smap) : 0n));
    } else if ((al_equal(hs, "struct") && pairp(tail(typ)) && symbolp(head(tail(typ))))) {
      return xaeStructPt(stringDowncase(al_str(head(tail(typ)))));
    } else if (al_equal(hs, "dyn")) {
      return xaeT18bNormDyn(typ, smap);
    } else if (smap.has(stringToSymbol(("__nt_erased:" + hs)))) {
      return (smap.get(stringToSymbol(("__nt_erased:" + hs))) ?? null);
    } else if ((al_truthy(xaeT21aSymAmpP(head(typ))) &&
      smap.has(stringToSymbol(("__nt_erased:" + al_sub(hs, 1n, al_len(hs))))))) {
      return (smap.get(stringToSymbol(("__nt_erased:" + al_sub(hs, 1n, al_len(hs))))) ?? null);
    } else {
      return xaeStructPt(hs);
    }
  } else {
    return 0n;
  }
}

/**
 * Return-type marker of a declared `-> T`: the normalised type, or "any" for a declared type that needs no check
 * (any/t/nil/bool-like) so the function still truncates its result to ONE value like the compiled modes do;
 * `-> (values ...)` declares multiple results and keeps them (marker nil).
 * Recognizes a (values ...) return-type annotation so multiple return values are not truncated.
 */
export function xaeValuesTypeP(typ: unknown): unknown {
  return (pairp(typ) && (symbolp(head(typ)) && al_equal(stringDowncase(al_str(head(typ))), "values")));
}

/** Produces the return-type check marker for a def -> annotation, truncating 1-slot (values T) and preserving multi-slot values. */
export function xaeRetMarker(typ0: unknown, tpset: unknown, smap: unknown): unknown {
  const typ = xaeExpandType(typ0, smap, tpset, new Map(), new Map());
  if (al_truthy(xaeValuesTypeP(typ))) {
    const slots = tail(typ);
    if ((pairp(slots) && (tail(slots) === null))) {
      return "any";
    } else {
      return null;
    }
  } else {
    const nt = xaeNormType(typ, tpset, smap);
    if (al_equal(nt, 0n)) {
      return "any";
    } else {
      return nt;
    }
  }
}

/** Normalizes a list of surface return types into runtime descriptors for multi-value lambda return slot checks. */
export function xaeNormTypesList(ts: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    return xaeNormTypesList(tail(ts), tpset, smap, cons(xaeNormType(head(ts), tpset, smap), acc));
  }
}

/**
 * Produces the return-type check marker for a lambda -> annotation, matching 74277df AOT: plain normalized type
 * (or "any" for truncation) on single -> T and 1-slot (values T), and (mv pt0 ...) on guarded 2+-slot (values ...).
 */
export function xaeLamRetMarker(typ0: unknown, tpset: unknown, smap: unknown): unknown {
  const typ = xaeExpandType(typ0, smap, tpset, new Map(), new Map());
  if (al_truthy(xaeValuesTypeP(typ))) {
    const slots = tail(typ);
    if ((!pairp(slots))) {
      return null;
    } else if ((tail(slots) === null)) {
      const nt = xaeNormType(head(slots), tpset, smap);
      if (al_equal(nt, 0n)) {
        return "any";
      } else {
        return nt;
      }
    } else {
      const pts = xaeNormTypesList(slots, tpset, smap, null);
      if (al_truthy(xaeListAllP(xaePtTrivialP, pts))) {
        return null;
      } else {
        return cons(sym("mv"), pts);
      }
    }
  } else {
    const nt = xaeNormType(typ, tpset, smap);
    if (al_equal(nt, 0n)) {
      return "any";
    } else {
      return nt;
    }
  }
}

/** Checks whether an integer fits in signed 64-bit two's-complement raw i64 range. */
export function xaeFix64p(v: unknown): unknown {
  return (
    numberp(v) &&
    (
      al_bool((!f64p(v))) &&
      (al_bool((v >= -9223372036854775808n)) && al_bool((v <= 9223372036854775807n)))
    )
  );
}

/** Parses an unsigned decimal integer suffix starting at index i in s, returning -1 on non-digits or fixnum overflow. */
export function xaeParseUintLoop(s: string, i: bigint, n: bigint, acc: bigint): bigint {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return -1n;
      } else {
        return xaeParseUintLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return -1n;
    }
  }
}

/** Returns the raw-struct kind ('raw-i64 or 'raw-f64) for a struct tag symbol in smap, or nil for boxed structs and other values. */
export function xaeRawStructKind(tag: unknown, smap: unknown): unknown {
  if (symbolp(tag)) {
    return (smap.get(stringToSymbol(("__raw_tag:" + al_str(tag)))) ?? null);
  } else {
    return null;
  }
}

/** Checks whether every field slot [i..nf] of a raw-i64 or raw-f64 struct vector satisfies its unboxed field representation. */
export function xaeRawStructFieldsOkP(v: readonly unknown[], i: bigint, nf: bigint, rkind: string): boolean {
  if ((i > nf)) {
    return true;
  } else if (al_eq(rkind, sym("raw-i64"))) {
    return (
      al_truthy(xaeFix64p(al_at(v, i)))
        ? xaeRawStructFieldsOkP(v, al_wrap((i + 1n)), nf, rkind)
        : null
    );
  } else if (al_eq(rkind, sym("raw-f64"))) {
    return (f64p(al_at(v, i)) ? xaeRawStructFieldsOkP(v, al_wrap((i + 1n)), nf, rkind) : null);
  } else {
    return true;
  }
}

/** Succeeds when a value satisfies at least one member of a closed union, mirroring the compiled union guard. */
export function xaeUnionOkP(ms: unknown, v: unknown, smap: unknown): boolean {
  return (pairp(ms) ? al_or(xaeTypeOkP(head(ms), v, smap), () => xaeUnionOkP(tail(ms), v, smap)) : null);
}

/** Collect rendered union member names in O(N) time for `xae-union-name`. */
// local
function xaeUnionNameParts(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaeUnionNameParts(tail(ms), cons(xaeTypeExpectedName(head(ms)), acc));
  }
}

/** Joins union member names with " | " so a failed union guard can name every accepted alternative. */
export function xaeUnionName(ms: unknown, acc: string): string {
  const joined = stringJoin(xaeUnionNameParts(ms, null), " | ");
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return (acc + " | " + joined);
  }
}

/**
 * Renders a normalized runtime descriptor as the readable type name used in union type-error diagnostics
 * ("i64 | str", "(? (i64 | str))"), falling back to the descriptor's own spelling for atomic types.
 */
export function xaeTypeExpectedName(pt: unknown): string {
  if ((pt === null)) {
    return "any";
  } else if (al_equal(pt, 0n)) {
    return "any";
  } else if (al_equal(pt, 1n)) {
    return "i64";
  } else if (al_equal(pt, "i64raw")) {
    return "i64";
  } else if (al_truthy(xaeOrPtP(pt))) {
    return xaeUnionName(tail(pt), "");
  } else if (al_truthy(xaeOptPtP(pt))) {
    return ("(? (" + xaeTypeExpectedName(tail(pt)) + "))");
  } else if (pairp(pt)) {
    return al_str(head(pt));
  } else if (al_truthy(xaeT21VlinPtP(pt))) {
    return xaeT21VlinPtName(pt);
  } else if (al_truthy(xaeStrPfxP(pt, "vecn:"))) {
    return ("(vec _ " + al_sub(pt, 5n, al_len(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "f64vn:"))) {
    return ("(f64-vec " + al_sub(pt, 6n, al_len(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "i64vn:"))) {
    return ("(i64-vec " + al_sub(pt, 6n, al_len(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "f32vn:"))) {
    return ("(f32-vec " + al_sub(pt, 6n, al_len(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "i32vn:"))) {
    return ("(i32-vec " + al_sub(pt, 6n, al_len(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "u8vn:"))) {
    return ("(u8-vec " + al_sub(pt, 5n, al_len(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "opt:"))) {
    return ("(? " + xaeTypeExpectedName(xaeOptInnerPt(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "tup:"))) {
    return ("(tuple " + al_sub(pt, 4n, al_len(pt)) + ")");
  } else if (al_truthy(xaeStrPfxP(pt, "sym:"))) {
    return ("'" + al_sub(pt, 4n, al_len(pt)));
  } else if (al_truthy(xaeStrPfxP(pt, "rec:"))) {
    return al_sub(pt, 4n, al_len(pt));
  } else if (al_truthy(xaeStrPfxP(pt, "dyn:"))) {
    return ("(dyn " + al_sub(pt, 4n, al_len(pt)) + ")");
  } else if (al_truthy(xaeT12LenvarPtP(pt))) {
    return xaeT12LenvarName(pt);
  } else if (stringp(pt)) {
    return pt;
  } else {
    return "any";
  }
}

/** Evaluates a normalized runtime type guard against a value, matching AOT struct, ADT, tuple, future, optional, and i64 checks. */
export function xaeTypeOkP(pt: unknown, v: unknown, smap: unknown): unknown {
  if (al_truthy(xaeT21RetPtP(pt))) {
    return xaeT21RetOkP(pt, v);
  } else if (al_equal(pt, 0n)) {
    return true;
  } else if (al_equal(pt, "any")) {
    return true;
  } else if (al_equal(pt, 1n)) {
    return (numberp(v) ? xaeFix61p(v) : null);
  } else if (al_equal(pt, "int")) {
    return (numberp(v) && al_bool((!f64p(v))));
  } else if (al_equal(pt, "num")) {
    return (f64p(v) || numberp(v));
  } else if (al_truthy(xaeOrPtP(pt))) {
    return xaeUnionOkP(tail(pt), v, smap);
  } else if (al_truthy(xaeOptPtP(pt))) {
    return ((v === null) ? true : xaeTypeOkP(tail(pt), v, smap));
  } else if (pairp(pt)) {
    const st = (smap.get(head(pt)) ?? null);
    if (((!(st === null)) && symbolp(head(st)))) {
      const rk = xaeRawStructKind(head(st), smap);
      if ((rk === null)) {
        return (
          al_truthy(xaePlainVecP(v))
            ? (al_bool((al_len(v) === al_wrap((tail(st) + 1n)))) && al_eq(al_at(v, 0n), head(st)))
            : null
        );
      } else {
        return (
          al_truthy(xaeRawStructP(v))
            ? (
              al_eq(xaeRawStructRkind(v), rk)
                ? (() => {
                  const iv = xaeRawStructInner(v);
                  return (
                    (al_len(iv) === al_wrap((tail(st) + 1n)))
                      ? (al_eq(al_at(iv, 0n), head(st)) ? xaeRawStructFieldsOkP(iv, 1n, tail(st), rk) : null)
                      : null
                  );
                })()
                : null
            )
            : null
        );
      }
    } else {
      const dt = (smap.get(tail(pt)) ?? null);
      if ((dt === null)) {
        return true;
      } else {
        return (
          al_truthy(xaePlainVecP(v))
            ? (
              (al_len(v) >= 1n)
                ? (() => {
                  const tg = al_at(v, 0n);
                  return (
                    numberp(tg)
                      ? (
                        al_truthy(xaeFix61p(tg))
                          ? (al_bool((tg >= head(dt))) && al_bool((tg < al_wrap((head(dt) + tail(dt))))))
                          : null
                      )
                      : null
                  );
                })()
                : null
            )
            : null
        );
      }
    }
  } else if (al_equal(pt, "f64")) {
    return f64p(v);
  } else if (al_equal(pt, "str")) {
    return stringp(v);
  } else if (al_equal(pt, "sym")) {
    return symbolp(v);
  } else if (al_equal(pt, "bool")) {
    return true;
  } else if (al_equal(pt, "list")) {
    return (al_bool((v === null)) || pairp(v));
  } else if (al_equal(pt, "pair")) {
    return pairp(v);
  } else if (al_equal(pt, "fn")) {
    return (al_truthy(functionp(v)) ? al_bool((!al_truthy(xaeFuturep(v)))) : null);
  } else if (al_equal(pt, "future")) {
    return xaeFuturep(v);
  } else if (al_equal(pt, "vec")) {
    return xaeVecp(v);
  } else if (al_equal(pt, "pvec")) {
    return (al_truthy(xaePlainVecP(v)) ? pvecp(v) : null);
  } else if (al_equal(pt, "map")) {
    return xaeMapp(v);
  } else if (al_equal(pt, "slice")) {
    return slicep(v);
  } else if (al_equal(pt, "pid")) {
    return pidp(v);
  } else if (al_equal(pt, "i64-vec")) {
    return al_bool(Array.isArray(v));
  } else if (al_equal(pt, "f32-vec")) {
    return al_bool((v instanceof Float32Array));
  } else if (al_equal(pt, "i32-vec")) {
    return al_bool((v instanceof Int32Array));
  } else if (al_equal(pt, "u8-vec")) {
    return al_bool((v instanceof Uint8Array));
  } else if (al_equal(pt, "strbuf")) {
    return strbufp(v);
  } else if (al_equal(pt, "f64-vec")) {
    return al_bool((v instanceof Float64Array));
  } else if (al_equal(pt, "i64raw")) {
    return xaeFix64p(v);
  } else if (al_truthy(xaeT21VlinPtP(pt))) {
    return xaeT21VlinKindOkP(pt, v);
  } else if (al_truthy(xaeStrPfxP(pt, "vecn:"))) {
    const n = xaeParseUintLoop(pt, 5n, al_len(pt), 0n);
    return ((n >= 0n) ? (al_truthy(xaePlainVecP(v)) ? al_bool((al_len(v) === n)) : null) : null);
  } else if (al_truthy(xaeStrPfxP(pt, "f64vn:"))) {
    const n = xaeParseUintLoop(pt, 6n, al_len(pt), 0n);
    return (al_bool((n >= 0n)) && (al_bool((v instanceof Float64Array)) && al_bool((al_len(v) === n))));
  } else if (al_truthy(xaeStrPfxP(pt, "i64vn:"))) {
    const n = xaeParseUintLoop(pt, 6n, al_len(pt), 0n);
    return (al_bool((n >= 0n)) && (al_bool(Array.isArray(v)) && al_bool((al_len(v) === n))));
  } else if (al_truthy(xaeStrPfxP(pt, "f32vn:"))) {
    const n = xaeParseUintLoop(pt, 6n, al_len(pt), 0n);
    return (al_bool((n >= 0n)) && (al_bool((v instanceof Float32Array)) && al_bool((al_len(v) === n))));
  } else if (al_truthy(xaeStrPfxP(pt, "i32vn:"))) {
    const n = xaeParseUintLoop(pt, 6n, al_len(pt), 0n);
    return (al_bool((n >= 0n)) && (al_bool((v instanceof Int32Array)) && al_bool((al_len(v) === n))));
  } else if (al_truthy(xaeStrPfxP(pt, "u8vn:"))) {
    const n = xaeParseUintLoop(pt, 5n, al_len(pt), 0n);
    return (al_bool((n >= 0n)) && (al_bool((v instanceof Uint8Array)) && al_bool((al_len(v) === n))));
  } else if (al_truthy(xaeStrPfxP(pt, "sym:"))) {
    return xaeT12SingletonOkP(pt, v);
  } else if (al_truthy(xaeStrPfxP(pt, "rec:"))) {
    return xaeT15RecOkP(pt, v, smap);
  } else if (al_truthy(xaeStrPfxP(pt, "dyn:"))) {
    return xaeT18bDynOkP(pt, v, smap);
  } else if (al_truthy(xaeT12LenvarPtP(pt))) {
    return xaeTypeOkP(xaeT12LenvarHead(pt), v, smap);
  } else if ((stringp(pt) && (al_len(pt) > 4n) && al_equal(al_sub(pt, 0n, 4n), "tup:"))) {
    const tn = xaeParseUintLoop(pt, 4n, al_len(pt), 0n);
    return ((tn >= 1n) ? (al_truthy(xaePlainVecP(v)) ? al_bool((al_len(v) === tn)) : null) : null);
  } else if ((stringp(pt) && (al_len(pt) > 4n) && al_equal(al_sub(pt, 0n, 4n), "opt:"))) {
    if ((v === null)) {
      return true;
    } else {
      const inS = al_sub(pt, 4n, al_len(pt));
      if (al_equal(inS, "i64")) {
        return xaeTypeOkP(1n, v, smap);
      } else if (((al_len(inS) > 7n) && al_equal(al_sub(inS, 0n, 7n), "struct:"))) {
        return xaeTypeOkP(xaeStructPt(al_sub(inS, 7n, al_len(inS))), v, smap);
      } else {
        return xaeTypeOkP(inS, v, smap);
      }
    }
  } else {
    return true;
  }
}

/**
 * Recognizes the Wave-T12 descriptors (singleton symbol literals and length-indexed vectors) whose guard failure
 * names the expected and the actual type, like a union, instead of the bare "Runtime type error".
 */
export function xaeT12NamedPtP(pt: unknown): boolean {
  return al_or(xaeStrPfxP(pt, "sym:"), () => xaeT12LenvarPtP(pt));
}

/**
 * Recognizes the Wave-T11 exact-numeric descriptors (int, num and their nullable forms), whose guard failures report
 * "Type error: expected <name>, got <name>" like a union instead of the bare "Runtime type error".
 */
export function xaeExactNumPtP(pt: unknown): boolean {
  return (
    al_equal(pt, "int") ||
    (al_equal(pt, "num") || (al_equal(pt, "opt:int") || al_equal(pt, "opt:num")))
  );
}

/** Checks all typed call arguments against parameter descriptors, fast-pathing `any` (0) and `i64` (1) inline. */
export function xaeCheckPtypes(pts: unknown, vals: unknown, smap: unknown, cname: unknown): unknown {
  if (((pts === null) || (vals === null))) {
    return true;
  } else {
    const pt = head(pts);
    const v = head(vals);
    if ((al_eq(pt, 0n) ||
      (al_eq(pt, 1n) && al_truthy(fixnump(v))) ||
      al_truthy(xaeTypeOkP(pt, v, smap)))) {
      return xaeCheckPtypes(tail(pts), tail(vals), smap, cname);
    } else if (al_equal(pt, 1n)) {
      if ((numberp(v) && (!f64p(v)))) {
        return xaeRaise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)");
      } else {
        return xaeRaise(("Type error: expected i64, got " + xaeTypeName(v)));
      }
    } else if (al_equal(pt, "i64raw")) {
      if ((numberp(v) && (!f64p(v)))) {
        return xaeRaise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
      } else {
        return xaeRaise(("Type error: expected i64, got " + xaeTypeName(v)));
      }
    } else if ((al_truthy(xaeUnionPtP(pt)) || al_truthy(xaeExactNumPtP(pt)) || al_truthy(xaeT12NamedPtP(pt)))) {
      return xaeRaise(("Type error: expected " + xaeTypeExpectedName(pt) + ", got " + xaeTypeName(v)));
    } else {
      return xaeRaise("Runtime type error");
    }
  }
}

/**
 * Checks a typed lambda's arguments: any failure raises compiled code's newline-free
 * "Type error: lambda parameter <name> failed runtime type check".
 */
export function xaeCheckLamPtypes(names: unknown, pts: unknown, vals: unknown, smap: unknown): unknown {
  if (((pts === null) || (vals === null) || (!pairp(names)))) {
    return true;
  } else if (al_truthy(xaeTypeOkP(head(pts), head(vals), smap))) {
    return xaeCheckLamPtypes(tail(names), tail(pts), tail(vals), smap);
  } else {
    return xaeRaiseNonl(("Type error: lambda parameter " + al_str(head(names)) + " failed runtime type check"));
  }
}

/**
 * Compiled lambdas support at most 8 return values: reject a lambda's `-> (values ...)` return type (after alias expansion)
 * with more slots at load time like the compiler, also in code that never runs (a def's declared type is not limited).
 */
export function xaeCheckRetValuesArity(typ: unknown, smap: unknown, tpset: unknown): unknown {
  const x = xaeExpandType(typ, smap, tpset, new Map(), new Map());
  if ((al_truthy(xaeValuesTypeP(x)) && (xaeProperListLenLoop(tail(x), 0n) > 8n))) {
    return xaeRaise("values: more than 8 return values not supported");
  } else {
    return true;
  }
}

/** Recognizes a multi-value lambda return descriptor (mv pt0 pt1 ...), distinct from (struct-name . __dtype:name) pairs. */
export function xaeMvPtP(pt: unknown): boolean {
  return (pairp(pt) && (al_eq(head(pt), sym("mv")) && pairp(tail(pt))));
}

/** Recognizes a lambda single `-> T` return descriptor, whose AOT failure wording omits the expected/got detail. */
export function xaeLamPtP(pt: unknown): boolean {
  return (pairp(pt) && al_eq(head(pt), xaeLamRetTag));
}

/** Validates each slot of a multi-value lambda return, padding missing slots with nil and truncating extras to declared arity. */
export function xaeCheckMvSlots(pts: unknown, mvals: unknown, idx: bigint, smap: unknown, acc: unknown): unknown {
  if ((pts === null)) {
    return reverse(acc);
  } else {
    const v = (pairp(mvals) ? head(mvals) : null);
    const rest = (pairp(mvals) ? tail(mvals) : null);
    if (al_truthy(xaeTypeOkP(head(pts), v, smap))) {
      return xaeCheckMvSlots(tail(pts), rest, al_wrap((idx + 1n)), smap, cons(v, acc));
    } else {
      return xaeRaiseNonl(("Type error: lambda return slot " + al_str(idx) + " failed runtime type check"));
    }
  }
}

/** Checks a function's return value against all accumulated tail-chain return-type descriptors, preserving multi-values unless truncated by a return marker. */
export function xaeCheckRets(pend: unknown, v: unknown, smap: unknown, cname: unknown): unknown {
  if ((pend === null)) {
    return v;
  } else {
    const pt = head(pend);
    if (al_truthy(xaeMvPtP(pt))) {
      const mvals = (al_truthy(xaeMvp(v)) ? tail(v) : [v]);
      const trunc = xaeCheckMvSlots(tail(pt), mvals, 0n, smap, null);
      const nv = ((tail(trunc) === null) ? head(trunc) : cons(xaeMvSentinel, trunc));
      return xaeCheckRets(tail(pend), nv, smap, cname);
    } else if (al_truthy(xaeLamPtP(pt))) {
      const sv = xaeSingle(v);
      if (al_truthy(xaeTypeOkP(tail(pt), sv, smap))) {
        return xaeCheckRets(tail(pend), sv, smap, cname);
      } else {
        return xaeRaiseNonl("Type error: lambda return failed runtime type check");
      }
    } else {
      const sv = xaeSingle(v);
      if (al_truthy(xaeTypeOkP(pt, sv, smap))) {
        return xaeCheckRets(tail(pend), sv, smap, cname);
      } else if ((al_equal(pt, 1n) || al_equal(pt, "opt:i64"))) {
        if ((numberp(sv) && (!f64p(sv)))) {
          return xaeRaise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)");
        } else {
          return xaeRaise(("Type error: expected i64, got " + xaeTypeName(sv)));
        }
      } else if (al_equal(pt, "i64raw")) {
        if ((numberp(sv) && (!f64p(sv)))) {
          return xaeRaise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
        } else {
          return xaeRaise(("Type error: expected i64, got " + xaeTypeName(sv)));
        }
      } else if ((al_truthy(xaeUnionPtP(pt)) || al_truthy(xaeExactNumPtP(pt)) || al_truthy(xaeT12NamedPtP(pt)))) {
        return xaeRaise(("Type error: expected " + xaeTypeExpectedName(pt) + ", got " + xaeTypeName(sv)));
      } else {
        return xaeRaise("Runtime type error");
      }
    }
  }
}

/** Identifies type descriptors (nil, any/0, bool) that impose no runtime representation check. */
export function xaePtTrivialP(pt: unknown): boolean {
  return (al_bool((pt === null)) || (al_equal(pt, 0n) || al_equal(pt, "bool")));
}

/** Removes existing occurrences of `pt` from a tail frame's pending return-type list for move-to-front dedup. */
export function xaePtRemove(pt: unknown, xs: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(pt, head(xs))) {
    return xaePtRemove(pt, tail(xs), acc);
  } else {
    return xaePtRemove(pt, tail(xs), cons(head(xs), acc));
  }
}

/**
 * Typed return with tail-call preservation using explicit unboxed depth `d` so self-tail loops avoid genv copies,
 * moving each tail return type to the front (deduplicated) to preserve exact inner-to-outer error ordering.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalSeqRtD(body: unknown, lenv: unknown, cgenv: unknown, rt: unknown, cname: unknown, d: bigint): unknown {
  const cur = al_at(cgenv, 10n);
  if (((!(cur === null)) && (head(cur) === d))) {
    const ps = tail(cur);
    const g1 = (
      (pairp(ps) && (al_eq(rt, head(ps)) || al_equal(rt, head(ps))))
        ? cgenv
        : xaeGenvWithChk(cgenv, cons(d, cons(rt, xaePtRemove(rt, ps, null))))
    );
    if ((pairp(body) && (tail(body) === null))) {
      return xaeEvalRawD(head(body), lenv, g1, d);
    } else {
      return xaeEvalSeqD(body, lenv, g1, d);
    }
  } else if (al_truthy(xaeDepthLimitM(d, cgenv))) {
    return xaeRaise("Maximum recursion depth exceeded");
  } else {
    const nd = al_wrap((d + 1n));
    const g1 = xaeGenvWithChk(cgenv, cons(nd, [rt]));
    const [res, ng] = (
  (pairp(body) && (tail(body) === null))
    ? xaeEvalRawD(head(body), lenv, g1, nd)
    : xaeEvalSeqD(body, lenv, g1, nd)
);
    const pendPair = al_at(ng, 10n);
    const pend = ((pairp(pendPair) && (head(pendPair) === nd)) ? tail(pendPair) : [rt]);
    const ng1 = (al_eq(ng, g1) ? cgenv : xaeGenvWithChk(ng, cur));
    const res1 = (
      (pairp(pend) && (tail(pend) === null) && al_eq(head(pend), 1n) && al_truthy(fixnump(res)))
        ? res
        : xaeCheckRets(pend, res, al_at(ng1, 5n), cname)
    );
    return [res1, ng1];
  }
}

/**
 * Normalizes a `&rest` binder's annotation to the packed-list runtime descriptor: `0` when unannotated and
 * gradual, else `"list"`. Elements are not checked one by one: a non-rest `(list T)` parameter is guarded
 * the same way in both engines, so checking rest elements here would make `alien-eval` reject gradual
 * programs that compile and run. The annotation is still expanded so an invalid one is rejected.
 */
export function xaeNormRestPtype(rp: unknown, tpset: unknown, smap: unknown): unknown {
  if ((pairp(rp) && pairp(tail(rp)))) {
    const _et = xaeExpandType(head(tail(rp)), smap, tpset, new Map(), new Map());
    return "list";
  } else {
    return 0n;
  }
}

/**
 * Extracts normalized runtime type descriptors for each parameter in a function signature, mapping a &rest binder's
 * annotation onto the packed-list slot so descriptors stay aligned with the parsed binder names.
 */
export function xaeParamsPtypes(xs: unknown, tpset: unknown, smap: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeRestMarkerP(head(xs)))) {
    if (pairp(tail(xs))) {
      return [xaeNormRestPtype(head(tail(xs)), tpset, smap)];
    } else {
      return null;
    }
  } else {
    return cons(
      (
        (pairp(head(xs)) && pairp(tail(head(xs))))
          ? xaeNormType(head(tail(head(xs))), tpset, smap)
          : 0n
      ),
      xaeParamsPtypes(tail(xs), tpset, smap)
    );
  }
}

/** Checks whether every parameter type descriptor is untyped (0) so call-time type checks can be skipped. */
export function xaeAllTrivialP(pts: readonly unknown[]): boolean {
  return xaeListAllP(
    ((pt) => {
      return al_equal(pt, 0n);
    }),
    pts
  );
}

/** Heuristic distinguishing a single typed struct field (f T) from a list of untyped field names. */
export function xaeFieldTexprP(texpr: unknown, tpset: unknown, smap: unknown): unknown {
  if (al_truthy(xaeKnownTypeSymP(texpr))) {
    return true;
  } else if (al_truthy(xaeSymBangP(texpr))) {
    xaeCheckBangType(texpr);
    return true;
  } else if (symbolp(texpr)) {
    const low = stringDowncase(al_str(texpr));
    return (
      al_bool((stringFind(low, "/", 0n) >= 0n)) ||
      (
        al_bool(tpset.has(low)) ||
        (
          al_bool((!((smap.get(texpr) ?? null) === null))) ||
          (
            al_bool((!((smap.get(stringToSymbol(low)) ?? null) === null))) ||
            al_bool((!((smap.get(stringToSymbol(("__typ_decl:" + low))) ?? null) === null)))
          )
        )
      )
    );
  } else if ((pairp(texpr) && (xaeProperListLenLoop(texpr, 0n) >= 0n) && symbolp(head(texpr)))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
 * excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
 */
export function xaePromotableBuiltinP(sp: unknown): boolean {
  return (
    al_truthy(xaeAtomicTypeSymP(sp))
      ? (() => {
        const s = stringDowncase(al_str(sp));
        return (
          al_bool((!(al_equal(s, "t")))) &&
          (al_bool((!(al_equal(s, "nil")))) && al_bool((!(al_equal(s, "_")))))
        );
      })()
      : null
  );
}

/**
 * Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type (struct, data, newtype, or
 * type alias), an in-scope value generic type parameter, or a nullary builtin value type to `(<low> <Type>)`,
 * preserving any improper tail verbatim so malformed field lists stay rejected by `xae-validate-fields`.
 */
export function xaeRewriteFieldsTypePromote(fields: unknown, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else if ((!pairp(fields))) {
    return xaeRevOnto(acc, fields);
  } else {
    const sp = head(fields);
    const bare = (symbolp(sp) && (al_bool((!(sp === null))) && al_bool((!(al_eq(sp, true))))));
    if ((bare === null)) {
      return xaeRewriteFieldsTypePromote(tail(fields), smap, tpset, cons(sp, acc));
    } else {
      const fnm = stringDowncase(al_str(sp));
      const ar = xaeLookupTdeclArity(fnm, smap);
      const prom = ((!(ar === null)) ? al_bool((ar === 0n)) : ((tpset.has(fnm) && (al_len(fnm) > 0n) && (!(al_at(fnm, 0n) === 33n))) ? true : xaePromotableBuiltinP(sp)));
      return xaeRewriteFieldsTypePromote(tail(fields), smap, tpset, cons((al_truthy(prom) ? [stringToSymbol(fnm), sp] : sp), acc));
    }
  }
}

/** Auto-promotes bare-symbol field specs across every ADT variant list in `vs`, preserving improper tails. */
export function xaePromoteDataVariants(vs: unknown, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else if ((!pairp(vs))) {
    return xaeRevOnto(acc, vs);
  } else if (pairp(head(vs))) {
    return xaePromoteDataVariants(tail(vs), smap, tpset, cons(cons(head(head(vs)), xaeRewriteFieldsTypePromote(tail(head(vs)), smap, tpset, null)), acc));
  } else {
    return xaePromoteDataVariants(tail(vs), smap, tpset, cons(head(vs), acc));
  }
}

/**
 * Normalizes both (struct S (f1 f2)) and (struct S f1 f2) field-list syntaxes into a uniform field list,
 * auto-promoting bare 0-arity declared/builtin/type-param field specs to typed `(name Type)` pairs.
 */
export function xaeDefstructRawFields(r2: unknown, tpset: unknown, smap: unknown): unknown {
  const raw = ((!pairp(r2)) ? r2 : (al_truthy(xaeT21aCarrierR2P(r2)) ? xaeT21aUnwrapCarrierR2(r2) : (((tail(r2) === null) && ((head(r2) === null) || pairp(head(r2)))) ? (() => {
    const f0 = head(r2);
    if ((f0 === null)) {
      return null;
    } else if ((symbolp(head(f0)) &&
      pairp(tail(f0)) &&
      (tail(tail(f0)) === null) &&
      al_truthy(xaeFieldTexprP(head(tail(f0)), tpset, smap)))) {
      return [f0];
    } else {
      return f0;
    }
  })() : r2)));
  return xaeRewriteFieldsTypePromote(raw, smap, tpset, null);
}

/** Extracts normalized runtime type descriptors for each declared struct or ADT variant field. */
export function xaeFieldPts(rawFields: unknown, tpset: unknown, smap: unknown): unknown {
  if (pairp(rawFields)) {
    return cons(
      (
        (pairp(head(rawFields)) && pairp(tail(head(rawFields))))
          ? xaeNormType(head(tail(head(rawFields))), tpset, smap)
          : 0n
      ),
      xaeFieldPts(tail(rawFields), tpset, smap)
    );
  } else {
    return null;
  }
}

/** Detects unboxed all-i64 structs (1..6 fields, non-generic) whose fields accept full 64-bit raw i64s in AOT. */
export function xaeAllI64PtsP(pts: readonly unknown[]): boolean {
  return xaeListAllP(
    ((pt) => {
      return al_equal(pt, 1n);
    }),
    pts
  );
}

/** Detects unboxed all-f64 structs (1..6 fields, non-generic) matching AOT's xa-raw-f64-struct-p. */
export function xaeAllF64PtsP(pts: readonly unknown[]): boolean {
  return xaeListAllP(
    ((pt) => {
      return al_equal(pt, "f64");
    }),
    pts
  );
}

/** Replaces fixnum-i64 descriptors with "i64raw" descriptors for unboxed all-i64 struct constructors and updaters. */
export function xaeRawI64Pts(pts: readonly unknown[]): XaeStrList {
  return xaeListMapAcc(
    ((_p) => {
      return "i64raw";
    }),
    pts,
    null
  );
}

/** Returns nil when all parameter descriptors are trivial so closures omit unnecessary runtime type checks. */
export function xaeOptPts(pts: readonly unknown[]): readonly unknown[] {
  if (al_truthy(xaeAllTrivialP(pts))) {
    return null;
  } else {
    return pts;
  }
}

/** Extracts lowercase symbol strings from a generic struct/data tparam list without raising on malformed items. */
export function xaeCollectSymStrs(xs: unknown, acc: XaeStrList): XaeStrList {
  if ((!pairp(xs))) {
    return acc;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaeCollectSymStrs(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  } else {
    return xaeCollectSymStrs(tail(xs), acc);
  }
}

/** Keeps only value type-parameter strings (excluding `!e` effect parameters) for the implicit `__all_tparams` scope. */
export function xaeFilterValTparams(tps: XaeStrList, acc: XaeStrList): XaeStrList {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    return xaeFilterValTparams(tail(tps), (al_truthy(xaeTparamIsEffP(head(tps))) ? acc : cons(head(tps), acc)));
  }
}

/** Records generic struct/data value type-parameter strings in smap under '__all_tparams (matching the compiler's implicit scope). */
export function xaeSmapAddAllTparams(smap: XaeSymMap, tps: XaeStrList): XaeSymMap {
  const vtps = xaeFilterValTparams(tps, null);
  if ((vtps === null)) {
    return smap;
  } else {
    const cur = al_map_get_or(smap, sym("__all_tparams"), new Map());
    return mapPut(smap, sym("__all_tparams"), xaeTparamSet(vtps, cur));
  }
}

/**
 * The implicit type-parameter scope of a definition without a generic header: every generic struct and ADT parameter
 * (`__all_tparams`). A name the program also declares as a nullary type (struct, ADT, newtype or alias) keeps its
 * declared meaning outside its own header in type-name positions, as in the compiler (`xa-all-tparams-type-p`), so it
 * stays in scope only as a vector length or record row variable, under its `xae-lr-key`.
 */
export function xaeImplicitTpset(smap: XaeSymMap): XaeStrSet {
  const all = al_map_get_or(smap, sym("__all_tparams"), new Map());
  return xaeImplicitTpsetLoop(mapKeys(all), smap, all);
}

/** Moves each name of `ks` that `smap` declares as a nullary type from `acc` to its `xae-lr-key`. */
export function xaeImplicitTpsetLoop(ks: unknown, smap: XaeSymMap, acc: XaeStrSet): XaeStrSet {
  if ((ks === null)) {
    return acc;
  } else if (al_equal((smap.get(stringToSymbol(("__typ_decl:" + head(ks)))) ?? null), 0n)) {
    return xaeImplicitTpsetLoop(tail(ks), smap, mapPut(mapDel(acc, head(ks)), xaeLrKey(head(ks)), true));
  } else {
    return xaeImplicitTpsetLoop(tail(ks), smap, acc);
  }
}

/**
 * `tpset` key of an implicit parameter that a declared nullary type shadows in type-name positions
 * (`xae-implicit-tpset`); no type name can spell it, and only the length and row variable checks read it.
 */
export function xaeLrKey(nm: string): string {
  return (" lr:" + nm);
}

/**
 * True when `nm` is in scope under `tpset` as a vector length or record row variable: a header or implicit
 * parameter, including one a declared nullary type shadows in type-name positions.
 */
export function xaeLrTpP(tpset: unknown, nm: string): boolean {
  return (al_bool(tpset.has(nm)) || al_bool(tpset.has(xaeLrKey(nm))));
}

/** Builds a lookup set map from a list of keys to erase generic type parameters during normalization. */
export function xaeTparamSet<K>(tps: readonly K[], acc: ReadonlyMap<K, boolean>): ReadonlyMap<K, boolean> {
  if ((tps === null)) {
    return acc;
  } else {
    return xaeTparamSet(tail(tps), mapPut(acc, head(tps), true));
  }
}

/**
 * Rejects top-level definitions and struct/data-generated bindings that would hijack private stdlib twins or the
 * `__xat_` namespace the monomorphizer reserves for impl helpers and specializations: like the compiler, any name
 * containing `__xat_` is refused (specialization names `<fn>__xat_<type>` included) with its diagnostic.
 */
export function xaeChkReservedName(nm: string): boolean {
  const low = stringDowncase(al_str(nm));
  if ((stringFind(low, "__xat_", 0n) >= 0n)) {
    return xaeRaise(("Trait error: forbidden internal compiler name " + low + ": the __xat_ prefix is reserved for trait lowering"));
  } else {
    switch (stringToSymbol(low)) {
      case sym("xa-pvec-ok-p"):
      case sym("xa-pvec-len"):
      case sym("xa-pvec-ref"):
      case sym("xa-std-parse-lisp-try"):
      {
        return xaeRaise(("Reserved internal name: " + al_str(nm)));
      }
      default:
      {
        return true;
      }
    }
  }
}

/**
 * Defines typed struct-field accessor (S-f) and functional updater (S-with-f) closures in global scope;
 * `fupds` carries each field's declared refinement invariants, rewritten onto the updater's `__xa_snv` parameter, and
 * `tsc` is the generic struct's type scope those invariants are checked under (`xae-t12-tscope`).
 */
export function xaeDefstructFieldsLoop(nstr: unknown, fields: unknown, idx: unknown, genv: unknown, pts: unknown, cpts: unknown, rawi64: unknown, fupds: unknown, tsc: unknown): unknown {
  if ((fields === null)) {
    return genv;
  } else {
    const fstr = al_str(head(fields));
    const accsym = stringToSymbol((nstr + "-" + fstr));
    const updsym = stringToSymbol((nstr + "-with-" + fstr));
    const _ra = xaeChkReservedName(accsym);
    const _ru = xaeChkReservedName(updsym);
    const stpt = xaeStructPt(nstr);
    const g1 = xaeEnvDefineGlobal(
      accsym,
      xaeMakeCloT(
        [sym("v")],
        [[sym("__xae_b_vec-ref"), sym("v"), idx]],
        null,
        genv,
        al_str(accsym),
        null,
        null,
        null,
        [stpt],
        (al_truthy(rawi64) ? "i64raw" : head(pts))
      ),
      genv
    );
    const g2 = xaeEnvDefineGlobal(
      updsym,
      xaeMakeCloT(
        [sym("__xa_sv"), sym("__xa_snv")],
        [[sym("__xae_b_vec-set"), sym("__xa_sv"), idx, sym("__xa_snv")]],
        tsc,
        g1,
        al_str(updsym),
        (pairp(fupds) ? head(fupds) : null),
        null,
        null,
        [stpt, head(cpts)],
        null
      ),
      g1
    );
    return xaeDefstructFieldsLoop(nstr, tail(fields), al_wrap((idx + 1n)), g2, tail(pts), tail(cpts), rawi64, (pairp(fupds) ? tail(fupds) : null), tsc);
  }
}

/**
 * Mirrors the compiler's xa-mac-validate-fields with identical messages: every struct/variant field spec is a bare
 * symbol or a 2-element proper (field type) list with a symbol name, and field names are unique case-insensitively.
 */
export function xaeValidateFields(fields: unknown, pfx: string, ctx: string, seen: XaeStrSet): boolean {
  if ((fields === null)) {
    return true;
  } else if ((!pairp(fields))) {
    return xaeRaise((pfx + ": malformed field list in " + ctx));
  } else {
    const sp = head(fields);
    if ((!(symbolp(sp) ||
      (pairp(sp) && symbolp(head(sp)) && pairp(tail(sp)) && (tail(tail(sp)) === null))))) {
      return xaeRaise((pfx + ": invalid field specification in " + ctx));
    } else {
      const fnm = stringDowncase(al_str((pairp(sp) ? head(sp) : sp)));
      if (seen.has(fnm)) {
        return xaeRaise((pfx + ": duplicate field name " + fnm + " in " + ctx));
      } else {
        return xaeValidateFields(tail(fields), pfx, ctx, mapPut(seen, fnm, true));
      }
    }
  }
}

/**
 * Mirrors the compiler's struct header checks: a struct may reuse neither an evaluated data type's name nor an earlier
 * struct's (the `__typ_decl:` prescan entries exist for every declaration, so evaluation-only markers are used).
 */
export function xaeChkStructRedecl(nstr: string, smap: unknown): boolean {
  if ((!((smap.get(stringToSymbol(("__dtype:" + nstr))) ?? null) === null))) {
    return xaeRaise(("Struct error: type " + nstr + " conflicts with existing data type"));
  } else if ((!((smap.get(stringToSymbol(("__stype:" + nstr))) ?? null) === null))) {
    return xaeRaise(("Struct error: duplicate struct type " + nstr));
  } else {
    return true;
  }
}

/** Evaluates (struct/defstruct ...), registering metadata and binding constructor, predicate, accessors, and updaters. */
export function xaeEvalDefstruct(args: unknown, genv: unknown): unknown {
  if ((!pairp(args))) {
    return xaeRaise("defstruct requires struct name");
  } else if (al_truthy(xaeT21aCarrierArgsP(args))) {
    return xaeT21aEvalNewtype(args, genv);
  } else {
    const hinfo = xaeParseTypeHdr(head(args), "Struct error");
    const nstr = al_at(hinfo, 0n);
    const _dchk = xaeChkStructRedecl(nstr, xaeGenvStructs(genv));
    const _pchk = (al_truthy(xaeProperListP(args)) ? true : xaeRaise("Struct error: malformed struct form"));
    const ntparams = al_at(hinfo, 1n);
    const tparams = al_at(hinfo, 2n);
    const tpset = xaeTparamSet(tparams, new Map());
    const sname = stringToSymbol(nstr);
    const smap = xaeGenvStructs(genv);
    const smap0 = xaeSmapAddAllTparams(mapPut(mapPut(smap, stringToSymbol(("__typ_decl:" + nstr)), ntparams), stringToSymbol(("__typ_params:" + nstr)), tparams), tparams);
    const r2 = tail(args);
    const rawFields = xaeDefstructRawFields(r2, tpset, smap0);
    const _fchk = xaeValidateFields(rawFields, "Struct error", nstr, new Map());
    const fields = xaeStripParamTypes(rawFields, "defstruct", smap0, tpset);
    const nf = xaeProperListLenLoop(fields, 0n);
    const pts = xaeFieldPts(rawFields, tpset, smap0);
    const freqs = xaeT12FieldReqs(rawFields, fields, smap0, tpset);
    const fupds = xaeT12FieldUpdReqs(rawFields, smap0, tpset);
    const rawi64 = ((ntparams === 0n) ? ((nf >= 1n) ? ((nf <= 6n) ? xaeAllI64PtsP(pts) : null) : null) : null);
    const rawf64 = ((ntparams === 0n) ? ((nf >= 1n) ? ((nf <= 6n) ? xaeAllF64PtsP(pts) : null) : null) : null);
    const cpts = (al_truthy(rawi64) ? xaeRawI64Pts(pts) : pts);
    const tag = stringToSymbol(("__struct_" + nstr));
    const rawKind = (al_truthy(rawi64) ? sym("raw-i64") : (al_truthy(rawf64) ? sym("raw-f64") : null));
    const mp = xaeSplitModPrefix(nstr);
    const mksym = stringToSymbol((head(mp) + "make-" + tail(mp)));
    const predsym = stringToSymbol((nstr + "-p"));
    const _rm = xaeChkReservedName(mksym);
    const _rp = xaeChkReservedName(predsym);
    const smap1a = mapPut(mapPut(mapPut(smap0, sname, cons(tag, nf)), stringToSymbol(("__raw_tag:" + al_str(tag))), rawKind), stringToSymbol(("__stype:" + nstr)), true);
    const smap1 = (
      (ntparams === 0n)
        ? smap1a
        : xaeEvarRegister(
          mapPut(smap1a, stringToSymbol(("__gslots:" + nstr)), [sym("struct"), xaeGslotDescs(rawFields, tparams, null)]),
          nstr,
          tparams,
          xaeFieldTypes(rawFields, null)
        )
    );
    const g1 = (() => {
      const g0 = xaeGenvWithStructs(genv, smap1);
      if ((rawKind === null)) {
        return g0;
      } else {
        return mapPut(g0, 17n, null);
      }
    })();
    const g2 = xaeEnvDefineGlobal(
      mksym,
      (
        (rawKind === null)
          ? xaeMakeCloT(
            fields,
            [cons(sym("__xae_b_vec"), cons([sym("quote"), tag], fields))],
            xaeT12Tscope(tpset),
            g1,
            al_str(mksym),
            freqs,
            null,
            null,
            xaeOptPts(cpts),
            null
          )
          : xaeMakeRawCtor(fields, tag, rawKind, xaeOptPts(cpts), g1, al_str(mksym), freqs)
      ),
      g1
    );
    const g3 = xaeEnvDefineGlobal(
      predsym,
      xaeMakeClo(
        [sym("v")],
        [
          (al_eq(rawKind, sym("raw-f64")) ? [sym("__xae_b_raw-f64-struct-p"), sym("v"), nf, [sym("quote"), tag]] : (al_eq(rawKind, sym("raw-i64")) ? [sym("__xae_b_raw-i64-struct-p"), sym("v"), nf, [sym("quote"), tag]] : [
            sym("and"),
            [sym("__xae_b_plain-vec-p"), sym("v")],
            [
              sym("and"),
              [sym("__xae_b_fx="), [sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1n))],
              [sym("__xae_b_eq"), [sym("__xae_b_vec-ref"), sym("v"), 0n], [sym("quote"), tag]]
            ]
          ]))
        ],
        null,
        g2,
        al_str(predsym)
      ),
      g2
    );
    const g4 = xaeDefstructFieldsLoop(nstr, fields, 1n, g3, pts, cpts, rawi64, fupds, xaeT12Tscope(tpset));
    return [sname, g4];
  }
}

/** Index of a string in a list of strings, or -1. */
export function xaeStrIndex(s: string, xs: unknown, i: bigint): bigint {
  if ((!pairp(xs))) {
    return -1n;
  } else if (al_equal(head(xs), s)) {
    return i;
  } else {
    return xaeStrIndex(s, tail(xs), al_wrap((i + 1n)));
  }
}

/**
 * Slot descriptor of one generic struct/variant field for parameterized-impl element checks: the header index k of a
 * bare type parameter; (list . d) / (vec . d) / (pvec . d) / (map . d) for an element (map: value) of descriptor d;
 * (opt . d) for `(? T)`; (pair d1 . d2); (tup d ...); or -1 for a field no constraint reaches. A `(fn ...)` field
 * holds no inspectable element, so it is deliberately -1 (as are unions and nested user types).
 */
export function xaeGslotDesc(texpr: unknown, tparams: unknown): unknown {
  if ((symbolp(texpr) && (!(texpr === null)))) {
    return xaeStrIndex(stringDowncase(al_str(texpr)), tparams, 0n);
  } else if ((pairp(texpr) &&
    al_truthy(xaeProperListP(texpr)) &&
    symbolp(head(texpr)) &&
    (!(head(texpr) === null)))) {
    const h = xaeUnbangTypeStr(head(texpr));
    const as = tail(texpr);
    if (((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) && pairp(as))) {
      return xaeGslotWrap(stringToSymbol(h), xaeGslotDesc(head(as), tparams));
    } else if ((al_equal(h, "map") && pairp(as) && pairp(tail(as)))) {
      return xaeGslotWrap(sym("map"), xaeGslotDesc(head(tail(as)), tparams));
    } else if ((al_equal(h, "?") && pairp(as))) {
      return xaeGslotWrap(sym("opt"), xaeGslotDesc(head(as), tparams));
    } else if ((al_equal(h, "pair") && pairp(as) && pairp(tail(as)))) {
      const d1 = xaeGslotDesc(head(as), tparams);
      const d2 = xaeGslotDesc(head(tail(as)), tparams);
      if ((al_equal(d1, -1n) && al_equal(d2, -1n))) {
        return -1n;
      } else {
        return cons(sym("pair"), cons(d1, d2));
      }
    } else if (al_equal(h, "tuple")) {
      const ds = xaeGslotDescsOf(as, tparams, null);
      if (al_truthy(xaeListAllP(
        ((d) => {
          return al_equal(d, -1n);
        }),
        ds
      ))) {
        return -1n;
      } else {
        return cons(sym("tup"), ds);
      }
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/** Wraps an element descriptor in a container descriptor, or -1 when the element is unconstrained. */
export function xaeGslotWrap(kind: string, d: unknown): unknown {
  if (al_equal(d, -1n)) {
    return -1n;
  } else {
    return cons(kind, d);
  }
}

/** Descriptors of a list of type expressions. */
export function xaeGslotDescsOf(ts: unknown, tparams: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return reverse(acc);
  } else {
    return xaeGslotDescsOf(tail(ts), tparams, cons(xaeGslotDesc(head(ts), tparams), acc));
  }
}

/** Slot descriptors of every declared field in order (an untyped field gets -1). */
export function xaeGslotDescs(fields: unknown, tparams: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    return xaeGslotDescs(tail(fields), tparams, cons(
      (
        (pairp(head(fields)) && pairp(tail(head(fields))))
          ? xaeGslotDesc(head(tail(head(fields))), tparams)
          : -1n
      ),
      acc
    ));
  }
}

/** Per-variant slot descriptors of a generic data declaration, in variant (tag) order. */
export function xaeGslotVariants(vs: unknown, tparams: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return reverse(acc);
  } else {
    return xaeGslotVariants(tail(vs), tparams, cons((pairp(head(vs)) ? xaeGslotDescs(tail(head(vs)), tparams, null) : null), acc));
  }
}

/** Computes the polynomial rolling hash over an ADT type name matching the compiler's variant tag base. */
export function xaeDataHashLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaeDataHashLoop(s, al_wrap((i + 1n)), n, al_mod(((acc * 31n) + al_at(s, i)), 100000n));
  }
}

/**
 * Allocates an ADT base tag exactly like the compiler's xa-data-alloc-base-loop: the slot 1000 + 64 * hash, linearly
 * probing to the next slot when an earlier data type owns it, so colliding names evaluate with the compiled tags.
 */
export function xaeDataAllocBaseLoop(h: unknown, cnt: unknown, smap: unknown): unknown {
  if ((cnt >= 100000n)) {
    return xaeRaise("Data error: exhausted ADT tag space");
  } else {
    const base = (1000n + (h * 64n));
    if (((smap.get(stringToSymbol(("__data_base:" + al_str(base)))) ?? null) === null)) {
      return base;
    } else {
      return xaeDataAllocBaseLoop(al_mod((h + 1n), 100000n), al_wrap((cnt + 1n)), smap);
    }
  }
}

/**
 * Derives an ADT's deterministic integer base tag (1000 + hash*64, reserving a 64-tag slot per type) in declaration
 * order against the data types already evaluated in `smap`.
 */
export function xaeDataBaseTag(tlow: unknown, smap: unknown): unknown {
  return xaeDataAllocBaseLoop(xaeDataHashLoop(tlow, 0n, al_len(tlow), 7n), 0n, smap);
}

/** Defines variant-checked field accessor closures (V-f) for one ADT variant in global scope. */
export function xaeDataFieldsLoop(vlow: unknown, fields: unknown, idx: unknown, nf: unknown, vtag: unknown, genv: unknown, pts: unknown, tpt: unknown): unknown {
  if ((fields === null)) {
    return genv;
  } else {
    const fstr = stringDowncase(al_str(head(fields)));
    const accsym = stringToSymbol((vlow + "-" + fstr));
    const _ra = xaeChkReservedName(accsym);
    const chk = [
      sym("and"),
      [sym("__xae_b_vecp"), sym("v")],
      [
        sym("and"),
        [sym("__xae_b_fx="), [sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1n))],
        [sym("__xae_b_eq"), [sym("__xae_b_vec-ref"), sym("v"), 0n], vtag]
      ]
    ];
    const body = [
      sym("if"),
      chk,
      [sym("__xae_b_vec-ref"), sym("v"), idx],
      [sym("__xa_b_error"), ("ADT accessor tag mismatch: " + vlow + "-" + fstr)]
    ];
    const g1 = xaeEnvDefineGlobal(
      accsym,
      xaeMakeCloT([sym("v")], [body], null, genv, al_str(accsym), null, null, null, [tpt], head(pts)),
      genv
    );
    return xaeDataFieldsLoop(vlow, tail(fields), al_wrap((idx + 1n)), nf, vtag, g1, tail(pts), tpt);
  }
}

/**
 * Mirrors the compiler's per-variant `data` checks in declaration order (malformed variant list, 64-variant cap, variant
 * spec shape, reserved nil/t/_ names, field specs) with identical messages, before duplicate-variant checks.
 */
export function xaeDataPrecheckLoop(tstr: string, variants: unknown, k: bigint): boolean {
  if ((variants === null)) {
    return true;
  } else if ((!pairp(variants))) {
    return xaeRaise(("Data error: malformed data declaration in " + tstr));
  } else if ((k >= 64n)) {
    return xaeRaise(("Data error: too many variants (max 64) in " + tstr));
  } else {
    const v = head(variants);
    if ((!(symbolp(v) || (pairp(v) && al_truthy(xaeProperListP(v)) && symbolp(head(v)))))) {
      return xaeRaise(("Data error: invalid variant spec in " + tstr));
    } else {
      const vlow = stringDowncase(al_str((symbolp(v) ? v : head(v))));
      if ((al_equal(vlow, "nil") ||
        al_equal(vlow, "t") ||
        al_equal(vlow, "_") ||
        al_equal(vlow, "record") ||
        al_equal(vlow, ":"))) {
        return xaeRaise(("Data error: reserved variant name " + vlow));
      } else {
        xaeValidateFields((pairp(v) ? tail(v) : null), "Data error", (tstr + "/" + vlow), new Map());
        return xaeDataPrecheckLoop(tstr, tail(variants), al_wrap((k + 1n)));
      }
    }
  }
}

/** Validates ADT variant declarations up front (max 64 variants, unique names, valid field types) before mutating genv. */
export function xaeDataValidateLoop(tstr: unknown, variants: unknown, k: unknown, smap: unknown, seen: unknown, acc: unknown, tpset: unknown): unknown {
  if ((variants === null)) {
    return reverse(acc);
  } else if ((!pairp(variants))) {
    return xaeRaise("data: malformed variant list");
  } else if ((k >= 64n)) {
    return xaeRaise(("Data error: too many variants (max 64) in " + tstr));
  } else {
    const v = head(variants);
    if ((!(symbolp(v) || (pairp(v) && symbolp(head(v)))))) {
      return xaeRaise(("data: malformed variant " + xaeFormatSexp(v)));
    } else {
      const vsymRaw = (symbolp(v) ? v : head(v));
      const vlow = stringDowncase(al_str(vsymRaw));
      const vsym = stringToSymbol(vlow);
      if ((seen.has(vlow) || (!((smap.get(stringToSymbol(("__dvar:" + vlow))) ?? null) === null)))) {
        return xaeRaise(("Data error: duplicate variant name " + vlow));
      } else {
        const rawFields = (pairp(v) ? tail(v) : null);
        const fields = xaeStripParamTypes(rawFields, "data", smap, tpset);
        return xaeDataValidateLoop(tstr, tail(variants), al_wrap((k + 1n)), smap, mapPut(seen, vlow, true), cons(
          [vsym, fields, xaeFieldPts(rawFields, tpset, smap), xaeT12FieldReqs(rawFields, fields, smap, tpset)],
          acc
        ), tpset);
      }
    }
  }
}

/**
 * Registers each validated ADT variant tag and defines its constructor, variant predicate, and field accessors; `tsc`
 * is the generic ADT's type scope its constructors check field invariants under (`xae-t12-tscope`).
 */
export function xaeDataCommitLoop(vspecs: unknown, baseTag: unknown, k: unknown, genv: unknown, aritiesRev: unknown, tpt: unknown, tsc: unknown): unknown {
  if ((vspecs === null)) {
    return [reverse(aritiesRev), genv];
  } else {
    const spec = head(vspecs);
    const vsymRaw = al_at(spec, 0n);
    const vlow = stringDowncase(al_str(vsymRaw));
    const vsym = stringToSymbol(vlow);
    const fields = al_at(spec, 1n);
    const fpts = al_at(spec, 2n);
    const nf = xaeProperListLenLoop(fields, 0n);
    const vtag = (baseTag + k);
    const vpredsym = stringToSymbol((vlow + "-p"));
    const _rv = xaeChkReservedName(vsym);
    const _rp = xaeChkReservedName(vpredsym);
    const g1 = xaeGenvWithStructs(
      genv,
      mapPut(mapPut(xaeGenvStructs(genv), stringToSymbol(("__dvar:" + vlow)), cons(vtag, nf)), stringToSymbol(("__dvar_dt:" + vlow)), head(tpt))
    );
    const ctorBody = ((nf === 0n) ? [vtag] : cons(sym("__xae_b_vec"), cons(vtag, fields)));
    const g2 = xaeEnvDefineGlobal(
      vsym,
      xaeMakeCloT(fields, [ctorBody], tsc, g1, vlow, al_at(spec, 3n), null, null, xaeOptPts(fpts), null),
      g1
    );
    const g3 = xaeEnvDefineGlobal(
      vpredsym,
      xaeMakeClo(
        [sym("v")],
        [
          [
            sym("and"),
            [sym("__xae_b_vecp"), sym("v")],
            [
              sym("and"),
              [sym("__xae_b_fx="), [sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1n))],
              [sym("__xae_b_eq"), [sym("__xae_b_vec-ref"), sym("v"), 0n], vtag]
            ]
          ]
        ],
        null,
        g2,
        al_str(vpredsym)
      ),
      g2
    );
    const g4 = xaeDataFieldsLoop(vlow, fields, 1n, nf, vtag, g3, fpts, tpt);
    return xaeDataCommitLoop(tail(vspecs), baseTag, al_wrap((k + 1n)), g4, cons(nf, aritiesRev), tpt, tsc);
  }
}

/**
 * Evaluates (data ...), rejecting a duplicate type, allocating its tag base as the compiler does, and defining the type
 * predicate plus all variants.
 */
export function xaeEvalData(args: unknown, genv: unknown): unknown {
  if ((!pairp(args))) {
    return xaeRaise("data requires type name");
  } else {
    const hinfo = xaeParseTypeHdr(head(args), "Data error");
    const tlow = al_at(hinfo, 0n);
    const ntparams = al_at(hinfo, 1n);
    const tname = stringToSymbol(tlow);
    const smap = xaeGenvStructs(genv);
    const baseTag = xaeDataBaseTag(tlow, smap);
    const bkey = stringToSymbol(("__data_base:" + al_str(baseTag)));
    const bhit = (smap.get(stringToSymbol(("__dtype:" + tlow))) ?? null);
    if ((!(bhit === null))) {
      return xaeRaise(("Data error: duplicate data type " + tlow));
    } else {
      const _sclash = (
        ((smap.get(stringToSymbol(("__stype:" + tlow))) ?? null) === null)
          ? true
          : xaeRaise(("Data error: type " + tlow + " conflicts with existing struct type"))
      );
      const tpredsym = stringToSymbol((tlow + "-p"));
      const _rtp = xaeChkReservedName(tpredsym);
      const smap0 = xaeSmapAddAllTparams(mapPut(mapPut(smap, stringToSymbol(("__typ_decl:" + tlow)), ntparams), stringToSymbol(("__typ_params:" + tlow)), al_at(hinfo, 2n)), al_at(hinfo, 2n));
      const tpset = xaeTparamSet(al_at(hinfo, 2n), new Map());
      const _vchk = xaeDataPrecheckLoop(tlow, tail(args), 0n);
      const pvars = xaePromoteDataVariants(tail(args), smap0, tpset, null);
      const vspecs = xaeDataValidateLoop(tlow, pvars, 0n, smap0, new Map(), null, tpset);
      const smapd = mapPut(mapPut(smap0, bkey, tlow), stringToSymbol(("__dtype:" + tlow)), cons(baseTag, xaeProperListLenLoop(vspecs, 0n)));
      const g1 = xaeGenvWithStructs(
        genv,
        (
          (ntparams === 0n)
            ? smapd
            : xaeEvarRegister(
              mapPut(smapd, stringToSymbol(("__gslots:" + tlow)), [sym("data"), xaeGslotVariants(pvars, al_at(hinfo, 2n), null)]),
              tlow,
              al_at(hinfo, 2n),
              xaeVariantFieldTypes(pvars, null)
            )
        )
      );
      const [arities, g2] = xaeDataCommitLoop(vspecs, baseTag, 0n, g1, null, xaeStructPt(tlow), xaeT12Tscope(xaeTparamSet(al_at(hinfo, 2n), new Map())));
      const nv = xaeProperListLenLoop(arities, 0n);
      const g3 = (
        (nv === 0n)
          ? xaeEnvDefineGlobal(tpredsym, xaeMakeClo([sym("v")], [null], null, g2, al_str(tpredsym)), g2)
          : xaeEnvDefineGlobal(
            tpredsym,
            xaeMakeClo(
              [sym("v")],
              [
                [
                  sym("and"),
                  [sym("__xae_b_vecp"), sym("v")],
                  [
                    sym("and"),
                    [sym("__xae_b_fx>="), [sym("__xae_b_vec-len"), sym("v")], 1n],
                    [
                      sym("let"),
                      [[sym("tg"), [sym("__xae_b_vec-ref"), sym("v"), 0n]]],
                      [
                        sym("and"),
                        [sym("__xae_b_numberp"), sym("tg")],
                        [
                          sym("and"),
                          [sym("__xae_b_>="), sym("tg"), baseTag],
                          [sym("__xae_b_<"), sym("tg"), al_wrap((baseTag + nv))]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              null,
              g2,
              al_str(tpredsym)
            ),
            g2
          )
      );
      return [tname, g3];
    }
  }
}

/** Evaluates a (type Alias Target) or (type (Alias T ...) Target) declaration as a no-op returning nil after validation. */
export function xaeEvalType(args: unknown, genv: unknown): unknown {
  if ((!(xaeProperListLenLoop(args, 0n) === 2n))) {
    return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
  } else {
    const hinfo = xaeParseTypeAliasHdr(head(args));
    const aname = al_at(hinfo, 0n);
    const ntparams = al_at(hinfo, 1n);
    const tparams = al_at(hinfo, 2n);
    const rhs = head(tail(args));
    const smap = xaeGenvStructs(genv);
    const prev = xaeLookupAlias(aname, smap);
    const decl = xaeLookupTdeclArity(aname, smap);
    if (((!(prev === null)) && al_equal(al_at(prev, 0n), tparams) && al_equal(al_at(prev, 1n), rhs))) {
      return [null, genv];
    } else if ((!(prev === null))) {
      return xaeRaise(("Type error: duplicate type alias " + aname));
    } else if ((!(decl === null))) {
      return xaeRaise(("Type error: duplicate type definition " + aname));
    } else {
      const smap1 = mapPut(mapPut(mapPut(mapPut(smap, sym("__xae_has_alias"), true), stringToSymbol(("__typ_decl:" + aname)), ntparams), stringToSymbol(("__typ_params:" + aname)), tparams), stringToSymbol(("__typ_alias:" + aname)), [tparams, rhs]);
      const _cyc = xaeAliasCheckDfs(aname, new Map(), new Map(), smap1);
      const _val = xaeValidateAndExpandRetType(rhs, smap1, xaeTparamSet(tparams, new Map()), xaeTparamSet(tparams, new Map()));
      return [null, xaeGenvWithStructs(genv, smap1)];
    }
  }
}

/** Substitutes type variables in `submap` and reduces concrete associated-type projections `(Assoc T ...)`. */
export function xaeT15SubstAndProj(texpr: unknown, submap: unknown, ctx: unknown, depth: bigint): unknown {
  if ((depth > 16n)) {
    return texpr;
  } else if ((symbolp(texpr) && (!(texpr === null)))) {
    const low = stringDowncase(al_str(texpr));
    if (submap.has(low)) {
      return (submap.get(low) ?? null);
    } else {
      return texpr;
    }
  } else if ((pairp(texpr) &&
    al_truthy(xaeProperListP(texpr)) &&
    symbolp(head(texpr)) &&
    (!(head(texpr) === null)))) {
    const h = stringDowncase(al_str(head(texpr)));
    if (al_equal(h, "quote")) {
      return texpr;
    } else if (al_truthy(xaeT15RecordHeadP(h))) {
      return cons(head(texpr), xaeT15SubstProjRecArgs(tail(texpr), submap, ctx, depth, null));
    } else if ((!(xaeT15LookupAssoc(h, al_at(ctx, 0n)) === null))) {
      const sargs = xaeT15SubstProjList(tail(texpr), submap, ctx, depth, null);
      const res = xaeT15EvalAssocProj(h, sargs, ctx);
      if ((res === null)) {
        return cons(head(texpr), sargs);
      } else {
        return xaeT15SubstAndProj(res, new Map(), ctx, al_wrap((depth + 1n)));
      }
    } else {
      return cons(head(texpr), xaeT15SubstProjList(tail(texpr), submap, ctx, depth, null));
    }
  } else if (pairp(texpr)) {
    return cons(
      xaeT15SubstAndProj(head(texpr), submap, ctx, depth),
      xaeT15SubstAndProj(tail(texpr), submap, ctx, depth)
    );
  } else {
    return texpr;
  }
}

/** Applies `xae-t15-subst-and-proj` element-wise over a list of type expressions. */
export function xaeT15SubstProjList(xs: unknown, submap: unknown, ctx: unknown, depth: bigint, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT15SubstProjList(tail(xs), submap, ctx, depth, cons(xaeT15SubstAndProj(head(xs), submap, ctx, depth), acc));
  }
}

/** Applies `xae-t15-subst-and-proj` to field types of `(record ...)` / `(!record ...)` while keeping keys and `&open`. */
// local
function xaeT15SubstProjRecArgs(args: unknown, submap: unknown, ctx: unknown, depth: bigint, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    const a = head(args);
    if ((pairp(a) &&
      al_truthy(xaeProperListP(a)) &&
      symbolp(head(a)) &&
      (!(head(a) === null)) &&
      al_truthy(xaeT15KwSymP(stringDowncase(al_str(head(a))))))) {
      const n = xaeProperListLenLoop(a, 0n);
      if ((n === 2n)) {
        return xaeT15SubstProjRecArgs(tail(args), submap, ctx, depth, cons([head(a), xaeT15SubstAndProj(head(tail(a)), submap, ctx, depth)], acc));
      } else if (((n === 3n) &&
        symbolp(head(tail(a))) &&
        al_equal(stringDowncase(al_str(head(tail(a)))), ":opt"))) {
        return xaeT15SubstProjRecArgs(tail(args), submap, ctx, depth, cons([head(a), head(tail(a)), xaeT15SubstAndProj(nth(2n, a), submap, ctx, depth)], acc));
      } else {
        return xaeT15SubstProjRecArgs(tail(args), submap, ctx, depth, cons(a, acc));
      }
    } else {
      return xaeT15SubstProjRecArgs(tail(args), submap, ctx, depth, cons(a, acc));
    }
  }
}

/** Raw surface type of a quoted datum, matching the native monomorphizer (`xa-tr-quote-ty`). */
// local
function xaeT15QuoteRawTy(args: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const q = head(args);
    if ((q === null)) {
      return null;
    } else if (al_eq(q, true)) {
      return sym("bool");
    } else if (stringp(q)) {
      return sym("str");
    } else if (f64p(q)) {
      return sym("f64");
    } else if (numberp(q)) {
      if (al_truthy(xaeFix61p(q))) {
        return sym("i64");
      } else {
        return null;
      }
    } else if (symbolp(q)) {
      return sym("sym");
    } else {
      return null;
    }
  }
}

/** The shared non-nil raw type of every element in `args`, or nil when empty, any element is untyped, or two disagree. */
// local
function xaeT15UniformRawTy(args: unknown, env: unknown, ctx: unknown, first: unknown): unknown {
  if ((!pairp(args))) {
    return first;
  } else {
    const ty = xaeT15InferRawTy(head(args), env, ctx);
    if ((ty === null)) {
      return null;
    } else if ((first === null)) {
      return xaeT15UniformRawTy(tail(args), env, ctx, ty);
    } else if (al_equal(xaeT15TyNormStr(ty), xaeT15TyNormStr(first))) {
      return xaeT15UniformRawTy(tail(args), env, ctx, first);
    } else {
      return null;
    }
  }
}

/** True when every argument in a non-empty list infers the scalar raw type `want`. */
// local
function xaeT15AllRawTyP(args: unknown, env: unknown, ctx: unknown, want: string): boolean {
  if ((!pairp(args))) {
    return true;
  } else {
    const ty = xaeT15InferRawTy(head(args), env, ctx);
    if (((!(ty === null)) && al_equal(xaeT15TyNormStr(ty), want))) {
      return xaeT15AllRawTyP(tail(args), env, ctx, want);
    } else {
      return null;
    }
  }
}

/** Extends raw-type `env` across `let`/`let*`/`par-let` bindings for expression type inference. */
// local
function xaeT15InferLetEnv(bnds: unknown, outer: unknown, cur: unknown, isStar: boolean, ctx: unknown): unknown {
  if ((!pairp(bnds))) {
    return cur;
  } else {
    const b = head(bnds);
    const rhsEnv = (al_truthy(isStar) ? cur : outer);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xaeT15InferLetEnv(tail(bnds), outer, cur, isStar, ctx);
    } else {
      const lhs = head(b);
      const rhs = head(tail(b));
      if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)))) {
        return xaeT15InferLetEnv(tail(bnds), outer, mapPut(cur, stringDowncase(al_str(head(lhs))), head(tail(lhs))), isStar, ctx);
      } else {
        const vn = ((symbolp(lhs) && (!(lhs === null))) ? stringDowncase(al_str(lhs)) : "");
        return xaeT15InferLetEnv(tail(bnds), outer, (al_equal(vn, "") ? cur : mapPut(cur, vn, xaeT15InferRawTy(rhs, rhsEnv, ctx))), isStar, ctx);
      }
    }
  }
}

/** Infers the raw surface type of the last expression in a non-empty sequence. */
// local
function xaeT15InferSeqRawTy(es: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(es))) {
    return null;
  } else if ((tail(es) === null)) {
    return xaeT15InferRawTy(head(es), env, ctx);
  } else {
    return xaeT15InferSeqRawTy(tail(es), env, ctx);
  }
}

/** Extracts raw field types from an ADT variant's `(field Type)` specs for pattern type binding. */
// local
function xaeT15DataVftys(fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else {
    const fld = head(fs);
    return xaeT15DataVftys(tail(fs), cons(((pairp(fld) && pairp(tail(fld))) ? head(tail(fld)) : null), acc));
  }
}

/** Registers ADT variant constructors and field types from plain or generic `(data ...)` forms into `smap`. */
export function xaeT15RegDataForm(f: unknown, smap: unknown): unknown {
  if ((!pairp(tail(f)))) {
    return smap;
  } else {
    const hdr = head(tail(f));
    if ((symbolp(hdr) && (!(hdr === null)))) {
      return xaeT15RegDataVs(tail(tail(f)), stringDowncase(al_str(hdr)), null, smap);
    } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
      const hi = xaeParseTypeHdr(hdr, "Data error");
      return xaeT15RegDataVs(tail(tail(f)), al_at(hi, 0n), al_at(hi, 2n), smap);
    } else {
      return smap;
    }
  }
}

/** Registers each variant of an ADT (plain or generic with type params `tps`) into `smap`. */
// local
function xaeT15RegDataVs(vs: unknown, dn: string, tps: unknown, smap: unknown): unknown {
  if ((!pairp(vs))) {
    return smap;
  } else {
    const v = head(vs);
    const vsym = ((pairp(v) && symbolp(head(v)) && (!(head(v) === null))) ? head(v) : ((symbolp(v) && (!(v === null))) ? v : null));
    const sm2 = (
      (vsym === null)
        ? smap
        : (() => {
          const vn = stringDowncase(al_str(vsym));
          const ftys = (
            pairp(v)
              ? xaeT15DataVftys(xaeRewriteFieldsTypePromote(tail(v), smap, xaeTparamSet(tps, new Map()), null), null)
              : null
          );
          if ((tps === null)) {
            return mapPut(mapPut(smap, stringToSymbol(("__t15_ctor:" + vn)), stringToSymbol(dn)), stringToSymbol(("__t15_vftys:" + vn)), ftys);
          } else {
            return mapPut(smap, stringToSymbol(("__t15_gvftys:" + vn)), [dn, tps, ftys]);
          }
        })()
    );
    return xaeT15RegDataVs(tail(vs), dn, tps, sm2);
  }
}

/** Unwraps an option surface type `(? T)` (expanding non-generic aliases up to 8 hops) to `T`, else nil. */
export function xaeT15UnwrapOptTy(ty: unknown, smap: unknown, d: bigint): unknown {
  if (((ty === null) || (d > 8n))) {
    return null;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const a = xaeLookupAlias(stringDowncase(al_str(ty)), smap);
    if ((vecp(a) && (!(pairp(al_at(a, 0n)))))) {
      return xaeT15UnwrapOptTy(al_at(a, 1n), smap, al_wrap((d + 1n)));
    } else {
      return null;
    }
  } else if ((pairp(ty) &&
    al_truthy(xaeProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_equal(stringDowncase(al_str(head(ty))), "?") &&
    pairp(tail(ty)) &&
    (tail(tail(ty)) === null))) {
    return head(tail(ty));
  } else {
    return null;
  }
}

/** Sequentially binds `if-some`/`when-some` variables in `env` to their declared type or unwrapped `(? T)` element type. */
export function xaeT15BindSomeEnv(spec: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(spec))) {
    return env;
  } else {
    const single = (
      (symbolp(head(spec)) && al_bool((!(head(spec) === null)))) ||
      (
        pairp(head(spec)) &&
        (
          symbolp(head(head(spec))) &&
          (
            pairp(tail(head(spec))) &&
            (
              al_bool((tail(tail(head(spec))) === null)) &&
              (pairp(tail(spec)) && al_bool((tail(tail(spec)) === null)))
            )
          )
        )
      )
    );
    const bs = (al_truthy(single) ? [spec] : spec);
    return xaeT15BindSomeLoop(bs, env, ctx);
  }
}

/** Binds each `(lhs rhs)` entry of an `if-some`/`when-some` binding list into `env`. */
// local
function xaeT15BindSomeLoop(bs: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(bs))) {
    return env;
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xaeT15BindSomeLoop(tail(bs), env, ctx);
    } else {
      const lhs = head(b);
      const rhs = head(tail(b));
      if ((pairp(lhs) && symbolp(head(lhs)) && (!(head(lhs) === null)) && pairp(tail(lhs)))) {
        return xaeT15BindSomeLoop(tail(bs), mapPut(env, stringDowncase(al_str(head(lhs))), head(tail(lhs))), ctx);
      } else if ((symbolp(lhs) && (!(lhs === null)))) {
        const rty = xaeT15InferRawTy(rhs, env, ctx);
        const uty = xaeT15UnwrapOptTy(rty, al_at(ctx, 0n), 0n);
        return xaeT15BindSomeLoop(tail(bs), mapPut(env, stringDowncase(al_str(lhs)), uty), ctx);
      } else {
        return xaeT15BindSomeLoop(tail(bs), env, ctx);
      }
    }
  }
}

/** Instantiates the field types of ADT constructor `hn` against scrutinee type `scr-ty`, or nil when unknown. */
// local
function xaeT15MatchVariantFtys(hn: string, scrTy: unknown, smap: unknown): unknown {
  const plain = (smap.get(stringToSymbol(("__t15_vftys:" + hn))) ?? null);
  if ((!(plain === null))) {
    return plain;
  } else {
    const gv = (smap.get(stringToSymbol(("__t15_gvftys:" + hn))) ?? null);
    if (((gv === null) || (!(pairp(scrTy) && al_truthy(xaeProperListP(scrTy)) && symbolp(head(scrTy)))))) {
      return null;
    } else {
      const tps = al_at(gv, 1n);
      if ((al_equal(stringDowncase(al_str(head(scrTy))), al_at(gv, 0n)) &&
        (xaeProperListLenLoop(tps, 0n) === xaeProperListLenLoop(tail(scrTy), 0n)))) {
        return xaeT15SubstList(al_at(gv, 2n), xaeT21nZip(tps, tail(scrTy), new Map()), null);
      } else {
        return null;
      }
    }
  }
}

/** Maps `xae-t15-subst-many` over a list of raw field type expressions. */
// local
function xaeT15SubstList(ts: unknown, bm: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return reverse(acc);
  } else {
    return xaeT15SubstList(tail(ts), bm, cons(((head(ts) === null) ? null : xaeT15SubstMany(head(ts), bm)), acc));
  }
}

/** Zips sub-patterns `pats` with field types `ftys`, extending `env` with typed pattern bindings. */
// local
function xaeT15BindPatZip(pats: unknown, ftys: unknown, env: unknown, smap: unknown): unknown {
  if (((!pairp(pats)) || (!pairp(ftys)))) {
    return env;
  } else {
    return xaeT15BindPatZip(tail(pats), tail(ftys), xaeT15BindPatTy(head(pats), head(ftys), env, smap), smap);
  }
}

/** Binds every sub-pattern in `pats` against one uniform element type `ety`. */
// local
function xaeT15BindPatAll(pats: unknown, ety: unknown, env: unknown, smap: unknown): unknown {
  if ((!pairp(pats))) {
    return env;
  } else {
    return xaeT15BindPatAll(tail(pats), ety, xaeT15BindPatTy(head(pats), ety, env, smap), smap);
  }
}

/** Binds pattern variables in `pat` against raw scrutinee type `scr-ty` after shadowing outer names. */
export function xaeT15BindPatEnv(pat: unknown, scrTy: unknown, env: unknown, ctx: unknown): unknown {
  const env0 = xaeT15ShadowPatVars(pat, env);
  return xaeT15BindPatTy(pat, scrTy, env0, al_at(ctx, 0n));
}

/** Walks pattern `pat` against `scr-ty`, populating typed variable entries in `env`. */
// local
function xaeT15BindPatTy(pat: unknown, scrTy: unknown, env: unknown, smap: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)))) {
    const s = stringDowncase(al_str(pat));
    if ((al_equal(s, "_") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      ((al_len(s) > 0n) && (al_at(s, 0n) === 58n)) ||
      (!((smap.get(stringToSymbol(("__t15_ctor:" + s))) ?? null) === null)) ||
      (!((smap.get(stringToSymbol(("__dvar:" + s))) ?? null) === null)))) {
      return env;
    } else {
      return mapPut(env, s, scrTy);
    }
  } else if ((!(pairp(pat) && al_truthy(xaeProperListP(pat)) && symbolp(head(pat)) && (!(head(pat) === null))))) {
    return env;
  } else {
    const hn = stringDowncase(al_str(head(pat)));
    const ps = tail(pat);
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "or"))) {
      return env;
    } else if ((al_equal(hn, ":") && pairp(ps) && pairp(tail(ps)))) {
      return xaeT15BindPatTy(head(ps), head(tail(ps)), env, smap);
    } else if ((al_equal(hn, "cons") &&
      pairp(ps) &&
      pairp(tail(ps)) &&
      (tail(tail(ps)) === null) &&
      pairp(scrTy) &&
      al_truthy(xaeProperListP(scrTy)) &&
      symbolp(head(scrTy)))) {
      const sh = stringDowncase(al_str(head(scrTy)));
      if ((al_equal(sh, "pair") && pairp(tail(scrTy)) && pairp(tail(tail(scrTy))))) {
        return xaeT15BindPatTy(head(tail(ps)), nth(2n, scrTy), xaeT15BindPatTy(head(ps), head(tail(scrTy)), env, smap), smap);
      } else if ((al_equal(sh, "list") && pairp(tail(scrTy)))) {
        return xaeT15BindPatTy(head(tail(ps)), scrTy, xaeT15BindPatTy(head(ps), head(tail(scrTy)), env, smap), smap);
      } else {
        return env;
      }
    } else if (((al_equal(hn, "list") || al_equal(hn, "vec")) &&
      pairp(scrTy) &&
      al_truthy(xaeProperListP(scrTy)) &&
      symbolp(head(scrTy)) &&
      pairp(tail(scrTy)))) {
      const sh = stringDowncase(al_str(head(scrTy)));
      if ((al_equal(sh, hn) || (al_equal(hn, "vec") && al_equal(sh, "pvec")))) {
        return xaeT15BindPatAll(ps, head(tail(scrTy)), env, smap);
      } else {
        return env;
      }
    } else {
      const ftys = xaeT15MatchVariantFtys(hn, scrTy, smap);
      if ((!(ftys === null))) {
        return xaeT15BindPatZip(ps, ftys, env, smap);
      } else {
        return env;
      }
    }
  }
}

/** True when `test` is an unshadowed `t` or `else` default `cond` clause test. */
// local
function xaeT15CondDefaultP(test: unknown, env: unknown): boolean {
  return (
    symbolp(test)
      ? (
        (!(test === null))
          ? (() => {
            const s = stringDowncase(al_str(test));
            return ((al_equal(s, "t") || al_equal(s, "else")) && al_bool((!env.has(s))));
          })()
          : null
      )
      : null
  );
}

/** Infers the shared raw surface type of an exhaustive `cond` whose clauses all agree on one non-nil type. */
// local
function xaeT15InferCondRawTy(cls: unknown, env: unknown, ctx: unknown, first: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else {
    const cl = head(cls);
    const rem = tail(cls);
    if ((!(pairp(cl) && al_truthy(xaeProperListP(cl)) && pairp(tail(cl))))) {
      return null;
    } else {
      const ty = xaeT15InferSeqRawTy(tail(cl), env, ctx);
      if ((ty === null)) {
        return null;
      } else if (((!(first === null)) && (!(al_equal(xaeT15TyNormStr(ty), xaeT15TyNormStr(first)))))) {
        return null;
      } else if ((rem === null)) {
        if (al_truthy(xaeT15CondDefaultP(head(cl), env))) {
          return ty;
        } else {
          return null;
        }
      } else {
        return xaeT15InferCondRawTy(rem, env, ctx, ((first === null) ? ty : first));
      }
    }
  }
}

/** Extracts the body expression list of a `match` clause `(pat [:when guard] body...)`. */
// local
function xaeT15MatchClBody(cl: unknown): unknown {
  const rest = tail(cl);
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    (!(head(rest) === null)) &&
    al_equal(stringDowncase(al_str(head(rest))), ":when") &&
    pairp(tail(rest)))) {
    return tail(tail(rest));
  } else {
    return rest;
  }
}

/** Infers the shared raw surface type of a `match` whose clauses all agree on one non-nil type. */
// local
function xaeT15InferMatchRawTy(scrTy: unknown, cls: unknown, env: unknown, ctx: unknown, first: unknown): unknown {
  if ((!pairp(cls))) {
    return first;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaeProperListP(cl)) && pairp(tail(cl))))) {
      return null;
    } else {
      const env2 = xaeT15BindPatEnv(head(cl), scrTy, env, ctx);
      const ty = xaeT15InferSeqRawTy(xaeT15MatchClBody(cl), env2, ctx);
      if ((ty === null)) {
        return null;
      } else if (((!(first === null)) && (!(al_equal(xaeT15TyNormStr(ty), xaeT15TyNormStr(first)))))) {
        return null;
      } else {
        return xaeT15InferMatchRawTy(scrTy, tail(cls), env, ctx, ((first === null) ? ty : first));
      }
    }
  }
}

/** Joins two branch raw surface types when both are non-nil and canonically equal. */
// local
function xaeT15JoinRawTy(t1: unknown, t2: unknown): unknown {
  if (((!(t1 === null)) && (!(t2 === null)) && al_equal(xaeT15TyNormStr(t1), xaeT15TyNormStr(t2)))) {
    return t1;
  } else {
    return null;
  }
}

/** Binds `bind`/`mv-let` variables into `env`, preferring explicit `(x T)` annotations over positional `ptys`. */
// local
function xaeT15InferBindEnv(ps: unknown, ptys: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    const pty = (pairp(ptys) ? head(ptys) : null);
    return xaeT15InferBindEnv(tail(ps), (pairp(ptys) ? tail(ptys) : null), ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? mapPut(env, stringDowncase(al_str(head(p))), (pairp(tail(p)) ? head(tail(p)) : pty)) : ((symbolp(p) && (!(p === null))) ? mapPut(env, stringDowncase(al_str(p)), pty) : env)));
  }
}

/** Infers a conservative raw surface type for a call form, matching the native monomorphizer (no untyped `cons`/`map`/empty `list`). */
// local
function xaeT15InferCallRawTy(h: string, args: unknown, env: unknown, ctx: unknown): unknown {
  if (al_equal(h, "quote")) {
    return xaeT15QuoteRawTy(args);
  } else if ((al_equal(h, "pack-dyn") && pairp(args))) {
    return [sym("dyn"), head(args)];
  } else if (al_equal(h, "__xa_vec_lit")) {
    return sym("vec");
  } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
    if (pairp(args)) {
      return xaeT15InferSeqRawTy(tail(args), xaeT15InferLetEnv(head(args), env, env, al_equal(h, "let*"), ctx), ctx);
    } else {
      return null;
    }
  } else if ((al_equal(h, "bind") || al_equal(h, "mv-let"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      const pty = xaeT15InferRawTy(head(tail(args)), env, ctx);
      const ptys = ((pty === null) ? null : ((pairp(pty) &&
        al_truthy(xaeProperListP(pty)) &&
        symbolp(head(pty)) &&
        al_equal(stringDowncase(al_str(head(pty))), "values")) ? tail(pty) : [pty]));
      const env2 = xaeT15InferBindEnv(head(args), ptys, env);
      return xaeT15InferSeqRawTy(tail(tail(args)), env2, ctx);
    } else {
      return null;
    }
  } else if ((al_equal(h, "progn") || al_equal(h, "with-arena") || al_equal(h, "catch-return"))) {
    return xaeT15InferSeqRawTy(args, env, ctx);
  } else if (al_equal(h, "if")) {
    if ((xaeProperListLenLoop(args, 0n) === 3n)) {
      return xaeT15JoinRawTy(xaeT15InferRawTy(head(tail(args)), env, ctx), xaeT15InferRawTy(nth(2n, args), env, ctx));
    } else {
      return null;
    }
  } else if (al_equal(h, "cond")) {
    return xaeT15InferCondRawTy(args, env, ctx, null);
  } else if ((al_equal(h, "match") && pairp(args) && pairp(tail(args)))) {
    return xaeT15InferMatchRawTy(xaeT15InferRawTy(head(args), env, ctx), tail(args), env, ctx, null);
  } else if ((al_equal(h, "if-some") && (xaeProperListLenLoop(args, 0n) === 3n))) {
    const env2 = xaeT15BindSomeEnv(head(args), env, ctx);
    return xaeT15JoinRawTy(xaeT15InferRawTy(head(tail(args)), env2, ctx), xaeT15InferRawTy(nth(2n, args), env, ctx));
  } else if ((al_equal(h, "when-some") && pairp(args) && pairp(tail(args)))) {
    const tb = xaeT15InferSeqRawTy(tail(args), xaeT15BindSomeEnv(head(args), env, ctx), ctx);
    if ((tb === null)) {
      return null;
    } else if ((!(xaeT15UnwrapOptTy(tb, al_at(ctx, 0n), 0n) === null))) {
      return tb;
    } else {
      return [sym("?"), tb];
    }
  } else if ((al_equal(h, "if-match") && (xaeProperListLenLoop(args, 0n) === 4n))) {
    const scrTy = xaeT15InferRawTy(head(tail(args)), env, ctx);
    const env2 = xaeT15BindPatEnv(head(args), scrTy, env, ctx);
    return xaeT15JoinRawTy(xaeT15InferRawTy(nth(2n, args), env2, ctx), xaeT15InferRawTy(nth(3n, args), env, ctx));
  } else if ((al_equal(h, "when-match") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
    const scrTy = xaeT15InferRawTy(head(tail(args)), env, ctx);
    const tb = xaeT15InferSeqRawTy(tail(tail(args)), xaeT15BindPatEnv(head(args), scrTy, env, ctx), ctx);
    if ((tb === null)) {
      return null;
    } else if ((!(xaeT15UnwrapOptTy(tb, al_at(ctx, 0n), 0n) === null))) {
      return tb;
    } else {
      return [sym("?"), tb];
    }
  } else if ((al_equal(h, "funcall") &&
    pairp(args) &&
    pairp(head(args)) &&
    symbolp(head(head(args))) &&
    al_equal(stringDowncase(al_str(head(head(args)))), "lambda") &&
    pairp(tail(head(args))) &&
    al_truthy(xaeReturnArrowP(tail(tail(head(args))))))) {
    return head(tail(tail(tail(head(args)))));
  } else if (env.has(h)) {
    return null;
  } else {
    const smap = al_at(ctx, 0n);
    const sig = ((al_at(ctx, 4n)).get(h) ?? null);
    const msig = ((sig === null) ? ((al_at(ctx, 3n)).get(h) ?? null) : null);
    if ((!(sig === null))) {
      if ((al_at(sig, 1n) === null)) {
        return al_at(sig, 3n);
      } else {
        const tps = al_at(sig, 1n);
        const tpset = xaeTparamSet(tps, new Map());
        const atys = xaeT15InferArgTys(args, env, ctx, null);
        const [ok, b1] = xaeT15MatchTyList(al_at(sig, 2n), atys, tpset, smap, new Map());
        if ((al_truthy(ok) && (!(al_at(sig, 3n) === null)) && al_truthy(xaeT15AllTpsBoundP(tps, b1)))) {
          return xaeT15SubstAndProj(al_at(sig, 3n), b1, ctx, 0n);
        } else {
          return null;
        }
      }
    } else if ((!(msig === null))) {
      const trec = ((al_at(ctx, 1n)).get(al_at(msig, 0n)) ?? null);
      const tps = ((trec === null) ? null : al_at(trec, 1n));
      const tpset = xaeTparamSet(tps, new Map());
      const atys = xaeT15InferArgTys(args, env, ctx, null);
      const [ok, b1] = xaeT15MatchTyList(al_at(msig, 2n), atys, tpset, smap, new Map());
      if ((al_truthy(ok) && (!(al_at(msig, 3n) === null)) && al_truthy(xaeT15AllTpsBoundP(tps, b1)))) {
        return xaeT15SubstAndProj(al_at(msig, 3n), b1, ctx, 0n);
      } else {
        return null;
      }
    } else if ((!((smap.get(stringToSymbol(("__t15_ctor:" + h))) ?? null) === null))) {
      return (smap.get(stringToSymbol(("__t15_ctor:" + h))) ?? null);
    } else if ((!((smap.get(stringToSymbol(("__t15_gctor:" + h))) ?? null) === null))) {
      return xaeT18bInferT15Gctor((smap.get(stringToSymbol(("__t15_gctor:" + h))) ?? null), args, env, ctx);
    } else if ((pairp(al_map_get_or(smap, sym("__nt_names"), null)) &&
      (!(xaeT21nHelperTy(h, args, env, ctx) === null)))) {
      return xaeT21nHelperTy(h, args, env, ctx);
    } else if (((al_len(h) > 5n) &&
      al_equal(al_sub(h, 0n, 5n), "make-") &&
      (!((smap.get(stringToSymbol(("__stype:" + al_sub(h, 5n, al_len(h))))) ?? null) === null)) &&
      al_equal((smap.get(stringToSymbol(("__typ_decl:" + al_sub(h, 5n, al_len(h))))) ?? null), 0n))) {
      return stringToSymbol(al_sub(h, 5n, al_len(h)));
    } else if (al_truthy((() => {
      const own = xaeXatDvarOwner(stringToSymbol(h), smap);
      return (
        al_bool((!(al_equal(own, "")))) &&
        al_equal((smap.get(stringToSymbol(("__typ_decl:" + own))) ?? null), 0n)
      );
    })())) {
      return stringToSymbol(xaeXatDvarOwner(stringToSymbol(h), smap));
    } else if (al_truthy(xaeT15rRawHookP(h, smap))) {
      return xaeT15rRawHook(h, args, env, ctx);
    } else if ((al_equal(h, "get") ||
      al_equal(h, "map-get") ||
      al_equal(h, "get-or") ||
      al_equal(h, "map-get-or"))) {
      return xaeT15rMapRecRead(h, args, env, ctx);
    } else if (al_equal(h, "list")) {
      const u = xaeT15UniformRawTy(args, env, ctx, null);
      if ((u === null)) {
        return null;
      } else {
        return [sym("list"), u];
      }
    } else if (al_equal(h, "vec")) {
      const u = xaeT15UniformRawTy(args, env, ctx, null);
      if ((u === null)) {
        return null;
      } else {
        return [sym("vec"), u];
      }
    } else if ((al_equal(h, "len") ||
      al_equal(h, "fx+") ||
      al_equal(h, "fx-") ||
      al_equal(h, "fx*") ||
      al_equal(h, "fx/") ||
      al_equal(h, "string-find") ||
      al_equal(h, "int") ||
      al_equal(h, "byte"))) {
      return sym("i64");
    } else if ((al_equal(h, "cat") ||
      al_equal(h, "str") ||
      al_equal(h, "sub") ||
      al_equal(h, "string-downcase") ||
      al_equal(h, "string-upcase") ||
      al_equal(h, "format-sexp"))) {
      return sym("str");
    } else if (al_equal(h, "sym")) {
      return sym("sym");
    } else if ((al_equal(h, "f64+") ||
      al_equal(h, "f64-") ||
      al_equal(h, "f64*") ||
      al_equal(h, "f64/") ||
      al_equal(h, "float"))) {
      return sym("f64");
    } else if ((al_equal(h, "null") ||
      al_equal(h, "pairp") ||
      al_equal(h, "vecp") ||
      al_equal(h, "mapp") ||
      al_equal(h, "numberp") ||
      al_equal(h, "stringp") ||
      al_equal(h, "symbolp") ||
      al_equal(h, "f64p") ||
      al_equal(h, "not") ||
      al_equal(h, "equal") ||
      al_equal(h, "eq") ||
      al_equal(h, "<") ||
      al_equal(h, ">") ||
      al_equal(h, "<=") ||
      al_equal(h, ">=") ||
      al_equal(h, "=") ||
      al_equal(h, "fx<") ||
      al_equal(h, "fx>") ||
      al_equal(h, "fx<=") ||
      al_equal(h, "fx>=") ||
      al_equal(h, "fx=") ||
      al_equal(h, "f64<") ||
      al_equal(h, "f64>") ||
      al_equal(h, "f64="))) {
      return sym("bool");
    } else if (((al_equal(h, "+") || al_equal(h, "-") || al_equal(h, "*")) && pairp(args))) {
      if (al_truthy(xaeT15AllRawTyP(args, env, ctx, "i64"))) {
        return sym("i64");
      } else if (al_truthy(xaeT15AllRawTyP(args, env, ctx, "f64"))) {
        return sym("f64");
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Infers a conservative raw surface type for an expression during trait and generic resolution. */
export function xaeT15InferRawTy(e: unknown, env: unknown, ctx: unknown): unknown {
  if ((e === null)) {
    return null;
  } else if (al_eq(e, true)) {
    return sym("bool");
  } else if (stringp(e)) {
    return sym("str");
  } else if (f64p(e)) {
    return sym("f64");
  } else if (numberp(e)) {
    if (al_truthy(xaeFix61p(e))) {
      return sym("i64");
    } else if (((e >= -9223372036854775808n) && (e <= 9223372036854775807n))) {
      return null;
    } else {
      return sym("int");
    }
  } else if (symbolp(e)) {
    return al_map_get_or(env, stringDowncase(al_str(e)), null);
  } else if ((pairp(e) && al_truthy(xaeProperListP(e)) && symbolp(head(e)) && (!(head(e) === null)))) {
    return xaeT15InferCallRawTy(stringDowncase(al_str(head(e))), tail(e), env, ctx);
  } else {
    return null;
  }
}

/** Builds a lowercase key -> field-type map from parsed record fields for order-independent matching. */
// local
function xaeT15RecFmapRaw(flds: unknown, acc: unknown): unknown {
  if ((!pairp(flds))) {
    return acc;
  } else {
    return xaeT15RecFmapRaw(tail(flds), mapPut(acc, al_at(head(flds), 0n), al_at(head(flds), 2n)));
  }
}

/** Matches each field of parsed pattern record `pfs` against actual record field map `afm`. */
// local
function xaeT15MatchRecFields(pfs: unknown, afm: unknown, tpset: unknown, smap: unknown, binds: unknown): unknown {
  if ((!pairp(pfs))) {
    return [true, binds];
  } else {
    const pf = head(pfs);
    const k = al_at(pf, 0n);
    const pt = al_at(pf, 2n);
    if (afm.has(k)) {
      const [ok, b2] = xaeT15MatchTy(pt, (afm.get(k) ?? null), tpset, smap, binds);
      if (al_truthy(ok)) {
        return xaeT15MatchRecFields(tail(pfs), afm, tpset, smap, b2);
      } else {
        return [null, binds];
      }
    } else if (al_truthy(al_at(pf, 1n))) {
      return xaeT15MatchRecFields(tail(pfs), afm, tpset, smap, binds);
    } else {
      return [null, binds];
    }
  }
}

/** Expands non-variable, non-projection surface types for matching (stripping refinement wrappers to their base). */
// local
function xaeT15MatchNorm(ty: unknown, tpset: unknown, smap: unknown): unknown {
  const et = (
    ((ty === null) ||
      (symbolp(ty) && (!(ty === null)) && tpset.has(stringDowncase(al_str(ty)))) ||
      (pairp(ty) &&
        symbolp(head(ty)) &&
        (!(head(ty) === null)) &&
        (!(xaeT15LookupAssoc(stringDowncase(al_str(head(ty))), smap) === null))))
      ? ty
      : xaeExpandType(ty, smap, tpset, new Map(), new Map())
  );
  if (al_truthy(xaeT12RefineP(et, smap, tpset))) {
    return head(et);
  } else {
    return et;
  }
}

/** Checked type-pattern matcher binding variables in `tpset` (skipping projections and matching records by key). */
export function xaeT15MatchTy(pat: unknown, act: unknown, tpset: unknown, smap: unknown, binds: unknown): unknown {
  if (((act === null) || (symbolp(act) && al_equal(stringDowncase(al_str(act)), "any")))) {
    return [true, binds];
  } else if ((pairp(pat) &&
    symbolp(head(pat)) &&
    (!(head(pat) === null)) &&
    (!(xaeT15LookupAssoc(stringDowncase(al_str(head(pat))), smap) === null)))) {
    return [true, binds];
  } else if ((symbolp(pat) && (!(pat === null)) && tpset.has(stringDowncase(al_str(pat))))) {
    const pl = stringDowncase(al_str(pat));
    if (binds.has(pl)) {
      if (al_equal(xaeT15TyNormStr((binds.get(pl) ?? null)), xaeT15TyNormStr(act))) {
        return [true, binds];
      } else {
        return [null, binds];
      }
    } else {
      return [true, mapPut(binds, pl, act)];
    }
  } else {
    const p = xaeT15MatchNorm(pat, tpset, smap);
    const a = xaeT15MatchNorm(act, new Map(), smap);
    if ((symbolp(p) && (!(p === null)))) {
      const pl = stringDowncase(al_str(p));
      if ((al_equal(pl, "any") || (symbolp(a) && al_equal(pl, stringDowncase(al_str(a)))))) {
        return [true, binds];
      } else {
        return [null, binds];
      }
    } else if ((al_truthy(xaeT15RecordFormP(p)) && al_truthy(xaeT15RecordFormP(a)))) {
      const pr = xaeT15ParseRecord(p);
      const ar = xaeT15ParseRecord(a);
      return xaeT15MatchRecFields(al_at(pr, 1n), xaeT15RecFmapRaw(al_at(ar, 1n), new Map()), tpset, smap, binds);
    } else if ((pairp(p) &&
      pairp(a) &&
      al_truthy(xaeProperListP(p)) &&
      al_truthy(xaeProperListP(a)) &&
      (xaeProperListLenLoop(p, 0n) === xaeProperListLenLoop(a, 0n)) &&
      symbolp(head(p)) &&
      symbolp(head(a)) &&
      al_equal(stringDowncase(al_str(head(p))), stringDowncase(al_str(head(a)))))) {
      return xaeT15MatchTyList(tail(p), tail(a), tpset, smap, binds);
    } else {
      return [null, binds];
    }
  }
}

/** Matches two lists of surface types element-wise. */
export function xaeT15MatchTyList(ps: unknown, as: unknown, tpset: unknown, smap: unknown, binds: unknown): unknown {
  if ((!pairp(ps))) {
    return [true, binds];
  } else {
    const [ok, b2] = xaeT15MatchTy(head(ps), head(as), tpset, smap, binds);
    if (al_truthy(ok)) {
      return xaeT15MatchTyList(tail(ps), tail(as), tpset, smap, b2);
    } else {
      return [null, binds];
    }
  }
}

/** Strips `!` uniqueness annotations from a surface type so a runtime guard lambda passes validation cleanly. */
export function xaeT15StripBangTy(texpr: unknown): unknown {
  if ((symbolp(texpr) && (!(texpr === null)) && al_truthy(xaeSymBangP(texpr)))) {
    const s = stringDowncase(al_str(texpr));
    if ((al_truthy(xaeCapNameValidP(al_sub(s, 1n, al_len(s)))) || al_equal(s, "!pure"))) {
      return texpr;
    } else {
      return stringToSymbol(al_sub(s, 1n, al_len(s)));
    }
  } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const h = stringDowncase(al_str(head(texpr)));
    if (al_equal(h, "quote")) {
      return texpr;
    } else if (al_equal(h, "!")) {
      if (pairp(tail(texpr))) {
        return xaeT15StripBangTy(head(tail(texpr)));
      } else {
        return texpr;
      }
    } else {
      return cons(xaeT15StripBangTy(head(texpr)), xaeT15StripBangList(tail(texpr), null));
    }
  } else if (pairp(texpr)) {
    return cons(xaeT15StripBangTy(head(texpr)), xaeT15StripBangTy(tail(texpr)));
  } else {
    return texpr;
  }
}

/** Maps `xae-t15-strip-bang-ty` over a list. */
// local
function xaeT15StripBangList(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT15StripBangList(tail(xs), cons(xaeT15StripBangTy(head(xs)), acc));
  }
}

/** True when `texpr` still mentions an unbound variable of `tpset` or an unreduced associated-type projection. */
export function xaeT15HasOpenTyP(texpr: unknown, tpset: unknown, smap: unknown): boolean {
  if ((symbolp(texpr) && (!(texpr === null)))) {
    return al_bool(tpset.has(stringDowncase(al_str(texpr))));
  } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const h = stringDowncase(al_str(head(texpr)));
    if (al_equal(h, "quote")) {
      return null;
    } else if ((!(xaeT15LookupAssoc(h, smap) === null))) {
      return true;
    } else {
      return xaeT15ListHasOpenTyP(tail(texpr), tpset, smap);
    }
  } else if (pairp(texpr)) {
    return al_or(
      xaeT15HasOpenTyP(head(texpr), tpset, smap),
      () => xaeT15HasOpenTyP(tail(texpr), tpset, smap)
    );
  } else {
    return null;
  }
}

/** Checks `xae-t15-has-open-ty-p` across a list of type expressions. */
// local
function xaeT15ListHasOpenTyP(xs: unknown, tpset: unknown, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeT15HasOpenTyP(head(xs), tpset, smap))) {
    return true;
  } else {
    return xaeT15ListHasOpenTyP(tail(xs), tpset, smap);
  }
}

/** True when `texpr` contains an associated-type projection or a record referencing a type variable in `tpset`. */
export function xaeT15NeedsGuardTyP(texpr: unknown, tpset: unknown, smap: unknown): boolean {
  if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const h = stringDowncase(al_str(head(texpr)));
    if (al_equal(h, "quote")) {
      return null;
    } else if ((!(xaeT15LookupAssoc(h, smap) === null))) {
      return true;
    } else if (al_truthy(xaeT15RecordHeadP(h))) {
      return xaeT15HasOpenTyP(texpr, tpset, smap);
    } else {
      return xaeT15ListNeedsGuardP(tail(texpr), tpset, smap);
    }
  } else if (pairp(texpr)) {
    return al_or(
      xaeT15NeedsGuardTyP(head(texpr), tpset, smap),
      () => xaeT15NeedsGuardTyP(tail(texpr), tpset, smap)
    );
  } else {
    return null;
  }
}

/** Checks `xae-t15-needs-guard-ty-p` across a list of parameter types. */
export function xaeT15ListNeedsGuardP(xs: unknown, tpset: unknown, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeT15NeedsGuardTyP(head(xs), tpset, smap))) {
    return true;
  } else {
    return xaeT15ListNeedsGuardP(tail(xs), tpset, smap);
  }
}

