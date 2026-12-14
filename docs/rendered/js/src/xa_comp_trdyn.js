// [Alien pure view (js) | 177 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}

/** Tests whether a lowercase name is one of the two Wave-T18 dyn names a definition, macro or type may not take. */
function xaTrdynReservedNameP(nm) {
  return xaStrIn(nm, "dyn", "pack-dyn");
}

/** Tests whether a datum is a list headed by the symbol named `nm` (case-insensitive). */
function xaTrdynHeadP(x, nm) {
  return (
    pairp(x) &&
    (
      symbolp(head(x)) &&
      (al_bool((!(head(x) === null))) && al_equal(stringDowncase(al_str(head(x))), nm))
    )
  );
}

/** Tests whether a lowercase struct or type name is a dyn nominal (`" dyn:..."`). */
function xaTrdynNameP(nm) {
  return (stringp(nm) && (al_bool((al_len(nm) > 5n)) && al_equal(al_sub(nm, 0n, 5n), " dyn:")));
}

/**
 * Name of the dyn nominal a raw type denotes (`| dyn:t|`, `(| dyn:t| E ...)` or the `(struct | dyn:t|)` reference
 * alias expansion writes for `(type A (dyn T))`), or nil.
 */
function xaTrdynTyName(ty) {
  const u = xaTrdynUnref(ty);
  const h = (symbolp(u) ? u : ((pairp(u) && symbolp(head(u))) ? head(u) : null));
  if ((al_truthy(h) && al_truthy(xaTrdynNameP(stringDowncase(al_str(h)))))) {
    return stringDowncase(al_str(h));
  } else {
    return null;
  }
}

/**
 * Strips the `(struct X)` reference alias expansion wraps around a dyn nominal `X`, so an alias of a dyn type
 * dispatches, packs and stays opaque exactly as the spelled `(dyn T)`; any other type is returned unchanged.
 */
function xaTrdynUnref(ty) {
  if ((al_truthy(xaTrStructRefP(ty)) && al_truthy(xaTrdynNameP(stringDowncase(al_str(nth(1n, ty))))))) {
    return nth(1n, ty);
  } else {
    return ty;
  }
}

/**
 * Trait of a dyn nominal name (`xa-trdyn-nom-name` inverted): after `" dyn:"`, a `|<len>:` prefix gives the trait's
 * byte length; otherwise the trait runs up to an optional `|(...)` binding suffix (a plain trait name holds no `|(`,
 * and a binding list always starts with `(`).
 */
function xaTrdynNameTrait(nm) {
  if (((al_len(nm) > 6n) && al_equal(al_at(nm, 5n), 124n))) {
    const c = stringFind(nm, ":", 6n);
    const n = ((c > 6n) ? xaTrKNum(nm, 6n, c, 0n) : -1n);
    const e = (c + (1n + n));
    if (((n < 0n) || (e > al_len(nm)))) {
      return al_sub(nm, 5n, al_len(nm));
    } else {
      return al_sub(nm, (c + 1n), e);
    }
  } else {
    const bar = stringFind(nm, "|(", 5n);
    if ((bar < 0n)) {
      return al_sub(nm, 5n, al_len(nm));
    } else {
      return al_sub(nm, 5n, bar);
    }
  }
}

/** Parses a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(tlow effect-args bindings)`. */
function xaTrdynSpecParse(spec) {
  if ((symbolp(spec) && (!(spec === null)))) {
    return [stringDowncase(al_str(spec)), null, null];
  } else if ((pairp(spec) &&
    al_truthy(xaProperListP(spec)) &&
    symbolp(head(spec)) &&
    (!(head(spec) === null)))) {
    return xaTrdynSpecArgs(tail(spec), stringDowncase(al_str(head(spec))), null, null);
  } else {
    throw new Error(("Type error: malformed dyn type " + formatSexp(spec)));
  }
}

/**
 * `xa-trdyn-spec-parse` with every binding's type expanded through the unit's type aliases, so a binding names
 * one nominal however the alias is spelled.
 */
function xaTrdynSpecParseX(spec, ctx) {
  const p = xaTrdynSpecParse(spec);
  const _b = xaTrdynChkNoBorrow([nth(2n, p)]);
  return [nth(0n, p), nth(1n, p), xaTrdynExpBinds(nth(2n, p), ctx, null)];
}

/**
 * Fails on a read-only borrow type anywhere inside a dyn spec's bindings (Wave-T18C allows `&` only at the top
 * level of a `def` parameter; a binding would otherwise erase it into the nominal's name).
 */
function xaTrdynChkNoBorrow(stk) {
  if ((stk === null)) {
    return true;
  } else if (al_truthy(xaBorTypeP(head(stk)))) {
    throw new Error(xaBorPosMsg());
  } else if (pairp(head(stk))) {
    return xaTrdynChkNoBorrow(xaTrdynPushElems(head(stk), tail(stk)));
  } else {
    return xaTrdynChkNoBorrow(tail(stk));
  }
}

/** Alias-expanded `(name . type)` bindings. */
function xaTrdynExpBinds(bs, ctx, acc) {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    return xaTrdynExpBinds(tail(bs), ctx, cons(cons(head(head(bs)), xaTrExpTy(tail(head(bs)), null, ctx)), acc));
  }
}

/** Argument walk of `xa-trdyn-spec-parse`: `(= (A) Ty)` entries are bindings, everything else an effect argument. */
function xaTrdynSpecArgs(xs, tlow, effs, binds) {
  if ((xs === null)) {
    return [tlow, reverse(effs), reverse(binds)];
  } else if (al_truthy(xaTrmpEqConP(head(xs)))) {
    const c = head(xs);
    if ((al_truthy(xaProperListP(c)) &&
      al_equal(xaListLen(c), 3n) &&
      pairp(nth(1n, c)) &&
      (tail(nth(1n, c)) === null) &&
      symbolp(head(nth(1n, c))) &&
      (!(head(nth(1n, c)) === null)))) {
      const anm = stringDowncase(al_str(head(nth(1n, c))));
      if (al_truthy(xaTrdynBindOf(xaTrBaseName(anm), binds))) {
        throw new Error(("Type error: duplicate associated type binding " + (anm + (" in (dyn " + (tlow + ")")))));
      } else {
        return xaTrdynSpecArgs(tail(xs), tlow, effs, cons(cons(anm, nth(2n, c)), binds));
      }
    } else {
      throw new Error(("Type error: malformed associated type binding " + (formatSexp(c) + " in a dyn type")));
    }
  } else if (al_truthy(xaTrefEffargP(head(xs)))) {
    return xaTrdynSpecArgs(tail(xs), tlow, cons(head(xs), effs), binds);
  } else {
    throw new Error(("Type error: invalid argument " + (formatSexp(head(xs)) + (" of (dyn " + (tlow + ")")))));
  }
}

/** Tests whether a raw effect argument names `!dyn`. */
function xaTrdynHasDynP(x) {
  return xaStrInListP("!dyn", xaTrefNorm(x, null));
}

/** Normal-form effect sets of a spec's effect arguments, padded with pure sets to the trait's arity. */
function xaTrdynSpecSets(effs, n, tdisp, acc) {
  if ((effs === null)) {
    return xaTrefPad(reverse(acc), n, null);
  } else if (al_truthy(xaTrdynHasDynP(head(effs)))) {
    throw new Error(("Type error: !dyn is not an effect argument of (dyn " + (tdisp + ")")));
  } else {
    return xaTrdynSpecSets(tail(effs), n, tdisp, cons(xaTrefNorm(head(effs), null), acc));
  }
}

/** Canonical text of a binding list, sorted by associated type name (the struct-name suffix). */
function xaTrdynBindsKey(binds) {
  if ((binds === null)) {
    return "";
  } else {
    return ("|" + stringDowncase(formatSexp(xaTrdynSortBinds(binds, null))));
  }
}

/** Sorts `(name . type)` bindings by name. */
function xaTrdynSortBinds(bs, acc) {
  if ((bs === null)) {
    return acc;
  } else {
    return xaTrdynSortBinds(tail(bs), xaTrdynInsBind(head(bs), acc, null));
  }
}

/** Inserts one binding into a name-sorted list. */
function xaTrdynInsBind(b, xs, acc) {
  if ((xs === null)) {
    return xaTrRevOnto(acc, [b]);
  } else if (al_truthy(xaTrefStrLt(head(b), head(head(xs))))) {
    return xaTrRevOnto(acc, cons(b, xs));
  } else {
    return xaTrdynInsBind(b, tail(xs), cons(head(xs), acc));
  }
}

/**
 * Nominal struct name of a parsed spec, injective in (trait, bindings): `" dyn:<trait><bindings-key>"` for a plain
 * trait name, else `" dyn:|<len>:<trait><bindings-key>"`. A trait name may hold any bytes, so without the length
 * prefix trait `|tt\|(("a" . i64))|` spelled the nominal of `(dyn (TT (= (A) i64)))` and one dyn type packed or
 * dispatched as the other. The two forms never overlap: only the prefixed one has a `|` right after `" dyn:"`.
 */
function xaTrdynNomName(tlow, binds) {
  if (al_truthy(xaTrdynPlainTraitP(tlow))) {
    return (" dyn:" + (tlow + xaTrdynBindsKey(binds)));
  } else {
    return (" dyn:|" + (xaTrKlen(tlow) + xaTrdynBindsKey(binds)));
  }
}

/**
 * Tests whether a trait name keeps the readable nominal spelling `xa-trdyn-name-trait` splits back at the first
 * `|(`: non-empty, not `|`-led and holding no `|(` (`a|b` qualifies, `a|(b` does not).
 */
function xaTrdynPlainTraitP(tlow) {
  return (
    al_bool((al_len(tlow) > 0n)) &&
    (al_bool((!(al_equal(al_at(tlow, 0n), 124n)))) && al_bool((stringFind(tlow, "|(", 0n) < 0n)))
  );
}

/** The nominal type of a struct name at effect arguments (rendered sets, or bare variable symbols). */
function xaTrdynNomType(nm, args) {
  if ((args === null)) {
    return stringToSymbol(nm);
  } else {
    return cons(stringToSymbol(nm), args);
  }
}

/** Rendered clauses of a list of normal-form sets. */
function xaTrdynRenderAll(sets, acc) {
  if ((sets === null)) {
    return reverse(acc);
  } else {
    return xaTrdynRenderAll(tail(sets), cons(xaTrefRender(head(sets)), acc));
  }
}

/**
 * Methods of a trait and its supertraits in depth-first pre-order with first-visit de-duplication, as
 * `((tlow . method-record) ...)`: the canonical vtable slot order every unit agrees on.
 */
function xaTrdynSlotOrder(tlow, ctx) {
  return xaTrdynOrderLoop([tlow], ctx, null, null, 0n);
}

/** Explicit-stack walk of `xa-trdyn-slot-order` (supertraits pushed in reverse so the first is visited next). */
function xaTrdynOrderLoop(stk, ctx, seen, acc, n) {
  if (((stk === null) || (n > xaTrSuperCap()))) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(head(stk), seen))) {
    return xaTrdynOrderLoop(tail(stk), ctx, seen, acc, (n + 1n));
  } else {
    const trec = xaTrmpTrec(head(stk), ctx);
    return xaTrdynOrderLoop(xaAppendFast(reverse(xaTrmpSmapNames(xaTrmpTrecSmaps(trec), null)), tail(stk)), ctx, xaAvlPut(head(stk), true, seen), xaTrdynPushMs(head(stk), ((trec === null) ? null : nth(2n, trec)), acc), (n + 1n));
  }
}

/** Pushes `(tlow . rec)` for each method record onto a reversed list. */
function xaTrdynPushMs(tlow, recs, acc) {
  if ((recs === null)) {
    return acc;
  } else {
    return xaTrdynPushMs(tlow, tail(recs), cons(cons(tlow, head(recs)), acc));
  }
}

/** Fails with the object-safety diagnostic of Section 4.2. */
function xaTrdynUnsafe(tdisp, why) {
  throw new Error(("Trait error: trait " + (tdisp + (" is not object safe: " + why))));
}

/** Tests whether a type mentions the symbol named `tp` at any depth. */
function xaTrdynMentionsP(stk, tp) {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    return xaTrdynMentionsP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tp);
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_equal(stringDowncase(al_str(head(stk))), tp))) {
    return true;
  } else {
    return xaTrdynMentionsP(tail(stk), tp);
  }
}

/** Tests whether a type mentions a dyn nominal (`| dyn:t|`) at any depth. */
function xaTrdynHasNomP(stk) {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    return xaTrdynHasNomP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(xaTrdynNameP(stringDowncase(al_str(head(stk))))))) {
    return true;
  } else {
    return xaTrdynHasNomP(tail(stk));
  }
}

/**
 * Rules O1 to O4 for one trait (supertraits included): one type parameter, every method dispatching on Self in
 * its first parameter, Self nowhere else once bound associated types are substituted, object-safe supertraits.
 */
function xaTrdynChkSafe(tlow, binds, ctx, d) {
  const trec = xaTrmpTrec(tlow, ctx);
  const tdisp = xaTrTraitDisp(tlow, ctx);
  const _k = (
    (trec === null)
      ? (() => { throw new Error(("Type error: unknown trait " + (tlow + " in a dyn type"))); })()
      : true
  );
  const tps = xaTrmpTrecTps(trec);
  const _o1 = (
    al_equal(xaListLen(tps), 1n)
      ? true
      : xaTrdynUnsafe(tdisp, ("it has " + (al_str(xaListLen(tps)) + " type parameters (dyn needs exactly one)")))
  );
  const _ms = xaTrdynChkMethods(nth(2n, trec), head(tps), binds, tlow, tdisp, ctx);
  return xaTrdynChkSupers(tail(xaTrmpSuperNamesClose([tlow], ctx)), tdisp, binds, ctx, d);
}

/** O4: every supertrait, transitively, is object safe (and takes no effect parameters of its own this wave). */
function xaTrdynChkSupers(ss, tdisp, binds, ctx, d) {
  if ((ss === null)) {
    return true;
  } else if (((d > xaTrSuperCap()) || pairp(xaTrefTrecEps(xaTrmpTrec(head(ss), ctx))))) {
    return xaTrdynUnsafe(tdisp, ("supertrait " + (xaTrTraitDisp(head(ss), ctx) + " is not object safe")));
  } else {
    const ok = xaTrdynSafeTry(head(ss), binds, ctx, (d + 1n));
    if (al_truthy(ok)) {
      return xaTrdynChkSupers(tail(ss), tdisp, binds, ctx, d);
    } else {
      return xaTrdynUnsafe(tdisp, ("supertrait " + (xaTrTraitDisp(head(ss), ctx) + " is not object safe")));
    }
  }
}

/** Object safety of a supertrait as a boolean: one type parameter and every method passing O2 and O3. */
function xaTrdynSafeTry(tlow, binds, ctx, d) {
  const trec = xaTrmpTrec(tlow, ctx);
  const tps = xaTrmpTrecTps(trec);
  return (
    al_truthy(trec)
      ? (
        al_equal(xaListLen(tps), 1n)
          ? xaTrdynMethodsOkP(nth(2n, trec), head(tps), binds, tlow, ctx)
          : null
      )
      : null
  );
}

/** Boolean form of the O2 / O3 method checks. */
function xaTrdynMethodsOkP(recs, tp, binds, tlow, ctx) {
  if ((recs === null)) {
    return true;
  } else if ((xaTrdynMethodWhy(head(recs), tp, binds, tlow, ctx) === null)) {
    return xaTrdynMethodsOkP(tail(recs), tp, binds, tlow, ctx);
  } else {
    return null;
  }
}

