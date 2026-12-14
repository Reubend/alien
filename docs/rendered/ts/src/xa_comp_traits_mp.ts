// [Alien pure view (ts) | 234 fns, 0 structs | 0 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}

/** Work budget shared by projection normalization, bound checking and parameterized-impl search per resolution. */
export function xaTrmpBudget(): unknown {
  return 4096n;
}

/** Every type parameter of a trait record, in declaration order (a Wave-T11 record carries only the first). */
export function xaTrmpTrecTps(trec: unknown): unknown {
  const tps = xaNthSafe(4n, trec);
  if (pairp(tps)) {
    return tps;
  } else {
    return [nth(1n, trec)];
  }
}

/** Number of type parameters of a trait record. */
export function xaTrmpTrecN(trec: unknown): unknown {
  return xaListLen(xaTrmpTrecTps(trec));
}

/** Supertraits of a trait record as `(super-low index ...)` entries; a Wave-T11 record maps its identity supers. */
export function xaTrmpTrecSmaps(trec: unknown): unknown {
  const sm = xaNthSafe(5n, trec);
  if (pairp(sm)) {
    return sm;
  } else {
    return xaTrmpIdentSmaps(xaNthSafe(3n, trec), null);
  }
}

/** Identity index maps `(s 0)` of the Wave-T11 supertrait names of a single-parameter trait. */
export function xaTrmpIdentSmaps(ss: unknown, acc: unknown): unknown {
  if ((pairp(ss) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpIdentSmaps(tail(ss), cons([head(ss), 0n], acc));
  }
}

/** Associated type declarations of a trait record, `((name-low disp (bound-low ...)) ...)`. */
export function xaTrmpTrecAssocs(trec: unknown): unknown {
  return xaNthSafe(6n, trec);
}

/** Trait record of a lowercase trait name, or nil. */
export function xaTrmpTrec(tlow: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("t:" + tlow), ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** Tests whether a trait takes the Wave-T15 path: several parameters, associated types or index-mapped supers. */
export function xaTrmpMpTrecP(trec: unknown): unknown {
  return pairp(xaNthSafe(4n, trec));
}

/** Tests whether a datum is a keyword symbol such as `:type` or `:where`. */
export function xaTrmpKwP(x: unknown): unknown {
  return (
    symbolp(x) &&
    (
      al_bool((!(x === null))) &&
      (al_bool((al_len(al_str(x)) > 1n)) && al_equal(al_at(al_str(x), 0n), 58n))
    )
  );
}

/** Tests whether a datum is the `:type` keyword that heads an associated type entry. */
export function xaTrmpTypeKwP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":type")));
}

/** Tests whether a trait or impl body entry is an associated type entry `(:type ...)`. */
export function xaTrmpAssocEntryP(e: unknown): unknown {
  return (pairp(e) ? xaTrmpTypeKwP(head(e)) : null);
}

/** Position of a string in a list, or -1. */
export function xaTrmpIndexOf(s: unknown, xs: unknown, i: unknown): unknown {
  if ((pairp(xs) === null)) {
    return -1n;
  } else if (al_equal(s, head(xs))) {
    return i;
  } else {
    return xaTrmpIndexOf(s, tail(xs), (i + 1n));
  }
}

/** Elements of `xs` at each index of `is`, in index order (nil for an out-of-range index). */
export function xaTrmpPick(xs: unknown, is: unknown, acc: unknown): unknown {
  if ((pairp(is) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpPick(xs, tail(is), cons(xaNthSafe(head(is), xs), acc));
  }
}

/** AVL substitution binding each name of `ns` to the element of `tys` in the same position. */
export function xaTrmpZipAvl(ns: unknown, tys: unknown, acc: unknown): unknown {
  if (((pairp(ns) === null) || (pairp(tys) === null))) {
    return acc;
  } else {
    return xaTrmpZipAvl(tail(ns), tail(tys), xaAvlPut(head(ns), head(tys), acc));
  }
}

/** Joins a list of strings with a separator. */
export function xaTrmpJoin(xs: unknown, sep: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return acc;
  } else if (al_equal(acc, "")) {
    return xaTrmpJoin(tail(xs), sep, head(xs));
  } else {
    return xaTrmpJoin(tail(xs), sep, (acc + (sep + head(xs))));
  }
}

/** Display form of a type tuple in diagnostics: `(i64 str)`. */
export function xaTrmpTupleShow(tys: unknown): unknown {
  return formatSexp(tys);
}

/**
 * Canonical identity of a concrete type tuple: the Wave-T11 identity for one position, else the printed list
 * of the per-position structural keys (printing is injective under the One Reader rule).
 */
export function xaTrmpTupleIdent(tys: unknown): unknown {
  if ((tail(tys) === null)) {
    return xaTrTyIdent(head(tys));
  } else {
    return formatSexp(xaTrmpKeys(tys, null));
  }
}

/** Structural keys of every type of a list. */
export function xaTrmpKeys(tys: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpKeys(tail(tys), cons(xaTrTyKey(head(tys)), acc));
  }
}

/** Mangled component of a type tuple: per-position components joined by `__`, or nil when one has none. */
export function xaTrmpTupleComp(tys: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return acc;
  } else {
    const c = xaTrTyComp(head(tys));
    if ((c === null)) {
      return null;
    } else if ((acc === null)) {
      return xaTrmpTupleComp(tail(tys), c);
    } else {
      return xaTrmpTupleComp(tail(tys), (acc + ("__" + c)));
    }
  }
}

/** Validates the type parameter list of a multi-parameter trait header into lowercase names. */
export function xaTrmpChkTparams(xs: unknown, disp: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    throw new Error(("Trait error: malformed header of trait " + disp));
  } else {
    const p = head(xs);
    const raw = ((symbolp(p) && (!(p === null))) ? al_str(p) : "");
    const low = stringDowncase(raw);
    if (al_truthy(xaTrmpKwP(p))) {
      throw new Error(("Type error: keyword " + (raw + " is not a type parameter")));
    } else if (al_truthy(xaSymBangP(p))) {
      throw new Error(("Trait error: invalid effect parameter " + (raw + (" in the header of trait " + disp))));
    } else if ((al_equal(raw, "") ||
      al_truthy(xaPrimTypeNameP(low)) ||
      (stringFind(raw, "/", 0n) >= 0n) ||
      al_equal(al_at(raw, 0n), 32n))) {
      throw new Error(("Trait error: invalid type parameter " + ((al_equal(raw, "") ? formatSexp(p) : raw) + (" in trait " + disp))));
    } else if (al_truthy(xaSbHasP(low, seen))) {
      throw new Error(("Trait error: trait " + (disp + (" declares type parameter " + (raw + " twice")))));
    } else {
      return xaTrmpChkTparams(tail(xs), disp, xaAvlPut(low, true, seen), cons(low, acc));
    }
  }
}

/**
 * Tests whether a trait declaration needs the Wave-T15 path: several header parameters, an associated type entry,
 * or a supertrait applied to anything but the trait's single parameter.
 */
export function xaTrmpTraitFormP(f: unknown): unknown {
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  return (
    pairp(hdr)
      ? (
        al_truthy(xaProperListP(hdr))
          ? (
            pairp(tail(hdr))
              ? (
                pairp(tail(tail(hdr)))
                  ? true
                  : al_or(
                    xaTrmpKwP(nth(1n, hdr)),
                    () => al_or(
                      xaDeclNameBadP(head(hdr)),
                      () => al_or(
                        xaDeclNameBadP(nth(1n, hdr)),
                        () => al_or(xaTrmpHasAssocP(tail(tail(f))), () => xaTrmpNonidentSuperP(tail(tail(f)), nth(1n, hdr)))
                      )
                    )
                  )
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Tests whether a trait body declares an associated type. */
export function xaTrmpHasAssocP(xs: unknown): unknown {
  if ((pairp(xs) === null)) {
    return null;
  } else if (al_truthy(xaTrmpAssocEntryP(head(xs)))) {
    return true;
  } else {
    return xaTrmpHasAssocP(tail(xs));
  }
}

/** Tests whether a `:super` clause applies a supertrait to anything other than the single parameter `tp`. */
export function xaTrmpNonidentSuperP(xs: unknown, tp: unknown): unknown {
  if (((
    pairp(xs)
      ? (al_truthy(xaTrSuperKwP(head(xs))) ? (pairp(tail(xs)) && pairp(nth(1n, xs))) : null)
      : null
  ) === null)) {
    return null;
  } else {
    const spec = nth(1n, xs);
    return xaTrmpNonidentLoop((symbolp(head(spec)) ? [spec] : spec), tp);
  }
}

/**
 * Scans supertrait entries for one that is not a single-argument `(Super x)` (the Wave-T11 path validates those,
 * with its own diagnostics, when the declaring trait has one parameter).
 */
export function xaTrmpNonidentLoop(es: unknown, tp: unknown): unknown {
  if ((pairp(es) === null)) {
    return null;
  } else if ((pairp(head(es)) && pairp(tail(head(es))) && (tail(tail(head(es))) === null))) {
    return xaTrmpNonidentLoop(tail(es), tp);
  } else {
    return true;
  }
}

/**
 * Validates one `(Super tpi ... [E ...])` supertrait entry of a Wave-T15 trait into `(super-low index ...)`: the
 * supertrait must be declared, applied at its own arity, to parameters of the declaring trait (trailing effect
 * arguments, Wave-T18 rule 15, are validated and recorded by `xa-tref-super-effs`).
 */
export function xaTrmpSuperEntry(e: unknown, disp: unknown, low: unknown, tps: unknown, ctx: unknown): unknown {
  const _sh = (
    (pairp(e) &&
      al_truthy(xaProperListP(e)) &&
      symbolp(head(e)) &&
      (!(head(e) === null)) &&
      pairp(tail(e)))
      ? true
      : (() => { throw new Error(("Trait error: trait " + (disp + " has a malformed :super clause"))); })()
  );
  const sdisp = al_str(head(e));
  const slow = stringDowncase(sdisp);
  const _self = (
    al_equal(slow, low)
      ? (() => { throw new Error(("Trait error: trait " + (disp + " is its own supertrait"))); })()
      : true
  );
  const srec = xaTrmpTrec(slow, ctx);
  const prov = ((srec === null) ? xaSbHasP(" ?iface", ctx) : null);
  const _k = (
    ((srec === null) && (prov === null))
      ? (() => { throw new Error(("Trait error: unknown supertrait " + (sdisp + (" of trait " + disp)))); })()
      : true
  );
  const targs = tail(xaTrefStripApp(e));
  const _ar = (al_truthy(prov) ? true : xaTrmpChkArity(sdisp, xaTrmpTrecN(srec), xaListLen(targs)));
  const idx = xaTrmpSuperIdxs(targs, tps, sdisp, disp, null);
  const _cy = (
    al_truthy(xaTrEffMemberP(low, xaTrmpSuperNamesClose([slow], ctx)))
      ? (() => { throw new Error(("Trait error: supertrait cycle between " + (disp + (" and " + sdisp)))); })()
      : true
  );
  return cons(slow, idx);
}

/** Fails with the Section 2.9 arity diagnostic unless a trait application has the trait's own arity. */
export function xaTrmpChkArity(tdisp: unknown, want: unknown, got: unknown): unknown {
  if (al_equal(want, got)) {
    return true;
  } else {
    throw new Error(("Type error: trait " + (tdisp + (" expects " + (al_str(want) + ((al_equal(want, 1n) ? " type argument, got " : " type arguments, got ") + al_str(got)))))));
  }
}

/** Indices into the declaring trait's parameters of every argument of a supertrait entry. */
export function xaTrmpSuperIdxs(xs: unknown, tps: unknown, sdisp: unknown, disp: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    const a = head(xs);
    const i = (symbolp(a) ? xaTrmpIndexOf(stringDowncase(al_str(a)), tps, 0n) : -1n);
    if ((i < 0n)) {
      throw new Error(("Trait error: supertrait " + (sdisp + (" of trait " + (disp + (" must be applied to type parameters of " + disp))))));
    } else {
      return xaTrmpSuperIdxs(tail(xs), tps, sdisp, disp, cons(i, acc));
    }
  }
}

/** Transitive supertrait names of a work list (each visited once, the walk bounded), over index-mapped records. */
export function xaTrmpSuperNamesClose(work: unknown, ctx: unknown): unknown {
  return xaTrmpSncLoop(work, ctx, null, null, 0n);
}

/** Breadth-first walk of `xa-trmp-super-names-close`. */
export function xaTrmpSncLoop(work: unknown, ctx: unknown, seen: unknown, acc: unknown, n: unknown): unknown {
  if (((pairp(work) === null) || (n > xaTrSuperCap()))) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(head(work), seen))) {
    return xaTrmpSncLoop(tail(work), ctx, seen, acc, (n + 1n));
  } else {
    const r = xaTrmpTrec(head(work), ctx);
    return xaTrmpSncLoop(xaAppendFast(tail(work), ((r === null) ? null : xaTrmpSmapNames(xaTrmpTrecSmaps(r), null))), ctx, xaAvlPut(head(work), true, seen), cons(head(work), acc), (n + 1n));
  }
}

/** Supertrait names of a list of index-mapped entries. */
export function xaTrmpSmapNames(sm: unknown, acc: unknown): unknown {
  if ((pairp(sm) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpSmapNames(tail(sm), cons(head(head(sm)), acc));
  }
}

/** Validates every supertrait entry of a Wave-T15 trait, dropping an exact repeat. */
export function xaTrmpSuperEntries(es: unknown, disp: unknown, low: unknown, tps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(es) === null)) {
    return reverse(acc);
  } else {
    const e = xaTrmpSuperEntry(head(es), disp, low, tps, ctx);
    return xaTrmpSuperEntries(tail(es), disp, low, tps, ctx, (al_truthy(xaTrmpEntryMemberP(e, acc)) ? acc : cons(e, acc)));
  }
}

/** Tests whether an index-mapped supertrait entry is already in a list. */
export function xaTrmpEntryMemberP(e: unknown, es: unknown): unknown {
  if ((pairp(es) === null)) {
    return null;
  } else if (al_equal(formatSexp(e), formatSexp(head(es)))) {
    return true;
  } else {
    return xaTrmpEntryMemberP(e, tail(es));
  }
}

/** Wave-T11 identity supertrait names of a single-parameter trait: entries applying a unary super to index 0. */
export function xaTrmpIdentNames(sm: unknown, n: unknown, acc: unknown): unknown {
  if (((pairp(sm) === null) || (n > 1n))) {
    return reverse(acc);
  } else if ((al_equal(xaListLen(head(sm)), 2n) && al_equal(nth(1n, head(sm)), 0n))) {
    return xaTrmpIdentNames(tail(sm), n, cons(head(head(sm)), acc));
  } else {
    return xaTrmpIdentNames(tail(sm), n, acc);
  }
}

/** Splits a trait body into `(assoc-entries . method-entries)`, keeping source order inside each. */
export function xaTrmpSplitAssocs(xs: unknown, as: unknown, ms: unknown): unknown {
  if ((pairp(xs) === null)) {
    return cons(reverse(as), reverse(ms));
  } else if (al_truthy(xaTrmpAssocEntryP(head(xs)))) {
    return xaTrmpSplitAssocs(tail(xs), cons(head(xs), as), ms);
  } else {
    return xaTrmpSplitAssocs(tail(xs), as, cons(head(xs), ms));
  }
}

/**
 * Validates the Wave-T15 trait form `(trait (T a b ...) [:super ...] [(:type A ...)] method ...)` into the trait
 * table, with its methods (`m:`) and associated type names (`at:`) in the program-wide member namespace.
 */
export function xaTrmpAddTrait(f: unknown, ctx: unknown): unknown {
  const hdr = nth(1n, f);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      pairp(hdr) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)) &&
      (!(head(hdr) === null)))
      ? true
      : (() => { throw new Error("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)"); })()
  );
  const disp = al_str(head(hdr));
  const low = stringDowncase(disp);
  const _sp = xaRecChkDeclName(disp);
  const _nmok = (
    (al_truthy(xaBuiltinTypeNameP(xaTrBaseName(low))) ||
      (xaTrQualNameOkP(low) === null) ||
      al_truthy(xaDeclNameBadP(head(hdr))))
      ? (() => { throw new Error(("Trait error: invalid trait name " + disp)); })()
      : true
  );
  const eps = xaTrefHdrEps(tail(hdr), disp, null, null);
  const thdr = xaTrefHdrTypes(tail(hdr), null);
  const _np = (
    pairp(thdr)
      ? true
      : (() => { throw new Error(("Trait error: trait " + (disp + " expects at least 1 type parameter"))); })()
  );
  const tps = xaTrmpChkTparams(thdr, disp, null, null);
  const _dup = (
    al_truthy(xaSbHasP(("t:" + low), ctx))
      ? (() => { throw new Error(("Trait error: duplicate trait " + disp)); })()
      : true
  );
  const sp = xaTrSplitSuper(tail(tail(f)), disp);
  const smaps = xaTrmpSuperEntries(head(sp), disp, low, tps, ctx, null);
  const sa = xaTrmpSplitAssocs(tail(sp), null, null);
  const assocs = xaTratParseDecls(head(sa), disp, low, tps, ctx, null, null);
  const ms = tail(sa);
  const _m0 = (
    pairp(ms)
      ? true
      : (() => { throw new Error(("Trait error: trait " + (disp + " declares no methods"))); })()
  );
  const ms2 = xaTratExpandBareMs(ms, assocs, tps, null);
  const tp1 = ((tail(tps) === null) ? head(tps) : null);
  const actx = xaTratAddNames(assocs, low, ctx);
  const recs0 = xaTrExpRecs(xaTrParseMethods(ms2, disp, tp1, actx, null, null), tps, actx, null);
  const recs = xaTrmpMethodDets(recs0, tps, disp, actx, null);
  const _mm = xaTrChkMethodMods(recs, xaTrNameMod(low), disp);
  const eff = xaTrefWithSuperEffs(
    xaTrefChkTrait(recs, eps, disp),
    xaTrefSuperEffs(head(sp), eps, disp, ctx, null)
  );
  const rec = xaTrefTrecWithEff(
    [disp, head(tps), recs, xaTrmpIdentNames(smaps, xaListLen(tps), null), tps, smaps, assocs],
    eff
  );
  const ctx1 = xaAvlPut(("t:" + low), rec, actx);
  return xaTrAddMethods(recs, low, ctx1);
}

/**
 * Determinacy and mention check of each method of a Wave-T15 trait: every trait parameter must occur in a
 * parameter type or the return type outside projection arguments. Slot 5 becomes the first-parameter dispatch
 * index of the first trait parameter (-1 when none) and slot 8 the record `((tp . arg-index-or-nil) ...)`.
 */
export function xaTrmpMethodDets(recs: unknown, tps: unknown, disp: unknown, ctx: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    const dets = xaTrmpDetsOf(tps, nth(2n, r), nth(3n, r), nth(1n, r), disp, ctx, null);
    const single = al_bool((tail(tps) === null));
    const idx = (al_truthy(single) ? nth(5n, r) : xaTrDispIdx(nth(2n, r), head(tps), 0n));
    return xaTrmpMethodDets(tail(recs), tps, disp, ctx, cons(
      [
        nth(0n, r),
        nth(1n, r),
        nth(2n, r),
        nth(3n, r),
        nth(4n, r),
        idx,
        xaNthSafe(6n, r),
        xaNthSafe(7n, r),
        dets
      ],
      acc
    ));
  }
}

