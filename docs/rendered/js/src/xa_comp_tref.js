// [Alien pure view (js) | 149 fns, 0 structs | 0 effectful]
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}

/** Tests whether a lowercase effect token is the explicit empty effect set, which the effect normal form drops. */
function xaTrefPureTokP(e) {
  return al_equal(e, "!pure");
}

/**
 * Lowercase name (without `!`) of a symbol that is a valid effect variable, the def-header classifier's rule:
 * not `!pure`, `!unique`, a capability or an FBIP base; nil for anything else.
 */
function xaTrefEvarName(x) {
  if ((symbolp(x) && (!(x === null)))) {
    const raw = al_str(x);
    if (((al_len(raw) < 2n) ||
      (al_equal(al_at(raw, 0n), 33n) === null) ||
      (stringFind(raw, "/", 0n) >= 0n))) {
      return null;
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      if ((al_equal(low, "pure") ||
        al_equal(low, "unique") ||
        al_truthy(xaCapNameValidP(low)) ||
        al_truthy(xaTypeFbipBaseP(low)))) {
        return null;
      } else {
        return low;
      }
    }
  } else {
    return null;
  }
}

/** Tests whether a datum is an effect token symbol: a capability, `!pure` or an effect variable (never an FBIP base). */
function xaTrefEfftokP(x) {
  return (
    symbolp(x) &&
    (
      al_bool((!(x === null))) &&
      (
        al_bool((!(xaEffTokenName(x) === null))) &&
        al_bool((al_equal(stringDowncase(al_str(x)), "!unique") === null))
      )
    )
  );
}

/** Tests whether every element of a proper list is an effect token or a nested effect list. */
function xaTrefEfflistP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if (al_truthy(xaTrefEfftokP(head(xs)))) {
    return xaTrefEfflistP(tail(xs));
  } else if ((pairp(head(xs)) && al_truthy(xaTrefEfflistP1(head(xs))))) {
    return xaTrefEfflistP(tail(xs));
  } else {
    return null;
  }
}

/** Indirection keeping `xa-tref-efflist-p` free of non-tail direct self-recursion. */
function xaTrefEfflistP1(xs) {
  return xaTrefEfflistP(xs);
}

/**
 * Tests whether a datum is an effect argument of an impl head or a constraint: an effect token, or a non-empty
 * list of them (`(!io !fs)`). A type target never qualifies (uniqueness-annotated types are not effect tokens).
 */
function xaTrefEffargP(x) {
  if (symbolp(x)) {
    return xaTrefEfftokP(x);
  } else if (pairp(x)) {
    return (al_truthy(xaAsmProperListP(x)) ? xaTrefEfflistP(x) : null);
  } else {
    return null;
  }
}

/** Splits trailing effect arguments off an application's argument list, returning `(types . effect-args)`. */
function xaTrefSplitArgs(xs) {
  return xaTrefSplitArgsLoop(reverse(xs), null);
}

/** Walk of `xa-tref-split-args` over the reversed list, collecting effect arguments from the end. */
function xaTrefSplitArgsLoop(rxs, effs) {
  if ((pairp(rxs) && al_truthy(xaTrefEffargP(head(rxs))))) {
    return xaTrefSplitArgsLoop(tail(rxs), cons(head(rxs), effs));
  } else {
    return cons(reverse(rxs), effs);
  }
}

/** Tests whether string `a` sorts strictly before string `b` by byte value. */
function xaTrefStrLt(a, b) {
  return xaTrefStrLtLoop(a, b, 0n, al_len(a), al_len(b));
}

/** Byte walk of `xa-tref-str-lt`. */
function xaTrefStrLtLoop(a, b, i, na, nb) {
  if ((i >= nb)) {
    return null;
  } else if ((i >= na)) {
    return true;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xaTrefStrLtLoop(a, b, (i + 1n), na, nb);
  }
}

/** Inserts one string into a sorted, duplicate-free list. */
function xaTrefIns(s, xs, acc) {
  if ((xs === null)) {
    return xaObjWasmBs(acc, [s]);
  } else if (al_equal(s, head(xs))) {
    return xaObjWasmBs(acc, xs);
  } else if (al_truthy(xaTrefStrLt(s, head(xs)))) {
    return xaObjWasmBs(acc, cons(s, xs));
  } else {
    return xaTrefIns(s, tail(xs), cons(head(xs), acc));
  }
}

/**
 * Normal form of a raw effect clause under the substitution `sigma` (an AVL from `"!e"` to a normal-form set):
 * symbols, strings and nested lists are flattened, each variable in `sigma` replaced by its (already normal) set,
 * which is never substituted again, `!pure` dropped, duplicates removed and the result sorted. A variable `sigma`
 * does not bind stays as its own `"!e"` atom.
 */
function xaTrefNorm(raw, sigma) {
  return xaTrefNormLoop([raw], sigma, null);
}

/** Explicit-stack walk of `xa-tref-norm`. */
function xaTrefNormLoop(stk, sigma, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaTrefNormLoop(rem, sigma, acc);
    } else if (pairp(x)) {
      return xaTrefNormLoop(cons(head(x), cons(tail(x), rem)), sigma, acc);
    } else if ((symbolp(x) || stringp(x))) {
      const s = stringDowncase(al_str(x));
      const h = ((sigma === null) ? null : xaAvlGet(s, sigma));
      if (al_truthy(xaTrefPureTokP(s))) {
        return xaTrefNormLoop(rem, sigma, acc);
      } else if ((!(h === null))) {
        return xaTrefNormLoop(rem, sigma, xaTrefUnion(tail(h), acc));
      } else {
        return xaTrefNormLoop(rem, sigma, xaTrefIns(s, acc, null));
      }
    } else {
      return xaTrefNormLoop(rem, sigma, acc);
    }
  }
}

/** Union of two normal-form sets. */
function xaTrefUnion(as, bs) {
  if ((as === null)) {
    return bs;
  } else {
    return xaTrefUnion(tail(as), xaTrefIns(head(as), bs, null));
  }
}

/** Tests whether two normal-form sets are equal. */
function xaTrefSetEqP(as, bs) {
  return al_equal(formatSexp(as), formatSexp(bs));
}

/** Display text of a normal-form set for diagnostics: `!pure`, `!fs` or `(!fs !io)`. */
function xaTrefShow(set_2) {
  if ((set_2 === null)) {
    return "!pure";
  } else if ((tail(set_2) === null)) {
    return head(set_2);
  } else {
    return ("(" + (xaTrmpJoin(set_2, " ", "") + ")"));
  }
}

/**
 * Tests whether a normal-form set satisfies a required set under a variance: subset (covariant), superset
 * (contravariant) or equality (invariant).
 */
function xaTrefVarOkP(var_, eff, req) {
  if (al_equal(var_, "co")) {
    return xaTrEffSubsetP(eff, req);
  } else if (al_equal(var_, "contra")) {
    return xaTrEffSubsetP(req, eff);
  } else {
    return xaTrefSetEqP(eff, req);
  }
}

/** Diagnostic word of a variance string. */
function xaTrefVarWord(var_) {
  if (al_equal(var_, "co")) {
    return "covariant";
  } else if (al_equal(var_, "contra")) {
    return "contravariant";
  } else {
    return "invariant";
  }
}

/**
 * Effect parameters of a trait header `(T a ... !e ...)` as lowercase `"!e"` strings, validated: an effect
 * parameter carries no constraints, is a valid effect variable name and is declared once.
 */
function xaTrefHdrEps(xs, disp, seen, acc) {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) && al_truthy(xaSymBangP(head(head(xs)))))) {
    throw new Error(("Trait error: effect parameter " + (al_str(head(head(xs))) + (" of trait " + (disp + " cannot carry trait constraints")))));
  } else if ((xaSymBangP(head(xs)) === null)) {
    return xaTrefHdrEps(tail(xs), disp, seen, acc);
  } else {
    const nm = xaTrefEvarName(head(xs));
    const s = stringDowncase(al_str(head(xs)));
    if ((nm === null)) {
      throw new Error(("Trait error: invalid effect parameter " + (al_str(head(xs)) + (" in the header of trait " + disp))));
    } else if (al_truthy(xaSbHasP(s, seen))) {
      throw new Error(("Trait error: trait " + (disp + (" declares effect parameter " + (al_str(head(xs)) + " twice")))));
    } else {
      return xaTrefHdrEps(tail(xs), disp, xaAvlPut(s, true, seen), cons(s, acc));
    }
  }
}

/** The header of a trait with its effect parameters removed (the type parameter part `xa-trmp-chk-tparams` reads). */
function xaTrefHdrTypes(xs, acc) {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaSymBangP(head(xs)))) {
    return xaTrefHdrTypes(tail(xs), acc);
  } else if ((pairp(head(xs)) && al_truthy(xaSymBangP(head(head(xs)))))) {
    return xaTrefHdrTypes(tail(xs), acc);
  } else {
    return xaTrefHdrTypes(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Effect parameters `("!e" ...)` of a trait header read from the form alone (declaration-only: Pass A validates
 * them with `xa-tref-hdr-eps`), so a unit's interface instantiates them without the trait record.
 */
function xaTrefHdrEvars(xs, acc) {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrefEvarName(head(xs)))) {
    return xaTrefHdrEvars(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  } else {
    return xaTrefHdrEvars(tail(xs), acc);
  }
}

/**
 * Tests whether a normalized effect name is acceptable in a method clause: a capability, `!pure` or a declared
 * effect parameter of the trait.
 */
function xaTrefEffOkP(e, eps) {
  return al_or(
    xaTrefPureTokP(e),
    () => al_or(
      xaStrInListP(e, eps),
      () => (
        (al_len(e) > 1n)
          ? (al_equal(al_at(e, 0n), 33n) ? xaCapNameValidP(al_sub(e, 1n, al_len(e))) : null)
          : null
      )
    )
  );
}

/** Rule 2: every entry of a method effect clause is a capability, `!pure` or a declared effect parameter. */
function xaTrefChkClause(effs, eps, mdisp, tdisp) {
  if ((pairp(effs) === null)) {
    return true;
  } else if (al_truthy(xaTrefEffOkP(head(effs), eps))) {
    return xaTrefChkClause(tail(effs), eps, mdisp, tdisp);
  } else {
    throw new Error(("Trait error: undeclared effect variable " + (head(effs) + (" in method " + (mdisp + (" of trait " + tdisp))))));
  }
}

/**
 * Rule 3 companion: every effect variable written inside a method signature type (a `fn` effect slot) is a
 * declared effect parameter of the trait.
 */
function xaTrefChkSigVars(stk, eps, mdisp, tdisp) {
  if ((stk === null)) {
    return true;
  } else if (pairp(head(stk))) {
    return xaTrefChkSigVars(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), eps, mdisp, tdisp);
  } else if ((al_truthy(xaTrefEvarName(head(stk))) &&
    (xaStrInListP(stringDowncase(al_str(head(stk))), eps) === null))) {
    throw new Error(("Trait error: undeclared effect variable " + (stringDowncase(al_str(head(stk))) + (" in method " + (mdisp + (" of trait " + tdisp))))));
  } else {
    return xaTrefChkSigVars(tail(stk), eps, mdisp, tdisp);
  }
}

