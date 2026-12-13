// [Alien pure view (ts) | 162 fns, 0 structs | 0 effectful]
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

/** Return true when a type symbol or parameterized unique container carries Alien's leading `!` linear/unique ownership sigil. */
export function xarTyIsUniqueP(ty: unknown): unknown {
  if (symbolp(ty)) {
    const s = al_str(ty);
    return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    return (al_truthy(isb) ? al_or(xarStrEq2(hn, "vec", "map"), () => al_equal(hn, "record")) : null);
  } else {
    return null;
  }
}

/**
 * Lowercased parameter name of one generic header element: a bare type parameter, or the head of a
 * Wave-T9C constrained group `(a Ord Show)`.
 */
export function xarTparamEltName(x: unknown): string {
  if ((pairp(x) && symbolp(head(x)))) {
    return stringDowncase(al_str(head(x)));
  } else {
    return stringDowncase(al_str(x));
  }
}

/**
 * Collect the raw (case-preserving) names of a proper symbol list, used for Wave-T9C constraint
 * names so targets can render `A: Ord` with the declaration's own spelling.
 */
export function xarSymRawStrs(xs: unknown, acc: XarStrlist): XarStrlist {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarSymRawStrs(tail(xs), cons(al_str(head(xs)), acc));
  } else {
    return reverse(acc);
  }
}

/**
 * Constraint names declared on one generic header element, in source order, empty for an
 * unconstrained parameter.
 */
export function xarTparamEltConstraints(x: unknown): XarStrlist {
  if ((pairp(x) && al_truthy(xarProperListP(x)) && symbolp(head(x)))) {
    return xarSymRawStrs(tail(x), null);
  } else {
    return null;
  }
}

/**
 * Extract lowercased generic type parameter names from a parameterized type header, accepting the
 * Wave-T9C constrained form `(a Ord)` beside a bare `a`.
 */
export function xarTparamStrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarTparamStrs(tail(xs), cons(xarTparamEltName(head(xs)), acc));
  } else {
    return reverse(acc);
  }
}

/**
 * Split a `struct`/`data`/`type` header (plain symbol or `(Name T1 T2)`) into `(values sym raw-name
 * tparams)`.
 */
export function xarSplitTypeHdr(hdr: unknown): unknown {
  if ((pairp(hdr) && symbolp(head(hdr)))) {
    return [head(hdr), al_str(head(hdr)), xarTparamStrs(tail(hdr), null)];
  } else {
    return [hdr, (symbolp(hdr) ? al_str(hdr) : ""), null];
  }
}

/** Return true when every element of a proper list is a symbol (validating generic type parameter lists). */
export function xarAllSymsP(xs: unknown): boolean {
  return (
    al_truthy(xarProperListP(xs))
      ? xarAllP(
        xs,
        ((x) => {
          return symbolp(x);
        })
      )
      : null
  );
}

/**
 * Recognize a Wave-T9C constrained generic header element `(a Ord Show)`: a type-parameter symbol
 * followed by at least one trait-constraint name.
 */
export function xarTparamConstrainedP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xarProperListP(x))
          ? (
            symbolp(head(x))
              ? (
                (!(head(x) === null))
                  ? ((!(al_eq(head(x), true))) ? (pairp(tail(x)) ? xarAllSymsP(tail(x)) : null) : null)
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
 * Check whether a `def`/`def-`/`defun`/`defun-local` header is a symbol or a proper `(name tp1 ...)`
 * list whose parameters are bare symbols or Wave-T9C constrained groups.
 */
export function xarFnHdrP(hdr: unknown): unknown {
  return (
    symbolp(hdr)
      ? true
      : (
        pairp(hdr)
          ? (
            al_truthy(xarProperListP(hdr))
              ? (
                symbolp(head(hdr))
                  ? (
                    (!(head(hdr) === null))
                      ? ((!(al_eq(head(hdr), true))) ? xarT15FnHdrTailP(tail(hdr)) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
  );
}

/**
 * Build the `lowercased parameter -> constraint names` map of a generic header tail, the single
 * source every target renderer reads Wave-T9C bounds from.
 */
export function xarHdrConstraintsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    const cs = xarTparamEltConstraints(head(xs));
    return xarHdrConstraintsLoop(tail(xs), ((cs === null) ? acc : mapPut(acc, xarTparamEltName(head(xs)), cs)));
  } else {
    return acc;
  }
}

/** Constraint map of a `def` header (empty when the declaration constrains nothing). */
export function xarHdrConstraints(hdr: unknown): unknown {
  if ((pairp(hdr) && symbolp(head(hdr)))) {
    return xarHdrConstraintsLoop(xarT15HeaderParams(hdr), new Map());
  } else {
    return new Map();
  }
}

/**
 * Constraint-name lists aligned with a declaration's value type parameters, so bound rendering
 * walks parameters and bounds in lockstep.
 */
export function xarTparamBounds(tps: unknown, cmap: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    return xarTparamBounds(tail(tps), cmap, cons(al_map_get_or(cmap, head(tps), null), acc));
  }
}

/** True when at least one of a declaration's type parameters carries a Wave-T9C constraint. */
export function xarAnyBoundsP(bounds: unknown): boolean {
  if ((bounds === null)) {
    return null;
  } else if ((!(head(bounds) === null))) {
    return true;
  } else {
    return xarAnyBoundsP(tail(bounds));
  }
}

/** Split a function header (symbol or `(name tp1 ...)`) into `(values fn-sym raw-name tparams)`. */
export function xarSplitFnHdr(hdr: unknown): unknown {
  if ((pairp(hdr) && symbolp(head(hdr)))) {
    return [head(hdr), al_str(head(hdr)), xarTparamStrs(xarT15HeaderParams(hdr), null)];
  } else {
    return [hdr, (symbolp(hdr) ? al_str(hdr) : ""), null];
  }
}

/** Attach the active generic type-parameter set to an immutable symbol table copy for scoped type rendering. */
export function xarStblWithTpset(stbl: unknown, tpset: unknown): unknown {
  if ((tpset === null)) {
    return stbl;
  } else {
    return mapPut(((stbl === null) ? new Map() : stbl), "__cur_tpset", tpset);
  }
}

/** Check whether a string already appears in a string list. */
export function xarStrInListP(s: string, xs: XarStrlist): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), s)) {
    return true;
  } else {
    return xarStrInListP(s, tail(xs));
  }
}

/**
 * Index one parameter's constraints by canonical trait key, preserving every parameter that carries
 * the same trait in declaration order so multi-parameter Rust call sites can pick the matching bound.
 */
export function xarBoundsAddTraits(cs: unknown, tvname: string, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xarBoundsAddTraits(tail(cs), tvname, env, stbl, (() => {
      const k = xarResolveTraitKeyEnv(head(cs), env, stbl);
      const prev = al_map_get_or(acc, k, null);
      if (al_truthy(xarStrInListP(tvname, prev))) {
        return acc;
      } else {
        return mapPut(acc, k, xarAppendFast(prev, [tvname]));
      }
    })());
  }
}

/**
 * Walk a declaration's parameters and constraint lists in lockstep, building `trait-key -> rendered
 * parameter list`.
 */
export function xarStblBoundsMap(tps: unknown, bounds: unknown, tpset: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    const tv = al_map_get_or(tpset, head(tps), head(tps));
    const cs = ((bounds === null) ? null : head(bounds));
    return xarStblBoundsMap(tail(tps), ((bounds === null) ? null : tail(bounds)), tpset, env, stbl, ((cs === null) ? acc : xarBoundsAddTraits(cs, tv, env, stbl, acc)));
  }
}

/**
 * Attach the enclosing declaration's Wave-T9C bounds to a symbol-table copy, resolving each trait
 * name in `env` so Rust call sites qualify module-scoped trait methods as `A::m(..)` too.
 */
export function xarStblWithBoundsIn(stbl: unknown, env: unknown, tps: unknown, bounds: unknown, tpset: unknown): unknown {
  const m = xarStblBoundsMap(tps, bounds, tpset, env, stbl, new Map());
  if ((al_len(mapKeys(m)) === 0n)) {
    return stbl;
  } else {
    return mapPut(((stbl === null) ? new Map() : stbl), "__cur_bounds", m);
  }
}

/** Attach top-level Wave-T9C bounds to a symbol-table copy when no module scope is active. */
export function xarStblWithBounds(stbl: unknown, tps: unknown, bounds: unknown, tpset: unknown): unknown {
  return xarStblWithBoundsIn(stbl, null, tps, bounds, tpset);
}

/** All rendered type parameters in scope whose bound declares a trait method resolved in `env`, in declaration order. */
export function xarCurBoundTvsIn(raw: string, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    const bm = (stbl.get("__cur_bounds") ?? null);
    if ((bm === null)) {
      return null;
    } else {
      const [tl, _mlow] = xarMethodTraitIn(raw, env, stbl);
      if ((tl === null)) {
        return null;
      } else {
        return (bm.get(tl) ?? null);
      }
    }
  }
}

/** All rendered type parameters in scope whose bound declares a bare trait method, in declaration order. */
export function xarCurBoundTvs(mlow: string, stbl: unknown): unknown {
  return xarCurBoundTvsIn(mlow, null, stbl);
}

/** Unambiguous rendered type parameter whose bound declares a trait method resolved in `env`, or `nil`. */
export function xarCurBoundTvIn(raw: string, env: unknown, stbl: unknown): unknown {
  const tvs = xarCurBoundTvsIn(raw, env, stbl);
  if ((pairp(tvs) && (tail(tvs) === null))) {
    return head(tvs);
  } else {
    return null;
  }
}

/** Unambiguous rendered type parameter whose bound declares a bare trait method, or `nil`. */
export function xarCurBoundTv(mlow: string, stbl: unknown): unknown {
  return xarCurBoundTvIn(mlow, null, stbl);
}

/**
 * Record typed parameter raw type expressions into `acc`, clearing untyped names so shadowing stays
 * accurate when Rust resolves trait dispatch arguments.
 */
export function xarStblPutParamTysLoop(params: unknown, acc: unknown): unknown {
  if ((!pairp(params))) {
    return acc;
  } else if ((symbolp(head(params)) && al_equal(stringDowncase(al_str(head(params))), "&rest"))) {
    return xarStblPutParamTysLoop(tail(params), acc);
  } else {
    const [psym, hasTy, ty, _hp, _pr] = xarSplitTypedParam(head(params));
    const k = stringDowncase(al_str(psym));
    return xarStblPutParamTysLoop(tail(params), (al_truthy(hasTy) ? mapPut(acc, k, ty) : mapPut(acc, k, null)));
  }
}

/**
 * Attach the enclosing function's parameter type expressions to `stbl` for Rust trait-call dispatch
 * and non-Clone function-argument handling.
 */
export function xarStblWithParamTys(stbl: unknown, params: unknown): unknown {
  const prev = ((stbl === null) ? new Map() : al_map_get_or(stbl, "__cur_var_tys", new Map()));
  return mapPut(((stbl === null) ? new Map() : stbl), "__cur_var_tys", xarStblPutParamTysLoop(params, prev));
}

/** Check whether a raw Alien type expression is a `(fn ...)` / `(function ...)` type (ignoring `!`). */
export function xarTyIsFnP(ty: unknown): boolean {
  return (
    pairp(ty)
      ? (
        symbolp(head(ty))
          ? (() => {
            const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
            return xarStrEq2(hn, "fn", "function");
          })()
          : null
      )
      : null
  );
}

/**
 * Extract the compile-time length of a sized vector type (`(f64-vec N)`, `(vec T N)`, `(pvec T N)`),
 * or `-1` when the type is not length-indexed.
 */