/**
 * Determinacy entries of one method: the first parameter whose type mentions each trait parameter, nil when only
 * the return type mentions it, and the Section 2.9 diagnostic when neither does.
 */
export function xaTrmpDetsOf(tps: unknown, ps: unknown, ret: unknown, mdisp: unknown, disp: unknown, ctx: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    const tp = head(tps);
    const i = xaTrmpParamMention(ps, tp, 0n, ctx);
    const _m = (
      ((i >= 0n) || al_truthy(xaTrmpMentionsP(ret, tp, ctx)))
        ? true
        : (() => { throw new Error(("Trait error: method " + (mdisp + (" of trait " + (disp + (" does not mention type parameter " + tp)))))); })()
    );
    return xaTrmpDetsOf(tail(tps), ps, ret, mdisp, disp, ctx, cons(cons(tp, ((i >= 0n) ? i : null)), acc));
  }
}

/** Index of the first `(name . type)` parameter whose type mentions `tp` outside projections, or -1. */
export function xaTrmpParamMention(ps: unknown, tp: unknown, i: unknown, ctx: unknown): unknown {
  if ((pairp(ps) === null)) {
    return -1n;
  } else if (al_truthy(xaTrmpMentionsP(tail(head(ps)), tp, ctx))) {
    return i;
  } else {
    return xaTrmpParamMention(tail(ps), tp, (i + 1n), ctx);
  }
}

/** Tests whether a type expression mentions the type variable `tp` outside the arguments of a projection. */
export function xaTrmpMentionsP(ty: unknown, tp: unknown, ctx: unknown): unknown {
  return xaTrmpMentionsLoop([ty], tp, ctx);
}

/** Explicit-stack walk of `xa-trmp-mentions-p`. */
export function xaTrmpMentionsLoop(stk: unknown, tp: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaTrmpMentionsLoop(rem, tp, ctx);
    } else if (symbolp(x)) {
      if (al_equal(stringDowncase(al_str(x)), tp)) {
        return true;
      } else {
        return xaTrmpMentionsLoop(rem, tp, ctx);
      }
    } else if ((pairp(x) && al_truthy(xaTratProjP(x, ctx)))) {
      return xaTrmpMentionsLoop(rem, tp, ctx);
    } else if (pairp(x)) {
      return xaTrmpMentionsLoop(cons(head(x), cons(tail(x), rem)), tp, ctx);
    } else {
      return xaTrmpMentionsLoop(rem, tp, ctx);
    }
  }
}

/**
 * Environment mode of `xa-tr-subst-tp` (a nil type parameter): with a `" ?bare"` entry the bare associated type
 * names of the map it holds are expanded, otherwise every trait parameter is substituted at once through the
 * AVL map `env`, which is how an impl of a multi-parameter trait instantiates its signatures and default bodies.
 */
export function xaTrmpSubstMode(ty: unknown, env: unknown): unknown {
  const h = xaAvlGet(" ?bare", env);
  const nm = xaAvlGet(" ?norm", env);
  if ((!(h === null))) {
    return xaTratBareTy(ty, tail(h));
  } else if ((nm === null)) {
    return xaTrSubstEnv(ty, env);
  } else {
    const n = tail(nm);
    return xaTratNormalize(xaTrSubstEnv(ty, env), nth(0n, n), [nth(1n, n), nth(2n, n), nth(3n, n)]);
  }
}

/**
 * Tests whether an `(impl X Y ...)` form is parameterized: `Y` is a proper list headed by a symbol that is no
 * definition keyword (`def`, `defun`, `def-`, `defun-local`, by base name) and no keyword such as `:type`. Every
 * reader of impl headers shares this rule, so `(impl (T i64) (def- m ...))` is a concrete impl everywhere.
 */
export function xaTrmpPimplFormP(f: unknown): unknown {
  return (
    pairp(tail(f))
      ? (
        pairp(tail(tail(f)))
          ? (
            pairp(nth(1n, f))
              ? (
                pairp(nth(2n, f))
                  ? (
                    al_truthy(xaProperListP(nth(2n, f)))
                      ? (
                        symbolp(head(nth(2n, f))) &&
                        (
                          al_bool((!(head(nth(2n, f)) === null))) &&
                          (
                            al_bool((xaTrmpKwP(head(nth(2n, f))) === null)) &&
                            al_bool((xaStrIn(
                              xaTrBaseName(stringDowncase(al_str(head(nth(2n, f))))),
                              "def",
                              "defun",
                              "def-",
                              "defun-local"
                            ) === null))
                          )
                        )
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

/** Trait application header of an impl form (`(Trait T ...)`), whichever of the two shapes it takes. */
export function xaTrmpImplHdr(f: unknown): unknown {
  if (al_truthy(xaTrmpPimplFormP(f))) {
    return xaTrefStripApp(nth(2n, f));
  } else if (pairp(tail(f))) {
    return xaTrefStripApp(nth(1n, f));
  } else {
    return null;
  }
}

/** Target types of an impl form, `(T1 ... Tn)`. */
export function xaTrmpImplTargets(f: unknown): unknown {
  const h = xaTrmpImplHdr(f);
  if (pairp(h)) {
    return tail(h);
  } else {
    return null;
  }
}

/**
 * Wave-T15 A+B: rejects an impl any of whose target positions is a structural record type, written directly or
 * through a type alias (impl variables shadow aliases of the same name). Records are not impl targets this wave.
 */
export function xaTrmpChkRecTargets(f: unknown, ctx: unknown): unknown {
  const ivs = (al_truthy(xaTrmpPimplFormP(f)) ? xaTrmpRecIvars(nth(1n, f), null) : null);
  return xaTrmpChkRecTargetsLoop(xaTrmpImplTargets(f), ivs, ctx);
}

/** Walks the target positions of `xa-trmp-chk-rec-targets`, expanding aliases before the record test. */
export function xaTrmpChkRecTargetsLoop(tys: unknown, ivs: unknown, ctx: unknown): unknown {
  if ((pairp(tys) === null)) {
    return true;
  } else if ((al_truthy(xaRecTypeP(head(tys))) ||
    (((symbolp(head(tys)) && (!(head(tys) === null))) ||
        (pairp(head(tys)) && al_truthy(xaProperListP(head(tys))) && symbolp(head(head(tys))))) &&
      al_truthy(xaRecTypeP(xaTrExpTy(head(tys), ivs, ctx)))))) {
    throw new Error("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
  } else {
    return xaTrmpChkRecTargetsLoop(tail(tys), ivs, ctx);
  }
}

/**
 * Lowercase names of a parameterized impl's variables, from `(a (b Trait ...) ...)`; malformed entries are skipped
 * here and reported by the impl's own validation.
 */
export function xaTrmpRecIvars(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaTrmpRecIvars(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  } else if ((pairp(head(xs)) && symbolp(head(head(xs))) && (!(head(head(xs)) === null)))) {
    return xaTrmpRecIvars(tail(xs), cons(stringDowncase(al_str(head(head(xs)))), acc));
  } else {
    return xaTrmpRecIvars(tail(xs), acc);
  }
}

/**
 * Tests whether an impl form takes the Wave-T15 lowering: its trait is a Wave-T15 trait, or its body binds an
 * associated type (rejected there when the trait declares none).
 */
export function xaTrmpImplFormP(f: unknown, ctx: unknown): unknown {
  const h = xaTrmpImplHdr(f);
  const trec = (
    (pairp(h) && symbolp(head(h)) && (!(head(h) === null)))
      ? xaTrmpTrec(stringDowncase(al_str(head(h))), ctx)
      : null
  );
  return al_or(
    (al_truthy(trec) ? xaTrmpMpTrecP(trec) : null),
    () => xaTrmpHasAssocP((al_truthy(xaTrmpPimplFormP(f)) ? tail(tail(tail(f))) : tail(tail(f))))
  );
}

/** Parses one target position of an impl into its pattern; `ivs` names the impl's own variables. */
export function xaTrmpParsePattern(ty: unknown, ivs: unknown, tdisp: unknown, tydisp: unknown, ctx: unknown): unknown {
  const nm = xaTrTyname(ty);
  if ((al_truthy(nm) && al_truthy(xaStrInListP(nm, ivs)))) {
    return [sym("v"), nm];
  } else if ((al_truthy(nm) && (al_truthy(xaTrPrimTypeP(nm)) || al_truthy(xaSbHasP(("ty:" + nm), ctx))))) {
    return [sym("c"), ty];
  } else if ((pairp(ty) &&
    al_truthy(xaProperListP(ty)) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    pairp(tail(ty)) &&
    pairp(ivs))) {
    const h = stringDowncase(al_str(head(ty)));
    const vs = xaTrLows(tail(ty), null);
    const _ok = (
      (al_equal(xaListLen(vs), xaListLen(tail(ty))) && al_truthy(xaTrmpAllInP(vs, ivs)))
        ? true
        : (() => { throw new Error(("Impl error: target " + (tydisp + (" of trait " + (tdisp + " must apply each constructor to distinct impl variables"))))); })()
    );
    const _ca = xaTrChkCtor(h, xaListLen(vs), tdisp, tydisp, ctx);
    return cons(sym("k"), cons(h, vs));
  } else {
    throw new Error(("Impl error: invalid target type " + (xaTrTyShow(ty) + (" for trait " + (tdisp + (
  pairp(ivs)
    ? ""
    : "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)"
))))));
  }
}

/** Tests whether every name of `xs` occurs in `ys`. */
export function xaTrmpAllInP(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaStrInListP(head(xs), ys))) {
    return xaTrmpAllInP(tail(xs), ys);
  } else {
    return null;
  }
}

/** Parses every target position of an impl into patterns. */
export function xaTrmpParsePatterns(tys: unknown, ivs: unknown, tdisp: unknown, tydisp: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpParsePatterns(tail(tys), ivs, tdisp, tydisp, ctx, cons(xaTrmpParsePattern(head(tys), ivs, tdisp, tydisp, ctx), acc));
  }
}

/** Impl variables a list of patterns mentions, in order and with repeats. */
export function xaTrmpPatternVars(pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return reverse(acc);
  } else if (al_eq(head(head(pats)), sym("v"))) {
    return xaTrmpPatternVars(tail(pats), cons(nth(1n, head(pats)), acc));
  } else if (al_eq(head(head(pats)), sym("k"))) {
    return xaTrmpPatternVars(tail(pats), xaTrRevOnto(reverse(tail(tail(head(pats)))), acc));
  } else {
    return xaTrmpPatternVars(tail(pats), acc);
  }
}

/** Linearity: no impl variable occurs twice across the target positions. */
export function xaTrmpChkLinear(vs: unknown, seen: unknown, tdisp: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(head(vs), seen))) {
    throw new Error(("Impl error: impl variable " + (head(vs) + (" occurs twice in the target of trait " + tdisp))));
  } else {
    return xaTrmpChkLinear(tail(vs), xaAvlPut(head(vs), true, seen), tdisp);
  }
}

/** Every declared impl variable must occur in the target, which is what binds it at an instance. */
export function xaTrmpChkUsed(ivs: unknown, vs: unknown, tdisp: unknown): unknown {
  if ((ivs === null)) {
    return true;
  } else if (al_truthy(xaStrInListP(head(ivs), vs))) {
    return xaTrmpChkUsed(tail(ivs), vs, tdisp);
  } else {
    throw new Error(("Impl error: impl variable " + (head(ivs) + (" does not occur in the target of trait " + tdisp))));
  }
}

/** Anchoring: a parameterized impl needs at least one concrete or constructor position. */
export function xaTrmpChkAnchor(pats: unknown, tdisp: unknown): unknown {
  if ((pats === null)) {
    throw new Error(("Impl error: impl of " + (tdisp + " must anchor at least one position")));
  } else if (al_eq(head(head(pats)), sym("v"))) {
    return xaTrmpChkAnchor(tail(pats), tdisp);
  } else {
    return true;
  }
}

/** Mangled component of one pattern: a concrete type's component, a constructor's z-encoded head, or `zv`. */
export function xaTrmpPatternComp(p: unknown): unknown {
  if (al_eq(head(p), sym("c"))) {
    return xaTrTyComp(nth(1n, p));
  } else if (al_eq(head(p), sym("k"))) {
    return xaTrZenc(nth(1n, p));
  } else {
    return "zv";
  }
}

/** Component of a pattern tuple: per-position components joined by `__`. */
export function xaTrmpPatternsComp(pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    return xaTrmpPatternsComp(tail(pats), (
      (acc === null)
        ? xaTrmpPatternComp(head(pats))
        : (acc + ("__" + xaTrmpPatternComp(head(pats))))
    ));
  }
}

/**
 * Tests whether two target patterns unify: a variable unifies with anything, two concrete types iff equal, two
 * constructor patterns iff their heads (and arities) agree; a concrete named type never unifies with one.
 */
export function xaTrmpPatOverlapP(p: unknown, q: unknown): unknown {
  if ((al_eq(head(p), sym("v")) || al_eq(head(q), sym("v")))) {
    return true;
  } else if ((al_eq(head(p), sym("c")) && al_eq(head(q), sym("c")))) {
    return al_equal(xaTrTyKey(nth(1n, p)), xaTrTyKey(nth(1n, q)));
  } else if ((al_eq(head(p), sym("k")) && al_eq(head(q), sym("k")))) {
    return (al_equal(nth(1n, p), nth(1n, q)) && al_equal(xaListLen(p), xaListLen(q)));
  } else {
    return null;
  }
}

/** Tests whether two pattern tuples overlap position-wise (O(N)). */
export function xaTrmpOverlapP(ps: unknown, qs: unknown): unknown {
  if (((ps === null) || (qs === null))) {
    return true;
  } else if (al_truthy(xaTrmpPatOverlapP(head(ps), head(qs)))) {
    return xaTrmpOverlapP(tail(ps), tail(qs));
  } else {
    return null;
  }
}

/** Impl targets of one trait registered so far, `((patterns . tuple-display) ...)` (local and seeded). */
export function xaTrmpIpOf(tlow: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("ip:" + tlow), ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** Local coherence: rejects an impl whose target tuple unifies with one already registered for the trait. */
export function xaTrmpChkOverlap(pats: unknown, tydisp: unknown, tdisp: unknown, ips: unknown): unknown {
  if ((ips === null)) {
    return true;
  } else if (al_truthy(xaTrmpOverlapP(pats, head(head(ips))))) {
    throw new Error(("Impl error: overlapping impls of trait " + (tdisp + (" for " + (tail(head(ips)) + (" and " + tydisp))))));
  } else {
    return xaTrmpChkOverlap(pats, tydisp, tdisp, tail(ips));
  }
}

/** Registers one impl target for the overlap check. */
export function xaTrmpNoteIp(tlow: unknown, pats: unknown, tydisp: unknown, ctx: unknown): unknown {
  return xaAvlPut(("ip:" + tlow), cons(cons(pats, tydisp), xaTrmpIpOf(tlow, ctx)), ctx);
}

/** Names of an impl's `((name trait ...) ...)` variable declarations. */
export function xaTrmpCars(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpCars(tail(xs), cons(head(head(xs)), acc));
  }
}

/**
 * Substitution an impl of a Wave-T15 trait instantiates the trait's signatures with: every trait parameter
 * bound to its target type, plus the `" ?norm"` entry through which `xa-trmp-subst-mode` normalizes the
 * projections the substitution exposes (this impl's own bindings first, then every registered impl).
 */
export function xaTrmpImplEnv(tps: unknown, targets: unknown, tlow: unknown, pats: unknown, binds: unknown, ctx: unknown): unknown {
  return xaAvlPut(" ?norm", [ctx, tlow, pats, binds], xaTrmpZipAvl(tps, targets, null));
}

/**
 * Validates and lowers one impl of a Wave-T15 trait, concrete `(impl (T A B) ...)` or parameterized
 * `(impl (a (b Show)) (T (pair a b) str) ...)`, returning `(lowered-defs . ctx)`.
 */
export function xaTrmpLowerImpl(f: unknown, ctx: unknown): unknown {
  const pimpl = xaTrmpPimplFormP(f);
  const hdr = xaTrmpImplHdr(f);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      pairp(hdr) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)) &&
      (!(head(hdr) === null)) &&
      pairp(tail(hdr)))
      ? true
      : (() => { throw new Error("Impl error: expected (impl (Trait T ...) (def method ((x T) ...) -> R body) ...)"); })()
  );
  const tdisp = al_str(head(hdr));
  const tlow = stringDowncase(tdisp);
  const trec = xaTrmpTrec(tlow, ctx);
  const _tk = (
    (trec === null)
      ? (() => { throw new Error(("Impl error: unknown trait " + tdisp)); })()
      : true
  );
  const targets = tail(hdr);
  const _ar = xaTrmpChkArity(tdisp, xaTrmpTrecN(trec), xaListLen(targets));
  const psplit = (al_truthy(pimpl) ? xaTrefPimplSplit(nth(1n, f), tdisp, null, null, null) : null);
  const ivars0 = (al_truthy(pimpl) ? xaTrPimplTps(head(psplit), tdisp, null, null) : null);
  const _ct = xaTrChkPimplTps(ivars0, tdisp, ctx);
  const _cs = xaTrefChkShorthand(ivars0, ("impl of trait " + tdisp), ctx);
  const ivs = xaTrmpCars(ivars0, null);
  const tydisp = ((tail(targets) === null) ? xaTrTyShow(head(targets)) : xaTrmpTupleShow(targets));
  const ie = xaTrefImplEff(f, trec, tdisp, tydisp, pimpl, nth(1n, psplit), nth(2n, psplit), ctx);
  const ivars = xaTrefMergeIvars(ivars0, nth(3n, ie), null);
  const srecs = ((nth(0n, ie) === null) ? nth(2n, trec) : xaTrefSigmaRecs(nth(2n, trec), nth(0n, ie), null));
  const pats = xaTrmpParsePatterns(targets, ivs, tdisp, tydisp, ctx, null);
  const pvs = xaTrmpPatternVars(pats, null);
  const _ln = xaTrmpChkLinear(pvs, null, tdisp);
  const _us = xaTrmpChkUsed(ivs, pvs, tdisp);
  const _an = (al_truthy(pimpl) ? xaTrmpChkAnchor(pats, tdisp) : true);
  const _ov = xaTrmpChkOverlap(pats, tydisp, tdisp, xaTrmpIpOf(tlow, ctx));
  const sa = xaTrmpSplitAssocs((al_truthy(pimpl) ? tail(tail(tail(f))) : tail(tail(f))), null, null);
  const binds = xaTratParseBindings(head(sa), trec, tdisp, tydisp, ivs, ctx, null);
  const ds = xaTratExpandBareMs(tail(sa), xaTrmpTrecAssocs(trec), null, binds);
  const env = xaTrmpImplEnv(xaTrmpTrecTps(trec), targets, tlow, pats, binds, ctx);
  const tycomp = (al_truthy(pimpl) ? xaTrmpPatternsComp(pats, null) : xaTrmpTupleComp(targets, null));
  const hps = (
    al_truthy(pimpl)
      ? xaTrefPimplHps(xaTrPimplHps(ivars0, null), nth(1n, psplit), nth(2n, psplit))
      : null
  );
  const lr = xaTrLowerMethods(ds, [tdisp, null, srecs], tlow, tdisp, tycomp, tydisp, env, hps, null, null, ctx);
  const _sdf = xaTrmpChkSeededDefaults(xaNthSafe(7n, trec), tail(lr), tdisp, tlow, ctx);
  const inh = xaTrInheritMethods(srecs, tail(lr), tlow, null, tdisp, tycomp, tydisp, env, hps, ctx, null);
  const info = [tlow, tdisp, pats, targets, tydisp, ivars, binds, tycomp];
  return cons(
    xaAppendFast(head(lr), inh),
    xaTrmpNoteDc(inh, xaTrmpConsOf(cons(tlow, targets), ivars, ctx), xaTrNoteInherited(
      inh,
      xaTrNameMod(tlow),
      xaTrefReg(tlow, trec, pimpl, xaTrmpTupleIdent(targets), tycomp, ie, xaTrmpRegImpl(info, trec, ctx))
    ))
  );
}

