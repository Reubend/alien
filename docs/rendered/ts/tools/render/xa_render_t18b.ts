// [Alien pure view (ts) | 158 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Return true when a lowercased name (without leading `!`) is an FBIP unique container base type. */
export function xarT18bFbipBaseP(nm: string): boolean {
  return al_or(
    xarStrEq2(nm, "vec", "map"),
    () => al_or(
      xarStrEq2(nm, "record", "strbuf"),
      () => al_or(
        xarStrEq2(nm, "i64-vec", "f64-vec"),
        () => al_or(xarStrEq2(nm, "f32-vec", "i32-vec"), () => xarStrEq2(nm, "u8-vec", "pvec"))
      )
    )
  );
}

/** Return true when `x` is an effect symbol (`!pure`, `!cap`, or `!e`), excluding `!`-prefixed FBIP types. */
export function xarT18bEffSymP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (() => {
            const s = stringDowncase(al_str(x));
            return (
              al_bool((al_len(s) > 1n)) &&
              (
                al_bool((al_at(s, 0n) === 33n)) &&
                al_bool((!(al_truthy(xarT18bFbipBaseP(al_sub(s, 1n, al_len(s)))))))
              )
            );
          })()
          : null
      )
      : null
  );
}

/** Return true when `x` is a trait/impl/constraint effect argument: `!e`, `!pure`, `!cap`, or `(!cap ...)`. */
export function xarT18bEffArgP(x: unknown): boolean {
  return al_or(
    xarT18bEffSymP(x),
    () => (pairp(x) ? (al_truthy(xarProperListP(x)) ? xarAllP(x, xarT18bEffSymP) : null) : null)
  );
}

/** Remove all effect arguments from a trait target, supertrait, or constraint argument list. */
export function xarT18bStripEffArgs(xs: unknown): unknown {
  return xarFilter(
    xs,
    ((x) => {
      return al_bool((!al_truthy(xarT18bEffArgP(x))));
    })
  );
}

/** Recognize a parameterized impl parameter list, including T18B `!e` effect vars and `:where` tails. */
export function xarT18bImplConsShapeP(x: unknown): boolean {
  return (pairp(x) ? (al_truthy(xarProperListP(x)) ? xarT18bImplConsTailP(x) : null) : null);
}

/** Walk a parameterized impl header list, validating bare params, shorthand groups, and an optional `:where` tail. */
// local
function xarT18bImplConsTailP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if (al_eq(head(xs), sym(":where"))) {
    return (
      pairp(tail(xs))
        ? xarAllP(
          tail(xs),
          ((c) => {
            return (pairp(c) ? (al_truthy(xarProperListP(c)) ? (symbolp(head(c)) && pairp(tail(c))) : null) : null);
          })
        )
        : null
    );
  } else if ((symbolp(head(xs)) && (!al_truthy(xarT15KeywordP(head(xs)))))) {
    return xarT18bImplConsTailP(tail(xs));
  } else if ((pairp(head(xs)) &&
    al_truthy(xarProperListP(head(xs))) &&
    symbolp(head(head(xs))) &&
    al_truthy(xarAllSymsP(tail(head(xs)))))) {
    return xarT18bImplConsTailP(tail(xs));
  } else {
    return null;
  }
}

/** Extract normalized non-effect type parameters from a parameterized impl header, stopping at `:where`. */
export function xarT18bImplParams(f: unknown): unknown {
  if ((!al_truthy(xarT15ParamImplP(f)))) {
    return null;
  } else {
    return xarT18bImplParamsLoop(head(tail(f)), null);
  }
}

/** Collect normalized `(var Trait...)` impl type-parameter entries while skipping `!e` and stopping at `:where`. */
// local
function xarT18bImplParamsLoop(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if (al_eq(head(xs), sym(":where"))) {
    return reverse(acc);
  } else if (al_truthy(xarT18bEffSymP(head(xs)))) {
    return xarT18bImplParamsLoop(tail(xs), acc);
  } else {
    return xarT18bImplParamsLoop(tail(xs), cons((pairp(head(xs)) ? head(xs) : [head(xs)]), acc));
  }
}

/** Recognize a `(dyn <spec>)` existential type expression. */
export function xarT18bDynTypeP(ty: unknown): boolean {
  return (
    pairp(ty)
      ? (
        al_truthy(xarProperListP(ty))
          ? (
            symbolp(head(ty)) &&
            (
              al_equal(stringDowncase(al_str(head(ty))), "dyn") &&
              (pairp(tail(ty)) && al_bool((tail(tail(ty)) === null)))
            )
          )
          : null
      )
      : null
  );
}

/** Recognize a `(pack-dyn <spec> <expr>)` existential coercion form. */
export function xarT18bPackDynP(e: unknown): boolean {
  return (
    pairp(e)
      ? (
        al_truthy(xarProperListP(e))
          ? (
            symbolp(head(e)) &&
            (
              al_equal(stringDowncase(al_str(head(e))), "pack-dyn") &&
              (pairp(tail(e)) && (pairp(tail(tail(e))) && al_bool((tail(tail(tail(e))) === null))))
            )
          )
          : null
      )
      : null
  );
}

/** Recognize renderer-internal T18B `dyn` pack and call markers. */
export function xarT18bDynFormP(h: string): boolean {
  return xarStrEq2(h, "__xar_t18b_dyn_pack", "__xar_t18b_dyn_call");
}

