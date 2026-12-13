// [Alien pure view (ts) | 232 fns, 0 structs | 0 effectful]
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

/**
 * Conservative pure (non-effectful) allowlist: ops with no side effects,
 * I/O, actor, JIT, or mutation. Totality / trap-freedom is tracked separately
 * by xao-total-expr-p so partial pure ops (car, f32-vec-ref, *-get-or,
 * list-head-or, try-parse-lisp, etc.) are never dropped or reordered across traps.
 */
export function xaoPureOpP(sym_2: unknown): unknown {
  switch (sym_2) {
    case sym("+"):
    {
      return true;
    }
    case sym("-"):
    {
      return true;
    }
    case sym("*"):
    {
      return true;
    }
    case sym("fx+"):
    {
      return true;
    }
    case sym("fx-"):
    {
      return true;
    }
    case sym("fx*"):
    {
      return true;
    }
    case sym("fxand"):
    {
      return true;
    }
    case sym("fxor"):
    {
      return true;
    }
    case sym("fxxor"):
    {
      return true;
    }
    case sym("fxshl"):
    {
      return true;
    }
    case sym("fxshr"):
    {
      return true;
    }
    case sym("fx<"):
    {
      return true;
    }
    case sym("fx>"):
    {
      return true;
    }
    case sym("fx<="):
    {
      return true;
    }
    case sym("fx>="):
    {
      return true;
    }
    case sym("fx="):
    {
      return true;
    }
    case sym("<"):
    {
      return true;
    }
    case sym(">"):
    {
      return true;
    }
    case sym("<="):
    {
      return true;
    }
    case sym(">="):
    {
      return true;
    }
    case sym("="):
    {
      return true;
    }
    case sym("eq"):
    {
      return true;
    }
    case sym("equal"):
    {
      return true;
    }
    case sym("not"):
    {
      return true;
    }
    case sym("null"):
    {
      return true;
    }
    case sym("pairp"):
    {
      return true;
    }
    case sym("numberp"):
    {
      return true;
    }
    case sym("stringp"):
    {
      return true;
    }
    case sym("symbolp"):
    {
      return true;
    }
    case sym("vecp"):
    {
      return true;
    }
    case sym("mapp"):
    {
      return true;
    }
    case sym("pidp"):
    {
      return true;
    }
    case sym("cons"):
    {
      return true;
    }
    case sym("list"):
    {
      return true;
    }
    case sym("vec"):
    {
      return true;
    }
    case sym("vec-make"):
    {
      return true;
    }
    case sym("car"):
    {
      return true;
    }
    case sym("cdr"):
    {
      return true;
    }
    case sym("len"):
    {
      return true;
    }
    case sym("length"):
    {
      return true;
    }
    case sym("string-length"):
    {
      return true;
    }
    case sym("vec-len"):
    {
      return true;
    }
    case sym("vec-append"):
    {
      return true;
    }
    case sym("vec-push"):
    {
      return true;
    }
    case sym("vec-sub"):
    {
      return true;
    }
    case sym("vec-take"):
    {
      return true;
    }
    case sym("vec-drop"):
    {
      return true;
    }
    case sym("vec-tail"):
    {
      return true;
    }
    case sym("map-len"):
    {
      return true;
    }
    case sym("map-get-or"):
    {
      return true;
    }
    case sym("get-or"):
    {
      return true;
    }
    case sym("vec-get-or"):
    {
      return true;
    }
    case sym("pvec-get-or"):
    {
      return true;
    }
    case sym("list-head-or"):
    {
      return true;
    }
    case sym("try-parse-lisp"):
    {
      return true;
    }
    case sym("f64"):
    {
      return true;
    }
    case sym("%f64"):
    {
      return true;
    }
    case sym("f64+"):
    {
      return true;
    }
    case sym("f64-"):
    {
      return true;
    }
    case sym("f64*"):
    {
      return true;
    }
    case sym("f64<"):
    {
      return true;
    }
    case sym("f64>"):
    {
      return true;
    }
    case sym("f64="):
    {
      return true;
    }
    case sym("f64-floor"):
    {
      return true;
    }
    case sym("f64-ceil"):
    {
      return true;
    }
    case sym("f64-trunc"):
    {
      return true;
    }
    case sym("f64-vec-make"):
    {
      return true;
    }
    case sym("f32-vec-make"):
    {
      return true;
    }
    case sym("f32-vec-from-list"):
    {
      return true;
    }
    case sym("f32-vecp"):
    {
      return true;
    }
    case sym("f64-vecp"):
    {
      return true;
    }
    case sym("f32-vec-len"):
    {
      return true;
    }
    case sym("f32-vec-ref"):
    {
      return true;
    }
    case sym("f32-vec-set"):
    {
      return true;
    }
    case sym("f32-vec-dot"):
    {
      return true;
    }
    case sym("f32-vec-add"):
    {
      return true;
    }
    case sym("f32-vec-scale"):
    {
      return true;
    }
    case sym("f32-vec-sum"):
    {
      return true;
    }
    case sym("i32-vec-make"):
    {
      return true;
    }
    case sym("i32-vec-from-list"):
    {
      return true;
    }
    case sym("i32-vecp"):
    {
      return true;
    }
    case sym("i32-vec-len"):
    {
      return true;
    }
    case sym("i32-vec-ref"):
    {
      return true;
    }
    case sym("i32-vec-set"):
    {
      return true;
    }
    case sym("i32-vec-add"):
    {
      return true;
    }
    case sym("i32-vec-dot"):
    {
      return true;
    }
    case sym("i32-vec-sum"):
    {
      return true;
    }
    case sym("u8-vec-make"):
    {
      return true;
    }
    case sym("u8-vec-from-list"):
    {
      return true;
    }
    case sym("u8-vecp"):
    {
      return true;
    }
    case sym("u8-vec-len"):
    {
      return true;
    }
    case sym("u8-vec-ref"):
    {
      return true;
    }
    case sym("u8-vec-set"):
    {
      return true;
    }
    case sym("u8-vec-u16-at"):
    {
      return true;
    }
    case sym("u8-vec-u32-at"):
    {
      return true;
    }
    case sym("u8-vec-u56-at"):
    {
      return true;
    }
    case sym("u8-vec-set-u16"):
    {
      return true;
    }
    case sym("u8-vec-set-u32"):
    {
      return true;
    }
    case sym("u8-vec-set-u56"):
    {
      return true;
    }
    case sym("u8-vec-copy"):
    {
      return true;
    }
    case sym("u8-vec-fill"):
    {
      return true;
    }
    case sym("u8-vec-eq-range"):
    {
      return true;
    }
    case sym("u8-vec-find"):
    {
      return true;
    }
    case sym("u8-vec-sum"):
    {
      return true;
    }
    case sym("crc32-ieee-str"):
    {
      return true;
    }
    case sym("crc32-ieee-u8-vec"):
    {
      return true;
    }
    case sym("adler32-update"):
    {
      return true;
    }
    case sym("adler32-combine"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Return true if a symbol starts with '!' (capability tag or linear type sigil). */
export function xaoSymBangP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/**
 * Check whether a type annotation names the fixnum-backed machine integer (i64 or fixnum): the only integer type
 * whose values are known to carry the 61-bit fix61 range the fixnum-only rewrite families assume.
 */
export function xaoI64TypeP(ty: unknown): unknown {
  return (
    symbolp(ty)
      ? (() => {
        const s = stringDowncase(al_str(ty));
        return (al_equal(s, "i64") || al_equal(s, "fixnum"));
      })()
      : null
  );
}

/**
 * Check whether a type annotation names the exact arbitrary-precision integer `int` (alias `integer`). It carries no
 * fix61 range, so wrap-or-trap fixnum reasoning is unavailable on it even though its values are exact integers.
 */
export function xaoExactIntTypeP(ty: unknown): unknown {
  return (
    symbolp(ty)
      ? (() => {
        const s = stringDowncase(al_str(ty));
        return (al_equal(s, "int") || al_equal(s, "integer"));
      })()
      : null
  );
}

/**
 * Check whether a type annotation names the numeric union `num` (alias `number`), which widens from i64, int and
 * f64; a `num` value may be a float, so arithmetic over it is unmodelled here and every such rewrite fails closed.
 */
export function xaoNumTypeP(ty: unknown): unknown {
  return (
    symbolp(ty)
      ? (() => {
        const s = stringDowncase(al_str(ty));
        return (al_equal(s, "num") || al_equal(s, "number"));
      })()
      : null
  );
}

/**
 * Check whether a type annotation names an exact integer type: the fixnum-backed i64/fixnum or the
 * arbitrary-precision int/integer. Exactness alone never licenses a fixnum-only rewrite (see xao-i64-type-p).
 */
export function xaoIntTypeP(ty: unknown): unknown {
  return al_or(xaoI64TypeP(ty), () => xaoExactIntTypeP(ty));
}

/**
 * Unwrap a Wave-T12 refinement type `(Base binder pred ...)` to its base, bounded so a malformed or cyclic
 * annotation cannot loop; any other annotation is returned unchanged.
 */
// local
function xaoDeclTypeBase(ty: unknown, depth: bigint): unknown {
  if (((depth < 32n) && al_truthy(xaoRefineTypeFormP(ty, null, null)))) {
    return xaoDeclTypeBase(head(ty), al_wrap((depth + 1n)));
  } else {
    return ty;
  }
}

/**
 * Map a declared binder or parameter annotation to the type-environment kind it forces, or nil when the annotation
 * decides nothing: `int` binds the exact-integer kind (no fix61 facts) and `num` the fail-closed numeric kind, so
 * neither can ever be refined into a fixnum fact by the surrounding RHS or call-site inference. A Wave-T12
 * refinement is classified by its base, so `(int p (>= p 0))` keeps the exact-integer kind of `int`.
 */
export function xaoDeclaredTypeKind(ty: unknown): unknown {
  const base = xaoDeclTypeBase(ty, 0n);
  if (al_truthy(xaoExactIntTypeP(base))) {
    return sym("exact-int");
  } else if (al_truthy(xaoNumTypeP(base))) {
    return sym("num");
  } else {
    return xaoT15DeclKind(base, null, null);
  }
}

/**
 * Resolve a declared annotation to the fail-closed kind it forces, following `(type ...)` aliases (0-parameter and
 * generic, substituting the arguments at the use site) and unwrapping Wave-T12 refinements, with the usual cycle
 * and depth guards, so `(type PosInt (int p (>= p 0)))`, a plain `(type MyInt int)` and `(type (Id a) a)` applied
 * as `(Id num)` all keep the fail-closed kind of their base instead of looking like an unknown type.
 */
// local
function xaoDeclKindResolve(ty: unknown, subst: unknown, aliases: unknown, visiting: unknown, depth: bigint): unknown {
  const base = xaoDeclTypeBase(ty, 0n);
  if (al_truthy(xaoExactIntTypeP(base))) {
    return sym("exact-int");
  } else if (al_truthy(xaoNumTypeP(base))) {
    return sym("num");
  } else if ((!(xaoT15DeclKind(base, subst, aliases) === null))) {
    return sym("num");
  } else if ((depth >= 24n)) {
    return null;
  } else if (al_truthy(xaoNonNilSymP(base))) {
    const s = stringDowncase(al_str(base));
    if (((!(subst === null)) && subst.has(s))) {
      return xaoDeclKindResolve((subst.get(s) ?? null), null, aliases, visiting, al_wrap((depth + 1n)));
    } else if (((aliases === null) || visiting.has(s) || (!aliases.has(s)))) {
      return null;
    } else {
      const entry = (aliases.get(s) ?? null);
      if ((al_eq(al_at(entry, 0n), sym("alias")) && (al_at(entry, 1n) === null))) {
        const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : aliases);
        return xaoDeclKindResolve(al_at(entry, 2n), null, eal, mapPut(visiting, s, true), al_wrap((depth + 1n)));
      } else {
        return null;
      }
    }
  } else if ((pairp(base) &&
    al_truthy(xaoProperListP(base)) &&
    al_truthy(xaoNonNilSymP(head(base))) &&
    (!(aliases === null)))) {
    const s = stringDowncase(al_str(head(base)));
    const args = tail(base);
    if ((visiting.has(s) || (!aliases.has(s)))) {
      return null;
    } else {
      const entry = (aliases.get(s) ?? null);
      if ((al_eq(al_at(entry, 0n), sym("alias")) &&
        (!(al_at(entry, 1n) === null)) &&
        (xaoProperListLen(args) === xaoProperListLen(al_at(entry, 1n))))) {
        const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : aliases);
        return xaoDeclKindResolve(al_at(entry, 2n), xaoTyuseBind(al_at(entry, 1n), args, subst, new Map()), eal, mapPut(visiting, s, true), al_wrap((depth + 1n)));
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/**
 * Alias-aware declared kind: same contract as xao-declared-type-kind, but an annotation naming a declared alias is
 * followed to its target first, so an `int` or `num` reached through an alias still fails closed.
 */
export function xaoDeclaredTypeKindAl(ty: unknown, aliases: unknown): unknown {
  if ((aliases === null)) {
    return xaoDeclaredTypeKind(ty);
  } else {
    return xaoDeclKindResolve(ty, null, aliases, new Map(), 0n);
  }
}

/** Check whether a type annotation names a list type (bare list or parameterized (list T)). */
export function xaoListTypeP(ty: unknown): unknown {
  return (
    (symbolp(ty) && al_equal(stringDowncase(al_str(ty)), "list")) ||
    (pairp(ty) && (symbolp(head(ty)) && al_equal(stringDowncase(al_str(head(ty))), "list")))
  );
}

/** Extract the bound variable symbol from an untyped or typed let/let* binding pair (rejecting `&rest` and malformed shapes). */
export function xaoBindVarSym(b: unknown): unknown {
  if ((!pairp(b))) {
    return null;
  } else if ((head(b) === null)) {
    return sym("__xa_nil_sym");
  } else if ((symbolp(head(b)) && (!al_truthy(xaoRestKwP(head(b)))))) {
    return head(b);
  } else if ((pairp(head(b)) && al_truthy(xaoListLenEq(head(b), 2n)) && (head(head(b)) === null))) {
    return sym("__xa_nil_sym");
  } else if ((pairp(head(b)) &&
    al_truthy(xaoListLenEq(head(b), 2n)) &&
    symbolp(head(head(b))) &&
    (!al_truthy(xaoRestKwP(head(head(b))))))) {
    return head(head(b));
  } else {
    return null;
  }
}

/** Extract the optional type annotation from a typed let/let* binding pair. */
export function xaoBindVarType(b: unknown): unknown {
  if ((pairp(b) && pairp(head(b)) && pairp(tail(head(b))) && (tail(tail(head(b))) === null))) {
    return head(tail(head(b)));
  } else {
    return null;
  }
}

/** Return true if a form is the `&rest` variadic parameter keyword symbol. */
export function xaoRestKwP(x: unknown): boolean {
  return (al_truthy(xaoNonNilSymP(x)) ? al_equal(stringDowncase(al_str(x)), "&rest") : null);
}

/**
 * Return true if a declared type annotation is non-empty and names no exact integer type (so neither i64/fixnum nor
 * int/integer); such a binder gets no integer facts at all.
 */
export function xaoNonIntTypeP(ty: unknown): boolean {
  return (al_bool((!(ty === null))) && al_bool((!al_truthy(xaoIntTypeP(ty)))));
}

/** Extract the parameter symbol from a bare, typed, or refined function parameter spec, skipping `&rest`. */
export function xaoParamSym(p: unknown): unknown {
  if ((p === null)) {
    return sym("__xa_nil_sym");
  } else if (al_truthy(xaoRestKwP(p))) {
    return null;
  } else if (symbolp(p)) {
    return p;
  } else if ((pairp(p) &&
    ((head(p) === null) || symbolp(head(p))) &&
    (!al_truthy(xaoRestKwP(head(p)))) &&
    pairp(tail(p)) &&
    ((tail(tail(p)) === null) || (pairp(tail(tail(p))) && (tail(tail(tail(p))) === null))))) {
    if ((head(p) === null)) {
      return sym("__xa_nil_sym");
    } else {
      return head(p);
    }
  } else {
    return null;
  }
}

/** Extract the optional type annotation from a typed or refined function parameter spec. */
export function xaoParamType(p: unknown): unknown {
  if ((pairp(p) &&
    ((head(p) === null) || symbolp(head(p))) &&
    (!al_truthy(xaoRestKwP(head(p)))) &&
    pairp(tail(p)) &&
    ((tail(tail(p)) === null) || (pairp(tail(tail(p))) && (tail(tail(tail(p))) === null))))) {
    return head(tail(p));
  } else {
    return null;
  }
}

/** Record all parameter names from a parameter list into the lexical shadow map. */
export function xaoShadowAddParams(params: readonly unknown[], shadow: XaoShadowSet): XaoShadowSet {
  if ((params === null)) {
    return shadow;
  } else {
    const ps = xaoParamSym(head(params));
    if ((ps === null)) {
      return xaoShadowAddParams(tail(params), shadow);
    } else {
      return xaoShadowAddParams(tail(params), mapPut(shadow, ps, true));
    }
  }
}

/** Record a list of bound variable symbols (including nil sentinel) into the lexical shadow map. */
export function xaoShadowAddSyms(syms: readonly unknown[], shadow: XaoShadowSet): XaoShadowSet {
  if ((syms === null)) {
    return shadow;
  } else {
    const s = head(syms);
    if ((s === null)) {
      return xaoShadowAddSyms(tail(syms), mapPut(shadow, sym("__xa_nil_sym"), true));
    } else if (symbolp(s)) {
      return xaoShadowAddSyms(tail(syms), mapPut(shadow, s, true));
    } else {
      return xaoShadowAddSyms(tail(syms), shadow);
    }
  }
}

/** Remove shadowed symbols from the known integer/list/non-int type environment. */
export function xaoIntvarsDelSyms(syms: readonly unknown[], iv: XaoSymAnyMap): XaoSymAnyMap {
  if ((syms === null)) {
    return iv;
  } else {
    const s = head(syms);
    if (symbolp(s)) {
      return xaoIntvarsDelSyms(tail(syms), mapDel(iv, s));
    } else {
      return xaoIntvarsDelSyms(tail(syms), iv);
    }
  }
}

/**
 * Mark setq-mutated symbols as `'non-int` so mutation invalidates integer/list facts and blocks i64 laws on reassigned variables.
 * A variable whose kind came from an `int` or `num` type keeps a fail-closed numeric kind instead: its value is no
 * longer a known exact integer, but it may still be one, so no fixnum-only or custom rewrite may observe it.
 */
export function xaoIntvarsDelMutSyms(syms: readonly unknown[], iv: XaoSymAnyMap): XaoSymAnyMap {
  if ((syms === null)) {
    return iv;
  } else {
    const s = head(syms);
    if (symbolp(s)) {
      return xaoIntvarsDelMutSyms(tail(syms), mapPut(iv, s, (al_truthy(xaoVarIsNonfixTypedP(s, iv)) ? sym("num") : sym("non-int"))));
    } else {
      return xaoIntvarsDelMutSyms(tail(syms), iv);
    }
  }
}

/** Mark a list of newly bound pattern or binder symbols as `'non-int` in the type environment. */
export function xaoIntvarsMarkNonIntSyms(syms: readonly unknown[], iv: XaoSymAnyMap): XaoSymAnyMap {
  if ((syms === null)) {
    return iv;
  } else {
    const s = head(syms);
    if (symbolp(s)) {
      return xaoIntvarsMarkNonIntSyms(tail(syms), mapPut(iv, s, sym("non-int")));
    } else {
      return xaoIntvarsMarkNonIntSyms(tail(syms), iv);
    }
  }
}

/** Remove parameter names from the known integer/list type environment on inner binder entry. */
export function xaoIntvarsDelParams(params: readonly unknown[], iv: XaoSymAnyMap): XaoSymAnyMap {
  if ((params === null)) {
    return iv;
  } else {
    const ps = xaoParamSym(head(params));
    if ((ps === null)) {
      return xaoIntvarsDelParams(tail(params), iv);
    } else {
      return xaoIntvarsDelParams(tail(params), mapDel(iv, ps));
    }
  }
}

/** Build a typed `'non-int` type-env entry carrying the declared type and its defining alias map for match-binder resolution. */
export function xaoMkNonIntIv(ty: unknown, aliases: unknown): unknown {
  if ((ty === null)) {
    return sym("non-int");
  } else {
    return cons(sym("non-int"), cons(ty, aliases));
  }
}

/** Build a typed `'list` type-env entry carrying the declared list type and its defining alias map. */
export function xaoMkListIv(ty: unknown, aliases: unknown): unknown {
  if ((ty === null)) {
    return sym("list");
  } else {
    return cons(sym("list"), cons(ty, aliases));
  }
}

/** Return true if a type-environment entry represents a non-integer value (bare `'non-int` or typed `('non-int . (ty . al))`). */
export function xaoIvkNonIntP(k: unknown): boolean {
  return (al_eq(k, sym("non-int")) || (pairp(k) && al_eq(head(k), sym("non-int"))));
}

/** Return true if a type-environment entry represents a list value (bare `'list` or typed `('list . (ty . al))`). */
export function xaoIvkListP(k: unknown): boolean {
  return (al_eq(k, sym("list")) || (pairp(k) && al_eq(head(k), sym("list"))));
}

/** Extract the `(ty . aliases)` pair from a typed `'non-int` or `'list` type-environment entry, or nil if untyped. */
export function xaoIvkTypeEnv(k: unknown): unknown {
  if ((pairp(k) && (al_eq(head(k), sym("non-int")) || al_eq(head(k), sym("list"))) && pairp(tail(k)))) {
    return tail(k);
  } else {
    return null;
  }
}

/**
 * Tail-recursive binder parameter environment updater tracking `&rest` so both typed and bare rest params are marked `'non-int`;
 * a declared `int` or `num` binder takes its fail-closed kind instead of inheriting any outer fixnum fact.
 */
export function xaoIntvarsUpdateBinderParamsLoop(params: readonly unknown[], iv: XaoSymAnyMap, afterRest: boolean, aliases: unknown): XaoSymAnyMap {
  if ((params === null)) {
    return iv;
  } else {
    const p = head(params);
    if (al_truthy(xaoRestKwP(p))) {
      return xaoIntvarsUpdateBinderParamsLoop(tail(params), iv, true, aliases);
    } else {
      const ps = xaoParamSym(p);
      const pt = xaoParamType(p);
      const dk = xaoDeclaredTypeKindAl(pt, aliases);
      if ((ps === null)) {
        return xaoIntvarsUpdateBinderParamsLoop(tail(params), iv, afterRest, aliases);
      } else {
        return xaoIntvarsUpdateBinderParamsLoop(tail(params), (al_truthy(afterRest) ? mapPut(iv, ps, sym("non-int")) : ((!(dk === null)) ? mapPut(iv, ps, dk) : (al_truthy(xaoNonIntTypeP(pt)) ? mapPut(iv, ps, xaoMkNonIntIv(pt, aliases)) : mapDel(iv, ps)))), afterRest, aliases);
      }
    }
  }
}

/** Update the type environment on lambda or bind/mv-let entry: drop outer facts and mark rest or non-int binders as `'non-int`. */
export function xaoIntvarsUpdateBinderParams(params: readonly unknown[], iv: XaoSymAnyMap): XaoSymAnyMap {
  return xaoIntvarsUpdateBinderParamsLoop(params, iv, null, null);
}

/**
 * Alias-aware lambda binder environment update: a binder annotated with a declared alias of `int` or `num` keeps
 * that fail-closed kind instead of reading as an unknown, non-integer type.
 */
export function xaoIntvarsUpdateBinderParamsAl(params: readonly unknown[], iv: XaoSymAnyMap, aliases: unknown): XaoSymAnyMap {
  return xaoIntvarsUpdateBinderParamsLoop(params, iv, null, aliases);
}

/**
 * Collect variable symbols bound by a match/recv-match pattern, skipping wildcards and literals. A bare
 * top-level `else` clause head is the catch-all and binds nothing; an `else` nested in a pattern is a variable.
 */
export function xaoCollectMatchPatVars(pat: unknown, acc: unknown): unknown {
  if (al_eq(pat, sym("else"))) {
    return acc;
  } else {
    return xaoCollectMatchSubpatVars(pat, acc);
  }
}

/** Collect variable symbols bound by a (sub-)pattern, where every symbol except `_`, `nil` and `t` binds. */
export function xaoCollectMatchSubpatVars(pat: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    if (al_eq(pat, sym("_"))) {
      return acc;
    } else {
      return cons(pat, acc);
    }
  } else if (pairp(pat)) {
    if ((symbolp(head(pat)) &&
      (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))))) {
      return acc;
    } else if (al_truthy(xaoT18TyPatP(pat))) {
      if ((pairp(tail(pat)) && pairp(tail(tail(pat))))) {
        return xaoCollectMatchSubpatVars(head(tail(pat)), acc);
      } else {
        return acc;
      }
    } else if (al_truthy(xaoT18RecPatP(pat))) {
      return xaoT18CollectRecPatVars(tail(pat), acc);
    } else {
      return xaoCollectMatchPatVarsList(tail(pat), acc);
    }
  } else {
    return acc;
  }
}

/** Collect bound pattern variables across a proper or dotted list of sub-patterns. */
export function xaoCollectMatchPatVarsList(pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else if (pairp(pats)) {
    return xaoCollectMatchPatVarsList(tail(pats), xaoCollectMatchSubpatVars(head(pats), acc));
  } else {
    return xaoCollectMatchSubpatVars(pats, acc);
  }
}

/** Iteratively scan expressions (skipping quote) for variables mutated by setq so type facts are invalidated. */
export function xaoCollectSetqVarsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xaoCollectSetqVarsLoop(rem, acc);
    } else {
      const hd = head(e);
      if ((!symbolp(hd))) {
        return xaoCollectSetqVarsLoop(xaoPushVecOrPair(e, rem), acc);
      } else if ((al_eq(hd, sym("pack-dyn")) && pairp(tail(e)))) {
        return xaoCollectSetqVarsLoop(xaoPushVecOrPair(tail(tail(e)), rem), acc);
      } else if ((al_eq(hd, sym("setq")) && pairp(tail(e)) && symbolp(head(tail(e))))) {
        return xaoCollectSetqVarsLoop(xaoPushVecOrPair(tail(tail(e)), rem), cons(head(tail(e)), acc));
      } else {
        return xaoCollectSetqVarsLoop(xaoPushVecOrPair(tail(e), rem), acc);
      }
    }
  }
}