export function xarTySizedLen(ty: unknown): bigint {
  if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    if (al_truthy(xarPrimVecHeadP(hn))) {
      return xarPrimVecLen(tail(ty));
    } else if ((al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
      return xarVecTailLen(tail(ty));
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/** Last element of a non-empty proper list, used to inspect the tail value of a `progn` expression. */
export function xarListLast(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((!pairp(tail(xs)))) {
    return head(xs);
  } else {
    return xarListLast(tail(xs));
  }
}

/**
 * Best-effort inference of a call argument's raw Alien type expression from literals, tracked
 * parameter/local types, container indexing, primitive ops, and simple conditionals.
 */
export function xarInferArgTy(arg: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else if (f64p(arg)) {
    return sym("f64");
  } else if (numberp(arg)) {
    return sym("i64");
  } else if (stringp(arg)) {
    return sym("str");
  } else if (al_eq(arg, true)) {
    return sym("bool");
  } else if ((symbolp(arg) && (!(arg === null)))) {
    const vt = (stbl.get("__cur_var_tys") ?? null);
    if ((vt === null)) {
      return null;
    } else {
      return (vt.get(stringDowncase(al_str(arg))) ?? null);
    }
  } else if ((pairp(arg) && symbolp(head(arg)))) {
    const hn = stringDowncase(al_str(head(arg)));
    const args = tail(arg);
    if (al_equal(hn, "__xar_t15_call")) {
      return nth(5n, head(tail(arg)));
    } else if (al_truthy(xarT18bDynFormP(hn))) {
      return xarT18bMarkerTy(arg);
    } else if ((al_equal(hn, "cdr") && pairp(args))) {
      return xarT15PairItemType(head(args), 1n, stbl);
    } else if (((al_equal(hn, "at") ||
        al_equal(hn, "vec-ref") ||
        al_equal(hn, "pvec-ref") ||
        al_equal(hn, "vec-get-or") ||
        al_equal(hn, "pvec-get-or") ||
        al_equal(hn, "car") ||
        al_equal(hn, "list-head-or")) &&
      pairp(args))) {
      const cty = xarInferArgTy(head(args), stbl);
      if ((pairp(cty) && symbolp(head(cty)) && pairp(tail(cty)))) {
        const [_isb, chn] = xarStripBang(stringDowncase(al_str(head(cty))));
        if (((al_equal(hn, "car") && al_equal(chn, "pair")) ||
          al_equal(chn, "vec") ||
          al_equal(chn, "pvec") ||
          al_equal(chn, "list"))) {
          return head(tail(cty));
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((al_equal(hn, "if") && pairp(args) && pairp(tail(args)))) {
      const t1 = xarInferArgTy(head(tail(args)), stbl);
      if ((!(t1 === null))) {
        return t1;
      } else if (pairp(tail(tail(args)))) {
        return xarInferArgTy(head(tail(tail(args))), stbl);
      } else {
        return null;
      }
    } else if ((al_equal(hn, "progn") && pairp(args))) {
      return xarInferArgTy(xarListLast(args), stbl);
    } else if ((al_equal(hn, "fx+") ||
      al_equal(hn, "fx-") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "fx/") ||
      al_equal(hn, "fxmod") ||
      al_equal(hn, "fxand") ||
      al_equal(hn, "fxor") ||
      al_equal(hn, "fxxor") ||
      al_equal(hn, "fxshl") ||
      al_equal(hn, "fxshr") ||
      al_equal(hn, "+") ||
      al_equal(hn, "-") ||
      al_equal(hn, "*") ||
      al_equal(hn, "/") ||
      al_equal(hn, "mod") ||
      al_equal(hn, "len") ||
      al_equal(hn, "str-len") ||
      al_equal(hn, "vec-len") ||
      al_equal(hn, "pvec-len") ||
      al_equal(hn, "int"))) {
      return sym("i64");
    } else if ((al_equal(hn, "f64+") ||
      al_equal(hn, "f64-") ||
      al_equal(hn, "f64*") ||
      al_equal(hn, "f64/") ||
      al_equal(hn, "f64-sqrt") ||
      al_equal(hn, "f64") ||
      al_equal(hn, "f64-fma") ||
      al_equal(hn, "f64-floor") ||
      al_equal(hn, "f64-ceil") ||
      al_equal(hn, "f64-trunc") ||
      al_equal(hn, "f32-fma") ||
      al_equal(hn, "f16-bits->f32"))) {
      return sym("f64");
    } else if (al_equal(hn, "f32->f16-bits")) {
      return sym("i64");
    } else if ((al_equal(hn, "cat") ||
      al_equal(hn, "str") ||
      al_equal(hn, "sub") ||
      al_equal(hn, "string-append") ||
      al_equal(hn, "substring"))) {
      return sym("str");
    } else if ((al_equal(hn, "not") ||
      al_equal(hn, "=") ||
      al_equal(hn, "<") ||
      al_equal(hn, ">") ||
      al_equal(hn, "<=") ||
      al_equal(hn, ">=") ||
      al_equal(hn, "fx=") ||
      al_equal(hn, "fx<") ||
      al_equal(hn, "fx>") ||
      al_equal(hn, "fx<=") ||
      al_equal(hn, "fx>=") ||
      al_equal(hn, "f64=") ||
      al_equal(hn, "f64<") ||
      al_equal(hn, "f64>") ||
      al_equal(hn, "equal") ||
      al_equal(hn, "eq") ||
      al_equal(hn, "null"))) {
      return sym("bool");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Select the exact scalar float helper in the target's naming convention, rejecting invalid arity. */
export function xarFpxHelper(hn: string, n: bigint, lang: string): string {
  const fma = xarStrEq2(hn, "f64-fma", "f32-fma");
  if ((!(n === (al_truthy(fma) ? 3n : 1n)))) {
    throw new Error((hn + ": expected " + (al_truthy(fma) ? "three operands" : "one operand")));
  } else if (al_equal(lang, "go")) {
    switch (hn) {
      case "f64-fma":
      {
        return "alF64Fma";
      }
      case "f32-fma":
      {
        return "alF32Fma";
      }
      case "f64-floor":
      {
        return "alF64Floor";
      }
      case "f64-ceil":
      {
        return "alF64Ceil";
      }
      case "f64-trunc":
      {
        return "alF64Trunc";
      }
      case "f16-bits->f32":
      {
        return "alF16Widen";
      }
      default:
      {
        return "alF16Narrow";
      }
    }
  } else {
    switch (hn) {
      case "f64-fma":
      {
        return "al_f64_fma";
      }
      case "f32-fma":
      {
        return "al_f32_fma";
      }
      case "f64-floor":
      {
        return "al_f64_floor";
      }
      case "f64-ceil":
      {
        return "al_f64_ceil";
      }
      case "f64-trunc":
      {
        return "al_f64_trunc";
      }
      case "f16-bits->f32":
      {
        return "al_f16_widen";
      }
      default:
      {
        return "al_f16_narrow";
      }
    }
  }
}

/** Keep the exact builtin dispatch separate from ordinary target name mangling. */
export function xarFpxBuiltinP(hn: string): boolean {
  return al_or(
    xarStrEq2(hn, "f64-fma", "f32-fma"),
    () => al_or(
      xarStrEq2(hn, "f16-bits->f32", "f32->f16-bits"),
      () => al_or(xarStrEq2(hn, "f64-floor", "f64-ceil"), () => al_equal(hn, "f64-trunc"))
    )
  );
}

/**
 * Update `__cur_var_tys` for parallel `let`/`par-let` bindings so local aliases propagate type
 * parameters and shadowed names never leak outer types.
 */
export function xarStblLetTysLoop(bnds: unknown, outerStbl: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return acc;
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const ity = (al_truthy(hasTy) ? ty : xarInferArgTy(rhs, outerStbl));
    return xarStblLetTysLoop(tail(bnds), outerStbl, mapPut(acc, stringDowncase(al_str(sym_2)), ity));
  }
}

/** Update `__cur_var_tys` sequentially for `let*` bindings. */
export function xarStblLetstarTysLoop(bnds: unknown, stbl: unknown): unknown {
  if ((!pairp(bnds))) {
    return stbl;
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const ity = (al_truthy(hasTy) ? ty : xarInferArgTy(rhs, stbl));
    const vt = al_map_get_or(stbl, "__cur_var_tys", new Map());
    const st2 = mapPut(stbl, "__cur_var_tys", mapPut(vt, stringDowncase(al_str(sym_2)), ity));
    return xarStblLetstarTysLoop(tail(bnds), st2);
  }
}

/**
 * Return an updated `stbl` carrying `let`/`par-let`/`let*` binding types when Rust trait bounds or
 * trait declarations are active, leaving `stbl` untouched otherwise.
 */
export function xarStblLetTys(stbl: unknown, bnds: unknown, isStar: boolean, lang: string): unknown {
  const st1 = (
    (al_equal(lang, "rust") &&
      (!(stbl === null)) &&
      (stbl.has("__cur_bounds") || stbl.has("__has_traits") || stbl.has("__xar_t18_rust_scope")))
      ? (
        al_truthy(isStar)
          ? xarStblLetstarTysLoop(bnds, stbl)
          : (() => {
            const vt = al_map_get_or(stbl, "__cur_var_tys", new Map());
            return mapPut(stbl, "__cur_var_tys", xarStblLetTysLoop(bnds, stbl, vt));
          })()
      )
      : stbl
  );
  if (al_equal(lang, "rust")) {
    return xarT21RustBorLetVars(st1, bnds, isStar);
  } else {
    return st1;
  }
}

/** Return an updated `stbl` recording lambda parameter types when Rust trait bounds or traits are active. */
export function xarStblLambdaTys(stbl: unknown, params: unknown, lang: string): unknown {
  const st1 = (
    (al_equal(lang, "rust") &&
      (!(stbl === null)) &&
      (stbl.has("__cur_bounds") || stbl.has("__has_traits")))
      ? xarStblWithParamTys(stbl, params)
      : stbl
  );
  if (al_equal(lang, "rust")) {
    return xarT21RustBorShadow(st1, params);
  } else {
    return st1;
  }
}

/**
 * Update `__cur_var_tys` for `mv-let`/`bind` binders: declared binder types win, then element types
 * inferred from a direct `(values ...)` (or single-value) producer, else `nil` to clear shadowed outer types.
 */
export function xarStblMvletTysLoop(vars: unknown, vals: unknown, outerStbl: unknown, acc: unknown): unknown {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const [sym_2, hasTy, ty] = xarSplitLetLhs(head(vars));
    const hasV = pairp(vals);
    const ity = (al_truthy(hasTy) ? ty : (al_truthy(hasV) ? xarInferArgTy(head(vals), outerStbl) : null));
    const acc2 = (
      (symbolp(sym_2) && (!(al_equal(al_str(sym_2), "_"))))
        ? mapPut(acc, stringDowncase(al_str(sym_2)), ity)
        : acc
    );
    return xarStblMvletTysLoop(tail(vars), (al_truthy(hasV) ? tail(vals) : null), outerStbl, acc2);
  }
}

/** Return an updated `stbl` recording `mv-let`/`bind` binder types when Rust trait bounds or traits are active. */
export function xarStblMvletTys(stbl: unknown, vars: unknown, prod: unknown, lang: string): unknown {
  const st1 = (
    (al_equal(lang, "rust") &&
      (!(stbl === null)) &&
      (stbl.has("__cur_bounds") || stbl.has("__has_traits")) &&
      al_truthy(xarProperListP(vars)))
      ? (() => {
        const vals = ((pairp(prod) && symbolp(head(prod)) && al_equal(stringDowncase(al_str(head(prod))), "values")) ? tail(prod) : ((pairp(vars) && (tail(vars) === null)) ? [prod] : null));
        const vt = al_map_get_or(stbl, "__cur_var_tys", new Map());
        return mapPut(stbl, "__cur_var_tys", xarStblMvletTysLoop(vars, vals, stbl, vt));
      })()
      : stbl
  );
  if ((al_equal(lang, "rust") && al_truthy(xarProperListP(vars)))) {
    return xarT21RustBorShadow(st1, vars);
  } else {
    return st1;
  }
}

/** Propagate struct/ADT field types into constructor sub-patterns and clear/retype shadowed match binders. */
export function xarStblPatTysFields(args: unknown, ftys: unknown, env: unknown, stbl: unknown, vt: unknown): unknown {
  if ((!pairp(args))) {
    return vt;
  } else {
    const ft = (pairp(ftys) ? head(ftys) : null);
    const frem = (pairp(ftys) ? tail(ftys) : null);
    return xarStblPatTysFields(tail(args), frem, env, stbl, xarStblPatTysLoop(head(args), ft, env, stbl, vt));
  }
}

/** Apply `xar-stbl-pat-tys-loop` across every branch of an `(or ...)` pattern. */
export function xarStblPatTysOr(alts: unknown, hint: unknown, env: unknown, stbl: unknown, vt: unknown): unknown {
  if ((!pairp(alts))) {
    return vt;
  } else {
    return xarStblPatTysOr(tail(alts), hint, env, stbl, xarStblPatTysLoop(head(alts), hint, env, stbl, vt));
  }
}

/**
 * Record every symbol bound by `pat` in `vt`, using `hint` or resolved struct/ADT field types so shadowed
 * names never retain an outer type-parameter binding inside match guards or bodies.
 */
export function xarStblPatTysLoop(pat: unknown, hint: unknown, env: unknown, stbl: unknown, vt: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return vt;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xarAdtZeroFieldInP(pat, env, stbl)))) {
      return vt;
    } else {
      return mapPut(vt, stringDowncase(nm), hint);
    }
  } else if ((!pairp(pat))) {
    return vt;
  } else if ((symbolp(head(pat)) &&
    (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))))) {
    return vt;
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      return xarStblPatTysOr(args, hint, env, stbl, vt);
    } else {
      const ftys = xarStblGetFieldTysIn(hn, env, stbl);
      return xarStblPatTysFields(args, ftys, env, stbl, vt);
    }
  } else {
    return vt;
  }
}

