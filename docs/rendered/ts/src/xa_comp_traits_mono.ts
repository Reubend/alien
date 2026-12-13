// [Alien pure view (ts) | 229 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}

/** Returns the recorded gradual type of a local binding, or nil when it is unknown. */
export function xaTrEnvTy(nm: unknown, env: unknown): unknown {
  const hit = xaAvlGet(nm, env);
  if ((hit === null)) {
    return null;
  } else {
    return tail(hit);
  }
}

/**
 * Tests whether a name is bound by an enclosing parameter, `let` or `lambda` binder, which shadows
 * both trait methods and constrained generics in head position.
 */
export function xaTrEnvHasP(nm: unknown, env: unknown): unknown {
  return al_bool((!(xaAvlGet(nm, env) === null)));
}

/**
 * Rejects a local binder taking a reserved `__xat_` name: locals shadow globals in head position, so such a
 * binder would capture the impl helper or specialization calls Pass B writes inside its scope.
 */
export function xaTrChkLocal(nm: unknown): unknown {
  if (al_truthy(xaTrReservedNameP(nm))) {
    throw new Error(("Trait error: forbidden internal compiler name " + (nm + ": the __xat_ prefix is reserved for trait lowering")));
  } else {
    return nm;
  }
}

/** Binds every parameter of a definition or lambda to its declared type for call-site inference. */
export function xaTrParamsEnv(ps: unknown, env: unknown): unknown {
  if ((pairp(ps) === null)) {
    return env;
  } else {
    const p = head(ps);
    const nm = (symbolp(p) ? xaTrChkLocal(stringDowncase(al_str(p))) : ((pairp(p) && symbolp(head(p))) ? xaTrChkLocal(stringDowncase(al_str(head(p)))) : null));
    const ty = ((pairp(p) && pairp(tail(p))) ? nth(1n, p) : null);
    return xaTrParamsEnv(tail(ps), ((nm === null) ? env : xaAvlPut(nm, ty, env)));
  }
}

/** Binds every symbol of a `match` pattern as an unknown local so pattern binders shadow trait methods. */
export function xaTrPatEnv(stk: unknown, env: unknown): unknown {
  if ((stk === null)) {
    return env;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaTrPatEnv(rem, env);
    } else if (symbolp(x)) {
      return xaTrPatEnv(rem, xaAvlPut(xaTrChkLocal(stringDowncase(al_str(x))), null, env));
    } else if (pairp(x)) {
      return xaTrPatEnv(cons(head(x), cons(tail(x), rem)), env);
    } else {
      return xaTrPatEnv(rem, env);
    }
  }
}

/**
 * Type arguments a scrutinee type supplies to its own declared type parameters: `(Box i64)` at owner `box`
 * yields `(i64)`, a bare `Box` or an unrelated type yields nil, leaving every parameter unbound.
 */
export function xaTrTyArgs(ty: unknown, owner: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xaProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_equal(stringDowncase(al_str(head(ty))), owner))) {
    return tail(ty);
  } else {
    return null;
  }
}

/** Binds a user type's declared parameters to the scrutinee's type arguments, stopping at the shorter list. */
export function xaTrBindTyArgs(tps: unknown, tys: unknown, acc: unknown): unknown {
  if (((pairp(tps) === null) || (pairp(tys) === null))) {
    return acc;
  } else {
    return xaTrBindTyArgs(tail(tps), tail(tys), xaAvlPut(head(tps), head(tys), acc));
  }
}

/** Tests whether a call head reads a vector slot, the shape the ADT `match` expansion emits for a field. */
export function xaTrVecrefHeadP(hn: unknown): unknown {
  return xaStrIn(hn, "vec-ref", "__xa_b_vec-ref");
}

/** Lowercase name of the variable a constant-index vector read targets, or nil for any other expression. */
export function xaTrVecrefVar(e: unknown): unknown {
  if ((pairp(e) &&
    symbolp(head(e)) &&
    al_truthy(xaProperListP(e)) &&
    al_truthy(xaTrVecrefHeadP(stringDowncase(al_str(head(e))))) &&
    pairp(tail(e)) &&
    symbolp(nth(1n, e)) &&
    (!(nth(1n, e) === null)) &&
    pairp(tail(tail(e))) &&
    numberp(nth(2n, e)) &&
    (f64p(nth(2n, e)) === null))) {
    return stringDowncase(al_str(nth(1n, e)));
  } else {
    return null;
  }
}

/**
 * Scrutinee variable of the tag-extraction expression the ADT `match` expansion puts in `case` key position
 * (`(if (and (vecp v) ...) (vec-ref v 0) -1)`), or nil for an ordinary `case`.
 */
export function xaTrCaseTagVar(e: unknown): unknown {
  if ((pairp(e) &&
    symbolp(head(e)) &&
    al_equal(stringDowncase(al_str(head(e))), "if") &&
    pairp(tail(e)) &&
    pairp(tail(tail(e))))) {
    const v = xaTrVecrefVar(nth(2n, e));
    if ((al_truthy(v) && al_equal(nth(2n, nth(2n, e)), 0n))) {
      return v;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extends a `case` arm's environment with the single ADT tag it selects, under a key no source name can take. */
export function xaTrCaseArmEnv(sv: unknown, keys: unknown, env: unknown): unknown {
  if ((al_truthy(sv) &&
    pairp(keys) &&
    al_truthy(xaProperListP(keys)) &&
    numberp(head(keys)) &&
    (f64p(head(keys)) === null) &&
    (tail(keys) === null))) {
    return xaAvlPut((" ?tag:" + sv), head(keys), env);
  } else {
    return env;
  }
}

/** Lowercase name of a metadata entry's variant, which arrives as a string or a symbol. */
export function xaTrNameLow(x: unknown): unknown {
  if ((x === null)) {
    return null;
  } else if (stringp(x)) {
    return stringDowncase(x);
  } else if (symbolp(x)) {
    return stringDowncase(al_str(x));
  } else {
    return null;
  }
}

/** Declared field types of one variant of an expanded `__xa_data_meta`, by variant name. */
export function xaTrRawvarTys(vname: unknown, rvs: unknown): unknown {
  if ((pairp(rvs) === null)) {
    return null;
  } else if ((pairp(head(rvs)) && al_equal(xaTrNameLow(head(head(rvs))), vname))) {
    return tail(head(rvs));
  } else {
    return xaTrRawvarTys(vname, tail(rvs));
  }
}

/** Normalizes a metadata type-parameter list into lowercase names. */
export function xaTrMetaTps(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaTrMetaTps(tail(xs), cons(xaTrNameLow(head(xs)), acc));
  }
}

/** Records `(owner tparams field-types)` under each variant's runtime tag. */
export function xaTrAddVtags(vm: unknown, rvs: unknown, owner: unknown, tps: unknown, ctx: unknown): unknown {
  if ((pairp(vm) === null)) {
    return ctx;
  } else {
    const ve = head(vm);
    const vname = (pairp(ve) ? xaTrNameLow(nth(0n, ve)) : null);
    const tag = (
      (pairp(ve) && pairp(tail(ve)) && numberp(nth(1n, ve)) && (f64p(nth(1n, ve)) === null))
        ? nth(1n, ve)
        : null
    );
    return xaTrAddVtags(tail(vm), rvs, owner, tps, (
      ((vname === null) || (tag === null))
        ? ctx
        : xaAvlPut(("vtag:" + al_str(tag)), [owner, tps, xaTrRawvarTys(vname, rvs)], ctx)
    ));
  }
}

/**
 * Indexes one expanded `__xa_data_meta` by variant tag, the only handle Pass B has on a lowered ADT pattern,
 * and by owning type so a field read the arm's tag does not cover can still resolve when every variant
 * declares the same type there (always so for the single-variant ADTs a nested pattern leaves untagged).
 */
export function xaTrCollectDmeta(f: unknown, ctx: unknown): unknown {
  const owner = xaTrNameLow(nth(1n, f));
  const tps = xaTrMetaTps((pairp(tail(tail(tail(tail(tail(f)))))) ? nth(5n, f) : null), null);
  const rvs = (pairp(tail(tail(tail(tail(tail(tail(f))))))) ? nth(6n, f) : null);
  if ((owner === null)) {
    return ctx;
  } else {
    return xaTrAddVtags(nth(3n, f), rvs, owner, tps, xaAvlPut(("dv:" + owner), [tps, xaTrRawvarList(rvs, null)], ctx));
  }
}

/** Field-type lists of every variant of an expanded `__xa_data_meta`, in declaration order. */
export function xaTrRawvarList(rvs: unknown, acc: unknown): unknown {
  if ((pairp(rvs) === null)) {
    return reverse(acc);
  } else {
    return xaTrRawvarList(tail(rvs), cons((pairp(head(rvs)) ? tail(head(rvs)) : null), acc));
  }
}

/** Collects every expanded ADT's variant tags before Pass B rewrites the program. */
export function xaTrCollectDmetas(forms: unknown, ctx: unknown): unknown {
  if ((forms === null)) {
    return ctx;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      pairp(tail(f)) &&
      stringp(nth(1n, f)) &&
      al_equal(stringDowncase(al_str(head(f))), "__xa_data_meta") &&
      pairp(tail(tail(tail(f)))))) {
      return xaTrCollectDmetas(tail(forms), xaTrCollectDmeta(f, ctx));
    } else {
      return xaTrCollectDmetas(tail(forms), ctx);
    }
  }
}

/** Lowercase head name of a type expression: `box` for both `Box` and `(Box i64)`. */
export function xaTrTyHead(ty: unknown): unknown {
  if ((ty === null)) {
    return null;
  } else if (symbolp(ty)) {
    return stringDowncase(al_str(ty));
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return stringDowncase(al_str(head(ty)));
  } else {
    return null;
  }
}

/** Field type every variant declares at index `i`, or nil when one lacks that field or they disagree. */
export function xaTrCommonFieldTy(vs: unknown, i: unknown, cur: unknown, first: unknown): unknown {
  if ((pairp(vs) === null)) {
    if (al_truthy(first)) {
      return null;
    } else {
      return cur;
    }
  } else {
    const fty = xaNthSafe(i, head(vs));
    if ((fty === null)) {
      return null;
    } else if (((first === null) && (al_equal(xaTrTyKey(fty), xaTrTyKey(cur)) === null))) {
      return null;
    } else {
      return xaTrCommonFieldTy(tail(vs), i, fty, null);
    }
  }
}

/** `(owner tparams field-type)` of the field at index `i` of the variant the arm's tag selected. */
export function xaTrVtagField(vt: unknown, i: unknown): unknown {
  const fty = xaNthSafe(i, nth(2n, vt));
  if ((fty === null)) {
    return null;
  } else {
    return [nth(0n, vt), nth(1n, vt), fty];
  }
}

/** The same, resolved from the scrutinee's own ADT type when every variant agrees at index `i`. */
export function xaTrDvField(owner: unknown, i: unknown, ctx: unknown): unknown {
  const h = ((owner === null) ? null : xaAvlGet(("dv:" + owner), ctx));
  if ((h === null)) {
    return null;
  } else {
    const fty = xaTrCommonFieldTy(nth(1n, tail(h)), i, null, true);
    if ((fty === null)) {
      return null;
    } else {
      return [owner, nth(0n, tail(h)), fty];
    }
  }
}

/**
 * Type of the ADT field a lowered `match` arm reads with `(vec-ref <scrutinee> <k>)`: the arm's tag names the
 * variant and the scrutinee's own type supplies its type arguments. nil whenever the shape, the variant or
 * the instantiation is unknown, which leaves the binding untyped exactly as before. A typed field-read marker
 * (`xa-mac-adt-fld-proj`) is seen through to the read it wraps.
 */
export function xaTrAdtFieldTy(e0: unknown, env: unknown, ctx: unknown): unknown {
  const e = (
    (pairp(e0) && al_equal(head(e0), sym("__xa_uniq")) && al_truthy(xaGtypMfldSpec(tail(e0))))
      ? nth(2n, e0)
      : e0
  );
  const v = xaTrVecrefVar(e);
  const i = ((v === null) ? -1n : (nth(2n, e) - 1n));
  if ((i < 0n)) {
    return null;
  } else {
    const vty = xaTrEnvTy(v, env);
    const th = xaAvlGet((" ?tag:" + v), env);
    const vt = ((th === null) ? null : xaAvlGet(("vtag:" + al_str(tail(th))), ctx));
    const fr = ((vt === null) ? xaTrDvField(xaTrTyHead(vty), i, ctx) : xaTrVtagField(tail(vt), i));
    if ((fr === null)) {
      return null;
    } else {
      const tps = nth(1n, fr);
      return xaTrInstTy(nth(2n, fr), xaTrBindTyArgs(tps, xaTrTyArgs(vty, nth(0n, fr)), null), xaStrListToAvl(tps, null));
    }
  }
}

/** Keeps the type parameters of `tpset` that `tyenv` leaves unbound. */
export function xaTrUnboundLoop(ks: unknown, tyenv: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if ((xaAvlGet(head(ks), tyenv) === null)) {
    return xaTrUnboundLoop(tail(ks), tyenv, xaAvlPut(head(ks), true, acc));
  } else {
    return xaTrUnboundLoop(tail(ks), tyenv, acc);
  }
}

/**
 * Instantiates a declared type over its own type parameters `tpset` bound by `tyenv`, or nil when it mentions a
 * parameter that stays unbound. Openness is decided before substitution, so an argument type that is one of
 * the caller's own type variables (a constrained generic's template check, where `a` may meet an ADT's `a`) is
 * never mistaken for an unbound parameter of the callee.
 */
export function xaTrInstTy(raw: unknown, tyenv: unknown, tpset: unknown): unknown {
  if (al_truthy(xaTrTyOpenP(raw, xaTrUnboundLoop(xaAvlKeysStk([tpset], null), tyenv, null)))) {
    return null;
  } else {
    return xaTrSubstEnv(raw, tyenv);
  }
}

/** Joins the result types of two branches: identical types survive, anything else widens to unknown. */
export function xaTrJoinTy(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return null;
  } else if ((b === null)) {
    return null;
  } else if (al_equal(xaTrTyKey(a), xaTrTyKey(b))) {
    return a;
  } else {
    return null;
  }
}

/**
 * Type of a quoted datum, so dispatch resolves on quoted literal arguments too. `'t` is the boolean `t` and types
 * as `bool`, exactly as the typechecker (`xa-gtyp-quote-eval`) and the evaluator see it, never as `sym`.
 */
export function xaTrQuoteTy(args: unknown): unknown {
  if ((pairp(args) === null)) {
    return null;
  } else {
    const q = head(args);
    if ((q === null)) {
      return null;
    } else if (al_eq(q, true)) {
      return sym("bool");
    } else if (stringp(q)) {
      return sym("str");
    } else if (f64p(q)) {
      return sym("f64");
    } else if (numberp(q)) {
      if (al_truthy(xaFixnumFits(q))) {
        return sym("i64");
      } else {
        return null;
      }
    } else if (symbolp(q)) {
      return sym("sym");
    } else {
      return null;
    }
  }
}

/**
 * Element type of a `(list T)`, `(vec T)`, `(vec T N)` or `(pvec T)` container, used to see through `car` and
 * every constant-index element read. A fixed-size `(vec T N)` carries the same element type as `(vec T)`.
 */
export function xaTrElemTy(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xaProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(ty))), "list", "vec", "pvec")) &&
    (al_equal(xaListLen(ty), 2n) ||
      (al_equal(xaListLen(ty), 3n) && al_equal(stringDowncase(al_str(head(ty))), "vec"))))) {
    return nth(1n, ty);
  } else {
    return null;
  }
}

/**
 * Component types of a positionally typed container: the two sides of a `(pair A B)` or the slots of a
 * `(tuple T0 T1 ...)`. nil for every other type expression, element containers included.
 */
export function xaTrSlotTys(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xaProperListP(ty)) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(ty))), "pair", "tuple")) &&
    pairp(tail(ty)))) {
    return tail(ty);
  } else {
    return null;
  }
}

/** The two component types of a `(pair A B)`, nil for anything else: the shape `car` and `cdr` take apart. */
export function xaTrPairTys(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xaProperListP(ty)) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    al_equal(stringDowncase(al_str(head(ty))), "pair") &&
    al_equal(xaListLen(ty), 3n))) {
    return tail(ty);
  } else {
    return null;
  }
}

/**
 * Literal index of a constant-index element read `(at v 0)`, or -1 when the second argument is not a
 * non-negative fixnum literal; only a literal index can name a slot of a `pair` or `tuple`.
 */
export function xaTrLitIdx(args: unknown): unknown {
  const i = xaNthSafe(1n, args);
  if ((numberp(i) && (f64p(i) === null) && (i >= 0n))) {
    return i;
  } else {
    return -1n;
  }
}

/**
 * Call heads that read one element of a typed container: the slot readers `alien-verify` sees through, so a
 * receiver inferred here matches the one the verifier infers for the same call. `pvec-ref` is the persistent
 * vector's own reader, which `at` is statically rejected on.
 */
export function xaTrElemReadHeadP(hn: unknown): unknown {
  return xaStrIn(hn, "vec-ref", "at", "vec-get-or", "pvec-ref", "pvec-get", "pvec-get-or", "list-head-or");
}

/**
 * Type one element read yields: the element type of a `(list T)` / `(vec T)` / `(vec T N)` / `(pvec T)`, or the
 * component a literal index selects inside a `(pair A B)` or `(tuple T0 ...)`. nil when the container type, or
 * the index into a positional one, is unknown, which leaves the call untyped exactly as before.
 */
export function xaTrElemReadTy(cty: unknown, args: unknown): unknown {
  const e = xaTrElemTy(cty);
  if ((!(e === null))) {
    return e;
  } else {
    const slots = xaTrSlotTys(cty);
    const i = xaTrLitIdx(args);
    if (((slots === null) || (i < 0n))) {
      return null;
    } else {
      return xaNthSafe(i, slots);
    }
  }
}

/** Type `car` reads: the element type of a container, or the left side of a `(pair A B)`. */
export function xaTrCarTy(cty: unknown): unknown {
  const e = xaTrElemTy(cty);
  if ((!(e === null))) {
    return e;
  } else {
    const p = xaTrPairTys(cty);
    if ((p === null)) {
      return null;
    } else {
      return nth(0n, p);
    }
  }
}

/**
 * Type `cdr` reads: a `(list T)` spine keeps its own type and a `(pair A B)` yields `B`. A vector or tuple tail
 * has no type expression of its own, so it stays unknown.
 */
export function xaTrCdrTy(cty: unknown): unknown {
  if (al_truthy(xaTrListTyP(cty))) {
    return cty;
  } else {
    const p = xaTrPairTys(cty);
    if ((p === null)) {
      return null;
    } else {
      return nth(1n, p);
    }
  }
}

/** Tests whether a type expression is a `(list T)` spine that `cdr` preserves. */
export function xaTrListTyP(ty: unknown): unknown {
  return (pairp(ty) && (symbolp(head(ty)) && al_equal(stringDowncase(al_str(head(ty))), "list")));
}

/** Tests whether every type of a list equals `want`, used by the numeric builtin rules. */
export function xaTrAllTyP(tys: unknown, want: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if ((al_truthy(head(tys)) && al_equal(xaTrTyKey(head(tys)), want))) {
    return xaTrAllTyP(tail(tys), want);
  } else {
    return null;
  }
}

/** The one type every element of an argument list shares, or nil when any is unknown or two disagree. */
export function xaTrUniformTy(tys: unknown, first: unknown): unknown {
  if ((tys === null)) {
    return first;
  } else if ((head(tys) === null)) {
    return null;
  } else if ((first === null)) {
    return xaTrUniformTy(tail(tys), head(tys));
  } else if (al_equal(xaTrTyKey(head(tys)), xaTrTyKey(first))) {
    return xaTrUniformTy(tail(tys), first);
  } else {
    return null;
  }
}

/** Conservative result types of the builtins monomorphization must see through to resolve dispatch. */
export function xaTrBuiltinTy(hn: unknown, tys: unknown): unknown {
  if (al_truthy(xaStrIn(hn, "len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"))) {
    return sym("i64");
  } else if (al_truthy(xaStrIn(hn, "cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"))) {
    return sym("str");
  } else if (al_equal(hn, "sym")) {
    return sym("sym");
  } else if (al_truthy(xaStrIn(
    hn,
    "null",
    "pairp",
    "vecp",
    "mapp",
    "numberp",
    "stringp",
    "symbolp",
    "f64p",
    "not",
    "equal",
    "eq",
    "<",
    ">",
    "<=",
    ">=",
    "=",
    "fx<",
    "fx>",
    "fx<=",
    "fx>=",
    "fx=",
    "f64<",
    "f64>",
    "f64="
  ))) {
    return sym("bool");
  } else if (al_truthy(xaStrIn(hn, "f64+", "f64-", "f64*", "f64/", "float"))) {
    return sym("f64");
  } else if (al_equal(hn, "list")) {
    const u = xaTrUniformTy(tys, null);
    if ((u === null)) {
      return null;
    } else {
      return [sym("list"), u];
    }
  } else if (al_equal(hn, "vec")) {
    const u = xaTrUniformTy(tys, null);
    if ((u === null)) {
      return null;
    } else {
      return [sym("vec"), u];
    }
  } else if (al_truthy(xaStrIn(hn, "+", "-", "*"))) {
    if (al_truthy(xaTrAllTyP(tys, "i64"))) {
      return sym("i64");
    } else if (al_truthy(xaTrAllTyP(tys, "f64"))) {
      return sym("f64");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Resolves `ty` to a `(record ...)` / `(!record ...)` form, expanding top-level type aliases not shadowed by `tps`. */
export function xaTrRecTy(ty: unknown, tps: unknown, ctx: unknown): unknown {
  if ((ty === null)) {
    return null;
  } else if (al_truthy(xaRecTypeP(ty))) {
    return ty;
  } else if ((xaAvlGet(" ?ta", ctx) === null)) {
    return null;
  } else {
    const tvs = ((tps === null) ? null : xaAvlKeysStk([tps], null));
    const et = xaTrExpTy(ty, tvs, ctx);
    if (al_truthy(xaRecTypeP(et))) {
      return et;
    } else {
      return null;
    }
  }
}

/** Keyword name `":k"` pinned by a record lookup's literal key argument or its singleton type, else nil. */
export function xaTrRecKey(arg: unknown, kt: unknown): unknown {
  if ((pairp(arg) &&
    symbolp(head(arg)) &&
    al_equal(stringDowncase(al_str(head(arg))), "quote") &&
    pairp(tail(arg)))) {
    return xaRecKwName(nth(1n, arg));
  } else if ((pairp(kt) &&
    symbolp(head(kt)) &&
    al_equal(stringDowncase(al_str(head(kt))), "quote") &&
    pairp(tail(kt)))) {
    return xaRecKwName(nth(1n, kt));
  } else {
    return null;
  }
}

/** Value type `V` of a typed `(map K V)` / `(!map K V)` / `(&map K V)` (expanding type aliases), or nil. */
export function xaTrMapValTy(ty: unknown, tps: unknown, ctx: unknown): unknown {
  const et = ((ty === null) ? null : ((pairp(ty) &&
    al_truthy(xaProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_equal(xaListLen(ty), 3n) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(ty))), "map", "!map", "&map"))) ? ty : ((xaAvlGet(" ?ta", ctx) === null) ? null : (() => {
    const tvs = ((tps === null) ? null : xaAvlKeysStk([tps], null));
    return xaTrExpTy(ty, tvs, ctx);
  })())));
  if ((pairp(et) &&
    al_truthy(xaProperListP(et)) &&
    symbolp(head(et)) &&
    al_equal(xaListLen(et), 3n) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(et))), "map", "!map", "&map")))) {
    return xaTratFixTy(nth(2n, et), tps, ctx);
  } else {
    return null;
  }
}