/**
 * Registers one lowered Wave-T15 impl: its target for the overlap check, its concrete tuple (`i:`, `im:`,
 * `ab:`) or parameterized record (`pp:`, and `p:` for a single-parameter trait so Wave-T11 dispatch finds it),
 * and a note for the supertrait check that runs once the whole top level is lowered.
 */
export function xaTrmpRegImpl(info: unknown, trec: unknown, ctx: unknown): unknown {
  const tlow = nth(0n, info);
  const pats = nth(2n, info);
  const targets = nth(3n, info);
  const tydisp = nth(4n, info);
  const ivars = nth(5n, info);
  const ctx1 = xaAvlPut(" ?mpimpls", cons(info, xaTrmpNotes(ctx)), xaTrmpNoteIp(tlow, pats, tydisp, ctx));
  if ((ivars === null)) {
    const ident = xaTrmpTupleIdent(targets);
    return xaAvlPut(
      ("ab:" + xaTrK2(tlow, ident)),
      nth(6n, info),
      xaTrRegImplMethods(
        nth(2n, trec),
        tlow,
        ident,
        nth(7n, info),
        xaAvlPut(("i:" + xaTrK2(tlow, ident)), tydisp, ctx1)
      )
    );
  } else {
    return xaTrmpRegPimpl(info, ctx1);
  }
}

/** Registers a parameterized Wave-T15 impl under `pp:<trait>` as `(patterns ivars tydisp binds comp targets)`. */
export function xaTrmpRegPimpl(info: unknown, ctx: unknown): unknown {
  const tlow = nth(0n, info);
  const pats = nth(2n, info);
  const rec = [pats, nth(5n, info), nth(4n, info), nth(6n, info), nth(7n, info), nth(3n, info)];
  const old = xaAvlGet(("pp:" + tlow), ctx);
  const ctx1 = xaAvlPut(("pp:" + tlow), cons(rec, ((old === null) ? null : tail(old))), ctx);
  const p0 = head(pats);
  if (((tail(pats) === null) && al_eq(head(p0), sym("k")) && al_truthy(nth(7n, info)))) {
    return xaAvlPut(
      ("p:" + xaTrK2(tlow, nth(1n, p0))),
      [nth(5n, info), tail(tail(p0)), head(nth(3n, info)), nth(4n, info), nth(6n, info)],
      ctx1
    );
  } else {
    return ctx1;
  }
}

/** Wave-T15 impls noted for the supertrait check. */
export function xaTrmpNotes(ctx: unknown): unknown {
  const h = xaAvlGet(" ?mpimpls", ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/**
 * Records the in-scope constraints of each inherited default method (`dc:<helper>`), which Section 2.6 step 3
 * resolves its still-undetermined trait calls against.
 */
export function xaTrmpNoteDc(ds: unknown, cl: unknown, ctx: unknown): unknown {
  if ((ds === null)) {
    return ctx;
  } else {
    const nm = xaTrDefName(head(ds));
    return xaTrmpNoteDc(tail(ds), cl, ((nm === null) ? ctx : xaAvlPut(("dc:" + nm), cl, ctx)));
  }
}

/**
 * Closed constraint set of an impl: its own trait application, the unary bounds of its variables, and the
 * supertrait closure of both, as `((trait-low . args) ...)`.
 */
export function xaTrmpConsOf(self: unknown, ivars: unknown, ctx: unknown): unknown {
  return xaTrmpCloseCons(cons(self, xaTrmpUnaryCons(ivars, null)), ctx);
}

/** Constraints `(trait-low var)` of `((var Trait ...) ...)` bound declarations. */
export function xaTrmpUnaryCons(cps: unknown, acc: unknown): unknown {
  if ((cps === null)) {
    return reverse(acc);
  } else {
    return xaTrmpUnaryCons(tail(cps), xaTrmpUnaryCons1(head(head(cps)), tail(head(cps)), acc));
  }
}

/** Pushes `(trait-low var)` for each trait of one variable's bound list. */
export function xaTrmpUnaryCons1(v: unknown, ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xaTrmpUnaryCons1(v, tail(ts), cons([stringDowncase(head(ts)), stringToSymbol(v)], acc));
  }
}

/**
 * Supertrait closure of a constraint list through the index maps, each constraint kept once and the walk
 * bounded by `xa-tr-super-cap`.
 */
export function xaTrmpCloseCons(cs: unknown, ctx: unknown): unknown {
  return xaTrmpCloseLoop(cs, ctx, null, null, 0n);
}

/** Work-list walk of `xa-trmp-close-cons`. */
export function xaTrmpCloseLoop(work: unknown, ctx: unknown, seen: unknown, acc: unknown, n: unknown): unknown {
  if (((work === null) || (n > xaTrSuperCap()))) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(xaTrmpConKey(head(work)), seen))) {
    return xaTrmpCloseLoop(tail(work), ctx, seen, acc, (n + 1n));
  } else {
    const c = head(work);
    const r = xaTrmpTrec(head(c), ctx);
    const more = ((r === null) ? null : xaTrmpSuperInsts(xaTrmpTrecSmaps(r), tail(c), null));
    return xaTrmpCloseLoop(xaAppendFast(tail(work), more), ctx, xaAvlPut(xaTrmpConKey(c), true, seen), cons(c, acc), (n + 1n));
  }
}

/** Key of one constraint: its trait and the structural keys of its arguments. */
export function xaTrmpConKey(c: unknown): unknown {
  return xaTrK2(head(c), formatSexp(xaTrmpKeys(tail(c), null)));
}

/** The supertrait constraints one constraint's arguments induce through a trait's index maps. */
export function xaTrmpSuperInsts(sm: unknown, args: unknown, acc: unknown): unknown {
  if ((sm === null)) {
    return reverse(acc);
  } else {
    return xaTrmpSuperInsts(tail(sm), args, cons(cons(head(head(sm)), xaTrmpPick(args, tail(head(sm)), null)), acc));
  }
}

/** Checks the supertrait obligations of every Wave-T15 impl the unit lowered, once the whole top level is lowered. */
export function xaTrmpChkSupers(notes: unknown, ctx: unknown): unknown {
  if ((notes === null)) {
    return true;
  } else {
    const info = head(notes);
    const trec = xaTrmpTrec(nth(0n, info), ctx);
    const _c = xaTrmpChkSuperList(xaTrmpTrecSmaps(trec), info, ctx);
    const _b = xaTrmpChkAssocBounds(xaTrmpTrecAssocs(trec), info, ctx);
    return xaTrmpChkSupers(tail(notes), ctx);
  }
}

/**
 * Section 3.3 item 5: the type an impl binds each associated type to implements every bound the trait declares
 * on it (a bare impl variable through the impl's own constraints), checked once every impl is registered.
 */
export function xaTrmpChkAssocBounds(assocs: unknown, info: unknown, ctx: unknown): unknown {
  if ((pairp(assocs) === null)) {
    return true;
  } else {
    const a = head(assocs);
    const b = xaTratBindOfBase(head(a), nth(6n, info));
    const bad = ((b === null) ? null : xaTrmpFirstUnmet(nth(2n, a), b, nth(5n, info), ctx));
    if ((bad === null)) {
      return xaTrmpChkAssocBounds(tail(assocs), info, ctx);
    } else {
      throw new Error(("Impl error: associated type " + (nth(1n, a) + (" of impl of trait " + (nth(1n, info) + (" for " + (nth(4n, info) + (" is bound to " + (xaTrTyShow(b) + (", which does not implement its bound " + xaTrTraitDisp(bad, ctx)))))))))));
    }
  }
}

/** The first trait of `trs` the type `ty` is not known to implement under the impl constraints `cps`, or nil. */
export function xaTrmpFirstUnmet(trs: unknown, ty: unknown, cps: unknown, ctx: unknown): unknown {
  if ((pairp(trs) === null)) {
    return null;
  } else if (al_truthy(xaTrmpEntailTy([head(trs)], ty, cps, ctx))) {
    return xaTrmpFirstUnmet(tail(trs), ty, cps, ctx);
  } else {
    return head(trs);
  }
}

/**
 * Supertrait obligation of one Wave-T15 impl: a concrete impl needs a real impl of the required tuple (element
 * constraints of a matching parameterized impl included); a parameterized impl needs an impl whose own element
 * constraints its bounds entail (Section 2.4, mirroring `xa-tr-psuper-ok-p`).
 */
export function xaTrmpSuperOkP(slow: unknown, req: unknown, info: unknown, ctx: unknown): unknown {
  if ((nth(5n, info) === null)) {
    return xaTrmpHasImplP(slow, req, ctx, 0n);
  } else if ((al_truthy(xaTrmpClosedTupleP(req)) &&
    al_truthy(xaSbHasP(("i:" + xaTrK2(slow, xaTrmpTupleIdent(req))), ctx)))) {
    return true;
  } else {
    const pm = xaTrmpMatchPimpl(req, xaTrmpPpOf(slow, ctx));
    return (al_truthy(pm) ? xaTrmpEntailPcps(nth(1n, head(pm)), tail(pm), nth(5n, info), ctx) : null);
  }
}

/**
 * Tests that every element constraint `(var trait ...)` of a matched parameterized impl holds for the type its
 * variable is bound to, under the requiring impl's own constraints `cps`.
 */
export function xaTrmpEntailPcps(scps: unknown, env: unknown, cps: unknown, ctx: unknown): unknown {
  if ((pairp(scps) === null)) {
    return true;
  } else if (al_truthy(xaTrmpEntailTy(tail(head(scps)), tail(xaAvlGet(head(head(scps)), env)), cps, ctx))) {
    return xaTrmpEntailPcps(tail(scps), env, cps, ctx);
  } else {
    return null;
  }
}

/**
 * Tests that a type implements every trait of `need`: an impl variable through the bounds `cps` declares for it
 * (supertrait closure included), a closed type through a real impl; any other open type entails nothing.
 */
export function xaTrmpEntailTy(need: unknown, ty: unknown, cps: unknown, ctx: unknown): unknown {
  const nm = ((symbolp(ty) && (!(ty === null))) ? stringDowncase(al_str(ty)) : null);
  if ((ty === null)) {
    return null;
  } else if ((al_truthy(nm) && al_truthy(xaTrCpAssoc(nm, cps)))) {
    return xaTrEntailOne(need, ty, cps, ctx);
  } else if (al_truthy(xaTrmpMentionsCpsP(ty, cps))) {
    return null;
  } else {
    return xaTrHasTraitsP(need, ty, ctx, 0n);
  }
}

/** Tests whether a type mentions a variable some constraint entry of `cps` declares. */
export function xaTrmpMentionsCpsP(ty: unknown, cps: unknown): unknown {
  if ((pairp(cps) === null)) {
    return null;
  } else if (al_truthy(xaTrmpTyMentionsP([ty], head(head(cps))))) {
    return true;
  } else {
    return xaTrmpMentionsCpsP(ty, tail(cps));
  }
}

/** Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of types. */
export function xaTrmpTyMentionsP(stk: unknown, nm: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (symbolp(head(stk))) {
    if ((al_truthy(head(stk)) && al_equal(stringDowncase(al_str(head(stk))), nm))) {
      return true;
    } else {
      return xaTrmpTyMentionsP(tail(stk), nm);
    }
  } else if (pairp(head(stk))) {
    return xaTrmpTyMentionsP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm);
  } else {
    return xaTrmpTyMentionsP(tail(stk), nm);
  }
}

/** Fails closed when one Wave-T15 impl's target tuple lacks an impl of one of its trait's direct supertraits. */
export function xaTrmpChkSuperList(sm: unknown, info: unknown, ctx: unknown): unknown {
  if ((sm === null)) {
    return true;
  } else {
    const slow = head(head(sm));
    const req = xaTrmpPick(nth(3n, info), tail(head(sm)), null);
    const srec = xaTrmpTrec(slow, ctx);
    const ok = ((srec === null) ? null : (al_truthy(xaTrmpMpTrecP(srec)) ? xaTrmpSuperOkP(slow, req, info, ctx) : ((nth(5n, info) === null) ? xaTrHasAnyImplP(slow, head(req), ctx) : xaTrPsuperOkP(slow, head(req), nth(5n, info), ctx))));
    if (al_truthy(ok)) {
      return xaTrmpChkSuperList(tail(sm), info, ctx);
    } else {
      throw new Error(("Impl error: " + (((tail(req) === null) ? "type " : "types ") + (((tail(req) === null) ? xaTrTyShow(head(req)) : xaTrmpTupleShow(req)) + (" must implement supertrait " + (xaTrTraitDisp(slow, ctx) + (" required by " + nth(1n, info))))))));
    }
  }
}

