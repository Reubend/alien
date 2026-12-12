// [Alien pure view (ts) | 173 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Recognize any one-argument (quote X) form in type position so a non-symbol datum such as '3 or '(a b) is
 * diagnosed as a bad singleton symbol type instead of falling through to the generic invalid-type message.
 * Wave-T12 resource bounds. A closed symbol union is sorted by insertion and a refinement's predicates each
 * become a contract clause, so both are quadratic in the pipeline downstream: cap them so a pathological
 * annotation fails closed with a clear message instead of running the verifier out of time.
 */
export function xanT12MaxUnionArms(): unknown {
  return 512n;
}

/**
 * Longest chain of refinement aliases that may be closed over, matching the depth cap alien-lean and
 * alien-opt already apply to alias chains.
 */
export function xanT12MaxRefDepth(): unknown {
  return 32n;
}

/** Most predicates one refinement may declare, each of which becomes its own implicit contract clause. */
export function xanT12MaxRefPreds(): unknown {
  return 64n;
}

export function xanT12QuotedP(x: unknown): unknown {
  return (
    pairp(x)
      ? (
        al_truthy(xanProperListP(x))
          ? (al_eq(head(x), sym("quote")) && al_bool((xanProperListLen(tail(x)) === 1n)))
          : null
      )
      : null
  );
}

/**
 * A singleton symbol literal type 'ok: a quoted real symbol with a non-empty name, never nil, t, a list, a
 * string or a number, matching the Wave-T12 grammar lock.
 */
export function xanT12SymlitP(x: unknown): unknown {
  return (
    al_truthy(xanT12QuotedP(x))
      ? (al_truthy(xanNameSymP(head(tail(x)))) ? al_bool((al_len(al_str(head(tail(x)))) > 0n)) : null)
      : null
  );
}

/** Member name of a singleton symbol literal type, case-folded exactly as the reader interns symbols. */
export function xanT12SymlitName(x: unknown): unknown {
  return stringDowncase(al_str(head(tail(x))));
}

/** True when at least one arm of a union is a quoted form, which switches the union onto the singleton-symbol path. */
export function xanT12AnyQuotedP(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xanT12QuotedP(head(xs)))) {
    return true;
  } else {
    return xanT12AnyQuotedP(tail(xs));
  }
}

/** True when every quoted arm of a union is a well-formed singleton symbol literal; non-quoted arms pass through. */
export function xanT12QuotedArmsOkP(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return true;
  } else if ((al_truthy(xanT12QuotedP(head(xs))) && (!al_truthy(xanT12SymlitP(head(xs)))))) {
    return null;
  } else {
    return xanT12QuotedArmsOkP(tail(xs));
  }
}

/**
 * Collect the sorted de-duplicated member names of a type's singleton symbol arms, failing closed on a repeat so
 * a union can never silently drop an arm.
 */
export function xanT12SymlitNames(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(true, acc);
  } else if ((xanProperListLen(acc) > xanT12MaxUnionArms())) {
    return cons(null, ("Singleton symbol union exceeds the " + al_str(xanT12MaxUnionArms()) + " arm cap"));
  } else if ((!al_truthy(xanT12SymlitP(head(xs))))) {
    return xanT12SymlitNames(tail(xs), acc);
  } else {
    const nm = xanT12SymlitName(head(xs));
    if (al_truthy(member(nm, acc))) {
      return cons(null, ("Duplicate singleton symbol union arm '" + nm + "'"));
    } else {
      return xanT12SymlitNames(tail(xs), xanInsertStrSorted(nm, acc));
    }
  }
}

/** Drop the singleton symbol arms of a union so the pre-existing ordinary member validator sees only ordinary types. */
export function xanT12DropQuoted(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xanT12DropQuoted(tail(xs), (al_truthy(xanT12QuotedP(head(xs))) ? acc : cons(head(xs), acc)));
  }
}

/**
 * Gate the singleton symbol arms of a (or ...) type: every quoted arm must be a real symbol literal, the arms
 * must be pairwise distinct, and they are only admitted where the caller discharges the membership fact
 * (parameter, return, field and alias positions, never nested inside a container).
 */
export function xanT12OrSymlitsOkP(xs: unknown, allowSymlit: unknown): unknown {
  if ((!al_truthy(xanT12AnyQuotedP(xs)))) {
    return true;
  } else {
    return (
      (!(allowSymlit === null))
        ? (
          al_truthy(xanT12QuotedArmsOkP(xs))
            ? al_bool((!(head(xanT12SymlitNames(xs, null)) === null)))
            : null
        )
        : null
    );
  }
}

/**
 * True for a type expression that is exactly a CLOSED singleton symbol union: 'ok, or an (or ...) whose arms are
 * all singleton symbol literals. Only a closed union carries a membership fact and drives case exhaustiveness.
 */
export function xanT12ClosedSymsetTypeP(ty: unknown): unknown {
  if (al_truthy(xanT12SymlitP(ty))) {
    return true;
  } else if ((pairp(ty) &&
    al_truthy(xanProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_equal(stringDowncase(al_str(head(ty))), "or") &&
    (xanProperListLen(tail(ty)) >= 2n))) {
    return (
      al_truthy(xanT12QuotedArmsOkP(tail(ty)))
        ? (
          al_bool((xanT12DropQuoted(tail(ty), null) === null)) &&
          al_bool((!(head(xanT12SymlitNames(tail(ty), null)) === null)))
        )
        : null
    );
  } else {
    return null;
  }
}

/** Sorted de-duplicated member names of a closed singleton symbol type, or nil when the type is not one. */
export function xanT12ClosedSymsetNames(ty: unknown): unknown {
  if (al_truthy(xanT12SymlitP(ty))) {
    return [xanT12SymlitName(ty)];
  } else if (al_truthy(xanT12ClosedSymsetTypeP(ty))) {
    const r = xanT12SymlitNames(tail(ty), null);
    if ((head(r) === null)) {
      return null;
    } else {
      return tail(r);
    }
  } else {
    return null;
  }
}

/** Build the internal singleton-symbol-union kind from an already sorted de-duplicated member-name list. */
export function xanT12SymsetKind(names: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    return cons(sym("symset"), names);
  }
}

/** True for a singleton-symbol-union semantic kind: declared `(symset "a" ...)` or inferred/narrowed `(symset-inf "a" ...)`. */
export function xanT12SymsetKP(k: unknown): unknown {
  return (
    pairp(k) &&
    (
      (al_eq(head(k), sym("symset")) || al_eq(head(k), sym("symset-inf"))) &&
      (pairp(tail(k)) && stringp(head(tail(k))))
    )
  );
}

/** True when a singleton-symbol-union kind comes from inference or flow narrowing rather than a declared annotation. */
export function xanT12SymsetInfP(k: unknown): unknown {
  return (pairp(k) && (al_eq(head(k), sym("symset-inf")) && (pairp(tail(k)) && stringp(head(tail(k))))));
}

/**
 * A singleton-symbol-union value is exactly a symbol at runtime, so every runtime value-shape query views one as
 * a plain sym; the closed membership refinement rides on the implicit requires fact, never on the runtime shape.
 */
export function xanT12SymView(k: unknown): unknown {
  if (al_truthy(xanT12SymsetKP(k))) {
    return sym("sym");
  } else {
    return k;
  }
}

/**
 * Semantic kind of a quoted symbol literal VALUE: an inferred singleton set holding that symbol, so a literal
 * flows into a declared singleton or closed-union type while staying open under a catch-all `case`.
 */
export function xanT12SymLitKind(qv: unknown): unknown {
  if (al_truthy(xanNameSymP(qv))) {
    return cons(sym("symset-inf"), [stringDowncase(al_str(qv))]);
  } else {
    return sym("sym");
  }
}

/**
 * True when every member of one sorted name list also appears in the other, the only direction along which a
 * singleton symbol union flows into another.
 */
export function xanT12NamesSubsetP(as: unknown, bs: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (al_truthy(member(head(as), bs))) {
    return xanT12NamesSubsetP(tail(as), bs);
  } else {
    return null;
  }
}

/** Collect the member names of every symset kind in a flattened union member list, merged and sorted. */
export function xanT12CollectSymsetNames(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (al_truthy(xanT12SymsetKP(head(ks)))) {
    return xanT12CollectSymsetNames(tail(ks), xanT12MergeNames(tail(head(ks)), acc));
  } else {
    return xanT12CollectSymsetNames(tail(ks), acc);
  }
}

/** Fold one sorted name list into another, keeping the result sorted and de-duplicated. */
export function xanT12MergeNames(ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return acc;
  } else {
    return xanT12MergeNames(tail(ns), xanInsertStrSorted(head(ns), acc));
  }
}

/** Drop every symset member from a flattened union member list, preserving the order of the ordinary members. */
export function xanT12DropSymsets(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xanT12DropSymsets(tail(ks), (al_truthy(xanT12SymsetKP(head(ks))) ? acc : cons(head(ks), acc)));
  }
}

/**
 * Merge every singleton-symbol member of a flattened union into ONE symset kind, so a closed union collapses to a
 * single symset and a mixed union such as (or 'ok str) keeps exactly one symset member beside its ordinary ones.
 */
export function xanT12MergeSymsets(ks: unknown): unknown {
  const names = xanT12CollectSymsetNames(ks, null);
  if ((names === null)) {
    return ks;
  } else {
    return cons(cons(sym("symset"), names), xanT12DropSymsets(ks, null));
  }
}

/** Build the eq test one union arm contributes to a subject's membership fact. */
export function xanT12SymEq(subj: unknown, nm: unknown): unknown {
  return [sym("eq"), subj, [sym("quote"), stringToSymbol(nm)]];
}

/** Build the per-arm eq tests of a closed union's membership fact, in sorted member order. */
export function xanT12SymEqs(subj: unknown, names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xanT12SymEqs(subj, tail(names), cons(xanT12SymEq(subj, head(names)), acc));
  }
}

/**
 * Build the membership fact a closed singleton symbol type asserts about a subject term: a single eq test, or the
 * disjunction of the eq tests of the union's arms. This is the whole proof content of feature #4.
 */
export function xanT12SymsetFact(subj: unknown, names: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if ((tail(names) === null)) {
    return xanT12SymEq(subj, head(names));
  } else {
    return cons(sym("or"), xanT12SymEqs(subj, names, null));
  }
}

/** Membership fact contributed by one declared type when it is a closed singleton symbol type, else nil. */
export function xanT12SymsetTypeFact(ty: unknown, subj: unknown): unknown {
  const ns = xanT12ClosedSymsetNames(ty);
  if ((ns === null)) {
    return null;
  } else {
    return xanT12SymsetFact(subj, ns);
  }
}

/**
 * Collect, in parameter order, the membership facts a pure function's singleton symbol parameter types assume,
 * mirroring the literal length index: the entry guard establishes them, so assuming them is sound.
 */
export function xanT12SymsetParamFacts(names: unknown, types: unknown, acc: unknown): unknown {
  if (((names === null) || (types === null))) {
    return reverse(acc);
  } else {
    const f = xanT12SymsetTypeFact(head(types), head(names));
    return xanT12SymsetParamFacts(tail(names), tail(types), ((f === null) ? acc : cons(f, acc)));
  }
}

/**
 * Build the membership obligation a singleton symbol return type adds, so the result is PROVEN to be a member of
 * the declared union rather than assumed.
 */
export function xanT12SymsetRetEns(ty: unknown): unknown {
  const f = xanT12SymsetTypeFact(ty, sym("result"));
  if ((f === null)) {
    return null;
  } else {
    return [f];
  }
}

/** True for a case clause head that is the catch-all marker t or else, which always satisfies coverage. */
export function xanT12CaseDefaultP(keys: unknown): unknown {
  return (al_eq(keys, sym("else")) || al_eq(keys, true));
}

/** Normalize one case clause head into its list of literal key datums, matching the reader's key-list form. */
export function xanT12CaseKeyList(keys: unknown): unknown {
  if (pairp(keys)) {
    return keys;
  } else if ((keys === null)) {
    return null;
  } else {
    return [keys];
  }
}

/** True when any clause of a case is the t/else catch-all. */
export function xanT12CaseHasDefaultP(cls: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else if ((pairp(head(cls)) && al_truthy(xanT12CaseDefaultP(head(head(cls)))))) {
    return true;
  } else {
    return xanT12CaseHasDefaultP(tail(cls));
  }
}

/**
 * Reject every case key that can never match a symbol-kinded scrutinee. A quoted key is the two-element LIST
 * (quote s) at runtime (case keys are unevaluated datums), so it never equals a symbol: it is named explicitly so
 * the author writes the bare key instead of getting a vacuously unreachable arm.
 */
export function xanT12CaseCheckKeys(ks: unknown, names: unknown): unknown {
  if ((!pairp(ks))) {
    return cons(true, null);
  } else if (al_truthy(xanT12QuotedP(head(ks)))) {
    return cons(
      null,
      ("Quoted-symbol case key " + al_str(head(ks)) + " can never match a symbol scrutinee (case keys are literal datums, so it is the list (quote " + al_str(head(tail(head(ks)))) + ")); write the bare key (" + al_str(head(tail(head(ks)))) + " ...)")
    );
  } else if ((!symbolp(head(ks)))) {
    return cons(null, ("Case key " + al_str(head(ks)) + " can never match a symbol scrutinee"));
  } else if (((!(names === null)) && (!(al_truthy(member(stringDowncase(al_str(head(ks))), names)))))) {
    return cons(
      null,
      ("Unreachable case arm: key '" + al_str(head(ks)) + "' is not a member of the closed symbol union of the scrutinee")
    );
  } else {
    return xanT12CaseCheckKeys(tail(ks), names);
  }
}

