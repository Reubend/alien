// [Alien pure view (js) | 38 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Exact head symbol of one metadata text `(<head> ...)`, lowercased, so `__xa_impl_meta` and `__xa_impl_meta2`
 * are never confused by a prefix test.
 */
/** @param {string} m @returns {string} */
function xalT15MetaHead(m) {
  if (((al_len(m) < 2n) || (!(al_at(m, 0n) === 40n)))) {
    return "";
  } else {
    return stringDowncase(al_sub(m, 1n, xalT15HeadEnd(m, 1n, al_len(m))));
  }
}

/** Index of the first space, newline or closing parenthesis at or after `i`. */
/** @param {string} m @param {bigint} i @param {bigint} n @returns {bigint} */
function xalT15HeadEnd(m, i, n) {
  if ((i >= n)) {
    return n;
  } else if (al_truthy((() => {
    const c = al_at(m, i);
    return (
      al_bool((c === 32n)) ||
      (al_bool((c === 10n)) || (al_bool((c === 9n)) || al_bool((c === 41n))))
    );
  })())) {
    return i;
  } else {
    return xalT15HeadEnd(m, al_wrap((i + 1n)), n);
  }
}

/** Tests whether a datum is a non-empty string. */
/** @returns {boolean} */
function xalT15StrP(x) {
  return (stringp(x) && al_bool((al_len(x) > 0n)));
}

/** Tests whether a datum is a proper list of non-empty strings. */
/** @returns {boolean} */
function xalT15StrsP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT15StrP(head(xs)))) {
    return xalT15StrsP(tail(xs));
  } else {
    return null;
  }
}

/** Tests whether every element of a list is a fixnum index below `n`. */
/** @param {bigint} n @returns {boolean} */
function xalT15IdxsP(xs, n) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((numberp(head(xs)) && (!f64p(head(xs))) && (head(xs) >= 0n) && (head(xs) < n))) {
    return xalT15IdxsP(tail(xs), n);
  } else {
    return null;
  }
}

