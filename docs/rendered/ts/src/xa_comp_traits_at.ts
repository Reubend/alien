// [Alien pure view (ts) | 115 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}

/** Prefix of every synthetic rigid parameter a projection over template variables becomes in a check copy. */
export function xaTratSkolemPfx(): unknown {
  return "__xat_at_";
}

/** Tests whether a type expression is a projection: a list headed by a declared associated type name. */
export function xaTratProjP(x: unknown, ctx: unknown): unknown {
  return (
    pairp(x)
      ? (
        symbolp(head(x))
          ? ((!(head(x) === null)) ? xaSbHasP(("at:" + stringDowncase(al_str(head(x)))), ctx) : null)
          : null
      )
      : null
  );
}

/** Owning trait of an associated type name, or nil. */
export function xaTratOwner(alow: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("at:" + alow), ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** Registers each associated type of a trait in the program-wide member namespace. */
export function xaTratAddNames(assocs: unknown, tlow: unknown, ctx: unknown): unknown {
  if ((pairp(assocs) === null)) {
    return ctx;
  } else {
    return xaTratAddNames(tail(assocs), tlow, xaAvlPut(" ?hasat", true, xaAvlPut(("at:" + head(head(assocs))), tlow, ctx)));
  }
}

/** Validates the bounds of an associated type declaration: single-parameter traits already declared. */
export function xaTratBounds(xs: unknown, adisp: unknown, disp: unknown, ctx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (((
    pairp(xs) &&
    (
      symbolp(head(xs)) &&
      (al_bool((!(head(xs) === null))) && al_bool((xaTrmpKwP(head(xs)) === null)))
    )
  ) === null)) {
    throw new Error(("Trait error: malformed bound of associated type " + (adisp + (" in trait " + disp))));
  } else {
    const blow = stringDowncase(al_str(head(xs)));
    const br = xaTrmpTrec(blow, ctx);
    if (((br === null) && al_truthy(xaSbHasP(" ?iface", ctx)))) {
      return xaTratBounds(tail(xs), adisp, disp, ctx, cons(blow, acc));
    } else if ((br === null)) {
      throw new Error(("Trait error: unknown trait " + (al_str(head(xs)) + (" bounding associated type " + adisp))));
    } else {
      const _a = xaTrmpChkArity(al_str(head(xs)), xaTrmpTrecN(br), 1n);
      return xaTratBounds(tail(xs), adisp, disp, ctx, cons(blow, acc));
    }
  }
}

/** Diagnostic for an associated type name that collides with another declaration. */
export function xaTratCollide(adisp: unknown, disp: unknown, what: unknown): unknown {
  throw new Error(("Trait error: associated type " + (adisp + (" of trait " + (disp + (" collides with " + what))))));
}

/** Validates the name of one associated type against the Section 3.2 namespace rule. */
export function xaTratChkName(nm: unknown, adisp: unknown, disp: unknown, tps: unknown, ctx: unknown, seen: unknown): unknown {
  const base = xaTrBaseName(nm);
  const mh = xaAvlGet(("m:" + nm), ctx);
  const ah = xaAvlGet(("at:" + nm), ctx);
  if (((xaTrQualNameOkP(nm) === null) ||
    al_truthy(xaTrReservedNameP(nm)) ||
    al_equal(al_at(adisp, 0n), 33n))) {
    throw new Error(("Trait error: invalid associated type name " + (adisp + (" in trait " + disp))));
  } else if ((al_truthy(xaPrimTypeNameP(base)) || al_equal(base, "record"))) {
    return xaTratCollide(adisp, disp, ("builtin type " + base));
  } else if (al_truthy(xaStrInListP(nm, tps))) {
    return xaTratCollide(adisp, disp, ("type parameter " + nm));
  } else if ((al_truthy(xaSbHasP(("ty:" + nm), ctx)) || al_truthy(xaSbHasP(("tya:" + nm), ctx)))) {
    return xaTratCollide(adisp, disp, ("type " + nm));
  } else if ((!(mh === null))) {
    return xaTratCollide(adisp, disp, ("trait " + tail(mh)));
  } else if ((!(ah === null))) {
    return xaTratCollide(adisp, disp, ("trait " + tail(ah)));
  } else if (al_truthy(xaSbHasP(nm, seen))) {
    throw new Error(("Trait error: duplicate associated type " + (adisp + (" in trait " + disp))));
  } else {
    return true;
  }
}

/** Validates every `(:type Name Bound ...)` entry of a trait into `((name-low disp (bound-low ...)) ...)`. */
export function xaTratParseDecls(es: unknown, disp: unknown, tlow: unknown, tps: unknown, ctx: unknown, seen: unknown, acc: unknown): unknown {
  if ((pairp(es) === null)) {
    return reverse(acc);
  } else {
    const e = head(es);
    const _sh = (
      (al_truthy(xaProperListP(e)) &&
        pairp(tail(e)) &&
        symbolp(nth(1n, e)) &&
        (!(nth(1n, e) === null)) &&
        (xaTrmpKwP(nth(1n, e)) === null) &&
        (xaDeclNameBadP(nth(1n, e)) === null))
        ? true
        : (() => { throw new Error(("Trait error: malformed associated type declaration " + (formatSexp(e) + (" in trait " + disp)))); })()
    );
    const adisp = al_str(nth(1n, e));
    const nm = stringDowncase(adisp);
    const _n = xaTratChkName(nm, adisp, disp, tps, ctx, seen);
    const bs = xaTratBounds(tail(tail(e)), adisp, disp, ctx, null);
    return xaTratParseDecls(tail(es), disp, tlow, tps, ctx, xaAvlPut(nm, true, seen), cons([nm, adisp, bs], acc));
  }
}

/**
 * Replacement map of the bare associated type names of a trait (`elem` -> `(Elem a b)`) when `binds` is nil, or
 * of an impl's bindings (`elem` -> its bound type) otherwise.
 */
export function xaTratBareEnv(assocs: unknown, tps: unknown, binds: unknown, acc: unknown): unknown {
  if ((pairp(assocs) === null)) {
    return acc;
  } else {
    const a = head(assocs);
    const rep = (
      (binds === null)
        ? cons(stringToSymbol(nth(1n, a)), xaTrSyms(tps, null))
        : xaTratBindOf(head(a), binds)
    );
    return xaTratBareEnv(tail(assocs), tps, binds, ((rep === null) ? acc : xaAvlPut(head(a), rep, acc)));
  }
}

/** Bound type of one associated type in an impl's `((name . type) ...)` bindings, or nil. */
export function xaTratBindOf(nm: unknown, binds: unknown): unknown {
  if ((pairp(binds) === null)) {
    return null;
  } else if (al_equal(nm, head(head(binds)))) {
    return tail(head(binds));
  } else {
    return xaTratBindOf(nm, tail(binds));
  }
}

/**
 * Rewrites the bare associated type names of a type expression through `env`, leaving the head of an explicit
 * projection in place so `(Elem c)` stays a projection.
 */
export function xaTratBareTy(ty: unknown, env: unknown): unknown {
  if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    const h = xaAvlGet(stringDowncase(al_str(ty)), env);
    if ((h === null)) {
      return ty;
    } else {
      return tail(h);
    }
  } else if ((pairp(ty) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    al_truthy(xaSbHasP(stringDowncase(al_str(head(ty))), env)))) {
    return cons(head(ty), xaTratBareList(tail(ty), env, null));
  } else if (pairp(ty)) {
    return xaTratBareList(ty, env, null);
  } else {
    return ty;
  }
}

/** Spine walk of `xa-trat-bare-ty`, preserving a dotted tail. */
export function xaTratBareList(xs: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaTrRevOnto(acc, xaTratBareTy1(xs, env));
  } else {
    return xaTratBareList(tail(xs), env, cons(xaTratBareTy1(head(xs), env), acc));
  }
}

/** Indirection keeping `xa-trat-bare-ty` free of non-tail direct self-recursion. */
export function xaTratBareTy1(ty: unknown, env: unknown): unknown {
  return xaTratBareTy(ty, env);
}

/**
 * Rewrites bare associated type names inside the method entries of a trait (`binds` nil) or the method
 * definitions of an impl: signature types directly, and the type annotations of a default body through the
 * `xa-tr-dm-subst` walker in its environment mode.
 */
export function xaTratExpandBareMs(ms: unknown, assocs: unknown, tps: unknown, binds: unknown): unknown {
  const env = xaTratBareEnv(assocs, tps, binds, null);
  if ((env === null)) {
    return ms;
  } else {
    return xaTratBareMsLoop(ms, env, null);
  }
}

/** Rewrites each method entry of `xa-trat-expand-bare-ms`. */
export function xaTratBareMsLoop(ms: unknown, env: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else {
    return xaTratBareMsLoop(tail(ms), env, cons(xaTratBareEntry(head(ms), env), acc));
  }
}

/** Rewrites one method entry: `(def m params -> R body ...)` (default or impl method) or `(m params -> R ...)`. */
export function xaTratBareEntry(m: unknown, env: unknown): unknown {
  if (((pairp(m) ? (al_truthy(xaProperListP(m)) ? (symbolp(head(m)) && pairp(tail(m))) : null) : null) === null)) {
    return m;
  } else if ((al_truthy(xaStrIn(xaTrBaseName(stringDowncase(al_str(head(m)))), "def", "defun")) &&
    pairp(tail(tail(m))))) {
    return cons(head(m), cons(nth(1n, m), xaTratBareSig(tail(tail(m)), env, true)));
  } else {
    return cons(head(m), xaTratBareSig(tail(m), env, null));
  }
}

