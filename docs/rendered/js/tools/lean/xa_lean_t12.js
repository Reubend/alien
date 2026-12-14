// [Alien pure view (js) | 102 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Byte-wise `<` on two strings, used to canonicalize symbol-union member lists so
 * two spellings of one closed union produce the identical internal kind.
 */
// local
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} na @param {bigint} nb @returns {boolean} */
function xalT12StrLtLoop(a, b, i, na, nb) {
  if ((i >= na)) {
    return al_bool((nb > na));
  } else if ((i >= nb)) {
    return null;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca < cb)) {
      return true;
    } else if ((ca > cb)) {
      return null;
    } else {
      return xalT12StrLtLoop(a, b, al_wrap((i + 1n)), na, nb);
    }
  }
}

/** Total order on member names; `xal-t12-sort-strs` relies on it for a canonical kind. */
// local
/** @param {string} a @param {string} b @returns {boolean} */
function xalT12StrLtP(a, b) {
  return xalT12StrLtLoop(a, b, 0n, al_len(a), al_len(b));
}

/** Inserts one name into an already sorted list, keeping the ascending order. */
// local
/** @param {string} x @param {readonly string[]} xs @param {readonly string[]} acc @returns {readonly string[]} */
function xalT12InsertStr(x, xs, acc) {
  if ((xs === null)) {
    return xalRevAppend(acc, [x]);
  } else if (al_truthy(xalT12StrLtP(x, head(xs)))) {
    return xalRevAppend(acc, cons(x, xs));
  } else {
    return xalT12InsertStr(x, tail(xs), cons(head(xs), acc));
  }
}

/** Insertion-sorts member names; unions are tiny, so the quadratic cost is irrelevant. */
// local
/** @param {readonly string[]} xs @param {readonly string[]} acc @returns {readonly string[]} */
function xalT12SortStrs(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xalT12SortStrs(tail(xs), xalT12InsertStr(head(xs), acc, null));
  }
}

/**
 * Reports the first name repeated in a sorted list, so a duplicate union arm is rejected
 * instead of being silently de-duplicated.
 */
// local
/** @param {readonly string[]} xs @returns {(string | null)} */
function xalT12SortedDup(xs) {
  if ((xs === null)) {
    return null;
  } else if ((tail(xs) === null)) {
    return null;
  } else if (al_equal(head(xs), head(tail(xs)))) {
    return head(xs);
  } else {
    return xalT12SortedDup(tail(xs));
  }
}

/** A singleton symbol literal names a REAL symbol: `'nil`, `'t` and an empty name are not types. */
// local
/** @param {unknown} s @returns {boolean} */
function xalT12SymOkP(s) {
  return (
    symbolp(s) &&
    (
      al_bool((!(s === null))) &&
      (al_bool((!(al_eq(s, true)))) && al_bool((al_len(al_str(s)) > 0n)))
    )
  );
}

/** Recognizes the reader form of `'x`, whatever the quoted datum turns out to be. */
// local
/** @param {unknown} ty @returns {boolean} */
function xalT12QuoteFormP(ty) {
  return (
    pairp(ty)
      ? (
        al_truthy(xalProperListP(ty))
          ? (al_bool((xalProperListLen(ty) === 2n)) && al_eq(head(ty), sym("quote")))
          : null
      )
      : null
  );
}

/**
 * Interned name of a valid singleton symbol literal type, or nil when the quoted datum is
 * not a real symbol (`'nil`, `'t`, `'(a b)`, `'"s"`, `'3` all yield nil).
 */
/** @param {unknown} ty @returns {(string | null)} */
function xalT12SymlitName(ty) {
  if ((al_truthy(xalT12QuoteFormP(ty)) && al_truthy(xalT12SymOkP(head(tail(ty)))))) {
    return al_str(head(tail(ty)));
  } else {
    return null;
  }
}

/**
 * Collects member names of a union whose arms are ALL singleton symbol literals;
 * nil as soon as one arm is an ordinary type, which marks the union as mixed, not closed.
 */
// local
/** @param {unknown} xs @param {readonly string[]} acc @returns {(readonly string[] | null)} */
function xalT12UnionNames(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const nm = xalT12SymlitName(head(xs));
    if ((nm === null)) {
      return null;
    } else {
      return xalT12UnionNames(tail(xs), cons(nm, acc));
    }
  }
}

/** Is this type expression an `(or ...)` head, under any accepted spelling? */
// local
/** @param {unknown} ty @returns {boolean} */
function xalT12OrHeadP(ty) {
  return (
    pairp(ty)
      ? (
        al_truthy(xalProperListP(ty))
          ? (
            symbolp(head(ty)) &&
            (
              al_bool((!(head(ty) === null))) &&
              (al_bool((!(al_eq(head(ty), true)))) && al_equal(stringDowncase(al_str(head(ty))), "or"))
            )
          )
          : null
      )
      : null
  );
}

/**
 * Raw (unsorted, possibly duplicated) member names of a closed singleton symbol union,
 * covering both the one-member spelling `'ok` and `(or 'get 'post)`.
 */
// local
/** @param {unknown} ty @returns {(readonly string[] | null)} */
function xalT12RawSymset(ty) {
  const one = xalT12SymlitName(ty);
  if ((!(one === null))) {
    return [one];
  } else if (al_truthy(xalT12OrHeadP(ty))) {
    return xalT12UnionNames(tail(ty), null);
  } else {
    return null;
  }
}

/**
 * Drops repeated names from an already sorted list, so the canonical kind really is duplicate
 * free (the duplicate-preserving sort is what `xal-t12-symtype-error` needs to REPORT them).
 */