/** Parameterized impl records of a Wave-T15 trait, `((patterns ivars tydisp binds comp targets) ...)`. */
export function xaTrmpPpOf(tlow: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("pp:" + tlow), ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** Tests whether every type of a tuple has a canonical identity (no unknown position). */
export function xaTrmpClosedTupleP(tys: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if ((xaTrTyIdent(head(tys)) === null)) {
    return null;
  } else {
    return xaTrmpClosedTupleP(tail(tys));
  }
}

/** Matches a pattern tuple against a type tuple, returning the AVL binding of the impl variables or `'fail`. */
export function xaTrmpPatsMatch(pats: unknown, tys: unknown, env: unknown): unknown {
  if (((pats === null) && (tys === null))) {
    return env;
  } else if (((pats === null) || (pairp(tys) === null))) {
    return sym("fail");
  } else {
    const p = head(pats);
    const ty = head(tys);
    const env1 = ((ty === null) ? sym("fail") : (al_eq(head(p), sym("v")) ? xaAvlPut(nth(1n, p), ty, env) : (al_eq(head(p), sym("c")) ? (al_equal(xaTrTyKey(nth(1n, p)), xaTrTyKey(ty)) ? env : sym("fail")) : ((pairp(ty) &&
      al_truthy(xaProperListP(ty)) &&
      al_equal(xaTrTyHead(ty), nth(1n, p)) &&
      al_equal(xaListLen(tail(ty)), xaListLen(tail(tail(p))))) ? xaTrmpZipAvl(tail(tail(p)), tail(ty), env) : sym("fail")))));
    if (al_eq(env1, sym("fail"))) {
      return sym("fail");
    } else {
      return xaTrmpPatsMatch(tail(pats), tail(tys), env1);
    }
  }
}

/** The unique parameterized impl of a trait whose patterns match a tuple, as `(record . env)`, or nil. */
export function xaTrmpMatchPimpl(tys: unknown, pps: unknown): unknown {
  if ((pps === null)) {
    return null;
  } else {
    const env = xaTrmpPatsMatch(head(head(pps)), tys, null);
    if (al_eq(env, sym("fail"))) {
      return xaTrmpMatchPimpl(tys, tail(pps));
    } else {
      return cons(head(pps), env);
    }
  }
}

/** Wildcard marker an expected type carries for a callee type variable it cannot fix (`" ?want"` hygiene). */
export function xaTrmpWild(): unknown {
  return sym("__xat_w");
}

/** Expected type of the expression being rewritten, or nil. */
export function xaTrmpWantGet(tps: unknown): unknown {
  const h = xaAvlGet(" ?want", tps);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** The mode map with `w` as the expected type (unchanged when both are nil, so want-free code pays nothing). */
export function xaTrmpWantPut(tps: unknown, w: unknown): unknown {
  if (((w === null) && (xaTrmpWantGet(tps) === null))) {
    return tps;
  } else {
    return xaAvlPut(" ?want", w, tps);
  }
}

/** The mode map with the expected type cleared. */
export function xaTrmpWantClear(tps: unknown): unknown {
  return xaTrmpWantPut(tps, null);
}

/**
 * Replaces every callee type variable of `tpset` still free in an expected type by the wildcard, so a caller
 * variable can never be captured by a callee parameter of the same name.
 */
export function xaTrmpWantHyg(ty: unknown, tpset: unknown): unknown {
  if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    if (al_truthy(xaSbHasP(stringDowncase(al_str(ty)), tpset))) {
      return xaTrmpWild();
    } else {
      return ty;
    }
  } else if (pairp(ty)) {
    return cons(xaTrmpWantHyg1(head(ty), tpset), xaTrmpWantHyg1(tail(ty), tpset));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-trmp-want-hyg` free of non-tail direct self-recursion. */
export function xaTrmpWantHyg1(ty: unknown, tpset: unknown): unknown {
  return xaTrmpWantHyg(ty, tpset);
}

/**
 * Tests whether an inferred or expected type is imprecise and binds nothing: unknown, `any`, the wildcard, or a
 * bare container name.
 */
export function xaTrmpWildP(ty: unknown): unknown {
  return (
    (ty === null)
      ? true
      : (
        al_eq(ty, 0n)
          ? true
          : (
            symbolp(ty)
              ? xaStrIn(stringDowncase(al_str(ty)), "any", "__xat_w", "map", "vec", "list", "pvec")
              : null
          )
      )
  );
}

/** Declared parameter types of a `((x T) ...)` / `(x ...)` binder list, nil for an untyped one. */
export function xaTrmpPtys(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpPtys(tail(ps), cons(((pairp(head(ps)) && pairp(tail(head(ps)))) ? nth(1n, head(ps)) : null), acc));
  }
}

/**
 * Expected types of the arguments of a constructor under the expected type `w` of the whole call (Section 2.6
 * table): `cons` / `list` / `vec` / `values` / `map` / `?` and struct or ADT constructors; nil when none.
 */
export function xaTrmpWantCtor(hn0: unknown, n: unknown, w0: unknown, ctx: unknown): unknown {
  const hn = xaBiName(hn0);
  const w = xaTrmpUnopt(w0);
  const wh = ((pairp(w) && symbolp(head(w))) ? stringDowncase(al_str(head(w))) : null);
  const wa = (pairp(w) ? tail(w) : null);
  if ((w === null)) {
    return null;
  } else if (al_equal(hn, "cons")) {
    if (al_equal(wh, "pair")) {
      return [nth(0n, wa), xaNthSafe(1n, wa)];
    } else if (al_equal(wh, "list")) {
      return [head(wa), w];
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "list", "vec"))) {
    if (al_truthy(xaStrIn(wh, "list", "vec", "pvec"))) {
      return xaTrmpRepeat(head(wa), n, null);
    } else if (al_equal(wh, "tuple")) {
      return wa;
    } else {
      return null;
    }
  } else if (al_equal(hn, "values")) {
    if (al_equal(wh, "values")) {
      return wa;
    } else {
      return null;
    }
  } else if (al_equal(hn, "map")) {
    if (al_equal(wh, "map")) {
      return xaTrmpMapWants(xaNthSafe(1n, wa), n, 0n, null);
    } else {
      return null;
    }
  } else if (al_equal(hn, "map-put")) {
    if (al_equal(wh, "map")) {
      return [w, null, xaNthSafe(1n, wa)];
    } else {
      return null;
    }
  } else {
    return xaTrmpWantFields(hn0, w, ctx);
  }
}

/** `n` copies of one expected type. */
export function xaTrmpRepeat(x: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaTrmpRepeat(x, (n - 1n), cons(x, acc));
  }
}

/** Expected types of a `(map k v ...)` literal's arguments: nothing for each key, `v` for each value. */
export function xaTrmpMapWants(v: unknown, n: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaTrmpMapWants(v, n, (i + 1n), cons((al_equal((i - (2n * al_div(i, 2n))), 1n) ? v : null), acc));
  }
}

/**
 * Expected types of the arguments of a struct constructor `make-T` or ADT variant: the declared field types,
 * with the owner's type parameters bound from the expected type and any other left as the wildcard.
 */
export function xaTrmpWantFields(hn: unknown, w: unknown, ctx: unknown): unknown {
  const h = al_or(xaAvlGet(("mkf:" + hn), ctx), () => xaAvlGet(("vf:" + hn), ctx));
  if (((h === null) || (xaTrmpWantOwnerP(head(tail(h)), w) === null))) {
    return null;
  } else {
    const tvs = head(tail(tail(h)));
    const env = xaTrmpZipAvl(tvs, (pairp(w) ? tail(w) : null), null);
    return xaTrmpWantHygList(tail(tail(tail(h))), env, xaStrListToAvl(tvs, null), null);
  }
}

/**
 * Tests whether an expected type names the type a constructor builds (its head or bare name), so an unrelated
 * expected type (a union, another struct) never lends the constructor its arguments.
 */
export function xaTrmpWantOwnerP(owner: unknown, w: unknown): unknown {
  const wh = ((symbolp(w) && (!(w === null))) ? w : ((pairp(w) && symbolp(head(w)) && (!(head(w) === null))) ? head(w) : null));
  return (al_truthy(wh) ? al_equal(stringDowncase(al_str(wh)), owner) : null);
}

/** The payload type of an optional `(? T)` expected type; any other type unchanged. */
export function xaTrmpUnopt(w: unknown): unknown {
  if ((pairp(w) && symbolp(head(w)) && al_equal(al_str(head(w)), "?") && pairp(tail(w)))) {
    return nth(1n, w);
  } else {
    return w;
  }
}

/** Instantiates and sanitizes each declared field type of `xa-trmp-want-fields`. */
export function xaTrmpWantHygList(tys: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpWantHygList(tail(tys), env, tpset, cons(xaTrmpWantHyg(xaTrSubstEnv(head(tys), env), tpset), acc));
  }
}

/** Records the ordered field types of a struct constructor or ADT variant (`mkf:` / `vf:`) for constructor wants. */
export function xaTrmpNoteFields(key: unknown, owner: unknown, tvs: unknown, fields: unknown, ctx: unknown): unknown {
  return xaAvlPut(
    key,
    cons(owner, cons(tvs, xaTrmpFieldTys(fields, tvs, al_equal(al_sub(key, 0n, 3n), "vf:"), ctx, null))),
    ctx
  );
}

/**
 * Declared types of `(f T)` field entries, after alias expansion; nil for an untyped field. An ADT variant (`adt`)
 * may also list positional types.
 */
export function xaTrmpFieldTys(fs: unknown, tvs: unknown, adt: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(fs) === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    return xaTrmpFieldTys(tail(fs), tvs, adt, ctx, cons(
      ((pairp(f) && pairp(tail(f)) && ((adt === null) || (xaTrmpFieldTyHeadP(head(f), ctx) === null))) ? xaTrExpTy(xaNtStripMarker(nth(1n, f)), tvs, ctx) : ((pairp(f) && pairp(tail(f))) ? xaTrExpTy(f, tvs, ctx) : ((al_truthy(adt) &&
        symbolp(f) &&
        (!(f === null)) &&
        (al_truthy(xaPrimTypeNameP(stringDowncase(al_str(f)))) ||
          al_truthy(xaStrInListP(stringDowncase(al_str(f)), tvs)) ||
          al_truthy(xaSbHasP(("ty:" + stringDowncase(al_str(f))), ctx)))) ? xaTrExpTy(f, tvs, ctx) : null))),
      acc
    ));
  }
}

/**
 * Tests whether the head of a field entry names a type constructor, so `(list i64)` is a positional ADT field type
 * rather than a field named `list`.
 */
export function xaTrmpFieldTyHeadP(h: unknown, ctx: unknown): unknown {
  return (
    symbolp(h)
      ? (
        (!(h === null))
          ? al_or(
            xaBuiltinTypeCtorP(stringDowncase(al_str(h))),
            () => xaSbHasP(("ty:" + stringDowncase(al_str(h))), ctx)
          )
          : null
      )
      : null
  );
}

/**
 * Rewrites call arguments left to right, giving argument `i` the expected type of declared type `i` instantiated
 * with the bindings the earlier arguments gave the callee's type variables `tpset` (best effort, never failing);
 * returns `(arguments types state)` like `xa-tr-rw-args`.
 */
export function xaTrmpRwArgsW(xs: unknown, dts: unknown, tpset: unknown, ienv: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown, tacc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return [reverse(acc), reverse(tacc), st];
  } else {
    const dt = (pairp(dts) ? head(dts) : null);
    const w = ((dt === null) ? null : xaTrSubstEnv(xaTrmpWantHygUnbound(dt, tpset, ienv), ienv));
    const r = xaTrRwExpr(head(xs), env, xaTrmpWantPut(tps, w), ctx, st);
    const ienv1 = (((dt === null) || (tpset === null)) ? ienv : xaTrUnify(dt, nth(1n, r), tpset, ienv));
    return xaTrmpRwArgsW(tail(xs), (pairp(dts) ? tail(dts) : null), tpset, ienv1, env, tps, ctx, nth(2n, r), cons(nth(0n, r), acc), cons(nth(1n, r), tacc));
  }
}

/**
 * Replaces each callee type variable of `tpset` that `ienv` does not bind yet by the wildcard, before the
 * bound ones are substituted, so a caller variable sharing a callee parameter's name is never wildcarded.
 */
export function xaTrmpWantHygUnbound(ty: unknown, tpset: unknown, ienv: unknown): unknown {
  if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    const nm = stringDowncase(al_str(ty));
    if ((al_truthy(xaSbHasP(nm, tpset)) && (xaAvlGet(nm, ienv) === null))) {
      return xaTrmpWild();
    } else {
      return ty;
    }
  } else if (pairp(ty)) {
    return cons(xaTrmpWantHygUnbound1(head(ty), tpset, ienv), xaTrmpWantHygUnbound1(tail(ty), tpset, ienv));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-trmp-want-hyg-unbound` free of non-tail direct self-recursion. */
export function xaTrmpWantHygUnbound1(ty: unknown, tpset: unknown, ienv: unknown): unknown {
  return xaTrmpWantHygUnbound(ty, tpset, ienv);
}

/**
 * Rewrites the arguments of one call with the expected types its callee gives them: an ordinary or plain generic
 * function's declared parameters, a trait method's parameters over the trait's type parameters, a constrained
 * generic's parameters, or a constructor's components under the call's own expected type.
 */
export function xaTrmpRwCallArgs(hn: unknown, xs: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const tc = xaTrmpWantClear(tps);
  const w = xaTrmpWantGet(tps);
  const fh = (al_truthy(xaTrEnvHasP(hn, env)) ? null : xaAvlGet(("f:" + hn), ctx));
  const mh = ((al_truthy(fh) || al_truthy(xaTrEnvHasP(hn, env))) ? null : xaAvlGet(("m:" + hn), ctx));
  const gh = (
    (al_truthy(fh) || al_truthy(mh) || al_truthy(xaTrEnvHasP(hn, env)))
      ? null
      : xaAvlGet(("g:" + hn), ctx)
  );
  if (al_truthy(xaTrEnvHasP(hn, env))) {
    return xaTrRwArgs(xs, env, tc, ctx, st, null, null);
  } else if ((al_truthy(xaSbHasP(("mkf:" + hn), ctx)) || al_truthy(xaSbHasP(("vf:" + hn), ctx)))) {
    return xaTrmpRwArgsW(xs, xaTrmpWantFields(hn, xaTrmpUnopt(w), ctx), null, null, env, tc, ctx, st, null, null);
  } else if (al_truthy(fh)) {
    return xaTrmpRwArgsW(xs, xaTrmpPtys(nth(0n, tail(fh)), null), nth(2n, tail(fh)), null, env, tc, ctx, st, null, null);
  } else if (al_truthy(mh)) {
    const trec = xaTrmpTrec(tail(mh), ctx);
    const mrec = xaTrFindMethod(nth(2n, trec), hn);
    return xaTrmpRwArgsW(xs, xaTrmpPairTys(nth(2n, mrec), null), xaStrListToAvl(xaTrmpTrecTps(trec), null), null, env, tc, ctx, st, null, null);
  } else if (al_truthy(gh)) {
    return xaTrmpRwArgsW(xs, xaTrmpPtys(nth(2n, tail(gh)), null), nth(9n, tail(gh)), null, env, tc, ctx, st, null, null);
  } else {
    return xaTrmpRwArgsW(xs, xaTrmpWantCtor(hn, xaListLen(xs), w, ctx), null, null, env, tc, ctx, st, null, null);
  }
}

/** Declared types of a trait method's `(name . type)` parameter pairs. */
export function xaTrmpPairTys(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpPairTys(tail(ps), cons(tail(head(ps)), acc));
  }
}

/**
 * Matches a declared type over the parameter set `tpset` against an inferred type. Unlike `xa-tr-unify` it fails
 * (returning `'fail`) on a constructor mismatch, an arity mismatch or a second binding of one parameter to a
 * different type key; imprecise inferred types are wildcards, and projections are skipped (matched last by the
 * caller once their arguments are bound). Returns the extended AVL environment.
 */
export function xaTrmpMatch(pat: unknown, ty: unknown, tpset: unknown, env: unknown, ctx: unknown): unknown {
  return xaTrmpMatchLoop([cons(pat, ty)], tpset, env, ctx);
}

/** Explicit-stack loop of `xa-trmp-match` over `(pattern . type)` pairs. */
export function xaTrmpMatchLoop(stk: unknown, tpset: unknown, env: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return env;
  } else {
    const pat = head(head(stk));
    const ty = tail(head(stk));
    const rem = tail(stk);
    if (((pat === null) || al_truthy(xaTrmpWildP(ty)))) {
      return xaTrmpMatchLoop(rem, tpset, env, ctx);
    } else if ((numberp(pat) && al_equal(pat, ty))) {
      return xaTrmpMatchLoop(rem, tpset, env, ctx);
    } else if ((pairp(pat) && al_truthy(xaTratProjP(pat, ctx)))) {
      return xaTrmpMatchLoop(rem, tpset, env, ctx);
    } else if (al_truthy(xaTrefEffargP(pat))) {
      return xaTrmpMatchLoop(rem, tpset, env, ctx);
    } else if (symbolp(pat)) {
      return xaTrmpMatchSym(pat, ty, rem, tpset, env, ctx);
    } else if (al_truthy(xaTrStructRefP(pat))) {
      return xaTrmpMatchLoop(cons(cons(nth(1n, pat), ty), rem), tpset, env, ctx);
    } else if ((al_truthy(xaRecTypeP(pat)) && al_truthy(xaRecTypeP(ty)))) {
      const prs = xaTrmpRecPairs(pat, ty, true);
      if (al_eq(prs, sym("fail"))) {
        return sym("fail");
      } else {
        return xaTrmpMatchLoop(xaTrRevOnto(prs, rem), tpset, env, ctx);
      }
    } else if ((pairp(pat) &&
      pairp(ty) &&
      al_truthy(xaProperListP(pat)) &&
      al_truthy(xaProperListP(ty)) &&
      al_equal(xaTrTyHead(pat), xaTrTyHead(ty)) &&
      al_equal(xaListLen(pat), xaListLen(ty)))) {
      return xaTrmpMatchLoop(xaTrmpZipPairs(tail(pat), tail(ty), rem), tpset, env, ctx);
    } else {
      return sym("fail");
    }
  }
}

/** One symbol position of the checked matcher: binds or checks a parameter, or compares a concrete name. */
export function xaTrmpMatchSym(pat: unknown, ty: unknown, rem: unknown, tpset: unknown, env: unknown, ctx: unknown): unknown {
  const s = stringDowncase(al_str(pat));
  const h = (al_truthy(xaSbHasP(s, tpset)) ? xaAvlGet(s, env) : null);
  if ((al_truthy(xaSbHasP(s, tpset)) && (h === null))) {
    return xaTrmpMatchLoop(rem, tpset, xaAvlPut(s, ty, env), ctx);
  } else if (al_truthy(xaSbHasP(s, tpset))) {
    if ((al_truthy(xaTrmpWildP(tail(h))) || al_equal(xaTrTyKey(tail(h)), xaTrTyKey(ty)))) {
      return xaTrmpMatchLoop(rem, tpset, (al_truthy(xaTrmpWildP(tail(h))) ? xaAvlPut(s, ty, env) : env), ctx);
    } else {
      return sym("fail");
    }
  } else if (al_equal(s, xaTrTyKey(ty))) {
    return xaTrmpMatchLoop(rem, tpset, env, ctx);
  } else if (al_equal(s, "any")) {
    return xaTrmpMatchLoop(rem, tpset, env, ctx);
  } else {
    return sym("fail");
  }
}

/** Pushes the position-wise `(pattern . type)` pairs of two argument lists onto the stack. */
export function xaTrmpZipPairs(ps: unknown, ts: unknown, rem: unknown): unknown {
  if (((pairp(ps) === null) || (pairp(ts) === null))) {
    return rem;
  } else {
    return xaTrmpZipPairs(tail(ps), tail(ts), cons(cons(head(ps), head(ts)), rem));
  }
}

/**
 * Structural records are order-insensitive: the `(pattern-field-type . field-type)` pairs of two record types
 * aligned by key label. With `strict` (the checked matcher) it is `'fail` on a different head, a required pattern
 * field the type lacks, or a closed pattern the type has extra fields for; otherwise only shared labels pair.
 */
export function xaTrmpRecPairs(pat: unknown, ty: unknown, strict: unknown): unknown {
  const pp = xaRecParse(pat);
  const tfs = xaRecPFields(xaRecParse(ty));
  const r = xaTrmpRecPairsLoop(xaRecPFields(pp), tfs, strict, 0n, null);
  if ((strict === null)) {
    return tail(r);
  } else if ((al_eq(head(r), sym("fail")) || (al_equal(xaRecHeadName(pat), xaRecHeadName(ty)) === null))) {
    return sym("fail");
  } else if (((xaRecPOpen(pp) === null) && (head(r) < xaListLen(tfs)))) {
    return sym("fail");
  } else {
    return tail(r);
  }
}

/** Walk of `xa-trmp-rec-pairs` over the pattern's fields, returning `(matched-count . pairs)` or `('fail . nil)`. */
export function xaTrmpRecPairsLoop(pfs: unknown, tfs: unknown, strict: unknown, n: unknown, acc: unknown): unknown {
  if ((pfs === null)) {
    return cons(n, reverse(acc));
  } else {
    const f = xaRecFieldOf(tfs, head(head(pfs)));
    if ((!(f === null))) {
      return xaTrmpRecPairsLoop(tail(pfs), tfs, strict, (n + 1n), cons(cons(nth(2n, head(pfs)), nth(2n, f)), acc));
    } else if ((al_truthy(strict) && al_truthy(nth(1n, head(pfs))))) {
      return cons(sym("fail"), null);
    } else {
      return xaTrmpRecPairsLoop(tail(pfs), tfs, strict, n, acc);
    }
  }
}

/**
 * Matches every argument of a call against its declared parameter type, failing at the first contradiction with
 * the Section 2.9 argument diagnostic; projection-typed parameters are checked afterwards.
 */
export function xaTrmpMatchArgs(ps: unknown, tys: unknown, tpset: unknown, env: unknown, mdisp: unknown, i: unknown, ctx: unknown): unknown {
  if (((pairp(ps) === null) || (pairp(tys) === null))) {
    return env;
  } else {
    const env1 = xaTrmpMatch(tail(head(ps)), head(tys), tpset, env, ctx);
    if (al_eq(env1, sym("fail"))) {
      throw new Error(("Type error: argument " + (al_str((i + 1n)) + (" of trait method " + (mdisp + (" expects " + (xaTrTyShow(xaTrSubstEnv(tail(head(ps)), env)) + (" but got " + xaTrTyShow(head(tys))))))))));
    } else {
      return xaTrmpMatchArgs(tail(ps), tail(tys), tpset, env1, mdisp, (i + 1n), ctx);
    }
  }
}

/**
 * Step 2: binds still-unbound parameters from the expected type against the declared return type; a mismatch
 * binds nothing (the typechecker reports it).
 */
export function xaTrmpMatchWant(ret: unknown, want: unknown, tpset: unknown, env: unknown, ctx: unknown): unknown {
  if (((want === null) || (ret === null))) {
    return env;
  } else {
    const w = ((al_truthy(xaTrmpOptTyP(want)) && (xaTrmpOptTyP(ret) === null)) ? nth(1n, want) : want);
    const env1 = xaTrmpMatch(ret, w, tpset, env, ctx);
    if (al_eq(env1, sym("fail"))) {
      return env;
    } else {
      return env1;
    }
  }
}

/** Tests whether a type is a `(? T)` nullable type: its value position expects `T` (Section 2.6 table). */
export function xaTrmpOptTyP(ty: unknown): unknown {
  return (pairp(ty) && (symbolp(head(ty)) && (al_equal(al_str(head(ty)), "?") && pairp(tail(ty)))));
}

/** Names of the parameters of `tps` that `env` leaves unbound or bound only to a wildcard, in order. */
export function xaTrmpUnbound(tps: unknown, env: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else if (al_truthy((() => {
    const h = xaAvlGet(head(tps), env);
    return ((h === null) ? true : xaTrmpWildP(tail(h)));
  })())) {
    return xaTrmpUnbound(tail(tps), env, cons(head(tps), acc));
  } else {
    return xaTrmpUnbound(tail(tps), env, acc);
  }
}

/**
 * Step 3: the unique in-scope constraint (`" ?cons"`) of trait `tlow` whose already-known positions match the
 * call binds the remaining parameters; zero or several matches leave them unbound.
 */
export function xaTrmpScopeResolve(tlow: unknown, ttps: unknown, env: unknown, tps: unknown): unknown {
  const h = xaAvlGet(" ?cons", tps);
  if (((h === null) || (xaTrmpUnbound(ttps, env, null) === null))) {
    return env;
  } else {
    const hits = xaTrmpScopeHits(tlow, ttps, env, tail(h), null);
    if ((pairp(hits) && (tail(hits) === null))) {
      return xaTrmpZipAvl(ttps, tail(head(hits)), env);
    } else {
      return env;
    }
  }
}

/** Constraints of trait `tlow` whose arguments agree with every bound parameter (distinct by key). */
export function xaTrmpScopeHits(tlow: unknown, ttps: unknown, env: unknown, cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else if ((al_equal(head(head(cs)), tlow) &&
    al_truthy(xaTrmpAgreeP(ttps, tail(head(cs)), env)) &&
    (xaTrmpConInP(head(cs), acc) === null))) {
    return xaTrmpScopeHits(tlow, ttps, env, tail(cs), cons(head(cs), acc));
  } else {
    return xaTrmpScopeHits(tlow, ttps, env, tail(cs), acc);
  }
}

/** Tests whether a constraint (by key) is in a list. */
export function xaTrmpConInP(c: unknown, cs: unknown): unknown {
  if ((cs === null)) {
    return null;
  } else if (al_equal(xaTrmpConKey(c), xaTrmpConKey(head(cs)))) {
    return true;
  } else {
    return xaTrmpConInP(c, tail(cs));
  }
}

/** Tests whether every parameter `env` binds agrees with the constraint argument in its position. */
export function xaTrmpAgreeP(ttps: unknown, args: unknown, env: unknown): unknown {
  if ((ttps === null)) {
    return true;
  } else if ((pairp(args) === null)) {
    return null;
  } else if (al_truthy((() => {
    const h = xaAvlGet(head(ttps), env);
    return (
      (h === null)
        ? true
        : al_or(xaTrmpWildP(tail(h)), () => al_equal(xaTrTyKey(tail(h)), xaTrTyKey(head(args))))
    );
  })())) {
    return xaTrmpAgreeP(tail(ttps), tail(args), env);
  } else {
    return null;
  }
}

/** Step 4: the bound tuple of the trait's parameters, or the determinacy diagnostic for the first unbound one. */
export function xaTrmpTupleOf(ttps: unknown, env: unknown, tdisp: unknown, mdisp: unknown): unknown {
  const ub = xaTrmpUnbound(ttps, env, null);
  if (pairp(ub)) {
    throw new Error(("Type error: cannot determine type parameter " + (head(ub) + (" of trait " + (tdisp + (" at call to " + (mdisp + "; annotate the expected result type")))))));
  } else {
    return xaTrmpEnvVals(ttps, env, null);
  }
}

/** Values `env` binds for each name, in order. */
export function xaTrmpEnvVals(ns: unknown, env: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    return xaTrmpEnvVals(tail(ns), env, cons(tail(xaAvlGet(head(ns), env)), acc));
  }
}