/**
 * Rewrites `(params -> R rest ...)`: parameter types, the return type and, with `body`, the rest through the
 * annotation walker; without it the rest (effects and contracts) is kept.
 */
export function xaTratBareSig(xs: unknown, env: unknown, body: unknown): unknown {
  const ps = head(xs);
  const nps = (
    al_truthy(xaProperListP(ps))
      ? xaTrDmBinders(ps, null, xaAvlPut(" ?bare", env, null), null)
      : ps
  );
  const rest = tail(xs);
  if ((pairp(rest) && symbolp(head(rest)) && al_equal(al_str(head(rest)), "->") && pairp(tail(rest)))) {
    return cons(
      nps,
      cons(
        head(rest),
        cons(
          xaTratBareTy(nth(1n, rest), env),
          (
            al_truthy(body)
              ? xaTrDmSubst(tail(tail(rest)), null, xaAvlPut(" ?bare", env, null))
              : tail(tail(rest))
          )
        )
      )
    );
  } else {
    return cons(nps, (al_truthy(body) ? xaTrDmSubst(rest, null, xaAvlPut(" ?bare", env, null)) : rest));
  }
}

/**
 * The declaration of the associated type a binding names (matched by base name, so a module-qualified trait's
 * `m/elem` and an impl's bare `Elem` agree), or nil.
 */
export function xaTratFindDecl(nm: unknown, assocs: unknown): unknown {
  if ((assocs === null)) {
    return null;
  } else if (al_equal(xaTrBaseName(head(head(assocs))), xaTrBaseName(nm))) {
    return head(assocs);
  } else {
    return xaTratFindDecl(nm, tail(assocs));
  }
}

/**
 * Validates every `(:type Name T)` entry of an impl into `((name-low . T) ...)`: each associated type of the trait
 * bound exactly once, by a closed type over the impl's own variables (Section 3.3).
 */
export function xaTratParseBindings(es: unknown, trec: unknown, tdisp: unknown, tydisp: unknown, ivs: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(es) === null)) {
    return xaTratChkAllBound(xaTrmpTrecAssocs(trec), acc, tdisp, tydisp);
  } else {
    const e = head(es);
    const _sh = (
      (al_truthy(xaProperListP(e)) &&
        al_equal(xaListLen(e), 3n) &&
        symbolp(nth(1n, e)) &&
        (!(nth(1n, e) === null)))
        ? true
        : (() => { throw new Error(("Impl error: malformed associated type binding " + (formatSexp(e) + (" in impl of trait " + (tdisp + (" for " + tydisp)))))); })()
    );
    const d = xaTratFindDecl(stringDowncase(al_str(nth(1n, e))), xaTrmpTrecAssocs(trec));
    const _k = (
      (d === null)
        ? (() => { throw new Error(("Impl error: trait " + (tdisp + (" has no associated type " + al_str(nth(1n, e)))))); })()
        : true
    );
    const _dup = (
      (xaTratBindOf(head(d), acc) === null)
        ? true
        : (() => { throw new Error(("Impl error: duplicate binding of associated type " + (nth(1n, d) + (" in impl of trait " + (tdisp + (" for " + tydisp)))))); })()
    );
    const ty = xaTrExpTy(nth(2n, e), ivs, ctx);
    const _v = xaTratChkBinding(nth(2n, e), nth(1n, d), ivs, ctx);
    const _ve = xaTratChkBinding(ty, nth(1n, d), ivs, ctx);
    return xaTratParseBindings(tail(es), trec, tdisp, tydisp, ivs, ctx, cons(cons(head(d), ty), acc));
  }
}

/** Fails when an impl leaves an associated type of its trait unbound. */
export function xaTratChkAllBound(assocs: unknown, binds: unknown, tdisp: unknown, tydisp: unknown): unknown {
  if ((assocs === null)) {
    return reverse(binds);
  } else if ((xaTratBindOf(head(head(assocs)), binds) === null)) {
    throw new Error(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" does not bind associated type " + nth(1n, head(assocs))))))));
  } else {
    return xaTratChkAllBound(tail(assocs), binds, tdisp, tydisp);
  }
}

/** Tests whether a type alias name is a refinement alias `(type Port (i64 p pred))`. */
export function xaTratRefinedAliasP(nm: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("tyar:" + nm), ctx);
  return (al_truthy(h) ? tail(h) : null);
}

/**
 * Validates the shape of one associated type binding: no uniqueness annotation, no effect, length or row
 * variable the impl does not declare (it declares none), and no refined alias.
 */
export function xaTratChkBinding(ty: unknown, adisp: unknown, ivs: unknown, ctx: unknown): unknown {
  return xaTratChkBindLoop([ty], ty, adisp, ivs, ctx);
}

/** Diagnostic for a binding naming an undeclared variable. */
export function xaTratUndeclared(whole: unknown, x: unknown): unknown {
  throw new Error(("Type error: associated type binding " + (formatSexp(whole) + (" names undeclared variable " + al_str(x)))));
}

/** Explicit-stack walk of `xa-trat-chk-binding` over the type positions of a binding. */
export function xaTratChkBindLoop(stk: unknown, whole: unknown, adisp: unknown, ivs: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (((x === null) || numberp(x) || stringp(x))) {
      return xaTratChkBindLoop(rem, whole, adisp, ivs, ctx);
    } else if (symbolp(x)) {
      const _s = xaTratChkBindSym(x, whole, adisp, ivs, ctx);
      return xaTratChkBindLoop(rem, whole, adisp, ivs, ctx);
    } else if (((
      pairp(x)
        ? (al_truthy(xaProperListP(x)) ? (symbolp(head(x)) && al_bool((!(head(x) === null)))) : null)
        : null
    ) === null)) {
      return xaTratUndeclared(whole, formatSexp(x));
    } else {
      return xaTratChkBindLoop(xaAppendFast(xaTratBindKids(x, whole, adisp, ivs, ctx), rem), whole, adisp, ivs, ctx);
    }
  }
}

/** Pushes the type positions of one compound binding type onto the walk stack, after checking its head. */
export function xaTratBindKids(x: unknown, whole: unknown, adisp: unknown, ivs: unknown, ctx: unknown): unknown {
  const h = stringDowncase(al_str(head(x)));
  if (al_equal(al_at(h, 0n), 33n)) {
    throw new Error(("Type error: associated type " + (adisp + " cannot be bound to a unique type")));
  } else if (al_equal(h, "quote")) {
    return null;
  } else if (al_equal(h, "record")) {
    return xaTratBindRecKids(x, whole);
  } else if ((al_equal(h, "dyn") && al_equal(xaListLen(x), 2n))) {
    return xaTratBindDynKids(nth(1n, x), whole, adisp, ctx);
  } else if (al_truthy(xaTrdynNameP(h))) {
    return xaTratDynEffKids(tail(x), null);
  } else if ((!(xaVecnParse(x) === null))) {
    const pr = xaVecnParse(x);
    if ((xaVecnLenOkP(nth(2n, pr)) === null)) {
      return xaTratUndeclared(whole, nth(2n, pr));
    } else if (al_equal(nth(0n, pr), "vec")) {
      return [nth(1n, pr)];
    } else {
      return null;
    }
  } else if ((al_equal(h, "fn") && pairp(tail(x)) && al_truthy(xaProperListP(nth(1n, x))))) {
    return xaAppendFast(nth(1n, x), xaTratFnTail(tail(tail(x))));
  } else if (al_truthy(xaTratRefinedAliasP(h, ctx))) {
    throw new Error(("Type error: associated type " + (adisp + (" cannot be bound to the refined alias " + (al_str(head(x)) + "; bind its base type")))));
  } else if ((al_truthy(xaBuiltinTypeCtorP(h)) ||
    al_truthy(xaSbHasP(("ty:" + h), ctx)) ||
    al_truthy(xaSbHasP(("tya:" + h), ctx)) ||
    al_truthy(xaSbHasP(("at:" + h), ctx)))) {
    return tail(x);
  } else {
    return xaTratUndeclared(whole, formatSexp(head(x)));
  }
}

/**
 * Wave-T15 A+B: type positions of a structural record binding `(record (:k T) ... [&open])`: its field types (the
 * field grammar checked by `xa-rec-parse`). A binding names no row variable (Section 3.3), not even an impl variable.
 */
export function xaTratBindRecKids(x: unknown, whole: unknown): unknown {
  const rv = xaRecPRow(xaRecParse(x));
  if ((!(rv === null))) {
    return xaTratUndeclared(whole, rv);
  } else {
    return xaRecRawFieldTypes(x);
  }
}

/**
 * Type positions of a `(dyn spec)` associated type binding: validates the spec's trait and collects its effect
 * arguments and associated-type binding values for the binding walk.
 */
export function xaTratBindDynKids(spec: unknown, whole: unknown, adisp: unknown, ctx: unknown): unknown {
  const p = xaTrdynSpecParse(spec);
  const tlow = nth(0n, p);
  const _k = (
    (xaTrmpTrec(tlow, ctx) === null)
      ? (() => { throw new Error(("Type error: unknown trait " + (tlow + " in a dyn type"))); })()
      : true
  );
  return xaTratDynEffKids(nth(1n, p), xaTratDynValKids(nth(2n, p), null));
}

/** Collects the value types of `(name . type)` associated-type bindings inside a `(dyn ...)` spec. */
export function xaTratDynValKids(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    return xaTratDynValKids(tail(bs), cons(tail(head(bs)), acc));
  }
}