// local
/** @param {readonly string[]} xs @param {readonly string[]} acc @returns {readonly string[]} */
function xalT12DedupSorted(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(acc) && al_equal(head(xs), head(acc)))) {
    return xalT12DedupSorted(tail(xs), acc);
  } else {
    return xalT12DedupSorted(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Cross-tool parity caps from the shared SPEC: at most 512 arms in a closed symbol union and at
 * most 64 predicates in a refinement, so no tool can be driven past another's limit.
 */
/** @returns {bigint} */
function xalT12MaxUnionArms() {
  return 512n;
}

/** Predicate-count cap of one refinement, shared with `alien-verify` and `alien-opt`. */
/** @returns {bigint} */
function xalT12MaxPreds() {
  return 64n;
}

/**
 * Canonical internal kind `(symset "a" "b" ...)` of a closed singleton symbol union, with
 * members sorted and de-duplicated; nil for every other type expression (a mixed union
 * included, since only a closed union drives `case` exhaustiveness).
 */
/** @param {unknown} ty @returns {unknown} */
function xalT12SymsetKind(ty) {
  const raw = xalT12RawSymset(ty);
  if ((raw === null)) {
    return null;
  } else {
    return cons(sym("symset"), xalT12DedupSorted(xalT12SortStrs(raw, null), null));
  }
}

/** Does this internal kind descriptor carry a closed singleton symbol union? */
/** @param {unknown} k @returns {boolean} */
function xalT12SymsetKindP(k) {
  return (
    pairp(k)
      ? (al_truthy(xalProperListP(k)) ? (al_eq(head(k), sym("symset")) && pairp(tail(k))) : null)
      : null
  );
}

/** Member name list of a `(symset ...)` kind. */
/** @param {unknown} k @returns {readonly string[]} */
function xalT12SymsetMembers(k) {
  if (al_truthy(xalT12SymsetKindP(k))) {
    return tail(k);
  } else {
    return null;
  }
}

/** Is `x` one of the member names? Membership drives both `case` reachability and subkinding. */
/** @param {string} x @param {readonly string[]} xs @returns {boolean} */
function xalT12MemberP(x, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xalT12MemberP(x, tail(xs));
  }
}

/**
 * Keeps a typed call site that passes a symbol literal (or a branch over several) to a
 * closed-symbol-union position on the typed lane instead of dropping the caller to the AVal
 * model. Every receiving position of a closed union carries its membership as a kernel-checked
 * obligation (a parameter as `_h_reqN`, a return or a constructor field as a `_spec` conjunct),
 * so a member argument is discharged and a non-member such as `'delete` is REFUTED by the Lean
 * kernel rather than silently skipped. Membership is deliberately not pre-filtered here: the
 * kernel, not this classifier, is what decides it.
 */
/** @param {unknown} actual @param {unknown} expected @returns {boolean} */
function xalT12SymsetFlowOkP(actual, expected) {
  return (al_truthy(xalT12SymsetKindP(actual)) ? xalT12SymsetKindP(expected) : null);
}

/**
 * Least upper bound of two closed-symbol-union kinds at a control-flow merge, so
 * `(if c 'get 'post)` is kinded `(symset "get" "post")` rather than failing to join two
 * one-member kinds; members stay sorted and de-duplicated to keep kinds comparable with `equal`.
 */
/** @param {unknown} a @param {unknown} b @returns {unknown} */
function xalT12SymsetJoin(a, b) {
  if ((!(al_truthy(xalT12SymsetKindP(a)) && al_truthy(xalT12SymsetKindP(b))))) {
    return null;
  } else {
    return cons(
      sym("symset"),
      xalT12DedupSorted(xalT12SortStrs(xalAppendFast(xalT12SymsetMembers(a), xalT12SymsetMembers(b)), null), null)
    );
  }
}

/**
 * Rejects the malformed singleton-symbol spellings with a precise message; nil when the type
 * expression is either a well-formed closed union or simply not a symbol-literal type at all.
 */
/** @param {unknown} ty @returns {(string | null)} */
function xalT12SymtypeError(ty) {
  if ((al_truthy(xalT12QuoteFormP(ty)) && (xalT12SymlitName(ty) === null))) {
    return ("Type error: singleton symbol literal type must quote a real symbol, not " + formatSexp(head(tail(ty))));
  } else if ((al_truthy(xalT12OrHeadP(ty)) && (xalProperListLen(tail(ty)) > xalT12MaxUnionArms()))) {
    return ("Type error: singleton symbol union exceeds the " + al_str(xalT12MaxUnionArms()) + " arm cap");
  } else if ((!al_truthy(xalT12OrHeadP(ty)))) {
    return null;
  } else if ((al_truthy(xalT12UnionHasNestedOrP(tail(ty))) && al_truthy(xalT12MentionsSymlitP(ty)))) {
    return ("Type error: nested union " + formatSexp(ty) + " may not carry singleton symbol literals; write one flat (or ...)");
  } else if ((!(xalT12UnionDupError(ty) === null))) {
    return xalT12UnionDupError(ty);
  } else {
    const raw = xalT12RawSymset(ty);
    if ((raw === null)) {
      return null;
    } else if ((xalProperListLen(raw) === 1n)) {
      return ("Type error: one-arm singleton symbol union " + formatSexp(ty) + " is not a union; write " + formatSexp(head(tail(ty))));
    } else {
      const dup = xalT12SortedDup(xalT12SortStrs(raw, null));
      if ((dup === null)) {
        return null;
      } else {
        return ("Type error: duplicate member '" + dup + " in singleton symbol union " + formatSexp(ty));
      }
    }
  }
}

/** Message naming a symbol-literal arm repeated in a union, whether or not the union is closed. */
// local
/** @param {unknown} ty @returns {(string | null)} */
function xalT12UnionDupError(ty) {
  const dup = xalT12SortedDup(xalT12SortStrs(xalT12UnionSymlits(tail(ty), null), null));
  if ((dup === null)) {
    return null;
  } else {
    return ("Type error: duplicate member '" + dup + " in singleton symbol union " + formatSexp(ty));
  }
}

/**
 * Member names of the singleton symbol arms of a union, ordinary type arms skipped.  A duplicate
 * among them is rejected whether or not the union is closed.
 */
// local
/** @param {unknown} xs @param {readonly string[]} acc @returns {readonly string[]} */
function xalT12UnionSymlits(xs, acc) {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    const nm = xalT12SymlitName(head(xs));
    return xalT12UnionSymlits(tail(xs), ((nm === null) ? acc : cons(nm, acc)));
  }
}

/**
 * Is one of this union's arms itself an `(or ...)`?  A nested union carrying symbol literals is
 * rejected rather than flattened, so both tools read one flat member list.
 */
// local
/** @param {unknown} xs @returns {boolean} */
function xalT12UnionHasNestedOrP(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT12OrHeadP(head(xs)))) {
    return true;
  } else {
    return xalT12UnionHasNestedOrP(tail(xs));
  }
}

/** Does a type expression mention a singleton symbol literal anywhere? */
// local
/** @param {unknown} ty @returns {boolean} */
function xalT12MentionsSymlitP(ty) {
  if ((!(xalT12SymlitName(ty) === null))) {
    return true;
  } else if ((!pairp(ty))) {
    return null;
  } else if ((!al_truthy(xalProperListP(ty)))) {
    return null;
  } else {
    return xalT12MentionsSymlitList(tail(ty));
  }
}

/** Scans a type-argument list for a singleton symbol literal. */
// local
/** @param {unknown} xs @returns {boolean} */
function xalT12MentionsSymlitList(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT12MentionsSymlitP(head(xs)))) {
    return true;
  } else {
    return xalT12MentionsSymlitList(tail(xs));
  }
}

/**
 * Does any nested position of a type expression hold a quoted symbol? A singleton symbol type
 * is only valid in parameter, return, field and alias-target position, so a nested one is rejected.
 */
/** @param {unknown} ty @param {boolean} topP @returns {boolean} */
function xalT12NestedSymlitP(ty, topP) {
  if (al_truthy(xalT12QuoteFormP(ty))) {
    return al_bool((!al_truthy(topP)));
  } else if ((!pairp(ty))) {
    return null;
  } else if ((!al_truthy(xalProperListP(ty)))) {
    return null;
  } else if ((al_truthy(topP) && al_truthy(xalT12OrHeadP(ty)))) {
    return xalT12NestedSymlitTopList(tail(ty));
  } else {
    return xalT12NestedSymlitList(tail(ty));
  }
}

/** Applies the nested-position test to union arms, which inherit the union's own position. */
/** @param {unknown} xs @returns {boolean} */
function xalT12NestedSymlitTopList(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT12NestedSymlitP(head(xs), true))) {
    return true;
  } else {
    return xalT12NestedSymlitTopList(tail(xs));
  }
}

/** Scans a type-argument list for a quoted symbol in a position nothing can discharge. */
/** @param {unknown} xs @returns {boolean} */
function xalT12NestedSymlitList(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT12NestedSymlitP(head(xs), null))) {
    return true;
  } else {
    return xalT12NestedSymlitList(tail(xs));
  }
}

/**
 * A binder must be a real symbol that is not a builtin type name.  It deliberately does NOT have
 * to differ from a declared type name: Alien folds symbol case, so `(type P (i64 p ...))` reads as
 * `(type p (i64 p ...))`, and there the binder SHADOWS the alias inside the predicate.  The base is
 * constrained separately by `xal-t12-atomic-base-p`, so nothing is confused by allowing this.
 */
// local
/** @param {unknown} b @param {unknown} tmap @returns {boolean} */
function xalT12BinderOkP(b, tmap) {
  return (
    symbolp(b) &&
    (
      al_bool((!(b === null))) &&
      (
        al_bool((!(al_eq(b, true)))) &&
        (
          al_bool((!(al_eq(b, sym("_"))))) &&
          (
            al_bool((al_len(al_str(b)) > 0n)) &&
            (al_bool((!al_truthy(xalKnownTypeSymP(b)))) && (true || al_bool((tmap === null))))
          )
        )
      )
    )
  );
}