/** Name of the definition being rewritten (diagnostics), from the mode map. */
export function xaTrmpCurFn(tps: unknown): unknown {
  const h = xaAvlGet(" ?fn", tps);
  if ((h === null)) {
    return "this definition";
  } else {
    return tail(h);
  }
}

/** Tests whether a type tuple mentions a type variable of the definition being rewritten. */
export function xaTrmpTupleOpenP(tys: unknown, tps: unknown): unknown {
  if ((tys === null)) {
    return null;
  } else if (al_truthy(xaTrTyOpenP(head(tys), tps))) {
    return true;
  } else {
    return xaTrmpTupleOpenP(tail(tys), tps);
  }
}

/** Display of a constraint `(Trait T ...)`. */
export function xaTrmpConShow(tdisp: unknown, tys: unknown): unknown {
  return formatSexp(cons(stringToSymbol(tdisp), tys));
}

/**
 * Entailment of an open constraint inside a template: an in-scope constraint with the same key, or a
 * parameterized impl whose patterns match it and whose element constraints are themselves entailed.
 */
export function xaTrmpChkEntailed(tlow: unknown, tdisp: unknown, tys: unknown, tps: unknown, ctx: unknown): unknown {
  if (al_truthy(xaTrmpEntailedP(tlow, tys, tps, ctx, 0n))) {
    return true;
  } else {
    throw new Error(("Type error: constraint " + (xaTrmpConShow(tdisp, tys) + (" is not entailed in " + xaTrmpCurFn(tps)))));
  }
}

/**
 * Tests whether a constraint `(tlow tys ...)` holds inside a template: in scope, closed and implemented, or
 * matched by a parameterized impl of a Wave-T15 trait whose element constraints hold in turn (bounded depth).
 */
export function xaTrmpEntailedP(tlow: unknown, tys: unknown, tps: unknown, ctx: unknown, d: unknown): unknown {
  const h = xaAvlGet(" ?cons", tps);
  const trec = xaTrmpTrec(tlow, ctx);
  if ((d > xaTrDepthCap())) {
    return null;
  } else if ((al_truthy(h) && al_truthy(xaTrmpConInP(cons(tlow, tys), tail(h))))) {
    return true;
  } else if ((xaTrmpTupleOpenP(tys, tps) === null)) {
    return xaTrmpHasImplP(tlow, tys, ctx, 0n);
  } else if (((trec === null) || (xaTrmpMpTrecP(trec) === null))) {
    return xaTrmpEntailUnary(tlow, head(tys), tps, ctx, (d + 1n));
  } else {
    const pm = xaTrmpMatchPimpl(tys, xaTrmpPpOf(tlow, ctx));
    return (al_truthy(pm) ? xaTrmpEntailTcps(nth(1n, head(pm)), tail(pm), tps, ctx, (d + 1n)) : null);
  }
}

/** Each element constraint `(var trait ...)` of a matched parameterized impl, entailed at its bound type. */
export function xaTrmpEntailTcps(cps: unknown, env: unknown, tps: unknown, ctx: unknown, d: unknown): unknown {
  if ((pairp(cps) === null)) {
    return true;
  } else if (al_truthy(xaTrmpEntailTraits(tail(head(cps)), tail(xaAvlGet(head(head(cps)), env)), tps, ctx, d))) {
    return xaTrmpEntailTcps(tail(cps), env, tps, ctx, d);
  } else {
    return null;
  }
}

/** Each trait of a list entailed for one type inside a template. */
export function xaTrmpEntailTraits(trs: unknown, ty: unknown, tps: unknown, ctx: unknown, d: unknown): unknown {
  if ((pairp(trs) === null)) {
    return true;
  } else if (al_truthy(xaTrmpEntailedP1(stringDowncase(head(trs)), [ty], tps, ctx, d))) {
    return xaTrmpEntailTraits(tail(trs), ty, tps, ctx, d);
  } else {
    return null;
  }
}

/** Indirection keeping `xa-trmp-entailed-p` free of non-tail direct self-recursion. */
export function xaTrmpEntailedP1(tlow: unknown, tys: unknown, tps: unknown, ctx: unknown, d: unknown): unknown {
  return xaTrmpEntailedP(tlow, tys, tps, ctx, d);
}

/**
 * Entailment of an open single-parameter (Wave-T11) constraint the scope does not list: the parameterized impl of
 * the type's constructor (`p:`), or a matching Wave-T15 parameterized impl, exists AND each of its element
 * constraints is entailed in turn at the type arguments it binds.
 */
export function xaTrmpEntailUnary(tlow: unknown, ty: unknown, tps: unknown, ctx: unknown, d: unknown): unknown {
  const head_2 = ((pairp(ty) && al_truthy(xaProperListP(ty))) ? xaTrTyHead(ty) : null);
  const pr = ((head_2 === null) ? null : xaAvlGet(("p:" + xaTrK2(tlow, head_2)), ctx));
  const pm = ((pr === null) ? xaTrmpMatchPimpl([ty], xaTrmpPpOf(tlow, ctx)) : null);
  if ((!(pr === null))) {
    return (
      al_equal(xaListLen(nth(1n, tail(pr))), xaListLen(tail(ty)))
        ? xaTrmpEntailTcps(nth(0n, tail(pr)), xaTrmpZipAvl(nth(1n, tail(pr)), tail(ty), null), tps, ctx, d)
        : null
    );
  } else if ((!(pm === null))) {
    return xaTrmpEntailTcps(nth(1n, head(pm)), tail(pm), tps, ctx, d);
  } else {
    return null;
  }
}

/** Checks the projection-typed parameters of a resolved call once every trait parameter is bound. */
export function xaTrmpChkProjArgs(ps: unknown, tys: unknown, env: unknown, tps: unknown, ctx: unknown, mdisp: unknown, i: unknown): unknown {
  if (((pairp(ps) === null) || (pairp(tys) === null))) {
    return true;
  } else {
    const dt = tail(head(ps));
    const want = (al_truthy(xaTratHasProjP(dt, ctx)) ? xaTratFixTy(xaTrSubstEnv(dt, env), tps, ctx) : null);
    const got = head(tys);
    if ((al_truthy(want) &&
      (xaTratHasProjP(want, ctx) === null) &&
      (xaTrmpWildP(got) === null) &&
      (al_equal(xaTrTyKey(want), xaTrTyKey(got)) === null))) {
      throw new Error(("Type error: argument " + (al_str((i + 1n)) + (" of trait method " + (mdisp + (" expects " + (xaTrTyShow(want) + (" but got " + xaTrTyShow(got)))))))));
    } else {
      return xaTrmpChkProjArgs(tail(ps), tail(tys), env, tps, ctx, mdisp, (i + 1n));
    }
  }
}

/** Instantiates every declared parameter type of a method at the trait parameter binding `env`, projections fixed. */
export function xaTrmpInstPtys(ps: unknown, env: unknown, tps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpInstPtys(tail(ps), env, tps, ctx, cons(xaTratFixTy(xaTrSubstEnv(tail(head(ps)), env), tps, ctx), acc));
  }
}

/**
 * Resolves one call of a Wave-T15 trait method: checked matching of the arguments, the expected type, in-scope
 * constraints, then a concrete impl, the unique matching parameterized impl, or (inside a template, on an open
 * tuple) a typed stub. Returns `(form type state)` like `xa-tr-rw-method`.
 */
export function xaTrmpRwMethod(hn: unknown, args: unknown, tys: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const tlow = tail(xaAvlGet(("m:" + hn), ctx));
  const trec = xaTrmpTrec(tlow, ctx);
  const tdisp = nth(0n, trec);
  const ttps = xaTrmpTrecTps(trec);
  const mrec = xaTrFindMethod(nth(2n, trec), hn);
  const ps = nth(2n, mrec);
  const mdisp = nth(1n, mrec);
  const _ar = (
    al_equal(xaListLen(args), xaListLen(ps))
      ? true
      : (() => { throw new Error(("Type error: trait method " + (mdisp + (" expects " + (al_str(xaListLen(ps)) + " arguments"))))); })()
  );
  const tpset = xaStrListToAvl(ttps, null);
  const env0 = xaTrmpMatchArgs(ps, tys, tpset, null, mdisp, 0n, ctx);
  const env1 = xaTrmpMatchWant(nth(3n, mrec), xaTrmpWantGet(tps), tpset, env0, ctx);
  const env2 = xaTrmpScopeResolve(tlow, ttps, env1, tps);
  const tuple_2 = xaTrmpTupleOf(ttps, env2, tdisp, mdisp);
  const _pj = xaTrmpChkProjArgs(ps, tys, env2, tps, ctx, mdisp, 0n);
  const rty = xaTratFixTy(xaTrSubstEnv(nth(3n, mrec), env2), tps, ctx);
  if ((xaTrmpTupleOpenP(tuple_2, tps) === null)) {
    return xaTrmpRwConc(hn, args, tlow, tdisp, trec, tuple_2, rty, ctx, st);
  } else if (al_truthy(xaTrAbsP(tps))) {
    const _e = xaTrmpChkEntailed(tlow, tdisp, tuple_2, tps, ctx);
    return xaTrefStub(
      tlow,
      trec,
      mrec,
      xaTrmpInstPtys(ps, env2, tps, ctx, null),
      rty,
      args,
      tuple_2,
      tps,
      ctx,
      st
    );
  } else {
    return xaTrmpRwOpenLive(hn, args, tlow, tdisp, trec, tuple_2, rty, tps, ctx, st, mdisp);
  }
}

/**
 * An open tuple in live code (an unconstrained generic, a row-polymorphic function, or a specialization that keeps
 * a free parameter) is compiled once for every instantiation, so it must never become a runtime stub: it resolves
 * to the unique parameterized impl that covers every instantiation (instantiated with each impl variable bound to
 * an open type erased to `any`), or is rejected at compile time.
 */
export function xaTrmpRwOpenLive(hn: unknown, args: unknown, tlow: unknown, tdisp: unknown, trec: unknown, tuple_2: unknown, rty: unknown, tps: unknown, ctx: unknown, st: unknown, mdisp: unknown): unknown {
  const pm = xaTrmpMatchPimpl(tuple_2, xaTrmpPpOf(tlow, ctx));
  const env = (
    (pm === null)
      ? sym("fail")
      : xaTrmpEraseEnv(head(head(pm)), nth(1n, head(pm)), tuple_2, tail(pm), tps)
  );
  if (al_eq(env, sym("fail"))) {
    throw new Error(("Type error: trait method " + (mdisp + (" cannot be resolved at open type " + (xaTrmpConShow(tdisp, tuple_2) + (" in " + (xaTrmpCurFn(tps) + "; no impl covers every instantiation, so add a :where constraint")))))));
  } else {
    return xaTrmpRwConc(hn, args, tlow, tdisp, trec, xaTrmpPatsInst(head(head(pm)), env, null), rty, ctx, st);
  }
}

/**
 * Checks that a parameterized impl matched against an open tuple holds for every instantiation of the open
 * variables (no concrete position meets an open type, no constrained impl variable is bound to one) and returns
 * its binding with every open-bound impl variable erased to `any`; `'fail` otherwise.
 */
export function xaTrmpEraseEnv(pats: unknown, ivars: unknown, tys: unknown, env: unknown, tps: unknown): unknown {
  if (al_truthy(xaTrmpOpenCP(pats, tys, tps))) {
    return sym("fail");
  } else {
    return xaTrmpEraseLoop(ivars, env, tps);
  }
}

/** Tests whether some concrete pattern position of a match meets an open type. */
export function xaTrmpOpenCP(pats: unknown, tys: unknown, tps: unknown): unknown {
  if (((pats === null) || (pairp(tys) === null))) {
    return null;
  } else if ((al_eq(head(head(pats)), sym("c")) && al_truthy(xaTrTyOpenP(head(tys), tps)))) {
    return true;
  } else {
    return xaTrmpOpenCP(tail(pats), tail(tys), tps);
  }
}

/** Erases each impl variable bound to an open type to `any`, failing when that variable carries element constraints. */
export function xaTrmpEraseLoop(ivars: unknown, env: unknown, tps: unknown): unknown {
  if ((ivars === null)) {
    return env;
  } else {
    const nm = head(head(ivars));
    const h = xaAvlGet(nm, env);
    if (((h === null) || (xaTrTyOpenP(tail(h), tps) === null))) {
      return xaTrmpEraseLoop(tail(ivars), env, tps);
    } else if (pairp(tail(head(ivars)))) {
      return sym("fail");
    } else {
      return xaTrmpEraseLoop(tail(ivars), xaAvlPut(nm, sym("any"), env), tps);
    }
  }
}

/** Concrete tuple a pattern tuple denotes at an impl-variable binding (constructor heads as lowercase symbols). */
export function xaTrmpPatsInst(pats: unknown, env: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return reverse(acc);
  } else {
    const p = head(pats);
    return xaTrmpPatsInst(tail(pats), env, cons(
      (al_eq(head(p), sym("v")) ? tail(xaAvlGet(nth(1n, p), env)) : (al_eq(head(p), sym("c")) ? nth(1n, p) : cons(stringToSymbol(nth(1n, p)), xaTrmpEnvVals(tail(tail(p)), env, null)))),
      acc
    ));
  }
}

/**
 * Typed stub of a trait call on an open tuple inside a template's abstract check copy (`xa-tr-stub-call` with
 * the parameter types already instantiated).
 */
export function xaTrmpStubCall(mrec: unknown, ptys: unknown, rty: unknown, args: unknown): unknown {
  const fty = [sym("fn"), ptys, rty, xaTrStubCaps(nth(4n, mrec))];
  const lam = [
    sym("lambda"),
    xaTrStubParams(ptys, 0n, null),
    sym("->"),
    rty,
    [sym("error"), ("unreachable trait method stub " + nth(1n, mrec))]
  ];
  const tmps = xaTrStubTmps(args, 0n, null);
  return [
    sym("let"),
    tmps,
    [
      sym("let"),
      [[sym("__xat_stub"), [sym("__xa_uniq"), null, lam, [sym("quote"), fty]]]],
      cons(sym("funcall"), cons(sym("__xat_stub"), xaTrBinderSyms(tmps, null)))
    ]
  ];
}

/**
 * Concrete resolution of a fully bound tuple: the concrete impl helper, else an instance of the unique matching
 * parameterized impl (element constraints and supertrait obligations checked per instance).
 */
export function xaTrmpRwConc(hn: unknown, args: unknown, tlow: unknown, tdisp: unknown, trec: unknown, tuple_2: unknown, rty: unknown, ctx: unknown, st: unknown): unknown {
  const ident = xaTrmpTupleIdent(tuple_2);
  const im = ((ident === null) ? null : xaAvlGet(("im:" + xaTrK3(tlow, ident, hn)), ctx));
  const pm = (al_truthy(im) ? null : xaTrmpMatchPimpl(tuple_2, xaTrmpPpOf(tlow, ctx)));
  if ((!(im === null))) {
    return [cons(stringToSymbol(tail(im)), args), rty, st];
  } else if ((pm === null)) {
    return xaTrmpNoImpl(tdisp, tuple_2, ctx);
  } else {
    const rec = head(pm);
    const _sd = xaTrmpChkNotSeeded(rec, tdisp, tlow, ctx);
    const ivars = nth(1n, rec);
    const itys = xaTrEnvTys(ivars, tail(pm), null);
    const _el = xaTrChkImpls(ivars, itys, ctx);
    const _sp = xaTrmpChkConcSupers(xaTrmpTrecSmaps(trec), tuple_2, tdisp, ctx);
    const comp = xaTrmpTupleComp(tuple_2, null);
    const _c = (
      (comp === null)
        ? (() => { throw new Error(("Type error: types " + (xaTrmpTupleShow(tuple_2) + (" cannot instantiate trait " + tdisp)))); })()
        : true
    );
    const tmpl = xaTrBimplName(tlow, nth(4n, rec), hn);
    const own = xaAvlGet(("io:" + tmpl), ctx);
    const spec = xaTrImplNameC(tlow, comp, hn);
    const st1 = xaTrEnqueue(tmpl, spec, [ident], itys, tail(pm), ((own === null) ? null : tail(own)), st);
    return [cons(stringToSymbol(spec), args), rty, st1];
  }
}

/** Section 2.9 missing-impl diagnostic. */
export function xaTrmpNoImpl(tdisp: unknown, tuple_2: unknown, ctx: unknown): unknown {
  if ((tail(tuple_2) === null)) {
    throw new Error(("Type error: type " + (xaTrTyDispOf(head(tuple_2), ctx) + (" does not implement trait " + tdisp))));
  } else {
    throw new Error(("Type error: types " + (xaTrmpTupleShow(tuple_2) + (" do not implement trait " + tdisp))));
  }
}