/**
 * Value type inferred for `(get|map-get|get-or|map-get-or m k [d])` when `m` is a typed `(map K V)`:
 * `(? V)` for `get`/`map-get` or a literal-`nil` default, `V` for `get-or`/`map-get-or` when the default agrees.
 */
export function xaTrMapReadTy(isOr: unknown, tys: unknown, args: unknown, tps: unknown, ctx: unknown): unknown {
  const vt = (pairp(tys) ? xaTrMapValTy(head(tys), tps, ctx) : null);
  if ((vt === null)) {
    return null;
  } else {
    const isOpt = (pairp(vt) && (symbolp(head(vt)) && al_equal(stringDowncase(al_str(head(vt))), "?")));
    const darg = xaNthSafe(2n, args);
    const dty = xaNthSafe(2n, tys);
    if (((isOr === null) || (darg === null))) {
      if (al_truthy(isOpt)) {
        return vt;
      } else {
        return [sym("?"), vt];
      }
    } else if (((dty === null) || al_equal(xaTrTyKey(dty), xaTrTyKey(vt)))) {
      return vt;
    } else {
      return null;
    }
  }
}

/**
 * Field or value type inferred for `(get r k)` / `(map-get r k)` (`is-or` nil) or `(get-or r k d)` /
 * `(map-get-or r k d)` (`is-or` t) on a record type (including aliases) or a typed `(map K V)`.
 */
export function xaTrRecReadTy(isOr: unknown, tys: unknown, args: unknown, tps: unknown, ctx: unknown): unknown {
  const rty = (pairp(tys) ? xaTrRecTy(head(tys), tps, ctx) : null);
  const k = ((rty === null) ? null : xaTrRecKey(xaNthSafe(1n, args), xaNthSafe(1n, tys)));
  const f = ((k === null) ? null : xaRecFieldOf(xaRecPFields(xaRecParse(rty)), k));
  if ((f === null)) {
    if ((rty === null)) {
      return xaTrMapReadTy(isOr, tys, args, tps, ctx);
    } else {
      return null;
    }
  } else {
    const ft = xaTratFixTy(nth(2n, f), tps, ctx);
    const req = nth(1n, f);
    const opt = (
      al_bool((req === null)) &&
      (al_bool((isOr === null)) || al_bool((xaNthSafe(2n, args) === null)))
    );
    if ((al_truthy(opt) &&
      ((pairp(ft) && (symbolp(head(ft)) && al_equal(stringDowncase(al_str(head(ft))), "?"))) === null))) {
      return [sym("?"), ft];
    } else {
      return ft;
    }
  }
}

/**
 * Result type of an ordinary call: a declared return type, a constructor, an accessor, a container element read,
 * a structural record field read or a builtin. A plain generic's open return type (an ADT accessor's `a`) is
 * instantiated from the argument types at this call site, so reading a field of a `(Box i64)` yields `i64` and a
 * trait method can dispatch on it. `args` carries the call's own arguments, the only place a literal slot index
 * or record key can be read from.
 */
export function xaTrCallTy(hn0: unknown, tys: unknown, args: unknown, tps: unknown, ctx: unknown): unknown {
  const hn = xaBiName(hn0);
  const fh = xaAvlGet(("f:" + hn0), ctx);
  const mk = xaAvlGet(("mk:" + hn0), ctx);
  const vr = xaAvlGet(("var:" + hn0), ctx);
  const ac = xaAvlGet(("acc:" + hn0), ctx);
  if ((!(fh === null))) {
    const rec = tail(fh);
    if ((nth(2n, rec) === null)) {
      return nth(1n, rec);
    } else {
      return xaTrInstRet(nth(3n, rec), nth(0n, rec), tys, nth(2n, rec));
    }
  } else if ((!(mk === null))) {
    return stringToSymbol(tail(mk));
  } else if ((!(vr === null))) {
    return stringToSymbol(tail(vr));
  } else if ((!(ac === null))) {
    return tail(ac);
  } else if ((al_equal(hn, "car") && pairp(tys))) {
    return xaTrCarTy(head(tys));
  } else if ((al_equal(hn, "cdr") && pairp(tys))) {
    return xaTrCdrTy(head(tys));
  } else if ((al_truthy(xaTrElemReadHeadP(hn)) && pairp(tys))) {
    return xaTrElemReadTy(head(tys), args);
  } else if ((al_truthy(xaStrIn(hn, "get", "map-get")) && al_equal(xaListLen(args), 2n))) {
    return xaTrRecReadTy(null, tys, args, tps, ctx);
  } else if ((al_truthy(xaStrIn(hn, "get-or", "map-get-or")) && al_equal(xaListLen(args), 3n))) {
    return xaTrRecReadTy(true, tys, args, tps, ctx);
  } else {
    return xaTrxuXfTy(hn0, hn, tys, ctx);
  }
}

/**
 * Instantiates a generic function's declared return type from one call site's argument types; nil when the
 * result still mentions an unbound type parameter, exactly as an unannotated return does.
 */
export function xaTrInstRet(rawret: unknown, ps: unknown, tys: unknown, tpset: unknown): unknown {
  if ((rawret === null)) {
    return null;
  } else {
    return xaTrInstTy(rawret, xaTrUnifyParams(ps, tys, tpset, null), tpset);
  }
}

/** Binds a type parameter to the first concrete argument type that reaches its declared position. */
export function xaTrUnify(pat: unknown, ty: unknown, tpset: unknown, tyenv: unknown): unknown {
  if ((pat === null)) {
    return tyenv;
  } else if ((ty === null)) {
    return tyenv;
  } else if (symbolp(pat)) {
    const s = stringDowncase(al_str(pat));
    if ((al_truthy(xaSbHasP(s, tpset)) && (xaAvlGet(s, tyenv) === null))) {
      return xaAvlPut(s, ty, tyenv);
    } else {
      return tyenv;
    }
  } else if ((al_truthy(xaRecTypeP(pat)) && al_truthy(xaRecTypeP(ty)))) {
    return xaTrUnifyPairs(xaTrmpRecPairs(pat, ty, null), tpset, tyenv);
  } else if ((pairp(pat) && pairp(ty))) {
    return xaTrUnifyL(tail(pat), tail(ty), tpset, xaTrUnify1(head(pat), head(ty), tpset, tyenv));
  } else {
    return tyenv;
  }
}

/** Unifies label-aligned `(pattern . type)` field pairs of two record types (records are order-insensitive). */
export function xaTrUnifyPairs(prs: unknown, tpset: unknown, tyenv: unknown): unknown {
  if ((prs === null)) {
    return tyenv;
  } else {
    return xaTrUnifyPairs(tail(prs), tpset, xaTrUnify1(head(head(prs)), tail(head(prs)), tpset, tyenv));
  }
}

/** Indirection keeping `xa-tr-unify` free of non-tail direct self-recursion. */
export function xaTrUnify1(pat: unknown, ty: unknown, tpset: unknown, tyenv: unknown): unknown {
  return xaTrUnify(pat, ty, tpset, tyenv);
}

/** Unifies the tails of two type expressions position by position. */
export function xaTrUnifyL(ps: unknown, ts: unknown, tpset: unknown, tyenv: unknown): unknown {
  if ((pairp(ps) && pairp(ts))) {
    return xaTrUnifyL(tail(ps), tail(ts), tpset, xaTrUnify1(head(ps), head(ts), tpset, tyenv));
  } else {
    return tyenv;
  }
}

/** Unifies every declared parameter type of a constrained generic with its inferred argument type. */
export function xaTrUnifyParams(ps: unknown, tys: unknown, tpset: unknown, tyenv: unknown): unknown {
  if ((pairp(ps) === null)) {
    return tyenv;
  } else {
    const pty = ((pairp(head(ps)) && pairp(tail(head(ps)))) ? nth(1n, head(ps)) : null);
    const aty = (pairp(tys) ? head(tys) : null);
    return xaTrUnifyParams(tail(ps), (pairp(tys) ? tail(tys) : null), tpset, xaTrUnify(pty, aty, tpset, tyenv));
  }
}

/** Resolves each constrained type parameter to the concrete type the call site inferred. */
export function xaTrCpTypes(cps: unknown, tyenv: unknown, fname: unknown, acc: unknown): unknown {
  if ((cps === null)) {
    return reverse(acc);
  } else {
    const nm = head(head(cps));
    const hit = xaAvlGet(nm, tyenv);
    if ((hit === null)) {
      throw new Error(("Type error: cannot infer type argument " + (nm + (" of constrained generic " + fname))));
    } else {
      return xaTrCpTypes(tail(cps), tyenv, fname, cons(tail(hit), acc));
    }
  }
}

/**
 * Rejects a type argument that cannot key one generated specialization, and returns the canonical identity of
 * each: a named type's own name, or the structural key of a constructor application such as `(list i64)`.
 */
export function xaTrCpIdents(tys: unknown, cps: unknown, fname: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    const nm = xaTrTyIdent(head(tys));
    if ((nm === null)) {
      throw new Error(("Type error: type " + (xaTrTyShow(head(tys)) + (" cannot instantiate type parameter " + (head(head(cps)) + (" of " + fname))))));
    } else {
      return xaTrCpIdents(tail(tys), tail(cps), fname, cons(nm, acc));
    }
  }
}

/** The mangled name component of each type argument of one instantiation, in declaration order. */
export function xaTrCpComps(tys: unknown, cps: unknown, fname: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    const c = xaTrTyComp(head(tys));
    if ((c === null)) {
      throw new Error(("Type error: type " + (xaTrTyShow(head(tys)) + (" cannot instantiate type parameter " + (head(head(cps)) + (" of " + fname))))));
    } else {
      return xaTrCpComps(tail(tys), tail(cps), fname, cons(c, acc));
    }
  }
}

/** Binds the type parameters of a parameterized impl to the type arguments of one concrete target. */
export function xaTrZipEnv(ns: unknown, tys: unknown, acc: unknown): unknown {
  if (((ns === null) || (pairp(tys) === null))) {
    return acc;
  } else {
    return xaTrZipEnv(tail(ns), tail(tys), xaAvlPut(head(ns), head(tys), acc));
  }
}

/** The concrete type bound to each type parameter of a parameterized impl, in declaration order. */
export function xaTrEnvTys(tps: unknown, tyenv: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    const h = xaAvlGet(head(head(tps)), tyenv);
    return xaTrEnvTys(tail(tps), tyenv, cons(((h === null) ? null : tail(h)), acc));
  }
}

/**
 * Tests whether `ty` implements trait `tlow`: directly, through a registered impl of its own shape, or through
 * the parameterized impl of its constructor once every element constraint that impl declares holds in turn.
 * The recursion is bounded by the monomorphization depth cap, so a constraint chain that never bottoms out
 * fails closed here exactly as the instantiation it would have driven does.
 */
export function xaTrHasImplP(tlow: unknown, ty: unknown, ctx: unknown, d: unknown): unknown {
  const ident = xaTrTyIdent(ty);
  if ((d > xaTrDepthCap())) {
    return null;
  } else if ((al_truthy(ident) && al_truthy(xaSbHasP(("i:" + xaTrK2(tlow, ident)), ctx)))) {
    return true;
  } else {
    return xaTrHasPimplP(tlow, ty, ctx, d);
  }
}

/** Resolution of one trait obligation through the parameterized impl of the type's own constructor. */
export function xaTrHasPimplP(tlow: unknown, ty: unknown, ctx: unknown, d: unknown): unknown {
  const head_2 = ((pairp(ty) && al_truthy(xaProperListP(ty))) ? xaTrTyHead(ty) : null);
  const pr = ((head_2 === null) ? null : xaAvlGet(("p:" + xaTrK2(tlow, head_2)), ctx));
  if ((pr === null)) {
    return null;
  } else {
    const rec = tail(pr);
    const args = tail(ty);
    if ((al_equal(xaListLen(nth(1n, rec)), xaListLen(args)) === null)) {
      return null;
    } else {
      return xaTrHasCpsP(nth(0n, rec), xaTrEnvTys(nth(0n, rec), xaTrZipEnv(nth(1n, rec), args, null), null), ctx, (d + 1n));
    }
  }
}

/** Tests every element constraint of a parameterized impl against the types one target binds to it. */
export function xaTrHasCpsP(tps: unknown, tys: unknown, ctx: unknown, d: unknown): unknown {
  if ((tps === null)) {
    return true;
  } else if (al_truthy(xaTrHasTraitsP(tail(head(tps)), head(tys), ctx, d))) {
    return xaTrHasCpsP(tail(tps), tail(tys), ctx, d);
  } else {
    return null;
  }
}

/**
 * Tests every trait of one bound against a concrete element type; an element whose type stayed unknown
 * satisfies nothing.
 */
export function xaTrHasTraitsP(traits: unknown, ty: unknown, ctx: unknown, d: unknown): unknown {
  if ((traits === null)) {
    return true;
  } else if ((ty === null)) {
    return null;
  } else if (al_truthy(xaTrHasImplP(stringDowncase(head(traits)), ty, ctx, d))) {
    return xaTrHasTraitsP(tail(traits), ty, ctx, d);
  } else {
    return null;
  }
}

/** Display name of a type in a diagnostic: a declared type's own spelling, or the type expression itself. */
export function xaTrTyDispOf(ty: unknown, ctx: unknown): unknown {
  const nm = xaTrTyname(ty);
  if ((nm === null)) {
    return xaTrTyShow(ty);
  } else {
    return xaTrTypeDisp(nm, ctx);
  }
}

/**
 * Enforces every trait constraint of one type parameter against the registered impls, resolving a structured
 * type argument through the parameterized impl of its constructor.
 */
export function xaTrChkOneImpl(traits: unknown, ty: unknown, ctx: unknown): unknown {
  if ((traits === null)) {
    return true;
  } else if (al_truthy(xaTrHasImplP(stringDowncase(head(traits)), ty, ctx, 0n))) {
    return xaTrChkOneImpl(tail(traits), ty, ctx);
  } else {
    throw new Error(("Type error: type " + (xaTrTyDispOf(ty, ctx) + (" does not implement trait " + head(traits)))));
  }
}

/** Enforces the trait constraints of every type parameter of one instantiation. */
export function xaTrChkImpls(cps: unknown, tys: unknown, ctx: unknown): unknown {
  if ((cps === null)) {
    return true;
  } else {
    const _c = xaTrChkOneImpl(tail(head(cps)), head(tys), ctx);
    return xaTrChkImpls(tail(cps), tail(tys), ctx);
  }
}

/** Binds the constrained type parameters of a specialization to their concrete type arguments. */
export function xaTrBindCps(cps: unknown, tys: unknown, tyenv: unknown): unknown {
  if ((cps === null)) {
    return tyenv;
  } else {
    return xaTrBindCps(tail(cps), tail(tys), xaAvlPut(head(head(cps)), head(tys), tyenv));
  }
}

/** Tests whether one type parameter carries a trait constraint on this generic. */
export function xaTrCpMemberP(nm: unknown, cps: unknown): unknown {
  if ((cps === null)) {
    return null;
  } else if (al_equal(nm, head(head(cps)))) {
    return true;
  } else {
    return xaTrCpMemberP(nm, tail(cps));
  }
}

/** Keeps the unconstrained type parameters of a generic, which survive into the specialized header. */
export function xaTrFreeTps(alltp: unknown, cps: unknown, acc: unknown): unknown {
  if ((alltp === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrCpMemberP(head(alltp), cps))) {
    return xaTrFreeTps(tail(alltp), cps, acc);
  } else {
    return xaTrFreeTps(tail(alltp), cps, cons(head(alltp), acc));
  }
}

/** Converts a list of type-parameter names back into header symbols. */
export function xaTrSyms(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaTrSyms(tail(xs), cons(stringToSymbol(head(xs)), acc));
  }
}

/**
 * Converts effect-parameter names back into `!e` header symbols, so a specialization re-declares every effect
 * parameter its inherited capability spec still mentions.
 */
export function xaTrEffSyms(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaTrEffSyms(tail(xs), cons(stringToSymbol(("!" + head(xs))), acc));
  }
}

/** Substitutes the concrete type arguments into the declared parameter list of a specialization. */
export function xaTrSubstParams(ps: unknown, tyenv: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaTrSubstParams(tail(ps), tyenv, cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(head(p), cons(xaTratSubstSub(nth(1n, p), tyenv), tail(tail(p))))
          : p
      ),
      acc
    ));
  }
}

/**
 * Builds the canonical owner key `<fn>|<t1>|<t2>...` (each part `xa-tr-klen`, so injective) of a monomorphized instance
 * so two distinct concrete type-argument tuples whose z-encoded `<fn>__xat_...` symbols ever collide are detected.
 */
export function xaTrSpecOwnerLoop(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaTrSpecOwnerLoop(tail(names), (acc + ("|" + xaTrKlen(head(names)))));
  }
}

/**
 * Queues one monomorphized instance, rejecting z-encoded specialization name collisions and depth cap
 * overflow. `benv` carries the complete type substitution of a parameterized impl's instance, which binds
 * every type parameter of its template rather than only the constrained ones; `owner` names the module that
 * wrote such an impl, so the generated helper keeps that module's privacy.
 */
export function xaTrEnqueue(fnlow: unknown, spec: unknown, names: unknown, tyargs: unknown, benv: unknown, owner: unknown, st: unknown): unknown {
  const okey = xaTrSpecOwnerLoop(names, xaTrKlen(fnlow));
  const prev = xaAvlGet(("s:" + spec), nth(0n, st));
  if (((!(prev === null)) && al_equal(tail(prev), okey))) {
    return st;
  } else if ((!(prev === null))) {
    throw new Error(("Impl error: trait specializations " + (tail(prev) + (" and " + (okey + (" both generate " + (spec + "; rename one so the generated names stay distinct")))))));
  } else {
    const d = (nth(2n, st) + 1n);
    if ((d > xaTrDepthCap())) {
      throw new Error(("Type error: trait specialization depth exceeded while instantiating " + fnlow));
    } else {
      return [
        xaAvlPut(
          ("s:" + spec),
          okey,
          ((owner === null) ? nth(0n, st) : xaAvlPut(("so:" + spec), owner, nth(0n, st)))
        ),
        cons([fnlow, spec, tyargs, d, benv], nth(1n, st)),
        nth(2n, st)
      ];
    }
  }
}

/** Concrete type-parameter substitution of the specialization being rewritten, or nil outside one. */
export function xaTrSubOf(tps: unknown): unknown {
  const h = xaAvlGet(" ?sub", tps);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** Tests whether the rewriter is walking a template's abstract check copy. */
export function xaTrAbsP(tps: unknown): unknown {
  return xaSbHasP(" ?abs", tps);
}

/** Tests whether a template type variable carries a given trait among its declared bounds (abstract mode only). */
export function xaTrTvBoundP(nm: unknown, tlow: unknown, tps: unknown): unknown {
  const h = xaAvlGet(nm, tps);
  return ((!(h === null)) ? (pairp(tail(h)) ? xaTrEffMemberP(tlow, tail(h)) : null) : null);
}

/** Rewrites the declared type of one `(name T)` / `(name . T)` binder under a specialization's substitution. */
export function xaTrSubstBinder(v: unknown, sub: unknown): unknown {
  if (((sub === null) || (pairp(v) === null))) {
    return v;
  } else if (pairp(tail(v))) {
    return cons(head(v), cons(xaTratSubstSub(nth(1n, v), sub), tail(tail(v))));
  } else if ((tail(v) === null)) {
    return v;
  } else {
    return cons(head(v), xaTratSubstSub(tail(v), sub));
  }
}

/** Rewrites the declared types of a proper binder list (lambda parameters, `bind` binders) under a substitution. */
export function xaTrSubstPlist(ps: unknown, sub: unknown): unknown {
  if ((al_truthy(sub) && pairp(ps) && al_truthy(xaProperListP(ps)))) {
    return xaTrSubstParams(ps, sub, null);
  } else {
    return ps;
  }
}

/** Rewrites a list of argument expressions, returning `(arguments types state)`. */
export function xaTrRwArgs(xs: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown, tacc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return [reverse(acc), reverse(tacc), st];
  } else {
    const r = xaTrRwExpr(head(xs), env, xaTrmpWantClear(tps), ctx, st);
    return xaTrRwArgs(tail(xs), env, tps, ctx, nth(2n, r), cons(nth(0n, r), acc), cons(nth(1n, r), tacc));
  }
}

/** Rewrites a body form list, returning `(forms type-of-last state)`. */
export function xaTrRwBody(xs: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return [reverse(acc), null, st];
  } else {
    const r = xaTrRwExpr(head(xs), env, (pairp(tail(xs)) ? xaTrmpWantClear(tps) : tps), ctx, st);
    if (pairp(tail(xs))) {
      return xaTrRwBody(tail(xs), env, tps, ctx, nth(2n, r), cons(nth(0n, r), acc));
    } else {
      return [reverse(cons(nth(0n, r), acc)), nth(1n, r), nth(2n, r)];
    }
  }
}

/**
 * Rewrites `let` / `let*` / `par-let` bindings, extending the inference environment as it goes. Inside a
 * specialization each binder's declared type is instantiated, so `((tmp a) x)` binds `tmp` at the concrete type.
 */
export function xaTrRwBnds(bnds: unknown, ienv: unknown, benv: unknown, seq: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return [reverse(acc), benv, st];
  } else {
    const b = head(bnds);
    const v = xaTrSubstBinder((pairp(b) ? head(b) : b), xaTrSubOf(tps));
    const init = ((pairp(b) && pairp(tail(b))) ? nth(1n, b) : null);
    const nm = (symbolp(v) ? xaTrChkLocal(stringDowncase(al_str(v))) : ((pairp(v) && symbolp(head(v))) ? xaTrChkLocal(stringDowncase(al_str(head(v)))) : null));
    const dty = ((pairp(v) === null) ? null : (pairp(tail(v)) ? nth(1n, v) : ((tail(v) === null) ? null : tail(v))));
    const r = xaTrRwExpr(init, ienv, xaTrmpWantPut(tps, dty), ctx, st);
    const ity = ((nth(1n, r) === null) ? xaTrAdtFieldTy(init, ienv, ctx) : nth(1n, r));
    const ty = ((dty === null) ? ity : dty);
    const benv2 = ((nm === null) ? benv : xaAvlPut(nm, ty, benv));
    const nb = (pairp(b) ? cons(v, cons(nth(0n, r), tail(tail(b)))) : b);
    return xaTrRwBnds(tail(bnds), (al_truthy(seq) ? benv2 : ienv), benv2, seq, tps, ctx, nth(2n, r), cons(nb, acc));
  }
}

