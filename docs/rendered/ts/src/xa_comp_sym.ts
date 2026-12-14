// [Alien pure view (ts) | 74 fns, 0 structs | 0 effectful]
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

/**
 * Tests whether a normalized type code is the canonical singleton symbol descriptor `"sym:<name>"`, the one
 * representation both the mono pass and the generic unifier carry for a quoted symbol literal type.
 */
export function xaSymLitP(tp: unknown): unknown {
  return (stringp(tp) && (al_bool((al_len(tp) > 4n)) && al_equal(al_sub(tp, 0n, 4n), "sym:")));
}

/** Exact symbol name a singleton descriptor carries (the `(symbol->string s)` bytes of the literal). */
export function xaSymLitName(tp: unknown): unknown {
  return al_sub(tp, 4n, al_len(tp));
}

/** Builds the canonical singleton descriptor for the symbol named `nm`. */
export function xaSymMk(nm: unknown): unknown {
  return ("sym:" + nm);
}

/** Surface spelling of a singleton symbol type for diagnostics (`"sym:get"` reads back as `'get`). */
export function xaSymDisp(tp: unknown): unknown {
  return ("'" + xaSymLitName(tp));
}

/**
 * One-way widening of the feature: every singleton symbol type flows into plain `sym` (so no existing `sym`
 * code breaks), and `sym` never flows back into a singleton without a flow-sensitive narrowing.
 */
export function xaSymWidenOkP(t1: unknown, t2: unknown): unknown {
  return (al_truthy(xaSymLitP(t1)) ? al_equal(t2, "sym") : null);
}

/**
 * Tests whether a generic-pass target type accepts every plain `sym`: `sym` itself, a nullable `(? T)` whose
 * inner type does, or a closed union listing `sym` (`(or sym str)`), so a singleton union widens into each.
 */
export function xaSymTargetAcceptsSymP(db: unknown): unknown {
  if (al_equal(db, "sym")) {
    return true;
  } else if ((pairp(db) && al_equal(head(db), "?") && pairp(tail(db)))) {
    return xaSymTargetAcceptsSymP(nth(1n, db));
  } else if ((pairp(db) && al_equal(head(db), "or") && pairp(tail(db)) && pairp(nth(1n, db)))) {
    return xaSymStrMemberP("sym", nth(1n, db));
  } else {
    return null;
  }
}

/**
 * One-way widening of a closed singleton symbol union (`(or 'ok 'err)`) to a `sym`-accepting target (`sym`,
 * `(? sym)`, `(or sym str)`) inside immutable and covariant containers (`pair`, `tuple`, `list`, `vec`, `pvec`,
 * `future`, `map`); a nullable `(? (or 'ok 'err))` widens only into a nullable target, so it never reaches a
 * non-nullable `sym`. Strict invariant positions (`pid`, user invariant/contravariant generics) use
 * `xa-gtyp-inv-eq-loop` and never widen through this helper.
 */
export function xaSymUnionWidenOkP(da: unknown, db: unknown): unknown {
  if ((pairp(da) && al_equal(head(da), "?") && pairp(tail(da)))) {
    if ((pairp(db) && al_equal(head(db), "?") && pairp(tail(db)))) {
      return xaSymUnionWidenOkP(nth(1n, da), nth(1n, db));
    } else {
      return null;
    }
  } else if ((xaSymMembersGen(da) === null)) {
    return null;
  } else {
    return xaSymTargetAcceptsSymP(db);
  }
}

/**
 * Container element, key and value types, and every type a fresh unification variable absorbs, infer the
 * widened `sym`: a literal's exact symbol type survives only where an annotation asks for it, so
 * `(list 'a 'b)` stays a `(list sym)` and `(map 'a 1 'b 2)` a `(map sym i64)` exactly as before Wave-T12.
 */
export function xaSymWidenElem(tp: unknown): unknown {
  if (al_truthy(xaSymLitP(tp))) {
    return "sym";
  } else {
    return tp;
  }
}

/**
 * Node budget of the deep widening walk, bounding the work one container element type can cost; a term past
 * the budget is handed back unchanged from that node down, which only ever keeps the shallow widening.
 */
export function xaSymWdLim(): unknown {
  return 512n;
}

/**
 * Container constructors whose ARGUMENT positions a literal's inferred element type may widen through: the
 * builtin covariant product and collection shapes only. `fn`, `pid`, `or`, a rigid `("tp" ...)` parameter, a
 * `("uv" ...)` variable, a length-indexed `("vn" ...)` term and every user nominal stay opaque, because
 * widening a contravariant or invariant position would let a value reach a callee that never agreed to take
 * it (a `(fn ('get) i64)` element of a list must not become a `(fn (sym) i64)`).
 */
export function xaSymWdCtorP(c: unknown): unknown {
  return xaStrIn(c, "pair", "tuple", "list", "vec", "pvec", "map", "future");
}

/**
 * Tests whether a type term is a parameterized builtin container node (`("g"|"m" ctor (args ...) ...)`) the
 * widening may descend into. Only the argument list is rewritten; the tag, the constructor name and any
 * trailing per-slot literal metadata are copied verbatim, so no name slot can be mistaken for a type.
 */