/** Return the inferred Alien type carried by a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` marker. */
export function xarT18bMarkerTy(e: unknown): unknown {
  if ((pairp(e) && symbolp(head(e)) && pairp(tail(e)) && pairp(head(tail(e))))) {
    const hn = al_str(head(e));
    const meta = head(tail(e));
    if (al_equal(hn, "__xar_t18b_dyn_pack")) {
      return nth(3n, meta);
    } else if (al_equal(hn, "__xar_t18b_dyn_call")) {
      return nth(4n, meta);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Walk child expressions of a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` inside `xar-t15-expr`. */
export function xarT18bWalkT15Dyn(x: unknown, walkFn: unknown): unknown {
  return [cons(head(x), cons(head(tail(x)), xarMapList(tail(tail(x)), walkFn))), xarT18bMarkerTy(x)];
}

/** Recognize an associated-type binding `(= (Assoc) T)` inside a `dyn` spec. */
// local
function xarT18bDynAssocP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xarProperListP(x))
          ? (
            al_eq(head(x), sym("="))
              ? (
                (xarProperListLen(x) === 3n)
                  ? (
                    pairp(head(tail(x)))
                      ? (
                        al_truthy(xarProperListP(head(tail(x))))
                          ? (symbolp(caar(tail(x))) && al_bool((tail(head(tail(x))) === null)))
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

/** Check whether an effect argument list contains the forbidden `!dyn` capability. */
// local
function xarT18bHasBangDynP(e: unknown): boolean {
  if (symbolp(e)) {
    return al_equal(stringDowncase(al_str(e)), "!dyn");
  } else if (pairp(e)) {
    return al_or(xarT18bHasBangDynP(head(e)), () => xarT18bHasBangDynP(tail(e)));
  } else {
    return null;
  }
}

/** Partition trailing items of `(Trait E ... (= (Assoc) T) ...)` into effect args and assoc bindings. */
// local
function xarT18bParseDynItems(xs: unknown, effs: unknown, assocs: unknown): unknown {
  if ((xs === null)) {
    return [true, reverse(effs), reverse(assocs), ""];
  } else if (al_truthy(xarT18bDynAssocP(head(xs)))) {
    const a = head(xs);
    return xarT18bParseDynItems(tail(xs), effs, cons(cons(caar(tail(a)), nth(2n, a)), assocs));
  } else if (al_truthy(xarT18bEffArgP(head(xs)))) {
    if (al_truthy(xarT18bHasBangDynP(head(xs)))) {
      return [null, null, null, "!dyn is not a valid effect argument"];
    } else {
      return xarT18bParseDynItems(tail(xs), cons(head(xs), effs), assocs);
    }
  } else {
    return [null, null, null, ("invalid dyn argument " + formatSexp(head(xs)))];
  }
}

/** Parse a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `(values ok trait-sym effs assocs err)`. */
export function xarT18bParseDynSpec(spec: unknown): unknown {
  if ((symbolp(spec) && (!(spec === null)) && (!(al_eq(spec, true))))) {
    return [true, spec, null, null, ""];
  } else if ((pairp(spec) &&
    al_truthy(xarProperListP(spec)) &&
    symbolp(head(spec)) &&
    (!(head(spec) === null)))) {
    const [ok, effs, assocs, err] = xarT18bParseDynItems(tail(spec), null, null);
    return [ok, head(spec), effs, assocs, err];
  } else {
    return [null, null, null, null, ("malformed dyn spec " + formatSexp(spec))];
  }
}

/** Build a lowercased `assoc-name -> type` lookup map from parsed `dyn` associated-type bindings. */
export function xarT18bAssocBindMap(assocs: unknown, acc: unknown): unknown {
  if ((!pairp(assocs))) {
    return acc;
  } else {
    return xarT18bAssocBindMap(tail(assocs), mapPut(acc, stringDowncase(al_str(head(head(assocs)))), tail(head(assocs))));
  }
}

/** Return the list of erased effect-parameter symbols recorded on a trait form, or `nil`. */
export function xarT18bTraitEffs(f: unknown): unknown {
  if ((!(pairp(f) && pairp(tail(tail(f)))))) {
    return null;
  } else {
    const hit = head(xarFilter(
      tail(tail(f)),
      ((x) => {
        return (pairp(x) && (symbolp(head(x)) && al_equal(al_str(head(x)), ":alien-eff-params")));
      })
    ));
    if ((hit === null)) {
      return null;
    } else {
      return tail(hit);
    }
  }
}

/** Format a sanitized single-line effect-parameter comment for a trait declaration, or `""` when none were erased. */
export function xarT18bTraitEffComment(f: unknown, pfx: string): string {
  const es = xarT18bTraitEffs(f);
  if ((es === null)) {
    return "";
  } else {
    const raw = stringJoin(
      xarMapList(
        es,
        ((e) => {
          return al_str(e);
        })
      ),
      " "
    );
    const isBlk = al_equal(pfx, " * ");
    return (pfx + "Effects: " + xarCppSanitizeComment(raw, isBlk) + "\n");
  }
}

/** Return true when a trait form was marked `(:alien-t18b-dyn)` by the T18B pre-pass. */
export function xarT18bTraitIsDynP(f: unknown): boolean {
  return (
    pairp(f) &&
    (
      pairp(tail(tail(f))) &&
      al_bool((!(head(xarFilter(
        tail(tail(f)),
        ((x) => {
          return (pairp(x) && (symbolp(head(x)) && al_equal(al_str(head(x)), ":alien-t18b-dyn")));
        })
      )) === null)))
    )
  );
}

/** Return true when a trait form resolved via `tkey` in `stbl` is marked `(:alien-t18b-dyn)`. */
export function xarT18bTkeyIsDynP(tkey: string, stbl: unknown): boolean {
  const tf = xarTraitFormOf(tkey, stbl);
  return ((!(tf === null)) ? xarT18bTraitIsDynP(tf) : null);
}

/** Return true when a raw method name in `env`/`stbl` belongs to a dyn-used trait. */
export function xarT18bMethodIsDynP(raw: string, env: unknown, stbl: unknown): boolean {
  if ((stbl === null)) {
    return null;
  } else {
    const [tl, _mlow] = xarMethodTraitIn(raw, env, stbl);
    return ((!(tl === null)) ? xarT18bTkeyIsDynP(tl, stbl) : null);
  }
}

/**
 * Collect all methods of trait `tkey` and its transitive supertraits in canonical DFS pre-order
 * (first-visit deduplication per Design Section 4.3), returning `((owner-tkey . method-decl) ...)`.
 */
export function xarT18bDynAllMethods(tkey: string, stbl: unknown): unknown {
  const [ms, _seen] = xarT18bDynMethodsDfs(tkey, stbl, new Map(), null);
  return reverse(ms);
}

/** Recursive DFS pre-order collector over a trait and its `:super` headers using `stbl`. */
// local
function xarT18bDynMethodsDfs(tkey: string, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if (((tkey === null) || seen.has(tkey))) {
    return [acc, seen];
  } else {
    const tf = xarTraitFormOf(tkey, stbl);
    if ((tf === null)) {
      return [acc, mapPut(seen, tkey, true)];
    } else {
      const seen1 = mapPut(seen, tkey, true);
      const acc1 = xarT18bAddOwnerMethods(tkey, xarTraitMethods(tf), acc);
      const skeys = xarMapList(
        xarTraitSuperRaws(tf),
        ((r) => {
          return xarT18bResolveKeyInMod(r, xarKeyMod(tkey), stbl);
        })
      );
      return xarT18bDynMethodsSupers(skeys, stbl, seen1, acc1);
    }
  }
}

/** Prepend `(owner-tkey . method-decl)` pairs onto `acc` in declaration order. */
// local
function xarT18bAddOwnerMethods(tkey: string, ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xarT18bAddOwnerMethods(tkey, tail(ms), cons(cons(tkey, head(ms)), acc));
  }
}

/** Visit supertrait keys left-to-right for `xar-t18b-dyn-methods-dfs`. */
// local
function xarT18bDynMethodsSupers(skeys: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((skeys === null)) {
    return [acc, seen];
  } else {
    const [acc1, seen1] = xarT18bDynMethodsDfs(head(skeys), stbl, seen, acc);
    return xarT18bDynMethodsSupers(tail(skeys), stbl, seen1, acc1);
  }
}

/** Resolve a supertrait name relative to `tmod` in `stbl`. */
// local
function xarT18bResolveKeyInMod(raw: string, tmod: unknown, stbl: unknown): string {
  const low = stringDowncase(raw);
  if ((bytesFindByte(low, 0n, 47n) >= 0n)) {
    return low;
  } else if (((!(tmod === null)) && (!(xarTraitFormOf((tmod + "/" + low), stbl) === null)))) {
    return (tmod + "/" + low);
  } else {
    return low;
  }
}

/**
 * Fast AST scan returning true when `forms` contains any T18B trait effect, impl effect, `:where` effect,
 * `(dyn ...)`, or `(pack-dyn ...)` construct.
 */
export function xarT18bActiveP(todo: unknown): boolean {
  if ((!pairp(todo))) {
    return null;
  } else {
    const x = head(todo);
    const rest = tail(todo);
    if ((!pairp(x))) {
      return xarT18bActiveP(rest);
    } else if ((symbolp(head(x)) && al_truthy(xarStrEq2(al_str(head(x)), "quote", "quasiquote")))) {
      return xarT18bActiveP(rest);
    } else if ((al_truthy(xarT18bDynTypeP(x)) || al_truthy(xarT18bPackDynP(x)))) {
      return true;
    } else if ((al_truthy(xarTraitFormP(x)) && al_truthy(xarT18bTraitHasEffP(x)))) {
      return true;
    } else if ((al_truthy(xarImplFormP(x)) && al_truthy(xarT18bImplHasEffP(x)))) {
      return true;
    } else if ((symbolp(head(x)) &&
      al_truthy(xarT15DefHeadP(head(x))) &&
      pairp(tail(x)) &&
      al_truthy(xarT18bHdrHasWhereEffP(head(tail(x)))))) {
      return true;
    } else {
      return xarT18bActiveP(xarPushListRev(x, rest));
    }
  }
}

/** Check whether a trait header or `:super` spec carries any effect parameter or effect argument. */
// local
function xarT18bTraitHasEffP(f: unknown): boolean {
  return al_or(
    (pairp(head(tail(f))) ? xarT18bAnyP(tail(head(tail(f))), xarT18bEffSymP) : null),
    () => xarT18bAnyP(xarTraitSupers(f), ((s) => {
      return (pairp(s) ? xarT18bAnyP(tail(s), xarT18bEffArgP) : null);
    }))
  );
}

/** Check whether any list element satisfies predicate `pred`. */
// local
function xarT18bAnyP(xs: unknown, pred: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return true;
  } else {
    return xarT18bAnyP(tail(xs), pred);
  }
}

/** Check whether an impl form carries effect parameters, `:where`, or target effect arguments. */
// local
function xarT18bImplHasEffP(f: unknown): boolean {
  return al_or(
    xarT18bAnyP(xarT15ImplTypes(f), xarT18bEffArgP),
    () => (
      al_truthy(xarT15ParamImplP(f))
        ? xarT18bAnyP(head(tail(f)), ((p) => {
          return (al_eq(p, sym(":where")) ? true : xarT18bEffSymP(p));
        }))
        : null
    )
  );
}

/** Check whether a `def` header's `:where` tail carries any effect argument. */
// local
function xarT18bHdrHasWhereEffP(hdr: unknown): boolean {
  const cs = xarT15Where(hdr);
  return (
    (!(cs === null))
      ? xarT18bAnyP(cs, ((c) => {
        return (
          pairp(c)
            ? ((!(al_eq(head(c), sym("=")))) ? xarT18bAnyP(tail(c), xarT18bEffArgP) : null)
            : null
        );
      }))
      : null
  );
}

/** Attach lexical module scope to a raw declaration name unless already slash-qualified. */
// local
function xarT18bScopeKey(scope: string, raw: string): string {
  const low = stringDowncase(raw);
  if ((al_equal(scope, "") || (bytesFindByte(low, 0n, 47n) >= 0n))) {
    return low;
  } else {
    return (scope + "/" + low);
  }
}

/** Resolve a trait name within `scope` against an indexed trait map `tmap`. */
// local
function xarT18bResolveTkey(raw: string, scope: string, tmap: unknown): string {
  const low = stringDowncase(raw);
  const loc = (al_equal(scope, "") ? low : (scope + "/" + low));
  if ((bytesFindByte(low, 0n, 47n) >= 0n)) {
    return low;
  } else if (tmap.has(loc)) {
    return loc;
  } else {
    return low;
  }
}

/** Index every `trait` form in `forms` (including inside inline modules) by canonical scope key. */
// local
function xarT18bIndexTraits(forms: unknown, scope: string, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(al_str(head(f)), "module") &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))))) {
      return xarT18bIndexTraits(tail(forms), scope, xarT18bIndexTraits(tail(tail(f)), xarT18bScopeKey(scope, al_str(head(tail(f)))), acc));
    } else if (al_truthy(xarTraitFormP(f))) {
      const [traw, _tv] = xarTraitHdr(f);
      return xarT18bIndexTraits(tail(forms), scope, mapPut(acc, xarT18bScopeKey(scope, traw), f));
    } else {
      return xarT18bIndexTraits(tail(forms), scope, acc);
    }
  }
}

/** Value type parameters of a trait header (with effect parameters removed). */
// local
function xarT18bTraitVparams(tf: unknown): unknown {
  if (pairp(head(tail(tf)))) {
    return xarFilter(
      tail(head(tail(tf))),
      ((p) => {
        return al_bool((!al_truthy(xarT18bEffSymP(p))));
      })
    );
  } else {
    return null;
  }
}

/** Effect parameter symbols of a trait header. */
// local
function xarT18bTraitEparams(tf: unknown): unknown {
  if (pairp(head(tail(tf)))) {
    return xarFilter(tail(head(tail(tf))), xarT18bEffSymP);
  } else {
    return null;
  }
}

/** True when trait `tf` stays a Wave-T15 trait after effect erasure (>= 2 value params or >= 1 associated type). */
// local
function xarT18bTraitIsT15P(tf: unknown): boolean {
  return (al_bool((!(tf === null))) && (pairp(tail(xarT18bTraitVparams(tf))) || pairp(xarT15Assocs(tf))));
}

/** Check whether raw type expression `ty` mentions lowercased symbol `tv` outside associated-type projections in `aset`. */
// local
function xarT18bTyMentionsP(ty: unknown, tv: string, aset: unknown): boolean {
  if (symbolp(ty)) {
    const [_b, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return al_equal(nm, tv);
  } else if ((pairp(ty) &&
    symbolp(head(ty)) &&
    (!(aset === null)) &&
    aset.has(stringDowncase(al_str(head(ty)))))) {
    return null;
  } else if (pairp(ty)) {
    return al_or(xarT18bTyMentionsP(head(ty), tv, aset), () => xarT18bTyMentionsP(tail(ty), tv, aset));
  } else {
    return null;
  }
}

/** Check object safety rules O2 and O3 on each method of trait `tf` with Self variable `tv` and assoc set `aset`. */
// local
function xarT18bChkMethodsSafe(ms: unknown, tv: string, aset: unknown): string {
  if ((!pairp(ms))) {
    return "";
  } else {
    const d = head(ms);
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(d);
    if ((!pairp(params))) {
      return ("method " + mraw + " does not take Self as its first parameter");
    } else {
      const [_p0, ht0, ty0] = xarSplitTypedItem(head(params));
      if ((!(al_truthy(ht0) && symbolp(ty0) && al_equal(stringDowncase(al_str(ty0)), tv)))) {
        return ("method " + mraw + " does not take Self as its first parameter");
      } else if (al_truthy(xarT18bAnyP(tail(params), ((p) => {
        const [_pn, htp, typ] = xarSplitTypedItem(p);
        return (al_truthy(htp) ? xarT18bTyMentionsP(typ, tv, aset) : null);
      })))) {
        return ("method " + mraw + " mentions Self outside its receiver");
      } else if ((al_truthy(hasRet) && al_truthy(xarT18bTyMentionsP(ret, tv, aset)))) {
        return ("method " + mraw + " mentions Self outside its receiver");
      } else {
        return xarT18bChkMethodsSafe(tail(ms), tv, aset);
      }
    }
  }
}

/** Validate object safety (O1-O4) for trait `tkey` and its transitive supertraits; returns `""` on ok or error reason. */
// local
function xarT18bChkObjSafe(tkey: string, tmap: unknown, seen: unknown): string {
  if (seen.has(tkey)) {
    return "";
  } else {
    const tf = (tmap.get(tkey) ?? null);
    if ((tf === null)) {
      return "";
    } else {
      const vps = xarT18bTraitVparams(tf);
      if ((!(pairp(vps) && (tail(vps) === null)))) {
        return ("it has " + al_str(xarProperListLen(vps)) + " type parameters (dyn needs exactly one)");
      } else {
        const tv = stringDowncase(al_str(head(vps)));
        const as = xarT18bTraitAllAssocs(tkey, tmap, new Map(), null);
        const aset = xarTparamStrsToSet(
          xarMapList(
            as,
            ((a) => {
              return stringDowncase(al_str(a));
            })
          ),
          new Map()
        );
        const merr = xarT18bChkMethodsSafe(xarTraitMethods(tf), tv, aset);
        if ((al_len(merr) > 0n)) {
          return merr;
        } else {
          return xarT18bChkSupersSafe(xarTraitSuperRaws(tf), al_or(xarKeyMod(tkey), () => ""), tmap, mapPut(seen, tkey, true));
        }
      }
    }
  }
}

/** Validate object safety on every supertrait in `raws`. */
// local
function xarT18bChkSupersSafe(raws: unknown, scope: string, tmap: unknown, seen: unknown): string {
  if ((!pairp(raws))) {
    return "";
  } else {
    const sk = xarT18bResolveTkey(head(raws), scope, tmap);
    const err = xarT18bChkObjSafe(sk, tmap, seen);
    if ((al_len(err) > 0n)) {
      return ("supertrait " + head(raws) + " is not object safe (" + err + ")");
    } else {
      return xarT18bChkSupersSafe(tail(raws), scope, tmap, seen);
    }
  }
}

/** Collect all associated-type names declared on `tkey` and its transitive supertraits. */
// local
function xarT18bTraitAllAssocs(tkey: string, tmap: unknown, seen: unknown, acc: unknown): unknown {
  if (seen.has(tkey)) {
    return acc;
  } else {
    const tf = (tmap.get(tkey) ?? null);
    if ((tf === null)) {
      return acc;
    } else {
      const seen1 = mapPut(seen, tkey, true);
      const acc1 = xarRevAppend(
        xarMapList(
          xarT15Assocs(tf),
          ((a) => {
            return head(tail(a));
          })
        ),
        acc
      );
      const scope = al_or(xarKeyMod(tkey), () => "");
      return xarT18bTraitAllAssocsSupers(xarTraitSuperRaws(tf), scope, tmap, seen1, acc1);
    }
  }
}

/** Accumulate associated types across supertrait names. */
// local
function xarT18bTraitAllAssocsSupers(raws: unknown, scope: string, tmap: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(raws))) {
    return acc;
  } else {
    const sk = xarT18bResolveTkey(head(raws), scope, tmap);
    return xarT18bTraitAllAssocsSupers(tail(raws), scope, tmap, seen, xarT18bTraitAllAssocs(sk, tmap, seen, acc));
  }
}

/** Mark `tkey` and all its transitive supertraits in `dset` as dyn-used. */
// local
function xarT18bMarkDynClosure(tkey: string, tmap: unknown, dset: unknown): unknown {
  if (dset.has(tkey)) {
    return dset;
  } else {
    const tf = (tmap.get(tkey) ?? null);
    const dset1 = mapPut(dset, tkey, true);
    if ((tf === null)) {
      return dset1;
    } else {
      return xarT18bMarkDynSupers(xarTraitSuperRaws(tf), al_or(xarKeyMod(tkey), () => ""), tmap, dset1);
    }
  }
}

/** Mark every supertrait in `raws` as dyn-used. */
// local
function xarT18bMarkDynSupers(raws: unknown, scope: string, tmap: unknown, dset: unknown): unknown {
  if ((!pairp(raws))) {
    return dset;
  } else {
    return xarT18bMarkDynSupers(tail(raws), scope, tmap, xarT18bMarkDynClosure(xarT18bResolveTkey(head(raws), scope, tmap), tmap, dset));
  }
}

/**
 * Validate one `dyn-spec` and register its trait (and supertraits) in `dset`. As in the compiler, a `(dyn X)` list
 * whose `X` names no declared trait (a binding of a variable named `dyn`) is not a dyn type and is skipped.
 */
// local
function xarT18bValidateDynSpec(spec: unknown, scope: string, lang: string, tmap: unknown, dset: unknown): unknown {
  const [ok, tsym, _effs, assocs, err] = xarT18bParseDynSpec(spec);
  if (((!al_truthy(ok)) || (!(tmap.has(xarT18bResolveTkey(al_str(tsym), scope, tmap)))))) {
    return dset;
  } else {
    const tkey = xarT18bResolveTkey(al_str(tsym), scope, tmap);
    const oerr = xarT18bChkObjSafe(tkey, tmap, new Map());
    if ((al_len(oerr) > 0n)) {
      throw new Error(("render: (dyn " + al_str(tsym) + ") is not supported in " + lang + ": trait " + al_str(tsym) + " is not object safe (" + oerr + ")"));
    } else {
      const allAs = xarT18bTraitAllAssocs(tkey, tmap, new Map(), null);
      const bmap = xarT18bAssocBindMap(assocs, new Map());
      const miss = xarFilter(
        allAs,
        ((a) => {
          return al_bool((!bmap.has(stringDowncase(al_str(a)))));
        })
      );
      if (pairp(miss)) {
        throw new Error(("render: (dyn " + al_str(tsym) + ") is not supported in " + lang + ": must bind associated type " + al_str(head(miss))));
      } else {
        return xarT18bMarkDynClosure(tkey, tmap, dset);
      }
    }
  }
}

/** Scan `forms` for all `(dyn ...)` and `(pack-dyn ...)` sites, validating object safety and building `dset`. */
// local
function xarT18bCollectDynTraits(forms: unknown, scope: string, lang: string, tmap: unknown, dset: unknown): unknown {
  if ((!pairp(forms))) {
    return dset;
  } else {
    const x = head(forms);
    const rest = tail(forms);
    if ((!pairp(x))) {
      return xarT18bCollectDynTraits(rest, scope, lang, tmap, dset);
    } else if ((symbolp(head(x)) && al_truthy(xarStrEq2(al_str(head(x)), "quote", "quasiquote")))) {
      return xarT18bCollectDynTraits(rest, scope, lang, tmap, dset);
    } else if ((symbolp(head(x)) &&
      al_equal(al_str(head(x)), "module") &&
      pairp(tail(x)) &&
      symbolp(head(tail(x))))) {
      return xarT18bCollectDynTraits(rest, scope, lang, tmap, xarT18bCollectDynTraits(tail(tail(x)), xarT18bScopeKey(scope, al_str(head(tail(x)))), lang, tmap, dset));
    } else if (al_truthy(xarT18bDynTypeP(x))) {
      return xarT18bCollectDynTraits(rest, scope, lang, tmap, xarT18bValidateDynSpec(head(tail(x)), scope, lang, tmap, dset));
    } else if (al_truthy(xarT18bPackDynP(x))) {
      const d1 = xarT18bValidateDynSpec(head(tail(x)), scope, lang, tmap, dset);
      return xarT18bCollectDynTraits(cons(nth(2n, x), rest), scope, lang, tmap, d1);
    } else {
      return xarT18bCollectDynTraits(xarPushListRev(x, rest), scope, lang, tmap, dset);
    }
  }
}

/** Remove erased effect variables in `evset` from a function's capability/effect clause, keeping concrete caps. */
// local
function xarT18bStripEvsetFromCap(c0: unknown, evset: unknown): unknown {
  if (symbolp(c0)) {
    if (evset.has(stringDowncase(al_str(c0)))) {
      return [null, null];
    } else {
      return [true, c0];
    }
  } else if ((pairp(c0) && al_truthy(xarProperListP(c0)))) {
    const kept = xarFilter(
      c0,
      ((x) => {
        return al_bool((!(symbolp(x) && evset.has(stringDowncase(al_str(x))))));
      })
    );
    if ((kept === null)) {
      return [null, null];
    } else if ((tail(kept) === null)) {
      return [true, head(kept)];
    } else {
      return [true, kept];
    }
  } else {
    return [true, c0];
  }
}

/** Strip erased trait/impl effect variables `evset` from a `def` form's header capability clause. */
// local
function xarT18bEraseDefEffvars(d: unknown, evset: unknown): unknown {
  if (((evset === null) ||
    (!(pairp(d) && al_truthy(xarT15DefHeadP(head(d))) && pairp(tail(tail(d))))))) {
    return d;
  } else {
    const rest = tail(tail(tail(d)));
    const hasRet = (
      pairp(rest)
        ? (
          symbolp(head(rest))
            ? (al_truthy(xarStrEq2(al_str(head(rest)), "->", "|->|")) ? pairp(tail(rest)) : null)
            : null
        )
        : null
    );
    const after = (al_truthy(hasRet) ? tail(tail(rest)) : rest);
    if ((pairp(after) && al_truthy(xarCapSpecValidEvP(head(after), evset)))) {
      const [keep, nc] = xarT18bStripEvsetFromCap(head(after), evset);
      const tail_2 = (al_truthy(keep) ? cons(nc, tail(after)) : tail(after));
      const nrest = (al_truthy(hasRet) ? cons(head(rest), cons(head(tail(rest)), tail_2)) : tail_2);
      return cons(head(d), cons(head(tail(d)), cons(nth(2n, d), nrest)));
    } else {
      return d;
    }
  }
}

/** Erase effect arguments from one `:super` specification (single header or list of headers). */
// local
function xarT18bEraseSuperSpec(sp: unknown): unknown {
  if ((pairp(sp) && symbolp(head(sp)))) {
    return cons(head(sp), xarT18bStripEffArgs(tail(sp)));
  } else if ((pairp(sp) && al_truthy(xarProperListP(sp)))) {
    return xarMapList(
      sp,
      ((h) => {
        if ((pairp(h) && symbolp(head(h)))) {
          return cons(head(h), xarT18bStripEffArgs(tail(h)));
        } else {
          return h;
        }
      })
    );
  } else {
    return sp;
  }
}

/** Rewrite trait body entries: strip effect args from `:super` and strip trait effect vars from method clauses. */
// local
function xarT18bEraseTraitBody(xs: unknown, evset: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if ((symbolp(head(xs)) && al_equal(stringDowncase(al_str(head(xs))), ":super") && pairp(tail(xs)))) {
    return xarT18bEraseTraitBody(tail(tail(xs)), evset, cons(xarT18bEraseSuperSpec(head(tail(xs))), cons(head(xs), acc)));
  } else if ((pairp(head(xs)) && al_truthy(xarT15DefHeadP(head(head(xs)))) && pairp(tail(tail(head(xs)))))) {
    return xarT18bEraseTraitBody(tail(xs), evset, cons(xarT18bEraseDefEffvars(head(xs), evset), acc));
  } else {
    return xarT18bEraseTraitBody(tail(xs), evset, cons(head(xs), acc));
  }
}

/** Rewrite a trait declaration: erase header effect params, record `(:alien-eff-params ...)` and `(:alien-t18b-dyn)`. */
// local
function xarT18bEraseTrait(f: unknown, scope: string, dset: unknown): unknown {
  const [traw, _tv] = xarTraitHdr(f);
  const tkey = xarT18bScopeKey(scope, traw);
  const vps = xarT18bTraitVparams(f);
  const eps = xarT18bTraitEparams(f);
  const evset = (
    (eps === null)
      ? null
      : xarTparamStrsToSet(
        xarMapList(
          eps,
          ((e) => {
            return stringDowncase(al_str(e));
          })
        ),
        new Map()
      )
  );
  const nhdr = (pairp(head(tail(f))) ? cons(head(head(tail(f))), vps) : head(tail(f)));
  const nbody0 = xarT18bEraseTraitBody(tail(tail(f)), evset, null);
  const nbody1 = (
    (eps === null)
      ? nbody0
      : xarAppendFast(nbody0, [cons(stringToSymbol(":alien-eff-params"), eps)])
  );
  const nbody = (dset.has(tkey) ? xarAppendFast(nbody1, [[stringToSymbol(":alien-t18b-dyn")]]) : nbody1);
  return cons(head(f), cons(nhdr, nbody));
}

/** Split a list at `:where` into `(values before after-where)`. */
// local
function xarT18bSplitWhere(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(acc), null];
  } else if (al_eq(head(xs), sym(":where"))) {
    return [reverse(acc), tail(xs)];
  } else {
    return xarT18bSplitWhere(tail(xs), cons(head(xs), acc));
  }
}

/** Erase effect arguments from every non-equality constraint in a `:where` list. */
// local
function xarT18bEraseWhere(cs: unknown): unknown {
  return xarMapList(
    cs,
    ((c) => {
      if ((pairp(c) && symbolp(head(c)) && (!(al_eq(head(c), sym("=")))))) {
        return cons(head(c), xarT18bStripEffArgs(tail(c)));
      } else {
        return c;
      }
    })
  );
}

/** Check whether a single erased `:where` constraint `(Trait v)` can fold into shorthand on a declared param `v`. */
// local
function xarT18bFoldableUnaryCP(c: unknown, pset: unknown, scope: string, tmap: unknown, allowT15: unknown): boolean {
  return (
    pairp(c)
      ? (
        symbolp(head(c))
          ? (
            (!(al_eq(head(c), sym("="))))
              ? (
                pairp(tail(c))
                  ? (
                    (tail(tail(c)) === null)
                      ? (
                        symbolp(head(tail(c)))
                          ? (
                            pset.has(stringDowncase(al_str(head(tail(c)))))
                              ? (
                                al_truthy(allowT15)
                                  ? allowT15
                                  : (() => {
                                    const tf = (tmap.get(xarT18bResolveTkey(al_str(head(c)), scope, tmap)) ?? null);
                                    return al_bool((!al_truthy(xarT18bTraitIsT15P(tf))));
                                  })()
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

/** Add trait `tr` to parameter `v`'s shorthand constraint list in `ps`. */
// local
function xarT18bAddShorthandC(ps: unknown, vlow: string, tr: unknown): unknown {
  return xarMapList(
    ps,
    ((p) => {
      const pn = xarTparamEltName(p);
      const cur = (pairp(p) ? p : [p]);
      if (al_equal(pn, vlow)) {
        return xarAppendFast(cur, [tr]);
      } else {
        return p;
      }
    })
  );
}

/** Fold every unary `:where` constraint in `cs` onto the matching parameter in `ps`. */
// local
function xarT18bFoldWhereIntoParams(ps: unknown, cs: unknown): unknown {
  if ((!pairp(cs))) {
    return ps;
  } else {
    const c = head(cs);
    return xarT18bFoldWhereIntoParams(xarT18bAddShorthandC(ps, stringDowncase(al_str(head(tail(c)))), head(c)), tail(cs));
  }
}

/** Rewrite a generic `def` header: erase effect arguments from `:where`, folding pure-unary non-T15 constraints into shorthand. */
// local
function xarT18bEraseDefHdr(hdr: unknown, scope: string, tmap: unknown): unknown {
  if ((!pairp(hdr))) {
    return hdr;
  } else {
    const [ps0, cs0] = xarT18bSplitWhere(tail(hdr), null);
    if ((cs0 === null)) {
      return hdr;
    } else {
      const cs = xarT18bEraseWhere(cs0);
      const vsyms = xarFilter(
        ps0,
        ((p) => {
          return al_bool((!al_truthy(xarT18bEffSymP(p))));
        })
      );
      const pset = xarTparamStrsToSet(xarMapList(vsyms, xarTparamEltName), new Map());
      const canFold = xarAllP(
        cs,
        ((c) => {
          return xarT18bFoldableUnaryCP(c, pset, scope, tmap, null);
        })
      );
      if (al_truthy(canFold)) {
        return cons(head(hdr), xarT18bFoldWhereIntoParams(ps0, cs));
      } else {
        return cons(head(hdr), xarAppendFast(ps0, cons(sym(":where"), cs)));
      }
    }
  }
}

/** Rewrite an `impl` declaration: strip target effect args, fold parameterized impl `:where`, strip impl effect vars from members. */
// local
function xarT18bEraseImpl(f: unknown, scope: string, lang: string, tmap: unknown): unknown {
  const isParam = xarT15ParamImplP(f);
  const hdr0 = (al_truthy(isParam) ? nth(2n, f) : head(tail(f)));
  const nhdr = cons(head(hdr0), xarT18bStripEffArgs(tail(hdr0)));
  const body0 = (al_truthy(isParam) ? tail(tail(tail(f))) : tail(tail(f)));
  if ((!al_truthy(isParam))) {
    return cons(head(f), cons(nhdr, body0));
  } else {
    const [ps0, cs0] = xarT18bSplitWhere(head(tail(f)), null);
    const vps = xarFilter(
      ps0,
      ((p) => {
        return al_bool((!al_truthy(xarT18bEffSymP(p))));
      })
    );
    const eps = xarFilter(ps0, xarT18bEffSymP);
    const evset = (
      (eps === null)
        ? null
        : xarTparamStrsToSet(
          xarMapList(
            eps,
            ((e) => {
              return stringDowncase(al_str(e));
            })
          ),
          new Map()
        )
    );
    const cs = xarT18bEraseWhere(cs0);
    const pset = xarTparamStrsToSet(xarMapList(vps, xarTparamEltName), new Map());
    const bad = xarFilter(
      cs,
      ((c) => {
        return al_bool((!(al_truthy(xarT18bFoldableUnaryCP(c, pset, scope, tmap, true)))));
      })
    );
    if (pairp(bad)) {
      throw new Error(("render: non-unary :where constraint " + formatSexp(head(bad)) + " in parameterized impl is not supported in " + lang));
    } else {
      const folded = xarT18bFoldWhereIntoParams(vps, cs);
      const nbody = xarMapList(
        body0,
        ((d) => {
          return xarT18bEraseDefEffvars(d, evset);
        })
      );
      if ((folded === null)) {
        return cons(head(f), cons(nhdr, nbody));
      } else {
        return cons(head(f), cons(folded, cons(nhdr, nbody)));
      }
    }
  }
}

/** Rewrite top-level and inline-module forms in `xar-t18b-prepare-pre`. */
// local
function xarT18bEraseForms(forms: unknown, scope: string, lang: string, tmap: unknown, dset: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const nf = ((!(pairp(f) && symbolp(head(f)))) ? f : ((al_equal(al_str(head(f)), "module") && pairp(tail(f)) && symbolp(head(tail(f)))) ? cons(
      head(f),
      cons(
        head(tail(f)),
        xarT18bEraseForms(tail(tail(f)), xarT18bScopeKey(scope, al_str(head(tail(f)))), lang, tmap, dset, null)
      )
    ) : (al_truthy(xarTraitFormP(f)) ? xarT18bEraseTrait(f, scope, dset) : (al_truthy(xarImplFormP(f)) ? xarT18bEraseImpl(f, scope, lang, tmap) : ((al_truthy(xarT15DefHeadP(head(f))) && pairp(tail(f)) && pairp(tail(tail(f)))) ? cons(head(f), cons(xarT18bEraseDefHdr(head(tail(f)), scope, tmap), tail(tail(f)))) : f)))));
    return xarT18bEraseForms(tail(forms), scope, lang, tmap, dset, cons(nf, acc));
  }
}

/**
 * Wave-T18B Phase 1 pre-pass (runs before `xar-t11-desugar`): erase effects from traits, impls, and `:where`
 * constraints, validate object safety for all `dyn` traits, and mark dyn-used traits.
 */
export function xarT18bPreparePre(forms: unknown, lang: string): unknown {
  if ((al_equal(lang, "compact") || (!al_truthy(xarT18bActiveP(forms))))) {
    return forms;
  } else {
    const tmap = xarT18bIndexTraits(forms, "", new Map());
    const dset = xarT18bCollectDynTraits(forms, "", lang, tmap, new Map());
    return xarT18bEraseForms(forms, "", lang, tmap, dset, null);
  }
}

/** Fast scan returning true when `forms` contains any `(dyn ...)` type or `(pack-dyn ...)` expression. */
// local
function xarT18bHasDynP(todo: unknown): boolean {
  if ((!pairp(todo))) {
    return null;
  } else {
    const x = head(todo);
    const rest = tail(todo);
    if ((!pairp(x))) {
      return xarT18bHasDynP(rest);
    } else if ((symbolp(head(x)) && al_truthy(xarStrEq2(al_str(head(x)), "quote", "quasiquote")))) {
      return xarT18bHasDynP(rest);
    } else if ((al_truthy(xarT18bDynTypeP(x)) || al_truthy(xarT18bPackDynP(x)))) {
      return true;
    } else {
      return xarT18bHasDynP(xarPushListRev(x, rest));
    }
  }
}

/** Index traits, struct constructors/accessors, ADT constructors, aliases, and function return types for dyn lowering. */
// local
function xarT18bDynIndex(forms: unknown, scope: string, idx: unknown): unknown {
  if ((!pairp(forms))) {
    return idx;
  } else {
    const f = head(forms);
    const hn = ((pairp(f) && symbolp(head(f))) ? stringDowncase(al_str(head(f))) : "");
    const idx1 = ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f)))) ? xarT18bDynIndex(tail(tail(f)), xarT18bScopeKey(scope, al_str(head(tail(f)))), idx) : (al_truthy(xarTraitFormP(f)) ? xarT18bDynIdxTrait(f, scope, idx) : ((al_truthy(xarStrEq2(hn, "struct", "defstruct")) && pairp(tail(f))) ? xarT18bDynIdxStruct(head(tail(f)), tail(tail(f)), scope, idx) : ((al_truthy(xarStrEq2(hn, "data", "deftype")) && pairp(tail(f))) ? xarT18bDynIdxData(head(tail(f)), tail(tail(f)), scope, idx) : ((al_equal(hn, "type") && pairp(tail(f)) && symbolp(head(tail(f))) && pairp(tail(tail(f)))) ? mapPut(idx, ("alias/" + xarT18bScopeKey(scope, al_str(head(tail(f))))), nth(2n, f)) : ((pairp(f) &&
      al_truthy(xarT15DefHeadP(head(f))) &&
      pairp(tail(tail(f))) &&
      al_truthy(xarFnHdrP(head(tail(f))))) ? (() => {
      const hdr = head(tail(f));
      const nm = al_str((pairp(hdr) ? head(hdr) : hdr));
      const rt = xarT15Return(tail(tail(tail(f))));
      if ((rt === null)) {
        return idx;
      } else {
        return mapPut(idx, ("ret/" + xarT18bScopeKey(scope, nm)), rt);
      }
    })() : idx))))));
    return xarT18bDynIndex(tail(forms), scope, idx1);
  }
}

/** Index a trait form and its method declarations into `idx`. */
// local
function xarT18bDynIdxTrait(f: unknown, scope: string, idx: unknown): unknown {
  const [traw, _tv] = xarTraitHdr(f);
  const tkey = xarT18bScopeKey(scope, traw);
  return mapPut(idx, ("trait/" + tkey), f);
}

/** Index struct constructors (`S`, `make-S`) and field accessors (`S-field`) into `idx`. */
// local
function xarT18bDynIdxStruct(hdr: unknown, fields: unknown, scope: string, idx: unknown): unknown {
  const nm = al_str((pairp(hdr) ? head(hdr) : hdr));
  const k1 = xarT18bScopeKey(scope, nm);
  const k2 = xarT18bScopeKey(scope, ("make-" + nm));
  const i1 = mapPut(mapPut(idx, ("ret/" + k1), hdr), ("ret/" + k2), hdr);
  return xarT18bDynIdxSfields(nm, fields, scope, i1);
}

/** Index each field accessor `S-field -> field-type` into `idx`. */
// local
function xarT18bDynIdxSfields(snm: string, fields: unknown, scope: string, idx: unknown): unknown {
  if ((!pairp(fields))) {
    return idx;
  } else {
    const [fsym, ht, fty] = xarSplitTypedItem(head(fields));
    const idx1 = (
      al_truthy(ht)
        ? mapPut(idx, ("ret/" + xarT18bScopeKey(scope, (snm + "-" + al_str(fsym)))), fty)
        : idx
    );
    return xarT18bDynIdxSfields(snm, tail(fields), scope, idx1);
  }
}

/** Index ADT variant constructors into `idx`. */
// local
function xarT18bDynIdxData(hdr: unknown, vs: unknown, scope: string, idx: unknown): unknown {
  if ((!pairp(vs))) {
    return idx;
  } else {
    const v = head(vs);
    const nm = al_str((pairp(v) ? head(v) : v));
    const k = xarT18bScopeKey(scope, nm);
    return xarT18bDynIdxData(hdr, tail(vs), scope, mapPut(idx, ("ret/" + k), hdr));
  }
}

/** Look up an entry under `ns` in `idx`, checking lexical `scope` first then top level. */
// local
function xarT18bIdxGet(idx: unknown, ns: string, raw: string, scope: string): unknown {
  const low = stringDowncase(raw);
  const loc = (al_equal(scope, "") ? low : (scope + "/" + low));
  if ((bytesFindByte(low, 0n, 47n) >= 0n)) {
    return (idx.get((ns + low)) ?? null);
  } else if (idx.has((ns + loc))) {
    return (idx.get((ns + loc)) ?? null);
  } else {
    return (idx.get((ns + low)) ?? null);
  }
}

/** Expand top-level or scoped type aliases up to `lim` hops so `(type MyDyn (dyn Source))` resolves cleanly. */
// local
function xarT18bExpandAlias(ty: unknown, idx: unknown, scope: string, lim: bigint): unknown {
  if (((lim <= 0n) || (!symbolp(ty)))) {
    return ty;
  } else {
    const hit = xarT18bIdxGet(idx, "alias/", al_str(ty), scope);
    if ((hit === null)) {
      return ty;
    } else {
      return xarT18bExpandAlias(hit, idx, scope, al_wrap((lim - 1n)));
    }
  }
}

/** Unwrap aliases and optional `(? T)` around a `(dyn ...)` type when resolving a method receiver. */
// local
function xarT18bAsDynType(ty: unknown, idx: unknown, scope: string): unknown {
  const t1 = xarT18bExpandAlias(ty, idx, scope, 8n);
  if (al_truthy(xarT18bDynTypeP(t1))) {
    return t1;
  } else if ((pairp(t1) && symbolp(head(t1)) && al_equal(al_str(head(t1)), "?") && pairp(tail(t1)))) {
    const t2 = xarT18bExpandAlias(head(tail(t1)), idx, scope, 8n);
    if (al_truthy(xarT18bDynTypeP(t2))) {
      return t2;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Find method `mlow` on trait `tkey` or any transitive supertrait in `idx`, returning `(values owner-tkey method-decl)`. */
// local
function xarT18bFindDynMethod(tkey: string, mlow: string, idx: unknown, seen: unknown): unknown {
  if (seen.has(tkey)) {
    return [null, null];
  } else {
    const tf = (idx.get(("trait/" + tkey)) ?? null);
    if ((tf === null)) {
      return [null, null];
    } else {
      const hit = head(xarFilter(
        xarTraitMethods(tf),
        ((d) => {
          return al_equal(stringDowncase(al_str(head(d))), mlow);
        })
      ));
      if ((!(hit === null))) {
        return [tkey, hit];
      } else {
        return xarT18bFindDynMethodSupers(xarTraitSuperRaws(tf), al_or(xarKeyMod(tkey), () => ""), mlow, idx, mapPut(seen, tkey, true));
      }
    }
  }
}

/** Search supertraits for method `mlow` in `xar-t18b-find-dyn-method`. */
// local
function xarT18bFindDynMethodSupers(raws: unknown, scope: string, mlow: string, idx: unknown, seen: unknown): unknown {
  if ((!pairp(raws))) {
    return [null, null];
  } else {
    const low = stringDowncase(head(raws));
    const sk = ((al_equal(scope, "") || (bytesFindByte(low, 0n, 47n) >= 0n)) ? low : (idx.has(("trait/" + scope + "/" + low)) ? (scope + "/" + low) : low));
    const [ok, d] = xarT18bFindDynMethod(sk, mlow, idx, seen);
    if ((!(ok === null))) {
      return [ok, d];
    } else {
      return xarT18bFindDynMethodSupers(tail(raws), scope, mlow, idx, seen);
    }
  }
}

/** Substitute associated-type projections `(Elem s)` or bare `Elem` in `ty` using `dyn` spec bindings `bmap`. */
export function xarT18bSubstAssocs(ty: unknown, bmap: unknown): unknown {
  if (((ty === null) || (bmap === null))) {
    return ty;
  } else if (symbolp(ty)) {
    return al_map_get_or(bmap, stringDowncase(al_str(ty)), ty);
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const hit = (bmap.get(stringDowncase(al_str(head(ty)))) ?? null);
    if ((!(hit === null))) {
      return hit;
    } else {
      return cons(
        head(ty),
        xarMapList(
          tail(ty),
          ((x) => {
            return xarT18bSubstAssocs(x, bmap);
          })
        )
      );
    }
  } else if (pairp(ty)) {
    return cons(xarT18bSubstAssocs(head(ty), bmap), xarT18bSubstAssocs(tail(ty), bmap));
  } else {
    return ty;
  }
}

/** Bind parameter types into `vmap` (`var-low -> raw-type-or-nil`) for `xar-t18b-dyn-walk-expr`. */
// local
function xarT18bBindParams(ps: unknown, vmap: unknown): unknown {
  if ((!pairp(ps))) {
    return vmap;
  } else if ((symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    return xarT18bBindParams(tail(ps), vmap);
  } else {
    const [psym, ht, ty] = xarSplitTypedItem(head(ps));
    return xarT18bBindParams(tail(ps), mapPut(vmap, stringDowncase(al_str(psym)), (al_truthy(ht) ? ty : null)));
  }
}

/** Infer element type of a container type expression for `car`, `at`, `vec-ref`, `get`, etc. */
// local
function xarT18bElemType(hn: string, cty0: unknown, idx: unknown, scope: string): unknown {
  const cty = xarT18bExpandAlias(cty0, idx, scope, 8n);
  if ((pairp(cty) && symbolp(head(cty)) && pairp(tail(cty)))) {
    const [_b, chn] = xarStripBang(stringDowncase(al_str(head(cty))));
    if (((al_equal(hn, "car") || al_equal(hn, "list-head-or")) &&
      (al_equal(chn, "list") || al_equal(chn, "pair")))) {
      return head(tail(cty));
    } else if (((al_equal(hn, "at") ||
        al_equal(hn, "vec-ref") ||
        al_equal(hn, "pvec-ref") ||
        al_equal(hn, "vec-get-or") ||
        al_equal(hn, "pvec-get-or") ||
        al_equal(hn, "nth") ||
        al_equal(hn, "elt")) &&
      (al_equal(chn, "vec") || al_equal(chn, "pvec") || al_equal(chn, "list")))) {
      return head(tail(cty));
    } else if (((al_equal(hn, "get") ||
        al_equal(hn, "map-get") ||
        al_equal(hn, "get-or") ||
        al_equal(hn, "map-get-or")) &&
      al_equal(chn, "map") &&
      pairp(tail(tail(cty))))) {
      return nth(2n, cty);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`. */
// local
function xarT18bWalkExprs(xs: unknown, vmap: unknown, idx: unknown, scope: string, lang: string, accE: unknown, accT: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(accE), reverse(accT)];
  } else {
    const [e, ty] = xarT18bDynWalkExpr(head(xs), vmap, idx, scope, lang);
    return xarT18bWalkExprs(tail(xs), vmap, idx, scope, lang, cons(e, accE), cons(ty, accT));
  }
}

/** Walk `let` / `let*` / `par-let` bindings, threading inferred local types into `inner`. */
// local
function xarT18bWalkLet(bs: unknown, outer: unknown, inner: unknown, star: boolean, idx: unknown, scope: string, lang: string, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [reverse(acc), inner];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xarT18bWalkLet(tail(bs), outer, inner, star, idx, scope, lang, cons(b, acc));
    } else {
      const [sym_2, ht, dty] = xarSplitLetLhs(head(b));
      const [e, ity] = xarT18bDynWalkExpr(head(tail(b)), (al_truthy(star) ? inner : outer), idx, scope, lang);
      const ty = (al_truthy(ht) ? dty : ity);
      return xarT18bWalkLet(tail(bs), outer, mapPut(inner, stringDowncase(al_str(sym_2)), ty), star, idx, scope, lang, cons(cons(head(b), cons(e, tail(tail(b)))), acc));
    }
  }
}