/** Rewrites `cond` clauses, joining the result types of every arm. */
export function xaTrRwCls(cls: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown, ty: unknown, first: unknown): unknown {
  if ((pairp(cls) === null)) {
    return [reverse(acc), ty, st];
  } else {
    const c = head(cls);
    const r = xaTrRwBody((pairp(c) ? c : null), env, tps, ctx, st, null);
    return xaTrRwCls(tail(cls), env, tps, ctx, nth(2n, r), cons((pairp(c) ? nth(0n, r) : c), acc), (al_truthy(first) ? nth(1n, r) : xaTrJoinTy(ty, nth(1n, r))), null);
  }
}

/**
 * Rewrites `case` clause bodies while leaving the key datums of each clause intact; `sv` names the scrutinee
 * variable when this `case` is a lowered ADT `match`, so each arm knows the variant its tag selects.
 */
export function xaTrRwCaseCls(cls: unknown, sv: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return [reverse(acc), st];
  } else {
    const c = head(cls);
    const benv = (pairp(c) ? xaTrCaseArmEnv(sv, head(c), env) : env);
    const r = xaTrRwBody((pairp(c) ? tail(c) : null), benv, tps, ctx, st, null);
    return xaTrRwCaseCls(tail(cls), sv, env, tps, ctx, nth(2n, r), cons((pairp(c) ? cons(head(c), nth(0n, r)) : c), acc));
  }
}

/** Rewrites `match` clause bodies with every pattern binder bound as an unknown local. */
export function xaTrRwMatchCls(cls: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return [reverse(acc), st];
  } else {
    const c = head(cls);
    const benv = (pairp(c) ? xaTrPatEnv([head(c)], env) : env);
    const r = xaTrRwBody((pairp(c) ? tail(c) : null), benv, tps, ctx, st, null);
    return xaTrRwMatchCls(tail(cls), env, tps, ctx, nth(2n, r), cons((pairp(c) ? cons(head(c), nth(0n, r)) : c), acc));
  }
}

/** Checks every argument of a resolved trait method call against the instantiated signature. */
export function xaTrChkArgs(ps: unknown, tys: unknown, tp: unknown, dty: unknown, mdisp: unknown, i: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    const want = xaTrSubstTp(tail(head(ps)), tp, dty);
    const got = (pairp(tys) ? head(tys) : null);
    if (((got === null) ||
      al_equal(xaTrTyKey(want), "any") ||
      al_equal(xaTrTyKey(got), xaTrTyKey(want)))) {
      return xaTrChkArgs(tail(ps), (pairp(tys) ? tail(tys) : null), tp, dty, mdisp, (i + 1n));
    } else {
      throw new Error(("Type error: argument " + (al_str((i + 1n)) + (" of trait method " + (mdisp + (" expects " + (xaTrTyShow(want) + (" but got " + xaTrTyShow(got)))))))));
    }
  }
}

/** Declared parameter types of a trait method instantiated at the receiver type. */
export function xaTrStubPtys(ps: unknown, tp: unknown, dty: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrStubPtys(tail(ps), tp, dty, cons(xaTrSubstTp(tail(head(ps)), tp, dty), acc));
  }
}

/** Typed stub parameters `((p0 T0) (p1 T1) ...)` over a list of parameter types. */
export function xaTrStubParams(ptys: unknown, i: unknown, acc: unknown): unknown {
  if ((pairp(ptys) === null)) {
    return reverse(acc);
  } else {
    return xaTrStubParams(tail(ptys), (i + 1n), cons([stringToSymbol(("p" + al_str(i))), head(ptys)], acc));
  }
}

/** Binds each argument of a stubbed call to a fresh `__xat_a<i>` temporary, returning the `let` binding list. */
export function xaTrStubTmps(args: unknown, i: unknown, acc: unknown): unknown {
  if ((pairp(args) === null)) {
    return reverse(acc);
  } else {
    return xaTrStubTmps(tail(args), (i + 1n), cons([stringToSymbol(("__xat_a" + al_str(i))), head(args)], acc));
  }
}

/**
 * Capability clause re-declaring a trait method's normalized effects (lowercase `!cap` names) on its stub type, or
 * `!pure` when it is pure (omitting the 3rd `fn` slot would leave the stub unannotated and require `!dyn` in any
 * module that also has escaping effectful closures).
 */
export function xaTrStubCaps(effs: unknown): unknown {
  if ((effs === null)) {
    return sym("!pure");
  } else if ((tail(effs) === null)) {
    return stringToSymbol(head(effs));
  } else {
    return xaTrSyms(effs, null);
  }
}

/**
 * Stands in for a trait method call on a template type variable inside the template's abstract check copy:
 *   (let ((__xat_a0 arg0) ...)
 *     (let ((__xat_stub (__xa_uniq nil (lambda ((p0 T0) ...) -> R (error ...)) '(fn (T0 ...) R !eff))))
 *       (funcall __xat_stub __xat_a0 ...)))
 * (the typed binder in the shape macro expansion gives every annotated `let`). The arguments are evaluated first,
 * outside every generated binder, and the declared function type carries the method's exact signature and
 * effects (`!pure` when pure) at that type variable, so the typechecker and capability checker see the call the
 * trait declares while no impl is chosen. The copy is never called, so the stub body never runs.
 */
export function xaTrStubCall(mrec: unknown, tp: unknown, dty: unknown, args: unknown): unknown {
  const ptys = xaTrStubPtys(nth(2n, mrec), tp, dty, null);
  const rty = xaTrSubstTp(nth(3n, mrec), tp, dty);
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

/** The binder symbols of a `let` binding list, in order. */
export function xaTrBinderSyms(bnds: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return reverse(acc);
  } else {
    return xaTrBinderSyms(tail(bnds), cons(head(head(bnds)), acc));
  }
}

/** Looks up the generated helper of one trait method at a concrete receiver type, named or structured. */
export function xaTrImplHit(tlow: unknown, dty: unknown, hn: unknown, ctx: unknown): unknown {
  const ident = xaTrTyIdent(dty);
  if ((ident === null)) {
    return null;
  } else {
    return xaAvlGet(("im:" + xaTrK3(tlow, ident, hn)), ctx);
  }
}

/**
 * Resolves a concrete trait-method call directly to its impl helper, with zero runtime dispatch. A receiver
 * typed by a type parameter is only legal inside a template's abstract check copy, and only when the trait is
 * among that variable's declared bounds; it becomes a typed stub there (`xa-tr-stub-call`). A structured
 * receiver with no impl of its own shape goes to the parameterized impl of its constructor.
 */
export function xaTrRwMethod(hn: unknown, args: unknown, tys: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  if (al_truthy(xaTrdynRecvP(tys))) {
    return xaTrdynRwCall(hn, args, tys, ctx, st);
  } else if (al_truthy(xaTrmpMpTrecP(xaTrmpTrec(tail(xaAvlGet(("m:" + hn), ctx)), ctx)))) {
    return xaTrmpRwMethod(hn, args, tys, tps, ctx, st);
  } else {
    return xaTrRwMethod1(hn, args, tys, tps, ctx, st);
  }
}

/** The Wave-T11 receiver-dispatch path of `xa-tr-rw-method`. */
export function xaTrRwMethod1(hn: unknown, args: unknown, tys: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const tlow = tail(xaAvlGet(("m:" + hn), ctx));
  const trec = tail(xaAvlGet(("t:" + tlow), ctx));
  const tdisp = nth(0n, trec);
  const tp = nth(1n, trec);
  const mrec = xaTrFindMethod(nth(2n, trec), hn);
  const ps = nth(2n, mrec);
  const mdisp = nth(1n, mrec);
  const _ar = (
    al_equal(xaListLen(args), xaListLen(ps))
      ? true
      : (() => { throw new Error(("Type error: trait method " + (mdisp + (" expects " + (al_str(xaListLen(ps)) + " arguments"))))); })()
  );
  const dty = nth(nth(5n, mrec), tys);
  const dname = xaTrTyname(dty);
  const _u = (
    (dty === null)
      ? (() => { throw new Error(("Type error: cannot infer the receiver type of trait method " + mdisp)); })()
      : true
  );
  const tvar = (al_truthy(dname) ? xaSbHasP(dname, tps) : null);
  const _tv = (
    (al_truthy(tvar) && (xaTrTvBoundP(dname, tlow, tps) === null))
      ? (() => { throw new Error(("Type error: type parameter " + (dname + (" lacks required trait constraint " + tdisp)))); })()
      : true
  );
  const rty = xaTrSubstTp(nth(3n, mrec), tp, dty);
  const _ck = xaTrChkArgs(ps, tys, tp, dty, mdisp, 0n);
  const impl = (al_truthy(tvar) ? null : xaTrImplHit(tlow, dty, hn, ctx));
  if (al_truthy(tvar)) {
    return [xaTrStubCall(mrec, tp, dty, args), rty, st];
  } else if ((!(impl === null))) {
    return [cons(stringToSymbol(tail(impl)), args), rty, st];
  } else {
    return xaTrRwBmethod(hn, args, tps, ctx, st, tlow, tdisp, tp, mrec, xaTrdynDispTy(dty, tlow, tps, ctx), rty);
  }
}

/**
 * Resolves a trait-method call whose receiver is a structured type through the parameterized impl of its
 * constructor: the impl's type parameters are bound from the receiver, every element constraint is enforced,
 * and the method template is monomorphized once per receiver type under the impl helper name of the shared
 * naming contract (`(Ord (list i64))` reaches `__xat_impl_ord_list_i64_cmp`). A recursive call on the same
 * receiver type finds that instance already queued, so the specialized body keeps its own tail recursion.
 * Inside a template's abstract check copy the call becomes a typed stub instead, once the bounds of the
 * template's own type variables are shown to cover the impl's element constraints.
 */
export function xaTrRwBmethod(hn: unknown, args: unknown, tps: unknown, ctx: unknown, st: unknown, tlow: unknown, tdisp: unknown, tp: unknown, mrec: unknown, dty: unknown, rty: unknown): unknown {
  const head_2 = ((pairp(dty) && al_truthy(xaProperListP(dty))) ? xaTrTyHead(dty) : null);
  const pr = ((head_2 === null) ? null : xaAvlGet(("p:" + xaTrK2(tlow, head_2)), ctx));
  const _im = (al_truthy(pr) ? true : ((al_truthy(head_2) && al_truthy(xaTrxuPimplRefusal(tlow, xaTrZenc(head_2), ctx))) ? xaTrxuRefused(tdisp, xaTrTyShow(dty), xaTrxuPimplRefusal(tlow, xaTrZenc(head_2), ctx)) : (() => { throw new Error(("Type error: type " + (xaTrTyDispOf(dty, ctx) + (" does not implement trait " + tdisp)))); })()));
  const rec = tail(pr);
  const targs = nth(1n, rec);
  const tas = tail(dty);
  const _ar = (
    al_equal(xaListLen(targs), xaListLen(tas))
      ? true
      : (() => { throw new Error(("Type error: type " + (xaTrTyShow(dty) + (" does not implement trait " + tdisp)))); })()
  );
  const tyenv = xaTrZipEnv(targs, tas, null);
  const itps = nth(0n, rec);
  const itys = xaTrEnvTys(itps, tyenv, null);
  if (al_truthy(xaTrAbsP(tps))) {
    const _en = xaTrChkEntail(itps, itys, tps, ctx, tdisp);
    return [xaTrStubCall(mrec, tp, dty, args), rty, st];
  } else {
    const _el = xaTrChkImpls(itps, itys, ctx);
    const _sp = xaTrChkConcSupers(xaTrAllSupers(tlow, ctx), dty, tdisp, ctx);
    const comp = xaTrTyComp(dty);
    const _c = (
      (comp === null)
        ? (() => { throw new Error(("Type error: type " + (xaTrTyShow(dty) + (" cannot instantiate trait " + tdisp)))); })()
        : true
    );
    const tmpl = xaTrBimplName(tlow, xaTrZenc(head_2), hn);
    const own = xaAvlGet(("io:" + tmpl), ctx);
    const spec = xaTrImplNameC(tlow, comp, hn);
    const st1 = xaTrEnqueue(tmpl, spec, [xaTrTyIdent(dty)], itys, tyenv, ((own === null) ? null : tail(own)), st);
    return [cons(stringToSymbol(spec), args), rty, st1];
  }
}

/**
 * Re-checks every supertrait obligation at the concrete type one parameterized impl is instantiated for. Pass
 * A proves the obligation structurally over the whole constructor; this proves it again for the exact element
 * types the call supplies, so `(cmp (list (make-NoEq 1)) ...)` is rejected when `NoEq` has no `Eq` impl even
 * though `(list a)` does have one for every `a` that is `Eq`.
 */
export function xaTrChkConcSupers(ss: unknown, dty: unknown, tdisp: unknown, ctx: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy(xaTrHasImplP(head(ss), dty, ctx, 0n))) {
    return xaTrChkConcSupers(tail(ss), dty, tdisp, ctx);
  } else {
    throw new Error(("Type error: type " + (xaTrTyShow(dty) + (" must implement supertrait " + (xaTrTraitDisp(head(ss), ctx) + (" required by " + tdisp))))));
  }
}

/** Requires every trait of a callee constraint among the bounds of the template type variable bound to it. */
export function xaTrChkTvTraits(traits: unknown, nm: unknown, tps: unknown): unknown {
  if ((traits === null)) {
    return true;
  } else if (al_truthy(xaTrTvBoundP(nm, stringDowncase(head(traits)), tps))) {
    return xaTrChkTvTraits(tail(traits), nm, tps);
  } else {
    throw new Error(("Type error: type parameter " + (nm + (" lacks required trait constraint " + head(traits)))));
  }
}

/**
 * Entailment of one constraint by an open type argument inside a template's abstract check copy: the type's
 * constructor must carry a parameterized impl of the trait. The impl's own element constraints are enforced
 * when an instance is built, at the concrete types the caller supplies there.
 */
export function xaTrChkAbsTraits(traits: unknown, ty: unknown, ctx: unknown): unknown {
  const h = ((pairp(ty) && al_truthy(xaProperListP(ty))) ? xaTrTyHead(ty) : null);
  if ((h === null)) {
    throw new Error(("Type error: type " + (xaTrTyShow(ty) + " cannot instantiate a trait-constrained type parameter")));
  } else {
    return xaTrChkAbsLoop(traits, ty, h, ctx);
  }
}

/** Checks one open type argument against each trait of a bound, by the parameterized impls of its constructor. */
export function xaTrChkAbsLoop(traits: unknown, ty: unknown, h: unknown, ctx: unknown): unknown {
  if ((traits === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(("p:" + xaTrK2(stringDowncase(head(traits)), h)), ctx))) {
    return xaTrChkAbsLoop(tail(traits), ty, h, ctx);
  } else {
    throw new Error(("Type error: type " + (xaTrTyShow(ty) + (" does not implement trait " + head(traits)))));
  }
}

/**
 * Checks the trait constraints of one constrained generic call made inside a template's abstract check copy: a
 * type argument that is one of the template's own type variables must carry every trait the callee requires
 * (bounded polymorphism), a concrete one must be a named type implementing each of them, and a structured one
 * must have a parameterized impl of each.
 */
export function xaTrChkEntail(cps: unknown, tys: unknown, tps: unknown, ctx: unknown, fname: unknown): unknown {
  if ((cps === null)) {
    return true;
  } else {
    const ty = head(tys);
    const nm = xaTrTyname(ty);
    const _c = ((al_truthy(nm) && al_truthy(xaSbHasP(nm, tps))) ? xaTrChkTvTraits(tail(head(cps)), nm, tps) : ((!(nm === null)) ? xaTrChkOneImpl(tail(head(cps)), ty, ctx) : (pairp(ty) ? xaTrChkAbsTraits(tail(head(cps)), ty, ctx) : (() => { throw new Error(("Type error: type " + (xaTrTyShow(ty) + (" cannot instantiate type parameter " + (head(head(cps)) + (" of " + fname)))))); })())));
    return xaTrChkEntail(tail(cps), tail(tys), tps, ctx, fname);
  }
}

/**
 * Rewrites a call of a constrained generic to its monomorphized instance, queueing the instance. Inside a
 * template's abstract check copy the call goes to the callee's own check copy instead, once the bounds of the
 * template's type variables are shown to cover the callee's constraints; no instance is queued from there.
 */
export function xaTrRwGeneric(hn: unknown, args: unknown, tys: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  return xaTrmpRwGeneric(hn, args, tys, tps, ctx, st);
}

/** Tests whether a substituted type still mentions an unbound type parameter, making it unusable. */
export function xaTrTyOpenP(ty: unknown, tpset: unknown): unknown {
  return xaTrTyOpenLoop([ty], tpset);
}

/** Explicit-stack scan for leftover type parameters inside a substituted type expression. */
export function xaTrTyOpenLoop(stk: unknown, tpset: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaTrTyOpenLoop(rem, tpset);
    } else if (symbolp(x)) {
      if (al_truthy(xaSbHasP(stringDowncase(al_str(x)), tpset))) {
        return true;
      } else {
        return xaTrTyOpenLoop(rem, tpset);
      }
    } else if (pairp(x)) {
      return xaTrTyOpenLoop(cons(head(x), cons(tail(x), rem)), tpset);
    } else {
      return xaTrTyOpenLoop(rem, tpset);
    }
  }
}

/** Rewrites one call form, resolving trait methods and constrained generics by their argument types. */
export function xaTrRwCall(hn: unknown, e: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const r = xaTrmpRwCallArgs(hn, tail(e), env, tps, ctx, st);
  if (al_truthy(xaTrEnvHasP(hn, env))) {
    return [cons(head(e), nth(0n, r)), null, nth(2n, r)];
  } else if (al_truthy(xaSbHasP(("f:" + hn), ctx))) {
    return xaTrdynNullWrap(hn, r, e, env, tps, ctx);
  } else if (al_truthy(xaSbHasP(("m:" + hn), ctx))) {
    return xaTrRwMethod(hn, nth(0n, r), nth(1n, r), tps, ctx, nth(2n, r));
  } else if (al_truthy(xaSbHasP(("g:" + hn), ctx))) {
    return xaTrRwGeneric(hn, nth(0n, r), nth(1n, r), tps, ctx, nth(2n, r));
  } else if ((stringFind(hn, "__xat__chk", 0n) >= 0n)) {
    throw new Error(("Trait error: forbidden internal compiler name " + (hn + ": a template check copy is never callable")));
  } else {
    return xaTrdynNullWrap(hn, r, e, env, tps, ctx);
  }
}

/**
 * Rewrites a `lambda`, binding its parameters before walking the body. Inside a specialization the parameter and
 * return annotations are instantiated at the concrete types.
 */
export function xaTrRwLambda(hd: unknown, args: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const lh = xaParseLambdaHdr(args);
  const sub = xaTrSubOf(tps);
  const lps = xaTrSubstPlist(nth(0n, lh), sub);
  const lret = ((sub === null) ? nth(3n, lh) : xaTratSubstSub(nth(3n, lh), sub));
  const benv = xaTrParamsEnv(lps, env);
  const r = xaTrRwBody(nth(4n, lh), benv, xaTrmpWantPut(tps, (al_truthy(nth(2n, lh)) ? lret : null)), ctx, st, null);
  const pfx = (al_truthy(nth(2n, lh)) ? [hd, lps, sym("->"), lret] : [hd, lps]);
  return [xaAppendFast(pfx, nth(0n, r)), null, nth(2n, r)];
}

/**
 * Positional value types produced by a `bind`/`mv-let` producer type (`(values T1 T2 ...)` -> `(T1 T2 ...)`,
 * any other concrete type -> `(T)`, nil -> nil), expanding top-level aliases when needed.
 */
export function xaTrValuesTys(pty: unknown, tps: unknown, ctx: unknown): unknown {
  if ((pty === null)) {
    return null;
  } else {
    const et = ((pairp(pty) && symbolp(head(pty)) && al_equal(stringDowncase(al_str(head(pty))), "values")) ? pty : ((xaAvlGet(" ?ta", ctx) === null) ? pty : xaTrExpTy(pty, ((tps === null) ? null : xaAvlKeysStk([tps], null)), ctx)));
    if ((pairp(et) &&
      al_truthy(xaProperListP(et)) &&
      symbolp(head(et)) &&
      al_equal(stringDowncase(al_str(head(et))), "values"))) {
      return tail(et);
    } else {
      return [et];
    }
  }
}

/**
 * Binds `bind`/`mv-let` parameters into `env`, keeping explicit `(x T)` annotations and filling bare binders
 * from the producer's positional `(values T1 T2 ...)` types `ptys`.
 */
export function xaTrBindParamsEnv(ps: unknown, ptys: unknown, env: unknown): unknown {
  if ((pairp(ps) === null)) {
    return env;
  } else {
    const p = head(ps);
    const nm = (symbolp(p) ? xaTrChkLocal(stringDowncase(al_str(p))) : ((pairp(p) && symbolp(head(p))) ? xaTrChkLocal(stringDowncase(al_str(head(p)))) : null));
    const pty = (pairp(ptys) ? head(ptys) : null);
    const ty = ((pairp(p) && pairp(tail(p))) ? nth(1n, p) : pty);
    return xaTrBindParamsEnv(tail(ps), (pairp(ptys) ? tail(ptys) : null), ((nm === null) ? env : xaAvlPut(nm, ty, env)));
  }
}

/**
 * Rewrites `bind` / `mv-let`: the producer under the enclosing scope, the body with every bare or typed `(x T)`
 * binder in scope (declared type or positional type from `(values ...)`), taking the body's type.
 */
export function xaTrRwBind(hd: unknown, args: unknown, e: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  if (((pairp(args) && pairp(tail(args))) === null)) {
    return [e, null, st];
  } else {
    const bnds = xaTrSubstPlist(head(args), xaTrSubOf(tps));
    const rp = xaTrRwExpr(nth(1n, args), env, xaTrmpWantPut(tps, xaTrmpValuesWant(bnds)), ctx, st);
    const ptys = xaTrValuesTys(nth(1n, rp), tps, ctx);
    const benv = (al_truthy(xaProperListP(bnds)) ? xaTrBindParamsEnv(bnds, ptys, env) : xaTrPatEnv([bnds], env));
    const r = xaTrRwBody(tail(tail(args)), benv, tps, ctx, nth(2n, rp), null);
    return [cons(hd, cons(bnds, cons(nth(0n, rp), nth(0n, r)))), nth(1n, r), nth(2n, r)];
  }
}

/**
 * Rewrites `__xa_uniq`, instantiating its quoted type annotation inside a specialization or normalizing any
 * associated-type projection it carries, and failing closed if an unresolved projection remains.
 */
export function xaTrRwUniq(hd: unknown, args: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  if (al_truthy(xaMtyMarkerSpec(args))) {
    return xaTrRwMtyMarker(hd, args, env, tps, ctx, st);
  } else {
    return xaTrRwUniqAnn(hd, args, env, tps, ctx, st);
  }
}

/**
 * Rewrites a Wave-T18 pattern marker: the quoted spec gets the specialization's substitution (types inside type
 * patterns), the wrapped code is rewritten, and the local inferencer learns the binder's type from the spec.
 */
export function xaTrRwMtyMarker(hd: unknown, args: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const spec = xaMtyMarkerSpec(args);
  const sub = xaTrSubOf(tps);
  const nspec = (al_truthy(sub) ? xaTratSubstSub(spec, sub) : spec);
  const r = xaTrRwExpr(nth(1n, args), env, xaTrmpWantClear(tps), ctx, st);
  return [[hd, null, nth(0n, r), null, [sym("quote"), nspec]], xaTrMtyTy(nspec, nth(1n, r), env), nth(2n, r)];
}