/**
 * Polarity walk of rule 5 over `((type . polarity) ...)`: an effect parameter in a `fn` effect slot or a method
 * clause is recorded at the current polarity, a `fn` parameter flips it. Returns the AVL `"!e|+"` / `"!e|-"`.
 */
function xaTrefOccLoop(stk, eps, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const ty = head(head(stk));
    const pol = tail(head(stk));
    const rem = tail(stk);
    if ((ty === null)) {
      return xaTrefOccLoop(rem, eps, acc);
    } else if ((symbolp(ty) || stringp(ty))) {
      const s = stringDowncase(al_str(ty));
      return xaTrefOccLoop(rem, eps, (
        al_truthy(xaStrInListP(s, eps))
          ? xaAvlPut((s + (al_truthy(pol) ? "|+" : "|-")), true, acc)
          : acc
      ));
    } else if ((pairp(ty) &&
      symbolp(head(ty)) &&
      al_equal(stringDowncase(al_str(head(ty))), "fn") &&
      pairp(tail(ty)))) {
      return xaTrefOccLoop(xaTrefOccFn(ty, pol, rem), eps, acc);
    } else if ((pairp(ty) &&
      (al_truthy(xaTrefCovHeadP(head(ty))) ||
        al_truthy(xaTrefStrsP(ty)) ||
        al_truthy(xaTrefEfflistP(ty))))) {
      return xaTrefOccLoop(xaFfiPushEnvExprs(ty, pol, rem), eps, acc);
    } else if (pairp(ty)) {
      return xaTrefOccLoop(xaFfiPushEnvExprs(tail(ty), pol, xaFfiPushEnvExprs(tail(ty), al_bool((!al_truthy(pol))), rem)), eps, acc);
    } else {
      return xaTrefOccLoop(rem, eps, acc);
    }
  }
}

/** Tests whether a list holds only strings (a parsed method effect clause). */
function xaTrefStrsP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && stringp(head(xs)))) {
    return xaTrefStrsP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Tests whether a type constructor head is a builtin container whose element types are read only (covariant
 * positions). Every other applied type, a user struct or data type or a dyn nominal whose own effect parameters
 * may be contravariant, counts its arguments at both polarities, so an effect parameter there is invariant.
 */
function xaTrefCovHeadP(h) {
  return (
    symbolp(h)
      ? (
        (!(h === null))
          ? xaStrIn(
            stringDowncase(al_str(h)),
            "list",
            "vec",
            "pvec",
            "?",
            "or",
            "tuple",
            "values",
            "map",
            "record",
            "future"
          )
          : null
      )
      : null
  );
}

/**
 * Pushes the parts of a `(fn (A ...) R [E])` type: arguments at the flipped polarity, result and effect slot at
 * the current one.
 */
function xaTrefOccFn(ty, pol, rem) {
  const args = nth(1n, ty);
  const tail_2 = tail(tail(ty));
  return xaFfiPushEnvExprs(
    (al_truthy(xaAsmProperListP(args)) ? args : [args]),
    al_bool((!al_truthy(pol))),
    xaFfiPushEnvExprs(tail_2, pol, rem)
  );
}

/** Seeds the polarity walk with each method: its clause and result positive, its parameters negative. */
function xaTrefOccSeed(recs, acc) {
  if ((recs === null)) {
    return acc;
  } else {
    const r = head(recs);
    return xaTrefOccSeed(tail(recs), cons(
      cons(nth(4n, r), true),
      cons(cons(nth(3n, r), true), xaFfiPushEnvExprs(xaTrmpPairTys(nth(2n, r), null), null, acc))
    ));
  }
}

/** Variance strings of each effect parameter from the polarity table, failing on a parameter no method uses. */
function xaTrefVariances(eps, occ, tdisp, acc) {
  if ((eps === null)) {
    return reverse(acc);
  } else {
    const e = head(eps);
    const p = xaSbHasP((e + "|+"), occ);
    const n = xaSbHasP((e + "|-"), occ);
    if (((p === null) && (n === null))) {
      throw new Error(("Trait error: effect parameter " + (e + (" of trait " + (tdisp + " is not used by any method")))));
    } else {
      return xaTrefVariances(tail(eps), occ, tdisp, cons(((al_truthy(p) && al_truthy(n)) ? "inv" : (al_truthy(p) ? "co" : "contra")), acc));
    }
  }
}

/**
 * Rules 2 to 5 over the parsed method records of one trait: validates every clause and signature effect variable
 * and returns the record slot `(eps variances)`, or nil for a trait without effect parameters.
 */
function xaTrefChkTrait(recs, eps, tdisp) {
  const _c = xaTrefChkRecs(recs, eps, tdisp);
  if ((eps === null)) {
    return null;
  } else {
    return [eps, xaTrefVariances(eps, xaTrefOccLoop(xaTrefOccSeed(recs, null), eps, null), tdisp, null)];
  }
}

/** Clause and signature checks of every method record. */
function xaTrefChkRecs(recs, eps, tdisp) {
  if ((recs === null)) {
    return true;
  } else {
    const r = head(recs);
    const _c = xaTrefChkClause(nth(4n, r), eps, nth(1n, r), tdisp);
    const _s = xaTrefChkSigVars([xaTrmpPairTys(nth(2n, r), null), nth(3n, r)], eps, nth(1n, r), tdisp);
    return xaTrefChkRecs(tail(recs), eps, tdisp);
  }
}

/** Effect slot `(eps variances)` of a trait record, or nil. */
function xaTrefTrecEff(trec) {
  return xaNthSafe(8n, trec);
}

/** Effect parameters `("!e" ...)` of a trait record. */
function xaTrefTrecEps(trec) {
  const s = xaTrefTrecEff(trec);
  if (pairp(s)) {
    return head(s);
  } else {
    return null;
  }
}

/** Variances of a trait record's effect parameters, in header order. */
function xaTrefTrecVars(trec) {
  const s = xaTrefTrecEff(trec);
  if (pairp(s)) {
    return nth(1n, s);
  } else {
    return null;
  }
}

/** A Wave-T15 trait record extended with its effect slot (slot 7 keeps the seeded defaulted list or nil). */
function xaTrefTrecWithEff(rec, eff) {
  if ((eff === null)) {
    return rec;
  } else {
    return xaAppendFast(rec, (al_equal(xaListLen(rec), 7n) ? [null, eff] : [eff]));
  }
}

/**
 * Substitutes the effect variables of `sigma` (an AVL `"!e"` -> normal-form set) inside a type or body: a bare
 * variable becomes its rendered set, an effect list mentioning one is re-normalized; quoted data is left alone.
 */
function xaTrefSubst(x, sigma) {
  if ((sigma === null)) {
    return x;
  } else if ((x === null)) {
    return x;
  } else if (symbolp(x)) {
    const h = xaAvlGet(stringDowncase(al_str(x)), sigma);
    if ((al_truthy(h) && al_truthy(xaSymBangP(x)))) {
      return xaTrStubCaps(tail(h));
    } else {
      return x;
    }
  } else if (pairp(x)) {
    if ((symbolp(head(x)) &&
      (!(head(x) === null)) &&
      al_equal(stringDowncase(al_str(head(x))), "quote"))) {
      return x;
    } else if ((al_truthy(xaAsmProperListP(x)) &&
      al_truthy(xaTrefEfflistP(x)) &&
      al_truthy(xaTrefMentionsP(x, sigma)))) {
      return xaTrStubCaps(xaTrefNorm(x, sigma));
    } else if ((symbolp(head(x)) &&
      (!(head(x) === null)) &&
      al_equal(stringDowncase(al_str(head(x))), "lambda"))) {
      return xaTrefDropPureClause(xaTrefSubstElems(x, sigma, null), null);
    } else {
      return xaTrefSubstElems(x, sigma, null);
    }
  } else {
    return x;
  }
}

/**
 * Substitutes inside each element of a list (an improper tail is kept as written), so only a whole list in an
 * element position is ever read as an effect list, never the tail of an enclosing one.
 */
function xaTrefSubstElems(xs, sigma, acc) {
  if (pairp(xs)) {
    return xaTrefSubstElems(tail(xs), sigma, cons(xaTrefSubst1(head(xs), sigma), acc));
  } else {
    return xaObjWasmBs(acc, xs);
  }
}

/** Tests whether a datum is the `!pure` symbol, which a definition or lambda clause may not spell out. */
function xaTrefPureSymP(x) {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), "!pure")));
}

/** Removes a `!pure` clause written right after `-> R` in a lambda form (left there by substituting a pure set). */
function xaTrefDropPureClause(xs, acc) {
  if ((pairp(xs) === null)) {
    return xaObjWasmBs(acc, xs);
  } else if ((symbolp(head(xs)) &&
    al_equal(al_str(head(xs)), "->") &&
    pairp(tail(xs)) &&
    pairp(tail(tail(xs))) &&
    al_truthy(xaTrefPureSymP(nth(2n, xs))))) {
    return xaObjWasmBs(acc, cons(head(xs), cons(nth(1n, xs), tail(tail(tail(xs))))));
  } else {
    return xaTrefDropPureClause(tail(xs), cons(head(xs), acc));
  }
}

/** Indirection keeping `xa-tref-subst` free of non-tail direct self-recursion. */
function xaTrefSubst1(x, sigma) {
  return xaTrefSubst(x, sigma);
}

/** Tests whether a flat or nested effect list names a variable bound by `sigma`. */
function xaTrefMentionsP(x, sigma) {
  if ((x === null)) {
    return null;
  } else if (pairp(x)) {
    return al_or(xaTrefMentionsP1(head(x), sigma), () => xaTrefMentionsP1(tail(x), sigma));
  } else if (symbolp(x)) {
    return al_bool((!(xaAvlGet(stringDowncase(al_str(x)), sigma) === null)));
  } else {
    return null;
  }
}