/** Walk `match` / `cond` / `case` clauses while clearing shadowed match binders. */
// local
function xarT18bWalkClauses(cls: unknown, mode: string, vmap: unknown, idx: unknown, scope: string, lang: string, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const c = head(cls);
    if ((!pairp(c))) {
      return xarT18bWalkClauses(tail(cls), mode, vmap, idx, scope, lang, cons(c, acc));
    } else {
      const [hd, _ht] = (al_equal(mode, "cond") ? xarT18bDynWalkExpr(head(c), vmap, idx, scope, lang) : [head(c), null]);
      const [bs, _ts] = xarT18bWalkExprs(tail(c), vmap, idx, scope, lang, null, null);
      return xarT18bWalkClauses(tail(cls), mode, vmap, idx, scope, lang, cons(cons(hd, bs), acc));
    }
  }
}

/** Lower a `(pack-dyn spec expr)` expression into `(__xar_t18b_dyn_pack meta expr2)`. */
// local
function xarT18bLowerPack(x: unknown, vmap: unknown, idx: unknown, scope: string, lang: string): unknown {
  const spec = head(tail(x));
  const [_ok, tsym, _effs, _assocs, _err] = xarT18bParseDynSpec(spec);
  const [e2, cty0] = xarT18bDynWalkExpr(nth(2n, x), vmap, idx, scope, lang);
  const low = stringDowncase(al_str(tsym));
  const tkey = ((al_equal(scope, "") || (bytesFindByte(low, 0n, 47n) >= 0n)) ? low : (idx.has(("trait/" + scope + "/" + low)) ? (scope + "/" + low) : low));
  const cty = ((cty0 === null) ? null : xarT18bExpandAlias(cty0, idx, scope, 8n));
  const retTy = [sym("dyn"), spec];
  return [[sym("__xar_t18b_dyn_pack"), [tkey, cty, spec, retTy], e2], retTy];
}