/** Clear the transient match-scrutinee type hint on `stbl` before descending into an inner arm or `recv-match`. */
export function xarStblClearMatchScrut(stbl: unknown): unknown {
  if (((!(stbl === null)) && stbl.has("__cur_match_scrut_ty"))) {
    return mapPut(stbl, "__cur_match_scrut_ty", null);
  } else {
    return stbl;
  }
}

/**
 * Return an updated `stbl` carrying pattern binder types for a `match`/`recv-match` arm and clearing
 * shadowed Rust borrow-variable markers from `__cur_bor_vars`.
 */
export function xarStblPatTys(stbl: unknown, pat: unknown, env: unknown, lang: string): unknown {
  const st1 = (
    (al_equal(lang, "rust") &&
      (!(stbl === null)) &&
      (stbl.has("__cur_bounds") || stbl.has("__has_traits")))
      ? (() => {
        const hint = (stbl.get("__cur_match_scrut_ty") ?? null);
        const __th_1 = al_map_get_or(stbl, "__cur_var_tys", new Map());
        const __th_2 = xarStblPatTysLoop(pat, hint, env, stbl, __th_1);
        const __th_3 = mapPut(stbl, "__cur_var_tys", __th_2);
        return xarStblClearMatchScrut(__th_3);
      })()
      : stbl
  );
  if (al_equal(lang, "rust")) {
    return xarT21RustBorShadow(st1, xarT21PatBinders(pat, null));
  } else {
    return st1;
  }
}

/** Collect all parameter indices of a trait method whose declared type is the trait's type variable. */
export function xarTraitDispatchIdxsLoop(params: unknown, tyvar: string, i: bigint, acc: unknown): unknown {
  if ((!pairp(params))) {
    return reverse(acc);
  } else {
    const [_ps, hasTy, ty] = xarSplitTypedItem(head(params));
    return xarTraitDispatchIdxsLoop(tail(params), tyvar, al_wrap((i + 1n)), (
      (al_truthy(hasTy) && symbolp(ty) && al_equal(stringDowncase(al_str(ty)), tyvar))
        ? cons(i, acc)
        : acc
    ));
  }
}

/** All parameter indices of trait method `mlow` declared with the trait's implementing type variable. */
export function xarTraitDispatchIdxs(mlow: string, tf: unknown): unknown {
  if ((tf === null)) {
    return [0n];
  } else {
    const [_tr, tyvar] = xarTraitHdr(tf);
    const decls = xarFilter(
      xarTraitMethods(tf),
      ((d) => {
        return al_equal(stringDowncase(al_str(head(d))), mlow);
      })
    );
    if (((decls === null) || al_equal(tyvar, ""))) {
      return null;
    } else {
      return xarTraitDispatchIdxsLoop(head(tail(head(decls))), tyvar, 0n, null);
    }
  }
}

/** Resolve an inferred raw type expression to a matching rendered type parameter in `tvs`, or `nil`. */
export function xarTyMatchBoundTv(aty: unknown, tpset: unknown, tvs: XarStrlist): unknown {
  if ((symbolp(aty) && (!(tpset === null)))) {
    const [_isb, nm] = xarStripBang(stringDowncase(al_str(aty)));
    const tv = (tpset.get(nm) ?? null);
    if ((stringp(tv) && al_truthy(xarStrInListP(tv, tvs)))) {
      return tv;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Pick the qualifying Rust type parameter by checking the trait method's dispatch argument indices. */
export function xarRustPickTvFromIdxs(idxs: unknown, args: unknown, nargs: bigint, tpset: unknown, tvs: XarStrlist, stbl: unknown): unknown {
  if ((idxs === null)) {
    return null;
  } else {
    const idx = head(idxs);
    if (((idx >= 0n) && (idx < nargs))) {
      const hit = xarTyMatchBoundTv(xarInferArgTy(nth(idx, args), stbl), tpset, tvs);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xarRustPickTvFromIdxs(tail(idxs), args, nargs, tpset, tvs, stbl);
      }
    } else {
      return xarRustPickTvFromIdxs(tail(idxs), args, nargs, tpset, tvs, stbl);
    }
  }
}

/** Fallback scan across all call arguments when no trait dispatch index matched. */
export function xarRustPickTvFromArgs(args: unknown, tpset: unknown, tvs: XarStrlist, stbl: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const hit = xarTyMatchBoundTv(xarInferArgTy(head(args), stbl), tpset, tvs);
    if ((!(hit === null))) {
      return hit;
    } else {
      return xarRustPickTvFromArgs(tail(args), tpset, tvs, stbl);
    }
  }
}

/** True when a call argument is a concrete literal or carries a known non-type-parameter type. */
export function xarRustArgIsConcreteP(arg: unknown, tpset: unknown, stbl: unknown): boolean {
  if ((numberp(arg) || f64p(arg) || stringp(arg) || (arg === null) || al_eq(arg, true))) {
    return true;
  } else {
    const aty = xarInferArgTy(arg, stbl);
    if ((aty === null)) {
      return null;
    } else if (symbolp(aty)) {
      const [_isb, nm] = xarStripBang(stringDowncase(al_str(aty)));
      return (al_bool((tpset === null)) || al_bool((!tpset.has(nm))));
    } else {
      return true;
    }
  }
}

/** True when any trait-dispatch argument at indices `idxs` is concrete rather than a type parameter. */
export function xarRustAnyIdxConcreteP(idxs: unknown, args: unknown, nargs: bigint, tpset: unknown, stbl: unknown): boolean {
  if ((idxs === null)) {
    return null;
  } else {
    const idx = head(idxs);
    if (((idx >= 0n) && (idx < nargs) && al_truthy(xarRustArgIsConcreteP(nth(idx, args), tpset, stbl)))) {
      return true;
    } else {
      return xarRustAnyIdxConcreteP(tail(idxs), args, nargs, tpset, stbl);
    }
  }
}

/**
 * Pick the Rust type parameter (`A`, `B`, ...) that qualifies a trait-method call site resolved in `env`
 * from its actual dispatch arguments, or `nil` when the call should stay unqualified.
 */
export function xarRustCallBoundTvIn(raw: string, args: unknown, env: unknown, stbl: unknown): unknown {
  const tvs = xarCurBoundTvsIn(raw, env, stbl);
  if ((tvs === null)) {
    return null;
  } else {
    const [tl, mlow] = xarMethodTraitIn(raw, env, stbl);
    const tpset = xarEffTpset(null, stbl);
    const tf = ((tl === null) ? null : xarTraitFormOf(tl, stbl));
    const idxs = xarTraitDispatchIdxs(mlow, tf);
    const nargs = xarProperListLen(args);
    const hit = xarRustPickTvFromIdxs(idxs, args, nargs, tpset, tvs, stbl);
    if ((!(hit === null))) {
      return hit;
    } else if ((tail(tvs) === null)) {
      if (al_truthy(xarRustAnyIdxConcreteP(idxs, args, nargs, tpset, stbl))) {
        return null;
      } else {
        return head(tvs);
      }
    } else {
      return xarRustPickTvFromArgs(args, tpset, tvs, stbl);
    }
  }
}

/** Pick the Rust type parameter qualifying a bare trait-method call site without module context. */
export function xarRustCallBoundTv(raw: string, args: unknown, stbl: unknown): unknown {
  return xarRustCallBoundTvIn(raw, args, null, stbl);
}

/**
 * Prepare arguments for a Rust bound-qualified trait call: borrow `(fn ...)`-typed identifiers with
 * `&` (since `impl Fn` is not `Clone` and `&F` implements `Fn`), and `.clone()` other identifiers.
 */
export function xarRustCloneBoundArgsTyped(rawArgs: unknown, vals: unknown, stbl: unknown, acc: XarStrlist): XarStrlist {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const v = head(vals);
    const hasRaw = pairp(rawArgs);
    const r = (al_truthy(hasRaw) ? head(rawArgs) : null);
    const rrem = (al_truthy(hasRaw) ? tail(rawArgs) : null);
    const out = (
      al_truthy(xarIdentLikeP(v))
        ? (
          (al_truthy(hasRaw) && al_truthy(xarTyIsFnP(xarInferArgTy(r, stbl))))
            ? ("&" + v)
            : (v + ".clone()")
        )
        : v
    );
    return xarRustCloneBoundArgsTyped(rrem, tail(vals), stbl, cons(out, acc));
  }
}

/**
 * Convert concrete `str` arguments to owned `String` (`.to_string()`) on unqualified Rust trait-method
 * forwarder calls, matching `impl Trait for String` when Alien string literals or locals render as `&str`.
 */
export function xarRustCoerceTraitStrArgs(rawArgs: unknown, vals: unknown, stbl: unknown, acc: XarStrlist): XarStrlist {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const v = head(vals);
    const hasRaw = pairp(rawArgs);
    const r = (al_truthy(hasRaw) ? head(rawArgs) : null);
    const rrem = (al_truthy(hasRaw) ? tail(rawArgs) : null);
    const out = (
      (al_truthy(hasRaw) && al_eq(xarInferArgTy(r, stbl), sym("str")))
        ? (xarWrapRecv(v) + ".to_string()")
        : v
    );
    return xarRustCoerceTraitStrArgs(rrem, tail(vals), stbl, cons(out, acc));
  }
}

/**
 * Attach the enclosing function's declared `!e` effect-variable set to an immutable symbol table copy, so a type
 * application on an imported or otherwise unresolved constructor (`(ExtRouter !e)`) still erases its effect
 * argument instead of leaking an undeclared target type parameter.
 */
export function xarStblWithEvset(stbl: unknown, evset: unknown): unknown {
  if ((evset === null)) {
    return stbl;
  } else {
    return mapPut(((stbl === null) ? new Map() : stbl), "__cur_evset", evset);
  }
}

/** Attach the enclosing declaration's value type-parameter set and `!e` effect-variable set to `stbl`. */
export function xarStblWithHdrParams(stbl: unknown, tpset: unknown, tparams: unknown): unknown {
  const [_vtps, evars] = xarPartitionTparams(tparams);
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  return xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset);
}

/** Resolve the enclosing function's effect-variable set from the symbol table's scoped slot. */
export function xarCurEvset(stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    return (stbl.get("__cur_evset") ?? null);
  }
}