/**
 * Raw type the local inferencer gives a marker: a type pattern's type (the wrapped type for `any`), the
 * non-`nil` part for `__xa_nn`, a single static descriptor's type for `__xa_msrc`, else the wrapped type.
 */
export function xaTrMtyTy(spec: unknown, ity: unknown, env: unknown): unknown {
  const hd = al_str(head(spec));
  if (al_equal(hd, "__xa_mty")) {
    return xaTrMtyClip(spec, ity);
  } else if (al_equal(hd, "__xa_nn")) {
    if (al_equal(xaMpatHn(ity), "?")) {
      return nth(1n, ity);
    } else {
      return ity;
    }
  } else if (al_equal(hd, "__xa_msrc")) {
    if ((pairp(tail(spec)) && (tail(tail(spec)) === null))) {
      return xaTrSdxTy(nth(1n, spec), env);
    } else {
      return null;
    }
  } else if (al_equal(hd, "__xa_many")) {
    return null;
  } else {
    return ity;
  }
}

/**
 * Raw type of a static descriptor (a variable, a type-pattern marker or a record field marker), else nil: the
 * marker path down to the root variable is collected, then applied innermost first.
 */
export function xaTrSdxTy(sdx: unknown, env: unknown): unknown {
  return xaTrSdxPath(sdx, null, env);
}

/** Collects the marker path of a descriptor (innermost step first) and types its root. */
export function xaTrSdxPath(sdx: unknown, ops: unknown, env: unknown): unknown {
  const spec = ((pairp(sdx) && al_equal(head(sdx), sym("__xa_uniq"))) ? xaMtyMarkerSpec(tail(sdx)) : null);
  if ((symbolp(sdx) && (!(sdx === null)))) {
    return xaTrSdxApply(ops, xaTrEnvTy(al_str(sdx), env));
  } else if ((spec === null)) {
    return null;
  } else if (al_equal(al_str(head(spec)), "__xa_mty")) {
    return xaTrSdxPath(nth(2n, sdx), cons(spec, ops), env);
  } else if (al_equal(al_str(head(spec)), "__xa_mfld")) {
    return xaTrSdxPath(nth(1n, spec), cons(spec, ops), env);
  } else {
    return null;
  }
}

/** Applies collected descriptor steps to a root type. */
export function xaTrSdxApply(ops: unknown, ty: unknown): unknown {
  if ((ops === null)) {
    return ty;
  } else if (al_equal(al_str(head(head(ops))), "__xa_mty")) {
    return xaTrSdxApply(tail(ops), xaTrMtyClip(head(ops), ty));
  } else {
    return xaTrSdxApply(tail(ops), xaTrFieldTy(ty, al_str(nth(2n, head(ops))), al_str(nth(3n, head(ops)))));
  }
}

/**
 * Raw type of a type-pattern marker over a value of raw type `ity`: the pattern's type, or for `any` (a binder arm)
 * `ity` without its `?` once an earlier unguarded arm matched `nil`.
 */
export function xaTrMtyClip(spec: unknown, ity: unknown): unknown {
  if (((symbolp(nth(1n, spec)) && al_equal(stringDowncase(al_str(nth(1n, spec))), "any")) === null)) {
    return nth(1n, spec);
  } else if ((al_equal(xaMpatHn(ity), "?") && al_truthy(xaMpatMemberEqualP(["nil"], nth(2n, spec))))) {
    return nth(1n, ity);
  } else {
    return ity;
  }
}

/** Raw type of field `k` (mode "req" / "opt" / "dflt") of a raw record or map type, else nil. */
export function xaTrFieldTy(ty: unknown, k: unknown, mode: unknown): unknown {
  if (al_truthy(xaRecTypeP(ty))) {
    const f = assoc(k, xaRecPFields(xaRecParse(ty)));
    if ((f === null)) {
      return null;
    } else if ((al_equal(mode, "opt") && (nth(1n, f) === null))) {
      return [sym("?"), nth(2n, f)];
    } else {
      return nth(2n, f);
    }
  } else if ((al_equal(xaMpatHn(ty), "map") && al_equal(xaListLen(ty), 3n))) {
    if (al_equal(mode, "opt")) {
      return [sym("?"), nth(2n, ty)];
    } else {
      return nth(2n, ty);
    }
  } else {
    return null;
  }
}

/** Rewrites `__xa_uniq` with a quoted type annotation (see `xa-tr-rw-uniq`). */
export function xaTrRwUniqAnn(hd: unknown, args: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const q0 = xaNthSafe(2n, args);
  const qq = (pairp(q0) && (symbolp(head(q0)) && (al_equal(al_str(head(q0)), "quote") && pairp(tail(q0)))));
  const sub = xaTrSubOf(tps);
  const qt = (
    al_truthy(qq)
      ? (al_truthy(sub) ? xaTratSubstSub(nth(1n, q0), sub) : xaTratFixTy(nth(1n, q0), tps, ctx))
      : null
  );
  const _up = (
    (al_truthy(qq) && al_truthy(xaTratHasProjP(qt, ctx)))
      ? (() => { throw new Error(("Type error: cannot resolve associated type projection " + formatSexp(qt))); })()
      : true
  );
  const r = xaTrmpRwArgsW(
    args,
    [null, (al_truthy(qq) ? xaTratFixTy(qt, tps, ctx) : null)],
    null,
    null,
    env,
    xaTrmpWantClear(tps),
    ctx,
    st,
    null,
    null
  );
  const chg = (al_truthy(qq) ? (al_truthy(sub) ? sub : xaTratHasProjP(nth(1n, q0), ctx)) : null);
  const q = (al_truthy(chg) ? [sym("quote"), qt] : q0);
  const ra = nth(0n, r);
  const na = (al_truthy(chg) ? cons(head(ra), cons(nth(1n, ra), cons(q, tail(tail(tail(ra)))))) : ra);
  return [cons(hd, na), (al_truthy(qq) ? nth(1n, q) : xaNthSafe(1n, nth(1n, r))), nth(2n, r)];
}

/** Rewrites one compound form, dispatching the binding forms before ordinary calls. */
export function xaTrRwForm(hd: unknown, hn: unknown, args: unknown, e: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  if (al_truthy(xaStrIn(hn, "quote", "__xa_vec_lit"))) {
    return [e, (al_equal(hn, "quote") ? xaTrQuoteTy(args) : sym("vec")), st];
  } else if (al_truthy(xaStrIn(hn, "let", "let*", "par-let"))) {
    const seq = al_equal(hn, "let*");
    const rb = xaTrRwBnds(head(args), env, env, seq, xaTrmpWantClear(tps), ctx, st, null);
    const r = xaTrRwBody(tail(args), nth(1n, rb), tps, ctx, nth(2n, rb), null);
    return [cons(hd, cons(nth(0n, rb), nth(0n, r))), nth(1n, r), nth(2n, r)];
  } else if (al_equal(hn, "lambda")) {
    return xaTrRwLambda(hd, args, env, tps, ctx, st);
  } else if (al_truthy(xaStrIn(hn, "mv-let", "bind"))) {
    return xaTrRwBind(hd, args, e, env, tps, ctx, st);
  } else if (al_equal(hn, "if")) {
    const r = xaTrmpRwIfArgs(args, env, tps, ctx, st);
    return [
      cons(hd, nth(0n, r)),
      (al_equal(xaListLen(args), 3n) ? xaTrJoinTy(nth(1n, nth(1n, r)), nth(2n, nth(1n, r))) : null),
      nth(2n, r)
    ];
  } else if (al_equal(hn, "cond")) {
    const r = xaTrRwCls(args, env, tps, ctx, st, null, null, true);
    return [cons(hd, nth(0n, r)), nth(1n, r), nth(2n, r)];
  } else if (al_equal(hn, "case")) {
    const rk = xaTrRwExpr(head(args), env, xaTrmpWantClear(tps), ctx, st);
    const r = xaTrRwCaseCls(tail(args), xaTrCaseTagVar(head(args)), env, tps, ctx, nth(2n, rk), null);
    return [cons(hd, cons(nth(0n, rk), nth(0n, r))), null, nth(1n, r)];
  } else if (al_equal(hn, "match")) {
    const rk = xaTrRwExpr(head(args), env, xaTrmpWantClear(tps), ctx, st);
    const r = xaTrRwMatchCls(tail(args), env, tps, ctx, nth(2n, rk), null);
    return [cons(hd, cons(nth(0n, rk), nth(0n, r))), null, nth(1n, r)];
  } else if (al_equal(hn, "recv-match")) {
    const r = xaTrRwMatchCls(args, env, tps, ctx, st, null);
    return [cons(hd, nth(0n, r)), null, nth(1n, r)];
  } else if (al_truthy(xaStrIn(hn, "progn", "with-arena", "catch-return"))) {
    const r = xaTrRwBody(args, env, tps, ctx, st, null);
    return [cons(hd, nth(0n, r)), nth(1n, r), nth(2n, r)];
  } else if ((al_equal(hn, "__xa_uniq") && al_truthy(xaTrdynMspec(args)))) {
    return xaTrdynRwMarker(hd, args, st);
  } else if (al_equal(hn, "__xa_uniq")) {
    return xaTrRwUniq(hd, args, env, tps, ctx, st);
  } else if ((al_equal(hn, "pack-dyn") && al_truthy(xaTrdynPackFormP(cons(hd, args))))) {
    return xaTrdynRwPack(args, env, tps, ctx, st);
  } else {
    return xaTrRwCall(hn, e, env, tps, ctx, st);
  }
}

/**
 * Receiver type of an integer literal during trait dispatch, matching `xa-typ-int-lit-type` exactly: a 61-bit
 * fixnum is `i64`; a BigInt literal still inside the signed 64-bit window stays unknown, because the
 * `allowbig` codegen path legitimately takes one where an `i64` is declared; anything wider is the exact
 * `int`, so `(sq 1000000000000000000000000)` dispatches to `(impl (Dbl int) ...)` instead of failing to infer
 * a receiver at all.
 */
export function xaTrLitTy(e: unknown): unknown {
  if (al_truthy(xaFixnumFits(e))) {
    return sym("i64");
  } else if (((e >= -9223372036854775808n) && (e <= 9223372036854775807n))) {
    return null;
  } else {
    return sym("int");
  }
}

/** Rewrites one expression, returning `(rewritten-form inferred-type state)`. */
export function xaTrRwExpr(e: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  if ((e === null)) {
    return [e, null, st];
  } else if (stringp(e)) {
    return [e, sym("str"), st];
  } else if (f64p(e)) {
    return [e, sym("f64"), st];
  } else if (numberp(e)) {
    return [e, xaTrLitTy(e), st];
  } else if (symbolp(e)) {
    const s = stringDowncase(al_str(e));
    if ((al_truthy(xaSbHasP(("m:" + s), ctx)) && (xaTrEnvHasP(s, env) === null))) {
      throw new Error(("Unbound variable: " + s));
    } else {
      return [e, (al_equal(s, "t") ? sym("bool") : xaTrEnvTy(s, env)), st];
    }
  } else if ((pairp(e) === null)) {
    return [e, null, st];
  } else if ((symbolp(head(e)) === null)) {
    const r = xaTrRwArgs(e, env, tps, ctx, st, null, null);
    return [nth(0n, r), null, nth(2n, r)];
  } else {
    return xaTrRwForm(head(e), stringDowncase(al_str(head(e))), tail(e), e, env, tps, ctx, st);
  }
}

/** Validates a `(a Trait ...)` constraint list and returns its trait names. */
export function xaTrCnames(xs: unknown, fname: unknown, nm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) && symbolp(head(xs)) && (al_bool((head(xs) === null)) === null))) {
    return xaTrCnames(tail(xs), fname, nm, cons(al_str(head(xs)), acc));
  } else {
    throw new Error(("Type error: invalid trait constraint on type parameter " + (nm + (" of " + fname))));
  }
}

/** Collects the trait-constrained type parameters of one `def` header in declaration order. */
export function xaTrHdrCparams(ps: unknown, fname: unknown, acc: unknown): unknown {
  if (((pairp(ps) === null) || al_truthy(xaTrmpKwP(head(ps))))) {
    return reverse(acc);
  } else if (pairp(head(ps))) {
    return xaTrHdrCparams(tail(ps), fname, cons(
      cons(
        stringDowncase(al_str(head(head(ps)))),
        xaTrCnames(tail(head(ps)), fname, al_str(head(head(ps))), null)
      ),
      acc
    ));
  } else {
    return xaTrHdrCparams(tail(ps), fname, acc);
  }
}

/** Fails closed when a constraint names a trait the program never declared. */
export function xaTrChkTraits(traits: unknown, nm: unknown, fname: unknown, ctx: unknown): unknown {
  if ((traits === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(("t:" + stringDowncase(head(traits))), ctx))) {
    return xaTrChkTraits(tail(traits), nm, fname, ctx);
  } else {
    throw new Error(("Type error: unknown trait " + (head(traits) + (" in constraint on type parameter " + (nm + (" of " + fname))))));
  }
}

/** Validates every constraint of one constrained generic header. */
export function xaTrChkCparams(cps: unknown, fname: unknown, ctx: unknown): unknown {
  if ((cps === null)) {
    return true;
  } else {
    const _c = xaTrChkTraits(tail(head(cps)), head(head(cps)), fname, ctx);
    return xaTrChkCparams(tail(cps), fname, ctx);
  }
}

/**
 * Bounds of one constrained type parameter with the transitive supertraits of each declared bound appended, so
 * a `(a Ord)` parameter of a generic whose trait declares `:super (Eq a)` also carries `Eq`: its body may call
 * a supertrait method on `a` directly and pass `a` on to a generic constrained by the supertrait alone.
 */
export function xaTrCloseBounds(traits: unknown, ctx: unknown): unknown {
  return xaTrCloseBoundsLoop(traits, ctx, reverse(traits));
}

/** Appends the supertrait closure of each declared bound onto the reversed bound list. */
export function xaTrCloseBoundsLoop(todo: unknown, ctx: unknown, acc: unknown): unknown {
  if ((todo === null)) {
    return reverse(acc);
  } else {
    return xaTrCloseBoundsLoop(tail(todo), ctx, xaTrPushSupers(xaTrAllSupers(stringDowncase(head(todo)), ctx), ctx, acc));
  }
}

/** Pushes one supertrait closure onto a reversed bound list, skipping the traits it already names. */
export function xaTrPushSupers(ss: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    return xaTrPushSupers(tail(ss), ctx, (
      al_truthy(xaTrEffMemberP(head(ss), xaTrLowList(acc, null)))
        ? acc
        : cons(xaTrTraitDisp(head(ss), ctx), acc)
    ));
  }
}

/** Closes the bounds of every constrained type parameter of one generic header under supertraits. */
export function xaTrCpsWithSupers(cps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((cps === null)) {
    return reverse(acc);
  } else {
    return xaTrCpsWithSupers(tail(cps), ctx, cons(cons(head(head(cps)), xaTrCloseBounds(tail(head(cps)), ctx)), acc));
  }
}

/**
 * Records one definition as either a constrained generic template or a plain callable signature. Slot 11 keeps
 * the header's effect parameters, which `xa-parse-fn-hdr` reports apart from the type parameters of slot 10 and
 * which every specialization must re-declare for its own `!e` capability spec to parse. A method template of a
 * parameterized impl is always recorded as a template, even when the impl constrains none of its type
 * parameters, so one worklist monomorphizes constrained and unconstrained blanket impls alike.
 */
export function xaTrAddSig(f: unknown, ctx: unknown): unknown {
  const hdr = nth(1n, f);
  const hi = xaParseFnHdr(hdr, "Function error");
  const fname = nth(0n, hi);
  const alltp = nth(2n, hi);
  const eps = nth(3n, hi);
  const tpset = xaStrListToAvl(alltp, null);
  const cps0 = (pairp(hdr) ? xaTrHdrCparams(tail(hdr), fname, null) : null);
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const ret = (al_truthy(nth(0n, sig)) ? nth(1n, sig) : null);
  const _c = xaTrChkCparams(cps0, fname, ctx);
  const _sh = xaTrefChkShorthand(cps0, fname, ctx);
  const gc = (
    (al_truthy(xaTrBimplNameP(fname)) &&
      ((pairp(hdr) ? xaTrmpSplitWhere(tail(hdr)) : null) === null))
      ? [cps0, null, null]
      : xaTrmpGenericCons(hdr, fname, alltp, cps0, nth(2n, f), ret, ctx)
  );
  const cps1 = head(gc);
  if (((cps1 === null) && (xaTrBimplNameP(fname) === null))) {
    return xaAvlPut(
      ("f:" + fname),
      [nth(2n, f), (al_truthy(xaTrTyOpenP(ret, tpset)) ? null : ret), tpset, ret],
      ctx
    );
  } else {
    return xaAvlPut(
      ("g:" + fname),
      [
        head(f),
        hdr,
        nth(2n, f),
        nth(0n, sig),
        nth(1n, sig),
        nth(2n, sig),
        nth(3n, sig),
        nth(4n, sig),
        xaTrCpsWithSupers(cps1, ctx, null),
        tpset,
        alltp,
        eps,
        nth(1n, gc),
        nth(2n, gc),
        xaTrefHdrEcons(hdr, eps, fname, ctx)
      ],
      ctx
    );
  }
}

/**
 * Collects every definition signature of the expanded program before monomorphization runs, reading a definition
 * left wrapped by module flattening through its `__xa_mod_top` wrapper, and records macro and FFI import names
 * (`x:`) so no trait method can take one.
 */
export function xaTrCollectSigs(forms: unknown, ctx: unknown): unknown {
  if ((forms === null)) {
    return ctx;
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) &&
        al_equal(head(f0), sym("__xa_mod_top")) &&
        pairp(tail(f0)) &&
        pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    const hn = ((pairp(f) && symbolp(head(f))) ? stringDowncase(al_str(head(f))) : "");
    if ((al_truthy(xaStrIn(hn, "defun", "defun-local", "def", "def-")) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      return xaTrCollectSigs(tail(forms), xaTrAddSig(f, ctx));
    } else if ((al_truthy(xaStrIn(hn, "defmacro", "extern-c")) &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      (!(nth(1n, f) === null)))) {
      return xaTrCollectSigs(tail(forms), xaAvlPut(("x:" + stringDowncase(al_str(nth(1n, f)))), true, ctx));
    } else {
      return xaTrCollectSigs(tail(forms), ctx);
    }
  }
}

/** Lowercase names of the top-level `defmacro` forms of a program. */
export function xaTrMacroNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    pairp(tail(head(forms))) &&
    al_equal(stringDowncase(al_str(head(head(forms)))), "defmacro") &&
    symbolp(nth(1n, head(forms))) &&
    (!(nth(1n, head(forms)) === null)))) {
    return xaTrMacroNames(tail(forms), xaAvlPut(stringDowncase(al_str(nth(1n, head(forms)))), true, acc));
  } else {
    return xaTrMacroNames(tail(forms), acc);
  }
}

/**
 * First `(method . trait)` of the top-level `trait` forms (and of the `__xa_trait_meta` records seeded from sibling
 * interfaces) whose method name is a user macro, or nil.
 */
export function xaTrMacroHit(forms: unknown, mset: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) && symbolp(head(head(forms))) && pairp(tail(head(forms))))) {
    const f = head(forms);
    const hn = stringDowncase(al_str(head(f)));
    const hit = ((al_equal(hn, "trait") && pairp(nth(1n, f)) && symbolp(head(nth(1n, f)))) ? xaTrMacroHitMs(tail(tail(f)), stringDowncase(al_str(head(nth(1n, f)))), mset, null) : ((al_truthy(xaStrIn(hn, "__xa_trait_meta", "__xa_trait_meta2")) &&
      pairp(tail(tail(tail(tail(f))))) &&
      stringp(nth(1n, f))) ? xaTrMacroHitMs(xaAppendFast(nth(4n, f), xaNthSafe(6n, f)), nth(1n, f), mset, true) : null));
    if ((hit === null)) {
      return xaTrMacroHit(tail(forms), mset);
    } else {
      return hit;
    }
  } else {
    return xaTrMacroHit(tail(forms), mset);
  }
}

/** First method of one trait's method list (source signatures, or metadata tuples when `meta`) named like a macro. */
export function xaTrMacroHitMs(ms: unknown, tlow: unknown, mset: unknown, meta: unknown): unknown {
  if ((pairp(ms) === null)) {
    return null;
  } else {
    const m = head(ms);
    const nm = ((al_truthy(meta) && pairp(m) && stringp(head(m))) ? stringDowncase(head(m)) : (((meta === null) && al_truthy(xaTrmpAssocEntryP(m)) && pairp(tail(m)) && symbolp(nth(1n, m))) ? stringDowncase(al_str(nth(1n, m))) : (((meta === null) && pairp(m) && symbolp(head(m)) && (!(head(m) === null))) ? stringDowncase(al_str(head(m))) : null)));
    if ((al_truthy(nm) && al_truthy(xaSbHasP(nm, mset)))) {
      return cons(nm, tlow);
    } else {
      return xaTrMacroHitMs(tail(ms), tlow, mset, meta);
    }
  }
}

/** Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is in `mset`. */
export function xaTrChkMacroSet(forms: unknown, ifm: unknown, mset: unknown): unknown {
  if ((mset === null)) {
    return true;
  } else {
    const hit = xaTrMacroHit(((ifm === null) ? forms : xaAppendFast(forms, ifm)), mset);
    if ((hit === null)) {
      return true;
    } else {
      throw new Error(("Trait error: method " + (head(hit) + (" of trait " + (tail(hit) + (" collides with the definition of " + (head(hit) + " in this unit")))))));
    }
  }
}

/**
 * Rejects a trait method named like a user macro before user macros are expanded and stripped: the macro would
 * silently rewrite every call of the method (and, through a seeded trait, a sibling unit's method) into its
 * expansion. Runs on the forms `xa-expand-user-macros-if` receives, with the sibling interface's metadata.
 */
export function xaTrChkMacroCollide(forms: unknown, ifm: unknown): unknown {
  return xaTrChkMacroSet(forms, ifm, xaTrMacroNames(forms, null));
}

/**
 * Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is bound by an
 * unqualified top-level `(import ...)` in `unqual` (`name -> (mod . "mod/name")`).
 */
export function xaTrChkUnqualImports(forms: unknown, ifm: unknown, unqual: unknown): unknown {
  if ((unqual === null)) {
    return true;
  } else {
    const hit = xaTrMacroHit(((ifm === null) ? forms : xaAppendFast(forms, ifm)), unqual);
    if ((hit === null)) {
      return true;
    } else {
      const uhit = xaAvlGet(head(hit), unqual);
      const qn = ((uhit === null) ? head(hit) : tail(tail(uhit)));
      throw new Error(("Trait error: method " + (head(hit) + (" of trait " + (tail(hit) + (" collides with imported " + (qn + " in this unit")))))));
    }
  }
}

/**
 * Fails closed when a trait method takes the name of a definition, macro or FFI import of this unit (generated
 * struct and ADT helpers included), or a builtin, module-qualified or reserved name. A trait seeded from a
 * sibling unit's interface is checked as well: calls resolve by head name, so such a method would silently
 * capture every call of the existing function in this unit, a private `def-` helper or a builtin alike.
 */