/** Lower a call expression, emitting `__xar_t18b_dyn_call` when arg 0 has a `(dyn ...)` type and callee is its method. */
// local
function xarT18bLowerCall(x: unknown, vmap: unknown, idx: unknown, scope: string, lang: string): unknown {
  const hd = head(x);
  const hn = stringDowncase(al_str(hd));
  const [es, ts] = xarT18bWalkExprs(tail(x), vmap, idx, scope, lang, null, null);
  const shadowed = al_bool(vmap.has(hn));
  const dty = (
    ((!al_truthy(shadowed)) && pairp(ts) && (!(head(ts) === null)))
      ? xarT18bAsDynType(head(ts), idx, scope)
      : null
  );
  if ((!(dty === null))) {
    const [_ok, tsym, _effs, assocs, _err] = xarT18bParseDynSpec(head(tail(dty)));
    const low = stringDowncase(al_str(tsym));
    const tkey = ((al_equal(scope, "") || (bytesFindByte(low, 0n, 47n) >= 0n)) ? low : (idx.has(("trait/" + scope + "/" + low)) ? (scope + "/" + low) : low));
    const mlow = xarKeyBase(hn);
    const [owner, mdecl] = xarT18bFindDynMethod(tkey, mlow, idx, new Map());
    if ((!(owner === null))) {
      const [mraw, _ps, hasRet, rty0] = xarTraitMethodParts(mdecl);
      const rty = (al_truthy(hasRet) ? xarT18bSubstAssocs(rty0, xarT18bAssocBindMap(assocs, new Map())) : null);
      return [cons(
        sym("__xar_t18b_dyn_call"),
        cons([tkey, owner, stringToSymbol(mraw), head(tail(dty)), rty], es)
      ), rty];
    } else {
      return [cons(hd, es), xarT18bInferCallTy(hn, ts, idx, scope)];
    }
  } else {
    return [cons(hd, es), xarT18bInferCallTy(hn, ts, idx, scope)];
  }
}

/** Infer the result type of a non-dyn call expression from builtins, container accessors, and indexed signatures. */
// local
function xarT18bInferCallTy(hn: string, ts: unknown, idx: unknown, scope: string): unknown {
  if (((al_equal(hn, "car") ||
      al_equal(hn, "list-head-or") ||
      al_equal(hn, "at") ||
      al_equal(hn, "vec-ref") ||
      al_equal(hn, "pvec-ref") ||
      al_equal(hn, "vec-get-or") ||
      al_equal(hn, "pvec-get-or") ||
      al_equal(hn, "get") ||
      al_equal(hn, "map-get") ||
      al_equal(hn, "get-or") ||
      al_equal(hn, "map-get-or")) &&
    pairp(ts) &&
    (!(head(ts) === null)))) {
    return xarT18bElemType(hn, head(ts), idx, scope);
  } else if (((al_equal(hn, "nth") || al_equal(hn, "elt")) &&
    pairp(ts) &&
    pairp(tail(ts)) &&
    (!(head(tail(ts)) === null)))) {
    return xarT18bElemType(hn, head(tail(ts)), idx, scope);
  } else if ((al_equal(hn, "cdr") && pairp(ts))) {
    return head(ts);
  } else if (((al_equal(hn, "vec-append") ||
      al_equal(hn, "vec-push") ||
      al_equal(hn, "vec-sub") ||
      al_equal(hn, "vec-take") ||
      al_equal(hn, "vec-drop") ||
      al_equal(hn, "vec-tail")) &&
    pairp(ts))) {
    return head(ts);
  } else if ((al_equal(hn, "list") && pairp(ts) && (!(head(ts) === null)))) {
    return [sym("list"), head(ts)];
  } else if ((al_equal(hn, "vec") && pairp(ts) && (!(head(ts) === null)))) {
    return [sym("vec"), head(ts)];
  } else if ((al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "fx+") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "len"))) {
    return sym("i64");
  } else if ((al_equal(hn, "cat") || al_equal(hn, "str") || al_equal(hn, "sub"))) {
    return sym("str");
  } else if ((al_equal(hn, "f64+") || al_equal(hn, "f64-"))) {
    return sym("f64");
  } else if ((al_equal(hn, "=") || al_equal(hn, "not") || al_equal(hn, "null"))) {
    return sym("bool");
  } else {
    return xarT18bIdxGet(idx, "ret/", hn, scope);
  }
}

/** Walk one expression in `xar-t18b-prepare-dyn`, lowering `pack-dyn` and `dyn` method calls. */
// local
function xarT18bDynWalkExpr(x: unknown, vmap: unknown, idx: unknown, scope: string, lang: string): unknown {
  if (f64p(x)) {
    return [x, sym("f64")];
  } else if (numberp(x)) {
    return [x, sym("i64")];
  } else if (stringp(x)) {
    return [x, sym("str")];
  } else if (al_eq(x, true)) {
    return [x, sym("bool")];
  } else if ((symbolp(x) && (!(x === null)))) {
    return [x, al_or(
      (vmap.get(stringDowncase(al_str(x))) ?? null),
      () => xarT18bIdxGet(idx, "ret/", al_str(x), scope)
    )];
  } else if ((!(pairp(x) && al_truthy(xarProperListP(x))))) {
    return [x, null];
  } else if ((!symbolp(head(x)))) {
    const [es, _ts] = xarT18bWalkExprs(x, vmap, idx, scope, lang, null, null);
    return [es, null];
  } else {
    const h = stringDowncase(al_str(head(x)));
    if (al_truthy(xarStrEq2(h, "quote", "quasiquote"))) {
      return [x, null];
    } else if (al_truthy(xarT18bPackDynP(x))) {
      return xarT18bLowerPack(x, vmap, idx, scope, lang);
    } else if (((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) &&
      pairp(tail(x)) &&
      al_truthy(xarProperListP(head(tail(x)))))) {
      const [bs, inner] = xarT18bWalkLet(head(tail(x)), vmap, vmap, al_equal(h, "let*"), idx, scope, lang, null);
      const [es, ts] = xarT18bWalkExprs(tail(tail(x)), inner, idx, scope, lang, null, null);
      return [cons(head(x), cons(bs, es)), ((ts === null) ? null : xarListLast(ts))];
    } else if ((al_truthy(xarStrEq2(h, "bind", "mv-let")) && pairp(tail(x)) && pairp(tail(tail(x))))) {
      const [prod, _pt] = xarT18bDynWalkExpr(nth(2n, x), vmap, idx, scope, lang);
      const inner = xarT18bBindParams(head(tail(x)), vmap);
      const [es, ts] = xarT18bWalkExprs(tail(tail(tail(x))), inner, idx, scope, lang, null, null);
      return [cons(head(x), cons(head(tail(x)), cons(prod, es))), ((ts === null) ? null : xarListLast(ts))];
    } else if ((al_equal(h, "lambda") && pairp(tail(x)))) {
      const inner = xarT18bBindParams(head(tail(x)), vmap);
      const [es, _ts] = xarT18bWalkExprs(tail(tail(x)), inner, idx, scope, lang, null, null);
      return [cons(head(x), cons(head(tail(x)), es)), null];
    } else if ((al_equal(h, "if") && pairp(tail(x)))) {
      const [es, ts] = xarT18bWalkExprs(tail(x), vmap, idx, scope, lang, null, null);
      const ty = ((pairp(tail(ts)) && (!(head(tail(ts)) === null))) ? head(tail(ts)) : (pairp(tail(tail(ts))) ? head(tail(tail(ts))) : null));
      return [cons(head(x), es), ty];
    } else if (al_equal(h, "progn")) {
      const [es, ts] = xarT18bWalkExprs(tail(x), vmap, idx, scope, lang, null, null);
      return [cons(head(x), es), ((ts === null) ? null : xarListLast(ts))];
    } else if (al_equal(h, "cond")) {
      return [cons(head(x), xarT18bWalkClauses(tail(x), "cond", vmap, idx, scope, lang, null)), null];
    } else if ((al_truthy(xarStrEq2(h, "case", "match")) && pairp(tail(x)))) {
      const [sc, _st] = xarT18bDynWalkExpr(head(tail(x)), vmap, idx, scope, lang);
      return [cons(head(x), cons(sc, xarT18bWalkClauses(tail(tail(x)), h, vmap, idx, scope, lang, null))), null];
    } else {
      return xarT18bLowerCall(x, vmap, idx, scope, lang);
    }
  }
}

/** Walk a `def` / `def-` / `defun` / `defun-local` form in `xar-t18b-prepare-dyn`. */
// local
function xarT18bDynWalkDef(f: unknown, idx: unknown, scope: string, lang: string): unknown {
  const ps = nth(2n, f);
  const rest = tail(tail(tail(f)));
  const hasRet = (
    pairp(rest)
      ? (
        symbolp(head(rest))
          ? (al_truthy(xarStrEq2(al_str(head(rest)), "->", "|->|")) ? pairp(tail(rest)) : null)
          : null
      )
      : null
  );
  const afterRet = (al_truthy(hasRet) ? tail(tail(rest)) : rest);
  const vmap = xarT18bBindParams(ps, new Map());
  const tps0 = (
    al_truthy(xarFnHdrP(head(tail(f))))
      ? (() => {
        const [_fs, _fr, ts] = xarSplitFnHdr(head(tail(f)));
        return ts;
      })()
      : null
  );
  const evars = (() => {
    const [_vt, evs] = xarPartitionTparams(tps0);
    return evs;
  })();
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  const [hasCap, capSpec, body0] = xarSplitDefunCapEv(afterRet, evset);
  const [body, _ts] = xarT18bWalkExprs(body0, vmap, idx, scope, lang, null, null);
  const t1 = (al_truthy(hasCap) ? cons(capSpec, body) : body);
  const t2 = (al_truthy(hasRet) ? cons(head(rest), cons(head(tail(rest)), t1)) : t1);
  return cons(head(f), cons(head(tail(f)), cons(ps, t2)));
}

/** Walk top-level and module forms in `xar-t18b-prepare-dyn`. */
// local
function xarT18bDynWalkForms(forms: unknown, idx: unknown, scope: string, lang: string, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const nf = ((!(pairp(f) && symbolp(head(f)))) ? f : ((al_equal(al_str(head(f)), "module") && pairp(tail(f)) && symbolp(head(tail(f)))) ? cons(
      head(f),
      cons(
        head(tail(f)),
        xarT18bDynWalkForms(tail(tail(f)), idx, xarT18bScopeKey(scope, al_str(head(tail(f)))), lang, null)
      )
    ) : ((al_truthy(xarT15DefHeadP(head(f))) &&
      pairp(tail(tail(f))) &&
      al_truthy(xarFnHdrP(head(tail(f))))) ? xarT18bDynWalkDef(f, idx, scope, lang) : (al_truthy(xarImplFormP(f)) ? (() => {
      const isp = xarT15ParamImplP(f);
      const body = (al_truthy(isp) ? tail(tail(tail(f))) : tail(tail(f)));
      const nb = xarMapList(
        body,
        ((d) => {
          if ((pairp(d) && al_truthy(xarT15DefHeadP(head(d))) && pairp(tail(tail(d))))) {
            return xarT18bDynWalkDef(d, idx, scope, lang);
          } else {
            return d;
          }
        })
      );
      if (al_truthy(isp)) {
        return cons(head(f), cons(head(tail(f)), cons(nth(2n, f), nb)));
      } else {
        return cons(head(f), cons(head(tail(f)), nb));
      }
    })() : ((al_truthy(xarTraitFormP(f)) ||
      al_truthy(xarStrEq2(al_str(head(f)), "struct", "defstruct")) ||
      al_truthy(xarStrEq2(al_str(head(f)), "data", "type")) ||
      al_truthy(xarStrEq2(al_str(head(f)), "export", "import")) ||
      al_equal(al_str(head(f)), "defmacro")) ? f : (() => {
      const [e, _ty] = xarT18bDynWalkExpr(f, new Map(), idx, scope, lang);
      return e;
    })())))));
    return xarT18bDynWalkForms(tail(forms), idx, scope, lang, cons(nf, acc));
  }
}

/**
 * Wave-T18B Phase 2 pass (runs after `xar-t11-desugar` and `xar-t11-num-pass`, before `xar-t15-prepare`):
 * lower `(pack-dyn ...)` and trait method calls on `(dyn ...)` receivers into target-consumed markers.
 */
export function xarT18bPrepareDyn(forms: unknown, lang: string): unknown {
  if ((al_equal(lang, "compact") || (!al_truthy(xarT18bHasDynP(forms))))) {
    return forms;
  } else {
    const idx = xarT18bDynIndex(forms, "", new Map());
    return xarT18bDynWalkForms(forms, idx, "", lang, null);
  }
}

/** Render a `(dyn <spec>)` existential type in `lang` per Design Section 10.2. */
export function xarT18bRenderDynType(ty: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const [ok, tsym, _effs, assocs, err] = xarT18bParseDynSpec(head(tail(ty)));
  if ((!al_truthy(ok))) {
    throw new Error(("render: dyn type is not supported in " + lang + ": " + err));
  } else {
    const traw = al_str(tsym);
    const tkey = ((stbl === null) ? stringDowncase(traw) : xarResolveTraitKeyEnv(traw, env, stbl));
    const tf = xarTraitFormOf(tkey, stbl);
    const anames = ((tf === null) ? xarMapList(assocs, car) : xarT15NatTraitAssocNames(tf));
    const bmap = xarT18bAssocBindMap(assocs, new Map());
    if (al_equal(lang, "py")) {
      return xarTraitPascalIn(traw, env, stbl, kw, "py");
    } else if (al_equal(lang, "js")) {
      return xarTraitPascalIn(traw, env, stbl, kw, "js");
    } else if (al_equal(lang, "ts")) {
      const base = (xarTraitPascalIn(traw, env, stbl, kw, "ts") + "Dyn");
      const aargs = xarT18bRenderAssocVals(anames, bmap, "ts", kw, env, stbl, tpset);
      if ((aargs === null)) {
        return base;
      } else {
        return (base + "<" + stringJoin(aargs, ", ") + ">");
      }
    } else if (al_equal(lang, "rust")) {
      const tname = xarTraitPascalIn(traw, env, stbl, kw, "rust");
      const eqs = xarT18bRenderRustAssocEqs(anames, bmap, kw, env, stbl, tpset);
      return ("Box<dyn " + tname + ((eqs === null) ? "" : ("<" + stringJoin(eqs, ", ") + ">")) + ">");
    } else if (al_equal(lang, "go")) {
      const tname = xarGoTraitNameIn(traw, env, stbl, kw);
      const aargs = xarT18bRenderAssocVals(anames, bmap, "go", kw, env, stbl, tpset);
      if ((anames === null)) {
        return tname;
      } else {
        return (tname + "Dyn[" + stringJoin(aargs, ", ") + "]");
      }
    } else if (al_equal(lang, "erl")) {
      return "{dyn, atom(), any()}";
    } else if (al_equal(lang, "cpp")) {
      const base = (xarCppTraitNameIn(traw, env, stbl, kw) + "Dyn");
      const aargs = xarT18bRenderAssocVals(anames, bmap, "cpp", kw, env, stbl, tpset);
      return ("std::shared_ptr<" + base + ((aargs === null) ? "" : ("<" + stringJoin(aargs, ", ") + ">")) + ">");
    } else if (al_equal(lang, "swift")) {
      const tname = xarSwLookupPascal(traw, env, stbl, kw);
      const aargs = xarT18bRenderAssocVals(anames, bmap, "swift", kw, env, stbl, tpset);
      return ("any " + tname + ((aargs === null) ? "" : ("<" + stringJoin(aargs, ", ") + ">")));
    } else if (al_equal(lang, "kotlin")) {
      const tname = xarKtLookupPascal(traw, env, stbl, kw);
      const aargs = xarT18bRenderAssocVals(anames, bmap, "kotlin", kw, env, stbl, tpset);
      return (tname + ((aargs === null) ? "" : ("<" + stringJoin(aargs, ", ") + ">")));
    } else {
      return formatSexp(ty);
    }
  }
}

