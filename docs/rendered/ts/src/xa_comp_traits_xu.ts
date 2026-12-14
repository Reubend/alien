// [Alien pure view (ts) | 114 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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

/**
 * Name of the template one default method of a trait is published under: the shared naming contract's z-encoded
 * trait and method base name, in the reserved `__xat_` namespace no source definition can take.
 */
export function xaTrxuTdefName(tlow: unknown, m: unknown): unknown {
  return ("__xat_tdef_" + (xaTrZenc(tlow) + ("_" + xaTrZenc(xaTrBaseName(stringDowncase(m))))));
}

/** Tests whether a lowered name is a default-method template. */
export function xaTrxuTdefNameP(nm: unknown): unknown {
  return (stringp(nm) && (al_bool((al_len(nm) > 11n)) && al_equal(al_sub(nm, 0n, 11n), "__xat_tdef_")));
}

/** Tests whether a head names a parameterized-impl transport record or its refusal. */
export function xaTrxuPimplHeadP(h: unknown): unknown {
  return xaStrIn(h, "__xa_pimpl_meta", "__xa_pimpl_none");
}

/** Tests whether a head names a default-method transport record or its refusal. */
export function xaTrxuTdefHeadP(h: unknown): unknown {
  return xaStrIn(h, "__xa_tdef_meta", "__xa_tdef_none");
}

/**
 * Records the variant field types of a sibling ADT from its `__xa_data_meta` (`vf:` entries, as a local `data`
 * declaration does): slot 3 names each variant's fields, slot 6 keeps their raw types under the slot 5 type
 * parameters. Pass B then types a sibling's variant arguments and wraps its nullary `(C)` at an expected instance
 * (`xa-trdyn-null-wrap`); the checker still proves the callee a generated constructor. No `acc:` entry is added: a
 * sibling accessor's result is instantiated from its interface stub (`xa-trxu-xf-ty`), never read as an open `a`.
 */
export function xaTrxuSeedVfields(f: unknown, tlow: unknown, ctx: unknown): unknown {
  const vs = xaNthSafe(3n, f);
  const raws = xaNthSafe(6n, f);
  const tps = xaNthSafe(5n, f);
  if (((pairp(vs) === null) ||
    (pairp(raws) === null) ||
    (xaAsmProperListP(tps) === null) ||
    (xaTrxuStrsP(tps) === null))) {
    return ctx;
  } else {
    return xaTrxuNoteVfields(tlow, xaTrxuMetaVdecls(vs, raws, null), xaTrLowList(tps, null), ctx);
  }
}

/** `vf:<variant>` field records of rebuilt sibling variant declarations `(C (field T) ...)`. */
export function xaTrxuNoteVfields(tlow: unknown, vds: unknown, tvs: unknown, ctx: unknown): unknown {
  if ((vds === null)) {
    return ctx;
  } else {
    return xaTrxuNoteVfields(tlow, tail(vds), tvs, xaTrmpNoteFields(("vf:" + stringDowncase(al_str(head(head(vds))))), tlow, tvs, tail(head(vds)), ctx));
  }
}

/**
 * Variant declarations `(C (field T) ...)` rebuilt from a data meta's descriptors `("c" tag (field ...) ...)` and raw
 * variants `("c" T ...)`, pairing them by name; a variant whose field names and types disagree in count is skipped.
 */
export function xaTrxuMetaVdecls(vs: unknown, raws: unknown, acc: unknown): unknown {
  if (((pairp(vs) === null) || (pairp(raws) === null))) {
    return reverse(acc);
  } else {
    const v = head(vs);
    const r = head(raws);
    const ok = (
      pairp(v)
        ? (
          stringp(head(v))
            ? (
              pairp(tail(v))
                ? (
                  pairp(r)
                    ? (
                      stringp(head(r))
                        ? (
                          al_equal(head(v), head(r))
                            ? (
                              al_truthy(xaAsmProperListP(xaNthSafe(2n, v)))
                                ? (
                                  al_truthy(xaAsmProperListP(tail(r)))
                                    ? al_equal(xaListLen(xaNthSafe(2n, v)), xaListLen(tail(r)))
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
    return xaTrxuMetaVdecls(tail(vs), tail(raws), (
      al_truthy(ok)
        ? cons(cons(stringToSymbol(head(v)), xaTrxuZipFields(xaNthSafe(2n, v), tail(r), null)), acc)
        : acc
    ));
  }
}

/** `(name type)` field entries from parallel name and raw type lists. */
export function xaTrxuZipFields(ns: unknown, ts: unknown, acc: unknown): unknown {
  if (((ns === null) || (ts === null))) {
    return reverse(acc);
  } else {
    return xaTrxuZipFields(tail(ns), tail(ts), cons([head(ns), head(ts)], acc));
  }
}

/** Tests whether a metadata form is any Wave-T18E transport record. */
export function xaTrxuMetaP(m: unknown): unknown {
  const h = xaMpatHn(m);
  return al_or(xaTrxuPimplHeadP(h), () => xaTrxuTdefHeadP(h));
}

/** Lowercase names of the traits a unit declares at its top level (module flattening already ran). */
export function xaTrxuOwnTraits(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(xaMpatHn(head(forms)), "trait") &&
    pairp(tail(head(forms))) &&
    pairp(nth(1n, head(forms))) &&
    symbolp(head(nth(1n, head(forms)))) &&
    (!(head(nth(1n, head(forms))) === null)))) {
    return xaTrxuOwnTraits(tail(forms), cons(stringDowncase(al_str(head(nth(1n, head(forms))))), acc));
  } else {
    return xaTrxuOwnTraits(tail(forms), acc);
  }
}

/**
 * Pass A result `(forms . ctx)` extended with one default-method template per defaulted method of every trait the
 * unit declares, and the `" ?tdefs"` list `((trait method template) ...)` the template planner reads back.
 */
export function xaTrxuPassAPost(forms: unknown, r: unknown): unknown {
  const ts = xaTrxuOwnTraits(forms, null);
  if ((ts === null)) {
    return r;
  } else {
    const tr = xaTrxuTdefTraits(ts, tail(r), null, null);
    if ((head(tr) === null)) {
      return r;
    } else {
      return cons(xaAppendFast(head(r), head(tr)), xaAvlPut(" ?tdefs", tail(tr), tail(r)));
    }
  }
}

/** Walks the declared traits: `(templates . infos)`. */
export function xaTrxuTdefTraits(ts: unknown, ctx: unknown, defs: unknown, infos: unknown): unknown {
  if ((ts === null)) {
    return cons(reverse(defs), reverse(infos));
  } else {
    const trec = xaTrmpTrec(head(ts), ctx);
    const r = (
      (trec === null)
        ? cons(defs, infos)
        : xaTrxuTdefMethods(nth(2n, trec), head(ts), trec, defs, infos)
    );
    return xaTrxuTdefTraits(tail(ts), ctx, head(r), tail(r));
  }
}

/** Adds the template of each defaulted method record of one trait. */
export function xaTrxuTdefMethods(recs: unknown, tlow: unknown, trec: unknown, defs: unknown, infos: unknown): unknown {
  if ((recs === null)) {
    return cons(defs, infos);
  } else if ((xaNthSafe(7n, head(recs)) === null)) {
    return xaTrxuTdefMethods(tail(recs), tlow, trec, defs, infos);
  } else {
    const m = xaTrBaseName(nth(0n, head(recs)));
    const nm = xaTrxuTdefName(tlow, m);
    return xaTrxuTdefMethods(tail(recs), tlow, trec, cons(xaTrxuTdefDef(nm, tlow, trec, head(recs)), defs), cons([tlow, m, nm], infos));
  }
}

/**
 * The default-method template of one method record: a constrained generic over the trait's own parameters (`(a T)`
 * for one parameter, `a b :where (T a b)` for several or when the trait declares effect parameters, which then
 * follow its type parameters, `a !e :where (T a !e)`, as rule 10 requires), with the method's parameters, return
 * type, capability clause, `requires`/`ensures` clauses and body exactly as the trait declares them.
 */
export function xaTrxuTdefDef(nm: unknown, tlow: unknown, trec: unknown, mrec: unknown): unknown {
  const tps = xaTrmpTrecTps(trec);
  const eps = xaTrefTrecEps(trec);
  const vs = xaAppendFast(xaMacStrsToSyms(tps, null), xaMacStrsToSyms(eps, null));
  const hdr = (
    ((tail(tps) === null) && (eps === null))
      ? [stringToSymbol(nm), [stringToSymbol(head(tps)), stringToSymbol(tlow)]]
      : xaAppendFast(
        cons(stringToSymbol(nm), vs),
        [stringToSymbol(":where"), cons(stringToSymbol(tlow), vs)]
      )
  );
  const ps = xaTrDefaultParams(nth(2n, mrec), null, null, null);
  const cap = xaTrDefaultCaps(nth(4n, mrec));
  const body = xaAppendFast(xaTrCarryCtrs(xaNthSafe(6n, mrec), null, null), nth(7n, mrec));
  const tail_2 = ((cap === null) ? body : cons(cap, body));
  return cons(sym("defun"), cons(hdr, cons(ps, cons(sym("->"), cons(nth(3n, mrec), tail_2)))));
}

/**
 * Drops the default-method templates from a unit's forms before its own Pass B: they exist only to be published
 * (and planned), never compiled or checked in the declaring unit, whose impls inherit defaults through Pass A.
 */
export function xaTrxuDropTdefs(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrxuTdefNameP(xaTgxDefName(xaTgxUnwrap(head(forms)))))) {
    return xaTrxuDropTdefs(tail(forms), acc);
  } else {
    return xaTrxuDropTdefs(tail(forms), cons(head(forms), acc));
  }
}

/** Tests whether any form of a list is a default-method template. */
export function xaTrxuHasTdefsP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if (al_truthy(xaTrxuTdefNameP(xaTgxDefName(xaTgxUnwrap(head(forms)))))) {
    return true;
  } else {
    return xaTrxuHasTdefsP(tail(forms));
  }
}

/** Forms without default-method templates, sharing the input list when it holds none. */
export function xaTrxuStripTdefs(forms: unknown): unknown {
  if (al_truthy(xaTrxuHasTdefsP(forms))) {
    return xaTrxuDropTdefs(forms, null);
  } else {
    return forms;
  }
}

/**
 * Cheap gate extension of `xa-tgx-maybe-p`: a parameterized impl or a trait with a default method may need
 * publishing.
 */
export function xaTrxuMaybeFormP(hn: unknown, f: unknown): unknown {
  if (al_equal(hn, "impl")) {
    return xaTrPimplFormP(f);
  } else if (al_equal(hn, "trait")) {
    return xaTrxuAnyDmethodP(tail(tail(f)));
  } else {
    return null;
  }
}

/** Tests whether a trait body holds a default method entry. */
export function xaTrxuAnyDmethodP(ms: unknown): unknown {
  if ((pairp(ms) === null)) {
    return null;
  } else if (al_truthy(xaTrDmethodP(head(ms)))) {
    return true;
  } else {
    return xaTrxuAnyDmethodP(tail(ms));
  }
}

/** Every `__xat_bimpl_` and `__xat_tdef_` template of an expanded unit, by name. */
export function xaTrxuSpecTable(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = xaTgxUnwrap(head(forms));
    const nm = xaTgxDefName(f);
    return xaTrxuSpecTable(tail(forms), (
      (al_truthy(nm) && (al_truthy(xaTrBimplNameP(nm)) || al_truthy(xaTrxuTdefNameP(nm))))
        ? xaAvlPut(nm, f, acc)
        : acc
    ));
  }
}

/**
 * The parameterized impls the unit lowered itself, `((trait comp targets ivars) ...)`: Wave-T15 records with a
 * mangled component (seeded ones have none) and Wave-T11 `p:` records of single-parameter traits.
 */
export function xaTrxuLocalPimpls(ks: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaTrxuLocalPimpls(tail(ks), ctx, (((al_len(k) > 3n) && al_equal(al_sub(k, 0n, 3n), "pp:")) ? xaTrxuPpRecs(al_sub(k, 3n, al_len(k)), tail(xaAvlGet(k, ctx)), acc) : (((al_len(k) > 2n) && al_equal(al_sub(k, 0n, 2n), "p:")) ? xaTrxuPRec(k, tail(xaAvlGet(k, ctx)), ctx, acc) : acc)));
  }
}

/** Adds the local records of one `pp:` entry. */
export function xaTrxuPpRecs(tlow: unknown, recs: unknown, acc: unknown): unknown {
  if ((pairp(recs) === null)) {
    return acc;
  } else if (stringp(nth(4n, head(recs)))) {
    return xaTrxuPpRecs(tlow, tail(recs), cons([tlow, nth(4n, head(recs)), nth(5n, head(recs)), nth(1n, head(recs))], acc));
  } else {
    return xaTrxuPpRecs(tlow, tail(recs), acc);
  }
}

/** Adds one Wave-T11 `p:<xa-tr-k2 trait ctor>` record (a Wave-T15 trait's `p:` twin of a `pp:` record is skipped). */
export function xaTrxuPRec(k: unknown, rec: unknown, ctx: unknown, acc: unknown): unknown {
  const parts = xaTrK2Split(k, 2n);
  const tlow = ((parts === null) ? "" : head(parts));
  const trec = xaTrmpTrec(tlow, ctx);
  if (((parts === null) ||
    (trec === null) ||
    al_truthy(xaTrmpMpTrecP(trec)) ||
    (pairp(nth(2n, rec)) === null))) {
    return acc;
  } else {
    return cons([tlow, xaTrZenc(tail(parts)), [nth(2n, rec)], nth(0n, rec)], acc);
  }
}

/** Lowercase, list-shaped impl variables `(("a" "ord") ...)` of a `((name . traits) ...)` declaration. */
export function xaTrxuPubIvars(ivs: unknown, acc: unknown): unknown {
  if ((pairp(ivs) === null)) {
    return reverse(acc);
  } else {
    return xaTrxuPubIvars(tail(ivs), cons(cons(stringDowncase(head(head(ivs))), xaTrLowList(tail(head(ivs)), null)), acc));
  }
}

/** Looks up the templates of a list of names, skipping absent ones. */
export function xaTrxuPickDefs(names: unknown, stab: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const hit = xaAvlGet(head(names), stab);
    return xaTrxuPickDefs(tail(names), stab, ((hit === null) ? acc : cons(tail(hit), acc)));
  }
}

