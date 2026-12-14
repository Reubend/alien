// [Alien pure view (ts) | 193 fns, 0 structs | 0 effectful]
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

/** Validates `case` clauses, rejecting improper key lists and multiple `else`/`t` defaults. */
export function xalValidCaseClausesP(cls: unknown, seenDef: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl)) && (xalProperListLen(cl) >= 2n)))) {
      return null;
    } else {
      const k = head(cl);
      if ((al_eq(k, sym("else")) || al_eq(k, true))) {
        if (al_truthy(seenDef)) {
          return null;
        } else {
          return xalValidCaseClausesP(tail(cls), true);
        }
      } else if ((pairp(k) && (!al_truthy(xalProperListP(k))))) {
        return null;
      } else {
        return xalValidCaseClausesP(tail(cls), seenDef);
      }
    }
  }
}

/** Scans `case` clauses for one keyed by a bare vector literal `#(a ...)`, stopping at the first non-clause. */
export function xalCaseBareVecKeyLoop(cls: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else if ((pairp(head(cls)) && vecp(head(head(cls))))) {
    return true;
  } else {
    return xalCaseBareVecKeyLoop(tail(cls));
  }
}

/**
 * Detects a `case` form (given its arguments, scrutinee first) with a bare vector clause key: the compiler reads it as
 * the key list `(__xa_vec_lit a ...)`, which the vector-alternative model would misstate, so extraction fails closed.
 */
export function xalCaseBareVecKeyP(args: unknown): unknown {
  return (pairp(args) ? xalCaseBareVecKeyLoop(tail(args)) : null);
}

/**
 * Runtime `case` key semantics (observed): an atom key is one alternative, a list key is a set of
 * alternatives (each compared with `equal`), nil / () is the empty set (never matches).
 * Collects the alternative datums from a parenthesized `case` key list.
 */
export function xalCaseKeyList(xs: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xalCaseKeyList(tail(xs), cons(head(xs), acc));
  } else {
    return reverse(acc);
  }
}

/** Normalizes a `case` clause key into its list of `equal`-matched alternatives (empty for `nil`). */
export function xalCaseKeyAlts(key: unknown, acc: unknown): unknown {
  if ((key === null)) {
    return null;
  } else if (pairp(key)) {
    return xalCaseKeyList(key, acc);
  } else {
    return [key];
  }
}

/** Emits nested `aCaseHit __xal_sc [...]` checks for `case` arms, short-circuiting on `else`/`t`. */
export function xalEmitCaseClauses(clauses: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((clauses === null)) {
    return "AVal.nil";
  } else {
    const cl = head(clauses);
    const key = head(cl);
    const body = xalEmitProgn(tail(cl), nf, intVars, tenv, bvars);
    if ((al_eq(key, sym("else")) || al_eq(key, true))) {
      return body;
    } else {
      return ("(if aTruth (aCaseHit __xal_sc [" + xalJoin(xalEmitDatumList(xalCaseKeyAlts(key, null), null), ", ") + "])" + " then " + body + " else " + xalEmitCaseClauses(tail(clauses), nf, intVars, tenv, bvars) + ")");
    }
  }
}

/** Rebuilds a reversed `(list p1 p2 ...)` pattern into nested `(cons p1 (cons p2 nil))` patterns. */
export function xalDesugarListPatRev(rpats: unknown, acc: unknown): unknown {
  if ((rpats === null)) {
    return acc;
  } else {
    return xalDesugarListPatRev(tail(rpats), [sym("cons"), head(rpats), acc]);
  }
}

/** Desugars a `match` `(list ...)` pattern into nested `cons` patterns ending in `nil`. */
export function xalDesugarListPat(pats: unknown): unknown {
  return xalDesugarListPatRev(reverse(pats), null);
}

/** Accumulates element-wise `aVecRef` pattern-match conditions across vector/struct/variant fields. */
export function xalAvalPatVecConds(pats: unknown, sv: unknown, idx: unknown, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    const acc1 = xalAvalPatConds(head(pats), ("(aVecRef " + sv + " (AVal.int " + al_str(idx) + "))"), vmap, smap, acc);
    return xalAvalPatVecConds(tail(pats), sv, al_wrap((idx + 1n)), vmap, smap, acc1);
  }
}

/** Combines a non-empty list of Lean `Option Bool` pattern-condition expressions using `aPatAnd`. */
export function xalAvalJoinPatConds(conds: unknown): unknown {
  return xalFoldLeft("aPatAnd", tail(conds), head(conds));
}

/** Disjunctively combines per-alternative Lean `Option Bool` predicates for an `(or ...)` match pattern. */
export function xalAvalOrConds(alts: unknown, sv: unknown, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return reverse(acc);
  } else {
    const cs = reverse(xalAvalPatConds(head(alts), sv, vmap, smap, null));
    const cstr = ((cs === null) ? "(some true)" : xalAvalJoinPatConds(cs));
    return xalAvalOrConds(tail(alts), sv, vmap, smap, cons(cstr, acc));
  }
}

/** Compiles an Alien `match` pattern into Lean `Option Bool` predicates over the scrutinee (`none` means opaque/unmodelled). */
export function xalAvalPatConds(pat: unknown, sv: unknown, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if (al_truthy(xalT18aPatP(pat))) {
    return xalT18aPatConds(pat, sv, vmap, smap, acc);
  } else if ((pat === null)) {
    return cons(("(some (decide (" + sv + " = AVal.nil)))"), acc);
  } else if (al_eq(pat, true)) {
    return cons(("(some (decide (" + sv + " = aTrue)))"), acc);
  } else if ((numberp(pat) || stringp(pat))) {
    return cons(("(some (decide (" + sv + " = " + xalEmitDatum(pat) + ")))"), acc);
  } else if (vecp(pat)) {
    return cons(("(aPatEq " + sv + " " + xalEmitDatum(pat) + ")"), acc);
  } else if (symbolp(pat)) {
    if (al_eq(pat, sym("_"))) {
      return acc;
    } else if (((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))) {
      const vi = (vmap.get(pat) ?? null);
      const tag = xalDataTag(al_at(vi, 0n), al_at(vi, 1n));
      const c0 = ("(some (aTruth (aVecP " + sv + ")))");
      const c1 = ("(some (decide (aVecLen " + sv + " = AVal.int 1)))");
      const c2 = ("(aPatDataTag " + sv + " " + xalLeanStr(tag) + ")");
      return cons(c2, cons(c1, cons(c0, acc)));
    } else {
      return acc;
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    const hd = head(pat);
    const args = tail(pat);
    if ((al_eq(hd, sym("quote")) && (xalProperListLen(args) === 1n))) {
      return cons(("(aPatEq " + sv + " " + xalEmitDatum(head(args)) + ")"), acc);
    } else if (al_eq(hd, sym("__xa_vec_lit"))) {
      return cons(("(aPatEq " + sv + " " + xalEmitDatum(pat) + ")"), acc);
    } else if (al_eq(hd, sym("or"))) {
      if ((args === null)) {
        return cons("(some false)", acc);
      } else {
        const aconds = xalAvalOrConds(args, sv, vmap, smap, null);
        return cons(xalFoldLeft("aPatOr", tail(aconds), head(aconds)), acc);
      }
    } else if (al_eq(hd, sym("list"))) {
      return xalAvalPatConds(xalDesugarListPat(args), sv, vmap, smap, acc);
    } else if ((al_eq(hd, sym("cons")) && (xalProperListLen(args) === 2n))) {
      const __th_1 = acc;
      const __th_2 = cons(("(some (aTruth (aPairp " + sv + ")))"), __th_1);
      const __th_3 = xalAvalPatConds(nth(0n, args), ("(aCar " + sv + ")"), vmap, smap, __th_2);
      return xalAvalPatConds(nth(1n, args), ("(aCdr " + sv + ")"), vmap, smap, __th_3);
    } else if (al_eq(hd, sym("vec"))) {
      const k = xalProperListLen(args);
      const acc1 = cons(
        ("(some (decide (aVecLen " + sv + " = AVal.int " + al_str(k) + ")))"),
        cons(("(some (aTruth (aVecP " + sv + ")))"), acc)
      );
      return xalAvalPatVecConds(args, sv, 0n, vmap, smap, acc1);
    } else if (((!(vmap === null)) && vmap.has(hd))) {
      const vi = (vmap.get(hd) ?? null);
      const k = xalProperListLen(al_at(vi, 2n));
      if ((!(xalProperListLen(args) === k))) {
        return cons("(some false)", acc);
      } else {
        const tag = xalDataTag(al_at(vi, 0n), al_at(vi, 1n));
        const c0 = ("(some (aTruth (aVecP " + sv + ")))");
        const c1 = ("(some (decide (aVecLen " + sv + " = AVal.int " + al_str(al_wrap((k + 1n))) + ")))");
        const c2 = ("(aPatDataTag " + sv + " " + xalLeanStr(tag) + ")");
        return xalAvalPatVecConds(args, sv, 1n, vmap, smap, cons(c2, cons(c1, cons(c0, acc))));
      }
    } else if (((!(smap === null)) && smap.has(hd))) {
      const sr = (smap.get(hd) ?? null);
      const k = xalProperListLen(al_at(sr, 1n));
      if ((!(xalProperListLen(args) === k))) {
        return cons("(some false)", acc);
      } else {
        const gpred = xalStructGuardPred(hd, sr);
        const c0 = ("(some (" + gpred + " " + sv + "))");
        return xalAvalPatVecConds(args, sv, 1n, vmap, smap, cons(c0, acc));
      }
    } else {
      return cons("(some false)", acc);
    }
  } else {
    return cons("(some false)", acc);
  }
}

/** Accumulates `aVecRef` field bindings for sub-patterns of a vector, struct, or data-variant pattern. */
export function xalAvalPatVecBinds(pats: unknown, sv: unknown, idx: unknown, vmap: unknown, smap: unknown, bnds: unknown, bvs: unknown): unknown {
  if ((pats === null)) {
    return cons(bnds, bvs);
  } else {
    const res = xalAvalPatBinds(head(pats), ("(aVecRef " + sv + " (AVal.int " + al_str(idx) + "))"), vmap, smap, bnds, bvs);
    return xalAvalPatVecBinds(tail(pats), sv, al_wrap((idx + 1n)), vmap, smap, head(res), tail(res));
  }
}

/**
 * Extracts Lean `(var . scrutinee-projection)` bindings introduced by a `match` pattern (an `else` left after
 * `xal-mnorm-pat` binds like any variable).
 */
export function xalAvalPatBinds(pat: unknown, sv: unknown, vmap: unknown, smap: unknown, bnds: unknown, bvs: unknown): unknown {
  if (al_truthy(xalT18aPatP(pat))) {
    return xalT18aPatBinds(pat, sv, vmap, smap, bnds, bvs);
  } else if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return cons(bnds, bvs);
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) ||
      ((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null)))) {
      return cons(bnds, bvs);
    } else {
      return cons(cons(cons(xalLeanVar(pat), sv), bnds), cons(pat, bvs));
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    const hd = head(pat);
    const args = tail(pat);
    if (al_eq(hd, sym("quote"))) {
      return cons(bnds, bvs);
    } else if (al_eq(hd, sym("list"))) {
      return xalAvalPatBinds(xalDesugarListPat(args), sv, vmap, smap, bnds, bvs);
    } else if ((al_eq(hd, sym("cons")) && (xalProperListLen(args) === 2n))) {
      const r1 = xalAvalPatBinds(nth(0n, args), ("(aCar " + sv + ")"), vmap, smap, bnds, bvs);
      return xalAvalPatBinds(nth(1n, args), ("(aCdr " + sv + ")"), vmap, smap, head(r1), tail(r1));
    } else if (al_eq(hd, sym("vec"))) {
      return xalAvalPatVecBinds(args, sv, 0n, vmap, smap, bnds, bvs);
    } else if ((((!(vmap === null)) && vmap.has(hd)) || ((!(smap === null)) && smap.has(hd)))) {
      return xalAvalPatVecBinds(args, sv, 1n, vmap, smap, bnds, bvs);
    } else {
      return cons(bnds, bvs);
    }
  } else {
    return cons(bnds, bvs);
  }
}

/** Wraps an emitted match arm body in nested Lean `let` bindings for all pattern variables. */
export function xalAvalWrapBindsRev(rbnds: unknown, bstr: unknown): unknown {
  if ((rbnds === null)) {
    return bstr;
  } else {
    const b = head(rbnds);
    return xalAvalWrapBindsRev(tail(rbnds), ("(let " + head(b) + " := " + tail(b) + "; " + bstr + ")"));
  }
}

/** Reports whether any sub-pattern in an `(or ...)` list matches a declared `data` ADT constructor. */
export function xalPatListHasAdtP(pats: unknown, vmap: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else if (al_truthy(xalPatHasAdtP(head(pats), vmap))) {
    return true;
  } else {
    return xalPatListHasAdtP(tail(pats), vmap);
  }
}

/** Checks whether a single pattern references a `data` variant constructor (including inside `or`). */
export function xalPatHasAdtP(pat: unknown, vmap: unknown): unknown {
  if ((symbolp(pat) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, sym("else")))) &&
    (!(al_eq(pat, sym("_")))) &&
    vmap.has(pat))) {
    return true;
  } else if ((pairp(pat) &&
    symbolp(head(pat)) &&
    al_truthy(xalnTagP(pat, sym("or"))) &&
    al_truthy(xalProperListP(pat)))) {
    return xalPatListHasAdtP(tail(pat), vmap);
  } else if ((pairp(pat) && symbolp(head(pat)) && vmap.has(head(pat)))) {
    return true;
  } else {
    return null;
  }
}

/** Detects ADT matches so a bare `t` arm acts as a wildcard fallback matching compiler semantics. */
export function xalMatchHasAdtP(clauses: unknown, vmap: unknown): unknown {
  if (((clauses === null) || (vmap === null))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xalMatchHasAdtP(tail(clauses), vmap);
    } else if (al_truthy(xalPatHasAdtP(head(cl), vmap))) {
      return true;
    } else {
      return xalMatchHasAdtP(tail(clauses), vmap);
    }
  }
}

/**
 * Recognizes a bare `t` alternative of an `(or ...)` pattern: a literal `t`, never an ADT wildcard (an `else`
 * alternative is an ordinary binder).
 */
export function xalPatOrLitTP(pat: unknown): unknown {
  return al_eq(pat, true);
}

/** Tags each match clause with whether it originated from an expanded `(or ...)` pattern. */
export function xalTagMatchClauses(clauses: unknown, fromOr: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return reverse(acc);
  } else {
    return xalTagMatchClauses(tail(clauses), fromOr, cons([head(clauses), fromOr], acc));
  }
}

/** Expands an `(or p1 p2 ...)` arm into individual tagged clauses so `t`/`else` inside `or` stays literal. */
export function xalMatchExpandOrTaggedRev(ralts: unknown, restCl: unknown, rest: unknown): unknown {
  if ((ralts === null)) {
    return rest;
  } else {
    return xalMatchExpandOrTaggedRev(tail(ralts), restCl, cons([cons(head(ralts), restCl), true], rest));
  }
}

/** Expands reversed `(or ...)` pattern alternatives into separate clauses sharing the same guard and body. */
export function xalMatchExpandOrClausesRev(ralts: unknown, restCl: unknown, rest: unknown): unknown {
  if ((ralts === null)) {
    return rest;
  } else {
    return xalMatchExpandOrClausesRev(tail(ralts), restCl, cons(cons(head(ralts), restCl), rest));
  }
}

/** Flattens nested top-level `(or ...)` alternatives in order, as the runtime does: `(or (or a b) c)` = `(or a b c)`. */
export function xalOrPatFlatAlts(pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return reverse(acc);
  } else if ((pairp(head(pats)) &&
    al_truthy(xalProperListP(head(pats))) &&
    al_truthy(xalnTagP(head(pats), sym("or"))))) {
    return xalOrPatFlatAlts(tail(pats), xalRevAppend(xalOrPatFlatAlts(cdar(pats), null), acc));
  } else {
    return xalOrPatFlatAlts(tail(pats), cons(head(pats), acc));
  }
}

/** One masked 32-bit FNV-1a mixing step; the mask keeps every intermediate inside the 61-bit fixnum range. */
export function xalDigestStep(h: unknown, b: unknown, p: unknown): unknown {
  return (al_wrap(((h ^ b) * p)) & 4294967295n);
}

/**
 * Folds every byte of `s` into four independent 32-bit lanes (distinct primes) so unrelated emitted text
 * practically never shares a digest.
 */
export function xalDigestBytes(s: unknown, i: unknown, n: unknown, h0: unknown, h1: unknown, h2: unknown, h3: unknown): unknown {
  if ((i >= n)) {
    return [h0, h1, h2, h3];
  } else {
    const b = al_at(s, i);
    return xalDigestBytes(s, al_wrap((i + 1n)), n, xalDigestStep(h0, b, 16777619n), xalDigestStep(h1, b, 16777639n), xalDigestStep(h2, b, 16777213n), xalDigestStep(h3, b, 16777259n));
  }
}

/**
 * Digests one match arm's condition, body and fallthrough text into a short decimal tag; the three byte lengths
 * are carried in the tag so no other fragment triple can re-associate into the same digest input.
 */
export function xalArmDigest(cstr: unknown, bstr: unknown, rstr: unknown): unknown {
  const h0 = xalDigestBytes(cstr, 0n, al_len(cstr), 2166136261n, 2166136287n, 2166136243n, 2166136301n);
  const h1 = xalDigestBytes(bstr, 0n, al_len(bstr), al_at(h0, 0n), al_at(h0, 1n), al_at(h0, 2n), al_at(h0, 3n));
  const h2 = xalDigestBytes(rstr, 0n, al_len(rstr), al_at(h1, 0n), al_at(h1, 1n), al_at(h1, 2n), al_at(h1, 3n));
  return (al_str(al_len(cstr)) + "-" + al_str(al_len(bstr)) + "-" + al_str(al_len(rstr)) + "-" + al_str(al_at(h2, 0n)) + "-" + al_str(al_at(h2, 1n)) + "-" + al_str(al_at(h2, 2n)) + "-" + al_str(al_at(h2, 3n)));
}

/**
 * Builds one Lean `match` arm test: a decided pattern result picks the arm body or the fallthrough outright, while an
 * undecidable (`none`) result keeps BOTH branches live behind the model-dependent `aUnmodelled` marker. Collapsing the
 * `none` case to the marker alone would discard every free variable of the arm body, guard and fallthrough, letting
 * the kernel prove unrelated calls equal. `dstr` is the fallthrough text folded into the digest (the emitted `rstr`
 * may be a thunk call), so arms differing only in body or fallthrough never share one opaque condition.
 */
export function xalMatchPatTestAs(cstr: unknown, bstr: unknown, dstr: unknown, rstr: unknown): unknown {
  return ("(if aTruth (aPatTake " + cstr + " (aUnmodelled \"match:" + xalArmDigest(cstr, bstr, dstr) + "\" __xal_m)) then " + bstr + " else " + rstr + ")");
}

/** Emits an arm test whose fallthrough text is also the digested fallthrough. */
export function xalMatchPatTest(cstr: unknown, bstr: unknown, rstr: unknown): unknown {
  return xalMatchPatTestAs(cstr, bstr, rstr, rstr);
}

/**
 * Lowers the alternatives of a guarded `(or ...)` clause (F2): a failed pattern tries the next alternative, but the
 * guard runs once, for the first matching alternative, and on failure calls `__xal_ofall` (the clauses after the
 * whole `or` clause) exactly like the runtime, instead of retrying the guard on later alternatives.
 */
export function xalEmitOrGuardAlts(alts: unknown, guard: unknown, body: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((alts === null)) {
    return "__xal_ofall ()";
  } else {
    const pat = head(alts);
    const vmap = xalTenvVmap(tenv);
    const smap = xalTenvSmap(tenv);
    const isWild = al_eq(pat, sym("_"));
    const conds = (al_truthy(isWild) ? null : reverse(xalAvalPatConds(pat, "__xal_m", vmap, smap, null)));
    const bres = (al_truthy(isWild) ? cons(null, null) : xalAvalPatBinds(pat, "__xal_m", vmap, smap, null, null));
    const newBvs = xalAppendFast(tail(bres), bvars);
    const iv2 = xalRemoveSyms(tail(bres), intVars);
    const arm = xalAvalWrapBindsRev(head(bres), ("(if aTruth " + xalEmitExpr(guard, nf, iv2, tenv, newBvs) + " then " + xalEmitProgn(body, nf, iv2, tenv, newBvs) + " else __xal_ofall ())"));
    if ((conds === null)) {
      return arm;
    } else {
      const cstr = xalAvalJoinPatConds(conds);
      const rstr = xalEmitOrGuardAlts(tail(alts), guard, body, nf, intVars, tenv, bvars);
      return xalMatchPatTest(cstr, arm, rstr);
    }
  }
}

/** Distributes nested `(or ...)` patterns inside constructor arguments into flat alternatives (bounded by `cap`). */
export function xalDistPatOr(pat: unknown, cap: unknown): unknown {
  if ((cap <= 0n)) {
    return [pat];
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && al_eq(head(pat), sym("or")))) {
    return xalDistPatOrAlts(tail(pat), cap, null);
  } else if ((pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    symbolp(head(pat)) &&
    (!(al_eq(head(pat), sym("quote")))) &&
    (!(al_eq(head(pat), sym("__xa_vec_lit")))))) {
    const argLists = xalDistPatArgs(tail(pat), cap);
    return xalWrapCtorArgLists(head(pat), argLists, null);
  } else {
    return [pat];
  }
}