/** Validate every non-default clause of a case over a symbol-kinded scrutinee and accumulate the covered members. */
export function xanT12CaseScanClauses(cls: unknown, names: unknown, cov: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, cov);
  } else {
    const cl = head(cls);
    if (((!pairp(cl)) || al_truthy(xanT12CaseDefaultP(head(cl))))) {
      return xanT12CaseScanClauses(tail(cls), names, cov);
    } else {
      return xanLetOk(
        (_k(xanT12CaseCheckKeys(xanT12CaseKeyList(head(cl)), names)))(),
        xanT12CaseScanClauses(tail(cls), names, xanT12CaseAddCov(xanT12CaseKeyList(head(cl)), cov))
      );
    }
  }
}

/** Record the union members one clause's key list covers. */
export function xanT12CaseAddCov(ks: unknown, cov: unknown): unknown {
  if ((!pairp(ks))) {
    return cov;
  } else {
    return xanT12CaseAddCov(tail(ks), (symbolp(head(ks)) ? cons(stringDowncase(al_str(head(ks))), cov) : cov));
  }
}

/** Name the first member of a closed union no arm covers, or nil when the case is exhaustive. */
export function xanT12CaseMissing(names: unknown, cov: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if (al_truthy(member(head(names), cov))) {
    return xanT12CaseMissing(tail(names), cov);
  } else {
    return head(names);
  }
}

/**
 * Enforce feature #4's case rules on a scrutinee of symbol kind: declared 2+ member unions keep the
 * unreachable-arm check even under a `t`/`else` catch-all, while inferred/narrowed unions (`symset-inf`) and
 * lone singletons stay open under a catch-all (still rejecting quoted keys and enforcing coverage without one).
 */
export function xanT12CaseSymsetCheck(cls: unknown, sk: unknown): unknown {
  const k = xanStripUtd(sk);
  if (al_truthy(xanT12SymsetKP(k))) {
    const hasdef = xanT12CaseHasDefaultP(cls);
    const isopen = (al_truthy(hasdef) ? al_or(xanT12SymsetInfP(k), () => al_bool((!pairp(tail(tail(k)))))) : null);
    const chkNames = (al_truthy(isopen) ? null : tail(k));
    return xanLetOk(
      (cv(xanT12CaseScanClauses(cls, chkNames, null)))(),
      (() => {
        const miss = (al_truthy(hasdef) ? null : xanT12CaseMissing(tail(k), cv));
        if ((miss === null)) {
          return cons(true, null);
        } else {
          return cons(
            null,
            ("Non-exhaustive case over closed symbol union: no arm covers '" + miss + "' and there is no t/else arm")
          );
        }
      })()
    );
  } else if (al_eq(k, sym("sym"))) {
    return xanT12CaseScanClauses(cls, null, null);
  } else {
    return cons(true, null);
  }
}

/** Drop one symbol name from a sorted symset member list, used by false-branch `(eq x 'nm)` narrowing. */
export function xanT12DropSymName(ms: unknown, nm: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else if (al_equal(head(ms), nm)) {
    return xanT12DropSymName(tail(ms), nm, acc);
  } else {
    return xanT12DropSymName(tail(ms), nm, cons(head(ms), acc));
  }
}

/** Narrow one symbol-kinded variable binding under `(eq v 'nm)` / `(equal v 'nm)` and branch polarity. */
export function xanT12NarrowSymKind(k: unknown, nm: unknown, polarity: unknown): unknown {
  const utd = xanUtdP(k);
  const bk = xanStripUtd(k);
  const isopt = (pairp(bk) && al_eq(head(bk), sym("opt")));
  const in_ = (al_truthy(isopt) ? tail(bk) : bk);
  if (al_truthy(xanT12SymsetKP(in_))) {
    const ms = tail(in_);
    if (al_truthy(polarity)) {
      if (al_truthy(member(nm, ms))) {
        const nk = [sym("symset-inf"), nm];
        if (al_truthy(utd)) {
          return cons(sym("utd"), nk);
        } else {
          return nk;
        }
      } else {
        return k;
      }
    } else {
      const rest = xanT12DropSymName(ms, nm, null);
      if ((rest === null)) {
        return k;
      } else {
        const nk0 = cons(sym("symset-inf"), rest);
        const nk1 = (al_truthy(isopt) ? cons(sym("opt"), nk0) : nk0);
        if (al_truthy(utd)) {
          return cons(sym("utd"), nk1);
        } else {
          return nk1;
        }
      }
    }
  } else if ((al_truthy(polarity) && al_eq(in_, sym("sym")))) {
    const nk = [sym("symset-inf"), nm];
    if (al_truthy(utd)) {
      return cons(sym("utd"), nk);
    } else {
      return nk;
    }
  } else {
    return k;
  }
}

/** Narrow a local variable in `(env . state)` pairs through an `(eq v 's)` / `(equal 's v)` test. */
export function xanT12NarrowSymEqEsts(a: unknown, b: unknown, polarity: unknown, ests: unknown, acc: unknown): unknown {
  const v = ((symbolp(a) && al_truthy(xanT12SymlitP(b))) ? a : ((symbolp(b) && al_truthy(xanT12SymlitP(a))) ? b : null));
  const nm = ((symbolp(a) && al_truthy(xanT12SymlitP(b))) ? xanT12SymlitName(b) : ((symbolp(b) && al_truthy(xanT12SymlitP(a))) ? xanT12SymlitName(a) : null));
  if (((v === null) || (nm === null))) {
    return ests;
  } else {
    return xanT12NarrowSymEqLoop(v, nm, polarity, ests, acc);
  }
}

/** Worker rewriting `v`'s kind in each `(env . state)` pair. */
export function xanT12NarrowSymEqLoop(v: unknown, nm: unknown, polarity: unknown, ests: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return reverse(acc);
  } else {
    const es = head(ests);
    const env = head(es);
    const st = tail(es);
    if ((!env.has(v))) {
      return xanT12NarrowSymEqLoop(v, nm, polarity, tail(ests), cons(es, acc));
    } else {
      const bk = (env.get(v) ?? null);
      const nk = xanT12NarrowSymKind(tail(bk), nm, polarity);
      return xanT12NarrowSymEqLoop(v, nm, polarity, tail(ests), cons(cons(mapPut(env, v, cons(head(bk), nk)), st), acc));
    }
  }
}

/**
 * Every implicit entry assumption a pure function's parameter types contribute, in declaration order: the
 * Wave-T9B literal length indexes first, then the Wave-T12 singleton symbol memberships.
 */
export function xanT12ImplicitParamFacts(names: unknown, types: unknown): unknown {
  return xanAppendFast(xanTylenParamFacts(names, types, null), xanT12SymsetParamFacts(names, types, null));
}

/** Every implicit return obligation a function's return type contributes, so each is PROVEN, never assumed. */
export function xanT12ImplicitRetEns(ty: unknown): unknown {
  return xanAppendFast(xanTylenRetEns(ty), xanT12SymsetRetEns(ty));
}

/**
 * Term kinds the kernel compares structurally must never distinguish a closed singleton symbol union or refined
 * ADT type argument from the runtime kind it refines: the refinement lives in path hypotheses, never in a term's
 * runtime kind, so refined and unrefined values stay congruent in the SMT term table.
 */
export function xanT12TermKindView(k: unknown): unknown {
  if (al_truthy(xanT12SymsetKP(k))) {
    return sym("sym");
  } else if (al_truthy(xanT12RefKP(k))) {
    return xanT12TermKindView(head(tail(k)));
  } else if ((!pairp(k))) {
    return k;
  } else {
    return cons(xanT12TermKindView(head(k)), xanT12TermKindView(tail(k)));
  }
}

/**
 * A length slot the verifier admits in a validated type: today's literal index, or a Wave-T12 length VARIABLE
 * bound by the enclosing generic def/def- header. A free symbol is rejected, so no length is ever unanchored.
 */
export function xanT12TylenSlotP(x: unknown, tpSet: unknown): unknown {
  return al_or(
    xanTylenLitP(x),
    () => al_or(
      (al_truthy(xanNameSymP(x)) ? (al_bool((!(tpSet === null))) && al_bool(tpSet.has(x))) : null),
      () => xanT21cLinSlotP(x, tpSet)
    )
  );
}

/**
 * Length slot as seen when canonicalizing an ALREADY VALIDATED type into a kind, where the binding scope is no
 * longer available: the length never enters the kind, so admitting any bound name here loses nothing.
 */
export function xanT12TylenSlotKP(x: unknown): unknown {
  return al_or(xanTylenLitP(x), () => al_or(xanNameSymP(x), () => xanT21cLinShapeP(x)));
}

/** The top-level length index expression of a length-indexed vector type, or nil when the type carries none. */
export function xanT12TylenIndex(ty: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty))))) {
    return null;
  } else {
    const bs = xanUnbangTypeStr(head(ty));
    const n = xanProperListLen(tail(ty));
    if ((al_equal(bs, "vec") && (n === 2n))) {
      return nth(2n, ty);
    } else if ((al_truthy(xanPackedVecBaseP(bs)) && (n === 1n))) {
      return head(tail(ty));
    } else {
      return null;
    }
  }
}

/**
 * True when a type's top-level length index is a literal, which keeps today's exact Wave-T9B behaviour and
 * today's exact error messages (including the hard float-lane rejection).
 */
export function xanT12TylenLiteralIndexP(ty: unknown): unknown {
  return xanTylenLitP(xanT12TylenIndex(ty));
}

/** The length VARIABLE a type's top-level index names, or nil when the index is literal, absent or unbound. */
export function xanT12TylenVar(ty: unknown, tpSet: unknown): unknown {
  const ix = xanT12TylenIndex(ty);
  if ((al_truthy(xanNameSymP(ix)) && (!(tpSet === null)) && tpSet.has(ix))) {
    return ix;
  } else {
    return null;
  }
}

/** The length builtin modelling a length-indexed type's base, or nil for the unmodelled float lanes. */
export function xanT12TylenOp(ty: unknown): unknown {
  if ((pairp(ty) && symbolp(head(ty)))) {
    return xanTylenLenOp(xanUnbangTypeStr(head(ty)));
  } else {
    return null;
  }
}

/**
 * Drop the top-level length index from a type so the remaining positions can be scanned for ordinary type
 * parameter uses; this is how a header symbol used as BOTH a length and an element type is caught.
 */
export function xanT12StripLenIndex(ty: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty))))) {
    return ty;
  } else {
    const bs = xanUnbangTypeStr(head(ty));
    const n = xanProperListLen(tail(ty));
    if ((al_equal(bs, "vec") && (n === 2n))) {
      return [head(ty), head(tail(ty))];
    } else if ((al_truthy(xanPackedVecBaseP(bs)) && (n === 1n))) {
      return [head(ty)];
    } else {
      return ty;
    }
  }
}

/** Collect every bound type parameter a type expression mentions, with an explicit stack so deep types are safe. */
export function xanT12TvarsLoop(stk: unknown, tps: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((symbolp(e) && (!(member(e, tps) === null)))) {
      return xanT12TvarsLoop(rem, tps, cons(e, acc));
    } else if (pairp(e)) {
      return xanT12TvarsLoop(cons(head(e), cons(tail(e), rem)), tps, acc);
    } else {
      return xanT12TvarsLoop(rem, tps, acc);
    }
  }
}

/** Collect the type parameters a signature uses in ordinary (non length-slot) positions. */
export function xanT12ElemTvars(tys: unknown, tps: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return acc;
  } else {
    return xanT12ElemTvars(tail(tys), tps, xanT12TvarsLoop([xanT12StripLenIndex(head(tys))], tps, acc));
  }
}

/**
 * Name the first header parameter used BOTH as a vector length index and as an ordinary type parameter, which
 * the Wave-T12 grammar forbids outright, or nil when the signature is clean.
 */
export function xanT12VlenTvarConflict(tys: unknown, tps: unknown, tpSet: unknown): unknown {
  return xanT12FirstMember(xanT12LenTvars(tys, tpSet, null), xanT12ElemTvars(tys, tps, null));
}

/** Collect the type parameters a signature uses as top-level vector length indexes. */
export function xanT12LenTvars(tys: unknown, tpSet: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return acc;
  } else {
    return xanT12LenTvars(tail(tys), tpSet, xanT21cTypeLenVars(head(tys), tpSet, acc));
  }
}

/** First element of one list that also occurs in the other, or nil when the two are disjoint. */
export function xanT12FirstMember(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((!(member(head(xs), ys) === null))) {
    return head(xs);
  } else {
    return xanT12FirstMember(tail(xs), ys);
  }
}

/**
 * Collect, in declaration order, the (name . len-op) pairs of the parameters a length variable indexes on a base
 * whose length the verifier models; float lanes are skipped because no fact about them could ever be discharged.
 */
export function xanT12VlenAnchors(names: unknown, types: unknown, nv: unknown, tpSet: unknown, acc: unknown): unknown {
  if (((names === null) || (types === null))) {
    return reverse(acc);
  } else {
    const v = xanT12TylenVar(head(types), tpSet);
    const op = xanT12TylenOp(head(types));
    return xanT12VlenAnchors(tail(names), tail(types), nv, tpSet, (((!(v === null)) && al_eq(v, nv) && (!(op === null))) ? cons(cons(head(names), op), acc) : acc));
  }
}

/**
 * Build the entry length-equality preconditions one length variable contributes: every later indexed parameter
 * must have the same modelled length as the anchor. Only the RELATION is assumed, never an absolute length,
 * which is exactly what the compiler's runtime entry guard establishes.
 */
export function xanT12VlenEqs(anchor: unknown, rest: unknown, acc: unknown): unknown {
  if ((rest === null)) {
    return reverse(acc);
  } else {
    return xanT12VlenEqs(anchor, tail(rest), cons([sym("="), [tail(head(rest)), head(head(rest))], [tail(anchor), head(anchor)]], acc));
  }
}

/**
 * Build the implicit requires and ensures one length variable of a signature contributes, failing closed when the
 * variable reaches the return type with no modelled anchor parameter to discharge it against.
 */