export function xaSymWdContNodeP(tp: unknown): unknown {
  return (
    pairp(tp)
      ? (
        (al_equal(head(tp), "g") || al_equal(head(tp), "m"))
          ? (
            pairp(tail(tp))
              ? (
                pairp(tail(tail(tp)))
                  ? (
                    al_truthy(xaProperListP(tp))
                      ? (
                        stringp(nth(1n, tp))
                          ? (al_truthy(xaSymWdCtorP(nth(1n, tp))) ? pairp(nth(2n, tp)) : null)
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

/** Tests whether a type term is a nullable `("?" T ...)` node, whose inner type is a covariant position. */
export function xaSymWdOptNodeP(tp: unknown): unknown {
  return (
    pairp(tp)
      ? (al_equal(head(tp), "?") ? (pairp(tail(tp)) ? xaProperListP(tp) : null) : null)
      : null
  );
}

/** Tests whether a type term is a multi-value `("values" (T ...) ...)` node, whose slots are covariant. */
export function xaSymWdValuesNodeP(tp: unknown): unknown {
  return (
    pairp(tp)
      ? (
        al_equal(head(tp), "values")
          ? (pairp(tail(tp)) ? (al_truthy(xaProperListP(tp)) ? pairp(nth(1n, tp)) : null) : null)
          : null
      )
      : null
  );
}

/**
 * Explicit-stack pre-scan over exactly the nodes the rewriter descends into, so a term that would not change
 * is returned as is instead of being rebuilt.
 */
export function xaSymWdHasP(stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((n > xaSymWdLim())) {
    return null;
  } else {
    const t0 = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaSymLitP(t0))) {
      return true;
    } else if (al_truthy(xaSymWdContNodeP(t0))) {
      return xaSymWdHasP(xaRevPrepend(nth(2n, t0), rem), (n + 1n));
    } else if (al_truthy(xaSymWdOptNodeP(t0))) {
      return xaSymWdHasP(cons(nth(1n, t0), rem), (n + 1n));
    } else if (al_truthy(xaSymWdValuesNodeP(t0))) {
      return xaSymWdHasP(xaRevPrepend(nth(1n, t0), rem), (n + 1n));
    } else {
      return xaSymWdHasP(rem, (n + 1n));
    }
  }
}

/**
 * Grammar-aware explicit-stack rewriter replacing every singleton symbol descriptor in a covariant container
 * argument with plain `sym`. Frame kind 0 rebuilds a container's argument list, 1 a `("?" ...)` node and 2 a
 * `("values" ...)` node; every other term, including a closed symbol union, is handed back untouched.
 */
export function xaSymWdEv(tp: unknown, kstk: unknown, n: unknown): unknown {
  if ((n > xaSymWdLim())) {
    return xaSymWdCont(tp, kstk, n);
  } else if (al_truthy(xaSymLitP(tp))) {
    return xaSymWdCont("sym", kstk, (n + 1n));
  } else if (al_truthy(xaSymWdContNodeP(tp))) {
    const as = nth(2n, tp);
    return xaSymWdEv(head(as), cons([0n, head(tp), nth(1n, tp), null, tail(as), tail(tail(tail(tp)))], kstk), (n + 1n));
  } else if (al_truthy(xaSymWdOptNodeP(tp))) {
    return xaSymWdEv(nth(1n, tp), cons([1n, tail(tail(tp))], kstk), (n + 1n));
  } else if (al_truthy(xaSymWdValuesNodeP(tp))) {
    const ts = nth(1n, tp);
    return xaSymWdEv(head(ts), cons([2n, null, tail(ts), tail(tail(tp))], kstk), (n + 1n));
  } else {
    return xaSymWdCont(tp, kstk, (n + 1n));
  }
}

/**
 * Continuation step of the deep widening rewriter, filling one slot of the node on top of the frame stack and
 * rebuilding that node once its last slot is done.
 */
export function xaSymWdCont(val: unknown, kstk: unknown, n: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      if (pairp(todo)) {
        return xaSymWdEv(head(todo), cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(todo), nth(5n, fr)], rem), n);
      } else {
        return xaSymWdCont(cons(nth(1n, fr), cons(nth(2n, fr), cons(reverse(ndone), nth(5n, fr)))), rem, n);
      }
    } else if (al_equal(kind, 1n)) {
      return xaSymWdCont(cons("?", cons(val, nth(1n, fr))), rem, n);
    } else {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if (pairp(todo)) {
        return xaSymWdEv(head(todo), cons([2n, ndone, tail(todo), nth(3n, fr)], rem), n);
      } else {
        return xaSymWdCont(cons("values", cons(reverse(ndone), nth(3n, fr))), rem, n);
      }
    }
  }
}

/**
 * Deep form of `xa-sym-widen-elem` for container element, key and value types: a literal pair, tuple or
 * nested covariant container of quoted symbols infers the same widened `sym` slots it did before Wave-T12, so
 * `(list (cons 'x 'fix) (cons 'y 'total))` stays one `(list (pair sym sym))` instead of splitting into a
 * heterogeneous list. A closed symbol union is an annotation's type, never a literal's, so it is left exact,
 * and so is every contravariant, invariant or opaque position (`xa-sym-wd-ctor-p`).
 */
export function xaSymWidenDeep(tp: unknown): unknown {
  if (al_truthy(xaSymLitP(tp))) {
    return "sym";
  } else if ((pairp(tp) === null)) {
    return tp;
  } else if ((xaSymWdHasP([tp], 0n) === null)) {
    return tp;
  } else {
    return xaSymWdEv(tp, null, 0n);
  }
}

/**
 * Coarse mono-pass symbol compatibility: plain `sym` and a singleton interoperate in BOTH directions, because
 * the legacy pass has no flow-sensitive narrowing; `xa-gtyp-check-mod-lim` applies the one-way rule precisely.
 */
export function xaSymMonoCompatP(t1: unknown, t2: unknown): unknown {
  return al_or(
    (al_truthy(xaSymLitP(t1)) ? al_equal(t2, "sym") : null),
    () => (al_equal(t1, "sym") ? xaSymLitP(t2) : null)
  );
}

/**
 * Runtime kind a singleton descriptor behaves as, so predicate narrowing and union partitioning keep
 * treating `'get` as a `sym` (`nil` for every other type code).
 */
export function xaSymKind(m: unknown): unknown {
  if (al_truthy(xaSymLitP(m))) {
    return "sym";
  } else {
    return null;
  }
}

/** Tests whether a string already occurs in a plain list of strings. */
export function xaSymStrMemberP(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), s)) {
    return true;
  } else {
    return xaSymStrMemberP(s, tail(xs));
  }
}