/** Flattens alternatives of an `(or ...)` pattern during nested-`or` distribution. */
export function xalDistPatOrAlts(alts: unknown, cap: unknown, acc: unknown): unknown {
  if (((alts === null) || (cap <= 0n))) {
    return reverse(acc);
  } else {
    const xs = xalDistPatOr(head(alts), cap);
    const n = xalProperListLen(xs);
    return xalDistPatOrAlts(tail(alts), al_wrap((cap - n)), xalRevAppend(xs, acc));
  }
}

/** Cartesian-expands constructor argument lists containing nested `(or ...)` patterns up to `cap`. */
export function xalDistPatArgs(args: unknown, cap: unknown): unknown {
  if ((args === null)) {
    return [null];
  } else {
    const heads = xalDistPatOr(head(args), cap);
    const tails = xalDistPatArgs(tail(args), cap);
    return xalCartConsPats(heads, tails, cap, null);
  }
}

/** Prepends each head pattern onto every tail pattern list up to `cap` total rows. */
export function xalCartConsPats(heads: unknown, tails: unknown, cap: unknown, acc: unknown): unknown {
  if (((heads === null) || (cap <= 0n))) {
    return reverse(acc);
  } else {
    const row = xalConsEachTail(head(heads), tails, cap, null);
    const n = xalProperListLen(row);
    return xalCartConsPats(tail(heads), tails, al_wrap((cap - n)), xalRevAppend(row, acc));
  }
}

/** Prepends one head pattern onto each tail list up to `cap` entries. */
export function xalConsEachTail(h: unknown, tails: unknown, cap: unknown, acc: unknown): unknown {
  if (((tails === null) || (cap <= 0n))) {
    return reverse(acc);
  } else {
    return xalConsEachTail(h, tail(tails), al_wrap((cap - 1n)), cons(cons(h, head(tails)), acc));
  }
}

/** Wraps each distributed constructor argument list back with its constructor head symbol. */
export function xalWrapCtorArgLists(hd: unknown, argLists: unknown, acc: unknown): unknown {
  if ((argLists === null)) {
    return reverse(acc);
  } else {
    return xalWrapCtorArgLists(hd, tail(argLists), cons(cons(hd, head(argLists)), acc));
  }
}

/**
 * Computes an O(arm)-time Merkle-chained arm digest committing to `cstr`, `bstr`, `rem-len`, and the
 * 128-bit running digest `rh` of the entire remaining fallthrough chain.
 */
// local
function xalArmDigestMerkle(cstr: string, bstr: string, remLen: bigint, rh: unknown): string {
  const rsig = (al_str(remLen) + "-" + al_str(al_at(rh, 0n)) + "-" + al_str(al_at(rh, 1n)) + "-" + al_str(al_at(rh, 2n)) + "-" + al_str(al_at(rh, 3n)));
  const h0 = xalDigestBytes(cstr, 0n, al_len(cstr), 2166136261n, 2166136287n, 2166136243n, 2166136301n);
  const h1 = xalDigestBytes(bstr, 0n, al_len(bstr), al_at(h0, 0n), al_at(h0, 1n), al_at(h0, 2n), al_at(h0, 3n));
  const h2 = xalDigestBytes(rsig, 0n, al_len(rsig), al_at(h1, 0n), al_at(h1, 1n), al_at(h1, 2n), al_at(h1, 3n));
  return (al_str(al_len(cstr)) + "-" + al_str(al_len(bstr)) + "-" + al_str(remLen) + "-" + al_str(al_at(h2, 0n)) + "-" + al_str(al_at(h2, 1n)) + "-" + al_str(al_at(h2, 2n)) + "-" + al_str(al_at(h2, 3n)));
}

/** Tail-recursively folds <= 64 collected match frames with exact full-fallthrough FNV-1a arm digests. */
// local
function xalEmitMatchFoldExact(frames: unknown, acc: string): string {
  if ((frames === null)) {
    return acc;
  } else {
    const fr = head(frames);
    const kind = al_at(fr, 0n);
    const a = al_at(fr, 1n);
    const b = al_at(fr, 2n);
    const nxt = (al_eq(kind, sym("plain")) ? xalMatchPatTest(a, b, acc) : (al_eq(kind, sym("or-guard")) ? ("(let __xal_ofall := fun (_ : Unit) => " + acc + "; " + a + ")") : ((a === null) ? ("(let __xal_fall := fun (_ : Unit) => " + acc + "; " + b + ")") : ("(let __xal_fall := fun (_ : Unit) => " + acc + "; " + xalMatchPatTestAs(a, b, acc, "__xal_fall ()") + ")"))));
    return xalEmitMatchFoldExact(tail(frames), nxt);
  }
}

/** Tail-recursively folds > 64 collected match frames in O(N) time using Merkle-chained digests and one `bytes-concat`. */
// local
function xalEmitMatchFoldFast(frames: unknown, base: string, remLen: bigint, rh: unknown, pfxs: unknown, revSfxs: unknown): string {
  if ((frames === null)) {
    return bytesConcat(xalRevAppend(reverse(pfxs), cons(base, reverse(revSfxs))));
  } else {
    const fr = head(frames);
    const kind = al_at(fr, 0n);
    const a = al_at(fr, 1n);
    const b = al_at(fr, 2n);
    const ps = (al_eq(kind, sym("plain")) ? (() => {
      const tag = xalArmDigestMerkle(a, b, remLen, rh);
      return cons(
        ("(if aTruth (aPatTake " + a + " (aUnmodelled \"match:" + tag + "\" __xal_m)) then " + b + " else "),
        ")"
      );
    })() : (al_eq(kind, sym("or-guard")) ? cons("(let __xal_ofall := fun (_ : Unit) => ", ("; " + a + ")")) : ((a === null) ? cons("(let __xal_fall := fun (_ : Unit) => ", ("; " + b + ")")) : (() => {
      const tag = xalArmDigestMerkle(a, b, remLen, rh);
      return cons(
        "(let __xal_fall := fun (_ : Unit) => ",
        ("; (if aTruth (aPatTake " + a + " (aUnmodelled \"match:" + tag + "\" __xal_m)) then " + b + " else __xal_fall ()))")
      );
    })())));
    const pfx = head(ps);
    const sfx = tail(ps);
    const nlen = al_wrap((remLen + al_wrap((al_len(pfx) + al_len(sfx)))));
    const h1 = xalDigestBytes(pfx, 0n, al_len(pfx), al_at(rh, 0n), al_at(rh, 1n), al_at(rh, 2n), al_at(rh, 3n));
    const h2 = xalDigestBytes(sfx, 0n, al_len(sfx), al_at(h1, 0n), al_at(h1, 1n), al_at(h1, 2n), al_at(h1, 3n));
    return xalEmitMatchFoldFast(tail(frames), base, nlen, h2, cons(pfx, pfxs), cons(sfx, revSfxs));
  }
}

/** Selects exact FNV-1a folding for <= 64 arms and O(N) Merkle-chained folding for wide matches. */
// local
function xalEmitMatchFinish(frames: unknown, nFr: bigint, base: string): string {
  if ((nFr <= 64n)) {
    return xalEmitMatchFoldExact(frames, base);
  } else {
    const bh = xalDigestBytes(base, 0n, al_len(base), 2166136261n, 2166136287n, 2166136243n, 2166136301n);
    return xalEmitMatchFoldFast(frames, base, al_len(base), bh, null, null);
  }
}

/** Tail-recursively collects compiled match arm frames in O(1) stack before folding onto the fallthrough base. */
// local
function xalEmitMatchCollect(clauses: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown, isAdt: unknown, nFr: bigint, frames: unknown): string {
  if ((clauses === null)) {
    return xalEmitMatchFinish(frames, nFr, "AVal.nil");
  } else {
    const item = head(clauses);
    const cl = (vecp(item) ? al_at(item, 0n) : item);
    const fromOr = (vecp(item) ? al_at(item, 1n) : null);
    const sr = xalSplitMatchClause(cl);
    if ((al_at(sr, 0n) === null)) {
      return xalEmitMatchCollect(tail(clauses), nf, intVars, tenv, bvars, isAdt, nFr, frames);
    } else if (al_truthy(xalT18aClauseP(sr))) {
      if (al_eq(al_at(sr, 1n), sym("__xt18a_end"))) {
        return xalEmitMatchFinish(frames, nFr, "(AVal.err \"Match failure\")");
      } else {
        const pr = xalT18aPrepClause(sr, nf, intVars, tenv, bvars);
        return xalEmitMatchCollect(tail(clauses), nf, intVars, tenv, bvars, isAdt, al_wrap((nFr + 1n)), cons([sym("guard"), head(pr), tail(pr)], frames));
      }
    } else {
      const pat = al_at(sr, 1n);
      const hasg = al_at(sr, 2n);
      const guard = al_at(sr, 3n);
      const body0 = al_at(sr, 4n);
      const body = ((body0 === null) ? [null] : body0);
      const topOr = (pairp(pat) ? (al_truthy(xalProperListP(pat)) ? xalnTagP(pat, sym("or")) : null) : null);
      const nestedOr = ((!al_truthy(topOr)) ? xalPatHasOrP(pat) : null);
      if ((al_truthy(topOr) || al_truthy(nestedOr))) {
        const alts = (al_truthy(topOr) ? tail(pat) : xalDistPatOr(pat, 64n));
        if ((alts === null)) {
          return xalEmitMatchCollect(tail(clauses), nf, intVars, tenv, bvars, isAdt, nFr, frames);
        } else if (al_truthy(hasg)) {
          const ob = xalEmitOrGuardAlts(xalOrPatFlatAlts(alts, null), guard, body, nf, intVars, tenv, bvars);
          return xalEmitMatchCollect(tail(clauses), nf, intVars, tenv, bvars, isAdt, al_wrap((nFr + 1n)), cons([sym("or-guard"), ob, ""], frames));
        } else {
          return xalEmitMatchCollect(xalMatchExpandOrTaggedRev(reverse(alts), tail(cl), tail(clauses)), nf, intVars, tenv, bvars, isAdt, nFr, frames);
        }
      } else {
        const vmap = xalTenvVmap(tenv);
        const smap = xalTenvSmap(tenv);
        const isWild = (
          al_eq(pat, sym("_"))
            ? true
            : ((!al_truthy(fromOr)) ? (al_eq(pat, true) ? isAdt : null) : null)
        );
        const conds = (al_truthy(isWild) ? null : reverse(xalAvalPatConds(pat, "__xal_m", vmap, smap, null)));
        const bres = (al_truthy(isWild) ? cons(null, null) : xalAvalPatBinds(pat, "__xal_m", vmap, smap, null, null));
        const rbnds = head(bres);
        const newBvs = xalAppendFast(tail(bres), bvars);
        const iv2 = xalRemoveSyms(tail(bres), intVars);
        const rawBstr = xalEmitProgn(body, nf, iv2, tenv, newBvs);
        if (al_truthy(hasg)) {
          const gstr = xalEmitExpr(guard, nf, iv2, tenv, newBvs);
          const gbody = xalAvalWrapBindsRev(rbnds, ("(if aTruth " + gstr + " then " + rawBstr + " else __xal_fall ())"));
          const cstr = ((conds === null) ? null : xalAvalJoinPatConds(conds));
          return xalEmitMatchCollect(tail(clauses), nf, intVars, tenv, bvars, isAdt, al_wrap((nFr + 1n)), cons([sym("guard"), cstr, gbody], frames));
        } else {
          const bstr = xalAvalWrapBindsRev(rbnds, rawBstr);
          if ((conds === null)) {
            return xalEmitMatchFinish(frames, nFr, bstr);
          } else {
            return xalEmitMatchCollect(tail(clauses), nf, intVars, tenv, bvars, isAdt, al_wrap((nFr + 1n)), cons([sym("plain"), xalAvalJoinPatConds(conds), bstr], frames));
          }
        }
      }
    }
  }
}

/** Compiles `match` clauses (including `:when` guards and `or` patterns) into Lean conditionals with fallthrough thunks. */
export function xalEmitMatchClauses(clauses: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown, isAdt: unknown): unknown {
  return xalEmitMatchCollect(clauses, nf, intVars, tenv, bvars, isAdt, 0n, null);
}

/** Translates a `match` form into Lean, propagating `AVal.err` scrutinees before testing pattern arms. */
export function xalEmitMatch(scrut: unknown, clauses: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  const isAdt = xalMatchHasAdtP(clauses, xalTenvVmap(tenv));
  return ("(let __xal_m := " + xalEmitExpr(scrut, nf, intVars, tenv, bvars) + "; if aIsErr __xal_m then __xal_m else " + xalEmitMatchClauses(xalTagMatchClauses(clauses, null, null), nf, intVars, tenv, bvars, isAdt) + ")");
}

/** Removes every occurrence of a shadowed symbol from a variable list (such as `int-vars`). */
export function xalRemoveSym(sym_2: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalRemoveSym(sym_2, tail(xs), (al_truthy(xalnTagP(xs, sym_2)) ? acc : cons(head(xs), acc)));
  }
}

/** Removes a list of newly bound symbols from an outer variable list to preserve lexical shadowing. */
export function xalRemoveSyms(syms: unknown, xs: unknown): unknown {
  if (((syms === null) || (xs === null))) {
    return xs;
  } else {
    return xalRemoveSyms(tail(syms), xalRemoveSym(head(syms), xs, null));
  }
}

/** Emits sequential `let*` bindings as nested Lean `let` expressions while tracking shadowed vars. */
export function xalEmitLetStar(binds: unknown, body: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((binds === null)) {
    return xalEmitProgn(body, nf, intVars, tenv, bvars);
  } else {
    const b = head(binds);
    const vsym = xalLetLhsSym(head(b));
    const vname = xalLeanVar(vsym);
    const vexpr = xalEmitExpr(head(tail(b)), nf, intVars, tenv, bvars);
    const iv2 = xalRemoveSym(vsym, intVars, null);
    return ("(let " + vname + " := " + vexpr + "; " + xalEmitLetStar(tail(binds), body, nf, iv2, tenv, cons(vsym, bvars)) + ")");
  }
}

/** Collects encoded Lean local parameter names for a parallel `let` binding header. */
export function xalLetParamNames(binds: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return reverse(acc);
  } else {
    return xalLetParamNames(tail(binds), cons(xalLeanVar(xalLetLhsSym(head(head(binds)))), acc));
  }
}

/** Emits all parallel `let` initializer expressions under the outer lexical environment. */
export function xalLetValExprs(binds: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return reverse(acc);
  } else {
    return xalLetValExprs(tail(binds), nf, intVars, tenv, bvars, cons(xalEmitExpr(head(tail(head(binds))), nf, intVars, tenv, bvars), acc));
  }
}

/** Translates parallel `let`/`par-let` as an immediately applied Lean lambda so bindings do not see each other. */
export function xalEmitLet(binds: unknown, body: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((binds === null)) {
    return xalEmitProgn(body, nf, intVars, tenv, bvars);
  } else if ((tail(binds) === null)) {
    return xalEmitLetStar(binds, body, nf, intVars, tenv, bvars);
  } else {
    const pnames = xalLetParamNames(binds, null);
    const vexprs = xalLetValExprs(binds, nf, intVars, tenv, bvars, null);
    const bns = xalBindNames(binds, null);
    const bvars2 = xalAppendFast(bns, bvars);
    const iv2 = xalRemoveSyms(bns, intVars);
    const bstr = xalEmitProgn(body, nf, iv2, tenv, bvars2);
    return ("((fun " + xalJoin(pnames, " ") + " => " + bstr + ") " + xalJoin(vexprs, " ") + ")");
  }
}

/** Emits `__xal_mvN` temporary `let` bindings for each produced value of a `mv-let`/`bind` form. */
export function xalEmitMvTmpBinds(es: unknown, idx: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xalEmitMvTmpBinds(tail(es), al_wrap((idx + 1n)), cons(("let __xal_mv" + al_str(idx) + " := " + head(es) + "; "), acc));
  }
}

/**
 * Runtime semantics (observed): the first variable gets the producer's first value, the remaining
 * variables get the remaining values of a literal (values ...) producer or nil; a producer that is not a
 * (values ...) form yields exactly one value.  Extra values are ignored, missing ones are nil.
 */
export function xalEmitMvVars(vars: unknown, idx: unknown, nvals: unknown, bstr: unknown): unknown {
  if ((vars === null)) {
    return bstr;
  } else {
    const v = xalLeanVar(head(vars));
    return ("(let " + v + " := " + ((idx < nvals) ? ("__xal_mv" + al_str(idx)) : "AVal.nil") + "; " + xalEmitMvVars(tail(vars), al_wrap((idx + 1n)), nvals, bstr) + ")");
  }
}

/** Collects Lean `aIsDataTag` disjunct strings for every variant of an ADT declaration. */
export function xalAvalDataTagPreds(tname: unknown, vs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else {
    const v = head(vs);
    const tag = xalDataTag(tname, al_at(v, 0n));
    return xalAvalDataTagPreds(tname, tail(vs), cons(("aIsDataTag " + xalLeanStr(tag) + " __xal_v"), acc));
  }
}

/** Maps one union member type to a total `AVal -> Bool` Lean guard predicate, using model-dependent predicates for unmodeled tags. */
export function xalAvalUnionMemberPred(m: unknown, tenv: unknown): unknown {
  const smap = xalTenvSmap(tenv);
  const dmap = xalTenvDmap(tenv);
  const tps = (((!(tenv === null)) && (al_len(tenv) >= 5n)) ? al_at(tenv, 4n) : null);
  if ((m === null)) {
    return "(fun __xal_v => match __xal_v with | AVal.nil => true | _ => false)";
  } else if (symbolp(m)) {
    if (((!(tps === null)) && (!(member(m, tps) === null)))) {
      return "(fun _ => true)";
    } else {
      const s = xalUnbangTypeStr(m);
      if ((al_equal(s, "any") || al_equal(s, "val"))) {
        return "(fun _ => true)";
      } else if ((al_equal(s, "bool") || al_equal(s, "boolean"))) {
        return "aIsBoolMember";
      } else if (al_equal(s, "pid")) {
        return "aIsPid";
      } else if ((al_equal(s, "fn") || al_equal(s, "function") || al_equal(s, "slice") || al_equal(s, "future"))) {
        return ("(aIsUnmodelledTag " + xalLeanStr(s) + ")");
      } else {
        const p = xalAvalTypePredFn(m, tenv);
        if ((p === null)) {
          return "(aIsUnmodelledTag \"unknown\")";
        } else {
          return p;
        }
      }
    }
  } else if ((pairp(m) && al_truthy(xalProperListP(m)) && symbolp(head(m)))) {
    const args = tail(m);
    const s = xalUnbangTypeStr(head(m));
    if (al_equal(s, "pid")) {
      return "aIsPid";
    } else if (al_equal(s, "?")) {
      return ("(aIsOpt " + xalAvalUnionMemberPred(head(args), tenv) + ")");
    } else if (al_equal(s, "or")) {
      return ("(aIsUnion [" + xalJoin(xalAvalUnionPreds(args, tenv, null), ", ") + "])");
    } else if ((al_equal(s, "fn") || al_equal(s, "function") || al_equal(s, "future") || al_equal(s, "values"))) {
      return ("(aIsUnmodelledTag " + xalLeanStr(s) + ")");
    } else if (al_equal(s, "struct")) {
      const nm = (pairp(args) ? head(args) : null);
      if ((symbolp(nm) && (((!(smap === null)) && smap.has(nm)) || ((!(dmap === null)) && dmap.has(nm))))) {
        return xalAvalUnionMemberPred(nm, tenv);
      } else {
        return "(aIsUnmodelledTag \"unknown\")";
      }
    } else {
      const p = xalAvalTypePredFn(m, tenv);
      if ((p === null)) {
        return "(aIsUnmodelledTag \"unknown\")";
      } else {
        return p;
      }
    }
  } else {
    return "(aIsUnmodelledTag \"unknown\")";
  }
}

/** Maps a list of union member types to Lean `AVal -> Bool` predicate expressions for `aIsUnion`. */
export function xalAvalUnionPreds(ms: unknown, tenv: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xalAvalUnionPreds(tail(ms), tenv, cons(xalAvalUnionMemberPred(head(ms), tenv), acc));
  }
}