/** Render bound associated-type values in declaration order for generic `dyn` interfaces. */
// local
function xarT18bRenderAssocVals(anames: unknown, bmap: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): unknown {
  return xarMapList(
    anames,
    ((a) => {
      const at = (bmap.get(stringDowncase(al_str(a))) ?? null);
      if ((at === null)) {
        return xarT15TypeIn(sym("any"), lang, kw, env, stbl, tpset);
      } else {
        return xarT15TypeIn(at, lang, kw, env, stbl, tpset);
      }
    })
  );
}

/** Render Rust `Assoc = Type` bindings inside `Box<dyn Trait<Assoc = Type>>`. */
// local
function xarT18bRenderRustAssocEqs(anames: unknown, bmap: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): unknown {
  return xarMapList(
    anames,
    ((a) => {
      const at = (bmap.get(stringDowncase(al_str(a))) ?? null);
      const rt = xarRenderTypeIn(((at === null) ? sym("any") : at), "rust", kw, env, xarStblWithTpset(stbl, tpset));
      return (xarPascalIdent(al_str(a), kw) + " = " + rt);
    })
  );
}

/** Render a TypeScript receiver-bound `export interface <Trait>Dyn` companion for a dyn-used trait. */
export function xarT18bTsDynIface(f: unknown, env: unknown, stbl: unknown): string {
  if ((!al_truthy(xarT18bTraitIsDynP(f)))) {
    return "";
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tname = xarTraitPascalIn(traw, env, stbl, kw, "ts");
    const anames = xarT15NatTraitAssocNames(f);
    const avars = xarMapList(
      anames,
      ((a) => {
        return xarPascalIdent(al_str(a), kw);
      })
    );
    const tpset = xarT18bAssocTpset(anames, avars, new Map());
    const stblTp = xarStblWithTpset(stbl, tpset);
    const allMs = xarT18bDynAllMethods(tkey, stbl);
    const lines = xarT18bTsDynMethods(allMs, env, stblTp, kw, null);
    return ("export interface " + tname + "Dyn" + (
      (avars === null)
        ? ""
        : ("<" + stringJoin(
          xarMapList(
            avars,
            ((v) => {
              return (v + " = unknown");
            })
          ),
          ", "
        ) + ">")
    ) + " {\n" + lines + "}\n\n");
  }
}

/** Build `assoc-low -> RenderedVar` map for dyn interface rendering. */
// local
function xarT18bAssocTpset(anames: unknown, avars: unknown, acc: unknown): unknown {
  if (((anames === null) || (avars === null))) {
    return acc;
  } else {
    return xarT18bAssocTpset(tail(anames), tail(avars), mapPut(acc, stringDowncase(al_str(head(anames))), head(avars)));
  }
}

/** Render receiver-less TypeScript method signatures for `<Trait>Dyn`. */
// local
function xarT18bTsDynMethods(oms: unknown, env: unknown, stblTp: unknown, kw: unknown, acc: unknown): string {
  if ((oms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(tail(head(oms)));
    const [pn, pt] = xarPrepStructFieldsIn((pairp(params) ? tail(params) : null), env, stblTp, "ts", kw, null, null);
    const pstr = xarT18bFmtTypedParams(pn, pt, "unknown", ": ", ", ", null);
    const rstr = (al_truthy(hasRet) ? xarRenderTypeIn(ret, "ts", kw, env, stblTp) : "unknown");
    return xarT18bTsDynMethods(tail(oms), env, stblTp, kw, cons(("  " + xarSanitizeIdent(mraw, "ts", kw) + "(" + pstr + "): " + rstr + ";\n"), acc));
  }
}

/** Format `name<sep>type` parameter lists joined by `jsep`. */
// local
function xarT18bFmtTypedParams(fs: unknown, ts: unknown, dflt: string, sep: string, jsep: string, acc: unknown): string {
  if ((fs === null)) {
    return stringJoin(reverse(acc), jsep);
  } else {
    const ty = (((ts === null) || (head(ts) === null)) ? dflt : head(ts));
    return xarT18bFmtTypedParams(tail(fs), (pairp(ts) ? tail(ts) : null), dflt, sep, jsep, cons((head(fs) + sep + ty), acc));
  }
}

/** Render a dyn-used Rust trait with `&self` receiver methods so `Box<dyn Trait>` is object safe. */
export function xarT18bRustDynTrait(f: unknown, env: unknown, stbl: unknown): string {
  const [traw, tyvar] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tname = xarTraitPascalIn(traw, env, stbl, kw, "rust");
  const sups = xarMapList(
    xarTraitSuperRaws(f),
    ((r) => {
      return xarTraitPascalIn(r, env, stbl, kw, "rust");
    })
  );
  const anames = xarT15NatTraitAssocNames(f);
  const adcls = bytesConcat(
    xarMapList(
      anames,
      ((a) => {
        return ("    type " + xarPascalIdent(al_str(a), kw) + ";\n");
      })
    )
  );
  const stblTp = xarT18bRustAssocStbl(mapPut(((stbl === null) ? new Map() : stbl), "__cur_trait_form", f), tyvar, anames, kw);
  const body = xarT18bRustDynTraitMethods(xarTraitMethods(f), f, env, stblTp, kw, null);
  const recs = xarTraitImplRecs(tkey, stbl);
  const fwd = (
    ((!al_truthy(xarT15TraitP(f))) &&
      (!(recs === null)) &&
      (!(al_truthy(xarTraitHasImplInModP(cm, recs)))))
      ? xarRustTraitForwarders(tkey, env, stbl)
      : ""
  );
  return ("// " + xarSanitizeComment(xarTraitNote(tname), true) + "\n" + xarT18bTraitEffComment(f, "// ") + "pub trait " + tname + ((sups === null) ? "" : (": " + stringJoin(sups, " + "))) + " {\n" + adcls + body + "}\n\n" + fwd);
}

/** Bind `Self` and `Self::Assoc` into `stbl` for Rust dyn-trait method rendering. */
// local
function xarT18bRustAssocStbl(stbl: unknown, tyvar: string, anames: unknown, kw: unknown): unknown {
  const __th_1 = (al_equal(tyvar, "") ? new Map() : mapPut(new Map(), tyvar, "Self"));
  const __th_2 = xarT18bAddSelfAssocs(anames, kw, __th_1);
  return xarStblWithTpset(stbl, __th_2);
}

/** Map each associated type name to `Self::<Assoc>` in a Rust trait type-parameter set. */
// local
function xarT18bAddSelfAssocs(anames: unknown, kw: unknown, m: unknown): unknown {
  if ((anames === null)) {
    return m;
  } else {
    const a = head(anames);
    return xarT18bAddSelfAssocs(tail(anames), kw, mapPut(m, stringDowncase(al_str(a)), ("Self::" + xarPascalIdent(al_str(a), kw))));
  }
}

/** Emit `&self` method items (required and default) inside a dyn-used Rust trait. */
// local
function xarT18bRustDynTraitMethods(ms: unknown, tf: unknown, env: unknown, stblTp: unknown, kw: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ms);
    const dd = xarTraitDfltOf(d, stblTp);
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(d);
    const nm = xarSanitizeIdent(mraw, "rust", kw);
    const p0 = (
      pairp(params)
        ? (() => {
          const [ps, _ht, _t] = xarSplitTypedItem(head(params));
          return xarSanitizeIdent(al_str(ps), "rust", kw);
        })()
        : "self"
    );
    const restPs = (pairp(params) ? tail(params) : null);
    const [pn, pt] = xarPrepStructFieldsIn(restPs, env, stblTp, "rust", kw, null, null);
    const pstr = xarT18bFmtTypedParams(pn, pt, "Val", ": ", ", ", null);
    const sigPs = ((al_len(pstr) === 0n) ? "&self" : ("&self, " + pstr));
    const rstr = (al_truthy(hasRet) ? xarRenderTypeIn(ret, "rust", kw, env, stblTp) : "Val");
    const line = (
      (dd === null)
        ? ("    fn " + nm + "(" + sigPs + ") -> " + rstr + ";\n")
        : (() => {
          const bstr = xarT18bRustDynMethodBody(tf, dd, p0, null, env, stblTp);
          return ("    fn " + nm + "(" + sigPs + ") -> " + rstr + " {\n" + bstr + "    }\n");
        })()
    );
    return xarT18bRustDynTraitMethods(tail(ms), tf, env, stblTp, kw, cons(line, acc));
  }
}

/** Render a Rust `&self` trait default or impl method body, binding the original receiver param `p0` to `self` or `self.clone()`. */
// local
function xarT18bRustDynMethodBody(tf: unknown, dd: unknown, p0: string, doClone: boolean, env: unknown, stbl: unknown): string {
  const st0 = mapDel(mapDel(stbl, "__cur_trait_form"), "__cur_tpset");
  const st1 = (
    (al_truthy(doClone) || (tf === null))
      ? mapPut(st0, "__in_trait_impl", true)
      : (() => {
        const [_tr, tyvar] = xarTraitHdr(tf);
        if (al_equal(tyvar, "")) {
          return mapPut(st0, "__in_trait_impl", true);
        } else {
          const lookup = ((tl) => {
            return xarTraitFormOf(tl, stbl);
          });
          return mapPut(mapPut(mapPut(st0, "__outer_tparams", [xarTraitSelfBound(tf, head(tail(head(tail(tf)))), lookup)]), "__outer_tp_names", mapPut(new Map(), tyvar, "Self")), "__in_trait_impl", true);
        }
      })()
  );
  const code = xarRenderDefunEnv(cons(sym("def"), tail(dd)), null, env, st1, "rust");
  const open = stringFind(code, " {\n", 0n);
  const inner = ((open < 0n) ? "" : xarTrimTrailingBlank(al_sub(code, al_wrap((open + 3n)), al_len(code))));
  const n = al_len(inner);
  const inner2 = (
    ((n >= 2n) && al_equal(al_sub(inner, al_wrap((n - 2n)), n), "}\n"))
      ? al_sub(inner, 0n, al_wrap((n - 2n)))
      : inner
  );
  const bindLine = ("        let " + p0 + " = " + (al_truthy(doClone) ? "self.clone()" : "self") + ";\n");
  return (bindLine + xarIndentBlock(inner2, "    "));
}

/** Render a Rust `impl Trait for Type` block for a dyn-used trait, emitting `&self` methods and associated type bindings. */
export function xarT18bRustDynImpl(f: unknown, env: unknown, stbl: unknown): string {
  const [traw, ty] = xarImplHdr(f);
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tmod = xarKeyMod(tkey);
  const tf = xarTraitFormOf(tkey, stbl);
  const tname = xarTraitPascalIn(traw, env, stbl, kw, "rust");
  const note = xarSanitizeComment(("Alien impl (" + tname + " " + xarTyExprLabel(ty) + ")"), true);
  const recs = xarTraitImplRecs(tkey, stbl);
  const rsEmitFwd = (
    (!al_truthy(xarT15TraitP(tf)))
      ? (al_equal(cm, tmod) ? xarImplIsLastInModP(f, cm, tmod, recs) : null)
      : null
  );
  const fwd = (al_truthy(rsEmitFwd) ? xarRustTraitForwarders(tkey, env, stbl) : "");
  const [tvars, bounds, stblIp] = xarImplTparams(f, stbl, "rust", kw);
  const tystr = xarRenderTypeIn(ty, "rust", kw, env, xarStblRustDyn(stblIp, "rust"));
  const asLines = bytesConcat(
    xarMapList(
      xarT15Assocs(f),
      ((a) => {
        return ("    type " + xarPascalIdent(al_str(head(tail(a))), kw) + " = " + xarRenderTypeIn(nth(2n, a), "rust", kw, env, stblIp) + ";\n");
      })
    )
  );
  const ds = xarFilter(
    xarImplMembers(f),
    ((d) => {
      return al_bool((!(al_truthy(xarImplMemberStubP(f, d)))));
    })
  );
  const stM = (
    (xarImplCons(f) === null)
      ? stbl
      : mapPut(((stbl === null) ? new Map() : stbl), "__outer_tparams", xarImplCons(f))
  );
  const items = xarT18bRustDynImplItems(ds, tf, env, stM, kw, null);
  return ("// " + note + "\nimpl" + xarBrTgen(tvars, bounds, env, stbl, kw, "rust", null) + " " + tname + " for " + tystr + " {\n" + asLines + items + "}\n\n" + fwd);
}

/** Render each `&self` method item inside a dyn-used Rust `impl` block. */
// local
function xarT18bRustDynImplItems(ds: unknown, tf: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ds);
    const mraw = xarImplMemberName(d);
    const nm = xarSanitizeIdent(mraw, "rust", kw);
    const [params, hasRet, ret] = xarDefSigParts(d);
    const p0 = (
      pairp(params)
        ? (() => {
          const [ps, _ht, _t] = xarSplitTypedItem(head(params));
          return xarSanitizeIdent(al_str(ps), "rust", kw);
        })()
        : "_self"
    );
    const restPs = (pairp(params) ? tail(params) : null);
    const [pn, pt] = xarPrepStructFieldsIn(restPs, env, stbl, "rust", kw, null, null);
    const pstr = xarT18bFmtTypedParams(pn, pt, "Val", ": ", ", ", null);
    const sigPs = ((al_len(pstr) === 0n) ? "&self" : ("&self, " + pstr));
    const rstr = (al_truthy(hasRet) ? xarRenderTypeIn(ret, "rust", kw, env, stbl) : "Val");
    const bstr = xarT18bRustDynMethodBody(tf, d, p0, true, env, stbl);
    return xarT18bRustDynImplItems(tail(ds), tf, env, stbl, kw, cons(("    fn " + nm + "(" + sigPs + ") -> " + rstr + " {\n" + bstr + "    }\n"), acc));
  }
}

/** Emit `#[derive(Clone)]\n` on a Rust struct when it has no `dyn` fields and a dyn trait exists in the program. */
export function xarT18bRustStructDerive(f: unknown, env: unknown, stbl: unknown): string {
  if (((!(stbl === null)) &&
    al_truthy(xarT18bStblHasDynP(stbl)) &&
    (!al_truthy(xarT18bHasDynP(tail(tail(f))))))) {
    return "#[derive(Clone)]\n";
  } else {
    return "";
  }
}