/** Flattens `(dyn ...)` effect arguments (bare `!cap` or `(!cap1 !cap2)`) onto `acc` for symbol validation. */
export function xaTratDynEffKids(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else if (pairp(head(es))) {
    return xaTratDynEffKids(tail(es), xaAppendFast(head(es), acc));
  } else {
    return xaTratDynEffKids(tail(es), cons(head(es), acc));
  }
}

/**
 * Type positions of a function type's tail `(R [effects])`: the return type, and each effect token of a
 * concrete effect list on its own (so `(!io !fs)` is read as effects, never as a unique type).
 */
export function xaTratFnTail(xs: unknown): unknown {
  if ((pairp(xs) === null)) {
    return null;
  } else if ((pairp(tail(xs)) &&
    pairp(nth(1n, xs)) &&
    al_truthy(xaProperListP(nth(1n, xs))) &&
    symbolp(head(nth(1n, xs))) &&
    al_truthy(xaSymBangP(head(nth(1n, xs)))))) {
    return cons(head(xs), xaAppendFast(nth(1n, xs), tail(tail(xs))));
  } else {
    return xs;
  }
}

/**
 * Checks one symbol in a type position of a binding: a declared or builtin type, an impl variable, a projection
 * head or a concrete capability; a uniqueness annotation or any other name is rejected.
 */
export function xaTratChkBindSym(x: unknown, whole: unknown, adisp: unknown, ivs: unknown, ctx: unknown): unknown {
  const raw = al_str(x);
  const low = stringDowncase(raw);
  if (al_equal(al_at(raw, 0n), 33n)) {
    const k = xaEffTokenName(x);
    if (al_eq(k, sym("cap"))) {
      return true;
    } else if ((k === null)) {
      throw new Error(("Type error: associated type " + (adisp + " cannot be bound to a unique type")));
    } else {
      return xaTratUndeclared(whole, raw);
    }
  } else if (al_truthy(xaTratRefinedAliasP(low, ctx))) {
    throw new Error(("Type error: associated type " + (adisp + (" cannot be bound to the refined alias " + (raw + "; bind its base type")))));
  } else if ((al_truthy(xaStrInListP(low, ivs)) ||
    al_truthy(xaPrimTypeNameP(low)) ||
    al_truthy(xaSbHasP(("ty:" + low), ctx)) ||
    al_truthy(xaSbHasP(("tya:" + low), ctx)) ||
    al_truthy(xaSbHasP(("at:" + low), ctx)) ||
    al_truthy(xaTrdynNameP(low)) ||
    al_truthy(xaStrIn(low, "t", "nil")))) {
    return true;
  } else {
    return xaTratUndeclared(whole, raw);
  }
}

/**
 * Records a `(type Name body)` alias name for the namespace checks (`tya:`), and `tyar:` when its body is a
 * refinement `(Base var pred)` or mentions any refined alias, which an associated type binding may not name.
 */
export function xaTratNoteAlias(f: unknown, disp: unknown, ctx: unknown): unknown {
  const low = stringDowncase(disp);
  const hdr = nth(1n, f);
  const tps = (pairp(hdr) ? xaStrListToAvl(xaTrHdrTvs(tail(hdr), null), null) : null);
  const b = (pairp(tail(tail(f))) ? nth(2n, f) : null);
  const ref = (
    pairp(b)
      ? (
        al_truthy(xaProperListP(b))
          ? (al_equal(xaListLen(b), 3n) && (symbolp(nth(1n, b)) && pairp(nth(2n, b))))
          : null
      )
      : null
  );
  return xaAvlPut(
    ("tyar:" + low),
    (
      al_truthy(ref)
        ? ref
        : al_or(xaTratRefinedAliasP(low, ctx), () => xaTratTyHasRefP([b], tps, null, ctx))
    ),
    xaAvlPut(("tya:" + low), disp, ctx)
  );
}

/** Diagnostic of an exhausted shared work budget. */
export function xaTratBudgetErr(tlow: unknown, ctx: unknown): unknown {
  throw new Error(("Type error: trait resolution for " + (xaTrTraitDisp(tlow, ctx) + " exceeded its work budget")));
}

/**
 * Normalizes every projection inside a type expression whose arguments select an impl: `self` (an impl's own
 * `(trait patterns bindings)` while it is being lowered) first, then the concrete `ab:` bindings and the
 * parameterized `pp:` records. A projection no impl selects is kept (abstract), with normalized arguments.
 * Returns the normalized type; the work budget and the active-path visited set fail closed on a cycle.
 */
export function xaTratNormalize(ty: unknown, ctx: unknown, self: unknown): unknown {
  if (((pairp(ty) === null) || (xaTratHasProjP(ty, ctx) === null))) {
    return ty;
  } else {
    return head(xaTratNorm(ty, ctx, self, xaTrmpBudget(), null));
  }
}

/** Tests whether a type expression contains any projection. */
export function xaTratHasProjP(ty: unknown, ctx: unknown): unknown {
  return xaTratHasProjLoop([ty], ctx);
}

/** Explicit-stack walk of `xa-trat-has-proj-p`. */
export function xaTratHasProjLoop(stk: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaTratHasProjLoop(tail(stk), ctx);
  } else if (al_truthy(xaTratProjP(head(stk), ctx))) {
    return true;
  } else {
    return xaTratHasProjLoop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ctx);
  }
}

/** Normalizes one type under a budget and a visited path, returning `(type . budget)`. */
export function xaTratNorm(ty: unknown, ctx: unknown, self: unknown, bud: unknown, path: unknown): unknown {
  if ((pairp(ty) === null)) {
    return cons(ty, bud);
  } else if (al_truthy(xaTratProjP(ty, ctx))) {
    const ra = xaTratNormList(tail(ty), ctx, self, bud, path, null);
    return xaTratNormProj(cons(head(ty), head(ra)), ctx, self, tail(ra), path);
  } else {
    const ra = xaTratNormList(ty, ctx, self, bud, path, null);
    return cons(head(ra), tail(ra));
  }
}

/** Normalizes each element of a list, threading the budget; returns `(list . budget)` (a dotted tail is kept). */
export function xaTratNormList(xs: unknown, ctx: unknown, self: unknown, bud: unknown, path: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), bud);
  } else if ((pairp(xs) === null)) {
    return cons(xaTrRevOnto(acc, xs), bud);
  } else {
    const r = xaTratNorm1(head(xs), ctx, self, bud, path);
    return xaTratNormList(tail(xs), ctx, self, tail(r), path, cons(head(r), acc));
  }
}

/** Indirection keeping `xa-trat-norm` free of non-tail direct self-recursion. */
export function xaTratNorm1(ty: unknown, ctx: unknown, self: unknown, bud: unknown, path: unknown): unknown {
  return xaTratNorm(ty, ctx, self, bud, path);
}

/**
 * Resolves one projection whose arguments are already normalized: the bound type of the impl its arguments
 * select, normalized in turn; the projection itself when no impl is selected.
 */
export function xaTratNormProj(p: unknown, ctx: unknown, self: unknown, bud: unknown, path: unknown): unknown {
  const alow = stringDowncase(al_str(head(p)));
  const tlow = xaTratOwner(alow, ctx);
  const trec = xaTrmpTrec(tlow, ctx);
  const _ar = xaTrmpChkArity(al_str(head(p)), xaTrmpTrecN(trec), xaListLen(tail(p)));
  const key = ("normalize|" + xaTrK3(tlow, formatSexp(xaTrmpKeys(tail(p), null)), alow));
  const _b = ((bud <= 0n) ? xaTratBudgetErr(tlow, ctx) : true);
  const _c = (
    al_truthy(xaStrInListP(key, path))
      ? (() => { throw new Error(("Type error: trait resolution for " + (xaTrTraitDisp(tlow, ctx) + " is cyclic"))); })()
      : true
  );
  const hit = xaTratLookup(alow, tlow, tail(p), ctx, self);
  if ((hit === null)) {
    return cons(p, (bud - 1n));
  } else {
    return xaTratNorm1(hit, ctx, self, (bud - 1n), cons(key, path));
  }
}

/** Bound type of associated type `alow` at the argument tuple `tys` of trait `tlow`, or nil when no impl matches. */
export function xaTratLookup(alow: unknown, tlow: unknown, tys: unknown, ctx: unknown, self: unknown): unknown {
  const sh = (
    (al_truthy(self) && al_equal(nth(0n, self), tlow))
      ? xaTrmpPatsMatch(nth(1n, self), tys, null)
      : sym("fail")
  );
  const ident = (al_truthy(xaTrmpClosedTupleP(tys)) ? xaTrmpTupleIdent(tys) : null);
  const ab = ((ident === null) ? null : xaAvlGet(("ab:" + xaTrK2(tlow, ident)), ctx));
  if ((al_eq(sh, sym("fail")) === null)) {
    return xaTratBoundIn(alow, nth(2n, self), sh);
  } else if ((!(ab === null))) {
    return xaTratMustBind(alow, tlow, tys, xaTratBoundIn(alow, tail(ab), null), ctx);
  } else if ((al_truthy(ident) && al_truthy(xaSbHasP(("i:" + xaTrK2(tlow, ident)), ctx)))) {
    return xaTratMustBind(alow, tlow, tys, null, ctx);
  } else {
    return xaTratLookupPp(alow, tys, xaTrmpPpOf(tlow, ctx), ctx);
  }
}