/** Maps an Alien type expression to its Lean `AVal -> Bool` runtime guard predicate (nil when no runtime check exists). */
export function xalAvalTypePredFn(ty: unknown, tenv: unknown): unknown {
  const smap = xalTenvSmap(tenv);
  const dmap = xalTenvDmap(tenv);
  const tps = (((!(tenv === null)) && (al_len(tenv) >= 5n)) ? al_at(tenv, 4n) : null);
  if ((ty === null)) {
    return null;
  } else if ((!(xalT12SymlitName(ty) === null))) {
    return ("(fun __xal_v => decide (__xal_v = AVal.sym " + xalLeanStr(xalT12SymlitName(ty)) + "))");
  } else if (symbolp(ty)) {
    if (((!(tps === null)) && (!(member(ty, tps) === null)))) {
      return null;
    } else {
      const s = xalUnbangTypeStr(ty);
      if (((al_equal(s, "num") || al_equal(s, "number")) && (!(smap === null)) && smap.has(ty))) {
        return xalStructGuardPred(ty, (smap.get(ty) ?? null));
      } else if (((al_equal(s, "num") || al_equal(s, "number")) && (!(dmap === null)) && dmap.has(ty))) {
        const disjs = xalAvalDataTagPreds(ty, al_at((dmap.get(ty) ?? null), 1n), null);
        if ((disjs === null)) {
          return "(fun _ => false)";
        } else {
          return ("(fun __xal_v => " + xalJoin(disjs, " || ") + ")");
        }
      } else if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
        return "aIn61";
      } else if (al_truthy(xalT15RecSymOkP(s))) {
        return ("aIsRec_" + al_sub(s, 10n, al_len(s)));
      } else if ((al_equal(s, "int") || al_equal(s, "integer"))) {
        return "aIsInt";
      } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
        return "aIsNum";
      } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
        return "aIsFloat";
      } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
        return "aIsStr";
      } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
        return "aIsSym";
      } else if ((al_equal(s, "bool") || al_equal(s, "boolean") || al_equal(s, "any") || al_equal(s, "val"))) {
        return null;
      } else if (al_equal(s, "pid")) {
        return "aIsPid";
      } else if (al_equal(s, "pair")) {
        return "aIsPair";
      } else if (al_equal(s, "list")) {
        return "aIsList";
      } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
        return "aIsVec";
      } else if (al_equal(s, "pvec")) {
        return "aIsPvec";
      } else if (al_equal(s, "map")) {
        return "aIsMap";
      } else if (al_equal(s, "i64-vec")) {
        return "aIsI64Vec";
      } else if (al_equal(s, "f64-vec")) {
        return "aIsF64Vec";
      } else if (al_equal(s, "f32-vec")) {
        return "aIsF32Vec";
      } else if (al_equal(s, "i32-vec")) {
        return "aIsI32Vec";
      } else if (al_equal(s, "u8-vec")) {
        return "aIsU8Vec";
      } else if (al_equal(s, "strbuf")) {
        return "aIsStrbuf";
      } else if (((!(smap === null)) && smap.has(ty))) {
        return xalStructGuardPred(ty, (smap.get(ty) ?? null));
      } else if (((!(dmap === null)) && dmap.has(ty))) {
        const disjs = xalAvalDataTagPreds(ty, al_at((dmap.get(ty) ?? null), 1n), null);
        if ((disjs === null)) {
          return "(fun _ => false)";
        } else {
          return ("(fun __xal_v => " + xalJoin(disjs, " || ") + ")");
        }
      } else {
        return null;
      }
    }
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const args = tail(ty);
    const s = xalUnbangTypeStr(head(ty));
    if (al_truthy(xalT18CtrTypeP(ty))) {
      return xalT18CtrAvalPred(ty);
    } else if (al_equal(s, "?")) {
      const ip = xalAvalTypePredFn(head(args), tenv);
      if ((ip === null)) {
        return null;
      } else {
        return ("(aIsOpt " + ip + ")");
      }
    } else if (al_equal(s, "pid")) {
      return "aIsPid";
    } else if (al_equal(s, "or")) {
      return ("(aIsUnion [" + xalJoin(xalAvalUnionPreds(args, tenv, null), ", ") + "])");
    } else if (al_equal(s, "tuple")) {
      return ("(aIsTuple " + al_str(xalProperListLen(args)) + ")");
    } else if (al_equal(s, "list")) {
      return "aIsList";
    } else if (al_equal(s, "pair")) {
      return "aIsPair";
    } else if (al_equal(s, "vec")) {
      if (((xalProperListLen(args) === 2n) && al_truthy(xalVecLenLitP(head(tail(args)))))) {
        return ("(aIsVecLen " + al_str(head(tail(args))) + ")");
      } else {
        return "aIsVec";
      }
    } else if (al_equal(s, "vector")) {
      return "aIsVec";
    } else if (al_equal(s, "i64-vec")) {
      if (((xalProperListLen(args) === 1n) && al_truthy(xalVecLenLitP(head(args))))) {
        return ("(aIsI64VecLen " + al_str(head(args)) + ")");
      } else {
        return "aIsI64Vec";
      }
    } else if (al_equal(s, "i32-vec")) {
      if (((xalProperListLen(args) === 1n) && al_truthy(xalVecLenLitP(head(args))))) {
        return ("(aIsI32VecLen " + al_str(head(args)) + ")");
      } else {
        return "aIsI32Vec";
      }
    } else if (al_equal(s, "u8-vec")) {
      if (((xalProperListLen(args) === 1n) && al_truthy(xalVecLenLitP(head(args))))) {
        return ("(aIsU8VecLen " + al_str(head(args)) + ")");
      } else {
        return "aIsU8Vec";
      }
    } else if (al_equal(s, "f64-vec")) {
      if (((xalProperListLen(args) === 1n) && al_truthy(xalVecLenLitP(head(args))))) {
        return ("(aIsF64VecLen " + al_str(head(args)) + ")");
      } else {
        return "aIsF64Vec";
      }
    } else if (al_equal(s, "f32-vec")) {
      if (((xalProperListLen(args) === 1n) && al_truthy(xalVecLenLitP(head(args))))) {
        return ("(aIsF32VecLen " + al_str(head(args)) + ")");
      } else {
        return "aIsF32Vec";
      }
    } else if (al_equal(s, "pvec")) {
      return "aIsPvec";
    } else if (al_equal(s, "map")) {
      return "aIsMap";
    } else if (al_equal(s, "struct")) {
      const nm = (pairp(args) ? head(args) : null);
      if ((symbolp(nm) && (((!(smap === null)) && smap.has(nm)) || ((!(dmap === null)) && dmap.has(nm))))) {
        return xalAvalTypePredFn(nm, tenv);
      } else {
        return null;
      }
    } else if (((!(smap === null)) && smap.has(hd))) {
      return xalStructGuardPred(hd, (smap.get(hd) ?? null));
    } else if (((!(dmap === null)) && dmap.has(hd))) {
      const disjs = xalAvalDataTagPreds(hd, al_at((dmap.get(hd) ?? null), 1n), null);
      if ((disjs === null)) {
        return "(fun _ => false)";
      } else {
        return ("(fun __xal_v => " + xalJoin(disjs, " || ") + ")");
      }
    } else {
      return "(fun _ => false)";
    }
  } else {
    return "(fun _ => false)";
  }
}

/**
 * Wraps `body-expr` with an AOT-faithful runtime type guard on `val-expr` for type `ty`, using `aGuard` for
 * bare `i64` (preserving `"i64-range"`), `aGuardUnion` for unions, `aGuardTy` for boolean/pid/struct/ADT/tuple checks,
 * and model-dependent `aGuardUnmodelled` for unmodeled runtime tags.
 */