/**
 * Tests whether every member of a union member list is a singleton symbol type, which is what makes the
 * union closed enough for exhaustive `case` checking.
 */
export function xaSymAllLitP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((xaSymLitP(head(ms)) === null)) {
    return null;
  } else if ((tail(ms) === null)) {
    return true;
  } else {
    return xaSymAllLitP(tail(ms));
  }
}

/** Tests whether a union member list holds the singleton named `nm`. */
export function xaSymNameMemberP(nm: unknown, ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((al_truthy(xaSymLitP(head(ms))) && al_equal(xaSymLitName(head(ms)), nm))) {
    return true;
  } else {
    return xaSymNameMemberP(nm, tail(ms));
  }
}

/** Member list with the singleton named `nm` removed, used by false-branch `(eq x 'nm)` narrowing. */
export function xaSymDropName(ms: unknown, nm: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaSymLitP(head(ms))) && al_equal(xaSymLitName(head(ms)), nm))) {
    return xaSymDropName(tail(ms), nm, acc);
  } else {
    return xaSymDropName(tail(ms), nm, cons(head(ms), acc));
  }
}

/** Closed singleton symbol members of a GENERIC-pass type (`"sym:x"` or `("or" (...))`), else `nil`. */
export function xaSymMembersGen(tp: unknown): unknown {
  if (al_truthy(xaSymLitP(tp))) {
    return [tp];
  } else if ((pairp(tp) && al_equal(head(tp), "or") && al_truthy(xaSymAllLitP(nth(1n, tp))))) {
    return nth(1n, tp);
  } else {
    return null;
  }
}

/** Closed singleton symbol members of a MONO-pass type (`"sym:x"`, `(or m ...)`, or narrowed `(or-inf m ...)`), else `nil`. */
export function xaSymMembersMono(tp: unknown): unknown {
  if (al_truthy(xaSymLitP(tp))) {
    return [tp];
  } else if ((pairp(tp) &&
    (al_eq(head(tp), sym("or")) || al_eq(head(tp), sym("or-inf"))) &&
    al_truthy(xaSymAllLitP(tail(tp))))) {
    return tail(tp);
  } else {
    return null;
  }
}

/**
 * Tests whether a generic closed-union descriptor carries the `'inf` provenance marker added by branch joins
 * and flow-sensitive narrowing, distinguishing inferred unions from declared annotations.
 */
export function xaSymOrInfP(tp: unknown): unknown {
  return (pairp(tp) && (al_equal(head(tp), "or") && al_bool((!(xaNthSafe(2n, tp) === null)))));
}

/**
 * Maximum number of members a joined closed symbol union keeps before widening to plain `sym`, bounding the
 * descriptors a long chain of symbol-returning branches can build.
 */
export function xaSymJoinLim(): unknown {
  return 24n;
}

/** Folds one member list into a reversed deduplicated accumulator. */
export function xaSymUnionAdd(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else if (al_truthy(xaSymStrMemberP(head(ms), acc))) {
    return xaSymUnionAdd(tail(ms), acc);
  } else {
    return xaSymUnionAdd(tail(ms), cons(head(ms), acc));
  }
}

/** Deduplicated union of two singleton member lists in first-seen order. */
export function xaSymUnion2(a: unknown, b: unknown): unknown {
  return reverse(xaSymUnionAdd(b, xaSymUnionAdd(a, null)));
}

/**
 * Tests whether a generic-pass type is plain `sym` or a closed singleton symbol type or union, the family a
 * symbol branch join stays inside.
 */
export function xaSymSymishP(tp: unknown): unknown {
  return (al_equal(tp, "sym") || al_bool((!(xaSymMembersGen(tp) === null))));
}

/**
 * Branch join of two generic-pass singleton symbol types or closed symbol unions: `(if c 'get 'post)` joins
 * to `("or" ("sym:get" "sym:post") 'inf)`, mixing with non-singleton `sym` (or overflowing the union budget)
 * widens cleanly to `sym`, and joining two identical DECLARED closed unions preserves declared provenance.
 */
export function xaSymJoinGen(d1: unknown, d2: unknown): unknown {
  if ((al_equal(d1, "sym") && al_truthy(xaSymSymishP(d2)))) {
    return "sym";
  } else if ((al_equal(d2, "sym") && al_truthy(xaSymSymishP(d1)))) {
    return "sym";
  } else if ((al_truthy(xaGtypOrP(d1)) &&
    al_truthy(xaGtypOrP(d2)) &&
    (xaSymOrInfP(d1) === null) &&
    (xaSymOrInfP(d2) === null) &&
    al_truthy(xaSymAllLitP(nth(1n, d1))) &&
    al_truthy(xaSymAllLitP(nth(1n, d2))) &&
    al_truthy(xaGtypOrSetEqP(nth(1n, d1), nth(1n, d2))))) {
    return d1;
  } else {
    const a = xaSymMembersGen(d1);
    const b = xaSymMembersGen(d2);
    if (((a === null) || (b === null))) {
      return null;
    } else {
      const ms = xaSymUnion2(a, b);
      if ((xaListLen(ms) > xaSymJoinLim())) {
        return "sym";
      } else if ((tail(ms) === null)) {
        return head(ms);
      } else {
        return ["or", ms, sym("inf")];
      }
    }
  }
}

/**
 * Branch-join result for the generic join's union arm: the exact closed symbol union when both sides are
 * symbol types, else the ordinary `(or d1 d2)` descriptor (preserving `subst` for budget diagnostics).
 */