/**
 * A selected impl that lacks the binding (an impl seeded from a sibling unit whose own compile rejects it) fails
 * with the same diagnostic that compile reports, whichever unit is built first.
 */
export function xaTratMustBind(alow: unknown, tlow: unknown, tys: unknown, b: unknown, ctx: unknown): unknown {
  if ((b === null)) {
    throw new Error(("Impl error: impl of trait " + (xaTrTraitDisp(tlow, ctx) + (" for " + (((tail(tys) === null) ? xaTrTyShow(head(tys)) : xaTrmpTupleShow(tys)) + (" does not bind associated type " + alow))))));
  } else {
    return b;
  }
}

/** Searches the parameterized impls of a trait for one whose patterns match a tuple. */
export function xaTratLookupPp(alow: unknown, tys: unknown, pps: unknown, ctx: unknown): unknown {
  if ((pps === null)) {
    return null;
  } else {
    const env = xaTrmpPatsMatch(head(head(pps)), tys, null);
    if (al_eq(env, sym("fail"))) {
      return xaTratLookupPp(alow, tys, tail(pps), ctx);
    } else if ((al_truthy(xaTrmpClosedTupleP(tys)) &&
      (xaTrHasCpsP(nth(1n, head(pps)), xaTrEnvTys(nth(1n, head(pps)), env, null), ctx, 1n) === null))) {
      throw new Error(("Type error: types " + (xaTrmpTupleShow(tys) + (" do not satisfy the element constraints of the impl that would bind associated type " + alow))));
    } else {
      return xaTratBoundIn(alow, nth(3n, head(pps)), env);
    }
  }
}

/** One binding of an impl's bindings, instantiated at the pattern environment `env` (nil when none). */
export function xaTratBoundIn(alow: unknown, binds: unknown, env: unknown): unknown {
  const b = xaTratBindOfBase(alow, binds);
  if ((b === null)) {
    return null;
  } else if ((env === null)) {
    return b;
  } else {
    return xaTrSubstEnv(b, env);
  }
}

/** One binding by base name. */
export function xaTratBindOfBase(nm: unknown, binds: unknown): unknown {
  if ((pairp(binds) === null)) {
    return null;
  } else if (al_equal(xaTrBaseName(head(head(binds))), xaTrBaseName(nm))) {
    return tail(head(binds));
  } else {
    return xaTratBindOfBase(nm, tail(binds));
  }
}

/**
 * Normalizes the projections of a type the rewriter computed; inside a template's abstract check copy (`" ?abs"`)
 * a projection still open over the template's variables becomes its synthetic rigid parameter, or the type an
 * equality constraint (`" ?eqs"`) fixes it to. The identity when the program declares no associated type. The
 * type parameters still bound in `tps` are protected while impls are selected (`xa-trmp-norm-prot`).
 */
export function xaTratFixTy(ty: unknown, tps: unknown, ctx: unknown): unknown {
  if (((pairp(ty) === null) || (xaSbHasP(" ?hasat", ctx) === null))) {
    return ty;
  } else {
    const n = xaTrmpNormProt(ty, tps, ctx);
    if (al_truthy(xaTrAbsP(tps))) {
      return xaTratSkolemize(n, tps, ctx);
    } else {
      return n;
    }
  }
}

/** Replaces every open projection of a normalized type by its equality-constrained type or synthetic parameter. */
export function xaTratSkolemize(ty: unknown, tps: unknown, ctx: unknown): unknown {
  if ((pairp(ty) === null)) {
    return ty;
  } else if ((al_truthy(xaTratProjP(ty, ctx)) && al_truthy(xaTrTyOpenP(ty, tps)))) {
    const eh = xaAvlGet(" ?eqs", tps);
    const hit = ((eh === null) ? null : xaTratEqLookup(xaTrTyKey(ty), tail(eh)));
    if ((hit === null)) {
      return stringToSymbol(xaTratSkolemName(ty));
    } else if (al_truthy(xaAvlGet(" ?eqv", tps))) {
      return hit;
    } else {
      return xaTratSkolemize1(hit, xaAvlPut(" ?eqv", true, tps), ctx);
    }
  } else {
    return xaTratSkolemList(ty, tps, ctx, null);
  }
}

/** Spine walk of `xa-trat-skolemize`. */
export function xaTratSkolemList(xs: unknown, tps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaTrRevOnto(acc, xs);
  } else {
    return xaTratSkolemList(tail(xs), tps, ctx, cons(xaTratSkolemize1(head(xs), tps, ctx), acc));
  }
}

/** Indirection keeping `xa-trat-skolemize` free of non-tail direct self-recursion. */
export function xaTratSkolemize1(ty: unknown, tps: unknown, ctx: unknown): unknown {
  return xaTratSkolemize(ty, tps, ctx);
}

/** Type an equality constraint `((projection-key . T) ...)` fixes a projection to, or nil. */
export function xaTratEqLookup(k: unknown, eqs: unknown): unknown {
  if ((eqs === null)) {
    return null;
  } else if (al_equal(k, head(head(eqs)))) {
    return tail(head(eqs));
  } else {
    return xaTratEqLookup(k, tail(eqs));
  }
}

/**
 * Name of the synthetic rigid parameter of a projection: `__xat_at_<name>_<arg>...` (z-encoded components), so
 * equal projections share one name and no user name can take it (`__xat_` is reserved).
 */
export function xaTratSkolemName(p: unknown): unknown {
  return (xaTratSkolemPfx() + (xaTrZenc(al_str(head(p))) + xaTratSkolemArgs(tail(p), "")));
}

/** Appends `_<component>` per projection argument. */
export function xaTratSkolemArgs(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return acc;
  } else {
    const c = xaTrTyComp(head(xs));
    return xaTratSkolemArgs(tail(xs), (acc + ("_" + ((c === null) ? xaTrZenc(formatSexp(head(xs))) : c))));
  }
}

/**
 * Open projections of a form (signature and body), deduplicated by key: the synthetic parameters a check copy
 * declares.
 */
export function xaTratCollectProjs(stk: unknown, tps: unknown, ctx: unknown, seen: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else if ((pairp(head(stk)) === null)) {
    return xaTratCollectProjs(tail(stk), tps, ctx, seen, acc);
  } else if ((al_truthy(xaTratProjP(head(stk), ctx)) && al_truthy(xaTrTyOpenP(head(stk), tps)))) {
    const k = xaTrTyKey(head(stk));
    return xaTratCollectProjs(tail(stk), tps, ctx, xaAvlPut(k, true, seen), (al_truthy(xaSbHasP(k, seen)) ? acc : cons(head(stk), acc)));
  } else if ((symbolp(head(head(stk))) &&
    al_equal(stringDowncase(al_str(head(head(stk)))), "__xa_uniq") &&
    pairp(tail(head(stk))) &&
    pairp(tail(tail(head(stk)))) &&
    pairp(tail(tail(tail(head(stk))))))) {
    const q = nth(3n, head(stk));
    return xaTratCollectProjs(cons(
      nth(2n, head(stk)),
      (
        (pairp(q) &&
          symbolp(head(q)) &&
          al_equal(stringDowncase(al_str(head(q))), "quote") &&
          pairp(tail(q)))
          ? cons(nth(1n, q), tail(stk))
          : tail(stk)
      )
    ), tps, ctx, seen, acc);
  } else if ((symbolp(head(head(stk))) && al_equal(stringDowncase(al_str(head(head(stk)))), "quote"))) {
    return xaTratCollectProjs(tail(stk), tps, ctx, seen, acc);
  } else {
    return xaTratCollectProjs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tps, ctx, seen, acc);
  }
}

/**
 * Adds each synthetic parameter of `projs` (not fixed by an equality constraint) to the abstract mode map with the
 * bounds its associated type declares, returning `(mode-map . header-symbols)`. A projection that normalized to a
 * plain type (the binding of the parameterized impl a default method's check copy belongs to) needs none.
 */
export function xaTratAddSkolems(projs: unknown, tps: unknown, ctx: unknown, hs: unknown): unknown {
  if ((projs === null)) {
    return cons(tps, reverse(hs));
  } else if ((pairp(head(projs)) === null)) {
    return xaTratAddSkolems(tail(projs), tps, ctx, hs);
  } else {
    return xaTratAddSkolems1(projs, tps, ctx, hs);
  }
}

/** One projection of `xa-trat-add-skolems`. */
export function xaTratAddSkolems1(projs: unknown, tps: unknown, ctx: unknown, hs: unknown): unknown {
  const p = head(projs);
  const eh = xaAvlGet(" ?eqs", tps);
  const fixed = (al_truthy(eh) ? xaTratEqLookup(xaTrTyKey(p), tail(eh)) : null);
  const nm = xaTratSkolemName(p);
  const bs = xaTratAssocBounds(stringDowncase(al_str(head(p))), ctx);
  if ((al_truthy(fixed) || al_truthy(xaStrInListP(nm, xaTratSymNames(hs, null))))) {
    return xaTratAddSkolems(tail(projs), tps, ctx, hs);
  } else {
    return xaTratAddSkolems(tail(projs), xaAvlPut(nm, bs, tps), ctx, cons(stringToSymbol(nm), hs));
  }
}

/** Lowercase names of a symbol list. */
export function xaTratSymNames(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaTratSymNames(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  }
}