export function xalAvalWrapValGuard(ty: unknown, valExpr: unknown, bodyExpr: unknown, tenv: unknown, allowBig: unknown): unknown {
  const smap = xalTenvSmap(tenv);
  const dmap = xalTenvDmap(tenv);
  const tps = (((!(tenv === null)) && (al_len(tenv) >= 5n)) ? al_at(tenv, 4n) : null);
  const u = xalUnwrapOptType(ty, null);
  const isOpt = head(u);
  const raw = tail(u);
  const inner = xalUnwrapStructType((al_truthy(xalT14RefTypeP(raw)) ? head(tail(raw)) : raw), tenv);
  const unmFn = (al_truthy(isOpt) ? "aGuardOptUnmodelled" : "aGuardUnmodelled");
  if ((inner === null)) {
    return bodyExpr;
  } else if (symbolp(inner)) {
    if (((!(tps === null)) && (!(member(inner, tps) === null)))) {
      return bodyExpr;
    } else {
      const s = xalUnbangTypeStr(inner);
      if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
        if (al_truthy(isOpt)) {
          return ("(aGuardTy (aIsOpt aIn61 " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
        } else {
          return ("(aGuard (" + (al_truthy(allowBig) ? "aIn64" : "aIn61") + " " + valExpr + ") " + bodyExpr + ")");
        }
      } else if ((al_equal(s, "bool") || al_equal(s, "boolean") || al_equal(s, "any") || al_equal(s, "val"))) {
        return bodyExpr;
      } else if ((al_equal(s, "fn") || al_equal(s, "function") || al_equal(s, "slice") || al_equal(s, "future"))) {
        return ("(" + unmFn + " " + xalLeanStr(("guard-" + s)) + " " + valExpr + " " + bodyExpr + ")");
      } else {
        const p = xalAvalTypePredFn(inner, tenv);
        if ((p === null)) {
          return ("(" + unmFn + " \"guard-unknown\" " + valExpr + " " + bodyExpr + ")");
        } else if (al_truthy(isOpt)) {
          return ("(aGuardTy (aIsOpt " + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
        } else {
          return ("(aGuardTy (" + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
        }
      }
    }
  } else if ((pairp(inner) && al_truthy(xalProperListP(inner)) && symbolp(head(inner)))) {
    const hd = head(inner);
    const args = tail(inner);
    const s = xalUnbangTypeStr(head(inner));
    if (al_truthy(xalT18CtrTypeP(inner))) {
      const p = xalT18CtrAvalPred(inner);
      if (al_truthy(isOpt)) {
        return ("(aGuardTy (aIsOpt " + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      } else {
        return ("(aGuardTy (" + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      }
    } else if ((!(xalT12SymlitName(inner) === null))) {
      const p = xalAvalTypePredFn(inner, tenv);
      if (al_truthy(isOpt)) {
        return ("(aGuardTy (aIsOpt " + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      } else {
        return ("(aGuardTy (" + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      }
    } else if ((al_equal(s, "values") || al_equal(s, "struct"))) {
      return bodyExpr;
    } else if (al_equal(s, "pid")) {
      if (al_truthy(isOpt)) {
        return ("(aGuardTy (aIsOpt aIsPid " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      } else {
        return ("(aGuardTy (aIsPid " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      }
    } else if (al_equal(s, "or")) {
      const p = xalAvalTypePredFn(inner, tenv);
      if (al_truthy(isOpt)) {
        return ("(aGuardUnion (aIsOpt " + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      } else {
        return ("(aGuardUnion (" + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      }
    } else if (al_equal(s, "tuple")) {
      const n = xalProperListLen(args);
      if (al_truthy(isOpt)) {
        return ("(aGuardTy (aIsOpt (aIsTuple " + al_str(n) + ") " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      } else {
        return ("(aGuardTy (aIsTuple " + al_str(n) + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      }
    } else if ((al_equal(s, "fn") || al_equal(s, "function") || al_equal(s, "future"))) {
      return ("(" + unmFn + " " + xalLeanStr(("guard-" + s)) + " " + valExpr + " " + bodyExpr + ")");
    } else if ((al_equal(s, "list") ||
      al_equal(s, "pair") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector") ||
      al_equal(s, "pvec") ||
      al_equal(s, "map") ||
      al_truthy(xalPackedVecBaseP(s)) ||
      ((!(smap === null)) && smap.has(hd)) ||
      ((!(dmap === null)) && dmap.has(hd)))) {
      const p = xalAvalTypePredFn(inner, tenv);
      if ((p === null)) {
        return ("(" + unmFn + " \"guard-unknown\" " + valExpr + " " + bodyExpr + ")");
      } else if (al_truthy(isOpt)) {
        return ("(aGuardTy (aIsOpt " + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      } else {
        return ("(aGuardTy (" + p + " " + valExpr + ") " + valExpr + " " + bodyExpr + ")");
      }
    } else {
      return ("(" + unmFn + " \"guard-unknown\" " + valExpr + " " + bodyExpr + ")");
    }
  } else {
    return ("(" + unmFn + " \"guard-unknown\" " + valExpr + " " + bodyExpr + ")");
  }
}

/** Wraps `body-expr` with parameter or field runtime guards in order for parallel `(names, types)` lists. */
export function xalAvalWrapParamsGuards(names: unknown, types: unknown, bodyExpr: unknown, tenv: unknown, allowBig: unknown): unknown {
  if (((names === null) || (!pairp(types)))) {
    return bodyExpr;
  } else {
    const inner = xalAvalWrapParamsGuards(tail(names), tail(types), bodyExpr, tenv, allowBig);
    return xalAvalWrapValGuard(head(types), head(names), inner, tenv, allowBig);
  }
}

/** Wraps a `def`, `lambda`, or struct getter return expression with an AOT-faithful single-evaluation runtime type guard (using `aRet61` for bare `i64`). */
export function xalAvalWrapRetGuardDef(retTy: unknown, bstr: unknown, tenv: unknown): unknown {
  if ((retTy === null)) {
    return bstr;
  } else if (al_truthy(xalI64TypeP(retTy))) {
    return ("(aRet61 " + bstr + ")");
  } else {
    const g = xalAvalWrapValGuard(retTy, "__xal_ret", "__xal_ret", tenv, null);
    if (al_equal(g, "__xal_ret")) {
      return bstr;
    } else {
      return ("(let __xal_ret := " + bstr + "; " + g + ")");
    }
  }
}

/** Translates `mv-let`/`bind`, binding multiple values from a direct `(values ...)` producer with zero runtime guards (matching AOT). */
export function xalEmitMvLet(vars: unknown, prod: unknown, body: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  const vs = xalMvBinderSyms(vars, null);
  const litVals = (pairp(prod) ? (al_truthy(xalnTagP(prod, sym("values"))) ? xalProperListP(prod) : null) : null);
  const pes = (
    al_truthy(litVals)
      ? xalEmitExprList(tail(prod), nf, intVars, tenv, bvars, null)
      : [xalEmitExpr(prod, nf, intVars, tenv, bvars)]
  );
  const bvars2 = xalAppendFast(vs, bvars);
  const iv2 = xalRemoveSyms(vs, intVars);
  const bstr = xalEmitProgn(body, nf, iv2, tenv, bvars2);
  const nvals = xalProperListLen(pes);
  return ("(" + xalJoin(xalEmitMvTmpBinds(pes, 0n, null), "") + xalEmitMvVars(vs, 0n, nvals, bstr) + ")");
}

/** Folds key-value pairs from a `(map k1 v1 ...)` literal into nested `aMapPut` calls over `aMapEmpty`. */
export function xalEmitMapLit(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else if ((tail(es) === null)) {
    return acc;
  } else {
    return xalEmitMapLit(tail(tail(es)), ("(aMapPut " + acc + " " + head(es) + " " + head(tail(es)) + ")"));
  }
}

/** Maps 1-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names. */
export function xalBuiltinUnary(op: unknown): unknown {
  switch (op) {
    case sym("car"):
    {
      return "aCar";
    }
    case sym("cdr"):
    {
      return "aCdr";
    }
    case sym("cadr"):
    {
      return "aCadr";
    }
    case sym("cddr"):
    {
      return "aCddr";
    }
    case sym("caar"):
    {
      return "aCaar";
    }
    case sym("cdar"):
    {
      return "aCdar";
    }
    case sym("null"):
    {
      return "aNull";
    }
    case sym("not"):
    {
      return "aNot";
    }
    case sym("pairp"):
    {
      return "aPairp";
    }
    case sym("numberp"):
    {
      return "aNumP";
    }
    case sym("fixnump"):
    {
      return "aIsFix61";
    }
    case sym("symbolp"):
    {
      return "aSymP";
    }
    case sym("stringp"):
    {
      return "aStrP";
    }
    case sym("vecp"):
    {
      return "aVecP";
    }
    case sym("mapp"):
    {
      return "aMapP";
    }
    case sym("reverse"):
    {
      return "aReverse";
    }
    case sym("length"):
    {
      return "aLength";
    }
    case sym("vec-len"):
    {
      return "aVecLen";
    }
    case sym("vec-tail"):
    {
      return "aVecTail";
    }
    case sym("map-len"):
    {
      return "aMapLen";
    }
    case sym("len"):
    {
      return "aLen";
    }
    case sym("string-length"):
    {
      return "aStrLen";
    }
    case sym("symbol-to-string"):
    {
      return "aSymToStr";
    }
    case sym("string-to-symbol"):
    {
      return "aStrToSym";
    }
    case sym("sym"):
    {
      return "aSym";
    }
    case sym("number-to-string"):
    {
      return "aNumToStr";
    }
    case sym("str"):
    {
      return "aStr";
    }
    case sym("string-to-number"):
    {
      return "aInt";
    }
    case sym("int"):
    {
      return "aInt";
    }
    case sym("i64-vec-from-list"):
    {
      return "aI64VecFromList";
    }
    case sym("i64-vec-len"):
    {
      return "aI64VecLen";
    }
    case sym("i64-vec-sum"):
    {
      return "aI64VecSum";
    }
    case sym("i64-vecp"):
    {
      return "aI64VecP";
    }
    case sym("f64-vecp"):
    {
      return "aF64VecP";
    }
    case sym("f32-vec-from-list"):
    {
      return "aF32VecFromList";
    }
    case sym("f32-vec-len"):
    {
      return "aF32VecLen";
    }
    case sym("f32-vec-sum"):
    {
      return "aF32VecSum";
    }
    case sym("f32-vecp"):
    {
      return "aF32VecP";
    }
    case sym("i32-vec-from-list"):
    {
      return "aI32VecFromList";
    }
    case sym("i32-vec-len"):
    {
      return "aI32VecLen";
    }
    case sym("i32-vec-sum"):
    {
      return "aI32VecSum";
    }
    case sym("i32-vecp"):
    {
      return "aI32VecP";
    }
    case sym("u8-vec-from-list"):
    {
      return "aU8VecFromList";
    }
    case sym("u8-vec-len"):
    {
      return "aU8VecLen";
    }
    case sym("u8-vec-sum"):
    {
      return "aU8VecSum";
    }
    case sym("u8-vecp"):
    {
      return "aU8VecP";
    }
    default:
    {
      return xalBytesBuiltinUnary(op);
    }
  }
}

/** Maps 2-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names. */
export function xalBuiltinBinary(op: unknown): unknown {
  switch (op) {
    case sym("cons"):
    {
      return "aCons";
    }
    case sym("/"):
    {
      return "aDiv";
    }
    case sym("mod"):
    {
      return "aMod";
    }
    case sym("fx/"):
    {
      return "aFxDiv";
    }
    case sym("fxmod"):
    {
      return "aFxMod";
    }
    case sym("fxand"):
    {
      return "aFxAnd";
    }
    case sym("fxor"):
    {
      return "aFxOr";
    }
    case sym("fxxor"):
    {
      return "aFxXor";
    }
    case sym("fxshl"):
    {
      return "aFxShl";
    }
    case sym("fxshr"):
    {
      return "aFxShr";
    }
    case sym("fxmulhi"):
    {
      return "aFxMulHi";
    }
    case sym("<"):
    {
      return "aLt";
    }
    case sym(">"):
    {
      return "aGt";
    }
    case sym("<="):
    {
      return "aLe";
    }
    case sym(">="):
    {
      return "aGe";
    }
    case sym("="):
    {
      return "aNumEq";
    }
    case sym("fx<"):
    {
      return "aFxLt";
    }
    case sym("fx>"):
    {
      return "aFxGt";
    }
    case sym("fx<="):
    {
      return "aFxLe";
    }
    case sym("fx>="):
    {
      return "aFxGe";
    }
    case sym("fx="):
    {
      return "aFxEq";
    }
    case sym("eq"):
    {
      return "aEq";
    }
    case sym("equal"):
    {
      return "aEqual";
    }
    case sym("map-get"):
    {
      return "aMapGet";
    }
    case sym("get"):
    {
      return "aMapGet";
    }
    case sym("map-has"):
    {
      return "aMapHas";
    }
    case sym("has"):
    {
      return "aMapHas";
    }
    case sym("map-del"):
    {
      return "aMapDel";
    }
    case sym("del"):
    {
      return "aMapDel";
    }
    case sym("char-code-at"):
    {
      return "aCharCodeAt";
    }
    case sym("byte"):
    {
      return "aCharCodeAt";
    }
    case sym("vec-ref"):
    {
      return "aVecRef";
    }
    case sym("vec-append"):
    {
      return "aVecAppend";
    }
    case sym("vec-push"):
    {
      return "aVecPush";
    }
    case sym("vec-take"):
    {
      return "aVecTake";
    }
    case sym("vec-drop"):
    {
      return "aVecDrop";
    }
    case sym("at"):
    {
      return "aAt";
    }
    case sym("nth"):
    {
      return "aNth";
    }
    case sym("assoc"):
    {
      return "aAssoc";
    }
    case sym("member"):
    {
      return "aMember";
    }
    case sym("list-head-or"):
    {
      return "aListHeadOr";
    }
    case sym("i64-vec-make"):
    {
      return "aI64VecMake";
    }
    case sym("i64-vec-ref"):
    {
      return "aI64VecRef";
    }
    case sym("f32-vec-make"):
    {
      return "aF32VecMake";
    }
    case sym("f32-vec-ref"):
    {
      return "aF32VecRef";
    }
    case sym("f32-vec-dot"):
    {
      return "aF32VecDot";
    }
    case sym("f32-vec-add"):
    {
      return "aF32VecAdd";
    }
    case sym("f32-vec-scale"):
    {
      return "aF32VecScale";
    }
    case sym("i32-vec-make"):
    {
      return "aI32VecMake";
    }
    case sym("i32-vec-ref"):
    {
      return "aI32VecRef";
    }
    case sym("i32-vec-add"):
    {
      return "aI32VecAdd";
    }
    case sym("i32-vec-dot"):
    {
      return "aI32VecDot";
    }
    case sym("u8-vec-make"):
    {
      return "aU8VecMake";
    }
    case sym("u8-vec-ref"):
    {
      return "aU8VecRef";
    }
    default:
    {
      return xalBytesBuiltinBinary(op);
    }
  }
}

/** Maps 3-argument typed-vector Alien builtins to their Lean `AVal` prelude function names. */
export function xalBuiltinTernary(op: unknown): unknown {
  switch (op) {
    case sym("map-get-or"):
    {
      return "aMapGetOr";
    }
    case sym("get-or"):
    {
      return "aMapGetOr";
    }
    case sym("vec-get-or"):
    {
      return "aVecGetOr";
    }
    case sym("vec-sub"):
    {
      return "aVecSub";
    }
    case sym("f32-vec-set"):
    {
      return "aF32VecSet";
    }
    case sym("i32-vec-set"):
    {
      return "aI32VecSet";
    }
    case sym("u8-vec-set"):
    {
      return "aU8VecSet";
    }
    case sym("u8-vec-find"):
    {
      return "aU8VecFind";
    }
    default:
    {
      return xalBytesBuiltinTernary(op);
    }
  }
}

/** Maps 4-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names. */
export function xalBuiltinQuaternary(op: unknown): unknown {
  return xalBytesBuiltinQuaternary(op);
}

/** Maps 5-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names. */
export function xalBuiltinQuinary(op: unknown): unknown {
  return xalBytesBuiltinQuinary(op);
}

/** Emits deduplicated in-scope bound variable values so distinct closures carry distinct captured environments. */
export function xalEmitLambdaCaptureVals(bvars: unknown, seen: unknown, intVars: unknown, acc: unknown): unknown {
  if ((bvars === null)) {
    return reverse(acc);
  } else {
    const v = head(bvars);
    if (seen.has(v)) {
      return xalEmitLambdaCaptureVals(tail(bvars), seen, intVars, acc);
    } else {
      const vstr = (
        ((!(intVars === null)) && al_truthy(member(v, intVars)))
          ? ("(AVal.int " + xalLeanVar(v) + ")")
          : xalLeanVar(v)
      );
      return xalEmitLambdaCaptureVals(tail(bvars), mapPut(seen, v, true), intVars, cons(vstr, acc));
    }
  }
}

/** Translates a parsed lambda body into an `AVal` term wrapped with runtime type guards for all typed params and return. */
export function xalEmitLambdaGuarded(li: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  const params = al_at(li, 0n);
  const ptypes = al_at(li, 1n);
  const hasRet = al_at(li, 2n);
  const retTy = al_at(li, 3n);
  const body = al_at(li, 4n);
  const pnames = xalListMap(
    ((p) => {
      return xalLeanVar(p);
    }),
    params
  );
  const bvars2 = xalAppendFast(params, bvars);
  const iv2 = xalRemoveSyms(params, intVars);
  const raw = xalEmitProgn(body, nf, iv2, tenv, bvars2);
  const rbody = (al_truthy(hasRet) ? xalAvalWrapRetGuardDef(retTy, raw, tenv) : raw);
  return xalAvalWrapParamsGuards(pnames, ptypes, rbody, tenv, null);
}

/** Lower the scoped and control-flow forms before considering ordinary value calls. */
// local
function xalEmitExprSpecial(hd: unknown, expr: unknown, args: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((pairp(hd) && al_eq(head(hd), sym("lambda")))) {
    const li = xalParseLambdaForm(hd);
    if ((li === null)) {
      return "(aUnmodelled \"lambda\" AVal.nil)";
    } else {
      const params = al_at(li, 0n);
      const gbody = xalEmitLambdaGuarded(li, nf, intVars, tenv, bvars);
      if ((params === null)) {
        return gbody;
      } else {
        const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
        return ("((fun " + xalFmtParamsLoop(params, "AVal", null) + " => " + gbody + ") " + xalJoin(es, " ") + ")");
      }
    }
  } else if (al_eq(hd, sym("quote"))) {
    return xalEmitDatum(head(args));
  } else if ((al_eq(hd, sym("__xa_vec_lit")) && al_truthy(xalProperListP(args)))) {
    return ("(AVal.vec [" + xalJoin(xalEmitDatumList(args, null), ", ") + "])");
  } else if (al_eq(hd, sym("lambda"))) {
    const li = xalParseLambdaForm(expr);
    if ((li === null)) {
      return ("(aUnmodelled " + xalLeanStr(("lambda:" + formatSexp(expr))) + " AVal.nil)");
    } else {
      const params = al_at(li, 0n);
      const gbody = xalEmitLambdaGuarded(li, nf, intVars, tenv, bvars);
      const tag = xalLeanStr(("lambda:" + formatSexp(expr)));
      const caps = xalEmitLambdaCaptureVals(bvars, new Map(), intVars, null);
      const cval = ((caps === null) ? "AVal.nil" : ("(AVal.vec [" + xalJoin(caps, ", ") + "])"));
      if ((params === null)) {
        return ("(let _ : Unit -> AVal := fun () => " + gbody + "; aUnmodelled " + tag + " " + cval + ")");
      } else {
        return ("(let _ := fun " + xalFmtParamsLoop(params, "AVal", null) + " => " + gbody + "; aUnmodelled " + tag + " " + cval + ")");
      }
    }
  } else if (al_eq(hd, sym("if"))) {
    const c = xalEmitExpr(nth(0n, args), nf, intVars, tenv, bvars);
    const tbr = xalEmitExpr(nth(1n, args), nf, intVars, tenv, bvars);
    const fbr = (
      (xalProperListLen(args) >= 3n)
        ? xalEmitExpr(nth(2n, args), nf, intVars, tenv, bvars)
        : "AVal.nil"
    );
    return ("(if aTruth " + c + " then " + tbr + " else " + fbr + ")");
  } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")))) {
    return xalEmitLet(head(args), tail(args), nf, intVars, tenv, bvars);
  } else if (al_eq(hd, sym("let*"))) {
    return xalEmitLetStar(head(args), tail(args), nf, intVars, tenv, bvars);
  } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind")))) {
    return xalEmitMvLet(head(args), head(tail(args)), tail(tail(args)), nf, intVars, tenv, bvars);
  } else if (al_eq(hd, sym("values"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "AVal.nil";
    } else if ((tail(es) === null)) {
      return head(es);
    } else {
      return ("(aList [" + xalJoin(es, ", ") + "])");
    }
  } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")))) {
    return xalEmitProgn(args, nf, intVars, tenv, bvars);
  } else if (al_eq(hd, sym("and"))) {
    return xalEmitAnd(args, nf, intVars, tenv, bvars);
  } else if (al_eq(hd, sym("or"))) {
    return xalEmitOr(args, nf, intVars, tenv, bvars);
  } else if (al_eq(hd, sym("cond"))) {
    return xalEmitCond(args, nf, intVars, tenv, bvars);
  } else if (al_eq(hd, sym("case"))) {
    return ("(let __xal_sc := " + xalEmitExpr(head(args), nf, intVars, tenv, bvars) + "; " + xalEmitCaseClauses(tail(args), nf, intVars, tenv, bvars) + ")");
  } else if (al_eq(hd, sym("match"))) {
    return xalEmitMatch(head(args), tail(args), nf, intVars, tenv, bvars);
  } else {
    return xalEmitExprPrimitives(hd, args, nf, intVars, tenv, bvars);
  }
}

/** Emit variadic arithmetic, list and map forms, and specialized updates. */
// local
function xalEmitExprPrimitives(hd: unknown, args: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if (al_eq(hd, sym("+"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "(AVal.int 0)";
    } else if ((tail(es) === null)) {
      return head(es);
    } else {
      return xalFoldLeft("aAdd", tail(es), head(es));
    }
  } else if (al_eq(hd, sym("fx+"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "(AVal.int 0)";
    } else if ((tail(es) === null)) {
      return ("(aFxAdd (AVal.int 0) " + head(es) + ")");
    } else {
      return xalFoldLeft("aFxAdd", tail(es), head(es));
    }
  } else if (al_eq(hd, sym("*"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "(AVal.int 1)";
    } else if ((tail(es) === null)) {
      return head(es);
    } else {
      return xalFoldLeft("aMul", tail(es), head(es));
    }
  } else if (al_eq(hd, sym("fx*"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "(AVal.int 1)";
    } else if ((tail(es) === null)) {
      return ("(aFxMul (AVal.int 1) " + head(es) + ")");
    } else {
      return xalFoldLeft("aFxMul", tail(es), head(es));
    }
  } else if (al_eq(hd, sym("-"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "(AVal.int 0)";
    } else if ((tail(es) === null)) {
      return ("(aSub (AVal.int 0) " + head(es) + ")");
    } else {
      return xalFoldLeft("aSub", tail(es), head(es));
    }
  } else if (al_eq(hd, sym("fx-"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "(AVal.int 0)";
    } else if ((tail(es) === null)) {
      return ("(aFxSub (AVal.int 0) " + head(es) + ")");
    } else {
      return xalFoldLeft("aFxSub", tail(es), head(es));
    }
  } else if (al_eq(hd, sym("list"))) {
    return ("(aList [" + xalJoin(xalEmitExprList(args, nf, intVars, tenv, bvars, null), ", ") + "])");
  } else if (al_eq(hd, sym("vec"))) {
    return ("(AVal.vec [" + xalJoin(xalEmitExprList(args, nf, intVars, tenv, bvars, null), ", ") + "])");
  } else if (al_eq(hd, sym("append"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "AVal.nil";
    } else if ((tail(es) === null)) {
      return head(es);
    } else {
      const rev = reverse(es);
      return xalFoldRightRev("aAppend", tail(rev), head(rev));
    }
  } else if ((al_eq(hd, sym("string-append")) || al_eq(hd, sym("cat")))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    if ((es === null)) {
      return "(AVal.str [])";
    } else if ((tail(es) === null)) {
      return head(es);
    } else {
      return xalFoldLeft("aStrAppend", tail(es), head(es));
    }
  } else if ((al_eq(hd, sym("substring")) || al_eq(hd, sym("sub")))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    return ("(aSubstring " + xalJoin(es, " ") + ")");
  } else if (al_eq(hd, sym("make-map"))) {
    return "aMapEmpty";
  } else if (al_eq(hd, sym("map"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    return xalEmitMapLit(es, "aMapEmpty");
  } else if (al_eq(hd, sym("map-put"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    return ("(aMapPut " + xalJoin(es, " ") + ")");
  } else if (al_eq(hd, sym("put"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    return ("(aPut " + xalJoin(es, " ") + ")");
  } else if (al_eq(hd, sym("vec-set"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    return ("(aVecSet " + xalJoin(es, " ") + ")");
  } else if (al_eq(hd, sym("i64-vec-set"))) {
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    return ("(aI64VecSet " + xalJoin(es, " ") + ")");
  } else {
    return xalEmitExprCall(hd, args, nf, intVars, tenv, bvars);
  }
}

/** Resolve builtin arities, data constructors, and user function calls with optional fuel. */
// local
function xalEmitExprCall(hd: unknown, args: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((al_eq(hd, sym("pidp")) && (xalProperListLen(args) === 1n))) {
    return ("(if aIsPid " + xalEmitExpr(head(args), nf, intVars, tenv, bvars) + " then aTrue else AVal.nil)");
  } else if (((!(xalBuiltinUnary(hd) === null)) && (xalProperListLen(args) === 1n))) {
    return ("(" + xalBuiltinUnary(hd) + " " + xalEmitExpr(head(args), nf, intVars, tenv, bvars) + ")");
  } else if (((al_eq(hd, sym("fxshl")) || al_eq(hd, sym("fxshr"))) &&
    (xalProperListLen(args) === 2n) &&
    numberp(nth(1n, args)) &&
    (!(al_truthy(xalSafeConstForCmp(nth(1n, args), true)))))) {
    return ("(" + (al_eq(hd, sym("fxshl")) ? "aFxShlLit" : "aFxShrLit") + " " + xalEmitExpr(nth(0n, args), nf, intVars, tenv, bvars) + " " + xalLeanInt(nth(1n, args)) + ")");
  } else if (((!(xalBuiltinBinary(hd) === null)) && (xalProperListLen(args) === 2n))) {
    return ("(" + xalBuiltinBinary(hd) + " " + xalEmitExpr(nth(0n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(1n, args), nf, intVars, tenv, bvars) + ")");
  } else if (((!(xalBuiltinTernary(hd) === null)) && (xalProperListLen(args) === 3n))) {
    return ("(" + xalBuiltinTernary(hd) + " " + xalEmitExpr(nth(0n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(1n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(2n, args), nf, intVars, tenv, bvars) + ")");
  } else if (((!(xalBuiltinQuaternary(hd) === null)) && (xalProperListLen(args) === 4n))) {
    return ("(" + xalBuiltinQuaternary(hd) + " " + xalEmitExpr(nth(0n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(1n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(2n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(3n, args), nf, intVars, tenv, bvars) + ")");
  } else if (((!(xalBuiltinQuinary(hd) === null)) && (xalProperListLen(args) === 5n))) {
    return ("(" + xalBuiltinQuinary(hd) + " " + xalEmitExpr(nth(0n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(1n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(2n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(3n, args), nf, intVars, tenv, bvars) + " " + xalEmitExpr(nth(4n, args), nf, intVars, tenv, bvars) + ")");
  } else if (al_truthy((() => {
    const vmap = xalTenvVmap(tenv);
    return (
      al_bool((!(vmap === null))) &&
      (
        al_bool(vmap.has(hd)) &&
        al_bool((xalProperListLen(args) === xalProperListLen(al_at((vmap.get(hd) ?? null), 2n))))
      )
    );
  })())) {
    const vi = (xalTenvVmap(tenv).get(hd) ?? null);
    const tag = xalDataTag(al_at(vi, 0n), al_at(vi, 1n));
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    const tenvV = xalTenvWithTparams(tenv, al_at(vi, 4n));
    return xalDataCtorWrap(tag, al_at(vi, 3n), es, tenvV);
  } else {
    const lname = xalLeanIdent(hd);
    const es = xalEmitExprList(args, nf, intVars, tenv, bvars, null);
    const needF = al_bool(nf.has(hd));
    const allArgs = (al_truthy(needF) ? cons("fuel", es) : es);
    if ((allArgs === null)) {
      return lname;
    } else {
      return ("(" + lname + " " + xalJoin(allArgs, " ") + ")");
    }
  }
}

/** Core AST-to-Lean `AVal` expression translator handling special forms, builtins, ADT ctors, and fuel-passing calls. */
export function xalEmitExpr(expr: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((expr === null)) {
    return "AVal.nil";
  } else if (al_eq(expr, true)) {
    return "aTrue";
  } else if (numberp(expr)) {
    return ("(AVal.int " + xalLeanInt(expr) + ")");
  } else if (stringp(expr)) {
    return ("(AVal.str " + xalLeanBytes(expr) + ")");
  } else if (symbolp(expr)) {
    if (((!(intVars === null)) && al_truthy(member(expr, intVars)))) {
      return ("(AVal.int " + xalLeanVar(expr) + ")");
    } else if (al_truthy(member(expr, bvars))) {
      return xalLeanVar(expr);
    } else {
      const vmap = xalTenvVmap(tenv);
      if (((!(vmap === null)) && vmap.has(expr) && (al_at((vmap.get(expr) ?? null), 2n) === null))) {
        return "(aUnmodelled \"nullary-ctor-fn\" AVal.nil)";
      } else {
        return xalLeanIdent(expr);
      }
    }
  } else if (vecp(expr)) {
    return xalEmitDatum(expr);
  } else if ((!pairp(expr))) {
    return "AVal.nil";
  } else {
    const hd = head(expr);
    const args = tail(expr);
    return xalEmitExprSpecial(hd, expr, args, nf, intVars, tenv, bvars);
  }
}

/**
 * Direct unboxed Int expression emitter (for auto-detected pure integer functions)
 * Maps fixnum binary operators to their unboxed Lean `Int -> Int -> Int` wrapping helpers.
 */
export function xalFxBinIntFn(op: unknown): unknown {
  switch (op) {
    case sym("fx+"):
    {
      return "aFxAddInt";
    }
    case sym("fx-"):
    {
      return "aFxSubInt";
    }
    case sym("fx*"):
    {
      return "aFxMulInt";
    }
    case sym("fx/"):
    {
      return "aFxDivInt";
    }
    case sym("fxmod"):
    {
      return "aFxModInt";
    }
    case sym("fxand"):
    {
      return "aFxAndInt";
    }
    case sym("fxor"):
    {
      return "aFxOrInt";
    }
    case sym("fxxor"):
    {
      return "aFxXorInt";
    }
    case sym("fxshl"):
    {
      return "aFxShlInt";
    }
    case sym("fxshr"):
    {
      return "aFxShrInt";
    }
    case sym("fxmulhi"):
    {
      return "aFxMulHiInt";
    }
    default:
    {
      return null;
    }
  }
}

/** Identifies fixnum comparison operators whose unboxed `Int` operands must be wrapped with `aFxWrap`. */
export function xalFxCmpOpP(op: unknown): unknown {
  switch (op) {
    case sym("fx<"):
    {
      return true;
    }
    case sym("fx>"):
    {
      return true;
    }
    case sym("fx<="):
    {
      return true;
    }
    case sym("fx>="):
    {
      return true;
    }
    case sym("fx="):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Maps unbounded arithmetic and comparison operators to Lean infix operator tokens. */
export function xalIntOpStr(op: unknown): unknown {
  switch (op) {
    case sym("+"):
    {
      return "+";
    }
    case sym("-"):
    {
      return "-";
    }
    case sym("*"):
    {
      return "*";
    }
    case sym("<"):
    {
      return "<";
    }
    case sym("fx<"):
    {
      return "<";
    }
    case sym(">"):
    {
      return ">";
    }
    case sym("fx>"):
    {
      return ">";
    }
    case sym("<="):
    {
      return "<=";
    }
    case sym("fx<="):
    {
      return "<=";
    }
    case sym(">="):
    {
      return ">=";
    }
    case sym("fx>="):
    {
      return ">=";
    }
    case sym("="):
    {
      return "=";
    }
    case sym("fx="):
    {
      return "=";
    }
    default:
    {
      return "+";
    }
  }
}

/** Translates a list of pure-Int argument expressions into unboxed Lean `Int` terms. */
export function xalEmitIntArgs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalEmitIntArgs(tail(xs), cons(xalEmitIntExpr(head(xs)), acc));
  }
}

/** Left-folds an infix Lean operator string across emitted `Int` operand strings. */
export function xalFoldInfix(op: unknown, items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    return xalFoldInfix(op, tail(items), ("(" + acc + " " + op + " " + head(items) + ")"));
  }
}

/** Emits sequential `let*` bindings inside unboxed `Int` companion functions. */
export function xalEmitIntLetStar(binds: unknown, body: unknown): unknown {
  if ((binds === null)) {
    return xalEmitIntExpr(body);
  } else {
    const b = head(binds);
    return ("(let " + xalLeanVar(xalLetLhsSym(head(b))) + " := " + xalEmitIntExpr(head(tail(b))) + "; " + xalEmitIntLetStar(tail(binds), body) + ")");
  }
}

/** Emits all initializer expressions of a parallel `let` inside an unboxed `Int` companion. */
export function xalIntLetValExprs(binds: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return reverse(acc);
  } else {
    return xalIntLetValExprs(tail(binds), cons(xalEmitIntExpr(head(tail(head(binds)))), acc));
  }
}

/** Emits parallel `let`/`par-let` as an immediately applied lambda in unboxed `Int` companions. */
export function xalEmitIntLet(binds: unknown, body: unknown): unknown {
  if ((binds === null)) {
    return xalEmitIntExpr(body);
  } else if ((tail(binds) === null)) {
    return xalEmitIntLetStar(binds, body);
  } else {
    const pnames = xalLetParamNames(binds, null);
    const vexprs = xalIntLetValExprs(binds, null);
    const bstr = xalEmitIntExpr(body);
    return ("((fun " + xalJoin(pnames, " ") + " => " + bstr + ") " + xalJoin(vexprs, " ") + ")");
  }
}

/** Translates a verified pure-Int expression directly into unboxed Lean `Int` arithmetic. */
export function xalEmitIntExpr(expr: unknown): unknown {
  if (numberp(expr)) {
    return xalLeanInt(expr);
  } else if (symbolp(expr)) {
    return xalLeanVar(expr);
  } else if (pairp(expr)) {
    const hd = head(expr);
    const args = tail(expr);
    if (al_eq(hd, sym("if"))) {
      const c = nth(0n, args);
      const cop = xalIntOpStr(head(c));
      const cl0 = xalEmitIntExpr(nth(1n, c));
      const cr0 = xalEmitIntExpr(nth(2n, c));
      const isFx = xalFxCmpOpP(head(c));
      const cl = (al_truthy(isFx) ? ("(aFxWrap " + cl0 + ")") : cl0);
      const cr = (al_truthy(isFx) ? ("(aFxWrap " + cr0 + ")") : cr0);
      return ("(if " + cl + " " + cop + " " + cr + " then " + xalEmitIntExpr(nth(1n, args)) + " else " + xalEmitIntExpr(nth(2n, args)) + ")");
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")))) {
      return xalEmitIntLet(head(args), head(tail(args)));
    } else if (al_eq(hd, sym("let*"))) {
      return xalEmitIntLetStar(head(args), head(tail(args)));
    } else if ((al_eq(hd, sym("-")) && (xalProperListLen(args) === 1n))) {
      return ("(0 - " + xalEmitIntExpr(head(args)) + ")");
    } else if ((al_eq(hd, sym("fx-")) && (xalProperListLen(args) === 1n))) {
      return ("(aFxSubInt 0 " + xalEmitIntExpr(head(args)) + ")");
    } else if (al_eq(hd, sym("/"))) {
      const es = xalEmitIntArgs(args, null);
      return ("(Int.fdiv " + nth(0n, es) + " " + nth(1n, es) + ")");
    } else if (al_eq(hd, sym("mod"))) {
      const es = xalEmitIntArgs(args, null);
      return ("(Int.fmod " + nth(0n, es) + " " + nth(1n, es) + ")");
    } else if ((!(xalFxBinIntFn(hd) === null))) {
      const es = xalEmitIntArgs(args, null);
      const fxop = xalFxBinIntFn(hd);
      if ((tail(es) === null)) {
        return ("(aFxWrap " + head(es) + ")");
      } else {
        return xalFoldLeft(fxop, tail(es), head(es));
      }
    } else {
      const es = xalEmitIntArgs(args, null);
      if ((tail(es) === null)) {
        return head(es);
      } else {
        return xalFoldInfix(xalIntOpStr(hd), tail(es), head(es));
      }
    }
  } else {
    return "0";
  }
}

/** Formats a parameter list as Lean typed binders `(__xal_var_x : Ty)` separated by spaces. */
export function xalFmtParamsLoop(params: unknown, ty: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return xalJoin(reverse(acc), " ");
  } else {
    return xalFmtParamsLoop(tail(params), ty, cons(("(" + xalLeanVar(head(params)) + " : " + ty + ")"), acc));
  }
}

/** Converts hyphen/underscore/slash-separated symbol bytes into a PascalCase Lean type identifier. */
export function xalLeanPascalLoop(s: unknown, i: unknown, n: unknown, cap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    const res = bytesConcat(reverse(acc));
    if ((al_len(res) === 0n)) {
      return "StructVal";
    } else {
      return res;
    }
  } else {
    const c = al_at(s, i);
    if (((c === 45n) || (c === 95n) || (c === 46n) || (c === 47n))) {
      return xalLeanPascalLoop(s, al_wrap((i + 1n)), n, true, acc);
    } else if ((al_truthy(cap) && (c >= 97n) && (c <= 122n))) {
      return xalLeanPascalLoop(s, al_wrap((i + 1n)), n, null, cons(bytesByte(al_wrap((c - 32n))), acc));
    } else if (al_truthy(xalIsIdentChar(c))) {
      return xalLeanPascalLoop(s, al_wrap((i + 1n)), n, null, cons(stringRef(s, i), acc));
    } else {
      return xalLeanPascalLoop(s, al_wrap((i + 1n)), n, null, cons(xalSanChar(c), acc));
    }
  }
}

/** Builds a PascalCase Lean identifier for structs/ADTs, prefixing `S` if it would start with a digit. */
export function xalLeanPascalIdent(sym_2: unknown): unknown {
  const raw = (symbolp(sym_2) ? al_str(sym_2) : sym_2);
  const p = xalLeanPascalLoop(raw, 0n, al_len(raw), true, null);
  const c0 = al_at(p, 0n);
  if (((c0 >= 48n) && (c0 <= 57n))) {
    return ("S" + p);
  } else {
    return p;
  }
}

/** Maps an Alien struct or data type name to a PascalCase Lean type name, avoiding Lean builtin type collisions. */
export function xalLeanTypeIdent(sym_2: unknown): unknown {
  const p = xalLeanPascalIdent(sym_2);
  if ((al_equal(p, "Type") ||
    al_equal(p, "Prop") ||
    al_equal(p, "Sort") ||
    al_equal(p, "Int") ||
    al_equal(p, "Bool") ||
    al_equal(p, "String") ||
    al_equal(p, "Float") ||
    al_equal(p, "Nat") ||
    al_equal(p, "List") ||
    al_equal(p, "Option") ||
    al_equal(p, "AVal") ||
    al_equal(p, "Unit") ||
    al_equal(p, "Char"))) {
    return (p + "Val");
  } else {
    return p;
  }
}

/** Sanitizes an ADT variant constructor name into a valid Lean inductive constructor identifier. */
export function xalLeanVariantIdent(sym_2: unknown): unknown {
  return xalLeanIdent(sym_2);
}

/** Maps scalar Alien type symbols (`i64`/`int`/`fixnum`, `f64`/`float`, `bool`, `str`/`string`) to internal kind tags. */
export function xalScalarKind(ty: unknown): unknown {
  if ((!symbolp(ty))) {
    return null;
  } else {
    const s = stringDowncase(al_str(ty));
    if ((al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "integer") || al_equal(s, "fixnum"))) {
      return sym("int");
    } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
      return sym("float");
    } else if (al_equal(s, "bool")) {
      return sym("bool");
    } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
      return sym("str");
    } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
      return sym("sym");
    } else {
      return null;
    }
  }
}

/** Tests whether an internal type-kind descriptor represents a homogeneous typed `(list T)`. */
export function xalListKindP(k: unknown): unknown {
  return (pairp(k) ? xalnTagP(k, sym("list")) : null);
}

/** Tests whether an internal type-kind descriptor represents a typed nullable `(? T)` (`Option <LeanType>`). */
export function xalOptKindP(k: unknown): unknown {
  return (
    pairp(k)
      ? (
        al_truthy(xalnTagP(k, sym("opt")))
          ? (pairp(tail(k)) && al_bool((tail(tail(k)) === null)))
          : null
      )
      : null
  );
}

/** Extracts instantiated type-argument kinds from a parameterized `(data ...)` or `(struct ...)` kind. */
export function xalKindTargs(k: unknown): unknown {
  if ((pairp(k) &&
    (al_truthy(xalnTagP(k, sym("data"))) || al_truthy(xalnTagP(k, sym("struct")))) &&
    pairp(tail(k)) &&
    pairp(tail(tail(k))))) {
    return nth(2n, k);
  } else {
    return null;
  }
}

/** Resolves a list of Alien type arguments into internal type-kind descriptors, failing on any unsupported arg. */
export function xalTypeKindList(tys: unknown, tpEnv: unknown, smap: unknown, dmap: unknown, allowAval: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return cons(true, reverse(acc));
  } else {
    const k = xalTypeKindIn(head(tys), tpEnv, smap, dmap, allowAval);
    if ((k === null)) {
      return cons(null, null);
    } else {
      return xalTypeKindList(tail(tys), tpEnv, smap, dmap, allowAval, cons(k, acc));
    }
  }
}

/** Returns the ordered header parameter list (type + effect params) of a parsed struct record. */
// local
function xalSrecAllParams(srec: unknown): unknown {
  if ((al_len(srec) >= 7n)) {
    return al_at(srec, 6n);
  } else {
    return al_at(srec, 4n);
  }
}

/** Returns the ordered header parameter list (type + effect params) of a parsed data record. */
// local
function xalDarecAllParams(darec: unknown): unknown {
  if ((al_len(darec) >= 5n)) {
    return al_at(darec, 4n);
  } else {
    return al_at(darec, 2n);
  }
}

/** Resolves an Alien type expression under generic type-parameter bindings into an internal kind descriptor. */
export function xalTypeKindIn(ty: unknown, tpEnv: unknown, smap: unknown, dmap: unknown, allowAval: unknown): unknown {
  if (al_truthy(xalT18CtrTypeP(ty))) {
    return xalT18CtrKind(ty);
  } else if (al_truthy(xalT14RefTypeP(ty))) {
    return al_or(
      xalT14RefKind(ty, tpEnv, smap, dmap),
      () => xalTypeKindIn(head(tail(ty)), tpEnv, smap, dmap, allowAval)
    );
  } else if ((ty === null)) {
    if (al_truthy(allowAval)) {
      return sym("aval");
    } else {
      return null;
    }
  } else if (symbolp(ty)) {
    if (((!(tpEnv === null)) && tpEnv.has(ty))) {
      return (tpEnv.get(ty) ?? null);
    } else {
      const sk = xalScalarKind(ty);
      if ((!(sk === null))) {
        return sk;
      } else {
        const s = xalUnbangTypeStr(ty);
        if (al_truthy(xalT15RecSymOkP(s))) {
          return [sym("rec"), s];
        } else if (al_equal(s, "i64-vec")) {
          return sym("i64vec");
        } else if (al_equal(s, "f64-vec")) {
          return sym("f64vec");
        } else if (al_equal(s, "f32-vec")) {
          return sym("f32vec");
        } else if (al_equal(s, "i32-vec")) {
          return sym("i32vec");
        } else if (al_equal(s, "u8-vec")) {
          return sym("u8vec");
        } else if (al_equal(s, "list")) {
          return [sym("list"), sym("aval")];
        } else if (((!(dmap === null)) && dmap.has(ty) && (xalDarecAllParams((dmap.get(ty) ?? null)) === null))) {
          return [sym("data"), ty, null];
        } else if (((!(smap === null)) &&
          smap.has(ty) &&
          al_truthy(al_at((smap.get(ty) ?? null), 3n)) &&
          (xalSrecAllParams((smap.get(ty) ?? null)) === null))) {
          return [sym("struct"), ty, null];
        } else {
          if (al_truthy(allowAval)) {
            return sym("aval");
          } else {
            return null;
          }
        }
      }
    }
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const targs = tail(ty);
    const tlen = xalProperListLen(tail(ty));
    const hs = xalUnbangTypeStr(head(ty));
    if ((!(xalT12SymsetKind(ty) === null))) {
      return xalT12SymsetKind(ty);
    } else if ((al_equal(stringDowncase(al_str(hd)), "list") && (tlen === 1n))) {
      const ik = xalTypeKindIn(head(targs), tpEnv, smap, dmap, true);
      return [sym("list"), ((ik === null) ? sym("aval") : ik)];
    } else if ((al_equal(hs, "i64-vec") && (tlen === 1n) && al_truthy(xalT21cLenSlotKP(head(targs))))) {
      return sym("i64vec");
    } else if ((al_equal(hs, "f64-vec") && (tlen === 1n) && al_truthy(xalT21cLenSlotKP(head(targs))))) {
      return sym("f64vec");
    } else if ((al_equal(hs, "f32-vec") && (tlen === 1n) && al_truthy(xalT21cLenSlotKP(head(targs))))) {
      return sym("f32vec");
    } else if ((al_equal(hs, "i32-vec") && (tlen === 1n) && al_truthy(xalT21cLenSlotKP(head(targs))))) {
      return sym("i32vec");
    } else if ((al_equal(hs, "u8-vec") && (tlen === 1n) && al_truthy(xalT21cLenSlotKP(head(targs))))) {
      return sym("u8vec");
    } else if (((allowAval === null) &&
      al_equal(hs, "vec") &&
      (tlen === 2n) &&
      (al_truthy(xalT12LenSymP(head(tail(targs)))) || al_truthy(xalT21cLinShapeP(head(tail(targs))))))) {
      return sym("bvec");
    } else if (((allowAval === null) && al_equal(hs, "?") && (tlen === 1n))) {
      const ik = xalTypeKindIn(head(targs), tpEnv, smap, dmap, null);
      if (((!(ik === null)) &&
        (al_eq(ik, sym("int")) ||
          al_eq(ik, sym("str")) ||
          al_eq(ik, sym("float")) ||
          al_eq(ik, sym("sym")) ||
          al_truthy(xalT12SymsetKindP(ik)) ||
          al_truthy(xalT21aNtOptInnerP(ik, smap))))) {
        return [sym("opt"), ik];
      } else {
        return null;
      }
    } else if (((al_equal(hs, "vec") && ((tlen === 1n) || (tlen === 2n))) ||
      ((al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) && (tlen === 1n)) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen === 2n)) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= 1n)) ||
      (al_equal(hs, "or") && (tlen >= 2n)))) {
      if (al_truthy(allowAval)) {
        return sym("aval");
      } else {
        return null;
      }
    } else if (((!(dmap === null)) && dmap.has(hd))) {
      const allPs = xalDarecAllParams((dmap.get(hd) ?? null));
      if (((!(allPs === null)) &&
        (tlen === xalProperListLen(allPs)) &&
        al_truthy(xalEffArgsPureP(targs, allPs)))) {
        const vtargs = xalFilterTypeArgs(targs, allPs, null);
        return xalLetOkNil(
          (ksr(xalTypeKindList(vtargs, tpEnv, smap, dmap, allowAval, null)))(),
          [sym("data"), hd, ksr]
        );
      } else {
        return null;
      }
    } else if (((!(smap === null)) && smap.has(hd) && al_truthy(al_at((smap.get(hd) ?? null), 3n)))) {
      const allPs = xalSrecAllParams((smap.get(hd) ?? null));
      if (((!(allPs === null)) &&
        (tlen === xalProperListLen(allPs)) &&
        al_truthy(xalEffArgsPureP(targs, allPs)))) {
        const vtargs = xalFilterTypeArgs(targs, allPs, null);
        return xalLetOkNil(
          (ksr(xalTypeKindList(vtargs, tpEnv, smap, dmap, allowAval, null)))(),
          [sym("struct"), hd, ksr]
        );
      } else {
        return null;
      }
    } else {
      if (al_truthy(allowAval)) {
        return sym("aval");
      } else {
        return null;
      }
    }
  } else {
    if (al_truthy(allowAval)) {
      return sym("aval");
    } else {
      return null;
    }
  }
}

/** Resolves a monomorphic Alien type expression into an internal kind descriptor (failing on unmodeled types). */
export function xalTypeKind(ty: unknown, smap: unknown, dmap: unknown): unknown {
  return xalTypeKindIn(ty, null, smap, dmap, null);
}

/** Resolves a struct or ADT field type into an internal kind, defaulting untyped or opaque fields to `'aval`. */
export function xalFieldTypeKindIn(ty: unknown, tpEnv: unknown, smap: unknown, dmap: unknown): unknown {
  if ((ty === null)) {
    return sym("aval");
  } else {
    const k = xalTypeKindIn(ty, tpEnv, smap, dmap, true);
    if ((k === null)) {
      return sym("aval");
    } else {
      return k;
    }
  }
}

/** Detects whether a struct/variant field type is erased to `AVal` or drops a length guard in `_typed` despite enforcing a runtime field guard. */
export function xalAvalFieldGuardedP(ty: unknown, tps: unknown, tpEnv: unknown, smap: unknown, dmap: unknown): unknown {
  if (al_truthy(xalT14RefTypeP(ty))) {
    return (
      (xalT14RefKind(ty, tpEnv, smap, dmap) === null)
        ? xalAvalFieldGuardedP(head(tail(ty)), tps, tpEnv, smap, dmap)
        : null
    );
  } else if ((ty === null)) {
    return null;
  } else if ((!(xalVecTypeLen(ty) === null))) {
    return true;
  } else if (symbolp(ty)) {
    if (((!(tps === null)) && (!(member(ty, tps) === null)))) {
      return null;
    } else {
      const s = xalUnbangTypeStr(ty);
      if ((al_equal(s, "any") || al_equal(s, "val") || al_equal(s, "bool") || al_equal(s, "boolean"))) {
        return null;
      } else {
        return al_bool((xalTypeKindIn(ty, tpEnv, smap, dmap, null) === null));
      }
    }
  } else {
    return al_bool((xalTypeKindIn(ty, tpEnv, smap, dmap, null) === null));
  }
}

/** Checks whether any field in a struct or data variant has an `AVal`-erased runtime-guarded type. */
export function xalAnyAvalFieldGuardedP(ftypes: unknown, tps: unknown, tpEnv: unknown, smap: unknown, dmap: unknown): unknown {
  if ((ftypes === null)) {
    return null;
  } else if (al_truthy(xalAvalFieldGuardedP(head(ftypes), tps, tpEnv, smap, dmap))) {
    return true;
  } else {
    return xalAnyAvalFieldGuardedP(tail(ftypes), tps, tpEnv, smap, dmap);
  }
}

/** Resolves a monomorphic struct/variant field type into an internal kind with `'aval` fallback. */
export function xalFieldTypeKind(ty: unknown, smap: unknown, dmap: unknown): unknown {
  return xalFieldTypeKindIn(ty, null, smap, dmap);
}

/** Renders a list of type-argument kinds as parenthesized Lean type argument strings. */
export function xalKindLeanArgs(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xalKindLeanArgs(tail(ks), cons(xalKindLeanTypeInner(head(ks), null), acc));
  }
}

/** Renders an internal type-kind descriptor to Lean 4 type syntax, parenthesizing compound types in arg position. */
export function xalKindLeanTypeInner(k: unknown, topP: unknown): unknown {
  if ((pairp(k) && al_truthy(xalnTagP(k, sym("utd"))))) {
    return xalKindLeanTypeInner(tail(k), topP);
  } else if (al_truthy(xalT14RefKindP(k))) {
    return ("(Subtype (α := " + xalKindLeanType(head(tail(k))) + ") " + head(tail(tail(k))) + ")");
  } else if (al_eq(k, sym("int"))) {
    return "Int";
  } else if (al_eq(k, sym("float"))) {
    return "Float";
  } else if ((al_eq(k, sym("bool")) || al_eq(k, sym("tbool")))) {
    return "Bool";
  } else if (al_eq(k, sym("str"))) {
    if (al_truthy(topP)) {
      return "List UInt8";
    } else {
      return "(List UInt8)";
    }
  } else if (al_eq(k, sym("aval"))) {
    return "AVal";
  } else if ((al_eq(k, sym("i64vec")) || al_eq(k, sym("i32vec")) || al_eq(k, sym("u8vec")))) {
    if (al_truthy(topP)) {
      return "List Int";
    } else {
      return "(List Int)";
    }
  } else if (al_eq(k, sym("bvec"))) {
    if (al_truthy(topP)) {
      return "List AVal";
    } else {
      return "(List AVal)";
    }
  } else if ((al_eq(k, sym("f32vec")) || al_eq(k, sym("f64vec")))) {
    if (al_truthy(topP)) {
      return "List Float";
    } else {
      return "(List Float)";
    }
  } else if (al_truthy(xalOptKindP(k))) {
    const inner = ("Option " + xalKindLeanTypeInner(head(tail(k)), null));
    if (al_truthy(topP)) {
      return inner;
    } else {
      return ("(" + inner + ")");
    }
  } else if (al_truthy(xalListKindP(k))) {
    const inner = ("List " + xalKindLeanTypeInner(head(tail(k)), null));
    if (al_truthy(topP)) {
      return inner;
    } else {
      return ("(" + inner + ")");
    }
  } else if ((pairp(k) && (al_truthy(xalnTagP(k, sym("data"))) || al_truthy(xalnTagP(k, sym("struct")))))) {
    const base = xalLeanTypeIdent(head(tail(k)));
    const targs = xalKindTargs(k);
    if ((targs === null)) {
      return base;
    } else {
      const inner = (base + " " + xalJoin(xalKindLeanArgs(targs, null), " "));
      if (al_truthy(topP)) {
        return inner;
      } else {
        return ("(" + inner + ")");
      }
    }
  } else {
    return "AVal";
  }
}

/** Renders a top-level internal type-kind descriptor as a Lean 4 type string. */
export function xalKindLeanType(k: unknown): unknown {
  return xalKindLeanTypeInner(k, true);
}

/** Translates a list of Alien type expressions into non-top-level Lean type argument strings. */
export function xalTypeToLeanArgs(tys: unknown, tpset: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xalTypeToLeanArgs(tail(tys), tpset, smap, dmap, cons(xalTypeToLeanInner(head(tys), tpset, smap, dmap, null), acc));
  }
}

/** Translates an Alien type expression (with generic type variables in scope) into Lean 4 type syntax. */
export function xalTypeToLeanInner(ty: unknown, tpset: unknown, smap: unknown, dmap: unknown, topP: unknown): unknown {
  if (al_truthy(xalT14RefTypeP(ty))) {
    const k = xalT14RefKind(ty, null, smap, dmap);
    if ((k === null)) {
      return xalTypeToLeanInner(head(tail(ty)), tpset, smap, dmap, topP);
    } else {
      return xalKindLeanType(k);
    }
  } else if ((ty === null)) {
    return "AVal";
  } else if (symbolp(ty)) {
    if (((!(tpset === null)) && (!(member(ty, tpset) === null)))) {
      return xalLeanIdent(ty);
    } else {
      const s = xalUnbangTypeStr(ty);
      if ((al_equal(s, "i64") || al_equal(s, "int") || al_equal(s, "integer") || al_equal(s, "fixnum"))) {
        return "Int";
      } else if (al_equal(s, "bool")) {
        return "Bool";
      } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
        if (al_truthy(topP)) {
          return "List UInt8";
        } else {
          return "(List UInt8)";
        }
      } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
        return "Float";
      } else if ((al_equal(s, "i64-vec") || al_equal(s, "i32-vec") || al_equal(s, "u8-vec"))) {
        if (al_truthy(topP)) {
          return "List Int";
        } else {
          return "(List Int)";
        }
      } else if ((al_equal(s, "f32-vec") || al_equal(s, "f64-vec"))) {
        if (al_truthy(topP)) {
          return "List Float";
        } else {
          return "(List Float)";
        }
      } else if (al_equal(s, "list")) {
        if (al_truthy(topP)) {
          return "List AVal";
        } else {
          return "(List AVal)";
        }
      } else if (((!(smap === null)) && smap.has(ty) && (xalSrecAllParams((smap.get(ty) ?? null)) === null))) {
        return xalLeanTypeIdent(ty);
      } else if (((!(dmap === null)) && dmap.has(ty) && (xalDarecAllParams((dmap.get(ty) ?? null)) === null))) {
        return xalLeanTypeIdent(ty);
      } else {
        return "AVal";
      }
    }
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const targs = tail(ty);
    const tlen = xalProperListLen(tail(ty));
    const hs = xalUnbangTypeStr(head(ty));
    if ((al_equal(stringDowncase(al_str(hd)), "list") && (tlen === 1n))) {
      const inner = ("List " + xalTypeToLeanInner(head(targs), tpset, smap, dmap, null));
      if (al_truthy(topP)) {
        return inner;
      } else {
        return ("(" + inner + ")");
      }
    } else if (((al_equal(hs, "i64-vec") || al_equal(hs, "i32-vec") || al_equal(hs, "u8-vec")) &&
      (tlen === 1n) &&
      al_truthy(xalT21cLenSlotKP(head(targs))))) {
      if (al_truthy(topP)) {
        return "List Int";
      } else {
        return "(List Int)";
      }
    } else if (((al_equal(hs, "f32-vec") || al_equal(hs, "f64-vec")) &&
      (tlen === 1n) &&
      al_truthy(xalT21cLenSlotKP(head(targs))))) {
      if (al_truthy(topP)) {
        return "List Float";
      } else {
        return "(List Float)";
      }
    } else if (((al_equal(hs, "vec") && ((tlen === 1n) || (tlen === 2n))) ||
      ((al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) && (tlen === 1n)) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen === 2n)) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= 1n)) ||
      (al_equal(hs, "or") && (tlen >= 2n)))) {
      return "AVal";
    } else if (((!(dmap === null)) &&
      dmap.has(hd) &&
      (tlen === xalProperListLen(xalDarecAllParams((dmap.get(hd) ?? null)))))) {
      const base = xalLeanTypeIdent(hd);
      const vtargs = xalFilterTypeArgs(targs, xalDarecAllParams((dmap.get(hd) ?? null)), null);
      const astrs = xalTypeToLeanArgs(vtargs, tpset, smap, dmap, null);
      if ((astrs === null)) {
        return base;
      } else {
        const inner = (base + " " + xalJoin(astrs, " "));
        if (al_truthy(topP)) {
          return inner;
        } else {
          return ("(" + inner + ")");
        }
      }
    } else if (((!(smap === null)) &&
      smap.has(hd) &&
      al_truthy(al_at((smap.get(hd) ?? null), 3n)) &&
      (tlen === xalProperListLen(xalSrecAllParams((smap.get(hd) ?? null)))))) {
      const base = xalLeanTypeIdent(hd);
      const vtargs = xalFilterTypeArgs(targs, xalSrecAllParams((smap.get(hd) ?? null)), null);
      const astrs = xalTypeToLeanArgs(vtargs, tpset, smap, dmap, null);
      if ((astrs === null)) {
        return base;
      } else {
        const inner = (base + " " + xalJoin(astrs, " "));
        if (al_truthy(topP)) {
          return inner;
        } else {
          return ("(" + inner + ")");
        }
      }
    } else {
      return "AVal";
    }
  } else {
    return "AVal";
  }
}

/** Translates a monomorphic Alien type expression into a parenthesized Lean 4 argument-position type. */
export function xalTypeToLean(ty: unknown, smap: unknown, dmap: unknown): unknown {
  return xalTypeToLeanInner(ty, null, smap, dmap, null);
}

/** Translates a monomorphic Alien type expression into an unparenthesized top-level Lean 4 type. */
export function xalTypeToLeanTop(ty: unknown, smap: unknown, dmap: unknown): unknown {
  return xalTypeToLeanInner(ty, null, smap, dmap, true);
}

/** Check Lean `DecidableEq` eligibility, threading the memo through recursive declarations. */
export function xalTypeDecidableEqMemo(ty: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown, memo: unknown): unknown {
  if ((depth <= 0n)) {
    return [true, memo];
  } else if ((ty === null)) {
    return [true, memo];
  } else if (symbolp(ty)) {
    if (((!(tpset === null)) && (!(member(ty, tpset) === null)))) {
      return [true, memo];
    } else {
      const s = xalUnbangTypeStr(ty);
      if ((al_equal(s, "f64") || al_equal(s, "float") || al_equal(s, "f32-vec") || al_equal(s, "f64-vec"))) {
        return [null, memo];
      } else if (((!(smap === null)) &&
        smap.has(ty) &&
        al_truthy(al_at((smap.get(ty) ?? null), 3n)) &&
        (xalSrecAllParams((smap.get(ty) ?? null)) === null))) {
        return xalDeclDecidableEqMemo(sym("struct"), (smap.get(ty) ?? null), smap, dmap, al_wrap((depth - 1n)), memo);
      } else if (((!(dmap === null)) && dmap.has(ty) && (xalDarecAllParams((dmap.get(ty) ?? null)) === null))) {
        return xalDeclDecidableEqMemo(sym("data"), (dmap.get(ty) ?? null), smap, dmap, al_wrap((depth - 1n)), memo);
      } else {
        return [true, memo];
      }
    }
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const targs = tail(ty);
    const tlen = xalProperListLen(tail(ty));
    const hs = xalUnbangTypeStr(head(ty));
    if ((al_equal(stringDowncase(al_str(hd)), "list") && (tlen === 1n))) {
      return xalTypeDecidableEqMemo(head(targs), tpset, smap, dmap, al_wrap((depth - 1n)), memo);
    } else if (((al_equal(hs, "f32-vec") || al_equal(hs, "f64-vec")) &&
      (tlen === 1n) &&
      al_truthy(xalT21cLenSlotKP(head(targs))))) {
      return [null, memo];
    } else if (((al_equal(hs, "i64-vec") || al_equal(hs, "i32-vec") || al_equal(hs, "u8-vec")) &&
      (tlen === 1n) &&
      al_truthy(xalT21cLenSlotKP(head(targs))))) {
      return [true, memo];
    } else if (((al_equal(hs, "vec") && ((tlen === 1n) || (tlen === 2n))) ||
      ((al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) && (tlen === 1n)) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen === 2n)) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= 1n)) ||
      (al_equal(hs, "or") && (tlen >= 2n)))) {
      return [true, memo];
    } else if (((!(smap === null)) &&
      smap.has(hd) &&
      al_truthy(al_at((smap.get(hd) ?? null), 3n)) &&
      (tlen === xalProperListLen(xalSrecAllParams((smap.get(hd) ?? null)))))) {
      const vtargs = xalFilterTypeArgs(targs, xalSrecAllParams((smap.get(hd) ?? null)), null);
      const [ok, next] = xalDeclDecidableEqMemo(sym("struct"), (smap.get(hd) ?? null), smap, dmap, al_wrap((depth - 1n)), memo);
      if (al_truthy(ok)) {
        return xalAllDecidableEqMemo(vtargs, tpset, smap, dmap, al_wrap((depth - 1n)), next);
      } else {
        return [null, next];
      }
    } else if (((!(dmap === null)) &&
      dmap.has(hd) &&
      (tlen === xalProperListLen(xalDarecAllParams((dmap.get(hd) ?? null)))))) {
      const vtargs = xalFilterTypeArgs(targs, xalDarecAllParams((dmap.get(hd) ?? null)), null);
      const [ok, next] = xalDeclDecidableEqMemo(sym("data"), (dmap.get(hd) ?? null), smap, dmap, al_wrap((depth - 1n)), memo);
      if (al_truthy(ok)) {
        return xalAllDecidableEqMemo(vtargs, tpset, smap, dmap, al_wrap((depth - 1n)), next);
      } else {
        return [null, next];
      }
    } else {
      return [true, memo];
    }
  } else {
    return [true, memo];
  }
}

/**
 * Cache completed declaration checks only. Remaining depth preserves the original cycle cutoff.
 * Fields use the declaration's own type parameters; caller type arguments are checked separately.
 */
export function xalDeclDecidableEqMemo(tag: unknown, rec: unknown, smap: unknown, dmap: unknown, depth: unknown, memo: unknown): unknown {
  const key = [tag, al_at(rec, 0n), depth];
  const hit = (memo.get(key) ?? null);
  if ((hit === null)) {
    const [ok, next] = (
  al_eq(tag, sym("struct"))
    ? xalAllDecidableEqMemo(al_at(rec, 2n), al_at(rec, 4n), smap, dmap, depth, memo)
    : xalDataDecidableEqMemo(al_at(rec, 1n), al_at(rec, 2n), smap, dmap, depth, memo)
);
    return [ok, mapPut(next, key, (al_truthy(ok) ? sym("yes") : sym("no")))];
  } else {
    return [al_eq(hit, sym("yes")), memo];
  }
}

/** Check every field in order, keeping memo entries from earlier siblings. */
export function xalAllDecidableEqMemo(ftypes: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown, memo: unknown): unknown {
  if ((ftypes === null)) {
    return [true, memo];
  } else {
    const [ok, next] = xalTypeDecidableEqMemo(head(ftypes), tpset, smap, dmap, depth, memo);
    if (al_truthy(ok)) {
      return xalAllDecidableEqMemo(tail(ftypes), tpset, smap, dmap, depth, next);
    } else {
      return [null, next];
    }
  }
}

/** Check equality eligibility for the fields of a struct using a fresh memo. */
export function xalAllDecidableEqPWith(ftypes: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  const [ok, _memo] = xalAllDecidableEqMemo(ftypes, tpset, smap, dmap, depth, new Map());
  return ok;
}

/** Checks whether all instantiated type-argument kinds support faithful structural `DecidableEq` (excluding bool/float). */
export function xalKindListDecidableEqP(ks: unknown, smap: unknown, dmap: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if ((al_eq(head(ks), sym("bool")) || al_eq(head(ks), sym("tbool")))) {
    return null;
  } else if (al_truthy(xalKindDecidableEqP(head(ks), smap, dmap))) {
    return xalKindListDecidableEqP(tail(ks), smap, dmap);
  } else {
    return null;
  }
}

/**
 * Does a (struct/data) type expression mention `bool` anywhere (transitively)?  Stored bools may hold
 * any truthy value at runtime, so structural equality over them is not modelled by Lean Bool equality.
 */
export function xalTyexprHasBoolP(ty: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  if ((depth <= 0n)) {
    return true;
  } else if ((ty === null)) {
    return null;
  } else if (symbolp(ty)) {
    const s = xalUnbangTypeStr(ty);
    if (al_equal(s, "bool")) {
      return true;
    } else if (((!(smap === null)) && smap.has(ty) && al_truthy(al_at((smap.get(ty) ?? null), 3n)))) {
      return xalTyexprListHasBoolP(al_at((smap.get(ty) ?? null), 2n), smap, dmap, al_wrap((depth - 1n)));
    } else if (((!(dmap === null)) && dmap.has(ty))) {
      return xalVariantsHaveBoolP(al_at((dmap.get(ty) ?? null), 1n), smap, dmap, al_wrap((depth - 1n)));
    } else {
      return null;
    }
  } else if (pairp(ty)) {
    return al_or(
      xalTyexprHasBoolP(head(ty), smap, dmap, depth),
      () => xalTyexprHasBoolP(tail(ty), smap, dmap, depth)
    );
  } else {
    return null;
  }
}

/** Checks whether any type expression in a list transitively contains a `bool` field. */
export function xalTyexprListHasBoolP(tys: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  if ((tys === null)) {
    return null;
  } else if (al_truthy(xalTyexprHasBoolP(head(tys), smap, dmap, depth))) {
    return true;
  } else {
    return xalTyexprListHasBoolP(tail(tys), smap, dmap, depth);
  }
}

/** Checks whether any variant of a `data` declaration transitively stores a `bool` field. */
export function xalVariantsHaveBoolP(vs: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  if ((vs === null)) {
    return null;
  } else if (al_truthy(xalTyexprListHasBoolP(al_at(head(vs), 2n), smap, dmap, depth))) {
    return true;
  } else {
    return xalVariantsHaveBoolP(tail(vs), smap, dmap, depth);
  }
}

/** Determines whether an internal type kind has sound Lean structural equality matching runtime `equal`. */
export function xalKindDecidableEqP(k: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(k, sym("float")) ||
    al_eq(k, sym("f32vec")) ||
    al_eq(k, sym("f64vec")) ||
    al_eq(k, sym("tbool")))) {
    return null;
  } else if (al_truthy(xalListKindP(k))) {
    return (
      (!(al_eq(head(tail(k)), sym("bool"))))
        ? (
          (!(al_eq(head(tail(k)), sym("tbool"))))
            ? xalKindDecidableEqP(head(tail(k)), smap, dmap)
            : null
        )
        : null
    );
  } else if ((pairp(k) && al_truthy(xalnTagP(k, sym("struct"))))) {
    const sn = head(tail(k));
    const targs = xalKindTargs(k);
    if (((!(smap === null)) && smap.has(sn))) {
      return (
        (!(al_truthy(xalTyexprListHasBoolP(al_at((smap.get(sn) ?? null), 2n), smap, dmap, 16n))))
          ? (
            al_truthy(xalAllDecidableEqPWith(al_at((smap.get(sn) ?? null), 2n), al_at((smap.get(sn) ?? null), 4n), smap, dmap, 16n))
              ? xalKindListDecidableEqP(targs, smap, dmap)
              : null
          )
          : null
      );
    } else {
      return null;
    }
  } else if ((pairp(k) && al_truthy(xalnTagP(k, sym("data"))))) {
    const tn = head(tail(k));
    const targs = xalKindTargs(k);
    if (((!(dmap === null)) && dmap.has(tn))) {
      return (
        (!(al_truthy(xalVariantsHaveBoolP(al_at((dmap.get(tn) ?? null), 1n), smap, dmap, 16n))))
          ? (
            al_truthy(xalDataDecidableEqPWith(al_at((dmap.get(tn) ?? null), 1n), al_at((dmap.get(tn) ?? null), 2n), smap, dmap, 16n))
              ? xalKindListDecidableEqP(targs, smap, dmap)
              : null
          )
          : null
      );
    } else {
      return null;
    }
  } else {
    return true;
  }
}

/** Formats parameter types into arrow-separated segments for Lean `/-- Alien type: ... -/` doc comments. */
export function xalFmtDocParamsLoop(params: XalSymlist, ptypes: readonly unknown[], tpset: unknown, smap: unknown, dmap: unknown, acc: XalStrlist): XalStrlist {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const pn = xalLeanIdent(head(params));
    const pt = al_list_head_or(ptypes, null);
    const ptStr = xalTypeToLeanInner(pt, tpset, smap, dmap, true);
    const seg = ("(" + pn + " : " + ptStr + ") -> ");
    return xalFmtDocParamsLoop(tail(params), (pairp(ptypes) ? tail(ptypes) : null), tpset, smap, dmap, cons(seg, acc));
  }
}

/** Emits a Lean doc comment recording the original Alien type signature above typed `AVal` definitions. */
export function xalEmitDefunDoc(d: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_at(d, 5n) === null)) {
    return "";
  } else {
    const params = al_at(d, 1n);
    const ptypes = al_at(d, 3n);
    const retTy = al_at(d, 4n);
    const tpset = al_at(d, 12n);
    const psegs = xalFmtDocParamsLoop(params, ptypes, tpset, smap, dmap, null);
    const rstr = xalTypeToLeanInner(retTy, tpset, smap, dmap, true);
    return ("/-- Alien type: " + bytesConcat(psegs) + rstr + " -/\n");
  }
}

/**
 * Typed / Untyped Defstruct & Inductive Data ADT Emission
 * Formats generic type parameters as Lean `(T : Type)` declaration binders.
 */
export function xalFmtTparamBindersLoop(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalFmtTparamBindersLoop(tail(tps), cons((" (" + xalLeanIdent(head(tps)) + " : Type)"), acc));
  }
}

/** Formats generic type parameters as space-prefixed type arguments for inductive return signatures. */
export function xalFmtTparamAppLoop(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalFmtTparamAppLoop(tail(tps), cons((" " + xalLeanIdent(head(tps))), acc));
  }
}

/** Emits Lean `structure` field declarations (`field : LeanType`) for a typed `defstruct`. */
export function xalStructFieldLines(fields: XalSymlist, ftypes: readonly unknown[], tpset: unknown, smap: unknown, dmap: unknown, acc: XalStrlist): string {
  if ((fields === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const fn = xalLeanIdent(head(fields));
    const ft = al_list_head_or(ftypes, null);
    const lt = xalTypeToLeanInner(ft, tpset, smap, dmap, true);
    const ln = ("  " + fn + " : " + lt + "\n");
    return xalStructFieldLines(tail(fields), (pairp(ftypes) ? tail(ftypes) : null), tpset, smap, dmap, cons(ln, acc));
  }
}

/** Encodes struct field names as Lean parameter variables for the `AVal` vector constructor. */
export function xalStructMkElems(fields: XalSymlist, acc: XalStrlist): XalStrlist {
  return xalRevAppend(
    acc,
    xalListMap(
      ((f) => {
        return xalLeanVar(f);
      }),
      fields
    )
  );
}

/** Emits `AVal` struct getter (`aVecRef`) and type-guarded functional updater (`aVecSet`) definitions using AOT's layout guard. */
export function xalStructAccFns(sn: unknown, gpred: unknown, fields: unknown, ftypes: unknown, allowBig: unknown, tenvS: unknown, idx: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const aname = xalLeanIdent(xalStructOpSymGet(sn, head(fields)));
    const uname = xalLeanIdent(xalStructOpSymSet(sn, head(fields)));
    const istr = al_str(idx);
    const ft = al_list_head_or(ftypes, null);
    const rref = ("(aVecRef v (AVal.int " + istr + "))");
    const rbody = (al_truthy(allowBig) ? rref : xalAvalWrapRetGuardDef(ft, rref, tenvS));
    const adef = ("@[simp] def " + aname + " (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int " + istr + ") | _ => aGuardTy (" + gpred + " v) v " + rbody + "\n");
    const setv = ("(aVecSet v (AVal.int " + istr + ") nv)");
    const uinner = xalAvalWrapValGuard(ft, "nv", setv, tenvS, allowBig);
    const udef = ("@[simp] def " + uname + " (v : AVal) (nv : AVal) : AVal := aGuardTy (" + gpred + " v) v " + uinner + "\n");
    return xalStructAccFns(sn, gpred, tail(fields), (pairp(ftypes) ? tail(ftypes) : null), allowBig, tenvS, al_wrap((idx + 1n)), cons(udef, cons(adef, acc)));
  }
}

/** Builds a list of `_` wildcard patterns matching the field arity of a struct type predicate. */
export function xalStructWilds(n: bigint, acc: XalStrlist): XalStrlist {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xalStructWilds(al_wrap((n - 1n)), cons("_", acc));
  }
}

/** Emits a Lean `structure` (when typed) plus `AVal` constructor, predicate, getters, and `-with-` updaters. */
export function xalEmitStruct(srec: unknown, smap: unknown, dmap: unknown): unknown {
  const sn = al_at(srec, 0n);
  const pname = xalLeanTypeIdent(sn);
  const fields = al_at(srec, 1n);
  const ftypes = al_at(srec, 2n);
  const hasT = al_at(srec, 3n);
  const tparams = al_at(srec, 4n);
  const tpBind = xalFmtTparamBindersLoop(tparams, null);
  const tag = ("__struct_" + al_str(sn));
  const nf = xalProperListLen(fields);
  const sdef = (
    al_truthy(hasT)
      ? (() => {
        const der = (
          al_truthy(xalAllDecidableEqPWith(ftypes, tparams, smap, dmap, 16n))
            ? "deriving Repr, DecidableEq\n\n"
            : "deriving Repr\n\n"
        );
        return ("structure " + pname + tpBind + " where\n" + xalStructFieldLines(fields, ftypes, tparams, smap, dmap, null) + "  " + der);
      })()
      : ""
  );
  const mkLname = xalLeanIdent(xalStructOpSymMake(sn));
  const pLname = xalLeanIdent(xalStructOpSymPred(sn));
  const mkPstr = xalFmtParamsLoop(fields, "AVal", null);
  const fieldVars = xalStructMkElems(fields, null);
  const tenvS = [smap, dmap, null, null, tparams];
  const isRawI64 = xalStructRawI64P(srec);
  const isRawF64 = xalStructRawF64P(srec);
  const allowBig = isRawI64;
  const mkVal = (al_truthy(isRawI64) ? ("(AVal.rawStruct 0 " + xalLeanStr(tag) + " [" + xalJoin(fieldVars, ", ") + "])") : (al_truthy(isRawF64) ? ("(AVal.rawStruct 1 " + xalLeanStr(tag) + " [" + xalJoin(fieldVars, ", ") + "])") : ("(AVal.vec [" + xalJoin(cons(("AVal.sym " + xalLeanStr(tag)), fieldVars), ", ") + "])")));
  const mkBody = xalFieldConds(ftypes, fieldVars, mkVal, tenvS, allowBig);
  const mkDef = (
    (al_len(mkPstr) === 0n)
      ? ("@[simp] def " + mkLname + " : AVal := " + mkBody + "\n")
      : ("@[simp] def " + mkLname + " " + mkPstr + " : AVal := " + mkBody + "\n")
  );
  const wilds = xalStructWilds(nf, null);
  const patElems = cons(("AVal.sym " + xalLeanStr(tag)), wilds);
  const pDef = (al_truthy(isRawI64) ? ("@[simp] def " + pLname + " : AVal -> AVal\n" + "  | AVal.rawStruct 0 " + xalLeanStr(tag) + " [" + xalJoin(wilds, ", ") + "] => aTrue\n" + "  | _ => AVal.nil\n") : (al_truthy(isRawF64) ? ("@[simp] def " + pLname + " : AVal -> AVal\n" + "  | AVal.rawStruct 1 " + xalLeanStr(tag) + " [" + xalJoin(wilds, ", ") + "] => aTrue\n" + "  | _ => AVal.nil\n") : ("@[simp] def " + pLname + " : AVal -> AVal\n" + "  | AVal.vec [" + xalJoin(patElems, ", ") + "] => aTrue\n" + "  | _ => AVal.nil\n")));
  const gpred = xalStructGuardPred(sn, srec);
  const fdefs = xalStructAccFns(sn, gpred, fields, ftypes, allowBig, tenvS, 1n, null);
  if (al_truthy(xalT21aNtSrecP(srec))) {
    return (sdef + xalT21aEmitNtAval(srec, smap, dmap));
  } else {
    return (sdef + mkDef + pDef + fdefs + "\n");
  }
}

/**
 * Formats an ADT variant's fields as Lean `(field : Type)` ctor params, renaming a binder that spells a type
 * parameter (it would capture it in the result type, e.g. `(Err (err err))`; fields are positional).
 */
export function xalDataCtorParams(fields: XalSymlist, ftypes: readonly unknown[], tpset: unknown, smap: unknown, dmap: unknown, acc: XalStrlist): XalStrlist {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const fn0 = xalLeanIdent(head(fields));
    const fn = (al_truthy(xalTparamIdentClashP(fn0, tpset)) ? ("__xal_f_" + fn0) : fn0);
    const ft = al_list_head_or(ftypes, null);
    const lt = xalTypeToLeanInner(ft, tpset, smap, dmap, true);
    const seg = ("(" + fn + " : " + lt + ")");
    return xalDataCtorParams(tail(fields), (pairp(ftypes) ? tail(ftypes) : null), tpset, smap, dmap, cons(seg, acc));
  }
}

/** Does a Lean identifier coincide with the Lean name of one of a declaration's type parameters? */
export function xalTparamIdentClashP(ident: unknown, tps: unknown): unknown {
  if ((!pairp(tps))) {
    return null;
  } else if (al_equal(ident, xalLeanIdent(head(tps)))) {
    return true;
  } else {
    return xalTparamIdentClashP(ident, tail(tps));
  }
}

/** Emits all `| Ctor ... : TypeName` constructor lines of a Lean `inductive` ADT declaration. */
export function xalDataVariantLines(tretStr: unknown, vs: unknown, tpset: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const v = head(vs);
    const vn = xalLeanVariantIdent(al_at(v, 0n));
    const fields = al_at(v, 1n);
    const ftypes = al_at(v, 2n);
    const pstrs = xalDataCtorParams(fields, ftypes, tpset, smap, dmap, null);
    const line = (
      (pstrs === null)
        ? ("  | " + vn + " : " + tretStr + "\n")
        : ("  | " + vn + " " + xalJoin(pstrs, " ") + " : " + tretStr + "\n")
    );
    return xalDataVariantLines(tretStr, tail(vs), tpset, smap, dmap, cons(line, acc));
  }
}