/** Validates the method tuples of a meta2 trait record: name, parameter pairs, return type, effects, contracts. */
/** @param {XalStrlist} eparams @returns {boolean} */
function xalT15MethodsP(ms, eparams) {
  if ((ms === null)) {
    return true;
  } else if ((!pairp(ms))) {
    return null;
  } else {
    const m = head(ms);
    return (
      pairp(m)
        ? (
          al_truthy(xalXifProperListP(m))
            ? (
              (xalListLen(m) === 5n)
                ? (
                  al_truthy(xalT15StrP(nth(0n, m)))
                    ? (
                      al_truthy(xalXifTraitParamsP(nth(1n, m)))
                        ? (
                          (!(nth(2n, m) === null))
                            ? (
                              al_truthy(xalT18MethodEffsP(nth(3n, m), eparams))
                                ? (
                                  al_truthy(((nth(4n, m) === null) ? true : xalXifTraitCtrsP(nth(4n, m))))
                                    ? xalT15MethodsP(tail(ms), eparams)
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
            )
            : null
        )
        : null
    );
  }
}

/** Validates the supertrait slot: `("<super>" idx ...)` entries indexing the trait's own parameters. */
/** @param {bigint} n @returns {boolean} */
function xalT15SupersP(ss, n) {
  if ((ss === null)) {
    return true;
  } else if ((!pairp(ss))) {
    return null;
  } else {
    const e = head(ss);
    return (
      pairp(e)
        ? (
          al_truthy(xalXifProperListP(e))
            ? (
              al_truthy(xalT15StrP(head(e)))
                ? (
                  pairp(tail(e))
                    ? (al_truthy(xalT15IdxsP(tail(e), n)) ? xalT15SupersP(tail(ss), n) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`. */
/** @returns {boolean} */
function xalT15AssocsP(as) {
  if ((as === null)) {
    return true;
  } else if ((!pairp(as))) {
    return null;
  } else {
    const a = head(as);
    return (
      pairp(a)
        ? (
          al_truthy(xalXifProperListP(a))
            ? (
              (xalListLen(a) === 2n)
                ? (
                  al_truthy(xalT15StrP(head(a)))
                    ? (al_truthy(xalT15StrsP(nth(1n, a))) ? xalT15AssocsP(tail(as)) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Validates a parsed `__xa_trait_meta2` record (mirrors `xa-trmp-valid-trait2-p` in the compiler; length 8 or 9). */
/** @returns {boolean} */
function xalT15Trait2P(f) {
  const n = xalListLen(f);
  return (
    ((n === 8n) || (n === 9n))
      ? (
        al_truthy(((n === 8n) ? true : xalT18TraitEffP(nth(8n, f))))
          ? (() => {
            const eps = ((n === 9n) ? nth(1n, nth(8n, f)) : null);
            return (
              al_truthy(xalT15NameP(nth(1n, f)))
                ? (
                  al_truthy(xalT15StrP(nth(2n, f)))
                    ? (
                      pairp(nth(3n, f))
                        ? (
                          al_truthy(xalT15StrsP(nth(3n, f)))
                            ? (
                              al_truthy(xalT15DistinctP(nth(3n, f), new Map()))
                                ? (
                                  pairp(nth(4n, f))
                                    ? (
                                      al_truthy(xalT15MethodsP(nth(4n, f), eps))
                                        ? (
                                          al_truthy(xalT15SupersP(nth(5n, f), al_wrap((xalListLen(nth(3n, f)) + xalListLen(eps)))))
                                            ? (
                                              (!(al_truthy(xalT15SelfSuperP(nth(5n, f), nth(1n, f)))))
                                                ? (al_truthy(xalT15AssocsP(nth(6n, f))) ? xalT15StrsP(nth(7n, f)) : null)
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
}

/** A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword. */
/** @returns {boolean} */
function xalT15NameP(s) {
  return (
    al_truthy(xalT15StrP(s))
      ? (al_bool((!(al_at(s, 0n) === 32n))) && al_bool((!(al_at(s, 0n) === 58n))))
      : null
  );
}

/** Tests that no string of a list repeats (case-insensitively). */
/** @param {XalStrset} seen @returns {boolean} */
function xalT15DistinctP(xs, seen) {
  if ((xs === null)) {
    return true;
  } else if (seen.has(stringDowncase(head(xs)))) {
    return null;
  } else {
    return xalT15DistinctP(tail(xs), mapPut(seen, stringDowncase(head(xs)), true));
  }
}

/** Tests whether a supertrait slot names the trait itself. */
/** @param {string} tlow @returns {boolean} */
function xalT15SelfSuperP(sm, tlow) {
  if ((sm === null)) {
    return null;
  } else if (al_equal(stringDowncase(head(head(sm))), stringDowncase(tlow))) {
    return true;
  } else {
    return xalT15SelfSuperP(tail(sm), tlow);
  }
}

/** Tests whether every declared impl variable occurs in the published patterns. */
/** @param {XalStrlist} ivs @returns {boolean} */
function xalT15IvarsUsedP(ivs, pats) {
  if ((ivs === null)) {
    return true;
  } else if (al_truthy(xalT15MentionsP([pats], head(ivs)))) {
    return xalT15IvarsUsedP(tail(ivs), pats);
  } else {
    return null;
  }
}

/** Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of patterns. */
/** @param {string} nm @returns {boolean} */
function xalT15MentionsP(stk, nm) {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    if (al_equal(stringDowncase(al_str(head(stk))), nm)) {
      return true;
    } else {
      return xalT15MentionsP(tail(stk), nm);
    }
  } else if (pairp(head(stk))) {
    return xalT15MentionsP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm);
  } else {
    return xalT15MentionsP(tail(stk), nm);
  }
}

/** Lowercase variable names of a validated `(("<var>" "<trait>" ...) ...)` slot. */
/** @param {XalStrlist} acc @returns {XalStrlist} */
function xalT15IvarNames(es, acc) {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xalT15IvarNames(tail(es), cons(stringDowncase(head(head(es))), acc));
  }
}

/** Validates the variable slot: each entry a non-empty proper list of non-effect, non-keyword strings. */
/** @returns {boolean} */
function xalT15IvarsP(es) {
  if ((es === null)) {
    return true;
  } else if ((!pairp(es))) {
    return null;
  } else if ((pairp(head(es)) && al_truthy(xalT18IvarEntryP(head(es))))) {
    return xalT15IvarsP(tail(es));
  } else {
    return null;
  }
}

/**
 * Validates the patterns of an impl record: linear (each variable once), every variable declared, anchored (some
 * concrete or constructor position whenever the impl declares variables).
 */
/** @param {XalStrlist} ivs @param {XalStrset} seen @returns {boolean} */
function xalT15PatsP(ps, ivs, seen, anchored) {
  if ((ps === null)) {
    return (al_truthy(anchored) ? anchored : al_bool((ivs === null)));
  } else if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xalT15StrP(head(ps)))) {
    return xalT15PatsP(tail(ps), ivs, seen, true);
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    const v = stringDowncase(al_str(head(ps)));
    return (
      al_truthy(xalT15MemberP(v, ivs))
        ? ((!seen.has(v)) ? xalT15PatsP(tail(ps), ivs, mapPut(seen, v, true), anchored) : null)
        : null
    );
  } else if ((pairp(head(ps)) &&
    al_truthy(xalXifProperListP(head(ps))) &&
    symbolp(head(head(ps))) &&
    pairp(tail(head(ps))))) {
    const r = xalT15CtorVars(tail(head(ps)), ivs, seen);
    return ((!(r === null)) ? xalT15PatsP(tail(ps), ivs, tail(r), true) : null);
  } else {
    return null;
  }
}

/**
 * Adds the distinct declared variables of one constructor pattern to `seen`, or nil when one is not a fresh
 * declared variable.
 */
/** @param {XalStrlist} ivs @param {XalStrset} seen */
function xalT15CtorVars(vs, ivs, seen) {
  if ((vs === null)) {
    return cons(true, seen);
  } else if ((!(symbolp(head(vs)) && (!(head(vs) === null))))) {
    return null;
  } else {
    const v = stringDowncase(al_str(head(vs)));
    if ((seen.has(v) || (!(al_truthy(xalT15MemberP(v, ivs)))))) {
      return null;
    } else {
      return xalT15CtorVars(tail(vs), ivs, mapPut(seen, v, true));
    }
  }
}

/** Tests whether a string is in a list. */
/** @param {string} s @param {XalStrlist} xs @returns {boolean} */
function xalT15MemberP(s, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xalT15MemberP(s, tail(xs));
  }
}

/** Validates the binding slot `(("<assoc>" <type>) ...)`. */
/** @returns {boolean} */
function xalT15BindsP(bs) {
  if ((bs === null)) {
    return true;
  } else if ((!pairp(bs))) {
    return null;
  } else {
    const b = head(bs);
    return (
      pairp(b)
        ? (
          al_truthy(xalXifProperListP(b))
            ? (
              (xalListLen(b) === 2n)
                ? (
                  al_truthy(xalT15StrP(head(b)))
                    ? ((!(nth(1n, b) === null)) ? xalT15BindsP(tail(bs)) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Validates a parsed `__xa_impl_meta2` record (mirrors `xa-trmp-valid-impl2-p` in the compiler; length 6 or 7). */
/** @returns {boolean} */
function xalT15Impl2P(f) {
  const n = xalListLen(f);
  return (
    ((n === 6n) || (n === 7n))
      ? (
        al_truthy(xalT15NameP(nth(1n, f)))
          ? (
            pairp(nth(2n, f))
              ? (
                al_truthy(xalXifProperListP(nth(2n, f)))
                  ? (
                    al_truthy(xalXifProperListP(nth(4n, f)))
                      ? (
                        al_truthy(xalT15IvarsP(nth(4n, f)))
                          ? (() => {
                            const ivs = xalT15IvarNames(nth(4n, f), null);
                            return (
                              al_truthy(xalT15PatsP(nth(2n, f), ivs, new Map(), null))
                                ? (
                                  al_truthy(xalT15IvarsUsedP(ivs, nth(2n, f)))
                                    ? (
                                      al_truthy(xalXifProperListP(nth(3n, f)))
                                        ? (
                                          al_truthy(xalXifImplMethodsP(nth(3n, f)))
                                            ? (
                                              al_truthy(xalXifProperListP(nth(5n, f)))
                                                ? (
                                                  al_truthy(xalT15BindsP(nth(5n, f)))
                                                    ? ((n === 6n) ? true : xalT18ImplEffP(nth(6n, f), ivs))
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
                          })()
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

/** `xal-xif-valid-meta-p` arm for Wave-T15/T18/T21 heads: meta2 records, newtype metadata, and the feature marker. */
/** @param {string} h @param {string} m @returns {boolean} */
function xalXifValidMeta2P(h, m, f) {
  if (al_equal(h, "__xa_trait_meta2")) {
    return (al_truthy(stringEqAt(m, 0n, "(__xa_trait_meta2 ")) ? xalT15Trait2P(f) : null);
  } else if (al_equal(h, "__xa_impl_meta2")) {
    return (al_truthy(stringEqAt(m, 0n, "(__xa_impl_meta2 ")) ? xalT15Impl2P(f) : null);
  } else if (al_equal(h, "__xa_newtype_meta")) {
    return xalT21aMetaP(m, f);
  } else if (al_equal(h, "__xa_xif_feat")) {
    return xalT18FeatMarkerP(m);
  } else {
    return null;
  }
}

/**
 * Member names (`(name . trait)`) one meta2 trait record declares: its methods and its associated types, which
 * share one program-wide namespace, so a collision across units is caught like a method collision.
 */
/** @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT15Trait2Members(f, acc) {
  const n = (pairp(f) ? xalListLen(f) : 0n);
  if ((((n === 8n) || (n === 9n)) && stringp(nth(1n, f)))) {
    return xalT15AssocNames(nth(6n, f), nth(1n, f), xalT15AssocNames(nth(4n, f), nth(1n, f), acc));
  } else {
    return acc;
  }
}

/** Pairs each associated type name of a record with its trait. */
/** @param {string} tname @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT15AssocNames(as, tname, acc) {
  if ((!pairp(as))) {
    return acc;
  } else {
    return xalT15AssocNames(tail(as), tname, ((pairp(head(as)) && stringp(head(head(as)))) ? cons(cons(head(head(as)), tname), acc) : acc));
  }
}

/**
 * One impl target of a unit: `(vec trait patterns display unit-index)`, or nil for a record that names none.
 * A Wave-T11 record contributes its single type (concrete) or constructor (a constructor pattern).
 */
/** @param {string} m @param {bigint} idx */
function xalT15ImplTarget(m, idx) {
  const h = xalT15MetaHead(m);
  const r = ((al_equal(h, "__xa_impl_meta") || al_equal(h, "__xa_impl_meta2")) ? tryParseLisp(m) : null);
  const f = (
    (al_truthy(r) && al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))
      ? head(al_at(r, 1n))
      : null
  );
  if ((!(pairp(f) && (xalListLen(f) >= 3n) && stringp(nth(1n, f))))) {
    return null;
  } else if (al_equal(h, "__xa_impl_meta2")) {
    return [nth(1n, f), nth(2n, f), xalT15PatsShow(nth(2n, f), null), idx];
  } else if ((!(stringp(nth(2n, f))))) {
    return null;
  } else if ((xalListLen(f) === 5n)) {
    return [nth(1n, f), [[stringToSymbol(nth(2n, f)), sym("__xal_any")]], ("(" + nth(2n, f) + " ...)"), idx];
  } else {
    return [nth(1n, f), [nth(2n, f)], nth(2n, f), idx];
  }
}

/** Display of a published pattern tuple in diagnostics, `(i64 str)` / `((pair a b) str)`. */
/** @param {XalStrlist} acc @returns {string} */
function xalT15PatsShow(ps, acc) {
  if ((!pairp(ps))) {
    return ("(" + stringJoin(reverse(acc), " ") + ")");
  } else {
    return xalT15PatsShow(tail(ps), cons((stringp(head(ps)) ? head(ps) : formatSexp(head(ps))), acc));
  }
}

/**
 * Tests whether two published patterns unify: a variable symbol with anything, two key strings iff equal, two
 * constructor patterns iff their heads (and, when known, arities) agree; a key string never unifies with a
 * constructor pattern (a concrete impl target is a named type).
 */
/** @returns {boolean} */
function xalT15PatUnifyP(p, q) {
  if ((symbolp(p) || symbolp(q))) {
    return true;
  } else if ((stringp(p) && stringp(q))) {
    return al_equal(p, q);
  } else if ((pairp(p) && pairp(q))) {
    return (
      al_equal(stringDowncase(al_str(head(p))), stringDowncase(al_str(head(q)))) &&
      (
        al_eq(xalT15Nth1(p), sym("__xal_any")) ||
        (al_eq(xalT15Nth1(q), sym("__xal_any")) || al_bool((xalListLen(p) === xalListLen(q))))
      )
    );
  } else {
    return null;
  }
}

/** Second element of a list, or nil. */
function xalT15Nth1(x) {
  if ((pairp(x) && pairp(tail(x)))) {
    return head(tail(x));
  } else {
    return null;
  }
}

/** Tests whether two pattern tuples overlap position-wise. */
/** @returns {boolean} */
function xalT15OverlapP(ps, qs) {
  if (((ps === null) && (qs === null))) {
    return true;
  } else if (((!pairp(ps)) || (!pairp(qs)))) {
    return null;
  } else if (al_truthy(xalT15PatUnifyP(head(ps), head(qs)))) {
    return xalT15OverlapP(tail(ps), tail(qs));
  } else {
    return null;
  }
}

/** Compares one target against every earlier target of the same trait from a different unit. */
/** @param {readonly unknown[]} prev @param {XalStrlist} paths */
function xalT15OverlapOne(tg, prev, paths) {
  if ((prev === null)) {
    return null;
  } else if ((al_equal(al_at(tg, 0n), al_at(head(prev), 0n)) &&
    (!(al_at(tg, 3n) === al_at(head(prev), 3n))) &&
    al_truthy(xalT15OverlapP(al_at(tg, 1n), al_at(head(prev), 1n))))) {
    return ("Link error: overlapping impls of trait " + al_at(tg, 0n) + ": " + al_at(head(prev), 2n) + " in " + nth(al_at(head(prev), 3n), paths) + " and " + al_at(tg, 2n) + " in " + nth(al_at(tg, 3n), paths));
  } else {
    return xalT15OverlapOne(tg, tail(prev), paths);
  }
}

/** Walks every impl record of one unit against the targets collected so far; returns `(error . targets)`. */
/** @param {XalStrlist} ms @param {bigint} idx @param {readonly unknown[]} prev @param {XalStrlist} paths */
function xalT15OverlapUnit(ms, idx, prev, paths) {
  if ((ms === null)) {
    return cons(null, prev);
  } else {
    const tg = xalT15ImplTarget(head(ms), idx);
    if ((tg === null)) {
      return xalT15OverlapUnit(tail(ms), idx, prev, paths);
    } else {
      const e = xalT15OverlapOne(tg, prev, paths);
      if (al_truthy(e)) {
        return cons(e, prev);
      } else {
        return xalT15OverlapUnit(tail(ms), idx, cons(tg, prev), paths);
      }
    }
  }
}

/**
 * Manifest-wide coherence: applies the overlap test to every pair of impl records of one trait published by
 * different units (concrete vs concrete, concrete vs pattern, pattern vs pattern). Returns an error string or nil.
 */
/** @param {bigint} i @param {bigint} n @param {XalIdxvecmap} imap @param {XalStrlist} paths @param {readonly unknown[]} prev */
function xalT15OverlapCheck(i, n, imap, paths, prev) {
  if ((i >= n)) {
    return null;
  } else {
    const r = xalT15OverlapUnit(al_at((imap.get(i) ?? null), 1n), i, prev, paths);
    if (al_truthy(head(r))) {
      return head(r);
    } else {
      return xalT15OverlapCheck(al_wrap((i + 1n)), n, imap, paths, tail(r));
    }
  }
}

/**
 * Wave-T15 linker checks: well-formed meta2 records and the feature marker accepted, malformed ones (wrong slot
 * counts, a non-linear or unanchored pattern, an out-of-range supertrait index, an undeclared variable, a bad
 * binding, a capitalized head) rejected; exact head matching; associated types counted as trait members; and the
 * manifest-wide overlap pass rejecting concrete vs pattern and pattern vs pattern overlaps across units only.
 */
/** @returns {(string | null)} */
function xalRunSelfTestT15() {
  const tr2 = "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) () () ())";
  const seq2 = "(__xa_trait_meta2 \"seq\" \"Seq\" (\"c\") ((\"seq-len\" ((\"xs\" c)) i64 nil nil)) () ((\"elem\" (\"show\"))) (\"seq-len\"))";
  const im2 = "(__xa_impl_meta2 \"convert\" (\"i64\" \"str\") ((\"convert\" \"__xat_impl_convert_i64__str_convert\")) () ())";
  const pm2 = "(__xa_impl_meta2 \"convert\" ((pair a b) \"str\") ((\"convert\" \"__xat_bimpl_convert_pair__str_convert\")) ((\"a\" \"show\") (\"b\")) ())";
  const bl2 = "(__xa_impl_meta2 \"convert\" (a \"str\") () ((\"a\")) ())";
  const sb2 = "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\" a)))";
  const bad = [
    "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) ((\"s\" 2)) () ())",
    "(__xa_trait_meta2 \"convert\" \"Convert\" () ((\"convert\" ((\"x\" a)) b nil nil)) () () ())",
    "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\") ((\"convert\" ((\"x\" a)) b nil)) () () ())",
    "(__xa_impl_meta2 \"convert\" ((pair a a) \"str\") () ((\"a\")) ())",
    "(__xa_impl_meta2 \"convert\" (a b) () ((\"a\") (\"b\")) ())",
    "(__xa_impl_meta2 \"convert\" (z \"str\") () ((\"a\")) ())",
    "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\")))",
    "(__XA_IMPL_META2 \"convert\" (\"i64\" \"str\") () () ())",
    "(__xa_xif_feat \"t16\")"
  ];
  const paths = ["a.xao", "b.xao", "c.xao"];
  const imap = mapPut(mapPut(mapPut(new Map(), 0n, [null, [tr2, pm2]]), 1n, [null, [im2]]), 2n, [null, [bl2]]);
  if ((!(al_truthy(xalXifValidMetaP(tr2)) &&
    al_truthy(xalXifValidMetaP(seq2)) &&
    al_truthy(xalXifValidMetaP(im2)) &&
    al_truthy(xalXifValidMetaP(pm2)) &&
    al_truthy(xalXifValidMetaP(bl2)) &&
    al_truthy(xalXifValidMetaP(sb2)) &&
    al_truthy(xalXifValidMetaP("(__xa_xif_feat \"t15\")"))))) {
    return "Self-test failed: XIF1 rejected a well-formed Wave-T15 meta2 record or the feature marker";
  } else if (al_truthy(xalStAnyValidMetaP(bad))) {
    return "Self-test failed: XIF1 accepted a malformed Wave-T15 meta2 record";
  } else if ((!(al_equal(xalT15MetaHead(im2), "__xa_impl_meta2") &&
    al_equal(xalT15MetaHead("(__xa_impl_meta \"ord\" \"i64\" ())"), "__xa_impl_meta") &&
    (xalXifMetaDupKey(im2) === null)))) {
    return "Self-test failed: Wave-T15 exact head matching";
  } else if ((!(al_equal(xalXifTraitMethodsOf([seq2], null), [cons("elem", "seq"), cons("seq-len", "seq")])))) {
    return "Self-test failed: associated types are not counted as trait members";
  } else if ((!(al_truthy(xalStHasP(
    xalT15OverlapCheck(0n, 3n, imap, paths, null),
    "overlapping impls of trait convert: (i64 str) in b.xao"
  ))))) {
    return "Self-test failed: a concrete impl overlapping a parameterized impl of another unit was accepted";
  } else if ((!(al_truthy(xalStHasP(xalT15OverlapCheck(0n, 3n, mapPut(imap, 1n, [null, null]), paths, null), "in c.xao"))))) {
    return "Self-test failed: two parameterized impls overlapping across units were accepted";
  } else if ((!(xalT15OverlapCheck(0n, 1n, imap, paths, null) === null))) {
    return "Self-test failed: impls of one unit were reported by the manifest-wide overlap pass";
  } else if ((!(al_truthy(xalT15WhereP([[sym("seq"), sym("c")], [sym("="), [sym("elem"), sym("c")], [sym("f64-vec"), 4n]]]))))) {
    return "Self-test failed: XIF1 rejected a length-indexed vector type in a :where constraint";
  } else if ((al_truthy(xalT15WhereP([[sym("="), [sym("elem"), sym("c")], [sym("f64-vec"), -1n]]])) ||
    al_truthy(xalT15WhereP([[sym("="), [sym("elem"), sym("c")], [sym("f64-vec"), 1.5]]])))) {
    return "Self-test failed: XIF1 accepted a negative or floating-point literal in a :where constraint";
  } else {
    return null;
  }
}

/**
 * A `:where` constraint tail of a published template header (Wave-T15): at least one constraint, each a proper
 * list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (mirrors `xa-trmp-tgx-where-p`).
 */
/** @returns {boolean} */
function xalT15WhereP(cs) {
  return (pairp(cs) ? xalT15ConsP(cs) : null);
}

/** Each constraint of a `:where` tail. */
/** @returns {boolean} */
function xalT15ConsP(cs) {
  if ((cs === null)) {
    return true;
  } else if ((pairp(cs) &&
    pairp(head(cs)) &&
    al_truthy(xalXifProperListP(head(cs))) &&
    symbolp(head(head(cs))) &&
    (!(head(head(cs)) === null)) &&
    pairp(tail(head(cs))) &&
    al_truthy(xalT15TyxP([tail(head(cs))])))) {
    return xalT15ConsP(tail(cs));
  } else {
    return null;
  }
}

/**
 * Explicit-stack test that a list of type expressions holds only symbols, non-negative integers and proper lists
 * (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
 */
/** @returns {boolean} */
function xalT15TyxP(stk) {
  if ((stk === null)) {
    return true;
  } else if ((head(stk) === null)) {
    return xalT15TyxP(tail(stk));
  } else if (symbolp(head(stk))) {
    return xalT15TyxP(tail(stk));
  } else if ((numberp(head(stk)) && (!f64p(head(stk))) && (head(stk) >= 0n))) {
    return xalT15TyxP(tail(stk));
  } else if ((pairp(head(stk)) && al_truthy(xalXifProperListP(head(stk))))) {
    return xalT15TyxP(xalT15App(head(stk), tail(stk)));
  } else {
    return null;
  }
}

/** `xs` followed by `ys`. */
function xalT15App(xs, ys) {
  if ((xs === null)) {
    return ys;
  } else {
    return xalT15AppRev(reverse(xs), ys);
  }
}

/** Prepends the reversed list `rx` onto `ys`. */
function xalT15AppRev(rx, ys) {
  if ((rx === null)) {
    return ys;
  } else {
    return xalT15AppRev(tail(rx), cons(head(rx), ys));
  }
}