/** Indirection keeping `xa-tref-mentions-p` free of non-tail direct self-recursion. */
function xaTrefMentionsP1(x, sigma) {
  return xaTrefMentionsP(x, sigma);
}

/** Substitutes `sigma` in the declared types of a parsed parameter list `((name . type) ...)`. */
function xaTrefSubstPs(ps, sigma, acc) {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrefSubstPs(tail(ps), sigma, cons(cons(head(head(ps)), xaTrefSubst(tail(head(ps)), sigma)), acc));
  }
}

/** Replaces element `i` of a list. */
function xaTrefPutNth(xs, i, v, acc) {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if (al_equal(i, 0n)) {
    return xaObjWasmBs(acc, cons(v, tail(xs)));
  } else {
    return xaTrefPutNth(tail(xs), (i - 1n), v, cons(head(xs), acc));
  }
}

/**
 * Trait method records instantiated at one impl's effect substitution (rules 8 and 15): parameter and result
 * types, the effect clause (in normal form) and a default body all see `sigma`.
 */
function xaTrefSigmaRecs(recs, sigma, acc) {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    const r2 = xaTrefPutNth(r, 2n, xaTrefSubstPs(nth(2n, r), sigma, null), null);
    const r3 = xaTrefPutNth(r2, 3n, xaTrefSubst(nth(3n, r), sigma), null);
    const r4 = xaTrefPutNth(r3, 4n, xaTrefNorm(nth(4n, r), sigma), null);
    const r7 = ((xaNthSafe(7n, r) === null) ? r4 : xaTrefPutNth(r4, 7n, xaTrefSubst(nth(7n, r), sigma), null));
    return xaTrefSigmaRecs(tail(recs), sigma, cons(r7, acc));
  }
}

/**
 * A `def` tail `(params [-> R] [clause] body ...)` instantiated at `sigma` as `xa-tref-sigma-recs` instantiates a
 * method record: parameter and result types substituted, the clause in normal form (a pure one dropped, as a `def`
 * may not spell `!pure`) and the body kept as written. A nil `sigma` keeps the tail unchanged.
 */
function xaTrefSigTail(tl, sigma) {
  if (((sigma === null) || (pairp(tl) === null))) {
    return tl;
  } else {
    const sig = xaSplitDefunSig(tail(tl));
    const set_2 = (al_truthy(nth(2n, sig)) ? xaTrefNorm(nth(3n, sig), sigma) : null);
    const rest = ((set_2 === null) ? nth(4n, sig) : cons(xaTrStubCaps(set_2), nth(4n, sig)));
    return cons(
      xaTrefSubst(head(tl), sigma),
      (al_truthy(head(sig)) ? cons(sym("->"), cons(xaTrefSubst(nth(1n, sig), sigma), rest)) : rest)
    );
  }
}

/** Builds the substitution AVL from parallel lists of effect parameter names and normal-form sets. */
function xaTrefMkSigma(eps, sets, acc) {
  if ((eps === null)) {
    return acc;
  } else {
    return xaTrefMkSigma(tail(eps), (pairp(sets) ? tail(sets) : null), xaAvlPut(head(eps), (pairp(sets) ? head(sets) : null), acc));
  }
}

/** The trait application of an impl form exactly as written (effect arguments included). */
function xaTrefImplRawHdr(f) {
  if (al_truthy(xaTrmpPimplFormP(f))) {
    return nth(2n, f);
  } else if (pairp(tail(f))) {
    return nth(1n, f);
  } else {
    return null;
  }
}

/** Strips trailing effect arguments from a trait application `(Trait T ... E ...)`. */
function xaTrefStripApp(h) {
  if ((pairp(h) && pairp(tail(h)))) {
    return cons(head(h), head(xaTrefSplitArgs(tail(h))));
  } else {
    return h;
  }
}

/** Trailing effect arguments of an impl form's trait application. */
function xaTrefImplEffargs(f) {
  const h = xaTrefImplRawHdr(f);
  if ((pairp(h) && pairp(tail(h)))) {
    return tail(xaTrefSplitArgs(tail(h)));
  } else {
    return null;
  }
}

/** Tests whether a datum is the `:where` keyword. */
function xaTrefWhereKwP(x) {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":where")));
}

/**
 * Splits a parameterized impl's parameter list into `(type-params effect-params where-constraints)`, the effect
 * parameters as validated lowercase `"!e"` strings.
 */
function xaTrefPimplSplit(xs, tdisp, tps, eps, seen) {
  if ((pairp(xs) === null)) {
    return [reverse(tps), reverse(eps), null];
  } else if (al_truthy(xaTrefWhereKwP(head(xs)))) {
    return [reverse(tps), reverse(eps), tail(xs)];
  } else if (al_truthy(xaSymBangP(head(xs)))) {
    const nm = xaTrefEvarName(head(xs));
    const s = stringDowncase(al_str(head(xs)));
    if (((nm === null) || al_truthy(xaSbHasP(s, seen)))) {
      throw new Error(("Impl error: invalid effect parameter " + (al_str(head(xs)) + (" of impl of trait " + tdisp))));
    } else {
      return xaTrefPimplSplit(tail(xs), tdisp, tps, cons(s, eps), xaAvlPut(s, true, seen));
    }
  } else {
    return xaTrefPimplSplit(tail(xs), tdisp, cons(head(xs), tps), eps, seen);
  }
}

/**
 * Normal form of one effect argument, every variable it names checked against the declared effect parameters
 * `ieps` (a concrete impl declares none, so any variable fails with the rule 7 message).
 */
function xaTrefEffargSet(a, ieps, tdisp, tydisp, pimpl) {
  const set_2 = xaTrefNorm(a, null);
  return xaTrefChkSetVars(set_2, set_2, ieps, tdisp, tydisp, pimpl);
}

/** Variable check of `xa-tref-effarg-set`, returning the set. */
function xaTrefChkSetVars(xs, set_2, ieps, tdisp, tydisp, pimpl) {
  if ((xs === null)) {
    return set_2;
  } else if ((al_truthy(xaTrefEffOkP(head(xs), null)) || al_truthy(xaStrInListP(head(xs), ieps)))) {
    return xaTrefChkSetVars(tail(xs), set_2, ieps, tdisp, tydisp, pimpl);
  } else if ((pimpl === null)) {
    throw new Error(("Impl error: concrete impl of trait " + (tdisp + (" for " + (tydisp + (" cannot use effect variable " + head(xs)))))));
  } else {
    throw new Error(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" uses undeclared effect variable " + head(xs)))))));
  }
}

/** Normal-form sets of a list of effect arguments. */
function xaTrefEffargSets(as, ieps, tdisp, tydisp, pimpl, acc) {
  if ((pairp(as) === null)) {
    return reverse(acc);
  } else {
    return xaTrefEffargSets(tail(as), ieps, tdisp, tydisp, pimpl, cons(xaTrefEffargSet(head(as), ieps, tdisp, tydisp, pimpl), acc));
  }
}

/** Pads a list of sets with pure sets up to length n. */
function xaTrefPad(sets, n, acc) {
  if ((n <= 0n)) {
    return reverse(acc);
  } else if (pairp(sets)) {
    return xaTrefPad(tail(sets), (n - 1n), cons(head(sets), acc));
  } else {
    return xaTrefPad(null, (n - 1n), cons(null, acc));
  }
}

/**
 * Parses the `:where` effect constraints of a parameterized impl or a generic header into
 * `((trait-low (type ...) (set ...)) ...)`; equality constraints are skipped and every variable a set names
 * must be one of `ieps`.
 */
function xaTrefWcons(cs, ieps, ctxname, ctx, acc) {
  if ((pairp(cs) === null)) {
    return reverse(acc);
  } else if (((pairp(head(cs)) === null) ||
    al_truthy(xaTrmpEqConP(head(cs))) ||
    (symbolp(head(head(cs))) === null))) {
    return xaTrefWcons(tail(cs), ieps, ctxname, ctx, acc);
  } else {
    const c = head(cs);
    const tlow = stringDowncase(al_str(head(c)));
    const sp = xaTrefSplitArgs(tail(c));
    const trec = xaTrmpTrec(tlow, ctx);
    const n = xaListLen(xaTrefTrecEps(trec));
    const _n = (
      (xaListLen(tail(sp)) > n)
        ? (() => { throw new Error(("Type error: constraint " + (formatSexp(c) + (" in " + (ctxname + (" gives more effect arguments than trait " + (al_str(head(c)) + " declares"))))))); })()
        : true
    );
    const sets = xaTrefPad(xaTrefWcSets(tail(sp), ieps, c, ctxname, null), n, null);
    return xaTrefWcons(tail(cs), ieps, ctxname, ctx, cons([tlow, head(sp), sets], acc));
  }
}

/** Normal-form effect arguments of one constraint, variables checked against `ieps`. */
function xaTrefWcSets(as, ieps, c, ctxname, acc) {
  if ((pairp(as) === null)) {
    return reverse(acc);
  } else {
    const set_2 = xaTrefNorm(head(as), null);
    const bad = xaTrefFirstUndeclared(set_2, ieps);
    if (al_truthy(bad)) {
      throw new Error(("Type error: undeclared effect variable " + (bad + (" in constraint " + (formatSexp(c) + (" of " + ctxname))))));
    } else {
      return xaTrefWcSets(tail(as), ieps, c, ctxname, cons(set_2, acc));
    }
  }
}

/** First entry of a set that is neither a capability nor one of `ieps`, or nil. */
function xaTrefFirstUndeclared(set_2, ieps) {
  if ((set_2 === null)) {
    return null;
  } else if ((al_truthy(xaTrefEffOkP(head(set_2), null)) || al_truthy(xaStrInListP(head(set_2), ieps)))) {
    return xaTrefFirstUndeclared(tail(set_2), ieps);
  } else {
    return head(set_2);
  }
}

/** Tests whether an effect parameter occurs in the effect position of a parsed constraint list. */
function xaTrefDeterminedP(e, wcons) {
  if ((wcons === null)) {
    return null;
  } else if (al_truthy(xaTrefInSetsP(e, nth(2n, head(wcons))))) {
    return true;
  } else {
    return xaTrefDeterminedP(e, tail(wcons));
  }
}