/** Method template names of one parameterized impl: one per method of its trait. */
export function xaTrxuBimplNames(recs: unknown, tlow: unknown, comp: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    return xaTrxuBimplNames(tail(recs), tlow, comp, cons(xaTrBimplName(tlow, comp, nth(0n, head(recs))), acc));
  }
}

/** Template closure of several root templates: `(templates . functions)` as `xa-tgx-closure` returns it. */
export function xaTrxuRootsClosure(defs: unknown, dtab: unknown, work: unknown, fs: unknown): unknown {
  if ((defs === null)) {
    return xaTgxClosure(work, dtab, null, fs);
  } else {
    const r = xaTgxClassify(xaTgxDefSyms(head(defs)), "", dtab, work, fs);
    return xaTrxuRootsClosure(tail(defs), dtab, head(r), tail(r));
  }
}

/** Link list of a group of templates: one entry per ordinary unit function any of their bodies names. */
export function xaTrxuGroupLinks(defs: unknown, dtab: unknown, privmap: unknown): unknown {
  return xaTgxLinks(
    xaAvlKeysStk([xaTgxSyms(xaStdUndecoRev(defs, null), null)], null),
    "",
    dtab,
    privmap,
    null
  );
}

/** Sorted union of the free references of a group of templates. */
export function xaTrxuGroupFrees(defs: unknown, dtab: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return xaAvlKeysStk([acc], null);
  } else {
    return xaTrxuGroupFrees(tail(defs), dtab, xaStrListToAvl(xaTgxFrees(head(defs), dtab), acc));
  }
}

/**
 * Plans the parameterized impls of a unit: `(records templates functions)`, the transport (or refusal) records and
 * the template and function sets grown by the closures of the published ones.
 */
export function xaTrxuPlanPimpls(pis: unknown, stab: unknown, dtab: unknown, privmap: unknown, ctx: unknown, ts: unknown, fs: unknown, acc: unknown): unknown {
  if ((pis === null)) {
    return [reverse(acc), ts, fs];
  } else {
    const pi = head(pis);
    const trec = xaTrmpTrec(nth(0n, pi), ctx);
    const names = ((trec === null) ? null : xaTrxuBimplNames(nth(2n, trec), nth(0n, pi), nth(1n, pi), null));
    const defs = xaTrxuPickDefs(names, stab, null);
    if ((defs === null)) {
      return xaTrxuPlanPimpls(tail(pis), stab, dtab, privmap, ctx, ts, fs, acc);
    } else {
      const c = xaTrxuRootsClosure(defs, dtab, null, null);
      const fks = xaAvlKeysStk([tail(c)], null);
      const nk = xaTgxFirstUnlinkable(fks, dtab, privmap);
      const own = xaAvlGet(("io:" + head(names)), ctx);
      return xaTrxuPlanPimpls(tail(pis), stab, dtab, privmap, ctx, ((nk === null) ? xaStrListToAvl(xaAvlKeysStk([head(c)], null), ts) : ts), ((nk === null) ? xaStrListToAvl(fks, fs) : fs), cons(
        ((xaTrxuPimplShapeOkP(nth(1n, pi), nth(2n, pi), nth(3n, pi)) === null) ? [sym("__xa_pimpl_none"), nth(0n, pi), nth(1n, pi), "its target types have no transportable shape"] : ((nk === null) ? [
          sym("__xa_pimpl_meta"),
          nth(0n, pi),
          nth(1n, pi),
          nth(2n, pi),
          xaTrxuPubIvars(nth(3n, pi), null),
          ((own === null) ? "" : tail(own)),
          defs,
          xaTrxuGroupLinks(defs, dtab, privmap),
          xaTrxuGroupFrees(defs, dtab, null)
        ] : [sym("__xa_pimpl_none"), nth(0n, pi), nth(1n, pi), xaTrxuRefusal(nk)])),
        acc
      ));
    }
  }
}