/**
 * Tests whether a concrete tuple implements a trait: a concrete impl, or the unique matching parameterized impl
 * whose element constraints hold in turn (the Wave-T11 test for a trait that is not a Wave-T15 trait).
 */
export function xaTrmpHasImplP(tlow: unknown, tys: unknown, ctx: unknown, d: unknown): unknown {
  const trec = xaTrmpTrec(tlow, ctx);
  if ((trec === null)) {
    return null;
  } else if ((xaTrmpMpTrecP(trec) === null)) {
    return ((tail(tys) === null) ? xaTrHasImplP(tlow, head(tys), ctx, d) : null);
  } else if ((d > xaTrDepthCap())) {
    return null;
  } else if (al_truthy(xaSbHasP(("i:" + xaTrK2(tlow, xaTrmpTupleIdent(tys))), ctx))) {
    return true;
  } else {
    const pm = xaTrmpMatchPimpl(tys, xaTrmpPpOf(tlow, ctx));
    return (
      al_truthy(pm)
        ? xaTrHasCpsP(nth(1n, head(pm)), xaTrEnvTys(nth(1n, head(pm)), tail(pm), null), ctx, (d + 1n))
        : null
    );
  }
}

/** Re-checks the supertrait obligations of a trait at the concrete tuple one parameterized impl is instantiated at. */
export function xaTrmpChkConcSupers(sm: unknown, tuple_2: unknown, tdisp: unknown, ctx: unknown): unknown {
  if ((sm === null)) {
    return true;
  } else {
    const req = xaTrmpPick(tuple_2, tail(head(sm)), null);
    if (al_truthy(xaTrmpHasImplP(head(head(sm)), req, ctx, 0n))) {
      return xaTrmpChkConcSupers(tail(sm), tuple_2, tdisp, ctx);
    } else {
      throw new Error(("Type error: " + (((tail(req) === null) ? "type " : "types ") + (((tail(req) === null) ? xaTrTyShow(head(req)) : xaTrmpTupleShow(req)) + (" must implement supertrait " + (xaTrTraitDisp(head(head(sm)), ctx) + (" required by " + tdisp)))))));
    }
  }
}

/** The constraint tail of a generic header after `:where`, or nil. */
export function xaTrmpSplitWhere(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    al_equal(stringDowncase(al_str(head(ps))), ":where"))) {
    return tail(ps);
  } else {
    return xaTrmpSplitWhere(tail(ps));
  }
}

/** Tests whether a constraint is an equality constraint `(= (Assoc T ...) T)`. */
export function xaTrmpEqConP(c: unknown): unknown {
  return (
    pairp(c) &&
    (symbolp(head(c)) && (al_bool((!(head(c) === null))) && al_equal(al_str(head(c)), "=")))
  );
}

/**
 * Parses the `:where` constraints of a header against the generic's type parameters `alltp`: returns
 * `(unary multi eqs)` where `unary` lists `(var trait-disp)` for a single-parameter constraint on a bare header
 * variable (the shorthand's meaning), `multi` every other trait constraint as `(trait-low . args)` and `eqs` the
 * equality constraints as `(projection . type)`.
 */
export function xaTrmpWhereCons(cs: unknown, fname: unknown, alltp: unknown, ctx: unknown, un: unknown, mu: unknown, eqs: unknown): unknown {
  if ((pairp(cs) === null)) {
    return [reverse(un), reverse(mu), reverse(eqs)];
  } else {
    const c = head(cs);
    if (al_truthy(xaTrmpEqConP(c))) {
      if ((al_truthy(xaProperListP(c)) &&
        al_equal(xaListLen(c), 3n) &&
        al_truthy(xaTratProjP(nth(1n, c), ctx)))) {
        return xaTrmpWhereCons(tail(cs), fname, alltp, ctx, un, mu, cons(cons(nth(1n, c), nth(2n, c)), eqs));
      } else {
        throw new Error(("Type error: malformed equality constraint " + (formatSexp(c) + (" in " + fname))));
      }
    } else if (((
      pairp(c)
        ? (
          al_truthy(xaProperListP(c))
            ? (symbolp(head(c)) && (al_bool((!(head(c) === null))) && pairp(tail(c))))
            : null
        )
        : null
    ) === null)) {
      throw new Error(("Type error: invalid constraint " + (formatSexp(c) + (" in " + fname))));
    } else {
      const c_2 = cons(head(c), head(xaTrefSplitArgs(tail(c))));
      const tdisp = al_str(head(c_2));
      const tlow = stringDowncase(tdisp);
      const trec = xaTrmpTrec(tlow, ctx);
      const _k = (
        (trec === null)
          ? (() => { throw new Error(("Type error: unknown trait " + (tdisp + (" in constraint of " + fname)))); })()
          : true
      );
      const _a = xaTrmpChkArity(tdisp, xaTrmpTrecN(trec), xaListLen(tail(c_2)));
      const a1 = nth(1n, c_2);
      const unary = (
        (tail(tail(c_2)) === null)
          ? (
            symbolp(a1)
              ? ((!(a1 === null)) ? xaStrInListP(stringDowncase(al_str(a1)), alltp) : null)
              : null
          )
          : null
      );
      if (al_truthy(unary)) {
        return xaTrmpWhereCons(tail(cs), fname, alltp, ctx, cons([stringDowncase(al_str(a1)), tdisp], un), mu, eqs);
      } else {
        return xaTrmpWhereCons(tail(cs), fname, alltp, ctx, un, cons(cons(tlow, tail(c_2)), mu), eqs);
      }
    }
  }
}

/** Header type variables a constraint list mentions (anywhere in its arguments). */
export function xaTrmpConsVars(cs: unknown, alltp: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xaTrmpConsVars(tail(cs), alltp, xaTrmpVarsIn([tail(head(cs))], alltp, acc));
  }
}

/** Header type variables occurring in a list of type expressions, accumulated into `acc` (no duplicates). */
export function xaTrmpVarsIn(stk: unknown, alltp: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (symbolp(head(stk))) {
    const s = ((head(stk) === null) ? "" : stringDowncase(al_str(head(stk))));
    return xaTrmpVarsIn(tail(stk), alltp, ((al_truthy(xaStrInListP(s, alltp)) && (xaStrInListP(s, acc) === null)) ? cons(s, acc) : acc));
  } else if (pairp(head(stk))) {
    return xaTrmpVarsIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), alltp, acc);
  } else {
    return xaTrmpVarsIn(tail(stk), alltp, acc);
  }
}

/**
 * Merges the shorthand constraints, the unary `:where` constraints and the variables the other constraints
 * mention into one `((var trait-disp ...) ...)` list in header declaration order: the constrained parameters a
 * specialization is keyed by.
 */
export function xaTrmpMergeCps(alltp: unknown, cps0: unknown, un: unknown, mvars: unknown, acc: unknown): unknown {
  if ((alltp === null)) {
    return reverse(acc);
  } else {
    const v = head(alltp);
    const h = xaTrCpAssoc(v, cps0);
    const ts = xaAppendFast(((h === null) ? null : tail(h)), xaTrmpUnTraits(v, un, null));
    return xaTrmpMergeCps(tail(alltp), cps0, un, mvars, (
      (al_truthy(h) || pairp(ts) || al_truthy(xaStrInListP(v, mvars)))
        ? cons(cons(v, ts), acc)
        : acc
    ));
  }
}

/** Trait names the unary `:where` constraints give one variable. */
export function xaTrmpUnTraits(v: unknown, un: unknown, acc: unknown): unknown {
  if ((un === null)) {
    return reverse(acc);
  } else if (al_equal(v, head(head(un)))) {
    return xaTrmpUnTraits(v, tail(un), cons(nth(1n, head(un)), acc));
  } else {
    return xaTrmpUnTraits(v, tail(un), acc);
  }
}

/**
 * Header ambiguity check (Decision A10): every header type variable of a constrained generic must occur in a
 * parameter type or the return type outside projection arguments.
 */
export function xaTrmpChkHdrDetermined(alltp: unknown, ptys: unknown, ret: unknown, fname: unknown, ctx: unknown): unknown {
  if ((alltp === null)) {
    return true;
  } else if ((al_truthy(xaTrmpMentionsP(ptys, head(alltp), ctx)) ||
    al_truthy(xaTrmpMentionsP(ret, head(alltp), ctx)))) {
    return xaTrmpChkHdrDetermined(tail(alltp), ptys, ret, fname, ctx);
  } else {
    throw new Error(("Type error: type parameter " + (head(alltp) + (" of " + (fname + " is not determined by its parameters or result (it appears only in :where or inside projections)")))));
  }
}

/**
 * Projection entailment of a signature: every projection over header variables needs a constraint (with its
 * supertrait closure) of the trait owning the associated type at the same arguments.
 */
export function xaTrmpChkProjEntail(stk: unknown, cl: unknown, alltp: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((pairp(head(stk)) === null)) {
    return xaTrmpChkProjEntail(tail(stk), cl, alltp, ctx);
  } else if ((al_truthy(xaTratProjP(head(stk), ctx)) && pairp(xaTrmpVarsIn([tail(head(stk))], alltp, null)))) {
    const p = head(stk);
    const tlow = xaTratOwner(stringDowncase(al_str(head(p))), ctx);
    if (al_truthy(xaTrmpConInP(cons(tlow, tail(p)), cl))) {
      return xaTrmpChkProjEntail(cons(tail(p), tail(stk)), cl, alltp, ctx);
    } else {
      throw new Error(("Type error: projection " + (stringDowncase(formatSexp(p)) + (" requires a " + (xaTrmpConShow(xaTrTraitDisp(tlow, ctx), tail(p)) + (" constraint on " + xaTrTyShow(nth(1n, p))))))));
    }
  } else {
    return xaTrmpChkProjEntail(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), cl, alltp, ctx);
  }
}

/** Rejects a projection in a signature outside a trait-constrained scope (a plain definition). */
export function xaTrmpChkNoProj(ptys: unknown, ret: unknown, fname: unknown, ctx: unknown): unknown {
  const p = xaTrmpFirstProj([ptys, ret], ctx);
  if ((p === null)) {
    return true;
  } else {
    throw new Error(("Type error: projection " + (stringDowncase(formatSexp(p)) + " used outside a trait-constrained scope")));
  }
}

/** First projection inside a list of type expressions, or nil. */
export function xaTrmpFirstProj(stk: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaTrmpFirstProj(tail(stk), ctx);
  } else if (al_truthy(xaTratProjP(head(stk), ctx))) {
    return head(stk);
  } else {
    return xaTrmpFirstProj(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ctx);
  }
}

/**
 * Signature analysis of one constrained generic `(def (f a b :where ...) ...)`: returns `(cps multi eqs)` with
 * `cps` the merged constrained parameters, after the ambiguity and projection-entailment checks.
 */
export function xaTrmpGenericCons(hdr: unknown, fname: unknown, alltp: unknown, cps0: unknown, ps: unknown, ret: unknown, ctx: unknown): unknown {
  if (((xaSbHasP(" ?hasat", ctx) === null) &&
    ((pairp(hdr) ? xaTrmpSplitWhere(tail(hdr)) : null) === null))) {
    const _hd = ((cps0 === null) ? true : xaTrmpChkHdrDetermined(alltp, xaTrmpPtys(ps, null), ret, fname, ctx));
    return [cps0, null, null];
  } else {
    return xaTrmpGenericCons1(hdr, fname, alltp, cps0, ps, ret, ctx);
  }
}

/** Full path of `xa-trmp-generic-cons` for a header with `:where` constraints or a program with associated types. */
export function xaTrmpGenericCons1(hdr: unknown, fname: unknown, alltp: unknown, cps0: unknown, ps: unknown, ret: unknown, ctx: unknown): unknown {
  const wc = xaTrmpWhereCons((pairp(hdr) ? xaTrmpSplitWhere(tail(hdr)) : null), fname, alltp, ctx, null, null, null);
  const mu = nth(1n, wc);
  const eqs = nth(2n, wc);
  const mvars = xaTrmpVarsIn([xaTrmpEqTypes(eqs, null)], alltp, xaTrmpConsVars(mu, alltp, null));
  const cps = xaTrmpMergeCps(alltp, cps0, nth(0n, wc), mvars, null);
  const ptys = xaTrmpPtys(ps, null);
  if ((cps === null)) {
    const _np = xaTrmpChkNoProj(ptys, ret, fname, ctx);
    return [null, null, null];
  } else {
    const _hd = xaTrmpChkHdrDetermined(alltp, ptys, ret, fname, ctx);
    const cl = xaTrmpCloseCons(xaAppendFast(xaTrmpUnaryCons(cps, null), mu), ctx);
    const _pe = xaTrmpChkProjEntail([ptys, ret, xaTrmpEqTypes(eqs, null)], cl, alltp, ctx);
    return [cps, mu, eqs];
  }
}

/** Both sides of every equality constraint, as one list of types. */
export function xaTrmpEqTypes(eqs: unknown, acc: unknown): unknown {
  if ((eqs === null)) {
    return acc;
  } else {
    return xaTrmpEqTypes(tail(eqs), cons(head(head(eqs)), cons(tail(head(eqs)), acc)));
  }
}

/** Rewrites the arguments of an `if`: the test with no expected type, both branches with the form's own. */
export function xaTrmpRwIfArgs(args: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  if ((pairp(args) === null)) {
    return [args, null, st];
  } else {
    const rt = xaTrRwExpr(head(args), env, xaTrmpWantClear(tps), ctx, st);
    const rb = xaTrmpRwKeep(tail(args), env, tps, ctx, nth(2n, rt), null, null);
    return [cons(nth(0n, rt), nth(0n, rb)), cons(nth(1n, rt), nth(1n, rb)), nth(2n, rb)];
  }
}

/** Expected type of a `bind` / `mv-let` producer: `(values T1 ...)` when every binder is typed, else nil. */
export function xaTrmpValuesWant(bnds: unknown): unknown {
  const ts = (al_truthy(xaProperListP(bnds)) ? xaTrmpPtys(bnds, null) : null);
  if ((pairp(ts) && (xaStrInListP("nil", xaTrmpNilMarks(ts, null)) === null))) {
    return cons(sym("values"), ts);
  } else {
    return null;
  }
}

/** Marks each element of a type list `"nil"` when absent, for the all-typed test. */
export function xaTrmpNilMarks(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xaTrmpNilMarks(tail(ts), cons(((head(ts) === null) ? "nil" : "t"), acc));
  }
}

/** Rewrites each expression of a list under the same mode map (expected type kept): the branches of an `if`. */
export function xaTrmpRwKeep(xs: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown, tacc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return [reverse(acc), reverse(tacc), st];
  } else {
    const r = xaTrRwExpr(head(xs), env, tps, ctx, st);
    return xaTrmpRwKeep(tail(xs), env, tps, ctx, nth(2n, r), cons(nth(0n, r), acc), cons(nth(1n, r), tacc));
  }
}

/**
 * Checked matching of a constrained generic's arguments (used when it carries `:where` multi-parameter or
 * equality constraints), failing at the first contradiction.
 */
export function xaTrmpMatchGargs(ps: unknown, tys: unknown, tpset: unknown, env: unknown, fname: unknown, i: unknown, ctx: unknown): unknown {
  if (((pairp(ps) === null) || (pairp(tys) === null))) {
    return env;
  } else {
    const dt = ((pairp(head(ps)) && pairp(tail(head(ps)))) ? nth(1n, head(ps)) : null);
    const env1 = xaTrmpMatch(dt, head(tys), tpset, env, ctx);
    if (al_eq(env1, sym("fail"))) {
      throw new Error(("Type error: argument " + (al_str((i + 1n)) + (" of constrained generic " + (fname + (" expects " + (xaTrTyShow(xaTrSubstEnv(dt, env)) + (" but got " + xaTrTyShow(head(tys))))))))));
    } else {
      return xaTrmpMatchGargs(tail(ps), tail(tys), tpset, env1, fname, (i + 1n), ctx);
    }
  }
}

/**
 * Checks the multi-parameter and equality constraints of one constrained generic call at the binding `benv`:
 * inside a template an open constraint must be entailed, otherwise each must have an impl; each equality
 * constraint must hold after projection normalization.
 */
export function xaTrmpChkGcons(mu: unknown, eqs: unknown, benv: unknown, tps: unknown, ctx: unknown, fname: unknown): unknown {
  const _m = xaTrmpChkGconsMu(mu, benv, tps, ctx);
  return xaTrmpChkGconsEq(eqs, benv, tps, ctx, fname);
}

/** Multi-parameter constraint loop of `xa-trmp-chk-gcons`. */
export function xaTrmpChkGconsMu(mu: unknown, benv: unknown, tps: unknown, ctx: unknown): unknown {
  if ((mu === null)) {
    return true;
  } else {
    const tlow = head(head(mu));
    const tdisp = xaTrTraitDisp(tlow, ctx);
    const args = xaTrmpFixList(tail(head(mu)), benv, tps, ctx, null);
    const _c = (al_truthy(xaTrmpTupleOpenP(args, tps)) ? xaTrmpChkEntailed(tlow, tdisp, args, tps, ctx) : (al_truthy(xaTrmpHasImplP(tlow, args, ctx, 0n)) ? true : xaTrmpNoImpl(tdisp, args, ctx)));
    return xaTrmpChkGconsMu(tail(mu), benv, tps, ctx);
  }
}

/** Instantiates each type of a list at `benv` and fixes its projections. */
export function xaTrmpFixList(tys: unknown, benv: unknown, tps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpFixList(tail(tys), benv, tps, ctx, cons(xaTratFixTy(xaTrSubstEnv(head(tys), benv), tps, ctx), acc));
  }
}

/** Equality constraint loop of `xa-trmp-chk-gcons`. */
export function xaTrmpChkGconsEq(eqs: unknown, benv: unknown, tps: unknown, ctx: unknown, fname: unknown): unknown {
  if ((eqs === null)) {
    return true;
  } else {
    const raw = xaTrSubstEnv(head(head(eqs)), benv);
    const lhs = xaTratFixTy(raw, tps, ctx);
    const rhs = xaTratFixTy(xaTrSubstEnv(tail(head(eqs)), benv), tps, ctx);
    if (al_equal(xaTrTyKey(lhs), xaTrTyKey(rhs))) {
      return xaTrmpChkGconsEq(tail(eqs), benv, tps, ctx, fname);
    } else {
      throw new Error(("Type error: " + (xaTrTyShow(raw) + (" is " + (xaTrTyShow(lhs) + (", but " + (fname + (" requires " + xaTrTyShow(rhs)))))))));
    }
  }
}

/** True when every synthetic Skolem symbol `__xat_at_*` occurring inside `stk` is declared in caller mode map `tps`. */
export function xaTrmpSkolemsBoundP(stk: unknown, tps: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaTrmpSkolemsBoundP(rem, tps);
    } else if (symbolp(x)) {
      const nm = stringDowncase(al_str(x));
      if ((al_truthy(stringEqAt(nm, 0n, xaTratSkolemPfx())) && (xaSbHasP(nm, tps) === null))) {
        return null;
      } else {
        return xaTrmpSkolemsBoundP(rem, tps);
      }
    } else if (pairp(x)) {
      return xaTrmpSkolemsBoundP(cons(head(x), cons(tail(x), rem)), tps);
    } else {
      return xaTrmpSkolemsBoundP(rem, tps);
    }
  }
}