/** Tests whether a name occurs in any set of a list. */
function xaTrefInSetsP(e, sets) {
  if ((sets === null)) {
    return null;
  } else if (al_truthy(xaStrInListP(e, head(sets)))) {
    return true;
  } else {
    return xaTrefInSetsP(e, tail(sets));
  }
}

/** Rule 9: every effect parameter of a parameterized impl is determined by one of its `:where` constraints. */
function xaTrefChkDetermined(ieps, wcons, tdisp) {
  if ((ieps === null)) {
    return true;
  } else if (al_truthy(xaTrefDeterminedP(head(ieps), wcons))) {
    return xaTrefChkDetermined(tail(ieps), wcons, tdisp);
  } else {
    throw new Error(("Impl error: effect parameter " + (head(ieps) + (" of impl of trait " + (tdisp + " is not determined by a :where constraint")))));
  }
}

/** Rule 10: a constraint shorthand `(a Trait)` naming an effect-parameterized trait is rejected. */
function xaTrefChkShorthand(cps, ctxname, ctx) {
  if ((cps === null)) {
    return true;
  } else {
    const _c = xaTrefChkShort1(head(head(cps)), tail(head(cps)), ctxname, ctx);
    return xaTrefChkShorthand(tail(cps), ctxname, ctx);
  }
}

/** Checks the traits of one shorthand-constrained parameter. */
function xaTrefChkShort1(v, ts, ctxname, ctx) {
  if ((ts === null)) {
    return true;
  } else if (pairp(xaTrefTrecEps(xaTrmpTrec(stringDowncase(al_str(head(ts))), ctx)))) {
    const tn = al_str(head(ts));
    throw new Error(("Type error: constraint (" + (v + (" " + (tn + (") in " + (ctxname + (" must give the effect arguments of trait " + (tn + ("; write :where (" + (tn + (" " + (v + " !e)")))))))))))));
  } else {
    return xaTrefChkShort1(v, tail(ts), ctxname, ctx);
  }
}

/**
 * Adds the traits of every unary `:where` constraint `(Trait v)` to the matching impl variable's bound list, so
 * instance selection checks them like shorthand bounds.
 */
function xaTrefMergeIvars(ivars, wcons, acc) {
  if ((ivars === null)) {
    return reverse(acc);
  } else {
    const v = head(ivars);
    return xaTrefMergeIvars(tail(ivars), wcons, cons(cons(head(v), xaAppendFast(tail(v), xaTrefUnaryTraits(head(v), wcons, null))), acc));
  }
}

/** Trait names of the unary constraints naming one variable. */
function xaTrefUnaryTraits(v, wcons, acc) {
  if ((wcons === null)) {
    return reverse(acc);
  } else if (((tail(nth(1n, head(wcons))) === null) &&
    symbolp(head(nth(1n, head(wcons)))) &&
    al_equal(stringDowncase(al_str(head(nth(1n, head(wcons))))), v))) {
    return xaTrefUnaryTraits(v, tail(wcons), cons(head(head(wcons)), acc));
  } else {
    return xaTrefUnaryTraits(v, tail(wcons), acc);
  }
}

/**
 * Effect analysis of one impl: validates its effect arguments, effect parameters and `:where` constraints and
 * returns `(sigma sets ieps wcons)`, `sigma` binding the trait's effect parameters to the impl's arguments.
 */
function xaTrefImplEff(f, trec, tdisp, tydisp, pimpl, ieps, wcs, ctx) {
  const teps = xaTrefTrecEps(trec);
  const eargs = xaTrefImplEffargs(f);
  const _k = (
    (xaListLen(eargs) > xaListLen(teps))
      ? (() => { throw new Error(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" gives " + (al_str(xaListLen(eargs)) + (" effect arguments, but the trait declares " + (al_str(xaListLen(teps)) + " effect parameters"))))))))); })()
      : true
  );
  const sets = xaTrefPad(xaTrefEffargSets(eargs, ieps, tdisp, tydisp, pimpl, null), xaListLen(teps), null);
  const wcons = xaTrefWcons(wcs, ieps, ("impl of trait " + tdisp), ctx, null);
  const _d = xaTrefChkDetermined(ieps, wcons, tdisp);
  return [xaTrefMkSigma(teps, sets, null), sets, ieps, wcons];
}

/**
 * Header symbols a parameterized impl's templates take: its type parameters (shorthand bounds kept), its effect
 * parameters and its `:where` tail, so Pass B checks the constraints like any constrained generic.
 */
function xaTrefPimplHps(hps, ieps, wcs) {
  return xaAppendFast(
    hps,
    xaAppendFast(xaMacStrsToSyms(ieps, null), (pairp(wcs) ? cons(sym(":where"), wcs) : null))
  );
}

/**
 * Registers one impl's effect record: `ie:<trait>|<ident>` -> sets for a concrete impl, `pe:<trait>|<comp>` ->
 * `(ieps sets wcons)` for a parameterized one; an impl of a trait without effect parameters records nothing.
 */
function xaTrefReg(tlow, trec, pimpl, ident, comp, ie, ctx) {
  if ((xaTrefTrecEps(trec) === null)) {
    return ctx;
  } else if (al_truthy(pimpl)) {
    return xaAvlPut(("pe:" + xaTrK2(tlow, comp)), [nth(2n, ie), nth(1n, ie), nth(3n, ie)], ctx);
  } else {
    return xaAvlPut(("ie:" + xaTrK2(tlow, ident)), nth(1n, ie), ctx);
  }
}

/**
 * Normal-form effect sets of the instance of a trait at a concrete tuple, one per effect parameter: a concrete
 * impl's recorded arguments, a parameterized impl's arguments with its determined parameters bound to the union
 * of their constraints' instance effects, and pure sets for an impl with no record (Wave-T11 seeding).
 */
function xaTrefInstEffs(tlow, tys, ctx, d) {
  const trec = xaTrmpTrec(tlow, ctx);
  const n = xaListLen(xaTrefTrecEps(trec));
  const ident = xaTrmpTupleIdent(tys);
  const ie = ((al_truthy(ident) && (n > 0n)) ? xaAvlGet(("ie:" + xaTrK2(tlow, ident)), ctx) : null);
  if (al_equal(n, 0n)) {
    return null;
  } else if ((!(ie === null))) {
    return tail(ie);
  } else if (((d > xaTrDepthCap()) ||
    (al_truthy(ident) && al_truthy(xaSbHasP(("i:" + xaTrK2(tlow, ident)), ctx))))) {
    return xaTrefPad(null, n, null);
  } else {
    return xaTrefPimplEffs(tlow, tys, n, ctx, d);
  }
}

/** The parameterized-impl case of `xa-tref-inst-effs`. */
function xaTrefPimplEffs(tlow, tys, n, ctx, d) {
  const pm = xaTrmpMatchPimpl(tys, xaTrmpPpOf(tlow, ctx));
  const pe = (
    (pm === null)
      ? null
      : xaAvlGet(("pe:" + xaTrK2(tlow, xaTrmpPatternsComp(head(head(pm)), null))), ctx)
  );
  if ((pe === null)) {
    return xaTrefPad(null, n, null);
  } else {
    const info = tail(pe);
    const sigma = xaTrefDetSigma(nth(0n, info), nth(2n, info), tail(pm), ctx, d, null);
    return xaTrefPad(xaTrefNormSets(nth(1n, info), sigma, null), n, null);
  }
}

/** Normal forms of a list of sets under a substitution. */
function xaTrefNormSets(sets, sigma, acc) {
  if ((sets === null)) {
    return reverse(acc);
  } else {
    return xaTrefNormSets(tail(sets), sigma, cons(xaTrefNorm(head(sets), sigma), acc));
  }
}

/**
 * Binds each determined effect parameter to the union, over the constraints naming it, of the constraint
 * instance's effects at that position; `env` instantiates the constraints' type arguments.
 */
function xaTrefDetSigma(eps, wcons, env, ctx, d, acc) {
  if ((eps === null)) {
    return acc;
  } else {
    return xaTrefDetSigma(tail(eps), wcons, env, ctx, d, xaAvlPut(head(eps), xaTrefDetUnion(head(eps), wcons, env, ctx, d, null), acc));
  }
}

/** Union of the instance effects at every constraint position naming one parameter. */
function xaTrefDetUnion(e, wcons, env, ctx, d, acc) {
  if ((wcons === null)) {
    return acc;
  } else {
    const w = head(wcons);
    const sets = nth(2n, w);
    const hit = xaTrefInSetsP(e, sets);
    const inst = (
      al_truthy(hit)
        ? xaTrefInstEffs1(head(w), xaTrefSubstTys(nth(1n, w), env, null), ctx, (d + 1n))
        : null
    );
    return xaTrefDetUnion(e, tail(wcons), env, ctx, d, (al_truthy(hit) ? xaTrefUnionAt(e, sets, inst, acc) : acc));
  }
}

/** Indirection keeping `xa-tref-inst-effs` free of direct self-recursion through the determination walk. */
function xaTrefInstEffs1(tlow, tys, ctx, d) {
  return xaTrefInstEffs(tlow, tys, ctx, d);
}

/** Adds to `acc` the instance set of each position whose constraint set names `e`. */
function xaTrefUnionAt(e, sets, inst, acc) {
  if ((sets === null)) {
    return acc;
  } else if (al_truthy(xaStrInListP(e, head(sets)))) {
    return xaTrefUnionAt(e, tail(sets), (pairp(inst) ? tail(inst) : null), xaTrefUnion((pairp(inst) ? head(inst) : null), acc));
  } else {
    return xaTrefUnionAt(e, tail(sets), (pairp(inst) ? tail(inst) : null), acc);
  }
}

/** Instantiates a list of types at a substitution. */
function xaTrefSubstTys(tys, env, acc) {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    return xaTrefSubstTys(tail(tys), env, cons(xaTrSubstEnv(head(tys), env), acc));
  }
}

/** `"!e"` strings of a list of bare effect parameter names (`xa-parse-fn-hdr` reports them without the `!`). */
function xaTrefBangNames(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaTrefBangNames(tail(xs), cons(("!" + head(xs)), acc));
  }
}

/** Bare names of the header effect parameters `effenv` does not determine (they stay in a specialized header). */
function xaTrefUndet(names, effenv, acc) {
  if ((names === null)) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(("!" + head(names)), effenv))) {
    return xaTrefUndet(tail(names), effenv, acc);
  } else {
    return xaTrefUndet(tail(names), effenv, cons(head(names), acc));
  }
}