/** Check all variants, sharing completed type checks across their fields. */
export function xalDataDecidableEqMemo(vs: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown, memo: unknown): unknown {
  if ((vs === null)) {
    return [true, memo];
  } else {
    const [ok, next] = xalAllDecidableEqMemo(al_at(head(vs), 2n), tpset, smap, dmap, depth, memo);
    if (al_truthy(ok)) {
      return xalDataDecidableEqMemo(tail(vs), tpset, smap, dmap, depth, next);
    } else {
      return [null, next];
    }
  }
}

/** Check equality eligibility for an inductive type using a fresh memo. */
export function xalDataDecidableEqPWith(vs: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  const [ok, _memo] = xalDataDecidableEqMemo(vs, tpset, smap, dmap, depth, new Map());
  return ok;
}

/** Emits a Lean `inductive` declaration (with `Repr` and optional `DecidableEq`) for an Alien `data` type. */
export function xalEmitData(darec: unknown, smap: unknown, dmap: unknown): unknown {
  const tn = al_at(darec, 0n);
  const tnameStr = xalLeanTypeIdent(tn);
  const vs = al_at(darec, 1n);
  const tparams = al_at(darec, 2n);
  const tpBind = xalFmtTparamBindersLoop(tparams, null);
  const tretStr = (tnameStr + xalFmtTparamAppLoop(tparams, null));
  const der = (
    al_truthy(xalDataDecidableEqPWith(vs, tparams, smap, dmap, 16n))
      ? "  deriving Repr, DecidableEq\n\n"
      : "  deriving Repr\n\n"
  );
  return ("inductive " + tnameStr + tpBind + " where\n" + xalDataVariantLines(tretStr, vs, tparams, smap, dmap, null) + der);
}