/** Declared bounds of an associated type (lowercase trait names), from its owning trait's record. */
export function xaTratAssocBounds(alow: unknown, ctx: unknown): unknown {
  const tlow = xaTratOwner(alow, ctx);
  const trec = ((tlow === null) ? null : xaTrmpTrec(tlow, ctx));
  const d = ((trec === null) ? null : xaTratFindDecl(alow, xaTrmpTrecAssocs(trec)));
  if ((d === null)) {
    return null;
  } else {
    return nth(2n, d);
  }
}

/**
 * Substitution through a specialization's or check copy's `" ?sub"` map, then projection fixing through its
 * `" ?fix"` entry `(ctx . mode-map)`: the instantiation of every local annotation of a rewritten body.
 */
export function xaTratSubstSub(ty: unknown, sub: unknown): unknown {
  const r = xaTrSubstEnv(ty, sub);
  const fx = xaAvlGet(" ?fix", sub);
  if ((fx === null)) {
    return r;
  } else {
    return xaTratFixTy(r, tail(tail(fx)), head(tail(fx)));
  }
}

/**
 * Pushes the field value types of a `(record ...)` / `(!record ...)` form onto `stk`, stopping at `&open` so a
 * row variable is never mistaken for a refined alias.
 */
export function xaTratRecRefKids(items: unknown, stk: unknown): unknown {
  if ((pairp(items) === null)) {
    return stk;
  } else if (al_truthy(xaRecSymIsP(head(items), "&open"))) {
    return stk;
  } else {
    const it = head(items);
    return xaTratRecRefKids(tail(items), (((pairp(it) && pairp(tail(it))) === null) ? stk : (pairp(tail(tail(it))) ? cons(nth(2n, it), stk) : cons(nth(1n, it), stk))));
  }
}

/**
 * Explicit-stack test of whether a type expression mentions any refined alias in `ctx` (outside `tps` and
 * quoted singleton symbols) or contains an inline refinement `(Base var pred)` when `tnames` is provided.
 */
export function xaTratTyHasRefP(stk: unknown, tps: unknown, tnames: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (((x === null) || numberp(x) || stringp(x))) {
      return xaTratTyHasRefP(rem, tps, tnames, ctx);
    } else if (symbolp(x)) {
      const low = stringDowncase(al_str(x));
      if ((((al_truthy(tps) ? xaSbHasP(low, tps) : null) === null) &&
        al_truthy(xaTratRefinedAliasP(low, ctx)))) {
        return true;
      } else {
        return xaTratTyHasRefP(rem, tps, tnames, ctx);
      }
    } else if (((
      pairp(x)
        ? (al_truthy(xaProperListP(x)) ? (symbolp(head(x)) && al_bool((!(head(x) === null)))) : null)
        : null
    ) === null)) {
      return xaTratTyHasRefP(rem, tps, tnames, ctx);
    } else {
      const h = stringDowncase(al_str(head(x)));
      if ((al_equal(h, "quote") || al_equal(h, "struct"))) {
        return xaTratTyHasRefP(rem, tps, tnames, ctx);
      } else if ((al_truthy(tnames) && al_equal(xaRefSpecKind(x, tnames, tps), 2n))) {
        return true;
      } else if ((((al_truthy(tps) ? xaSbHasP(h, tps) : null) === null) &&
        al_truthy(xaTratRefinedAliasP(h, ctx)))) {
        return true;
      } else if (al_truthy(xaRecTypeP(x))) {
        return xaTratTyHasRefP(xaTratRecRefKids(tail(x), rem), tps, tnames, ctx);
      } else if ((al_equal(h, "fn") && pairp(tail(x)) && al_truthy(xaProperListP(nth(1n, x))))) {
        return xaTratTyHasRefP(xaAppendFast(nth(1n, x), xaAppendFast(xaTratFnTail(tail(tail(x))), rem)), tps, tnames, ctx);
      } else {
        return xaTratTyHasRefP(xaAppendFast(tail(x), rem), tps, tnames, ctx);
      }
    }
  }
}

/**
 * Collects `(name-low tpset body)` for every `(type ...)` and `__xa_type_meta` in `forms`, seeding `tyar:` for
 * any foreign `__xa_type_meta` already marked refined. Returns `(aliases . ctx)`.
 */
export function xaTratRefCollect(forms: unknown, acc: unknown, ctx: unknown): unknown {
  if ((pairp(forms) === null)) {
    return cons(acc, ctx);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "type") &&
      al_truthy(xaProperListP(f)) &&
      al_equal(xaListLen(f), 3n))) {
      const disp = xaTrHdrDisp(nth(1n, f));
      if ((disp === null)) {
        return xaTratRefCollect(tail(forms), acc, ctx);
      } else {
        const tps = (pairp(nth(1n, f)) ? xaStrListToAvl(xaTrHdrTvs(tail(nth(1n, f)), null), null) : null);
        return xaTratRefCollect(tail(forms), cons([stringDowncase(disp), tps, nth(2n, f)], acc), ctx);
      }
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "__xa_type_meta") &&
      al_truthy(xaProperListP(f)) &&
      (xaListLen(f) >= 5n) &&
      stringp(nth(1n, f)))) {
      const low = stringDowncase(nth(1n, f));
      const tps = xaStrListToAvl(xaTrMetaTps(nth(3n, f), null), null);
      const ctx1 = (
        (al_equal(xaListLen(f), 6n) && (!(nth(5n, f) === null)))
          ? xaAvlPut(("tyar:" + low), true, ctx)
          : ctx
      );
      return xaTratRefCollect(tail(forms), cons([low, tps, nth(4n, f)], acc), ctx1);
    } else {
      return xaTratRefCollect(tail(forms), acc, ctx);
    }
  }
}

/** One pass of the `tyar:` fixed point over `aliases`, returning `(changed-p . ctx)`. */
export function xaTratRefStep(aliases: unknown, tnames: unknown, ctx: unknown, chg: unknown): unknown {
  if ((aliases === null)) {
    return cons(chg, ctx);
  } else {
    const a = head(aliases);
    const low = nth(0n, a);
    if ((al_truthy(xaTratRefinedAliasP(low, ctx)) ||
      (xaTratTyHasRefP([nth(2n, a)], nth(1n, a), tnames, ctx) === null))) {
      return xaTratRefStep(tail(aliases), tnames, ctx, chg);
    } else {
      return xaTratRefStep(tail(aliases), tnames, xaAvlPut(("tyar:" + low), true, ctx), true);
    }
  }
}

/** Iterates `xa-trat-ref-step` until no new alias becomes refined, making `tyar:` independent of declaration order. */
export function xaTratRefFp(aliases: unknown, tnames: unknown, ctx: unknown): unknown {
  const r = xaTratRefStep(aliases, tnames, ctx, null);
  if (al_truthy(head(r))) {
    return xaTratRefFp(aliases, tnames, tail(r));
  } else {
    return tail(r);
  }
}

/**
 * Seeds `ctx` with `tyar:` for every direct and transitive refined alias in `forms00` (and any seeded `ifm`
 * stashed under `" ?ifm"`), computed as a fixed point before `xa-ref-desugar` strips refinement predicates.
 */
export function xaTratRefinedSeedInto(forms00: unknown, ctx: unknown): unknown {
  const tnames = xaRefCollectTnames(forms00, null);
  const c0 = xaTratRefinedPut(xaRefRefinedNames(forms00), ctx);
  const ifmh = ((ctx === null) ? null : xaAvlGet(" ?ifm", ctx));
  const col0 = ((ifmh === null) ? cons(null, c0) : xaTratRefCollect(tail(ifmh), null, c0));
  const col = xaTratRefCollect(forms00, head(col0), tail(col0));
  if ((head(col) === null)) {
    return tail(col);
  } else {
    return xaTratRefFp(head(col), tnames, tail(col));
  }
}

/**
 * Seed context marking the program's refined aliases (`tyar:`), read from the forms before `xa-ref-desugar`
 * rewrites each into a plain alias, so Pass A can reject an associated type bound to one; nil when there is none.
 */
export function xaTratRefinedSeed(forms00: unknown): unknown {
  return xaTratRefinedSeedInto(forms00, null);
}

/** Puts `tyar:<name>` for each refined alias name. */
export function xaTratRefinedPut(ns: unknown, ctx: unknown): unknown {
  if ((ns === null)) {
    return ctx;
  } else {
    return xaTratRefinedPut(tail(ns), xaAvlPut(("tyar:" + head(ns)), true, ctx));
  }
}

/** Collects `assoc-name -> trait-arity` from Pass A's context keys into an AVL map for macro-time validation. */
export function xaTratMacAssocLoop(ks: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (((al_len(head(ks)) > 3n) && al_equal(al_sub(head(ks), 0n, 3n), "at:"))) {
    const nm = al_sub(head(ks), 3n, al_len(head(ks)));
    const tlow = tail(xaAvlGet(head(ks), ctx));
    const trec = xaTrmpTrec(tlow, ctx);
    const ar = ((trec === null) ? 0n : xaTrmpTrecN(trec));
    return xaTratMacAssocLoop(tail(ks), ctx, xaAvlPut(nm, ar, acc));
  } else {
    return xaTratMacAssocLoop(tail(ks), ctx, acc);
  }
}

/**
 * Attaches Pass A's declared associated types (`__assoc_types`) to macro table `stbl` so `let` binder
 * validation defers associated-type projections `(Assoc T ...)` until Pass B normalizes or skolemizes them.
 */