export function xaSymJoinOr(d1: unknown, d2: unknown, subst: unknown): unknown {
  const sj = xaSymJoinGen(d1, d2);
  if ((sj === null)) {
    return xaGtypMkOrIn([d1, d2], subst);
  } else {
    return sj;
  }
}

/** Recognizes `(quote <x>)` written in a type position; the reader parses `'ok` into exactly this shape. */
export function xaSymTypeQuoteP(typ: unknown): unknown {
  return (
    pairp(typ) &&
    (
      symbolp(head(typ)) &&
      (
        al_equal(stringDowncase(al_str(head(typ))), "quote") &&
        (pairp(tail(typ)) && al_bool((tail(tail(typ)) === null)))
      )
    )
  );
}

/**
 * Exact symbol name of a quoted type literal, rejecting every non-symbol quote (`'123`, `'"s"`, `'(a b)`,
 * `'nil`, `'t`) and the EMPTY pipe-quoted symbol `'||` with a `Type error`, because only a non-empty symbol
 * names a singleton symbol type (`alien-verify` and `alien-lean` reject `'||` the same way).
 */
export function xaSymTypeQuoteName(typ: unknown): unknown {
  const qv = nth(1n, typ);
  if ((qv === null)) {
    throw new Error("Type error: invalid quoted type 'nil, expected a symbol literal");
  } else if (al_eq(qv, true)) {
    throw new Error("Type error: invalid quoted type 't, expected a symbol literal");
  } else if ((symbolp(qv) && (al_len(al_str(qv)) > 0n))) {
    return al_str(qv);
  } else {
    throw new Error(("Type error: invalid quoted type '" + (formatSexp(qv) + ", expected a symbol literal")));
  }
}

/** Normalizes a quoted symbol type annotation to its canonical `"sym:<name>"` runtime descriptor. */
export function xaSymTypeQuoteNorm(typ: unknown): unknown {
  return xaSymMk(xaSymTypeQuoteName(typ));
}

/**
 * Singleton symbol names of a union's member list, in source order; every other member is skipped, so a
 * repeat is caught whether or not the union is closed, exactly as `alien-lean` catches it.
 */
export function xaSymUnionLitNames(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else {
    return xaSymUnionLitNames(tail(ms), (al_truthy(xaSymTypeQuoteP(head(ms))) ? cons(xaSymTypeQuoteName(head(ms)), acc) : acc));
  }
}

/** First name of `names` that already appeared, or nil when they are pairwise distinct. */
export function xaSymFirstDup(names: unknown, seen: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if ((!(xaSbHasP(head(names), seen) === null))) {
    return head(names);
  } else {
    return xaSymFirstDup(tail(names), xaAvlPut(head(names), true, seen));
  }
}

/**
 * Rejects a union that repeats a singleton symbol member. The reader folds symbol case, so `'ok` and `'OK`
 * are one and the same member and `(or 'ok 'OK)` is the same mistake as `(or 'ok 'ok)`: the second arm is
 * unreachable, and `case` exhaustiveness over the union would otherwise count one member twice. The
 * wording matches `alien-verify` and `alien-lean`, so all three tools reject the same source.
 */
export function xaSymChkUnionDups(ms: unknown): unknown {
  const dup = xaSymFirstDup(xaSymUnionLitNames(ms, null), null);
  if ((dup === null)) {
    return true;
  } else {
    throw new Error(("Type error: duplicate member '" + (dup + (" in singleton symbol union " + formatSexp(cons(sym("or"), ms))))));
  }
}

/**
 * Runtime guard predicate of a singleton descriptor: the value must be a symbol AND `eq` to that exact
 * symbol, so a wrong symbol and every non-symbol both trap with `Runtime type error`.
 */
export function xaSymGuardAst(vsym: unknown, nm: unknown): unknown {
  return [
    sym("and"),
    [sym("__xa_b_symbolp"), vsym],
    [sym("__xa_b_eq"), vsym, [sym("quote"), stringToSymbol(nm)]]
  ];
}

/** Guard predicate for a normalized type code when (and only when) it is a singleton symbol descriptor. */
export function xaSymGuardFor(vsym: unknown, pt: unknown): unknown {
  if (al_truthy(xaSymLitP(pt))) {
    return xaSymGuardAst(vsym, xaSymLitName(pt));
  } else {
    return null;
  }
}

/**
 * Symbol name of a `(quote <sym>)` VALUE expression, or `nil` for every other expression, so an equality
 * test against a quoted symbol literal can narrow the other operand.
 */
export function xaSymQuoteExprName(e: unknown): unknown {
  if ((xaSymTypeQuoteP(e) === null)) {
    return null;
  } else {
    const qv = nth(1n, e);
    if ((symbolp(qv) && (!(qv === null)) && (!(al_eq(qv, true))))) {
      return al_str(qv);
    } else {
      return null;
    }
  }
}

/**
 * Positive `(eq x 'name)` narrowing of a plain `sym` (or still-unknown) local to the singleton it must hold,
 * matching the mono pass (`xa-typ-pred-refine-one`), which narrows an `any` local the same way.
 */
export function xaSymNarrowWide(cur: unknown, nm: unknown, truth: unknown): unknown {
  if ((al_truthy(truth) && ((cur === null) || al_equal(cur, "sym") || al_equal(cur, "__err__")))) {
    return cons(true, xaSymMk(nm));
  } else {
    return null;
  }
}

/**
 * Narrowing of a non-nullable type through `(eq x 'nm)`: the true branch keeps the single member and the
 * false branch drops it (`"__err__"` when nothing survives, which marks the branch unreachable). A multi-member
 * narrowed remainder carries the `'inf` provenance marker so a catch-all `case` in that branch stays open.
 */