/** Resolve the active generic type-parameter set from an explicit argument or the symbol table's scoped slot. */
export function xarEffTpset(tpset: unknown, stbl: unknown): unknown {
  if ((!(tpset === null))) {
    return tpset;
  } else if ((stbl === null)) {
    return null;
  } else {
    return (stbl.get("__cur_tpset") ?? null);
  }
}

/** Mark a symbol-table copy so Rust `(fn ...)` types inside aliases, structs, ADTs, containers, or nested fn types emit `Box<dyn Fn(...) -> R>`. */
export function xarStblRustDyn(stbl: unknown, lang: unknown): unknown {
  if (al_equal(lang, "rust")) {
    return mapPut(((stbl === null) ? new Map() : stbl), "__rust_dyn_fn", true);
  } else {
    return stbl;
  }
}

/** Find the first unused numeric suffix (`Base2`, `Base3`, ...) for disambiguating colliding generic type parameters. */
export function xarTparamFresh(base: string, k: bigint, taken: XarStrset): string {
  const cand = (base + al_str(k));
  if (taken.has(cand)) {
    return xarTparamFresh(base, al_wrap((k + 1n)), taken);
  } else {
    return cand;
  }
}

/** Disambiguate generic type parameters per declaration into distinct PascalCase identifiers and a `raw-low -> rendered` lookup map. */
export function xarDisambigTparamsLoop(tps: unknown, kw: unknown, isGo: unknown, taken: unknown, accVs: unknown, tpmap: unknown): unknown {
  if ((tps === null)) {
    return [reverse(accVs), tpmap];
  } else {
    const tp = head(tps);
    const base = (al_truthy(isGo) ? xarGoPascalIdent(tp, kw) : xarPascalIdent(tp, kw));
    const chosen = (taken.has(base) ? xarTparamFresh(base, 2n, taken) : base);
    const ntaken = mapPut(taken, chosen, true);
    const ntpmap = (tpmap.has(tp) ? tpmap : mapPut(tpmap, tp, chosen));
    return xarDisambigTparamsLoop(tail(tps), kw, isGo, ntaken, cons(chosen, accVs), ntpmap);
  }
}

/** Return true if a lowercased generic header parameter is a `!`-prefixed effect variable (e.g. `!e`). */
export function xarEffVarStrP(s: string): boolean {
  return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
}

/** Tail-recursively partition generic header parameters into value type parameters and `!`-prefixed effect variables. */
export function xarPartitionTparamsLoop(tps: unknown, accT: unknown, accE: unknown): unknown {
  if ((tps === null)) {
    return [reverse(accT), reverse(accE)];
  } else {
    const tp = head(tps);
    if (al_truthy(xarEffVarStrP(tp))) {
      return xarPartitionTparamsLoop(tail(tps), accT, cons(tp, accE));
    } else {
      return xarPartitionTparamsLoop(tail(tps), cons(tp, accT), accE);
    }
  }
}

/** Split a generic header parameter list into `(values value-tparams effect-vars)` preserving declaration order. */
export function xarPartitionTparams(tps: unknown): unknown {
  return xarPartitionTparamsLoop(tps, null, null);
}

/** Value (non-effect) parameters of a declared type header, the arity a target type application carries. */
export function xarValueTparams(tps: unknown): unknown {
  const [vtps, _evs] = xarPartitionTparams(tps);
  return vtps;
}

/**
 * Recognize a `(trait (Ord a) (m (params) -> R) ...)` declaration, the Wave-T9C trait form whose
 * header names the trait and its single implementing type variable.
 */