export function xaTratMacAssocMap(pa: unknown, stbl: unknown): unknown {
  if (((pa === null) || (xaSbHasP(" ?hasat", tail(pa)) === null))) {
    return stbl;
  } else {
    const atmap = xaTratMacAssocLoop(xaAvlKeysStk([tail(pa)], null), tail(pa), null);
    if ((atmap === null)) {
      return stbl;
    } else {
      return xaAvlPut("__assoc_types", atmap, stbl);
    }
  }
}

/**
 * Adds the associated type names a module trait declares to the module's type scope (arity: the trait's own
 * parameter count), so a bare `Elem` or a projection `(Elem c)` written in the module or by an importer
 * resolves to the one member `m/elem`, as a module struct or alias name does.
 */
export function xaTratModAssocTypes(f: unknown, typmap: unknown): unknown {
  const n = ((pairp(tail(f)) && pairp(nth(1n, f))) ? xaListLen(tail(nth(1n, f))) : 0n);
  return xaTratModAssocLoop((pairp(tail(f)) ? tail(tail(f)) : null), n, typmap);
}

/** Walks the trait body entries of `xa-trat-mod-assoc-types`. */
export function xaTratModAssocLoop(es: unknown, n: unknown, typmap: unknown): unknown {
  if ((pairp(es) === null)) {
    return typmap;
  } else if ((al_truthy(xaTrmpAssocEntryP(head(es))) &&
    pairp(tail(head(es))) &&
    symbolp(nth(1n, head(es))) &&
    (!(nth(1n, head(es)) === null)))) {
    return xaTratModAssocLoop(tail(es), n, xaAvlPut(stringDowncase(al_str(nth(1n, head(es)))), n, typmap));
  } else {
    return xaTratModAssocLoop(tail(es), n, typmap);
  }
}

/**
 * Fails closed when an associated type takes the name of a definition, macro or FFI import of this unit, exactly
 * as a trait method may not (`xa-tr-chk-collisions`).
 */
export function xaTratChkDefCollisions(ks: unknown, ctx: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (((al_len(head(ks)) > 3n) && al_equal(al_sub(head(ks), 0n, 3n), "at:"))) {
    const nm = al_sub(head(ks), 3n, al_len(head(ks)));
    if ((al_truthy(xaSbHasP(("f:" + nm), ctx)) ||
      al_truthy(xaSbHasP(("g:" + nm), ctx)) ||
      al_truthy(xaSbHasP(("x:" + nm), ctx)))) {
      throw new Error(("Trait error: associated type " + (nm + (" of trait " + (tail(xaAvlGet(head(ks), ctx)) + (" collides with the definition of " + (nm + " in this unit")))))));
    } else {
      return xaTratChkDefCollisions(tail(ks), ctx);
    }
  } else {
    return xaTratChkDefCollisions(tail(ks), ctx);
  }
}

/**
 * Associated type names declared by the unit's own trait forms and by the meta2 records of its sibling interface,
 * as an AVL set: a projection over one of them in an `S` line is a template detail no sibling can resolve.
 */
export function xaTratIfaceNames(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(stringDowncase(al_str(head(head(forms)))), "trait"))) {
    return xaTratIfaceNames(tail(forms), xaTratIfaceDeclNames(tail(tail(head(forms))), acc));
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(stringDowncase(al_str(head(head(forms)))), "__xa_trait_meta2"))) {
    return xaTratIfaceNames(tail(forms), xaTratIfaceMetaNames(xaNthSafe(6n, head(forms)), acc));
  } else {
    return xaTratIfaceNames(tail(forms), acc);
  }
}

/** Names of the `(:type Name ...)` entries of a trait body. */
export function xaTratIfaceDeclNames(es: unknown, acc: unknown): unknown {
  if ((pairp(es) === null)) {
    return acc;
  } else if ((al_truthy(xaTrmpAssocEntryP(head(es))) && pairp(tail(head(es))) && symbolp(nth(1n, head(es))))) {
    return xaTratIfaceDeclNames(tail(es), xaAvlPut(stringDowncase(al_str(nth(1n, head(es)))), true, acc));
  } else {
    return xaTratIfaceDeclNames(tail(es), acc);
  }
}

/** Names of the associated type slot of a meta2 record. */
export function xaTratIfaceMetaNames(as: unknown, acc: unknown): unknown {
  if ((pairp(as) === null)) {
    return acc;
  } else {
    return xaTratIfaceMetaNames(tail(as), xaAvlPut(stringDowncase(head(head(as))), true, acc));
  }
}

/**
 * Tests whether a type mentions a projection over a name of `atset`. The left side of a dyn binding
 * `(= (Elem) T)` names an associated type, not a projection, so only its right side is scanned.
 */
export function xaTratIfaceProjP(stk: unknown, atset: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaTratIfaceProjP(tail(stk), atset);
  } else if ((symbolp(head(head(stk))) &&
    al_equal(al_str(head(head(stk))), "=") &&
    pairp(tail(head(stk))) &&
    pairp(tail(tail(head(stk)))))) {
    return xaTratIfaceProjP(cons(tail(tail(head(stk))), tail(stk)), atset);
  } else if ((symbolp(head(head(stk))) &&
    (!(head(head(stk)) === null)) &&
    al_truthy(xaSbHasP(stringDowncase(al_str(head(head(stk)))), atset)))) {
    return true;
  } else {
    return xaTratIfaceProjP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), atset);
  }
}

/**
 * Drops every parameter or return annotation that mentions a projection from the definitions an interface
 * publishes `S` lines for (the parameter stays, untyped), so a sibling never meets an unresolvable type.
 */
export function xaTratIfaceStrip(defs: unknown, atset: unknown, acc: unknown): unknown {
  if ((atset === null)) {
    return defs;
  } else if ((pairp(defs) === null)) {
    return reverse(acc);
  } else {
    return xaTratIfaceStrip(tail(defs), atset, cons(xaTratStripDef(head(defs), atset), acc));
  }
}

/** One definition of `xa-trat-iface-strip`. */
export function xaTratStripDef(f: unknown, atset: unknown): unknown {
  if (((
    pairp(f)
      ? (pairp(tail(f)) ? (pairp(tail(tail(f))) ? xaProperListP(nth(2n, f)) : null) : null)
      : null
  ) === null)) {
    return f;
  } else {
    const ps = xaTratStripParams(nth(2n, f), atset, null);
    const rest = tail(tail(tail(f)));
    const nrest = (
      (pairp(rest) &&
        symbolp(head(rest)) &&
        al_equal(al_str(head(rest)), "->") &&
        pairp(tail(rest)) &&
        al_truthy(xaTratIfaceProjP([nth(1n, rest)], atset)))
        ? tail(tail(rest))
        : rest
    );
    return cons(head(f), cons(nth(1n, f), cons(ps, nrest)));
  }
}

/** Parameters with projection-typed annotations reduced to bare names. */
export function xaTratStripParams(ps: unknown, atset: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaTratStripParams(tail(ps), atset, cons(
      ((pairp(p) && pairp(tail(p)) && al_truthy(xaTratIfaceProjP([nth(1n, p)], atset))) ? head(p) : p),
      acc
    ));
  }
}

/** Tests whether a list is a proper list of non-empty strings. */
export function xaTrmpStrsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if (al_truthy(xaTrMetaStrP(head(xs)))) {
    return xaTrmpStrsP(tail(xs));
  } else {
    return null;
  }
}

/** Validates the method tuples of a meta2 trait record. */
export function xaTrmpValidMethods2P(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if ((pairp(ms) === null)) {
    return null;
  } else if ((pairp(head(ms)) &&
    al_truthy(xaProperListP(head(ms))) &&
    al_equal(xaListLen(head(ms)), 5n) &&
    al_truthy(xaTrMetaStrP(nth(0n, head(ms)))) &&
    al_truthy(xaTrValidParamsP(nth(1n, head(ms)))) &&
    (!(nth(2n, head(ms)) === null)) &&
    al_truthy(xaTrValidEffsP(nth(3n, head(ms)))) &&
    al_truthy(xaTrValidCtrsP(nth(4n, head(ms)))))) {
    return xaTrmpValidMethods2P(tail(ms));
  } else {
    return null;
  }
}

/** Validates the `(("<super>" idx ...) ...)` slot against the trait's arity. */
export function xaTrmpValidSmapsP(sm: unknown, n: unknown): unknown {
  if ((sm === null)) {
    return true;
  } else if ((pairp(sm) === null)) {
    return null;
  } else if ((pairp(head(sm)) &&
    al_truthy(xaProperListP(head(sm))) &&
    al_truthy(xaTrMetaStrP(head(head(sm)))) &&
    pairp(tail(head(sm))) &&
    al_truthy(xaTrmpIdxsP(tail(head(sm)), n)))) {
    return xaTrmpValidSmapsP(tail(sm), n);
  } else {
    return null;
  }
}

/** Tests whether every element is a fixnum index below `n`. */
export function xaTrmpIdxsP(xs: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((numberp(head(xs)) && (f64p(head(xs)) === null) && (head(xs) >= 0n) && (head(xs) < n))) {
    return xaTrmpIdxsP(tail(xs), n);
  } else {
    return null;
  }
}

/** Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`. */
export function xaTrmpValidAssocsP(as: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((pairp(as) === null)) {
    return null;
  } else if ((pairp(head(as)) &&
    al_truthy(xaProperListP(head(as))) &&
    al_equal(xaListLen(head(as)), 2n) &&
    al_truthy(xaTrMetaStrP(head(head(as)))) &&
    al_truthy(xaTrmpStrsP(nth(1n, head(as)))))) {
    return xaTrmpValidAssocsP(tail(as));
  } else {
    return null;
  }
}