/** Emits all topologically sorted struct and data declarations in dependency order. */
export function xalEmitTypeDeclsLoop(tdecls: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  if ((tdecls === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const td = head(tdecls);
    const s = (
      al_truthy(xalnTagP(td, sym("data")))
        ? xalEmitData(tail(td), smap, dmap)
        : xalEmitStruct(tail(td), smap, dmap)
    );
    return xalEmitTypeDeclsLoop(tail(tdecls), smap, dmap, cons(s, acc));
  }
}

/**
 * Non-zero divisor tracking inside vt (integer keys 0=nz-int, 1=nz-fx, disjoint from symbol keys)
 * Retrieves the map of symbols proven nonzero (either unbounded int or mod-2^61 fixnum) from the value-typing env.
 */
export function xalVtGetNzMap(vt: ReadonlyMap<unknown, unknown>, isFx: boolean): ReadonlyMap<unknown, unknown> {
  return al_map_get_or(vt, (al_truthy(isFx) ? 1n : 0n), new Map());
}

/** Tests whether a variable symbol is statically known to be nonzero in the current branch. */
export function xalVtIsNzP(vt: ReadonlyMap<unknown, unknown>, sym_2: unknown, isFx: boolean): boolean {
  return (symbolp(sym_2) && al_bool((xalVtGetNzMap(vt, isFx)).has(sym_2)));
}

/** Records that a variable symbol is proven nonzero under the current branch condition. */
export function xalVtMarkNz(vt: ReadonlyMap<unknown, unknown>, sym_2: unknown, isFx: boolean): ReadonlyMap<unknown, unknown> {
  const k = (al_truthy(isFx) ? 1n : 0n);
  return mapPut(vt, k, mapPut(xalVtGetNzMap(vt, isFx), sym_2, true));
}

/** Retrieves the map of variables proven to lie inside the 61-bit signed fixnum range from `vt`. */
export function xalVtGetFixMap(vt: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  return al_map_get_or(vt, 2n, new Map());
}

/** Tests whether a variable is statically known to be a valid 61-bit fixnum. */
export function xalVtIsFixP(vt: ReadonlyMap<unknown, unknown>, sym_2: unknown): boolean {
  return (symbolp(sym_2) && al_bool(xalVtGetFixMap(vt).has(sym_2)));
}

/** Records that a variable is proven to be within the 61-bit signed fixnum range. */
export function xalVtMarkFix(vt: ReadonlyMap<unknown, unknown>, sym_2: unknown): ReadonlyMap<unknown, unknown> {
  return mapPut(vt, 2n, mapPut(xalVtGetFixMap(vt), sym_2, true));
}

/**
 * Records that a variable's declared type is the exact arbitrary-precision `int`, which carries NO fix61
 * range: such a variable may hold a bigint at runtime, so no wrap/trap assumption is available for it.
 */
export function xalVtMarkExactInt(vt: ReadonlyMap<unknown, unknown>, sym_2: unknown): ReadonlyMap<unknown, unknown> {
  return mapPut(vt, 16n, mapPut(al_map_get_or(vt, 16n, new Map()), sym_2, true));
}

/** Tests whether a variable was declared with the exact arbitrary-precision `int` type. */
export function xalVtIsExactIntP(vt: ReadonlyMap<unknown, unknown>, sym_2: unknown): boolean {
  return (symbolp(sym_2) && al_bool((al_map_get_or(vt, 16n, new Map())).has(sym_2)));
}

/**
 * Vector bounds & integer interval tracking inside vt (integer keys:
 * 3=nonneg, 4=cap-ok(i64vec), 5=lt-vlen/lt-sym alist, 6=vlen-min map,
 * 7=vlen-alias alist, 9=int-bounds map, 10=le-vlen/le-sym alist,
 * 11=vlen-exact map, 12=eq-vlen-pairs alist, 13=vlen-sym map, 14=fn ret-vlens map,
 * 15=i64-returning typed fns map)
 * Maximum safe element count (2^25) accepted for `i64-vec-make` without risking runtime allocation traps.
 */
export function xalI64vecMaxLen(): unknown {
  return 33554432n;
}

/** Maximum safe element count accepted for `i32-vec-make` in typed vector bounds tracking. */
export function xalI32vecMaxLen(): unknown {
  return 134217724n;
}

/** Maximum safe element count accepted for `f32-vec-make` in typed vector bounds tracking. */
export function xalF32vecMaxLen(): unknown {
  return 134217724n;
}

/** Maximum safe element count (2^28) accepted for `u8-vec-make` in typed vector bounds tracking. */
export function xalU8vecMaxLen(): unknown {
  return 268435456n;
}

/** Lowest packed i64 lane, used to bound writes and reads in the extractor. */
export function xalI64MinVal(): unknown {
  return -9223372036854775808n;
}

/** Highest packed i64 lane, used to bound writes and reads in the extractor. */
export function xalI64MaxVal(): unknown {
  return 9223372036854775807n;
}

/** Minimum signed 32-bit integer value (-2^31) used by i32 interval and wrapping checks. */
export function xalI32MinVal(): unknown {
  return (0n - 2147483648n);
}

/** Maximum signed 32-bit integer value (2^31 - 1) used by i32 interval and wrapping checks. */
export function xalI32MaxVal(): unknown {
  return 2147483647n;
}

/** Fetches a keyed sub-map from the `vt` refinement environment, defaulting to an empty map. */
export function xalVtGetMapK(vt: ReadonlyMap<unknown, unknown>, k: bigint): ReadonlyMap<unknown, unknown> {
  return al_map_get_or(vt, k, new Map());
}

/** Fetches a keyed association list (e.g. `<`/`<=` length relations) from the `vt` refinement environment. */
export function xalVtGetListK(vt: unknown, k: unknown): unknown {
  return (vt.get(k) ?? null);
}

/** Tests whether a variable is statically known to be non-negative in `vt`. */
export function xalVtIsNonnegP(vt: unknown, sym_2: unknown): unknown {
  return (symbolp(sym_2) && al_bool((xalVtGetMapK(vt, 3n)).has(sym_2)));
}

/** Records a non-negativity fact for a variable in `vt`. */
export function xalVtMarkNonneg(vt: unknown, sym_2: unknown): unknown {
  return mapPut(vt, 3n, mapPut(xalVtGetMapK(vt, 3n), sym_2, true));
}

/** Tests whether a variable is known to be within the safe `i64-vec` capacity cap. */
export function xalVtIsCapOkP(vt: unknown, sym_2: unknown): unknown {
  return (symbolp(sym_2) && al_bool((xalVtGetMapK(vt, 4n)).has(sym_2)));
}

/** Marks a variable as bounded below the `i64-vec` allocation limit. */
export function xalVtMarkCapOk(vt: unknown, sym_2: unknown): unknown {
  return mapPut(vt, 4n, mapPut(xalVtGetMapK(vt, 4n), sym_2, true));
}

/** Checks whether an `(a . b)` symbol pair appears in a relational fact list. */
export function xalAlistHasPairP(xs: unknown, a: unknown, b: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const p = head(xs);
    if ((al_truthy(xalnTagP(p, a)) && al_eq(tail(p), b))) {
      return true;
    } else {
      return xalAlistHasPairP(tail(xs), a, b);
    }
  }
}