/** Reason a template cannot be published: the first function of its closure no sibling unit can link. */
export function xaTrxuRefusal(nk: unknown): unknown {
  return ("it calls " + (nk + ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"));
}

/** Plans the default-method templates of a unit (`" ?tdefs"` infos): `(records templates functions)`. */
export function xaTrxuPlanTdefs(tds: unknown, stab: unknown, dtab: unknown, privmap: unknown, ts: unknown, fs: unknown, acc: unknown): unknown {
  if ((tds === null)) {
    return [reverse(acc), ts, fs];
  } else {
    const td = head(tds);
    const hit = xaAvlGet(nth(2n, td), stab);
    if ((hit === null)) {
      return xaTrxuPlanTdefs(tail(tds), stab, dtab, privmap, ts, fs, acc);
    } else {
      const defs = [tail(hit)];
      const c = xaTrxuRootsClosure(defs, dtab, null, null);
      const fks = xaAvlKeysStk([tail(c)], null);
      const nk = xaTgxFirstUnlinkable(fks, dtab, privmap);
      const own = xaTrNameMod(nth(0n, td));
      return xaTrxuPlanTdefs(tail(tds), stab, dtab, privmap, ((nk === null) ? xaStrListToAvl(xaAvlKeysStk([head(c)], null), ts) : ts), ((nk === null) ? xaStrListToAvl(fks, fs) : fs), cons(
        (
          (nk === null)
            ? [
              sym("__xa_tdef_meta"),
              nth(0n, td),
              nth(1n, td),
              ((own === null) ? "" : own),
              tail(hit),
              xaTrxuGroupLinks(defs, dtab, privmap),
              xaTrxuGroupFrees(defs, dtab, null)
            ]
            : [sym("__xa_tdef_none"), nth(0n, td), nth(1n, td), xaTrxuRefusal(nk)]
        ),
        acc
      ));
    }
  }
}

/**
 * Wave-T18E part of `xa-tgx-plan`: `(records templates functions)` for the unit's parameterized impls and default
 * methods, given the Wave-T14 template and function sets `ts` / `fs` (AVL name sets) it extends.
 */
export function xaTrxuPlanXu(forms: unknown, dtab: unknown, privmap: unknown, ctx: unknown, ts: unknown, fs: unknown): unknown {
  if ((ctx === null)) {
    return [null, ts, fs];
  } else {
    const stab = xaTrxuSpecTable(forms, null);
    const pis = ((stab === null) ? null : xaTrxuLocalPimpls(xaAvlKeysStk([ctx], null), ctx, null));
    const r1 = xaTrxuPlanPimpls(pis, stab, dtab, privmap, ctx, ts, fs, null);
    const tdh = xaAvlGet(" ?tdefs", ctx);
    const r2 = xaTrxuPlanTdefs((((tdh === null) || (stab === null)) ? null : tail(tdh)), stab, dtab, privmap, nth(1n, r1), nth(2n, r1), null);
    return [xaAppendFast(nth(0n, r1), nth(0n, r2)), nth(1n, r2), nth(2n, r2)];
  }
}

/**
 * Seeds one sibling default-method record into Pass A's trait table: `td:<trait>|<method>` -> `(template owner)`,
 * or for a refusal `tdn:<trait>|<method>` -> reason, read by `xa-trxu-inherit-x`.
 */
export function xaTrxuSeedTdef(f: unknown, ctx: unknown): unknown {
  const k = xaTrK2(nth(1n, f), nth(2n, f));
  if (al_equal(xaMpatHn(f), "__xa_tdef_meta")) {
    return xaAvlPut(("td:" + k), [xaTrxuTdefName(nth(1n, f), nth(2n, f)), nth(3n, f)], ctx);
  } else {
    return xaAvlPut(("tdn:" + k), nth(3n, f), ctx);
  }
}

/**
 * Inherited definition of a defaulted method an impl omits, when its trait comes from a sibling unit: a forwarding
 * helper under the impl helper name whose body calls the sibling's published default template with the method's
 * own parameters, so Pass B instantiates the template at the impl's types and every instance is checked like local
 * code. A refused default and a defaulted method no record covers are errors.
 */
export function xaTrxuInheritX(mrec: unknown, tlow: unknown, tp: unknown, tdisp: unknown, tycomp: unknown, tydisp: unknown, tysym: unknown, hps: unknown, ctx: unknown): unknown {
  const k = xaTrK2(tlow, xaTrBaseName(nth(0n, mrec)));
  const hit = xaAvlGet(("td:" + k), ctx);
  const nh = ((hit === null) ? xaAvlGet(("tdn:" + k), ctx) : null);
  if (al_truthy(hit)) {
    return xaTrDefaultDef(xaTrxuFwdMrec(mrec, nth(0n, tail(hit))), tlow, tp, tycomp, tysym, hps, ctx);
  } else if (al_truthy(nh)) {
    throw new Error(("Impl error: default method " + (nth(1n, mrec) + (" of trait " + (tdisp + (" cannot be inherited from its separately compiled unit: " + (tail(nh) + "; define it in this impl")))))));
  } else {
    throw new Error(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" is missing method " + nth(1n, mrec)))))));
  }
}

/** A method record whose default body is one call of the published template with the method's parameters. */
export function xaTrxuFwdMrec(mrec: unknown, tname: unknown): unknown {
  return [
    nth(0n, mrec),
    nth(1n, mrec),
    nth(2n, mrec),
    nth(3n, mrec),
    nth(4n, mrec),
    nth(5n, mrec),
    null,
    [cons(stringToSymbol(tname), xaTrxuParamSyms(nth(2n, mrec), null))]
  ];
}

/** Parameter name symbols of a `(name . type)` list. */
export function xaTrxuParamSyms(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrxuParamSyms(tail(ps), cons(stringToSymbol(head(head(ps))), acc));
  }
}

/** Tests whether a defaulted method of a seeded trait is covered by a sibling default-method record. */
export function xaTrxuTdefKnownP(tlow: unknown, m: unknown, ctx: unknown): unknown {
  return xaSbHasP(("td:" + xaTrK2(tlow, xaTrBaseName(m))), ctx);
}

/**
 * Rewrites a list of Wave-T14/T18E records into the Wave-T14 import shape `(__xa_tgen_meta <name> t <def> <links>
 * <frees>)`, one per transported template (the link list rides on a group's first template); refusals are dropped
 * (Pass B seeding turns them into diagnostics) and Wave-T14 records pass through.
 */
export function xaTrxuNormRecs(recs: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    const h = xaMpatHn(r);
    return xaTrxuNormRecs(tail(recs), (al_equal(h, "__xa_pimpl_meta") ? xaTrxuNormDefs(nth(6n, r), nth(7n, r), nth(8n, r), acc) : (al_equal(h, "__xa_tdef_meta") ? cons(
      [sym("__xa_tgen_meta"), xaTgxDefName(nth(4n, r)), true, nth(4n, r), nth(5n, r), nth(6n, r)],
      acc
    ) : ((al_equal(h, "__xa_pimpl_none") || al_equal(h, "__xa_tdef_none")) ? acc : cons(r, acc)))));
  }
}

/** One import-shape record per template of a group. */
export function xaTrxuNormDefs(defs: unknown, links: unknown, frees: unknown, acc: unknown): unknown {
  if ((pairp(defs) === null)) {
    return acc;
  } else {
    return xaTrxuNormDefs(tail(defs), null, frees, cons([sym("__xa_tgen_meta"), xaTgxDefName(head(defs)), true, head(defs), links, frees], acc));
  }
}

/**
 * Pass B trait table extended with a sibling's transported impls and defaults: each parameterized impl becomes
 * instantiable here (a Wave-T11 `p:` record, or the mangled component of the seeded Wave-T15 `pp:` record), its
 * refusal is kept for the diagnostic, and every transported template records its owning module (`io:`), so the
 * instances it yields keep that module's privacy.
 */
export function xaTrxuSeedB(recs: unknown, ctx: unknown): unknown {
  if ((recs === null)) {
    return ctx;
  } else {
    const r = head(recs);
    const h = xaMpatHn(r);
    return xaTrxuSeedB(tail(recs), (al_equal(h, "__xa_pimpl_meta") ? xaTrxuOwners(nth(6n, r), nth(5n, r), xaTrxuSeedPimpl(r, ctx)) : (al_equal(h, "__xa_pimpl_none") ? xaAvlPut(("pn:" + xaTrK2(nth(1n, r), nth(2n, r))), nth(3n, r), ctx) : ((al_equal(h, "__xa_tdef_meta") && (al_len(nth(3n, r)) > 0n)) ? xaAvlPut(("io:" + xaTgxDefName(nth(4n, r))), nth(3n, r), ctx) : ctx))));
  }
}

/** Records the owning module of each template of a group (none for a top-level impl). */
export function xaTrxuOwners(defs: unknown, own: unknown, ctx: unknown): unknown {
  if (((pairp(defs) === null) || al_equal(own, ""))) {
    return ctx;
  } else {
    return xaTrxuOwners(tail(defs), own, xaAvlPut(("io:" + xaTgxDefName(head(defs))), own, ctx));
  }
}

/** Makes one sibling parameterized impl instantiable here. */
export function xaTrxuSeedPimpl(r: unknown, ctx: unknown): unknown {
  const tlow = nth(1n, r);
  const trec = xaTrmpTrec(tlow, ctx);
  if ((trec === null)) {
    return ctx;
  } else if (al_truthy(xaTrmpMpTrecP(trec))) {
    return xaTrxuSeedPp(tlow, r, ctx);
  } else {
    return xaTrxuSeedP1(tlow, nth(3n, r), nth(4n, r), ctx);
  }
}

/** Wave-T11 path: registers `p:<trait>|<ctor>` exactly as `xa-tr-lower-pimpl` would for a local impl. */
export function xaTrxuSeedP1(tlow: unknown, targets: unknown, ivars: unknown, ctx: unknown): unknown {
  const tysym = head(targets);
  const chead = xaTrTyHead(tysym);
  const pkey = ("p:" + xaTrK2(tlow, ((chead === null) ? "" : chead)));
  if (((chead === null) ||
    (pairp(tysym) === null) ||
    (xaTrxuSymListP(tail(tysym)) === null) ||
    (al_equal(xaListLen(tail(tysym)), xaListLen(ivars)) === null))) {
    throw new Error(("Impl error: malformed parameterized impl record of trait " + tlow));
  } else if (al_truthy(xaSbHasP(pkey, ctx))) {
    throw new Error(("Impl error: overlapping impls of trait " + (tlow + (" for " + (xaTrTyShow(tysym) + " and for an impl of the same constructor in a separately compiled unit")))));
  } else {
    return xaAvlPut(pkey, [ivars, xaTrLows(tail(tysym), null), tysym, xaTrTyShow(tysym)], ctx);
  }
}