/** Validates a `__xa_trait_meta2` record (mirrored by `xal-xif-valid-meta2-p` in the linker). */
export function xaTrmpValidTrait2P(m: unknown): unknown {
  return (
    al_truthy(xaProperListP(m))
      ? (
        al_truthy(xaStrIn(al_str(xaListLen(m)), "8", "9"))
          ? (
            al_truthy(xaTrefValidTraitSlotP(m))
              ? (
                al_truthy(xaTrmpMetaNameP(nth(1n, m)))
                  ? (
                    al_truthy(xaTrMetaStrP(nth(2n, m)))
                      ? (
                        pairp(nth(3n, m))
                          ? (
                            al_truthy(xaTrmpStrsP(nth(3n, m)))
                              ? (
                                al_truthy(xaTrmpFreshP(xaTrmpLowsOf(nth(3n, m), null), null))
                                  ? (
                                    pairp(nth(4n, m))
                                      ? (
                                        al_truthy(xaTrmpValidMethods2P(nth(4n, m)))
                                          ? (
                                            al_truthy(xaTrmpValidSmapsP(nth(5n, m), xaListLen(nth(3n, m))))
                                              ? (
                                                (xaTrmpSelfSuperP(nth(5n, m), nth(1n, m)) === null)
                                                  ? (al_truthy(xaTrmpValidAssocsP(nth(6n, m))) ? xaTrmpStrsP(nth(7n, m)) : null)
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

/**
 * A published template header's `:where` tail: the keyword is `:where` and at least one constraint follows,
 * each a proper list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (symbols and proper lists).
 */
export function xaTrmpTgxWhereP(kw: unknown, cs: unknown): unknown {
  return (
    al_equal(stringDowncase(al_str(kw)), ":where")
      ? (pairp(cs) ? xaTrmpTgxConsP(cs) : null)
      : null
  );
}

/** Each constraint of a published `:where` tail. */
export function xaTrmpTgxConsP(cs: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if ((pairp(cs) &&
    pairp(head(cs)) &&
    al_truthy(xaProperListP(head(cs))) &&
    symbolp(head(head(cs))) &&
    (!(head(head(cs)) === null)) &&
    pairp(tail(head(cs))) &&
    al_truthy(xaTrmpTgxTyxP([tail(head(cs))])))) {
    return xaTrmpTgxConsP(tail(cs));
  } else {
    return null;
  }
}

/**
 * Explicit-stack test that a list of type expressions holds only non-nil symbols, non-negative integers and
 * proper lists (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
 */
export function xaTrmpTgxTyxP(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((head(stk) === null)) {
    return xaTrmpTgxTyxP(tail(stk));
  } else if (symbolp(head(stk))) {
    return xaTrmpTgxTyxP(tail(stk));
  } else if ((numberp(head(stk)) && (f64p(head(stk)) === null) && (head(stk) >= 0n))) {
    return xaTrmpTgxTyxP(tail(stk));
  } else if ((pairp(head(stk)) && al_truthy(xaProperListP(head(stk))))) {
    return xaTrmpTgxTyxP(xaAppendFast(head(stk), tail(stk)));
  } else {
    return null;
  }
}

/** A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword. */
export function xaTrmpMetaNameP(s: unknown): unknown {
  return (
    al_truthy(xaTrMetaStrP(s))
      ? (
        al_bool((al_equal(al_at(s, 0n), 32n) === null)) &&
        al_bool((al_equal(al_at(s, 0n), 58n) === null))
      )
      : null
  );
}

/** Lowercase copies of a list of strings. */
export function xaTrmpLowsOf(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpLowsOf(tail(xs), cons(stringDowncase(head(xs)), acc));
  }
}

/** Tests whether a supertrait slot names the trait itself. */
export function xaTrmpSelfSuperP(sm: unknown, tlow: unknown): unknown {
  if ((pairp(sm) === null)) {
    return null;
  } else if (al_equal(stringDowncase(head(head(sm))), stringDowncase(tlow))) {
    return true;
  } else {
    return xaTrmpSelfSuperP(tail(sm), tlow);
  }
}

/** Tests whether every declared impl variable occurs in the published patterns. */
export function xaTrmpIvarsUsedP(ivs: unknown, pats: unknown): unknown {
  if ((ivs === null)) {
    return true;
  } else if (al_truthy(xaTrmpTyMentionsP([pats], head(ivs)))) {
    return xaTrmpIvarsUsedP(tail(ivs), pats);
  } else {
    return null;
  }
}

/** Validates one published pattern against the impl's variable names (each variable at most once overall). */
export function xaTrmpValidPatsP(ps: unknown, ivs: unknown, seen: unknown, anchored: unknown): unknown {
  if ((ps === null)) {
    return (al_truthy(anchored) ? anchored : al_bool((ivs === null)));
  } else if ((pairp(ps) === null)) {
    return null;
  } else if (al_truthy(xaTrMetaStrP(head(ps)))) {
    return xaTrmpValidPatsP(tail(ps), ivs, seen, true);
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    const v = stringDowncase(al_str(head(ps)));
    return (
      al_truthy(xaStrInListP(v, ivs))
        ? (
          (xaSbHasP(v, seen) === null)
            ? xaTrmpValidPatsP(tail(ps), ivs, xaAvlPut(v, true, seen), anchored)
            : null
        )
        : null
    );
  } else if ((pairp(head(ps)) &&
    al_truthy(xaProperListP(head(ps))) &&
    symbolp(head(head(ps))) &&
    pairp(tail(head(ps))))) {
    const vs = xaTrLows(tail(head(ps)), null);
    return (
      al_equal(xaListLen(vs), xaListLen(tail(head(ps))))
        ? (
          al_truthy(xaTrmpAllInP(vs, ivs))
            ? (
              al_truthy(xaTrmpFreshP(vs, seen))
                ? xaTrmpValidPatsP(tail(ps), ivs, xaStrListToAvl(vs, seen), true)
                : null
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Tests whether no name of a list is in `seen` and none repeats. */
export function xaTrmpFreshP(vs: unknown, seen: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(head(vs), seen))) {
    return null;
  } else {
    return xaTrmpFreshP(tail(vs), xaAvlPut(head(vs), true, seen));
  }
}

/**
 * Validates a `__xa_impl_meta2` record: arity-free patterns that are linear and anchored, method pairs,
 * variable constraint lists and binding pairs.
 */
export function xaTrmpValidImpl2P(m: unknown): unknown {
  return (
    al_truthy(xaProperListP(m))
      ? (
        al_truthy(xaStrIn(al_str(xaListLen(m)), "6", "7"))
          ? (
            al_truthy(xaTrmpMetaNameP(nth(1n, m)))
              ? (
                pairp(nth(2n, m))
                  ? (
                    al_truthy(xaProperListP(nth(2n, m)))
                      ? (
                        al_truthy(xaProperListP(nth(4n, m)))
                          ? (
                            al_truthy(xaTrmpValidIvarsP(nth(4n, m)))
                              ? (
                                al_truthy(xaTrefIvarsCleanP(nth(4n, m)))
                                  ? (
                                    al_truthy(xaTrefValidImplSlotP(m, xaTrmpIvarNames(nth(4n, m), null)))
                                      ? (
                                        al_truthy(xaTrmpValidPatsP(nth(2n, m), xaTrmpIvarNames(nth(4n, m), null), null, null))
                                          ? (
                                            al_truthy(xaTrmpIvarsUsedP(xaTrmpIvarNames(nth(4n, m), null), nth(2n, m)))
                                              ? (
                                                al_truthy(xaProperListP(nth(3n, m)))
                                                  ? (al_truthy(xaTrValidImplMethodsP(nth(3n, m))) ? xaTrmpValidBindsP(nth(5n, m)) : null)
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

/** Validates `(("<var>" "<trait>" ...) ...)`. */
export function xaTrmpValidIvarsP(es: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((pairp(head(es)) && al_truthy(xaTrmpStrsP(head(es))))) {
    return xaTrmpValidIvarsP(tail(es));
  } else {
    return null;
  }
}

/** Variable names of a validated variable list. */
export function xaTrmpIvarNames(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaTrmpIvarNames(tail(es), cons(stringDowncase(head(head(es))), acc));
  }
}

/** Validates `(("<assoc>" <type>) ...)`. */
export function xaTrmpValidBindsP(bs: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if ((pairp(bs) === null)) {
    return null;
  } else if ((pairp(head(bs)) &&
    al_truthy(xaProperListP(head(bs))) &&
    al_equal(xaListLen(head(bs)), 2n) &&
    al_truthy(xaTrMetaStrP(head(head(bs)))) &&
    (!(nth(1n, head(bs)) === null)))) {
    return xaTrmpValidBindsP(tail(bs));
  } else {
    return null;
  }
}

/** Tests whether an interface record is a well-formed meta2 record or an accepted XIF1 feature marker. */
export function xaTrmpValidMetaP(m: unknown): unknown {
  const h = stringDowncase(al_str(head(m)));
  if (al_equal(h, "__xa_trait_meta2")) {
    return xaTrmpValidTrait2P(m);
  } else if (al_equal(h, "__xa_impl_meta2")) {
    return xaTrmpValidImpl2P(m);
  } else if (al_equal(h, "__xa_xif_feat")) {
    return (
      al_truthy(xaProperListP(m))
        ? (al_equal(xaListLen(m), 2n) ? xaStrIn(nth(1n, m), "t15", "t18", "t21") : null)
        : null
    );
  } else {
    return null;
  }
}

/**
 * Orders interface records so every trait record (and every other declaration) is seeded before any impl
 * record, whichever unit's records came first: an impl is registered against its trait's record.
 */
export function xaTrmpImplsLast(forms: unknown, pre: unknown, post: unknown): unknown {
  if ((forms === null)) {
    return xaAppendFast(reverse(pre), reverse(post));
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(forms)))), "__xa_impl_meta", "__xa_impl_meta2")))) {
    return xaTrmpImplsLast(tail(forms), pre, cons(head(forms), post));
  } else {
    return xaTrmpImplsLast(tail(forms), cons(head(forms), pre), post);
  }
}

/**
 * Tests whether an impl form is lowered for the interface the Wave-T15 way: several target positions or an
 * associated type binding (a single-position impl without one keeps the Wave-T11 path byte for byte).
 */
export function xaTrmpIfaceMpImplP(f: unknown): unknown {
  const h = xaTrmpImplHdr(f);
  return (
    pairp(h)
      ? (
        pairp(tail(h))
          ? (
            pairp(tail(tail(h)))
              ? true
              : xaTrmpHasAssocP((al_truthy(xaTrmpPimplFormP(f)) ? tail(tail(tail(f))) : tail(tail(f))))
          )
          : null
      )
      : null
  );
}

/**
 * Interface lowering of a Wave-T15 impl: a concrete impl's methods become `def`s of their shared-contract helper
 * names (the `S` stubs siblings link against); a parameterized impl publishes no callable helper.
 */
export function xaTrmpIfaceLowerImpl(f: unknown): unknown {
  const h = xaTrmpImplHdr(f);
  const tlow = (symbolp(head(h)) ? stringDowncase(al_str(head(h))) : null);
  const comp = ((tlow === null) ? null : xaTrmpTupleComp(tail(h), null));
  if (((comp === null) || al_truthy(xaTrmpPimplFormP(f)))) {
    return null;
  } else {
    return xaTrmpIfaceLowerMs(tail(tail(f)), tlow, comp, null);
  }
}

/** Rewrites each method definition of a concrete Wave-T15 impl to its helper name, skipping `(:type ...)` entries. */
export function xaTrmpIfaceLowerMs(ds: unknown, tlow: unknown, comp: unknown, acc: unknown): unknown {
  if ((pairp(ds) === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const nm = (
      (pairp(d) &&
        symbolp(head(d)) &&
        al_truthy(xaProperListP(d)) &&
        pairp(tail(d)) &&
        pairp(tail(tail(d))) &&
        al_truthy(xaTrmDefHeadP(stringDowncase(al_str(head(d))))))
        ? xaDefHdrName(nth(1n, d))
        : null
    );
    return xaTrmpIfaceLowerMs(tail(ds), tlow, comp, (
      (nm === null)
        ? acc
        : cons(
          cons(
            head(d),
            cons(
              stringToSymbol(xaTrImplNameC(tlow, comp, xaTrBaseName(stringDowncase(al_str(nm))))),
              tail(tail(d))
            )
          ),
          acc
        )
    ));
  }
}

/** Interface triggers of an impl's other target positions (the Wave-T11 path names only the first). */
export function xaTrmpIfaceImplTrigs(f: unknown, acc: unknown): unknown {
  const h = xaTrmpImplHdr(f);
  if ((pairp(h) && pairp(tail(h)))) {
    return xaTrmpTrigHeads(tail(tail(h)), acc);
  } else {
    return acc;
  }
}

/** Lowercase head names of a list of target types. */
export function xaTrmpTrigHeads(tys: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return acc;
  } else {
    const hd = xaTrTyHead(head(tys));
    return xaTrmpTrigHeads(tail(tys), ((hd === null) ? acc : cons(hd, acc)));
  }
}

/** 28-bit FNV-1a style hash of a string's bytes from `h`, kept in fixnum range on every target. */
export function xaTrmpFnv(s: unknown, i: unknown, n: unknown, h: unknown): unknown {
  if ((i >= n)) {
    return h;
  } else {
    return xaTrmpFnv(s, (i + 1n), n, al_mod(((h ^ al_at(s, i)) * 16777619n), 268435399n));
  }
}

/**
 * Generated-body identity of one compiled function: two independent hashes of its normalized definition record,
 * combined into one 56-bit value (never zero).
 */
export function xaTrmpGenIdent(txt: unknown): unknown {
  const n = al_len(txt);
  return ((xaTrmpFnv(txt, 0n, n, 2166136261n) * 268435456n) ^ xaTrmpFnv(txt, 0n, n, 84696351n));
}

/**
 * `CAP_EXPORT __xat_gid:<fn> <identity>` object lines for every compiler-generated (`__xat_`) function of a unit:
 * the generated-body identity the linker requires to agree before it folds two units' definitions of one
 * generated symbol (carried in the CAP_EXPORT table under a name no function can take). `gctx` is the identity
 * context of `xa-trxu-gid-ctx`, which gives the members of a recursive generated group their group identity.
 */
export function xaTrmpFmtGenIdents(names: unknown, funs: unknown, gctx: unknown, objid: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    const low = stringDowncase(nm);
    const hit = ((stringFind(low, "__xat_", 0n) >= 0n) ? xaSbGet(nm, funs) : null);
    return xaTrmpFmtGenIdents(tail(names), funs, gctx, objid, (
      (hit === null)
        ? acc
        : cons(
          xaCat5(
            "CAP_EXPORT ",
            xaXaoEsc(("__xat_gid:" + low)),
            " ",
            al_str(xaTrxuGid(nm, hit, gctx, objid)),
            "\n"
          ),
          acc
        )
    ));
  }
}

/**
 * Identity of one generated function: its arity, parameters and body, then its declared parameter and return
 * types (the instance signature, which drives its runtime guards), with the unit's own prefix removed.
 */
export function xaTrmpGidOf(nm: unknown, hit: unknown, sigs: unknown, objid: unknown): unknown {
  const sh = ((sigs === null) ? null : xaSbGet(nm, sigs));
  const txt = (formatSexp(xaTrmpFnBodyRec(hit)) + (" |sig " + ((sh === null) ? "-" : formatSexp(tail(sh)))));
  return (1n | xaTrmpGenIdent(xaTrmpUnprefix(txt, objid, 0n, "")));
}

/** True for the head of a trait-system interface record a sibling interface may carry (Wave-T11 and Wave-T15). */
export function xaTrmpTraitMetaHeadP(mh: unknown): unknown {
  return xaStrIn(
    mh,
    "__xa_trait_meta",
    "__xa_impl_meta",
    "__xa_trait_meta2",
    "__xa_impl_meta2",
    "__xa_xif_feat"
  );
}

/** XAO1 CAP_EXPORT lines of a unit's public functions followed by its generated-body identities. */
export function xaTrmpFmtCapGid(pubs: unknown, mod: unknown, objid: unknown, acc: unknown): unknown {
  return xaTrmpFmtGenIdents(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), xaTrxuGidCtx(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), xaTrmpGidSigs(mod), objid), objid, xaXaoFmtCapExports(pubs, mod, acc));
}

/** Function signature table of a unit (`xa-cmod-typtbl`), whose parameter and return types join each identity. */
export function xaTrmpGidSigs(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  if (pairp(tt)) {
    return head(tt);
  } else {
    return null;
  }
}

/** XAO7 CAP_EXPORT map of a unit: its public functions' capability masks plus its generated-body identities. */
export function xaTrmpCexpGid(pubs: unknown, mod: unknown, objid: unknown): unknown {
  return xaTrmpGenIdentPut(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), xaTrxuGidCtx(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), xaTrmpGidSigs(mod), objid), objid, xaXao6CollectCexp(pubs, mod, new Map()));
}

/**
 * Puts the generated-body identity of every compiler-generated (`__xat_`) function of a unit into an XAO7
 * CAP_EXPORT map under `__xat_gid:<fn>` (the binary-object twin of `xa-trmp-fmt-gen-idents`).
 */
export function xaTrmpGenIdentPut(names: unknown, funs: unknown, gctx: unknown, objid: unknown, mp: unknown): unknown {
  if ((names === null)) {
    return mp;
  } else {
    const nm = head(names);
    const low = stringDowncase(nm);
    const hit = ((stringFind(low, "__xat_", 0n) >= 0n) ? xaSbGet(nm, funs) : null);
    return xaTrmpGenIdentPut(tail(names), funs, gctx, objid, ((hit === null) ? mp : mapPut(mp, ("__xat_gid:" + low), xaTrxuGid(nm, hit, gctx, objid))));
  }
}

/**
 * The part of a compiled function record that describes the function itself: its arity, parameters and body,
 * without the unit-local function index that leads the record.
 */
export function xaTrmpFnBodyRec(hit: unknown): unknown {
  const r = tail(hit);
  if (pairp(r)) {
    return tail(r);
  } else {
    return r;
  }
}

/**
 * The definition text with every occurrence of the unit's own object id (the prefix of its unit-local symbols)
 * removed, so the identity of one generated body is the same in every unit that generates it.
 */
export function xaTrmpUnprefix(s: unknown, pfx: unknown, i: unknown, acc: unknown): unknown {
  const j = (al_equal(al_len(pfx), 0n) ? -1n : stringFind(s, pfx, i));
  if ((j < 0n)) {
    return (acc + al_sub(s, i, al_len(s)));
  } else {
    return xaTrmpUnprefix(s, pfx, (j + al_len(pfx)), (acc + al_sub(s, i, j)));
  }
}