/** O2 / O3 with the Section 4.2 reason for each method of a trait. */
function xaTrdynChkMethods(recs, tp, binds, tlow, tdisp, ctx) {
  if ((recs === null)) {
    return true;
  } else {
    const why = xaTrdynMethodWhy(head(recs), tp, binds, tlow, ctx);
    if ((why === null)) {
      return xaTrdynChkMethods(tail(recs), tp, binds, tlow, tdisp, ctx);
    } else {
      return xaTrdynUnsafe(tdisp, why);
    }
  }
}

/** Reason one method breaks O2 or O3, or nil. */
function xaTrdynMethodWhy(r, tp, binds, tlow, ctx) {
  const ps = nth(2n, r);
  const p0 = (pairp(ps) ? tail(head(ps)) : null);
  if (((
    pairp(ps) &&
    (symbolp(p0) && (al_bool((!(p0 === null))) && al_equal(stringDowncase(al_str(p0)), tp)))
  ) === null)) {
    return ("method " + (nth(1n, r) + " does not take Self as its first parameter"));
  } else if (al_truthy(xaTrdynMentionsP([xaTrdynBindTys(xaTrefPtys(tail(ps), null), binds, tp, null), xaTrdynBindTy(nth(3n, r), binds, tp)], tp))) {
    return ("method " + (nth(1n, r) + " mentions Self outside its receiver"));
  } else {
    return null;
  }
}

/** Substitutes bound associated type projections `(A self)` in one type (unbound ones are left for the check). */
function xaTrdynBindTy(ty, binds, tp) {
  if ((binds === null)) {
    return ty;
  } else if ((pairp(ty) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    pairp(tail(ty)) &&
    (tail(tail(ty)) === null) &&
    symbolp(nth(1n, ty)) &&
    al_equal(stringDowncase(al_str(nth(1n, ty))), tp) &&
    al_truthy(xaTrdynBindOf(xaTrBaseName(stringDowncase(al_str(head(ty)))), binds)))) {
    return tail(xaTrdynBindOf(xaTrBaseName(stringDowncase(al_str(head(ty)))), binds));
  } else if (pairp(ty)) {
    return cons(xaTrdynBindTy1(head(ty), binds, tp), xaTrdynBindTy1(tail(ty), binds, tp));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-trdyn-bind-ty` free of non-tail direct self-recursion. */
function xaTrdynBindTy1(ty, binds, tp) {
  return xaTrdynBindTy(ty, binds, tp);
}

/** Substitutes bindings in each type of a list. */
function xaTrdynBindTys(tys, binds, tp, acc) {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xaTrdynBindTys(tail(tys), binds, tp, cons(xaTrdynBindTy(head(tys), binds, tp), acc));
  }
}

/** The binding of one associated type name, or nil. */
function xaTrdynBindOf(nm, binds) {
  if ((binds === null)) {
    return null;
  } else if (al_equal(xaTrBaseName(head(head(binds))), nm)) {
    return head(binds);
  } else {
    return xaTrdynBindOf(nm, tail(binds));
  }
}

/**
 * First associated type projection over Self that a slot-order method uses and the spec leaves unbound, as
 * `(assoc . method)`, or nil.
 */
function xaTrdynUnboundAssoc(order, binds, ctx) {
  if ((order === null)) {
    return null;
  } else {
    const tlow = head(head(order));
    const r = tail(head(order));
    const tp = head(xaTrmpTrecTps(xaTrmpTrec(tlow, ctx)));
    const hit = xaTrdynProjIn([xaTrefPtys(nth(2n, r), null), nth(3n, r)], tp, xaTrmpTrecAssocs(xaTrmpTrec(tlow, ctx)), binds);
    if (al_truthy(hit)) {
      return cons(hit, nth(1n, r));
    } else {
      return xaTrdynUnboundAssoc(tail(order), binds, ctx);
    }
  }
}

/** First projection `(A self)` in a type list naming a declared associated type with no binding, or nil. */
function xaTrdynProjIn(stk, tp, assocs, binds) {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaTrdynProjIn(tail(stk), tp, assocs, binds);
  } else if (al_truthy((() => {
    const ty = head(stk);
    return (
      symbolp(head(ty))
        ? (
          (!(head(ty) === null))
            ? (
              pairp(tail(ty))
                ? (
                  (tail(tail(ty)) === null)
                    ? (
                      symbolp(nth(1n, ty))
                        ? (
                          al_equal(stringDowncase(al_str(nth(1n, ty))), tp)
                            ? (
                              al_truthy(xaTrdynAssocDeclaredP(xaTrBaseName(stringDowncase(al_str(head(ty)))), assocs))
                                ? al_bool((xaTrdynBindOf(xaTrBaseName(stringDowncase(al_str(head(ty)))), binds) === null))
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
  })())) {
    return al_str(head(head(stk)));
  } else {
    return xaTrdynProjIn(xaTrdynPushElems(head(stk), tail(stk)), tp, assocs, binds);
  }
}

/** Tests whether an associated type name is declared by a trait record's assoc list. */
function xaTrdynAssocDeclaredP(nm, assocs) {
  if ((assocs === null)) {
    return null;
  } else if (al_equal(xaTrBaseName(head(head(assocs))), nm)) {
    return true;
  } else {
    return xaTrdynAssocDeclaredP(nm, tail(assocs));
  }
}

/** Tags every element of `xs` with walk mode `mode` onto stack `acc` (preserving order via reverse). */
function xaTrdynTagMode(xs, mode, acc) {
  if (pairp(xs)) {
    return xaTrdynTagMode(tail(xs), mode, cons(cons(head(xs), mode), acc));
  } else if ((xs === null)) {
    return reverse(acc);
  } else {
    return reverse(cons(cons(xs, mode), acc));
  }
}

/** Prepends `(el . mode)` for every element of proper list `xs` (or car/cdr for dotted pair) onto `rem`. */
function xaTrdynPushMode(xs, mode, rem) {
  if (al_truthy(xaProperListP(xs))) {
    return xaAppendFast(xaTrdynTagMode(xs, mode, null), rem);
  } else {
    return cons(cons(head(xs), mode), cons(cons(tail(xs), mode), rem));
  }
}

/** Pushes typed parameter entries `((x T [pred...]) x ...)` onto the collect worklist (`T` as `'ty`, preds as `'expr`). */
function xaTrdynColParams(ps, rem) {
  if ((!pairp(ps))) {
    return rem;
  } else {
    const p = head(ps);
    const r1 = (
      (pairp(p) && pairp(tail(p)))
        ? cons(cons(nth(1n, p), sym("ty")), xaTrdynPushMode(tail(tail(p)), sym("expr"), rem))
        : rem
    );
    return xaTrdynColParams(tail(ps), r1);
  }
}

/**
 * Pushes `let`/`let*`/`par-let` bindings onto the collect worklist (plain `(v rhs)` walks only `rhs` as `'expr`,
 * typed `((v T [pred...]) rhs)` walks `T` as `'ty` and preds/`rhs` as `'expr`).
 */
function xaTrdynColBnds(bs, rem) {
  if ((!pairp(bs))) {
    return rem;
  } else {
    const b = head(bs);
    const r1 = ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)) ? (() => {
      const r0 = cons(cons(nth(1n, b), sym("expr")), rem);
      if ((pairp(head(b)) && pairp(tail(head(b))))) {
        return cons(cons(nth(1n, head(b)), sym("ty")), xaTrdynPushMode(tail(tail(head(b))), sym("expr"), r0));
      } else {
        return r0;
      }
    })() : cons(cons(b, sym("expr")), rem));
    return xaTrdynColBnds(tail(bs), r1);
  }
}

/** Pushes `if-some`/`when-some` binding spec (single `(v e)` / `((v T) e)` or list of bindings) onto `rem`. */
function xaTrdynColSome(spec, rem) {
  if ((!pairp(spec))) {
    return rem;
  } else if (symbolp(head(spec))) {
    return xaTrdynColBnds([spec], rem);
  } else if ((pairp(head(spec)) &&
    pairp(tail(spec)) &&
    (tail(tail(spec)) === null) &&
    symbolp(head(head(spec))) &&
    pairp(tail(head(spec))) &&
    (tail(tail(head(spec))) === null) &&
    (!(pairp(nth(1n, spec)) && pairp(tail(nth(1n, spec))) && (tail(tail(nth(1n, spec))) === null))))) {
    return xaTrdynColBnds([spec], rem);
  } else {
    return xaTrdynColBnds(spec, rem);
  }
}

/** Pushes `[-> ret] body...` tail of `def`/`lambda` onto `rem` (`ret` as `'ty`, rest as `'expr`). */
function xaTrdynColSigTail(xs, rem) {
  if ((pairp(xs) &&
    symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    al_equal(al_str(head(xs)), "->") &&
    pairp(tail(xs)))) {
    return cons(cons(nth(1n, xs), sym("ty")), xaTrdynPushMode(tail(tail(xs)), sym("expr"), rem));
  } else {
    return xaTrdynPushMode(xs, sym("expr"), rem);
  }
}

/** Indirection keeping `xa-trdyn-col-sfields` free of non-tail direct self-recursion on wrapped field lists. */
function xaTrdynColSfields1(fs, rem) {
  return xaTrdynColSfields(fs, rem);
}

/** Pushes `struct`/`defstruct` or `data`-variant field specs onto `rem` (`T` as `'ty`, preds as `'expr`). */
function xaTrdynColSfields(fs, rem) {
  if ((!pairp(fs))) {
    return rem;
  } else {
    const f = head(fs);
    const r1 = ((!pairp(f)) ? rem : (pairp(head(f)) ? xaTrdynColSfields1(f, rem) : (pairp(tail(f)) ? cons(cons(nth(1n, f), sym("ty")), xaTrdynPushMode(tail(tail(f)), sym("expr"), rem)) : rem)));
    return xaTrdynColSfields(tail(fs), r1);
  }
}

/** Pushes `data` variant specs `(V field...)` onto `rem`. */
function xaTrdynColDvars(vs, rem) {
  if ((!pairp(vs))) {
    return rem;
  } else {
    const v = head(vs);
    return xaTrdynColDvars(tail(vs), (pairp(v) ? xaTrdynColSfields(tail(v), rem) : rem));
  }
}

/** Pushes `case` clause bodies onto `rem`, skipping every clause's literal datum key head. */
function xaTrdynColCaseCls(cls, rem) {
  if ((!pairp(cls))) {
    return rem;
  } else {
    const cl = head(cls);
    return xaTrdynColCaseCls(tail(cls), (pairp(cl) ? xaTrdynPushMode(tail(cl), sym("expr"), rem) : rem));
  }
}

/** Pushes `match` (`recv-p` nil) or `recv-match` (`recv-p` t) clauses onto `rem`. */
function xaTrdynColMcls(cls, recvP, rem) {
  if ((!pairp(cls))) {
    return rem;
  } else {
    const cl = head(cls);
    const r1 = (
      pairp(cl)
        ? (() => {
          const pat = head(cl);
          const r0 = xaTrdynPushMode(tail(cl), sym("expr"), rem);
          if ((al_truthy(recvP) && al_truthy(xaTrdynHeadP(pat, ":after")))) {
            return xaTrdynPushMode(tail(pat), sym("expr"), r0);
          } else {
            return cons(cons(pat, sym("pat")), r0);
          }
        })()
        : rem
    );
    return xaTrdynColMcls(tail(cls), recvP, r1);
  }
}

/** Pushes `(record ...)` pattern field items onto `rem` (defaults as `'expr`, sub-patterns as `'pat`). */
function xaTrdynColRecItems(its, rem) {
  if ((!pairp(its))) {
    return rem;
  } else {
    const it = head(its);
    const r1 = (
      (!(pairp(it) && al_truthy(xaProperListP(it))))
        ? rem
        : (() => {
          const n = xaListLen(it);
          if (al_equal(n, 4n)) {
            return cons(cons(nth(3n, it), sym("expr")), rem);
          } else if (al_equal(n, 3n)) {
            return cons(cons(nth(2n, it), sym("pat")), rem);
          } else if (al_equal(n, 2n)) {
            return cons(cons(nth(1n, it), sym("pat")), rem);
          } else {
            return rem;
          }
        })()
    );
    return xaTrdynColRecItems(tail(its), r1);
  }
}

/** Pushes `impl` body entries onto `rem`: `(:type A T)` walks `T` as `'ty`, method definitions as `'expr`. */
function xaTrdynColImpl(es, rem) {
  if ((!pairp(es))) {
    return rem;
  } else {
    const e = head(es);
    const r1 = (
      (al_truthy(xaTrdynHeadP(e, ":type")) && pairp(tail(e)) && pairp(tail(tail(e))))
        ? cons(cons(nth(2n, e), sym("ty")), rem)
        : cons(cons(e, sym("expr")), rem)
    );
    return xaTrdynColImpl(tail(es), r1);
  }
}

/** Dispatches one expression/form node `x` for `xa-trdyn-collect-m` in `'expr` mode. */
function xaTrdynColExprStep(x, rem, acc, ctx) {
  if ((!(symbolp(head(x)) && (!(head(x) === null))))) {
    return xaTrdynCollectM(xaTrdynPushMode(x, sym("expr"), rem), acc, ctx);
  } else {
    const hn = stringDowncase(al_str(head(x)));
    const args = tail(x);
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaTrdynCollectM(rem, acc, ctx);
    } else if (al_truthy(xaTrdynQqFormP(x))) {
      return xaTrdynCollectM(xaTrdynPushMode(xaTrdynQqHoles(x, null), sym("expr"), rem), acc, ctx);
    } else if (al_truthy(xaTrdynPackFormP(x))) {
      return xaTrdynCollectM(xaTrdynPushMode(tail(args), sym("expr"), rem), (al_truthy(xaTrdynTyName(head(args))) ? acc : cons(head(args), acc)), ctx);
    } else if ((al_equal(hn, "case") && pairp(args))) {
      return xaTrdynCollectM(cons(cons(head(args), sym("expr")), xaTrdynColCaseCls(tail(args), rem)), acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(args))) {
      return xaTrdynCollectM(xaTrdynColBnds(head(args), xaTrdynPushMode(tail(args), sym("expr"), rem)), acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "mv-let", "bind")) && pairp(args))) {
      return xaTrdynCollectM(xaTrdynColParams(head(args), xaTrdynPushMode(tail(args), sym("expr"), rem)), acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args))) {
      return xaTrdynCollectM(xaTrdynColSome(head(args), xaTrdynPushMode(tail(args), sym("expr"), rem)), acc, ctx);
    } else if ((al_equal(hn, "match") && pairp(args))) {
      return xaTrdynCollectM(cons(cons(head(args), sym("expr")), xaTrdynColMcls(tail(args), null, rem)), acc, ctx);
    } else if (al_equal(hn, "recv-match")) {
      return xaTrdynCollectM(xaTrdynColMcls(args, true, rem), acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args))) {
      return xaTrdynCollectM(cons(cons(head(args), sym("pat")), xaTrdynPushMode(tail(args), sym("expr"), rem)), acc, ctx);
    } else if ((al_equal(hn, "lambda") && pairp(args))) {
      return xaTrdynCollectM(xaTrdynColParams(head(args), xaTrdynColSigTail(tail(args), rem)), acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      const r1 = xaTrdynColParams(nth(1n, args), xaTrdynColSigTail(tail(tail(args)), rem));
      const r2 = (pairp(head(args)) ? xaTrdynPushMode(tail(head(args)), sym("ty"), r1) : r1);
      return xaTrdynCollectM(r2, acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "struct", "defstruct")) && pairp(args))) {
      return xaTrdynCollectM(xaTrdynColSfields(tail(args), rem), acc, ctx);
    } else if ((al_equal(hn, "data") && pairp(args))) {
      return xaTrdynCollectM(xaTrdynColDvars(tail(args), rem), acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "type", "newtype")) && pairp(args) && pairp(tail(args)))) {
      return xaTrdynCollectM(cons(cons(nth(1n, args), sym("ty")), rem), acc, ctx);
    } else if ((al_equal(hn, "impl") && pairp(args))) {
      return xaTrdynCollectM(xaTrdynColImpl(tail(args), rem), acc, ctx);
    } else if ((al_equal(hn, "__xa_mod_top") && pairp(args) && pairp(tail(args)))) {
      return xaTrdynCollectM(cons(cons(nth(1n, args), sym("expr")), rem), acc, ctx);
    } else if (al_truthy(xaStrIn(
      hn,
      "__xa_struct_meta",
      "__xa_data_meta",
      "__xa_type_meta",
      "__xa_newtype_meta",
      "__xa_trait_meta",
      "__xa_trait_meta2"
    ))) {
      return xaTrdynCollectM(xaTrdynPushMode(args, sym("ty"), rem), acc, ctx);
    } else if ((al_equal(hn, "__xa_uniq") && pairp(args) && pairp(tail(args)))) {
      const q = xaNthSafe(2n, args);
      const r1 = (
        (al_truthy(xaTrdynHeadP(q, "quote")) && pairp(tail(q)))
          ? cons(cons(nth(1n, q), sym("ty")), rem)
          : rem
      );
      return xaTrdynCollectM(cons(cons(nth(1n, args), sym("expr")), r1), acc, ctx);
    } else if ((al_truthy(xaStrIn(hn, "law", "bidi-law", "verify-theorem")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      return xaTrdynCollectM(xaTrdynColParams(nth(1n, args), xaTrdynPushMode(tail(tail(args)), sym("expr"), rem)), acc, ctx);
    } else {
      return xaTrdynCollectM(xaTrdynPushMode(args, sym("expr"), rem), acc, ctx);
    }
  }
}