export function xaSymNarrowIn(cur: unknown, nm: unknown, truth: unknown): unknown {
  const ms = xaSymMembersGen(cur);
  if ((ms === null)) {
    return xaSymNarrowWide(cur, nm, truth);
  } else if (al_truthy(truth)) {
    if (al_truthy(xaSymNameMemberP(nm, ms))) {
      return cons(true, xaSymMk(nm));
    } else {
      return cons(true, "__err__");
    }
  } else {
    const rest = xaSymDropName(ms, nm, null);
    if (al_equal(xaListLen(rest), xaListLen(ms))) {
      return null;
    } else if ((rest === null)) {
      return cons(true, "__err__");
    } else if ((tail(rest) === null)) {
      return cons(true, head(rest));
    } else {
      return cons(true, ["or", rest, sym("inf")]);
    }
  }
}

/**
 * Flow-sensitive narrowing of a local's generic type through a symbol equality test, carrying a nullable
 * `(? T)` wrapper into the false branch (the test says nothing about `nil` there).
 */
export function xaSymNarrowEq(cur: unknown, nm: unknown, truth: unknown): unknown {
  const isopt = (pairp(cur) && al_equal(head(cur), "?"));
  const inner = (al_truthy(isopt) ? nth(1n, cur) : cur);
  const r = xaSymNarrowIn(inner, nm, truth);
  if ((r === null)) {
    return null;
  } else if ((al_truthy(isopt) && (truth === null))) {
    return cons(true, xaGtypMkOpt(tail(r)));
  } else {
    return r;
  }
}

/**
 * Splits an unshadowed 2-argument `eq`/`equal` test into `(local-name . symbol-name)` when exactly one side
 * is a quoted symbol literal and the other an unmutated local variable, else `nil`.
 */
export function xaSymEqTestPair(args: unknown, mset: unknown): unknown {
  const a = head(args);
  const b = nth(1n, args);
  const an = xaSymQuoteExprName(a);
  const bn = xaSymQuoteExprName(b);
  const v = (((an === null) && (!(bn === null))) ? a : (((bn === null) && (!(an === null))) ? b : null));
  const nm = ((an === null) ? bn : an);
  if (((nm === null) ||
    (v === null) ||
    (symbolp(v) === null) ||
    (!(xaSbHasP(al_str(v), mset) === null)))) {
    return null;
  } else {
    return cons(al_str(v), nm);
  }
}

/**
 * Mono-pass fact an unshadowed 2-argument `eq`/`equal` test against a quoted symbol literal proves about an
 * unmutated local: `(local . "sym:<name>")` on its TRUE branch and `(local . (sym-not . <name>))` on its FALSE
 * branch, or `nil` when the test proves nothing.
 */
export function xaSymMonoEqFact(hn: unknown, args: unknown, env: unknown, funs: unknown, mset: unknown, truth: unknown): unknown {
  if ((xaStrIn(xaBiName(hn), "eq", "equal") === null)) {
    return null;
  } else if (((xaBiAliasP(hn) === null) && (al_truthy(xaSbHasP(hn, env)) || al_truthy(xaSbHasP(hn, funs))))) {
    return null;
  } else if (((pairp(args) && (pairp(tail(args)) && al_bool((tail(tail(args)) === null)))) === null)) {
    return null;
  } else {
    const pr = xaSymEqTestPair(args, mset);
    if (((pr === null) || (xaSbHasP(head(pr), env) === null))) {
      return null;
    } else {
      return cons(head(pr), (al_truthy(truth) ? xaSymMk(tail(pr)) : cons(sym("sym-not"), tail(pr))));
    }
  }
}

/**
 * Narrowing of a mono-pass local descriptor through a positive singleton equality (`"sym:<name>"`) or negative
 * subtraction (`(sym-not . <name>)`), preserving an outer `(opt ...)` wrapper on the false branch.
 */
export function xaSymMonoRefine(tp: unknown, tgt: unknown): unknown {
  const isopt = (pairp(tp) && al_eq(head(tp), sym("opt")));
  const isoptS = (stringp(tp) ? xaTypIsOptP(tp) : null);
  const inner = (al_truthy(isopt) ? tail(tp) : (al_truthy(isoptS) ? xaTypOptInner(tp) : tp));
  const ms = xaSymMembersMono(inner);
  if ((pairp(tgt) && al_eq(head(tgt), sym("sym-not")))) {
    if ((ms === null)) {
      return tp;
    } else {
      const rest = xaSymDropName(ms, tail(tgt), null);
      if (al_equal(xaListLen(rest), xaListLen(ms))) {
        return tp;
      } else if ((rest === null)) {
        if ((al_truthy(isopt) || al_truthy(isoptS))) {
          return "nil";
        } else {
          return sym("dead");
        }
      } else if ((tail(rest) === null)) {
        if ((al_truthy(isopt) || al_truthy(isoptS))) {
          return ("opt:" + head(rest));
        } else {
          return head(rest);
        }
      } else {
        const u = cons(sym("or-inf"), rest);
        if ((al_truthy(isopt) || al_truthy(isoptS))) {
          return cons(sym("opt"), u);
        } else {
          return u;
        }
      }
    }
  } else {
    const nm = xaSymLitName(tgt);
    if ((!(ms === null))) {
      if (al_truthy(xaSymNameMemberP(nm, ms))) {
        return tgt;
      } else {
        return sym("dead");
      }
    } else if (((inner === null) ||
      al_equal(inner, 0n) ||
      al_equal(inner, "sym") ||
      al_equal(inner, "__err__"))) {
      return tgt;
    } else {
      return tp;
    }
  }
}

/**
 * Refines the flow environment of one branch of an `(eq x 'name)` / `(equal x 'name)` test, leaving it
 * untouched when the test names no unmutated local or the local's type learns nothing.
 */