/** Return true when `stbl` records at least one dyn-used trait declaration. */
// local
function xarT18bStblHasDynP(stbl: unknown): boolean {
  return xarT18bAnyP(mapKeys(stbl), ((k) => {
    return (
      al_truthy(stringEqAt(k, 0n, "__trait_"))
        ? (
          (!(al_truthy(stringEqAt(k, 0n, "__trait_of_"))))
            ? (
              (!(al_truthy(stringEqAt(k, 0n, "__trait_pascal_"))))
                ? (
                  (!(al_truthy(stringEqAt(k, 0n, "__trait_methods_"))))
                    ? xarT18bTraitIsDynP((stbl.get(k) ?? null))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }));
}

/** Adjust Rust bound-call arguments when calling a `&self` method on a dyn-used trait bound (`&recv` for arg 0). */
export function xarT18bRustBoundArgs(rawHd: string, vals: unknown, env: unknown, stbl: unknown): unknown {
  if ((pairp(vals) && al_truthy(xarT18bMethodIsDynP(rawHd, env, stbl)))) {
    const a0 = head(vals);
    const n = al_len(a0);
    const base = (
      ((n > 8n) && al_equal(al_sub(a0, al_wrap((n - 8n)), n), ".clone()"))
        ? al_sub(a0, 0n, al_wrap((n - 8n)))
        : a0
    );
    return cons(("&" + base), tail(vals));
  } else {
    return vals;
  }
}

/** Adjust Rust monomorphic forwarder call expression when `tf` is a dyn-used trait (`x.m(args...)`). */
export function xarT18bRustFwdCall(tf: unknown, tv: string, nm: string, pn: unknown): string {
  if ((al_truthy(xarT18bTraitIsDynP(tf)) && pairp(pn))) {
    return (head(pn) + "." + nm + "(" + stringJoin(tail(pn), ", ") + ")");
  } else {
    return (tv + "::" + nm + "(" + stringJoin(pn, ", ") + ")");
  }
}

/** Resolve the JS/TS impl dictionary expression for `(owner-tkey, concrete-ty)`, or `nil` when none matches. */
// local
function xarT18bJstsImplObj(ownerTkey: string, cty: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string): unknown {
  if ((cty === null)) {
    return null;
  } else {
    const tf = xarTraitFormOf(ownerTkey, stbl);
    const recs = xarTraitImplRecs(ownerTkey, stbl);
    const want = xarTyExprLabel(cty);
    const wantHead = xarT15NatPatternLabel(cty);
    const hit = xarT18bFindImplForTy(recs, want, wantHead);
    if ((hit === null)) {
      return null;
    } else {
      const imp = xarImplRecForm(hit);
      const isT15 = xarT15TraitP(tf);
      const tname = xarTraitPascalIn(ownerTkey, env, stbl, kw, lang);
      if (al_truthy(isT15)) {
        const wn = xarT15PjtrWitnessName(al_str(xarT15ImplTrait(imp)), xarT15ImplTypes(imp), env, stbl, kw, lang);
        const cs = xarImplCons(imp);
        if ((al_equal(lang, "ts") && (!(cs === null)))) {
          return (wn + "()");
        } else {
          return wn;
        }
      } else {
        const [_tr, ity] = xarImplHdr(imp);
        const lbl = xarImplLabelIn(ownerTkey, tname, ity, env, stbl, kw, lang);
        const cs = xarImplCons(imp);
        if ((al_equal(lang, "ts") && (!(cs === null)))) {
          const targs = (
            (pairp(cty) && pairp(tail(cty)))
              ? xarMapList(
                tail(cty),
                ((t0) => {
                  return xarRenderTypeIn(t0, "ts", kw, env, stbl);
                })
              )
              : xarMapList(
                cs,
                ((_c) => {
                  return "any";
                })
              )
          );
          return (lbl + "<" + stringJoin(targs, ", ") + ">()");
        } else {
          return lbl;
        }
      }
    }
  }
}

/** Locate the impl record in `recs` matching exact type label `want`, or parameterized head `want-head`. */
// local
function xarT18bFindImplForTy(recs: unknown, want: string, wantHead: string): unknown {
  const exact = head(xarFilter(
    recs,
    ((r) => {
      const [_t, ity] = xarImplHdr(xarImplRecForm(r));
      return al_equal(xarTyExprLabel(ity), want);
    })
  ));
  if ((!(exact === null))) {
    return exact;
  } else {
    return head(xarFilter(
      recs,
      ((r) => {
        const [_t, ity] = xarImplHdr(xarImplRecForm(r));
        return al_equal(xarT15NatPatternLabel(ity), wantHead);
      })
    ));
  }
}

/** Render JS/TS method closure entries `{ m1: (a, b) => Impl.m1(__d, a, b), ... }` for `pack-dyn`. */
// local
function xarT18bJstsPackEntries(oms: unknown, cty: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string, traw: string, acc: unknown): string {
  if ((oms === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const owner = head(head(oms));
    const mdecl = tail(head(oms));
    const tf = xarTraitFormOf(owner, stbl);
    const obj = xarT18bJstsImplObj(owner, cty, env, stbl, kw, lang);
    const [mraw, params, _hr, _rt] = xarTraitMethodParts(mdecl);
    const mnm = xarSanitizeIdent(mraw, lang, kw);
    const restPs = (pairp(params) ? tail(params) : null);
    const pnames = xarMapList(
      restPs,
      ((p) => {
        const [ps, _ht, _t] = xarSplitTypedItem(p);
        return xarSanitizeIdent(al_str(ps), lang, kw);
      })
    );
    const pstr = (
      al_equal(lang, "ts")
        ? (() => {
          const [pn, pt] = xarPrepStructFieldsIn(restPs, env, stbl, "ts", kw, null, null);
          return xarT18bFmtTypedParams(pn, pt, "unknown", ": ", ", ", null);
        })()
        : stringJoin(pnames, ", ")
    );
    const callArgs = ((pnames === null) ? "__d" : ("__d, " + stringJoin(pnames, ", ")));
    if ((!(obj === null))) {
      return xarT18bJstsPackEntries(tail(oms), cty, env, stbl, kw, lang, traw, cons((mnm + ": (" + pstr + ") => " + obj + "." + mnm + "(" + callArgs + ")"), acc));
    } else if (((!(tf === null)) &&
      (!al_truthy(xarT15TraitP(tf))) &&
      (!(xarTraitImplRecs(owner, stbl) === null)))) {
      return xarT18bJstsPackEntries(tail(oms), cty, env, stbl, kw, lang, traw, cons((mnm + ": (" + pstr + ") => " + mnm + "(" + callArgs + ")"), acc));
    } else {
      throw new Error(("render: (pack-dyn " + traw + ") requires a statically known receiver type in " + lang));
    }
  }
}

/** Render `(__xar_t18b_dyn_pack meta expr)` in Python, JavaScript, TypeScript, or Rust. */
export function xarT18bPjtrDynPack(args: unknown, env: unknown, stbl: unknown, lang: string): string {
  const meta = head(args);
  const tkey = head(meta);
  const cty = head(tail(meta));
  const spec = nth(2n, meta);
  const retTy = nth(3n, meta);
  const eStr = xarRenderExpr(head(tail(args)), env, stbl, lang);
  const kw = xarEnvKw(env);
  const tf = xarTraitFormOf(tkey, stbl);
  if (al_equal(lang, "rust")) {
    return ("(Box::new(" + eStr + ") as " + xarT18bRenderDynType(retTy, "rust", kw, env, stbl, null) + ")");
  } else if (al_equal(lang, "py")) {
    if (((!(tf === null)) && al_truthy(xarT15TraitP(tf)))) {
      const hit = (
        (cty === null)
          ? null
          : xarT18bFindImplForTy(xarTraitImplRecs(tkey, stbl), xarTyExprLabel(cty), xarT15NatPatternLabel(cty))
      );
      if ((hit === null)) {
        throw new Error(("render: (pack-dyn " + formatSexp(spec) + ") requires a statically known receiver type in py"));
      } else {
        const wn = xarT15PjtrWitnessName(
          al_str(xarT15ImplTrait(xarImplRecForm(hit))),
          xarT15ImplTypes(xarImplRecForm(hit)),
          env,
          stbl,
          kw,
          "py"
        );
        return ("(" + wn + ", " + eStr + ")");
      }
    } else {
      return eStr;
    }
  } else {
    if ((tf === null)) {
      throw new Error(("render: (pack-dyn " + formatSexp(spec) + ") for undeclared trait is not supported in " + lang));
    } else {
      const oms = xarT18bDynAllMethods(tkey, stbl);
      const ents = xarT18bJstsPackEntries(oms, cty, env, stbl, kw, lang, formatSexp(spec), null);
      const dty = (
        (al_equal(lang, "ts") && (!(cty === null)))
          ? (": " + xarRenderTypeIn(cty, "ts", kw, env, stbl))
          : ""
      );
      const tann = (al_equal(lang, "ts") ? (": " + xarT18bRenderDynType(retTy, "ts", kw, env, stbl, null)) : "");
      return ("((__d" + dty + ")" + tann + " => ({ " + ents + " }))(" + eStr + ")");
    }
  }
}

/** Coerce string literals to `String` on Rust `dyn` method call arguments whose trait method param is `str`. */
// local
function xarT18bRustDynCallArgs(rawArgs: unknown, vals: unknown, params: unknown, stbl: unknown, acc: unknown): unknown {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const v = head(vals);
    const r = (pairp(rawArgs) ? head(rawArgs) : null);
    const p = (pairp(params) ? head(params) : null);
    const isStr = (
      (!(p === null))
        ? (() => {
          const [_ps, ht, ty] = xarSplitTypedItem(p);
          return (
            al_truthy(ht)
              ? (symbolp(ty) ? xarStrEq2(stringDowncase(al_str(ty)), "str", "string") : null)
              : null
          );
        })()
        : null
    );
    const out = (
      (al_truthy(isStr) && (stringp(r) || al_eq(xarInferArgTy(r, stbl), sym("str"))))
        ? (al_truthy(xarStrContainsP(v, ".to_string()")) ? v : (xarWrapRecv(v) + ".to_string()"))
        : v
    );
    return xarT18bRustDynCallArgs((pairp(rawArgs) ? tail(rawArgs) : null), tail(vals), (pairp(params) ? tail(params) : null), stbl, cons(out, acc));
  }
}

/** Render `(__xar_t18b_dyn_call meta recv args...)` in Python, JavaScript, TypeScript, or Rust. */
export function xarT18bPjtrDynCall(args: unknown, env: unknown, stbl: unknown, lang: string): string {
  const meta = head(args);
  const tkey = head(meta);
  const owner = head(tail(meta));
  const mraw = al_str(nth(2n, meta));
  const recvAst = head(tail(args));
  const callAsts = tail(tail(args));
  const kw = xarEnvKw(env);
  const tf = xarTraitFormOf(tkey, stbl);
  const otf = xarTraitFormOf(owner, stbl);
  const recv = xarRenderExpr(recvAst, env, stbl, lang);
  const vals0 = xarRenderExprList(callAsts, env, stbl, lang, null);
  const mnm = xarSanitizeIdent(mraw, lang, kw);
  if (al_equal(lang, "py")) {
    if (((!(tf === null)) && al_truthy(xarT15TraitP(tf)))) {
      const a = (
        (vals0 === null)
          ? (xarWrapRecv(recv) + "[1]")
          : (xarWrapRecv(recv) + "[1], " + stringJoin(vals0, ", "))
      );
      return (xarWrapRecv(recv) + "[0]." + mnm + "(" + a + ")");
    } else if ((!(xarTraitImplRecs(owner, stbl) === null))) {
      const fn = xarEnvLookupInOpt(mraw, env, stbl, "py", null);
      return (fn + "(" + stringJoin(cons(recv, vals0), ", ") + ")");
    } else {
      return (xarWrapRecv(recv) + "." + mnm + "(" + stringJoin(vals0, ", ") + ")");
    }
  } else if (al_equal(lang, "rust")) {
    const mdecl = (
      (otf === null)
        ? null
        : head(xarFilter(
          xarTraitMethods(otf),
          ((d) => {
            return al_equal(stringDowncase(al_str(head(d))), stringDowncase(mraw));
          })
        ))
    );
    const ps = (
      (mdecl === null)
        ? null
        : (() => {
          const [_m, p0, _h, _r] = xarTraitMethodParts(mdecl);
          if (pairp(p0)) {
            return tail(p0);
          } else {
            return null;
          }
        })()
    );
    const vals = xarT18bRustDynCallArgs(callAsts, vals0, ps, stbl, null);
    return (xarWrapRecv(recv) + "." + mnm + "(" + stringJoin(vals, ", ") + ")");
  } else {
    return (xarWrapRecv(recv) + "." + mnm + "(" + stringJoin(vals0, ", ") + ")");
  }
}

/** Return true when `ty` is a non-generic local struct defined in this Go package (can hold Go receiver methods directly). */
// local
function xarT18bGoLocalStructP(ty: unknown, env: unknown, stbl: unknown): boolean {
  if (((stbl === null) || (!symbolp(ty)))) {
    return null;
  } else {
    const low = stringDowncase(al_str(ty));
    const cm = ((env === null) ? null : xarEnvCurmod(env));
    const key = (((!(cm === null)) && stbl.has(("__is_struct_" + cm + "/" + low))) ? (cm + "/" + low) : low);
    return (
      al_bool(stbl.has(("__is_struct_" + key))) &&
      al_bool(((stbl.get(("__type_tparams_" + key)) ?? null) === null))
    );
  }
}

/** Go wrapper struct name for a non-local or T15 impl packed into `dyn` (`sourceDynI64`). */
// local
function xarT18bGoWrapName(tname: string, ty: unknown, env: unknown, stbl: unknown, kw: unknown): string {
  return xarGoSanitizeIdent((tname + "-dyn-" + xarGoImplTyLabel(ty, env, stbl)), kw);
}

/** Render a Go non-generic `type Source interface { readKey(k string) *string }` for a unary dyn-used trait. */
export function xarT18bGoDynTrait(f: unknown, env: unknown, stbl: unknown): string {
  const [traw, _tyvar] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const tname = xarGoTraitNameIn(traw, env, stbl, kw);
  const sups = xarMapList(
    xarTraitSuperRaws(f),
    ((r) => {
      return ("\t" + xarGoTraitNameIn(r, env, stbl, kw) + "\n");
    })
  );
  const body = xarT18bGoDynIfaceMethods(xarTraitMethods(f), env, stbl, kw, null, null);
  return ("// " + xarSanitizeComment(xarTraitNote(tname), null) + "\n" + xarT18bTraitEffComment(f, "// ") + "type " + tname + " interface {\n" + bytesConcat(sups) + body + "}\n\n");
}

/** Render a companion `type SeqDyn[Elem any] interface { seqHead() Elem }` after a T15 dyn-used Go trait. */
export function xarT18bGoT15DynIface(f: unknown, env: unknown, stbl: unknown): string {
  if ((!al_truthy(xarT18bTraitIsDynP(f)))) {
    return "";
  } else {
    const [traw, _tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tname = xarGoTraitNameIn(traw, env, stbl, kw);
    const anames = xarT15NatTraitAssocNames(f);
    const avars = xarMapList(
      anames,
      ((a) => {
        return xarGoPascalIdent(al_str(a), kw);
      })
    );
    const tpset = xarT18bAssocTpset(anames, avars, new Map());
    const stblTp = xarStblWithTpset(stbl, tpset);
    const allMs = xarMapList(xarT18bDynAllMethods(tkey, stbl), cdr);
    const body = xarT18bGoDynIfaceMethods(allMs, env, stblTp, kw, tpset, null);
    return ("type " + tname + "Dyn" + (
      (avars === null)
        ? ""
        : ("[" + stringJoin(
          xarMapList(
            avars,
            ((v) => {
              return (v + " any");
            })
          ),
          ", "
        ) + "]")
    ) + " interface {\n" + body + "}\n\n");
  }
}

/** Emit receiver-less Go interface method signatures for a `dyn` interface. */
// local
function xarT18bGoDynIfaceMethods(ms: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    const restPs = (pairp(params) ? tail(params) : null);
    return xarT18bGoDynIfaceMethods(tail(ms), env, stbl, kw, tpset, cons(
      ("\t" + xarGoSanitizeIdent(mraw, kw) + "(" + xarGoSigParams(restPs, env, stbl, kw, tpset, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) : "any") + "\n"),
      acc
    ));
  }
}

/** Render Go receiver methods (on local structs) or a wrapper struct (for builtins/non-local/T15 types) for a dyn impl. */
export function xarT18bGoDynImplExtra(f: unknown, env: unknown, stbl: unknown): string {
  const [traw, ty] = xarImplHdr(f);
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tf = xarTraitFormOf(tkey, stbl);
  if (((tf === null) || (!al_truthy(xarT18bTraitIsDynP(tf))) || (!(xarImplCons(f) === null)))) {
    return "";
  } else {
    const tname = xarGoTraitNameIn(traw, env, stbl, kw);
    const isT15 = xarT15TraitP(tf);
    const tystr = xarGoRenderType(ty, kw, env, stbl);
    const direct = ((!al_truthy(isT15)) ? xarT18bGoLocalStructP(ty, env, stbl) : null);
    const base = xarImplBaseRawIn(tkey, cm, ty);
    if (al_truthy(direct)) {
      return (xarT18bGoDirectMethods(xarImplMembers(f), tystr, base, env, stbl, kw, null) + "var _ " + tname + " = " + tystr + "{}\n\n");
    } else {
      const wn = xarT18bGoWrapName(tname, ty, env, stbl, kw);
      const oms = xarT18bDynAllMethods(tkey, stbl);
      const anames = xarT15NatTraitAssocNames(tf);
      const bmap = xarT18bAssocBindMap(xarMapList(
        xarT15Assocs(f),
        ((a) => {
          return cons(head(tail(a)), nth(2n, a));
        })
      ), new Map());
      const aargs = xarT18bRenderAssocVals(anames, bmap, "go", kw, env, stbl, null);
      const iface = ((!al_truthy(isT15)) ? tname : (tname + "Dyn[" + stringJoin(aargs, ", ") + "]"));
      const msCode = xarT18bGoWrapMethods(oms, wn, ty, bmap, env, stbl, kw, null);
      return ("type " + wn + " struct{ recv " + tystr + " }\n\n" + msCode + "var _ " + iface + " = " + wn + "{}\n\n");
    }
  }
}

/** Emit direct Go value-receiver methods on local struct `tystr` forwarding to per-impl functions. */
// local
function xarT18bGoDirectMethods(ds: unknown, tystr: string, base: string, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ds);
    const mlow = stringDowncase(xarImplMemberName(d));
    const fn = xarGoModFnName((base + "-" + mlow), env, stbl, kw);
    const [params, hasRet, ret] = xarDefSigParts(d);
    const restPs = (pairp(params) ? tail(params) : null);
    const rargs = xarGoSigArgs(restPs, kw, null);
    const allArgs = ((al_len(rargs) === 0n) ? "x" : ("x, " + rargs));
    return xarT18bGoDirectMethods(tail(ds), tystr, base, env, stbl, kw, cons(
      ("func (x " + tystr + ") " + xarGoSanitizeIdent(mlow, kw) + "(" + xarGoSigParams(restPs, env, stbl, kw, null, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetType(ret, kw, env, stbl) : "any") + " {\n" + "\treturn " + fn + "(" + allArgs + ")\n}\n\n"),
      acc
    ));
  }
}

/** Emit wrapper methods on Go struct `wn` for all trait + supertrait methods. */
// local
function xarT18bGoWrapMethods(oms: unknown, wn: string, ty: unknown, bmap: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((oms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const owner = head(head(oms));
    const mdecl = tail(head(oms));
    const otf = xarTraitFormOf(owner, stbl);
    const isT15 = xarT15TraitP(otf);
    const cm = xarEnvCurmod(env);
    const [mraw, params, hasRet, ret0] = xarTraitMethodParts(mdecl);
    const restPs = (pairp(params) ? tail(params) : null);
    const rargs = xarGoSigArgs(restPs, kw, null);
    const allArgs = ((al_len(rargs) === 0n) ? "w.recv" : ("w.recv, " + rargs));
    const ret = xarT18bSubstAssocs(ret0, bmap);
    const call = (
      al_truthy(isT15)
        ? (xarT15GoWitnessName(stringToSymbol(xarKeyBase(owner)), [ty], kw, stbl) + "{}." + xarT15GoMethodName(mraw, kw) + "(" + allArgs + ")")
        : (xarGoModFnName((xarImplBaseRawIn(owner, cm, ty) + "-" + stringDowncase(mraw)), env, stbl, kw) + "(" + allArgs + ")")
    );
    return xarT18bGoWrapMethods(tail(oms), wn, ty, bmap, env, stbl, kw, cons(
      ("func (w " + wn + ") " + xarGoSanitizeIdent(mraw, kw) + "(" + xarGoSigParams(restPs, env, stbl, kw, null, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetType(ret, kw, env, stbl) : "any") + " {\n" + "\treturn " + call + "\n}\n\n"),
      acc
    ));
  }
}

/** Render `(__xar_t18b_dyn_pack meta expr)` in Go as `Source(e)` (or `Source(sourceDynI64{recv: e})`). */
export function xarT18bGoDynPack(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const tkey = head(meta);
  const cty = head(tail(meta));
  const spec = nth(2n, meta);
  const retTy = nth(3n, meta);
  const kw = xarEnvKw(env);
  const tf = xarTraitFormOf(tkey, stbl);
  const eStr = xarGoRenderExpr(head(tail(args)), env, stbl);
  const iface = xarT18bRenderDynType(retTy, "go", kw, env, stbl, null);
  if ((tf === null)) {
    throw new Error(("render: (pack-dyn " + formatSexp(spec) + ") for undeclared trait is not supported in go"));
  } else if ((cty === null)) {
    throw new Error(("render: (pack-dyn " + formatSexp(spec) + ") requires a statically known receiver type in go"));
  } else if (((!al_truthy(xarT15TraitP(tf))) && al_truthy(xarT18bGoLocalStructP(cty, env, stbl)))) {
    return (iface + "(" + eStr + ")");
  } else {
    const wn = xarT18bGoWrapName(xarGoTraitNameIn(tkey, env, stbl, kw), cty, env, stbl, kw);
    return (iface + "(" + wn + "{recv: " + eStr + "})");
  }
}

/** Render `(__xar_t18b_dyn_call meta recv args...)` in Go as `d.readKey(k)` (direct slice index for `vec-ref`/`at`, narrowing `any` expressions when needed). */
export function xarT18bGoDynCall(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const mraw = al_str(nth(2n, meta));
  const spec = nth(3n, meta);
  const kw = xarEnvKw(env);
  const recvAst = head(tail(args));
  const isIdx = (
    pairp(recvAst)
      ? (
        symbolp(head(recvAst))
          ? (
            al_truthy(xarStrEq2(stringDowncase(al_str(head(recvAst))), "vec-ref", "at"))
              ? (pairp(tail(recvAst)) && pairp(tail(tail(recvAst))))
              : null
          )
          : null
      )
      : null
  );
  const iface = xarT18bRenderDynType([sym("dyn"), spec], "go", kw, env, stbl, null);
  const recv = (al_truthy(isIdx) ? (xarGoWrapRecv(xarGoRenderExpr(head(tail(recvAst)), env, stbl)) + "[" + xarGoRenderExpr(nth(2n, recvAst), env, stbl) + "]") : ((symbolp(recvAst) || (pairp(recvAst) && al_eq(head(recvAst), sym("__xar_t18b_dyn_pack")))) ? xarGoWrapRecv(xarGoRenderExpr(recvAst, env, stbl)) : ("alNarrow[" + iface + "](" + xarGoRenderExpr(recvAst, env, stbl) + ")")));
  const vals = xarGoRenderExprList(tail(tail(args)), env, stbl, null);
  return (recv + "." + xarGoSanitizeIdent(mraw, kw) + "(" + stringJoin(vals, ", ") + ")");
}

/** Return the Go element type string when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type. */
export function xarT18bGoDynListElem(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const t0 = xarT18bPackRetTy(head(args));
    if (((!(t0 === null)) &&
      al_truthy(xarAllP(
        tail(args),
        ((a) => {
          return al_equal(xarT18bPackRetTy(a), t0);
        })
      )))) {
      return xarT18bRenderDynType(t0, "go", xarEnvKw(env), env, stbl, null);
    } else {
      return null;
    }
  }
}

/** Return true when `f` is a parameterized impl targeting a local generic struct `(StructName t1 ...)`. */
export function xarT18bGoPstructImplP(f: unknown, env: unknown, stbl: unknown): boolean {
  const cs = xarImplCons(f);
  if (((cs === null) || (stbl === null))) {
    return null;
  } else {
    const [_tr, ty] = xarImplHdr(f);
    if ((pairp(ty) && symbolp(head(ty)) && pairp(tail(ty)))) {
      const low = stringDowncase(al_str(head(ty)));
      const cm = ((env === null) ? null : xarEnvCurmod(env));
      const key = (((!(cm === null)) && stbl.has(("__is_struct_" + cm + "/" + low))) ? (cm + "/" + low) : low);
      return (
        al_bool(stbl.has(("__is_struct_" + key))) &&
        al_bool((!((stbl.get(("__type_tparams_" + key)) ?? null) === null)))
      );
    } else {
      return null;
    }
  }
}

/** Return true when `ty` mentions any type parameter declared in `cs`. */
// local
function xarT18bTyMentionsAnyP(ty: unknown, cs: unknown): boolean {
  return xarT18bAnyP(cs, ((c) => {
    return xarT18bTyMentionsP(ty, stringDowncase(al_str((pairp(c) ? head(c) : c))), null);
  }));
}

/** Return true when impl method `d` can dispatch via a monomorphic Go interface method on receiver param 0. */
// local
function xarT18bGoPstructMethodOkP(d: unknown, ty: unknown, cs: unknown): boolean {
  const [params, hasRet, ret] = xarDefSigParts(d);
  return (
    pairp(params)
      ? (
        al_truthy((() => {
          const [_p0, ht0, ty0] = xarSplitTypedItem(head(params));
          return (al_truthy(ht0) ? al_equal(ty0, ty) : null);
        })())
          ? (
            al_bool((!(al_truthy(xarT18bAnyP(tail(params), ((p) => {
              const [_pn, ht, pt] = xarSplitTypedItem(p);
              return (al_truthy(ht) ? xarT18bTyMentionsAnyP(pt, cs) : null);
            })))))) &&
            (al_bool((!al_truthy(hasRet))) || al_bool((!(al_truthy(xarT18bTyMentionsAnyP(ret, cs))))))
          )
          : null
      )
      : null
  );
}

/** Go interface-method name for a parameterized generic struct impl (`alDispStoreStoreGet`). */
// local
function xarT18bGoPstructMname(tkey: string, mlow: string, kw: unknown): string {
  return xarGoSanitizeIdent(("al-disp-" + xarSlashToDash(tkey) + "-" + mlow), kw);
}

/** Format bare Go parameter types (`int64, string`) for an inline interface assertion signature. */
// local
function xarT18bGoParamTypes(ps: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((!pairp(ps))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [_ps, ht, ty] = xarSplitTypedItem(head(ps));
    return xarT18bGoParamTypes(tail(ps), env, stbl, kw, cons((al_truthy(ht) ? xarGoRenderType(ty, kw, env, stbl) : "any"), acc));
  }
}

/** Go receiver declarations can name positional type variables, not partial or repeated type patterns. */
// local
function xarT18bGoPstructBareArgsP(args: unknown, cs: unknown, seen: unknown): boolean {
  if ((args === null)) {
    return true;
  } else {
    const arg = head(args);
    const nm = (symbolp(arg) ? stringDowncase(al_str(arg)) : "");
    return (
      (!(al_equal(nm, "")))
        ? (
          (!seen.has(nm))
            ? (
              al_truthy(xarT18bAnyP(cs, ((c) => {
                return al_equal(nm, stringDowncase(al_str((pairp(c) ? head(c) : c))));
              })))
                ? xarT18bGoPstructBareArgsP(tail(args), cs, mapPut(seen, nm, true))
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * Emit Go receiver methods on a local generic struct for a parameterized impl so multi-impl forwarders
 * dispatch any instantiation (`Wrap[Adder]`, `Wrap[Fixed]`) safely, or fail closed if Go cannot express the pattern.
 */
export function xarT18bGoPstructMethods(f: unknown, tkey: string, base: string, tvars: unknown, stblIp: unknown, env: unknown, stbl: unknown, kw: unknown): string {
  if ((!(al_truthy(xarT18bGoPstructImplP(f, env, stbl))))) {
    return "";
  } else {
    const [traw, ty] = xarImplHdr(f);
    const cs = xarImplCons(f);
    const ds = xarImplMembers(f);
    const bad = xarFilter(
      ds,
      ((d) => {
        return al_bool((!(al_truthy(xarT18bGoPstructMethodOkP(d, ty, cs)))));
      })
    );
    if ((pairp(bad) || (!(al_truthy(xarT18bGoPstructBareArgsP(tail(ty), cs, new Map())))))) {
      throw new Error(("render: parameterized generic struct impl " + traw + " " + formatSexp(ty) + " is not supported in go"));
    } else {
      const recvTy = xarGoRenderType(ty, kw, env, stblIp);
      const targs = ("[" + stringJoin(tvars, ", ") + "]");
      return xarT18bGoPstructMethodsLoop(ds, tkey, base, recvTy, targs, env, stbl, kw, null);
    }
  }
}

/** Emit one Go receiver method per member of a parameterized generic struct impl. */
// local
function xarT18bGoPstructMethodsLoop(ds: unknown, tkey: string, base: string, recvTy: string, targs: string, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ds);
    const mlow = stringDowncase(xarImplMemberName(d));
    const dm = xarT18bGoPstructMname(tkey, mlow, kw);
    const fn = (xarGoModFnName((base + "-" + mlow), env, stbl, kw) + targs);
    const [params, hasRet, ret] = xarDefSigParts(d);
    const restPs = (pairp(params) ? tail(params) : null);
    const rargs = xarGoSigArgs(restPs, kw, null);
    const allArgs = ((al_len(rargs) === 0n) ? "x" : ("x, " + rargs));
    return xarT18bGoPstructMethodsLoop(tail(ds), tkey, base, recvTy, targs, env, stbl, kw, cons(
      ("func (x " + recvTy + ") " + dm + "(" + xarGoSigParams(restPs, env, stbl, kw, null, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetType(ret, kw, env, stbl) : "any") + " {\n" + "\treturn " + fn + "(" + allArgs + ")\n}\n\n"),
      acc
    ));
  }
}

/**
 * Emit a Go forwarder clause dispatching a parameterized generic struct impl through its monomorphic interface method,
 * or `nil` when `f` is not a local generic struct impl.
 */
export function xarT18bGoPstructFwdClause(f: unknown, d: unknown, tkey: string, mlow: string, fnames: unknown, vn: string, last: boolean, ienv: unknown, stbl: unknown, kw: unknown): unknown {
  if ((!(al_truthy(xarT18bGoPstructImplP(f, ienv, stbl))))) {
    return null;
  } else {
    const [traw, ty] = xarImplHdr(f);
    const cs = xarImplCons(f);
    if (((!(al_truthy(xarT18bGoPstructMethodOkP(d, ty, cs)))) ||
      (fnames === null) ||
      (!(al_equal(vn, head(fnames)))))) {
      throw new Error(("render: parameterized generic struct impl " + traw + " " + formatSexp(ty) + " is not supported in go"));
    } else {
      const [params, hasRet, ret] = xarDefSigParts(d);
      const dm = xarT18bGoPstructMname(tkey, mlow, kw);
      const restPs = (pairp(params) ? tail(params) : null);
      const ptys = xarT18bGoParamTypes(restPs, ienv, stbl, kw, null);
      const rty = (al_truthy(hasRet) ? xarGoRenderRetType(ret, kw, ienv, stbl) : "any");
      const iface = ("interface{ " + dm + "(" + ptys + ") " + rty + " }");
      const aargs = xarGoAssertArgs(tail(fnames), restPs, ienv, stbl, kw, null);
      if (al_truthy(last)) {
        return ("\treturn " + vn + ".(" + iface + ")." + dm + "(" + aargs + ")\n");
      } else {
        return ("\tif __w, ok := " + vn + ".(" + iface + "); ok {\n\t\treturn __w." + dm + "(" + aargs + ")\n\t}\n");
      }
    }
  }
}

/** Return the `(dyn ...)` result type of `e` when `e` is a `__xar_t18b_dyn_pack`, else `nil`. */
// local
function xarT18bPackRetTy(e: unknown): unknown {
  if ((pairp(e) && al_eq(head(e), sym("__xar_t18b_dyn_pack")) && pairp(tail(e)))) {
    return nth(3n, head(tail(e)));
  } else {
    return null;
  }
}

/** Canonical Erlang atom tag identifying `(tkey, concrete-ty)` inside `{dyn, Tag, Recv}` (e.g. `source_mem`). */
// local
function xarT18bErlDynTag(tkey: string, ty: unknown, env: unknown, stbl: unknown, kw: unknown): string {
  return xarErlFlatFnName((xarKeyBase(tkey) + "-" + xarTyExprLabel(ty)), null, kw, stbl);
}

/** Canonical Erlang dispatcher function name `al_dyn_<trait>_<method>` for a dyn-used trait method. */
// local
function xarT18bErlDynFn(tkey: string, mraw: string, kw: unknown, stbl: unknown): string {
  return xarErlFlatFnName(("al-dyn-" + xarKeyBase(tkey) + "-" + stringDowncase(mraw)), null, kw, stbl);
}

/** Emit `al_dyn_<trait>_<method>({dyn, Tag, Recv}, ...)` Erlang dispatchers for a dyn-used trait at its last impl. */
export function xarT18bErlDynDispatchers(tkey: string, recs: unknown, env: unknown, stbl: unknown): string {
  const tf = xarTraitFormOf(tkey, stbl);
  if (((tf === null) || (!al_truthy(xarT18bTraitIsDynP(tf))))) {
    return "";
  } else {
    const oms = xarT18bDynAllMethods(tkey, stbl);
    const kw = xarErlEnvKw(env);
    return xarT18bErlDynDispLoop(oms, tkey, recs, env, stbl, kw, null);
  }
}

/** Emit one `al_dyn_<trait>_<method>` function per method in `oms`. */
// local
function xarT18bErlDynDispLoop(oms: unknown, tkey: string, recs: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((oms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const owner = head(head(oms));
    const mdecl = tail(head(oms));
    const otf = xarTraitFormOf(owner, stbl);
    const isT15 = xarT15TraitP(otf);
    const [mraw, params, _hr, _rt] = xarTraitMethodParts(mdecl);
    const dname = xarT18bErlDynFn(tkey, mraw, kw, stbl);
    const pvars = xarErlParamVars((pairp(params) ? tail(params) : null), null);
    const clauses = xarT18bErlDynClauses(dname, tkey, owner, stringDowncase(mraw), isT15, recs, pvars, kw, stbl, null);
    return xarT18bErlDynDispLoop(tail(oms), tkey, recs, env, stbl, kw, cons(clauses, acc));
  }
}

/** Build the clauses of one `al_dyn_<trait>_<method>` Erlang dispatcher over every impl record in `recs`. */
// local
function xarT18bErlDynClauses(dname: string, tkey: string, owner: string, mlow: string, isT15: boolean, recs: unknown, pvars: unknown, kw: unknown, stbl: unknown, acc: unknown): string {
  if ((recs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const rec = head(recs);
    const f = xarImplRecForm(rec);
    const imod = xarImplRecMod(rec);
    const last = al_bool((tail(recs) === null));
    const [_tr, ty] = xarImplHdr(f);
    const tag = xarT18bErlDynTag(tkey, ty, null, stbl, kw);
    const callFn = (
      al_truthy(isT15)
        ? xarT15ErlImplFnRaw(mlow, xarT15ImplTypes(f), kw, stbl)
        : xarErlFlatFnName((xarImplBaseRawIn(owner, imod, ty) + "-" + mlow), imod, kw, stbl)
    );
    const aList = ((pvars === null) ? "Recv" : ("Recv, " + stringJoin(pvars, ", ")));
    const hArgs = (
      (pvars === null)
        ? ("{dyn, " + tag + ", Recv}")
        : ("{dyn, " + tag + ", Recv}, " + stringJoin(pvars, ", "))
    );
    const cl = (dname + "(" + hArgs + ") ->\n    " + callFn + "(" + aList + ")" + (al_truthy(last) ? ".\n\n" : ";\n"));
    return xarT18bErlDynClauses(dname, tkey, owner, mlow, isT15, tail(recs), pvars, kw, stbl, cons(cl, acc));
  }
}

/** Render `(__xar_t18b_dyn_pack meta expr)` in Erlang as `{dyn, <tag>, <E>}` per Design Section 10.2. */
export function xarT18bErlDynPack(args: unknown, env: unknown, stbl: unknown): unknown {
  const meta = head(args);
  const tkey = head(meta);
  const cty = head(tail(meta));
  const spec = nth(2n, meta);
  const kw = xarErlEnvKw(env);
  const tf = xarTraitFormOf(tkey, stbl);
  if (((tf === null) || (cty === null))) {
    throw new Error(("render: (pack-dyn " + formatSexp(spec) + ") requires a statically known receiver type in erl"));
  } else {
    const hit = xarT18bFindImplForTy(xarTraitImplRecs(tkey, stbl), xarTyExprLabel(cty), xarT15NatPatternLabel(cty));
    if ((hit === null)) {
      throw new Error(("render: (pack-dyn " + formatSexp(spec) + ") has no matching impl for " + formatSexp(cty) + " in erl"));
    } else {
      const [_t, ity] = xarImplHdr(xarImplRecForm(hit));
      const [es, u1] = xarErlExpr(head(tail(args)), env, stbl, null, 0n);
      return [("{dyn, " + xarT18bErlDynTag(tkey, ity, env, stbl, kw) + ", " + es + "}"), u1];
    }
  }
}

/** Render `(__xar_t18b_dyn_call meta recv args...)` in Erlang as `al_dyn_<trait>_<method>(Recv, Args...)`. */
export function xarT18bErlDynCall(args: unknown, env: unknown, stbl: unknown): unknown {
  const meta = head(args);
  const tkey = head(meta);
  const mraw = al_str(nth(2n, meta));
  const kw = xarErlEnvKw(env);
  const dname = xarT18bErlDynFn(tkey, mraw, kw, stbl);
  const [avals, u1] = xarErlExprList(tail(args), env, stbl, null);
  return [(dname + "(" + stringJoin(avals, ", ") + ")"), u1];
}

/** Build the C++20 `make_<trait>_dyn` factory function name for trait `traw` in `env`/`stbl`. */
// local
function xarT18bCppMakeDynName(traw: string, env: unknown, stbl: unknown, kw: unknown): string {
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tmod = xarKeyMod(tkey);
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  const fn = xarCppSanitizeIdent(("make-" + xarKeyBase(tkey) + "-dyn"), kw);
  if (((tmod === null) || al_equal(tmod, cm))) {
    return fn;
  } else {
    return (xarCppFmtModPath(tmod, kw) + "::" + fn);
  }
}

/** Emit C++20 `SourceDyn` base class, `SourceDynModel<T>` wrapper, and `make_source_dyn<T>` factory for a dyn-used trait. */
export function xarT18bCppDynCompanion(f: unknown, env: unknown, stbl: unknown): string {
  if ((!al_truthy(xarT18bTraitIsDynP(f)))) {
    return "";
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const cname = xarCppTraitNameIn(traw, env, stbl, kw);
    const dname = (cname + "Dyn");
    const mname = (cname + "DynModel");
    const mk = xarCppSanitizeIdent(("make-" + xarKeyBase(tkey) + "-dyn"), kw);
    const isT15 = xarT15TraitP(f);
    const anames = xarT15NatTraitAssocNames(f);
    const avars = xarMapList(
      anames,
      ((a) => {
        return xarPascalIdent(al_str(a), kw);
      })
    );
    const tpset = xarT18bAssocTpset(anames, avars, new Map());
    const abmap = xarT18bAssocBindMap(xarMapList(
      anames,
      ((a) => {
        return cons(a, a);
      })
    ), new Map());
    const stblTp = xarStblWithTpset(stbl, tpset);
    const oms = xarT18bDynAllMethods(tkey, stbl);
    const tplBase = (
      (avars === null)
        ? ""
        : ("template <" + stringJoin(
          xarMapList(
            avars,
            ((v) => {
              return ("typename " + v);
            })
          ),
          ", "
        ) + ">\n")
    );
    const baseTargs = (
      (anames === null)
        ? ""
        : ("<" + stringJoin(
          xarMapList(
            anames,
            ((a) => {
              return ("typename " + cname + "<T>::" + xarPascalIdent(al_str(a), kw));
            })
          ),
          ", "
        ) + ">")
    );
    const baseInst = (dname + baseTargs);
    const vdecls = xarT18bCppDynVdecls(oms, abmap, env, stblTp, kw, tpset, null);
    const overs = xarT18bCppDynOverrides(oms, cname, tyvar, isT15, anames, env, stblTp, kw, tpset, null);
    return (tplBase + "struct " + dname + " {\n" + "  virtual ~" + dname + "() = default;\n" + vdecls + "};\n\n" + "template <typename T>\n" + "struct " + mname + " final : " + baseInst + " {\n" + "  T recv;\n" + "  explicit " + mname + "(T r) : recv(std::move(r)) {}\n" + overs + "};\n\n" + "template <typename T>\n" + "[[nodiscard]] inline std::shared_ptr<" + baseInst + "> " + mk + "(T x) {\n" + "  return std::make_shared<" + mname + "<std::decay_t<T>>>(std::move(x));\n" + "}\n\n");
  }
}

/** Render pure-virtual method declarations inside C++20 `struct <Trait>Dyn`. */
// local
function xarT18bCppDynVdecls(oms: unknown, abmap: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((oms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret0] = xarTraitMethodParts(tail(head(oms)));
    const restPs = (pairp(params) ? tail(params) : null);
    const pstr = xarT18bCppDynParams(restPs, abmap, env, stbl, kw, tpset, null);
    const ret = (al_truthy(hasRet) ? xarT18bSubstAssocs(ret0, abmap) : null);
    const rstr = (al_truthy(hasRet) ? xarCppRenderTypeTp(ret, kw, env, stbl, tpset) : "AlVal");
    return xarT18bCppDynVdecls(tail(oms), abmap, env, stbl, kw, tpset, cons(
      ("  virtual " + rstr + " " + xarCppSanitizeIdent(mraw, kw) + "(" + pstr + ") const = 0;\n"),
      acc
    ));
  }
}

/** Render override method definitions inside C++20 `struct <Trait>DynModel<T>`. */
// local
function xarT18bCppDynOverrides(oms: unknown, cname: string, tyvar: string, isT15: boolean, anames: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((oms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const owner = head(head(oms));
    const mdecl = tail(head(oms));
    const omod = xarKeyMod(owner);
    const qPfx = ((omod === null) ? "::" : (xarCppFmtModPath(omod, kw) + "::"));
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(mdecl);
    const restPs = (pairp(params) ? tail(params) : null);
    const mTpset = xarT18bCppModelTpset(anames, cname, (al_equal(tyvar, "") ? new Map() : mapPut(new Map(), tyvar, "T")));
    const mStbl = xarStblWithTpset(stbl, mTpset);
    const pstr = xarT18bCppDynParams(restPs, null, env, mStbl, kw, mTpset, null);
    const mnm = xarCppSanitizeIdent(mraw, kw);
    const rstr = (al_truthy(hasRet) ? xarCppRenderTypeTp(ret, kw, env, mStbl, mTpset) : "AlVal");
    const aExprs = xarMapList(
      restPs,
      ((p) => {
        const [ps, _h, _t] = xarSplitTypedItem(p);
        return ("std::move(" + xarCppSanitizeIdent(al_str(ps), kw) + ")");
      })
    );
    const callArgs = ((aExprs === null) ? "recv" : ("recv, " + stringJoin(aExprs, ", ")));
    const callee = (al_truthy(isT15) ? (cname + "<T>::" + mnm) : (qPfx + mnm));
    return xarT18bCppDynOverrides(tail(oms), cname, tyvar, isT15, anames, env, stbl, kw, tpset, cons(
      ("  " + rstr + " " + mnm + "(" + pstr + ") const override {\n" + "    return " + callee + "(" + callArgs + ");\n  }\n"),
      acc
    ));
  }
}

/** Build `assoc-low -> typename Trait<T>::Assoc` substitution map for C++20 `DynModel<T>` overrides. */
// local
function xarT18bCppModelTpset(anames: unknown, cname: string, acc: unknown): unknown {
  if ((anames === null)) {
    return acc;
  } else {
    const a = head(anames);
    return xarT18bCppModelTpset(tail(anames), cname, mapPut(acc, stringDowncase(al_str(a)), ("typename " + cname + "<T>::" + xarPascalIdent(al_str(a), new Map()))));
  }
}

/** Format parameter declarations for a C++20 virtual method signature. */
// local
function xarT18bCppDynParams(ps: unknown, abmap: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(ps))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [psym, ht, ty0] = xarSplitTypedItem(head(ps));
    const ty = ((al_truthy(ht) && (!(abmap === null))) ? xarT18bSubstAssocs(ty0, abmap) : ty0);
    const tstr = (al_truthy(ht) ? xarCppRenderTypeTp(ty, kw, env, stbl, tpset) : "AlVal");
    return xarT18bCppDynParams(tail(ps), abmap, env, stbl, kw, tpset, cons((tstr + " " + xarCppSanitizeIdent(al_str(psym), kw)), acc));
  }
}

/** Render `(__xar_t18b_dyn_pack meta expr)` in C++20 as `make_<trait>_dyn(expr)` per Design Section 10.2. */
export function xarT18bCppDynPack(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const tkey = head(meta);
  const kw = xarEnvKw(env);
  const mk = xarT18bCppMakeDynName(tkey, env, stbl, kw);
  return (mk + "(" + xarCppRenderExpr(head(tail(args)), env, stbl) + ")");
}

/** Render `(__xar_t18b_dyn_call meta recv args...)` in C++20 as `d->method(args...)`. */
export function xarT18bCppDynCall(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const mraw = al_str(nth(2n, meta));
  const kw = xarEnvKw(env);
  const recv = xarCppWrapRecv(xarCppRenderExpr(head(tail(args)), env, stbl));
  const vals = xarCppRenderExprList(tail(tail(args)), env, stbl, null);
  return (recv + "->" + xarCppSanitizeIdent(mraw, kw) + "(" + stringJoin(vals, ", ") + ")");
}

/** Return the C++20 element type when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type. */
export function xarT18bCppDynListElem(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const t0 = xarT18bPackRetTy(head(args));
    if (((!(t0 === null)) &&
      al_truthy(xarAllP(
        tail(args),
        ((a) => {
          return al_equal(xarT18bPackRetTy(a), t0);
        })
      )))) {
      return xarT18bRenderDynType(t0, "cpp", xarEnvKw(env), env, stbl, null);
    } else {
      return null;
    }
  }
}

/** Render a dyn-used Swift `protocol` with receiver-less methods (and primary associated types when present). */
export function xarT18bSwDynTrait(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [traw, _tyvar] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const pad = xarSwIndent(lvl);
  const tname = xarSwLookupPascal(traw, env, stbl, kw);
  const sups = xarMapList(
    xarTraitSuperRaws(f),
    ((r) => {
      return xarSwLookupPascal(r, env, stbl, kw);
    })
  );
  const anames = xarT15NatTraitAssocNames(f);
  const avars = xarMapList(
    anames,
    ((a) => {
      return xarPascalIdent(al_str(a), kw);
    })
  );
  const tpset = xarT18bAssocTpset(anames, avars, new Map());
  const stblTp = xarStblWithTpset(stbl, tpset);
  const atLines = bytesConcat(
    xarMapList(
      avars,
      ((v) => {
        return (xarSwIndent(al_wrap((lvl + 1n))) + "associatedtype " + v + "\n");
      })
    )
  );
  const msCode = xarT18bSwDynMethods(xarTraitMethods(f), al_wrap((lvl + 1n)), env, stblTp, kw, tpset, null);
  return (xarT18bTraitEffComment(f, (pad + "// ")) + pad + "protocol " + tname + ((avars === null) ? "" : ("<" + stringJoin(avars, ", ") + ">")) + ((sups === null) ? "" : (": " + stringJoin(sups, ", "))) + " {\n" + atLines + msCode + pad + "}\n\n");
}

/** Render receiver-less Swift protocol method signatures for a dyn-used trait. */
// local
function xarT18bSwDynMethods(ms: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    const restPs = (pairp(params) ? tail(params) : null);
    const [pn, pt, _hr, _pr, _uq, _e2] = xarSwBindParams(restPs, null, env, stbl);
    const rty = (al_truthy(hasRet) ? xarSwRenderTypeTp(ret, kw, env, stbl, tpset) : "Any");
    return xarT18bSwDynMethods(tail(ms), lvl, env, stbl, kw, tpset, cons(
      (xarSwIndent(lvl) + "func " + xarSwSanitizeIdent(mraw, kw) + "(" + xarSwFmtFnParams(pn, pt, null, null) + ") -> " + rty + "\n"),
      acc
    ));
  }
}

/** Render `(__xar_t18b_dyn_pack meta expr)` in Swift as `(e as any Source)` per Design Section 10.2. */
export function xarT18bSwDynPack(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const retTy = nth(3n, meta);
  const eStr = xarSwRenderExpr(head(tail(args)), env, stbl);
  const dty = xarT18bRenderDynType(retTy, "swift", xarEnvKw(env), env, stbl, null);
  return ("(" + eStr + " as " + dty + ")");
}

/** Render `(__xar_t18b_dyn_call meta recv args...)` in Swift as `d.method(args...)`. */
export function xarT18bSwDynCall(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const mraw = al_str(nth(2n, meta));
  const kw = xarEnvKw(env);
  const recv = xarSwRenderExpr(head(tail(args)), env, stbl);
  const vals = xarSwRenderExprList(tail(tail(args)), env, stbl, null);
  return (recv + "." + xarSwSanitizeIdent(mraw, kw) + "(" + stringJoin(vals, ", ") + ")");
}

/** Render a dyn-used Kotlin `interface` with receiver-less methods (and associated type params when present). */
export function xarT18bKtDynTrait(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [traw, _tyvar] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const tname = xarKtLookupPascal(traw, env, stbl, kw);
  const sups = xarMapList(
    xarTraitSuperRaws(f),
    ((r) => {
      return xarKtLookupPascal(r, env, stbl, kw);
    })
  );
  const anames = xarT15NatTraitAssocNames(f);
  const avars = xarMapList(
    anames,
    ((a) => {
      return xarPascalIdent(al_str(a), kw);
    })
  );
  const tpset = xarT18bAssocTpset(anames, avars, new Map());
  const stblTp = xarStblWithTpset(stbl, tpset);
  const msCode = xarT18bKtDynMethods(xarTraitMethods(f), al_wrap((lvl + 1n)), env, stblTp, kw, tpset, null);
  return (xarT18bTraitEffComment(f, (pad + "// ")) + pad + "interface " + tname + ((avars === null) ? "" : ("<" + stringJoin(avars, ", ") + ">")) + ((sups === null) ? "" : (" : " + stringJoin(sups, ", "))) + " {\n" + msCode + pad + "}\n\n");
}

/** Render receiver-less Kotlin interface method signatures for a dyn-used trait. */
// local
function xarT18bKtDynMethods(ms: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    const restPs = (pairp(params) ? tail(params) : null);
    const [pn, pt, _hr, _pr, _uq, _e2] = xarKtBindParams(restPs, null, env, stbl);
    const rty = (al_truthy(hasRet) ? xarKtRenderTypeTp(ret, kw, env, stbl, tpset) : "Any?");
    return xarT18bKtDynMethods(tail(ms), lvl, env, stbl, kw, tpset, cons(
      (xarKtIndent(lvl) + "fun " + xarKtSanitizeIdent(mraw, kw) + "(" + xarKtFmtFnParams(pn, pt, null, null) + "): " + rty + "\n"),
      acc
    ));
  }
}

/** Render `(__xar_t18b_dyn_pack meta expr)` in Kotlin as `(e as Source)` per Design Section 10.2. */
export function xarT18bKtDynPack(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const retTy = nth(3n, meta);
  const eStr = xarKtRenderExpr(head(tail(args)), env, stbl);
  const dty = xarT18bRenderDynType(retTy, "kotlin", xarEnvKw(env), env, stbl, null);
  return ("(" + eStr + " as " + dty + ")");
}

/** Render `(__xar_t18b_dyn_call meta recv args...)` in Kotlin as `d.method(args...)`. */
export function xarT18bKtDynCall(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const mraw = al_str(nth(2n, meta));
  const kw = xarEnvKw(env);
  const recv = xarKtRenderExpr(head(tail(args)), env, stbl);
  const vals = xarKtRenderExprList(tail(tail(args)), env, stbl, null);
  return (recv + "." + xarKtSanitizeIdent(mraw, kw) + "(" + stringJoin(vals, ", ") + ")");
}

/** Render each method of a Kotlin dyn-used T15 witness object/class without `override`. */
// local
function xarT18bKtDynImplMethods(ds: unknown, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!pairp(ds))) {
    return xarT15SkTrimTrailNl(bytesConcat(reverse(acc)));
  } else {
    return xarT18bKtDynImplMethods(tail(ds), lvl, env, stbl, cons(xarKtRenderDefunEnv(head(ds), "pub", lvl, env, stbl), acc));
  }
}