export function xanT12VlenOne(names: unknown, types: unknown, retTy: unknown, nv: unknown, tpSet: unknown, ctx: unknown): unknown {
  const anchors = xanT12VlenAnchors(names, types, nv, tpSet, null);
  const retV = xanT12TylenVar(retTy, tpSet);
  const retOp = xanT12TylenOp(retTy);
  const retHas = (al_bool((!(retV === null))) && al_eq(retV, nv));
  if ((al_truthy(retHas) && (anchors === null))) {
    return cons(
      null,
      ("Length variable '" + al_str(nv) + "' appears in the return type of " + ctx + " with no modelled anchor parameter to discharge it")
    );
  } else if ((al_truthy(retHas) && (retOp === null))) {
    return cons(
      null,
      ("Length variable '" + al_str(nv) + "' appears in the return type of " + ctx + " on an unmodelled float lane, where no length obligation can be discharged")
    );
  } else {
    return cons(
      true,
      cons(
        xanT12VlenEqs(head(anchors), tail(anchors), null),
        (
          (al_truthy(retHas) && (!(retOp === null)))
            ? [[sym("="), [retOp, sym("result")], [tail(head(anchors)), head(head(anchors))]]]
            : null
        )
      )
    );
  }
}

/** Fold the implicit length contracts of every length variable of a signature into one (requires . ensures) pair. */
export function xanT12VlenFold(names: unknown, types: unknown, retTy: unknown, tps: unknown, tpSet: unknown, ctx: unknown, reqs: unknown, ens: unknown): unknown {
  if ((tps === null)) {
    return cons(true, cons(reverse(reqs), reverse(ens)));
  } else {
    return xanLetOk(
      (r(xanT12VlenOne(names, types, retTy, head(tps), tpSet, ctx)))(),
      xanT12VlenFold(names, types, retTy, tail(tps), tpSet, ctx, xanRevAppend(head(r), reqs), xanRevAppend(tail(r), ens))
    );
  }
}

/**
 * Whole-signature entry point for feature #5: reject a header symbol used as both a length index and an element
 * type, then return the implicit length preconditions and the implicit length return obligation.
 */
export function xanT12VlenSigFacts(names: unknown, types: unknown, retTy: unknown, tps: unknown, ctx: unknown): unknown {
  if (al_truthy(xanT21cSigHasCompoundP(types, retTy))) {
    return xanT21cVlenSigFacts(names, types, retTy, tps, xanModBindSyms(tps, new Map()), ctx);
  } else if ((tps === null)) {
    return cons(true, cons(null, null));
  } else {
    const tpSet = xanModBindSyms(tps, new Map());
    const allTys = ((retTy === null) ? types : append(types, [retTy]));
    const bad = xanT12VlenTvarConflict(allTys, tps, tpSet);
    if ((!(bad === null))) {
      return cons(
        null,
        ("Type parameter '" + al_str(bad) + "' of " + ctx + " is used as both a vector length index and an element type")
      );
    } else {
      return xanT12VlenFold(names, types, retTy, tps, tpSet, ctx, null, null);
    }
  }
}

/**
 * Bind every length-only type parameter of a callee to a placeholder kind so signature instantiation resolves
 * each formal: a length carries no value kind, and its agreement is enforced by the implicit entry precondition
 * plus the static call-site length check, never by kind inference.
 */
export function xanT12BindLengthTps(ptypes: unknown, retTy: unknown, tps: unknown, bind: unknown): unknown {
  const tpSet = xanModBindSyms(tps, new Map());
  return xanT12BindLenLoop(xanT12LenTvars(((retTy === null) ? ptypes : append(ptypes, [retTy])), tpSet, null), bind);
}

/** Seed one placeholder binding per length variable that unification left unconstrained. */
export function xanT12BindLenLoop(lvs: unknown, bind: unknown): unknown {
  if ((lvs === null)) {
    return bind;
  } else {
    return xanT12BindLenLoop(tail(lvs), (bind.has(head(lvs)) ? bind : mapPut(bind, head(lvs), sym("int"))));
  }
}

/**
 * Static length descriptor of one caller parameter: a literal length taken from its declared type, or a rigid
 * length variable the caller's own header binds. Anything else stays UNKNOWN and is simply left to the ordinary
 * proof obligation, so an unknown never makes a call pass vacuously.
 */
export function xanT12CallerDescrs(names: unknown, types: unknown, tpSet: unknown, acc: unknown): unknown {
  if (((names === null) || (types === null))) {
    return acc;
  } else {
    const ix = xanT12TylenIndex(head(types));
    const d = (al_truthy(xanTylenLitP(ix)) ? cons(sym("lit"), ix) : ((al_truthy(xanNameSymP(ix)) && (!(tpSet === null)) && tpSet.has(ix)) ? cons(sym("rigid"), ix) : null));
    return xanT12CallerDescrs(tail(names), tail(types), tpSet, ((d === null) ? acc : mapPut(acc, head(names), d)));
  }
}

/** Render a static length descriptor for a call-site mismatch message. */
export function xanT12DescrStr(d: unknown): unknown {
  if (al_eq(head(d), sym("lit"))) {
    return al_str(tail(d));
  } else {
    return ("rigid " + al_str(tail(d)));
  }
}

/** Collect the known static descriptors a call site binds to one callee length variable, in argument order. */
export function xanT12CallDescrs(ptypes: unknown, args: unknown, nv: unknown, tpSet: unknown, denv: unknown, acc: unknown): unknown {
  if (((ptypes === null) || (args === null))) {
    return reverse(acc);
  } else {
    const v = xanT12TylenVar(head(ptypes), tpSet);
    const d = (
      (symbolp(head(args)) && (!(denv === null)) && denv.has(head(args)))
        ? (denv.get(head(args)) ?? null)
        : null
    );
    return xanT12CallDescrs(tail(ptypes), tail(args), nv, tpSet, denv, (((!(v === null)) && al_eq(v, nv) && (!(d === null))) ? cons(d, acc) : acc));
  }
}

/**
 * Reject a call that would instantiate one length variable two different ways; equality is transitive, so
 * comparing consecutive descriptors is enough to force the whole list to agree.
 */
export function xanT12DescrsAgree(ds: unknown, nv: unknown, fname: unknown): unknown {
  if (((ds === null) || (tail(ds) === null))) {
    return cons(true, null);
  } else if (al_equal(head(ds), head(tail(ds)))) {
    return xanT12DescrsAgree(tail(ds), nv, fname);
  } else {
    return cons(
      null,
      ("Call to " + al_str(fname) + " instantiates length variable '" + al_str(nv) + "' two different ways: " + xanT12DescrStr(head(ds)) + " and " + xanT12DescrStr(head(tail(ds))))
    );
  }
}

/** Check every length variable one call instantiates. */
export function xanT12CallCheckTps(tps: unknown, ptypes: unknown, args: unknown, tpSet: unknown, denv: unknown, fname: unknown): unknown {
  if ((tps === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (_u(xanT12CallFloatCheck(head(tps), ptypes, args, tpSet, denv, fname)))(_r(xanT12DescrsAgree(xanT12CallDescrs(ptypes, args, head(tps), tpSet, denv, null), head(tps), fname))),
      xanT12CallCheckTps(tail(tps), ptypes, args, tpSet, denv, fname)
    );
  }
}

/**
 * Count, for one callee length variable, how many argument positions it binds, how many of those sit on a base
 * whose length the verifier models, and how many arguments have no statically known length descriptor.
 */
export function xanT12CallLaneStats(ptypes: unknown, args: unknown, nv: unknown, tpSet: unknown, denv: unknown, total: unknown, modelled: unknown, unknown: unknown): unknown {
  if (((ptypes === null) || (args === null))) {
    return [total, modelled, unknown];
  } else {
    const v = xanT12TylenVar(head(ptypes), tpSet);
    if (((v === null) || (!(al_eq(v, nv))))) {
      return xanT12CallLaneStats(tail(ptypes), tail(args), nv, tpSet, denv, total, modelled, unknown);
    } else {
      return xanT12CallLaneStats(tail(ptypes), tail(args), nv, tpSet, denv, al_wrap((total + 1n)), ((xanT12TylenOp(head(ptypes)) === null) ? modelled : al_wrap((modelled + 1n))), (
        (symbolp(head(args)) && (!(denv === null)) && denv.has(head(args)))
          ? unknown
          : al_wrap((unknown + 1n))
      ));
    }
  }
}

/**
 * A length variable carried ONLY by unmodelled float lanes contributes no implicit precondition, so no proof
 * obligation would catch a disagreement the static descriptors cannot see. Such a call therefore fails closed
 * unless every argument bound to that variable has a statically known length.
 */
export function xanT12CallFloatCheck(nv: unknown, ptypes: unknown, args: unknown, tpSet: unknown, denv: unknown, fname: unknown): unknown {
  const st = xanT12CallLaneStats(ptypes, args, nv, tpSet, denv, 0n, 0n, 0n);
  if (((al_at(st, 0n) >= 2n) && (al_at(st, 1n) === 0n) && (al_at(st, 2n) > 0n))) {
    return cons(
      null,
      ("Call to " + al_str(fname) + " binds length variable '" + al_str(nv) + "' only to unmodelled float lanes, where no length obligation exists, and cannot tell the" + " argument lengths apart statically")
    );
  } else {
    return cons(true, null);
  }
}

/** Last element of a non-empty proper list, which is a let binding's right-hand side under every spelling. */
export function xanT12LastOf(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xanT12LastOf(tail(xs));
  }
}

/** Right-hand sides of a let binding list, which are still scanned for calls under the OUTER environment. */
export function xanT12LetRhss(bnds: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return reverse(acc);
  } else {
    const b = head(bnds);
    return xanT12LetRhss(tail(bnds), (
      (pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) >= 2n))
        ? cons(xanT12LastOf(b), acc)
        : acc
    ));
  }
}

/**
 * Extend the call-site descriptor environment with let-bound aliases of a parameter, so renaming a vector
 * cannot hide a length disagreement from the static check. Every binding resolves against the OUTER
 * environment, which is exact for `let` and conservative (more UNKNOWN, never less) for `let*`.
 */
export function xanT12LetDenv(bnds: unknown, denv: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return acc;
  } else {
    const b = head(bnds);
    return xanT12LetDenv(tail(bnds), denv, (
      (pairp(b) &&
        al_truthy(xanProperListP(b)) &&
        (xanProperListLen(b) >= 2n) &&
        al_truthy(xanNameSymP(head(b))) &&
        symbolp(xanT12LastOf(b)) &&
        (!(denv === null)) &&
        denv.has(xanT12LastOf(b)))
        ? mapPut(acc, head(b), (denv.get(xanT12LastOf(b)) ?? null))
        : acc
    ));
  }
}

/** Check one call form against the callee's length variables. */
export function xanT12CheckOneCall(hd: unknown, args: unknown, fnmap: unknown, denv: unknown): unknown {
  const d = (fnmap.get(hd) ?? null);
  const tps = al_at(d, 10n);
  if ((tps === null)) {
    return cons(true, null);
  } else {
    return xanT12CallCheckTps(tps, al_at(d, 2n), args, xanModBindSyms(tps, new Map()), denv, hd);
  }
}

/**
 * Walk a caller's expressions for calls whose length variables the call site would instantiate two different
 * ways. Quoted data is skipped so a datum never looks like a call.
 */
export function xanT12WalkCalls(stk: unknown, fnmap: unknown, denv: unknown): unknown {
  if ((stk === null)) {
    return cons(true, null);
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (((!pairp(e)) || (!al_truthy(xanProperListP(e))))) {
      return xanT12WalkCalls(rem, fnmap, denv);
    } else if (al_eq(head(e), sym("quote"))) {
      return xanT12WalkCalls(rem, fnmap, denv);
    } else if ((symbolp(head(e)) &&
      (al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
      (xanProperListLen(e) >= 2n) &&
      al_truthy(xanProperListP(head(tail(e)))))) {
      return xanLetOk(
        (_r(xanT12WalkCalls(xanT12LetRhss(head(tail(e)), null), fnmap, denv)))(_b(xanT12WalkCalls(tail(tail(e)), fnmap, xanT12LetDenv(head(tail(e)), denv, denv)))),
        xanT12WalkCalls(rem, fnmap, denv)
      );
    } else if ((symbolp(head(e)) && (!(fnmap === null)) && fnmap.has(head(e)))) {
      return xanLetOk(
        (_c(xanT12CheckOneCall(head(e), tail(e), fnmap, denv)))(),
        xanT12WalkCalls(xanAppendFast(tail(e), rem), fnmap, denv)
      );
    } else {
      return xanT12WalkCalls(xanAppendFast(e, rem), fnmap, denv);
    }
  }
}

/** Program-wide entry point for the static call-site length-agreement rule of feature #5. */
export function xanT12CheckCallVlens(defuns: unknown, fnmap: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, null);
  } else {
    const d = head(defuns);
    const denv = xanT12CallerDescrs(al_at(d, 1n), al_at(d, 2n), xanModBindSyms(al_at(d, 10n), new Map()), new Map());
    return xanLetOk(
      (_b(xanT12WalkCalls(al_at(d, 9n), fnmap, denv)))(),
      xanT12CheckCallVlens(tail(defuns), fnmap)
    );
  }
}

/**
 * Type heads that build a container, function or union type: a refinement's Base is never one of them, so this
 * list is what keeps `(pair i64 (vec i64))` from being mistaken for `(Base binder pred)`.
 */