export function xaSymNarrowEqEnv(args: unknown, env: unknown, state: unknown, dyn: unknown, truth: unknown): unknown {
  const pr = xaSymEqTestPair(args, al_vec_ref(state, 4n));
  if ((pr === null)) {
    return env;
  } else {
    const hit = xaAvlGet(head(pr), head(env));
    if ((hit === null)) {
      return env;
    } else {
      const r = xaSymNarrowEq(xaGtypDeref(tail(hit), head(dyn)), tail(pr), truth);
      if ((r === null)) {
        return env;
      } else {
        return xaGtypEnvPut(head(pr), tail(r), env);
      }
    }
  }
}

/** Surface spelling of a closed singleton symbol scrutinee type for the Wave-T12 `case` diagnostics. */
export function xaSymDescDisp(ms: unknown): unknown {
  if ((pairp(ms) && (tail(ms) === null))) {
    return xaSymDisp(head(ms));
  } else {
    return ("(or" + (xaSymDispJoin(ms, "") + ")"));
  }
}

/** Appends space-separated surface spellings of every singleton member onto `acc`. */
export function xaSymDispJoin(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xaSymDispJoin(tail(ms), (acc + (" " + xaSymDisp(head(ms)))));
  }
}

/** Keys a `case` clause head names: a bare atom head is one key, a list head is its key list. */
export function xaSymCaseKeys(hd: unknown): unknown {
  if (pairp(hd)) {
    return hd;
  } else {
    return [hd];
  }
}

/** Displays one `case` key for the unreachable-arm diagnostic (`'geet` for a symbol, the raw datum else). */
export function xaSymKeyDisp(k: unknown): unknown {
  if (symbolp(k)) {
    return ("'" + al_str(k));
  } else {
    return formatSexp(k);
  }
}

/** Tests whether a `case` clause is the `else`/`t` catch-all arm. */
export function xaSymCaseDefP(cl: unknown): unknown {
  return (pairp(cl) ? (pairp(tail(cl)) ? xaCaseIsDefHeadP(head(cl)) : null) : null);
}

/**
 * A `case` key is an UNEVALUATED datum, so a quoted symbol key `'get` compares against the two-element list
 * `(quote get)` and can never match a symbol scrutinee; it is rejected with the spelling the author meant.
 */
export function xaSymQuotedKeyErr(k: unknown): unknown {
  const qn = xaSymQuoteExprName(k);
  throw new Error(("Type error: quoted case key '" + (qn + (" cannot match symbol scrutinee; write bare key (" + (qn + ")")))));
}

/**
 * Validates one clause's keys against the scrutinee's closed members, raising `quoted case key`,
 * `duplicate case arm` and `unreachable case arm` with the exact Wave-T12 wording, and returns the
 * extended covered-name list.
 */
export function xaSymCaseKeysScan(ks: unknown, ms: unknown, covered: unknown): unknown {
  if ((pairp(ks) === null)) {
    return covered;
  } else {
    const k = head(ks);
    const nm = ((symbolp(k) && (!(k === null)) && (!(al_eq(k, true)))) ? al_str(k) : null);
    if (((nm === null) && (!(xaSymQuoteExprName(k) === null)))) {
      return xaSymQuotedKeyErr(k);
    } else if (((nm === null) || (xaSymNameMemberP(nm, ms) === null))) {
      throw new Error(("Type error: unreachable case arm " + (xaSymKeyDisp(k) + (" not in " + xaSymDescDisp(ms)))));
    } else if (al_truthy(xaSymStrMemberP(nm, covered))) {
      throw new Error(("Type error: duplicate case arm '" + nm));
    } else {
      return xaSymCaseKeysScan(tail(ks), ms, cons(nm, covered));
    }
  }
}

/** Collects one clause's keys WITHOUT raising, used by the inference probe that only needs coverage. */
export function xaSymCaseKeysSafe(ks: unknown, ms: unknown, covered: unknown): unknown {
  if ((pairp(ks) === null)) {
    return covered;
  } else {
    const k = head(ks);
    const nm = ((symbolp(k) && (!(k === null)) && (!(al_eq(k, true)))) ? al_str(k) : null);
    return xaSymCaseKeysSafe(tail(ks), ms, (((!(nm === null)) && al_truthy(xaSymNameMemberP(nm, ms))) ? cons(nm, covered) : covered));
  }
}

/**
 * Open-dispatch key scan of a `case` that HAS a catch-all over an inferred closed type: a key outside the
 * type is dead but legal (a macro-generated dispatch table, or a scrutinee narrowed by `(eq x 'get)`), so only
 * an always-wrong quoted key (`'get`, and the never-symbol `'nil`, `'t`, `'3`) and a repeated symbol key are
 * rejected. Returns the extended seen-name list.
 */
export function xaSymCaseKeysOpen(ks: unknown, ms: unknown, covered: unknown): unknown {
  if ((pairp(ks) === null)) {
    return covered;
  } else {
    const k = head(ks);
    const nm = ((symbolp(k) && (!(k === null)) && (!(al_eq(k, true)))) ? al_str(k) : null);
    if (((nm === null) && (!(xaSymQuoteExprName(k) === null)))) {
      return xaSymQuotedKeyErr(k);
    } else if (((nm === null) && al_truthy(xaSymTypeQuoteP(k)))) {
      throw new Error(("Type error: unreachable case arm " + (xaSymKeyDisp(k) + (" not in " + xaSymDescDisp(ms)))));
    } else if ((nm === null)) {
      return xaSymCaseKeysOpen(tail(ks), ms, covered);
    } else if (al_truthy(xaSymStrMemberP(nm, covered))) {
      throw new Error(("Type error: duplicate case arm '" + nm));
    } else {
      return xaSymCaseKeysOpen(tail(ks), ms, cons(nm, covered));
    }
  }
}

/**
 * Scans every clause of a `case` over a closed singleton symbol scrutinee, returning
 * `(covered-names . has-catch-all)`. `mode` 0 raises every diagnostic, 1 is the non-raising inference probe
 * and 2 the open-dispatch scan (`xa-sym-case-keys-open`, whose seen names are not a coverage set).
 */