/**
 * Mode-tagged collector of dyn specs: `'ty` recognizes `(dyn spec)` types, `'pat` walks pattern type/default slots,
 * and `'expr` walks declarations/expressions without treating local `(dyn ...)` calls, `let` bindings, or `case`
 * datum lists as dyn types.
 */
function xaTrdynCollectM(stk, acc, ctx) {
  if ((stk === null)) {
    return acc;
  } else {
    const it = head(stk);
    const x = head(it);
    const mode = tail(it);
    const rem = tail(stk);
    if ((pairp(x) === null)) {
      return xaTrdynCollectM(rem, acc, ctx);
    } else if (al_eq(mode, sym("ty"))) {
      if ((al_truthy(xaTrdynHeadP(x, "quote")) || al_truthy(xaTrdynHeadP(x, "__xa_vec_lit")))) {
        return xaTrdynCollectM(rem, acc, ctx);
      } else if (al_truthy(xaTrdynQqFormP(x))) {
        return xaTrdynCollectM(xaTrdynPushMode(xaTrdynQqHoles(x, null), sym("expr"), rem), acc, ctx);
      } else if (al_truthy(xaTrdynDynTyP(x, ctx))) {
        return xaTrdynCollectM(rem, cons(nth(1n, x), acc), ctx);
      } else if (al_truthy(xaTrdynPackFormP(x))) {
        return xaTrdynCollectM(xaTrdynPushMode(tail(tail(x)), sym("expr"), rem), (al_truthy(xaTrdynTyName(nth(1n, x))) ? acc : cons(nth(1n, x), acc)), ctx);
      } else {
        return xaTrdynCollectM(xaTrdynPushMode(x, sym("ty"), rem), acc, ctx);
      }
    } else if (al_eq(mode, sym("pat"))) {
      if ((al_truthy(xaTrdynHeadP(x, "quote")) || al_truthy(xaTrdynHeadP(x, "__xa_vec_lit")))) {
        return xaTrdynCollectM(rem, acc, ctx);
      } else if ((al_truthy(xaTrdynHeadP(x, ":")) && al_truthy(xaProperListP(x)) && al_equal(xaListLen(x), 3n))) {
        return xaTrdynCollectM(cons(cons(nth(1n, x), sym("pat")), cons(cons(nth(2n, x), sym("ty")), rem)), acc, ctx);
      } else if (al_truthy(xaTrdynHeadP(x, "record"))) {
        return xaTrdynCollectM(xaTrdynColRecItems(tail(x), rem), acc, ctx);
      } else {
        return xaTrdynCollectM(xaTrdynPushMode(tail(x), sym("pat"), rem), acc, ctx);
      }
    } else {
      return xaTrdynColExprStep(x, rem, acc, ctx);
    }
  }
}

/**
 * Every dyn spec written in type positions or `(pack-dyn spec e)` coercions of a form list, quoted data and
 * non-type positions (`let` bindings, `case` keys, expression calls) excluded.
 */
function xaTrdynCollect(stk, acc, ctx) {
  return xaTrdynCollectM(xaTrdynTagMode(stk, sym("expr"), null), acc, ctx);
}

/** Every dyn spec written inside a list of pure type expressions (e.g. trait record signatures). */
function xaTrdynCollectTy(stk, acc, ctx) {
  return xaTrdynCollectM(xaTrdynTagMode(stk, sym("ty"), null), acc, ctx);
}

/**
 * Tests whether a form is a `(dyn spec)` type: the spec names a declared or seeded trait (with `ctx` the symbol
 * `all`, any spec). A list headed by a variable named `dyn`, such as the binding `(dyn (if ...))`, names none.
 */
function xaTrdynDynTyP(x, ctx) {
  return (
    al_truthy(xaTrdynHeadP(x, "dyn"))
      ? (
        pairp(tail(x))
          ? (
            (tail(tail(x)) === null)
              ? (
                al_eq(ctx, sym("all"))
                  ? true
                  : (() => {
                    const sp = nth(1n, x);
                    if ((symbolp(sp) && (!(sp === null)))) {
                      return al_bool((!(xaTrmpTrec(stringDowncase(al_str(sp)), ctx) === null)));
                    } else if ((pairp(sp) && symbolp(head(sp)) && (!(head(sp) === null)))) {
                      return al_bool((!(xaTrmpTrec(stringDowncase(al_str(head(sp))), ctx) === null)));
                    } else {
                      return null;
                    }
                  })()
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Tests whether a form is a `(pack-dyn spec expr)` coercion: exactly two operands, so a `case` clause such as
 * `(pack-dyn t)` that merely names the symbol is never read as one.
 */
function xaTrdynPackFormP(x) {
  return (
    al_truthy(xaTrdynHeadP(x, "pack-dyn"))
      ? (pairp(tail(x)) && (pairp(tail(tail(x))) && al_bool((tail(tail(tail(x))) === null))))
      : null
  );
}

/**
 * Tests whether a form is a one-operand `quasiquote` template: its body is data, and only its depth-0 `,` and `,@`
 * holes are code, so a macro emitting `(pack-dyn Trait ,e)` names no trait of the unit that defines the macro.
 */
function xaTrdynQqFormP(x) {
  return (
    al_truthy(xaTrdynHeadP(x, "quasiquote"))
      ? (pairp(tail(x)) && al_bool((tail(tail(x)) === null)))
      : null
  );
}

/** Pushes the depth-0 hole expressions of a `quasiquote` template onto a walk stack (the template itself is data). */
function xaTrdynQqHoles(x, rest) {
  return xaAppendFast(xaChkPushQqUnqRaw([cons(nth(1n, x), 0n)], null), rest);
}

/**
 * Pushes the elements of a list onto a walk stack (a list's tail is never itself treated as a form, so
 * `(f x dyn (g))` names no dyn type); a dotted tail is pushed as one item.
 */
function xaTrdynPushElems(x, rest) {
  if (al_truthy(xaProperListP(x))) {
    return xaAppendFast(x, rest);
  } else {
    return cons(head(x), cons(tail(x), rest));
  }
}

/**
 * Fails on a quoted dyn struct tag written in source (`'|__struct_ dyn:t|`): dyn values are built only by
 * pack-dyn, whose lowering Pass B emits after this check; source naming a generated thunk or stub fails too.
 */
function xaTrdynChkForge(stk) {
  if ((stk === null)) {
    return true;
  } else if (pairp(head(stk))) {
    return xaTrdynChkForge(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (al_len(al_str(head(stk))) > 13n) &&
    al_equal(stringDowncase(al_sub(al_str(head(stk)), 0n, 14n)), "__struct_ dyn:"))) {
    throw new Error("Type error: dyn values are built only by pack-dyn");
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(xaTrdynGenNameP(stringDowncase(al_str(head(stk))))))) {
    throw new Error(("Type error: " + (al_str(head(stk)) + " names a compiler-generated dyn thunk or stub")));
  } else {
    return xaTrdynChkForge(tail(stk));
  }
}

/** Tests whether a name is one Pass B generates for dyn thunks (`__xat_dyn_`) or check-copy stubs (`__xat_stub_`). */
function xaTrdynGenNameP(nm) {
  return (
    (al_bool((al_len(nm) > 10n)) && al_equal(al_sub(nm, 0n, 10n), "__xat_dyn_")) ||
    (al_bool((al_len(nm) > 11n)) && al_equal(al_sub(nm, 0n, 11n), "__xat_stub_"))
  );
}

/**
 * Trait-pass gate (`xa-tr-needs-loop`): a form needs Pass A when it writes a `pack-dyn` or a forged dyn tag, so
 * a trait-free unit still gets the unknown-trait and forging diagnostics (a `(dyn T)` type with no trait in
 * scope is left to the type checker, as a list headed by a variable named `dyn` is not a type).
 */
function xaTrdynNeedsP(stk, n) {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_truthy(xaTrdynPackFormP(head(stk)))) {
      return true;
    } else {
      return xaTrdynNeedsP(xaTrdynPushElems(head(stk), tail(stk)), (n + 1n));
    }
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (al_len(al_str(head(stk))) > 13n) &&
    al_equal(stringDowncase(al_sub(al_str(head(stk)), 0n, 14n)), "__struct_ dyn:"))) {
    return true;
  } else {
    return xaTrdynNeedsP(tail(stk), (n + 1n));
  }
}

/** Tests whether a form list uses any dyn type or pack-dyn (Pass A's fast-path gate). */
function xaTrdynFormsUseP(forms) {
  return pairp(xaTrdynCollect([forms], null, sym("all")));
}

/** Nominal type of one dyn spec, validating its trait, effect arguments and bindings. */
function xaTrdynSpecType(spec, ctx) {
  const p = xaTrdynSpecParseX(spec, ctx);
  const trec = xaTrmpTrec(nth(0n, p), ctx);
  const tdisp = xaTrTraitDisp(nth(0n, p), ctx);
  const _k = (
    (trec === null)
      ? (() => { throw new Error(("Type error: unknown trait " + (nth(0n, p) + " in a dyn type"))); })()
      : true
  );
  const n = xaListLen(xaTrefTrecEps(trec));
  const _n = (
    (xaListLen(nth(1n, p)) > n)
      ? (() => { throw new Error(("Type error: (dyn " + (tdisp + (") gives more effect arguments than trait " + (tdisp + " declares"))))); })()
      : true
  );
  const sets = xaTrdynSpecSets(nth(1n, p), n, tdisp, null);
  return xaTrdynNomType(xaTrdynNomName(nth(0n, p), nth(2n, p)), xaTrdynRenderAll(sets, null));
}

/**
 * One metadata-only struct record per distinct dyn nominal the specs name, after the object-safety and binding
 * checks; returns `(names-avl . metas)`.
 */
function xaTrdynMetas(specs, ctx, seen, acc) {
  if ((specs === null)) {
    return cons(seen, reverse(acc));
  } else {
    const p = xaTrdynSpecParseX(head(specs), ctx);
    const nm = xaTrdynNomName(nth(0n, p), nth(2n, p));
    if (al_truthy(xaSbHasP(nm, seen))) {
      return xaTrdynMetas(tail(specs), ctx, seen, acc);
    } else {
      const _t = xaTrdynSpecType(head(specs), ctx);
      return xaTrdynMetas(tail(specs), ctx, xaAvlPut(nm, true, seen), cons(xaTrdynStructMeta(nth(0n, p), nth(2n, p), nm, ctx), acc));
    }
  }
}

/**
 * The `(__xa_struct_meta " dyn:<t>" ...)` record of one nominal: slot 1 the receiver (`any`), then one field per
 * slot-order method typed `(fn (any A2 ...) R E)`, the trait's effect parameters its own. The thunk's own dyn
 * parameter is written `any` here so it adds no negative occurrence: the effect variance is the trait's.
 */
function xaTrdynStructMeta(tlow, binds, nm, ctx) {
  const trec = xaTrmpTrec(tlow, ctx);
  const tdisp = xaTrTraitDisp(tlow, ctx);
  const order = xaTrdynSlotOrder(tlow, ctx);
  const ub = xaTrdynUnboundAssoc(order, binds, ctx);
  const _ub = (
    (ub === null)
      ? true
      : (() => { throw new Error(("Type error: (dyn " + (tdisp + (") must bind associated type " + (head(ub) + (" used by method " + (tail(ub) + ("; write (dyn (" + (tdisp + (" (= (" + (head(ub) + ") T)))"))))))))))); })()
  );
  const _s = xaTrdynChkSafe(tlow, binds, ctx, 0n);
  const eps = xaTrefTrecEps(trec);
  const raws = cons(sym("any"), xaTrdynFieldTypes(order, sym("any"), binds, ctx, null));
  return [
    sym("__xa_struct_meta"),
    nm,
    xaListLen(raws),
    cons("any", xaTrdynFnKinds(tail(raws), null)),
    xaListLen(eps),
    raws,
    eps
  ];
}

/** `"fn"` kind strings, one per thunk field. */
function xaTrdynFnKinds(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaTrdynFnKinds(tail(xs), cons("fn", acc));
  }
}

/** Thunk field types of the slot-order methods. */
function xaTrdynFieldTypes(order, selft, binds, ctx, acc) {
  if ((order === null)) {
    return reverse(acc);
  } else {
    return xaTrdynFieldTypes(tail(order), selft, binds, ctx, cons(xaTrdynMethodFty(head(order), selft, binds, ctx, null), acc));
  }
}

/**
 * Function type of one slot's thunk: the dyn value, then the method's other parameters, its result and clause,
 * all with bound associated types substituted and the effect clause under `sigma` (nil keeps variables).
 */
function xaTrdynMethodFty(ent, selft, binds, ctx, sigma) {
  const r = tail(ent);
  const tp = head(xaTrmpTrecTps(xaTrmpTrec(head(ent), ctx)));
  const ps = xaTrefSubst(xaTrdynBindTys(xaTrefPtys(tail(nth(2n, r)), null), binds, tp, null), sigma);
  const ret = xaTrefSubst(xaTrdynBindTy(nth(3n, r), binds, tp), sigma);
  return [sym("fn"), cons(selft, ps), ret, xaTrefRender(xaTrefNorm(nth(4n, r), sigma))];
}