/** Push elements of a list or dotted pair onto an iterative traversal stack. */
export function xaoPushVecOrPair(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaoPushVecOrPair(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/** Collect all variable symbols targeted by setq anywhere within a single expression. */
export function xaoCollectSetqVars(expr: unknown, acc: unknown): unknown {
  return xaoCollectSetqVarsLoop([expr], acc);
}

/** Collect all variable symbols targeted by setq across a sequence of expressions. */
export function xaoCollectSetqVarsList(exprs: unknown, acc: unknown): unknown {
  return xaoCollectSetqVarsLoop(xaoPushVecOrPair(exprs, null), acc);
}

/** Recognize built-in Alien type names to distinguish them from user-defined structs. */
export function xaoBuiltinTypeNameP(s: unknown): unknown {
  return (
    al_equal(s, "any") ||
    (
      al_equal(s, "val") ||
      (
        al_equal(s, "t") ||
        (
          al_equal(s, "nil") ||
          (
            al_equal(s, "i64") ||
            (
              al_equal(s, "int") ||
              (
                al_equal(s, "fixnum") ||
                (
                  al_equal(s, "f64") ||
                  (
                    al_equal(s, "float") ||
                    (
                      al_equal(s, "bool") ||
                      (
                        al_equal(s, "boolean") ||
                        (
                          al_equal(s, "str") ||
                          (
                            al_equal(s, "string") ||
                            (
                              al_equal(s, "sym") ||
                              (
                                al_equal(s, "symbol") ||
                                (
                                  al_equal(s, "slice") ||
                                  (
                                    al_equal(s, "f64-vec") ||
                                    (
                                      al_equal(s, "i64-vec") ||
                                      (
                                        al_equal(s, "f32-vec") ||
                                        (
                                          al_equal(s, "i32-vec") ||
                                          (
                                            al_equal(s, "u8-vec") ||
                                            (
                                              al_equal(s, "vec") ||
                                              (
                                                al_equal(s, "vector") ||
                                                (
                                                  al_equal(s, "pvec") ||
                                                  (
                                                    al_equal(s, "map") ||
                                                    (
                                                      al_equal(s, "pid") ||
                                                      (
                                                        al_equal(s, "pair") ||
                                                        (
                                                          al_equal(s, "list") ||
                                                          (
                                                            al_equal(s, "fn") ||
                                                            (
                                                              al_equal(s, "function") ||
                                                              (
                                                                al_equal(s, "values") ||
                                                                (
                                                                  al_equal(s, "struct") ||
                                                                  (al_equal(s, "future") || (al_equal(s, "tuple") || (al_equal(s, "?") || al_equal(s, "or"))))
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
        )
      )
    )
  );
}

/** Recognize container base types eligible for the ! uniqueness prefix. */
export function xaoTypeFbipBaseP(s: unknown): unknown {
  return (
    al_equal(s, "vec") ||
    (
      al_equal(s, "map") ||
      (
        al_equal(s, "i64-vec") ||
        (
          al_equal(s, "f64-vec") ||
          (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
        )
      )
    )
  );
}

/** Recognize specialized typed-vector constructors eligible for a length literal argument N. */
// local
function xaoTypedVecCtorP(s: string): boolean {
  return (
    al_equal(s, "i64-vec") ||
    (
      al_equal(s, "f64-vec") ||
      (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
    )
  );
}

/** Recognize unique (!-prefixed) specialized typed-vector constructors eligible for a length literal argument N. */
// local
function xaoUniqTypedVecCtorP(s: string): boolean {
  return (
    al_equal(s, "!i64-vec") ||
    (
      al_equal(s, "!f64-vec") ||
      (al_equal(s, "!f32-vec") || (al_equal(s, "!i32-vec") || al_equal(s, "!u8-vec")))
    )
  );
}

/** Return true if a form is an exact non-negative integer literal within the length-indexed vector bound (0..1048576). */
// local
function xaoValidVecLenP(x: unknown): boolean {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= 0n)) && al_bool((x <= 1048576n)))));
}

/** Wave-T12 #5 / Wave-T21 Pillar C: a vector length slot is a literal, header length variable, or bounded linear length expression. */
// local
function xaoVecLenCtxP(x: unknown, tpset: unknown, subst: unknown, depth: bigint): boolean {
  return xaoT21VecLenCtxP(x, tpset, subst, depth);
}

/** Position legality for a vector length slot (compound lengths allowed at top-level, `(? ...)`, and `fn`; atomic in record fields). */
// local
function xaoVecLenPosOkP(x: unknown, intarg: unknown): boolean {
  return xaoT21LenPosOkP(x, intarg);
}

/** One header binder is either the element type or a length variable of a vector type, never both. */
// local
function xaoVecElemLenClashP(elem: unknown, lenx: unknown): boolean {
  return xaoT21LenMentionsP(elem, lenx);
}

/**
 * Record a header binder occurrence; only names bound by the enclosing generic header matter, since a free symbol
 * is rejected elsewhere.
 */
// local
function xaoTyuseNote(s: string, tpset: unknown, acc: unknown): unknown {
  if (((!(tpset === null)) && tpset.has(s))) {
    return mapPut(acc, s, true);
  } else {
    return acc;
  }
}

/**
 * Follow a symbol through the alias-argument substitution so a binder passed into a generic alias is scored in the
 * position the alias actually uses it in, not the position it was written in.
 */
// local
function xaoTyuseResolve(ty: unknown, subst: unknown, depth: bigint): unknown {
  if (((depth < 16n) &&
    al_truthy(xaoNonNilSymP(ty)) &&
    (!(subst === null)) &&
    subst.has(stringDowncase(al_str(ty))))) {
    return xaoTyuseResolve((subst.get(stringDowncase(al_str(ty))) ?? null), subst, al_wrap((depth + 1n)));
  } else {
    return ty;
  }
}

/** Score a vector length slot (atomic or compound linear expression), resolving through alias substitutions. */
// local
function xaoTyuseLenNote(x: unknown, subst: unknown, tpset: unknown, lset: unknown): unknown {
  return xaoT21TyuseLenNote(x, subst, tpset, lset);
}

/** Queue every argument of an applied type for scanning in the enclosing substitution scope. */
// local
function xaoTyusePush(args: unknown, subst: unknown, depth: bigint, stk: unknown): unknown {
  if ((!pairp(args))) {
    return stk;
  } else {
    return xaoTyusePush(tail(args), subst, depth, cons([head(args), subst, depth], stk));
  }
}

/**
 * Bind a generic alias's parameters to the concrete arguments at this use site, resolving each argument in the
 * caller's own substitution so nested alias applications stay accurate.
 */
// local
function xaoTyuseBind(aparams: unknown, args: unknown, subst: unknown, acc: unknown): unknown {
  if (((!pairp(aparams)) || (!pairp(args)))) {
    return acc;
  } else {
    return xaoTyuseBind(tail(aparams), tail(args), subst, mapPut(acc, head(aparams), xaoTyuseResolve(head(args), subst, 0n)));
  }
}

/**
 * Explicit-stack scan of a signature's surface types collecting, per header binder, whether it is used as a vector
 * LENGTH index and whether it is used as an element or ordinary type, expanding declared generic aliases on the
 * way. Returns `(lset . eset)`, or nil when the fuel runs out so the caller can fail safe.
 */
// local
function xaoTyuseLoop(stk: unknown, tpset: unknown, aliases: unknown, fuel: bigint, lset: unknown, eset: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((stk === null)) {
    return cons(lset, eset);
  } else {
    const it = head(stk);
    const ty = al_at(it, 0n);
    const subst = al_at(it, 1n);
    const depth = al_at(it, 2n);
    const rem = tail(stk);
    if (al_truthy(xaoNonNilSymP(ty))) {
      const s = stringDowncase(al_str(ty));
      if (((!(subst === null)) && subst.has(s) && (depth < 24n))) {
        return xaoTyuseLoop(cons([(subst.get(s) ?? null), null, al_wrap((depth + 1n))], rem), tpset, aliases, al_wrap((fuel - 1n)), lset, eset);
      } else {
        return xaoTyuseLoop(rem, tpset, aliases, al_wrap((fuel - 1n)), lset, xaoTyuseNote(s, tpset, eset));
      }
    } else if ((pairp(ty) && al_truthy(xaoProperListP(ty)) && al_truthy(xaoNonNilSymP(head(ty))))) {
      const s = stringDowncase(al_str(head(ty)));
      const args = tail(ty);
      const argc = xaoProperListLen(args);
      const entry = (((!(aliases === null)) && aliases.has(s)) ? (aliases.get(s) ?? null) : null);
      if (al_equal(s, "quote")) {
        return xaoTyuseLoop(rem, tpset, aliases, al_wrap((fuel - 1n)), lset, eset);
      } else if (((al_equal(s, "vec") || al_equal(s, "!vec") || al_equal(s, "&vec")) && (argc === 2n))) {
        return xaoTyuseLoop(cons([head(args), subst, depth], rem), tpset, aliases, al_wrap((fuel - 1n)), xaoTyuseLenNote(head(tail(args)), subst, tpset, lset), eset);
      } else if ((al_truthy(xaoT21AnyPackedVecCtorP(s)) && (argc === 1n))) {
        return xaoTyuseLoop(rem, tpset, aliases, al_wrap((fuel - 1n)), xaoTyuseLenNote(head(args), subst, tpset, lset), eset);
      } else if (((!(entry === null)) &&
        al_eq(al_at(entry, 0n), sym("alias")) &&
        (depth < 24n) &&
        (argc === xaoProperListLen(al_at(entry, 1n))))) {
        return xaoTyuseLoop(cons(
          [al_at(entry, 2n), xaoTyuseBind(al_at(entry, 1n), args, subst, new Map()), al_wrap((depth + 1n))],
          rem
        ), tpset, aliases, al_wrap((fuel - 1n)), lset, eset);
      } else {
        return xaoTyuseLoop(xaoTyusePush(args, subst, depth, rem), tpset, aliases, al_wrap((fuel - 1n)), lset, xaoTyuseNote(s, tpset, eset));
      }
    } else {
      return xaoTyuseLoop(rem, tpset, aliases, al_wrap((fuel - 1n)), lset, eset);
    }
  }
}

/** Return true when any scanned binder is used both ways. */
// local
function xaoTyuseClashLoop(ks: readonly string[], eset: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else if (eset.has(head(ks))) {
    return true;
  } else {
    return xaoTyuseClashLoop(tail(ks), eset);
  }
}

/** Collect the declared type of every parameter spec (bare, typed or refined) for the signature scan. */
// local
function xaoTyuseParamTypes(params: unknown, acc: unknown): unknown {
  if ((!pairp(params))) {
    return acc;
  } else {
    const pt = xaoParamType(head(params));
    return xaoTyuseParamTypes(tail(params), ((pt === null) ? acc : cons(pt, acc)));
  }
}

/**
 * A header binder that is both a vector length index and an element or ordinary type makes the whole signature
 * unclassifiable (`alien-verify` rejects it), so alien-opt must keep such a def verbatim rather than optimize
 * around an annotation it cannot read. Fails safe: an exhausted scan budget also reports a clash.
 */
export function xaoDefLengthClashP(params: unknown, rawret: unknown, tpset: unknown, aliases: unknown): boolean {
  if (((tpset === null) || (mapKeys(tpset) === null))) {
    return null;
  } else {
    const tys = xaoTyuseParamTypes(params, ((rawret === null) ? null : [rawret]));
    const r = xaoTyuseLoop(xaoTyusePush(tys, null, 0n, null), tpset, aliases, 4096n, new Map(), new Map());
    if ((r === null)) {
      return true;
    } else {
      return xaoTyuseClashLoop(mapKeys(head(r)), tail(r));
    }
  }
}

/**
 * Wave-T12 #4: a singleton symbol literal type `'ok` reads as `(quote ok)`; only a real symbol qualifies, so
 * `'nil`, `'t`, `'3`, `'"s"` and `'(a b)` are not singleton symbol types.
 */
// local
function xaoSymLitTypeP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xaoListLenEq(x, 2n))
          ? (
            al_eq(head(x), sym("quote"))
              ? (
                al_truthy(xaoNonNilSymP(head(tail(x))))
                  ? (al_bool((!(al_eq(head(tail(x)), true)))) && al_bool((al_len(al_str(head(tail(x)))) > 0n)))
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
 * A singleton symbol type declares one exact symbol value, so it is legal only in parameter, return, union member
 * and struct or ADT field positions, never nested inside a container type argument.
 */
// local
function xaoSymLitTypePosP(intarg: unknown): boolean {
  return (al_bool((intarg === null)) || (al_eq(intarg, sym("or")) || al_eq(intarg, sym("field"))));
}

/** Membership test for one quoted symbol among the remaining members of a union type. */
// local
function xaoSymLitMemberP(s: unknown, rest: unknown): boolean {
  if ((!pairp(rest))) {
    return null;
  } else if ((al_truthy(xaoSymLitTypeP(head(rest))) && al_eq(head(tail(head(rest))), s))) {
    return true;
  } else {
    return xaoSymLitMemberP(s, tail(rest));
  }
}

/**
 * Does this union member tree contain a singleton symbol literal? A nested union carrying one cannot be checked
 * for coverage or duplicates by a flat scan, so a union mixing nesting with singletons is treated as malformed.
 */
// local
function xaoUnionHasSymLitP(args: unknown, depth: bigint): boolean {
  if (((!pairp(args)) || (depth >= 16n))) {
    return null;
  } else if (al_truthy(xaoSymLitTypeP(head(args)))) {
    return true;
  } else if ((pairp(head(args)) &&
    al_truthy(xaoProperListP(head(args))) &&
    al_truthy(xaoNonNilSymP(head(head(args)))) &&
    al_equal(stringDowncase(al_str(head(head(args)))), "or") &&
    al_truthy(xaoUnionHasSymLitP(tail(head(args)), al_wrap((depth + 1n)))))) {
    return true;
  } else {
    return xaoUnionHasSymLitP(tail(args), depth);
  }
}

/**
 * A nested union inside a union whose members include singleton symbol literals is rejected, matching the
 * verifier, which only reads a FLAT closed union of singleton symbols.
 */
// local
function xaoUnionNestedSymP(args: unknown): boolean {
  if ((!pairp(args))) {
    return null;
  } else if ((pairp(head(args)) &&
    al_truthy(xaoProperListP(head(args))) &&
    al_truthy(xaoNonNilSymP(head(head(args)))) &&
    al_equal(stringDowncase(al_str(head(head(args)))), "or") &&
    al_truthy(xaoUnionHasSymLitP(tail(head(args)), 0n)))) {
    return true;
  } else {
    return xaoUnionNestedSymP(tail(args));
  }
}

/**
 * A union repeating one singleton symbol literal is rejected by the Wave-T12 grammar, so alien-opt treats it as
 * malformed and keeps the declaration verbatim rather than optimizing around it.
 */
// local
function xaoOrDupSymLitP(args: unknown): boolean {
  if ((!pairp(args))) {
    return null;
  } else if ((al_truthy(xaoSymLitTypeP(head(args))) &&
    al_truthy(xaoSymLitMemberP(head(tail(head(args))), tail(args))))) {
    return true;
  } else {
    return xaoOrDupSymLitP(tail(args));
  }
}

/**
 * Wave-T12 #6: every predicate of a refinement type is a contract form, so a non-pair in the predicate tail means
 * the form is an ordinary applied type rather than a refinement.
 */
// local
function xaoRefinePredsP(ps: unknown): boolean {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if ((pairp(head(ps)) && (!al_truthy(xaoFlFormP(head(ps)))))) {
    return xaoRefinePredsP(tail(ps));
  } else {
    return null;
  }
}

/**
 * A refinement binder names the refined value itself, so it must be a fresh plain symbol: `t`, an effect sigil, a
 * qualified name, a builtin type name or a declared nominal `struct`/`data` name would make the form an ordinary
 * applied type instead. Type aliases are per-declaration and do not block binders in other aliases, so
 * `(type P (i64 p (>= p 1)))` and `(type Q (i64 p (<= p 10)))` coexist cleanly.
 */
// local
function xaoRefineBinderP(b: unknown, curAl: unknown, visiting: unknown): boolean {
  return (
    al_truthy(xaoNonNilSymP(b))
      ? (
        (!(al_eq(b, true)))
          ? (
            (!al_truthy(xaoSymBangP(b)))
              ? (() => {
                const s = stringDowncase(al_str(b));
                return (
                  al_bool((al_len(s) > 0n)) &&
                  (
                    al_bool((!al_truthy(xaoStrHasSlash(s)))) &&
                    (
                      al_bool((!(al_equal(s, "_")))) &&
                      (
                        al_bool((!al_truthy(xaoBuiltinTypeNameP(s)))) &&
                        (
                          al_bool((!al_truthy(xaoBuiltinTypeCtorP(s)))) &&
                          (
                            al_bool((curAl === null)) ||
                            (
                              al_bool((!curAl.has(s))) ||
                              (
                                al_bool((!(al_eq(al_at((curAl.get(s) ?? null), 0n), sym("nominal"))))) ||
                                (al_bool((!(visiting === null))) && al_bool(visiting.has(s)))
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * A refinement type expression is `(Base binder pred ...)` of length >= 3; alien-opt recognizes the shape only to
 * accept it, keeps every predicate verbatim and never reasons about any of them.
 */
// local
function xaoRefineTypeFormP(expr: unknown, curAl: unknown, visiting: unknown): boolean {
  return (
    pairp(expr)
      ? (
        al_truthy(xaoProperListP(expr))
          ? (
            (xaoProperListLen(expr) >= 3n)
              ? (
                (xaoProperListLen(tail(tail(expr))) <= 64n)
                  ? (
                    al_truthy(xaoNonNilSymP(head(expr)))
                      ? (
                        al_truthy(xaoRefineBinderP(head(tail(expr)), curAl, visiting))
                          ? xaoRefinePredsP(tail(tail(expr)))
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
 * A refinement TYPE is confined to an alias target and to struct or ADT fields. Written directly as a parameter
 * or return type it is shape-identical to a parameterized type application, so alien-verify and alien-lean reject
 * it and alien-opt must treat the def carrying one as unclassifiable and keep it verbatim. No declaration target
 * is being read at a parameter or return position, so no binder is exempt from the shadowing rule here.
 */
export function xaoInlineRefineTypeP(ty: unknown, tpset: unknown, tctx: unknown): boolean {
  const al = xaoTctxAliases(tctx);
  return (
    pairp(ty)
      ? (
        al_truthy(xaoProperListP(ty))
          ? (
            al_truthy(xaoNonNilSymP(head(ty)))
              ? (
                al_truthy(xaoRefineTypeFormP(ty, al, null))
                  ? (() => {
                    const s = stringDowncase(al_str(head(ty)));
                    return (
                      (!(al_truthy(xaoDeclGenericHeadP(s, al))))
                        ? al_or(xaoRefineBaseKnownP(s, tpset, al), () => xaoBuiltinTypeCtorP(s))
                        : null
                    );
                  })()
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
 * A refinement rides on a parameter, return or field declaration; a nested container position cannot discharge the
 * predicate, so refinements stay rejected there exactly as a length index is.
 */
// local
function xaoRefineTypePosP(intarg: unknown): boolean {
  return (al_bool((intarg === null)) || al_eq(intarg, sym("field")));
}

/**
 * A head naming a declared generic alias or nominal type is an ordinary type application with arguments, never a
 * refinement over a 0-arity base.
 */
// local
function xaoDeclGenericHeadP(s: string, curAl: unknown): boolean {
  return (
    al_bool((!(curAl === null))) &&
    (al_bool(curAl.has(s)) && al_bool((!(al_at((curAl.get(s) ?? null), 1n) === null))))
  );
}

/**
 * A refinement base is 0-arity: a builtin type name, an in-scope type parameter, or a declared 0-arity alias or
 * nominal type. Anything else is only a base when the file may name user types at all.
 */
// local
function xaoRefineBaseKnownP(s: string, tpset: unknown, curAl: unknown): boolean {
  return al_or(
    xaoBuiltinTypeNameP(s),
    () => (
      (al_bool((!(tpset === null))) && al_bool(tpset.has(s))) ||
      (
        al_bool((!(curAl === null))) &&
        (al_bool(curAl.has(s)) && al_bool((al_at((curAl.get(s) ?? null), 1n) === null)))
      )
    )
  );
}

/**
 * Every predicate heads with a comparison, boolean or type-test operator. Required only of a refinement over an
 * UNDECLARED user base, where the shape is otherwise indistinguishable from a malformed applied type, so a
 * previously rejected form such as `(MyType a (!vec i64))` keeps failing closed.
 */
// local
function xaoRefinePredsStrictP(ps: unknown): boolean {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xaoRetPredHeadP(head(ps)))) {
    return xaoRefinePredsStrictP(tail(ps));
  } else {
    return null;
  }
}

/**
 * Guard the refinement reading of an applied form: a known 0-arity base accepts any contract predicate, while an
 * undeclared user base must neither be an expression, effect or definition head nor carry non-predicate arguments.
 */
// local
function xaoRefineHeadOkP(s: string, tpset: unknown, curAl: unknown): boolean {
  return xaoRefineBaseKnownP(s, tpset, curAl);
}

/** Recognize built-in parameterized type constructors including length-indexed typed vectors. */
export function xaoBuiltinTypeCtorP(s: unknown): unknown {
  return (
    al_equal(s, "vec")
      ? true
      : (
        al_equal(s, "!vec")
          ? true
          : (
            al_equal(s, "&vec")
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
                            al_equal(s, "!map")
                              ? true
                              : (
                                al_equal(s, "pair")
                                  ? true
                                  : (
                                    al_equal(s, "values")
                                      ? true
                                      : (
                                        al_equal(s, "fn")
                                          ? true
                                          : (
                                            al_equal(s, "struct")
                                              ? true
                                              : (
                                                al_equal(s, "?")
                                                  ? true
                                                  : (
                                                    al_equal(s, "tuple")
                                                      ? true
                                                      : (
                                                        al_equal(s, "future")
                                                          ? true
                                                          : (al_equal(s, "pid") ? true : (al_equal(s, "or") ? true : xaoT21AnyPackedVecCtorP(s)))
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

/** Extract the effect-parameter set from a bare `epset` map, a `(epset . aliases)` pair, or a `#(tctx epset aliases tpset [ctors])` vector. */
export function xaoTctxEpset(tctx: unknown): unknown {
  if ((vecp(tctx) && (al_len(tctx) >= 4n) && al_eq(al_at(tctx, 0n), sym("tctx")))) {
    return al_at(tctx, 1n);
  } else if (pairp(tctx)) {
    return head(tctx);
  } else {
    return tctx;
  }
}

/** Extract the type-declaration map from a type context pair or vector, or nil for a bare `epset` map. */
export function xaoTctxAliases(tctx: unknown): unknown {
  if ((vecp(tctx) && (al_len(tctx) >= 4n) && al_eq(al_at(tctx, 0n), sym("tctx")))) {
    return al_at(tctx, 2n);
  } else if (pairp(tctx)) {
    return tail(tctx);
  } else {
    return null;
  }
}

/** Extract the enclosing value type-parameter set from a `#(tctx epset aliases tpset [ctors])` vector, or nil otherwise. */
// local
function xaoTctxTpset(tctx: unknown): unknown {
  if ((vecp(tctx) && (al_len(tctx) >= 4n) && al_eq(al_at(tctx, 0n), sym("tctx")))) {
    return al_at(tctx, 3n);
  } else {
    return null;
  }
}

/** Remove every key in `ks` from an alias map so generic function type parameters shadow same-named top-level aliases. */
// local
function xaoDelStrKeysLoop(ks: readonly unknown[], al: unknown): unknown {
  if ((ks === null)) {
    return al;
  } else {
    return xaoDelStrKeysLoop(tail(ks), mapDel(al, head(ks)));
  }
}

/** Return `aliases` with any names bound by `tpset` removed (O(1) no-op when `tpset` is empty). */
export function xaoAliasesWithoutTpset(aliases: unknown, tpset: unknown): unknown {
  if (((aliases === null) || (tpset === null) || (al_len(tpset) === 0n))) {
    return aliases;
  } else {
    return xaoDelStrKeysLoop(mapKeys(tpset), aliases);
  }
}

/** Extract the caller-scoped alias map from `tctx` with any enclosing generic type parameters shadowed out. */
export function xaoTctxCallerAliases(tctx: unknown): unknown {
  return xaoAliasesWithoutTpset(xaoTctxAliases(tctx), xaoTctxTpset(tctx));
}

/** Extract the cached ADT/struct constructor index from `tctx`, building it from `aliases` on demand when absent. */
export function xaoTctxCtors(tctx: unknown): unknown {
  if ((vecp(tctx) &&
    (al_len(tctx) >= 5n) &&
    al_eq(al_at(tctx, 0n), sym("tctx")) &&
    (!(al_at(tctx, 4n) === null)))) {
    return al_at(tctx, 4n);
  } else {
    const al = xaoTctxAliases(tctx);
    if ((al === null)) {
      return new Map();
    } else {
      return xaoBuildCtorsFromAliases(al);
    }
  }
}

/** Build a compact `(epset . aliases)` type context pair (nil when both components are absent). */
export function xaoMakeTctx(epset: unknown, aliases: unknown): unknown {
  if (((epset === null) && (aliases === null))) {
    return null;
  } else {
    return cons(epset, aliases);
  }
}

/** Build a full type context carrying effect params, top-level type declarations, and enclosing value type params. */
// local
function xaoMakeTctxFull(epset: unknown, aliases: unknown, tpset: unknown): unknown {
  if (((epset === null) && (aliases === null) && (tpset === null))) {
    return null;
  } else if ((tpset === null)) {
    return cons(epset, aliases);
  } else {
    return [sym("tctx"), epset, aliases, tpset];
  }
}

/** Build a full type context also carrying the precomputed ADT/struct constructor index for match-binder typing. */
// local
function xaoMakeTctxFullCtors(epset: unknown, aliases: unknown, tpset: unknown, ctors: unknown): unknown {
  if ((ctors === null)) {
    return xaoMakeTctxFull(epset, aliases, tpset);
  } else {
    return [sym("tctx"), epset, aliases, tpset, ctors];
  }
}

/** Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after flattening nested `(or ...)`. */
export function xaoOrHasNonNilLoop(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((e === null)) {
      return xaoOrHasNonNilLoop(rem);
    } else if ((pairp(e) &&
      al_truthy(xaoProperListP(e)) &&
      symbolp(head(e)) &&
      (!(head(e) === null)) &&
      al_equal(stringDowncase(al_str(head(e))), "or"))) {
      return xaoOrHasNonNilLoop(xaoAppendFast(tail(e), rem));
    } else {
      return true;
    }
  }
}

/** Return true if a union member list contains at least one non-nil type member (rejecting all-nil `(or nil nil)`). */
export function xaoOrHasNonNilP(args: unknown): boolean {
  return xaoOrHasNonNilLoop(args);
}

/** Lowercase a list of type-parameter symbols into a string list for generic alias instantiation. */
export function xaoLowerSymsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaoLowerSymsLoop(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  }
}

/** Push type arguments onto an explicit validation worklist tagged with inner-argument context. */
export function xaoPushTargsTag<A, B>(xs: readonly A[], tag: B, stk: readonly [A, B][]): readonly [A, B][] {
  if ((xs === null)) {
    return stk;
  } else {
    return xaoPushTargsTag(tail(xs), tag, cons(cons(head(xs), tag), stk));
  }
}

/** Push type arguments onto the alias-aware validation worklist, preserving each item's subst, visiting set, depth, and active decl table. */
export function xaoPushTargsCtx(xs: unknown, tag: unknown, subst: unknown, visiting: unknown, depth: bigint, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaoPushTargsCtx(tail(xs), tag, subst, visiting, depth, cons([head(xs), tag, subst, visiting, depth, null], stk));
  }
}

/** Push type arguments onto the alias-aware worklist with an explicit active declaration table `cur-al`. */
// local
function xaoPushTargsCtxAl(xs: unknown, tag: unknown, subst: unknown, visiting: unknown, depth: bigint, curAl: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaoPushTargsCtxAl(tail(xs), tag, subst, visiting, depth, curAl, cons([head(xs), tag, subst, visiting, depth, curAl], stk));
  }
}

/** Convert a legacy `(expr . intarg)` stack list into alias-aware worklist entries. */
export function xaoLiftTargsStk(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const it = head(xs);
    return xaoLiftTargsStk(tail(xs), cons([head(it), tail(it), null, new Map(), 0n, null], acc));
  }
}

/** Validate a single effect symbol (concrete cap or in-scope/substituted effect variable) under `epset` and alias `subst`. */
// local
function xaoValidEffSymCtxP(sym_2: unknown, epset: unknown, subst: unknown, depth: bigint): boolean {
  if (al_truthy(xaoValidCapSymP(sym_2))) {
    return true;
  } else if ((!al_truthy(xaoEparamSymP(sym_2)))) {
    return null;
  } else {
    const low = stringDowncase(al_str(sym_2));
    if (((!(subst === null)) && subst.has(low))) {
      if ((depth >= 32n)) {
        return null;
      } else {
        const bnd = (subst.get(low) ?? null);
        if (al_eq(al_at(bnd, 3n), sym("eff"))) {
          return xaoValidFnEffSpecCtxP(al_at(bnd, 0n), epset, al_at(bnd, 1n), al_wrap((depth + 1n)));
        } else {
          return null;
        }
      }
    } else if (((!(epset === null)) && epset.has(low))) {
      return true;
    } else {
      return null;
    }
  }
}

/** Validate every entry of a parenthesized effect list `(!io !e ...)` under `epset` and alias `subst`. */
// local
function xaoValidEffListCtxP(xs: unknown, epset: unknown, subst: unknown, depth: bigint): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xaoValidEffSymCtxP(head(xs), epset, subst, depth)))) {
    return xaoValidEffListCtxP(tail(xs), epset, subst, depth);
  } else {
    return null;
  }
}

/** Validate an effect spec (`()`, `!pure`, `!cap`, in-scope/substituted `!e`, or `(!c1 !e ...)`) under `epset` and alias `subst`. */
// local
function xaoValidFnEffSpecCtxP(eff: unknown, epset: unknown, subst: unknown, depth: bigint): boolean {
  if ((eff === null)) {
    return true;
  } else if ((symbolp(eff) && al_equal(stringDowncase(al_str(eff)), "!pure"))) {
    return true;
  } else if (al_truthy(xaoValidEffSymCtxP(eff, epset, subst, depth))) {
    return true;
  } else if ((pairp(eff) && al_truthy(xaoValidEffListCtxP(eff, epset, subst, depth)))) {
    return true;
  } else {
    return null;
  }
}

/** Push union arguments onto the substitution-aware non-nil union checker worklist. */
// local
function xaoPushOrCtxArgs(xs: unknown, subst: unknown, visiting: unknown, depth: bigint, aliases: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaoPushOrCtxArgs(tail(xs), subst, visiting, depth, aliases, cons([head(xs), subst, visiting, depth, aliases], stk));
  }
}

/** Bind alias parameters for substitution-aware union non-nil checking without mutating caller state. */
// local
function xaoBindOrSubst(aparams: unknown, args: unknown, callerSubst: unknown, callerVis: unknown, callerAl: unknown, acc: unknown): unknown {
  if (((aparams === null) || (args === null))) {
    return acc;
  } else {
    const ap = head(aparams);
    const kind = (((al_len(ap) > 0n) && (al_at(ap, 0n) === 33n)) ? sym("eff") : sym("val"));
    return xaoBindOrSubst(tail(aparams), tail(args), callerSubst, callerVis, callerAl, mapPut(acc, ap, [head(args), callerSubst, callerVis, kind, callerAl]));
  }
}

/** Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after alias and subst expansion. */
// local
function xaoOrHasNonNilCtxLoop(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const e = al_at(it, 0n);
    const subst = al_at(it, 1n);
    const visiting = al_at(it, 2n);
    const depth = al_at(it, 3n);
    const aliases = al_at(it, 4n);
    const rem = tail(stk);
    if ((e === null)) {
      return xaoOrHasNonNilCtxLoop(rem);
    } else if ((symbolp(e) && (!(e === null)))) {
      const s = stringDowncase(al_str(e));
      if (((!(subst === null)) && subst.has(s))) {
        if ((depth >= 32n)) {
          return null;
        } else {
          const bnd = (subst.get(s) ?? null);
          return xaoOrHasNonNilCtxLoop(cons([al_at(bnd, 0n), al_at(bnd, 1n), al_at(bnd, 2n), al_wrap((depth + 1n)), al_at(bnd, 4n)], rem));
        }
      } else if (((!(aliases === null)) && aliases.has(s))) {
        const entry = (aliases.get(s) ?? null);
        if ((al_eq(al_at(entry, 0n), sym("alias")) && (al_at(entry, 1n) === null))) {
          if (((depth >= 32n) || visiting.has(s))) {
            return null;
          } else {
            const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : aliases);
            return xaoOrHasNonNilCtxLoop(cons([al_at(entry, 2n), null, mapPut(visiting, s, true), al_wrap((depth + 1n)), eal], rem));
          }
        } else {
          return true;
        }
      } else {
        return true;
      }
    } else if ((pairp(e) && al_truthy(xaoProperListP(e)) && symbolp(head(e)) && (!(head(e) === null)))) {
      const s = stringDowncase(al_str(head(e)));
      const args = tail(e);
      if (al_equal(s, "or")) {
        return xaoOrHasNonNilCtxLoop(xaoPushOrCtxArgs(reverse(args), subst, visiting, depth, aliases, rem));
      } else if (((!(aliases === null)) && aliases.has(s))) {
        const entry = (aliases.get(s) ?? null);
        if ((al_eq(al_at(entry, 0n), sym("alias")) &&
          (!(al_at(entry, 1n) === null)) &&
          (xaoProperListLen(args) === xaoProperListLen(al_at(entry, 1n))))) {
          if (((depth >= 32n) || visiting.has(s))) {
            return null;
          } else {
            const bs = xaoBindOrSubst(al_at(entry, 1n), args, subst, visiting, aliases, new Map());
            const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : aliases);
            return xaoOrHasNonNilCtxLoop(cons([al_at(entry, 2n), bs, mapPut(visiting, s, true), al_wrap((depth + 1n)), eal], rem));
          }
        } else {
          return true;
        }
      } else {
        return true;
      }
    } else {
      return true;
    }
  }
}

/** Return true if a union member list contains at least one non-nil member after expanding aliases and generic substitutions. */
// local
function xaoOrHasNonNilCtxP(args: unknown, subst: unknown, visiting: unknown, depth: bigint, aliases: unknown): boolean {
  return xaoOrHasNonNilCtxLoop(xaoPushOrCtxArgs(reverse(args), subst, visiting, depth, aliases, null));
}

/** Bind generic alias parameters to concrete arguments, validating `!e` slots as effect specs and queueing value slots for eager validation in the caller's scope. */
// local
function xaoBindAliasSubstEff(aparams: unknown, args: unknown, epset: unknown, callerSubst: unknown, callerVis: unknown, callerAl: unknown, depth: bigint, acc: unknown, stk: unknown): unknown {
  if (((aparams === null) && (args === null))) {
    return [true, acc, stk];
  } else if (((aparams === null) || (args === null))) {
    return [null, acc, stk];
  } else {
    const ap = head(aparams);
    const arg = head(args);
    if (((al_len(ap) > 0n) && (al_at(ap, 0n) === 33n))) {
      if (al_truthy(xaoValidFnEffSpecCtxP(arg, epset, callerSubst, depth))) {
        return xaoBindAliasSubstEff(tail(aparams), tail(args), epset, callerSubst, callerVis, callerAl, depth, mapPut(acc, ap, [arg, callerSubst, callerVis, sym("eff"), callerAl]), stk);
      } else {
        return [null, acc, stk];
      }
    } else {
      return xaoBindAliasSubstEff(tail(aparams), tail(args), epset, callerSubst, callerVis, callerAl, depth, mapPut(acc, ap, [arg, callerSubst, callerVis, sym("val"), callerAl]), cons([arg, true, callerSubst, callerVis, al_wrap((depth + 1n)), callerAl], stk));
    }
  }
}

/** Validate concrete arguments against a declared struct/data parameter list, checking `!e` slots as effect specs and queueing value slots. */
// local
function xaoPushNominalArgs(aparams: unknown, args: unknown, epset: unknown, subst: unknown, visiting: unknown, curAl: unknown, depth: bigint, stk: unknown): unknown {
  if (((aparams === null) && (args === null))) {
    return cons(true, stk);
  } else if (((aparams === null) || (args === null))) {
    return cons(null, stk);
  } else {
    const ap = head(aparams);
    const arg = head(args);
    if (((al_len(ap) > 0n) && (al_at(ap, 0n) === 33n))) {
      if (al_truthy(xaoValidFnEffSpecCtxP(arg, epset, subst, depth))) {
        return xaoPushNominalArgs(tail(aparams), tail(args), epset, subst, visiting, curAl, depth, stk);
      } else {
        return cons(null, stk);
      }
    } else {
      return xaoPushNominalArgs(tail(aparams), tail(args), epset, subst, visiting, curAl, depth, cons([arg, true, subst, visiting, depth, curAl], stk));
    }
  }
}

/** Bind generic alias parameters to their concrete argument expressions, capturing the caller's substitution map per arg. */
export function xaoBindAliasSubst(aparams: unknown, args: unknown, callerSubst: unknown, acc: unknown): unknown {
  const r = xaoBindAliasSubstEff(aparams, args, null, callerSubst, new Map(), null, 0n, acc, null);
  return cons(al_at(r, 0n), al_at(r, 1n));
}

/** Follow top-level `(type ...)` aliases (with cycle and depth guard) to test whether a type resolves to `list` or `(list T)`. */
export function xaoExpandAliasForListLoop(ty: unknown, aliases: unknown, visiting: unknown, depth: bigint): boolean {
  if (al_truthy(xaoListTypeP(ty))) {
    return true;
  } else if (((aliases === null) || (depth >= 32n))) {
    return null;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const s = stringDowncase(al_str(ty));
    if ((visiting.has(s) || (!aliases.has(s)))) {
      return null;
    } else {
      const entry = (aliases.get(s) ?? null);
      if ((al_eq(al_at(entry, 0n), sym("alias")) && (al_at(entry, 1n) === null))) {
        const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : aliases);
        return xaoExpandAliasForListLoop(al_at(entry, 2n), eal, mapPut(visiting, s, true), al_wrap((depth + 1n)));
      } else {
        return null;
      }
    }
  } else if ((pairp(ty) && al_truthy(xaoProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    const s = stringDowncase(al_str(head(ty)));
    const argc = xaoProperListLen(tail(ty));
    if ((visiting.has(s) || (!aliases.has(s)))) {
      return null;
    } else {
      const entry = (aliases.get(s) ?? null);
      if ((al_eq(al_at(entry, 0n), sym("alias")) && (argc === xaoProperListLen(al_at(entry, 1n))))) {
        const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : aliases);
        return xaoExpandAliasForListLoop(al_at(entry, 2n), eal, mapPut(visiting, s, true), al_wrap((depth + 1n)));
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Return true when `ty` is directly a list type or expands via `aliases` to `list` or `(list T)`. */
export function xaoExpandAliasForListP(ty: unknown, aliases: unknown): boolean {
  return xaoExpandAliasForListLoop(ty, aliases, new Map(), 0n);
}

/** Return true if a lowercased name is reserved and cannot be redefined by `(type ...)`, `(struct ...)`, or `(data ...)`. */
export function xaoReservedTypeAliasNameP(s: string): boolean {
  return al_or(
    xaoBuiltinTypeNameP(s),
    () => al_or(
      xaoBuiltinTypeCtorP(s),
      () => (
        al_equal(s, "_")
          ? true
          : (
            al_equal(s, "data")
              ? true
              : (
                al_equal(s, "module")
                  ? true
                  : (
                    al_equal(s, "import")
                      ? true
                      : (
                        al_equal(s, "type")
                          ? true
                          : (
                            al_equal(s, "record")
                              ? true
                              : (al_equal(s, "dyn") ? true : (al_equal(s, "pack-dyn") ? true : xaoT15SpaceNameP(s)))
                          )
                      )
                  )
              )
          )
      )
    )
  );
}

/** Explicit-stack validator checking well-formedness, arity, effect specs, length-indexed vectors, and declaration-aware expansion. */
export function xaoTypeExprLoopEffCtx(stk: unknown, tpset: unknown, epset: unknown, allowUser: unknown, aliases: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const item = head(stk);
    const expr = al_at(item, 0n);
    const intarg = al_at(item, 1n);
    const subst = al_at(item, 2n);
    const visiting = al_at(item, 3n);
    const depth = al_at(item, 4n);
    const curAl = (((al_len(item) > 5n) && (!(al_at(item, 5n) === null))) ? al_at(item, 5n) : aliases);
    const rem = tail(stk);
    if (al_truthy(xaoFlFormP(expr))) {
      return null;
    } else if ((expr === null)) {
      if ((al_eq(intarg, sym("or")) ||
        al_eq(intarg, sym("or-nested")) ||
        al_eq(intarg, sym("uarg")) ||
        al_eq(intarg, sym("field")))) {
        return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
      } else {
        return null;
      }
    } else if ((symbolp(expr) && (!(expr === null)))) {
      return xaoTypeExprSymStep(expr, intarg, subst, visiting, depth, curAl, rem, tpset, epset, allowUser, aliases);
    } else if ((pairp(expr) &&
      al_truthy(xaoProperListP(expr)) &&
      symbolp(head(expr)) &&
      (!(head(expr) === null)))) {
      return xaoTypeExprAppStep(expr, intarg, subst, visiting, depth, curAl, rem, tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  }
}

/**
 * Validates one symbol type atom popped by xao-type-expr-loop-eff-ctx (substitution, effect var, builtin,
 * type param, alias or user type) and continues with the remaining stack, or returns nil.
 */
export function xaoTypeExprSymStep(expr: unknown, intarg: unknown, subst: unknown, visiting: unknown, depth: unknown, curAl: unknown, rem: unknown, tpset: unknown, epset: unknown, allowUser: unknown, aliases: unknown): unknown {
  const s = stringDowncase(al_str(expr));
  if (((!(subst === null)) && subst.has(s))) {
    if ((depth >= 32n)) {
      return null;
    } else {
      const bnd = (subst.get(s) ?? null);
      const bkind = al_at(bnd, 3n);
      const effIntarg = ((al_eq(bkind, sym("val")) && al_eq(intarg, sym("uarg"))) ? true : ((al_eq(bkind, sym("eff")) && (!(al_eq(intarg, sym("uarg"))))) ? sym("bad") : intarg));
      if (al_eq(effIntarg, sym("bad"))) {
        return null;
      } else {
        return xaoTypeExprLoopEffCtx(cons(
          [al_at(bnd, 0n), effIntarg, al_at(bnd, 1n), al_at(bnd, 2n), al_wrap((depth + 1n)), al_at(bnd, 4n)],
          rem
        ), tpset, epset, allowUser, aliases);
      }
    }
  } else if (((al_len(s) >= 1n) && (al_at(s, 0n) === 33n))) {
    if (((intarg === null) &&
      (((al_len(s) > 1n) && al_truthy(xaoTypeFbipBaseP(al_sub(s, 1n, al_len(s))))) ||
        al_truthy(xaoT21aBangNewtypeP(s, curAl))))) {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    } else if ((al_eq(intarg, sym("uarg")) && al_truthy(xaoValidFnEffSpecCtxP(expr, epset, subst, depth)))) {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (((intarg === null) && (al_equal(s, "&vec") || al_truthy(xaoT21BorTypedVecCtorP(s))))) {
    return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
  } else if (al_truthy(xaoBuiltinTypeNameP(s))) {
    if ((al_equal(s, "values") ||
      al_equal(s, "struct") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "?") ||
      al_equal(s, "tuple") ||
      al_equal(s, "or"))) {
      return null;
    } else {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    }
  } else if (((!(tpset === null)) && tpset.has(s))) {
    return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
  } else if (((!(curAl === null)) && curAl.has(s))) {
    const entry = (curAl.get(s) ?? null);
    if ((!(al_at(entry, 1n) === null))) {
      return null;
    } else if (al_eq(al_at(entry, 0n), sym("alias"))) {
      if (((depth >= 32n) || visiting.has(s))) {
        return null;
      } else {
        const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : curAl);
        return xaoTypeExprLoopEffCtx(cons([al_at(entry, 2n), intarg, null, mapPut(visiting, s, true), al_wrap((depth + 1n)), eal], rem), tpset, epset, allowUser, aliases);
      }
    } else {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    }
  } else if ((al_truthy(allowUser) &&
    (al_len(s) > 0n) &&
    (!al_truthy(xaoStrHasSlash(s))) &&
    (!(al_equal(s, "_"))) &&
    (!(al_equal(s, "record"))) &&
    (!al_truthy(xaoT15SpaceNameP(s))) &&
    (!(al_equal(s, "data"))) &&
    (!(al_equal(s, "module"))) &&
    (!(al_equal(s, "import"))) &&
    (!(al_equal(s, "type"))))) {
    return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
  } else {
    return null;
  }
}

/**
 * Validates one applied type form popped by xao-type-expr-loop-eff-ctx (effect spec, container ctor, fn,
 * or alias/nominal/user application) and continues with its args pushed, or returns nil.
 */
export function xaoTypeExprAppStep(expr: unknown, intarg: unknown, subst: unknown, visiting: unknown, depth: unknown, curAl: unknown, rem: unknown, tpset: unknown, epset: unknown, allowUser: unknown, aliases: unknown): unknown {
  const hd = head(expr);
  const s = stringDowncase(al_str(hd));
  const args = tail(expr);
  const argc = xaoProperListLen(args);
  if ((al_eq(intarg, sym("uarg")) &&
    al_truthy(xaoSymBangP(hd)) &&
    (!(al_equal(s, "!vec"))) &&
    (!(al_equal(s, "!map"))) &&
    (!al_truthy(xaoUniqTypedVecCtorP(s))))) {
    if (al_truthy(xaoValidFnEffSpecCtxP(expr, epset, subst, depth))) {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "quote")) {
    if ((al_truthy(xaoSymLitTypePosP(intarg)) && al_truthy(xaoSymLitTypeP(expr)))) {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "dyn")) {
    const payload = xaoT18bDynTypes(args);
    return (
      (!(al_eq(payload, sym("bad"))))
        ? xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(payload, sym("field"), subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases)
        : null
    );
  } else if (al_truthy(xaoT15RecHeadP(hd))) {
    const fts = xaoT15RecAppFields(expr, intarg, tpset);
    if (al_eq(fts, sym("bad"))) {
      return null;
    } else {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(fts), sym("field"), subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    }
  } else if ((al_truthy(xaoRefineTypePosP(intarg)) &&
    al_truthy(xaoBuiltinTypeCtorP(s)) &&
    al_truthy(xaoRefineTypeFormP(expr, curAl, visiting)) &&
    al_truthy(xaoRefinePredsStrictP(tail(tail(expr)))))) {
    return xaoTypeExprLoopEffCtx(cons([hd, intarg, subst, visiting, depth, curAl], rem), tpset, epset, allowUser, aliases);
  } else if ((al_equal(s, "!vec") || al_equal(s, "&vec"))) {
    if (((intarg === null) && (argc === 1n))) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else if (((intarg === null) &&
      (argc === 2n) &&
      al_truthy(xaoVecLenCtxP(head(tail(args)), tpset, subst, 0n)) &&
      (!(al_truthy(xaoVecElemLenClashP(head(args), head(tail(args)))))))) {
      return xaoTypeExprLoopEffCtx(cons([head(args), true, subst, visiting, depth, curAl], rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "!map")) {
    if (((intarg === null) && (argc === 2n))) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if ((al_truthy(xaoUniqTypedVecCtorP(s)) || al_truthy(xaoT21BorTypedVecCtorP(s)))) {
    if (((intarg === null) && (argc === 1n) && al_truthy(xaoVecLenCtxP(head(args), tpset, subst, 0n)))) {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "vec")) {
    if ((argc === 1n)) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else if (((argc === 2n) &&
      al_truthy(xaoVecLenCtxP(head(tail(args)), tpset, subst, 0n)) &&
      al_truthy(xaoVecLenPosOkP(head(tail(args)), intarg)) &&
      (!(al_truthy(xaoVecElemLenClashP(head(args), head(tail(args)))))))) {
      return xaoTypeExprLoopEffCtx(cons([head(args), true, subst, visiting, depth, curAl], rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_truthy(xaoTypedVecCtorP(s))) {
    if (((argc === 1n) &&
      al_truthy(xaoVecLenCtxP(head(args), tpset, subst, 0n)) &&
      al_truthy(xaoVecLenPosOkP(head(args), intarg)))) {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if ((al_equal(s, "list") ||
    al_equal(s, "pvec") ||
    al_equal(s, "?") ||
    al_equal(s, "future") ||
    al_equal(s, "pid"))) {
    if ((argc === 1n)) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), ((al_equal(s, "?") && (intarg === null)) ? sym("opt") : true), subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "or")) {
    if (((argc >= 2n) &&
      ((argc <= 512n) || (!(al_truthy(xaoUnionHasSymLitP(args, 0n))))) &&
      (!al_truthy(xaoOrDupSymLitP(args))) &&
      (!al_truthy(xaoUnionNestedSymP(args))) &&
      al_truthy(xaoOrHasNonNilCtxP(args, subst, visiting, depth, curAl)))) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), (al_truthy(xaoSymLitTypePosP(intarg)) ? sym("or") : sym("or-nested")), subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
    if ((argc === 2n)) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "values")) {
    if (((intarg === null) && (argc >= 1n))) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "tuple")) {
    if ((argc >= 1n)) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "struct")) {
    if (((argc === 1n) &&
      symbolp(head(args)) &&
      (!(head(args) === null)) &&
      (al_len(al_str(head(args))) > 0n) &&
      (!al_truthy(xaoSymBangP(head(args)))))) {
      return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if (al_equal(s, "fn")) {
    if (((argc === 2n) && al_truthy(xaoProperListP(head(args))))) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(head(args)), ((intarg === null) ? sym("fn") : true), subst, visiting, depth, curAl, cons([head(tail(args)), ((intarg === null) ? sym("fn") : true), subst, visiting, depth, curAl], rem)), tpset, epset, allowUser, aliases);
    } else if (((argc === 3n) &&
      al_truthy(xaoProperListP(head(args))) &&
      al_truthy(xaoValidFnEffSpecCtxP(nth(2n, args), epset, subst, depth)))) {
      return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(head(args)), ((intarg === null) ? sym("fn") : true), subst, visiting, depth, curAl, cons([head(tail(args)), ((intarg === null) ? sym("fn") : true), subst, visiting, depth, curAl], rem)), tpset, epset, allowUser, aliases);
    } else {
      return null;
    }
  } else if ((al_truthy(xaoRefineTypePosP(intarg)) &&
    al_truthy(xaoRefineTypeFormP(expr, curAl, visiting)) &&
    (!(al_truthy(xaoDeclGenericHeadP(s, curAl)))) &&
    al_truthy(xaoRefineHeadOkP(s, tpset, curAl)))) {
    return xaoTypeExprLoopEffCtx(cons([hd, intarg, subst, visiting, depth, curAl], rem), tpset, epset, allowUser, aliases);
  } else if (((!(curAl === null)) && curAl.has(s))) {
    const entry = (curAl.get(s) ?? null);
    const aparams = al_at(entry, 1n);
    if ((aparams === null)) {
      return null;
    } else if (al_eq(al_at(entry, 0n), sym("alias"))) {
      if (((depth >= 32n) || visiting.has(s))) {
        return null;
      } else {
        const bs = xaoBindAliasSubstEff(aparams, args, epset, subst, visiting, curAl, depth, new Map(), rem);
        if ((al_at(bs, 0n) === null)) {
          return null;
        } else {
          const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : curAl);
          return xaoTypeExprLoopEffCtx(cons(
            [al_at(entry, 2n), intarg, al_at(bs, 1n), mapPut(visiting, s, true), al_wrap((depth + 1n)), eal],
            al_at(bs, 2n)
          ), tpset, epset, allowUser, aliases);
        }
      }
    } else {
      const nr = xaoPushNominalArgs(aparams, args, epset, subst, visiting, curAl, depth, rem);
      if ((head(nr) === null)) {
        return null;
      } else {
        return xaoTypeExprLoopEffCtx(tail(nr), tpset, epset, allowUser, aliases);
      }
    }
  } else if ((al_truthy(allowUser) &&
    (argc >= 1n) &&
    (al_len(s) > 0n) &&
    (!al_truthy(xaoStrHasSlash(s))) &&
    (!(al_at(s, 0n) === 33n)) &&
    (!al_truthy(xaoT15SpaceNameP(s))) &&
    (!al_truthy(xaoBuiltinTypeNameP(s))) &&
    (!(al_equal(s, "_"))) &&
    (!(al_equal(s, "data"))) &&
    (!(al_equal(s, "module"))) &&
    (!(al_equal(s, "import"))) &&
    (!(al_equal(s, "type"))) &&
    (!al_truthy(xaoRetPredHeadP(expr))) &&
    (!al_truthy(xaoPureOpP(hd))) &&
    (!al_truthy(xaoSpecialOpaqueHeadP(hd))) &&
    (!al_truthy(xaoDefunHeadP(hd))) &&
    (!(al_eq(hd, sym("if")))))) {
    return xaoTypeExprLoopEffCtx(xaoPushTargsCtxAl(reverse(args), sym("uarg"), subst, visiting, depth, curAl, rem), tpset, epset, allowUser, aliases);
  } else {
    return null;
  }
}

/** Explicit-stack validator checking syntactic well-formedness, arity, and effect specs of surface type expressions (accepting bare `epset`, `(epset . aliases)`, or full `tctx`). */
export function xaoTypeExprLoopEff(stk: unknown, tpset: unknown, tctx: unknown, allowUser: unknown): unknown {
  const effTpset = ((tpset === null) ? xaoTctxTpset(tctx) : tpset);
  return xaoTypeExprLoopEffCtx(xaoLiftTargsStk(stk, null), effTpset, xaoTctxEpset(tctx), allowUser, xaoTctxAliases(tctx));
}

/** Explicit-stack validator checking syntactic well-formedness and arity of surface type expressions without effect vars. */
export function xaoTypeExprLoop(stk: unknown, tpset: unknown, allowUser: unknown): unknown {
  return xaoTypeExprLoopEff(stk, tpset, null, allowUser);
}

/** Check whether an expression is a well-formed surface type within type-parameter scope `tpset` and effect/alias context `tctx`. */
export function xaoTypeExprPWithEff(expr: unknown, tpset: unknown, tctx: unknown, allowUser: unknown): unknown {
  return xaoTypeExprLoopEff([cons(expr, null)], tpset, tctx, allowUser);
}

/** Check whether an expression is a well-formed built-in/parameterized type within type-parameter scope `tpset`. */
export function xaoTypeExprPWith(expr: unknown, tpset: unknown, allowUser: unknown): unknown {
  return xaoTypeExprLoopEff([cons(expr, null)], tpset, null, allowUser);
}

/** Split a list of lowercased header parameter strings into `(tpset . epset)` string sets. */
// local
function xaoSplitParamSetsLoop(ps: unknown, tpset: unknown, epset: unknown): unknown {
  if ((ps === null)) {
    return cons(tpset, epset);
  } else {
    const p = head(ps);
    if (((al_len(p) > 0n) && (al_at(p, 0n) === 33n))) {
      return xaoSplitParamSetsLoop(tail(ps), tpset, mapPut(epset, p, true));
    } else {
      return xaoSplitParamSetsLoop(tail(ps), mapPut(tpset, p, true), epset);
    }
  }
}

/** Extract struct field specs while recognizing declared type aliases and nominal types in single-field forms. */
// local
function xaoExtractStructFieldsWithAliases(r2: unknown, tpset: XaoStrSet, aliases: unknown): unknown {
  if ((r2 === null)) {
    return null;
  } else if (((tail(r2) === null) && (head(r2) === null))) {
    return null;
  } else if (((tail(r2) === null) && pairp(head(r2)))) {
    const f0 = head(r2);
    if (pairp(head(f0))) {
      return f0;
    } else if ((al_truthy(xaoListLenEq(f0, 2n)) &&
      (al_truthy(xaoKnownFieldTypeP(head(tail(f0)))) ||
        (symbolp(head(tail(f0))) &&
          al_truthy((() => {
            const low = stringDowncase(al_str(head(tail(f0))));
            return (al_bool(tpset.has(low)) || (al_bool((!(aliases === null))) && al_bool(aliases.has(low))));
          })()))))) {
      return r2;
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/** Validate every field spec in a struct or ADT variant under `(tpset, epset)` and `aliases`, rejecting duplicates and unique fields. */
// local
function xaoValidateFieldSpecsLoop(fields: unknown, tpset: unknown, epset: unknown, aliases: unknown, seen: unknown): boolean {
  if ((fields === null)) {
    return true;
  } else if ((!pairp(fields))) {
    return null;
  } else {
    const sp = head(fields);
    if (al_truthy(xaoNonNilSymP(sp))) {
      const fnm = stringDowncase(al_str(sp));
      if (((al_len(fnm) === 0n) || seen.has(fnm))) {
        return null;
      } else {
        return xaoValidateFieldSpecsLoop(tail(fields), tpset, epset, aliases, mapPut(seen, fnm, true));
      }
    } else if ((pairp(sp) && al_truthy(xaoListLenEq(sp, 2n)) && al_truthy(xaoNonNilSymP(head(sp))))) {
      const fnm = stringDowncase(al_str(head(sp)));
      if (((al_len(fnm) === 0n) || seen.has(fnm))) {
        return null;
      } else if (al_truthy(xaoTypeExprLoopEffCtx([[head(tail(sp)), sym("field"), null, new Map(), 0n, null]], tpset, epset, true, aliases))) {
        return xaoValidateFieldSpecsLoop(tail(fields), tpset, epset, aliases, mapPut(seen, fnm, true));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Validate every variant and its field type annotations in a `(data ...)` declaration, rejecting reserved, duplicate, or >64 variants. */
// local
function xaoValidateDataVariantsLoop(vs: unknown, tpset: unknown, epset: unknown, aliases: unknown, seenVars: unknown, idx: bigint): unknown {
  if ((vs === null)) {
    return cons(true, seenVars);
  } else if (((!pairp(vs)) || (idx >= 64n))) {
    return cons(null, seenVars);
  } else {
    const v = head(vs);
    if (al_truthy(xaoNonNilSymP(v))) {
      const vname = stringDowncase(al_str(v));
      if (((al_len(vname) === 0n) ||
        al_equal(vname, "nil") ||
        al_equal(vname, "t") ||
        al_equal(vname, "_") ||
        seenVars.has(vname))) {
        return cons(null, seenVars);
      } else {
        return xaoValidateDataVariantsLoop(tail(vs), tpset, epset, aliases, mapPut(seenVars, vname, true), al_wrap((idx + 1n)));
      }
    } else if ((pairp(v) && al_truthy(xaoProperListP(v)) && al_truthy(xaoNonNilSymP(head(v))))) {
      const vname = stringDowncase(al_str(head(v)));
      if (((al_len(vname) === 0n) ||
        al_equal(vname, "nil") ||
        al_equal(vname, "t") ||
        al_equal(vname, "_") ||
        seenVars.has(vname))) {
        return cons(null, seenVars);
      } else if (al_truthy(xaoValidateFieldSpecsLoop(tail(v), tpset, epset, aliases, new Map()))) {
        return xaoValidateDataVariantsLoop(tail(vs), tpset, epset, aliases, mapPut(seenVars, vname, true), al_wrap((idx + 1n)));
      } else {
        return cons(null, seenVars);
      }
    } else {
      return cons(null, seenVars);
    }
  }
}

/** Collect local `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in one scope, rejecting duplicate names per scope. */
// local
function xaoCollectTypeDeclsLoop(forms: unknown, aliases: unknown, decls: unknown, seen: unknown): unknown {
  if ((forms === null)) {
    return [true, aliases, reverse(decls), seen];
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hd = head(f);
      if (al_eq(hd, sym("type"))) {
        if ((!(al_truthy(xaoProperListP(f)) &&
          al_truthy(xaoListLenEq(f, 3n)) &&
          al_truthy(xaoTypeHdrValidP(head(tail(f))))))) {
          return [null, aliases, null, seen];
        } else {
          const hdr = head(tail(f));
          const name = stringDowncase(al_str(xaoTypeHdrName(hdr)));
          const aps = xaoLowerSymsLoop(xaoTypeHdrParams(hdr), null);
          const ent = [sym("alias"), aps, nth(2n, f)];
          if ((al_truthy(xaoReservedTypeAliasNameP(name)) ||
            al_truthy(xaoStrHasSlash(name)) ||
            seen.has(name))) {
            return [null, aliases, null, seen];
          } else {
            return xaoCollectTypeDeclsLoop(tail(forms), mapPut(aliases, name, ent), cons(cons(name, ent), decls), mapPut(seen, name, true));
          }
        }
      } else if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
        if ((!(al_truthy(xaoProperListP(f)) &&
          (xaoProperListLen(f) >= 2n) &&
          al_truthy(xaoTypeHdrValidP(head(tail(f))))))) {
          return [null, aliases, null, seen];
        } else {
          const hdr = head(tail(f));
          const name = stringDowncase(al_str(xaoTypeHdrName(hdr)));
          const aps = xaoLowerSymsLoop(xaoTypeHdrParams(hdr), null);
          const ent = [sym("nominal"), aps, tail(tail(f)), sym("struct")];
          if ((al_truthy(xaoReservedTypeAliasNameP(name)) ||
            al_truthy(xaoStrHasSlash(name)) ||
            seen.has(name))) {
            return [null, aliases, null, seen];
          } else {
            return xaoCollectTypeDeclsLoop(tail(forms), mapPut(aliases, name, ent), cons(cons(name, ent), decls), mapPut(seen, name, true));
          }
        }
      } else if (al_eq(hd, sym("newtype"))) {
        const nr = xaoT21aCollectEntry(f, seen);
        if ((al_at(nr, 0n) === null)) {
          return [null, aliases, null, seen];
        } else {
          const nm = al_at(nr, 1n);
          const ent = al_at(nr, 2n);
          return xaoCollectTypeDeclsLoop(tail(forms), mapPut(aliases, nm, ent), cons(cons(nm, ent), decls), mapPut(seen, nm, true));
        }
      } else if (al_eq(hd, sym("data"))) {
        if ((!(al_truthy(xaoProperListP(f)) &&
          (xaoProperListLen(f) >= 2n) &&
          al_truthy(xaoTypeHdrValidP(head(tail(f))))))) {
          return [null, aliases, null, seen];
        } else {
          const hdr = head(tail(f));
          const name = stringDowncase(al_str(xaoTypeHdrName(hdr)));
          const aps = xaoLowerSymsLoop(xaoTypeHdrParams(hdr), null);
          const ent = [sym("nominal"), aps, tail(tail(f)), sym("data")];
          if ((al_truthy(xaoReservedTypeAliasNameP(name)) ||
            al_truthy(xaoStrHasSlash(name)) ||
            seen.has(name))) {
            return [null, aliases, null, seen];
          } else {
            return xaoCollectTypeDeclsLoop(tail(forms), mapPut(aliases, name, ent), cons(cons(name, ent), decls), mapPut(seen, name, true));
          }
        }
      } else {
        return xaoCollectTypeDeclsLoop(tail(forms), aliases, decls, seen);
      }
    } else {
      return xaoCollectTypeDeclsLoop(tail(forms), aliases, decls, seen);
    }
  }
}

/** Collect top-level `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations into a declaration map. */
export function xaoCollectTypeAliasesLoop(forms: unknown, aliases: unknown): unknown {
  const r = xaoCollectTypeDeclsLoop(forms, aliases, null, new Map());
  return cons(al_at(r, 0n), al_at(r, 1n));
}

/** Build a lowercased string set from a list of lowercased type-parameter names. */
export function xaoStrListToSet(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaoStrListToSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** Validate every collected `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` body under its own `(tpset, epset)` and per-scope variant tracking. */
// local
function xaoValidateTypeDeclsLoop(decls: unknown, aliases: unknown, seenVars: unknown): boolean {
  if ((decls === null)) {
    return true;
  } else {
    const d = head(decls);
    const k = head(d);
    const entry = tail(d);
    const psets = xaoSplitParamSetsLoop(al_at(entry, 1n), new Map(), new Map());
    const tpset = head(psets);
    const epset = tail(psets);
    if (al_eq(al_at(entry, 0n), sym("alias"))) {
      if (al_truthy(xaoTypeExprLoopEffCtx([[al_at(entry, 2n), null, null, mapPut(new Map(), k, true), 0n, null]], tpset, epset, true, aliases))) {
        return xaoValidateTypeDeclsLoop(tail(decls), aliases, seenVars);
      } else {
        return null;
      }
    } else if (al_eq(al_at(entry, 3n), sym("newtype"))) {
      if (al_truthy(xaoT21aValidateBase(al_at(entry, 2n), tpset, epset, aliases))) {
        return xaoValidateTypeDeclsLoop(tail(decls), aliases, seenVars);
      } else {
        return null;
      }
    } else if (al_eq(al_at(entry, 3n), sym("struct"))) {
      const fields = xaoExtractStructFieldsWithAliases(al_at(entry, 2n), tpset, aliases);
      if (al_truthy(xaoValidateFieldSpecsLoop(fields, tpset, epset, aliases, new Map()))) {
        return xaoValidateTypeDeclsLoop(tail(decls), aliases, seenVars);
      } else {
        return null;
      }
    } else {
      const vr = xaoValidateDataVariantsLoop(al_at(entry, 2n), tpset, epset, aliases, seenVars, 0n);
      if (al_truthy(head(vr))) {
        return xaoValidateTypeDeclsLoop(tail(decls), aliases, tail(vr));
      } else {
        return null;
      }
    }
  }
}

/** Validate every collected declaration entry in `aliases` by key list. */
export function xaoValidateTypeAliasesLoop(ks: unknown, aliases: unknown): boolean {
  if ((ks === null)) {
    return true;
  } else {
    const k = head(ks);
    const entry = (aliases.get(k) ?? null);
    if (al_truthy(xaoValidateTypeDeclsLoop([cons(k, entry)], aliases, new Map()))) {
      return xaoValidateTypeAliasesLoop(tail(ks), aliases);
    } else {
      return null;
    }
  }
}

/** Project one module's validated local type declarations onto its export set, capturing local alias scope on exported aliases. */
// local
function xaoProjectExportedTdeclsLoop(ks: unknown, al: unknown, hasExp: unknown, expMap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const ok = (al_bool((hasExp === null)) || al_bool(expMap.has(stringToSymbol(k))));
    if ((!al_truthy(ok))) {
      return xaoProjectExportedTdeclsLoop(tail(ks), al, hasExp, expMap, acc);
    } else {
      const ent = (al.get(k) ?? null);
      const e2 = (al_eq(al_at(ent, 0n), sym("alias")) ? [sym("alias"), al_at(ent, 1n), al_at(ent, 2n), al] : (al_eq(al_at(ent, 0n), sym("nominal")) ? [sym("nominal"), al_at(ent, 1n), al_at(ent, 2n), al_at(ent, 3n), al] : ent));
      return xaoProjectExportedTdeclsLoop(tail(ks), al, hasExp, expMap, mapPut(acc, k, e2));
    }
  }
}

/** Insert qualified `pfx/tname` entries for every exported type declaration in `tmap` into `aliases`. */
// local
function xaoPutPrefixedTdeclsLoop(ks: unknown, tmap: unknown, pfx: string, aliases: unknown): unknown {
  if ((ks === null)) {
    return aliases;
  } else {
    const k = head(ks);
    return xaoPutPrefixedTdeclsLoop(tail(ks), tmap, pfx, mapPut(aliases, (pfx + "/" + k), (tmap.get(k) ?? null)));
  }
}

/** Insert unqualified entries for every exported type declaration in `tmap` into `aliases`. */
// local
function xaoPutUnqualTdeclsLoop(ks: unknown, tmap: unknown, aliases: unknown): unknown {
  if ((ks === null)) {
    return aliases;
  } else {
    const k = head(ks);
    return xaoPutUnqualTdeclsLoop(tail(ks), tmap, mapPut(aliases, k, (tmap.get(k) ?? null)));
  }
}

/** Insert unqualified entries only for names listed in an `(import M :only (...))` list. */
// local
function xaoPutOnlyTdeclsLoop(xs: unknown, tmap: unknown, aliases: unknown): unknown {
  if ((xs === null)) {
    return aliases;
  } else if (symbolp(head(xs))) {
    const k = stringDowncase(al_str(head(xs)));
    if (tmap.has(k)) {
      return xaoPutOnlyTdeclsLoop(tail(xs), tmap, mapPut(aliases, k, (tmap.get(k) ?? null)));
    } else {
      return xaoPutOnlyTdeclsLoop(tail(xs), tmap, aliases);
    }
  } else {
    return xaoPutOnlyTdeclsLoop(tail(xs), tmap, aliases);
  }
}

/** Register qualified `mname/tname` entries for all modules present in `mod-tdecls`. */
// local
function xaoSeedModQualifiedTdeclsLoop(mks: unknown, modTdecls: unknown, aliases: unknown): unknown {
  if ((mks === null)) {
    return aliases;
  } else {
    const mn = head(mks);
    const tm = (modTdecls.get(mn) ?? null);
    return xaoSeedModQualifiedTdeclsLoop(tail(mks), modTdecls, xaoPutPrefixedTdeclsLoop(mapKeys(tm), tm, mn, aliases));
  }
}

/** Apply all `(import ...)` forms in `forms` against `mod-tdecls` to bring imported type declarations into `aliases`. */
// local
function xaoApplyImportsTdeclsLoop(forms: unknown, modTdecls: unknown, aliases: unknown): unknown {
  if ((forms === null)) {
    return aliases;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("import")) && pairp(tail(f)) && symbolp(head(tail(f))))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      const opts = (
        al_truthy(xaoProperListP(tail(tail(f))))
          ? xaoParseImportOptsStrict(tail(tail(f)), null, null, null)
          : [null, null, null, null]
      );
      const optsOk = al_at(opts, 0n);
      const alias = al_at(opts, 1n);
      const hasOnly = al_at(opts, 2n);
      const onlyList = al_at(opts, 3n);
      if (((optsOk === null) || (modTdecls === null) || (!modTdecls.has(mname)))) {
        return xaoApplyImportsTdeclsLoop(tail(forms), modTdecls, aliases);
      } else {
        const tm = (modTdecls.get(mname) ?? null);
        const ks = mapKeys(tm);
        const al1 = ((!(alias === null)) ? xaoPutPrefixedTdeclsLoop(ks, tm, alias, aliases) : (al_truthy(hasOnly) ? xaoPutOnlyTdeclsLoop(onlyList, tm, aliases) : xaoPutUnqualTdeclsLoop(ks, tm, aliases)));
        return xaoApplyImportsTdeclsLoop(tail(forms), modTdecls, al1);
      }
    } else {
      return xaoApplyImportsTdeclsLoop(tail(forms), modTdecls, aliases);
    }
  }
}

/** Collect and validate exported type declarations for every in-file `(module M ...)` form into `mod-tdecls`. */
// local
function xaoCollectInFileModTdeclsLoop(forms: unknown, baseAliases: unknown, modTdecls: unknown): unknown {
  if ((forms === null)) {
    return cons(true, modTdecls);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      (xaoProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      const mbody = tail(tail(f));
      const mr = xaoCollectAndValidateAliasesWith(mbody, baseAliases, modTdecls);
      if ((al_at(mr, 0n) === null)) {
        return cons(null, modTdecls);
      } else {
        const mal = al_at(mr, 1n);
        const mseen = al_at(mr, 3n);
        const er = xaoCollectModBodyExps(mbody, new Map(), null);
        const exptm = xaoProjectExportedTdeclsLoop(mapKeys(mseen), mal, head(er), tail(er), new Map());
        return xaoCollectInFileModTdeclsLoop(tail(forms), baseAliases, mapPut(modTdecls, mname, exptm));
      }
    } else {
      return xaoCollectInFileModTdeclsLoop(tail(forms), baseAliases, modTdecls);
    }
  }
}

/**
 * Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, `(data ...)`, and module-exported declarations over `base-aliases` and `mod-tdecls`,
 * with every Wave-T15 associated type name registered first so projections taint.
 */
// local
function xaoCollectAndValidateAliasesWith(forms: unknown, baseAliases: unknown, modTdecls: unknown): unknown {
  const baseAl = xaoT15RegAssoc(forms, "", ((baseAliases === null) ? new Map() : baseAliases));
  const mt0 = ((modTdecls === null) ? new Map() : modTdecls);
  const mr = xaoCollectInFileModTdeclsLoop(forms, baseAl, mt0);
  if ((head(mr) === null)) {
    return [null, baseAl, mt0, new Map()];
  } else {
    const mt1 = tail(mr);
    const al0 = xaoSeedModQualifiedTdeclsLoop(mapKeys(mt1), mt1, baseAl);
    const al1 = xaoApplyImportsTdeclsLoop(forms, mt1, al0);
    const r = xaoCollectTypeDeclsLoop(forms, al1, null, new Map());
    if ((al_at(r, 0n) === null)) {
      return [null, al_at(r, 1n), mt1, al_at(r, 3n)];
    } else {
      const al2 = al_at(r, 1n);
      const decls = al_at(r, 2n);
      const seen = al_at(r, 3n);
      if (al_truthy(xaoValidateTypeDeclsLoop(decls, al2, new Map()))) {
        return [true, al2, mt1, seen];
      } else {
        return [null, al2, mt1, seen];
      }
    }
  }
}

/** Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in `forms` over `base-aliases`, returning `(ok-p . aliases)`. */
export function xaoCollectAndValidateAliases(forms: unknown, baseAliases: unknown): unknown {
  const r = xaoCollectAndValidateAliasesWith(forms, baseAliases, new Map());
  return cons(al_at(r, 0n), al_at(r, 1n));
}

/** Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads under `tpset`/`epset`). */
// local
function xaoRetMentionsResultLoopWith(stk: unknown, tpset: unknown, epset: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((symbolp(expr) && (!(expr === null)))) {
      if (al_equal(stringDowncase(al_str(expr)), "result")) {
        return true;
      } else {
        return xaoRetMentionsResultLoopWith(rem, tpset, epset);
      }
    } else if (pairp(expr)) {
      const hd = head(expr);
      if ((symbolp(hd) &&
        (!(hd === null)) &&
        al_truthy((() => {
          const hs = stringDowncase(al_str(hd));
          return (al_equal(hs, "quote") || (al_equal(hs, "__xa_vec_lit") || al_equal(hs, "%f64")));
        })()))) {
        return xaoRetMentionsResultLoopWith(rem, tpset, epset);
      } else if ((symbolp(hd) &&
        (!(hd === null)) &&
        al_equal(stringDowncase(al_str(hd)), "result") &&
        pairp(tail(expr)) &&
        al_truthy(xaoProperListP(tail(expr))) &&
        al_truthy(xaoTypeExprLoopEff(xaoPushTargsTag(reverse(tail(expr)), true, null), tpset, epset, true)))) {
        return xaoRetMentionsResultLoopWith(cons(tail(expr), rem), tpset, epset);
      } else {
        return xaoRetMentionsResultLoopWith(cons(head(expr), cons(tail(expr), rem)), tpset, epset);
      }
    } else {
      return xaoRetMentionsResultLoopWith(rem, tpset, epset);
    }
  }
}

/** Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads). */
export function xaoRetMentionsResultLoop(stk: unknown): unknown {
  return xaoRetMentionsResultLoopWith(stk, null, null);
}

/** Return true when a return-annotation subform mentions `result` unquoted under `tpset`/`epset` (indicating a refinement predicate). */
// local
function xaoRetMentionsResultWithP(expr: unknown, tpset: unknown, epset: unknown): unknown {
  return xaoRetMentionsResultLoopWith([expr], tpset, epset);
}

/** Return true when a return-annotation subform mentions `result` unquoted (indicating a refinement predicate). */
export function xaoRetMentionsResultP(expr: unknown): unknown {
  return xaoRetMentionsResultLoopWith([expr], null, null);
}

/** Recognize known refinement predicate heads to distinguish refinements from nested parameterized types. */
export function xaoRetPredHeadP(p0: unknown): unknown {
  return (
    pairp(p0)
      ? (
        symbolp(head(p0))
          ? (
            (!(head(p0) === null))
              ? (() => {
                const s = stringDowncase(al_str(head(p0)));
                return (
                  al_equal(s, "=") ||
                  (
                    al_equal(s, "<") ||
                    (
                      al_equal(s, ">") ||
                      (
                        al_equal(s, "<=") ||
                        (
                          al_equal(s, ">=") ||
                          (
                            al_equal(s, "fx=") ||
                            (
                              al_equal(s, "fx<") ||
                              (
                                al_equal(s, "fx>") ||
                                (
                                  al_equal(s, "fx<=") ||
                                  (
                                    al_equal(s, "fx>=") ||
                                    (
                                      al_equal(s, "f64=") ||
                                      (
                                        al_equal(s, "f64<") ||
                                        (
                                          al_equal(s, "f64>") ||
                                          (
                                            al_equal(s, "and") ||
                                            (
                                              al_equal(s, "or") ||
                                              (
                                                al_equal(s, "not") ||
                                                (
                                                  al_equal(s, "eq") ||
                                                  (
                                                    al_equal(s, "equal") ||
                                                    (
                                                      al_equal(s, "null") ||
                                                      (
                                                        al_equal(s, "pairp") ||
                                                        (
                                                          al_equal(s, "vecp") ||
                                                          (
                                                            al_equal(s, "pvecp") ||
                                                            (
                                                              al_equal(s, "mapp") ||
                                                              (
                                                                al_equal(s, "pidp") ||
                                                                (
                                                                  al_equal(s, "futurep") ||
                                                                  (
                                                                    al_equal(s, "numberp") ||
                                                                    (al_equal(s, "stringp") || (al_equal(s, "symbolp") || al_equal(s, "->>")))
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
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Tail-recursive check whether an `(or ...)` form contains an expression/predicate branch (including nested call arguments or defined functions in `val-env`) rather than type arguments. */
export function xaoOrLooksLikePredLoop(stk: unknown, valEnv: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((numberp(e) || stringp(e) || al_eq(e, true) || al_truthy(xaoFlFormP(e)))) {
      return true;
    } else if ((e === null)) {
      return xaoOrLooksLikePredLoop(rem, valEnv);
    } else if (symbolp(e)) {
      if (al_equal(stringDowncase(al_str(e)), "result")) {
        return true;
      } else {
        return xaoOrLooksLikePredLoop(rem, valEnv);
      }
    } else if ((pairp(e) && al_truthy(xaoProperListP(e)) && symbolp(head(e)) && (!(head(e) === null)))) {
      const hd = head(e);
      const hs = stringDowncase(al_str(hd));
      if (al_equal(hs, "or")) {
        return xaoOrLooksLikePredLoop(xaoAppendFast(tail(e), rem), valEnv);
      } else if ((al_truthy(xaoT21AnyPackedVecCtorP(hs)) &&
        (!((!(valEnv === null)) && al_eq(al_map_get_or(valEnv, hd, null), true))))) {
        return xaoOrLooksLikePredLoop(rem, valEnv);
      } else if (((al_equal(hs, "vec") || al_equal(hs, "!vec") || al_equal(hs, "&vec")) &&
        al_truthy(xaoListLenEq(tail(e), 2n)) &&
        al_truthy(xaoT21LenShapeP(nth(2n, e))))) {
        return xaoOrLooksLikePredLoop(cons(head(tail(e)), rem), valEnv);
      } else if (al_truthy(xaoSymLitTypeP(e))) {
        return xaoOrLooksLikePredLoop(rem, valEnv);
      } else if ((al_truthy(xaoRetPredHeadP(e)) ||
        al_truthy(xaoPureOpP(hd)) ||
        al_truthy(xaoSpecialOpaqueHeadP(hd)) ||
        al_truthy(xaoDefunHeadP(hd)) ||
        al_eq(hd, sym("if")))) {
        return true;
      } else if (al_equal(hs, "fn")) {
        return xaoOrLooksLikePredLoop(rem, valEnv);
      } else if (((!(valEnv === null)) &&
        ((!al_truthy(xaoBuiltinTypeCtorP(hs))) || al_truthy(xaoTypedVecCtorP(hs))) &&
        al_eq(al_map_get_or(valEnv, hd, null), true))) {
        return true;
      } else {
        return xaoOrLooksLikePredLoop(xaoAppendFast(tail(e), rem), valEnv);
      }
    } else {
      return true;
    }
  }
}

/** Return true when an `(or ...)` return subform looks like a boolean refinement predicate rather than a union type. */
export function xaoOrLooksLikePredWithP(p0: unknown, valEnv: unknown): boolean {
  return xaoOrLooksLikePredLoop(tail(p0), valEnv);
}

/** Return true when an `(or ...)` return subform looks like a boolean refinement predicate without value-scope lookup. */
export function xaoOrLooksLikePredP(p0: unknown): boolean {
  return xaoOrLooksLikePredLoop(tail(p0), null);
}

/** Distinguish a refinement predicate from a nested type argument using optional `val-env` for defined predicate functions. */
export function xaoRetIsPredWithP(p0: unknown, tpset: unknown, epset: unknown, valEnv: unknown): boolean {
  if (al_truthy(xaoRetMentionsResultWithP(p0, tpset, epset))) {
    return true;
  } else if ((pairp(p0) &&
    al_truthy(xaoProperListP(p0)) &&
    symbolp(head(p0)) &&
    (!(head(p0) === null)) &&
    al_equal(stringDowncase(al_str(head(p0))), "or"))) {
    return xaoOrLooksLikePredWithP(p0, valEnv);
  } else {
    return xaoRetPredHeadP(p0);
  }
}

/** Distinguish a refinement predicate from a nested type argument, treating type-like `(or ...)` forms as union types so invalid unions stay in the base type. */
export function xaoRetIsPredP(p0: unknown, tpset: unknown, epset: unknown): boolean {
  return xaoRetIsPredWithP(p0, tpset, epset, null);
}

/** Validate generic type and effect parameters in a struct, data, or type header, rejecting empty, slash-containing, reserved, duplicate, and invalid `!` names. */
export function xaoTypeHdrParamsValidLoop(xs: unknown, seen: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const p = head(xs);
    if ((!al_truthy(xaoNonNilSymP(p)))) {
      return null;
    } else {
      const low = stringDowncase(al_str(p));
      if ((al_len(low) === 0n)) {
        return null;
      } else if (al_truthy(xaoStrHasSlash(low))) {
        return null;
      } else if (seen.has(low)) {
        return null;
      } else if ((al_at(low, 0n) === 33n)) {
        if (al_truthy(xaoEparamSymP(p))) {
          return xaoTypeHdrParamsValidLoop(tail(xs), mapPut(seen, low, true));
        } else {
          return null;
        }
      } else if (al_truthy(xaoReservedTypeAliasNameP(low))) {
        return null;
      } else {
        return xaoTypeHdrParamsValidLoop(tail(xs), mapPut(seen, low, true));
      }
    }
  }
}

/** Validate a struct, data, or type declaration header (accepting type vars and valid `!e` effect binders, rejecting invalid binders and duplicates). */
export function xaoTypeHdrValidP(hdr: unknown): boolean {
  if ((al_truthy(xaoNonNilSymP(hdr)) && (al_len(al_str(hdr)) > 0n) && (!al_truthy(xaoSymBangP(hdr))))) {
    return true;
  } else if ((pairp(hdr) &&
    al_truthy(xaoProperListP(hdr)) &&
    al_truthy(xaoNonNilSymP(head(hdr))) &&
    (al_len(al_str(head(hdr))) > 0n) &&
    (!al_truthy(xaoSymBangP(head(hdr)))) &&
    pairp(tail(hdr)) &&
    al_truthy(xaoTypeHdrParamsValidLoop(tail(hdr), new Map())))) {
    return true;
  } else {
    return null;
  }
}

/** Extract the type name symbol from a valid plain or generic struct/data/type header, or nil if invalid. */
export function xaoTypeHdrName(hdr: unknown): unknown {
  if (al_truthy(xaoTypeHdrValidP(hdr))) {
    if (pairp(hdr)) {
      return head(hdr);
    } else {
      return hdr;
    }
  } else {
    return null;
  }
}

/** Extract all header parameters (value type params and `!e` effect params in positional order) from a valid parameterized struct/data/type header. */
export function xaoTypeHdrParams(hdr: unknown): unknown {
  if ((pairp(hdr) && al_truthy(xaoTypeHdrValidP(hdr)))) {
    return tail(hdr);
  } else {
    return null;
  }
}

/** Extract value type parameters (excluding `!e` effect params) from a valid parameterized struct/data/type header, or nil. */
export function xaoTypeHdrTparams(hdr: unknown): unknown {
  if ((pairp(hdr) && al_truthy(xaoTypeHdrValidP(hdr)))) {
    return xaoFnHdrFilterParamsLoop(tail(hdr), null, null);
  } else {
    return null;
  }
}

/** Extract `!e` effect parameters from a valid parameterized struct/data/type header, or nil. */
export function xaoTypeHdrEparams(hdr: unknown): unknown {
  if ((pairp(hdr) && al_truthy(xaoTypeHdrValidP(hdr)))) {
    return xaoFnHdrFilterParamsLoop(tail(hdr), true, null);
  } else {
    return null;
  }
}

/** Split a return spec into (base-type . pred-or-nil), decoding reader float atoms and respecting parameterized containers, length-indexed vectors, effect-parameterized types, unions, pids, type/effect scopes, aliases, and defined predicate functions in `val-env`. */
export function xaoSplitRetRefinementWithCtx(rawret: unknown, tpset: unknown, epset: unknown, valEnv: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaoListLenEq(rawret, 2n)) &&
    pairp(head(tail(rawret))) &&
    (!al_truthy(xaoFlFormP(head(tail(rawret))))))) {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    if (al_truthy(xaoSymLitTypeP(p0))) {
      return cons(rawret, null);
    } else if ((symbolp(t0) && (!(t0 === null)))) {
      const ts = stringDowncase(al_str(t0));
      if ((al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple") ||
        al_equal(ts, "or") ||
        al_truthy(xaoT15RecHeadP(t0)))) {
        return cons(rawret, null);
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "&vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid"))) {
        if (al_truthy(xaoRetIsPredWithP(p0, tpset, epset, valEnv))) {
          return cons(t0, p0);
        } else {
          return cons(rawret, null);
        }
      } else if ((al_truthy(xaoT21AnyPackedVecCtorP(ts)) && al_truthy(xaoT21LenHeadP(p0, tpset, epset)))) {
        return cons(rawret, null);
      } else if ((al_truthy(xaoSymBangP(t0)) ||
        al_truthy(xaoBuiltinTypeNameP(ts)) ||
        ((!(tpset === null)) && tpset.has(ts)))) {
        return cons(t0, p0);
      } else if (al_truthy(xaoRetIsPredWithP(p0, tpset, epset, valEnv))) {
        return cons(t0, p0);
      } else if ((pairp(p0) &&
        symbolp(head(p0)) &&
        (!(head(p0) === null)) &&
        (al_equal(stringDowncase(al_str(head(p0))), "or") ||
          al_truthy(xaoValidCapSymP(head(p0))) ||
          al_truthy(xaoEparamSymP(head(p0)))))) {
        return cons(rawret, null);
      } else if (al_truthy(xaoTypeExprLoopEff([cons(p0, true)], tpset, epset, true))) {
        return cons(rawret, null);
      } else {
        return cons(t0, p0);
      }
    } else {
      return cons(t0, p0);
    }
  } else {
    return cons(rawret, null);
  }
}

/** Split a return spec into (base-type . pred-or-nil), respecting parameterized containers, unions, pids, type params, and effect params. */
export function xaoSplitRetRefinementWithEff(rawret: unknown, tpset: unknown, epset: unknown): unknown {
  return xaoSplitRetRefinementWithCtx(rawret, tpset, epset, null);
}

/** Split a return spec into (base-type . pred-or-nil), respecting parameterized containers and in-scope type params. */
export function xaoSplitRetRefinementWith(rawret: unknown, tpset: unknown): unknown {
  return xaoSplitRetRefinementWithEff(rawret, tpset, null);
}

/** Strip a refinement predicate from a return-type spec within type- and effect-parameter scopes. */
export function xaoSplitRetBaseTypeWithEff(rawret: unknown, tpset: unknown, epset: unknown): unknown {
  return head(xaoSplitRetRefinementWithEff(rawret, tpset, epset));
}

/** Strip a refinement predicate from a return-type spec within type-parameter scope `tpset`. */
export function xaoSplitRetBaseTypeWith(rawret: unknown, tpset: unknown): unknown {
  return head(xaoSplitRetRefinementWithEff(rawret, tpset, null));
}

/** Strip a refinement predicate from a return-type spec to obtain its underlying base type. */
export function xaoSplitRetBaseType(rawret: unknown): unknown {
  return head(xaoSplitRetRefinementWithEff(rawret, null, null));
}

/** Detect user-defined struct (or unresolved type-param) return types within type- and effect-parameter scopes. */
export function xaoUserStructRetPWithEff(retTy: unknown, tpset: unknown, epset: unknown): unknown {
  const base = xaoSplitRetBaseTypeWithEff(retTy, tpset, epset);
  if (((base === null) || al_truthy(xaoFlFormP(base)))) {
    return null;
  } else if (al_truthy(xaoSymBangP(base))) {
    return null;
  } else if (symbolp(base)) {
    return al_bool((!al_truthy(xaoBuiltinTypeNameP(stringDowncase(al_str(base))))));
  } else if ((pairp(base) && symbolp(head(base)))) {
    const hs = stringDowncase(al_str(head(base)));
    return (al_equal(hs, "struct") || al_bool((!al_truthy(xaoBuiltinTypeCtorP(hs)))));
  } else {
    return null;
  }
}

/** Detect user-defined struct (or unresolved type-param) return types whose i64 params may carry BigInts. */
export function xaoUserStructRetPWith(retTy: unknown, tpset: unknown): unknown {
  return xaoUserStructRetPWithEff(retTy, tpset, null);
}

/** Detect user-defined struct return types without enclosing function type parameters. */
export function xaoUserStructRetP(retTy: unknown): unknown {
  return xaoUserStructRetPWithEff(retTy, null, null);
}

/** True when a def header prefix carries an (ensures ...) contract. */
export function xaoPrefixHasEnsuresP(prefix: unknown): boolean {
  if ((!pairp(prefix))) {
    return null;
  } else if ((pairp(head(prefix)) &&
    symbolp(head(head(prefix))) &&
    al_equal(stringDowncase(al_str(head(head(prefix)))), "ensures"))) {
    return true;
  } else {
    return xaoPrefixHasEnsuresP(tail(prefix));
  }
}

/**
 * Declared return class enabling the root exception: a plain i64/fixnum, str/string, f64/float or sym/symbol
 * return type on a non-generic def with a single body form and no ensures clause; nil otherwise. An exact `int`
 * or a `num` return yields nil, so the i64-only root folds and narrowing rewrites fail closed there.
 */
export function xaoDefRootClass(fhdr: unknown, prefix: unknown, body: unknown): unknown {
  const rt = xaoPrefixRetType(prefix);
  if (((rt === null) ||
    (!symbolp(rt)) ||
    pairp(fhdr) ||
    (!(al_truthy(xaoListLenEq(body, 1n)))) ||
    al_truthy(xaoPrefixHasEnsuresP(prefix)))) {
    return null;
  } else {
    const s = stringDowncase(al_str(rt));
    if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
      return sym("i64");
    } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
      return sym("str");
    } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
      return sym("f64");
    } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
      return sym("sym");
    } else {
      return null;
    }
  }
}

/**
 * Optimize a single-form def body as the return-position root with declared class root-k; same result shape as
 * xao-opt-expr-list.
 */
export function xaoOptRootBody(e: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, rootK: unknown): unknown {
  const [oe, _steps, ok, chg, pcert] = xaoOptimizeExprRecK(e, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, rootK);
  return [[oe], ok, chg, [pcert]];
}

/** Extract the declared return type after '->' from a parsed def/defun header prefix. */
export function xaoPrefixRetType(prefix: unknown): unknown {
  if ((pairp(prefix) &&
    symbolp(head(prefix)) &&
    al_equal(stringDowncase(al_str(head(prefix))), "->") &&
    pairp(tail(prefix)))) {
    return head(tail(prefix));
  } else {
    return null;
  }
}

/**
 * Tail-recursive parameter info collector tracking `&rest` so both typed and bare rest params are marked `'non-int`;
 * `int` parameters bind the exact-integer kind and `num` parameters the fail-closed numeric kind, never a fixnum fact.
 */
export function xaoSplitParamInfoLoop(params: unknown, shadow: unknown, iv: unknown, allowBig: unknown, afterRest: boolean, aliases: unknown): unknown {
  if ((params === null)) {
    return [shadow, iv];
  } else {
    const p = head(params);
    if (al_truthy(xaoRestKwP(p))) {
      return xaoSplitParamInfoLoop(tail(params), shadow, iv, allowBig, true, aliases);
    } else {
      const ps = xaoParamSym(p);
      const pt = xaoParamType(p);
      const dk = xaoDeclaredTypeKindAl(pt, aliases);
      if ((ps === null)) {
        return xaoSplitParamInfoLoop(tail(params), shadow, iv, allowBig, afterRest, aliases);
      } else {
        const sh1 = mapPut(shadow, ps, true);
        const iv1 = (al_truthy(afterRest) ? mapPut(iv, ps, sym("non-int")) : ((!(dk === null)) ? mapPut(iv, ps, dk) : (al_truthy(xaoI64TypeP(pt)) ? mapPut(iv, ps, (al_truthy(allowBig) ? sym("int") : sym("fix"))) : (al_truthy(xaoNonIntTypeP(pt)) ? mapPut(iv, ps, xaoMkNonIntIv(pt, aliases)) : mapDel(iv, ps)))));
        return xaoSplitParamInfoLoop(tail(params), sh1, iv1, allowBig, afterRest, aliases);
      }
    }
  }
}

/**
 * Extend lexical shadow and known integer/non-int type maps from a defun's parameter list, following declared
 * `(type ...)` aliases so an `int` or `num` parameter spelled through an alias keeps its fail-closed kind.
 */
export function xaoSplitParamInfoAl(params: unknown, shadow: unknown, iv: unknown, allowBig: unknown, aliases: unknown): unknown {
  return xaoSplitParamInfoLoop(params, shadow, iv, allowBig, null, aliases);
}

/** Extend lexical shadow and known integer/non-int type maps from a defun's parameter list (skipping `&rest`). */
export function xaoSplitParamInfo(params: unknown, shadow: unknown, iv: unknown, allowBig: unknown): unknown {
  return xaoSplitParamInfoLoop(params, shadow, iv, allowBig, null, null);
}

/** Return true if a form head introduces a top-level function definition (defun, defun-local, def, def-). */
export function xaoDefunHeadP(sym_2: unknown): unknown {
  return (
    al_eq(sym_2, sym("defun")) ||
    (al_eq(sym_2, sym("defun-local")) || (al_eq(sym_2, sym("def")) || al_eq(sym_2, sym("def-"))))
  );
}

/** Separate leading (requires ...), (ensures ...), and (decreases ...) clauses from a function body. */
export function xaoSplitContractsLoop(rem: unknown, prefix: unknown): unknown {
  if ((pairp(rem) && pairp(tail(rem)) && pairp(head(rem)) && symbolp(head(head(rem))))) {
    const hn = stringDowncase(al_str(head(head(rem))));
    if ((al_equal(hn, "requires") || al_equal(hn, "ensures") || al_equal(hn, "decreases"))) {
      return xaoSplitContractsLoop(tail(rem), cons(head(rem), prefix));
    } else {
      return [reverse(prefix), rem];
    }
  } else {
    return [reverse(prefix), rem];
  }
}

/** Check whether a lowercased capability name after '!' is a valid Alien effect capability. */
export function xaoCapNameValidP(low: unknown): unknown {
  return (
    al_equal(low, "io") ||
    (
      al_equal(low, "fs-ro") ||
      (
        al_equal(low, "fs-rw") ||
        (
          al_equal(low, "fs") ||
          (
            al_equal(low, "net") ||
            (
              al_equal(low, "exec") ||
              (
                al_equal(low, "actors") ||
                (al_equal(low, "jit") || (al_equal(low, "try") || al_equal(low, "dyn")))
              )
            )
          )
        )
      )
    )
  );
}

/** Validate a single capability symbol such as !io, !fs-ro, or !dyn. */
export function xaoValidCapSymP(sym_2: unknown): boolean {
  return (
    al_truthy(xaoSymBangP(sym_2))
      ? (() => {
        const raw = al_str(sym_2);
        const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
        return xaoCapNameValidP(low);
      })()
      : null
  );
}

/** Validate a capability symbol or an in-scope effect variable !e declared in `epset`. */
export function xaoValidCapSymWithP(sym_2: unknown, epset: unknown): boolean {
  return al_or(
    xaoValidCapSymP(sym_2),
    () => (
      al_truthy(xaoEparamSymP(sym_2))
        ? (al_bool((!(epset === null))) && al_bool(epset.has(stringDowncase(al_str(sym_2)))))
        : null
    )
  );
}

/** Validate that every element in a parenthesized capability list is a valid builtin cap or in-scope effect variable. */
export function xaoValidCapListWithP(xs: unknown, epset: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xaoValidCapSymWithP(head(xs), epset)))) {
    return xaoValidCapListWithP(tail(xs), epset);
  } else {
    return null;
  }
}

/** Validate that every element in a parenthesized capability list is a valid builtin capability symbol. */
export function xaoValidCapListP(xs: unknown): boolean {
  return xaoProperListAllP(xs, xaoValidCapSymP);
}

/** Recognize a valid def-header capability spec (single cap/!e or non-empty list of caps/!e) under effect scope `epset`. */
export function xaoValidCapSpecWithP(c0: unknown, epset: unknown): boolean {
  return al_or(
    xaoValidCapSymWithP(c0, epset),
    () => (pairp(c0) ? xaoValidCapListWithP(c0, epset) : null)
  );
}

/** Recognize a valid single capability symbol or list of capability symbols in a def header. */
export function xaoValidCapSpecP(c0: unknown): unknown {
  return xaoValidCapSpecWithP(c0, null);
}

/** Validate the 3rd-argument effect spec of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e). */
export function xaoValidFnEffSpecP(eff: unknown, epset: unknown): boolean {
  if ((eff === null)) {
    return true;
  } else if ((symbolp(eff) && al_equal(stringDowncase(al_str(eff)), "!pure"))) {
    return true;
  } else if (al_truthy(xaoValidCapSymWithP(eff, epset))) {
    return true;
  } else if ((pairp(eff) && al_truthy(xaoValidCapListWithP(eff, epset)))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Capability slot exactly as the compiler's xa-defun-split-cap reads it: any `!` symbol or a list headed by one
 * (invalid names are its error to report, never body expressions to optimize).
 */
export function xaoCapSlotP(c0: unknown): boolean {
  return al_or(xaoSymBangP(c0), () => (pairp(c0) ? xaoSymBangP(head(c0)) : null));
}

/** Return true if a parsed def header prefix includes a capability or effect-variable clause. */
export function xaoPrefixHasCapP(prefix: unknown, epset: unknown): boolean {
  const rem = (
    (pairp(prefix) &&
      symbolp(head(prefix)) &&
      al_equal(stringDowncase(al_str(head(prefix))), "->") &&
      pairp(tail(prefix)))
      ? tail(tail(prefix))
      : prefix
  );
  return (
    pairp(rem)
      ? al_or(xaoValidCapSpecWithP(head(rem), epset), () => xaoCapSlotP(head(rem)))
      : null
  );
}

/**
 * Split optional return type, capability spec, and contract clauses from a defun's executable body, mirroring the
 * compiler's xa-split-defun-sig + xa-split-defun-contracts.
 */
export function xaoSplitDefParts(rest: unknown): unknown {
  const hasRet = (
    pairp(rest) &&
    (
      symbolp(head(rest)) &&
      (
        al_equal(stringDowncase(al_str(head(rest))), "->") &&
        (pairp(tail(rest)) && pairp(tail(tail(rest))))
      )
    )
  );
  const pre0 = (al_truthy(hasRet) ? [head(tail(rest)), head(rest)] : null);
  const rem0 = (al_truthy(hasRet) ? tail(tail(rest)) : rest);
  const hasCap = (pairp(rem0) ? (pairp(tail(rem0)) ? xaoCapSlotP(head(rem0)) : null) : null);
  const pre1 = (al_truthy(hasCap) ? cons(head(rem0), pre0) : pre0);
  const rem1 = (al_truthy(hasCap) ? tail(rem0) : rem0);
  return xaoSplitContractsLoop(rem1, pre1);
}

/** Split optional return type, capability/effect spec, and contract clauses from a defun's body under `epset`. */
export function xaoSplitDefPartsWith(rest: unknown, _epset: unknown): unknown {
  return xaoSplitDefParts(rest);
}

/**
 * Def-tail item some compiler pass may read as header syntax: `->`, a capability slot, or a contract form. The module
 * rewriter (xa-mod-rw-contracts-body) peels a leading contract even when no body form follows it.
 */
export function xaoHdrLikeP(x: unknown): boolean {
  return (
    (symbolp(x) && al_equal(al_str(x), "->"))
      ? true
      : al_or(
        xaoCapSlotP(x),
        () => (
          pairp(x)
            ? (
              symbolp(head(x))
                ? (() => {
                  const hn = stringDowncase(al_str(head(x)));
                  return (al_equal(hn, "requires") || (al_equal(hn, "ensures") || al_equal(hn, "decreases")));
                })()
                : null
            )
            : null
        )
      )
  );
}

/**
 * Keep a rewritten def tail parsing as before: a first body form newly turned into header-like syntax gets the original
 * first form back, and if the compiler's header split still differs the whole original body is kept.
 */
export function xaoDefBodyKeepHeader(prefix: unknown, body: unknown, obody: unknown): unknown {
  const n0 = xaoProperListLen(prefix);
  const ob1 = (
    (pairp(obody) && al_truthy(xaoHdrLikeP(head(obody))) && (!al_truthy(xaoHdrLikeP(head(body)))))
      ? cons(head(body), tail(obody))
      : obody
  );
  const [p1, _b1] = xaoSplitDefParts(xaoAppendFast(prefix, ob1));
  if ((xaoProperListLen(p1) === n0)) {
    return ob1;
  } else {
    const ob2 = cons(head(body), tail(obody));
    const [p2, _b2] = xaoSplitDefParts(xaoAppendFast(prefix, ob2));
    if ((xaoProperListLen(p2) === n0)) {
      return ob2;
    } else {
      return body;
    }
  }
}

/** Validate a type annotation appearing in a lambda param or bind/mv-let binder under effect scope `epset`, rejecting ! unique types. */
export function xaoBinderTypeOkWithP(ty: unknown, epset: unknown): boolean {
  return xaoTypeExprLoopEff([cons(ty, true)], null, epset, true);
}

/** Validate a type annotation appearing in a lambda param or bind/mv-let binder without effect params, rejecting ! unique types. */
export function xaoBinderTypeOkP(ty: unknown): boolean {
  return xaoBinderTypeOkWithP(ty, null);
}

/** Validate one bare or typed (sym T) binder for lambda or bind/mv-let under effect scope `epset` (rejecting ! unique types and `&rest`). */
export function xaoValidTypedBinderWithP(b: unknown, epset: unknown): boolean {
  if (((b === null) || (symbolp(b) && (!al_truthy(xaoRestKwP(b)))))) {
    return true;
  } else if ((pairp(b) &&
    al_truthy(xaoListLenEq(b, 2n)) &&
    ((head(b) === null) || (symbolp(head(b)) && (!al_truthy(xaoRestKwP(head(b)))))))) {
    return xaoBinderTypeOkWithP(head(tail(b)), epset);
  } else {
    return null;
  }
}

/** Validate one bare or typed (sym T) binder for lambda or bind/mv-let without effect params (rejecting ! unique types). */
export function xaoValidTypedBinderP(b: unknown): boolean {
  return xaoValidTypedBinderWithP(b, null);
}

/** Validate a proper list of mixed bare and typed (sym T) binders under effect scope `epset`. */
export function xaoValidTypedBindersWithP(bs: unknown, epset: unknown): boolean {
  if ((bs === null)) {
    return true;
  } else if ((pairp(bs) && al_truthy(xaoValidTypedBinderWithP(head(bs), epset)))) {
    return xaoValidTypedBindersWithP(tail(bs), epset);
  } else {
    return null;
  }
}

/** Validate a proper list of mixed bare and typed (sym T) binders for lambda or bind/mv-let without effect params. */
export function xaoValidTypedBindersP(bs: unknown): boolean {
  return xaoValidTypedBindersWithP(bs, null);
}

/** Validate a trailing `&rest` parameter spec (`xs`, `(xs (list T))`, `(xs list)`, aliased list types, or refined in def), rejecting `t`, `&rest`, non-list, or `!unique` types. */
export function xaoValidRestParamWithP(p: unknown, allowRef: boolean, tpset: unknown, epset: unknown): boolean {
  if ((al_truthy(xaoNonNilSymP(p)) && (!(al_eq(p, true))) && (!al_truthy(xaoRestKwP(p))))) {
    return true;
  } else if ((pairp(p) &&
    al_truthy(xaoProperListP(p)) &&
    al_truthy(xaoNonNilSymP(head(p))) &&
    (!(al_eq(head(p), true))) &&
    (!al_truthy(xaoRestKwP(head(p)))))) {
    const n = xaoProperListLen(p);
    return (
      al_truthy(((n === 2n) ? true : (al_truthy(allowRef) ? al_bool((n === 3n)) : null)))
        ? (
          al_truthy(xaoExpandAliasForListP(head(tail(p)), xaoTctxAliases(epset)))
            ? xaoTypeExprLoopEff([cons(head(tail(p)), true)], tpset, epset, true)
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Validate one fixed def/defun parameter spec (bare, typed `(sym T)`, or refined `(sym T pred)`) under type/effect scopes. */
export function xaoValidDefParamWithP(p: unknown, tpset: unknown, epset: unknown): boolean {
  if (((p === null) || (symbolp(p) && (!al_truthy(xaoRestKwP(p)))))) {
    return true;
  } else if ((pairp(p) &&
    al_truthy(xaoProperListP(p)) &&
    ((head(p) === null) || (symbolp(head(p)) && (!al_truthy(xaoRestKwP(head(p)))))))) {
    const n = xaoProperListLen(p);
    return (
      ((n === 2n) || (n === 3n))
        ? (
          (!(al_truthy(xaoInlineRefineTypeP(head(tail(p)), tpset, epset))))
            ? xaoTypeExprPWithEff(head(tail(p)), tpset, epset, true)
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Check whether a parameter name duplicates a prior non-`_` parameter (case-insensitively) and extend `seen`. */
export function xaoParamSeenAdd(p: unknown, seen: XaoStrSet): [boolean, XaoStrSet] {
  const ps = xaoParamSym(p);
  if ((ps === null)) {
    return cons(null, seen);
  } else {
    const low = stringDowncase(al_str(ps));
    if (al_equal(low, "_")) {
      return cons(true, seen);
    } else if (seen.has(low)) {
      return cons(null, seen);
    } else {
      return cons(true, mapPut(seen, low, true));
    }
  }
}

/** Tail-recursive parser for fixed parameters plus an optional trailing `&rest <param>` entry, rejecting duplicate parameter names. */
export function xaoParseParamsLoop(rem: unknown, allowRef: boolean, allowUniq: boolean, tpset: unknown, epset: unknown, seen: XaoStrSet, acc: unknown): unknown {
  if ((rem === null)) {
    return [true, reverse(acc), null];
  } else if ((!pairp(rem))) {
    return [null, null, null];
  } else {
    const p = head(rem);
    if (al_truthy(xaoRestKwP(p))) {
      if ((pairp(tail(rem)) &&
        (tail(tail(rem)) === null) &&
        al_truthy(xaoValidRestParamWithP(head(tail(rem)), allowRef, tpset, epset)) &&
        al_truthy(head(xaoParamSeenAdd(head(tail(rem)), seen))))) {
        return [true, reverse(acc), head(tail(rem))];
      } else {
        return [null, null, null];
      }
    } else {
      const ok = (
        al_truthy(allowUniq)
          ? xaoValidDefParamWithP(p, tpset, epset)
          : xaoValidTypedBinderWithP(p, epset)
      );
      if ((ok === null)) {
        return [null, null, null];
      } else {
        const sr = xaoParamSeenAdd(p, seen);
        if ((sr[0] === null)) {
          return [null, null, null];
        } else {
          return xaoParseParamsLoop(tail(rem), allowRef, allowUniq, tpset, epset, sr[1], cons(p, acc));
        }
      }
    }
  }
}

/** Parse and validate a function or lambda parameter list into `(values ok-p fixed-params rest-param)`, accepting trailing `&rest (xs (list T))`. */
export function xaoParseParamsWith(params: unknown, allowRef: boolean, allowUniq: boolean, tpset: unknown, epset: unknown): unknown {
  if ((!al_truthy(xaoProperListP(params)))) {
    return [null, null, null];
  } else {
    return xaoParseParamsLoop(params, allowRef, allowUniq, tpset, epset, new Map(), null);
  }
}

/** Parse and validate a parameter list with def-style options (refinements and top-level `!unique` allowed, trailing `&rest (xs (list T))` supported). */
export function xaoParseParams(params: unknown): unknown {
  return xaoParseParamsWith(params, true, true, null, null);
}

/** Validate a lambda parameter list under effect scope `epset`, accepting typed binders and optional trailing `&rest (xs (list T))`. */
export function xaoValidLambdaParamsWithP(params: unknown, epset: unknown): boolean {
  const [ok, _fps, _rp] = xaoParseParamsWith(params, null, null, null, epset);
  return ok;
}

/** Split a lambda form into (values valid-p params ret-prefix body) under effect scope `epset`, validating typed/rest params and optional -> RetType. */
export function xaoSplitLambdaPartsWith(expr: unknown, epset: unknown): unknown {
  if ((!(pairp(expr) &&
    al_truthy(xaoProperListP(expr)) &&
    (xaoProperListLen(expr) >= 3n) &&
    al_truthy(xaoProperListP(head(tail(expr)))) &&
    al_truthy(xaoValidLambdaParamsWithP(head(tail(expr)), epset))))) {
    return [null, null, null, null];
  } else {
    const params = head(tail(expr));
    const rest = tail(tail(expr));
    if ((pairp(rest) && symbolp(head(rest)) && al_equal(stringDowncase(al_str(head(rest))), "->"))) {
      if ((pairp(tail(rest)) &&
        pairp(tail(tail(rest))) &&
        al_truthy(xaoBinderTypeOkWithP(head(tail(rest)), epset)))) {
        return [true, params, [head(rest), head(tail(rest))], tail(tail(rest))];
      } else {
        return [null, null, null, null];
      }
    } else {
      return [true, params, null, rest];
    }
  }
}

/** Split a lambda form into (values valid-p params ret-prefix body) without enclosing effect params. */
export function xaoSplitLambdaParts(expr: unknown): unknown {
  return xaoSplitLambdaPartsWith(expr, null);
}

/** Return true if a lambda form has valid (non-unique) typed/bare params and optional -> RetType under `epset`. */
export function xaoValidLambdaFormWithP(expr: unknown, epset: unknown): boolean {
  const [ok, _ps, _rp, _body] = xaoSplitLambdaPartsWith(expr, epset);
  return ok;
}

/** Return true if a lambda form has valid (non-unique) typed/bare params and a valid optional -> RetType before a non-empty body. */
export function xaoValidLambdaFormP(expr: unknown): boolean {
  return xaoValidLambdaFormWithP(expr, null);
}

/** Push let/par-let binding RHS expressions with their enclosing shadow map onto the purity worklist. */
export function xaoPushBindValsSh(binds: unknown, sh: unknown, stk: unknown): unknown {
  if ((binds === null)) {
    return stk;
  } else {
    const b = head(binds);
    if ((pairp(b) && pairp(tail(b)))) {
      return xaoPushBindValsSh(tail(binds), sh, cons(cons(head(tail(b)), sh), stk));
    } else {
      return xaoPushBindValsSh(tail(binds), sh, stk);
    }
  }
}

/** Add all variable names bound by a let/par-let binding list to the shadow map. */
export function xaoExtendBindShadow(binds: unknown, sh: unknown): unknown {
  if ((binds === null)) {
    return sh;
  } else {
    const vs = xaoBindVarSym(head(binds));
    if ((vs === null)) {
      return xaoExtendBindShadow(tail(binds), sh);
    } else {
      return xaoExtendBindShadow(tail(binds), mapPut(sh, vs, true));
    }
  }
}

/** Push let* binding RHSes and body onto the purity worklist while incrementally updating shadowing. */
export function xaoPushLetstarSh(binds: unknown, sh: unknown, body: unknown, stk: unknown): unknown {
  if ((binds === null)) {
    return xaoPushExprsSh(body, sh, stk);
  } else {
    const b = head(binds);
    const vs = xaoBindVarSym(b);
    const stk1 = ((pairp(b) && pairp(tail(b))) ? cons(cons(head(tail(b)), sh), stk) : stk);
    const sh1 = ((vs === null) ? sh : mapPut(sh, vs, true));
    return xaoPushLetstarSh(tail(binds), sh1, body, stk1);
  }
}

/** Push a list of expressions paired with a shared shadow map onto the purity worklist. */
export function xaoPushExprsSh<A, B>(exprs: readonly A[], sh: B, stk: readonly [A, B][]): readonly [A, B][] {
  if ((exprs === null)) {
    return stk;
  } else {
    return xaoPushExprsSh(tail(exprs), sh, cons(cons(head(exprs), sh), stk));
  }
}

/** Push all subexpressions of cond clauses onto the purity worklist. */
export function xaoPushCondClausesSh(clauses: unknown, sh: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return stk;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)))) {
      return xaoPushCondClausesSh(tail(clauses), sh, xaoPushExprsSh(cl, sh, stk));
    } else {
      return xaoPushCondClausesSh(tail(clauses), sh, stk);
    }
  }
}

/** Push case branch body expressions (skipping literal match keys) onto the purity worklist. */
export function xaoPushCaseClausesSh(clauses: unknown, sh: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return stk;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl)))) {
      return xaoPushCaseClausesSh(tail(clauses), sh, xaoPushExprsSh(tail(cl), sh, stk));
    } else {
      return xaoPushCaseClausesSh(tail(clauses), sh, stk);
    }
  }
}

/** Return true if an expression is a non-zero integer literal (making / and mod safe from division by zero). */
export function xaoNonzeroIntLitP(x: unknown): unknown {
  return (numberp(x) && (al_bool((!f64p(x))) && al_bool((!(x === 0n)))));
}

/** Validate one let/let* /par-let binding pair `(var rhs)` or `((var T) rhs)` under type/effect scopes (allowing top-level `!unique`, rejecting `&rest` and invalid types). */
export function xaoValidLetBindWithP(b: unknown, tpset: unknown, epset: unknown): boolean {
  if ((!(pairp(b) && al_truthy(xaoListLenEq(b, 2n))))) {
    return null;
  } else {
    const lhs = head(b);
    if (((lhs === null) || (symbolp(lhs) && (!al_truthy(xaoRestKwP(lhs)))))) {
      return true;
    } else if ((pairp(lhs) &&
      al_truthy(xaoListLenEq(lhs, 2n)) &&
      ((head(lhs) === null) || (symbolp(head(lhs)) && (!al_truthy(xaoRestKwP(head(lhs)))))))) {
      return xaoTypeExprPWithEff(head(tail(lhs)), tpset, epset, true);
    } else {
      return null;
    }
  }
}

/** Verify that a let/let* /par-let binding list has valid binder shapes and valid type annotations under `tpset`/`epset`. */
export function xaoValidLetBindsWithP(binds: unknown, tpset: unknown, epset: unknown): boolean {
  if ((binds === null)) {
    return true;
  } else if ((!pairp(binds))) {
    return null;
  } else if (al_truthy(xaoValidLetBindWithP(head(binds), tpset, epset))) {
    return xaoValidLetBindsWithP(tail(binds), tpset, epset);
  } else {
    return null;
  }
}

/** Verify that a let/let* binding list consists solely of well-formed 2-element (var rhs) or ((var T) rhs) entries. */
export function xaoValidLetBindsP(binds: unknown): boolean {
  return xaoValidLetBindsWithP(binds, null, null);
}

/** Verify that every cond clause is a non-empty proper list. */
export function xaoValidCondClausesP(clauses: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)))) {
      return xaoValidCondClausesP(tail(clauses));
    } else {
      return null;
    }
  }
}

/** Verify that every case clause is a proper list with at least a key and body expression. */
export function xaoValidCaseClausesP(clauses: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl)))) {
      return xaoValidCaseClausesP(tail(clauses));
    } else {
      return null;
    }
  }
}

/** Split a match/recv-match clause into pattern, optional :when guard, and body expressions. */
export function xaoSplitMatchClause(cl: unknown): unknown {
  const pat = head(cl);
  const crest = tail(cl);
  if ((pairp(crest) &&
    symbolp(head(crest)) &&
    al_equal(stringDowncase(al_str(head(crest))), ":when") &&
    pairp(tail(crest)) &&
    pairp(tail(tail(crest))))) {
    return [pat, true, head(tail(crest)), tail(tail(crest)), head(crest)];
  } else {
    return [pat, null, null, crest, null];
  }
}

/** Verify that every match clause is well-formed, including any :when guard and body. */
export function xaoValidMatchClausesP(clauses: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl)))) {
      const crest = tail(cl);
      if ((pairp(crest) && symbolp(head(crest)) && al_equal(stringDowncase(al_str(head(crest))), ":when"))) {
        if ((pairp(tail(crest)) && pairp(tail(tail(crest))))) {
          return xaoValidMatchClausesP(tail(clauses));
        } else {
          return null;
        }
      } else {
        return xaoValidMatchClausesP(tail(clauses));
      }
    } else {
      return null;
    }
  }
}

/** Push match defaults (in outer scope), guards, and bodies onto the purity worklist with pattern-bound variables shadowed. */
export function xaoPushMatchClausesSh(clauses: unknown, sh: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return stk;
  } else {
    const cl = head(clauses);
    const [pat, hasG, guard, body, _wkw] = xaoSplitMatchClause(cl);
    const pvars = xaoCollectMatchPatVars(pat, null);
    const csh = xaoShadowAddSyms(pvars, sh);
    const stk0 = xaoT18PushPatDfltsSh(pat, sh, stk);
    const stk1 = xaoPushExprsSh(body, csh, stk0);
    const stk2 = (al_truthy(hasG) ? cons(cons(guard, csh), stk1) : stk1);
    return xaoPushMatchClausesSh(tail(clauses), sh, stk2);
  }
}

/** Iterative shadow-, impurity-, and type-context-aware classifier certifying expressions are non-effectful (totality is checked separately by xao-total-expr-ctx-p). */
export function xaoPureExprLoopCtx(stk: unknown, impureFns: unknown, tctx: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const item = head(stk);
    const expr = head(item);
    const sh = tail(item);
    const rem = tail(stk);
    if ((!pairp(expr))) {
      return xaoPureExprLoopCtx(rem, impureFns, tctx);
    } else {
      const hd = head(expr);
      if ((!symbolp(hd))) {
        return null;
      } else if (al_eq(hd, sym("quote"))) {
        return xaoPureExprLoopCtx(rem, impureFns, tctx);
      } else if (al_eq(hd, sym("lambda"))) {
        if (al_truthy(xaoValidLambdaFormWithP(expr, tctx))) {
          return xaoPureExprLoopCtx(rem, impureFns, tctx);
        } else {
          return null;
        }
      } else if ((al_eq(hd, sym("recv-match")) ||
        al_eq(hd, sym("module")) ||
        al_eq(hd, sym("import")) ||
        al_eq(hd, sym("future")) ||
        al_eq(hd, sym("->>")))) {
        return null;
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) && pairp(tail(expr)))) {
        const binds = head(tail(expr));
        const body = tail(tail(expr));
        if ((al_truthy(xaoProperListP(binds)) &&
          al_truthy(xaoProperListP(body)) &&
          al_truthy(xaoValidLetBindsWithP(binds, null, tctx)))) {
          const bsh = xaoExtendBindShadow(binds, sh);
          const stk1 = xaoPushExprsSh(body, bsh, rem);
          const stk2 = xaoPushBindValsSh(binds, sh, stk1);
          return xaoPureExprLoopCtx(stk2, impureFns, tctx);
        } else {
          return null;
        }
      } else if ((al_eq(hd, sym("let*")) && pairp(tail(expr)))) {
        const binds = head(tail(expr));
        const body = tail(tail(expr));
        if ((al_truthy(xaoProperListP(binds)) &&
          al_truthy(xaoProperListP(body)) &&
          al_truthy(xaoValidLetBindsWithP(binds, null, tctx)))) {
          return xaoPureExprLoopCtx(xaoPushLetstarSh(binds, sh, body, rem), impureFns, tctx);
        } else {
          return null;
        }
      } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
        pairp(tail(expr)) &&
        pairp(tail(tail(expr))))) {
        const vars = head(tail(expr));
        const rhs = nth(2n, expr);
        const body = tail(tail(tail(expr)));
        if ((al_truthy(xaoProperListP(vars)) &&
          al_truthy(xaoProperListP(body)) &&
          pairp(body) &&
          al_truthy(xaoValidTypedBindersWithP(vars, tctx)))) {
          const bsh = xaoShadowAddParams(vars, sh);
          const stk1 = xaoPushExprsSh(body, bsh, rem);
          return xaoPureExprLoopCtx(cons(cons(rhs, sh), stk1), impureFns, tctx);
        } else {
          return null;
        }
      } else if (al_eq(hd, sym("cond"))) {
        if ((al_truthy(xaoProperListP(tail(expr))) && al_truthy(xaoValidCondClausesP(tail(expr))))) {
          return xaoPureExprLoopCtx(xaoPushCondClausesSh(tail(expr), sh, rem), impureFns, tctx);
        } else {
          return null;
        }
      } else if ((al_eq(hd, sym("case")) && pairp(tail(expr)))) {
        if ((al_truthy(xaoProperListP(tail(tail(expr)))) &&
          al_truthy(xaoValidCaseClausesP(tail(tail(expr)))))) {
          const scrut = head(tail(expr));
          const stk1 = xaoPushCaseClausesSh(tail(tail(expr)), sh, rem);
          return xaoPureExprLoopCtx(cons(cons(scrut, sh), stk1), impureFns, tctx);
        } else {
          return null;
        }
      } else if ((al_eq(hd, sym("match")) && pairp(tail(expr)))) {
        if ((al_truthy(xaoProperListP(tail(tail(expr)))) &&
          al_truthy(xaoValidMatchClausesP(tail(tail(expr)))))) {
          const scrut = head(tail(expr));
          const stk1 = xaoPushMatchClausesSh(tail(tail(expr)), sh, rem);
          return xaoPureExprLoopCtx(cons(cons(scrut, sh), stk1), impureFns, tctx);
        } else {
          return null;
        }
      } else if ((al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some")))) {
        const r = xaoT18PushSomeSh(expr, sh, rem, tctx);
        if ((r === null)) {
          return null;
        } else {
          return xaoPureExprLoopCtx(tail(r), impureFns, tctx);
        }
      } else if ((al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match")))) {
        const r = xaoT18PushIfmatchSh(expr, sh, rem);
        if ((r === null)) {
          return null;
        } else {
          return xaoPureExprLoopCtx(tail(r), impureFns, tctx);
        }
      } else if ((al_eq(hd, sym("if")) ||
        al_eq(hd, sym("and")) ||
        al_eq(hd, sym("or")) ||
        al_eq(hd, sym("progn")) ||
        al_eq(hd, sym("with-arena")))) {
        if (al_truthy(xaoProperListP(tail(expr)))) {
          return xaoPureExprLoopCtx(xaoPushExprsSh(tail(expr), sh, rem), impureFns, tctx);
        } else {
          return null;
        }
      } else if ((sh.has(hd) || ((!(impureFns === null)) && impureFns.has(hd)))) {
        return null;
      } else if (((al_eq(hd, sym("/")) || al_eq(hd, sym("mod"))) &&
        al_truthy(xaoListLenEq(tail(expr), 2n)) &&
        al_truthy(xaoNonzeroIntLitP(nth(2n, expr))))) {
        return xaoPureExprLoopCtx(xaoPushExprsSh(tail(expr), sh, rem), impureFns, tctx);
      } else if (al_truthy(xaoPureOpP(hd))) {
        if (al_truthy(xaoProperListP(tail(expr)))) {
          return xaoPureExprLoopCtx(xaoPushExprsSh(tail(expr), sh, rem), impureFns, tctx);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Iterative shadow- and impurity-aware classifier certifying expressions are non-effectful without extra effect/alias context. */
export function xaoPureExprLoop(stk: unknown, impureFns: unknown): unknown {
  return xaoPureExprLoopCtx(stk, impureFns, null);
}

/** Check expression purity under a given lexical shadow map, impure-function set, and effect/alias context `tctx`. */
export function xaoPureExprShCtxP(expr: unknown, sh: unknown, impureFns: unknown, tctx: unknown): unknown {
  return xaoPureExprLoopCtx([cons(expr, sh)], impureFns, tctx);
}

/** Check expression purity under a given lexical shadow map and interprocedural impure-function set. */
export function xaoPureExprShP(expr: unknown, sh: unknown, impureFns: unknown): unknown {
  return xaoPureExprLoopCtx([cons(expr, sh)], impureFns, null);
}

/** Check expression purity with an empty shadow map and a given interprocedural impure-function set. */
export function xaoPureExprWithP(expr: unknown, impureFns: unknown): unknown {
  return xaoPureExprLoopCtx([cons(expr, new Map())], impureFns, null);
}

/** Check expression purity using only built-in pure operators and empty shadowing. */
export function xaoPureExprP(expr: unknown): unknown {
  return xaoPureExprLoopCtx([cons(expr, new Map())], null, null);
}

/** Return the module qualifier prefix up to and including the last `'/'` of a type key, or `""` when unqualified. */
// local
function xaoKeyModPrefix(k: string): string {
  const idx = xaoLastSlash(k, al_wrap((al_len(k) - 1n)));
  if ((idx < 0n)) {
    return "";
  } else {
    return al_sub(k, 0n, al_wrap((idx + 1n)));
  }
}

/** Map struct or ADT variant field specs to their declared type expressions, using `'any` for untyped fields. */
// local
function xaoExtractFieldTypes(fields: readonly unknown[], acc: unknown): readonly unknown[] {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const sp = head(fields);
    return xaoExtractFieldTypes(tail(fields), cons(
      (
        (pairp(sp) && al_truthy(xaoListLenEq(sp, 2n)) && symbolp(head(sp)))
          ? head(tail(sp))
          : sym("any")
      ),
      acc
    ));
  }
}

/** Insert one constructor record into the constructor index, marking conflicting duplicate keys `'ambiguous` so callers fail closed. */
// local
function xaoCtorsPut(ctors: unknown, key: string, info: unknown): unknown {
  if ((!ctors.has(key))) {
    return mapPut(ctors, key, info);
  } else {
    const prev = (ctors.get(key) ?? null);
    if (((!(al_eq(prev, sym("ambiguous")))) && al_equal(prev, info))) {
      return ctors;
    } else {
      return mapPut(ctors, key, sym("ambiguous"));
    }
  }
}

/** Index every variant of a `(data ...)` declaration under `pfx` as `#(tname tparams field-types def-al nil)`. */
// local
function xaoCtorsAddVariants(vs: readonly unknown[], pfx: string, tname: string, tparams: unknown, defAl: unknown, ctors: unknown): unknown {
  if ((vs === null)) {
    return ctors;
  } else {
    const v = head(vs);
    if (al_truthy(xaoNonNilSymP(v))) {
      const k = (pfx + stringDowncase(al_str(v)));
      return xaoCtorsAddVariants(tail(vs), pfx, tname, tparams, defAl, xaoCtorsPut(ctors, k, [tname, tparams, null, defAl, null]));
    } else if ((pairp(v) && al_truthy(xaoProperListP(v)) && al_truthy(xaoNonNilSymP(head(v))))) {
      const k = (pfx + stringDowncase(al_str(head(v))));
      const ftys = xaoExtractFieldTypes(tail(v), null);
      return xaoCtorsAddVariants(tail(vs), pfx, tname, tparams, defAl, xaoCtorsPut(ctors, k, [tname, tparams, ftys, defAl, null]));
    } else {
      return xaoCtorsAddVariants(tail(vs), pfx, tname, tparams, defAl, ctors);
    }
  }
}

/** Index one `'nominal` struct or ADT entry from `aliases` into the match constructor table. */
// local
function xaoCtorsAddEntry(k: string, ent: unknown, aliases: unknown, ctors: unknown): unknown {
  if ((!(vecp(ent) && (al_len(ent) >= 4n) && al_eq(al_at(ent, 0n), sym("nominal"))))) {
    return ctors;
  } else {
    const tparams = al_at(ent, 1n);
    const raw = al_at(ent, 2n);
    const kind = al_at(ent, 3n);
    const defAl = (((al_len(ent) > 4n) && (!(al_at(ent, 4n) === null))) ? al_at(ent, 4n) : aliases);
    if (al_eq(kind, sym("newtype"))) {
      return ctors;
    } else if (al_eq(kind, sym("struct"))) {
      const psets = xaoSplitParamSetsLoop(tparams, new Map(), new Map());
      const fields = xaoExtractStructFieldsWithAliases(raw, head(psets), defAl);
      const ftys = xaoExtractFieldTypes(fields, null);
      return xaoCtorsPut(ctors, k, [k, tparams, ftys, defAl, true]);
    } else {
      return xaoCtorsAddVariants(raw, xaoKeyModPrefix(k), k, tparams, defAl, ctors);
    }
  }
}

/** Fold over `aliases` keys to populate the ADT variant and struct constructor index for match-binder typing. */
// local
function xaoBuildCtorsLoop(ks: readonly unknown[], aliases: unknown, ctors: unknown): unknown {
  if ((ks === null)) {
    return ctors;
  } else {
    const k = head(ks);
    return xaoBuildCtorsLoop(tail(ks), aliases, (stringp(k) ? xaoCtorsAddEntry(k, (aliases.get(k) ?? null), aliases, ctors) : ctors));
  }
}

/** Build the constructor index mapping lowercased variant/struct names (plain and module-qualified) to field-type records. */
export function xaoBuildCtorsFromAliases(aliases: unknown): unknown {
  if ((aliases === null)) {
    return new Map();
  } else {
    return xaoBuildCtorsLoop(mapKeys(aliases), aliases, new Map());
  }
}

/** Recognize the `#(tdecls aliases mod-tdecls taints [ctors])` type-declaration bundle. */
// local
function xaoTdeclsBundleP(env: unknown): boolean {
  return (vecp(env) && (al_bool((al_len(env) >= 4n)) && al_eq(al_at(env, 0n), sym("tdecls"))));
}

/** Unwrap the active type-declaration map from either a bare map or a type-declaration bundle. */
// local
function xaoEnvAl(env: unknown): unknown {
  if (al_truthy(xaoTdeclsBundleP(env))) {
    return al_at(env, 1n);
  } else {
    return env;
  }
}

/** Unwrap the module type-declaration table from a type-declaration bundle, or nil. */
// local
function xaoEnvMt(env: unknown): unknown {
  if (al_truthy(xaoTdeclsBundleP(env))) {
    return al_at(env, 2n);
  } else {
    return null;
  }
}

/**
 * Unwrap the declared `int`/`num` taint map (callee return types and struct/ADT field types) from a
 * type-declaration bundle, or an empty map when the environment carries none.
 */
// local
function xaoEnvTaints(env: unknown): unknown {
  if (al_truthy(xaoTdeclsBundleP(env))) {
    return al_at(env, 3n);
  } else {
    return new Map();
  }
}

/** Unwrap the precomputed ADT/struct constructor index from a type-declaration bundle, or nil if absent. */
// local
function xaoEnvCtors(env: unknown): unknown {
  if ((al_truthy(xaoTdeclsBundleP(env)) && (al_len(env) >= 5n))) {
    return al_at(env, 4n);
  } else {
    return null;
  }
}

/** Pack a type-declaration map, module type-declaration table, declared-taint map and constructor index into one opaque bundle. */
// local
function xaoPackTdecls(al: unknown, mt: unknown, taints: unknown): unknown {
  return [sym("tdecls"), al, mt, taints, xaoBuildCtorsFromAliases(al)];
}

/** Inter-procedural impurity fixpoint across top-level def/defun forms with `(type ...)` alias scope `aliases`. */
export function xaoScanDefunsImpurePassModA(forms: readonly unknown[], modPfx: unknown, imp: XaoSymSet, chg: boolean, aliases: unknown): [boolean, XaoSymSet] {
  if ((forms === null)) {
    return cons(chg, imp);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      (xaoProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const mpfx = stringDowncase(al_str(head(tail(f))));
      const mar = xaoCollectAndValidateAliasesWith(tail(tail(f)), xaoEnvAl(aliases), xaoEnvMt(aliases));
      const mal = (
        al_truthy(al_at(mar, 0n))
          ? xaoPackTdecls(al_at(mar, 1n), al_at(mar, 2n), xaoEnvTaints(aliases))
          : aliases
      );
      const sub = xaoScanDefunsImpurePassModA(tail(tail(f)), mpfx, imp, chg, mal);
      return xaoScanDefunsImpurePassModA(tail(forms), modPfx, sub[1], (al_truthy(chg) ? chg : sub[0]), aliases);
    } else if ((pairp(f) &&
      al_truthy(xaoDefunHeadP(head(f))) &&
      (xaoProperListLen(f) >= 4n) &&
      al_truthy(xaoFnHdrValidP(head(tail(f)))))) {
      const fhdr = head(tail(f));
      const fname = xaoFnHdrName(fhdr);
      const eparams = xaoFnHdrEparams(fhdr);
      const epset = xaoEparamsSet(eparams, new Map());
      const tpset = xaoTparamsSet(xaoFnHdrTparams(fhdr), new Map());
      const tctx = xaoMakeTctxFull(epset, xaoEnvAl(aliases), tpset);
      const qsym = ((modPfx === null) ? fname : stringToSymbol((modPfx + "/" + stringDowncase(al_str(fname)))));
      const params = nth(2n, f);
      if ((imp.has(fname) && imp.has(qsym))) {
        return xaoScanDefunsImpurePassModA(tail(forms), modPfx, imp, chg, aliases);
      } else {
        const [pre, body] = xaoSplitDefPartsWith(tail(tail(tail(f))), epset);
        const pok = (() => {
          const [ok, _fps, _rp] = xaoParseParamsWith(params, true, true, tpset, tctx);
          return ok;
        })();
        const sh = (al_truthy(pok) ? xaoShadowAddParams(params, new Map()) : new Map());
        const hasEff = ((!(eparams === null)) ? true : xaoPrefixHasCapP(pre, epset));
        if ((al_truthy(pok) &&
          (hasEff === null) &&
          al_truthy(xaoPureExprLoopCtx(xaoPushExprsSh(body, sh, null), imp, tctx)))) {
          return xaoScanDefunsImpurePassModA(tail(forms), modPfx, imp, chg, aliases);
        } else {
          return xaoScanDefunsImpurePassModA(tail(forms), modPfx, mapPut(mapPut(imp, fname, true), qsym, true), true, aliases);
        }
      }
    } else {
      return xaoScanDefunsImpurePassModA(tail(forms), modPfx, imp, chg, aliases);
    }
  }
}

/** Inter-procedural impurity fixpoint across top-level def/defun forms without pre-collected aliases. */
export function xaoScanDefunsImpurePassMod(forms: readonly unknown[], modPfx: unknown, imp: XaoSymSet, chg: boolean): [boolean, XaoSymSet] {
  return xaoScanDefunsImpurePassModA(forms, modPfx, imp, chg, null);
}

/** Run one top-level pass marking functions with impure bodies in the interprocedural impurity map. */
export function xaoScanDefunsImpurePassA(forms: readonly unknown[], imp: XaoSymSet, chg: boolean, aliases: unknown): [boolean, XaoSymSet] {
  return xaoScanDefunsImpurePassModA(forms, null, imp, chg, aliases);
}

/** Run one top-level pass marking functions with impure bodies without alias context. */
export function xaoScanDefunsImpurePass(forms: readonly unknown[], imp: XaoSymSet, chg: boolean): [boolean, XaoSymSet] {
  return xaoScanDefunsImpurePassModA(forms, null, imp, chg, null);
}

/** Iterate the interprocedural impurity scan until fixed point or pass cap with alias context `aliases`. */
export function xaoFindImpureDefunsLoopA(forms: readonly unknown[], imp: XaoSymSet, lim: bigint, aliases: unknown): XaoSymSet {
  if ((lim <= 0n)) {
    return imp;
  } else {
    const res = xaoScanDefunsImpurePassA(forms, imp, null, aliases);
    if ((res[0] === null)) {
      return res[1];
    } else {
      return xaoFindImpureDefunsLoopA(forms, res[1], al_wrap((lim - 1n)), aliases);
    }
  }
}

/** Compute the set of top-level and module-qualified functions that may have side effects under `aliases`. */
export function xaoFindImpureDefunsWith(forms: readonly unknown[], aliases: unknown): XaoSymSet {
  return xaoFindImpureDefunsLoopA(forms, new Map(), 16n, aliases);
}

/** Compute the set of top-level and module-qualified functions that may have side effects (auto-collecting top-level aliases). */
export function xaoFindImpureDefuns(forms: readonly unknown[]): XaoSymSet {
  const ar = xaoCollectAndValidateAliases(forms, new Map());
  return xaoFindImpureDefunsLoopA(forms, new Map(), 16n, (al_truthy(head(ar)) ? tail(ar) : null));
}