export function xaTrChkCollisions(ks: unknown, ctx: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (((al_len(head(ks)) > 2n) && al_equal(al_sub(head(ks), 0n, 2n), "m:"))) {
    const nm = al_sub(head(ks), 2n, al_len(head(ks)));
    const tlow = tail(xaAvlGet(head(ks), ctx));
    if (((xaTrQualNameOkP(nm) === null) ||
      al_truthy(xaTrReservedNameP(nm)) ||
      al_truthy(xaTrBuiltinNameP(xaTrBaseName(nm))))) {
      throw new Error(("Trait error: invalid method name " + (nm + (" in trait " + tlow))));
    } else if ((al_truthy(xaSbHasP(("f:" + nm), ctx)) ||
      al_truthy(xaSbHasP(("g:" + nm), ctx)) ||
      al_truthy(xaSbHasP(("x:" + nm), ctx)))) {
      throw new Error(("Trait error: method " + (nm + (" of trait " + (tlow + (" collides with the definition of " + (nm + " in this unit")))))));
    } else {
      return xaTrChkCollisions(tail(ks), ctx);
    }
  } else {
    return xaTrChkCollisions(tail(ks), ctx);
  }
}

/**
 * Splits a declared return spec into `(type . refinement-predicate)`: a two-element `(T pred)` whose predicate
 * mentions `result` or starts with a comparison or type predicate (the shapes `xa-split-ret-refinement-tp` reads as
 * refinements) yields its predicate; any other spec yields `(spec . nil)`.
 */
export function xaTrSplitRet(rawret: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaProperListP(rawret)) &&
    pairp(tail(rawret)) &&
    (tail(tail(rawret)) === null) &&
    pairp(nth(1n, rawret)) &&
    symbolp(head(rawret)) &&
    (!(head(rawret) === null)) &&
    (xaStrIn(stringDowncase(al_str(head(rawret))), "values", "fn", "struct", "?", "tuple") === null) &&
    (al_truthy(xaRetMentionsResultP(nth(1n, rawret))) || al_truthy(xaRetPredHeadP(nth(1n, rawret)))))) {
    return cons(head(rawret), nth(1n, rawret));
  } else {
    return cons(rawret, null);
  }
}

/**
 * Rewrites the refinement predicate of every `(x T pred)` parameter under the parameter environment, so a trait
 * call inside an inline refinement resolves like one in the body.
 */
export function xaTrRwPrefs(ps: unknown, env: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return [reverse(acc), st];
  } else {
    const p = head(ps);
    if ((pairp(p) && al_truthy(xaProperListP(p)) && pairp(tail(p)) && pairp(tail(tail(p))))) {
      const r = xaTrRwExpr(nth(2n, p), env, tps, ctx, st);
      return xaTrRwPrefs(tail(ps), env, tps, ctx, nth(2n, r), cons(cons(head(p), cons(nth(1n, p), cons(nth(0n, r), tail(tail(tail(p)))))), acc));
    } else {
      return xaTrRwPrefs(tail(ps), env, tps, ctx, st, cons(p, acc));
    }
  }
}

/**
 * Rewrites the leading `requires` / `ensures` / `decreases` clauses of a definition body, an `ensures` clause seeing
 * `result` at the declared return type through `renv`; returns `(clauses remaining-body state)`.
 */
export function xaTrRwCtrs(body: unknown, env: unknown, renv: unknown, tps: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((pairp(body) &&
    pairp(head(body)) &&
    symbolp(head(head(body))) &&
    (!(head(head(body)) === null)) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(body)))), "requires", "ensures", "decreases")))) {
    const c = head(body);
    const r = xaTrRwArgs(tail(c), (al_equal(stringDowncase(al_str(head(c))), "ensures") ? renv : env), tps, ctx, st, null, null);
    return xaTrRwCtrs(tail(body), env, renv, tps, ctx, nth(2n, r), cons(cons(head(c), nth(0n, r)), acc));
  } else {
    return [reverse(acc), body, st];
  }
}

/**
 * Rewrites a definition's signature and body: parameter refinements, the return refinement `rpred` and the leading
 * contract clauses (both seeing `result` at the declared return type `rty`), then the body. Returns
 * `(params return-predicate body state)`.
 */
export function xaTrRwSigBody(ps: unknown, body: unknown, env: unknown, rty: unknown, rpred: unknown, tps: unknown, ctx: unknown, st: unknown): unknown {
  const pr = xaTrRwPrefs(ps, env, tps, ctx, st, null);
  const renv = xaAvlPut("result", rty, env);
  const rr = ((rpred === null) ? [null, null, nth(1n, pr)] : xaTrRwExpr(rpred, renv, tps, ctx, nth(1n, pr)));
  const cr = xaTrRwCtrs(body, env, renv, tps, ctx, nth(2n, rr), null);
  const br = xaTrRwBody(nth(1n, cr), env, xaTrmpWantPut(tps, xaTratFixTy(rty, tps, ctx)), ctx, nth(2n, cr), null);
  return [nth(0n, pr), nth(0n, rr), xaAppendFast(nth(0n, cr), nth(0n, br)), nth(2n, br)];
}

/** Rewrites one ordinary definition under its parameter environment: inline refinements, contracts and body. */
export function xaTrRwDef(f: unknown, hi: unknown, ctx: unknown, st: unknown): unknown {
  const ps = nth(2n, f);
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const spl = (al_truthy(nth(0n, sig)) ? xaTrSplitRet(nth(1n, sig)) : cons(null, null));
  const r = xaTrRwSigBody(ps, nth(4n, sig), xaTrParamsEnv(ps, null), head(spl), tail(spl), xaTrmpDefTps(nth(0n, hi), xaStrListToAvl(nth(2n, hi), null), ctx), ctx, st);
  const ret = ((tail(spl) === null) ? nth(1n, sig) : [head(spl), nth(1n, r)]);
  const tail_2 = (al_truthy(nth(2n, sig)) ? cons(nth(3n, sig), nth(2n, r)) : nth(2n, r));
  const full = (al_truthy(nth(0n, sig)) ? cons(sym("->"), cons(ret, tail_2)) : tail_2);
  return [cons(head(f), cons(nth(1n, f), cons(nth(0n, r), full))), nth(3n, r)];
}

/**
 * Builds one monomorphized instance of a constrained generic, rewriting its body at the bound types. The
 * specialized header keeps the unconstrained type parameters and every effect parameter of the template, so a
 * `!e` capability spec carried over from the template still names a declared effect variable. The body is
 * walked with the concrete substitution in `tps`, so its local `let`, `lambda`, `bind` and `__xa_uniq`
 * annotations are instantiated as well as its header. An instance of a parameterized impl's method template
 * carries its own complete substitution, which binds every type parameter of the template and leaves none
 * abstract in the generated helper.
 */
export function xaTrMakeSpec(it: unknown, ctx: unknown, st: unknown): unknown {
  const fnlow = nth(0n, it);
  const g = tail(xaAvlGet(("g:" + fnlow), ctx));
  const cps = nth(8n, g);
  const benv = xaNthSafe(4n, it);
  const tyenv = xaTrmpSpecEnv(
    ((benv === null) ? xaTrBindCps(cps, nth(2n, it), null) : xaTrdynUnmarkEnv(nth(10n, g), benv)),
    ctx
  );
  const rest = (
    (benv === null)
      ? xaTrFreeTps(nth(10n, g), cps, null)
      : xaTrdynMarkedVars(nth(10n, g), benv, null)
  );
  const effenv = xaTrefSpecEffenv(xaNthSafe(14n, g), xaTrefBangNames(nth(11n, g), null), tyenv, fnlow, ctx);
  const gp = xaTrefSpecParts(g, effenv);
  const hps = xaAppendFast(xaTrSyms(rest, null), xaTrEffSyms(xaTrefUndet(nth(11n, g), effenv, null), null));
  const nps = xaTrSubstParams(nth(0n, gp), tyenv, null);
  const nhdr = ((hps === null) ? stringToSymbol(nth(1n, it)) : cons(stringToSymbol(nth(1n, it)), hps));
  const spl = (al_truthy(nth(3n, g)) ? xaTrSplitRet(nth(1n, gp)) : cons(null, null));
  const rty = xaTratSubstSub(head(spl), tyenv);
  const r = xaTrRwSigBody(nps, nth(3n, gp), xaTrParamsEnv(nps, null), rty, tail(spl), xaTrmpSpecTps(fnlow, g, tyenv, xaStrListToAvl(rest, null), ctx), ctx, [nth(0n, st), nth(1n, st), nth(3n, it)]);
  const ret = ((tail(spl) === null) ? rty : [rty, nth(1n, r)]);
  const tail_2 = (
    (al_truthy(nth(5n, g)) && (xaTrefPureSymP(nth(2n, gp)) === null))
      ? cons(nth(2n, gp), nth(2n, r))
      : nth(2n, r)
  );
  const full = (al_truthy(nth(3n, g)) ? cons(sym("->"), cons(ret, tail_2)) : tail_2);
  const st2 = nth(3n, r);
  return cons(
    cons(nth(0n, g), cons(nhdr, cons(nth(0n, r), full))),
    [nth(0n, st2), nth(1n, st2), nth(2n, st)]
  );
}

/** Lowercase trait bounds of one type parameter of a template, or `t` when the template leaves it unconstrained. */
export function xaTrBoundsOf(nm: unknown, cps: unknown): unknown {
  if ((cps === null)) {
    return true;
  } else if (al_equal(nm, head(head(cps)))) {
    return xaTrLowList(tail(head(cps)), null);
  } else {
    return xaTrBoundsOf(nm, tail(cps));
  }
}

/** Lowercases every name of a list. */
export function xaTrLowList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaTrLowList(tail(xs), cons(stringDowncase(head(xs)), acc));
  }
}

/** Maps every type parameter of a template to its bounds for the abstract-mode rewriter. */
export function xaTrAbsTps(alltp: unknown, cps: unknown, acc: unknown): unknown {
  if ((alltp === null)) {
    return acc;
  } else {
    return xaTrAbsTps(tail(alltp), cps, xaAvlPut(head(alltp), xaTrBoundsOf(head(alltp), cps), acc));
  }
}

/**
 * Builds the abstract check copy `<fn>__xat__chk` of a constrained generic template: the template with its type
 * variables kept abstract (constraints dropped) and its body rewritten in abstract mode, where a trait call on a
 * type variable must be covered by that variable's bounds and becomes a typed stub, and a constrained generic
 * call checks its constraints and calls the callee's own check copy. Emitted as a private definition, the copy
 * is typechecked and capability-checked like any dead code, so a template is checked even when nothing calls
 * it, while the tree shaker drops the copy from the binary; nothing ever calls it.
 */
export function xaTrMakeChk(fnlow: unknown, ctx: unknown, st: unknown): unknown {
  const g = tail(xaAvlGet(("g:" + fnlow), ctx));
  const alltp = nth(10n, g);
  const ab = xaTrmpChkTps(fnlow, g, xaAvlPut(" ?abs", true, xaTrAbsTps(alltp, nth(8n, g), null)), ctx);
  const tps = head(ab);
  const hps = xaAppendFast(xaTrSyms(alltp, null), xaAppendFast(tail(ab), xaTrEffSyms(nth(11n, g), null)));
  const nhdr = cons(stringToSymbol(xaTrChkName(fnlow)), hps);
  const ps = xaTrmpFixParams(nth(2n, g), tps, ctx, null);
  const ret0 = xaTratFixTy(nth(4n, g), tps, ctx);
  const spl = (al_truthy(nth(3n, g)) ? xaTrSplitRet(ret0) : cons(null, null));
  const r = xaTrRwSigBody(ps, nth(7n, g), xaTrParamsEnv(ps, null), head(spl), tail(spl), tps, ctx, st);
  const ret = ((tail(spl) === null) ? ret0 : [head(spl), nth(1n, r)]);
  const tail_2 = (al_truthy(nth(5n, g)) ? cons(nth(6n, g), nth(2n, r)) : nth(2n, r));
  const full = (al_truthy(nth(3n, g)) ? cons(sym("->"), cons(ret, tail_2)) : tail_2);
  return [cons(sym("defun-local"), cons(nhdr, cons(nth(0n, r), full))), nth(3n, r)];
}

/** Drains the specialization worklist, emitting each instance and queueing the ones it reaches. */
export function xaTrDrain(st: unknown, ctx: unknown, acc: unknown): unknown {
  if ((nth(1n, st) === null)) {
    return cons(reverse(acc), st);
  } else {
    const it = head(nth(1n, st));
    const r = xaTrMakeSpec(it, ctx, [nth(0n, st), tail(nth(1n, st)), nth(2n, st)]);
    return xaTrDrain(tail(r), ctx, cons(head(r), acc));
  }
}

/**
 * Walks the top level, replacing each constrained generic template by its abstract check copy and rewriting
 * every other definition and expression; a form left wrapped by module flattening is rewritten inside its
 * `__xa_mod_top` wrapper the same way.
 */
export function xaTrRwTop(forms: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return [reverse(acc), st];
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_truthy(xaStrIn(hn, "defun", "defun-local", "def", "def-")) && pairp(tail(tail(f))))) {
        const hi = xaParseFnHdr(nth(1n, f), "Function error");
        const r = (
          al_truthy(xaSbHasP(("g:" + nth(0n, hi)), ctx))
            ? xaTrMakeChk(nth(0n, hi), ctx, st)
            : xaTrRwDef(f, hi, ctx, st)
        );
        return xaTrRwTop(tail(forms), ctx, nth(1n, r), cons(nth(0n, r), acc));
      } else if (al_truthy(xaStrIn(
        hn,
        "export",
        "extern-c",
        "export-c",
        "defmacro",
        "__xa_mod_priv_meta",
        "__xa_type_meta",
        "__xa_struct_meta",
        "__xa_data_meta"
      ))) {
        return xaTrRwTop(tail(forms), ctx, st, cons(f, acc));
      } else if ((al_equal(hn, "__xa_mod_top") && pairp(tail(tail(f))))) {
        const r = xaTrRwTop1([nth(2n, f)], ctx, st);
        return xaTrRwTop(tail(forms), ctx, nth(1n, r), cons([sym("__xa_mod_top"), nth(1n, f), head(nth(0n, r))], acc));
      } else {
        const r = xaTrRwExpr(f, null, null, ctx, st);
        return xaTrRwTop(tail(forms), ctx, nth(2n, r), cons(nth(0n, r), acc));
      }
    } else {
      return xaTrRwTop(tail(forms), ctx, st, cons(f, acc));
    }
  }
}

/** Indirection keeping `xa-tr-rw-top` free of non-tail direct self-recursion. */
export function xaTrRwTop1(forms: unknown, ctx: unknown, st: unknown): unknown {
  return xaTrRwTop(forms, ctx, st, null);
}

/** Start index of the last `__xat_` marker of a generated name: the split point between `<fn>` and its suffix. */
export function xaTrLastXat(s: unknown, i: unknown, best: unknown): unknown {
  const j = stringFind(s, "__xat_", i);
  if ((j < 0n)) {
    return best;
  } else {
    return xaTrLastXat(s, (j + 1n), j);
  }
}

/**
 * Lowercase names of the module-qualified definitions the trait passes generated (the specializations and check
 * copy of a module's constrained generic): exactly the `__xat_` names containing `/`, since user code can bind
 * no `__xat_` name and an impl helper name never contains `/`.
 */
export function xaTrGenQualNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const nm = (
      (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy(xaStrIn(stringDowncase(al_str(head(f))), "defun", "defun-local", "def", "def-")))
        ? xaTrDefName(f)
        : null
    );
    return xaTrGenQualNames(tail(forms), (
      (al_truthy(nm) && al_truthy(xaTrReservedNameP(nm)) && (stringFind(nm, "/", 0n) >= 0n))
        ? cons(nm, acc)
        : acc
    ));
  }
}

/** Grants one module authorization slot per generated module-qualified name. */
export function xaTrAuthCounts(names: unknown, ac: unknown): unknown {
  if ((names === null)) {
    return ac;
  } else {
    return xaTrAuthCounts(tail(names), xaModAcInc(("fn:" + head(names)), ac));
  }
}

/**
 * Gives each generated module-qualified name the privacy of its template: a specialization or check copy of a
 * module-private generic stays private to that module.
 */
export function xaTrAuthPriv(names: unknown, pm: unknown): unknown {
  if ((names === null)) {
    return pm;
  } else {
    const nm = head(names);
    const tm = xaAvlGet(al_sub(nm, 0n, xaTrLastXat(nm, 0n, 0n)), pm);
    return xaTrAuthPriv(tail(names), ((tm === null) ? pm : xaAvlPut(nm, tail(tm), pm)));
  }
}

/**
 * Carries the owning module of every impl helper Pass A lowered into the module privacy map, under the
 * `__xat_own:<helper>` keys the enforcement pass reads. A key of that shape names no symbol a program can
 * reference, so it extends the map without changing what it says about any name.
 */
export function xaTrOwnPrivs(owners: unknown, pm: unknown): unknown {
  if ((owners === null)) {
    return pm;
  } else {
    return xaTrOwnPrivs(tail(owners), xaAvlPut(("__xat_own:" + head(head(owners))), tail(head(owners)), pm));
  }
}

/**
 * Rewrites the first module privacy record with the generated names authorized and every module impl helper's
 * owning module recorded.
 */
export function xaTrAuthModLoop(forms: unknown, names: unknown, owners: unknown, done: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if (((done === null) && pairp(f) && al_equal(head(f), sym("__xa_mod_priv_meta")) && pairp(tail(f)))) {
      return xaTrAuthModLoop(tail(forms), names, owners, true, cons(
        [
          sym("__xa_mod_priv_meta"),
          xaTrAuthPriv(names, xaTrOwnPrivs(owners, nth(1n, f))),
          xaTrAuthCounts(names, xaNthSafe(2n, f))
        ],
        acc
      ));
    } else {
      return xaTrAuthModLoop(tail(forms), names, owners, done, cons(f, acc));
    }
  }
}

/**
 * Module flattening authorizes every `mod/name` definition it emits, and the enforcement pass rejects any other
 * one as forged. A constrained generic declared inside a `(module ...)` is specialized under its qualified
 * name, so the generated names are authorized here, keeping each owned by its module for privacy; the impl
 * helpers of a module's `(impl ...)` keep that module's privacy through their recorded owner, and `extra`
 * carries the same record for the helpers a module's parameterized impl was monomorphized into.
 */
export function xaTrAuthMod(forms: unknown, ctx: unknown, extra: unknown): unknown {
  const names = xaTrGenQualNames(forms, null);
  const owners = xaAppendFast(xaTrOwnKs(xaAvlKeysStk([ctx], null), ctx, null), extra);
  if (((names === null) && (owners === null))) {
    return forms;
  } else {
    return xaTrAuthModLoop(forms, names, owners, null, null);
  }
}

/**
 * The owning module of every specialization Pass B built from a module's parameterized impl, read back from
 * the `so:` keys of the worklist state. Such a helper is named only when its instance is queued, so its owner
 * is carried through the worklist rather than through the trait table.
 */
export function xaTrSpecOwnerKs(ks: unknown, seen: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaTrSpecOwnerKs(tail(ks), seen, (
      ((al_len(k) > 3n) && al_equal(al_sub(k, 0n, 3n), "so:"))
        ? cons(cons(al_sub(k, 3n, al_len(k)), tail(xaAvlGet(k, seen))), acc)
        : acc
    ));
  }
}

/**
 * Prepends `(nm . own)` to the impl-owner list, plus `((xa-tr-chk-name nm) . own)` for parameterized-impl
 * templates (`__xat_bimpl_*`) so their Pass B abstract check copies keep the impl or trait module's privacy.
 */
export function xaTrOwnKsCons(nm: unknown, own: unknown, acc: unknown): unknown {
  const acc1 = cons(cons(nm, own), acc);
  if (al_truthy(xaTrBimplNameP(nm))) {
    return cons(cons(xaTrChkName(nm), own), acc1);
  } else {
    return acc1;
  }
}

/**
 * The impl helpers a module's impl lowered to, each paired with the module that wrote it, read back from the
 * `io:` keys of the trait table.
 */
export function xaTrOwnKs(ks: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaTrOwnKs(tail(ks), ctx, (
      ((al_len(k) > 3n) && al_equal(al_sub(k, 0n, 3n), "io:"))
        ? xaTrOwnKsCons(al_sub(k, 3n, al_len(k)), tail(xaAvlGet(k, ctx)), acc)
        : acc
    ));
  }
}

/**
 * Pass B entry point: rejects trait methods that would capture an existing name, then direct dispatch, one
 * abstract check copy per template, and every reachable monomorphized instance, appended in order.
 */
export function xaTrPassB(forms: unknown, ctx0: unknown): unknown {
  return xaTrPassBX(forms, null, ctx0);
}

/**
 * Pass B over `forms` with Wave-T14 templates imported from sibling units (`extra`): their signatures join the
 * table, so calls in `forms` instantiate them, but they are neither rewritten nor given a check copy here (the
 * defining unit checked them), and only the instances reached from this unit's code are emitted.
 */
export function xaTrPassBX(forms00: unknown, extra: unknown, ctx0: unknown): unknown {
  const forms = xaTrxuStripTdefs(forms00);
  const ctx = xaTrCollectSigs(((extra === null) ? forms : xaAppendFast(forms, extra)), xaTrCollectDmetas(forms, ctx0));
  const _col = xaTrChkCollisions(xaAvlKeysStk([ctx], null), ctx);
  const _atc = xaTratChkDefCollisions(xaAvlKeysStk([ctx], null), ctx);
  const r = xaTrRwTop(forms, ctx, [null, null, 0n], null);
  const d = xaTrDrain(nth(1n, r), ctx, null);
  const seen = nth(0n, tail(d));
  const out = xaAppendFast(nth(0n, r), xaAppendFast(head(d), xaTrdynThunkForms(seen)));
  return xaTrAuthMod(((extra === null) ? out : xaAppendFast(out, xaTgxChkStubs(out, extra, ctx))), ctx, xaTrSpecOwnerKs(xaAvlKeysStk([seen], null), seen, null));
}

/** Seeds the macro table with a sibling module's `__xa_struct_meta` declaration for separate `.xao` compilation. */
export function xaMacSeedStructMeta(f: unknown, stbl: unknown): unknown {
  const nstr = nth(1n, f);
  const nf = nth(2n, f);
  const ftypes = (pairp(tail(tail(tail(f)))) ? nth(3n, f) : null);
  const ntparams = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
  const tparams = (pairp(tail(tail(tail(tail(tail(tail(f))))))) ? nth(6n, f) : null);
  const isf64raw = (al_equal(ntparams, 0n) ? xaTypAllF64FieldsP(ftypes) : null);
  const isi64raw = (al_truthy(isf64raw) ? null : (al_equal(ntparams, 0n) ? xaTypAllI64FieldsP(ftypes) : null));
  const rk = (al_truthy(isf64raw) ? sym("f64") : (al_truthy(isi64raw) ? sym("i64") : null));
  const st1 = xaAvlPut(("__typ_decl:" + nstr), [null, ntparams, tparams], stbl);
  const st2 = ((rk === null) ? st1 : xaAvlPut(("__struct_raw:" + nstr), rk, st1));
  return xaAvlPut(nstr, cons(stringToSymbol(("__struct_" + nstr)), nf), st2);
}