/** Tests whether a list holds only non-nil symbols. */
export function xaTrxuSymListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaTrxuSymListP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Wave-T15 path: the seeded `pp:` record whose patterns mangle to the transport's component gets that component
 * (making it instantiable) and is re-registered through `xa-trmp-reg-pimpl`, so a single-parameter trait gets its `p:`
 * twin. A trait this unit declares itself seeds no sibling impl records (they are read before its own traits), so the
 * transport is left unused there. For a sibling trait, a pure impl its unit published as the 5-slot Wave-T11 record
 * seeds its record from the transport (`xa-trxu-seed-pp-old`); a transport without any impl record is malformed.
 */
export function xaTrxuSeedPp(tlow: unknown, r: unknown, ctx: unknown): unknown {
  const comp = nth(2n, r);
  const old = xaAvlGet(("pp:" + tlow), ctx);
  const sp = xaTrxuSplitPp(((old === null) ? null : tail(old)), comp, null, null);
  const ifm = xaAvlGet(" ?ifm", ctx);
  const ms = ((ifm === null) ? null : tail(ifm));
  if (((head(sp) === null) && (xaTrxuFindTraitMeta(tlow, ms) === null))) {
    return ctx;
  } else if (((head(sp) === null) &&
    al_truthy(xaTrxuFindOldPimpl(tlow, xaTrBimplChead(head(nth(3n, r))), ms)))) {
    return xaTrxuSeedPpOld(tlow, r, ctx);
  } else if ((head(sp) === null)) {
    throw new Error(("Impl error: parameterized impl record of trait " + (tlow + " has no matching impl record")));
  } else {
    const rec = head(sp);
    return xaTrmpRegPimpl(
      [tlow, tlow, nth(0n, rec), nth(5n, rec), nth(2n, rec), nth(1n, rec), nth(3n, rec), comp],
      xaAvlPut(("pp:" + tlow), tail(sp), ctx)
    );
  }
}

/**
 * The 5-slot Wave-T11 `__xa_impl_meta` record a sibling published for a parameterized impl of `tlow` at the
 * constructor `chead`, among interface metas, or nil.
 */
export function xaTrxuFindOldPimpl(tlow: unknown, chead: unknown, ifm: unknown): unknown {
  if (((chead === null) || (pairp(ifm) === null))) {
    return null;
  } else if ((al_equal(xaMpatHn(head(ifm)), "__xa_impl_meta") &&
    al_equal(xaListLen(head(ifm)), 5n) &&
    al_equal(nth(1n, head(ifm)), tlow) &&
    al_equal(nth(2n, head(ifm)), chead))) {
    return head(ifm);
  } else {
    return xaTrxuFindOldPimpl(tlow, chead, tail(ifm));
  }
}

/**
 * Seeds the `pp:` record of a sibling's pure parameterized impl of a Wave-T15 trait, which its unit, not seeing the
 * trait, published as the effect-free 5-slot Wave-T11 record that `xa-tr-seed-impl` skips (`xa-trmp-seed-note-old`
 * covers the concrete case): the transport's one target `(C v ...)`, whose arguments must be exactly its impl
 * variables, becomes the `(k c v ...)` pattern a local impl yields, instantiable at the transport's component and
 * joined to the overlap check. No `pe:` record is written, so `xa-tref-inst-effs` reads every instance as pure.
 */
export function xaTrxuSeedPpOld(tlow: unknown, r: unknown, ctx: unknown): unknown {
  const targets = nth(3n, r);
  const ty = head(targets);
  const ivars = nth(4n, r);
  const vs = (pairp(ty) ? xaTrLows(tail(ty), null) : null);
  const pats = [cons(sym("k"), cons(xaTrBimplChead(ty), vs))];
  const tydisp = xaTrTyShow(ty);
  if ((pairp(tail(targets)) ||
    (vs === null) ||
    (xaTrxuSymListP(tail(ty)) === null) ||
    (al_equal(xaListLen(vs), xaListLen(ivars)) === null) ||
    (xaTrmpAllInP(xaTrBinderSyms(ivars, null), vs) === null) ||
    (al_equal(xaTrmpPatternsComp(pats, null), nth(2n, r)) === null))) {
    throw new Error(("Impl error: malformed parameterized impl record of trait " + tlow));
  } else {
    const _ov = xaTrmpChkOverlap(pats, tydisp, tlow, xaTrmpIpOf(tlow, ctx));
    return xaTrmpRegPimpl(
      [tlow, tlow, pats, targets, tydisp, ivars, null, nth(2n, r)],
      xaTrmpNoteIp(tlow, pats, tydisp, ctx)
    );
  }
}

/** Splits a `pp:` list into `(matching-seeded-record . others)`. */
export function xaTrxuSplitPp(recs: unknown, comp: unknown, hit: unknown, acc: unknown): unknown {
  if ((pairp(recs) === null)) {
    return cons(hit, reverse(acc));
  } else if (((hit === null) &&
    (nth(4n, head(recs)) === null) &&
    al_equal(xaTrmpPatternsComp(nth(0n, head(recs)), null), comp))) {
    return xaTrxuSplitPp(tail(recs), comp, head(recs), acc);
  } else {
    return xaTrxuSplitPp(tail(recs), comp, hit, cons(head(recs), acc));
  }
}

/** The refusal reason a sibling recorded for its parameterized impl of a trait at a component, or nil. */
export function xaTrxuPimplRefusal(tlow: unknown, comp: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("pn:" + xaTrK2(tlow, comp)), ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** Error for an instantiation of a sibling parameterized impl its unit could not publish. */
export function xaTrxuRefused(tdisp: unknown, tydisp: unknown, reason: unknown): unknown {
  throw new Error(("Type error: " + (tdisp + (" " + (tydisp + (" from a separately compiled unit cannot be instantiated across units: " + reason))))));
}

/** Owning module of a transported default-method template (Pass B worklist owner), or nil. */
export function xaTrxuGenOwner(hn: unknown, ctx: unknown): unknown {
  if (al_truthy(xaTrxuTdefNameP(hn))) {
    const h = xaAvlGet(("io:" + hn), ctx);
    if ((h === null)) {
      return null;
    } else {
      return tail(h);
    }
  } else {
    return null;
  }
}

/** Validates a published trait name: a non-empty lowercase string, a plain or `mod/name` name outside `__xat_`. */
export function xaTrxuTnameP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        (al_len(s) > 0n)
          ? (
            al_equal(s, stringDowncase(s))
              ? (al_truthy(xaTrQualNameOkP(s)) ? al_bool((xaTrReservedNameP(s) === null)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Validates a mangled component: a non-empty string of lowercase letters, digits and `_`. */
export function xaTrxuCompP(s: unknown): unknown {
  return (stringp(s) ? ((al_len(s) > 0n) ? xaTrxuCompLoop(s, 0n, al_len(s)) : null) : null);
}

/** Byte loop of `xa-trxu-comp-p`. */
export function xaTrxuCompLoop(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_truthy(xaTrMangleOkP(al_at(s, i))) || al_equal(al_at(s, i), 95n))) {
    return xaTrxuCompLoop(s, (i + 1n), n);
  } else {
    return null;
  }
}

/** Validates an owner slot: "" or a valid module name. */
export function xaTrxuOwnerP(s: unknown): unknown {
  return (stringp(s) ? (al_equal(s, "") ? true : xaModValidNameP(s)) : null);
}

/**
 * Validates the impl variable slot: proper lists of non-empty lowercase strings, distinct variable names without a
 * module qualifier, each constraint a valid trait name.
 */
export function xaTrxuIvarsP(es: unknown, seen: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((pairp(es) === null)) {
    return null;
  } else if ((pairp(head(es)) &&
    al_truthy(xaAsmProperListP(head(es))) &&
    al_truthy(xaTrxuStrsP(head(es))) &&
    al_truthy(xaTrxuMethP(head(head(es)))) &&
    al_truthy(xaTrxuTnamesP(tail(head(es)))) &&
    (xaSbHasP(head(head(es)), seen) === null))) {
    return xaTrxuIvarsP(tail(es), xaAvlPut(head(head(es)), true, seen));
  } else {
    return null;
  }
}

/** Tests whether a proper list holds only non-empty lowercase strings. */
export function xaTrxuStrsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) &&
    stringp(head(xs)) &&
    (al_len(head(xs)) > 0n) &&
    al_equal(head(xs), stringDowncase(head(xs))))) {
    return xaTrxuStrsP(tail(xs));
  } else {
    return null;
  }
}

/** Validates the target slot: a non-empty proper list of type expressions. */
export function xaTrxuTargetsP(ts: unknown): unknown {
  return (pairp(ts) ? (al_truthy(xaAsmProperListP(ts)) ? xaTrmpTgxTyxP([ts]) : null) : null);
}

/**
 * Validates one parameterized-impl method template: a proper definition whose header names a template of this
 * impl (`__xat_bimpl_<trait>_<comp>_<m>`) over valid generic parameters, with proper parameters and a body.
 */
