// [Alien pure view (ts) | 63 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Lowercase type parameter names of a struct header `(Name a !e ...)`, or nil for a plain `Name` header. */
// local
function xaeT15rHdrTps(hdr: unknown, acc: unknown): unknown {
  if ((!pairp(hdr))) {
    return reverse(acc);
  } else if ((symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return xaeT15rHdrTps(tail(hdr), cons(stringDowncase(al_str(head(hdr))), acc));
  } else {
    return xaeT15rHdrTps(tail(hdr), acc);
  }
}

/** Builds a lowercase name set from a list of strings. */
// local
function xaeT15rStrSet(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xaeT15rStrSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/**
 * Registers `__t15_acc:<struct>-<field>` -> `#(struct tparams field-type)` in `smap` for every typed field of a raw
 * `(struct ...)` / `(defstruct ...)` form, so the static record audit can type accessor results.
 */
export function xaeT15rRegStruct(f: unknown, smap: unknown): unknown {
  const hdr = head(tail(f));
  const nsym = (pairp(hdr) ? head(hdr) : hdr);
  if ((!(symbolp(nsym) && (!(nsym === null))))) {
    return smap;
  } else {
    const nstr = stringDowncase(al_str(nsym));
    const tps = (pairp(hdr) ? xaeT15rHdrTps(tail(hdr), null) : null);
    const tpset = xaeT15rStrSet(tps, new Map());
    const fields = xaeDefstructRawFields(tail(tail(f)), tpset, smap);
    return xaeT15rRegFields(fields, nstr, tps, smap);
  }
}

/** Walks raw struct field specs, recording each `(field T)` accessor's declared type. */
// local
function xaeT15rRegFields(fields: unknown, nstr: string, tps: unknown, smap: unknown): unknown {
  if ((!pairp(fields))) {
    return smap;
  } else {
    const fs = head(fields);
    return xaeT15rRegFields(tail(fields), nstr, tps, (
      (pairp(fs) && symbolp(head(fs)) && (!(head(fs) === null)) && pairp(tail(fs)))
        ? mapPut(smap, stringToSymbol(("__t15_acc:" + nstr + "-" + stringDowncase(al_str(head(fs))))), [nstr, tps, head(tail(fs))])
        : smap
    ));
  }
}

/** True for builtin heads whose result type is a projection of a typed container argument. */
export function xaeT15rProjHeadP(h: string): boolean {
  return (
    al_equal(h, "car") ||
    (
      al_equal(h, "cdr") ||
      (
        al_equal(h, "cadr") ||
        (
          al_equal(h, "cddr") ||
          (
            al_equal(h, "nth") ||
            (
              al_equal(h, "at") ||
              (
                al_equal(h, "elt") ||
                (
                  al_equal(h, "vec-ref") ||
                  (
                    al_equal(h, "pvec-ref") ||
                    (
                      al_equal(h, "reverse") ||
                      (al_equal(h, "list-head-or") || (al_equal(h, "vec-get-or") || al_equal(h, "pvec-get-or")))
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

/** Expands a named type alias and strips any refinement wrapper from `ty`. */
// local
function xaeT15rUnalias(ty: unknown, smap: unknown): unknown {
  const et = ((symbolp(ty) &&
    (!(ty === null)) &&
    (!((smap.get(stringToSymbol(("__typ_decl:" + stringDowncase(al_str(ty))))) ?? null) === null))) ? xaeExpandType(ty, smap, new Map(), new Map(), new Map()) : ty);
  if ((pairp(et) && al_truthy(xaeT12RefineP(et, smap, new Map())))) {
    return xaeT15rUnalias(head(et), smap);
  } else {
    return et;
  }
}

/**
 * Normalizes a raw container type to `(kind . elem)` (`kind` one of "list", "vec", "pvec"), expanding a named alias
 * and stripping a refinement wrapper; returns nil for anything else (unknown, optional, map, or scalar types).
 */
// local
function xaeT15rContOf(ty: unknown, smap: unknown): unknown {
  const et = xaeT15rUnalias(ty, smap);
  if ((!(pairp(et) && symbolp(head(et)) && (!(head(et) === null)) && pairp(tail(et))))) {
    return null;
  } else {
    const hs = xaeUnbangTypeStr(head(et));
    if ((al_equal(hs, "list") || al_equal(hs, "vec") || al_equal(hs, "pvec"))) {
      return cons(hs, head(tail(et)));
    } else {
      return null;
    }
  }
}

/** Projection of a `(pair A B)` type for `car`/`cdr`/`cadr`/`cddr`, or nil when `cty` is not a pair. */
// local
function xaeT15rPairProj(h: string, cty: unknown, smap: unknown): unknown {
  const et = xaeT15rUnalias(cty, smap);
  if ((pairp(et) &&
    al_truthy(xaeProperListP(et)) &&
    symbolp(head(et)) &&
    (!(head(et) === null)) &&
    al_equal(xaeUnbangTypeStr(head(et)), "pair") &&
    (xaeProperListLenLoop(tail(et), 0n) === 2n))) {
    if (al_equal(h, "car")) {
      return head(tail(et));
    } else if (al_equal(h, "cdr")) {
      return nth(2n, et);
    } else if (al_equal(h, "cadr")) {
      return xaeT15rProjRes("car", nth(2n, et), smap, null);
    } else if (al_equal(h, "cddr")) {
      return xaeT15rProjRes("cdr", nth(2n, et), smap, null);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Element type of a `(tuple T0 T1 ...)` at literal integer index `idx` (negative indices count from end), or nil. */
// local
function xaeT15rTupleProj(h: string, cty: unknown, idx: unknown, smap: unknown): unknown {
  if ((!((al_equal(h, "vec-ref") || al_equal(h, "at") || al_equal(h, "elt")) &&
    numberp(idx) &&
    (!f64p(idx))))) {
    return null;
  } else {
    const et = xaeT15rUnalias(cty, smap);
    if ((pairp(et) &&
      al_truthy(xaeProperListP(et)) &&
      symbolp(head(et)) &&
      (!(head(et) === null)) &&
      al_equal(xaeUnbangTypeStr(head(et)), "tuple"))) {
      const ts = tail(et);
      const n = xaeProperListLenLoop(ts, 0n);
      const i = ((idx < 0n) ? al_wrap((idx + n)) : idx);
      if (((i >= 0n) && (i < n))) {
        return nth(i, ts);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Keyword string `":k"` of a literal quoted keyword expression `':k`, or nil. */
// local
function xaeT15rLitKw(arg: unknown): unknown {
  if ((pairp(arg) &&
    symbolp(head(arg)) &&
    (!(head(arg) === null)) &&
    al_equal(stringDowncase(al_str(head(arg))), "quote") &&
    pairp(tail(arg)) &&
    symbolp(head(tail(arg))) &&
    (!(head(tail(arg)) === null)))) {
    const s = stringDowncase(al_str(head(tail(arg))));
    if (((al_len(s) > 1n) && (al_at(s, 0n) === 58n))) {
      return s;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Finds field descriptor `#(key opt-p ty)` matching keyword `k` in parsed record fields, or nil. */
// local
function xaeT15rRecFind(flds: unknown, k: string): unknown {
  if ((!pairp(flds))) {
    return null;
  } else if (al_equal(al_at(head(flds), 0n), k)) {
    return head(flds);
  } else {
    return xaeT15rRecFind(tail(flds), k);
  }
}

/** Wraps `ty` in `(? ty)` unless it is already an option type. */
// local
function xaeT15rWrapOpt(ty: unknown, smap: unknown): unknown {
  if ((!(xaeT15UnwrapOptTy(ty, smap, 0n) === null))) {
    return ty;
  } else {
    return [sym("?"), ty];
  }
}

/** Raw surface type for `(get|map-get|get-or|map-get-or m k [d])` on a `(record ...)` or typed `(map K V)`. */
export function xaeT15rMapRecRead(h: string, args: unknown, env: unknown, ctx: unknown): unknown {
  const isOr = (al_equal(h, "get-or") || al_equal(h, "map-get-or"));
  const n = xaeProperListLenLoop(args, 0n);
  if ((!(n === (al_truthy(isOr) ? 3n : 2n)))) {
    return null;
  } else {
    const smap = al_at(ctx, 0n);
    const cty = xaeT15rUnalias(xaeT15InferRawTy(head(args), env, ctx), smap);
    if (al_truthy(xaeT15RecordFormP(cty))) {
      const kw = xaeT15rLitKw(head(tail(args)));
      const fld = ((kw === null) ? null : xaeT15rRecFind(al_at(xaeT15ParseRecord(cty), 1n), kw));
      if ((fld === null)) {
        return null;
      } else {
        const ft = al_at(fld, 2n);
        const optP = al_at(fld, 1n);
        if ((!al_truthy(optP))) {
          return ft;
        } else if (((!al_truthy(isOr)) || (nth(2n, args) === null))) {
          return xaeT15rWrapOpt(ft, smap);
        } else {
          const dt = xaeT15InferRawTy(nth(2n, args), env, ctx);
          if (((dt === null) || al_equal(xaeT15TyNormStr(dt), xaeT15TyNormStr(ft)))) {
            return ft;
          } else {
            return null;
          }
        }
      }
    } else if ((pairp(cty) &&
      al_truthy(xaeProperListP(cty)) &&
      symbolp(head(cty)) &&
      (!(head(cty) === null)) &&
      al_equal(xaeUnbangTypeStr(head(cty)), "map") &&
      (xaeProperListLenLoop(tail(cty), 0n) === 2n))) {
      const vt = nth(2n, cty);
      if (((!al_truthy(isOr)) || (nth(2n, args) === null))) {
        return xaeT15rWrapOpt(vt, smap);
      } else {
        const dt = xaeT15InferRawTy(nth(2n, args), env, ctx);
        if (((dt === null) || al_equal(xaeT15TyNormStr(dt), xaeT15TyNormStr(vt)))) {
          return vt;
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/** Container kind each projection head accepts: "seq" (list or vec) or exactly one of "list", "vec", "pvec". */
// local
function xaeT15rProjKind(h: string): string {
  if ((al_equal(h, "car") ||
    al_equal(h, "cadr") ||
    al_equal(h, "nth") ||
    al_equal(h, "cdr") ||
    al_equal(h, "cddr") ||
    al_equal(h, "reverse") ||
    al_equal(h, "list-head-or"))) {
    return "list";
  } else if ((al_equal(h, "elt") || al_equal(h, "at"))) {
    return "seq";
  } else if ((al_equal(h, "vec-ref") || al_equal(h, "vec-get-or"))) {
    return "vec";
  } else {
    return "pvec";
  }
}

/** True when projection `h` accepts a container of kind `k`. */
// local
function xaeT15rKindOkP(h: string, k: string): boolean {
  const pk = xaeT15rProjKind(h);
  return (al_equal(pk, k) || (al_equal(pk, "seq") && al_bool((!(al_equal(k, "pvec"))))));
}

/** True for heads returning the container type itself rather than an element. */
// local
function xaeT15rKeepContP(h: string): boolean {
  return (al_equal(h, "cdr") || (al_equal(h, "cddr") || al_equal(h, "reverse")));
}

/** True for `*-get-or` heads whose literal `nil` default makes the result optional. */
// local
function xaeT15rGetorP(h: string): boolean {
  return (al_equal(h, "list-head-or") || (al_equal(h, "vec-get-or") || al_equal(h, "pvec-get-or")));
}

/**
 * Result raw type of a container projection `h` given the container's raw type `cty`: the element type for element
 * projections (`(? T)` for a `*-get-or` whose default `dflt-nil` is a literal nil), the list type itself for
 * `cdr`/`cddr`/`reverse`, or pair component projections; nil when the container type is unknown or of the wrong kind.
 */
// local
function xaeT15rProjRes(h: string, cty: unknown, smap: unknown, dfltNil: unknown): unknown {
  const c = xaeT15rContOf(cty, smap);
  if ((c === null)) {
    return xaeT15rPairProj(h, cty, smap);
  } else if ((!(al_truthy(xaeT15rKindOkP(h, head(c)))))) {
    return null;
  } else if (al_truthy(xaeT15rKeepContP(h))) {
    return [sym("list"), tail(c)];
  } else if ((al_truthy(dfltNil) && al_truthy(xaeT15rGetorP(h)))) {
    return [sym("?"), tail(c)];
  } else {
    return tail(c);
  }
}

/** Container argument of projection `h` (`nth` takes the index first), or nil when the arity does not fit. */
// local
function xaeT15rProjArg(h: unknown, args: unknown): unknown {
  const n = xaeProperListLenLoop(args, 0n);
  if (((n === 1n) &&
    (al_equal(h, "car") ||
      al_equal(h, "cdr") ||
      al_equal(h, "cadr") ||
      al_equal(h, "cddr") ||
      al_equal(h, "reverse")))) {
    return head(args);
  } else if (((n === 2n) && al_equal(h, "nth"))) {
    return head(tail(args));
  } else if (((n === 2n) &&
    (al_equal(h, "at") ||
      al_equal(h, "elt") ||
      al_equal(h, "vec-ref") ||
      al_equal(h, "pvec-ref") ||
      al_equal(h, "list-head-or")))) {
    return head(args);
  } else if (((n === 3n) && (al_equal(h, "vec-get-or") || al_equal(h, "pvec-get-or")))) {
    return head(args);
  } else {
    return null;
  }
}

/** True when the `*-get-or` default (the last argument) is a literal nil. */
// local
function xaeT15rDfltNilP(args: unknown): boolean {
  if ((!pairp(args))) {
    return null;
  } else if ((tail(args) === null)) {
    return al_bool((head(args) === null));
  } else {
    return xaeT15rDfltNilP(tail(args));
  }
}

/**
 * Instantiates an accessor's declared field type for a generic struct from the argument's raw type `(S T ...)`;
 * a monomorphic struct returns the field type unchanged and an uninstantiable generic one returns nil.
 */
// local
function xaeT15rAccInst(ent: unknown, aty: unknown, ctx: unknown): unknown {
  const tps = al_at(ent, 1n);
  if ((tps === null)) {
    return al_at(ent, 2n);
  } else if ((pairp(aty) &&
    symbolp(head(aty)) &&
    (!(head(aty) === null)) &&
    al_equal(stringDowncase(al_str(head(aty))), al_at(ent, 0n)) &&
    (xaeProperListLenLoop(tail(aty), 0n) === xaeProperListLenLoop(tps, 0n)))) {
    return xaeT15SubstAndProj(al_at(ent, 2n), xaeT15rZipMap(tps, tail(aty), new Map()), ctx, 0n);
  } else {
    return null;
  }
}

/** Zips parallel name and type lists into a substitution map. */
// local
function xaeT15rZipMap(ks: unknown, vs: unknown, acc: unknown): unknown {
  if (((!pairp(ks)) || (!pairp(vs)))) {
    return acc;
  } else {
    return xaeT15rZipMap(tail(ks), tail(vs), mapPut(acc, head(ks), head(vs)));
  }
}

/**
 * True when raw inference has a projection rule for call head `h`: a container projection builtin or a registered
 * struct accessor (callers have already ruled out local bindings and user definitions of `h`).
 */
export function xaeT15rRawHookP(h: string, smap: unknown): boolean {
  return al_or(
    xaeT15rProjHeadP(h),
    () => al_bool((!((smap.get(stringToSymbol(("__t15_acc:" + h))) ?? null) === null)))
  );
}

/** Raw surface type of a container projection or struct accessor call, or nil when the argument type is unknown. */
export function xaeT15rRawHook(h: string, args: unknown, env: unknown, ctx: unknown): unknown {
  const smap = al_at(ctx, 0n);
  if (al_truthy(xaeT15rProjHeadP(h))) {
    const ca = xaeT15rProjArg(h, args);
    if ((ca === null)) {
      return null;
    } else {
      const cty = xaeT15InferRawTy(ca, env, ctx);
      const tt = (pairp(tail(args)) ? xaeT15rTupleProj(h, cty, head(tail(args)), smap) : null);
      if ((!(tt === null))) {
        return tt;
      } else {
        return xaeT15rGetorAgree(h, xaeT15rProjRes(h, cty, smap, xaeT15rDfltNilP(args)), args, env, ctx);
      }
    }
  } else if ((xaeProperListLenLoop(args, 0n) === 1n)) {
    return xaeT15rAccInst((smap.get(stringToSymbol(("__t15_acc:" + h))) ?? null), xaeT15InferRawTy(head(args), env, ctx), ctx);
  } else {
    return null;
  }
}

/**
 * Keeps a `*-get-or` result type only when its non-nil default agrees with it (or has no inferred type); a default
 * of another type is the compiler's type error, so the result stays unknown rather than steering resolution.
 */
// local
function xaeT15rGetorAgree(h: string, rt: unknown, args: unknown, env: unknown, ctx: unknown): unknown {
  if (((rt === null) || (!al_truthy(xaeT15rGetorP(h))) || al_truthy(xaeT15rDfltNilP(args)))) {
    return rt;
  } else {
    const dt = xaeT15InferRawTy(xaeT15rLast(args), env, ctx);
    if (((dt === null) || al_equal(xaeT15TyNormStr(dt), xaeT15TyNormStr(rt)))) {
      return rt;
    } else {
      return null;
    }
  }
}

/** True when the static audit types call head `h` by projection: it names the builtin or accessor itself. */
export function xaeT15rStaticHookP(h: string, env: unknown, ctx: unknown): boolean {
  return (
    (!env.has(h))
      ? ((!((al_at(ctx, 4n)).has(h))) ? xaeT15rRawHookP(h, al_at(ctx, 0n)) : null)
      : null
  );
}

/**
 * Static audit type of a projection call: the element (or list) of a typed container argument's static type, or the
 * static form of an accessor's declared field type; arguments are audited first and unknown results stay `'any`.
 */
export function xaeT15rStaticHook(h: string, args: unknown, env: unknown, ctx: unknown): unknown {
  const ca = (al_truthy(xaeT15rProjHeadP(h)) ? xaeT15rProjArg(h, args) : null);
  if ((al_truthy(xaeT15rProjHeadP(h)) && (!(ca === null)))) {
    xaeT15rWalkOthers(args, ca, env, ctx);
    return xaeT15rStaticProj(h, xaeT15RecExprTy(ca, env, null, ctx), xaeT15rDfltNilP(args));
  } else {
    xaeT15rWalkOthers(args, null, env, ctx);
    const rt = xaeT15InferRawTy(
      cons(stringToSymbol(h), args),
      al_map_get_or(env, sym("__raw_env"), new Map()),
      ctx
    );
    if ((rt === null)) {
      return sym("any");
    } else {
      return xaeT15StaticTy(rt, al_at(ctx, 0n), new Map());
    }
  }
}

/** Audits every argument except the container argument `skip` (already audited by the caller). */
// local
function xaeT15rWalkOthers(args: unknown, skip: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else if (((!(skip === null)) && al_eq(head(args), skip))) {
    return xaeT15rWalkOthers(tail(args), null, env, ctx);
  } else {
    xaeT15RecExprTy(head(args), env, null, ctx);
    return xaeT15rWalkOthers(tail(args), skip, env, ctx);
  }
}

/** Static projection of a container descriptor `#(cont kind elem)` mirroring `xae-t15r-proj-res`. */
// local
function xaeT15rStaticProj(h: string, st: unknown, dfltNil: unknown): unknown {
  if ((!(vecp(st) && (al_len(st) >= 3n) && al_eq(al_at(st, 0n), sym("cont"))))) {
    return sym("any");
  } else if ((!(al_truthy(xaeT15rKindOkP(h, al_at(st, 1n)))))) {
    return sym("any");
  } else if (al_truthy(xaeT15rKeepContP(h))) {
    if (al_equal(al_at(st, 1n), "list")) {
      return st;
    } else {
      return sym("any");
    }
  } else if ((al_truthy(dfltNil) && al_truthy(xaeT15rGetorP(h)))) {
    return [sym("opt"), al_at(st, 2n)];
  } else {
    return al_at(st, 2n);
  }
}

/**
 * Lowercase names of a parameterized impl's variables from `(a (b Trait ...) ...)`, as a set; malformed entries are
 * skipped here and reported by the impl's own validation.
 */
// local
function xaeT15rIvars(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaeT15rIvars(tail(xs), mapPut(acc, stringDowncase(al_str(head(xs))), true));
  } else if ((pairp(head(xs)) && symbolp(head(head(xs))) && (!(head(head(xs)) === null)))) {
    return xaeT15rIvars(tail(xs), mapPut(acc, stringDowncase(al_str(head(head(xs)))), true));
  } else {
    return xaeT15rIvars(tail(xs), acc);
  }
}

/**
 * Expands type aliases at the head of `ty` without validating it (unknown names stay as written), letting the impl
 * variables in `ivs` shadow aliases of the same name; depth-bounded so a cyclic alias cannot loop.
 */
// local
function xaeT15rAliasHead(ty: unknown, ivs: unknown, smap: unknown, d: bigint): unknown {
  const hd = ((symbolp(ty) && (!(ty === null))) ? ty : ((pairp(ty) && al_truthy(xaeProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null))) ? head(ty) : null));
  const low = ((hd === null) ? "" : stringDowncase(al_str(hd)));
  const al = (
    ((hd === null) || ivs.has(low) || (d > 32n))
      ? null
      : (smap.get(stringToSymbol(("__typ_alias:" + low))) ?? null)
  );
  const args = (pairp(ty) ? tail(ty) : null);
  if ((al === null)) {
    return ty;
  } else if ((!(xaeProperListLenLoop(al_at(al, 0n), 0n) === xaeProperListLenLoop(args, 0n)))) {
    return ty;
  } else {
    return xaeT15rAliasHead(xaeT15SubstMany(al_at(al, 1n), xaeT15rZipMap(al_at(al, 0n), args, new Map())), ivs, smap, al_wrap((d + 1n)));
  }
}

/**
 * Rejects an impl whose target position is a structural record type, written directly or through an alias, with the
 * native compiler's exact diagnostic (`xa-trmp-chk-rec-targets`) before any other impl validation; returns `args`.
 */
export function xaeT15rChkRecTargets(args: unknown, smap: unknown): unknown {
  const isp = (
    al_truthy(xaeT15ImplParFormP(args))
      ? al_bool((!(al_truthy(xaeImplPlainHdrP(head(args), smap)))))
      : null
  );
  const hdr = (al_truthy(isp) ? head(tail(args)) : (pairp(args) ? head(args) : null));
  const ivs = (al_truthy(isp) ? xaeT15rIvars(head(args), new Map()) : new Map());
  if ((pairp(hdr) && al_truthy(xaeProperListP(hdr)))) {
    xaeT15rChkRecLoop(tail(hdr), ivs, smap);
    return args;
  } else {
    return args;
  }
}

/** Walks the target positions for `xae-t15r-chk-rec-targets`. */
// local
function xaeT15rChkRecLoop(tys: unknown, ivs: unknown, smap: unknown): boolean {
  if ((!pairp(tys))) {
    return true;
  } else if (al_truthy(xaeT15RecordFormP(xaeT15rAliasHead(head(tys), ivs, smap, 0n)))) {
    return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
  } else {
    return xaeT15rChkRecLoop(tail(tys), ivs, smap);
  }
}

/**
 * Returns the audit context extended with slot 5, the variable set of the parameterized impl whose `(a (b Trait) ...)`
 * list is `tpdecls`, so its method signatures read those variables as type variables, shadowing same-named aliases.
 */
export function xaeT15rCtxIvs(ctx: unknown, tpdecls: unknown): unknown {
  if ((tpdecls === null)) {
    return ctx;
  } else {
    return [
      al_at(ctx, 0n),
      al_at(ctx, 1n),
      al_at(ctx, 2n),
      al_at(ctx, 3n),
      al_at(ctx, 4n),
      xaeT15rIvars(tpdecls, new Map())
    ];
  }
}

/** A method's own type-parameter set merged with the enclosing impl's variables (audit context slot 5). */
export function xaeT15rDefTpset(tpset: unknown, ctx: unknown): unknown {
  const ivs = al_vec_get_or(ctx, 5n, new Map());
  return xaeT15rAddKeys(mapKeys(ivs), tpset);
}

/** Adds every key of `ks` to set `m`. */
// local
function xaeT15rAddKeys(ks: unknown, m: unknown): unknown {
  if ((!pairp(ks))) {
    return m;
  } else {
    return xaeT15rAddKeys(tail(ks), mapPut(m, head(ks), true));
  }
}

/**
 * Rejects a definition whose declared scalar return type `want` receives a value whose type is one of its own rigid
 * type variables (as the compiler's generic body check does): some tail of the body infers to a variable of `tpset`.
 */
export function xaeT15rChkRigidRet(want: unknown, body: unknown, env: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((!(stringp(want) && pairp(body)))) {
    return true;
  } else {
    const tv = xaeT15rRigidTail(cons(sym("progn"), body), al_map_get_or(env, sym("__raw_env"), new Map()), tpset, ctx, 0n, al_bool(env.has("else")));
    if ((tv === null)) {
      return true;
    } else {
      return xaeRaise(("Type error: return expected " + want + ", got " + tv));
    }
  }
}

/**
 * Lowercase name of the first rigid type variable of `tpset` that a tail position of `e` (through `progn`, `let`,
 * `let*`, both `if` branches and every `cond` clause) has as its raw inferred type, or nil. `eb` is true while a
 * local binding named `else` is in scope, which makes an `(else ...)` clause an ordinary test.
 */
// local
function xaeT15rRigidTail(e: unknown, renv: unknown, tpset: unknown, ctx: unknown, d: bigint, eb: unknown): unknown {
  const h = (
    (pairp(e) && al_truthy(xaeProperListP(e)) && symbolp(head(e)) && (!(head(e) === null)))
      ? stringDowncase(al_str(head(e)))
      : ""
  );
  if ((d > 64n)) {
    return null;
  } else if ((al_equal(h, "progn") && pairp(tail(e)))) {
    return xaeT15rRigidTail(xaeT15rLast(tail(e)), renv, tpset, ctx, al_wrap((d + 1n)), eb);
  } else if (((al_equal(h, "let") || al_equal(h, "let*")) && pairp(tail(e)) && pairp(tail(tail(e))))) {
    return xaeT15rRigidTail(xaeT15rLast(tail(tail(e))), xaeT15InferLetEnv(head(tail(e)), renv, renv, al_equal(h, "let*"), ctx), tpset, ctx, al_wrap((d + 1n)), (al_truthy(eb) ? eb : xaeT15rBindsElseP(head(tail(e)))));
  } else if ((al_equal(h, "if") && (xaeProperListLenLoop(tail(e), 0n) === 3n))) {
    const a = xaeT15rRigidTail(nth(2n, e), renv, tpset, ctx, al_wrap((d + 1n)), eb);
    if ((a === null)) {
      return xaeT15rRigidTail(nth(3n, e), renv, tpset, ctx, al_wrap((d + 1n)), eb);
    } else {
      return a;
    }
  } else if (al_equal(h, "cond")) {
    return xaeT15rRigidCls(tail(e), renv, tpset, ctx, al_wrap((d + 1n)), eb);
  } else if ((!(al_equal(h, "")))) {
    return xaeT15rTvOf(xaeT15InferRawTy(e, renv, ctx), tpset);
  } else if (symbolp(e)) {
    return xaeT15rTvOf(xaeT15InferRawTy(e, renv, ctx), tpset);
  } else {
    return null;
  }
}

/**
 * Checks the tail expression of each `cond` clause for `xae-t15r-rigid-tail`, stopping after an unconditional
 * `(t ...)` / `(else ...)` clause: the clauses after it are dead and the compiler does not type them. An `else`
 * test is unconditional only while no local binding named `else` is in scope (`eb`).
 */
// local
function xaeT15rRigidCls(cls: unknown, renv: unknown, tpset: unknown, ctx: unknown, d: bigint, eb: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else {
    const a = (
      (pairp(head(cls)) && pairp(tail(head(cls))))
        ? xaeT15rRigidTail(xaeT15rLast(tail(head(cls))), renv, tpset, ctx, d, eb)
        : null
    );
    if ((!(a === null))) {
      return a;
    } else if ((pairp(head(cls)) && al_truthy(xaeT15rUncondTestP(head(head(cls)), eb)))) {
      return null;
    } else {
      return xaeT15rRigidCls(tail(cls), renv, tpset, ctx, d, eb);
    }
  }
}

/** True for a `cond` test that always holds: `t`, or `else` when no local binding named `else` shadows it. */
// local
function xaeT15rUncondTestP(c: unknown, eb: unknown): boolean {
  return (
    al_eq(c, true) ||
    (
      al_bool((!al_truthy(eb))) &&
      (symbolp(c) && (al_bool((!(c === null))) && al_equal(stringDowncase(al_str(c)), "else")))
    )
  );
}

/** True when a `let` / `let*` binding list (or a named `let`'s name) binds the name `else`. */
// local
function xaeT15rBindsElseP(bnds: unknown): boolean {
  if ((symbolp(bnds) && (!(bnds === null)))) {
    return al_equal(stringDowncase(al_str(bnds)), "else");
  } else if ((!pairp(bnds))) {
    return null;
  } else if (al_truthy(xaeT15rElseBinderP(head(bnds)))) {
    return true;
  } else {
    return xaeT15rBindsElseP(tail(bnds));
  }
}

/** True when one binding `(else v)`, `((else T) v)` or a bare `else` names `else`. */
// local
function xaeT15rElseBinderP(b: unknown): boolean {
  const lhs = (pairp(b) ? head(b) : b);
  if ((pairp(lhs) && symbolp(head(lhs)) && (!(head(lhs) === null)))) {
    return al_equal(stringDowncase(al_str(head(lhs))), "else");
  } else if ((symbolp(lhs) && (!(lhs === null)))) {
    return al_equal(stringDowncase(al_str(lhs)), "else");
  } else {
    return null;
  }
}

/** Lowercase name of raw type `rt` when it is a variable of `tpset`, else nil. */
// local
function xaeT15rTvOf(rt: unknown, tpset: unknown): unknown {
  if ((symbolp(rt) && (!(rt === null)) && tpset.has(stringDowncase(al_str(rt))))) {
    return stringDowncase(al_str(rt));
  } else {
    return null;
  }
}

/** Last element of a proper list. */
// local
function xaeT15rLast(xs: unknown): unknown {
  if (pairp(tail(xs))) {
    return xaeT15rLast(tail(xs));
  } else {
    return head(xs);
  }
}

/**
 * Checks a new associated type name against the Section 3.2 namespace in the compiler's order and wording
 * (`xa-trat-chk-name`): builtin type, trait type parameter, declared type or alias, another trait's method or
 * associated type, then a duplicate in the same trait. Returns t when the name is free and raises otherwise.
 */
export function xaeT15rAssocClash(anm: string, tname: string, tpset: unknown, smap: unknown, seen: unknown): boolean {
  const base = xaeBaseName(anm);
  const mt = xaeTraitOfMethod(anm, smap);
  const oat = (smap.get(stringToSymbol(("__trait_at:" + anm))) ?? null);
  const what = ((al_truthy(xaeKnownTypeSymP(stringToSymbol(base))) || al_equal(base, "record")) ? ("builtin type " + base) : (tpset.has(anm) ? ("type parameter " + anm) : (((!((smap.get(stringToSymbol(("__stype:" + anm))) ?? null) === null)) ||
    (!((smap.get(stringToSymbol(("__dtype:" + anm))) ?? null) === null)) ||
    (!(xaeLookupAlias(anm, smap) === null))) ? ("type " + anm) : ((!(mt === null)) ? ("trait " + stringDowncase(al_str(mt))) : ((!(oat === null)) ? ("trait " + stringDowncase(al_str(al_at(oat, 0n)))) : (seen.has(anm) ? xaeRaise(("Trait error: duplicate associated type " + anm + " in trait " + tname)) : ""))))));
  if (al_equal(what, "")) {
    return true;
  } else {
    return xaeRaise(("Trait error: associated type " + anm + " of trait " + tname + " collides with " + what));
  }
}

/**
 * Binder wording of the compiler's unguarded record cast diagnostic (`xa-gtrec-chk-binder-cast`) for an audit flow
 * context: `let binder`, `bind binder`, or `setq`.
 */
export function xaeT15rBinderWord(k: string): string {
  if (al_eq(k, sym("bind"))) {
    return "bind binder";
  } else if (al_eq(k, sym("setq"))) {
    return "setq";
  } else {
    return "let binder";
  }
}

/** Compiler-style display of an impl's target tuple for diagnostics: the lone target as written, or the whole tuple. */
export function xaeT15rTgtDisp(targets: unknown): string {
  return stringDowncase(xaeFormatSexp(((pairp(targets) && (tail(targets) === null)) ? head(targets) : targets)));
}

/** Rejects the first expected required key that the actual record only has as optional. */
export function xaeT15rChkOptreq(ks: unknown, aFm: unknown, eFm: unknown): boolean {
  if ((!pairp(ks))) {
    return true;
  } else if ((aFm.has(head(ks)) &&
    (!(al_truthy(al_at((eFm.get(head(ks)) ?? null), 0n)))) &&
    al_truthy(al_at((aFm.get(head(ks)) ?? null), 0n)))) {
    return xaeRaise(("Type error: optional record key " + head(ks) + " cannot satisfy required key " + head(ks)));
  } else {
    return xaeT15rChkOptreq(tail(ks), aFm, eFm);
  }
}

/**
 * Rejects the first expected key absent from the actual record: a required one always, an optional one when the
 * open actual might hold it at another type.
 */
export function xaeT15rChkMissing(ks: unknown, aCl: unknown, aFm: unknown, eFm: unknown): boolean {
  if ((!pairp(ks))) {
    return true;
  } else if (aFm.has(head(ks))) {
    return xaeT15rChkMissing(tail(ks), aCl, aFm, eFm);
  } else if ((!(al_truthy(al_at((eFm.get(head(ks)) ?? null), 0n))))) {
    return xaeRaise(("Type error: record is missing required key " + head(ks)));
  } else if ((!al_truthy(aCl))) {
    return xaeRaise(("Type error: open record may hold key " + head(ks) + " at another type"));
  } else {
    return xaeT15rChkMissing(tail(ks), aCl, aFm, eFm);
  }
}

/**
 * Rejects an associated type binding that names a variable the impl cannot declare, with the compiler's wording and
 * walk order (`xa-trat-chk-bind-loop`): an effect variable such as `!e`, a row variable after `&open`, a symbolic
 * `vec` length, or a constructor head that is neither builtin nor declared (`(i64 str)`, `(Foo i64)`). A `fn`
 * parameter list is a list of types. Uniqueness annotations and plain symbols are left to the regular validation.
 */
export function xaeT15rChkBinding(x: unknown, whole: unknown, smap: unknown): boolean {
  const h = (
    (pairp(x) && al_truthy(xaeProperListP(x)) && symbolp(head(x)) && (!(head(x) === null)))
      ? stringDowncase(al_str(head(x)))
      : ""
  );
  if ((symbolp(x) && al_truthy(xaeEffSymShapeP(x)))) {
    const base = xaeUnbangTypeStr(x);
    if ((al_equal(base, "pure") || al_truthy(xaeCapNameValidP(base)))) {
      return true;
    } else {
      return xaeT15rUndeclared(whole, x);
    }
  } else if ((al_equal(h, "") || al_equal(h, "quote") || al_equal(al_at(h, 0n), 33n))) {
    return true;
  } else if ((al_equal(h, "fn") || al_equal(h, "function"))) {
    if (pairp(head(tail(x)))) {
      xaeT15rChkBindingList(head(tail(x)), whole, smap);
    } else {
      xaeT15rChkBinding(head(tail(x)), whole, smap);
    }
    return xaeT15rChkBindingList(tail(tail(x)), whole, smap);
  } else if (al_truthy(xaeT15RecordHeadP(h))) {
    return xaeT15rChkBindingRec(tail(x), whole, smap);
  } else if ((al_equal(h, "dyn") && (xaeProperListLenLoop(x, 0n) === 2n))) {
    return xaeT15rChkBindingDyn(head(tail(x)), whole, smap);
  } else if ((!(xaeT15rVecnLen(x, h) === null))) {
    const n = head(xaeT15rVecnLen(x, h));
    if ((!(numberp(n) && (!f64p(n)) && (n >= 0n) && (n <= 1048576n)))) {
      return xaeT15rUndeclared(whole, n);
    } else if (al_equal(h, "vec")) {
      return xaeT15rChkBinding(head(tail(x)), whole, smap);
    } else {
      return true;
    }
  } else if (al_truthy(xaeT15rBindHeadOkP(h, smap))) {
    return xaeT15rChkBindingList(tail(x), whole, smap);
  } else {
    return xaeT15rUndeclared(whole, head(x));
  }
}

/**
 * Length slot of a length-indexed vector type, as the compiler's `xa-vecn-parse` reads one: `(list N)` for
 * `(vec T N)` or a packed `(f64-vec N)` / `(i64-vec N)` / `(f32-vec N)` / `(i32-vec N)` / `(u8-vec N)` whose `N` is an
 * integer literal or a plausible length name, else nil.
 */
// local
function xaeT15rVecnLen(x: unknown, h: string): unknown {
  const n = xaeProperListLenLoop(x, 0n);
  if ((al_equal(h, "vec") && (n === 3n) && al_truthy(xaeT15rLenArgP(nth(2n, x))))) {
    return [nth(2n, x)];
  } else if (((al_equal(h, "f64-vec") ||
      al_equal(h, "i64-vec") ||
      al_equal(h, "f32-vec") ||
      al_equal(h, "i32-vec") ||
      al_equal(h, "u8-vec")) &&
    (n === 2n) &&
    al_truthy(xaeT15rLenArgP(head(tail(x)))))) {
    return [head(tail(x))];
  } else {
    return null;
  }
}

/**
 * True for a value that may sit in a vector length slot (`xa-vecn-len-arg-p`): an integer literal, or a symbol that
 * is not an effect token, a reserved builtin type name or a numeric type name.
 */
// local
function xaeT15rLenArgP(x: unknown): boolean {
  if (numberp(x)) {
    return al_bool((!f64p(x)));
  } else if ((!(symbolp(x) && (!(x === null))))) {
    return null;
  } else {
    const s = stringDowncase(al_str(x));
    return al_bool((!((al_len(s) === 0n) || (al_at(s, 0n) === 33n) || al_truthy(xaeT15rReservedTypeNameP(s)))));
  }
}

/** The compiler's reserved builtin type names (`xa-builtin-type-name-p`) plus the numeric names `num` / `number`. */
// local
function xaeT15rReservedTypeNameP(s: string): boolean {
  return al_bool((xaeT15rStrSet([
    "any",
    "t",
    "nil",
    "_",
    "i64",
    "int",
    "fixnum",
    "f64",
    "float",
    "bool",
    "boolean",
    "str",
    "string",
    "sym",
    "symbol",
    "slice",
    "strbuf",
    "f64-vec",
    "i64-vec",
    "f32-vec",
    "i32-vec",
    "u8-vec",
    "vec",
    "vector",
    "pvec",
    "map",
    "pid",
    "pair",
    "list",
    "fn",
    "function",
    "values",
    "struct",
    "data",
    "type",
    "module",
    "import",
    "?",
    "tuple",
    "future",
    "or",
    "record",
    "num",
    "number"
  ], new Map())).has(s));
}

/** Raises the compiler's undeclared-variable diagnostic for associated type binding `whole`. */
// local
function xaeT15rUndeclared(whole: unknown, x: unknown): unknown {
  return xaeRaise(("Type error: associated type binding " + xaeFormatSexp(whole) + " names undeclared variable " + stringDowncase((stringp(x) ? x : xaeFormatSexp(x)))));
}

/** Walks the elements of a compound binding type for `xae-t15r-chk-binding`. */
// local
function xaeT15rChkBindingList(xs: unknown, whole: unknown, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else {
    xaeT15rChkBinding(head(xs), whole, smap);
    return xaeT15rChkBindingList(tail(xs), whole, smap);
  }
}

/** Walks a `(dyn spec)` associated type binding: verifies the trait exists and checks effect and `(= (A) Ty)` args. */
// local
function xaeT15rChkBindingDyn(spec: unknown, whole: unknown, smap: unknown): boolean {
  if ((symbolp(spec) && (!(spec === null)))) {
    const tn = stringDowncase(al_str(spec));
    if (((smap.get(stringToSymbol(("__trait:" + tn))) ?? null) === null)) {
      return xaeRaise(("Type error: unknown trait " + tn + " in a dyn type"));
    } else {
      return true;
    }
  } else if ((pairp(spec) &&
    al_truthy(xaeProperListP(spec)) &&
    symbolp(head(spec)) &&
    (!(head(spec) === null)))) {
    const tn = stringDowncase(al_str(head(spec)));
    if (((smap.get(stringToSymbol(("__trait:" + tn))) ?? null) === null)) {
      return xaeRaise(("Type error: unknown trait " + tn + " in a dyn type"));
    } else {
      return xaeT15rChkBindingDynArgs(tail(spec), whole, smap);
    }
  } else {
    return xaeRaise(("Type error: malformed dyn type " + xaeFormatSexp(spec)));
  }
}

/** Checks effect arguments and `(= (A) Ty)` bindings inside a `(dyn (Trait ...))` associated type binding. */
// local
function xaeT15rChkBindingDynArgs(xs: unknown, whole: unknown, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else {
    const a = head(xs);
    if ((pairp(a) &&
      al_truthy(xaeProperListP(a)) &&
      (xaeProperListLenLoop(a, 0n) === 3n) &&
      symbolp(head(a)) &&
      (!(head(a) === null)) &&
      al_equal(al_str(head(a)), "="))) {
      xaeT15rChkBinding(nth(2n, a), whole, smap);
    } else if (pairp(a)) {
      xaeT15rChkBindingList(a, whole, smap);
    } else {
      xaeT15rChkBinding(a, whole, smap);
    }
    return xaeT15rChkBindingDynArgs(tail(xs), whole, smap);
  }
}

/** Walks the arguments of a `record` binding type: a row variable after `&open` is undeclared, field types are walked. */
// local
function xaeT15rChkBindingRec(xs: unknown, whole: unknown, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else if ((symbolp(head(xs)) && al_equal(stringDowncase(al_str(head(xs))), "&open"))) {
    if ((pairp(tail(xs)) && symbolp(head(tail(xs))) && (!(head(tail(xs)) === null)))) {
      return xaeT15rUndeclared(whole, head(tail(xs)));
    } else {
      return true;
    }
  } else if (pairp(head(xs))) {
    xaeT15rChkBindingList(tail(head(xs)), whole, smap);
    return xaeT15rChkBindingRec(tail(xs), whole, smap);
  } else {
    return xaeT15rChkBindingRec(tail(xs), whole, smap);
  }
}

/**
 * True for a constructor head a binding may apply: a builtin constructor (the compiler's `xa-builtin-type-ctor-p`)
 * or a declared struct, data type, alias or associated type.
 */
// local
function xaeT15rBindHeadOkP(h: string, smap: unknown): boolean {
  return (
    al_equal(h, "vec") ||
    (
      al_equal(h, "list") ||
      (
        al_equal(h, "pvec") ||
        (
          al_equal(h, "map") ||
          (
            al_equal(h, "pair") ||
            (
              al_equal(h, "values") ||
              (
                al_equal(h, "struct") ||
                (
                  al_equal(h, "?") ||
                  (
                    al_equal(h, "tuple") ||
                    (
                      al_equal(h, "future") ||
                      (
                        al_equal(h, "pid") ||
                        (
                          al_equal(h, "or") ||
                          (
                            al_bool((!((smap.get(stringToSymbol(("__typ_decl:" + h))) ?? null) === null))) ||
                            (
                              al_bool((!((smap.get(stringToSymbol(("__trait_at:" + h))) ?? null) === null))) ||
                              al_bool((!(xaeLookupAlias(h, smap) === null)))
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

/**
 * Checks each method of a Wave-T15 impl against the trait signature instantiated at the impl's targets, as the
 * compiler's `xa-tr-chk-params` and return check do: the trait type is alias-expanded with the trait parameters
 * shadowing aliases, then instantiated through `submap`, and the impl type is expanded with the impl variables `btp`
 * shadowing aliases. Positions whose trait type mentions an associated projection are left to resolution.
 */
export function xaeT15rChkMpSigs(dfs: unknown, trec: unknown, tname: string, disp: string, submap: unknown, btp: unknown, smap: unknown): boolean {
  if ((!pairp(dfs))) {
    return true;
  } else {
    const d = head(dfs);
    const rec = (
      (pairp(d) &&
        al_truthy(xaeProperListP(d)) &&
        pairp(tail(d)) &&
        symbolp(head(tail(d))) &&
        (!(head(tail(d)) === null)))
        ? xaeTraitMethodRec(al_at(trec, 2n), stringDowncase(al_str(head(tail(d)))))
        : null
    );
    if (((rec === null) || (!pairp(tail(tail(d)))))) {
      return xaeT15rChkMpSigs(tail(dfs), trec, tname, disp, submap, btp, smap);
    } else {
      const mlow = al_at(rec, 0n);
      const ttps = xaeT15rStrSet(xaeT15TrecTps(trec), new Map());
      const after = tail(tail(tail(d)));
      xaeT15rChkMpParams(nth(2n, d), al_at(rec, 1n), mlow, tname, disp, ttps, submap, btp, smap);
      if ((al_truthy(xaeReturnArrowP(after)) && pairp(tail(after)))) {
        xaeT15rChkMpOne(head(xaeSplitRetRefinement(head(tail(after)), smap, btp)), head(xaeSplitRetRefinement(al_at(rec, 2n), smap, ttps)), ("method " + mlow), "must return", tname, disp, ttps, submap, btp, smap, true);
      } else {
        true;
      }
      return xaeT15rChkMpSigs(tail(dfs), trec, tname, disp, submap, btp, smap);
    }
  }
}

/** Checks impl parameters `ps` against trait parameter signatures `sigs` position by position. */
// local
function xaeT15rChkMpParams(ps: unknown, sigs: unknown, mlow: string, tname: string, disp: string, ttps: unknown, submap: unknown, btp: unknown, smap: unknown): boolean {
  if (((!pairp(ps)) || (!pairp(sigs)))) {
    return true;
  } else if ((!(pairp(head(ps)) &&
    symbolp(head(head(ps))) &&
    pairp(tail(head(ps))) &&
    pairp(head(sigs)) &&
    pairp(tail(head(sigs)))))) {
    return xaeT15rChkMpParams(tail(ps), tail(sigs), mlow, tname, disp, ttps, submap, btp, smap);
  } else {
    xaeT15rChkMpOne(head(tail(head(ps))), head(tail(head(sigs))), ("parameter " + stringDowncase(al_str(head(head(ps)))) + " of method " + mlow), "must have type", tname, disp, ttps, submap, btp, smap, null);
    return xaeT15rChkMpParams(tail(ps), tail(sigs), mlow, tname, disp, ttps, submap, btp, smap);
  }
}

/** Compares one impl signature type with the instantiated trait type (effect arguments covariant, as for N = 1). */
// local
function xaeT15rChkMpOne(actual: unknown, expected: unknown, pre: string, verb: string, tname: string, disp: string, ttps: unknown, submap: unknown, btp: unknown, smap: unknown, isRet: boolean): boolean {
  if ((al_truthy(xaeT15HasOpenTyP(expected, new Map(), smap)) ||
    (!al_truthy(xaeTypeTreeProperP([actual]))) ||
    (!al_truthy(xaeTypeTreeProperP([expected]))))) {
    return true;
  } else {
    const want = xaeImplSigType(
      xaeT15SubstMany(
        xaeExpandType(xaeT15rStripRefine(expected, smap, ttps), smap, ttps, new Map(), new Map()),
        submap
      ),
      smap,
      btp
    );
    const got = xaeImplSigType(xaeT15rStripRefine(actual, smap, btp), smap, btp);
    if (al_truthy((al_truthy(isRet) ? xaeTyFlowsP(got, want, smap) : xaeTyFlowsP(want, got, smap)))) {
      return true;
    } else {
      return xaeRaise(("Impl error: " + pre + " of trait " + tname + " for " + disp + " " + verb + " " + xaeFormatSexp(want)));
    }
  }
}

/**
 * Base type of an inline refinement type `(T v pred)` (the refinement is a contract, not part of the signature the
 * impl checks compare, as the compiler's refinement desugaring leaves it); any other type is returned unchanged.
 */
export function xaeT15rStripRefine(ty: unknown, smap: unknown, tpset: unknown): unknown {
  if (al_truthy(xaeT12RefineP(ty, smap, tpset))) {
    return head(ty);
  } else {
    return ty;
  }
}