/**
 * Seeds the macro table with a sibling module's `__xa_data_meta` ADT tags and variants for separate `.xao` compilation,
 * failing closed when a different type already owns the same tag base (two units must never share a discriminant range).
 */
export function xaMacSeedDataMeta(f: unknown, stbl: unknown): unknown {
  const tname = nth(1n, f);
  const base = nth(2n, f);
  const owner = xaAvlGet(("__data_base:" + al_str(base)), stbl);
  const _bchk = (
    ((owner === null) || al_equal(tail(owner), tname))
      ? true
      : (() => { throw new Error(("Data error: ADT tag base " + (al_str(base) + (" is shared by " + (tail(owner) + (" and " + tname)))))); })()
  );
  const vmeta = nth(3n, f);
  const ntparams = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
  const tparams = (pairp(tail(tail(tail(tail(tail(f)))))) ? nth(5n, f) : null);
  const rawvars = (pairp(tail(tail(tail(tail(tail(tail(f))))))) ? nth(6n, f) : null);
  const __th_1 = stbl;
  const __th_2 = xaAvlPut(("__data_base:" + al_str(base)), tname, __th_1);
  const __th_3 = xaAvlPut(("__data_type:" + tname), [tname, base, vmeta, ntparams, tparams, rawvars], __th_2);
  const __th_4 = xaAvlPut(("__typ_decl:" + tname), [true, ntparams, tparams], __th_3);
  return xaMacDataPutVars(vmeta, tname, base, vmeta, __th_4);
}

/** Extracts the generic type-parameter list from either `__xa_struct_meta` or `__xa_data_meta`. */
export function xaMacMetaTparams(f: unknown): unknown {
  if (al_equal(head(f), sym("__xa_struct_meta"))) {
    if (pairp(tail(tail(tail(tail(tail(tail(f)))))))) {
      return nth(6n, f);
    } else {
      return null;
    }
  } else if (pairp(tail(tail(tail(tail(tail(f))))))) {
    return nth(5n, f);
  } else {
    return null;
  }
}

/** Checks whether a qualified name `mod/base` belongs to a sibling module in `seed-mods` that does NOT export `base`. */
export function xaMacSeedIsPrivP(nm: unknown, seedMods: unknown): unknown {
  if ((seedMods === null)) {
    return null;
  } else {
    const sl = xaModLastSlash(nm, 0n, -1n);
    if ((sl <= 0n)) {
      return null;
    } else {
      const mhit = xaAvlGet(al_sub(nm, 0n, sl), seedMods);
      if ((mhit === null)) {
        return null;
      } else {
        return al_bool((xaSbHasP(al_sub(nm, (sl + 1n), al_len(nm)), nth(0n, tail(mhit))) === null));
      }
    }
  }
}

/** Filters a sibling `__xa_data_meta` variant list to exclude module-private variants before registering `__data_var:` pattern heads. */
export function xaMacSeedPubVmeta(vmeta: unknown, seedMods: unknown, acc: unknown): unknown {
  if ((vmeta === null)) {
    return reverse(acc);
  } else {
    const ent = head(vmeta);
    const vname = stringDowncase(head(ent));
    return xaMacSeedPubVmeta(tail(vmeta), seedMods, (al_truthy(xaMacSeedIsPrivP(vname, seedMods)) ? acc : cons(ent, acc)));
  }
}

/**
 * Registers a sibling `__xa_data_meta` into `stbl` while omitting module-private variants from pattern matching,
 * failing closed when a different type already owns the same tag base.
 */
export function xaMacSeedDataMetaVis(f: unknown, seedMods: unknown, stbl: unknown): unknown {
  const tname = stringDowncase(nth(1n, f));
  const base = nth(2n, f);
  const owner = xaAvlGet(("__data_base:" + al_str(base)), stbl);
  const _bchk = (
    ((owner === null) || al_equal(tail(owner), tname))
      ? true
      : (() => { throw new Error(("Data error: ADT tag base " + (al_str(base) + (" is shared by " + (tail(owner) + (" and " + tname)))))); })()
  );
  const vmeta = nth(3n, f);
  const ntparams = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
  const tparams = (pairp(tail(tail(tail(tail(tail(f)))))) ? nth(5n, f) : null);
  const rawvars = (pairp(tail(tail(tail(tail(tail(tail(f))))))) ? nth(6n, f) : null);
  const pubVmeta = ((seedMods === null) ? vmeta : xaMacSeedPubVmeta(vmeta, seedMods, null));
  const s0 = xaAvlPut(
    ("__data_base:" + al_str(base)),
    tname,
    xaAvlPut(
      ("__data_type:" + tname),
      [tname, base, vmeta, ntparams, tparams, rawvars],
      xaAvlPut(("__typ_decl:" + tname), [true, ntparams, tparams], stbl)
    )
  );
  return xaMacDataPutVars(pubVmeta, tname, base, vmeta, s0);
}

/** Tail-recursive worker for `xa-mac-seed-metas` respecting sibling module export privacy from `seed-mods`. */
export function xaMacSeedMetasLoop(ms: unknown, seedMods: unknown, stbl: unknown, alltp: unknown): unknown {
  if ((ms === null)) {
    return xaAvlPut("__all_tparams", alltp, stbl);
  } else {
    const f = head(ms);
    if ((pairp(f) && al_equal(head(f), sym("__xa_struct_meta")))) {
      const nm = stringDowncase(nth(1n, f));
      const s1 = (
        al_truthy(xaMacSeedIsPrivP(nm, seedMods))
          ? xaAvlPut(
            ("__typ_decl:" + nm),
            [
              true,
              ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n),
              xaMacMetaTparams(f)
            ],
            stbl
          )
          : xaMacSeedStructMeta(f, stbl)
      );
      return xaMacSeedMetasLoop(tail(ms), seedMods, s1, xaStrListToAvl(xaMacMetaTparams(f), alltp));
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_data_meta")))) {
      return xaMacSeedMetasLoop(tail(ms), seedMods, xaMacSeedDataMetaVis(f, seedMods, stbl), xaStrListToAvl(xaMacMetaTparams(f), alltp));
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_data_base")))) {
      return xaMacSeedMetasLoop(tail(ms), seedMods, xaAvlPut(("__data_base_pin:" + stringDowncase(nth(1n, f))), nth(2n, f), stbl), alltp);
    } else if (al_truthy(xaNtMetaFormP(f))) {
      return xaMacSeedMetasLoop(tail(ms), seedMods, xaAvlPut(("__typ_decl:" + nth(1n, f)), [null, nth(2n, f), nth(3n, f)], stbl), xaStrListToAvl(xaNtPlainTps(nth(3n, f), null), alltp));
    } else {
      return xaMacSeedMetasLoop(tail(ms), seedMods, stbl, alltp);
    }
  }
}

/**
 * Populates an initial macro table and `__all_tparams` set from cross-module interface metadata forms. A linker
 * `(__xa_data_base "name" base)` pin records the whole-program tag base the unit's own `data name` must take.
 */
export function xaMacSeedMetas(ms: unknown, stbl: unknown, alltp: unknown): unknown {
  return xaNtCollectBases(ms, xaMacSeedMetasLoop(ms, xaModIfmMods(ms, null), stbl, alltp));
}

/**
 * Runs macro expansion seeded with sibling-module `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` interfaces for
 * incremental `.xao` builds.
 */
export function xaExpandMacrosSeeded(forms0: unknown, ifm: unknown): unknown {
  return head(xaExpandMacrosSeededX(forms0, ifm, null, null, null, null));
}

/**
 * Seeded expansion returning `(forms . linked)`. With `plan-p` it also plans the unit's Wave-T14 templates
 * (`xa-tgx-plan`) and returns the private functions they call, which the unit must compile as linkable symbols;
 * the sibling templates `tgen` (`__xa_tgen_meta` records, never part of `ifm`) join Pass B (`xa-tgx-inject`), and the
 * `xif-sig` items of `sigs` give Pass B the result types of sibling functions (`xa-trxu-seed-sigs`).
 */
export function xaExpandMacrosSeededX(forms0: unknown, ifm: unknown, tgen: unknown, privmap: unknown, planP: unknown, sigs: unknown): unknown {
  if (((ifm === null) && (tgen === null))) {
    return xaTgxExpandPlain(forms0, privmap, planP);
  } else if (((xaMacTopNeedsP(forms0) === null) &&
    (xaTaHasAliasP(forms0, ifm) === null) &&
    (xaTrNeedsP(forms0) === null) &&
    (xaTrIfmNeedsP(ifm) === null) &&
    (tgen === null))) {
    return cons(xaNtRwForms(forms0, xaMacSeedMetas(ifm, null, null)), null);
  } else {
    const pre = xaExpandSeededPreB(forms0, ifm, al_bool((!(tgen === null))));
    const res0 = head(pre);
    const pa = tail(pre);
    const lk = ((al_truthy(planP) && al_truthy(pa)) ? tail(xaTgxPlan(res0, privmap, tail(pa))) : null);
    const imp = ((pa === null) ? null : xaTgxInject(res0, ifm, tgen));
    return cons(
      xaModEnforcePrivsOpts(
        (
          (pa === null)
            ? res0
            : xaTrPassBX(res0, imp, xaTrxuSeedSigs(sigs, ifm, xaTrxuSeedB(tgen, tail(pa))))
        ),
        null
      ),
      lk
    );
  }
}

/**
 * Seeded expansion up to (not including) trait Pass B: `(res0 . pa)`, with `pa` the Pass A result or nil;
 * `force` runs the trait passes even for a unit whose own forms and interface metas need none.
 */
export function xaExpandSeededPreB(forms0: unknown, ifm: unknown, force_2: unknown): unknown {
  const _pre = xaModChkPrivsPre(forms0);
  const need = (al_truthy(force_2) ? force_2 : al_or(xaTrNeedsP(forms0), () => xaTrIfmNeedsP(ifm)));
  const pa = (
    al_truthy(need)
      ? xaTrPassA(forms0, xaTratRefinedSeedInto(forms0, xaTrSeedCtx(ifm, null)))
      : null
  );
  const forms = xaTrdynPostAlias(
    xaExpandTypeAliasesIf((al_truthy(need) ? head(pa) : forms0), ifm),
    (al_truthy(need) ? tail(pa) : null)
  );
  const seed = xaMacSeedMetas(ifm, null, null);
  const alltp = (() => {
    const h = xaAvlGet("__all_tparams", seed);
    if ((h === null)) {
      return null;
    } else {
      return tail(h);
    }
  })();
  const st1 = xaMacCollectHdrs(forms, seed, alltp);
  const stbl = xaTratMacAssocMap(pa, xaNtCollectBodies(forms, xaNtCollectBases(forms, st1)));
  return cons(
    xaMacExpandTopLoop(xaNtRwForms(forms, stbl), stbl, cons(1n, xaMacUsedNames(forms, null)), null),
    pa
  );
}

/**
 * Reserved stdlib names: a program may define xa-std-* only when it carries the
 * complete genuine stdlib itself (the compiler compiling its own sources).
 * Predicate testing whether a symbol name starts with the reserved `xa-std-` embedded-stdlib prefix.
 */
export function xaPrepStdNameP(s: unknown): unknown {
  const low = stringDowncase(s);
  return (al_bool((al_len(low) >= 7n)) && al_equal(al_sub(low, 0n, 7n), "xa-std-"));
}

/**
 * Private embedded-stdlib entry points that library code (`lib/result.aln`) calls directly so a user override of the
 * public name (`pvec-len`, `pvec-ref`, `try-parse-lisp`) cannot hijack it; any reference embeds the stdlib.
 */
export function xaStdTwinNameP(nm: unknown): unknown {
  return (
    al_equal(nm, "xa-pvec-ok-p") ||
    (
      al_equal(nm, "xa-pvec-len") ||
      (al_equal(nm, "xa-pvec-ref") || al_equal(nm, "xa-std-parse-lisp-try"))
    )
  );
}

/**
 * Collects (as an AVL set) the lowercase names the embedded stdlib defines that are neither public API (users may
 * override `pvec-len`, `get-or`, ...) nor `xa-std-*` (guarded by the complete-stdlib rule): every private `xa-pvec-*`.
 */
export function xaPrepStdPrivateNames(std: unknown, acc: unknown): unknown {
  if ((std === null)) {
    return acc;
  } else {
    const f = head(std);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      al_truthy(xaPrepDefHeadP(stringDowncase(al_str(head(f))))))) {
      const nm = stringDowncase(al_str(nth(1n, f)));
      return xaPrepStdPrivateNames(tail(std), (
        (al_truthy(xaPubStdNameP(nm)) || al_truthy(xaPrepStdNameP(nm)))
          ? acc
          : xaAvlPut(nm, true, acc)
      ));
    } else {
      return xaPrepStdPrivateNames(tail(std), acc);
    }
  }
}

/**
 * Returns the first user top-level definition whose name is a private embedded-stdlib helper (which would replace
 * it for every stdlib caller, e.g. `xa-pvec-empty-node` hijacking `pvec-empty`), or nil.
 */
export function xaPrepFirstPrivateDef(forms: unknown, priv: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) && al_equal(head(f0), sym("__xa_mod_top")) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    const nm = ((pairp(f) && symbolp(head(f)) && pairp(tail(f))) ? xaDefHdrName(nth(1n, f)) : null);
    if (((!(nm === null)) &&
      al_truthy(xaPrepDefHeadP(stringDowncase(al_str(head(f))))) &&
      (!(xaSbHasP(stringDowncase(al_str(nm)), priv) === null)))) {
      return al_str(nm);
    } else {
      return xaPrepFirstPrivateDef(tail(forms), priv);
    }
  }
}

/** Recognizes top-level value/function definition heads (`defun`, `defun-local`, `def`, `def-`, `defvar`). */
export function xaPrepDefHeadP(hn: unknown): unknown {
  return (
    al_equal(hn, "defun") ||
    (
      al_equal(hn, "defun-local") ||
      (al_equal(hn, "def") || (al_equal(hn, "def-") || al_equal(hn, "defvar")))
    )
  );
}

/** Collects all `xa-std-*` definitions written by user code into an AVL set for complete-stdlib verification. */
export function xaPrepUserStdDefs(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) && al_equal(head(f0), sym("__xa_mod_top")) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    if ((pairp(f) && symbolp(head(f)))) {
      if ((al_truthy(xaPrepDefHeadP(stringDowncase(al_str(head(f))))) &&
        pairp(tail(f)) &&
        (!(xaDefHdrName(nth(1n, f)) === null)) &&
        al_truthy(xaPrepStdNameP(al_str(xaDefHdrName(nth(1n, f))))))) {
        return xaPrepUserStdDefs(tail(forms), xaAvlPut(stringDowncase(al_str(xaDefHdrName(nth(1n, f)))), true, acc));
      } else {
        return xaPrepUserStdDefs(tail(forms), acc);
      }
    } else {
      return xaPrepUserStdDefs(tail(forms), acc);
    }
  }
}

/** Returns the first embedded-stdlib `xa-std-*` function missing from user code, or nil if the full stdlib is present. */
export function xaPrepStdMissing(std: unknown, defs: unknown): unknown {
  if ((std === null)) {
    return null;
  } else {
    const f = head(std);
    if ((pairp(f) && symbolp(nth(1n, f)) && al_truthy(xaPrepStdNameP(al_str(nth(1n, f)))))) {
      if ((xaSbHasP(stringDowncase(al_str(nth(1n, f))), defs) === null)) {
        return al_str(nth(1n, f));
      } else {
        return xaPrepStdMissing(tail(std), defs);
      }
    } else {
      return xaPrepStdMissing(tail(std), defs);
    }
  }
}

/** Finds the first user-defined `xa-std-*` symbol name to report in reserved-name diagnostics. */
export function xaPrepFirstStdDef(forms: unknown): unknown {
  if ((forms === null)) {
    return "xa-std-";
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) && al_equal(head(f0), sym("__xa_mod_top")) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    const nm = ((pairp(f) && symbolp(head(f)) && pairp(tail(f))) ? xaDefHdrName(nth(1n, f)) : null);
    if (((!(nm === null)) &&
      al_truthy(xaPrepDefHeadP(stringDowncase(al_str(head(f))))) &&
      al_truthy(xaPrepStdNameP(al_str(nm))))) {
      return al_str(nm);
    } else {
      return xaPrepFirstStdDef(tail(forms));
    }
  }
}

/**
 * User programs may redefine builtin names (reverse, get, str, ...), including via generic headers
 * `(def (name tv...) ...)`. The embedded stdlib is compiled in the same namespace, so its calls to such
 * builtins are respelled __xa_b_<name> (always the real builtin) before it is parsed.
 * Collects builtin names redefined by user code so embedded-stdlib calls to them can be respelled `__xa_b_<name>`.
 */
export function xaPrepShadowNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) && al_equal(head(f0), sym("__xa_mod_top")) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    const nm = ((pairp(f) && symbolp(head(f)) && pairp(tail(f))) ? xaDefHdrName(nth(1n, f)) : null);
    if (((!(nm === null)) &&
      al_truthy(xaPrepDefHeadP(stringDowncase(al_str(head(f))))) &&
      (al_bool((xaBuiltinInfo(stringDowncase(al_str(nm))) === null)) === null))) {
      return xaPrepShadowNames(tail(forms), cons(stringDowncase(al_str(nm)), acc));
    } else {
      return xaPrepShadowNames(tail(forms), acc);
    }
  }
}

/** Tests whether the byte following a candidate builtin name in stdlib source text is a Lisp token delimiter. */
export function xaPrepDelimP(txt: unknown, e: unknown): unknown {
  if ((e >= al_len(txt))) {
    return true;
  } else {
    const c = al_at(txt, e);
    return (al_equal(c, 32n) || (al_equal(c, 10n) || (al_equal(c, 41n) || al_equal(c, 9n))));
  }
}

/** Rewrites all call-position occurrences of `(<builtin>` in embedded-stdlib source text to `(__xa_b_<builtin>`. */
export function xaPrepRenameLoop(txt: unknown, pat: unknown, pos: unknown, acc: unknown): unknown {
  const p = stringFind(txt, pat, pos);
  if ((p < 0n)) {
    return xaJoinRev(cons(al_sub(txt, pos, al_len(txt)), acc));
  } else {
    const e = (p + al_len(pat));
    if (al_truthy(xaPrepDelimP(txt, e))) {
      return xaPrepRenameLoop(txt, pat, e, cons(("(__xa_b_" + al_sub(pat, 1n, al_len(pat))), cons(al_sub(txt, pos, p), acc)));
    } else {
      return xaPrepRenameLoop(txt, pat, e, cons(al_sub(txt, pos, e), acc));
    }
  }
}

/** Applies `__xa_b_` call-site renaming across embedded-stdlib source text for every user-shadowed builtin. */
export function xaPrepRenameAll(txt: unknown, names: unknown): unknown {
  if ((names === null)) {
    return txt;
  } else {
    return xaPrepRenameAll(xaPrepRenameLoop(txt, ("(" + head(names)), 0n, null), tail(names));
  }
}

/**
 * Embedded-stdlib call sites (and value refs like (apply vec ...)) that a user definition would otherwise
 * hijack are spelled __xa_b_<builtin>; they always resolve to the real builtin, never a user def.
 */
export function xaBiAliasP(hname: unknown): unknown {
  return (
    al_bool((al_len(hname) > 7n)) &&
    (
      al_bool((al_at(hname, 0n) === 95n)) &&
      (al_bool((al_at(hname, 1n) === 95n)) && al_equal(al_sub(hname, 0n, 7n), "__xa_b_"))
    )
  );
}

/** Strips the internal `__xa_b_` builtin-alias prefix when present to recover the canonical builtin name. */
export function xaBiName(hname: unknown): unknown {
  if (al_truthy(xaBiAliasP(hname))) {
    return al_sub(hname, 7n, al_len(hname));
  } else {
    return hname;
  }
}

/**
 * True when `nm` is bound by a top-level `(extern-c ...)` of this module (` ?extern_c:<name>` in the struct table
 * `st`). Lowering resolves such a name before any builtin of the same name (xa-air-l-plan-call-opts), as a call and
 * as a value, so every effect, capability and purity check must read it as a foreign function (`!ffi`), never as the
 * builtin it shadows. A `__xa_b_` alias is never an `extern-c` name, so it keeps the builtin, exactly as in lowering.
 */
export function xaExternCP(nm: unknown, st: unknown): unknown {
  return (
    (!(st === null))
      ? (al_truthy(xaSbHasP(" ?has_extern_c", st)) ? xaSbHasP((" ?extern_c:" + nm), st) : null)
      : null
  );
}

/** Literal substring replacement loop used to rewrite `(apply vec ` to `(apply __xa_b_vec ` in embedded stdlib text. */
export function xaPrepRenameSubLoop(txt: unknown, pat: unknown, rep: unknown, pos: unknown, acc: unknown): unknown {
  const p = stringFind(txt, pat, pos);
  if ((p < 0n)) {
    return xaJoinRev(cons(al_sub(txt, pos, al_len(txt)), acc));
  } else {
    const e = (p + al_len(pat));
    return xaPrepRenameSubLoop(txt, pat, rep, e, cons(rep, cons(al_sub(txt, pos, p), acc)));
  }
}

/** Returns parsed embedded-stdlib forms, reparsing with `__xa_b_` aliases only when user code shadows a builtin. */
export function xaPrepStdForms(expanded: unknown): unknown {
  return xaPrepStdFormsSn(xaPrepShadowNames(expanded, null));
}

/** Embedded-stdlib forms (xa-prep-std-forms) for the builtin names `names` user code shadows (xa-prep-shadow-names). */
export function xaPrepStdFormsSn(names: unknown): unknown {
  const std0 = (
    (names === null)
      ? xaStdEmbeddedForms()
      : (() => {
        const txt0 = xaStdEmbeddedText();
        const txt1 = (
          al_truthy(xaStrInListP("vec", names))
            ? xaPrepRenameSubLoop(txt0, "(apply vec ", "(apply __xa_b_vec ", 0n, null)
            : txt0
        );
        return xaStdParseLisp(xaPrepRenameAll(txt1, names));
      })()
  );
  return cons([sym("__xa_std_begin")], xaAppendFast(std0, [[sym("__xa_std_end")]]));
}

/** Cheap pre-filter for `xa-prep-check-reserved-std`: does any expanded top-level def name start with `xa-`? */
export function xaPrepHasXaDefP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) && al_equal(head(f0), sym("__xa_mod_top")) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    const nm = (
      (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy(xaPrepDefHeadP(stringDowncase(al_str(head(f))))))
        ? xaDefHdrName(nth(1n, f))
        : null
    );
    const ns = ((nm === null) ? "" : stringDowncase(al_str(nm)));
    if (((al_len(ns) >= 3n) && al_equal(al_sub(ns, 0n, 3n), "xa-") && (!(al_equal(ns, "xa-cli-main"))))) {
      return true;
    } else {
      return xaPrepHasXaDefP(tail(forms));
    }
  }
}

/**
 * Enforces the same private-stdlib and partial-`xa-std-*` reservation as `xa-prep-embed-std` even when
 * `embed` is nil (e.g. `air-m4b` / JIT fast paths that skip stdlib prepending).
 */