/** Drops every relational pair mentioning a shadowed symbol from a `vt` association list. */
export function xalAlistDropSym(xs: unknown, sym_2: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const p = head(xs);
    if ((al_truthy(xalnTagP(p, sym_2)) || al_eq(tail(p), sym_2))) {
      return xalAlistDropSym(tail(xs), sym_2, acc);
    } else {
      return xalAlistDropSym(tail(xs), sym_2, cons(p, acc));
    }
  }
}

/** Looks up the target symbol associated with a key in a `vt` association list (e.g. vector length aliases). */
export function xalAlistGetSym(xs: unknown, sym_2: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xalnTagP(head(xs), sym_2))) {
    return tail(head(xs));
  } else {
    return xalAlistGetSym(tail(xs), sym_2);
  }
}

/** Records the strict inequality `isym < len(vsym)` (or `isym < sym`) in `vt` for vector bounds proofs. */
export function xalVtMarkLtVlen(vt: unknown, isym: unknown, vsym: unknown): unknown {
  const xs = xalVtGetListK(vt, 5n);
  if (al_truthy(xalAlistHasPairP(xs, isym, vsym))) {
    return vt;
  } else {
    return mapPut(vt, 5n, cons(cons(isym, vsym), xs));
  }
}

/** Queries whether `isym` is statically known to be strictly less than `vsym`'s length. */
export function xalVtIsLtVlenP(vt: unknown, isym: unknown, vsym: unknown): unknown {
  return (
    symbolp(isym)
      ? (symbolp(vsym) ? xalAlistHasPairP(xalVtGetListK(vt, 5n), isym, vsym) : null)
      : null
  );
}

/** Records the non-strict inequality `isym <= len(vsym)` (or `isym <= sym`) in `vt`. */
export function xalVtMarkLeVlen(vt: unknown, isym: unknown, vsym: unknown): unknown {
  const xs = xalVtGetListK(vt, 10n);
  if (al_truthy(xalAlistHasPairP(xs, isym, vsym))) {
    return vt;
  } else {
    return mapPut(vt, 10n, cons(cons(isym, vsym), xs));
  }
}

/** Queries whether `isym` is known to be `<=` (or `<`) `vsym`'s length. */
export function xalVtIsLeVlenP(vt: unknown, isym: unknown, vsym: unknown): unknown {
  return (
    symbolp(isym)
      ? (
        symbolp(vsym)
          ? al_or(
            xalAlistHasPairP(xalVtGetListK(vt, 10n), isym, vsym),
            () => xalAlistHasPairP(xalVtGetListK(vt, 5n), isym, vsym)
          )
          : null
      )
      : null
  );
}

/** Returns the statically known minimum length of a vector symbol, defaulting to 0. */
export function xalVtGetVlenMin(vt: unknown, vsym: unknown): unknown {
  if ((!symbolp(vsym))) {
    return 0n;
  } else {
    const v = ((xalVtGetMapK(vt, 6n)).get(vsym) ?? null);
    if ((v === null)) {
      return 0n;
    } else {
      return v;
    }
  }
}

/** Tightens the known minimum length of a vector symbol monotonically in `vt`. */
export function xalVtMarkVlenMin(vt: unknown, vsym: unknown, k: unknown): unknown {
  const m = xalVtGetMapK(vt, 6n);
  const cur = (m.get(vsym) ?? null);
  const best = (((!(cur === null)) && (cur >= k)) ? cur : k);
  return mapPut(vt, 6n, mapPut(m, vsym, best));
}

/** Returns the statically known exact length of a vector symbol, or nil if unknown. */
export function xalVtGetVlenExact(vt: unknown, vsym: unknown): unknown {
  if ((!symbolp(vsym))) {
    return null;
  } else {
    return ((xalVtGetMapK(vt, 11n)).get(vsym) ?? null);
  }
}

/** Records an exact known length for a vector symbol and updates its minimum-length bound. */
export function xalVtMarkVlenExact(vt: unknown, vsym: unknown, k: unknown): unknown {
  const vt1 = xalVtMarkVlenMin(vt, vsym, k);
  return mapPut(vt1, 11n, mapPut(xalVtGetMapK(vt1, 11n), vsym, k));
}

/** Records that a bound vector symbol shares the same length as an existing base vector symbol. */
export function xalVtMarkVlenAlias(vt: unknown, asym: unknown, tsym: unknown): unknown {
  const xs = xalVtGetListK(vt, 7n);
  return mapPut(vt, 7n, cons(cons(asym, tsym), xs));
}

/** Records that two vector symbols have equal length and propagates any known exact length between them. */
export function xalVtMarkEqVlen(vt: unknown, a: unknown, b: unknown): unknown {
  if (((!symbolp(a)) || (!symbolp(b)) || al_eq(a, b))) {
    return vt;
  } else {
    const xs = xalVtGetListK(vt, 12n);
    const vt1 = (
      (al_truthy(xalAlistHasPairP(xs, a, b)) || al_truthy(xalAlistHasPairP(xs, b, a)))
        ? vt
        : mapPut(vt, 12n, cons(cons(a, b), xs))
    );
    const ea = xalVtGetVlenExact(vt1, a);
    const eb = xalVtGetVlenExact(vt1, b);
    if ((!(ea === null))) {
      return xalVtMarkVlenExact(vt1, b, ea);
    } else if ((!(eb === null))) {
      return xalVtMarkVlenExact(vt1, a, eb);
    } else {
      return vt1;
    }
  }
}

/** Returns the integer variable symbol known to equal a vector's length, if any. */
export function xalVtGetVlenSym(vt: unknown, vsym: unknown): unknown {
  if ((!symbolp(vsym))) {
    return null;
  } else {
    return ((xalVtGetMapK(vt, 13n)).get(vsym) ?? null);
  }
}

/** Links a vector with every other vector bound to the same symbolic length variable via `eq-vlen`. */
export function xalVtLinkVlenSymLoop(keys: unknown, m: unknown, vsym: unknown, lsym: unknown, vt: unknown): unknown {
  if ((keys === null)) {
    return vt;
  } else {
    const k = head(keys);
    const vt1 = (((!(al_eq(k, vsym))) && al_eq((m.get(k) ?? null), lsym)) ? xalVtMarkEqVlen(vt, vsym, k) : vt);
    return xalVtLinkVlenSymLoop(tail(keys), m, vsym, lsym, vt1);
  }
}

/** Associates a vector with its symbolic length variable and equates it with peer vectors sharing that variable. */
export function xalVtMarkVlenSym(vt: unknown, vsym: unknown, lsym: unknown): unknown {
  if (((!symbolp(vsym)) || (!symbolp(lsym)))) {
    return vt;
  } else {
    const m = xalVtGetMapK(vt, 13n);
    const m1 = mapPut(m, vsym, lsym);
    const vt1 = mapPut(vt, 13n, m1);
    return xalVtLinkVlenSymLoop(mapKeys(m1), m1, vsym, lsym, vt1);
  }
}

/** Returns the `(lo . hi)` integer interval for a symbol, incorporating nonneg and capacity flags. */
export function xalVtGetIbound(vt: unknown, sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return cons(null, null);
  } else {
    const b = ((xalVtGetMapK(vt, 9n)).get(sym_2) ?? null);
    const lo0 = ((b === null) ? null : head(b));
    const hi0 = ((b === null) ? null : tail(b));
    const lo1 = (((lo0 === null) && al_truthy(xalVtIsNonnegP(vt, sym_2))) ? 0n : lo0);
    const hi1 = (((hi0 === null) && al_truthy(xalVtIsCapOkP(vt, sym_2))) ? xalI64vecMaxLen() : hi0);
    return cons(lo1, hi1);
  }
}

/** Intersects a symbol's integer interval with `[nlo, nhi]` and updates derived nonneg and capacity flags. */
export function xalVtRefineIbound(vt: unknown, sym_2: unknown, nlo: unknown, nhi: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return vt;
  } else {
    const cur = xalVtGetIbound(vt, sym_2);
    const clo = head(cur);
    const chi = tail(cur);
    const lo = ((nlo === null) ? clo : ((clo === null) ? nlo : ((clo >= nlo) ? clo : nlo)));
    const hi = ((nhi === null) ? chi : ((chi === null) ? nhi : ((chi <= nhi) ? chi : nhi)));
    const vt1 = mapPut(vt, 9n, mapPut(xalVtGetMapK(vt, 9n), sym_2, cons(lo, hi)));
    const vt2 = (((!(lo === null)) && (lo >= 0n)) ? xalVtMarkNonneg(vt1, sym_2) : vt1);
    if (((!(hi === null)) && (hi <= xalI64vecMaxLen()))) {
      return xalVtMarkCapOk(vt2, sym_2);
    } else {
      return vt2;
    }
  }
}

/** Removes any `vlen-sym` entry whose vector key or length-variable value is shadowed by a new binding. */
export function xalMapDropVlenSymVal(keys: unknown, m: unknown, sym_2: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const v = (m.get(k) ?? null);
    if ((al_eq(k, sym_2) || al_eq(v, sym_2))) {
      return xalMapDropVlenSymVal(tail(keys), m, sym_2, acc);
    } else {
      return xalMapDropVlenSymVal(tail(keys), m, sym_2, mapPut(acc, k, v));
    }
  }
}

/** Invalidates all refinement facts (nonzero, fixnum, bounds, length aliases) mentioning a newly shadowed variable. */
export function xalVtClearNz(vt: unknown, sym_2: unknown): unknown {
  const m0 = xalVtGetNzMap(vt, null);
  const m1 = xalVtGetNzMap(vt, true);
  const m2 = xalVtGetFixMap(vt);
  const m3 = xalVtGetMapK(vt, 3n);
  const m4 = xalVtGetMapK(vt, 4n);
  const l5 = xalVtGetListK(vt, 5n);
  const m6 = xalVtGetMapK(vt, 6n);
  const l7 = xalVtGetListK(vt, 7n);
  const m9 = xalVtGetMapK(vt, 9n);
  const l10 = xalVtGetListK(vt, 10n);
  const m11 = xalVtGetMapK(vt, 11n);
  const l12 = xalVtGetListK(vt, 12n);
  const m13 = xalVtGetMapK(vt, 13n);
  const vt1 = (m0.has(sym_2) ? mapPut(vt, 0n, mapDel(m0, sym_2)) : vt);
  const vt2 = (m1.has(sym_2) ? mapPut(vt1, 1n, mapDel(m1, sym_2)) : vt1);
  const vt3 = (m2.has(sym_2) ? mapPut(vt2, 2n, mapDel(m2, sym_2)) : vt2);
  const vt4 = (m3.has(sym_2) ? mapPut(vt3, 3n, mapDel(m3, sym_2)) : vt3);
  const vt5 = (m4.has(sym_2) ? mapPut(vt4, 4n, mapDel(m4, sym_2)) : vt4);
  const vt6 = ((l5 === null) ? vt5 : mapPut(vt5, 5n, xalAlistDropSym(l5, sym_2, null)));
  const vt7 = (m6.has(sym_2) ? mapPut(vt6, 6n, mapDel(m6, sym_2)) : vt6);
  const vt8 = ((l7 === null) ? vt7 : mapPut(vt7, 7n, xalAlistDropSym(l7, sym_2, null)));
  const vt9 = (m9.has(sym_2) ? mapPut(vt8, 9n, mapDel(m9, sym_2)) : vt8);
  const vt10 = ((l10 === null) ? vt9 : mapPut(vt9, 10n, xalAlistDropSym(l10, sym_2, null)));
  const vt11 = (m11.has(sym_2) ? mapPut(vt10, 11n, mapDel(m11, sym_2)) : vt10);
  const vt12 = ((l12 === null) ? vt11 : mapPut(vt11, 12n, xalAlistDropSym(l12, sym_2, null)));
  const vt13 = (
    (mapKeys(m13) === null)
      ? vt12
      : mapPut(vt12, 13n, xalMapDropVlenSymVal(mapKeys(m13), m13, sym_2, new Map()))
  );
  const vt14 = xalT18VtClear(vt13, sym_2);
  if (vt14.has(sym_2)) {
    return mapDel(vt14, sym_2);
  } else {
    return vt14;
  }
}