/**
 * The determined effect parameters of one specialization (rule 13) as an AVL `"!e"` -> set, after checking every
 * effect constraint by variance (rule 12) at the specialization's types.
 */
function xaTrefSpecEffenv(econs, eps, tyenv, fname, ctx) {
  if ((econs === null)) {
    return null;
  } else {
    const det = xaTrefDetSigma(xaTrefDetOnly(eps, econs, null), econs, tyenv, ctx, 0n, null);
    const _c = xaTrefChkEcons(econs, tyenv, det, fname, ctx);
    return det;
  }
}

/** The effect parameters of a list that some constraint determines. */
function xaTrefDetOnly(eps, econs, acc) {
  if ((eps === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrefDeterminedP(head(eps), econs))) {
    return xaTrefDetOnly(tail(eps), econs, cons(head(eps), acc));
  } else {
    return xaTrefDetOnly(tail(eps), econs, acc);
  }
}

/** Rule 12 over every effect constraint of a specialization. */
function xaTrefChkEcons(econs, tyenv, det, fname, ctx) {
  if ((econs === null)) {
    return true;
  } else {
    const w = head(econs);
    const tys = xaTrefSubstTys(nth(1n, w), tyenv, null);
    const trec = xaTrmpTrec(head(w), ctx);
    const inst = xaTrefInstEffs(head(w), tys, ctx, 0n);
    const _c = xaTrefChkPositions(xaTrefTrecEps(trec), xaTrefTrecVars(trec), inst, nth(2n, w), det, xaTrTraitDisp(head(w), ctx), tys, fname);
    return xaTrefChkEcons(tail(econs), tyenv, det, fname, ctx);
  }
}

/** Variance check of each effect position of one constraint at its instance effects. */
function xaTrefChkPositions(teps, vars, inst, sets, det, tdisp, tys, fname) {
  if (((teps === null) || (pairp(sets) === null))) {
    return true;
  } else {
    const eff = (pairp(inst) ? head(inst) : null);
    const req = xaTrefNorm(head(sets), det);
    const var_ = (pairp(vars) ? head(vars) : "inv");
    if (al_truthy(xaTrefVarOkP(var_, eff, req))) {
      return xaTrefChkPositions(tail(teps), (pairp(vars) ? tail(vars) : null), (pairp(inst) ? tail(inst) : null), tail(sets), det, tdisp, tys, fname);
    } else {
      throw new Error(xaFfiJoinStrs(
  [
    "Type error: impl ",
    tdisp,
    " for ",
    ((tail(tys) === null) ? xaTrTyShow(head(tys)) : xaTrmpTupleShow(tys)),
    " has effects ",
    xaTrefShow(eff),
    " incompatible with ",
    xaTrefShow(req),
    " required by ",
    fname,
    " (",
    xaTrefVarWord(var_),
    " effect parameter ",
    head(teps),
    ")"
  ],
  ""
));
    }
  }
}

/**
 * Effect constraints `((trait (type ...) (set ...)) ...)` of a definition header's `:where` tail, the variables
 * checked against the header's own effect parameters.
 */
function xaTrefHdrEcons(hdr, eps, fname, ctx) {
  const where = (pairp(hdr) ? xaTrmpSplitWhere(tail(hdr)) : null);
  if ((where === null)) {
    return null;
  } else {
    return xaTrefWcons(where, xaTrefBangNames(eps, null), fname, ctx, null);
  }
}

/** One specialization's pieces with the determined effects substituted: `(params ret-spec clause body)`. */
function xaTrefSpecParts(g, effenv) {
  return [
    xaTrefSubst(nth(2n, g), effenv),
    xaTrefSubst(nth(4n, g), effenv),
    xaTrefSubst(nth(6n, g), effenv),
    xaTrefSubstBody(nth(7n, g), effenv)
  ];
}

/**
 * Substitutes determined effects inside a body's type positions only: lambda headers (parameter types, result
 * type and effect clause), `pack-dyn` specs, and typed `let`/`let*`/`par-let`/`bind`/`mv-let` binders.
 * Expressions are walked but never rewritten, so a variable that happens to be spelled `!e` keeps its name.
 */
function xaTrefSubstBody(x, sigma) {
  if (((sigma === null) || (pairp(x) === null))) {
    return x;
  } else if (al_truthy(xaTrdynHeadP(x, "quote"))) {
    return x;
  } else if ((al_truthy(xaTrdynHeadP(x, "pack-dyn")) && pairp(tail(x)) && al_truthy(xaAsmProperListP(x)))) {
    return cons(
      head(x),
      cons(xaTrefSubst(nth(1n, x), sigma), xaTrefSubstBodyElems(tail(tail(x)), sigma, null))
    );
  } else if ((al_truthy(xaTrdynHeadP(x, "lambda")) && pairp(tail(x)) && al_truthy(xaAsmProperListP(x)))) {
    const body = nth(4n, xaParseLambdaHdr(tail(x)));
    const nh = (xaListLen(x) - xaListLen(body));
    return xaTrefDropPureClause(xaAppendFast(
      xaTrefSubst(xaListHeadNAcc(x, nh, null), sigma),
      xaTrefSubstBodyElems(body, sigma, null)
    ), null);
  } else if (((al_truthy(xaTrdynHeadP(x, "let")) ||
      al_truthy(xaTrdynHeadP(x, "let*")) ||
      al_truthy(xaTrdynHeadP(x, "par-let"))) &&
    pairp(tail(x)) &&
    al_truthy(xaAsmProperListP(nth(1n, x))))) {
    return cons(
      head(x),
      cons(xaTrefSubstBnds(nth(1n, x), sigma, null), xaTrefSubstBodyElems(tail(tail(x)), sigma, null))
    );
  } else if (((al_truthy(xaTrdynHeadP(x, "bind")) || al_truthy(xaTrdynHeadP(x, "mv-let"))) &&
    pairp(tail(x)) &&
    al_truthy(xaAsmProperListP(nth(1n, x))))) {
    return cons(
      head(x),
      cons(xaTrefSubstParams(nth(1n, x), sigma, null), xaTrefSubstBodyElems(tail(tail(x)), sigma, null))
    );
  } else {
    return xaTrefSubstBodyElems(x, sigma, null);
  }
}

/** Typed `bind` / `mv-let` parameter entries `(name T ...)` with `T` substituted and refinement predicates walked. */
function xaTrefSubstParams(ps, sigma, acc) {
  if ((pairp(ps) === null)) {
    return xaRevPrepend(acc, ps);
  } else {
    const p = head(ps);
    return xaTrefSubstParams(tail(ps), sigma, cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(
            head(p),
            cons(xaTrefSubst(nth(1n, p), sigma), xaTrefSubstBodyElems(tail(tail(p)), sigma, null))
          )
          : p
      ),
      acc
    ));
  }
}