export function xaPrepCheckReservedStd(expanded: unknown): unknown {
  if ((xaPrepHasXaDefP(expanded) === null)) {
    return expanded;
  } else {
    const defs = xaPrepUserStdDefs(expanded, null);
    const std = xaStdEmbeddedForms();
    if ((defs === null)) {
      const pdef = xaPrepFirstPrivateDef(expanded, xaPrepStdPrivateNames(std, null));
      if ((pdef === null)) {
        return expanded;
      } else {
        throw new Error(("Reserved internal name: " + (pdef + " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")));
      }
    } else {
      const miss = xaPrepStdMissing(std, defs);
      if ((miss === null)) {
        return expanded;
      } else {
        throw new Error(("Reserved internal name: " + (xaPrepFirstStdDef(expanded) + (" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing " + (miss + ")")))));
      }
    }
  }
}

/**
 * Prepends the embedded stdlib to expanded user forms (rejecting user redefinitions of its private helpers), or
 * validates a complete self-hosted stdlib when user defines `xa-std-*`.
 */
export function xaPrepEmbedStd(expanded: unknown): unknown {
  const defs = xaPrepUserStdDefs(expanded, null);
  const std = xaPrepStdForms(expanded);
  if ((defs === null)) {
    const pdef = xaPrepFirstPrivateDef(expanded, xaPrepStdPrivateNames(std, null));
    if ((pdef === null)) {
      return xaAppendFast(std, expanded);
    } else {
      throw new Error(("Reserved internal name: " + (pdef + " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")));
    }
  } else {
    const miss = xaPrepStdMissing(std, defs);
    if ((miss === null)) {
      return expanded;
    } else {
      throw new Error(("Reserved internal name: " + (xaPrepFirstStdDef(expanded) + (" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing " + (miss + ")")))));
    }
  }
}

/**
 * Code handed to the compiler as DATA (xa-jit-sandbox / --eval-fast / daemon compile / --jit-aln forms parsed with the
 * stdlib parse-lisp) carries `#(...)` literals as real vector objects, whereas the file reader produces
 * (__xa_vec_lit ...) forms. Normalise them so a vector literal means the same thing on every path (quoted or not).
 * The same pass gives f64 literals (the readers return boxed f64 atoms for 1.5, -0.0, 1e5, ...) their meaning:
 * an f64 atom in code position becomes (quote <f64>) -- a boxed constant built once at init and typed "f64" -- an
 * f64 atom inside quoted data stays as is, and an f64 case key is a compile error (case keys compare with eq/equal
 * semantics that do not exist for floats; use if with f64= instead).
 * Visit kinds: 1 = code, 4 = quoted data, 5 = case clause, 6 = case key; frame kinds 2 / 3 rebuild a list / vec literal.
 */
export function xaNvlHasVecList(xs: unknown, rem: unknown): unknown {
  if (pairp(xs)) {
    const hd = head(xs);
    const tl = tail(xs);
    if ((vecp(hd) || f64p(hd))) {
      return true;
    } else if (pairp(hd)) {
      return xaNvlHasVecList(tl, cons(hd, rem));
    } else {
      return xaNvlHasVecList(tl, rem);
    }
  } else if ((vecp(xs) || f64p(xs))) {
    return true;
  } else {
    return xaNvlHasVec(rem);
  }
}

/** Fast-path scan detecting whether an AST contains any raw vector or f64 literal atoms needing normalization. */
export function xaNvlHasVec(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((!pairp(stk))) {
    return (vecp(stk) || f64p(stk));
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      return xaNvlHasVecList(x, rem);
    } else if ((vecp(x) || f64p(x))) {
      return true;
    } else {
      return xaNvlHasVec(rem);
    }
  }
}

/** Pushes raw vector literal elements onto the normalization worklist in index order. */
export function xaNvlPushVecElems(v: unknown, i: unknown, mode: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaNvlPushVecElems(v, (i - 1n), mode, cons(cons(mode, al_vec_ref(v, i)), acc));
  }
}

/** Collects proper list spine elements in reverse order for `xa-nvl-pk3` worklist pushing. */
export function xaNvlRevKids(x: unknown, acc: unknown): unknown {
  if (pairp(x)) {
    return xaNvlRevKids(tail(x), cons(head(x), acc));
  } else {
    return acc;
  }
}

/** push the kids of list x (first kid ends on top); kid 0 gets visit kind ma, kid 1 mb, the rest mc */
export function xaNvlPk3(rev: unknown, i: unknown, ma: unknown, mb: unknown, mc: unknown, stk: unknown): unknown {
  if ((rev === null)) {
    return stk;
  } else {
    const m = (al_equal(i, 0n) ? ma : (al_equal(i, 1n) ? mb : mc));
    return xaNvlPk3(tail(rev), (i - 1n), ma, mb, mc, cons(cons(m, head(rev)), stk));
  }
}

/** Counts the proper prefix length of a possibly dotted list during literal normalization. */
export function xaNvlListLen(x: unknown, n: unknown): unknown {
  if (pairp(x)) {
    return xaNvlListLen(tail(x), (n + 1n));
  } else {
    return n;
  }
}

/** Returns the terminal cdr (nil or dotted atom) of a list during literal normalization. */
export function xaNvlListTail(x: unknown): unknown {
  if (pairp(x)) {
    return xaNvlListTail(tail(x));
  } else {
    return x;
  }
}

/** Pops `n` normalized values off the value stack and conses them onto `acc` to rebuild a list or vector literal. */
export function xaNvlPopN(n: unknown, vals: unknown, acc: unknown): unknown {
  if (al_equal(n, 0n)) {
    return cons(acc, vals);
  } else {
    return xaNvlPopN((n - 1n), tail(vals), cons(head(vals), acc));
  }
}

/** True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write). */
export function xaNvlSameP(a: unknown, b: unknown): unknown {
  if (al_eq(a, b)) {
    return true;
  } else if ((pairp(a) && pairp(b) && al_eq(head(a), head(b)))) {
    return xaNvlSameP(tail(a), tail(b));
  } else {
    return null;
  }
}

/**
 * Normalizes an f64 atom: stays bare inside quotes and quasiquote templates, errors as a `case` key,
 * and wraps in `(quote <f64>)` in code.
 */
export function xaNvlF64Atom(kind: unknown, x: unknown): unknown {
  if ((al_equal(kind, 4n) || (kind >= 10n))) {
    return x;
  } else if (al_equal(kind, 6n)) {
    throw new Error("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
  } else {
    return [sym("quote"), x];
  }
}

/** Chooses element visit mode for a raw vector literal (`6` inside `case` keys, same depth inside quasiquote, `4` otherwise). */
export function xaNvlVecMode(kind: unknown): unknown {
  if (al_equal(kind, 6n)) {
    return kind;
  } else if ((kind >= 10n)) {
    return kind;
  } else {
    return 4n;
  }
}

/** visit modes of (kid0 kid1 kid2+) for a list visited with `kind` whose head symbol is hn */
export function xaNvlModes(kind: unknown, hn: unknown): unknown {
  if (al_equal(kind, 4n)) {
    return [4n, 4n, 4n];
  } else if (al_equal(kind, 6n)) {
    return [6n, 6n, 6n];
  } else if (al_equal(kind, 5n)) {
    return [6n, 1n, 1n];
  } else if (al_equal(hn, "quote")) {
    return [1n, 4n, 4n];
  } else if (al_equal(hn, "quasiquote")) {
    return [1n, 10n, 10n];
  } else if (al_equal(hn, "case")) {
    return [1n, 1n, 5n];
  } else if (al_equal(hn, "__xa_vec_lit")) {
    return [4n, 4n, 4n];
  } else {
    return [1n, 1n, 1n];
  }
}

/**
 * Schedules child normalization for a cons pair inside a quasiquote template (kind >= 10), keeping
 * `__xa_vec_lit` elements at `kind`, stepping depth on 1-arg `unquote`/`unquote-splicing`/`quasiquote`,
 * and walking ordinary pairs cons-by-cons so dotted tails and tail unquotes normalize accurately.
 */
export function xaNvlVisitQqPair(kind: unknown, x: unknown, stk: unknown, vals: unknown): unknown {
  const hd = head(x);
  const tl = tail(x);
  const hn = (symbolp(hd) ? stringDowncase(al_str(hd)) : "");
  if (al_equal(hn, "__xa_vec_lit")) {
    const n = xaNvlListLen(x, 0n);
    const dtl = xaNvlListTail(x);
    const stk1 = (
      (!(dtl === null))
        ? cons(cons(kind, dtl), cons(cons(7n, cons(n, x)), stk))
        : cons(cons(2n, [n, null, x]), stk)
    );
    return xaNvlLoop(xaNvlPk3(xaNvlRevKids(x, null), (n - 1n), kind, kind, kind, stk1), vals);
  } else if (((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
    pairp(tl) &&
    (tail(tl) === null))) {
    const nk = (al_equal(kind, 10n) ? 1n : (kind - 1n));
    return xaNvlLoop(cons(cons(1n, hd), cons(cons(nk, head(tl)), cons(cons(2n, [2n, null, x]), stk))), vals);
  } else if ((al_equal(hn, "quasiquote") && pairp(tl) && (tail(tl) === null))) {
    return xaNvlLoop(cons(cons(1n, hd), cons(cons((kind + 1n), head(tl)), cons(cons(2n, [2n, null, x]), stk))), vals);
  } else {
    return xaNvlLoop(cons(cons(kind, hd), cons(cons(kind, tl), cons(cons(8n, x), stk))), vals);
  }
}

/** Schedules child normalization for a cons list according to `xa-nvl-modes` and handles improper dotted tails. */
export function xaNvlVisitPair(kind: unknown, x: unknown, stk: unknown, vals: unknown): unknown {
  if ((kind >= 10n)) {
    return xaNvlVisitQqPair(kind, x, stk, vals);
  } else {
    const n = xaNvlListLen(x, 0n);
    const tl = xaNvlListTail(x);
    const hn = (symbolp(head(x)) ? stringDowncase(al_str(head(x))) : "");
    const md = xaNvlModes(kind, hn);
    const stk1 = (
      ((!(tl === null)) && (al_equal(kind, 4n) || (al_equal(kind, 6n) && f64p(tl))))
        ? cons(cons(nth(2n, md), tl), cons(cons(7n, cons(n, x)), stk))
        : cons(cons(2n, [n, tl, x]), stk)
    );
    return xaNvlLoop(xaNvlPk3(xaNvlRevKids(x, null), (n - 1n), head(md), nth(1n, md), nth(2n, md), stk1), vals);
  }
}

/** Dispatches literal normalization on pairs, raw vectors (to `__xa_vec_lit`), f64 atoms, and pass-through atoms. */
export function xaNvlVisit(kind: unknown, x: unknown, stk: unknown, vals: unknown): unknown {
  if (pairp(x)) {
    return xaNvlVisitPair(kind, x, stk, vals);
  } else if (vecp(x)) {
    const n = al_len(x);
    return xaNvlLoop(xaNvlPushVecElems(x, (n - 1n), xaNvlVecMode(kind), cons(cons(3n, n), stk)), vals);
  } else if (f64p(x)) {
    return xaNvlLoop(stk, cons(xaNvlF64Atom(kind, x), vals));
  } else {
    return xaNvlLoop(stk, cons(x, vals));
  }
}

/**
 * Explicit-stack driver normalizing raw `#(...)` vectors and f64 literals identically across file and
 * data-reader paths, reusing unchanged pairs by identity (`eq`) so shared datums never split.
 */
export function xaNvlLoop(stk: unknown, vals: unknown): unknown {
  if ((stk === null)) {
    return head(vals);
  } else {
    const fr = head(stk);
    const kind = head(fr);
    const x = tail(fr);
    if (al_equal(kind, 2n)) {
      const pr = xaNvlPopN(head(x), vals, nth(1n, x));
      return xaNvlLoop(tail(stk), cons((al_truthy(xaNvlSameP(head(pr), nth(2n, x))) ? nth(2n, x) : head(pr)), tail(pr)));
    } else if (al_equal(kind, 3n)) {
      const pr = xaNvlPopN(x, vals, null);
      return xaNvlLoop(tail(stk), cons(cons(sym("__xa_vec_lit"), head(pr)), tail(pr)));
    } else if (al_equal(kind, 7n)) {
      const pr = xaNvlPopN(head(x), tail(vals), head(vals));
      return xaNvlLoop(tail(stk), cons((al_truthy(xaNvlSameP(head(pr), tail(x))) ? tail(x) : head(pr)), tail(pr)));
    } else if (al_equal(kind, 8n)) {
      const a = head(tail(vals));
      const d = head(vals);
      return xaNvlLoop(tail(stk), cons(((al_eq(a, head(x)) && al_eq(d, tail(x))) ? x : cons(a, d)), tail(tail(vals))));
    } else {
      return xaNvlVisit(kind, x, tail(stk), vals);
    }
  }
}

/** Entry point normalizing raw vector and f64 literals per top-level form only when `xa-nvl-has-vec` detects them. */
export function xaNormVecLits(forms: unknown): unknown {
  if (al_truthy(xaNvlHasVec([forms]))) {
    return xaNvlForms(forms);
  } else {
    return forms;
  }
}

/**
 * Public embedded-stdlib functions (the only stdlib names user code may call; everything else in the stdlib is
 * xa-std-* internals). --jit-aln / xa-jit-call compile only embeds the stdlib when the program mentions one of them,
 * so an in-process JIT call stays a sub-millisecond operation.
 */
export function xaPubStdNameP(nm: unknown): unknown {
  return (
    al_equal(nm, "pvec-empty") ||
    (
      al_equal(nm, "pvecp") ||
      (
        al_equal(nm, "pvec-len") ||
        (
          al_equal(nm, "pvec-ref") ||
          (
            al_equal(nm, "pvec-set") ||
            (
              al_equal(nm, "pvec-push") ||
              (
                al_equal(nm, "map-get-or") ||
                (
                  al_equal(nm, "get-or") ||
                  (
                    al_equal(nm, "vec-get-or") ||
                    (
                      al_equal(nm, "pvec-get-or") ||
                      (al_equal(nm, "list-head-or") || al_equal(nm, "try-parse-lisp"))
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
 * Fast scan testing whether JIT user forms reference public stdlib (`pvec-*`), its private library entry points
 * (`xa-std-twin-name-p`), or `unquote-splicing`, avoiding unneeded stdlib embedding. Raw `#(...)` vectors in
 * data-built forms (`xa-jit-call` input, not yet normalized) are searched too, since a quasiquoted vector
 * template evaluates its `,`/`,@` elements.
 */
export function xaFormsUseStdP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xaFormsUseStdP(cons(head(x), cons(tail(x), tail(stk))));
    } else if (vecp(x)) {
      return xaFormsUseStdP(cons(xaQqVecToList(x, (al_len(x) - 1n), null), tail(stk)));
    } else if ((symbolp(x) && al_truthy(xaPubStdNameP(stringDowncase(al_str(x)))))) {
      return true;
    } else if ((symbolp(x) && al_truthy(xaStdTwinNameP(stringDowncase(al_str(x)))))) {
      return true;
    } else if ((symbolp(x) && al_equal(stringDowncase(al_str(x)), "unquote-splicing"))) {
      return true;
    } else {
      return xaFormsUseStdP(tail(stk));
    }
  }
}

/**
 * Fused single-pass frontend scan flags: 1=has_vec/f64, 2=has_mod, 4=needs_mac, 8=has_uniq.
 * Sets a feature bit in the fused frontend scan bitmask when `condp` holds.
 */
export function xaFeFlagSet(flags: unknown, bit: unknown, condp: unknown): unknown {
  if ((al_truthy(condp) && al_equal((flags & bit), 0n))) {
    return (flags | bit);
  } else {
    return flags;
  }
}

/** Checks `case` datum key lists for raw vector/f64 literals to set frontend bit 1. */
export function xaFeCaseKeysHasVec(cls: unknown, flags: unknown): unknown {
  if ((!(al_equal((flags & 1n), 0n)))) {
    return flags;
  } else if ((pairp(cls) === null)) {
    return flags;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaNvlHasVec([head(cl)])))) {
      return (flags | 1n);
    } else {
      return xaFeCaseKeysHasVec(tail(cls), flags);
    }
  }
}

/** Checks `match`/`recv-match` patterns for raw vector/f64 literals to set frontend bit 1. */
export function xaFeMatchPatsHasVec(cls: unknown, flags: unknown): unknown {
  if ((!(al_equal((flags & 1n), 0n)))) {
    return flags;
  } else if ((pairp(cls) === null)) {
    return flags;
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaNvlHasVec([head(cl)])))) {
      return (flags | 1n);
    } else {
      return xaFeMatchPatsHasVec(tail(cls), flags);
    }
  }
}

/**
 * Validates `let`/`let*` binding names and type annotations against forbidden internal ops while pushing
 * binding RHS expressions onto the frontend scan stack.
 */
export function xaChkLetBndsRaw(bnds: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return acc;
  } else if ((pairp(bnds) === null)) {
    return cons(bnds, acc);
  } else {
    const b = head(bnds);
    if (pairp(b)) {
      const v = head(b);
      const _ok = (symbolp(v) ? (
        al_truthy(xaChkBadBindP(al_str(v), true))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(v))); })()
          : true
      ) : (pairp(v) ? (() => {
        const vn = head(v);
        if (symbolp(vn)) {
          const _vok = (
            al_truthy(xaChkBadBindP(al_str(vn), true))
              ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(vn))); })()
              : true
          );
          return xaChkDeclLoop(xaChkPushList(tail(v), null));
        } else {
          return xaChkDeclLoop([v]);
        }
      })() : true));
      return xaChkLetBndsRaw(tail(bnds), xaChkPushList(tail(b), acc));
    } else {
      const _ok = (
        (symbolp(b) && al_truthy(xaChkBadBindP(al_str(b), true)))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(b))); })()
          : true
      );
      return xaChkLetBndsRaw(tail(bnds), acc);
    }
  }
}

/** Flattens `cond` clause test and body expressions onto the frontend scan stack so `xa-fe-scan-expr` validates every subform. */
export function xaChkCondClsRaw(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else if ((pairp(cls) === null)) {
    return cons(cls, acc);
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaChkCondClsRaw(tail(cls), xaChkPushList(cl, acc));
    } else {
      return xaChkCondClsRaw(tail(cls), cons(cl, acc));
    }
  }
}

/** Pushes `case` clause body expressions (skipping literal key datums) onto the frontend scan stack for `xa-fe-scan-expr`. */
export function xaChkCaseClsRaw(cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else if ((pairp(cls) === null)) {
    return cons(cls, acc);
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaChkCaseClsRaw(tail(cls), xaChkPushList(tail(cl), acc));
    } else {
      return xaChkCaseClsRaw(tail(cls), cons(cl, acc));
    }
  }
}

/**
 * Explicit-stack expression validator and feature-flag scanner for non-top-level forms; checks special-form
 * shapes/forbidden symbols and tracks literal-normalization (bit 1) and macro-expansion (bit 4) flags.
 */
export function xaFeScanExpr(stk: unknown, flags: unknown): unknown {
  if ((stk === null)) {
    return flags;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (symbolp(expr)) {
      const sn = al_str(expr);
      if (al_truthy(xaChkBadValSymP(sn))) {
        throw new Error(("Forbidden internal compiler op in user code: " + sn));
      } else {
        return xaFeScanExpr(rem, flags);
      }
    } else if ((pairp(expr) === null)) {
      return xaFeScanExpr(rem, xaFeFlagSet(flags, 1n, (vecp(expr) || f64p(expr))));
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if (symbolp(hd)) {
        switch (hd) {
          case sym("if"):
          {
            const n = xaChkPlen(args, 0n);
            if (((n < 2n) || (n > 3n))) {
              if ((n < 0n)) {
                throw new Error("Malformed if: improper argument list");
              } else {
                throw new Error("Malformed if");
              }
            } else {
              return xaFeScanExpr(xaChkPushList(args, rem), flags);
            }
          }
          case sym("let"):
          {
            const n = xaChkPlen(args, 0n);
            if ((n < 0n)) {
              throw new Error("Malformed let: improper argument list");
            } else if ((n < 2n)) {
              throw new Error("Malformed let");
            } else {
              const bnds = head(args);
              const _sh = xaChkShapeLetBnds(bnds, "let");
              const _dp = xaChkDupLetBnds(bnds, null, "let");
              const f1 = xaFeFlagSet(flags, 4n, xaMacBndsTypedP(bnds));
              const f2 = xaFeFlagSet(f1, 1n, (((f1 & 1n) === 0n) ? xaNvlHasVec(bnds) : null));
              return xaFeScanExpr(xaChkPushList(tail(args), xaChkLetBndsRaw(bnds, rem)), f2);
            }
          }
          case sym("let*"):
          {
            const n = xaChkPlen(args, 0n);
            if ((n < 0n)) {
              throw new Error("Malformed let*: improper argument list");
            } else if ((n < 2n)) {
              throw new Error("Malformed let*");
            } else {
              const bnds = head(args);
              const _sh = xaChkShapeLetBnds(bnds, "let*");
              const f1 = xaFeFlagSet(flags, 4n, xaMacBndsTypedP(bnds));
              const f2 = xaFeFlagSet(f1, 1n, (((f1 & 1n) === 0n) ? xaNvlHasVec(bnds) : null));
              return xaFeScanExpr(xaChkPushList(tail(args), xaChkLetBndsRaw(bnds, rem)), f2);
            }
          }
          case sym("cond"):
          {
            if ((xaChkPlen(args, 0n) < 0n)) {
              throw new Error("Malformed cond: improper argument list");
            } else {
              const _sh = xaChkShapeCondCls(args);
              return xaFeScanExpr(xaChkCondClsRaw(args, rem), flags);
            }
          }
          case sym("case"):
          {
            const n = xaChkPlen(args, 0n);
            if ((n < 0n)) {
              throw new Error("Malformed case: improper argument list");
            } else if ((n < 1n)) {
              throw new Error("case requires a key expression");
            } else {
              const _sh = xaChkShapeCaseCls(tail(args), null);
              const _dp = xaChkCaseDups(tail(args), null);
              const f1 = xaFeCaseKeysHasVec(tail(args), flags);
              return xaFeScanExpr(cons(head(args), xaChkCaseClsRaw(tail(args), rem)), f1);
            }
          }
          case sym("quote"):
          {
            const n = xaChkPlen(args, 0n);
            if ((n < 0n)) {
              throw new Error("Malformed quote: improper argument list");
            } else if ((!(n === 1n))) {
              throw new Error("quote expects 1 arg");
            } else {
              const f1 = xaFeFlagSet(flags, 1n, (((flags & 1n) === 0n) ? xaNvlHasVec(args) : null));
              return xaFeScanExpr(rem, f1);
            }
          }
          case sym("and"):
          case sym("or"):
          case sym("progn"):
          case sym("values"):
          case sym("catch-return"):
          {
            if ((xaChkPlen(args, 0n) < 0n)) {
              throw new Error(("Malformed " + (al_str(hd) + ": improper argument list")));
            } else {
              return xaFeScanExpr(xaChkPushList(args, rem), flags);
            }
          }
          case sym("->>"):
          {
            const n = xaChkPlen(args, 0n);
            if ((n < 0n)) {
              throw new Error("Malformed ->>: improper argument list");
            } else if ((n < 1n)) {
              throw new Error("Syntax error: ->> requires at least 1 argument");
            } else {
              const _sh = xaChkShapeThreadSteps(tail(args));
              return xaFeScanExpr(xaChkPushList(args, rem), xaFeFlagSet(flags, 4n, true));
            }
          }
          case sym("quasiquote"):
          case sym("defmacro"):
          case sym("defvar"):
          case sym("setq"):
          case sym("while"):
          case sym("module"):
          case sym("import"):
          case sym("defstruct"):
          case sym("struct"):
          case sym("data"):
          case sym("type"):
          case sym("export"):
          case sym("defun"):
          case sym("defun-local"):
          case sym("def"):
          case sym("def-"):
          case sym("par-let"):
          case sym("match"):
          case sym("recv-match"):
          case sym("lambda"):
          case sym("mv-let"):
          case sym("bind"):
          case sym("future"):
          case sym("unquote"):
          case sym("unquote-splicing"):
          case sym("map"):
          case sym("with-arena"):
          case sym("return-val"):
          {
            return xaFeScanExpr(rem, xaFeScanForm(hd, al_str(hd), args, null, null, flags));
          }
          default:
          {
            const raw = al_str(hd);
            const n = al_len(raw);
            if ((n === 0n)) {
              return xaFeScanExpr(xaChkPushProperList(args, rem), flags);
            } else if ((al_at(raw, 0n) === 95n)) {
              return xaFeScanExpr(rem, xaFeScanForm(hd, stringDowncase(raw), args, null, null, flags));
            } else if (((n < 2n) || (n > 16n))) {
              return xaFeScanExpr(xaChkPushProperList(args, rem), flags);
            } else {
              switch (al_at(raw, 0n)) {
                case 65n:
                case 66n:
                case 67n:
                case 68n:
                case 69n:
                case 70n:
                case 73n:
                case 76n:
                case 77n:
                case 79n:
                case 80n:
                case 81n:
                case 82n:
                case 83n:
                case 85n:
                case 86n:
                case 87n:
                {
                  return xaFeScanExpr(rem, xaFeScanForm(hd, stringDowncase(raw), args, null, null, flags));
                }
                case 97n:
                case 98n:
                case 99n:
                case 100n:
                case 101n:
                case 102n:
                case 105n:
                case 108n:
                case 109n:
                case 111n:
                case 112n:
                case 113n:
                case 114n:
                case 115n:
                case 117n:
                case 118n:
                case 119n:
                {
                  if (al_truthy(xaStrHasUpperP(raw, 1n, n))) {
                    return xaFeScanExpr(rem, xaFeScanForm(hd, stringDowncase(raw), args, null, null, flags));
                  } else {
                    return xaFeScanExpr(xaChkPushProperList(args, rem), xaFeFlagSet(flags, 4n, xaMpatBformNameP(raw)));
                  }
                }
                default:
                {
                  return xaFeScanExpr(xaChkPushProperList(args, rem), flags);
                }
              }
            }
          }
        }
      } else {
        return xaFeScanExpr(xaChkPushProperList(expr, rem), flags);
      }
    }
  }
}