/** Clears refinement facts for a list of newly bound symbols to keep lexical shadowing sound. */
export function xalVtClearSyms(vt: unknown, syms: unknown): unknown {
  if ((syms === null)) {
    return vt;
  } else {
    return xalVtClearSyms(xalVtClearNz(vt, head(syms)), tail(syms));
  }
}

/** Binds a variable to a type kind in `vt` after clearing stale refinement facts for that symbol. */
export function xalVtPutVar(vt: unknown, sym_2: unknown, kind: unknown): unknown {
  return mapPut(xalVtClearNz(vt, sym_2), sym_2, kind);
}

/** Returns the maximum runtime element capacity associated with a typed vector length primitive. */
export function xalVecLenOpMax(hd: unknown): unknown {
  if (al_eq(hd, sym("i64-vec-len"))) {
    return xalI64vecMaxLen();
  } else if ((al_eq(hd, sym("i32-vec-len")) || al_eq(hd, sym("f32-vec-len")))) {
    return xalI32vecMaxLen();
  } else if (al_eq(hd, sym("u8-vec-len"))) {
    return xalU8vecMaxLen();
  } else {
    return null;
  }
}

/** Traces length-preserving vector updates (`*-vec-set`, `*-vec-add`, `f32-vec-scale`) back to their base vector symbol. */
export function xalVecBaseSym(vexpr: unknown, vt: unknown): unknown {
  if (symbolp(vexpr)) {
    const al = xalAlistGetSym(xalVtGetListK(vt, 7n), vexpr);
    if ((al === null)) {
      return vexpr;
    } else {
      return al;
    }
  } else if ((pairp(vexpr) && al_truthy(xalProperListP(vexpr)))) {
    const hd = head(vexpr);
    const alen = xalProperListLen(vexpr);
    if ((((al_eq(hd, sym("i64-vec-set")) ||
          al_eq(hd, sym("i32-vec-set")) ||
          al_eq(hd, sym("u8-vec-set")) ||
          al_eq(hd, sym("f32-vec-set"))) &&
        (alen === 4n)) ||
      (al_eq(hd, sym("vec-set")) &&
        (alen === 4n) &&
        al_truthy((() => {
          const b = xalVecBaseSym(nth(1n, vexpr), vt);
          return (
            al_bool((!(b === null))) &&
            (pairp(al_map_get_or(vt, b, null)) && al_eq(head(al_map_get_or(vt, b, null)), sym("rvec")))
          );
        })())) ||
      ((al_eq(hd, sym("i32-vec-add")) ||
          al_eq(hd, sym("f32-vec-add")) ||
          al_eq(hd, sym("f32-vec-scale"))) &&
        (alen === 3n)))) {
      return xalVecBaseSym(nth(1n, vexpr), vt);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Alias delegating base-vector symbol resolution to `xal-vec-base-sym`. */
export function xalI64vecBaseSym(vexpr: unknown, vt: unknown): unknown {
  return xalVecBaseSym(vexpr, vt);
}

/** Extracts the underlying vector symbol from a `(len v)` or `(*-vec-len v)` expression. */
export function xalVecLenExprSym(expr: unknown, vt: unknown): unknown {
  if ((pairp(expr) &&
    al_truthy(xalProperListP(expr)) &&
    (xalProperListLen(expr) === 2n) &&
    (al_truthy(xalnTagP(expr, sym("i64-vec-len"))) ||
      al_truthy(xalnTagP(expr, sym("i32-vec-len"))) ||
      al_truthy(xalnTagP(expr, sym("u8-vec-len"))) ||
      al_truthy(xalnTagP(expr, sym("f32-vec-len"))) ||
      al_truthy(xalnTagP(expr, sym("vec-len"))) ||
      al_truthy(xalnTagP(expr, sym("len")))))) {
    return xalVecBaseSym(nth(1n, expr), vt);
  } else {
    return null;
  }
}

/** Alias delegating length-expression vector symbol extraction to `xal-vec-len-expr-sym`. */
export function xalI64vecLenExprSym(expr: unknown, vt: unknown): unknown {
  return xalVecLenExprSym(expr, vt);
}

/** Extracts an integer constant value from a numeric literal or unary `(- n)` literal. */
export function xalConstIntVal(e: unknown): unknown {
  if (numberp(e)) {
    return e;
  } else if ((pairp(e) &&
    al_truthy(xalnTagP(e, sym("-"))) &&
    pairp(tail(e)) &&
    (tail(tail(e)) === null) &&
    numberp(head(tail(e))))) {
    return (0n - head(tail(e)));
  } else {
    return null;
  }
}

/** Ensures a constant used in fixnum comparison refinement lies within the 61-bit signed fixnum range. */
export function xalSafeConstForCmp(c: unknown, isFx: unknown): unknown {
  return (
    numberp(c)
      ? (
        al_truthy(isFx)
          ? (() => {
            const half = xalFxHalfConst();
            return (al_bool((c >= (0n - half))) && al_bool((c < half)));
          })()
          : true
      )
      : null
  );
}

/** Checks whether a non-nil interval endpoint can soundly refine a fixnum or unbounded integer comparison. */
export function xalSafeBoundForCmp(c: unknown, isFx: unknown): unknown {
  if ((c === null)) {
    return null;
  } else if (al_truthy(isFx)) {
    return xalSafeConstForCmp(c, true);
  } else {
    return true;
  }
}

/** Performs lightweight interval analysis over integer arithmetic, typed vector reads, lengths, and `if` branches. */
export function xalExprIbound(expr: unknown, vt: unknown): unknown {
  if (numberp(expr)) {
    return cons(expr, expr);
  } else if (symbolp(expr)) {
    return xalVtGetIbound(vt, expr);
  } else if ((pairp(expr) && al_truthy(xalProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const alen = xalProperListLen(expr);
    if ((al_eq(hd, sym("-")) && (alen === 2n))) {
      const b = xalExprIbound(nth(1n, expr), vt);
      return cons(((tail(b) === null) ? null : (0n - tail(b))), ((head(b) === null) ? null : (0n - head(b))));
    } else if ((al_eq(hd, sym("+")) && (alen === 3n))) {
      const ba = xalExprIbound(nth(1n, expr), vt);
      const bb = xalExprIbound(nth(2n, expr), vt);
      return cons(
        (((head(ba) === null) || (head(bb) === null)) ? null : (head(ba) + head(bb))),
        (((tail(ba) === null) || (tail(bb) === null)) ? null : (tail(ba) + tail(bb)))
      );
    } else if ((al_eq(hd, sym("-")) && (alen === 3n))) {
      const ba = xalExprIbound(nth(1n, expr), vt);
      const bb = xalExprIbound(nth(2n, expr), vt);
      return cons(
        (((head(ba) === null) || (tail(bb) === null)) ? null : (head(ba) - tail(bb))),
        (((tail(ba) === null) || (head(bb) === null)) ? null : (tail(ba) - head(bb)))
      );
    } else if ((al_eq(hd, sym("u8-vec-ref")) && (alen === 3n))) {
      return cons(0n, 255n);
    } else if ((al_eq(hd, sym("i64-vec-ref")) && (alen === 3n))) {
      return cons(xalI64MinVal(), xalI64MaxVal());
    } else if ((al_eq(hd, sym("i32-vec-ref")) && (alen === 3n))) {
      return cons(xalI32MinVal(), xalI32MaxVal());
    } else {
      const lmax = ((alen === 2n) ? xalVecLenOpMax(hd) : null);
      if ((!(lmax === null))) {
        const r = xalVecKnownLenRange(nth(1n, expr), vt);
        if ((!(tail(r) === null))) {
          return cons(tail(r), tail(r));
        } else {
          return cons(head(r), lmax);
        }
      } else if (((al_eq(hd, sym("len")) || al_eq(hd, sym("length")) || al_eq(hd, sym("string-length"))) &&
        (alen === 2n))) {
        return cons(0n, null);
      } else if ((al_eq(hd, sym("if")) && (alen === 4n))) {
        const bt = xalExprIbound(nth(2n, expr), xalVtAddNzFromPred(nth(1n, expr), vt));
        const bf = xalExprIbound(nth(3n, expr), xalVtAddNzFromPred([sym("not"), nth(1n, expr)], vt));
        const lo = (((head(bt) === null) || (head(bf) === null)) ? null : ((head(bt) <= head(bf)) ? head(bt) : head(bf)));
        const hi = (((tail(bt) === null) || (tail(bf) === null)) ? null : ((tail(bt) >= tail(bf)) ? tail(bt) : tail(bf)));
        return cons(lo, hi);
      } else {
        return cons(null, null);
      }
    }
  } else {
    return cons(null, null);
  }
}

/** Returns the maximum safe allocation length for a typed `*-vec-make` constructor. */
export function xalVecMakeMax(hd: unknown): unknown {
  if (al_eq(hd, sym("i64-vec-make"))) {
    return xalI64vecMaxLen();
  } else if ((al_eq(hd, sym("i32-vec-make")) || al_eq(hd, sym("f32-vec-make")))) {
    return xalI32vecMaxLen();
  } else if (al_eq(hd, sym("u8-vec-make"))) {
    return xalU8vecMaxLen();
  } else {
    return null;
  }
}

/** Extracts compile-time element expressions from a quoted list or `(list ...)` literal for `*-vec-from-list` checks. */
export function xalLiteralListElems(expr: unknown): unknown {
  if ((expr === null)) {
    return cons(true, null);
  } else if ((pairp(expr) && al_truthy(xalProperListP(expr)))) {
    const hd = head(expr);
    if ((al_eq(hd, sym("quote")) && pairp(tail(expr)) && (tail(tail(expr)) === null))) {
      const q = head(tail(expr));
      if (((q === null) || (pairp(q) && al_truthy(xalProperListP(q))))) {
        return cons(true, q);
      } else {
        return cons(null, null);
      }
    } else if (al_eq(hd, sym("list"))) {
      return cons(true, tail(expr));
    } else {
      return cons(null, null);
    }
  } else {
    return cons(null, null);
  }
}

/** Returns the maximum safe length accepted for a typed `*-vec-from-list` constructor. */
export function xalVecFromListMax(hd: unknown): unknown {
  if (al_eq(hd, sym("i64-vec-from-list"))) {
    return xalI64vecMaxLen();
  } else if ((al_eq(hd, sym("i32-vec-from-list")) || al_eq(hd, sym("f32-vec-from-list")))) {
    return xalI32vecMaxLen();
  } else if (al_eq(hd, sym("u8-vec-from-list"))) {
    return xalU8vecMaxLen();
  } else {
    return null;
  }
}

/** Computes `(min-len . exact-len)` for a typed vector expression across constructors, aliases, and length-preserving ops. */
export function xalVecKnownLenRange(vexpr: unknown, vt: unknown): unknown {
  if (symbolp(vexpr)) {
    const al0 = xalAlistGetSym(xalVtGetListK(vt, 7n), vexpr);
    const al = ((al0 === null) ? vexpr : al0);
    const d = xalVtGetVlenMin(vt, vexpr);
    const a = xalVtGetVlenMin(vt, al);
    const ml = ((d >= a) ? d : a);
    const ed = xalVtGetVlenExact(vt, vexpr);
    const ea = xalVtGetVlenExact(vt, al);
    const ex = ((!(ed === null)) ? ed : ea);
    const ml2 = (((!(ex === null)) && (ex > ml)) ? ex : ml);
    return cons(ml2, ex);
  } else if ((pairp(vexpr) && al_truthy(xalProperListP(vexpr)))) {
    const hd = head(vexpr);
    const alen = xalProperListLen(vexpr);
    const mmax = ((alen === 3n) ? xalVecMakeMax(hd) : null);
    if ((!(mmax === null))) {
      const nb = xalExprIbound(nth(1n, vexpr), vt);
      const lo = head(nb);
      const hi = tail(nb);
      if (((!(lo === null)) && (lo >= 0n) && (!(hi === null)) && (hi <= mmax))) {
        return cons(lo, ((lo === hi) ? lo : null));
      } else {
        return cons(0n, null);
      }
    } else {
      const flmax = ((alen === 2n) ? xalVecFromListMax(hd) : null);
      if ((!(flmax === null))) {
        const lr = xalLiteralListElems(nth(1n, vexpr));
        if (al_truthy(head(lr))) {
          const k = xalProperListLen(tail(lr));
          if (((k >= 0n) && (k <= flmax))) {
            return cons(k, k);
          } else {
            return cons(0n, null);
          }
        } else {
          return cons(0n, null);
        }
      } else if ((((al_eq(hd, sym("i64-vec-set")) ||
            al_eq(hd, sym("i32-vec-set")) ||
            al_eq(hd, sym("u8-vec-set")) ||
            al_eq(hd, sym("f32-vec-set"))) &&
          (alen === 4n)) ||
        (al_eq(hd, sym("f32-vec-scale")) && (alen === 3n)))) {
        return xalVecKnownLenRange(nth(1n, vexpr), vt);
      } else if (((al_eq(hd, sym("i32-vec-add")) || al_eq(hd, sym("f32-vec-add"))) && (alen === 3n))) {
        const ra = xalVecKnownLenRange(nth(1n, vexpr), vt);
        const rb = xalVecKnownLenRange(nth(2n, vexpr), vt);
        const ml = ((head(ra) >= head(rb)) ? head(ra) : head(rb));
        const ex = ((!(tail(ra) === null)) ? tail(ra) : tail(rb));
        return cons(ml, ex);
      } else if (al_truthy(xalT21cVecxOpP(hd))) {
        return xalT21cVecKnownLenRange(hd, tail(vexpr), vt);
      } else if ((symbolp(hd) && (xalVtGetMapK(vt, 14n)).has(hd))) {
        const ent = ((xalVtGetMapK(vt, 14n)).get(hd) ?? null);
        const fnLen = head(ent);
        const pvlens = tail(ent);
        if (((!(fnLen === null)) && al_truthy(xalCallVlensOkP(tail(vexpr), pvlens, vt, null)))) {
          return cons(fnLen, fnLen);
        } else {
          return cons(0n, null);
        }
      } else {
        return cons(0n, null);
      }
    }
  } else {
    return cons(0n, null);
  }
}

/** Returns the statically guaranteed minimum length of a vector expression. */
export function xalI64vecKnownMinLen(vexpr: unknown, vt: unknown): unknown {
  return head(xalVecKnownLenRange(vexpr, vt));
}

/** Recovers a symbolic integer variable known to equal a vector expression's length. */
export function xalVecExprLenSym(vexpr: unknown, vt: unknown): unknown {
  const bs = xalVecBaseSym(vexpr, vt);
  const s1 = (symbolp(vexpr) ? xalVtGetVlenSym(vt, vexpr) : null);
  if ((!(s1 === null))) {
    return s1;
  } else {
    const s2 = ((!(bs === null)) ? xalVtGetVlenSym(vt, bs) : null);
    if ((!(s2 === null))) {
      return s2;
    } else if ((pairp(vexpr) && al_truthy(xalProperListP(vexpr)))) {
      const hd = head(vexpr);
      const alen = xalProperListLen(vexpr);
      if (((alen === 3n) && (!(xalVecMakeMax(hd) === null)) && symbolp(nth(1n, vexpr)))) {
        return nth(1n, vexpr);
      } else if ((((al_eq(hd, sym("i64-vec-set")) ||
            al_eq(hd, sym("i32-vec-set")) ||
            al_eq(hd, sym("u8-vec-set")) ||
            al_eq(hd, sym("f32-vec-set"))) &&
          (alen === 4n)) ||
        ((al_eq(hd, sym("i32-vec-add")) ||
            al_eq(hd, sym("f32-vec-add")) ||
            al_eq(hd, sym("f32-vec-scale"))) &&
          (alen === 3n)))) {
        return xalVecExprLenSym(nth(1n, vexpr), vt);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Runs BFS over equal-length vector pairs in `vt` to decide whether two vectors share equal length transitively. */
export function xalEqVlenReachLoop(work: unknown, visited: unknown, target: unknown, pairs: unknown): unknown {
  if ((work === null)) {
    return null;
  } else {
    const cur = head(work);
    const rem = tail(work);
    if (al_eq(cur, target)) {
      return true;
    } else if (visited.has(cur)) {
      return xalEqVlenReachLoop(rem, visited, target, pairs);
    } else {
      const next = xalEqVlenNeighbors(pairs, cur, rem);
      return xalEqVlenReachLoop(next, mapPut(visited, cur, true), target, pairs);
    }
  }
}

/** Collects direct undirected neighbors of a vector symbol in the `eq-vlen` pair graph. */
export function xalEqVlenNeighbors(pairs: unknown, cur: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    const a = head(p);
    const b = tail(p);
    const acc1 = (al_eq(a, cur) ? cons(b, acc) : (al_eq(b, cur) ? cons(a, acc) : acc));
    return xalEqVlenNeighbors(tail(pairs), cur, acc1);
  }
}

/** Proves that two typed vectors have identical length (by exact size, base alias, `eq-vlen` graph, or shared len var). */
export function xalVecSameLenP(va: unknown, vb: unknown, vt: unknown): unknown {
  const ra = xalVecKnownLenRange(va, vt);
  const rb = xalVecKnownLenRange(vb, vt);
  if (((!(tail(ra) === null)) && (!(tail(rb) === null)) && (tail(ra) === tail(rb)))) {
    return true;
  } else {
    const ba = xalVecBaseSym(va, vt);
    const bb = xalVecBaseSym(vb, vt);
    if (((!(ba === null)) &&
      (!(bb === null)) &&
      (al_eq(ba, bb) || al_truthy(xalEqVlenReachLoop([ba], new Map(), bb, xalVtGetListK(vt, 12n)))))) {
      return true;
    } else {
      const sa = xalVecExprLenSym(va, vt);
      const sb = xalVecExprLenSym(vb, vt);
      return (al_bool((!(sa === null))) && (al_bool((!(sb === null))) && al_eq(sa, sb)));
    }
  }
}

/** Transfers vector length ranges, aliases, length symbols, and integer intervals onto a newly bound `let`/`let*` variable. */
export function xalVtBindI64vecInfoIn(vt: unknown, sym_2: unknown, valExpr: unknown, evVt: unknown, boundSet: unknown): unknown {
  const rg = xalVecKnownLenRange(valExpr, evVt);
  const ml = head(rg);
  const ex = tail(rg);
  const bs = xalVecBaseSym(valExpr, evVt);
  const lsym = xalVecExprLenSym(valExpr, evVt);
  const vt1 = ((ml > 0n) ? xalVtMarkVlenMin(vt, sym_2, ml) : vt);
  const vt2 = ((!(ex === null)) ? xalVtMarkVlenExact(vt1, sym_2, ex) : vt1);
  const vt3 = (
    ((!(bs === null)) && (!(al_eq(bs, sym_2))) && ((boundSet === null) || (!boundSet.has(bs))))
      ? xalVtMarkVlenAlias(vt2, sym_2, bs)
      : vt2
  );
  const vt4 = (
    ((!(lsym === null)) &&
      (!(al_eq(lsym, sym_2))) &&
      ((boundSet === null) || (!boundSet.has(lsym))))
      ? xalVtMarkVlenSym(vt3, sym_2, lsym)
      : vt3
  );
  const vt5 = (
    (pairp(valExpr) &&
      al_truthy(xalProperListP(valExpr)) &&
      (xalProperListLen(valExpr) === 2n) &&
      (!(xalVecLenOpMax(head(valExpr)) === null)))
      ? (() => {
        const arg1 = nth(1n, valExpr);
        const varg = xalVecBaseSym(arg1, evVt);
        if (((!(varg === null)) &&
          (!(al_eq(varg, sym_2))) &&
          ((boundSet === null) || ((!boundSet.has(varg)) && (!(symbolp(arg1) && boundSet.has(arg1))))))) {
          return xalVtMarkVlenSym(vt4, varg, sym_2);
        } else {
          return vt4;
        }
      })()
      : vt4
  );
  const ib = xalExprIbound(valExpr, evVt);
  if (((bs === null) && ((!(head(ib) === null)) || (!(tail(ib) === null))))) {
    return xalVtRefineIbound(vt5, sym_2, head(ib), tail(ib));
  } else {
    return vt5;
  }
}

/** Convenience wrapper propagating vector/interval facts for a single sequential binding. */
export function xalVtBindI64vecInfo(vt: unknown, sym_2: unknown, valExpr: unknown, evVt: unknown): unknown {
  return xalVtBindI64vecInfoIn(vt, sym_2, valExpr, evVt, null);
}