/** `xa-tref-subst-body` over each element of a list (a dotted tail kept as written). */
function xaTrefSubstBodyElems(xs, sigma, acc) {
  if (pairp(xs)) {
    return xaTrefSubstBodyElems(tail(xs), sigma, cons(xaTrefSubstBody1(head(xs), sigma), acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/** Indirection keeping `xa-tref-subst-body` free of non-tail direct self-recursion. */
function xaTrefSubstBody1(x, sigma) {
  return xaTrefSubstBody(x, sigma);
}

/** Typed `let` binders `((name T) init)` with `T` substituted; every init walked as a body. */
function xaTrefSubstBnds(bs, sigma, acc) {
  if ((pairp(bs) === null)) {
    return xaRevPrepend(acc, bs);
  } else {
    const b = head(bs);
    return xaTrefSubstBnds(tail(bs), sigma, cons(
      (
        (pairp(b) && pairp(tail(b)))
          ? [
            (
              (pairp(head(b)) && pairp(tail(head(b))))
                ? [head(head(b)), xaTrefSubst(nth(1n, head(b)), sigma)]
                : head(b)
            ),
            xaTrefSubstBody1(nth(1n, b), sigma)
          ]
          : b
      ),
      acc
    ));
  }
}

/**
 * Effect sets the in-scope constraint of the current template gives an effect-parameterized trait at a tuple
 * (rule 14), or `'none` when no constraint of the template matches it.
 */
function xaTrefScopeSets(tlow, tuple_2, tps, ctx) {
  const g = xaAvlGet(("g:" + xaTrmpCurFn(tps)), ctx);
  if ((g === null)) {
    return sym("none");
  } else {
    const keys = xaTrmpKeys(tuple_2, null);
    const econs = xaNthSafe(14n, tail(g));
    const r = xaTrefFindEcon(tlow, keys, econs);
    if (al_eq(r, sym("none"))) {
      return xaTrefSuperScope(tlow, keys, econs, econs, ctx);
    } else {
      return r;
    }
  }
}

/** Sets of the first constraint of a list naming `tlow` at the type keys `keys`, or `'none`. */
function xaTrefFindEcon(tlow, keys, econs) {
  if ((econs === null)) {
    return sym("none");
  } else if ((al_equal(head(head(econs)), tlow) && al_equal(keys, xaTrmpKeys(nth(1n, head(econs)), null)))) {
    return nth(2n, head(econs));
  } else {
    return xaTrefFindEcon(tlow, keys, tail(econs));
  }
}

/**
 * Stub of a trait call on an open tuple inside a check copy (rule 14), with the method's effects and signature
 * instantiated at the in-scope constraint's effect arguments, as `(form type state)`. The call goes to a generated
 * private polymorphic stub function (`xa-tref-stub-fn`), so a callback carrying the template's effect variable is
 * an effect-checked argument of a direct call. When no constraint matches, the trait's own variables stay and the
 * capability checker rejects them (fail closed).
 */
function xaTrefStub(tlow, trec, mrec, ptys, rty, args, tuple_2, tps, ctx, st) {
  const teps = xaTrefTrecEps(trec);
  const sets = ((teps === null) ? sym("none") : xaTrefScopeSets(tlow, tuple_2, tps, ctx));
  if (al_eq(sets, sym("none"))) {
    return [xaTrmpStubCall(mrec, ptys, rty, args), rty, st];
  } else {
    const sigma = xaTrefMkSigma(teps, sets, null);
    const effs = xaTrefNorm(nth(4n, mrec), sigma);
    const r = xaTrefStubFn(tlow, nth(1n, mrec), xaTrefSubst(ptys, sigma), xaTrefSubst(rty, sigma), effs, tps, st);
    return [xaTrefWrapCharge(effs, cons(stringToSymbol(head(r)), args)), xaTrefSubst(rty, sigma), tail(r)];
  }
}

/**
 * Wraps a check-copy call so the copy is charged `effs` (rule 14): a zero-argument typed stub of type
 * `(fn () i64 effs)` is called first, so a template that does not declare the instantiated effect variables
 * fails the capability check however the wrapped call binds its own effect parameters.
 */
function xaTrefWrapCharge(effs, form) {
  if ((effs === null)) {
    return form;
  } else {
    const fty = [sym("fn"), null, sym("i64"), xaTrStubCaps(effs)];
    const lam = [sym("lambda"), null, sym("->"), sym("i64"), [sym("error"), "unreachable effect charge"]];
    return [
      sym("progn"),
      [
        sym("let"),
        [[sym("__xat_stub"), [sym("__xa_uniq"), null, lam, [sym("quote"), fty]]]],
        [sym("funcall"), sym("__xat_stub")]
      ],
      form
    ];
  }
}

/**
 * Effects a constrained generic call inside a check copy is charged (rule 14): the callee's declared clause with
 * each of its determined effect parameters mapped to the caller's in-scope constraint sets at the call's types;
 * parameters no in-scope constraint determines are left to the callee's own call-site binding.
 */
function xaTrefGenCharge(g, benv, tps, ctx) {
  const econs = xaNthSafe(14n, g);
  const sigma = ((econs === null) ? null : xaTrefGenSigma(econs, benv, tps, ctx, null));
  if ((sigma === null)) {
    return null;
  } else {
    return xaTrefNorm(xaTrefKeepMapped(xaTrefNorm(nth(6n, g), null), xaTrefBangNames(nth(11n, g), null), sigma, null), sigma);
  }
}

/** Maps each callee effect parameter a constraint position names alone to the caller's set at that position. */
function xaTrefGenSigma(econs, benv, tps, ctx, acc) {
  if ((econs === null)) {
    return acc;
  } else {
    const w = head(econs);
    const tys = xaTrefSubstTys(nth(1n, w), benv, null);
    const sets = xaTrefScopeSets(head(w), tys, tps, ctx);
    return xaTrefGenSigma(tail(econs), benv, tps, ctx, (al_eq(sets, sym("none")) ? acc : xaTrefPosMap(nth(2n, w), sets, acc)));
  }
}

/** Binds `"!e"` -> caller set for each position whose callee set is exactly one variable. */
function xaTrefPosMap(csets, sets, acc) {
  if (((csets === null) || (pairp(sets) === null))) {
    return acc;
  } else if ((pairp(head(csets)) &&
    (tail(head(csets)) === null) &&
    al_truthy(xaTrefEvarName(stringToSymbol(head(head(csets))))))) {
    return xaTrefPosMap(tail(csets), tail(sets), xaAvlPut(
      head(head(csets)),
      xaTrefUnion(head(sets), (() => {
        const h = xaAvlGet(head(head(csets)), acc);
        if (al_truthy(h)) {
          return tail(h);
        } else {
          return null;
        }
      })()),
      acc
    ));
  } else {
    return xaTrefPosMap(tail(csets), tail(sets), acc);
  }
}

/**
 * Drops the callee's own effect parameters that `sigma` does not map from a set (before substitution, so a
 * caller variable spelled like a callee one is never dropped).
 */
function xaTrefKeepMapped(set_2, ceps, sigma, acc) {
  if ((set_2 === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaStrInListP(head(set_2), ceps)) && (xaSbHasP(head(set_2), sigma) === null))) {
    return xaTrefKeepMapped(tail(set_2), ceps, sigma, acc);
  } else {
    return xaTrefKeepMapped(tail(set_2), ceps, sigma, cons(head(set_2), acc));
  }
}

/**
 * The private stub function for one instantiated method signature, built once per signature: header type
 * parameters are the template variables the signature mentions, header effect parameters its effect variables,
 * and its body never runs (check copies are dead code). Returns `(name . state)`.
 */
function xaTrefStubFn(tlow, m, ptys, rty, effs, tps, st) {
  const key = ("stb:" + formatSexp([tlow, m, ptys, rty, effs]));
  const hit = xaAvlGet(key, nth(0n, st));
  if (al_truthy(hit)) {
    return cons(tail(hit), st);
  } else {
    const old = xaAvlGet(" ?dynths", nth(0n, st));
    const name = ("__xat_stub_" + (xaTrZenc(tlow) + ("_" + (xaTrZenc(xaTrBaseName(m)) + ("_" + al_str(xaListLen(((old === null) ? null : tail(old)))))))));
    const tvs = xaTrefOpenSyms([ptys, rty], tps, null);
    const evs = xaTrefEvarSyms([ptys, rty, effs], null);
    const hdr = (
      ((tvs === null) && (evs === null))
        ? stringToSymbol(name)
        : cons(stringToSymbol(name), xaAppendFast(tvs, evs))
    );
    const body = [[sym("error"), ("unreachable trait method stub " + m)]];
    const tail_2 = ((effs === null) ? body : cons(xaTrStubCaps(effs), body));
    const f = cons(
      sym("defun-local"),
      cons(hdr, cons(xaTrStubParams(ptys, 0n, null), cons(sym("->"), cons(rty, tail_2))))
    );
    const s0 = xaAvlPut(key, name, nth(0n, st));
    return cons(
      name,
      [xaAvlPut(" ?dynths", cons(f, ((old === null) ? null : tail(old))), s0), nth(1n, st), nth(2n, st)]
    );
  }
}

/** Template type-variable symbols (keys of the abstract mode map) a type list mentions, in first-seen order. */
function xaTrefOpenSyms(stk, tps, acc) {
  if ((stk === null)) {
    return reverse(acc);
  } else if (pairp(head(stk))) {
    return xaTrefOpenSyms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tps, acc);
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (xaSymBangP(head(stk)) === null) &&
    al_truthy(xaSbHasP(stringDowncase(al_str(head(stk))), tps)) &&
    (xaStrInListP(stringDowncase(al_str(head(stk))), xaTrefSymNames(acc, null)) === null))) {
    return xaTrefOpenSyms(tail(stk), tps, cons(stringToSymbol(stringDowncase(al_str(head(stk)))), acc));
  } else {
    return xaTrefOpenSyms(tail(stk), tps, acc);
  }
}

/** Lowercase names of a symbol list. */
function xaTrefSymNames(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaTrefSymNames(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  }
}

/** Effect-variable symbols (`!e`, as symbols or strings) a list of types and sets mentions, without repeats. */
function xaTrefEvarSyms(stk, acc) {
  if ((stk === null)) {
    return reverse(acc);
  } else if (pairp(head(stk))) {
    return xaTrefEvarSyms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc);
  } else if (((symbolp(head(stk)) || stringp(head(stk))) &&
    (!(head(stk) === null)) &&
    al_truthy(xaTrefEvarName(stringToSymbol(al_str(head(stk))))) &&
    (xaStrInListP(stringDowncase(al_str(head(stk))), xaTrefSymNames(acc, null)) === null))) {
    return xaTrefEvarSyms(tail(stk), cons(stringToSymbol(stringDowncase(al_str(head(stk)))), acc));
  } else {
    return xaTrefEvarSyms(tail(stk), acc);
  }
}

/** Optional 9th element of a trait's `__xa_trait_meta2` record: `(:eff ("!e" ...) ("co" ...))`, nil without effects. */
function xaTrefMeta2TraitSlot(trec) {
  const s = xaTrefTrecEff(trec);
  if (pairp(s)) {
    return [[sym(":eff"), head(s), nth(1n, s)]];
  } else {
    return null;
  }
}

/** Constraint entries `("<trait>" "<tyarg>" ... (set ...) ...)` of a `:where` tail for an impl's meta2 record. */
function xaTrefMetaWcons(cs, acc) {
  if ((pairp(cs) === null)) {
    return reverse(acc);
  } else if (((pairp(head(cs)) === null) ||
    al_truthy(xaTrmpEqConP(head(cs))) ||
    (symbolp(head(head(cs))) === null))) {
    return xaTrefMetaWcons(tail(cs), acc);
  } else {
    const sp = xaTrefSplitArgs(tail(head(cs)));
    return xaTrefMetaWcons(tail(cs), cons(
      cons(
        stringDowncase(al_str(head(head(cs)))),
        xaAppendFast(xaTrefMetaTyargs(head(sp), null), xaTrefMetaSets(tail(sp), null))
      ),
      acc
    ));
  }
}

/** Lowercase strings of constraint type arguments. */
function xaTrefMetaTyargs(tys, acc) {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    return xaTrefMetaTyargs(tail(tys), cons(
      (symbolp(head(tys)) ? stringDowncase(al_str(head(tys))) : stringDowncase(formatSexp(head(tys)))),
      acc
    ));
  }
}

/** Normal-form sets of raw effect arguments (declaration-only: no validation, that is Pass A's job). */
function xaTrefMetaSets(as, acc) {
  if ((pairp(as) === null)) {
    return reverse(acc);
  } else {
    return xaTrefMetaSets(tail(as), cons(xaTrefNorm(head(as), null), acc));
  }
}

/**
 * Optional 7th element of an impl's `__xa_impl_meta2` record, read from the impl form alone:
 * `(:eff ("!e" ...) (set ...) (constraint ...))` when the impl declares an effect parameter or writes an effect
 * argument, else nil.
 */
function xaTrefMeta2ImplSlot(f) {
  const pimpl = xaTrmpPimplFormP(f);
  const ps = (al_truthy(pimpl) ? xaTrefPimplSplitRaw(nth(1n, f), null, null) : [null, null, null]);
  const eargs = xaTrefImplEffargs(f);
  if (((nth(1n, ps) === null) && (eargs === null))) {
    return null;
  } else {
    return [[sym(":eff"), nth(1n, ps), xaTrefMetaSets(eargs, null), xaTrefMetaWcons(nth(2n, ps), null)]];
  }
}

/** Declaration-only split of a parameterized impl's parameter list into `(type-params effect-params where-tail)`. */
function xaTrefPimplSplitRaw(xs, tps, eps) {
  if ((pairp(xs) === null)) {
    return [reverse(tps), reverse(eps), null];
  } else if (al_truthy(xaTrefWhereKwP(head(xs)))) {
    return [reverse(tps), reverse(eps), tail(xs)];
  } else if (al_truthy(xaSymBangP(head(xs)))) {
    return xaTrefPimplSplitRaw(tail(xs), tps, cons(stringDowncase(al_str(head(xs))), eps));
  } else {
    return xaTrefPimplSplitRaw(tail(xs), cons(head(xs), tps), eps);
  }
}