export function xaTrxuBdefP(f: unknown, pfx: unknown): unknown {
  return (
    pairp(f)
      ? (
        al_truthy(xaAsmProperListP(f))
          ? (
            (xaListLen(f) >= 4n)
              ? (
                symbolp(head(f))
                  ? (
                    (!(head(f) === null))
                      ? (
                        al_truthy(xaStrIn(stringDowncase(al_str(head(f))), "def", "def-", "defun", "defun-local"))
                          ? (
                            pairp(nth(1n, f))
                              ? (
                                al_truthy(xaAsmProperListP(nth(1n, f)))
                                  ? (
                                    symbolp(head(nth(1n, f)))
                                      ? (
                                        (!(head(nth(1n, f)) === null))
                                          ? (
                                            al_truthy((() => {
                                              const nm = stringDowncase(al_str(head(nth(1n, f))));
                                              return (
                                                (al_len(nm) > al_len(pfx))
                                                  ? (
                                                    al_equal(al_sub(nm, 0n, al_len(pfx)), pfx)
                                                      ? xaTrxuCompP(al_sub(nm, al_len(pfx), al_len(nm)))
                                                      : null
                                                  )
                                                  : null
                                              );
                                            })())
                                              ? (
                                                pairp(tail(nth(1n, f)))
                                                  ? (
                                                    al_truthy(xaTgxValidTpsP(tail(nth(1n, f))))
                                                      ? (al_truthy(xaAsmProperListP(nth(2n, f))) ? xaTgxHasBodyP(tail(tail(tail(f)))) : null)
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
      )
      : null
  );
}

/** Validates every template of a group, with distinct names. */
export function xaTrxuBdefsP(ds: unknown, pfx: unknown, seen: unknown): unknown {
  if ((ds === null)) {
    return true;
  } else if ((pairp(ds) === null)) {
    return null;
  } else if ((al_truthy(xaTrxuBdefP(head(ds), pfx)) && (xaSbHasP(xaTgxDefName(head(ds)), seen) === null))) {
    return xaTrxuBdefsP(tail(ds), pfx, xaAvlPut(xaTgxDefName(head(ds)), true, seen));
  } else {
    return null;
  }
}

/**
 * Validates a transported group's link list: Wave-T14 entry shapes (`xa-tgx-valid-links-p` per entry, against the
 * entry's own module), and a private entry only for a module-qualified function of the owning module.
 */
export function xaTrxuLinksP(ls: unknown, own: unknown): unknown {
  if ((ls === null)) {
    return true;
  } else if ((pairp(ls) === null)) {
    return null;
  } else if ((pairp(head(ls)) &&
    al_truthy(xaAsmProperListP(head(ls))) &&
    al_equal(xaListLen(head(ls)), 6n) &&
    al_truthy(xaTgxValidNameP(nth(0n, head(ls)))) &&
    al_truthy(xaTgxValidLinksP([head(ls)], xaTrNameMod(nth(0n, head(ls))))) &&
    (al_equal(nth(4n, head(ls)), true) ||
      ((al_len(own) > 0n) && al_equal(xaTrNameMod(nth(0n, head(ls))), own))))) {
    return xaTrxuLinksP(tail(ls), own);
  } else {
    return null;
  }
}

/**
 * Validates a sibling's Wave-T18E record before it may seed this unit (`xa-xao-chk-ifitems`): every slot well
 * formed, and a transport's component exactly the one its targets mangle to, with every impl variable used in them
 * and constrained only by valid trait names. The linker's `xal-xu-valid-p` applies the same rules to the record text
 * (whose head spelling it also checks: this reader folds symbol case), and its `xal-xu-unit` ties each record to
 * the unit that publishes the trait or impl.
 */
export function xaTrxuValidMetaP(m: unknown): unknown {
  const h = xaMpatHn(m);
  return (
    al_truthy(xaAsmProperListP(m))
      ? (
        al_truthy(xaTrxuTnameP(nth(1n, m)))
          ? (al_equal(h, "__xa_pimpl_meta") ? (
            al_equal(xaListLen(m), 9n)
              ? (
                al_truthy(xaTrxuCompP(nth(2n, m)))
                  ? (
                    al_truthy(xaTrxuTargetsP(nth(3n, m)))
                      ? (
                        al_truthy(xaAsmProperListP(nth(4n, m)))
                          ? (
                            al_truthy(xaTrxuIvarsP(nth(4n, m), null))
                              ? (
                                al_truthy(xaTrxuOwnerP(nth(5n, m)))
                                  ? (
                                    al_truthy(xaTrxuIvarsInP(nth(4n, m), nth(3n, m)))
                                      ? (
                                        al_equal(xaTrxuTargetsComp(nth(3n, m), xaTrBinderSyms(nth(4n, m), null), null), nth(2n, m))
                                          ? (
                                            pairp(nth(6n, m))
                                              ? (
                                                al_truthy(xaTrxuBdefsP(nth(6n, m), xaTrBimplName(nth(1n, m), nth(2n, m), ""), null))
                                                  ? (al_truthy(xaTrxuLinksP(nth(7n, m), nth(5n, m))) ? xaTgxValidFreesP(nth(8n, m)) : null)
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
          ) : (al_equal(h, "__xa_tdef_meta") ? (
            al_equal(xaListLen(m), 7n)
              ? (
                al_truthy(xaTrxuMethP(nth(2n, m)))
                  ? (
                    al_truthy(xaTrxuOwnerP(nth(3n, m)))
                      ? (
                        al_equal(nth(3n, m), (() => {
                          const md = xaTrNameMod(nth(1n, m));
                          if ((md === null)) {
                            return "";
                          } else {
                            return md;
                          }
                        })())
                          ? (
                            al_truthy(xaTgxValidDefP(nth(4n, m), xaTrxuTdefName(nth(1n, m), nth(2n, m))))
                              ? (al_truthy(xaTrxuLinksP(nth(5n, m), nth(3n, m))) ? xaTgxValidFreesP(nth(6n, m)) : null)
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          ) : (al_equal(h, "__xa_pimpl_none") ? (
            al_equal(xaListLen(m), 4n)
              ? (
                al_truthy(xaTrxuCompP(nth(2n, m)))
                  ? (stringp(nth(3n, m)) && al_bool((al_len(nth(3n, m)) > 0n)))
                  : null
              )
              : null
          ) : (al_equal(h, "__xa_tdef_none") ? (
            al_equal(xaListLen(m), 4n)
              ? (
                al_truthy(xaTrxuMethP(nth(2n, m)))
                  ? (stringp(nth(3n, m)) && al_bool((al_len(nth(3n, m)) > 0n)))
                  : null
              )
              : null
          ) : null))))
          : null
      )
      : null
  );
}

/** Validates a published default-method name: a non-empty lowercase base name outside `__xat_`. */
export function xaTrxuMethP(s: unknown): unknown {
  return (
    stringp(s) &&
    (
      al_bool((al_len(s) > 0n)) &&
      (
        al_equal(s, stringDowncase(s)) &&
        (al_bool((stringFind(s, "/", 0n) < 0n)) && al_bool((xaTrReservedNameP(s) === null)))
      )
    )
  );
}

/**
 * Interface `def`s of a unit's impls extended with one `def` per default method a concrete impl inherits that no
 * earlier pass published: from a trait the unit declares itself (a single-parameter trait; `xa-trmp-inh-defs`
 * covers the Wave-T15 impls) or from a sibling trait whose default the sibling published (`__xa_tdef_meta` in
 * `ifm`), so a third unit calling the inherited method links against a published `S` stub.
 */
export function xaTrxuIfaceInh(forms: unknown, ifm: unknown, defs: unknown): unknown {
  return xaTrxuInhWalk(forms, forms, ifm, defs);
}

/** Walk of `xa-trxu-iface-inh`. */
export function xaTrxuInhWalk(fs: unknown, forms: unknown, ifm: unknown, acc: unknown): unknown {
  if ((pairp(fs) === null)) {
    return acc;
  } else {
    const f = head(fs);
    const ok = (al_truthy(xaTrmImplFormP(f)) ? al_bool((xaTrmpPimplFormP(f) === null)) : null);
    const h = (al_truthy(ok) ? xaTrmpImplHdr(f) : null);
    const tlow = (
      (pairp(h) && symbolp(head(h)) && (!(head(h) === null)) && pairp(tail(h)))
        ? stringDowncase(al_str(head(h)))
        : null
    );
    const tf = ((tlow === null) ? null : xaTrmpFindTraitForm(tlow, forms));
    return xaTrxuInhWalk(tail(fs), forms, ifm, ((tlow === null) ? acc : (al_truthy(tf) ? (al_truthy(xaTrmpIfaceMpImplP(f)) ? acc : xaAppendFast(acc, xaTrmpInhStubs(f, h, tf))) : xaAppendFast(acc, xaTrxuXinhStubs(f, h, tlow, ifm)))));
  }
}

/** The sibling trait record of `tlow` among interface metas, or nil. */
export function xaTrxuFindTraitMeta(tlow: unknown, ifm: unknown): unknown {
  if ((pairp(ifm) === null)) {
    return null;
  } else if ((al_truthy(xaStrIn(xaMpatHn(head(ifm)), "__xa_trait_meta", "__xa_trait_meta2")) &&
    al_equal(nth(1n, head(ifm)), tlow))) {
    return head(ifm);
  } else {
    return xaTrxuFindTraitMeta(tlow, tail(ifm));
  }
}

/** Method names whose defaults a sibling published for `tlow`. */
export function xaTrxuTdefMethodsOf(tlow: unknown, ifm: unknown, acc: unknown): unknown {
  if ((pairp(ifm) === null)) {
    return acc;
  } else if ((al_equal(xaMpatHn(head(ifm)), "__xa_tdef_meta") && al_equal(nth(1n, head(ifm)), tlow))) {
    return xaTrxuTdefMethodsOf(tlow, tail(ifm), cons(nth(2n, head(ifm)), acc));
  } else {
    return xaTrxuTdefMethodsOf(tlow, tail(ifm), acc);
  }
}

/**
 * Stubs of the sibling defaults one concrete impl inherits: the trait's method signature with its parameters
 * instantiated at the impl's targets and its projections at the impl's associated type bindings. An impl whose
 * targets are not all named types is invalid (its compile reports why), so it publishes none.
 */
export function xaTrxuXinhStubs(f: unknown, h: unknown, tlow: unknown, ifm: unknown): unknown {
  const tm = (al_truthy(xaTrxuSymListP(tail(h))) ? xaTrxuFindTraitMeta(tlow, ifm) : null);
  const dms = ((tm === null) ? null : xaTrxuTdefMethodsOf(tlow, ifm, null));
  if ((dms === null)) {
    return null;
  } else {
    const mp = al_equal(xaMpatHn(tm), "__xa_trait_meta2");
    const tps = (al_truthy(mp) ? nth(3n, tm) : [nth(3n, tm)]);
    const env = xaTrBindTyArgs(xaTrLowList(tps, null), tail(h), null);
    const body = tail(tail(f));
    const bm = xaTrmpIfaceBinds(head(xaTrmpSplitAssocs(body, null, null)), null);
    const comp = (al_truthy(mp) ? xaTrmpTupleComp(tail(h), null) : xaTrZenc(xaTrTyname(nth(1n, h))));
    const have = xaTrmpIfaceMethods(body, tlow, comp, null, null);
    const sg = xaTrxuXinhSigma(f, (al_truthy(mp) ? xaNthSafe(8n, tm) : null));
    if ((comp === null)) {
      return null;
    } else {
      return xaTrxuXinhLoop(nth(4n, tm), dms, have, tlow, comp, env, bm, sg, null);
    }
  }
}

/**
 * Effect substitution of the inherited stubs of a concrete impl: each effect parameter of the trait's meta2 `:eff`
 * slot `s` bound to the impl's effect argument (pure when omitted), or nil for a trait without effect parameters.
 */
export function xaTrxuXinhSigma(f: unknown, s: unknown): unknown {
  return xaTrxuImplSigma(f, (pairp(s) ? nth(1n, s) : null));
}

/**
 * Effect substitution of a concrete impl `f` of a trait with the effect parameters `eps` (`"!e"` strings in header
 * order), read from the impl form alone: the substitution `xa-tref-impl-eff` builds in Pass A, nil without any.
 */
export function xaTrxuImplSigma(f: unknown, eps: unknown): unknown {
  if (pairp(eps)) {
    return xaTrefMkSigma(
      eps,
      xaTrefPad(xaTrefMetaSets(xaTrefImplEffargs(f), null), xaListLen(eps), null),
      null
    );
  } else {
    return null;
  }
}

/** One stub per published default method the impl does not define. */
export function xaTrxuXinhLoop(ms: unknown, dms: unknown, have: unknown, tlow: unknown, comp: unknown, env: unknown, bm: unknown, sg: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else {
    const nm = xaTrBaseName(stringDowncase(nth(0n, head(ms))));
    return xaTrxuXinhLoop(tail(ms), dms, have, tlow, comp, env, bm, sg, (
      ((xaStrInListP(nm, dms) === null) || al_truthy(xaTrmpMsHasP(nm, have)))
        ? acc
        : cons(xaTrxuXinhStub(head(ms), stringToSymbol(xaTrImplNameC(tlow, comp, nm)), env, bm, sg), acc)
    ));
  }
}

/**
 * Body-less `def` of one inherited method from its trait metadata tuple `("<m>" (("<p>" T) ...) R (eff ...) ...)`,
 * the trait's effect parameters instantiated at the impl's effect arguments (`sg`) in its clause and in its parameter
 * and return types (a callback's `fn` effects, a `dyn` effect argument), as `xa-tref-sigma-recs` instantiates the
 * helper the impl's unit compiles.
 */
export function xaTrxuXinhStub(mt: unknown, nm: unknown, env: unknown, bm: unknown, sg: unknown): unknown {
  const ps = xaTrxuStubParams(nth(1n, mt), env, bm, sg, null);
  const cap = xaTrDefaultCaps(((sg === null) ? nth(3n, mt) : xaTrefNorm(nth(3n, mt), sg)));
  const tail_2 = ((cap === null) ? [null] : [cap, null]);
  return cons(
    sym("def"),
    cons(
      nm,
      cons(ps, cons(sym("->"), cons(xaTrefSubst(xaTrxuSubst(nth(2n, mt), env, bm), sg), tail_2)))
    )
  );
}

/** Typed parameters `((x T) ...)` of a stub. */
export function xaTrxuStubParams(ps: unknown, env: unknown, bm: unknown, sg: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrxuStubParams(tail(ps), env, bm, sg, cons(
      [stringToSymbol(nth(0n, head(ps))), xaTrefSubst(xaTrxuSubst(nth(1n, head(ps)), env, bm), sg)],
      acc
    ));
  }
}

/**
 * Substitutes trait parameters (`env`) and associated type projections (`bm`, `(("<assoc>" T) ...)` matched by
 * base name) inside a published type expression.
 */
export function xaTrxuSubst(ty: unknown, env: unknown, bm: unknown): unknown {
  if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    const hit = xaAvlGet(stringDowncase(al_str(ty)), env);
    if ((hit === null)) {
      return ty;
    } else {
      return tail(hit);
    }
  } else if ((pairp(ty) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    al_truthy(xaTrxuBindOf(head(ty), bm)))) {
    return nth(1n, xaTrxuBindOf(head(ty), bm));
  } else if (pairp(ty)) {
    return cons(xaTrxuSubst1(head(ty), env, bm), xaTrxuSubst1(tail(ty), env, bm));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-trxu-subst` free of non-tail direct self-recursion. */
export function xaTrxuSubst1(ty: unknown, env: unknown, bm: unknown): unknown {
  return xaTrxuSubst(ty, env, bm);
}

/** Binding entry of an associated type name, matched by lowercase base name. */
export function xaTrxuBindOf(s: unknown, bm: unknown): unknown {
  if ((pairp(bm) === null)) {
    return null;
  } else if (al_equal(xaTrBaseName(stringDowncase(head(head(bm)))), xaTrBaseName(stringDowncase(al_str(s))))) {
    return head(bm);
  } else {
    return xaTrxuBindOf(s, tail(bm));
  }
}

/**
 * A unit's trait and impl metadata records with each concrete impl record's method list extended by the default
 * methods it inherits (from a trait the unit declares or a sibling default published in `ifm`), so a sibling
 * seeding the impl dispatches those methods to helpers the unit publishes.
 */
export function xaTrxuMetasInh(metas: unknown, forms: unknown, ifm: unknown, acc: unknown): unknown {
  if ((pairp(metas) === null)) {
    return reverse(acc);
  } else {
    return xaTrxuMetasInh(tail(metas), forms, ifm, cons(xaTrxuMetaInh(head(metas), forms, ifm), acc));
  }
}

/** One record of `xa-trxu-metas-inh`. */
export function xaTrxuMetaInh(m: unknown, forms: unknown, ifm: unknown): unknown {
  const h = xaMpatHn(m);
  const conc = (
    (al_equal(h, "__xa_impl_meta") && al_equal(xaListLen(m), 4n)) ||
    (al_equal(h, "__xa_impl_meta2") && al_bool((nth(4n, m) === null)))
  );
  const ms = (al_truthy(conc) ? nth(3n, m) : null);
  const dms = (pairp(ms) ? xaTrxuDefaultedOf(nth(1n, m), forms, ifm) : null);
  const pfx = ((dms === null) ? null : xaTrxuMangledPfx(head(ms)));
  if ((pfx === null)) {
    return m;
  } else {
    const ms2 = xaTrxuAddInh(dms, ms, pfx, ms);
    if (al_equal(xaListLen(ms2), xaListLen(ms))) {
      return m;
    } else {
      return cons(nth(0n, m), cons(nth(1n, m), cons(nth(2n, m), cons(ms2, tail(tail(tail(tail(m))))))));
    }
  }
}

/** Default method base names of a trait: from the unit's own trait form, else from sibling default records. */
export function xaTrxuDefaultedOf(tlow: unknown, forms: unknown, ifm: unknown): unknown {
  const tf = xaTrmpFindTraitForm(tlow, forms);
  if (al_truthy(tf)) {
    return xaTrxuFormDefaults(tail(tail(tf)), null);
  } else {
    return xaTrxuTdefMethodsOf(tlow, ifm, null);
  }
}

/** Base names of the default method entries of a trait body. */
export function xaTrxuFormDefaults(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return acc;
  } else if (al_truthy(xaTrDmethodP(head(ms)))) {
    return xaTrxuFormDefaults(tail(ms), cons(xaTrBaseName(stringDowncase(al_str(nth(1n, head(ms))))), acc));
  } else {
    return xaTrxuFormDefaults(tail(ms), acc);
  }
}

/** Mangled-name prefix `__xat_impl_<trait>_<comp>_` of an impl record, from one `("<m>" "<mangled>")` entry. */
export function xaTrxuMangledPfx(e: unknown): unknown {
  const m = xaTrZenc(xaTrBaseName(nth(0n, e)));
  const mg = nth(1n, e);
  if ((stringp(mg) &&
    (al_len(mg) > al_len(m)) &&
    al_equal(al_sub(mg, (al_len(mg) - al_len(m)), al_len(mg)), m))) {
    return al_sub(mg, 0n, (al_len(mg) - al_len(m)));
  } else {
    return null;
  }
}

/** Appends `("<m>" "<prefix><m>")` for each defaulted method the list does not name. */
export function xaTrxuAddInh(dms: unknown, ms: unknown, pfx: unknown, acc: unknown): unknown {
  if ((dms === null)) {
    return acc;
  } else if (al_truthy(xaTrmpMsHasP(head(dms), ms))) {
    return xaTrxuAddInh(tail(dms), ms, pfx, acc);
  } else {
    return xaTrxuAddInh(tail(dms), ms, pfx, xaAppendFast(acc, [[head(dms), (pfx + xaTrZenc(head(dms)))]]));
  }
}

/**
 * Identity context of a unit's generated functions, `(sigs . table)`: `table` maps the lowercase name of every
 * member of a self- or mutually recursive group of generated (`__xat_`) functions to its group identity; any other
 * generated function keeps its own identity (`xa-trmp-gid-of`).
 */
export function xaTrxuGidCtx(names: unknown, funs: unknown, sigs: unknown, objid: unknown): unknown {
  const gen = xaTrxuGenList(names, funs, sigs, objid, null);
  const gset = xaTrxuGenSet(gen, null);
  const rmap = xaTrxuRefMap(gen, gset, null);
  return cons(sigs, xaTrxuGroupLoop(gen, rmap, null, null));
}

/** Generated identity of one function from an identity context. */
export function xaTrxuGid(nm: unknown, hit: unknown, gctx: unknown, objid: unknown): unknown {
  const h = xaAvlGet(stringDowncase(nm), tail(gctx));
  if ((h === null)) {
    return xaTrmpGidOf(nm, hit, head(gctx), objid);
  } else {
    return tail(h);
  }
}

/**
 * `((low name text sig-text body) ...)` of every generated function of a unit, its text normalized as
 * `xa-trmp-gid-of` normalizes it.
 */
export function xaTrxuGenList(names: unknown, funs: unknown, sigs: unknown, objid: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    const low = stringDowncase(nm);
    const hit = ((stringFind(low, "__xat_", 0n) >= 0n) ? xaSbGet(nm, funs) : null);
    return xaTrxuGenList(tail(names), funs, sigs, objid, (
      (hit === null)
        ? acc
        : (() => {
          const sh = ((sigs === null) ? null : xaSbGet(nm, sigs));
          const stx = ((sh === null) ? "-" : formatSexp(tail(sh)));
          const body = xaTrmpFnBodyRec(hit);
          return cons([low, nm, xaTrmpUnprefix(formatSexp(body), objid, 0n, ""), stx, body], acc);
        })()
    ));
  }
}

/** Lowercase name set of a generated list. */
export function xaTrxuGenSet(gen: unknown, acc: unknown): unknown {
  if ((gen === null)) {
    return acc;
  } else {
    return xaTrxuGenSet(tail(gen), xaAvlPut(nth(0n, head(gen)), true, acc));
  }
}

/** Maps each generated function to the sorted generated names its body mentions. */
export function xaTrxuRefMap(gen: unknown, gset: unknown, acc: unknown): unknown {
  if ((gen === null)) {
    return acc;
  } else {
    const ms = xaTrxuMentions([nth(4n, head(gen))], gset, null);
    return xaTrxuRefMap(tail(gen), gset, xaAvlPut(nth(0n, head(gen)), xaAvlKeysStk([ms], null), acc));
  }
}

/** Explicit-stack walk collecting the lowercase symbol and string atoms of a form that name generated functions. */
export function xaTrxuMentions(stk: unknown, gset: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xaTrxuMentions(cons(head(x), cons(tail(x), tail(stk))), gset, acc);
    } else if (((symbolp(x) && (!(x === null))) || stringp(x))) {
      const l = stringDowncase(al_str(x));
      return xaTrxuMentions(tail(stk), gset, (al_truthy(xaSbHasP(l, gset)) ? xaAvlPut(l, true, acc) : acc));
    } else {
      return xaTrxuMentions(tail(stk), gset, acc);
    }
  }
}

/** Names reachable from a worklist through at least one reference edge, as an AVL set. */
export function xaTrxuReach(work: unknown, rmap: unknown, seen: unknown): unknown {
  if ((work === null)) {
    return seen;
  } else {
    const h = xaAvlGet(head(work), rmap);
    return xaTrxuReach(xaTrxuPushNew(((h === null) ? null : tail(h)), seen, tail(work)), rmap, xaStrListToAvl(((h === null) ? null : tail(h)), seen));
  }
}

/** Pushes the names of a list not yet in `seen` onto a worklist. */
export function xaTrxuPushNew(xs: unknown, seen: unknown, work: unknown): unknown {
  if ((xs === null)) {
    return work;
  } else if (al_truthy(xaSbHasP(head(xs), seen))) {
    return xaTrxuPushNew(tail(xs), seen, work);
  } else {
    return xaTrxuPushNew(tail(xs), seen, cons(head(xs), work));
  }
}

/** Assigns the group identity of every recursive generated function not yet assigned. */
export function xaTrxuGroupLoop(gen: unknown, rmap: unknown, all: unknown, tbl: unknown): unknown {
  if ((gen === null)) {
    return tbl;
  } else if (al_truthy(xaSbHasP(nth(0n, head(gen)), tbl))) {
    return xaTrxuGroupLoop(tail(gen), rmap, all, tbl);
  } else {
    const v = nth(0n, head(gen));
    const rv = xaTrxuReach([v], rmap, null);
    if ((xaSbHasP(v, rv) === null)) {
      return xaTrxuGroupLoop(tail(gen), rmap, ((all === null) ? xaTrxuAllGen(gen, null) : all), tbl);
    } else {
      const full = ((all === null) ? xaTrxuAllGen(gen, null) : all);
      const mem = xaTrxuSccMembers(xaAvlKeysStk([rv], null), v, rmap, full, null);
      return xaTrxuGroupLoop(tail(gen), rmap, full, xaTrxuGroupPut(mem, tbl));
    }
  }
}

/** Index `low -> entry` of the generated list (built once, at the first function it is needed for). */
export function xaTrxuAllGen(gen: unknown, acc: unknown): unknown {
  if ((gen === null)) {
    return acc;
  } else {
    return xaTrxuAllGen(tail(gen), xaAvlPut(nth(0n, head(gen)), head(gen), acc));
  }
}

/** Entries of the strongly connected component of `v`: `v` and every name it reaches that reaches it back. */
export function xaTrxuSccMembers(ks: unknown, v: unknown, rmap: unknown, full: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if ((al_equal(head(ks), v) || al_truthy(xaSbHasP(v, xaTrxuReach([head(ks)], rmap, null))))) {
    const h = xaAvlGet(head(ks), full);
    return xaTrxuSccMembers(tail(ks), v, rmap, full, ((h === null) ? acc : cons(tail(h), acc)));
  } else {
    return xaTrxuSccMembers(tail(ks), v, rmap, full, acc);
  }
}

/**
 * Gives every member of one group its identity: members ordered by canonical signature, then by body text with
 * member references made anonymous, then by name; member references replaced by their local index; the group
 * text hashed with the member's own index, so two units' groups fold member by member exactly when the whole
 * groups agree.
 */
export function xaTrxuGroupPut(mem: unknown, tbl: unknown): unknown {
  const ord = xaTrxuOrder(mem);
  const txt = xaTrxuGroupText(ord, ord, 0n, "");
  return xaTrxuGroupAssign(ord, txt, 0n, tbl);
}

/**
 * Members sorted by `(signature, anonymized body, name)`. Each key renders a member's text once per group member,
 * which is quadratic in the group size; trait instances form small groups.
 */
export function xaTrxuOrder(mem: unknown): unknown {
  const km = xaTrxuOrderKeys(mem, mem, null);
  return xaTrmpEnvVals(xaAvlKeysStk([km], null), km, null);
}

/** AVL map from each member's sort key to its entry. */
export function xaTrxuOrderKeys(ms: unknown, all: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    const e = head(ms);
    return xaTrxuOrderKeys(tail(ms), all, xaAvlPut(
      (nth(3n, e) + (" |b " + (xaTrxuAnon(nth(2n, e), all, "#<grp>") + (" |n " + nth(0n, e))))),
      e,
      acc
    ));
  }
}

/** A text with every whole-token occurrence of each member's name replaced by `rep`. */
export function xaTrxuAnon(s: unknown, ms: unknown, rep: unknown): unknown {
  if ((ms === null)) {
    return s;
  } else {
    return xaTrxuAnon(xaTrxuReplace(s, nth(1n, head(ms)), rep, 0n, ""), tail(ms), rep);
  }
}

/** Replaces every whole-token occurrence of `pat` in `s` (delimited by start, end, space, quote or a paren). */
export function xaTrxuReplace(s: unknown, pat: unknown, rep: unknown, i: unknown, acc: unknown): unknown {
  const j = (al_equal(al_len(pat), 0n) ? -1n : stringFind(s, pat, i));
  if ((j < 0n)) {
    return (acc + al_sub(s, i, al_len(s)));
  } else if ((al_truthy(xaTrxuDelimP(s, (j - 1n))) && al_truthy(xaTrxuDelimP(s, (j + al_len(pat)))))) {
    return xaTrxuReplace(s, pat, rep, (j + al_len(pat)), (acc + (al_sub(s, i, j) + rep)));
  } else {
    return xaTrxuReplace(s, pat, rep, (j + al_len(pat)), (acc + al_sub(s, i, (j + al_len(pat)))));
  }
}

/** Tests whether position `k` of `s` is outside it or a token delimiter. */
export function xaTrxuDelimP(s: unknown, k: unknown): unknown {
  return (
    (k < 0n)
      ? true
      : (
        (k >= al_len(s))
          ? true
          : (() => {
            const c = al_at(s, k);
            return (
              al_equal(c, 32n) ||
              (
                al_equal(c, 34n) ||
                (al_equal(c, 40n) || (al_equal(c, 41n) || (al_equal(c, 10n) || al_equal(c, 58n))))
              )
            );
          })()
      )
  );
}

/**
 * Canonical text of an ordered group: each member's name, signature and body with member references as local
 * indices. The names keep two groups whose bodies agree but whose members are different symbols (`{even, odd1}`
 * against `{even, odd2}`) apart; references outside the group stay spelled by name in the bodies.
 */
export function xaTrxuGroupText(ord: unknown, all: unknown, i: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    return xaTrxuGroupText(tail(ord), all, (i + 1n), (acc + (" |m " + (nth(0n, head(ord)) + (" |s " + (nth(3n, head(ord)) + (" |b " + xaTrxuIndexRefs(nth(2n, head(ord)), all, 0n))))))));
  }
}

/** A member text with each member name replaced by `#<grp:i>`, `i` its position in the order. */
export function xaTrxuIndexRefs(s: unknown, all: unknown, i: unknown): unknown {
  if ((all === null)) {
    return s;
  } else {
    return xaTrxuIndexRefs(xaTrxuReplace(s, nth(1n, head(all)), ("#<grp:" + (al_str(i) + ">")), 0n, ""), tail(all), (i + 1n));
  }
}

/** Records `low -> identity` for each ordered member. */
export function xaTrxuGroupAssign(ord: unknown, txt: unknown, i: unknown, tbl: unknown): unknown {
  if ((ord === null)) {
    return tbl;
  } else {
    return xaTrxuGroupAssign(tail(ord), txt, (i + 1n), xaAvlPut(nth(0n, head(ord)), (1n | xaTrmpGenIdent((txt + (" |self " + al_str(i))))), tbl));
  }
}

/** Tests whether every string of a list is a valid published trait name. */
export function xaTrxuTnamesP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaTrxuTnameP(head(xs)))) {
    return xaTrxuTnamesP(tail(xs));
  } else {
    return null;
  }
}

/** Tests whether every impl variable of a slot occurs in the targets. */
export function xaTrxuIvarsInP(es: unknown, ts: unknown): unknown {
  if ((pairp(es) === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(head(head(es)), xaTgxSyms([ts], null)))) {
    return xaTrxuIvarsInP(tail(es), ts);
  } else {
    return null;
  }
}

/**
 * The mangled component a target list stands for under the parameterized-impl naming contract: per position `zv`
 * for an impl variable, the z-encoded name of a named type, the z-encoded head of a constructor pattern, joined by
 * `__`; nil for any other shape. It mirrors `xa-trmp-patterns-comp` (and `xa-tr-zenc` of the constructor for a
 * single-parameter trait), and the linker's `xal-xu-targets-comp`.
 */
export function xaTrxuTargetsComp(ts: unknown, ivs: unknown, acc: unknown): unknown {
  if ((pairp(ts) === null)) {
    return acc;
  } else {
    const t0 = head(ts);
    const c = ((symbolp(t0) && (!(t0 === null)) && al_truthy(xaStrInListP(stringDowncase(al_str(t0)), ivs))) ? "zv" : ((symbolp(t0) && (!(t0 === null))) ? xaTrZenc(al_str(t0)) : ((pairp(t0) && symbolp(head(t0)) && (!(head(t0) === null))) ? xaTrZenc(al_str(head(t0))) : null)));
    if ((c === null)) {
      return null;
    } else {
      return xaTrxuTargetsComp(tail(ts), ivs, ((acc === null) ? c : (acc + ("__" + c))));
    }
  }
}

/**
 * Tests whether a parameterized impl can be transported: its targets mangle to its own component under
 * `xa-trxu-targets-comp` (an exotic target such as a record type is refused instead).
 */
export function xaTrxuPimplShapeOkP(comp: unknown, targets: unknown, ivars: unknown): unknown {
  return al_equal(xaTrxuTargetsComp(targets, xaTrLowList(xaTrBinderSyms(ivars, null), null), null), comp);
}

/**
 * Drops the Wave-T18E records of traits a module keeps private, exactly as `xa-xif-pub-trait-metas` drops their
 * trait and impl records (the linker ties every such record to a published trait or impl record), keeping every
 * Wave-T14 record.
 */
export function xaTrxuPubRecs(recs: unknown, privmap: unknown, sigTypes: unknown, acc: unknown): unknown {
  if ((privmap === null)) {
    return recs;
  } else if ((pairp(recs) === null)) {
    return reverse(acc);
  } else if ((xaTrxuMetaP(head(recs)) === null)) {
    return xaTrxuPubRecs(tail(recs), privmap, sigTypes, cons(head(recs), acc));
  } else {
    const nm = stringDowncase(nth(1n, head(recs)));
    return xaTrxuPubRecs(tail(recs), privmap, sigTypes, (
      ((xaModPrivHit(nm, privmap) === null) || al_truthy(xaSbHasP(nm, sigTypes)))
        ? cons(head(recs), acc)
        : acc
    ));
  }
}

/**
 * Rejects a link entry of an imported template that claims a module-qualified function public (`pub` = t) while
 * that module, as this unit sees its `__xa_mod_meta`, does not export it, or while this unit sees no such module:
 * a forged claim would let the instance link another module's private helper. A private entry is tied to the
 * record's own module by validation, and the linker checks the same claims against the publishing unit.
 */
export function xaTrxuChkPubLink(nm: unknown, pub: unknown, mods: unknown): unknown {
  const m = xaTrNameMod(nm);
  if (((pub === null) || (m === null))) {
    return true;
  } else if (al_truthy((() => {
    const hit = xaAvlGet(m, mods);
    return (al_truthy(hit) ? xaSbHasP(tail(xaSplitModPrefix(nm)), nth(0n, tail(hit))) : null);
  })())) {
    return true;
  } else {
    throw new Error(("Module error: " + (nm + " is linked as a public function by a template of a separately compiled unit, but its module does not export it")));
  }
}

/**
 * Pass B call-result types of sibling functions (Wave-T20): each plain `xif-sig` stub, its aliases expanded and its
 * dyn types rewritten to this unit's nominals, is recorded as `xf:<name>`, a fallback `xa-tr-call-ty` reads only
 * when no local definition answers, so `(read-key (mk-mem) "k")` dispatches on a sibling's `(dyn Source)` result.
 */
export function xaTrxuSeedSigs(items: unknown, ifm: unknown, ctx: unknown): unknown {
  if ((items === null)) {
    return ctx;
  } else {
    const it = head(items);
    return xaTrxuSeedSigs(tail(items), ifm, (
      (al_truthy(xaXifItemKindP(it, "xif-sig")) &&
        stringp(nth(1n, it)) &&
        pairp(tail(tail(tail(it)))))
        ? xaTrxuSeedSig(nth(1n, it), nth(3n, it), ifm, ctx)
        : ctx
    ));
  }
}

/** Records one sibling stub `(def hdr params -> ret ...)` under its interface name and its header name. */
export function xaTrxuSeedSig(nm: unknown, stub0: unknown, ifm: unknown, ctx: unknown): unknown {
  const stub1 = (
    (ifm === null)
      ? stub0
      : (() => {
        const ex = xaExpandTypeAliasesIf([stub0], ifm);
        if (pairp(ex)) {
          return head(ex);
        } else {
          return stub0;
        }
      })()
  );
  const specs = xaTrdynCollect([stub1], null, sym("all"));
  const ctx0 = ((specs === null) ? ctx : xaTrdynNoteNoms(xaTrdynCollect([stub1], null, ctx), ctx));
  const stub = ((specs === null) ? stub1 : xaTrdynRw(stub1, ctx0));
  const hdr = ((pairp(stub) && pairp(tail(stub))) ? nth(1n, stub) : null);
  const sig = ((pairp(hdr) && (xaTrxuPlainHdrP(tail(hdr)) === null)) ? null : xaTrxuStubSig(stub, hdr));
  if ((sig === null)) {
    return ctx0;
  } else {
    const c1 = xaAvlPut(("xf:" + stringDowncase(nm)), sig, ctx0);
    const hn = xaDefHdrName(hdr);
    if ((symbolp(hn) && (!(hn === null)))) {
      return xaAvlPut(("xf:" + stringDowncase(al_str(hn))), sig, c1);
    } else {
      return c1;
    }
  }
}

/** `(params ret-or-nil tpset ret)` of a stub with a declared return, the `f:` record shape; nil otherwise. */
export function xaTrxuStubSig(stub: unknown, hdr: unknown): unknown {
  const sig = (pairp(tail(tail(stub))) ? xaSplitDefunSig(tail(tail(tail(stub)))) : null);
  const tpset = (pairp(hdr) ? xaStrListToAvl(xaFevSymNames(tail(hdr), null), null) : null);
  const ret = ((al_truthy(sig) && al_truthy(nth(0n, sig))) ? nth(1n, sig) : null);
  if ((ret === null)) {
    return null;
  } else {
    return [nth(2n, stub), (al_truthy(xaTrTyOpenP(ret, tpset)) ? null : ret), tpset, ret];
  }
}

/** True when a generic stub header lists only type and effect parameter names (no constraint, no keyword). */
export function xaTrxuPlainHdrP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && (!(al_equal(al_at(al_str(head(xs)), 0n), 58n))))) {
    return xaTrxuPlainHdrP(tail(xs));
  } else {
    return null;
  }
}

/**
 * `xa-tr-call-ty` fallback for a name no local definition, constructor or accessor answers: a sibling function's
 * recorded result (instantiated at the call's argument types when generic), else the builtin's type.
 */
export function xaTrxuXfTy(hn0: unknown, hn: unknown, tys: unknown, ctx: unknown): unknown {
  const xf = xaAvlGet(("xf:" + hn0), ctx);
  if ((xf === null)) {
    return xaTrBuiltinTy(hn, tys);
  } else if ((nth(2n, tail(xf)) === null)) {
    return nth(1n, tail(xf));
  } else {
    return xaTrInstRet(nth(3n, tail(xf)), nth(0n, tail(xf)), tys, nth(2n, tail(xf)));
  }
}