/**
 * Resolves a call of a constrained generic to its monomorphized instance (or, inside a check copy, to the
 * callee's check copy): Wave-T11 unification, or checked matching when the generic carries `:where`
 * multi-parameter or equality constraints; then the expected type fixes still-unbound (return-only) parameters.
 * In abstract mode (`__xat__chk`), preserves associated-type and return-only return types via `__xa_uniq` so `gtyp`
 * never erases unbound callee Skolem or return-only parameters to gradual `any`.
 */
export function xaTrmpRwGeneric(hn: unknown, args: unknown, tys: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const g = tail(xaAvlGet(("g:" + hn), ctx));
  const ps = nth(2n, g);
  const cps = nth(8n, g);
  const tpset = nth(9n, g);
  const mu = xaNthSafe(12n, g);
  const eqs = xaNthSafe(13n, g);
  const _ar = (
    al_equal(xaListLen(args), xaListLen(ps))
      ? true
      : (() => { throw new Error(("Type error: constrained generic " + (hn + (" expects " + (al_str(xaListLen(ps)) + " arguments"))))); })()
  );
  const tyenv0 = (
    (al_truthy(mu) || al_truthy(eqs))
      ? xaTrmpMatchGargs(ps, tys, tpset, null, hn, 0n, ctx)
      : xaTrUnifyParams(ps, tys, tpset, null)
  );
  const wset = (
    (al_truthy(mu) || al_truthy(eqs))
      ? tpset
      : xaTrmpRetOnlySet(nth(10n, g), xaTrmpPtys(ps, null), ctx, null)
  );
  const tyenv = (
    (al_truthy(nth(3n, g)) && al_truthy(wset))
      ? xaTrmpMatchWant(nth(4n, g), xaTrmpWantGet(tps), wset, tyenv0, ctx)
      : tyenv0
  );
  const tyargs = xaTrCpTypes(cps, tyenv, hn, null);
  const rty = xaTratFixTy((al_truthy(nth(3n, g)) ? xaTrInstTy(nth(4n, g), tyenv, tpset) : null), tps, ctx);
  const benv = xaTrBindCps(cps, tyargs, null);
  if (al_truthy(xaTrAbsP(tps))) {
    const _en = xaTrChkEntail(cps, tyargs, tps, ctx, hn);
    const _mu = xaTrmpChkGcons(mu, eqs, benv, tps, ctx, hn);
    const econs = xaNthSafe(14n, g);
    const esig = ((econs === null) ? null : xaTrefGenSigma(econs, benv, tps, ctx, null));
    const rty1 = (((rty === null) || (esig === null)) ? rty : xaTrefSubst(rty, esig));
    const call = xaTrefWrapCharge(xaTrefGenCharge(g, benv, tps, ctx), cons(stringToSymbol(xaTrChkName(hn)), args));
    const needTy = (
      al_truthy(rty1)
        ? (
          al_truthy(nth(3n, g))
            ? (
              (!(pairp(rty1) && symbolp(head(rty1)) && al_equal(stringDowncase(al_str(head(rty1))), "values")))
                ? (
                  al_truthy(xaTrmpSkolemsBoundP([rty1], tps))
                    ? al_or(
                      xaTratHasProjP(nth(4n, g), ctx),
                      () => al_bool((!(xaTrmpRetOnlySet(nth(10n, g), xaTrmpPtys(ps, null), ctx, null) === null)))
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return [(al_truthy(needTy) ? [sym("__xa_uniq"), null, call, [sym("quote"), rty1]] : call), rty1, st];
  } else {
    const idents = xaTrCpIdents(tyargs, cps, hn, null);
    const _im = xaTrChkImpls(cps, tyargs, ctx);
    const _mu = xaTrmpChkGcons(mu, eqs, benv, tps, ctx, hn);
    const effenv = xaTrefSpecEffenv(
      xaNthSafe(14n, g),
      xaTrefBangNames(nth(11n, g), null),
      xaTrmpSpecEnv(tyenv, ctx),
      hn,
      ctx
    );
    const rty1 = (((rty === null) || (effenv === null)) ? rty : xaTrefSubst(rty, effenv));
    const spec = xaTrSpecName(hn, xaTrCpComps(tyargs, cps, hn, null));
    const st1 = xaTrEnqueue(hn, spec, idents, tyargs, null, xaTrxuGenOwner(hn, ctx), st);
    return [cons(stringToSymbol(spec), args), rty1, st1];
  }
}

/**
 * Type parameters no parameter type mentions (return-only), as an AVL set: the only ones the expected type may
 * fix for a generic whose constraints are all single-parameter (Section 2.6.1 N = 1 parity).
 */
export function xaTrmpRetOnlySet(alltp: unknown, ptys: unknown, ctx: unknown, acc: unknown): unknown {
  if ((alltp === null)) {
    return acc;
  } else if (al_truthy(xaTrmpMentionsP(ptys, head(alltp), ctx))) {
    return xaTrmpRetOnlySet(tail(alltp), ptys, ctx, acc);
  } else {
    return xaTrmpRetOnlySet(tail(alltp), ptys, ctx, xaAvlPut(head(alltp), true, acc));
  }
}

/**
 * Closed in-scope constraints of a template or default copy: its unary bounds, its multi-parameter constraints
 * and the `dc:` constraints Pass A recorded for an inherited default method, under the supertrait closure.
 */
export function xaTrmpScopeCons(fnlow: unknown, g: unknown, ctx: unknown): unknown {
  const dc = xaAvlGet(("dc:" + fnlow), ctx);
  return xaTrmpCloseCons(xaAppendFast(
    ((g === null) ? null : xaAppendFast(xaTrmpUnaryCons(nth(8n, g), null), xaNthSafe(12n, g))),
    ((dc === null) ? null : tail(dc))
  ), ctx);
}

/** Puts one entry into a mode map only when its value is non-nil. */
export function xaTrmpPutSome(k: unknown, v: unknown, tps: unknown): unknown {
  if ((v === null)) {
    return tps;
  } else {
    return xaAvlPut(k, v, tps);
  }
}

/**
 * Mode map of an ordinary definition: its name for diagnostics and, for an inherited default method, the
 * in-scope constraints of its impl (Section 2.6 step 3).
 */
export function xaTrmpDefTps(fnlow: unknown, tps: unknown, ctx: unknown): unknown {
  const dc = xaAvlGet(("dc:" + fnlow), ctx);
  return xaTrmpPutSome(" ?cons", ((dc === null) ? null : tail(dc)), xaAvlPut(" ?fn", fnlow, tps));
}

/** Equality constraints as `((normalized-projection-key . type) ...)`, the shape `xa-trat-skolemize` reads. */
export function xaTrmpEqKeys(eqs: unknown, tps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((eqs === null)) {
    return reverse(acc);
  } else {
    return xaTrmpEqKeys(tail(eqs), tps, ctx, cons(cons(xaTrTyKey(xaTrmpNormProt(head(head(eqs)), tps, ctx)), tail(head(eqs))), acc));
  }
}

/**
 * Mode map of a template's abstract check copy: diagnostics name, in-scope constraints, equality constraints,
 * the synthetic parameters of its open projections (with their bounds) and a `" ?sub"` whose `" ?fix"` entry
 * skolemizes local annotations. Returns `(mode-map . synthetic-header-symbols)`.
 */
export function xaTrmpChkTps(fnlow: unknown, g: unknown, tps0: unknown, ctx: unknown): unknown {
  const tps1 = xaTrmpPutSome(" ?cons", xaTrmpScopeCons(fnlow, g, ctx), xaAvlPut(" ?fn", fnlow, tps0));
  if ((xaSbHasP(" ?hasat", ctx) === null)) {
    return cons(tps1, null);
  } else {
    const tps2 = xaTrmpPutSome(" ?eqs", xaTrmpEqKeys(xaNthSafe(13n, g), tps1, ctx, null), tps1);
    const projs = xaTratCollectProjs(
      [
        nth(2n, g),
        nth(4n, g),
        nth(7n, g),
        xaTrmpConsProjs(tail(xaAvlGet(" ?cons", tps1)), ctx, null),
        xaTrmpEqRhs(xaNthSafe(13n, g), null)
      ],
      tps2,
      ctx,
      null,
      null
    );
    const sk = xaTratAddSkolems(xaTrmpNormList(projs, tps2, ctx, null), tps2, ctx, null);
    return cons(xaAvlPut(" ?sub", xaAvlPut(" ?fix", cons(ctx, head(sk)), null), head(sk)), tail(sk));
  }
}

/**
 * Every projection `(Assoc T ...)` an in-scope constraint induces (one per associated type of its trait), so a
 * check copy declares a synthetic parameter for a projection a called method returns without the template ever
 * writing it.
 */
export function xaTrmpConsProjs(cs: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(cs) === null)) {
    return acc;
  } else {
    const r = xaTrmpTrec(head(head(cs)), ctx);
    return xaTrmpConsProjs(tail(cs), ctx, ((r === null) ? acc : xaTrmpAssocApps(xaTrmpTrecAssocs(r), tail(head(cs)), acc)));
  }
}

/** `(assoc . args)` for each associated type declaration of a list. */
export function xaTrmpAssocApps(as: unknown, args: unknown, acc: unknown): unknown {
  if ((pairp(as) === null)) {
    return acc;
  } else {
    return xaTrmpAssocApps(tail(as), args, cons(cons(stringToSymbol(head(head(as))), args), acc));
  }
}

/** Right-hand sides of equality constraints `((projection . T) ...)`. */
export function xaTrmpEqRhs(eqs: unknown, acc: unknown): unknown {
  if ((pairp(eqs) === null)) {
    return acc;
  } else {
    return xaTrmpEqRhs(tail(eqs), cons(tail(head(eqs)), acc));
  }
}

/** Normalizes each type of a list, the type parameters of `tps` protected (`xa-trmp-norm-prot`). */
export function xaTrmpNormList(tys: unknown, tps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xaTrmpNormList(tail(tys), tps, ctx, cons(xaTrmpNormProt(head(tys), tps, ctx), acc));
  }
}

/**
 * Normalizes a type's projections with every bound type parameter of `tps` protected: a parameter is hidden behind
 * a reserved placeholder while impls are selected, so `(Elem a)` over a generic `a` never resolves against the impl
 * of a declared type `A` (type names are case-insensitive), then restored.
 */
export function xaTrmpNormProt(ty: unknown, tps: unknown, ctx: unknown): unknown {
  if (al_truthy(xaTrTyOpenP(ty, tps))) {
    return xaTrmpTvUnhide(xaTratNormalize(xaTrmpTvHide(ty, tps), ctx, null));
  } else {
    return xaTratNormalize(ty, ctx, null);
  }
}

/** Reserved placeholder prefix of a protected type parameter (`__xat_` names are reserved to the compiler). */
export function xaTrmpTvPfx(): unknown {
  return "__xat_tv_";
}

/**
 * Replaces each type parameter of `tps` inside a type by its placeholder; a `(struct X)` reference names a
 * declared type and is kept.
 */
export function xaTrmpTvHide(ty: unknown, tps: unknown): unknown {
  if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    const s = al_str(ty);
    if (((al_len(s) > 0n) &&
      (al_equal(al_at(s, 0n), 32n) === null) &&
      al_truthy(xaSbHasP(stringDowncase(s), tps)))) {
      return stringToSymbol((xaTrmpTvPfx() + s));
    } else {
      return ty;
    }
  } else if (al_truthy(xaTrStructRefP(ty))) {
    return ty;
  } else if (pairp(ty)) {
    return cons(xaTrmpTvHide1(head(ty), tps), xaTrmpTvHide1(tail(ty), tps));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-trmp-tv-hide` free of non-tail direct self-recursion. */
export function xaTrmpTvHide1(ty: unknown, tps: unknown): unknown {
  return xaTrmpTvHide(ty, tps);
}

/** Restores every placeholder of `xa-trmp-tv-hide` to its type parameter. */
export function xaTrmpTvUnhide(ty: unknown): unknown {
  if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    const s = al_str(ty);
    const n = al_len(xaTrmpTvPfx());
    if (((al_len(s) > n) && al_equal(al_sub(s, 0n, n), xaTrmpTvPfx()))) {
      return stringToSymbol(al_sub(s, n, al_len(s)));
    } else {
      return ty;
    }
  } else if (pairp(ty)) {
    return cons(xaTrmpTvUnhide1(head(ty)), xaTrmpTvUnhide1(tail(ty)));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-trmp-tv-unhide` free of non-tail direct self-recursion. */
export function xaTrmpTvUnhide1(ty: unknown): unknown {
  return xaTrmpTvUnhide(ty);
}

/** Fixes the projections of every declared parameter type of a binder list. */
export function xaTrmpFixParams(ps: unknown, tps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaTrmpFixParams(tail(ps), tps, ctx, cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(head(p), cons(xaTratFixTy(nth(1n, p), tps, ctx), tail(tail(p))))
          : p
      ),
      acc
    ));
  }
}

/**
 * Substitution map of a specialization, with the `" ?fix"` entry normalizing the projections it exposes when
 * the program declares associated types.
 */
export function xaTrmpSpecEnv(tyenv: unknown, ctx: unknown): unknown {
  if (al_truthy(xaSbHasP(" ?hasat", ctx))) {
    return xaAvlPut(" ?fix", cons(ctx, null), tyenv);
  } else {
    return tyenv;
  }
}

/** Mode map of a specialization's body: substitution, diagnostics name and in-scope constraints instantiated. */
export function xaTrmpSpecTps(fnlow: unknown, g: unknown, tyenv: unknown, tps0: unknown, ctx: unknown): unknown {
  return xaTrmpPutSome(" ?cons", xaTrmpSubstCons(xaTrmpScopeCons(fnlow, g, ctx), tyenv, null), xaAvlPut(" ?fn", fnlow, xaAvlPut(" ?sub", tyenv, tps0)));
}

/** Instantiates the arguments of each constraint of a list at a substitution. */
export function xaTrmpSubstCons(cs: unknown, env: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else {
    return xaTrmpSubstCons(tail(cs), env, cons(cons(head(head(cs)), xaTrmpSubstAll(tail(head(cs)), env, null)), acc));
  }
}

/** Substitutes every type of a list. */
export function xaTrmpSubstAll(tys: unknown, env: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    return xaTrmpSubstAll(tail(tys), env, cons(xaTratSubstSub(head(tys), env), acc));
  }
}

/** Metadata record of a Wave-T15 trait the unit declares, from its validated trait table record. */
export function xaTrmpMeta2Trait(tlow: unknown, trec: unknown): unknown {
  return xaAppendFast(
    [
      sym("__xa_trait_meta2"),
      tlow,
      nth(0n, trec),
      xaTrmpTrecTps(trec),
      xaTrmpMeta2Methods(nth(2n, trec), null),
      xaTrmpTrecSmaps(trec),
      xaTrmpMeta2Assocs(xaTrmpTrecAssocs(trec), null),
      xaTrmpDefaulted(nth(2n, trec), null)
    ],
    xaTrefMeta2TraitSlot(trec)
  );
}

/** Method tuples of a meta2 trait record (the contract slot always present). */
export function xaTrmpMeta2Methods(recs: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    return xaTrmpMeta2Methods(tail(recs), cons([nth(1n, r), xaTrMetaParams(nth(2n, r), null), nth(3n, r), nth(4n, r), xaNthSafe(6n, r)], acc));
  }
}

/** Associated type tuples `("<assoc>" ("<bound>" ...))` of a meta2 trait record. */
export function xaTrmpMeta2Assocs(as: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    return xaTrmpMeta2Assocs(tail(as), cons([head(head(as)), nth(2n, head(as))], acc));
  }
}

/** Names of the methods of a trait that carry a default body. */
export function xaTrmpDefaulted(recs: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else if ((xaNthSafe(7n, head(recs)) === null)) {
    return xaTrmpDefaulted(tail(recs), acc);
  } else {
    return xaTrmpDefaulted(tail(recs), cons(nth(0n, head(recs)), acc));
  }
}

/**
 * Tests whether an impl form publishes a meta2 record: several target positions, an associated type binding, a
 * bare-variable position, a Wave-T15 trait known to this unit, or a Wave-T18 effect slot. The last test reads the
 * impl form alone, so an effectful impl of a trait a sibling unit declares keeps its effects in the interface
 * instead of the effect-free Wave-T11 record, which importers would read as pure.
 */
export function xaTrmpMeta2ImplP(f: unknown, ctx: unknown): unknown {
  const h = xaTrmpImplHdr(f);
  const trec = (
    (pairp(h) && symbolp(head(h)) && (!(head(h) === null)))
      ? xaTrmpTrec(stringDowncase(al_str(head(h))), ctx)
      : null
  );
  return (
    pairp(h)
      ? (
        pairp(tail(h))
          ? (
            pairp(tail(tail(h)))
              ? true
              : al_or(
                (al_truthy(trec) ? xaTrmpMpTrecP(trec) : null),
                () => al_or(
                  xaTrmpHasAssocP((al_truthy(xaTrmpPimplFormP(f)) ? tail(tail(tail(f))) : tail(tail(f)))),
                  () => al_or(
                    (al_truthy(xaTrmpPimplFormP(f)) ? symbolp(nth(1n, h)) : null),
                    () => pairp(xaTrefMeta2ImplSlot(f))
                  )
                )
              )
          )
          : null
      )
      : null
  );
}

/**
 * Declaration-only discovery of one impl's record (`xa-xif-discover-traits-impls`): patterns, published method
 * names, variable constraints and associated type bindings, read from the impl form alone (no trait or type
 * reference is resolved, so a sibling's trait or type stays a plain name).
 */
export function xaTrmpMeta2Impl(f: unknown, ctx: unknown): unknown {
  const pimpl = xaTrmpPimplFormP(f);
  const h = xaTrmpImplHdr(f);
  const tlow = stringDowncase(al_str(head(h)));
  const ivars = (al_truthy(pimpl) ? xaTrmpIfaceIvars(xaTrefPimplTparams(nth(1n, f)), null) : null);
  const ivs = xaTrmpCars(ivars, null);
  const pats = xaTrmpIfacePats(tail(h), ivs, null);
  const comp = (al_truthy(pimpl) ? xaTrmpIfacePcomp(pats, null) : xaTrmpTupleComp(tail(h), null));
  const body = (al_truthy(pimpl) ? tail(tail(tail(f))) : tail(tail(f)));
  const sa = xaTrmpSplitAssocs(body, null, null);
  if ((comp === null)) {
    return null;
  } else {
    return xaAppendFast(
      [
        sym("__xa_impl_meta2"),
        tlow,
        pats,
        xaTrmpIfaceInhMethods(xaTrmpIfaceMethods(tail(sa), tlow, comp, pimpl, null), tlow, comp, pimpl, ctx),
        ivars,
        xaTrmpIfaceBinds(head(sa), null)
      ],
      xaTrefMeta2ImplSlot(f)
    );
  }
}

/**
 * A concrete impl's published method list extended with the trait's defaulted methods the impl inherits (their
 * helpers are compiled in this unit too); a parameterized impl's inherited methods are per-instance templates.
 */