export function xaSymCaseScan(cls: unknown, ms: unknown, covered: unknown, hasdef: unknown, mode: unknown): unknown {
  if ((cls === null)) {
    return cons(covered, hasdef);
  } else if ((pairp(head(cls)) === null)) {
    return cons(covered, hasdef);
  } else if (al_truthy(xaSymCaseDefP(head(cls)))) {
    return xaSymCaseScan(tail(cls), ms, covered, true, mode);
  } else if ((pairp(tail(head(cls))) === null)) {
    return cons(covered, hasdef);
  } else {
    const ks = xaSymCaseKeys(head(head(cls)));
    return xaSymCaseScan(tail(cls), ms, (al_equal(mode, 1n) ? xaSymCaseKeysSafe(ks, ms, covered) : (al_equal(mode, 2n) ? xaSymCaseKeysOpen(ks, ms, covered) : xaSymCaseKeysScan(ks, ms, covered))), hasdef, mode);
  }
}

/**
 * Tests whether a `case` reaches a `t`/`else` catch-all arm, stopping at the first malformed clause exactly as
 * `xa-sym-case-scan` (and `xa-gtyp-case-has-def-p`) do.
 */
export function xaSymCaseAnyDefP(cls: unknown): unknown {
  if ((pairp(cls) === null)) {
    return null;
  } else if ((pairp(head(cls)) === null)) {
    return null;
  } else if (al_truthy(xaSymCaseDefP(head(cls)))) {
    return true;
  } else if ((pairp(tail(head(cls))) === null)) {
    return null;
  } else {
    return xaSymCaseAnyDefP(tail(cls));
  }
}

/** First member of the scrutinee's closed union no arm covers, or `nil` when every member is matched. */
export function xaSymCaseMissing(ms: unknown, covered: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaSymStrMemberP(xaSymLitName(head(ms)), covered))) {
    return xaSymCaseMissing(tail(ms), covered);
  } else {
    return head(ms);
  }
}

/**
 * A literal `(quote ...)` scrutinee keeps the legacy `case` behaviour: its singleton type IS the literal, so
 * every other arm would read as unreachable, which is noise rather than a bug in the program.
 */
export function xaSymCaseScrutOkP(scrut: unknown): unknown {
  return al_bool((xaSymTypeQuoteP(scrut) === null));
}

/**
 * Full Wave-T12 `case` check: raises `duplicate case arm`, `unreachable case arm` and `non-exhaustive case`,
 * and returns `t` when the form leaves no implicit `nil` fallthrough (statically total, or a catch-all). A
 * `case` with a catch-all is an open dispatch: unless `strictdef` says the closed type was declared, its keys
 * get only the open scan, so an inferred type never turns a legal legacy arm into a compile error.
 */
export function xaSymCaseVerify(ms: unknown, cls: unknown, strictdef: unknown): unknown {
  const isopen = ((strictdef === null) ? xaSymCaseAnyDefP(cls) : null);
  const sc = xaSymCaseScan(cls, ms, null, null, (al_truthy(isopen) ? 2n : 0n));
  const miss = (al_truthy(isopen) ? null : xaSymCaseMissing(ms, head(sc)));
  if ((miss === null)) {
    return true;
  } else if ((!(tail(sc) === null))) {
    return true;
  } else {
    throw new Error(("Type error: non-exhaustive case on " + (xaSymDescDisp(ms) + (": missing " + xaSymDisp(miss)))));
  }
}

/**
 * Non-raising exhaustiveness probe so type INFERENCE keeps the exact join of a statically total `case`
 * (returning `t`) without turning a speculative inference round into a compile error.
 */
export function xaSymCaseExhP(ms: unknown, cls: unknown): unknown {
  const sc = xaSymCaseScan(cls, ms, null, null, 1n);
  return (al_bool((!(tail(sc) === null))) || al_bool((xaSymCaseMissing(ms, head(sc)) === null)));
}

/**
 * Generic-pass entry: verifies a `case` whose scrutinee has a closed singleton symbol type and reports
 * whether the form is total; every other scrutinee keeps the caller's `hasdef`. Declared closed unions of
 * two or more members (`("or" ms)` without `'inf`) keep the unreachable-arm typo check even under a catch-all,
 * while inferred branch joins and narrowed unions (`("or" ms 'inf)`) and lone singletons keep the open scan.
 */
export function xaSymCaseChkGen(scrut: unknown, vt: unknown, cls: unknown, hasdef: unknown): unknown {
  if ((xaSymCaseScrutOkP(scrut) === null)) {
    return hasdef;
  } else {
    const ms = xaSymMembersGen(vt);
    if ((ms === null)) {
      return hasdef;
    } else {
      return al_or(
        xaSymCaseVerify(ms, cls, (pairp(tail(ms)) && al_bool((xaSymOrInfP(vt) === null)))),
        () => hasdef
      );
    }
  }
}

/** Generic-pass inference entry: the non-raising exhaustiveness probe behind the exact `case` join. */
export function xaSymCaseExhGen(scrut: unknown, vt: unknown, cls: unknown, hasdef: unknown): unknown {
  if (((!(hasdef === null)) || (xaSymCaseScrutOkP(scrut) === null))) {
    return hasdef;
  } else {
    const ms = xaSymMembersGen(vt);
    if ((ms === null)) {
      return hasdef;
    } else {
      return xaSymCaseExhP(ms, cls);
    }
  }
}

/**
 * Expression-position entry of the generic pass. A `case` in value position is reached through
 * `xa-gtyp-eval`, which must raise the same missing / unreachable / quoted-key diagnostics the statement
 * position raises; only a SPECULATIVE inference round (`isinf`, the return-type fixpoint and the bottom
 * probe, which re-run a body and throw the result away) keeps the non-raising probe, so a round that is
 * discarded can never fail a build.
 */