/**
 * Binder hygiene: a refinement binder may not shadow a declared type, struct, ADT or variant name,
 * nor a builtin operation.  The alias's OWN name is the one exemption, because Alien folds symbol
 * case and module flattening qualifies a binder and its alias to the same symbol, so
 * `(type P (i64 p (>= p 1)))` is a legitimate shadow of the alias inside its own predicate.
 */
/** @param {unknown} b @param {ReadonlyMap<unknown, boolean>} blocked @param {unknown} self @returns {(string | null)} */
function xalT12BinderHygieneError(b, blocked, self) {
  if (((!(self === null)) && al_eq(b, self))) {
    return null;
  } else if (blocked.has(b)) {
    return ("Type error: refinement binder " + al_str(b) + " shadows a declared type, struct, ADT or variant name");
  } else if ((al_truthy(xalPureBuiltinP(b)) || al_truthy(xalImpureOpP(b)))) {
    return ("Type error: refinement binder " + al_str(b) + " shadows the builtin operation " + al_str(b));
  } else {
    return null;
  }
}

/** Reports a refinement that declares more predicates than the shared cross-tool cap allows. */
/** @param {unknown} ty @returns {(string | null)} */
function xalT12PredCapError(ty) {
  if ((xalProperListLen(tail(tail(ty))) <= xalT12MaxPreds())) {
    return null;
  } else {
    return ("Type error: refinement " + formatSexp(head(ty)) + " exceeds the " + al_str(xalT12MaxPreds()) + " predicate cap");
  }
}

/**
 * A refinement base must name an ATOMIC type: a builtin scalar, or a declared 0-arity user type or
 * refinement alias.  Container and length-indexed heads are excluded, so `(i64-vec N)` and
 * `(map a (> a 1))` keep their ordinary readings instead of being parsed as refinements.
 */