/** Type-parameter part of a parameterized impl's parameter list (for slot 4 of its meta2 record). */
function xaTrefPimplTparams(xs) {
  return head(xaTrefPimplSplitRaw(xs, null, null));
}

/** Tests whether interface records need the `(__xa_xif_feat "t18")` marker: a meta2 record carrying an effect slot. */
function xaTrefXifT18P(ms) {
  if ((pairp(ms) === null)) {
    return null;
  } else if (al_truthy(xaTrefMetaEffP(head(ms)))) {
    return true;
  } else {
    return xaTrefXifT18P(tail(ms));
  }
}

/** Tests whether one interface record is a meta2 record with its Wave-T18 effect slot. */
function xaTrefMetaEffP(m) {
  return (
    pairp(m) &&
    (
      symbolp(head(m)) &&
      (
        al_bool((!(head(m) === null))) &&
        (
          (al_equal(stringDowncase(al_str(head(m))), "__xa_trait_meta2") && al_equal(xaListLen(m), 9n)) ||
          (al_equal(stringDowncase(al_str(head(m))), "__xa_impl_meta2") && al_equal(xaListLen(m), 7n))
        )
      )
    )
  );
}

/** Tests whether a datum is the `:eff` keyword heading an effect slot. */
function xaTrefEffKwP(x) {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":eff")));
}

/** Tests whether a string is a published effect parameter `"!name"` with a valid effect variable name. */
function xaTrefMetaEpP(s) {
  return (stringp(s) && al_bool((!(xaTrefEvarName(stringToSymbol(s)) === null))));
}

/** Tests whether every element of a list satisfies `xa-tref-meta-ep-p`, without repeats. */
function xaTrefMetaEpsP(xs, seen) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if ((al_truthy(xaTrefMetaEpP(head(xs))) && (xaSbHasP(head(xs), seen) === null))) {
    return xaTrefMetaEpsP(tail(xs), xaAvlPut(head(xs), true, seen));
  } else {
    return null;
  }
}

/** Tests whether a list of variance strings is well formed and as long as the parameter list. */
function xaTrefMetaVarsP(vs, eps) {
  if (((vs === null) && (eps === null))) {
    return true;
  } else if (((pairp(vs) === null) || (pairp(eps) === null))) {
    return null;
  } else if (al_truthy(xaStrIn(head(vs), "co", "contra", "inv"))) {
    return xaTrefMetaVarsP(tail(vs), tail(eps));
  } else {
    return null;
  }
}