/** Rewrites `(dyn spec)` to its nominal type inside a pure type expression. */
function xaTrdynRwTy(x, ctx) {
  if ((pairp(x) === null)) {
    return x;
  } else if ((al_truthy(xaTrdynHeadP(x, "quote")) || al_truthy(xaTrdynHeadP(x, "__xa_vec_lit")))) {
    return x;
  } else if (al_truthy(xaTrdynQqFormP(x))) {
    return [head(x), xaTrdynRwQq(nth(1n, x), 0n, ctx)];
  } else if (al_truthy(xaTrdynDynTyP(x, ctx))) {
    return xaTrdynSpecType(nth(1n, x), ctx);
  } else if (al_truthy(xaTrdynPackFormP(x))) {
    return cons(head(x), cons(xaTrdynNominal(nth(1n, x), ctx), xaTrdynRwElems(tail(tail(x)), ctx, null)));
  } else {
    return xaTrdynRwTyElems(x, ctx, null);
  }
}

/** Rewrites each element of a type list in `'ty` mode, preserving dotted tails. */
function xaTrdynRwTyElems(xs, ctx, acc) {
  if (pairp(xs)) {
    return xaTrdynRwTyElems(tail(xs), ctx, cons(xaTrdynRwTy1(head(xs), ctx), acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/** Indirection keeping `xa-trdyn-rw-ty` free of non-tail direct self-recursion. */
function xaTrdynRwTy1(x, ctx) {
  return xaTrdynRwTy(x, ctx);
}

/** Rewrites typed parameter entries `((x T [pred...]) x ...)` (`T` as type, preds as expr). */
function xaTrdynRwParams(ps, ctx, acc) {
  if ((!pairp(ps))) {
    return xaRevPrepend(acc, ps);
  } else {
    const p = head(ps);
    const np = (
      (pairp(p) && pairp(tail(p)))
        ? cons(head(p), cons(xaTrdynRwTy1(nth(1n, p), ctx), xaTrdynRwElems(tail(tail(p)), ctx, null)))
        : p
    );
    return xaTrdynRwParams(tail(ps), ctx, cons(np, acc));
  }
}

/** Rewrites `let`/`let*`/`par-let` bindings (plain `(v rhs)` keeps `v` verbatim; typed `((v T [pred...]) rhs)` rewrites `T`). */
function xaTrdynRwBnds(bs, ctx, acc) {
  if ((!pairp(bs))) {
    return xaRevPrepend(acc, bs);
  } else {
    const b = head(bs);
    const nb = ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)) ? (() => {
      const nlhs = (
        (pairp(head(b)) && pairp(tail(head(b))))
          ? cons(
            head(head(b)),
            cons(xaTrdynRwTy1(nth(1n, head(b)), ctx), xaTrdynRwElems(tail(tail(head(b))), ctx, null))
          )
          : head(b)
      );
      return [nlhs, xaTrdynRw1(nth(1n, b), ctx)];
    })() : xaTrdynRw1(b, ctx));
    return xaTrdynRwBnds(tail(bs), ctx, cons(nb, acc));
  }
}

/** Rewrites `if-some`/`when-some` binding spec. */
function xaTrdynRwSome(spec, ctx) {
  if ((!pairp(spec))) {
    return spec;
  } else if (symbolp(head(spec))) {
    return head(xaTrdynRwBnds([spec], ctx, null));
  } else if ((pairp(head(spec)) &&
    pairp(tail(spec)) &&
    (tail(tail(spec)) === null) &&
    symbolp(head(head(spec))) &&
    pairp(tail(head(spec))) &&
    (tail(tail(head(spec))) === null) &&
    (!(pairp(nth(1n, spec)) && pairp(tail(nth(1n, spec))) && (tail(tail(nth(1n, spec))) === null))))) {
    return head(xaTrdynRwBnds([spec], ctx, null));
  } else {
    return xaTrdynRwBnds(spec, ctx, null);
  }
}

/** Rewrites `[-> ret] body...` tail of `def`/`lambda`. */
function xaTrdynRwSigTail(xs, ctx) {
  if ((pairp(xs) &&
    symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    al_equal(al_str(head(xs)), "->") &&
    pairp(tail(xs)))) {
    return cons(head(xs), cons(xaTrdynRwTy1(nth(1n, xs), ctx), xaTrdynRwElems(tail(tail(xs)), ctx, null)));
  } else {
    return xaTrdynRwElems(xs, ctx, null);
  }
}

/** Indirection keeping `xa-trdyn-rw-sfields` free of non-tail direct self-recursion on wrapped field lists. */
function xaTrdynRwSfields1(fs, ctx) {
  return xaTrdynRwSfields(fs, ctx, null);
}

/** Rewrites `struct`/`defstruct` or `data`-variant field specs. */
function xaTrdynRwSfields(fs, ctx, acc) {
  if ((!pairp(fs))) {
    return xaRevPrepend(acc, fs);
  } else {
    const f = head(fs);
    const nf = ((!pairp(f)) ? f : (pairp(head(f)) ? xaTrdynRwSfields1(f, ctx) : (pairp(tail(f)) ? cons(head(f), cons(xaTrdynRwTy1(nth(1n, f), ctx), xaTrdynRwElems(tail(tail(f)), ctx, null))) : f)));
    return xaTrdynRwSfields(tail(fs), ctx, cons(nf, acc));
  }
}

/** Rewrites `data` variant specs `(V field...)`. */
function xaTrdynRwDvars(vs, ctx, acc) {
  if ((!pairp(vs))) {
    return xaRevPrepend(acc, vs);
  } else {
    const v = head(vs);
    const nv = (pairp(v) ? cons(head(v), xaTrdynRwSfields(tail(v), ctx, null)) : v);
    return xaTrdynRwDvars(tail(vs), ctx, cons(nv, acc));
  }
}

/** Rewrites `case` clause bodies while keeping each clause's literal datum key head verbatim. */
function xaTrdynRwCaseCls(cls, ctx, acc) {
  if ((!pairp(cls))) {
    return xaRevPrepend(acc, cls);
  } else {
    const cl = head(cls);
    const ncl = (pairp(cl) ? cons(head(cl), xaTrdynRwElems(tail(cl), ctx, null)) : cl);
    return xaTrdynRwCaseCls(tail(cls), ctx, cons(ncl, acc));
  }
}

/** Rewrites a pattern: `(: inner T)` rewrites `T` as type, `(record ...)` defaults as expr, sub-patterns as pat. */
function xaTrdynRwPat(p, ctx) {
  if ((!pairp(p))) {
    return p;
  } else if ((al_truthy(xaTrdynHeadP(p, "quote")) || al_truthy(xaTrdynHeadP(p, "__xa_vec_lit")))) {
    return p;
  } else if ((al_truthy(xaTrdynHeadP(p, ":")) && al_truthy(xaProperListP(p)) && al_equal(xaListLen(p), 3n))) {
    return [head(p), xaTrdynRwPat1(nth(1n, p), ctx), xaTrdynRwTy1(nth(2n, p), ctx)];
  } else if (al_truthy(xaTrdynHeadP(p, "record"))) {
    return cons(head(p), xaTrdynRwRecItems(tail(p), ctx, null));
  } else {
    return cons(head(p), xaTrdynRwPatElems(tail(p), ctx, null));
  }
}

/** Indirection keeping `xa-trdyn-rw-pat` free of non-tail direct self-recursion. */
function xaTrdynRwPat1(p, ctx) {
  return xaTrdynRwPat(p, ctx);
}

/** Rewrites sub-pattern list elements in `'pat` mode. */
function xaTrdynRwPatElems(xs, ctx, acc) {
  if (pairp(xs)) {
    return xaTrdynRwPatElems(tail(xs), ctx, cons(xaTrdynRwPat1(head(xs), ctx), acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/** Rewrites `(record ...)` pattern field items. */
function xaTrdynRwRecItems(its, ctx, acc) {
  if ((!pairp(its))) {
    return xaRevPrepend(acc, its);
  } else {
    const it = head(its);
    const nit = (
      (!(pairp(it) && al_truthy(xaProperListP(it))))
        ? it
        : (() => {
          const n = xaListLen(it);
          if (al_equal(n, 4n)) {
            return [nth(0n, it), nth(1n, it), nth(2n, it), xaTrdynRw1(nth(3n, it), ctx)];
          } else if (al_equal(n, 3n)) {
            return [nth(0n, it), nth(1n, it), xaTrdynRwPat1(nth(2n, it), ctx)];
          } else if (al_equal(n, 2n)) {
            return [nth(0n, it), xaTrdynRwPat1(nth(1n, it), ctx)];
          } else {
            return it;
          }
        })()
    );
    return xaTrdynRwRecItems(tail(its), ctx, cons(nit, acc));
  }
}

/** Rewrites `match` / `recv-match` clauses. */
function xaTrdynRwMcls(cls, recvP, ctx, acc) {
  if ((!pairp(cls))) {
    return xaRevPrepend(acc, cls);
  } else {
    const cl = head(cls);
    const ncl = (
      pairp(cl)
        ? (() => {
          const pat = head(cl);
          return cons(
            (
              (al_truthy(recvP) && al_truthy(xaTrdynHeadP(pat, ":after")))
                ? cons(head(pat), xaTrdynRwElems(tail(pat), ctx, null))
                : xaTrdynRwPat1(pat, ctx)
            ),
            xaTrdynRwElems(tail(cl), ctx, null)
          );
        })()
        : cl
    );
    return xaTrdynRwMcls(tail(cls), recvP, ctx, cons(ncl, acc));
  }
}

/** Rewrites `impl` body entries (`(:type A T)` rewrites `T` as type, methods as forms). */
function xaTrdynRwImpl(es, ctx, acc) {
  if ((!pairp(es))) {
    return xaRevPrepend(acc, es);
  } else {
    const e = head(es);
    const ne = (
      (al_truthy(xaTrdynHeadP(e, ":type")) && pairp(tail(e)) && pairp(tail(tail(e))))
        ? [nth(0n, e), nth(1n, e), xaTrdynRwTy1(nth(2n, e), ctx)]
        : xaTrdynRw1(e, ctx)
    );
    return xaTrdynRwImpl(tail(es), ctx, cons(ne, acc));
  }
}

/**
 * Rewrites `(dyn spec)` in type positions and `(pack-dyn spec e)` in expressions of a form/expression tree,
 * leaving quoted data, quasiquote templates (outside holes), `case` datum lists, `let` binder pairs, and
 * expression calls `(dyn ...)` untouched.
 */
function xaTrdynRw(x, ctx) {
  if ((pairp(x) === null)) {
    return x;
  } else if ((!(symbolp(head(x)) && (!(head(x) === null))))) {
    return xaTrdynRwElems(x, ctx, null);
  } else {
    const hd = head(x);
    const hn = stringDowncase(al_str(head(x)));
    const args = tail(x);
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return x;
    } else if (al_truthy(xaTrdynQqFormP(x))) {
      return [hd, xaTrdynRwQq(head(args), 0n, ctx)];
    } else if (al_truthy(xaTrdynPackFormP(x))) {
      return cons(hd, cons(xaTrdynNominal(head(args), ctx), xaTrdynRwElems(tail(args), ctx, null)));
    } else if ((al_equal(hn, "case") && pairp(args))) {
      return cons(hd, cons(xaTrdynRw1(head(args), ctx), xaTrdynRwCaseCls(tail(args), ctx, null)));
    } else if ((al_truthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(args))) {
      return cons(hd, cons(xaTrdynRwBnds(head(args), ctx, null), xaTrdynRwElems(tail(args), ctx, null)));
    } else if ((al_truthy(xaStrIn(hn, "mv-let", "bind")) && pairp(args))) {
      return cons(hd, cons(xaTrdynRwParams(head(args), ctx, null), xaTrdynRwElems(tail(args), ctx, null)));
    } else if ((al_truthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args))) {
      return cons(hd, cons(xaTrdynRwSome(head(args), ctx), xaTrdynRwElems(tail(args), ctx, null)));
    } else if ((al_equal(hn, "match") && pairp(args))) {
      return cons(hd, cons(xaTrdynRw1(head(args), ctx), xaTrdynRwMcls(tail(args), null, ctx, null)));
    } else if (al_equal(hn, "recv-match")) {
      return cons(hd, xaTrdynRwMcls(args, true, ctx, null));
    } else if ((al_truthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args))) {
      return cons(hd, cons(xaTrdynRwPat1(head(args), ctx), xaTrdynRwElems(tail(args), ctx, null)));
    } else if ((al_equal(hn, "lambda") && pairp(args))) {
      return cons(hd, cons(xaTrdynRwParams(head(args), ctx, null), xaTrdynRwSigTail(tail(args), ctx)));
    } else if ((al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      const nhdr = (
        pairp(head(args))
          ? cons(head(head(args)), xaTrdynRwTyElems(tail(head(args)), ctx, null))
          : head(args)
      );
      return cons(
        hd,
        cons(nhdr, cons(xaTrdynRwParams(nth(1n, args), ctx, null), xaTrdynRwSigTail(tail(tail(args)), ctx)))
      );
    } else if ((al_truthy(xaStrIn(hn, "struct", "defstruct")) && pairp(args))) {
      return cons(hd, cons(head(args), xaTrdynRwSfields(tail(args), ctx, null)));
    } else if ((al_equal(hn, "data") && pairp(args))) {
      return cons(hd, cons(head(args), xaTrdynRwDvars(tail(args), ctx, null)));
    } else if ((al_truthy(xaStrIn(hn, "type", "newtype")) && pairp(args) && pairp(tail(args)))) {
      return cons(hd, cons(head(args), cons(xaTrdynRwTy1(nth(1n, args), ctx), tail(tail(args)))));
    } else if ((al_equal(hn, "impl") && pairp(args))) {
      return cons(hd, cons(head(args), xaTrdynRwImpl(tail(args), ctx, null)));
    } else if ((al_equal(hn, "__xa_mod_top") && pairp(args) && pairp(tail(args)))) {
      return [hd, head(args), xaTrdynRw1(nth(1n, args), ctx)];
    } else if (al_truthy(xaStrIn(
      hn,
      "__xa_struct_meta",
      "__xa_data_meta",
      "__xa_type_meta",
      "__xa_newtype_meta",
      "__xa_trait_meta",
      "__xa_trait_meta2"
    ))) {
      return cons(hd, xaTrdynRwTyElems(args, ctx, null));
    } else if ((al_equal(hn, "__xa_uniq") && pairp(args) && pairp(tail(args)))) {
      const q = xaNthSafe(2n, args);
      const nq = (
        (al_truthy(xaTrdynHeadP(q, "quote")) && pairp(tail(q)))
          ? [head(q), xaTrdynRwTy1(nth(1n, q), ctx)]
          : q
      );
      if (pairp(tail(tail(args)))) {
        return cons(hd, cons(head(args), cons(xaTrdynRw1(nth(1n, args), ctx), cons(nq, tail(tail(tail(args)))))));
      } else {
        return [hd, head(args), xaTrdynRw1(nth(1n, args), ctx)];
      }
    } else if ((al_truthy(xaStrIn(hn, "law", "bidi-law", "verify-theorem")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      return cons(
        hd,
        cons(
          head(args),
          cons(xaTrdynRwParams(nth(1n, args), ctx, null), xaTrdynRwElems(tail(tail(args)), ctx, null))
        )
      );
    } else {
      return cons(hd, xaTrdynRwElems(args, ctx, null));
    }
  }
}

/** Rewrites each element of a list (never its tails as forms), keeping a dotted tail as written. */
function xaTrdynRwElems(xs, ctx, acc) {
  if (pairp(xs)) {
    return xaTrdynRwElems(tail(xs), ctx, cons(xaTrdynRw1(head(xs), ctx), acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/** Indirection keeping `xa-trdyn-rw` free of non-tail direct self-recursion. */
function xaTrdynRw1(x, ctx) {
  return xaTrdynRw(x, ctx);
}

/**
 * Rebuilds a quasiquote template at nesting `depth`, rewriting only its depth-0 `,` / `,@` holes as code; nested
 * templates step the depth exactly as `xa-chk-push-qq-unq-raw` does, and `__xa_vec_lit` elements stay elements.
 */
function xaTrdynRwQq(x, depth, ctx) {
  if ((pairp(x) === null)) {
    return x;
  } else if (((al_truthy(xaTrdynHeadP(x, "unquote")) || al_truthy(xaTrdynHeadP(x, "unquote-splicing"))) &&
    pairp(tail(x)) &&
    (tail(tail(x)) === null))) {
    return [
      head(x),
      (
        al_equal(depth, 0n)
          ? xaTrdynRw1(nth(1n, x), ctx)
          : xaTrdynRwQq1(nth(1n, x), (depth - 1n), ctx)
      )
    ];
  } else if (al_truthy(xaTrdynQqFormP(x))) {
    return [head(x), xaTrdynRwQq1(nth(1n, x), (depth + 1n), ctx)];
  } else if (al_truthy(xaTrdynHeadP(x, "__xa_vec_lit"))) {
    return cons(head(x), xaTrdynRwQqElems(tail(x), depth, ctx, null));
  } else {
    return cons(xaTrdynRwQq1(head(x), depth, ctx), xaTrdynRwQq1(tail(x), depth, ctx));
  }
}

/** Rebuilds each element of a quasiquoted `__xa_vec_lit` element list, keeping a dotted tail as written. */
function xaTrdynRwQqElems(xs, depth, ctx, acc) {
  if (pairp(xs)) {
    return xaTrdynRwQqElems(tail(xs), depth, ctx, cons(xaTrdynRwQq1(head(xs), depth, ctx), acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/** Indirection keeping `xa-trdyn-rw-qq` free of non-tail direct self-recursion. */
function xaTrdynRwQq1(x, depth, ctx) {
  return xaTrdynRwQq(x, depth, ctx);
}

/**
 * Pass A entry (Section 4.2): checks object safety for every trait a dyn type or pack-dyn names, prepends one
 * metadata-only struct record per nominal (no constructor, predicate or accessor) and rewrites dyn types; takes
 * and returns Pass A's `(forms . ctx)`, recording each nominal's spec in `ctx` for Pass B.
 */
function xaTrdynPassA(forms0, r) {
  const forms = head(r);
  const ctx0 = tail(r);
  const _fg = xaTrdynChkForge([forms]);
  const tns = xaTrdynTraitNames(forms0, (() => {
    const h = xaAvlGet(" ?ifm", ctx0);
    if (al_truthy(h)) {
      return tail(h);
    } else {
      return null;
    }
  })(), null);
  const notes = xaTrmpNotes(ctx0);
  const specs = xaTrdynCollect([forms], xaTrdynAbSpecs(notes, ctx0, xaTrdynTrecSpecs(tns, ctx0, null)), ctx0);
  if ((specs === null)) {
    return r;
  } else {
    const ctx = xaTrdynRwAbAll(notes, ctx0, xaTrdynRwTrecs(tns, ctx0, ctx0));
    const mr = xaTrdynMetas(reverse(specs), ctx, null, null);
    return cons(xaAppendFast(tail(mr), xaTrdynRw(forms, ctx)), xaTrdynNoteNoms(specs, ctx));
  }
}

/** Lowercase names of the traits a unit declares (its `trait` forms) and seeds (sibling trait records). */
function xaTrdynTraitNames(forms, ifm, acc) {
  if (pairp(forms)) {
    const f = head(forms);
    const h = ((al_truthy(xaTrdynHeadP(f, "trait")) && pairp(tail(f))) ? nth(1n, f) : null);
    const nm = ((symbolp(h) && (!(h === null))) ? h : ((pairp(h) && symbolp(head(h))) ? head(h) : null));
    return xaTrdynTraitNames(tail(forms), ifm, (al_truthy(nm) ? cons(stringDowncase(al_str(nm)), acc) : acc));
  } else if (pairp(ifm)) {
    const m = head(ifm);
    return xaTrdynTraitNames(null, tail(ifm), (
      ((al_truthy(xaTrdynHeadP(m, "__xa_trait_meta2")) ||
          al_truthy(xaTrdynHeadP(m, "__xa_trait_meta"))) &&
        pairp(tail(m)) &&
        stringp(nth(1n, m)))
        ? cons(stringDowncase(nth(1n, m)), acc)
        : acc
    ));
  } else {
    return acc;
  }
}

/**
 * Dyn specs written in the trait records' method signatures (Pass A lowers trait forms into records before
 * the dyn rewrite, so their dyn types need the nominal structs too).
 */
function xaTrdynTrecSpecs(tns, ctx, acc) {
  if ((tns === null)) {
    return acc;
  } else {
    return xaTrdynTrecSpecs(tail(tns), ctx, xaTrdynCollectTy(xaTrdynTrecTypes(xaTrmpTrec(head(tns), ctx)), acc, ctx));
  }
}

/**
 * Every method parameter and result type of a trait record (slot 2 holds the method records
 * `(_ name ((param . type) ...) ret ...)`).
 */
function xaTrdynTrecTypes(trec) {
  return xaTrdynMrecTypes((pairp(trec) ? xaNthSafe(2n, trec) : null), null);
}

/** Parameter and result types of a list of method records. */
function xaTrdynMrecTypes(recs, acc) {
  if ((pairp(recs) === null)) {
    return acc;
  } else {
    const r = head(recs);
    return xaTrdynMrecTypes(tail(recs), (
      (pairp(r) && pairp(tail(r)) && pairp(tail(tail(r))))
        ? cons(xaNthSafe(3n, r), xaTrdynPtypes(nth(2n, r), acc))
        : acc
    ));
  }
}

/** Types of `(param . type)` pairs. */
function xaTrdynPtypes(ps, acc) {
  if ((pairp(ps) === null)) {
    return acc;
  } else {
    return xaTrdynPtypes(tail(ps), (pairp(head(ps)) ? cons(tail(head(ps)), acc) : acc));
  }
}

/** A trait record with the dyn types of its method parameters and results rewritten to nominals. */
function xaTrdynRwTrec(trec, ctx) {
  return xaTrefPutNth(trec, 2n, xaTrdynRwMrecs(nth(2n, trec), ctx, null), null);
}

/** Method records with their parameter types and result rewritten. */
function xaTrdynRwMrecs(recs, ctx, acc) {
  if ((pairp(recs) === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    return xaTrdynRwMrecs(tail(recs), ctx, cons(
      (
        (pairp(r) && pairp(tail(r)) && pairp(tail(tail(r))) && pairp(tail(tail(tail(r)))))
          ? xaTrefPutNth(
            xaTrefPutNth(r, 2n, xaTrdynRwPs(nth(2n, r), ctx, null), null),
            3n,
            xaTrdynRwTy(nth(3n, r), ctx),
            null
          )
          : r
      ),
      acc
    ));
  }
}

/** `(param . type)` pairs with each type rewritten. */
function xaTrdynRwPs(ps, ctx, acc) {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrdynRwPs(tail(ps), ctx, cons((pairp(head(ps)) ? cons(head(head(ps)), xaTrdynRwTy(tail(head(ps)), ctx)) : head(ps)), acc));
  }
}

/**
 * Rewrites the dyn types inside every listed trait record that has one, so trait method signatures compare
 * against the nominal types callers use.
 */
function xaTrdynRwTrecs(tns, ctx0, ctx) {
  if ((tns === null)) {
    return ctx;
  } else {
    const tr = xaTrmpTrec(head(tns), ctx0);
    return xaTrdynRwTrecs(tail(tns), ctx0, (
      ((tr === null) || (xaTrdynCollectTy(xaTrdynTrecTypes(tr), null, ctx0) === null))
        ? ctx
        : xaAvlPut(("t:" + head(tns)), xaTrdynRwTrec(tr, ctx0), ctx)
    ));
  }
}

/**
 * Collects dyn specs written in local impls' associated-type bindings (`(:type A (dyn T))`), which Pass A lowered
 * into `ctx` before `xa-trdyn-pass-a` ran.
 */
function xaTrdynAbSpecs(notes, ctx, acc) {
  if ((notes === null)) {
    return acc;
  } else {
    return xaTrdynAbSpecs(tail(notes), ctx, xaTrdynAbBindSpecs(nth(6n, head(notes)), ctx, acc));
  }
}

/** Collects dyn specs from one `(name . type)` associated-type binding list. */
function xaTrdynAbBindSpecs(bs, ctx, acc) {
  if ((bs === null)) {
    return acc;
  } else {
    return xaTrdynAbBindSpecs(tail(bs), ctx, xaTrdynCollectTy([tail(head(bs))], acc, ctx));
  }
}

/** Rewrites `(dyn ...)` inside a `(name . type)` associated-type binding list. */
function xaTrdynRwAbBinds(bs, ctx, acc) {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    return xaTrdynRwAbBinds(tail(bs), ctx, cons(cons(head(head(bs)), xaTrdynRwTy(tail(head(bs)), ctx)), acc));
  }
}

/** Rewrites associated-type bindings inside `pp:<trait>` parameterized impl records. */
function xaTrdynRwPpRecs(recs, ctx, acc) {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const rec = head(recs);
    return xaTrdynRwPpRecs(tail(recs), ctx, cons(
      (
        (nth(3n, rec) === null)
          ? rec
          : xaTrefPutNth(rec, 3n, xaTrdynRwAbBinds(nth(3n, rec), ctx, null), null)
      ),
      acc
    ));
  }
}

/** Rewrites associated-type bindings inside `ab:`, `pp:`, `p:`, and ` ?mpimpls` entries of `ctx`. */
function xaTrdynRwAbAll(notes, ctx0, ctx) {
  if ((notes === null)) {
    return ctx;
  } else {
    return xaTrdynRwAbLoop(notes, ctx0, ctx, null, null);
  }
}

/** Worker of `xa-trdyn-rw-ab-all` updating concrete `ab:`, parameterized `pp:`/`p:`, and ` ?mpimpls` notes. */
function xaTrdynRwAbLoop(notes, ctx0, ctx, ppseen, nacc) {
  if ((notes === null)) {
    return xaAvlPut(" ?mpimpls", reverse(nacc), ctx);
  } else {
    const info = head(notes);
    const bs = nth(6n, info);
    if (((bs === null) || (xaTrdynAbBindSpecs(bs, ctx0, null) === null))) {
      return xaTrdynRwAbLoop(tail(notes), ctx0, ctx, ppseen, cons(info, nacc));
    } else {
      const tlow = nth(0n, info);
      const nbs = xaTrdynRwAbBinds(bs, ctx0, null);
      const ninfo = xaTrefPutNth(info, 6n, nbs, null);
      const ivars = nth(5n, info);
      if ((ivars === null)) {
        const ident = xaTrmpTupleIdent(nth(3n, info));
        return xaTrdynRwAbLoop(tail(notes), ctx0, xaAvlPut(("ab:" + xaTrK2(tlow, ident)), nbs, ctx), ppseen, cons(ninfo, nacc));
      } else {
        const p0 = head(nth(2n, info));
        const ctx1 = (
          ((tail(nth(2n, info)) === null) && al_eq(head(p0), sym("k")) && al_truthy(nth(7n, info)))
            ? (() => {
              const pk = ("p:" + xaTrK2(tlow, nth(1n, p0)));
              const ph = xaAvlGet(pk, ctx);
              if ((ph === null)) {
                return ctx;
              } else {
                return xaAvlPut(pk, xaTrefPutNth(tail(ph), 4n, nbs, null), ctx);
              }
            })()
            : ctx
        );
        const ctx2 = (
          al_truthy(xaSbHasP(tlow, ppseen))
            ? ctx1
            : (() => {
              const pph = xaAvlGet(("pp:" + tlow), ctx1);
              if ((pph === null)) {
                return ctx1;
              } else {
                return xaAvlPut(("pp:" + tlow), xaTrdynRwPpRecs(tail(pph), ctx0, null), ctx1);
              }
            })()
        );
        return xaTrdynRwAbLoop(tail(notes), ctx0, ctx2, xaAvlPut(tlow, true, ppseen), cons(ninfo, nacc));
      }
    }
  }
}

/** Parsed spec `(tlow bindings)` of a dyn nominal name, recorded by Pass A under `dyn:<name>`. */
function xaTrdynNomInfo(nm, ctx) {
  const h = xaAvlGet(("dyn:" + nm), ctx);
  if ((h === null)) {
    return [xaTrdynNameTrait(nm), null];
  } else {
    return tail(h);
  }
}

/** Records the parsed spec of every nominal a spec list names, for Pass B. */
function xaTrdynNoteNoms(specs, ctx) {
  if ((specs === null)) {
    return ctx;
  } else {
    const p = xaTrdynSpecParseX(head(specs), ctx);
    return xaTrdynNoteNoms(tail(specs), xaAvlPut(("dyn:" + xaTrdynNomName(nth(0n, p), nth(2n, p))), [nth(0n, p), nth(2n, p)], ctx));
  }
}

/** Effect sets a dyn nominal type carries (its effect arguments in normal form). */
function xaTrdynTySets(ty) {
  if (pairp(ty)) {
    return xaTrefNormSets(tail(ty), null, null);
  } else {
    return null;
  }
}

/** Display of a dyn nominal type as its source spec, `(source !fs)`. */
function xaTrdynShow(ty, ctx) {
  const nm = xaTrdynTyName(ty);
  return ("(" + (xaTrTraitDisp(xaTrdynNameTrait(nm), ctx) + (xaTrdynShowSets(xaTrdynTySets(ty), "") + (xaTrdynShowBinds(nth(1n, xaTrdynNomInfo(nm, ctx)), "") + ")"))));
}

/** Space-led display of `(= (A) T)` bindings. */
function xaTrdynShowBinds(bs, acc) {
  if ((bs === null)) {
    return acc;
  } else {
    return xaTrdynShowBinds(tail(bs), (acc + (" (= (" + (head(head(bs)) + (") " + (xaTrTyShow(tail(head(bs))) + ")"))))));
  }
}

/** Space-led display of a list of sets. */
function xaTrdynShowSets(sets, acc) {
  if ((sets === null)) {
    return acc;
  } else {
    return xaTrdynShowSets(tail(sets), (acc + (" " + xaTrefShow(head(sets)))));
  }
}

/** Tests whether an inferred receiver type is unusable for packing: unknown, `any`, open or itself dyn. */
function xaTrdynBadRecvP(c, tps) {
  return (
    (c === null)
      ? true
      : (
        al_equal(xaTrTyKey(c), "any")
          ? true
          : ((!(xaTrdynTyName(c) === null)) ? true : xaTrTyOpenP(c, tps))
      )
  );
}

/** Variance check of a pack's effect arguments against the receiver's instance effects (Section 4.4). */
function xaTrdynChkPackEffs(teps, vars, eff, req, tdisp, cshow, spec) {
  if (((teps === null) || (eff === null) || ((pairp(eff) === null) && (pairp(req) === null)))) {
    return true;
  } else {
    const var_ = (pairp(vars) ? head(vars) : "inv");
    const e = (pairp(eff) ? head(eff) : null);
    const r = (pairp(req) ? head(req) : null);
    if (al_truthy(xaTrefVarOkP(var_, e, r))) {
      return xaTrdynChkPackEffs(tail(teps), (pairp(vars) ? tail(vars) : null), (pairp(eff) ? tail(eff) : null), (pairp(req) ? tail(req) : null), tdisp, cshow, spec);
    } else {
      throw new Error(xaTrefCatAll(
  [
    "Type error: pack-dyn: impl ",
    tdisp,
    " for ",
    cshow,
    " has effects ",
    xaTrefShow(e),
    " incompatible with (dyn ",
    spec,
    ") (",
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

/** Associated-type equality of a pack (Section 4.4): every binding of the spec equals the impl's own. */
function xaTrdynChkPackBinds(binds, tlow, c, tdisp, cshow, spec, ctx) {
  if ((binds === null)) {
    return true;
  } else {
    const ident = xaTrTyIdent(c);
    const ab = ((ident === null) ? null : xaAvlGet(("ab:" + xaTrK2(tlow, ident)), ctx));
    const hit0 = ((ab === null) ? null : xaTrdynBindOf(head(head(binds)), tail(ab)));
    const hit = (al_truthy(hit0) ? hit0 : xaTrdynProjBind(head(head(binds)), c, ctx));
    const want = tail(head(binds));
    if ((al_truthy(hit) && al_equal(xaTrTyKey(tail(hit)), xaTrTyKey(want)))) {
      return xaTrdynChkPackBinds(tail(binds), tlow, c, tdisp, cshow, spec, ctx);
    } else {
      throw new Error(xaTrefCatAll(
  [
    "Type error: pack-dyn: impl ",
    tdisp,
    " for ",
    cshow,
    " binds ",
    head(head(binds)),
    " to ",
    (al_truthy(hit) ? xaTrTyShow(tail(hit)) : "nothing"),
    ", but (dyn ",
    spec,
    ") requires ",
    xaTrTyShow(want)
  ],
  ""
));
    }
  }
}

/**
 * Binding of an associated type at receiver `c` that no concrete `ab:` record holds directly (a parameterized
 * impl's binding, or one an object-safe supertrait's impl makes): the projection `(A c)` normalized through
 * every impl, as `(name . type)`, or nil when no impl selects it.
 */
function xaTrdynProjBind(aname, c, ctx) {
  const proj = [stringToSymbol(aname), c];
  const nt = (al_truthy(xaTratProjP(proj, ctx)) ? xaTratNormalize(proj, ctx, null) : proj);
  if (al_equal(nt, proj)) {
    return null;
  } else {
    return cons(aname, nt);
  }
}

/**
 * Name of the thunk serving slot method `m` of trait `tlow` in a pack of receiver component `comp` into nominal `nm`.
 * The thunk's first parameter has the nominal's type, so the name keys on it: the plain nominal of `tlow` keeps
 * `__xat_dyn_<t>_<c>_<m>`, and any other one (a subtrait's, or one binding associated types) is prefixed as
 * `__xat_dyn__<nominal>_<t>_<c>_<m>`. z-encoded components hold no `_` and are never empty, so the forms never meet.
 */
function xaTrdynThunkName(nm, tlow, comp, m) {
  const tail_2 = (xaTrZenc(tlow) + ("_" + (xaTrZenc(comp) + ("_" + xaTrZenc(xaTrBaseName(m))))));
  if (al_equal(nm, xaTrdynNomName(tlow, null))) {
    return ("__xat_dyn_" + tail_2);
  } else {
    return ("__xat_dyn__" + (xaTrZenc(al_sub(nm, 5n, al_len(nm))) + ("_" + tail_2)));
  }
}

/** Typed thunk parameters `((p1 A1) ...)`. */
function xaTrdynThunkPs(tys, i, acc) {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xaTrdynThunkPs(tail(tys), (i + 1n), cons([stringToSymbol(("__xa_dyn_p" + al_str(i))), head(tys)], acc));
  }
}

/**
 * Builds (once per unit and nominal) and rewrites the thunk of one slot: a private `def-` taking the dyn value and
 * the method's other parameters, declaring only the method's own effects under the receiver's impl, and calling the
 * receiver's impl through a `__xa_dynself` read of slot 1. A receiver the naming contract cannot spell (`xa-tr-ty-comp`
 * nil) is refused with `xa-tr-rw-bmethod`'s diagnostic instead of reaching the name encoder. `dth:<name>` records the
 * canonical key (`xa-tr-ty-key`) of the receiver the thunk was built for: two receivers whose components meet (a `_`
 * join, or a printed-form argument against a type name) would otherwise share one thunk, which calls the first
 * receiver's impl on the second one's value, so a different key fails closed as in `xa-tr-enqueue`. Returns
 * `(name . state)`.
 */
function xaTrdynThunk(ent, c, dt, nm, binds, ctx, st) {
  const comp = xaTrmpTupleComp([c], null);
  const _c = (
    (comp === null)
      ? (() => { throw new Error(("Type error: type " + (xaTrTyShow(xaTrdynUnmark(c)) + (" cannot instantiate trait " + xaTrTraitDisp(head(ent), ctx))))); })()
      : true
  );
  const name = xaTrdynThunkName(nm, head(ent), comp, nth(0n, tail(ent)));
  const key = ("dth:" + name);
  const okey = xaTrTyKey(c);
  const prev = xaAvlGet(key, nth(0n, st));
  if (((!(prev === null)) && al_equal(tail(prev), okey))) {
    return cons(name, st);
  } else if ((!(prev === null))) {
    throw new Error(("Impl error: pack-dyn receivers " + (tail(prev) + (" and " + (okey + (" both generate " + (name + "; rename one so the generated names stay distinct")))))));
  } else {
    const trec = xaTrmpTrec(head(ent), ctx);
    const sigma = xaTrefMkSigma(xaTrefTrecEps(trec), xaTrefInstEffs(head(ent), [c], ctx, 0n), null);
    const fty = xaTrdynMethodFty(ent, dt, binds, ctx, sigma);
    const ps = xaTrdynThunkPs(tail(nth(1n, fty)), 1n, null);
    const recv = [
      sym("__xa_uniq"),
      null,
      [sym("__xa_b_vec-ref"), sym("__xa_dyn_d"), 1n],
      null,
      [sym("quote"), [sym("__xa_dynself"), xaTrdynUnmark(c), dt, c]]
    ];
    const body = cons(stringToSymbol(nth(1n, tail(ent))), cons(recv, xaTrBinderSyms(ps, null)));
    const eff = nth(3n, fty);
    const tail_2 = (al_truthy(xaTrefPureSymP(eff)) ? [body] : [eff, body]);
    const f = cons(
      sym("defun-local"),
      cons(
        stringToSymbol(name),
        cons(cons([sym("__xa_dyn_d"), dt], ps), cons(sym("->"), cons(nth(2n, fty), tail_2)))
      )
    );
    const r = xaTrRwDef(f, xaParseFnHdr(stringToSymbol(name), "Function error"), ctx, st);
    const s0 = nth(0n, nth(1n, r));
    const old = xaAvlGet(" ?dynths", s0);
    return cons(
      name,
      [
        xaAvlPut(" ?dynths", cons(nth(0n, r), ((old === null) ? null : tail(old))), xaAvlPut(key, okey, s0)),
        nth(1n, nth(1n, r)),
        nth(2n, nth(1n, r))
      ]
    );
  }
}

/** Thunks of every slot-order method, returning `(names . state)`. */
function xaTrdynThunks(order, c, dt, nm, binds, ctx, st, acc) {
  if ((order === null)) {
    return cons(reverse(acc), st);
  } else {
    const r = xaTrdynThunk(head(order), c, dt, nm, binds, ctx, st);
    return xaTrdynThunks(tail(order), c, dt, nm, binds, ctx, tail(r), cons(stringToSymbol(head(r)), acc));
  }
}

/** Every thunk definition built during Pass B, in creation order. */
function xaTrdynThunkForms(seen) {
  const h = xaAvlGet(" ?dynths", seen);
  if ((h === null)) {
    return null;
  } else {
    return reverse(tail(h));
  }
}

/**
 * Rewrites `(pack-dyn <nominal> e)`: types the operand with Pass B's inferencer, checks the receiver's impl, its
 * effects by variance and its associated-type bindings, builds the slot thunks and lowers to
 * `(__xa_uniq nil (__xa_b_vec '|__struct_ dyn:t| e th ...) nil '(__xa_dynpack <nominal> C))`. Inside a
 * template's check copy the operand is only typed (`__xa_dynabs`); each specialization packs concretely.
 */
function xaTrdynRwPack(args, env, tps, ctx, st) {
  const nt = xaTrdynNominal(head(args), ctx);
  const nm = xaTrdynTyName(nt);
  const info = xaTrdynNomInfo(nm, ctx);
  const tlow = nth(0n, info);
  const tdisp = xaTrTraitDisp(tlow, ctx);
  const re = xaTrRwExpr(nth(1n, args), env, xaTrmpWantClear(tps), ctx, st);
  const c = nth(1n, re);
  if ((al_truthy(xaTrAbsP(tps)) && al_truthy(c) && al_truthy(xaTrTyOpenP(c, tps)))) {
    const _e = xaTrmpChkEntailed(tlow, tdisp, [c], tps, ctx);
    return [
      [sym("__xa_uniq"), null, nth(0n, re), null, [sym("quote"), [sym("__xa_dynabs"), nt]]],
      nt,
      nth(2n, re)
    ];
  } else if (al_truthy(xaTrdynErasableP(c, nth(1n, info), tlow, tps, ctx))) {
    return xaTrdynRwPackC(nt, nm, info, tlow, tdisp, nth(0n, re), xaTrdynMark(c), ctx, nth(2n, re));
  } else if (al_truthy(xaTrdynBadRecvP(c, tps))) {
    throw new Error(("Type error: pack-dyn needs a statically known receiver type for trait " + (tdisp + "; annotate the operand")));
  } else {
    return xaTrdynRwPackC(nt, nm, info, tlow, tdisp, nth(0n, re), c, ctx, nth(2n, re));
  }
}

/**
 * Tests whether a pack receiver that mentions type variables of an unconstrained generic may pack through the one
 * generic instance of a blanket impl (`xa-trdyn-mark`): outside a template's check copy, a structured receiver whose
 * trait and every supertrait resolve through a blanket impl of its constructor with no element constraint (so no
 * impl body or effect depends on its arguments), and no associated-type binding on the dyn spec (so no slot type
 * mentions them).
 */
function xaTrdynErasableP(c, binds, tlow, tps, ctx) {
  return (
    al_truthy(c)
      ? (
        (binds === null)
          ? (
            (xaTrAbsP(tps) === null)
              ? (
                pairp(c)
                  ? (
                    al_truthy(xaProperListP(c))
                      ? (
                        al_truthy(xaTrTyOpenP(c, tps))
                          ? (
                            (!(xaTrTyHead(c) === null))
                              ? xaTrdynFreeImplsP(cons(tlow, xaTrAllSupers(tlow, ctx)), xaTrTyHead(c), ctx)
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

/** True when each trait has a blanket impl for constructor `head` whose element constraints are all empty. */
function xaTrdynFreeImplsP(tls, head_2, ctx) {
  if ((tls === null)) {
    return true;
  } else {
    const pr = xaAvlGet(("p:" + xaTrK2(head(tls), head_2)), ctx);
    return (
      al_truthy(pr)
        ? (
          al_truthy(xaTrdynCpsFreeP(nth(0n, tail(pr))))
            ? xaTrdynFreeImplsP(tail(tls), head_2, ctx)
            : null
        )
        : null
    );
  }
}

/** True when no `(tvar trait ...)` element constraint of a blanket impl names a trait or effect. */
function xaTrdynCpsFreeP(cps) {
  if ((cps === null)) {
    return true;
  } else if ((pairp(head(cps)) && (tail(head(cps)) === null))) {
    return xaTrdynCpsFreeP(tail(cps));
  } else {
    return null;
  }
}

/**
 * The receiver of a free blanket impl's generic instance: every argument of the constructor application `c`
 * replaced by the marker `__xat_any`, so the instance (`xa-tr-make-spec`) keeps the impl's type variables as its
 * own header parameters instead of fixing them, and its name differs from every concrete instance.
 */
function xaTrdynMark(c) {
  return cons(head(c), xaTrdynMarks(tail(c), null));
}

/** One `__xat_any` marker per element of a list. */
function xaTrdynMarks(xs, acc) {
  if ((pairp(xs) === null)) {
    return acc;
  } else {
    return xaTrdynMarks(tail(xs), cons(sym("__xat_any"), acc));
  }
}

/** Tests whether a type is the `__xat_any` marker. */
function xaTrdynMarkP(x) {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), "__xat_any")));
}

/** The checker's view of a marked receiver: each `__xat_any` argument read as gradual `any` (identity otherwise). */
function xaTrdynUnmark(c) {
  if ((pairp(c) && al_truthy(xaProperListP(c)) && al_truthy(xaTrdynSomeMarkP(tail(c))))) {
    return cons(head(c), xaTrdynUnmarks(tail(c), null));
  } else {
    return c;
  }
}

/** Tests whether a list holds a `__xat_any` marker. */
function xaTrdynSomeMarkP(xs) {
  if ((pairp(xs) === null)) {
    return null;
  } else if (al_truthy(xaTrdynMarkP(head(xs)))) {
    return true;
  } else {
    return xaTrdynSomeMarkP(tail(xs));
  }
}

/** Each marker of a list replaced by `any`. */
function xaTrdynUnmarks(xs, acc) {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaTrdynUnmarks(tail(xs), cons((al_truthy(xaTrdynMarkP(head(xs))) ? sym("any") : head(xs)), acc));
  }
}

/**
 * The receiver a blanket-impl method call dispatches on: outside a check copy, a structured receiver open in
 * `tps` whose constructor's impl of `tlow` constrains no element goes to the impl's generic instance (marked);
 * any other receiver is returned unchanged.
 */
function xaTrdynDispTy(dty, tlow, tps, ctx) {
  const pr = (
    (pairp(dty) &&
      al_truthy(xaProperListP(dty)) &&
      (xaTrAbsP(tps) === null) &&
      al_truthy(xaTrTyOpenP(dty, tps)) &&
      (!(xaTrTyHead(dty) === null)))
      ? xaAvlGet(("p:" + xaTrK2(tlow, xaTrTyHead(dty))), ctx)
      : null
  );
  if ((al_truthy(pr) &&
    al_truthy(xaTrdynCpsFreeP(nth(0n, tail(pr)))) &&
    al_equal(xaListLen(nth(1n, tail(pr))), xaListLen(tail(dty))))) {
    return xaTrdynMark(dty);
  } else {
    return dty;
  }
}

/** Type variables of a blanket-impl template that an instance binds to the marker (its generic header parameters). */
function xaTrdynMarkedVars(tvs, benv, acc) {
  if ((tvs === null)) {
    return reverse(acc);
  } else if (al_truthy((() => {
    const h = xaAvlGet(head(tvs), benv);
    return (al_truthy(h) ? xaTrdynMarkP(tail(h)) : null);
  })())) {
    return xaTrdynMarkedVars(tail(tvs), benv, cons(head(tvs), acc));
  } else {
    return xaTrdynMarkedVars(tail(tvs), benv, acc);
  }
}

/** An instance substitution with each marker-bound type variable mapped to itself, so it stays generic. */
function xaTrdynUnmarkEnv(tvs, benv) {
  if ((tvs === null)) {
    return benv;
  } else if (al_truthy((() => {
    const h = xaAvlGet(head(tvs), benv);
    return (al_truthy(h) ? xaTrdynMarkP(tail(h)) : null);
  })())) {
    return xaTrdynUnmarkEnv(tail(tvs), xaAvlPut(head(tvs), stringToSymbol(head(tvs)), benv));
  } else {
    return xaTrdynUnmarkEnv(tail(tvs), benv);
  }
}

/** The concrete-receiver half of `xa-trdyn-rw-pack`. */
function xaTrdynRwPackC(nt, nm, info, tlow, tdisp, e, c, ctx, st) {
  const cshow = xaTrTyShow(xaTrdynUnmark(c));
  const spec = al_sub((xaTrdynShow(nt, ctx)), 1n, (al_len(xaTrdynShow(nt, ctx)) - 1n));
  const _im = (al_truthy(xaTrmpHasImplP(tlow, [c], ctx, 0n)) ? true : xaTrmpNoImpl(tdisp, [c], ctx));
  const trec = xaTrmpTrec(tlow, ctx);
  const eff = xaTrefInstEffs(tlow, [c], ctx, 0n);
  const _ef = xaTrdynChkPackEffs(xaTrefTrecEps(trec), xaTrefTrecVars(trec), eff, xaTrdynTySets(nt), tdisp, cshow, spec);
  const _bd = xaTrdynChkPackBinds(nth(1n, info), tlow, c, tdisp, cshow, spec, ctx);
  const dt = xaTrdynNomType(nm, xaTrdynRenderAll(eff, null));
  const tr = xaTrdynThunks(xaTrdynSlotOrder(tlow, ctx), c, dt, nm, nth(1n, info), ctx, st, null);
  const vecf = cons(sym("__xa_b_vec"), cons([sym("quote"), stringToSymbol(("__struct_" + nm))], cons(e, head(tr))));
  return [
    [
      sym("__xa_uniq"),
      null,
      vecf,
      null,
      [
        sym("quote"),
        [
          sym("__xa_dynpack"),
          nt,
          xaTrdynUnmark(c),
          (al_truthy(xaStrInListP("contra", xaTrefTrecVars(trec))) ? null : dt)
        ]
      ]
    ],
    nt,
    tail(tr)
  ];
}

/** Index of a method in a slot order, or -1. */
function xaTrdynSlotOf(m, order, i) {
  if ((order === null)) {
    return -1n;
  } else if (al_equal(nth(0n, tail(head(order))), m)) {
    return i;
  } else {
    return xaTrdynSlotOf(m, tail(order), (i + 1n));
  }
}

/** Tests whether a trait method call's receiver (its first argument type) is a dyn value. */
function xaTrdynRecvP(tys) {
  return (
    pairp(tys)
      ? ((!(xaTrdynTyName(head(tys)) === null)) ? true : xaTrdynHeadP(head(tys), "dyn"))
      : null
  );
}

/**
 * The nominal type of a dyn spec or type, accepting both Pass A's nominal and a raw `(dyn spec)` / bare spec a
 * sibling's transported template still spells in source form.
 */
function xaTrdynNominal(x, ctx) {
  if ((!(xaTrdynTyName(x) === null))) {
    return xaTrdynUnref(x);
  } else if ((al_truthy(xaTrdynHeadP(x, "dyn")) && pairp(tail(x)))) {
    return xaTrdynSpecType(nth(1n, x), ctx);
  } else {
    return xaTrdynSpecType(x, ctx);
  }
}

/**
 * Rewrites a trait method call on a dyn receiver (Section 4.5):
 *   (let ((__xa_dyn_r d)) (funcall (__xa_uniq nil (__xa_b_vec-ref __xa_dyn_r <2+i>) nil '(__xa_dynm <nominal> <fn-type>)) __xa_dyn_r x ...))
 * the `fn` type being the slot's method at the receiver's effect arguments. Returns `(form type state)`.
 */
function xaTrdynRwCall(hn, args, tys, ctx, st) {
  const nt = xaTrdynNominal(head(tys), ctx);
  const nm = xaTrdynTyName(nt);
  const info = xaTrdynNomInfo(nm, ctx);
  const tlow = nth(0n, info);
  const order = xaTrdynSlotOrder(tlow, ctx);
  const i = xaTrdynSlotOf(hn, order, 0n);
  const _i = (
    (i < 0n)
      ? (() => { throw new Error(("Type error: trait method " + (hn + (" is not a method of (dyn " + (xaTrTraitDisp(tlow, ctx) + ")"))))); })()
      : true
  );
  const ent = nth(i, order);
  const _ar = (
    al_equal(xaListLen(args), xaListLen(nth(2n, tail(ent))))
      ? true
      : (() => { throw new Error(("Type error: trait method " + (hn + (" expects " + (al_str(xaListLen(nth(2n, tail(ent)))) + " arguments"))))); })()
  );
  const sigma = (
    al_equal(head(ent), tlow)
      ? xaTrefMkSigma(xaTrefTrecEps(xaTrmpTrec(tlow, ctx)), xaTrdynTySets(nt), null)
      : null
  );
  const fty = xaTrdynMethodFty(ent, nt, nth(1n, info), ctx, sigma);
  const callee = [
    sym("__xa_uniq"),
    null,
    [sym("__xa_b_vec-ref"), sym("__xa_dyn_r"), (i + 2n)],
    null,
    [sym("quote"), [sym("__xa_dynm"), nt, fty]]
  ];
  return [
    [
      sym("let"),
      [[sym("__xa_dyn_r"), head(args)]],
      cons(sym("funcall"), cons(callee, cons(sym("__xa_dyn_r"), tail(args))))
    ],
    nth(2n, fty),
    st
  ];
}

/**
 * Types a nullary variant of a generic ADT at its expected type (Wave-T20): the checker gives `(LNil)` the type
 * `(LSeq any)`, which no dyn element or claiming type parameter accepts, so a call `(C)` whose expected type is
 * `(Owner T ...)` mentioning a dyn nominal or an open type variable is wrapped in
 * `(__xa_uniq nil (C) nil '(__xa_dynnull (Owner T ...)))`. Sound because a nullary variant holds no value, so it
 * inhabits every instance. Otherwise returns the plain call's `(form type state)` built from the rewritten
 * arguments `r0`.
 */
function xaTrdynNullWrap(hn, r0, e, env, tps, ctx) {
  const r = [cons(head(e), nth(0n, r0)), xaTrCallTy(hn, nth(1n, r0), nth(0n, r0), tps, ctx), nth(2n, r0)];
  const vf = ((pairp(tail(e)) || al_truthy(xaTrEnvHasP(hn, env))) ? null : xaAvlGet(("vf:" + hn), ctx));
  const w = ((vf === null) ? null : xaTrmpUnopt(xaTrmpWantGet(tps)));
  if ((al_truthy(vf) &&
    (tail(tail(tail(vf))) === null) &&
    pairp(head(tail(tail(vf)))) &&
    pairp(w) &&
    symbolp(head(w)) &&
    al_equal(stringDowncase(al_str(head(w))), head(tail(vf))) &&
    al_equal(xaListLen(tail(w)), xaListLen(head(tail(tail(vf))))) &&
    (xaTrdynMentionsP([w], "__xat_w") === null) &&
    (xaTratHasProjP(w, ctx) === null) &&
    (al_truthy(xaTrTyOpenP(w, tps)) || al_truthy(xaTrdynHasNomP([w]))))) {
    return [
      [sym("__xa_uniq"), null, nth(0n, r), null, [sym("quote"), [sym("__xa_dynnull"), w]]],
      w,
      nth(2n, r)
    ];
  } else {
    return r;
  }
}

/**
 * The dyn marker spec `(__xa_dynpack ...)` / `(__xa_dynm ...)` / `(__xa_dynself ...)` / `(__xa_dynabs ...)` /
 * `(__xa_dynnull ...)` of a 4-slot `__xa_uniq` argument list `(nil X nil 'spec)`, or nil.
 */
function xaTrdynMspec(args) {
  if ((pairp(args) &&
    (head(args) === null) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    (nth(2n, args) === null) &&
    pairp(tail(tail(tail(args)))) &&
    (tail(tail(tail(tail(args)))) === null))) {
    const q = nth(3n, args);
    if ((al_truthy(xaTrdynHeadP(q, "quote")) &&
      pairp(tail(q)) &&
      pairp(nth(1n, q)) &&
      symbolp(head(nth(1n, q))) &&
      (!(head(nth(1n, q)) === null)) &&
      al_truthy(xaStrIn(
        stringDowncase(al_str(head(nth(1n, q)))),
        "__xa_dynpack",
        "__xa_dynm",
        "__xa_dynself",
        "__xa_dynabs",
        "__xa_dynnull"
      )))) {
      return nth(1n, q);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Lowercase kind of a marker spec (`"__xa_dynm"`, ...). */
function xaTrdynMkind(spec) {
  return stringDowncase(al_str(head(spec)));
}

/**
 * Pass B's local type of a dyn marker form (the form itself is already lowered): the packed nominal, the slot's
 * `fn` type, the receiver type of a `__xa_dynself` read (its marked dispatch type when it records one), the abstract
 * nominal, or a nullary variant's expected type.
 */
function xaTrdynRwMarker(hd, args, st) {
  const spec = xaTrdynMspec(args);
  const k = xaTrdynMkind(spec);
  return [
    cons(hd, args),
    (al_equal(k, "__xa_dynabs") ? nth(1n, spec) : (al_equal(k, "__xa_dynm") ? nth(2n, spec) : ((al_equal(k, "__xa_dynself") && pairp(tail(tail(tail(spec))))) ? nth(3n, spec) : nth(1n, spec)))),
    st
  ];
}

/** Checker raw-type evaluation of a quoted type. */
function xaTrdynRaw(rawt, state) {
  return xaGtypRawEval(rawt, al_vec_ref(state, 7n), al_vec_ref(state, 3n), null);
}

/**
 * Types a dyn marker in the generic checker (Section 4.5): the receiver of a pack is checked against `C` like
 * an argument (Pass B's inference is re-checked, never trusted) and the pack has its nominal type; a slot read
 * checks the dyn value against the marker's nominal and has the slot's `fn` type; a `__xa_dynself` read checks
 * the thunk's dyn parameter and has the receiver type; the wrapped vector operation itself is never evaluated.
 */
function xaTrdynEvalMarker(args, env, kstk, state, dyn) {
  const spec = xaTrdynMspec(args);
  const k = xaTrdynMkind(spec);
  const rhs = nth(1n, args);
  if (al_equal(k, "__xa_dynpack")) {
    return xaTrdynEvalPack(spec, rhs, env, kstk, state, dyn);
  } else if (al_equal(k, "__xa_dynnull")) {
    return xaTrdynEvalNull(spec, rhs, env, kstk, state, dyn);
  } else if (al_equal(k, "__xa_dynm")) {
    return xaGtypCont(
      xaTrdynRaw(nth(2n, spec), state),
      env,
      kstk,
      state,
      xaTrdynChkRecv(nth(1n, rhs), xaTrdynRaw(nth(1n, spec), state), env, state, dyn)
    );
  } else if (al_equal(k, "__xa_dynself")) {
    return xaGtypCont(
      xaTrdynRaw(nth(1n, spec), state),
      env,
      kstk,
      state,
      xaTrdynChkRecv(nth(1n, rhs), xaTrdynRaw(nth(2n, spec), state), env, state, dyn)
    );
  } else {
    return xaGtypCont(
      xaTrdynRaw(nth(1n, spec), state),
      env,
      kstk,
      state,
      tail(xaGtypEval(rhs, env, null, state, dyn))
    );
  }
}

/**
 * A pack in the checker: the receiver is checked against `C` in check mode (a possibly-`nil` or `any` operand is
 * refused exactly as at a typed return), and the impl's own dyn type (its instance effects) must flow into the
 * packed nominal through the metadata struct's effect variance (re-checking Pass B's variance check whenever the
 * checker can express it: it has no contravariance, so a trait with a contravariant parameter records no impl
 * type); the result is the packed nominal.
 */
function xaTrdynEvalPack(spec, rhs, env, kstk, state, dyn) {
  const nt = xaTrdynRaw(nth(1n, spec), state);
  const d1 = xaGtypChkLoop([[nth(2n, rhs), env, xaTrdynRaw(nth(2n, spec), state)]], state, dyn);
  const dt = ((xaNthSafe(3n, spec) === null) ? nt : xaTrdynRaw(nth(3n, spec), state));
  const ur = xaGtypUnifyOne(dt, nt, d1);
  if (al_truthy(head(ur))) {
    return xaGtypCont(nt, env, kstk, state, tail(ur));
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": pack-dyn: the receiver's dyn type " + (xaGtypFmtEval(dt, head(d1), null) + (" does not flow into " + xaGtypFmtEval(nt, head(d1), null)))))));
  }
}

/**
 * A `__xa_dynnull` marker in the checker: the call is typed as usual, then re-checked to be an unshadowed nullary
 * variant of the ADT the recorded type applies (`xa-trdyn-null-ok-p`); only then does it take the recorded type,
 * so a marker on anything else keeps the call's own type and the ordinary checks apply.
 */
function xaTrdynEvalNull(spec, rhs, env, kstk, state, dyn) {
  const r = xaGtypEval(rhs, env, null, state, dyn);
  const dt = xaTrdynRaw(nth(1n, spec), state);
  const ct = xaGtypDeref(head(r), head(tail(r)));
  return xaGtypCont(
    (al_truthy(xaTrdynNullOkP(rhs, ct, dt, env, state)) ? dt : head(r)),
    env,
    kstk,
    state,
    tail(r)
  );
}

/**
 * Tests whether `rhs` is a call `(C)`, `C` not lexically bound, whose checker type `ct` and the recorded type `dt`
 * are instances of one ADT and whose callee is that ADT's generated nullary constructor: no parameters and the
 * single body form `(__xa_vec_lit k)` (a tag-only vector no source can spell), `k` a tag of the same ADT. A user
 * definition replacing the constructor's name never matches. With no local body for `C` (none, or the body-less record
 * of an extern), a sibling unit's constructor qualifies when its interface stub carried that generated body
 * (`" ?xnull:<C>"`, `xa-xif-record-xnull`).
 */
function xaTrdynNullOkP(rhs, ct, dt, env, state) {
  const tname = (
    (pairp(dt) && al_equal(head(dt), "g") && pairp(tail(dt)) && stringp(nth(1n, dt)))
      ? nth(1n, dt)
      : null
  );
  return (
    al_truthy(tname)
      ? (
        pairp(rhs)
          ? (
            symbolp(head(rhs))
              ? (
                (!(head(rhs) === null))
                  ? (
                    (tail(rhs) === null)
                      ? (
                        (xaAvlGet(al_str(head(rhs)), head(env)) === null)
                          ? (
                            (al_equal(ct, ("struct:" + tname)) ||
                              (pairp(ct) && al_equal(head(ct), "g") && al_equal(nth(1n, ct), tname)))
                              ? (() => {
                                const frec = (
                                  (al_vec_ref(state, 1n) === null)
                                    ? null
                                    : ((al_vec_ref(state, 1n)).get(al_str(head(rhs))) ?? null)
                                );
                                if (((frec === null) || (pairp(frec) && al_equal(xaListLen(frec), 4n) && (nth(3n, frec) === null)))) {
                                  return xaTrdynNullXctorP(al_str(head(rhs)), tname, al_vec_ref(state, 3n));
                                } else {
                                  return xaTrdynNullCtorP(frec, tname, al_vec_ref(state, 3n));
                                }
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
      )
      : null
  );
}

/** Tests whether a sibling interface proved `nm` a generated nullary constructor whose tag belongs to ADT `tname`. */
function xaTrdynNullXctorP(nm, tname, st0) {
  const k = xaSbGetVal((" ?xnull:" + stringDowncase(nm)), st0);
  return (numberp(k) && al_equal(xaSbGetVal(("datatag:" + al_str(k)), st0), ("struct:" + tname)));
}

/** Tests whether a function record `(idx n params body)` is a generated nullary constructor of ADT `tname`. */
function xaTrdynNullCtorP(frec, tname, st0) {
  const b = (
    (pairp(frec) &&
      al_equal(xaListLen(frec), 4n) &&
      (nth(2n, frec) === null) &&
      pairp(nth(3n, frec)) &&
      (tail(nth(3n, frec)) === null))
      ? head(nth(3n, frec))
      : null
  );
  return (
    pairp(b) &&
    (
      symbolp(head(b)) &&
      (
        al_equal(al_str(head(b)), "__xa_vec_lit") &&
        (
          pairp(tail(b)) &&
          (
            al_bool((tail(tail(b)) === null)) &&
            (
              numberp(nth(1n, b)) &&
              (
                al_bool((!(f64p(nth(1n, b))))) &&
                al_equal(xaSbGetVal(("datatag:" + al_str(nth(1n, b))), st0), ("struct:" + tname))
              )
            )
          )
        )
      )
    )
  );
}

/**
 * Checks a marker's receiver expression against the type the marker records, like an argument against a
 * parameter: its static type must unify with the expected one (an unknown type is absorbed). Returns the state.
 */
function xaTrdynChkRecv(e, exp, env, state, dyn) {
  const r = xaGtypEval(e, env, null, state, dyn);
  const ur = xaGtypUnifyOne(head(r), exp, tail(r));
  if (al_truthy(head(ur))) {
    return tail(ur);
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": expected " + (xaGtypFmtEval(exp, head(tail(r)), null) + (", got " + xaGtypFmtEval(head(r), head(tail(r)), null)))))));
  }
}

/** Dyn nominal name of a checker type (`"struct: dyn:t"` or `("g" " dyn:t" ...)`), or nil. */
function xaTrdynCtyName(t0) {
  if ((stringp(t0) &&
    (al_len(t0) > 12n) &&
    al_equal(al_sub(t0, 0n, 7n), "struct:") &&
    al_truthy(xaTrdynNameP(al_sub(t0, 7n, al_len(t0)))))) {
    return al_sub(t0, 7n, al_len(t0));
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    pairp(tail(t0)) &&
    al_truthy(xaTrdynNameP(nth(1n, t0))))) {
    return nth(1n, t0);
  } else {
    return null;
  }
}

/**
 * Dyn nominal name inside a checker type, looking through closed unions `("or" (m ...))`, join unions
 * `("ja" (m ...))`, two-sided joins `("u" a b)` and optionals `("?" t)` (bounded walk), or nil.
 */
function xaTrdynCtyFind(stk, n) {
  if (((stk === null) || (n > 256n))) {
    return null;
  } else if ((!(xaTrdynCtyName(head(stk)) === null))) {
    return xaTrdynCtyName(head(stk));
  } else if ((pairp(head(stk)) &&
    al_truthy(xaStrIn(head(head(stk)), "or", "ja")) &&
    pairp(tail(head(stk))) &&
    pairp(nth(1n, head(stk))))) {
    return xaTrdynCtyFind(xaAppendFast(nth(1n, head(stk)), tail(stk)), (n + 1n));
  } else if ((pairp(head(stk)) && al_truthy(xaStrIn(head(head(stk)), "u", "?")))) {
    return xaTrdynCtyFind(xaAppendFast(tail(head(stk)), tail(stk)), (n + 1n));
  } else {
    return xaTrdynCtyFind(tail(stk), (n + 1n));
  }
}

/** Opacity (Section 4.4): fails when a vector read, write or comparison receives a dyn value. */
function xaTrdynOpaqueChk(hn, t0, state) {
  const nm = xaTrdynCtyFind([t0], 0n);
  if ((nm === null)) {
    return true;
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": dyn values are opaque; call a trait method of " + xaTrdynNameTrait(nm)))));
  }
}

/**
 * Opacity over a builtin call (Section 4.4, Decision B11): structural readers, comparisons and hashing reject a
 * dyn value in any argument, keyed collection operations in their target or key position, and a `map` literal
 * in a key position; storing a dyn value (a list or vector element, a map value) and passing it stay legal.
 */
function xaTrdynBiOpaque(hn, argVals, state, dyn) {
  if (al_truthy(xaStrIn(
    hn,
    "at",
    "vec-ref",
    "elt",
    "nth",
    "len",
    "vec-len",
    "length",
    "equal",
    "eq",
    "=",
    "hash",
    "vec->list",
    "vec-slice",
    "vec-sub",
    "vec-append",
    "vec-take",
    "vec-drop",
    "vec-tail",
    "vec-copy",
    "vec-concat",
    "pvec-ref",
    "pvec-get",
    "pvec-get-or",
    "pvec-len",
    "slice",
    "sub",
    "car",
    "cdr",
    "first",
    "rest",
    "reverse",
    "string-length",
    "aref"
  ))) {
    return xaTrdynOpaqueArgs(hn, argVals, state, dyn, 0n, 1000n);
  } else if (al_truthy(xaStrIn(
    hn,
    "put",
    "get",
    "get-or",
    "map-get",
    "map-get-or",
    "map-put",
    "has",
    "map-has",
    "del",
    "map-del",
    "vec-set",
    "vec-get-or"
  ))) {
    return xaTrdynOpaqueArgs(hn, argVals, state, dyn, 0n, 2n);
  } else if (al_truthy(xaStrIn(hn, "vec-push", "pvec-push", "pvec-set"))) {
    return xaTrdynOpaqueArgs(hn, argVals, state, dyn, 0n, 1n);
  } else if (al_equal(hn, "pmap-vec")) {
    if ((pairp(argVals) && pairp(tail(argVals)))) {
      return xaTrdynOpaqueChk(hn, xaGtypDerefRaw(nth(1n, argVals), head(dyn)), state);
    } else {
      return true;
    }
  } else if (al_equal(hn, "pfold")) {
    if ((pairp(argVals) &&
      pairp(tail(argVals)) &&
      pairp(tail(tail(argVals))) &&
      pairp(tail(tail(tail(argVals)))))) {
      return xaTrdynOpaqueChk(hn, xaGtypDerefRaw(nth(3n, argVals), head(dyn)), state);
    } else {
      return true;
    }
  } else if (al_equal(hn, "map")) {
    return xaTrdynOpaqueKeys(hn, argVals, state, dyn);
  } else {
    return true;
  }
}

/** Opacity check of argument positions `i` up to (not including) `lim`. */
function xaTrdynOpaqueArgs(hn, vals, state, dyn, i, lim) {
  if (((pairp(vals) === null) || (i >= lim))) {
    return true;
  } else {
    const _c = xaTrdynOpaqueChk(hn, xaGtypDerefRaw(head(vals), head(dyn)), state);
    return xaTrdynOpaqueArgs(hn, tail(vals), state, dyn, (i + 1n), lim);
  }
}

/** Opacity check of the key positions (even indices) of a `map` literal. */
function xaTrdynOpaqueKeys(hn, vals, state, dyn) {
  if ((pairp(vals) === null)) {
    return true;
  } else {
    const _c = xaTrdynOpaqueChk(hn, xaGtypDerefRaw(head(vals), head(dyn)), state);
    return xaTrdynOpaqueKeys(hn, (pairp(tail(vals)) ? tail(tail(vals)) : null), state, dyn);
  }
}

/** `equal` / `eq` over two argument types: fails on a dyn operand, else answers the builtin's `bool`. */
function xaTrdynEqChk(argVals, state, res) {
  const _a = xaTrdynOpaqueChk("equal", head(argVals), state);
  const _b = xaTrdynOpaqueChk("equal", nth(1n, argVals), state);
  return res;
}

/**
 * Tests whether an escaping function is a dyn thunk (Section 4.5): taken only by a pack, effect-tracked through
 * the dyn type, so it needs no `!dyn`; an effectful one still sets the module's escape flag.
 */
function xaTrdynThunkFnP(nm) {
  return (stringp(nm) && (al_bool((al_len(nm) > 10n)) && al_equal(al_sub(nm, 0n, 10n), "__xat_dyn_")));
}

/**
 * Escaping functions minus the dyn thunks: a pack does not inherit its thunks' effects (each dyn call is
 * charged them through the dyn type instead).
 */
function xaTrdynDropThunks(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrdynThunkFnP(head(xs)))) {
    return xaTrdynDropThunks(tail(xs), acc);
  } else {
    return xaTrdynDropThunks(tail(xs), cons(head(xs), acc));
  }
}

/** The dyn thunks among escaping function names. */
function xaTrdynKeepThunks(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrdynThunkFnP(head(xs)))) {
    return xaTrdynKeepThunks(tail(xs), cons(head(xs), acc));
  } else {
    return xaTrdynKeepThunks(tail(xs), acc);
  }
}

/**
 * Tests whether a dynamic call target is a `__xa_dynm` slot read (an effect-tracked call charged the method's
 * effects by the checker, never a pure indirect call).
 */
function xaTrdynDynmCalleeP(e) {
  return (
    pairp(e) &&
    (
      symbolp(head(e)) &&
      (
        al_equal(al_str(head(e)), "__xa_uniq") &&
        (
          al_bool((!(xaTrdynMspec(tail(e)) === null))) &&
          al_equal(xaTrdynMkind(xaTrdynMspec(tail(e))), "__xa_dynm")
        )
      )
    )
  );
}

/**
 * A sibling's signature stub with every dyn type rewritten to this unit's nominal, as `(stub . mod)`: the trait
 * comes from the sibling's seeded metadata, and a nominal this unit has not declared itself gets its
 * metadata-only struct registered here (the struct is never published, so each importer synthesizes its own;
 * layout and slot order depend only on the trait, so values cross units unchanged).
 */
function xaTrdynStubFix(stub, ifm, mod) {
  if ((xaTrdynCollect([stub], null, sym("all")) === null)) {
    return cons(stub, mod);
  } else {
    const ctx = xaTrSeedCtx(ifm, null);
    const specs = xaTrdynCollect([stub], null, ctx);
    return cons(xaTrdynRw(stub, ctx), xaTrdynRegStructs(specs, ctx, mod));
  }
}

/** Registers the metadata-only struct of each spec's nominal unless the module's type table already has it. */
function xaTrdynRegStructs(specs, ctx, mod) {
  if ((specs === null)) {
    return mod;
  } else {
    const p = xaTrdynSpecParseX(head(specs), ctx);
    const nm = xaTrdynNomName(nth(0n, p), nth(2n, p));
    const tt = xaCmodTyptbl(mod);
    const st = ((tt === null) ? null : head(tail(tt)));
    const have = xaSbGetVal(("struct:" + nm), st);
    return xaTrdynRegStructs(tail(specs), ctx, (
      al_truthy(have)
        ? mod
        : xaScanPreStructMeta(xaTrdynStructMeta(nth(0n, p), nth(2n, p), nm, ctx), mod)
    ));
  }
}

/**
 * Rewrites the dyn types that expanding a sibling's type aliases exposed (Pass A ran before the seeded aliases
 * were expanded), prepending the metadata struct of every nominal the unit did not already declare.
 */
function xaTrdynPostAlias(forms, ctx) {
  const specs = ((ctx === null) ? null : xaTrdynCollect([forms], null, ctx));
  if ((specs === null)) {
    return forms;
  } else {
    const mr = xaTrdynMetas(reverse(specs), ctx, xaTrdynDeclared(forms, null), null);
    return xaAppendFast(tail(mr), xaTrdynRw(forms, ctx));
  }
}

/** Names of the dyn metadata structs a form list already declares, as an AVL set. */
function xaTrdynDeclared(forms, acc) {
  if ((pairp(forms) === null)) {
    return acc;
  } else if ((al_truthy(xaTrdynHeadP(head(forms), "__xa_struct_meta")) &&
    al_truthy(xaTrdynNameP(xaNthSafe(1n, head(forms)))))) {
    return xaTrdynDeclared(tail(forms), xaAvlPut(nth(1n, head(forms)), true, acc));
  } else {
    return xaTrdynDeclared(tail(forms), acc);
  }
}

/**
 * A published signature with every dyn type's effect arguments in normal form (sorted, de-duplicated capability
 * lists, `!pure` written explicitly), so equal dyn types print identically in XIF1 (Section 9.1).
 */
function xaTrdynCanon(x) {
  if ((pairp(x) === null)) {
    return x;
  } else if (al_truthy(xaTrdynHeadP(x, "quote"))) {
    return x;
  } else if ((al_truthy(xaTrdynHeadP(x, "dyn")) &&
    pairp(tail(x)) &&
    (tail(tail(x)) === null) &&
    pairp(nth(1n, x)) &&
    symbolp(head(nth(1n, x))))) {
    return [head(x), cons(head(nth(1n, x)), xaTrdynCanonArgs(tail(nth(1n, x)), null))];
  } else {
    return xaTrdynCanonElems(x, null);
  }
}

/** `xa-trdyn-canon` over each element of a list. */
function xaTrdynCanonElems(xs, acc) {
  if (pairp(xs)) {
    return xaTrdynCanonElems(tail(xs), cons(xaTrdynCanon1(head(xs)), acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/** Indirection keeping `xa-trdyn-canon` free of non-tail direct self-recursion. */
function xaTrdynCanon1(x) {
  return xaTrdynCanon(x);
}

/** Normal-form effect arguments of a dyn spec (bindings kept as written). */
function xaTrdynCanonArgs(xs, acc) {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrefEffargP(head(xs)))) {
    return xaTrdynCanonArgs(tail(xs), cons(
      (() => {
        const n = xaTrefNorm(head(xs), null);
        if ((n === null)) {
          return sym("!pure");
        } else {
          return xaTrefRender(n);
        }
      })(),
      acc
    ));
  } else {
    return xaTrdynCanonArgs(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Fails on a `(: x (dyn T))` type pattern: a dyn value's effect arguments are erased at run time, so no runtime
 * test can tell `(dyn (T !io))` from `(dyn (T !pure))`; dispatch through a trait method instead.
 */
function xaTrdynPatUntestable(nm) {
  throw new Error(("Match error: type pattern cannot test (dyn " + (xaTrdynNameTrait(nm) + "); call a trait method instead")));
}

/**
 * Tests whether a typed-match pattern member would take a dyn scrutinee member apart as a vector (Section 4.4
 * opacity): a `vec` / `tuple` pattern against a dyn member.
 */
function xaTrdynMtyOpaqueP(tm, m) {
  return (
    (!(xaTrdynCtyFind([m], 0n) === null))
      ? al_or(
        (stringp(tm) ? xaStrIn(tm, "vec", "tuple", "vector") : null),
        () => (
          pairp(tm)
            ? (al_equal(head(tm), "g") ? xaStrIn(nth(1n, tm), "vec", "tuple", "vector") : null)
            : null
        )
      )
      : null
  );
}

/** Trait of the dyn nominal inside a checker member, for diagnostics. */
function xaTrdynMtyTrait(m) {
  const nm = xaTrdynCtyFind([m], 0n);
  if ((nm === null)) {
    return "?";
  } else {
    return xaTrdynNameTrait(nm);
  }
}