export function xarTraitFormP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            al_equal(al_str(head(f)), "trait")
              ? (
                (xarProperListLen(f) >= 2n)
                  ? (
                    symbolp(head(tail(f)))
                      ? true
                      : (
                        pairp(head(tail(f)))
                          ? (al_truthy(xarProperListP(head(tail(f)))) ? symbolp(head(head(tail(f)))) : null)
                          : null
                      )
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
 * Split a trait header into `(values raw-name tyvar-low)`, where the type variable is `""` for the
 * bare `(trait Name ...)` spelling.
 */
export function xarTraitHdr(f: unknown): unknown {
  const h = head(tail(f));
  if (symbolp(h)) {
    return [al_str(h), ""];
  } else {
    return [al_str(head(h)), (pairp(tail(h)) ? stringDowncase(al_str(head(tail(h)))) : "")];
  }
}

/**
 * Recognize a Wave-T11 default method `(def m (params) [-> R] body...)` inside a trait body (also
 * spelled `def-`, `defun` or `defun-local`), the shape whose body every impl omitting `m` reaches;
 * a header with no body after its `-> R` marker is a declaration, not a default.
 */
export function xarTraitDefaultDefP(d: unknown): boolean {
  return (
    pairp(d)
      ? (
        symbolp(head(d))
          ? (
            al_truthy(al_or(
              xarStrEq2(al_str(head(d)), "def", "def-"),
              () => xarStrEq2(al_str(head(d)), "defun", "defun-local")
            ))
              ? (
                al_truthy(xarProperListP(d))
                  ? (
                    (xarProperListLen(d) >= 4n)
                      ? (
                        symbolp(head(tail(d)))
                          ? (
                            al_truthy(xarProperListP(head(tail(tail(d)))))
                              ? (() => {
                                const rest = tail(tail(tail(d)));
                                if ((symbolp(head(rest)) && al_truthy(xarStrEq2(al_str(head(rest)), "->", "|->|")))) {
                                  return al_bool((xarProperListLen(rest) >= 3n));
                                } else {
                                  return true;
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

/**
 * Recognize a bodyless `(def m (params) -> R)` inside a trait: a required method declaration spelled
 * with a definition head, never a default.
 */
export function xarTraitBodylessDefP(d: unknown): boolean {
  return (
    pairp(d)
      ? (
        symbolp(head(d))
          ? (
            al_truthy(al_or(
              xarStrEq2(al_str(head(d)), "def", "def-"),
              () => xarStrEq2(al_str(head(d)), "defun", "defun-local")
            ))
              ? (
                al_truthy(xarProperListP(d))
                  ? (
                    (xarProperListLen(d) >= 3n)
                      ? (
                        symbolp(head(tail(d)))
                          ? (
                            al_truthy(xarProperListP(head(tail(tail(d)))))
                              ? al_bool((!al_truthy(xarTraitDefaultDefP(d))))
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

/** Recognize the `:super` keyword that introduces a trait's supertrait header or header list. */
// local
function xarSuperKwP(x: unknown): boolean {
  return (symbolp(x) && al_equal(stringDowncase(al_str(x)), ":super"));
}

/** Recognize a renderer-internal `(:alien-... ...)` marker entry, which is never a trait method. */
export function xarT11MarkerP(d: unknown): boolean {
  return (
    pairp(d)
      ? (
        symbolp(head(d))
          ? (() => {
            const s = al_str(head(d));
            return (al_bool((al_len(s) > 7n)) && al_equal(al_sub(s, 0n, 7n), ":alien-"));
          })()
          : null
      )
      : null
  );
}

/**
 * Declaration-shaped view `(m (params) -> R)` of a default method, so signature consumers treat
 * defaulted and required methods alike.
 */
export function xarDefaultAsDecl(d: unknown): unknown {
  const rest = tail(tail(tail(d)));
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    al_truthy(xarStrEq2(al_str(head(rest)), "->", "|->|")) &&
    pairp(tail(rest)))) {
    return [head(tail(d)), head(tail(tail(d))), head(rest), head(tail(rest))];
  } else {
    return [head(tail(d)), head(tail(tail(d)))];
  }
}

/**
 * Walk a trait body collecting method headers: skip `:super` and its operand and internal markers,
 * turn default definitions into declaration headers, and drop malformed entries.
 */
// local
function xarTraitItemsLoop(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if (al_truthy(xarSuperKwP(head(xs)))) {
    return xarTraitItemsLoop((pairp(tail(xs)) ? tail(tail(xs)) : null), acc);
  } else if (al_truthy(xarTraitDefaultDefP(head(xs)))) {
    return xarTraitItemsLoop(tail(xs), cons(xarDefaultAsDecl(head(xs)), acc));
  } else if ((al_truthy(xarT11MarkerP(head(xs))) || al_truthy(xarT15AssocP(head(xs))))) {
    return xarTraitItemsLoop(tail(xs), acc);
  } else if (al_truthy(xarTraitBodylessDefP(head(xs)))) {
    return xarTraitItemsLoop(tail(xs), cons(xarDefaultAsDecl(head(xs)), acc));
  } else {
    const d = head(xs);
    return xarTraitItemsLoop(tail(xs), (
      (pairp(d) &&
        symbolp(head(d)) &&
        al_truthy(xarProperListP(d)) &&
        (xarProperListLen(d) >= 2n) &&
        (!(al_truthy(xarStrEq2(al_str(head(d)), "def", "def-")))) &&
        (!(al_truthy(xarStrEq2(al_str(head(d)), "defun", "defun-local")))))
        ? cons(d, acc)
        : acc
    ));
  }
}

/** Method declaration headers of a trait (required and defaulted alike), in source order. */
export function xarTraitMethods(f: unknown): unknown {
  return xarTraitItemsLoop(tail(tail(f)), null);
}

/** Default method definitions of a trait (`(def m ...)` entries with real bodies), in source order. */
export function xarTraitDefaults(f: unknown): unknown {
  return xarFilter(
    tail(tail(f)),
    ((d) => {
      return xarTraitDefaultDefP(d);
    })
  );
}

/** Lowercased names of a trait's default methods. */
export function xarTraitDefaultLows(f: unknown): unknown {
  return xarMapList(
    xarTraitDefaults(f),
    ((d) => {
      return stringDowncase(al_str(head(tail(d))));
    })
  );
}

/** Find the operand following `:super` in a trait body, or `nil` when the trait has no supertraits. */
// local
function xarTraitSuperArg(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((al_truthy(xarSuperKwP(head(xs))) && pairp(tail(xs)))) {
    return head(tail(xs));
  } else {
    return xarTraitSuperArg(tail(xs));
  }
}

/**
 * Supertrait headers of a trait: `:super (Eq a)` yields one header and `:super ((Eq a) (Show a))`
 * a list of them; anything else yields none.
 */
export function xarTraitSupers(f: unknown): unknown {
  const x = xarTraitSuperArg(tail(tail(f)));
  if ((pairp(x) && symbolp(head(x)))) {
    return [x];
  } else if ((pairp(x) &&
    al_truthy(xarProperListP(x)) &&
    al_truthy(xarAllP(
      x,
      ((h) => {
        return (pairp(h) && symbolp(head(h)));
      })
    )))) {
    return x;
  } else {
    return null;
  }
}

/** Raw supertrait names of a trait (`Eq`, `Show`), the spellings bounds and extends clauses use. */
export function xarTraitSuperRaws(f: unknown): unknown {
  return xarMapList(
    xarTraitSupers(f),
    ((h) => {
      return al_str(head(h));
    })
  );
}

/**
 * Transitive supertrait closure of a trait, breadth first and deduplicated, resolving each
 * supertrait through `lookup` (a `tlow -> trait-form` function); a cycle cannot loop.
 */
export function xarTraitSuperClosure(f: unknown, lookup: unknown): unknown {
  return xarSuperClosureLoop(xarTraitSuperRaws(f), lookup, new Map(), null);
}

/** Worklist step of `xar-trait-super-closure`. */
// local
function xarSuperClosureLoop(todo: unknown, lookup: unknown, seen: unknown, acc: unknown): unknown {
  if ((todo === null)) {
    return reverse(acc);
  } else if (seen.has(stringDowncase(head(todo)))) {
    return xarSuperClosureLoop(tail(todo), lookup, seen, acc);
  } else {
    const r = head(todo);
    const tf = lookup(stringDowncase(r));
    const more = ((tf === null) ? null : xarTraitSuperRaws(tf));
    return xarSuperClosureLoop(xarAppendFast(tail(todo), more), lookup, mapPut(seen, stringDowncase(r), true), cons(r, acc));
  }
}

/**
 * Drop the `&rest` marker from a parameter list, keeping the typed tail parameter itself, so trait
 * signatures and generated forwarders never declare a phantom parameter for the marker.
 */
export function xarStripRestMarker(params: unknown, acc: unknown): unknown {
  if ((!pairp(params))) {
    return reverse(acc);
  } else if ((symbolp(head(params)) && al_equal(stringDowncase(al_str(head(params))), "&rest"))) {
    return xarStripRestMarker(tail(params), acc);
  } else {
    return xarStripRestMarker(tail(params), cons(head(params), acc));
  }
}

/**
 * Split a trait method header into `(values raw-name params has-ret ret-expr)`, reading the `-> R`
 * marker the declaration shares with `def`.
 */
export function xarTraitMethodParts(d: unknown): unknown {
  const raw = al_str(head(d));
  const params = xarStripRestMarker(head(tail(d)), null);
  const rest = tail(tail(d));
  const hasRet = (
    pairp(rest)
      ? (
        symbolp(head(rest))
          ? (al_truthy(xarStrEq2(al_str(head(rest)), "->", "|->|")) ? pairp(tail(rest)) : null)
          : null
      )
      : null
  );
  return [raw, params, hasRet, (al_truthy(hasRet) ? head(tail(rest)) : null)];
}

/**
 * Recognize an `(impl (Ord i64) (def m ...) ...)` declaration (Wave-T9C) or its parameterized
 * Wave-T11 form `(impl ((a Ord)) (Ord (list a)) ...)` binding one trait to a generic type.
 */
export function xarImplFormP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            al_equal(al_str(head(f)), "impl")
              ? (
                (xarProperListLen(f) >= 2n)
                  ? (
                    pairp(head(tail(f)))
                      ? (
                        al_truthy(xarProperListP(head(tail(f))))
                          ? (
                            al_truthy(xarT15ParamImplP(f))
                              ? (al_truthy(xarImplConsShapeP(head(tail(f)))) ? pairp(tail(nth(2n, f))) : null)
                              : (symbolp(head(head(tail(f)))) && pairp(tail(head(tail(f)))))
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

/** Recognize the Wave-T11 constraint list `((a Ord) (b))` or Wave-T18B `(s !e :where ...)` that opens a parameterized impl. */
export function xarImplConsShapeP(x: unknown): boolean {
  return xarT18bImplConsShapeP(x);
}

/** True for a parameterized impl `(impl ((a Ord)) (Ord (list a)) ...)`. */
export function xarImplParamP(f: unknown): boolean {
  return xarT15ParamImplP(f);
}

/** Header `(Trait Type)` of an impl, skipping the constraint list of a parameterized impl. */
// local
function xarImplHdrForm(f: unknown): unknown {
  if (al_truthy(xarImplParamP(f))) {
    return head(tail(tail(f)));
  } else {
    return head(tail(f));
  }
}

/** Constraint list `((a Ord) ...)` of a parameterized impl, or `nil` for a concrete one. */
export function xarImplCons(f: unknown): unknown {
  return xarT18bImplParams(f);
}

/** Split an impl header into `(values trait-raw type-expr)`. */
export function xarImplHdr(f: unknown): unknown {
  const h = xarImplHdrForm(f);
  return [al_str(head(h)), head(tail(h))];
}

/** Member `def` forms of an impl, ignoring anything that is not a well-formed definition. */
export function xarImplMembers(f: unknown): unknown {
  return xarFilter(
    (al_truthy(xarImplParamP(f)) ? tail(tail(tail(f))) : tail(tail(f))),
    ((d) => {
      return (
        pairp(d)
          ? (
            symbolp(head(d))
              ? (
                al_truthy(al_or(
                  xarStrEq2(al_str(head(d)), "def", "def-"),
                  () => xarStrEq2(al_str(head(d)), "defun", "defun-local")
                ))
                  ? ((xarProperListLen(d) >= 3n) ? xarFnHdrP(head(tail(d))) : null)
                  : null
              )
              : null
          )
          : null
      );
    })
  );
}

/**
 * Flatten a type expression into a lowercase dashed label resolved in `env`/`stbl`, qualifying
 * any inline-module type with its owning module (`Pt` inside `module m` -> `"m-pt"`, `geo/Color`
 * -> `"geo-color"`) so impl-record labels never collide across modules defining same-named types.
 */
export function xarTyExprLabelIn(ty: unknown, env: unknown, stbl: unknown): string {
  if (symbolp(ty)) {
    const raw = al_str(ty);
    if (((env === null) || (stbl === null))) {
      return stringDowncase(raw);
    } else {
      const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
      if ((tmod === null)) {
        return stringDowncase(raw);
      } else {
        return (xarSlashToDash(tmod) + "-" + stringDowncase(mem));
      }
    }
  } else if ((ty === null)) {
    return "nil";
  } else if (pairp(ty)) {
    return stringJoin(
      xarMapList(
        ty,
        ((x) => {
          return xarTyExprLabelIn(x, env, stbl);
        })
      ),
      "-"
    );
  } else {
    return stringDowncase(al_str(ty));
  }
}

/**
 * Flatten a type expression into a lowercase dashed label (`i64`, `point`, `list-i64`) used to build
 * per-impl function and type names that stay injective across impls of one trait.
 */
export function xarTyExprLabel(ty: unknown): string {
  if (symbolp(ty)) {
    return stringDowncase(al_str(ty));
  } else if ((ty === null)) {
    return "nil";
  } else if (pairp(ty)) {
    return stringJoin(
      xarMapList(
        ty,
        ((x) => {
          return xarTyExprLabel(x);
        })
      ),
      "-"
    );
  } else {
    return stringDowncase(al_str(ty));
  }
}

/**
 * Map a label's bytes to identifier-safe characters, turning separators into `_` so impl labels are
 * legal names in every target.
 */
export function xarLabelIdentLoop(s: string, i: bigint, n: bigint, acc: XarStrlist): string {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    return xarLabelIdentLoop(s, al_wrap((i + 1n)), n, cons(
      (
        (((c >= 48n) && (c <= 57n)) || ((c >= 65n) && (c <= 90n)) || ((c >= 97n) && (c <= 122n)))
          ? al_sub(s, i, al_wrap((i + 1n)))
          : "_"
      ),
      acc
    ));
  }
}

/** Identifier-safe spelling of a label built from a type expression. */
export function xarLabelIdent(s: string): string {
  return xarLabelIdentLoop(s, 0n, al_len(s), null);
}

/** Module prefix of a canonical slash-qualified key (`"m/ord"` -> `"m"`), or `nil` for a bare key. */
export function xarKeyMod(k: string): unknown {
  const n = al_len(k);
  const sl = xarLastSlashLoop(k, 0n, n, -1n);
  if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
    return al_sub(k, 0n, sl);
  } else {
    return null;
  }
}

/** Unqualified base segment of a canonical key (`"m/ord"` -> `"ord"`, `"ord"` -> `"ord"`). */
export function xarKeyBase(k: string): string {
  const n = al_len(k);
  const sl = xarLastSlashLoop(k, 0n, n, -1n);
  if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
    return al_sub(k, al_wrap((sl + 1n)), n);
  } else {
    return k;
  }
}

/** Replace `/` bytes with `-` in a canonical trait key so cross-module impl helper names stay bare identifiers. */
export function xarSlashToDashLoop(s: string, i: bigint, n: bigint, acc: XarStrlist): string {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarSlashToDashLoop(s, al_wrap((i + 1n)), n, cons(((al_at(s, i) === 47n) ? "-" : al_sub(s, i, al_wrap((i + 1n)))), acc));
  }
}

/** Dash-separated spelling of a canonical trait key (`"m/ord"` -> `"m-ord"`). */
export function xarSlashToDash(s: string): string {
  return xarSlashToDashLoop(s, 0n, al_len(s), null);
}

/**
 * Dashed base name of one impl (`ord-i64` in its declaring module, `m-ord-box` for cross-module impls),
 * the stem every target derives its impl function names from.
 */
export function xarImplBaseRawIn(tkey: string, implMod: unknown, ty: unknown): string {
  const tmod = xarKeyMod(tkey);
  const tbase = xarKeyBase(tkey);
  const tstem = (((tmod === null) || al_equal(tmod, implMod)) ? tbase : xarSlashToDash(tkey));
  return (tstem + "-" + xarTyExprLabel(ty));
}

/** Dashed base name of one impl without module context (`ord-i64`). */
export function xarImplBaseRaw(traitRaw: unknown, ty: unknown): string {
  return (stringDowncase(traitRaw) + "-" + xarTyExprLabel(ty));
}

/**
 * Rewrite one impl member into a uniquely named top-level `def` (`cmp` -> `ord-i64-cmp`) so the
 * ordinary function renderers emit its body and targets without overloading keep distinct names.
 * A parameterized impl's constraints become the member's constrained generic header.
 */
export function xarImplMemberRename(base: unknown, d: unknown, cs: unknown): unknown {
  const hdr = head(tail(d));
  const mraw = (symbolp(hdr) ? al_str(hdr) : al_str(head(hdr)));
  const nsym = stringToSymbol((base + "-" + stringDowncase(mraw)));
  const own = (symbolp(hdr) ? null : tail(hdr));
  const tps = xarAppendFast(cs, own);
  const nhdr = ((tps === null) ? nsym : cons(nsym, tps));
  return cons(head(d), cons(nhdr, tail(tail(d))));
}

/**
 * Give an impl member the impl's constrained generic header while keeping its source name, the shape
 * overloading targets (C++20) and Rust impl items render a parameterized impl member from.
 */
export function xarImplMemberGeneric(d: unknown, cs: unknown): unknown {
  if ((cs === null)) {
    return d;
  } else {
    const hdr = head(tail(d));
    const own = (symbolp(hdr) ? null : tail(hdr));
    const nm = (symbolp(hdr) ? hdr : head(hdr));
    return cons(head(d), cons(cons(nm, xarAppendFast(cs, own)), tail(tail(d))));
  }
}

/** Method name of an impl member as written in the source. */
export function xarImplMemberName(d: unknown): string {
  const hdr = head(tail(d));
  if (symbolp(hdr)) {
    return al_str(hdr);
  } else {
    return al_str(head(hdr));
  }
}

/** All renamed member definitions of an impl using canonical trait key `tkey` and enclosing module `impl-mod`. */
export function xarImplRenamedMembersIn(f: unknown, tkey: string, implMod: unknown): unknown {
  const [_traw, ty] = xarImplHdr(f);
  const base = xarImplBaseRawIn(tkey, implMod, ty);
  const cs = xarImplCons(f);
  return xarMapList(
    xarImplMembers(f),
    ((d) => {
      return xarImplMemberRename(base, d, cs);
    })
  );
}

/** All renamed member definitions of an impl without module context. */
export function xarImplRenamedMembers(f: unknown): unknown {
  const [traw, ty] = xarImplHdr(f);
  const base = xarImplBaseRaw(traw, ty);
  return xarMapList(
    xarImplMembers(f),
    ((d) => {
      return xarImplMemberRename(base, d, xarImplCons(f));
    })
  );
}

/**
 * Parameter symbols of a definition's parameter list, the argument names a synthesized forwarder
 * passes straight through.
 */
export function xarParamSyms(params: unknown, acc: unknown): unknown {
  if ((!pairp(params))) {
    return reverse(acc);
  } else {
    const [psym, _ht, _ty] = xarSplitTypedItem(head(params));
    return xarParamSyms(tail(params), cons(psym, acc));
  }
}

/**
 * Build the synthesized `(def cmp (params) -> R (ord-i64-cmp x y))` forwarder for one trait method
 * with a single impl record, qualifying the callee with the impl's module when it differs from the trait's module.
 */
export function xarMakeForwarderDefIn(mlow: string, tkey: string, rec: unknown): unknown {
  const impl = xarImplRecForm(rec);
  const imod = xarImplRecMod(rec);
  const tmod = xarKeyMod(tkey);
  const [_traw, ty] = xarImplHdr(impl);
  const d = head(xarFilter(
    xarImplMembers(impl),
    ((m) => {
      return al_equal(stringDowncase(xarImplMemberName(m)), mlow);
    })
  ));
  const fnBase = (xarImplBaseRawIn(tkey, imod, ty) + "-" + mlow);
  const fn = stringToSymbol((((!(imod === null)) && (!(al_equal(imod, tmod)))) ? (imod + "/" + fnBase) : fnBase));
  const [params, hasRet, ret] = xarDefSigParts(d);
  const call = cons(fn, xarParamSyms(params, null));
  if (al_truthy(hasRet)) {
    return [sym("def"), stringToSymbol(mlow), params, stringToSymbol("->"), ret, call];
  } else {
    return [sym("def"), stringToSymbol(mlow), params, call];
  }
}

/** Build a synthesized forwarder definition for a bare impl form without module context. */
export function xarMakeForwarderDef(mlow: string, impl: unknown): unknown {
  return xarMakeForwarderDefIn(mlow, (() => {
    const [traw, _ty] = xarImplHdr(impl);
    return stringDowncase(traw);
  })(), [impl, null, new Map(), new Map()]);
}

/**
 * Collect one synthesized forwarder per trait method that exactly one impl provides and that the
 * trait owns in its module.
 */
export function xarTraitFwdDefsLoop(mlows: unknown, tkey: unknown, recs: unknown, stbl: unknown, acc: unknown): unknown {
  if ((mlows === null)) {
    return reverse(acc);
  } else {
    const mlow = head(mlows);
    const defs = xarFilter(
      recs,
      ((r) => {
        return xarImplHasMemberP(xarImplRecForm(r), mlow);
      })
    );
    return xarTraitFwdDefsLoop(tail(mlows), tkey, recs, stbl, (
      ((defs === null) ||
        (!(tail(defs) === null)) ||
        (!(al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl)))))
        ? acc
        : cons(xarMakeForwarderDefIn(mlow, tkey, head(defs)), acc)
    ));
  }
}

/** Synthesized monomorphic forwarder definitions of a trait. */
export function xarTraitForwarderDefs(tkey: string, stbl: unknown): unknown {
  const tf = xarTraitFormOf(tkey, stbl);
  const recs = xarTraitImplRecs(tkey, stbl);
  return xarTraitFwdDefsLoop(xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)), tkey, recs, stbl, null);
}

/**
 * Collect one synthesized definition per trait method that several impls provide, so the name and
 * arity of a dispatching forwarder are registered even where its clauses are emitted by hand.
 */
export function xarTraitDispDefsLoop(mlows: unknown, tkey: unknown, recs: unknown, stbl: unknown, acc: unknown): unknown {
  if ((mlows === null)) {
    return reverse(acc);
  } else {
    const mlow = head(mlows);
    const defs = xarFilter(
      recs,
      ((r) => {
        return xarImplHasMemberP(xarImplRecForm(r), mlow);
      })
    );
    return xarTraitDispDefsLoop(tail(mlows), tkey, recs, stbl, (
      ((defs === null) ||
        (tail(defs) === null) ||
        (!(al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl)))))
        ? acc
        : cons(xarMakeForwarderDefIn(mlow, tkey, head(defs)), acc)
    ));
  }
}

/** Synthesized definitions standing in for a trait's multi-impl dispatchers. */
export function xarTraitDispatchDefs(tkey: string, stbl: unknown): unknown {
  const tf = xarTraitFormOf(tkey, stbl);
  const recs = xarTraitImplRecs(tkey, stbl);
  return xarTraitDispDefsLoop(xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)), tkey, recs, stbl, null);
}

/**
 * Return `(values impl-member-defs forwarder-defs)` for an impl resolved under canonical trait key `tkey`
 * and enclosing module `impl-mod`, so callers register impl helpers in `impl-mod` and forwarders in `tmod`.
 */
export function xarImplExpansionPartsIn(f: unknown, tkey: string, implMod: unknown, stbl: unknown): unknown {
  const mems = xarImplRenamedMembersIn(f, tkey, implMod);
  const recs = xarTraitImplRecs(tkey, stbl);
  const fwds = (
    ((!(al_truthy(xarT15ImplP(f, null, stbl)))) && al_truthy(xarImplIsLastRecP(f, implMod, recs)))
      ? xarAppendFast(xarTraitForwarderDefs(tkey, stbl), xarTraitDispatchDefs(tkey, stbl))
      : null
  );
  return [mems, fwds];
}

/** Definitions one impl contributes to a target without module context. */
export function xarImplExpansionDefs(f: unknown, stbl: unknown): unknown {
  const [traw, _ty] = xarImplHdr(f);
  const [mems, fwds] = xarImplExpansionPartsIn(f, stringDowncase(traw), null, stbl);
  return xarAppendFast(mems, fwds);
}

/**
 * Replace every `impl` block by its canonical per-impl member definitions in `mod-ctx`/`stbl`,
 * tracking `(import ...)` forms in source order so aliased or unqualified trait impls resolve cleanly.
 */
export function xarExpandImplFormsCtx(forms: unknown, modCtx: unknown, stbl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && al_equal(al_str(head(f)), "import") && (!(stbl === null)))) {
      return xarExpandImplFormsCtx(tail(forms), xarModCtxApplyImport(modCtx, f, stbl), stbl, cons(f, acc));
    } else if (al_truthy(xarImplFormP(f))) {
      const [traw, _ty] = xarImplHdr(f);
      const cm = ((modCtx === null) ? null : (modCtx.get("__curmod") ?? null));
      const tkey = ((stbl === null) ? stringDowncase(traw) : xarResolveTraitKeyCtx(traw, modCtx, stbl));
      return xarExpandImplFormsCtx(tail(forms), modCtx, stbl, xarRevAppend(xarImplRenamedMembersIn(f, tkey, cm), acc));
    } else {
      return xarExpandImplFormsCtx(tail(forms), modCtx, stbl, cons(f, acc));
    }
  }
}

/** Replace every `impl` block by its canonical per-impl member definitions in scope `env`/`stbl` for name collection. */
export function xarExpandImplFormsIn(forms: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  const mctx = ((env === null) ? xarModCtxEmpty(null) : xarEnvToModCtx(env));
  return xarExpandImplFormsCtx(forms, mctx, stbl, acc);
}

/** Replace every `impl` block by the per-impl definitions it expands to without module context. */
export function xarExpandImplForms(forms: unknown, acc: unknown): unknown {
  return xarExpandImplFormsIn(forms, null, null, acc);
}

/**
 * Replace the trait's type variable by `ty` throughout a type expression, so a default method's
 * signature can be restated for one impl's concrete (or parameterized) type.
 */
export function xarSubstTyvar(x: unknown, tv: string, ty: unknown): unknown {
  if ((symbolp(x) && al_equal(stringDowncase(al_str(x)), tv))) {
    return ty;
  } else if (pairp(x)) {
    return cons(xarSubstTyvar(head(x), tv, ty), xarSubstTyvar(tail(x), tv, ty));
  } else {
    return x;
  }
}

/** Restate a parameter list with the trait's type variable replaced by `ty` in every annotation. */
// local
function xarSubstParams(params: unknown, tv: string, ty: unknown, acc: unknown): unknown {
  if ((!pairp(params))) {
    return reverse(acc);
  } else {
    const p = head(params);
    return xarSubstParams(tail(params), tv, ty, cons(
      (
        (pairp(p) && symbolp(head(p)) && pairp(tail(p)))
          ? cons(head(p), xarSubstTyvar(tail(p), tv, ty))
          : p
      ),
      acc
    ));
  }
}

/**
 * Normalized spelling of a name for cross-target collision checks: lowercase with `-` and `_`
 * removed, so `Ord_list_a`, `ord-list-a` and `OrdListA` all compare equal.
 */
export function xarNameNorm(s: string): string {
  return xarNameNormLoop(stringDowncase(s), 0n, null);
}

/** Byte loop of `xar-name-norm`. */
// local
function xarNameNormLoop(s: string, i: bigint, acc: XarStrlist): string {
  if ((i >= al_len(s))) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    return xarNameNormLoop(s, al_wrap((i + 1n)), (((c === 45n) || (c === 95n)) ? acc : cons(al_sub(s, i, al_wrap((i + 1n))), acc)));
  }
}

/**
 * Add the normalized names a declaration introduces (definition, struct, type, ADT and variant,
 * trait, module members) to `acc`, the set synthesized names must never collide with.
 */
// local
function xarUserNormsLoop(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    return xarUserNormsLoop(tail(forms), (
      (!(pairp(f) && symbolp(head(f)) && pairp(tail(f))))
        ? acc
        : (() => {
          const hn = al_str(head(f));
          const h = head(tail(f));
          if (al_equal(hn, "module")) {
            return xarUserNormsLoop(tail(tail(f)), acc);
          } else if (al_equal(hn, "data")) {
            return xarUserNormsVariants(tail(tail(f)), mapPut(acc, xarNameNorm(al_str((pairp(h) ? head(h) : h))), true));
          } else if ((symbolp(h) || (pairp(h) && symbolp(head(h))))) {
            return mapPut(acc, xarNameNorm(al_str((pairp(h) ? head(h) : h))), true);
          } else if ((symbolp(head(f)) && (tail(f) === null))) {
            return acc;
          } else {
            return acc;
          }
        })()
    ));
  }
}

/** Add the normalized name of every ADT variant (bare symbol or `(Variant fields...)`). */
// local
function xarUserNormsVariants(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else if (symbolp(head(vs))) {
    return xarUserNormsVariants(tail(vs), mapPut(acc, xarNameNorm(al_str(head(vs))), true));
  } else if ((pairp(head(vs)) && symbolp(head(head(vs))))) {
    return xarUserNormsVariants(tail(vs), mapPut(acc, xarNameNorm(al_str(head(head(vs)))), true));
  } else {
    return xarUserNormsVariants(tail(vs), acc);
  }
}

/** Normalized names a program declares, including bare ADT variant symbols. */
export function xarUserNorms(forms: unknown): unknown {
  return xarUserNormsLoop(forms, new Map());
}

/** First of `base`, `base2`, `base3`, ... whose normalized spelling is not in `taken`. */
export function xarFreshName(base: string, taken: unknown): string {
  if (((taken === null) || (!taken.has(xarNameNorm(base))))) {
    return base;
  } else {
    return xarFreshNameLoop(base, 2n, taken);
  }
}

/** Suffix search of `xar-fresh-name`. */
// local
function xarFreshNameLoop(base: string, k: bigint, taken: unknown): string {
  const cand = (base + al_str(k));
  if (taken.has(xarNameNorm(cand))) {
    return xarFreshNameLoop(base, al_wrap((k + 1n)), taken);
  } else {
    return cand;
  }
}

/**
 * Name of the shared function holding a trait default's real body: the `(:alien-default-fn m name)`
 * marker the desugaring left in the trait, else the canonical `ord-default-le` spelling.
 */
export function xarTraitDefaultFnSym(tf: unknown, mlow: string): unknown {
  const hit = head(xarFilter(
    tail(tail(tf)),
    ((x) => {
      return (
        al_truthy(xarT11MarkerP(x))
          ? (
            al_equal(al_str(head(x)), ":alien-default-fn") &&
            (pairp(tail(x)) && al_equal(stringDowncase(al_str(head(tail(x)))), mlow))
          )
          : null
      );
    })
  ));
  if ((pairp(hit) && pairp(tail(tail(hit))))) {
    return head(tail(tail(hit)));
  } else {
    const [traw, _tv] = xarTraitHdr(tf);
    return stringToSymbol((stringDowncase(traw) + "-default-" + mlow));
  }
}

/**
 * Symbol the trait's own scope names a default's shared function by: the `(:alien-default-ref m sym)`
 * marker (module-qualified when the function lives beside impls in another module), else its name.
 */
export function xarTraitDefaultRef(tf: unknown, mlow: string): unknown {
  const hit = head(xarFilter(
    tail(tail(tf)),
    ((x) => {
      return (
        al_truthy(xarT11MarkerP(x))
          ? (
            al_equal(al_str(head(x)), ":alien-default-ref") &&
            (pairp(tail(x)) && al_equal(stringDowncase(al_str(head(tail(x)))), mlow))
          )
          : null
      );
    })
  ));
  if ((pairp(hit) && pairp(tail(tail(hit))))) {
    return head(tail(tail(hit)));
  } else {
    return xarTraitDefaultFnSym(tf, mlow);
  }
}

/**
 * Reference to a shared default function homed in scope `home` from code in scope `from`: the bare
 * name within the same scope or towards the top level, else `module/name`.
 */
// local
function xarT11ScopedRef(nm: unknown, home: string, from: string): unknown {
  if ((al_equal(home, from) || al_equal(home, ""))) {
    return nm;
  } else {
    return stringToSymbol((al_sub(home, 1n, al_len(home)) + "/" + al_str(nm)));
  }
}

/** Pieces of a default method `(def m params [-> R] body...)` as `(values params has-ret ret body)`. */
export function xarDefaultParts(d: unknown): unknown {
  const params = head(tail(tail(d)));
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
  return [params, hasRet, (al_truthy(hasRet) ? head(tail(rest)) : null), (al_truthy(hasRet) ? tail(tail(rest)) : rest)];
}

/**
 * Constraint entry `(a Ord Eq Base ...)` naming the trait and its transitive supertraits, the bound a
 * Rust default body needs so every inherited method resolves through `Self::`.
 */
export function xarTraitSelfBound(f: unknown, tvsym: unknown, lookup: unknown): unknown {
  return cons(
    tvsym,
    cons(
      head(head(tail(f))),
      xarMapList(
        xarTraitSuperClosure(f, lookup),
        ((r) => {
          return stringToSymbol(r);
        })
      )
    )
  );
}

/**
 * True when a default method's signature mentions the trait's type variable (a parameter or the
 * return type), the case its shared function must be generic over.
 */
// local
function xarDefaultMentionsTyvarP(params: unknown, hasRet: unknown, ret: unknown, tyvar: string): boolean {
  return (
    (!(al_equal(tyvar, "")))
      ? (
        (!(al_equal(xarSubstParams(params, tyvar, sym("xar-no-tyvar"), null), xarStripNonlist(params))))
          ? true
          : (
            al_truthy(hasRet)
              ? al_bool((!(al_equal(xarSubstTyvar(ret, tyvar, sym("xar-no-tyvar")), ret))))
              : null
          )
      )
      : null
  );
}

/** Normalize a parameter list to a proper list for comparisons (a dotted or atom tail is dropped). */
// local
function xarStripNonlist(xs: unknown): unknown {
  if (pairp(xs)) {
    return cons(head(xs), xarStripNonlist(tail(xs)));
  } else {
    return null;
  }
}

/**
 * Shared module-private function carrying one default's real body: `(def- (ord-default-le (a Ord)) ...)`
 * (the trait bound implies its supertraits). Go leaves the parameter unconstrained because its trait
 * dictionaries live on impl structs, never on the type itself; a default whose signature never
 * mentions the type variable stays a plain function, since no call could infer it.
 */
export function xarTraitDefaultFnDef(f: unknown, d: unknown, lang: string): unknown {
  const [_traw, tyvar] = xarTraitHdr(f);
  const [params, hasRet, ret, body] = xarDefaultParts(d);
  const nm = xarTraitDefaultFnSym(f, stringDowncase(al_str(head(tail(d)))));
  const generic = xarDefaultMentionsTyvarP(params, hasRet, ret, tyvar);
  const tp = (
    al_equal(lang, "go")
      ? head(tail(head(tail(f))))
      : [head(tail(head(tail(f)))), head(head(tail(f)))]
  );
  const hdr = (al_truthy(generic) ? [nm, tp] : nm);
  if (al_truthy(hasRet)) {
    return cons(sym("def-"), cons(hdr, cons(params, cons(stringToSymbol("->"), cons(ret, body)))));
  } else {
    return cons(sym("def-"), cons(hdr, cons(params, body)));
  }
}

/**
 * True for a default whose type variable appears in its return type but in no parameter: no call can
 * infer a shared generic function's type parameter, so each impl gets the body monomorphized instead.
 */
export function xarDefaultMonoP(f: unknown, d: unknown): boolean {
  const [_traw, tyvar] = xarTraitHdr(f);
  const [params, hasRet, ret, _body] = xarDefaultParts(d);
  return (
    (!(al_equal(tyvar, "")))
      ? (
        al_equal(xarSubstParams(params, tyvar, sym("xar-no-tyvar"), null), xarStripNonlist(params))
          ? (
            al_truthy(hasRet)
              ? al_bool((!(al_equal(xarSubstTyvar(ret, tyvar, sym("xar-no-tyvar")), ret))))
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Per-impl stub for an omitted default method: the default's signature restated for the impl type,
 * forwarding to the shared default function (or, for a return-only type variable, carrying the
 * monomorphized body itself), so every target's impl machinery sees a full method set.
 */
export function xarTraitDefaultStub(f: unknown, d: unknown, ty: unknown, scope: string): unknown {
  const [_traw, tyvar] = xarTraitHdr(f);
  const [params, hasRet, ret, body] = xarDefaultParts(d);
  const fn = xarT11ScopedRef(xarTraitDefaultFnSym(f, stringDowncase(al_str(head(tail(d))))), xarTraitDefaultHome(f), scope);
  const ps = (al_equal(tyvar, "") ? params : xarSubstParams(params, tyvar, ty, null));
  const tail_2 = (
    al_truthy(xarDefaultMonoP(f, d))
      ? body
      : [cons(fn, xarParamSyms(xarStripRestMarker(params, null), null))]
  );
  if (al_truthy(hasRet)) {
    return cons(
      sym("def"),
      cons(
        head(tail(d)),
        cons(
          ps,
          cons(
            stringToSymbol("->"),
            cons((al_equal(tyvar, "") ? ret : xarSubstTyvar(ret, tyvar, ty)), tail_2)
          )
        )
      )
    );
  } else {
    return cons(sym("def"), cons(head(tail(d)), cons(ps, tail_2)));
  }
}

/** Lowercased names of the monomorphized (return-only type variable) defaults an impl inherits. */
export function xarImplMonoStubLows(f: unknown): unknown {
  const hit = head(xarFilter(
    tail(tail(f)),
    ((x) => {
      return (pairp(x) && (symbolp(head(x)) && al_equal(al_str(head(x)), ":alien-default-mono")));
    })
  ));
  if ((hit === null)) {
    return null;
  } else {
    return tail(hit);
  }
}

/**
 * Marker an impl carries naming the default methods it inherits, so targets with native defaults
 * (Rust trait defaults, Go embedding) skip the stub and reach the trait's own default instead.
 */
export function xarImplDefaultStubLows(f: unknown): unknown {
  const hit = head(xarFilter(
    tail(tail(f)),
    ((x) => {
      return (pairp(x) && (symbolp(head(x)) && al_equal(al_str(head(x)), ":alien-default-stubs")));
    })
  ));
  if ((hit === null)) {
    return null;
  } else {
    return tail(hit);
  }
}

/** True when an impl member is a synthesized default stub rather than a user override. */
export function xarImplMemberStubP(f: unknown, d: unknown): boolean {
  return xarStrInListP(stringDowncase(xarImplMemberName(d)), xarImplDefaultStubLows(f));
}

/**
 * True when a top-level form is a shared default function the desugaring synthesized (its name is
 * registered under `__synth_defs`), which annotations must never present as user source.
 */
export function xarSynthDefP(f: unknown, stbl: unknown): boolean {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            pairp(tail(f))
              ? (
                (!(stbl === null))
                  ? (
                    stbl.has("__synth_defs")
                      ? (() => {
                        const h = head(tail(f));
                        return al_bool((stbl.get("__synth_defs") ?? null).has(stringDowncase(al_str((pairp(h) ? head(h) : h)))));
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
  );
}

/** Lowercased shared default-function names a marked trait records. */
export function xarTraitSynthNames(tf: unknown): unknown {
  return xarMapList(
    xarFilter(
      tail(tail(tf)),
      ((x) => {
        return (
          al_truthy(xarT11MarkerP(x))
            ? (al_equal(al_str(head(x)), ":alien-default-fn") && pairp(tail(tail(x))))
            : null
        );
      })
    ),
    ((x) => {
      return stringDowncase(al_str(head(tail(tail(x)))));
    })
  );
}

/**
 * Canonical Wave-T11 key of a trait declared in `scope`: the scope path and the lowercased trait
 * name (`Ord` at the top level is `"/ord"`, `Ord` inside `ma` is `"/ma/ord"`), so two modules
 * declaring same-name traits never share one table entry, home scope or default-function name.
 */
// local
function xarT11DeclKey(raw: string, scope: string): string {
  return (scope + "/" + stringDowncase(raw));
}

/** Enclosing scope of a Wave-T11 scope path (`"/ma/mb"` -> `"/ma"`, `"/ma"` and `""` -> `""`). */
// local
function xarT11ScopeUp(scope: string): string {
  const sl = xarLastSlashLoop(scope, 0n, al_len(scope), -1n);
  if ((sl > 0n)) {
    return al_sub(scope, 0n, sl);
  } else {
    return "";
  }
}

/**
 * Nearest key of `keys` naming `low` as seen from `scope`: that scope first, then each enclosing
 * scope out to the top level, `nil` when no enclosing scope declares it.
 */
// local
function xarT11KeyUp(low: string, scope: string, keys: unknown): unknown {
  const k = (scope + "/" + low);
  if (keys.has(k)) {
    return k;
  } else if (al_equal(scope, "")) {
    return null;
  } else {
    return xarT11KeyUp(low, xarT11ScopeUp(scope), keys);
  }
}

/**
 * The one key of `ks` whose base segment is `base`, or `nil` when none or several match: the
 * last-resort fallback that keeps an aliased or re-exported trait spelling resolving while a
 * genuinely ambiguous same-name pair stays scope-resolved.
 */
// local
function xarT11KeyByBase(ks: unknown, base: string, hit: unknown): unknown {
  if ((ks === null)) {
    return hit;
  } else if ((!(al_equal(xarKeyBase(head(ks)), base)))) {
    return xarT11KeyByBase(tail(ks), base, hit);
  } else if ((hit === null)) {
    return xarT11KeyByBase(tail(ks), base, head(ks));
  } else {
    return null;
  }
}

/**
 * Canonical key the trait reference `traw` names from `scope`: a module-qualified spelling as an
 * absolute path first, then the nearest enclosing scope, then the sole trait of that base name.
 */
// local
function xarT11ResolveKey(traw: string, scope: string, keys: unknown): unknown {
  const low = stringDowncase(traw);
  const abs_2 = ((bytesFindByte(low, 0n, 47n) >= 0n) ? ("/" + low) : "");
  const hit = (((al_len(abs_2) > 0n) && keys.has(abs_2)) ? abs_2 : xarT11KeyUp(low, scope, keys));
  if ((hit === null)) {
    return xarT11KeyByBase(mapKeys(keys), xarKeyBase(low), null);
  } else {
    return hit;
  }
}

/**
 * True when a shared default-function name is already claimed: by user source anywhere, or by
 * another defaulting trait whose shared functions are homed in the same scope.
 */
// local
function xarT11NameClaimedP(nm: string, home: string, taken: unknown, claims: unknown): boolean {
  const norm = xarNameNorm(nm);
  return (al_bool(taken.has(norm)) || al_bool(claims.has((home + "|" + norm))));
}

/** Suffix search of `xar-t11-fresh-in-home`. */
// local
function xarT11FreshInHomeLoop(base: string, k: bigint, home: string, taken: unknown, claims: unknown): string {
  const cand = (base + al_str(k));
  if (al_truthy(xarT11NameClaimedP(cand, home, taken, claims))) {
    return xarT11FreshInHomeLoop(base, al_wrap((k + 1n)), home, taken, claims);
  } else {
    return cand;
  }
}

/**
 * `base`, or the first numbered variant of it that no user definition and no trait homed in `home`
 * has claimed.
 */
// local
function xarT11FreshInHome(base: string, home: string, taken: unknown, claims: unknown): string {
  if (al_truthy(xarT11NameClaimedP(base, home, taken, claims))) {
    return xarT11FreshInHomeLoop(base, 2n, home, taken, claims);
  } else {
    return base;
  }
}

/**
 * Fresh shared-function names for a trait's defaults, threading the per-home claim set so two
 * same-name traits whose functions land in one scope never claim the same name.
 */
// local
function xarT11FreshNames(base: string, home: string, ms: unknown, taken: unknown, claims: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return [reverse(acc), claims];
  } else {
    const nm = xarT11FreshInHome((base + "-default-" + head(ms)), home, taken, claims);
    return xarT11FreshNames(base, home, tail(ms), taken, mapPut(claims, (home + "|" + xarNameNorm(nm)), true), cons(stringToSymbol(nm), acc));
  }
}

/**
 * Give each default of a trait a collision-free shared function name, recorded as
 * `(:alien-default-fn m name)` markers appended to the trait form; returns the marked trait and the
 * per-home claim set extended with the names it minted.
 */
// local
function xarT11NameDefaults(f: unknown, taken: unknown, claims: unknown, scope: string, tkey: string, homes: unknown): unknown {
  const [traw, _tv] = xarTraitHdr(f);
  const ms = xarTraitDefaultLows(f);
  const home = al_map_get_or(homes, tkey, scope);
  const [names, claims2] = xarT11FreshNames(stringDowncase(traw), home, ms, taken, claims, null);
  return [xarAppendFast(
    f,
    xarAppendFast(
      xarMapList(
        xarZipPairs(ms, names, null),
        ((p) => {
          return [stringToSymbol(":alien-default-fn"), stringToSymbol(head(p)), tail(p)];
        })
      ),
      cons(
        [stringToSymbol(":alien-default-home"), home],
        xarMapList(
          xarZipPairs(ms, names, null),
          ((p) => {
            return [
              stringToSymbol(":alien-default-ref"),
              stringToSymbol(head(p)),
              xarT11ScopedRef(tail(p), home, scope)
            ];
          })
        )
      )
    )
  ), claims2];
}

/** Pair two lists element-wise into `(a . b)` conses. */
// local
function xarZipPairs(xs: unknown, ys: unknown, acc: unknown): unknown {
  if (((!pairp(xs)) || (!pairp(ys)))) {
    return reverse(acc);
  } else {
    return xarZipPairs(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), acc));
  }
}

/** Home scope a marked trait recorded for its shared default functions. */
// local
function xarTraitDefaultHome(tf: unknown): string {
  const hit = head(xarFilter(
    tail(tail(tf)),
    ((x) => {
      return (al_truthy(xarT11MarkerP(x)) ? al_equal(al_str(head(x)), ":alien-default-home") : null);
    })
  ));
  if ((pairp(hit) && pairp(tail(hit)))) {
    return head(tail(hit));
  } else {
    return "";
  }
}

/**
 * Rewrite every defaulting trait (top level and inside inline modules) with its default-name
 * markers, and collect the rewritten traits into a `canonical-key -> trait-form` table; the claimed
 * name set is threaded so names minted in one scope stay distinct from those minted in another.
 */
// local
function xarT11MarkTraits(forms: unknown, taken: unknown, scope: string, homes: unknown, tbl: unknown, claims: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return [reverse(acc), tbl, claims];
  } else {
    const f = head(forms);
    if ((al_truthy(xarTraitFormP(f)) &&
      (!al_truthy(xarT15TraitP(f))) &&
      (!(xarTraitDefaults(f) === null)))) {
      const [traw, _tv] = xarTraitHdr(f);
      const tkey = xarT11DeclKey(traw, scope);
      const [nf, claims2] = xarT11NameDefaults(f, taken, claims, scope, tkey, homes);
      return xarT11MarkTraits(tail(forms), taken, scope, homes, mapPut(tbl, tkey, nf), claims2, cons(nf, acc));
    } else if ((pairp(f) && symbolp(head(f)) && al_equal(al_str(head(f)), "module") && pairp(tail(f)))) {
      const [body, tbl2, claims2] = xarT11MarkTraits(tail(tail(f)), taken, (scope + "/" + stringDowncase(al_str(head(tail(f))))), homes, tbl, claims, null);
      return xarT11MarkTraits(tail(forms), taken, scope, homes, tbl2, claims2, cons(cons(head(f), cons(head(tail(f)), body)), acc));
    } else {
      return xarT11MarkTraits(tail(forms), taken, scope, homes, tbl, claims, cons(f, acc));
    }
  }
}

/** Set of the canonical keys of every defaulting trait (top level and in modules). */
// local
function xarT11DfltKeys(forms: unknown, scope: string, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else if ((al_truthy(xarTraitFormP(head(forms))) &&
    (!al_truthy(xarT15TraitP(head(forms)))) &&
    (!(xarTraitDefaults(head(forms)) === null)))) {
    return xarT11DfltKeys(tail(forms), scope, (() => {
      const [traw, _tv] = xarTraitHdr(head(forms));
      return mapPut(acc, xarT11DeclKey(traw, scope), true);
    })());
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(al_str(head(head(forms))), "module") &&
    pairp(tail(head(forms))))) {
    return xarT11DfltKeys(tail(forms), scope, xarT11DfltKeys(tail(tail(head(forms))), (scope + "/" + stringDowncase(al_str(head(tail(head(forms)))))), acc));
  } else {
    return xarT11DfltKeys(tail(forms), scope, acc);
  }
}

/** Complete one impl with stubs for the defaults it omits plus the marker naming them. */
// local
function xarT11FillImpl(f: unknown, tbl: unknown, scope: string): unknown {
  const [traw, ty] = xarImplHdr(f);
  const tkey = xarT11ResolveKey(traw, scope, tbl);
  const tf = ((tkey === null) ? null : (tbl.get(tkey) ?? null));
  if ((tf === null)) {
    return f;
  } else {
    const have = xarMapList(
      xarImplMembers(f),
      ((d) => {
        return stringDowncase(xarImplMemberName(d));
      })
    );
    const miss = xarFilter(
      xarTraitDefaults(tf),
      ((d) => {
        return al_bool((!(al_truthy(xarStrInListP(stringDowncase(al_str(head(tail(d)))), have)))));
      })
    );
    if ((miss === null)) {
      return f;
    } else {
      return xarAppendFast(
        f,
        cons(
          cons(
            stringToSymbol(":alien-default-stubs"),
            xarMapList(
              miss,
              ((d) => {
                return stringDowncase(al_str(head(tail(d))));
              })
            )
          ),
          cons(
            cons(
              stringToSymbol(":alien-default-mono"),
              xarMapList(
                xarFilter(
                  miss,
                  ((d) => {
                    return xarDefaultMonoP(tf, d);
                  })
                ),
                ((d) => {
                  return stringDowncase(al_str(head(tail(d))));
                })
              )
            ),
            xarMapList(
              miss,
              ((d) => {
                return xarTraitDefaultStub(tf, d, ty, scope);
              })
            )
          )
        )
      );
    }
  }
}

/**
 * Shared default functions of the defaulting traits homed in one scope (a return-only type variable
 * default has no callable shared generic in C++20 or Go, whose impls carry its body instead).
 */
// local
function xarT11ScopeDefaultFns(tlows: unknown, tbl: unknown, lang: string, acc: unknown): unknown {
  if ((tlows === null)) {
    return reverse(acc);
  } else {
    const tf = (tbl.get(head(tlows)) ?? null);
    return xarT11ScopeDefaultFns(tail(tlows), tbl, lang, xarRevAppend(
      xarMapList(
        xarFilter(
          xarTraitDefaults(tf),
          ((d) => {
            return al_bool((!(al_truthy(xarStrEq2(lang, "cpp", "go")) && al_truthy(xarDefaultMonoP(tf, d)))));
          })
        ),
        ((d) => {
          return xarTraitDefaultFnDef(tf, d, lang);
        })
      ),
      acc
    ));
  }
}

/**
 * Scope (`""` for the top level, else the module path) where each defaulting trait's shared functions
 * live: beside its last impl, where its forwarders are emitted, else beside the trait itself.
 */
// local
function xarT11HomeScopes(forms: unknown, scope: string, tbl: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    return xarT11HomeScopes(tail(forms), scope, tbl, ((al_truthy(xarTraitFormP(f)) && (!(xarTraitDefaults(f) === null))) ? (() => {
      const [traw, _tv] = xarTraitHdr(f);
      const k = xarT11DeclKey(traw, scope);
      if (acc.has(("i:" + k))) {
        return acc;
      } else {
        return mapPut(acc, k, scope);
      }
    })() : (al_truthy(xarImplFormP(f)) ? (() => {
      const [traw, _ty] = xarImplHdr(f);
      const k = xarT11ResolveKey(traw, scope, tbl);
      if ((k === null)) {
        return acc;
      } else {
        return mapPut(mapPut(acc, k, scope), ("i:" + k), true);
      }
    })() : ((pairp(f) && symbolp(head(f)) && al_equal(al_str(head(f)), "module") && pairp(tail(f))) ? xarT11HomeScopes(tail(tail(f)), (scope + "/" + stringDowncase(al_str(head(tail(f))))), tbl, acc) : acc))));
  }
}

/** Traits whose shared default functions are homed in `scope`. */
// local
function xarT11ScopeTraits(homes: unknown, scope: string, tbl: unknown): unknown {
  return xarFilter(
    mapKeys(tbl),
    ((k) => {
      return al_equal(al_map_get_or(homes, k, ""), scope);
    })
  );
}

/**
 * Fill impls and append each scope's shared default functions at the end of that scope (the top
 * level or an inline module body), keeping positional docblock indices aligned. Rust renders
 * defaults inside the trait and gets stubs only.
 */
// local
function xarT11FillScope(forms: unknown, tbl: unknown, lang: string, scope: string, homes: unknown): unknown {
  const filled = xarMapList(
    forms,
    ((f) => {
      if (al_truthy(xarImplFormP(f))) {
        return xarT11FillImpl(f, tbl, scope);
      } else if ((pairp(f) && symbolp(head(f)) && al_equal(al_str(head(f)), "module") && pairp(tail(f)))) {
        return cons(
          head(f),
          cons(
            head(tail(f)),
            xarT11FillScope(tail(tail(f)), tbl, lang, (scope + "/" + stringDowncase(al_str(head(tail(f))))), homes)
          )
        );
      } else {
        return f;
      }
    })
  );
  if (al_equal(lang, "rust")) {
    return filled;
  } else {
    return xarAppendFast(filled, xarT11ScopeDefaultFns(xarT11ScopeTraits(homes, scope, tbl), tbl, lang, null));
  }
}

/**
 * Wave-T11 pre-pass: name each default's shared function collision-free, stub omitted default
 * methods into every impl (descending into inline modules) and home the shared functions.
 */
export function xarT11Desugar(forms: unknown, lang: string): unknown {
  const taken = xarUserNorms(forms);
  const homes = xarT11HomeScopes(forms, "", xarT11DfltKeys(forms, "", new Map()), new Map());
  const [marked, tbl, _claims] = xarT11MarkTraits(forms, taken, "", homes, new Map(), new Map(), null);
  if ((al_len(mapKeys(tbl)) === 0n)) {
    return forms;
  } else {
    return xarT11FillScope(marked, tbl, lang, "", homes);
  }
}

/**
 * Numeric kind of a type annotation: `int` for the exact integer, `num` for any number (`number` is
 * its alias), else `nil`.
 */
export function xarNumKindOfType(ty: unknown): unknown {
  if (symbolp(ty)) {
    const s = stringDowncase(al_str(ty));
    if (al_equal(s, "int")) {
      return sym("int");
    } else if (al_truthy(xarStrEq2(s, "num", "number"))) {
      return sym("num");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