/** Validates the 9th element of a `__xa_trait_meta2` record and every method effect entry against it. */
function xaTrefValidTraitSlotP(m) {
  if (al_equal(xaListLen(m), 8n)) {
    return xaTrefValidMethEffsP(nth(4n, m), null);
  } else {
    const s = nth(8n, m);
    return (
      pairp(s)
        ? (
          al_truthy(xaAsmProperListP(s))
            ? (
              al_equal(xaListLen(s), 3n)
                ? (
                  al_truthy(xaTrefEffKwP(head(s)))
                    ? (
                      pairp(nth(1n, s))
                        ? (
                          al_truthy(xaTrefMetaEpsP(nth(1n, s), null))
                            ? (
                              al_truthy(xaTrefMetaVarsP(nth(2n, s), nth(1n, s)))
                                ? xaTrefValidMethEffsP(nth(4n, m), nth(1n, s))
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

/** Tests whether every method tuple's effect list holds only capabilities, `"!pure"` and declared parameters. */
function xaTrefValidMethEffsP(ms, eps) {
  if ((pairp(ms) === null)) {
    return true;
  } else if ((pairp(head(ms)) && al_truthy(xaTrefSetOkP(xaNthSafe(3n, head(ms)), eps)))) {
    return xaTrefValidMethEffsP(tail(ms), eps);
  } else {
    return null;
  }
}

/** Tests whether a list of strings holds only capabilities, `"!pure"` and listed parameters. */
function xaTrefSetOkP(xs, eps) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if ((stringp(head(xs)) &&
    al_equal(head(xs), stringDowncase(head(xs))) &&
    al_truthy(xaTrefEffOkP(head(xs), eps)))) {
    return xaTrefSetOkP(tail(xs), eps);
  } else {
    return null;
  }
}

/**
 * Tests whether one published effect argument is a capability list (listed parameters allowed) or a listed
 * parameter string.
 */
function xaTrefMetaEargP(e, eps) {
  if (stringp(e)) {
    return xaStrInListP(e, eps);
  } else {
    return (
      al_truthy(xaAsmProperListP(e))
        ? (
          al_truthy(xaTrefSetOkP(e, eps))
            ? ((xaStrInListP("!pure", e) === null) ? xaTrefSetEqP(e, xaTrefNorm(e, null)) : null)
            : null
        )
        : null
    );
  }
}

/** Tests whether every published effect argument of a list is well formed. */
function xaTrefMetaEargsP(es, eps) {
  if ((es === null)) {
    return true;
  } else if ((pairp(es) === null)) {
    return null;
  } else if (al_truthy(xaTrefMetaEargP(head(es), eps))) {
    return xaTrefMetaEargsP(tail(es), eps);
  } else {
    return null;
  }
}

/** Tests whether one published constraint names a trait, then type-variable strings of slot 4, then effect args. */
function xaTrefMetaWconP(c, eps, ivs) {
  return (
    pairp(c)
      ? (
        al_truthy(xaAsmProperListP(c))
          ? (
            al_truthy(xaTrmpMetaNameP(head(c)))
              ? (
                pairp(tail(c))
                  ? (
                    al_truthy(xaTrefMetaTyargP(nth(1n, c), ivs))
                      ? xaTrefMetaWconArgsP(tail(c), eps, ivs, null)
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
 * Tests whether a published constraint type argument is a slot-4 type variable name or a printed compound type
 * over them (a `"(ctor ...)"` string).
 */
function xaTrefMetaTyargP(x, ivs) {
  return (
    stringp(x)
      ? (
        (al_len(x) > 0n)
          ? (
            al_equal(x, stringDowncase(x))
              ? al_or(xaStrInListP(x, ivs), () => al_equal(al_at(x, 0n), 40n))
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Argument walk of `xa-tref-meta-wcon-p`: type arguments (slot-4 variables) then, once one effect argument is
 * seen, only effect arguments.
 */
function xaTrefMetaWconArgsP(xs, eps, ivs, inEffs) {
  if ((xs === null)) {
    return true;
  } else if (((inEffs === null) && al_truthy(xaTrefMetaTyargP(head(xs), ivs)))) {
    return xaTrefMetaWconArgsP(tail(xs), eps, ivs, null);
  } else if (al_truthy(xaTrefMetaEargP(head(xs), eps))) {
    return xaTrefMetaWconArgsP(tail(xs), eps, ivs, true);
  } else {
    return null;
  }
}

/** Tests whether every listed effect parameter occurs in the effect position of at least one constraint. */
function xaTrefMetaDetP(eps, cs) {
  if ((eps === null)) {
    return true;
  } else if (al_truthy(xaTrefMetaNamedP(head(eps), cs))) {
    return xaTrefMetaDetP(tail(eps), cs);
  } else {
    return null;
  }
}

/** Tests whether some constraint's effect argument names a parameter. */
function xaTrefMetaNamedP(e, cs) {
  if ((cs === null)) {
    return null;
  } else if (al_truthy(xaTrefMetaArgNamesP(e, tail(head(cs))))) {
    return true;
  } else {
    return xaTrefMetaNamedP(e, tail(cs));
  }
}

/** Tests whether one constraint's argument list names a parameter in an effect argument. */
function xaTrefMetaArgNamesP(e, xs) {
  if ((xs === null)) {
    return null;
  } else if ((stringp(head(xs)) && al_equal(head(xs), e))) {
    return true;
  } else if ((pairp(head(xs)) && al_truthy(xaStrInListP(e, head(xs))))) {
    return true;
  } else {
    return xaTrefMetaArgNamesP(e, tail(xs));
  }
}

/** Validates the optional 7th element of a `__xa_impl_meta2` record (slot 4 type variables `ivs`). */
function xaTrefValidImplSlotP(m, ivs) {
  if (al_equal(xaListLen(m), 6n)) {
    return true;
  } else {
    const s = nth(6n, m);
    return (
      pairp(s)
        ? (
          al_truthy(xaAsmProperListP(s))
            ? (
              al_equal(xaListLen(s), 4n)
                ? (
                  al_truthy(xaTrefEffKwP(head(s)))
                    ? (
                      al_truthy(xaAsmProperListP(nth(1n, s)))
                        ? (
                          al_truthy(xaTrefMetaEpsP(nth(1n, s), null))
                            ? (
                              (xaTrefAnyInP(nth(1n, s), ivs) === null)
                                ? (
                                  (pairp(nth(1n, s)) || pairp(nth(2n, s)))
                                    ? (
                                      al_truthy(xaAsmProperListP(nth(2n, s)))
                                        ? (
                                          al_truthy(xaTrefMetaEargsP(nth(2n, s), nth(1n, s)))
                                            ? (
                                              al_truthy(xaAsmProperListP(nth(3n, s)))
                                                ? (
                                                  al_truthy(xaTrefMetaWconsP(nth(3n, s), nth(1n, s), ivs))
                                                    ? xaTrefMetaDetP(nth(1n, s), nth(3n, s))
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
        )
        : null
    );
  }
}

/** Tests whether every published constraint of a list is well formed. */
function xaTrefMetaWconsP(cs, eps, ivs) {
  if ((cs === null)) {
    return true;
  } else if ((pairp(cs) === null)) {
    return null;
  } else if (al_truthy(xaTrefMetaWconP(head(cs), eps, ivs))) {
    return xaTrefMetaWconsP(tail(cs), eps, ivs);
  } else {
    return null;
  }
}

/** Tests whether any string of a list is in another. */
function xaTrefAnyInP(xs, ys) {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaStrInListP(head(xs), ys))) {
    return true;
  } else {
    return xaTrefAnyInP(tail(xs), ys);
  }
}

/** Tests whether slot 4 of an impl record names no effect parameter and no keyword. */
function xaTrefIvarsCleanP(es) {
  if ((pairp(es) === null)) {
    return true;
  } else if ((pairp(head(es)) &&
    stringp(head(head(es))) &&
    (al_len(head(head(es))) > 0n) &&
    (al_equal(al_at(head(head(es)), 0n), 33n) === null) &&
    (al_equal(al_at(head(head(es)), 0n), 58n) === null))) {
    return xaTrefIvarsCleanP(tail(es));
  } else {
    return null;
  }
}

/** Normal-form set of one published effect argument. */
function xaTrefUnpubSet(e) {
  if (stringp(e)) {
    return [e];
  } else {
    return xaTrefNorm(e, null);
  }
}

/** Normal-form sets of published effect arguments. */
function xaTrefUnpubSets(es, acc) {
  if ((pairp(es) === null)) {
    return reverse(acc);
  } else {
    return xaTrefUnpubSets(tail(es), cons(xaTrefUnpubSet(head(es)), acc));
  }
}

/** Internal constraint `(trait (type-sym ...) (set ...))` of a published one. */
function xaTrefUnpubWcon(c) {
  return xaTrefUnpubWconLoop(tail(c), head(c), null, null);
}

/** Argument walk of `xa-tref-unpub-wcon`. */
function xaTrefUnpubWconLoop(xs, tlow, tys, sets) {
  if ((xs === null)) {
    return [tlow, reverse(tys), reverse(sets)];
  } else if ((stringp(head(xs)) && al_equal(al_at(head(xs), 0n), 40n))) {
    return xaTrefUnpubWconLoop(tail(xs), tlow, cons(xaTrefReadType(head(xs)), tys), sets);
  } else if ((stringp(head(xs)) && (al_equal(al_at(head(xs), 0n), 33n) === null))) {
    return xaTrefUnpubWconLoop(tail(xs), tlow, cons(stringToSymbol(head(xs)), tys), sets);
  } else {
    return xaTrefUnpubWconLoop(tail(xs), tlow, tys, cons(xaTrefUnpubSet(head(xs)), sets));
  }
}

/** Internal constraints of a published constraint list. */
function xaTrefUnpubWcons(cs, acc) {
  if ((pairp(cs) === null)) {
    return reverse(acc);
  } else {
    return xaTrefUnpubWcons(tail(cs), cons(xaTrefUnpubWcon(head(cs)), acc));
  }
}

/** Seeds a sibling impl's effect record from its meta2 slot 6 (absent: every effect parameter pure). */
function xaTrefSeedImpl(f, tlow, trec, pats, tys, ctx) {
  const s = xaNthSafe(6n, f);
  const n = xaListLen(xaTrefTrecEps(trec));
  if (((pairp(s) === null) || al_equal(n, 0n))) {
    return ctx;
  } else if (pairp(nth(4n, f))) {
    return xaAvlPut(
      ("pe:" + xaTrK2(tlow, xaTrmpPatternsComp(pats, null))),
      [
        nth(1n, s),
        xaTrefPad(xaTrefUnpubSets(nth(2n, s), null), n, null),
        xaTrefUnpubWcons(nth(3n, s), null)
      ],
      ctx
    );
  } else {
    return xaAvlPut(
      ("ie:" + xaTrK2(tlow, xaTrmpTupleIdent(tys))),
      xaTrefPad(xaTrefUnpubSets(nth(2n, s), null), n, null),
      ctx
    );
  }
}

/** Reads a published compound constraint type argument back into a type datum (nil when it does not parse). */
function xaTrefReadType(s) {
  const fs = xaStdParseLisp(s);
  if (pairp(fs)) {
    return head(fs);
  } else {
    return null;
  }
}

/**
 * Interface-wide Wave-T18 marker rule: interface items carrying a 9-element `__xa_trait_meta2` or 7-element
 * `__xa_impl_meta2` record must also carry `(__xa_xif_feat "t18")` (a pre-Wave-T18 producer never writes one).
 */
function xaTrefChkItemsT18(items, need, have) {
  if ((pairp(items) === null)) {
    if ((al_truthy(need) && (have === null))) {
      throw new Error("Malformed XAO interface meta item");
    } else {
      return true;
    }
  } else {
    const it = head(items);
    const m = ((al_truthy(xaXifItemKindP(it, "xif-meta")) && pairp(tail(it))) ? nth(1n, it) : null);
    return xaTrefChkItemsT18(tail(items), (al_truthy(need) ? need : xaTrefMetaEffP(m)), (
      al_truthy(have)
        ? have
        : (al_truthy(xaTrdynHeadP(m, "__xa_xif_feat")) ? al_equal(tail(m), ["t18"]) : null)
    ));
  }
}

/**
 * Effect arguments a trait's `:super` entries pass, `((super-low E ...) ...)` (entries without any omitted): each
 * argument is a capability set or one of the declaring trait's effect parameters, at most the supertrait's own
 * effect parameter count. A missing trailing argument is `!pure`.
 */
function xaTrefSuperEffs(es, eps, disp, ctx, acc) {
  if ((pairp(es) === null)) {
    return reverse(acc);
  } else {
    const e = head(es);
    const effs = ((pairp(e) && pairp(tail(e))) ? tail(xaTrefSplitArgs(tail(e))) : null);
    if ((effs === null)) {
      return xaTrefSuperEffs(tail(es), eps, disp, ctx, acc);
    } else {
      const slow = stringDowncase(al_str(head(e)));
      const srec = xaTrmpTrec(slow, ctx);
      const _n = (
        (xaListLen(effs) > xaListLen(xaTrefTrecEps(srec)))
          ? (() => { throw new Error(xaFfiJoinStrs(
            [
              "Trait error: supertrait ",
              slow,
              " of trait ",
              stringDowncase(disp),
              " gives more effect arguments than trait ",
              slow,
              " declares"
            ],
            ""
          )); })()
          : true
      );
      const _v = xaTrefChkSuperArgs(effs, eps, disp);
      return xaTrefSuperEffs(tail(es), eps, disp, ctx, cons(cons(slow, effs), acc));
    }
  }
}

/** Fails unless every supertrait effect argument names only capabilities and the declaring trait's parameters. */
function xaTrefChkSuperArgs(effs, eps, disp) {
  if ((effs === null)) {
    return true;
  } else if ((xaTrefEffargP(head(effs)) === null)) {
    throw new Error(("Trait error: malformed supertrait effect argument in trait " + stringDowncase(disp)));
  } else if ((xaTrefEffOkAllP((pairp(head(effs)) ? head(effs) : [head(effs)]), eps) === null)) {
    throw new Error(("Trait error: supertrait effect argument names an undeclared effect variable in trait " + stringDowncase(disp)));
  } else {
    return xaTrefChkSuperArgs(tail(effs), eps, disp);
  }
}

/** Tests whether every token of an effect list is a capability, `!pure` or one of `eps`. */
function xaTrefEffOkAllP(xs, eps) {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaTrefEffOkP(stringDowncase(al_str(head(xs))), eps))) {
    return xaTrefEffOkAllP(tail(xs), eps);
  } else {
    return null;
  }
}

/**
 * The trait effect slot `(eps variances)` extended with its supertrait effect arguments: a parameter passed to
 * a supertrait becomes invariant (its variance there is the supertrait's, composed conservatively).
 */
function xaTrefWithSuperEffs(eff, seffs) {
  if (((eff === null) || (seffs === null))) {
    return eff;
  } else {
    return [head(eff), xaTrefInvMapped(head(eff), nth(1n, eff), seffs, null), seffs];
  }
}

/** Variances with every parameter a supertrait entry mentions set to `inv`. */
function xaTrefInvMapped(eps, vars, seffs, acc) {
  if (((eps === null) || (vars === null))) {
    return reverse(acc);
  } else {
    return xaTrefInvMapped(tail(eps), tail(vars), seffs, cons(
      (al_truthy(xaTrefSeffsMentionP(seffs, stringDowncase(al_str(head(eps))))) ? "inv" : head(vars)),
      acc
    ));
  }
}

/** Tests whether any supertrait effect argument mentions one parameter name. */
function xaTrefSeffsMentionP(seffs, nm) {
  if ((seffs === null)) {
    return null;
  } else if (al_truthy(xaTrefMentionsNameP(tail(head(seffs)), nm))) {
    return true;
  } else {
    return xaTrefSeffsMentionP(tail(seffs), nm);
  }
}

/** Tests whether a datum mentions a bang symbol or string spelled `nm`. */
function xaTrefMentionsNameP(x, nm) {
  return xaStrInListP(nm, xaTrefEvarSyms([x], null));
}

/** Supertrait effect arguments a trait record carries, `((super-low E ...) ...)`. */
function xaTrefTrecSeffs(trec) {
  const s = xaTrefTrecEff(trec);
  if ((pairp(s) && pairp(tail(s)))) {
    return xaNthSafe(2n, s);
  } else {
    return null;
  }
}

/**
 * Sets of a supertrait `tlow` at `keys` derived from an in-scope constraint on one of its subtraits (rule 15): the
 * subtrait's constraint sets substituted into the effect arguments its `:super` entry passes; `'none` when no
 * in-scope constraint reaches it.
 */
function xaTrefSuperScope(tlow, keys, econs, all, ctx) {
  if ((econs === null)) {
    return sym("none");
  } else {
    const w = head(econs);
    const trec = xaTrmpTrec(head(w), ctx);
    const hit = ((trec === null) ? null : xaAirH2lTrapFind(tlow, xaTrefTrecSeffs(trec)));
    const srec = (al_truthy(hit) ? xaTrmpTrec(tlow, ctx) : null);
    const ok = (
      al_truthy(hit)
        ? (al_truthy(srec) ? al_equal(keys, xaTrmpKeys(nth(1n, w), null)) : null)
        : null
    );
    if (al_truthy(ok)) {
      const sigma = xaTrefMkSigma(xaTrefTrecEps(trec), nth(2n, w), null);
      return xaTrefPad(xaTrefEffargSetsS(tail(hit), sigma, null), xaListLen(xaTrefTrecEps(srec)), null);
    } else {
      return xaTrefSuperScope(tlow, keys, tail(econs), all, ctx);
    }
  }
}

/** Normal-form sets of raw effect arguments under `sigma`. */
function xaTrefEffargSetsS(es, sigma, acc) {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaTrefEffargSetsS(tail(es), sigma, cons(xaTrefNorm((pairp(head(es)) ? head(es) : [head(es)]), sigma), acc));
  }
}