export function xaTrmpIfaceInhMethods(ms: unknown, tlow: unknown, comp: unknown, pimpl: unknown, ctx: unknown): unknown {
  const r = (al_truthy(pimpl) ? null : xaTrmpTrec(tlow, ctx));
  if ((r === null)) {
    return ms;
  } else {
    return xaTrmpInhLoop(xaTrmpDefaulted(nth(2n, r), null), ms, tlow, comp, ms);
  }
}

/** Appends `(name helper)` for each defaulted method name the method list lacks. */
export function xaTrmpInhLoop(dfs: unknown, ms: unknown, tlow: unknown, comp: unknown, acc: unknown): unknown {
  if ((pairp(dfs) === null)) {
    return acc;
  } else if (al_truthy(xaTrmpMsHasP(xaTrBaseName(head(dfs)), ms))) {
    return xaTrmpInhLoop(tail(dfs), ms, tlow, comp, acc);
  } else {
    return xaTrmpInhLoop(tail(dfs), ms, tlow, comp, xaAppendFast(acc, [[xaTrBaseName(head(dfs)), xaTrImplNameC(tlow, comp, xaTrBaseName(head(dfs)))]]));
  }
}

/** Tests whether a published method list names a method. */
export function xaTrmpMsHasP(nm: unknown, ms: unknown): unknown {
  if ((pairp(ms) === null)) {
    return null;
  } else if (al_equal(head(head(ms)), nm)) {
    return true;
  } else {
    return xaTrmpMsHasP(nm, tail(ms));
  }
}

/**
 * Interface `def`s of a unit's impls plus, for each concrete Wave-T15 impl of a trait declared in the same unit,
 * one `def` per defaulted method it inherits, at its helper name with the trait's parameters instantiated at the
 * impl's targets, so a sibling calling an inherited method links against a published `S` stub.
 */
export function xaTrmpIfaceAddInherited(forms: unknown, defs: unknown): unknown {
  return xaTrmpInhDefs(forms, forms, defs);
}

/** Walk of `xa-trmp-iface-add-inherited`. */
export function xaTrmpInhDefs(fs: unknown, forms: unknown, acc: unknown): unknown {
  if ((pairp(fs) === null)) {
    return acc;
  } else {
    const f = head(fs);
    const ok = (
      al_truthy(xaTrmImplFormP(f))
        ? (al_truthy(xaTrmpIfaceMpImplP(f)) ? al_bool((xaTrmpPimplFormP(f) === null)) : null)
        : null
    );
    const h = (al_truthy(ok) ? xaTrmpImplHdr(f) : null);
    const tf = (
      (al_truthy(h) && symbolp(head(h)))
        ? xaTrmpFindTraitForm(stringDowncase(al_str(head(h))), forms)
        : null
    );
    return xaTrmpInhDefs(tail(fs), forms, ((tf === null) ? acc : xaAppendFast(acc, xaTrmpInhStubs(f, h, tf))));
  }
}

/** The `(trait ...)` form of a unit declaring a trait, or nil. */
export function xaTrmpFindTraitForm(tlow: unknown, fs: unknown): unknown {
  if ((pairp(fs) === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    symbolp(head(head(fs))) &&
    al_equal(stringDowncase(al_str(head(head(fs)))), "trait") &&
    pairp(tail(head(fs))) &&
    pairp(nth(1n, head(fs))) &&
    symbolp(head(nth(1n, head(fs)))) &&
    al_equal(stringDowncase(al_str(head(nth(1n, head(fs))))), tlow))) {
    return head(fs);
  } else {
    return xaTrmpFindTraitForm(tlow, tail(fs));
  }
}

/**
 * Inherited-method `def`s of one concrete impl `f` (header `h`) of the trait form `tf`: the trait's parameters and
 * the impl's `(:type Assoc T)` bindings are both substituted, so a stub never names an associated type, and the
 * trait's effect parameters are instantiated at the impl's effect arguments (`xa-tref-sig-tail`).
 */
export function xaTrmpInhStubs(f: unknown, h: unknown, tf: unknown): unknown {
  const tlow = stringDowncase(al_str(head(h)));
  const comp = xaTrmpTupleComp(tail(h), null);
  const env0 = xaTrmpZipAvl(xaTrLows(xaTrefHdrTypes(tail(nth(1n, tf)), null), null), tail(h), null);
  const env = xaTrmpBindEnv(xaTrmpIfaceBinds(head(xaTrmpSplitAssocs(tail(tail(f)), null, null)), null), env0);
  const have = xaTrmpIfaceMethods(tail(tail(f)), tlow, comp, null, null);
  const sg = xaTrxuImplSigma(f, xaTrefHdrEvars(tail(nth(1n, tf)), null));
  if ((comp === null)) {
    return null;
  } else {
    return xaTrmpInhStubLoop(tail(tail(tf)), have, tlow, comp, env, sg, null);
  }
}

/** Adds each `("<assoc>" T)` binding to a substitution under its lowercase name and its unqualified base name. */
export function xaTrmpBindEnv(bs: unknown, env: unknown): unknown {
  if ((bs === null)) {
    return env;
  } else {
    return xaTrmpBindEnv(tail(bs), xaAvlPut(
      xaTrBaseName(head(head(bs))),
      nth(1n, head(bs)),
      xaAvlPut(head(head(bs)), nth(1n, head(bs)), env)
    ));
  }
}

/** One `def` per default member of a trait body the impl does not define. */
export function xaTrmpInhStubLoop(ms: unknown, have: unknown, tlow: unknown, comp: unknown, env: unknown, sg: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else {
    const d = head(ms);
    const nm = (
      (pairp(d) &&
        symbolp(head(d)) &&
        al_truthy(xaProperListP(d)) &&
        pairp(tail(d)) &&
        pairp(tail(tail(d))) &&
        al_truthy(xaTrmDefHeadP(stringDowncase(al_str(head(d))))))
        ? xaTrBaseName(stringDowncase(al_str(xaDefHdrName(nth(1n, d)))))
        : null
    );
    return xaTrmpInhStubLoop(tail(ms), have, tlow, comp, env, sg, (
      ((nm === null) || al_truthy(xaTrmpMsHasP(nm, have)))
        ? acc
        : cons(
          cons(
            sym("def"),
            cons(
              stringToSymbol(xaTrImplNameC(tlow, comp, nm)),
              xaTrefSigTail(xaTrSubstEnv(tail(tail(d)), env), sg)
            )
          ),
          acc
        )
    ));
  }
}

/** `("<var>" "<trait>" ...)` entries of an impl's variable declarations, lowercased. */
export function xaTrmpIfaceIvars(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xaTrmpIfaceIvars(tail(ps), cons([stringDowncase(al_str(head(ps)))], acc));
  } else if ((pairp(head(ps)) && al_truthy(xaProperListP(head(ps))) && symbolp(head(head(ps))))) {
    return xaTrmpIfaceIvars(tail(ps), cons(xaTrLows(head(ps), null), acc));
  } else {
    return xaTrmpIfaceIvars(tail(ps), acc);
  }
}

/** Published patterns of an impl's targets: a variable symbol, a `(ctor var ...)` list, or a concrete key string. */
export function xaTrmpIfacePats(tys: unknown, ivs: unknown, acc: unknown): unknown {
  if ((pairp(tys) === null)) {
    return reverse(acc);
  } else {
    const ty = head(tys);
    const nm = xaTrTyname(ty);
    return xaTrmpIfacePats(tail(tys), ivs, cons(
      ((al_truthy(nm) && al_truthy(xaStrInListP(nm, ivs))) ? stringToSymbol(nm) : ((pairp(ty) && pairp(ivs) && symbolp(head(ty))) ? xaTrSyms(xaTrLows(ty, null), null) : xaTrTyKey(ty))),
      acc
    ));
  }
}

/** Mangled component of published patterns, the parameterized-impl naming contract. */
export function xaTrmpIfacePcomp(pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    const p = head(pats);
    const c = (stringp(p) ? xaTrZenc(p) : (pairp(p) ? xaTrZenc(al_str(head(p))) : "zv"));
    return xaTrmpIfacePcomp(tail(pats), ((acc === null) ? c : (acc + ("__" + c))));
  }
}

/** `("<method>" "<mangled>")` pairs of the methods an impl block defines. */
export function xaTrmpIfaceMethods(ds: unknown, tlow: unknown, comp: unknown, pimpl: unknown, acc: unknown): unknown {
  if ((pairp(ds) === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const nm = (
      (pairp(d) &&
        symbolp(head(d)) &&
        pairp(tail(d)) &&
        symbolp(nth(1n, d)) &&
        (!(nth(1n, d) === null)) &&
        al_truthy(xaTrmDefHeadP(stringDowncase(al_str(head(d))))))
        ? xaTrBaseName(stringDowncase(al_str(nth(1n, d))))
        : null
    );
    return xaTrmpIfaceMethods(tail(ds), tlow, comp, pimpl, (
      (nm === null)
        ? acc
        : cons([nm, (al_truthy(pimpl) ? xaTrBimplName(tlow, comp, nm) : xaTrImplNameC(tlow, comp, nm))], acc)
    ));
  }
}

/** `("<assoc>" <type>)` pairs of an impl's associated type bindings. */
export function xaTrmpIfaceBinds(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaProperListP(head(es))) &&
    al_equal(xaListLen(head(es)), 3n) &&
    symbolp(nth(1n, head(es))))) {
    return xaTrmpIfaceBinds(tail(es), cons([stringDowncase(al_str(nth(1n, head(es)))), nth(2n, head(es))], acc));
  } else {
    return xaTrmpIfaceBinds(tail(es), acc);
  }
}

/** Metadata record of one impl form: meta2 when it qualifies, else the Wave-T11 record. */
export function xaTrmpImplMetaAny(f: unknown, hdr: unknown, ctx: unknown): unknown {
  if (al_truthy(xaTrmpMeta2ImplP(f, ctx))) {
    return xaTrmpMeta2Impl(f, ctx);
  } else {
    return xaTrImplAnyMeta(f, hdr);
  }
}

/** Metadata record of one trait the unit declares: meta2 for a Wave-T15 trait, else the Wave-T11 record. */
export function xaTrmpTraitMetaAny(tlow: unknown, ctx: unknown): unknown {
  const trec = xaTrmpTrec(tlow, ctx);
  if ((al_truthy(trec) && al_truthy(xaTrmpMpTrecP(trec)))) {
    return xaTrmpMeta2Trait(tlow, trec);
  } else {
    return xaTrTraitMeta(tlow, ctx);
  }
}

/** Tests whether a metadata list carries a meta2 record. */
export function xaTrmpHasMeta2P(ms: unknown): unknown {
  if ((pairp(ms) === null)) {
    return null;
  } else if ((pairp(head(ms)) &&
    symbolp(head(head(ms))) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(ms)))), "__xa_trait_meta2", "__xa_impl_meta2")))) {
    return true;
  } else {
    return xaTrmpHasMeta2P(tail(ms));
  }
}

/**
 * Rebuilds a Wave-T15 trait record (and its member names) from a sibling unit's `__xa_trait_meta2` record. The
 * defaulted-method list rides in slot 7: those bodies are unit-local, so an impl here must define each of them.
 */
export function xaTrmpSeedTrait2(f: unknown, ctx: unknown): unknown {
  const tlow = nth(1n, f);
  const tps = nth(3n, f);
  const recs = xaTrmpSeedMethods2(nth(4n, f), tps, null);
  const smaps = nth(5n, f);
  const assocs = xaTrmpSeedAssocs(nth(6n, f), null);
  const rec = xaTrefTrecWithEff(
    [
      nth(2n, f),
      head(tps),
      recs,
      xaTrmpIdentNames(smaps, xaListLen(tps), null),
      tps,
      smaps,
      assocs,
      nth(7n, f)
    ],
    (pairp(xaNthSafe(8n, f)) ? tail(nth(8n, f)) : null)
  );
  return xaTratAddNames(assocs, tlow, xaTrAddMethods(recs, tlow, xaAvlPut(("t:" + tlow), rec, ctx)));
}

/** Method records of a seeded meta2 trait. */
export function xaTrmpSeedMethods2(ms: unknown, tps: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const m = head(ms);
    const ps = xaTrSeedParams(nth(1n, m), null);
    return xaTrmpSeedMethods2(tail(ms), tps, cons(
      [
        stringDowncase(nth(0n, m)),
        nth(0n, m),
        ps,
        nth(2n, m),
        nth(3n, m),
        xaTrDispIdx(ps, head(tps), 0n),
        xaNthSafe(4n, m),
        null,
        null
      ],
      acc
    ));
  }
}

/** Associated type declarations of a seeded meta2 trait. */
export function xaTrmpSeedAssocs(as: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    return xaTrmpSeedAssocs(tail(as), cons([head(head(as)), head(head(as)), nth(1n, head(as))], acc));
  }
}

/** Internal pattern of one published pattern. */
export function xaTrmpUnpubPat(p: unknown): unknown {
  if (stringp(p)) {
    return [sym("c"), stringToSymbol(p)];
  } else if (pairp(p)) {
    return cons(sym("k"), xaTrLows(p, null));
  } else {
    return [sym("v"), stringDowncase(al_str(p))];
  }
}

/** Internal patterns of a published pattern list. */
export function xaTrmpUnpubPats(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaTrmpUnpubPats(tail(ps), cons(xaTrmpUnpubPat(head(ps)), acc));
  }
}

/** Target type expression one published pattern stands for (display and component computation). */
export function xaTrmpPatType(p: unknown): unknown {
  if (stringp(p)) {
    return stringToSymbol(p);
  } else if (pairp(p)) {
    return p;
  } else {
    return p;
  }
}

/** Display tuple of published patterns. */
export function xaTrmpPatTypes(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaTrmpPatTypes(tail(ps), cons(xaTrmpPatType(head(ps)), acc));
  }
}

/**
 * Registers a sibling unit's `__xa_impl_meta2` record: a concrete tuple dispatches like a local impl (its
 * helpers named by the shared contract), a parameterized one is recorded for coherence and rejected at
 * instantiation, since its templates are not published; both join the local overlap check.
 */
export function xaTrmpSeedImpl2(f: unknown, ctx: unknown): unknown {
  const tlow = nth(1n, f);
  const trec = xaTrmpTrec(tlow, ctx);
  const pats = xaTrmpUnpubPats(nth(2n, f), null);
  const tys = xaTrmpPatTypes(nth(2n, f), null);
  const tydisp = ((tail(tys) === null) ? xaTrTyShow(head(tys)) : xaTrmpTupleShow(tys));
  const binds = xaTrmpSeedBinds(nth(5n, f), null);
  const ctx1 = xaTrefSeedImpl(f, tlow, trec, pats, tys, xaTrmpNoteIp(tlow, pats, tydisp, ctx));
  if ((trec === null)) {
    return ctx1;
  } else if (pairp(nth(4n, f))) {
    return xaTrmpRegPimpl([tlow, nth(0n, trec), pats, tys, tydisp, xaTrmpSeedIvars(nth(4n, f), null), binds, null], ctx1);
  } else {
    const ident = xaTrmpTupleIdent(tys);
    return xaAvlPut(
      ("ab:" + xaTrK2(tlow, ident)),
      binds,
      xaTrRegImplMethods(
        nth(2n, trec),
        tlow,
        ident,
        xaTrmpTupleComp(tys, null),
        xaAvlPut(("i:" + xaTrK2(tlow, ident)), tydisp, ctx1)
      )
    );
  }
}

/**
 * Lowercase supertrait names of one `:super` spec: a bare name, an applied `(Eq a)` header, or a list of applied
 * headers `((Convert a b) (Convert b a))`, prepended to `acc` (interface triggers).
 */
export function xaTrmpSuperSpecNames(sp: unknown, acc: unknown): unknown {
  if ((symbolp(sp) && (!(sp === null)))) {
    return cons(stringDowncase(al_str(sp)), acc);
  } else if ((pairp(sp) && symbolp(head(sp)) && (!(head(sp) === null)))) {
    return cons(stringDowncase(al_str(head(sp))), acc);
  } else if ((pairp(sp) && pairp(head(sp)))) {
    return xaTrmpSuperSpecList(sp, acc);
  } else {
    return acc;
  }
}

/** Names of each applied header of a supertrait list. */
export function xaTrmpSuperSpecList(es: unknown, acc: unknown): unknown {
  if ((pairp(es) === null)) {
    return acc;
  } else if ((pairp(head(es)) && symbolp(head(head(es))) && (!(head(head(es)) === null)))) {
    return xaTrmpSuperSpecList(tail(es), cons(stringDowncase(al_str(head(head(es)))), acc));
  } else {
    return xaTrmpSuperSpecList(tail(es), acc);
  }
}

/**
 * An old-shape `__xa_impl_meta` record of a sibling (published before the sibling saw the trait's record) for a
 * Wave-T15 trait still joins that trait's overlap and supertrait target list.
 */
export function xaTrmpSeedNoteOld(f: unknown, trec: unknown, ctx: unknown): unknown {
  if (al_truthy(xaTrmpMpTrecP(trec))) {
    return xaTrmpNoteIp(nth(1n, f), [[sym("c"), stringToSymbol(nth(2n, f))]], nth(2n, f), ctx);
  } else {
    return ctx;
  }
}

/** `((var trait-disp ...) ...)` declarations of a seeded parameterized impl. */
export function xaTrmpSeedIvars(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaTrmpSeedIvars(tail(es), cons(cons(head(head(es)), tail(head(es))), acc));
  }
}

/** `((assoc . type) ...)` bindings of a seeded impl. */
export function xaTrmpSeedBinds(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaTrmpSeedBinds(tail(es), cons(cons(head(head(es)), nth(1n, head(es))), acc));
  }
}

/**
 * Fails when a call would instantiate a parameterized impl seeded from a sibling unit that published no template
 * (`__xa_pimpl_meta`) for it, with the sibling's refusal reason when it recorded one.
 */
export function xaTrmpChkNotSeeded(rec: unknown, tdisp: unknown, tlow: unknown, ctx: unknown): unknown {
  if ((nth(4n, rec) === null)) {
    const why = xaTrxuPimplRefusal(tlow, xaTrmpPatternsComp(nth(0n, rec), null), ctx);
    if (al_truthy(why)) {
      return xaTrxuRefused(tdisp, nth(2n, rec), why);
    } else {
      throw new Error(("Type error: " + (tdisp + (" " + (nth(2n, rec) + " from a sibling unit is a template; instantiating it here needs template transport")))));
    }
  } else {
    return true;
  }
}

/**
 * Cross-unit default rule: an impl of a seeded trait defines every defaulted method itself unless the trait's unit
 * published the default (`__xa_tdef_meta`, inherited through `xa-trxu-inherit-x`).
 */
export function xaTrmpChkSeededDefaults(dl: unknown, seen: unknown, tdisp: unknown, tlow: unknown, ctx: unknown): unknown {
  if ((pairp(dl) === null)) {
    return true;
  } else if ((al_truthy(xaSbHasP(head(dl), seen)) ||
    al_truthy(xaTrxuTdefKnownP(tlow, head(dl), ctx)) ||
    al_truthy(xaSbHasP(("tdn:" + xaTrK2(tlow, xaTrBaseName(head(dl)))), ctx)))) {
    return xaTrmpChkSeededDefaults(tail(dl), seen, tdisp, tlow, ctx);
  } else {
    throw new Error(("Impl error: default method " + (head(dl) + (" of trait " + (tdisp + " is defined in another unit; define it in this impl")))));
  }
}