export function xanT12CtorHeadP(s: unknown): unknown {
  return (
    al_equal(s, "vec")
      ? true
      : (
        al_equal(s, "vector")
          ? true
          : (
            al_equal(s, "list")
              ? true
              : (
                al_equal(s, "pvec")
                  ? true
                  : (
                    al_equal(s, "map")
                      ? true
                      : (
                        al_equal(s, "pair")
                          ? true
                          : (
                            al_equal(s, "fn")
                              ? true
                              : (
                                al_equal(s, "function")
                                  ? true
                                  : (
                                    al_equal(s, "?")
                                      ? true
                                      : (
                                        al_equal(s, "or")
                                          ? true
                                          : (
                                            al_equal(s, "tuple")
                                              ? true
                                              : (
                                                al_equal(s, "values")
                                                  ? true
                                                  : (
                                                    al_equal(s, "future")
                                                      ? true
                                                      : (
                                                        al_equal(s, "pid")
                                                          ? true
                                                          : (
                                                            al_equal(s, "struct")
                                                              ? true
                                                              : (al_equal(s, "quote") ? true : (al_equal(s, "__xan_nom") ? true : xanPackedVecBaseP(s)))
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

/** True when every element of a list is a pair, which is what a refinement's predicate tail must be. */
export function xanT12AllPairsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!pairp(head(xs)))) {
    return null;
  } else {
    return xanT12AllPairsP(tail(xs));
  }
}

/**
 * Recognize the Wave-T12 refinement shape `(Base binder pred1 pred2 ...)`: a proper list of length >= 3 whose
 * head names an atomic or 0-arity type (never a container head and never a parameterized declared type), whose
 * second element is a fresh binder symbol, and whose tail is one or more predicate pairs.
 */
export function xanT12RefineShapeP(ty: unknown, tmap: unknown): unknown {
  return (
    pairp(ty)
      ? (
        al_truthy(xanProperListP(ty))
          ? (
            (xanProperListLen(ty) >= 3n)
              ? (
                symbolp(head(ty))
                  ? (
                    (!(head(ty) === null))
                      ? (
                        (!(al_eq(head(ty), true)))
                          ? (
                            (!al_truthy(xanSymBangP(head(ty))))
                              ? (
                                (!al_truthy(xanT12CtorHeadP(xanUnbangTypeStr(head(ty)))))
                                  ? (
                                    (!((!(tmap === null)) && tmap.has(head(ty)) && (xanTmapArity(tmap, head(ty)) > 0n)))
                                      ? (
                                        al_truthy(xanNameSymP(head(tail(ty))))
                                          ? (
                                            (!al_truthy(xanBuiltinTypeNameP(stringDowncase(al_str(head(tail(ty)))))))
                                              ? xanT12AllPairsP(tail(tail(ty)))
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
          )
          : null
      )
      : null
  );
}

/**
 * Validate and split one refined alias target into its base type, binder and predicate list, rejecting the
 * parameterized and zero-predicate forms the grammar lock excludes.
 */
export function xanT12SplitRefine(an: unknown, tps: unknown, ty: unknown, tmap: unknown, amap: unknown): unknown {
  const bad = xanT12PredFreeBad(tail(tail(ty)), head(tail(ty)));
  if ((!(tps === null))) {
    return cons(null, ("Refinement type alias '" + al_str(an) + "' cannot take type parameters"));
  } else if ((tail(tail(ty)) === null)) {
    return cons(null, ("Refinement type alias '" + al_str(an) + "' declares no predicate"));
  } else if ((xanProperListLen(tail(tail(ty))) > xanT12MaxRefPreds())) {
    return cons(
      null,
      ("Refinement type alias '" + al_str(an) + "' declares more than " + al_str(xanT12MaxRefPreds()) + " predicates")
    );
  } else if (al_truthy(xanT12BadBinderP(head(tail(ty)), tmap, amap, an))) {
    return cons(
      null,
      ("Refinement binder '" + al_str(head(tail(ty))) + "' of type alias '" + al_str(an) + "' shadows a declared type or a builtin operation")
    );
  } else if ((!(bad === null))) {
    return cons(
      null,
      ("Refinement type alias '" + al_str(an) + "' uses the free name '" + al_str(bad) + "' in its predicate; a refinement may only constrain its own binder '" + al_str(head(tail(ty))) + "'")
    );
  } else {
    return cons(true, [head(tail(ty)), tail(tail(ty)), head(ty)]);
  }
}

/**
 * Name the first symbol a predicate list uses as a VALUE (an argument position, never a call head, never inside
 * quoted data) other than its own binder or a name a predicate `let` binds (Wave-T21 Section 5.5, scope-aware via
 * the shared core). Such a name would mean different things at different use sites, so it is refused.
 */
export function xanT12PredFreeBad(stk: unknown, binder: unknown): unknown {
  return xanT21PredFree(stk, binder);
}

/**
 * Walk every alias target, splitting the refined ones out into a raw refinement map and rewriting their alias
 * entry to its plain base type, so the pre-existing alias normalizer, cycle detector and size cap still run.
 */
export function xanT12CollectRefines(anames: unknown, tmap: unknown, amap: unknown, rawmap: unknown): unknown {
  if ((anames === null)) {
    return cons(true, cons(rawmap, amap));
  } else {
    const an = head(anames);
    const arec = (amap.get(an) ?? null);
    const tps = al_at(arec, 0n);
    const tgt = al_at(arec, 1n);
    if ((!(al_truthy(xanT12RefineShapeP(tgt, tmap))))) {
      return xanT12CollectRefines(tail(anames), tmap, amap, rawmap);
    } else {
      return xanLetOk(
        (sp(xanT12SplitRefine(an, tps, tgt, tmap, amap)))(),
        xanT12CollectRefines(tail(anames), tmap, mapPut(amap, an, [tps, al_at(sp, 2n)]), mapPut(rawmap, an, sp))
      );
    }
  }
}

/**
 * A plain alias whose target is a bare refined alias must INHERIT that refinement, or the predicate would be
 * silently dropped: `(type A Port)` makes `A` an unprotected base type and `(type B (A q ...))` would then
 * conjoin only its own predicate. The synthetic record carries no predicate of its own and chains through its
 * base, so the closure in xan-t12-ref-close supplies the inherited ones.
 */
export function xanT12InheritOne(anames: unknown, amap: unknown, rawmap: unknown, changed: unknown): unknown {
  if ((anames === null)) {
    return cons(changed, rawmap);
  } else {
    const an = head(anames);
    const arec = (amap.get(an) ?? null);
    const tgt = ((arec === null) ? null : al_at(arec, 1n));
    if ((rawmap.has(an) ||
      (arec === null) ||
      (!(al_at(arec, 0n) === null)) ||
      (!symbolp(tgt)) ||
      (!rawmap.has(tgt)))) {
      return xanT12InheritOne(tail(anames), amap, rawmap, changed);
    } else {
      return xanT12InheritOne(tail(anames), amap, mapPut(rawmap, an, [sym("__xan_refv"), null, tgt]), true);
    }
  }
}

/**
 * Repeat the inheritance pass until it reaches a fixpoint, so a chain of plain aliases over a refined one keeps
 * its predicate at every link. One sweep adds at least one record, so the alias count bounds the iteration.
 */
export function xanT12InheritRefines(anames: unknown, fuel: unknown, amap: unknown, rawmap: unknown): unknown {
  const r = xanT12InheritOne(anames, amap, rawmap, null);
  if ((head(r) === null)) {
    return cons(true, tail(r));
  } else if ((fuel <= 0n)) {
    return cons(
      null,
      ("Plain alias chain over a refinement type alias is deeper than " + al_str(xanT12MaxRefDepth()) + " links")
    );
  } else {
    return xanT12InheritRefines(anames, al_wrap((fuel - 1n)), amap, tail(r));
  }
}

/**
 * Does a predicate mention a symbol anywhere outside a quoted datum? Used both to find the binder and to refuse
 * a substitution that would capture a name the predicate already uses.
 */
export function xanT12PredMentionsLoop(stk: unknown, s: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (al_eq(e, s)) {
      return true;
    } else if ((pairp(e) && al_truthy(xanProperListP(e)) && al_eq(head(e), sym("quote")))) {
      return xanT12PredMentionsLoop(rem, s);
    } else if (pairp(e)) {
      return xanT12PredMentionsLoop(cons(head(e), cons(tail(e), rem)), s);
    } else {
      return xanT12PredMentionsLoop(rem, s);
    }
  }
}

/** Rewrite a refinement predicate's binder to the concrete subject, leaving quoted data and shadowed `let`/`let*` scopes untouched. */
export function xanT12SubstPred(p: unknown, binder: unknown, subj: unknown): unknown {
  if (al_eq(p, binder)) {
    return subj;
  } else if ((pairp(p) && al_truthy(xanProperListP(p)) && al_eq(head(p), sym("quote")))) {
    return p;
  } else if ((pairp(p) &&
    al_truthy(xanProperListP(p)) &&
    (al_eq(head(p), sym("let")) || al_eq(head(p), sym("let*"))) &&
    (xanProperListLen(p) >= 3n) &&
    al_truthy(xanProperListP(head(tail(p)))))) {
    const isStar = al_eq(head(p), sym("let*"));
    const br = xanT12SubstLetBinds(head(tail(p)), binder, subj, isStar, null, null);
    return cons(
      head(p),
      cons(
        head(br),
        (al_truthy(tail(br)) ? tail(tail(p)) : xanT12SubstPredList(tail(tail(p)), binder, subj, null))
      )
    );
  } else if (pairp(p)) {
    return cons(xanT12SubstPred(head(p), binder, subj), xanT12SubstPred(tail(p), binder, subj));
  } else {
    return p;
  }
}

/** Substitute `binder -> subj` across `let` / `let*` initializers while preserving binder names and stopping on `let*` shadowing. */
// local
function xanT12SubstLetBinds(bs: unknown, binder: unknown, subj: unknown, isStar: unknown, shad: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(reverse(acc), shad);
  } else {
    const b = head(bs);
    const nb = (
      (pairp(b) && pairp(tail(b)) && (!(al_truthy(isStar) && al_truthy(shad))))
        ? cons(head(b), cons(xanT12SubstPred(nth(1n, b), binder, subj), tail(tail(b))))
        : b
    );
    const bn = ((pairp(b) && symbolp(head(b))) ? head(b) : ((pairp(b) && pairp(head(b)) && symbolp(head(head(b)))) ? head(head(b)) : null));
    return xanT12SubstLetBinds(tail(bs), binder, subj, isStar, (al_truthy(shad) ? shad : al_eq(bn, binder)), cons(nb, acc));
  }
}

/**
 * Instantiate every predicate of a refinement on a concrete subject. Substitution is capture-AVOIDING by
 * refusing to capture: when the subject name already occurs in the predicate the contract would silently change
 * meaning, so the whole annotation fails closed instead.
 */
export function xanT12RefineFacts(ref: unknown, subj: unknown, ctx: unknown, acc: unknown): unknown {
  const binder = al_at(ref, 0n);
  const preds = al_at(ref, 1n);
  if (((!(al_eq(subj, binder))) && al_truthy(xanT12PredMentionsLoop(preds, subj)))) {
    return cons(
      null,
      ("Refinement predicate of " + ctx + " already mentions '" + al_str(subj) + "', so binding it would capture that name (rename the parameter or the predicate)")
    );
  } else {
    return cons(true, xanT12SubstPredList(preds, binder, subj, acc));
  }
}

/** Substitute a refinement's binder across its whole predicate list. */
export function xanT12SubstPredList(preds: unknown, binder: unknown, subj: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return reverse(acc);
  } else {
    return xanT12SubstPredList(tail(preds), binder, subj, cons(xanT12SubstPred(head(preds), binder, subj), acc));
  }
}

/**
 * Close one refined alias over its base chain: a chained alias such as (type PrivPort (Port p (<= p 1023)))
 * carries the CONJUNCTION of the base alias's predicates and its own, both expressed over its own binder. The
 * visiting set rejects a refinement cycle exactly as the alias cycle detector does for ordinary aliases.
 */
export function xanT12RefClose(an: unknown, rawmap: unknown, visiting: unknown, memo: unknown, depth: unknown): unknown {
  if ((depth > xanT12MaxRefDepth())) {
    return cons(
      null,
      ("Refinement type alias chain deeper than " + al_str(xanT12MaxRefDepth()) + " at '" + al_str(an) + "'")
    );
  } else if (visiting.has(an)) {
    return cons(null, ("Cyclic refinement type alias involving '" + al_str(an) + "'"));
  } else if (memo.has(an)) {
    return cons(true, memo);
  } else if ((!rawmap.has(an))) {
    return cons(true, memo);
  } else {
    const rec = (rawmap.get(an) ?? null);
    const binder = al_at(rec, 0n);
    const preds = al_at(rec, 1n);
    const base = al_at(rec, 2n);
    if ((!rawmap.has(base))) {
      return cons(true, mapPut(memo, an, [binder, preds]));
    } else {
      return xanLetOk(
        (m1(xanT12RefClose(base, rawmap, mapPut(visiting, an, true), memo, al_wrap((depth + 1n)))))(),
        (() => {
          const brec = (m1.get(base) ?? null);
          if ((brec === null)) {
            return cons(true, mapPut(m1, an, [binder, preds]));
          } else {
            return xanLetOk(
              (bf(xanT12RefineFacts(brec, binder, ("type alias '" + al_str(an) + "'"), null)))(),
              cons(true, mapPut(m1, an, [binder, xanAppendFast(bf, preds)]))
            );
          }
        })()
      );
    }
  }
}

/**
 * Close every refined alias over its base chain and attach the result to the normalized alias record, so the
 * type resolver can find a refinement by alias name without changing any existing signature.
 */
export function xanT12AttachRefines(anames: unknown, rawmap: unknown, normAmap: unknown, memo: unknown): unknown {
  if ((anames === null)) {
    return cons(true, normAmap);
  } else {
    const an = head(anames);
    if ((!rawmap.has(an))) {
      return xanT12AttachRefines(tail(anames), rawmap, normAmap, memo);
    } else {
      return xanLetOk(
        (m1(xanT12RefClose(an, rawmap, new Map(), memo, 0n)))(),
        (() => {
          const rec = (m1.get(an) ?? null);
          const narec = (normAmap.get(an) ?? null);
          if (((rec === null) || (narec === null))) {
            return xanT12AttachRefines(tail(anames), rawmap, normAmap, m1);
          } else {
            return xanT12AttachRefines(tail(anames), rawmap, mapPut(normAmap, an, [al_at(narec, 0n), al_at(narec, 1n), rec]), m1);
          }
        })()
      );
    }
  }
}

/** The refinement a raw type expression carries, or nil: today exactly a bare reference to a refined alias. */
export function xanT12TypeRefine(ty: unknown, normAmap: unknown): unknown {
  if ((symbolp(ty) && (!(normAmap === null)) && normAmap.has(ty))) {
    const rec = (normAmap.get(ty) ?? null);
    if ((al_len(rec) >= 3n)) {
      return al_at(rec, 2n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Same as `xan-t12-type-refine`, respecting bound type parameters in `tp-set` so a type parameter shadows an alias. */
export function xanT12TypeRefineIn(ty: unknown, normAmap: unknown, tpSet: unknown): unknown {
  if ((symbolp(ty) && (!(tpSet === null)) && tpSet.has(ty))) {
    return null;
  } else {
    return xanT12TypeRefine(ty, normAmap);
  }
}

/** Does a raw type expression mention a refined alias anywhere at all (skipping bound type parameters in `tp-set`)? */
export function xanT12MentionsRefineLoop(stk: unknown, normAmap: unknown, tpSet: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((symbolp(e) && (!(xanT12TypeRefineIn(e, normAmap, tpSet) === null)))) {
      return true;
    } else if (pairp(e)) {
      return xanT12MentionsRefineLoop(cons(head(e), cons(tail(e), rem)), normAmap, tpSet);
    } else {
      return xanT12MentionsRefineLoop(rem, normAmap, tpSet);
    }
  }
}

/**
 * True when every argument of a parameterized ADT type expression is either a bare refined alias or completely free
 * of refined aliases, so only direct generic-ADT arguments that the verifier discharges are admitted.
 */
export function xanT12DataRefArgsOkP(args: unknown, normAmap: unknown, tpSet: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if ((!pairp(args))) {
    return null;
  } else if (((!(xanT12TypeRefineIn(head(args), normAmap, tpSet) === null)) ||
    (!(al_truthy(xanT12MentionsRefineLoop([head(args)], normAmap, tpSet)))))) {
    return xanT12DataRefArgsOkP(tail(args), normAmap, tpSet);
  } else {
    return null;
  }
}

/**
 * True when `ty` is a top-level application of a declared parameterized `data` type whose arguments are each either
 * a bare refined alias or refinement-free, so constructors prove and match binders assume those predicates.
 */
export function xanT12DataRefAppP(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown): unknown {
  return (
    pairp(ty)
      ? (
        al_truthy(xanProperListP(ty))
          ? (
            symbolp(head(ty))
              ? (
                al_truthy(xanTmapDataP(tmap, head(ty)))
                  ? ((xanTmapArity(tmap, head(ty)) > 0n) ? xanT12DataRefArgsOkP(tail(ty), normAmap, tpSet) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** The refinement a nullable `(? Alias)` type expression carries, skipping bound type parameters in `tp-set`. */
export function xanT12OptTypeRefineIn(ty: unknown, normAmap: unknown, tpSet: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xanProperListP(ty)) &&
    (xanProperListLen(ty) === 2n) &&
    symbolp(head(ty)) &&
    al_equal(stringDowncase(al_str(head(ty))), "?"))) {
    return xanT12TypeRefineIn(head(tail(ty)), normAmap, tpSet);
  } else {
    return null;
  }
}

/** Wrapper preserving the 2-argument signature for callers without `tp-set`. */
export function xanT12OptTypeRefine(ty: unknown, normAmap: unknown): unknown {
  return xanT12OptTypeRefineIn(ty, normAmap, null);
}

/** Wrap instantiated refinement predicates in a null guard `(or (null subj) ...)` for nullable `(? Alias)`. */
export function xanT12OptWrapFacts(fs: unknown, subj: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((tail(fs) === null)) {
    return [[sym("or"), [sym("null"), subj], head(fs)]];
  } else {
    return [[sym("or"), [sym("null"), subj], cons(sym("and"), fs)]];
  }
}

/**
 * A refined alias is admitted only where the caller discharges its predicate: the whole type (or nullable
 * `(? Alias)`) of a parameter or def return type, or a direct type argument of a top-level parameterized `data`
 * type there. Anywhere else the predicate would be erased, so it fails closed.
 */
export function xanT12CheckRefinePosIn(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, ctx: unknown, allowTop: unknown): unknown {
  const top = (
    al_truthy(allowTop)
      ? (
        (!(xanT12TypeRefineIn(ty, normAmap, tpSet) === null))
          ? true
          : (
            (!(xanT12OptTypeRefineIn(ty, normAmap, tpSet) === null))
              ? true
              : al_or(
                xanT12DataRefAppP(ty, tmap, normAmap, tpSet),
                () => xanT18RefContainerAppP(ty, normAmap, tpSet)
              )
          )
      )
      : null
  );
  if ((al_truthy(top) || (!(al_truthy(xanT12MentionsRefineLoop([ty], normAmap, tpSet)))))) {
    return cons(true, ty);
  } else {
    return cons(
      null,
      ("Refinement type alias in " + ctx + " where nothing discharges its predicate: " + al_str(ty))
    );
  }
}

/** Wrapper preserving the 4-argument signature for callers without `tmap` or `tp-set`. */
export function xanT12CheckRefinePos(ty: unknown, normAmap: unknown, ctx: unknown, allowTop: unknown): unknown {
  return xanT12CheckRefinePosIn(ty, null, normAmap, null, ctx, allowTop);
}

/**
 * Expand one direct argument of a top-level generic `data` type, preserving a bare refined alias as an internal
 * `(__xan_ref base binder pred ...)` node so its invariant survives alias expansion into the ADT kind.
 */
export function xanT12ExpandDataArg(arg: unknown, normAmap: unknown, tpSet: unknown): unknown {
  const ref = xanT12TypeRefineIn(arg, normAmap, tpSet);
  if ((ref === null)) {
    return xanExpandType(arg, normAmap, tpSet);
  } else {
    const base = al_at((normAmap.get(arg) ?? null), 1n);
    return cons(true, cons(sym("__xan_ref"), cons(base, cons(al_at(ref, 0n), al_at(ref, 1n)))));
  }
}

/** Expand all direct arguments of a top-level generic `data` type while preserving bare refined aliases. */
export function xanT12ExpandDataArgs(args: unknown, normAmap: unknown, tpSet: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (ea(xanT12ExpandDataArg(head(args), normAmap, tpSet)))(),
      xanT12ExpandDataArgs(tail(args), normAmap, tpSet, cons(ea, acc))
    );
  }
}

/**
 * Expand aliases in a type expression, preserving bare refined aliases placed directly in top-level generic `data`
 * arguments when `allow-top` is true so constructors and match binders can track and discharge their invariants.
 */
export function xanT12ExpandType(ty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, allowTop: unknown): unknown {
  if ((al_truthy(allowTop) && al_truthy(xanT12DataRefAppP(ty, tmap, normAmap, tpSet)))) {
    return xanLetOk(
      (eargs(xanT12ExpandDataArgs(tail(ty), normAmap, tpSet, null)))(),
      cons(true, cons(head(ty), eargs))
    );
  } else if ((al_truthy(allowTop) && al_truthy(xanT18RefContainerAppP(ty, normAmap, tpSet)))) {
    return xanT18ExpandContainerType(ty, normAmap, tpSet);
  } else {
    return xanExpandType(ty, normAmap, tpSet);
  }
}

/**
 * Collect the implicit requires a function's refined parameter types contribute (including nullable `(? Alias)`),
 * reading the RAW parameter specs so the alias name, and therefore its predicate, is still visible before alias
 * expansion while respecting bound type parameters in `tp-set`.
 */
export function xanT12RefineParamFactsIn(ps: unknown, normAmap: unknown, tpSet: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(true, reverse(acc));
  } else {
    const p = head(ps);
    if ((symbolp(p) && al_equal(stringDowncase(al_str(p)), "&rest"))) {
      return cons(true, reverse(acc));
    } else if ((pairp(p) &&
      al_truthy(xanProperListP(p)) &&
      (xanProperListLen(p) >= 2n) &&
      al_truthy(xanNameSymP(head(p))))) {
      const ref = xanT12TypeRefineIn(head(tail(p)), normAmap, tpSet);
      const oref = xanT12OptTypeRefineIn(head(tail(p)), normAmap, tpSet);
      if ((!(ref === null))) {
        return xanLetOk(
          (fs(xanT12RefineFacts(ref, head(p), ctx, null)))(),
          xanT12RefineParamFactsIn(tail(ps), normAmap, tpSet, ctx, xanRevAppend(fs, acc))
        );
      } else if ((!(oref === null))) {
        return xanLetOk(
          (fs(xanT12RefineFacts(oref, head(p), ctx, null)))(),
          xanT12RefineParamFactsIn(tail(ps), normAmap, tpSet, ctx, xanRevAppend(xanT12OptWrapFacts(fs, head(p)), acc))
        );
      } else {
        return xanT12RefineParamFactsIn(tail(ps), normAmap, tpSet, ctx, acc);
      }
    } else {
      return xanT12RefineParamFactsIn(tail(ps), normAmap, tpSet, ctx, acc);
    }
  }
}

/** Wrapper preserving the 4-argument signature for callers without `tp-set`. */
export function xanT12RefineParamFacts(ps: unknown, normAmap: unknown, ctx: unknown, acc: unknown): unknown {
  return xanT12RefineParamFactsIn(ps, normAmap, null, ctx, acc);
}

/**
 * The implicit ensures a refined def return type (or nullable `(? Alias)`) contributes, skipping bound type
 * parameters in `tp-set`, so the result is PROVEN to satisfy the predicate instead of being assumed to.
 */
export function xanT12RefineRetEnsIn(ty: unknown, normAmap: unknown, tpSet: unknown, ctx: unknown): unknown {
  const ref = xanT12TypeRefineIn(ty, normAmap, tpSet);
  const oref = xanT12OptTypeRefineIn(ty, normAmap, tpSet);
  if ((!(ref === null))) {
    return xanT12RefineFacts(ref, sym("result"), ctx, null);
  } else if ((!(oref === null))) {
    return xanLetOk(
      (fs(xanT12RefineFacts(oref, sym("result"), ctx, null)))(),
      cons(true, xanT12OptWrapFacts(fs, sym("result")))
    );
  } else {
    return cons(true, null);
  }
}

/** Wrapper preserving the 3-argument signature for callers without `tp-set`. */
export function xanT12RefineRetEns(ty: unknown, normAmap: unknown, ctx: unknown): unknown {
  return xanT12RefineRetEnsIn(ty, normAmap, null, ctx);
}

/**
 * A raw positional write to a declared struct or ADT value could install a field violating a refinement
 * invariant, so it is named explicitly rather than falling through to the generic unmodelled-op message.
 */
export function xanT12StructValuedP(a: unknown, env: unknown, smap: unknown, dmap: unknown): unknown {
  return (
    symbolp(a)
      ? (
        (!(env === null))
          ? (env.has(a) ? xanT12KindHasInvP(tail((env.get(a) ?? null)), smap, dmap) : null)
          : null
      )
      : null
  );
}

/**
 * Validate a refined field's base type and build its canonical internal form `(__xan_ref base binder pred ...)`.
 * The distinguished head keeps a refined field unambiguous everywhere a field type is inspected.
 */
export function xanT12MkRefinedField(base: unknown, binder: unknown, preds: unknown, tmap: unknown, amap: unknown, tpSet: unknown, ctx: unknown): unknown {
  if ((preds === null)) {
    return cons(null, ("Refined field in " + ctx + " declares no predicate"));
  } else if ((xanProperListLen(preds) > xanT12MaxRefPreds())) {
    return cons(
      null,
      ("Refined field in " + ctx + " declares more than " + al_str(xanT12MaxRefPreds()) + " predicates")
    );
  } else if (al_truthy(xanT12BadBinderP(binder, tmap, amap, null))) {
    return cons(
      null,
      ("Refinement binder '" + al_str(binder) + "' in " + ctx + " shadows a declared type or a builtin operation")
    );
  } else if ((!(xanT12PredFreeBad(preds, binder) === null))) {
    return cons(
      null,
      ("Refined field in " + ctx + " uses the free name '" + al_str(xanT12PredFreeBad(preds, binder)) + "' in its predicate; a refinement may only constrain its own binder '" + al_str(binder) + "'")
    );
  } else if ((!(al_truthy(xanTypeExprExpandedP(base, tmap, tpSet, tpSet, null))))) {
    return cons(null, ("Invalid base type of refined field in " + ctx + ": " + al_str(base)));
  } else if ((!(al_truthy(xanTylenFreeLoop([base], tpSet))))) {
    return cons(null, ("Refined field in " + ctx + " may not carry a vector length index: " + al_str(base)));
  } else {
    return cons(true, cons(sym("__xan_ref"), cons(base, cons(binder, preds))));
  }
}

/**
 * Resolve a struct or ADT field type, keeping any refinement attached so the constructor can PROVE it and the
 * accessor or match binder may ASSUME it. Refined aliases, nullable `(? Alias)`, and inline `(Base binder pred ...)`
 * are admitted; bound type parameters in `tp-set` always shadow same-named aliases.
 */
export function xanT12ResolveFieldType(fty: unknown, tmap: unknown, normAmap: unknown, tpSet: unknown, ctx: unknown): unknown {
  if ((symbolp(fty) && (!(tpSet === null)) && tpSet.has(fty))) {
    return cons(true, fty);
  } else {
    const ref = xanT12TypeRefineIn(fty, normAmap, tpSet);
    const oref = xanT12OptTypeRefineIn(fty, normAmap, tpSet);
    if ((!(ref === null))) {
      return xanT12MkRefinedField(al_at((normAmap.get(fty) ?? null), 1n), al_at(ref, 0n), al_at(ref, 1n), tmap, normAmap, tpSet, ctx);
    } else if ((!(oref === null))) {
      return xanT12MkRefinedField([sym("?"), al_at((normAmap.get(head(tail(fty))) ?? null), 1n)], al_at(oref, 0n), xanT12OptWrapFacts(al_at(oref, 1n), al_at(oref, 0n)), tmap, normAmap, tpSet, ctx);
    } else if (al_truthy(xanT12RefineShapeP(fty, tmap))) {
      if ((!(xanT12TypeRefineIn(head(fty), normAmap, tpSet) === null))) {
        return cons(
          null,
          ("Inline refined field in " + ctx + " may not refine another refinement alias; name the chained refinement with (type ...)")
        );
      } else {
        return xanLetOk(
          (base(xanResolveTypeExpr(head(fty), tmap, normAmap, tpSet, tpSet, ctx)))(),
          xanT12MkRefinedField(base, head(tail(fty)), tail(tail(fty)), tmap, normAmap, tpSet, ctx)
        );
      }
    } else {
      return xanLetOk(
        (ef(xanResolveTypeExpr(fty, tmap, normAmap, tpSet, tpSet, ctx)))(),
        cons(true, xanT12WrapSymsetField(ef))
      );
    }
  }
}

/**
 * A struct or ADT field whose type is a CLOSED singleton symbol union carries its membership exactly like a
 * feature #6 refinement: the constructor proves it and the accessor hands it downstream (SPEC feature #4).
 */
export function xanT12WrapSymsetField(ef: unknown): unknown {
  const ns = xanT12ClosedSymsetNames(ef);
  if ((ns === null)) {
    return ef;
  } else {
    return cons(sym("__xan_ref"), cons(ef, cons(sym("__xan_symv"), [xanT12SymsetFact(sym("__xan_symv"), ns)])));
  }
}

/** The (binder preds) refinement a canonical field type carries, or nil for an ordinary field. */
export function xanT12FtyRef(fty: unknown): unknown {
  if ((pairp(fty) &&
    al_truthy(xanProperListP(fty)) &&
    al_eq(head(fty), sym("__xan_ref")) &&
    (xanProperListLen(tail(fty)) >= 3n))) {
    return [nth(2n, fty), tail(tail(tail(fty)))];
  } else {
    return null;
  }
}

/** Strip the refinement wrapper from a field type, leaving the plain base every ordinary type query wants. */
export function xanT12FtyBase(fty: unknown): unknown {
  if ((xanT12FtyRef(fty) === null)) {
    return fty;
  } else {
    return head(tail(fty));
  }
}

/** True for the internal refined type-argument kind `(ref base-k binder pred1 ...)` carried inside generic ADT kinds. */
export function xanT12RefKP(k: unknown): unknown {
  return (pairp(k) && (al_eq(head(k), sym("ref")) && (pairp(tail(k)) && pairp(tail(tail(k))))));
}

/** Base semantic kind underlying a refined type-argument kind `(ref base-k binder pred1 ...)`. */
export function xanT12RefKBase(k: unknown): unknown {
  return head(tail(k));
}

/** Refinement `(vec binder preds)` carried by a refined type-argument kind. */
export function xanT12RefKRef(k: unknown): unknown {
  return [head(tail(tail(k))), tail(tail(tail(k)))];
}

/**
 * Build a canonical refined type-argument kind, alpha-normalizing the binder to `__xan_refv` when capture-free so
 * plain aliases over the same refinement share one structural kind.
 */
export function xanT12RefKMake(baseK: unknown, binder: unknown, preds: unknown): unknown {
  if (((!(al_eq(binder, sym("__xan_refv")))) &&
    al_truthy(xanT12PredMentionsLoop(preds, sym("__xan_refv"))))) {
    return cons(sym("ref"), cons(baseK, cons(binder, preds)));
  } else {
    return cons(
      sym("ref"),
      cons(baseK, cons(sym("__xan_refv"), xanT12SubstPredList(preds, binder, sym("__xan_refv"), null)))
    );
  }
}

/** True when a semantic kind is or contains any refined type-argument kind `(ref ...)`. */
export function xanT12KindHasRefP(k: unknown): unknown {
  if (al_truthy(xanT12RefKP(k))) {
    return true;
  } else if ((!pairp(k))) {
    return null;
  } else {
    return al_or(xanT12KindHasRefP(head(k)), () => xanT12KindHasRefP(tail(k)));
  }
}

/** True when any kind in a list is or contains a refined type-argument kind `(ref ...)`. */
export function xanT12KindsHaveRefP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xanT12KindHasRefP(head(ks)))) {
    return true;
  } else {
    return xanT12KindsHaveRefP(tail(ks));
  }
}

/** True when any ADT type-argument kind carries a refinement or closed singleton symbol union invariant. */
export function xanT12ArgsHaveInvP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if ((al_truthy(xanT12RefKP(head(ks))) || al_truthy(xanT12SymsetKP(head(ks))))) {
    return true;
  } else {
    return xanT12ArgsHaveInvP(tail(ks));
  }
}

/**
 * Extract the `(vec binder preds)` invariant a field carries, from its own `(__xan_ref ...)` wrapper or from a bare
 * generic type parameter bound in `tp-bind` to a refined `(ref ...)` or closed `(symset ...)` kind.
 */
export function xanT12FieldRef(fty: unknown, tpBind: unknown): unknown {
  const own = xanT12FtyRef(fty);
  if ((!(own === null))) {
    return own;
  } else if ((symbolp(fty) && (!(tpBind === null)) && tpBind.has(fty))) {
    const k = (tpBind.get(fty) ?? null);
    if (al_truthy(xanT12RefKP(k))) {
      return xanT12RefKRef(k);
    } else if (al_truthy(xanT12SymsetKP(k))) {
      return [sym("__xan_symv"), [xanT12SymsetFact(sym("__xan_symv"), tail(k))]];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Collect per-field refinements for every `(name . type)` spec under `tp-bind` (used by constructor retyping). */
export function xanT12FieldRefs(fspecs: unknown, tpBind: unknown, acc: unknown): unknown {
  if ((fspecs === null)) {
    return reverse(acc);
  } else {
    return xanT12FieldRefs(tail(fspecs), tpBind, cons(xanT12FieldRef(tail(head(fspecs)), tpBind), acc));
  }
}

/**
 * Prove the field invariants a constructor's or updater's arguments must satisfy, including invariants coming from
 * refined or closed-symbol-union type arguments bound in `tp-bind`.
 */
export function xanT12ProveFieldInvsIn(fspecs: unknown, tpBind: unknown, aids: unknown, aks: unknown, st: unknown, genv: unknown, ctx: unknown): unknown {
  if (((fspecs === null) || (aids === null) || (aks === null))) {
    return cons(true, st);
  } else {
    const ref = xanT12FieldRef(tail(head(fspecs)), tpBind);
    if ((ref === null)) {
      return xanT12ProveFieldInvsIn(tail(fspecs), tpBind, tail(aids), tail(aks), st, genv, ctx);
    } else {
      return xanLetOk(
        (s1(
          xanVcProvePredsOnSt(
            al_at(ref, 1n),
            mapPut(new Map(), al_at(ref, 0n), cons(head(aids), head(aks))),
            xanStEvOff(st),
            genv,
            ("field invariant of " + ctx)
          )
        ))(),
        xanT12ProveFieldInvsIn(tail(fspecs), tpBind, tail(aids), tail(aks), xanStEvRestore(s1, st), genv, ctx)
      );
    }
  }
}

/** Prove declared field invariants on monomorphic struct/updater arguments (no generic `tp-bind`). */
export function xanT12ProveFieldInvs(fspecs: unknown, aids: unknown, aks: unknown, st: unknown, genv: unknown, ctx: unknown): unknown {
  return xanT12ProveFieldInvsIn(fspecs, null, aids, aks, st, genv, ctx);
}

/**
 * Prove closed-symbol-union membership at a polymorphic call site whose instantiated parameter kind is a `symset`,
 * so an unvalidated value cannot enter a recursive generic callee without establishing membership.
 */
export function xanT12ProveSymsetArgs(aids: unknown, aks: unknown, pkinds: unknown, st: unknown, genv: unknown, fname: unknown): unknown {
  if (((aids === null) || (aks === null) || (pkinds === null))) {
    return cons(true, st);
  } else {
    const pk = head(pkinds);
    if ((!al_truthy(xanT12SymsetKP(pk)))) {
      return xanT12ProveSymsetArgs(tail(aids), tail(aks), tail(pkinds), st, genv, fname);
    } else {
      const f = xanT12SymsetFact(sym("__xan_symv"), tail(pk));
      return xanLetOk(
        (s1(
          xanVcProvePredsOnSt(
            [f],
            mapPut(new Map(), sym("__xan_symv"), cons(head(aids), head(aks))),
            xanStEvOff(st),
            genv,
            ("requires of " + al_str(fname))
          )
        ))(),
        xanT12ProveSymsetArgs(tail(aids), tail(aks), tail(pkinds), xanStEvRestore(s1, st), genv, fname)
      );
    }
  }
}

/**
 * Assume a refined field's invariant on an accessor result, so downstream code may USE it. This is sound only
 * because every constructor of the type proved the same predicate for that field.
 */
export function xanT12AccessorSts(fty: unknown, gid: unknown, rk: unknown, st: unknown, genv: unknown): unknown {
  const ref = xanT12FtyRef(fty);
  if ((ref === null)) {
    return cons(true, [st]);
  } else {
    return xanLetOk(
      (sts(
        xanVcAssumePreds(
          al_at(ref, 1n),
          mapPut(new Map(), al_at(ref, 0n), cons(gid, xanStripUtd(rk))),
          [xanStEvOff(st)],
          genv
        )
      ))(),
      cons(true, xanStEvRestoreList(sts, st, null))
    );
  }
}

/** Assume one field refinement `(vec binder preds)` on term `fid` across every state in `sts`, enforcing the branch cap. */
export function xanT12AssumeRefOnSts(ref: unknown, fid: unknown, fk: unknown, sts: unknown, genv: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    const s = head(sts);
    return xanLetOk(
      (ns(
        xanVcAssumePreds(
          al_at(ref, 1n),
          mapPut(new Map(), al_at(ref, 0n), cons(fid, xanStripUtd(fk))),
          [xanStEvOff(s)],
          genv
        )
      ))(),
      (() => {
        const nacc = xanRevAppend(xanStEvRestoreList(ns, s, null), acc);
        if ((xanProperListLen(nacc) > 128n)) {
          return cons(null, "Verification failed: branch explosion limit (128) exceeded");
        } else {
          return xanT12AssumeRefOnSts(ref, fid, fk, tail(sts), genv, nacc);
        }
      })()
    );
  }
}

/**
 * Assume every non-wildcard matched ADT variant field's declared invariant (and closed symbol-union membership) on the
 * unpacked field term IDs `fids`, mirroring `xan-t12-accessor-sts` for `match` binders on validated ADT values.
 */
export function xanT12MatchFieldInvs(pats: unknown, fspecs: unknown, tpBind: unknown, fids: unknown, fks: unknown, sts: unknown, genv: unknown): unknown {
  if ((sts === null)) {
    return cons(true, null);
  } else if (((pats === null) || (fspecs === null) || (fids === null) || (fks === null))) {
    return cons(true, sts);
  } else if (al_eq(head(pats), sym("_"))) {
    return xanT12MatchFieldInvs(tail(pats), tail(fspecs), tpBind, tail(fids), tail(fks), sts, genv);
  } else {
    const ref = xanT12FieldRef(tail(head(fspecs)), tpBind);
    if ((ref === null)) {
      return xanT12MatchFieldInvs(tail(pats), tail(fspecs), tpBind, tail(fids), tail(fks), sts, genv);
    } else {
      return xanLetOk(
        (sts1(xanT12AssumeRefOnSts(ref, head(fids), head(fks), sts, genv, null)))(),
        xanT12MatchFieldInvs(tail(pats), tail(fspecs), tpBind, tail(fids), tail(fks), sts1, genv)
      );
    }
  }
}

/**
 * Record an `utd-arg` path fact for every unvalidated constructor argument so nested `match` patterns on a freshly
 * constructed wrapper never launder an unvalidated inner ADT value into a trusted field invariant.
 */
export function xanT12AddUtdFacts(st: unknown, aids: unknown, aks: unknown): unknown {
  if (((aids === null) || (aks === null))) {
    return st;
  } else if (al_truthy(xanUtdP(head(aks)))) {
    return xanT12AddUtdFacts(xanStAddEvFact(st, sym("utd-arg"), [head(aids)]), tail(aids), tail(aks));
  } else {
    return xanT12AddUtdFacts(st, tail(aids), tail(aks));
  }
}

/** Scan an event log for an `utd-arg` fact tagging term ID `tid`. */
export function xanT12EvUtdArgLoop(tid: unknown, evs: unknown): unknown {
  if ((evs === null)) {
    return null;
  } else if ((al_eq(al_at(head(evs), 0n), sym("utd-arg")) && (head(al_at(head(evs), 1n)) === tid))) {
    return true;
  } else {
    return xanT12EvUtdArgLoop(tid, tail(evs));
  }
}

/** True when term `tid` was passed as an unvalidated constructor argument on this path. */
export function xanT12EvUtdArgP(tid: unknown, st: unknown): unknown {
  return xanT12EvUtdArgLoop(tid, xanStEvs(st));
}

/** True when any field spec of a struct or ADT variant carries a refinement invariant. */
export function xanT12FspecsRefinedP(fspecs: unknown): unknown {
  if ((fspecs === null)) {
    return null;
  } else if ((!(xanT12FtyRef(tail(head(fspecs))) === null))) {
    return true;
  } else {
    return xanT12FspecsRefinedP(tail(fspecs));
  }
}

/** True when any variant of an ADT carries a refined field. */
export function xanT12VariantsRefinedP(vs: unknown): unknown {
  if ((vs === null)) {
    return null;
  } else if (al_truthy(xanT12FspecsRefinedP(tail(head(vs))))) {
    return true;
  } else {
    return xanT12VariantsRefinedP(tail(vs));
  }
}

/**
 * True when a semantic kind names a declared struct or ADT that carries at least one field invariant, which is
 * exactly when a raw positional write could forge a value no constructor would have been allowed to build.
 */
export function xanT12KindHasInvP(k: unknown, smap: unknown, dmap: unknown): unknown {
  const kk = xanStripUtd(k);
  if ((!pairp(kk))) {
    return null;
  } else if ((al_eq(head(kk), sym("struct")) && (!(smap === null)) && smap.has(head(tail(kk))))) {
    return xanT12FspecsRefinedP(al_at((smap.get(head(tail(kk))) ?? null), 1n));
  } else if ((al_eq(head(kk), sym("data")) && (!(dmap === null)) && dmap.has(head(tail(kk))))) {
    return al_or(
      xanT12VariantsRefinedP(al_at((dmap.get(head(tail(kk))) ?? null), 1n)),
      () => xanT12ArgsHaveInvP(tail(tail(kk)))
    );
  } else {
    return null;
  }
}

/** True when any argument type expression in `args` is a refined wrapper or closed singleton symbol union. */
export function xanT12TyArgsHaveInvP(args: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else if (((!(xanT12FtyRef(head(args)) === null)) || al_truthy(xanT12ClosedSymsetTypeP(head(args))))) {
    return true;
  } else {
    return xanT12TyArgsHaveInvP(tail(args));
  }
}

/** Record every generic ADT name in `ty` that is instantiated with a refined or closed-symbol-union type argument. */
export function xanT12TyCollectInvAdts(ty: unknown, dmap: unknown, acc: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xanProperListP(ty)) &&
    symbolp(head(ty)) &&
    (!(dmap === null)) &&
    dmap.has(head(ty)) &&
    al_truthy(xanT12TyArgsHaveInvP(tail(ty))))) {
    return mapPut(acc, head(ty), true);
  } else {
    return acc;
  }
}

/** Scan a list of signature types for generic ADTs instantiated with refined or closed-symbol-union type arguments. */
export function xanT12TysCollectInvAdts(tys: unknown, dmap: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return acc;
  } else {
    return xanT12TysCollectInvAdts(tail(tys), dmap, xanT12TyCollectInvAdts(head(tys), dmap, acc));
  }
}

/** Scan a list of `(name . type)` field specs for generic ADTs instantiated with refined or closed-symbol-union args. */
export function xanT12FspecsCollectInvAdts(fspecs: unknown, dmap: unknown, acc: unknown): unknown {
  if ((fspecs === null)) {
    return acc;
  } else {
    return xanT12FspecsCollectInvAdts(tail(fspecs), dmap, xanT12TyCollectInvAdts(xanT12FtyBase(tail(head(fspecs))), dmap, acc));
  }
}

/** Scan all struct declarations in `smap` for fields instantiating a generic ADT with invariants. */
export function xanT12SmapCollectInvAdts(snames: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  if ((snames === null)) {
    return acc;
  } else {
    const srec = (smap.get(head(snames)) ?? null);
    return xanT12SmapCollectInvAdts(tail(snames), smap, dmap, ((srec === null) ? acc : xanT12FspecsCollectInvAdts(al_at(srec, 1n), dmap, acc)));
  }
}

/** Scan all variant field lists of one ADT for fields instantiating a generic ADT with invariants. */
export function xanT12VarsCollectInvAdts(vs: unknown, dmap: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    return xanT12VarsCollectInvAdts(tail(vs), dmap, xanT12FspecsCollectInvAdts(tail(head(vs)), dmap, acc));
  }
}

/** Scan all `data` declarations in `dmap` for variant fields instantiating a generic ADT with invariants. */
export function xanT12DmapCollectInvAdts(dnames: unknown, dmap: unknown, acc: unknown): unknown {
  if ((dnames === null)) {
    return acc;
  } else {
    const drec = (dmap.get(head(dnames)) ?? null);
    return xanT12DmapCollectInvAdts(tail(dnames), dmap, ((drec === null) ? acc : xanT12VarsCollectInvAdts(al_at(drec, 1n), dmap, acc)));
  }
}

/**
 * Collect every generic ADT name whose signature or struct/ADT field uses a refined or closed-symbol-union type
 * argument anywhere in the program, so effectful bodies cannot construct unchecked instances of those generic ADTs.
 */
export function xanT12CollectInvAdts(defuns: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  const a0 = ((smap === null) ? acc : xanT12SmapCollectInvAdts(mapKeys(smap), smap, dmap, acc));
  const a1 = ((dmap === null) ? a0 : xanT12DmapCollectInvAdts(mapKeys(dmap), dmap, a0));
  return xanT12DefunsCollectInvAdts(defuns, dmap, a1);
}

/** Collect generic ADTs instantiated with invariants across every defun's parameter and return types. */
export function xanT12DefunsCollectInvAdts(defuns: unknown, dmap: unknown, acc: unknown): unknown {
  if ((defuns === null)) {
    return acc;
  } else {
    const d = head(defuns);
    const __th_1 = acc;
    const __th_2 = xanT12TysCollectInvAdts(al_at(d, 2n), dmap, __th_1);
    const __th_3 = xanT12TyCollectInvAdts(al_at(d, 3n), dmap, __th_2);
    return xanT12DefunsCollectInvAdts(tail(defuns), dmap, __th_3);
  }
}

/** Does a call head construct or functionally update a value whose type carries a declared or instantiated invariant? */
export function xanT12InvCtorP(hd: unknown, sopmap: unknown, vmap: unknown, invAdts: unknown): unknown {
  if (((!(sopmap === null)) && sopmap.has(hd))) {
    const d = (sopmap.get(hd) ?? null);
    return (
      (al_eq(al_at(d, 0n), sym("make")) || al_eq(al_at(d, 0n), sym("with")))
        ? al_or(
          xanT12FspecsRefinedP(al_at(al_at(d, 2n), 1n)),
          () => (al_bool((!(invAdts === null))) && al_bool(invAdts.has(al_at(d, 1n))))
        )
        : null
    );
  } else if (((!(vmap === null)) && vmap.has(hd))) {
    const vrec = (vmap.get(hd) ?? null);
    return al_or(
      xanT12FspecsRefinedP(al_at(vrec, 2n)),
      () => (al_bool((!(invAdts === null))) && al_bool(invAdts.has(al_at(vrec, 0n))))
    );
  } else {
    return null;
  }
}

/**
 * True when any parameter kind in `ks` carries an invariant: a closed symbol union, a refined kind, or a struct or
 * ADT kind that carries one through its declaration or type arguments (`inv-set` from `xan-t14-inv-types`).
 */
export function xanT12ParamsHaveInvP(ks: unknown, invSet: unknown): unknown {
  return xanT14KindInvInP(ks, invSet);
}

/**
 * Collect every typed pure function in `tsigs` whose entry assumes a precondition or invariant-bearing generic ADT
 * parameter, since a non-pure or effect-polymorphic body raises no proof obligations to discharge it.
 */
export function xanT12CollectInvFnsLoop(names: unknown, tsigs: unknown, invSet: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    const sig = (tsigs.get(nm) ?? null);
    const hasInv = (
      (!(sig === null))
        ? ((!(al_at(sig, 3n) === null)) ? true : xanT12ParamsHaveInvP(al_at(sig, 1n), invSet))
        : null
    );
    return xanT12CollectInvFnsLoop(tail(names), tsigs, invSet, (al_truthy(hasInv) ? mapPut(acc, nm, true) : acc));
  }
}

/**
 * Map every pure function requiring caller-discharged preconditions or invariant-carrying args to `t`; when any
 * declared type carries an invariant, the raw positional writes `vec-set` and `put` join the set, since an
 * effectful body could forge a payload with them.
 */
export function xanT12CollectInvFns(tsigs: unknown, invSet: unknown): unknown {
  const fns = (
    (tsigs === null)
      ? new Map()
      : xanT12CollectInvFnsLoop(mapKeys(tsigs), tsigs, invSet, new Map())
  );
  if ((al_len(invSet) === 0n)) {
    return fns;
  } else {
    return mapPut(mapPut(fns, sym("vec-set"), true), sym("put"), true);
  }
}

/** Extract parameter variable names from a lambda parameter list (bare, typed, refined, or `&rest`). */
export function xanT12EffLamPnames(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else if ((symbolp(head(ps)) && al_truthy(xanRestKwP(head(ps))))) {
    return xanT12EffLamPnames(tail(ps), acc);
  } else if (al_truthy(xanNameSymP(head(ps)))) {
    return xanT12EffLamPnames(tail(ps), mapPut(acc, head(ps), true));
  } else if ((pairp(head(ps)) && al_truthy(xanNameSymP(head(head(ps)))))) {
    return xanT12EffLamPnames(tail(ps), mapPut(acc, head(head(ps)), true));
  } else {
    return xanT12EffLamPnames(tail(ps), acc);
  }
}

/** Skip optional `-> RetType` and `(!eff)` annotations at the head of a lambda body list. */
export function xanT12EffLamBody(rest: unknown): unknown {
  const r1 = (
    (pairp(rest) && al_truthy(xanArrowSymP(head(rest))) && pairp(tail(rest)))
      ? tail(tail(rest))
      : rest
  );
  const r2 = ((pairp(r1) && al_truthy(xanCapFormP(head(r1))) && pairp(tail(r1))) ? tail(r1) : r1);
  return r2;
}

/** Walk a list of expressions inside a non-pure body under lexical binder set `bnd`. */
export function xanT12WalkEffList(xs: unknown, bnd: unknown, sopmap: unknown, vmap: unknown, invAdts: unknown, invFns: unknown, fname: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (_r(xanT12WalkEffExpr(head(xs), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
      xanT12WalkEffList(tail(xs), bnd, sopmap, vmap, invAdts, invFns, fname)
    );
  }
}

/** Walk `let`/`let*`/`par-let` binding RHSes (skipping type annotations) and return the extended binder map. */
export function xanT12WalkEffBinds(bs: unknown, bnd: unknown, curBnd: unknown, seqP: unknown, sopmap: unknown, vmap: unknown, invAdts: unknown, invFns: unknown, fname: unknown): unknown {
  if ((!pairp(bs))) {
    return cons(true, curBnd);
  } else {
    const b = head(bs);
    if ((!(pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) >= 2n)))) {
      return xanT12WalkEffBinds(tail(bs), bnd, curBnd, seqP, sopmap, vmap, invAdts, invFns, fname);
    } else {
      const lp = ((xanProperListLen(b) === 2n) ? xanLetLhsParts(head(b)) : null);
      const vnm = ((!(lp === null)) ? head(lp) : (al_truthy(xanNameSymP(head(b))) ? head(b) : null));
      const rhs = xanT12LastOf(b);
      const evalBnd = (al_truthy(seqP) ? curBnd : bnd);
      return xanLetOk(
        (_r(xanT12WalkEffExpr(rhs, evalBnd, sopmap, vmap, invAdts, invFns, fname)))(),
        xanT12WalkEffBinds(tail(bs), bnd, ((vnm === null) ? curBnd : mapPut(curBnd, vnm, true)), seqP, sopmap, vmap, invAdts, invFns, fname)
      );
    }
  }
}

/** Walk `match` clauses in a non-pure body, skipping constructor heads in patterns while checking guards and bodies. */
export function xanT12WalkEffMatch(cls: unknown, bnd: unknown, sopmap: unknown, vmap: unknown, invAdts: unknown, invFns: unknown, fname: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_at(sr, 0n) === null)) {
      return xanT12WalkEffMatch(tail(cls), bnd, sopmap, vmap, invAdts, invFns, fname);
    } else {
      const pvars = xanPatVarList(al_at(sr, 1n), vmap, null);
      const bnd1 = xanModBindSyms(pvars, bnd);
      return xanLetOk(
        (_g(
          (
            al_truthy(al_at(sr, 2n))
              ? xanT12WalkEffExpr(al_at(sr, 3n), bnd1, sopmap, vmap, invAdts, invFns, fname)
              : cons(true, null)
          )
        ))(_b(xanT12WalkEffList(al_at(sr, 4n), bnd1, sopmap, vmap, invAdts, invFns, fname))),
        xanT12WalkEffMatch(tail(cls), bnd, sopmap, vmap, invAdts, invFns, fname)
      );
    }
  }
}

/** Walk `case` clauses in a non-pure body, skipping literal datum key lists and checking clause bodies. */
export function xanT12WalkEffCase(cls: unknown, bnd: unknown, sopmap: unknown, vmap: unknown, invAdts: unknown, invFns: unknown, fname: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    return xanLetOk(
      (_b(
        (
          pairp(cl)
            ? xanT12WalkEffList(tail(cl), bnd, sopmap, vmap, invAdts, invFns, fname)
            : cons(true, null)
        )
      ))(),
      xanT12WalkEffCase(tail(cls), bnd, sopmap, vmap, invAdts, invFns, fname)
    );
  }
}

/**
 * Walk one expression in a non-pure or effect-polymorphic body, rejecting any unshadowed reference (direct call,
 * `funcall`, `apply`, `#'`, `pmap-vec`, or value use) to an invariant constructor/maker/updater or to a pure
 * function whose preconditions or refined generic-ADT parameters cannot be discharged in a non-pure body.
 */
export function xanT12WalkEffExpr(e: unknown, bnd: unknown, sopmap: unknown, vmap: unknown, invAdts: unknown, invFns: unknown, fname: unknown): unknown {
  if (symbolp(e)) {
    if (((!(bnd === null)) && bnd.has(e))) {
      return cons(true, null);
    } else if (al_truthy(xanT12InvCtorP(e, sopmap, vmap, invAdts))) {
      return cons(
        null,
        ("Effectful function '" + al_str(fname) + "' builds or references '" + al_str(e) + "', whose type declares a field invariant: an effectful body raises no proof" + " obligations, so nothing could establish it (construct the value in a pure function)")
      );
    } else if (((al_eq(e, sym("vec-set")) || al_eq(e, sym("put"))) && (!(invFns === null)) && invFns.has(e))) {
      return cons(
        null,
        ("Effectful function '" + al_str(fname) + "' uses '" + al_str(e) + "' in a program whose declared types" + " carry field invariants: a raw positional write could forge such a payload (fail closed)")
      );
    } else if (((!(invFns === null)) && invFns.has(e))) {
      return cons(
        null,
        ("Effectful function '" + al_str(fname) + "' calls or references '" + al_str(e) + "', whose precondition or refined parameter invariant cannot be discharged in a" + " non-pure body (call it from a pure function)")
      );
    } else {
      return cons(true, null);
    }
  } else if (((!pairp(e)) || (!al_truthy(xanProperListP(e))))) {
    return cons(true, null);
  } else if (al_eq(head(e), sym("quote"))) {
    return cons(true, null);
  } else if ((symbolp(head(e)) &&
    (al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
    (xanProperListLen(e) >= 2n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return xanLetOk(
      (bnd1(xanT12WalkEffBinds(head(tail(e)), bnd, bnd, al_eq(head(e), sym("let*")), sopmap, vmap, invAdts, invFns, fname)))(),
      xanT12WalkEffList(tail(tail(e)), bnd1, sopmap, vmap, invAdts, invFns, fname)
    );
  } else if ((symbolp(head(e)) &&
    (al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
    (xanProperListLen(e) >= 4n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return xanLetOk(
      (_p(xanT12WalkEffExpr(nth(2n, e), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
      xanT12WalkEffList(tail(tail(tail(e))), xanT12EffLamPnames(head(tail(e)), bnd), sopmap, vmap, invAdts, invFns, fname)
    );
  } else if ((symbolp(head(e)) &&
    al_eq(head(e), sym("lambda")) &&
    (xanProperListLen(e) >= 3n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return xanT12WalkEffList(xanT12EffLamBody(tail(tail(e))), xanT12EffLamPnames(head(tail(e)), bnd), sopmap, vmap, invAdts, invFns, fname);
  } else if ((symbolp(head(e)) && al_eq(head(e), sym("match")) && (xanProperListLen(e) >= 2n))) {
    return xanLetOk(
      (_s(xanT12WalkEffExpr(head(tail(e)), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
      xanT12WalkEffMatch(tail(tail(e)), bnd, sopmap, vmap, invAdts, invFns, fname)
    );
  } else if ((symbolp(head(e)) && al_eq(head(e), sym("case")) && (xanProperListLen(e) >= 2n))) {
    return xanLetOk(
      (_s(xanT12WalkEffExpr(head(tail(e)), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
      xanT12WalkEffCase(tail(tail(e)), bnd, sopmap, vmap, invAdts, invFns, fname)
    );
  } else if ((symbolp(head(e)) && al_eq(head(e), sym("the")) && (xanProperListLen(e) === 3n))) {
    return xanT12WalkEffExpr(nth(2n, e), bnd, sopmap, vmap, invAdts, invFns, fname);
  } else {
    return xanT12WalkEffList(e, bnd, sopmap, vmap, invAdts, invFns, fname);
  }
}

/** Walk all non-pure defuns rejecting unchecked invariant constructions and calls into invariant-assuming pure defs. */
export function xanT12CheckEffCtorsLoop(defuns: unknown, sopmap: unknown, vmap: unknown, invAdts: unknown, invFns: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, null);
  } else {
    const d = head(defuns);
    if (al_eq(al_at(d, 4n), sym("pure"))) {
      return xanT12CheckEffCtorsLoop(tail(defuns), sopmap, vmap, invAdts, invFns);
    } else {
      return xanLetOk(
        (_r(xanT12WalkEffList(al_at(d, 9n), xanModBindSyms(al_at(d, 1n), new Map()), sopmap, vmap, invAdts, invFns, al_at(d, 0n))))(),
        xanT12CheckEffCtorsLoop(tail(defuns), sopmap, vmap, invAdts, invFns)
      );
    }
  }
}

/** Program-wide guard: a declared or instantiated invariant may only be established or consumed where the kernel checks it. */
export function xanT12CheckEffCtorsIn(defuns: unknown, sopmap: unknown, vmap: unknown, smap: unknown, dmap: unknown, tsigs: unknown): unknown {
  const invSet = xanT14InvTypes(smap, dmap);
  return xanT12CheckEffCtorsLoop(defuns, sopmap, vmap, xanT12CollectInvAdts(defuns, smap, dmap, invSet), xanT12CollectInvFns(tsigs, invSet));
}

/** Wrapper preserving the 3-argument signature for callers without `smap`, `dmap`, or `tsigs`. */
export function xanT12CheckEffCtors(defuns: unknown, sopmap: unknown, vmap: unknown): unknown {
  return xanT12CheckEffCtorsLoop(defuns, sopmap, vmap, new Map(), new Map());
}

/** Does a raw alias target mention any refinement alias name anywhere inside it? */
export function xanT12RawRefLoop(stk: unknown, rawmap: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((symbolp(e) && (!(rawmap === null)) && rawmap.has(e))) {
      return true;
    } else if (pairp(e)) {
      return xanT12RawRefLoop(cons(head(e), cons(tail(e), rem)), rawmap);
    } else {
      return xanT12RawRefLoop(rem, rawmap);
    }
  }
}

/**
 * An alias target that MENTIONS a refinement without being one would expand to the bare base and erase the
 * predicate at every use of the alias, so it fails closed here beside the existing alias cycle and size checks.
 * A bare alias to a refined alias is not caught: the inheritance pass already gave it its own refinement.
 */
export function xanT12CheckAliasRefines(anames: unknown, amap: unknown, rawmap: unknown): unknown {
  if ((anames === null)) {
    return cons(true, null);
  } else {
    const an = head(anames);
    const arec = (amap.get(an) ?? null);
    const tgt = ((arec === null) ? null : al_at(arec, 1n));
    if ((rawmap.has(an) || (arec === null) || (!(al_truthy(xanT12RawRefLoop([tgt], rawmap)))))) {
      return xanT12CheckAliasRefines(tail(anames), amap, rawmap);
    } else {
      return cons(
        null,
        ("Type alias '" + al_str(an) + "' mentions a refinement type alias where its predicate would be erased: " + al_str(tgt))
      );
    }
  }
}

/**
 * Reject a refinement binder that shadows a declared nominal struct/ADT name or a builtin operation: the
 * predicate would then read as if it constrained that declaration rather than the refined value. Type aliases
 * (`amap`) are scoped per declaration and do not block binders in other aliases.
 */
export function xanT12BadBinderP(b: unknown, tmap: unknown, amap: unknown, own: unknown): unknown {
  return (
    (!(al_eq(b, own)))
      ? (
        ((!(tmap === null)) && tmap.has(b) && ((amap === null) || (!amap.has(b))))
          ? true
          : xanReservedOpP(b)
      )
      : null
  );
}

/**
 * True when a field type expression stores an invariant: a refinement or closed symbol union at any depth, or a
 * mention of a struct or ADT name already known to carry one.
 */
export function xanT14TyInvP(stk: unknown, invSet: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ty = head(stk);
    if ((!(xanT12FtyRef(ty) === null))) {
      return true;
    } else if (al_truthy(xanT12ClosedSymsetTypeP(ty))) {
      return true;
    } else if (symbolp(ty)) {
      if (((!(ty === null)) && invSet.has(ty))) {
        return true;
      } else {
        return xanT14TyInvP(tail(stk), invSet);
      }
    } else if ((pairp(ty) && al_truthy(xanProperListP(ty)) && (!(al_eq(head(ty), sym("quote")))))) {
      return xanT14TyInvP(xanRevAppend(ty, tail(stk)), invSet);
    } else {
      return xanT14TyInvP(tail(stk), invSet);
    }
  }
}

/** Field type expressions of every variant of one ADT record. */
export function xanT14VariantFtys(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else {
    return xanT14VariantFtys(tail(vs), xanT14FspecFtys(tail(head(vs)), acc));
  }
}

/** Field type expressions of a `(name . type)` field-spec list. */
export function xanT14FspecFtys(fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return acc;
  } else {
    return xanT14FspecFtys(tail(fs), cons(tail(head(fs)), acc));
  }
}

/** One fixpoint round: adds every struct or ADT name whose fields carry an invariant; returns (changed . set). */
export function xanT14InvRound(names: unknown, smap: unknown, dmap: unknown, set_2: unknown, changed: unknown): unknown {
  if ((names === null)) {
    return cons(changed, set_2);
  } else {
    const nm = head(names);
    const ftys = (((!(smap === null)) && smap.has(nm)) ? xanT14FspecFtys(al_at((smap.get(nm) ?? null), 1n), null) : (((!(dmap === null)) && dmap.has(nm)) ? xanT14VariantFtys(al_at((dmap.get(nm) ?? null), 1n), null) : null));
    if ((set_2.has(nm) || (!(al_truthy(xanT14TyInvP(ftys, set_2)))))) {
      return xanT14InvRound(tail(names), smap, dmap, set_2, changed);
    } else {
      return xanT14InvRound(tail(names), smap, dmap, mapPut(set_2, nm, true), true);
    }
  }
}

/** Iterates the round until no name is added; bounded by the number of declarations. */
export function xanT14InvFix(names: unknown, smap: unknown, dmap: unknown, set_2: unknown, fuel: unknown): unknown {
  const r = xanT14InvRound(names, smap, dmap, set_2, null);
  if (((head(r) === null) || (fuel <= 0n))) {
    return tail(r);
  } else {
    return xanT14InvFix(names, smap, dmap, tail(r), al_wrap((fuel - 1n)));
  }
}

/**
 * Every declared struct or ADT whose values carry a field invariant directly or through a nested field, so an
 * unchecked value of that type could break an invariant some `match` binder or accessor assumes.
 */
export function xanT14InvTypes(smap: unknown, dmap: unknown): unknown {
  const names = xanRevAppend(((smap === null) ? null : mapKeys(smap)), ((dmap === null) ? null : mapKeys(dmap)));
  return xanT14InvFix(names, smap, dmap, new Map(), al_wrap((1n + xanProperListLen(names))));
}

/**
 * True when a semantic kind carries an invariant anywhere: a refined or closed-union kind, or a struct or ADT kind
 * whose declaration (or any type argument) carries one.
 */
export function xanT14KindInvInP(stk: unknown, invSet: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const k = xanStripUtd(head(stk));
    if ((al_truthy(xanT12RefKP(k)) ||
      al_truthy(xanT12SymsetKP(k)) ||
      al_truthy(xanT18RefContainerKindP(k)))) {
      return true;
    } else if ((!(pairp(k) && al_truthy(xanProperListP(k))))) {
      return xanT14KindInvInP(tail(stk), invSet);
    } else if (((al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data"))) &&
      pairp(tail(k)) &&
      invSet.has(head(tail(k))))) {
      return true;
    } else {
      return xanT14KindInvInP(xanRevAppend(tail(k), tail(stk)), invSet);
    }
  }
}

/**
 * True when a parameter or field slot stores a struct or ADT whose invariant the receiver assumes; a bare refined or
 * closed-union slot is excluded, since its `requires` is proved at every call site, and container elements stay
 * unvalidated in the receiver anyway.
 */
export function xanT14SlotInvP(k: unknown, invSet: unknown): unknown {
  const kk = xanStripUtd(k);
  if ((!pairp(kk))) {
    return null;
  } else if (al_truthy(xanT18RefContainerKindP(kk))) {
    return true;
  } else if (((al_eq(head(kk), sym("struct")) || al_eq(head(kk), sym("data"))) && pairp(tail(kk)))) {
    return (invSet.has(head(tail(kk))) ? true : xanT14KindInvInP(tail(tail(kk)), invSet));
  } else if (al_eq(head(kk), sym("opt"))) {
    return xanT14SlotInvP(tail(kk), invSet);
  } else if ((al_eq(head(kk), sym("union")) || al_eq(head(kk), sym("tuple")))) {
    return xanT14SlotsInvP(tail(kk), invSet);
  } else {
    return null;
  }
}

/** True when any kind in a member list is an invariant-carrying slot. */
export function xanT14SlotsInvP(ks: unknown, invSet: unknown): unknown {
  if ((!pairp(ks))) {
    return null;
  } else if (al_truthy(xanT14SlotInvP(head(ks), invSet))) {
    return true;
  } else {
    return xanT14SlotsInvP(tail(ks), invSet);
  }
}

/** True when term `tid` is a `match` binder whose field invariant was assumed from a validated scrutinee. */
export function xanT14EvInvOkP(tid: unknown, evs: unknown): unknown {
  if ((evs === null)) {
    return null;
  } else if ((al_eq(al_at(head(evs), 0n), sym("inv-ok")) && (head(al_at(head(evs), 1n)) === tid))) {
    return true;
  } else {
    return xanT14EvInvOkP(tid, tail(evs));
  }
}

/**
 * Rejects an unvalidated argument for a slot that stores an invariant-carrying struct or ADT, unless the argument is
 * a `match` binder of a validated scrutinee: the receiver would otherwise assume the invariant of a value nothing
 * checked, laundering a forged payload into a trusted one.
 */
export function xanT14UtdInvArgs(aks: unknown, aids: unknown, st: unknown, pkinds: unknown, smap: unknown, dmap: unknown, what: unknown): unknown {
  if ((!al_truthy(xanAnyUtdP(aks)))) {
    return cons(true, null);
  } else {
    return xanT14UtdInvLoop(aks, aids, xanStEvs(st), pkinds, xanT14InvTypes(smap, dmap), what);
  }
}

/** Walks argument kinds against slot kinds for `xan-t14-utd-inv-args`. */
export function xanT14UtdInvLoop(aks: unknown, aids: unknown, evs: unknown, pkinds: unknown, invSet: unknown, what: unknown): unknown {
  if (((aks === null) || (pkinds === null) || (aids === null))) {
    return cons(true, null);
  } else if ((al_truthy(xanUtdP(head(aks))) &&
    al_truthy(xanT14SlotInvP(head(pkinds), invSet)) &&
    (!(al_truthy(xanT14EvInvOkP(head(aids), evs)))))) {
    return cons(
      null,
      ("Verification error: unvalidated argument passed to " + what + " where the slot type carries a field invariant nothing checked (fail closed)")
    );
  } else {
    return xanT14UtdInvLoop(tail(aks), tail(aids), evs, tail(pkinds), invSet, what);
  }
}