// local
/** @param {unknown} b @param {unknown} tmap @returns {boolean} */
function xalT12AtomicBaseP(b, tmap) {
  if ((!(symbolp(b) && (!(b === null)) && (!(al_eq(b, true)))))) {
    return null;
  } else {
    const s = stringDowncase(al_str(b));
    return (
      al_equal(s, "i64")
        ? true
        : (
          al_equal(s, "int")
            ? true
            : (
              al_equal(s, "integer")
                ? true
                : (
                  al_equal(s, "fixnum")
                    ? true
                    : (
                      al_equal(s, "f64")
                        ? true
                        : (
                          al_equal(s, "float")
                            ? true
                            : (
                              al_equal(s, "bool")
                                ? true
                                : (
                                  al_equal(s, "boolean")
                                    ? true
                                    : (
                                      al_equal(s, "str")
                                        ? true
                                        : (
                                          al_equal(s, "string")
                                            ? true
                                            : (
                                              al_equal(s, "sym")
                                                ? true
                                                : (
                                                  al_equal(s, "symbol")
                                                    ? true
                                                    : (
                                                      al_equal(s, "num")
                                                        ? true
                                                        : (
                                                          al_equal(s, "number")
                                                            ? true
                                                            : (
                                                              (!al_truthy(xalKnownTypeSymP(b)))
                                                                ? ((!(tmap === null)) ? (tmap.has(b) ? xalTmapEntryIsZeroP((tmap.get(b) ?? null)) : null) : null)
                                                                : null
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
}

/**
 * Recognizes the GRAMMAR-LOCKed refinement shape: a proper list of length >= 3 whose head is a
 * symbol naming a base type, whose second element is a fresh binder and whose remaining
 * elements are all pairs (pure boolean contract expressions over the binder).
 */
/** @param {unknown} ty @param {unknown} tmap @returns {boolean} */
function xalT12RefineFormP(ty, tmap) {
  return (
    pairp(ty)
      ? (
        al_truthy(xalProperListP(ty))
          ? (
            (xalProperListLen(ty) >= 3n)
              ? (
                al_truthy(xalT12AtomicBaseP(head(ty), tmap))
                  ? (al_truthy(xalT12BinderOkP(head(tail(ty)), tmap)) ? xalT12AllPairsP(tail(tail(ty))) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Every predicate of a refinement must be a compound form; a bare symbol or literal is not one. */
/** @param {unknown} xs @returns {boolean} */
function xalT12AllPairsP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!pairp(head(xs)))) {
    return null;
  } else {
    return xalT12AllPairsP(tail(xs));
  }
}

/**
 * Flags the length-2 spelling `(i64 p)`, which carries no predicate and is therefore rejected
 * rather than silently treated as an ordinary alias with a stray binder.
 */
/** @param {unknown} ty @param {unknown} tmap @returns {boolean} */
function xalT12RefineZeroPredP(ty, tmap) {
  return (
    pairp(ty)
      ? (
        al_truthy(xalProperListP(ty))
          ? (
            (xalProperListLen(ty) === 2n)
              ? (al_truthy(xalT12AtomicBaseP(head(ty), tmap)) ? xalT12BinderOkP(head(tail(ty)), tmap) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Collects every symbol occurring anywhere in a form, used to build the parameter and
 * lexically-bound name sets the pass compares against.
 */
/** @param {readonly unknown[]} work @param {ReadonlyMap<unknown, boolean>} acc @returns {ReadonlyMap<unknown, boolean>} */
function xalT12SymsLoop(work, acc) {
  if ((work === null)) {
    return acc;
  } else {
    const e = head(work);
    const rem = tail(work);
    if ((symbolp(e) && (!(e === null)) && (!(al_eq(e, true))))) {
      return xalT12SymsLoop(rem, mapPut(acc, e, true));
    } else if (pairp(e)) {
      return xalT12SymsLoop(cons(head(e), cons(tail(e), rem)), acc);
    } else {
      return xalT12SymsLoop(rem, acc);
    }
  }
}

/**
 * Is every value position of a refinement predicate the binder, a literal or a name a predicate `let` binds
 * (Wave-T21 Section 5.5; such names are renamed fresh before substitution)? Any other name is REJECTED:
 * substituting the subject for the binder would capture it and yield a vacuous hypothesis such as `x < x`.
 */
/** @param {unknown} e @param {unknown} binder @returns {boolean} */
function xalT12PredClosedP(e, binder) {
  return xalT21PredClosedP(e, binder);
}

/** Applies the closed-predicate test across an argument or predicate list. */
/** @param {unknown} xs @param {unknown} binder @returns {boolean} */
function xalT12PredClosedList(xs, binder) {
  if ((!pairp(xs))) {
    return true;
  } else if (al_truthy(xalT12PredClosedP(head(xs), binder))) {
    return xalT12PredClosedList(tail(xs), binder);
  } else {
    return null;
  }
}

/**
 * Reports the refinement whose predicates are not closed over their own binder, naming the
 * offending type so the author can see which predicate leaks a free name.
 */
/** @param {unknown} ty @returns {(string | null)} */
function xalT12RefineOpenError(ty) {
  if (al_truthy(xalT12PredClosedList(tail(tail(ty)), head(tail(ty))))) {
    return null;
  } else {
    return ("Type error: refinement predicate in " + formatSexp(ty) + " mentions a name other than its " + "binder " + al_str(head(tail(ty))) + "; a refinement predicate must be closed over its binder");
  }
}

/**
 * Rewrites every occurrence of the refinement binder to the concrete subject expression.
 * Quoted data is rewritten too only when it is not a `quote` form, so `'p` keeps its meaning.
 */
/** @param {unknown} e @param {unknown} from @param {unknown} to_2 @returns {unknown} */
function xalT12Subst(e, from, to_2) {
  if (al_eq(e, from)) {
    return to_2;
  } else if (al_truthy(xalT12QuoteFormP(e))) {
    return e;
  } else if (pairp(e)) {
    return cons(xalT12Subst(head(e), from, to_2), xalT12Subst(tail(e), from, to_2));
  } else {
    return e;
  }
}

/** Substitutes the binder across a whole predicate list. */
/** @param {unknown} xs @param {unknown} from @param {unknown} to_2 @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT12SubstList(xs, from, to_2, acc) {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xalT12SubstList(tail(xs), from, to_2, cons(xalT12Subst(head(xs), from, to_2), acc));
  }
}

/**
 * Folds a predicate list into one contract expression: a single predicate stays as written and
 * several become the implicit conjunction the grammar lock prescribes.
 */
/** @param {unknown} preds @returns {unknown} */
function xalT12Conj(preds) {
  if ((!pairp(preds))) {
    return null;
  } else if ((tail(preds) === null)) {
    return head(preds);
  } else {
    return cons(sym("and"), preds);
  }
}

/**
 * The six Wave-T9B length-indexed families and nothing else: `(vec T N)` plus the five packed
 * lanes.  Returns the canonical family name for a type head, or nil.
 */
/** @param {unknown} hd @returns {(string | null)} */
function xalT12VecFamily(hd) {
  if ((!symbolp(hd))) {
    return null;
  } else {
    const s = xalUnbangTypeStr(hd);
    if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
      return "vec";
    } else if (al_equal(s, "i64-vec")) {
      return "i64-vec";
    } else if (al_equal(s, "i32-vec")) {
      return "i32-vec";
    } else if (al_equal(s, "u8-vec")) {
      return "u8-vec";
    } else if (al_equal(s, "f32-vec")) {
      return "f32-vec";
    } else if (al_equal(s, "f64-vec")) {
      return "f64-vec";
    } else {
      return null;
    }
  }
}

/**
 * Length operator the verifier MODELS for a family; nil for the two float lanes, whose length
 * is unmodelled and therefore contributes neither an assumption nor an obligation.
 */
/** @param {string} fam @returns {(string | null)} */
function xalT12FamilyLenop(fam) {
  if (al_equal(fam, "vec")) {
    return sym("vec-len");
  } else if (al_equal(fam, "i64-vec")) {
    return sym("i64-vec-len");
  } else if (al_equal(fam, "i32-vec")) {
    return sym("i32-vec-len");
  } else if (al_equal(fam, "u8-vec")) {
    return sym("u8-vec-len");
  } else {
    return null;
  }
}

/**
 * Index position of the length slot for a family: `(vec T N)` carries it second, the packed
 * lanes first.  Returns -1 when the arity does not match a length-indexed spelling.
 */
// local
/** @param {string} fam @param {bigint} nargs @returns {bigint} */
function xalT12LenSlot(fam, nargs) {
  if ((al_equal(fam, "vec") && (nargs === 2n))) {
    return 1n;
  } else if (((!(al_equal(fam, "vec"))) && (nargs === 1n))) {
    return 0n;
  } else {
    return -1n;
  }
}

/**
 * Splits a top-level length-indexed vector type into `(family . length-expression)`, or nil when
 * the type is not one of the six families applied with a length slot.
 */
/** @param {unknown} ty @returns {unknown} */
function xalT12VecTypeParts(ty) {
  if ((!(pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty))))) {
    return null;
  } else {
    const fam = xalT12VecFamily(head(ty));
    const args = tail(ty);
    const n = xalProperListLen(args);
    if ((fam === null)) {
      return null;
    } else {
      const slot = xalT12LenSlot(fam, n);
      if ((slot < 0n)) {
        return null;
      } else {
        return cons(fam, nth(slot, args));
      }
    }
  }
}

/**
 * Length variable carried at the top level of a type, when that symbol is bound by the enclosing
 * generic header.  A literal length, an unbound symbol and a non-vector type all yield nil.
 */
/** @param {unknown} ty @param {unknown} tparams @returns {(string | null)} */
function xalT12TypeLenvar(ty, tparams) {
  const parts = xalT12VecTypeParts(ty);
  if ((parts === null)) {
    return null;
  } else {
    const lv = tail(parts);
    if ((symbolp(lv) && (!(lv === null)) && (!(al_eq(lv, true))) && (!(member(lv, tparams) === null)))) {
      return lv;
    } else {
      return null;
    }
  }
}

/**
 * A length slot holding a symbol the enclosing header does NOT bind is a free length variable and
 * must be rejected fail closed rather than read as an element type or ignored.
 */
/** @param {unknown} ty @param {unknown} tparams @returns {(string | null)} */
function xalT12FreeLenvar(ty, tparams) {
  const parts = xalT12VecTypeParts(ty);
  if ((parts === null)) {
    return null;
  } else {
    const lv = tail(parts);
    if ((symbolp(lv) &&
      (!(lv === null)) &&
      (!(al_eq(lv, true))) &&
      (!(al_eq(lv, sym("_")))) &&
      (member(lv, tparams) === null) &&
      (xalVecLenLitP(lv) === null))) {
      return lv;
    } else {
      return null;
    }
  }
}

/**
 * Type arguments of a length-indexed type with its LENGTH slot removed, so a length variable can
 * be looked for in every other position of the same type.
 */
// local
/** @param {unknown} ty @param {bigint} idx @param {bigint} slot @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT12VecNonlenArgs(ty, idx, slot, acc) {
  if ((!pairp(ty))) {
    return reverse(acc);
  } else {
    return xalT12VecNonlenArgs(tail(ty), al_wrap((idx + 1n)), slot, ((idx === slot) ? acc : cons(head(ty), acc)));
  }
}

/**
 * Does a type mention `lv` anywhere OTHER than in its own top-level length slot?  A header
 * parameter is either a length variable or an element type variable, never both, so any such
 * mention is a clash and is rejected fail closed.
 */
/** @param {unknown} ty @param {unknown} lv @returns {boolean} */
function xalT12TyNonlenMentionsP(ty, lv) {
  if (al_eq(ty, lv)) {
    return true;
  } else if ((!pairp(ty))) {
    return null;
  } else if ((!al_truthy(xalProperListP(ty)))) {
    return null;
  } else {
    const parts = xalT12VecTypeParts(ty);
    if ((parts === null)) {
      return xalT12TyNonlenList(tail(ty), lv);
    } else {
      return xalT12TyNonlenList(xalT12VecNonlenArgs(tail(ty), 0n, xalT12LenSlotOf(ty), null), lv);
    }
  }
}

/** Scans a type-argument list for a non-length mention of a length variable. */
/** @param {unknown} xs @param {unknown} lv @returns {boolean} */
function xalT12TyNonlenList(xs, lv) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT12TyNonlenMentionsP(head(xs), lv))) {
    return true;
  } else {
    return xalT12TyNonlenList(tail(xs), lv);
  }
}

/** Argument index of the length slot of a length-indexed type (`-1` when it has none). */
/** @param {unknown} ty @returns {bigint} */
function xalT12LenSlotOf(ty) {
  if ((!(pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty))))) {
    return -1n;
  } else {
    const fam = xalT12VecFamily(head(ty));
    if ((fam === null)) {
      return -1n;
    } else {
      return xalT12LenSlot(fam, xalProperListLen(tail(ty)));
    }
  }
}

/**
 * Builds the modelled length term `(<lenop> subject)` for a length-indexed type, or nil on an
 * unmodelled float lane.
 */
/** @param {unknown} ty @param {unknown} subject @returns {unknown} */
function xalT12LenTerm(ty, subject) {
  const parts = xalT12VecTypeParts(ty);
  if ((parts === null)) {
    return null;
  } else {
    const op = xalT12FamilyLenop(head(parts));
    if ((op === null)) {
      return null;
    } else {
      return [op, subject];
    }
  }
}

/**
 * Could this length slot hold a symbolic length variable? Used where the enclosing header is not
 * available; the signature audit still rejects a symbol the header does not bind.
 */
/** @param {unknown} n @returns {boolean} */
function xalT12LenSymP(n) {
  return (
    symbolp(n) &&
    (
      al_bool((!(n === null))) &&
      (
        al_bool((!(al_eq(n, true)))) &&
        (al_bool((!(al_eq(n, sym("_"))))) && al_bool((!al_truthy(xalKnownTypeSymP(n)))))
      )
    )
  );
}

/**
 * Accepts a length slot that is either a literal within the existing cap or a symbol the type
 * environment binds as a 0-arity parameter, so a genuinely free symbol stays rejected.
 */
/** @param {unknown} n @param {unknown} tmap @returns {boolean} */
function xalT12VlenSlotOkP(n, tmap) {
  return (
    (!(xalVecLenLitP(n) === null))
      ? true
      : al_or(
        (
          al_truthy(xalT12LenSymP(n))
            ? ((!(tmap === null)) ? (tmap.has(n) ? xalTmapEntryIsZeroP((tmap.get(n) ?? null)) : null) : null)
            : null
        ),
        () => xalT21cLinSlotOkP(n, tmap)
      )
  );
}

/**
 * Is this internal kind a symbol-valued one? Both plain `sym` and a closed `(symset ...)` are
 * `AVal` in Lean, so equality between them is ordinary AVal equality.
 */
/** @param {unknown} k @returns {boolean} */
function xalT12SymishP(k) {
  return (al_eq(k, sym("sym")) ? true : xalT12SymsetKindP(k));
}

/**
 * Are two operand kinds admissible for `eq` / `equal` as symbol values? `AVal` has decidable
 * equality in the prelude and the runtime compares interned symbols by value, so the model agrees.
 */
/** @param {unknown} a @param {unknown} b @returns {boolean} */
function xalT12SymCmpOkP(a, b) {
  return (al_truthy(xalT12SymishP(a)) ? xalT12SymishP(b) : null);
}

/**
 * Every bare-symbol key of one `case` arm, or nil when the arm carries a key the closed-union
 * translation cannot turn into an `AVal.sym` test.
 */
// local
/** @param {unknown} ks @param {readonly string[]} acc @returns {(readonly string[] | null)} */
function xalT12ArmKeyNames(ks, acc) {
  if ((!pairp(ks))) {
    return reverse(acc);
  } else if (al_truthy(xalT12SymOkP(head(ks)))) {
    return xalT12ArmKeyNames(tail(ks), cons(al_str(head(ks)), acc));
  } else {
    return null;
  }
}

/**
 * Accumulates the member names an arm list covers; nil as soon as an arm is a catch-all or carries
 * a key that is not a bare symbol, since neither case needs the last-arm rewrite.
 */
// local
/** @param {unknown} cls @param {ReadonlyMap<string, boolean>} acc @returns {(ReadonlyMap<string, boolean> | null)} */
function xalT12CoverLoop(cls, acc) {
  if ((!pairp(cls))) {
    return acc;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && pairp(tail(cl))))) {
      return null;
    } else if ((al_eq(head(cl), true) || al_eq(head(cl), sym("else")))) {
      return null;
    } else {
      const keys = head(cl);
      const nms = xalT12ArmKeyNames(((pairp(keys) && al_truthy(xalProperListP(keys))) ? keys : [keys]), null);
      if ((nms === null)) {
        return null;
      } else {
        return xalT12CoverLoop(tail(cls), xalT12PutNames(nms, acc));
      }
    }
  }
}

/** Adds a list of covered member names to the coverage set. */
// local
/** @param {readonly string[]} nms @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT12PutNames(nms, acc) {
  if ((nms === null)) {
    return acc;
  } else {
    return xalT12PutNames(tail(nms), mapPut(acc, head(nms), true));
  }
}

/** Is every member of the closed union covered by the accumulated arm keys? */
// local
/** @param {readonly string[]} members @param {ReadonlyMap<string, boolean>} seen @returns {boolean} */
function xalT12CoversAllP(members, seen) {
  if ((members === null)) {
    return true;
  } else if (seen.has(head(members))) {
    return xalT12CoversAllP(tail(members), seen);
  } else {
    return null;
  }
}

/** Replaces the key list of the final clause with `else`. */
// local
/** @param {unknown} cls @param {readonly unknown[]} acc @returns {unknown} */
function xalT12LastAsElse(cls, acc) {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else if ((tail(cls) === null)) {
    return xalRevAppend(acc, [cons(sym("else"), tail(head(cls)))]);
  } else {
    return xalT12LastAsElse(tail(cls), cons(head(cls), acc));
  }
}

/** Drops one member name from a sorted singleton-symbol member list, used by false-branch `(eq x 's)` narrowing. */
/** @param {string} nm @param {readonly string[]} xs @param {readonly string[]} acc @returns {readonly string[]} */
function xalT12DropMember(nm, xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), nm)) {
    return xalT12DropMember(nm, tail(xs), acc);
  } else {
    return xalT12DropMember(nm, tail(xs), cons(head(xs), acc));
  }
}

/** Narrows a `(symset ...)` or `sym` variable in `vt` under an `(eq x 's)` / `(equal 's x)` test and polarity. */
/** @param {unknown} a @param {unknown} b @param {boolean} truth @param {ReadonlyMap<unknown, unknown>} vt @returns {ReadonlyMap<unknown, unknown>} */
function xalT12VtNarrowSymEq(a, b, truth, vt) {
  const an = xalT12SymlitName(a);
  const bn = xalT12SymlitName(b);
  const v = ((symbolp(a) && (!(bn === null))) ? a : ((symbolp(b) && (!(an === null))) ? b : null));
  const nm = ((an === null) ? bn : an);
  if (((v === null) || (nm === null) || (!vt.has(v)))) {
    return vt;
  } else {
    const k = (vt.get(v) ?? null);
    if (al_truthy(xalT12SymsetKindP(k))) {
      const ms = xalT12SymsetMembers(k);
      if (al_truthy(truth)) {
        if (al_truthy(xalT12MemberP(nm, ms))) {
          return mapPut(vt, v, [sym("symset"), nm]);
        } else {
          return vt;
        }
      } else {
        const rest = xalT12DropMember(nm, ms, null);
        if ((rest === null)) {
          return vt;
        } else {
          return mapPut(vt, v, cons(sym("symset"), rest));
        }
      }
    } else if ((al_truthy(truth) && al_eq(k, sym("sym")))) {
      return mapPut(vt, v, [sym("symset"), nm]);
    } else {
      return vt;
    }
  }
}

/**
 * Turns the LAST arm of a `case` that is exhaustive over a closed singleton symbol union into the
 * final `else` branch.  Sound only because the audit pass statically enforces exhaustiveness and
 * the entry membership disjunction is a hypothesis on every theorem about the definition; the
 * clause list is returned unchanged whenever either condition is not met, which fails closed.
 */
/** @param {unknown} clauses @param {unknown} sk @returns {unknown} */
function xalT12CaseExhaustiveElse(clauses, sk) {
  if ((!al_truthy(xalT12SymsetKindP(sk)))) {
    return clauses;
  } else {
    const seen = xalT12CoverLoop(clauses, new Map());
    if (((!(seen === null)) && al_truthy(xalT12CoversAllP(xalT12SymsetMembers(sk), seen)))) {
      return xalT12LastAsElse(clauses, null);
    } else {
      return clauses;
    }
  }
}

/** Private type node; the raw-source reserved-name check excludes it before desugaring. */
/** @param {unknown} base @param {string} binder @param {readonly unknown[]} preds @returns {unknown} */
function xalT14RefType(base, binder, preds) {
  return cons(sym("__xat_match_field"), cons(base, cons(binder, preds)));
}

/** Recognizes proof-carrying type nodes produced by field and ADT argument lowering. */
/** @param {unknown} ty @returns {boolean} */
function xalT14RefTypeP(ty) {
  return (pairp(ty) && al_eq(head(ty), sym("__xat_match_field")));
}

/** Turns a closed union in a stored ADT position into a representation with a membership proof. */
/** @param {unknown} ty @returns {unknown} */
function xalT14StoreSymset(ty) {
  const k = xalT12SymsetKind(ty);
  const b = sym("__xal_t12_fv");
  if ((k === null)) {
    return ty;
  } else {
    return xalT14RefType(ty, b, [xalT14MemberProp(xalT12SymsetMembers(k), b, null)]);
  }
}

/** Builds the membership predicate in the existing contract expression language. */
// local
/** @param {readonly string[]} members @param {string} binder @param {readonly unknown[]} acc @returns {unknown} */
function xalT14MemberProp(members, binder, acc) {
  if ((members === null)) {
    if ((tail(acc) === null)) {
      return head(acc);
    } else {
      return cons(sym("or"), reverse(acc));
    }
  } else {
    return xalT14MemberProp(tail(members), binder, cons([sym("eq"), binder, [sym("quote"), xalSymPerm(head(members))]], acc));
  }
}

/** Identifies a Lean subtype kind, distinct from the kind of its underlying Alien value. */
/** @param {unknown} k @returns {boolean} */
function xalT14RefKindP(k) {
  return (pairp(k) && al_eq(head(k), sym("t14-ref")));
}

/** Builds a subtype using the same kernel-level predicate as the ordinary requires emitter. */
/** @param {unknown} ty @param {unknown} tpEnv @param {unknown} smap @param {unknown} dmap @returns {unknown} */
function xalT14RefKind(ty, tpEnv, smap, dmap) {
  const base = xalTypeKindIn(head(tail(ty)), tpEnv, smap, dmap, null);
  const binder = head(tail(tail(ty)));
  const vt = (
    (al_eq(base, sym("int")) ||
      al_eq(base, sym("str")) ||
      al_truthy(xalT12SymishP(base)) ||
      al_truthy(xalT21aNtKindP(base, smap)))
      ? mapPut(new Map(), binder, base)
      : null
  );
  const pred = (
    (vt === null)
      ? null
      : xalContractProp(xalT12Conj(tail(tail(tail(ty)))), vt, new Map(), xalT21aRefTenv(base, smap, dmap))
  );
  if ((pred === null)) {
    return null;
  } else {
    return [sym("t14-ref"), base, ("(fun " + xalLeanVar(binder) + " => " + pred + ")")];
  }
}

/** Packages a constructor argument only after Lean proves the stored predicate at that value. */
/** @param {unknown} rk @param {string} term @returns {string} */
function xalT14Pack(rk, term) {
  if (al_truthy(xalT14RefKindP(rk))) {
    return ("(⟨" + term + ", by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega)⟩ : " + xalKindLeanType(rk) + ")");
  } else {
    return term;
  }
}

/** Unwraps stored values at source value positions, leaving compound type arguments intact. */
/** @param {unknown} k @returns {unknown} */
function xalT14ValueKind(k) {
  if (al_truthy(xalT14RefKindP(k))) {
    return head(tail(k));
  } else {
    return k;
  }
}

/** Resolves a refined pattern into its value and an actual proof bound by the Lean subtype constructor. */
/** @param {unknown} p @param {unknown} fk @param {unknown} vt @param {unknown} tenv @returns {[boolean, unknown]} */
function xalT14Subpat(p, fk, vt, tenv) {
  if ((!al_truthy(xalT14RefKindP(fk)))) {
    return xalTypedMatchPat(p, xalUtdKind(fk), vt, tenv, null, null);
  } else if (al_eq(p, sym("_"))) {
    return cons(true, ["_", vt]);
  } else if ((symbolp(p) &&
    (!(p === null)) &&
    (!(al_eq(p, true))) &&
    (!(al_truthy(xalT14NullaryCtorP(p, tenv)))))) {
    const pstr = xalLeanVar(p);
    return cons(true, [("⟨" + pstr + ", _h_t14" + pstr + "⟩"), xalVtPutVar(vt, p, xalT14ValueKind(fk))]);
  } else {
    return cons(null, null);
  }
}

/** A nullary constructor name is a literal pattern, not a refined scalar binder. */
// local
/** @param {string} p @param {unknown} tenv @returns {boolean} */
function xalT14NullaryCtorP(p, tenv) {
  const vmap = xalTenvVmap(tenv);
  const v = ((vmap === null) ? null : (vmap.get(p) ?? null));
  return (al_bool((!(v === null))) && al_bool((al_at(v, 2n) === null)));
}

/** Indexes already flattened ADT names to distinguish stored type args from ordinary containers. */
/** @param {unknown} forms @param {ReadonlyMap<unknown, boolean>} acc @returns {ReadonlyMap<unknown, boolean>} */
function xalT14DataNames(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const h = (
      (pairp(f) && al_eq(head(f), sym("data")) && pairp(tail(f)))
        ? xalParseTypeHeader(head(tail(f)))
        : null
    );
    return xalT14DataNames(tail(forms), ((h === null) ? acc : mapPut(acc, al_at(h, 0n), true)));
  }
}

/** Only a resolved application of a declared ADT may turn a union type argument into stored evidence. */
/** @param {string} head_2 @param {readonly unknown[]} args @param {unknown} amap @returns {readonly unknown[]} */
function xalT14StoreAdtArgs(head_2, args, amap) {
  const names = ((amap === null) ? null : (amap.get(0n) ?? null));
  if (((!(names === null)) && names.has(head_2))) {
    return xalListMap(
      ((ty) => {
        return xalT14StoreSymset(ty);
      }),
      args
    );
  } else {
    return args;
  }
}

/** Collects variant field types for the typed-only signature check. */
// local
/** @param {readonly unknown[]} vs @param {readonly unknown[]} work @returns {readonly unknown[]} */
function xalT14FieldTypes(vs, work) {
  if ((vs === null)) {
    return work;
  } else {
    return xalT14FieldTypes(tail(vs), xalRevAppend(al_at(head(vs), 2n), work));
  }
}

/** Finds a stored proof in a type or any of its declared fields, following recursive types once. */
// local
/** @param {readonly unknown[]} work @param {ReadonlyMap<unknown, boolean>} seen @param {unknown} tenv @returns {boolean} */
function xalT14TypeProofP(work, seen, tenv) {
  if ((work === null)) {
    return null;
  } else {
    const ty = head(work);
    const rem = tail(work);
    const name = (pairp(ty) ? head(ty) : ty);
    const args = ((pairp(ty) && al_truthy(xalProperListP(ty))) ? tail(ty) : null);
    if (al_truthy(xalT14RefTypeP(ty))) {
      return true;
    } else if (((!symbolp(name)) || (name === null) || al_eq(name, true) || seen.has(name))) {
      return xalT14TypeProofP(xalRevAppend(args, rem), seen, tenv);
    } else {
      const s = (xalTenvSmap(tenv).get(name) ?? null);
      const d = (xalTenvDmap(tenv).get(name) ?? null);
      const fs = ((!(d === null)) ? xalT14FieldTypes(al_at(d, 1n), rem) : ((!(s === null)) ? xalRevAppend(al_at(s, 2n), rem) : rem));
      const visited = (((!(d === null)) || (!(s === null))) ? mapPut(seen, name, true) : seen);
      return xalT14TypeProofP(xalRevAppend(args, fs), visited, tenv);
    }
  }
}

/** Proof-backed types cannot be consumed or produced through the untyped AVal companion. */
/** @param {unknown} d @param {unknown} tenv @returns {boolean} */
function xalT14SignatureProofP(d, tenv) {
  return xalT14TypeProofP(cons(al_at(d, 4n), al_at(d, 3n)), new Map(), tenv);
}

/** True when a declared field type stores a proof anywhere, including inside generic type arguments. */
// local
/** @param {unknown} ftypes @returns {boolean} */
function xalT14FtypesProofP(ftypes) {
  return xalHasSymLoop([ftypes], sym("__xat_match_field"));
}

/** Adds each constructor, struct maker or struct updater whose stored fields carry a proof. */
// local
/** @param {readonly unknown[]} ks @param {unknown} m @param {ReadonlyMap<unknown, boolean>} acc @returns {ReadonlyMap<unknown, boolean>} */
function xalT14CtorLoop(ks, m, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const e = (m.get(head(ks)) ?? null);
    const hit = ((!vecp(e)) ? null : (((al_len(e) >= 4n) && symbolp(al_at(e, 0n)) && (!(al_at(e, 0n) === null))) ? (al_eq(al_at(e, 0n), sym("make")) ? xalT14FtypesProofP(al_at(e, 3n)) : (al_eq(al_at(e, 0n), sym("set")) ? xalT14FtypesProofP(al_at(e, 3n)) : (al_eq(al_at(e, 0n), sym("get")) ? null : xalT14FtypesProofP(al_at(e, 3n))))) : null));
    return xalT14CtorLoop(tail(ks), m, (al_truthy(hit) ? mapPut(acc, head(ks), true) : acc));
  }
}

/**
 * Names whose untyped use could build a value with a stored field invariant that no proof checked: constructors,
 * makers and updaters with proof-carrying fields, and every constructor of a generic ADT that some signature or
 * field instantiates with a proof-carrying type argument (`(Good (- 0 5))` for a `(Result Port str)` consumer).
 */
/** @param {unknown} tenv @param {readonly unknown[]} defuns @returns {ReadonlyMap<unknown, boolean>} */
function xalT14ProofCtorNames(tenv, defuns) {
  const vmap = xalTenvVmap(tenv);
  const sop = xalTenvSop(tenv);
  const a1 = ((vmap === null) ? new Map() : xalT14CtorLoop(mapKeys(vmap), vmap, new Map()));
  const a2 = ((sop === null) ? a1 : xalT14CtorLoop(mapKeys(sop), sop, a1));
  const gen = xalT14ProofGenericAdts(xalT14SigAndFieldTypes(defuns, vmap, sop), tenv, new Map());
  if (((vmap === null) || (al_len(gen) === 0n))) {
    return a2;
  } else {
    return xalT14GenericCtors(mapKeys(vmap), vmap, gen, a2);
  }
}

/** Every declared parameter and return type, constructor field type and struct-op field type of the program. */
// local
/** @param {readonly unknown[]} defuns @param {unknown} vmap @param {unknown} sop @returns {readonly unknown[]} */
function xalT14SigAndFieldTypes(defuns, vmap, sop) {
  const a0 = xalT14DefunTypes(defuns, null);
  return xalT14EntryTypes(((sop === null) ? null : mapKeys(sop)), sop, xalT14EntryTypes(((vmap === null) ? null : mapKeys(vmap)), vmap, a0));
}

/** Signature types of each function record. */
// local
/** @param {readonly unknown[]} defuns @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT14DefunTypes(defuns, acc) {
  if ((defuns === null)) {
    return acc;
  } else {
    return xalT14DefunTypes(tail(defuns), cons(al_at(head(defuns), 4n), cons(al_at(head(defuns), 3n), acc)));
  }
}

/** Field types of each constructor or struct-op table entry. */
// local
/** @param {readonly unknown[]} ks @param {unknown} m @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT14EntryTypes(ks, m, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const e = (m.get(head(ks)) ?? null);
    return xalT14EntryTypes(tail(ks), m, ((vecp(e) && (al_len(e) >= 4n)) ? cons(al_at(e, 3n), acc) : acc));
  }
}

/** Generic ADT names applied anywhere in the type worklist to an argument that stores a proof. */
// local
/** @param {readonly unknown[]} stk @param {unknown} tenv @param {ReadonlyMap<unknown, boolean>} acc @returns {ReadonlyMap<unknown, boolean>} */
function xalT14ProofGenericAdts(stk, tenv, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const ty = head(stk);
    if ((!pairp(ty))) {
      return xalT14ProofGenericAdts(tail(stk), tenv, acc);
    } else if ((symbolp(head(ty)) &&
      (!(head(ty) === null)) &&
      (!((xalTenvDmap(tenv).get(head(ty)) ?? null) === null)) &&
      al_truthy(xalProperListP(ty)) &&
      al_truthy(xalHasSymLoop([tail(ty)], sym("__xat_match_field"))))) {
      return xalT14ProofGenericAdts(xalRevAppend(ty, tail(stk)), tenv, mapPut(acc, head(ty), true));
    } else {
      return xalT14ProofGenericAdts(cons(head(ty), cons(tail(ty), tail(stk))), tenv, acc);
    }
  }
}

/** Adds every constructor of a flagged generic ADT. */
// local
/** @param {readonly unknown[]} ks @param {unknown} vmap @param {ReadonlyMap<unknown, boolean>} gen @param {ReadonlyMap<unknown, boolean>} acc @returns {ReadonlyMap<unknown, boolean>} */
function xalT14GenericCtors(ks, vmap, gen, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const e = (vmap.get(head(ks)) ?? null);
    return xalT14GenericCtors(tail(ks), vmap, gen, ((vecp(e) && gen.has(al_at(e, 0n))) ? mapPut(acc, head(ks), true) : acc));
  }
}

/** Functions whose signature carries a stored proof, so every caller must supply checked values. */
// local
/** @param {readonly unknown[]} defuns @param {unknown} tenv @param {ReadonlyMap<unknown, boolean>} acc @returns {ReadonlyMap<unknown, boolean>} */
function xalT14ProofFnNames(defuns, tenv, acc) {
  if ((defuns === null)) {
    return acc;
  } else {
    return xalT14ProofFnNames(tail(defuns), tenv, (
      al_truthy(xalT14SignatureProofP(head(defuns), tenv))
        ? mapPut(acc, al_at(head(defuns), 0n), true)
        : acc
    ));
  }
}

/** Merges the second name set into the first. */
/** @param {ReadonlyMap<unknown, boolean>} a @param {ReadonlyMap<unknown, boolean>} b @returns {ReadonlyMap<unknown, boolean>} */
function xalT14UnionNames(a, b) {
  return xalT14UnionLoop(mapKeys(b), a);
}

/** Folds a key list into a name set. */
// local
/** @param {readonly unknown[]} ks @param {ReadonlyMap<unknown, boolean>} acc @returns {ReadonlyMap<unknown, boolean>} */
function xalT14UnionLoop(ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xalT14UnionLoop(tail(ks), mapPut(acc, head(ks), true));
  }
}

/** Bodies the Lean model never extracts: top-level expressions and effectful functions. */
// local
/** @param {readonly unknown[]} parsed @param {readonly unknown[]} topOther @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT14Unextracted(parsed, topOther, acc) {
  if ((parsed === null)) {
    return xalT14DropTypes(topOther, acc);
  } else {
    const it = head(parsed);
    return xalT14Unextracted(tail(parsed), topOther, (
      (al_eq(al_at(it, 0n), sym("defun")) && al_eq(al_at(al_at(it, 2n), 9n), sym("effect")))
        ? cons(al_at(al_at(it, 2n), 2n), acc)
        : acc
    ));
  }
}

/** Appends the top-level expressions to the worklist, skipping alias declarations, which name no values. */
// local
/** @param {readonly unknown[]} fs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT14DropTypes(fs, acc) {
  if ((fs === null)) {
    return acc;
  } else if ((pairp(head(fs)) && al_truthy(xalnTagP(head(fs), sym("type"))))) {
    return xalT14DropTypes(tail(fs), acc);
  } else {
    return xalT14DropTypes(tail(fs), cons(head(fs), acc));
  }
}

/** First name from the set used as a value or call, skipping `match` patterns, which only inspect values. */
/** @param {readonly unknown[]} stk @param {ReadonlyMap<unknown, boolean>} names @returns {unknown} */
function xalT14FindMention(stk, names) {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if (symbolp(e)) {
      if (((!(e === null)) && names.has(e))) {
        return e;
      } else {
        return xalT14FindMention(tail(stk), names);
      }
    } else if ((pairp(e) &&
      (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) &&
      pairp(tail(e)))) {
      return xalT14FindMention(cons(head(tail(e)), xalT14ClauseBodies(tail(tail(e)), tail(stk))), names);
    } else if (pairp(e)) {
      return xalT14FindMention(cons(head(e), cons(tail(e), tail(stk))), names);
    } else {
      return xalT14FindMention(tail(stk), names);
    }
  }
}

/** Pushes each match clause's guard and body, dropping its pattern; a malformed clause is scanned whole. */
// local
/** @param {unknown} cls @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalT14ClauseBodies(cls, stk) {
  if ((!pairp(cls))) {
    return cons(cls, stk);
  } else if ((pairp(head(cls)) && al_truthy(xalT14AfterPatP(caar(cls))))) {
    return xalT14ClauseBodies(tail(cls), cons(caar(cls), cons(cdar(cls), stk)));
  } else if (pairp(head(cls))) {
    return xalT14ClauseBodies(tail(cls), cons(cdar(cls), stk));
  } else {
    return xalT14ClauseBodies(tail(cls), cons(head(cls), stk));
  }
}

/** A `recv-match` timeout head `(:after expr)` is code, not a pattern: its expression runs when the clause fires. */
// local
/** @param {unknown} p @returns {boolean} */
function xalT14AfterPatP(p) {
  return (
    pairp(p) &&
    (
      symbolp(head(p)) &&
      (al_bool((!(head(p) === null))) && al_equal(stringDowncase(al_str(head(p))), ":after"))
    )
  );
}

/**
 * Rejects a top-level expression or an effectful function that names a proof-carrying constructor or
 * function: the Lean model never sees that code, so a value it builds could break a stored invariant.
 */
/** @param {readonly unknown[]} parsed @param {readonly unknown[]} topOther @param {readonly unknown[]} defuns @param {unknown} tenv @param {ReadonlyMap<unknown, boolean>} crefs @returns {[boolean, unknown]} */
function xalT14CheckUnextracted(parsed, topOther, defuns, tenv, crefs) {
  const ctors = xalT14UnionNames(xalT14ProofCtorNames(tenv, defuns), crefs);
  const fns = xalCollectReqNames(defuns, tenv, xalT14ProofFnNames(defuns, tenv, new Map()));
  const u0 = xalT14UnionNames(ctors, fns);
  const names0 = xalT14WithWrites(u0, ctors);
  const names = (
    al_truthy(xalT18HasRefinedTypesP(defuns, xalTenvRmap(tenv)))
      ? mapPut(mapPut(mapPut(names0, sym("vec-set"), true), sym("put"), true), sym("map-put"), true)
      : names0
  );
  if ((al_len(names) === 0n)) {
    return cons(true, null);
  } else {
    const hit = xalT14FindMention(xalT14Unextracted(parsed, topOther, null), names);
    if ((hit === null)) {
      return cons(true, null);
    } else {
      return cons(
        null,
        ("Lean verify error: a top-level expression or effectful function uses '" + al_str(hit) + "', which builds, rewrites or assumes a refined ADT, record, container or struct field, or has a precondition" + " the Lean model assumes; move the code into a typed pure function so it is proved")
      );
    }
  }
}

/**
 * Adds the raw positional writes `vec-set` and `put` once any constructor stores a proof: applied to such a value
 * outside the typed model, either would forge a payload no constructor proof checked.
 */
/** @param {ReadonlyMap<unknown, boolean>} names @param {ReadonlyMap<unknown, boolean>} ctors @returns {ReadonlyMap<unknown, boolean>} */
function xalT14WithWrites(names, ctors) {
  if ((al_len(ctors) === 0n)) {
    return names;
  } else {
    return mapPut(mapPut(names, sym("vec-set"), true), sym("put"), true);
  }
}

/**
 * Rejects an untyped function that builds a value with proof-carrying fields: its AVal model checks no
 * constructor argument, so the value could break the invariant that typed `match` binders assume.
 */
/** @param {readonly unknown[]} defuns @param {unknown} tsigs @param {unknown} tenv @returns {[boolean, unknown]} */
function xalT14CheckUntypedCtors(defuns, tsigs, tenv) {
  const ctors = xalT14ProofCtorNames(tenv, defuns);
  const names0 = xalT14WithWrites(ctors, ctors);
  const names = (
    al_truthy(xalT18HasRefinedTypesP(defuns, xalTenvRmap(tenv)))
      ? mapPut(mapPut(mapPut(names0, sym("vec-set"), true), sym("put"), true), sym("map-put"), true)
      : names0
  );
  if ((al_len(names) === 0n)) {
    return xalT14CheckTypedProofSigs(defuns, tsigs, tenv);
  } else {
    return xalLetOk(
      (_u(xalT14UntypedCtorLoop(defuns, tsigs, names)))(),
      xalT14CheckTypedProofSigs(defuns, tsigs, tenv)
    );
  }
}

/**
 * Rejects a function whose return type carries a stored proof but whose typed model could not be extracted: its AVal
 * companion would build such a value unchecked while callers' theorems still assume the proof.
 */
// local
/** @param {readonly unknown[]} defuns @param {unknown} tsigs @param {unknown} tenv @returns {[boolean, unknown]} */
function xalT14CheckTypedProofSigs(defuns, tsigs, tenv) {
  if ((defuns === null)) {
    return cons(true, null);
  } else if ((tsigs.has(al_at(head(defuns), 0n)) ||
    (!(al_truthy(xalT14TypeProofP([al_at(head(defuns), 4n)], new Map(), tenv)))))) {
    return xalT14CheckTypedProofSigs(tail(defuns), tsigs, tenv);
  } else {
    return cons(
      null,
      ("Lean verify error: function '" + al_str(al_at(head(defuns), 0n)) + "' returns a type carrying a refined" + " ADT payload but no typed Lean model could be extracted for its body; it fails closed" + " instead of building that payload unchecked")
    );
  }
}

/** Scans each untyped function body for a proof-carrying constructor used as a value. */
// local
/** @param {readonly unknown[]} defuns @param {unknown} tsigs @param {ReadonlyMap<unknown, boolean>} names @returns {[boolean, unknown]} */
function xalT14UntypedCtorLoop(defuns, tsigs, names) {
  if ((defuns === null)) {
    return cons(true, null);
  } else if (tsigs.has(al_at(head(defuns), 0n))) {
    return xalT14UntypedCtorLoop(tail(defuns), tsigs, names);
  } else {
    const hit = xalT14FindMention(al_at(head(defuns), 2n), names);
    if ((hit === null)) {
      return xalT14UntypedCtorLoop(tail(defuns), tsigs, names);
    } else {
      return cons(
        null,
        ("Lean verify error: untyped function '" + al_str(al_at(head(defuns), 0n)) + "' uses '" + al_str(hit) + "', which builds or rewrites a value whose fields carry a refinement the Lean model" + " assumes; add type annotations so its constructor arguments are proved")
      );
    }
  }
}