/** Fused frontend validator/scanner for top-level `def`/`defun` forms checking internal ops, types, and pass-need flags. */
export function xaFeScanDefun(hn: unknown, args: unknown, rem: unknown, flags: unknown): unknown {
  const isgen = (pairp(args) && pairp(head(args)));
  const fn = (pairp(args) ? xaDefHdrName(head(args)) : null);
  const f0 = xaFeFlagSet(flags, 4n, (al_truthy(isgen) ? isgen : (al_equal(hn, "def") || al_equal(hn, "def-"))));
  if (((!(fn === null)) && pairp(tail(args)) && al_truthy(xaChkParamListP(nth(1n, args))))) {
    const _fnok = (
      al_truthy(xaChkBadBindP(al_str(fn), null))
        ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(fn))); })()
        : true
    );
    const _hdok = (al_truthy(isgen) ? xaChkDeclLoop([head(args)]) : true);
    const _pok = xaChkTypedParams(nth(1n, args));
    const rest = tail(tail(args));
    const _rok = (al_truthy(xaDefunHasRetP(rest)) ? xaChkDeclLoop([nth(1n, rest)]) : true);
    const sig = xaSplitDefunSig(rest);
    const _cok = ((nth(3n, sig) === null) ? true : xaChkDeclLoop([nth(3n, sig)]));
    const f1 = xaFeFlagSet(f0, 4n, al_or(
      nth(2n, sig),
      () => al_or(xaMacRetNeedsP(head(sig), nth(1n, sig)), () => xaRefNeedsTopP([cons(sym("defun"), args)]))
    ));
    const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec([nth(1n, args), nth(1n, sig)]) : null));
    const fntps = (
      al_truthy(isgen)
        ? xaStrListToAvl(nth(2n, xaParseFnHdr(head(args), "Function error")), null)
        : null
    );
    const sp = (
      (al_truthy(head(sig)) && pairp(nth(1n, sig)))
        ? xaSplitRetRefinementTp(nth(1n, sig), null, null, fntps)
        : cons(null, null)
    );
    const s1 = xaChkPushList(nth(4n, sig), null);
    const s2 = ((tail(sp) === null) ? s1 : cons(tail(sp), s1));
    return xaFeScanLoop(rem, xaFeScanExpr(s2, f2));
  } else {
    const f1 = (
      ((!(fn === null)) && pairp(tail(args)) && pairp(tail(tail(args))))
        ? (() => {
          const sig = xaSplitDefunSig(tail(tail(args)));
          return xaFeFlagSet(f0, 4n, al_or(
            nth(2n, sig),
            () => al_or(xaMacParamsNeedP(nth(1n, args)), () => xaMacRetNeedsP(head(sig), nth(1n, sig)))
          ));
        })()
        : f0
    );
    return xaFeScanLoop(rem, xaFeScanExpr(xaChkPushList(args, null), f1));
  }
}

/** Fused single-pass dispatcher combining internal-op checks, `--pure` bans, module nesting checks, and pass-need flags. */
export function xaFeScanFormB(hd: unknown, hn: unknown, args: unknown, istop: unknown, rem: unknown, flags: unknown): unknown {
  if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
    const f1 = xaFeFlagSet(flags, 1n, (al_equal((flags & 1n), 0n) ? xaNvlHasVec(args) : null));
    return xaFeScanLoop(rem, f1);
  } else if (al_equal(hn, "quasiquote")) {
    const f1 = xaFeFlagSet(flags, 4n, true);
    const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec(args) : null));
    if ((pairp(args) && (tail(args) === null))) {
      return xaFeScanLoop(xaChkPushQqUnq([cons(head(args), 0n)], rem), f2);
    } else {
      return xaFeScanLoop(rem, f2);
    }
  } else if ((al_truthy(istop) && al_equal(hn, "defmacro"))) {
    if ((pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
      const _mok = (
        (symbolp(head(args)) && al_truthy(xaChkBadBindP(al_str(head(args)), null)))
          ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(head(args)))); })()
          : true
      );
      const _pok = xaChkDefmacroParamsBad(nth(1n, args));
      const f1 = xaFeFlagSet(flags, 1n, (al_equal((flags & 1n), 0n) ? xaNvlHasVec([head(args), nth(1n, args)]) : null));
      return xaFeScanLoop(xaChkPushExprs(tail(tail(args)), null, rem), f1);
    } else {
      return xaFeScanLoop(rem, flags);
    }
  } else if (al_truthy(xaChkBadOpHeadOpts(hn, al_bool((!(al_equal((flags & 16n), 0n))))))) {
    throw new Error(("Forbidden internal compiler op in user code: " + al_str(hd)));
  } else if (al_equal(hn, "defvar")) {
    const _ok = (
      (pairp(args) && symbolp(head(args)) && al_truthy(xaChkBadBindP(al_str(head(args)), null)))
        ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(head(args)))); })()
        : true
    );
    throw new Error("Pure error: Alien is strictly pure; defvar is not supported");
  } else if (al_equal(hn, "setq")) {
    const _ok = (
      (pairp(args) && symbolp(head(args)) && al_truthy(xaChkBadBindP(al_str(head(args)), true)))
        ? (() => { throw new Error(("Forbidden internal compiler op in user code: " + al_str(head(args)))); })()
        : true
    );
    throw new Error("Pure error: Alien is strictly pure; setq is not supported");
  } else if (al_equal(hn, "while")) {
    throw new Error("Pure error: Alien is strictly pure; while is not supported");
  } else if (al_equal(hn, "module")) {
    if ((istop === null)) {
      throw new Error("Module error: module must be at top level");
    } else {
      const f1 = xaFeFlagSet(flags, 2n, true);
      if (pairp(args)) {
        return xaFeScanLoop(cons(cons(head(args), null), xaChkPushExprs(tail(args), true, rem)), f1);
      } else {
        return xaFeScanLoop(rem, f1);
      }
    }
  } else if (al_equal(hn, "import")) {
    if ((istop === null)) {
      throw new Error("Module error: (import ...) is only allowed at top level or inside (module ...)");
    } else {
      const _ok = xaChkDeclLoop(xaChkPushList(args, null));
      const f1 = xaFeFlagSet(flags, 2n, true);
      const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec(args) : null));
      return xaFeScanLoop(rem, f2);
    }
  } else if ((al_truthy(istop) &&
    (al_equal(hn, "defstruct") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type")))) {
    const _dok = xaChkDeclLoop(xaChkPushList(xaNtDeclArgs(hn, args), null));
    const f1 = xaFeFlagSet(flags, 4n, true);
    const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec(args) : null));
    return xaFeScanLoop(rem, f2);
  } else if ((al_truthy(istop) && al_equal(hn, "trait"))) {
    const f1 = xaFeFlagSet(flags, 4n, true);
    const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec(args) : null));
    return xaFeScanLoop(xaChkTraitArgs(args, rem), f2);
  } else if ((al_truthy(istop) && al_equal(hn, "impl"))) {
    if (pairp(args)) {
      const _dok = xaChkDeclLoop([head(args)]);
      const f1 = xaFeFlagSet(flags, 4n, true);
      const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec(args) : null));
      return xaFeScanLoop(xaChkPushExprs(tail(args), true, rem), f2);
    } else {
      throw new Error("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)");
    }
  } else if ((al_truthy(istop) && al_equal(hn, "export"))) {
    const f1 = xaFeFlagSet(flags, 1n, (al_equal((flags & 1n), 0n) ? xaNvlHasVec(args) : null));
    return xaFeScanLoop(xaChkSymsOrExprs(args, null, rem), f1);
  } else if ((al_truthy(istop) && (al_equal(hn, "extern-c") || al_equal(hn, "export-c")))) {
    const _dok = xaChkDeclLoop(xaChkPushList(args, null));
    return xaFeScanLoop(rem, flags);
  } else if ((al_truthy(istop) &&
    (al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-")))) {
    return xaFeScanDefun(hn, args, rem, flags);
  } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
    if (pairp(args)) {
      const f1 = xaFeFlagSet(flags, 4n, (al_equal(hn, "par-let") ? true : xaMacBndsTypedP(head(args))));
      const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec(head(args)) : null));
      return xaFeScanLoop(xaChkPushExprs(tail(args), null, xaChkLetBnds(head(args), rem)), f2);
    } else {
      return xaFeScanLoop(xaChkPushExprs(args, null, rem), xaFeFlagSet(flags, 4n, al_equal(hn, "par-let")));
    }
  } else if (al_equal(hn, "cond")) {
    return xaFeScanLoop(xaChkCondCls(args, rem), flags);
  } else if (al_equal(hn, "case")) {
    if (pairp(args)) {
      const f1 = xaFeCaseKeysHasVec(tail(args), flags);
      return xaFeScanLoop(cons(cons(head(args), null), xaChkCaseCls(tail(args), rem)), f1);
    } else {
      return xaFeScanLoop(xaChkPushExprs(args, null, rem), flags);
    }
  } else if (al_equal(hn, "match")) {
    const f1 = xaFeFlagSet(flags, 4n, true);
    if (pairp(args)) {
      const f2 = xaFeMatchPatsHasVec(tail(args), f1);
      return xaFeScanLoop(cons(cons(head(args), null), xaChkMatchCls(tail(args), rem)), f2);
    } else {
      return xaFeScanLoop(xaChkPushExprs(args, null, rem), f1);
    }
  } else if (al_equal(hn, "recv-match")) {
    const __th_1 = true;
    const __th_2 = xaFeFlagSet(flags, 4n, __th_1);
    const __th_3 = xaFeMatchPatsHasVec(args, __th_2);
    return xaFeScanLoop(xaChkRecvCls(args, rem), __th_3);
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      const _idok = xaPureIdChk(xaRefLamStripPreds(head(args)));
      const _pok = xaChkTypedParams(head(args));
      const lh = xaParseLambdaHdr(args);
      const _rok = (al_truthy(nth(2n, lh)) ? xaChkDeclLoop([nth(3n, lh)]) : true);
      const f0 = xaFeFlagSet(flags, 4n, xaRefLamBindersNeedP(head(args)));
      const f1 = xaFeFlagSet(f0, 1n, (al_equal((f0 & 1n), 0n) ? xaNvlHasVec([nth(0n, lh), nth(3n, lh)]) : null));
      return xaFeScanLoop(xaChkPushExprs(nth(4n, lh), null, rem), f1);
    } else {
      return xaFeScanLoop(xaChkPushExprs(args, null, rem), flags);
    }
  } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
    const f1 = xaFeFlagSet(flags, 4n, al_equal(hn, "bind"));
    if (pairp(args)) {
      const _idok = xaPureIdChk(head(args));
      const _pok = xaChkTypedParams(head(args));
      const f2 = xaFeFlagSet(f1, 1n, (al_equal((f1 & 1n), 0n) ? xaNvlHasVec([head(args)]) : null));
      return xaFeScanLoop(xaChkPushExprs(tail(args), null, rem), f2);
    } else {
      return xaFeScanLoop(xaChkPushExprs(args, null, rem), f1);
    }
  } else if ((al_equal(hn, "future") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    (al_equal(hn, "map") && al_truthy(xaMacEvenLenP(args))))) {
    return xaFeScanLoop(xaChkPushProperExprs(args, null, rem), xaFeFlagSet(flags, 4n, true));
  } else if (al_equal(hn, "with-arena")) {
    return xaFeScanLoop(xaChkPushProperExprs(args, null, rem), xaFeFlagSet(flags, 8n, true));
  } else {
    return xaFeScanLoop(xaChkPushProperExprs(args, null, rem), flags);
  }
}

/** Runs shape, duplicate-binder, and fused frontend checks on one compound form. */
export function xaFeScanForm(hd: unknown, hn: unknown, args: unknown, istop: unknown, rem: unknown, flags: unknown): unknown {
  const _shape = xaChkShapeForm(hn, args);
  if (al_equal(hn, "quote")) {
    const f1 = xaFeFlagSet(flags, 1n, (al_equal((flags & 1n), 0n) ? xaNvlHasVec(args) : null));
    return xaFeScanLoop(rem, f1);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    if ((xaChkPlen(args, 0n) < 0n)) {
      throw new Error("Malformed vector literal: improper argument list");
    } else {
      const f1 = xaFeFlagSet(flags, 1n, (al_equal((flags & 1n), 0n) ? xaNvlHasVec(args) : null));
      return xaFeScanLoop(rem, f1);
    }
  } else {
    const _dup = xaChkDupForm(hn, args);
    return xaFeScanFormB(hd, hn, args, istop, rem, flags);
  }
}

/**
 * Selectively normalizes vector/f64 literals per top-level form via `xa-nvl-loop`, skipping forms that
 * contain none and falling back on improper lists.
 */
export function xaNvlFormsLoop(xs: unknown, orig: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    const f = head(xs);
    const nf = (al_truthy(xaNvlHasVec([f])) ? xaNvlLoop([cons(1n, f)], null) : f);
    return xaNvlFormsLoop(tail(xs), orig, cons(nf, acc));
  } else {
    return xaNvlLoop([cons(1n, orig)], null);
  }
}

/**
 * Entry point for vector/f64 literal normalization, dispatching single symbol-headed forms directly to
 * `xa-nvl-loop` and form lists through `xa-nvl-forms-loop`.
 */
export function xaNvlForms(forms0: unknown): unknown {
  if ((pairp(forms0) && symbolp(head(forms0)))) {
    return xaNvlLoop([cons(1n, forms0)], null);
  } else {
    return xaNvlFormsLoop(forms0, forms0, null);
  }
}

/** Explicit-stack single-pass frontend scan validating user forms and computing `(vec|mod|mac|uniq)` feature flags. */
export function xaFeScanLoop(stk: unknown, flags: unknown): unknown {
  if ((stk === null)) {
    return flags;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const istop = tail(top);
    if (symbolp(expr)) {
      const sn = al_str(expr);
      if (al_truthy(xaChkBadValSymP(sn))) {
        throw new Error(("Forbidden internal compiler op in user code: " + sn));
      } else {
        return xaFeScanLoop(rem, flags);
      }
    } else if ((pairp(expr) === null)) {
      const f1 = xaFeFlagSet(flags, 1n, (vecp(expr) || f64p(expr)));
      return xaFeScanLoop(rem, f1);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if (symbolp(hd)) {
        switch (hd) {
          case sym("if"):
          {
            const n = xaChkPlen(args, 0n);
            if (((n < 2n) || (n > 3n))) {
              if ((n < 0n)) {
                throw new Error("Malformed if: improper argument list");
              } else {
                throw new Error("Malformed if");
              }
            } else {
              return xaFeScanLoop(xaChkPushExprs(args, null, rem), flags);
            }
          }
          case sym("and"):
          case sym("or"):
          case sym("progn"):
          case sym("values"):
          case sym("catch-return"):
          {
            if ((xaChkPlen(args, 0n) < 0n)) {
              throw new Error(("Malformed " + (al_str(hd) + ": improper argument list")));
            } else {
              return xaFeScanLoop(xaChkPushExprs(args, null, rem), flags);
            }
          }
          case sym("quote"):
          case sym("quasiquote"):
          case sym("defmacro"):
          case sym("defvar"):
          case sym("setq"):
          case sym("while"):
          case sym("module"):
          case sym("import"):
          case sym("defstruct"):
          case sym("struct"):
          case sym("data"):
          case sym("type"):
          case sym("export"):
          case sym("defun"):
          case sym("defun-local"):
          case sym("def"):
          case sym("def-"):
          case sym("trait"):
          case sym("impl"):
          case sym("let"):
          case sym("par-let"):
          case sym("let*"):
          case sym("cond"):
          case sym("case"):
          case sym("match"):
          case sym("recv-match"):
          case sym("lambda"):
          case sym("mv-let"):
          case sym("bind"):
          case sym("future"):
          case sym("->>"):
          case sym("unquote"):
          case sym("unquote-splicing"):
          case sym("map"):
          case sym("with-arena"):
          case sym("return-val"):
          {
            return xaFeScanForm(hd, al_str(hd), args, istop, rem, flags);
          }
          default:
          {
            const raw = al_str(hd);
            const n = al_len(raw);
            if (((n > 0n) && (!(al_at(raw, 0n) === 95n)) && (xaStrHasUpperP(raw, 0n, n) === null))) {
              return xaFeScanLoop(xaChkPushProperExprs(args, null, rem), xaFeFlagSet(flags, 4n, xaMpatBformNameP(raw)));
            } else {
              return xaFeScanForm(hd, stringDowncase(raw), args, istop, rem, flags);
            }
          }
        }
      } else {
        return xaFeScanLoop(xaChkPushProperExprs(expr, null, rem), flags);
      }
    }
  }
}

/** Entry point executing the fused frontend validation and feature-flag scan (flag bit 16 allows host stash ops). */
export function xaFeScanFormsOpts(forms: unknown, allowStash: unknown): unknown {
  return xaFeScanLoop(xaChkPushExprs(forms, true, null), (al_truthy(allowStash) ? 16n : 0n));
}

/**
 * Scans reversed top-level forms one by one in the exact order `xa-chk-push-exprs` pops them, recording which
 * individual forms set flag bit 1 (vector/f64 literal) so `xa-nvl-loop` skips all remaining forms.
 */
export function xaFeScanRevForms(rforms: unknown, baseFlags: unknown, allFlags: unknown, tagged: unknown): unknown {
  if ((rforms === null)) {
    return cons(allFlags, tagged);
  } else {
    const f = head(rforms);
    const ff = xaFeScanLoop([cons(f, true)], baseFlags);
    return xaFeScanRevForms(tail(rforms), baseFlags, (allFlags | ff), cons(cons(f, al_bool((!((ff & 1n) === 0n)))), tagged));
  }
}

/** Rebuilds top-level forms from `(form . has-vec)` tags, normalizing only forms that flagged bit 1. */
export function xaNvlApplyTagged(tagged: unknown, acc: unknown): unknown {
  if ((tagged === null)) {
    return reverse(acc);
  } else {
    const it = head(tagged);
    const f = head(it);
    return xaNvlApplyTagged(tail(tagged), cons((al_truthy(tail(it)) ? xaNvlLoop([cons(1n, f)], null) : f), acc));
  }
}

/**
 * Frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding stdlib
 * and allowing host stash ops in trusted evaluator builds. A program the scan finds nothing to expand in still
 * runs the expansion when `xa-tr-needs-p` sees trait syntax or a binder taking the reserved `__xat_` namespace, so
 * Pass A's reserved-name check covers a program of plain `defun` / `defun-local` / `extern-c` forms too, and when
 * `xa-ref-needs-p` sees refinement syntax: a `defun`-only unit, or one whose modules a user-macro expansion already
 * flattened into `defun`s, skipped `xa-ref-desugar` and failed "Type i64 expects 0 type arguments" on valid specs.
 */
export function xaPrepFormsOpts(forms0: unknown, embed: unknown, allowStash: unknown): unknown {
  const properTop = (
    pairp(forms0)
      ? (pairp(tail(forms0)) ? ((!symbolp(head(forms0))) ? xaProperListP(forms0) : null) : null)
      : null
  );
  const sr = (
    al_truthy(properTop)
      ? xaFeScanRevForms(reverse(forms0), (al_truthy(allowStash) ? 16n : 0n), (al_truthy(allowStash) ? 16n : 0n), null)
      : null
  );
  const flags = (al_truthy(properTop) ? head(sr) : xaFeScanFormsOpts(forms0, allowStash));
  const forms = (((flags & 1n) === 0n) ? forms0 : (al_truthy(properTop) ? xaNvlApplyTagged(tail(sr), null) : xaNvlForms(forms0)));
  const hasmod = al_bool((!(al_equal((flags & 2n), 0n))));
  const modded = (al_truthy(hasmod) ? xaExpandModules(forms) : forms);
  const expanded = (al_truthy(hasmod) ? xaExpandMacros(modded) : ((!(al_equal((flags & 4n), 0n))) ? xaExpandMacrosBody(modded, 0n) : (al_truthy(xaTrNeedsP(modded)) ? xaExpandMacrosBody(modded, 0n) : (al_truthy(xaRefNeedsP(modded)) ? xaExpandMacrosBody(modded, 0n) : modded))));
  if (al_truthy(embed)) {
    return xaPrepEmbedStd(expanded);
  } else {
    return xaPrepCheckReservedStd(expanded);
  }
}

/** Standard frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding the stdlib. */
export function xaPrepFormsWith(forms0: unknown, embed: unknown): unknown {
  return xaPrepFormsOpts(forms0, embed, null);
}