export function xaSymCaseChkEval(scrut: unknown, vt: unknown, cls: unknown, hasdef: unknown, isinf: unknown): unknown {
  if ((isinf === null)) {
    return xaSymCaseChkGen(scrut, vt, cls, hasdef);
  } else {
    return xaSymCaseExhGen(scrut, vt, cls, hasdef);
  }
}

/**
 * Mono-pass entry: raises the Wave-T12 `case` diagnostics (the legacy pass runs first, so it owns the
 * message) and reports that a statically total `case` leaves no implicit `nil` fallthrough to check. Declared
 * multi-member unions `(or ...)` keep the unreachable-arm check under a catch-all, while false-branch narrowed
 * `(or-inf ...)` unions and lone singletons get the open scan.
 */
export function xaSymCaseExhMono(scrut: unknown, cls: unknown, env: unknown, state: unknown): unknown {
  if ((xaSymCaseScrutOkP(scrut) === null)) {
    return null;
  } else {
    const vt = xaTypInferVal(scrut, env, state);
    const ms = xaSymMembersMono(vt);
    const isinf = (pairp(vt) && al_eq(head(vt), sym("or-inf")));
    if ((ms === null)) {
      return null;
    } else {
      return xaSymCaseVerify(ms, cls, (pairp(tail(ms)) && al_bool((isinf === null))));
    }
  }
}

/**
 * Coarse mono-pass compatibility between a length-indexed vector descriptor and another type code: a
 * length-indexed vector interoperates with its own unindexed kind (and `vec` with tuples/structs), while
 * precise length agreement is enforced by the generic checker.
 */
export function xaTypVecnCompatP(t1: unknown, t2: unknown): unknown {
  const k1 = xaTypVecnKind(t1);
  const k2 = xaTypVecnKind(t2);
  if (((!(k1 === null)) && (!(k2 === null)))) {
    return al_equal(k1, k2);
  } else if ((!(k1 === null))) {
    return (
      al_equal(t2, k1)
        ? true
        : (al_equal(k1, "vec") ? al_or(xaTypIsTupP(t2), () => xaTypIsStructP(t2)) : null)
    );
  } else {
    return (
      al_equal(t1, k2)
        ? true
        : (al_equal(k2, "vec") ? al_or(xaTypIsTupP(t1), () => xaTypIsStructP(t1)) : null)
    );
  }
}

/**
 * Tests whether `nil` inhabits some member of a mono union descriptor (`nil`, `bool`, `list`, or a
 * nullable `opt:` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
 */
export function xaTypNilOkSomeP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((al_equal(head(ms), "nil") ||
    al_equal(head(ms), "bool") ||
    al_equal(head(ms), "list") ||
    al_truthy(xaTypIsOptP(head(ms))) ||
    (pairp(head(ms)) && al_eq(head(head(ms)), sym("opt"))))) {
    return true;
  } else {
    return xaTypNilOkSomeP(tail(ms));
  }
}

/**
 * Tests whether actual type `ta` is mono-compatible with some member of an expected union descriptor,
 * keeping the widening direction (`i64` flows into `(or int str)`, `int` does not flow into `(or i64 str)`).
 */
export function xaTypCompatIntoSomeP(ms: unknown, ta: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaTypCompatP(ta, head(ms)))) {
    return true;
  } else {
    return xaTypCompatIntoSomeP(tail(ms), ta);
  }
}

/** Tests whether any member of a union descriptor is mono-compatible with `tk`. */
export function xaTypCompatSomeP(ms: unknown, tk: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaTypCompatP(head(ms), tk))) {
    return true;
  } else {
    return xaTypCompatSomeP(tail(ms), tk);
  }
}

/**
 * Exact-integer and numeric widening lattice shared by unification, container element positions and branch
 * joins: `i64 <: int <: num` and `f64 <: num` hold one way only, while signed 62..64-bit integer literals
 * (`"i64b"`) widen to `i64`, `int`, and `num` without matching non-numeric types or nominal newtypes.
 */
export function xaGtypNumWidenOkP(t1: unknown, t2: unknown): unknown {
  if (al_equal(t2, "num")) {
    return xaStrIn(t1, "i64", "i64b", "int", "f64", "num");
  } else if (al_equal(t2, "int")) {
    return xaStrIn(t1, "i64", "i64b", "int");
  } else if (al_equal(t2, "i64")) {
    return al_equal(t1, "i64b");
  } else {
    return null;
  }
}

/** Tests whether a normalized base name is one of the numeric scalars (including signed 64-bit literals `"i64b"`). */
export function xaGtypNumBaseP(s: unknown): unknown {
  return xaStrIn(s, "i64", "i64b", "int", "f64", "num");
}

/**
 * Least upper bound of two numeric scalar bases, or `nil` when the pair has no exact-integer/num join (keeping
 * the legacy `i64` vs `f64` join, while joining `"i64"` and `"i64b"` to `"i64"`).
 */
export function xaGtypNumJoinBase(s1: unknown, s2: unknown): unknown {
  if (((al_truthy(xaGtypNumBaseP(s1)) ? xaGtypNumBaseP(s2) : null) === null)) {
    return null;
  } else if ((al_truthy(xaStrIn(s1, "i64", "i64b")) && al_truthy(xaStrIn(s2, "i64", "i64b")))) {
    return "i64";
  } else if (((xaStrIn(s1, "int", "num") === null) && (xaStrIn(s2, "int", "num") === null))) {
    return null;
  } else if ((al_truthy(xaStrIn(s1, "i64", "i64b", "int")) && al_truthy(xaStrIn(s2, "i64", "i64b", "int")))) {
    return "int";
  } else {
    return "num";
  }
}