/**
 * Render a T15 `(impl ...)` for a dyn-used trait (such as `Seq` with `(:type Elem)`) as a plain Kotlin witness
 * `object`/`class` so it does not clash with the receiver-less `interface Seq<Elem>` dyn surface.
 */
export function xarT18bKtDynT15Impl(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const traitSym = xarT15ImplTrait(f);
  const implTys = xarT15ImplTypes(f);
  const consList = xarImplCons(f);
  const isParam = pairp(consList);
  const wname = xarT15KtWitnessName(traitSym, implTys, true, null, env, stbl);
  const rawTps = (al_truthy(isParam) ? xarTparamStrs(xarMapList(consList, xarT15SkConsSym), null) : null);
  const [tvars, implTp] = xarDisambigTparams(rawTps, kw, true);
  const stblIm = xarStblWithTpset(stbl, implTp);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const rcmt = (
    al_truthy(isParam)
      ? xarT15SkRequiresCmt(consList, ((implTp === null) ? new Map() : implTp), pad)
      : ""
  );
  const kwDecl = (al_truthy(isParam) ? "class " : "object ");
  return (rcmt + pad + kwDecl + wname + tdecl + " {\n" + xarT18bKtDynImplMethods(xarImplMembers(f), al_wrap((lvl + 1n)), env, stblIm, null) + pad + "}\n\n");
}

