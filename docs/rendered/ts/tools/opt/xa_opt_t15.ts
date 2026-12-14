// [Alien pure view (ts) | 82 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Wave-T15 reserves every declared name that starts with a space: Alien `|...|` symbols can begin with one, and the
 * checker's record encoding uses space-led names, so no user declaration may ever spell one.
 */
export function xaoT15SpaceNameP(s: string): boolean {
  return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 32n)));
}

/** Keyword symbols (`:where`, `:type`, `:opt`, `:host`) are never type parameters, trait names or type names. */
export function xaoT15KwSymP(x: unknown): boolean {
  return (
    al_truthy(xaoNonNilSymP(x))
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 58n)));
      })()
      : null
  );
}

/** Case-folded name test used for the reserved Wave-T15 heads and keywords. */
// local
function xaoT15SymIsP(x: unknown, name: string): boolean {
  return (al_truthy(xaoNonNilSymP(x)) ? al_equal(stringDowncase(al_str(x)), name) : null);
}

/** Recognize the `record` / `!record` type heads of a structural record type. */
export function xaoT15RecHeadP(x: unknown): boolean {
  return al_or(xaoT15SymIsP(x, "record"), () => xaoT15SymIsP(x, "!record"));
}

/**
 * Shared Wave-T15 parameterized-impl rule (design 2.2): `(impl X Y ...)` is parameterized iff Y is a proper list whose
 * head is a symbol that is neither a def-family head nor a keyword, so `(impl (Seq str) (:type Elem i64) ...)` and
 * `(impl (T i64) (def- ...))` stay concrete while `(impl (a) (Seq (list a)) ...)` is parameterized.
 */
export function xaoT15PimplShapeP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_truthy(xaoProperListP(f))
          ? (
            (xaoProperListLen(f) >= 3n)
              ? (() => {
                const y = nth(2n, f);
                return (
                  pairp(y)
                    ? (
                      al_truthy(xaoProperListP(y))
                        ? (
                          al_truthy(xaoNonNilSymP(head(y)))
                            ? (al_bool((!al_truthy(xaoDefunHeadP(head(y))))) && al_bool((!al_truthy(xaoT15KwSymP(head(y))))))
                            : null
                        )
                        : null
                    )
                    : null
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** A trait, impl-variable or type-parameter symbol: a trait name that is also not a keyword. */
export function xaoT15TvarP(x: unknown): boolean {
  return (al_truthy(xaoTraitNameP(x)) ? al_bool((!al_truthy(xaoT15KwSymP(x)))) : null);
}

/** Validate a list of distinct type variables, at least `min` long. */
// local
function xaoT15TvarsOkP(xs: unknown, seen: XaoStrSet, n: bigint, min_2: bigint): boolean {
  if ((xs === null)) {
    return al_bool((n >= min_2));
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!al_truthy(xaoT15TvarP(head(xs))))) {
    return null;
  } else {
    const low = stringDowncase(al_str(head(xs)));
    if (seen.has(low)) {
      return null;
    } else {
      return xaoT15TvarsOkP(tail(xs), mapPut(seen, low, true), al_wrap((n + 1n)), min_2);
    }
  }
}

/** An impl target position: a non-keyword, non-space-led type name or a symbol-headed type application. */
// local
function xaoT15ImplTargetOkP(ty: unknown): boolean {
  if (al_truthy(xaoNonNilSymP(ty))) {
    return (al_bool((!al_truthy(xaoT15KwSymP(ty)))) && al_bool((!al_truthy(xaoT15SpaceNameP(al_str(ty))))));
  } else {
    return (
      al_truthy(xaoImplTypeExprOkP(ty))
        ? (
          al_truthy(xaoT15ImplTargetOkP(head(ty)))
            ? al_bool((!al_truthy(xaoT15RecHeadP(head(ty)))))
            : null
        )
        : null
    );
  }
}

/** Validate every impl target position of an N-ary `(Trait T1 ... Tn)` head. */
// local
function xaoT15ImplTargetsOkP(ts: unknown, n: bigint): boolean {
  if ((ts === null)) {
    return al_bool((n >= 1n));
  } else if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xaoT18bEffArgP(head(ts)))) {
    return ((n >= 1n) ? xaoT18bEffTailP(ts) : null);
  } else if (al_truthy(xaoT15ImplTargetOkP(head(ts)))) {
    return xaoT15ImplTargetsOkP(tail(ts), al_wrap((n + 1n)));
  } else {
    return null;
  }
}

/** An N-ary impl head `(Trait T1 ... Tn)` with N >= 1 well-formed target positions. */
export function xaoT15ImplHeadOkP(h: unknown): boolean {
  return (
    pairp(h)
      ? (
        al_truthy(xaoProperListP(h))
          ? (al_truthy(xaoT15TvarP(head(h))) ? xaoT15ImplTargetsOkP(tail(h), 0n) : null)
          : null
      )
      : null
  );
}

/** Validate a parameterized impl's variable declarations: bare `a` or `(a Trait ...)`, pairwise distinct, at least one. */
// local
function xaoT15PimplDeclsOkP(ds: unknown, seen: XaoStrSet, n: bigint): boolean {
  if ((ds === null)) {
    return al_bool((n > 0n));
  } else if ((!pairp(ds))) {
    return null;
  } else {
    const d = head(ds);
    const v = (pairp(d) ? head(d) : d);
    if (((!al_truthy(xaoT15TvarP(v))) ||
      (pairp(d) && (!al_truthy(xaoFnHdrConstraintP(d)))) ||
      seen.has(stringDowncase(al_str(v))))) {
      return null;
    } else {
      return xaoT15PimplDeclsOkP(tail(ds), mapPut(seen, stringDowncase(al_str(v)), true), al_wrap((n + 1n)));
    }
  }
}

/** Wave-T15 parameterized impl `(impl (tpdecl ...) (Trait P1 ... Pn) member ...)`. */
export function xaoT15PimplFormP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            al_truthy(xaoT15PimplShapeP(f))
              ? (
                al_truthy(al_or(
                  xaoT15PimplDeclsOkP(head(tail(f)), new Map(), 0n),
                  () => xaoFnHdrValidP(cons(sym("impl"), head(tail(f))))
                ))
                  ? xaoT15ImplHeadOkP(nth(2n, f))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Wave-T15 concrete impl `(impl (Trait T1 ... Tn) member ...)`, N >= 1, never the parameterized shape. */
export function xaoT15CimplFormP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            al_truthy(xaoProperListP(f))
              ? (
                (xaoProperListLen(f) >= 2n)
                  ? ((!al_truthy(xaoT15PimplShapeP(f))) ? xaoT15ImplHeadOkP(head(tail(f))) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** One `(:type Name Bound ...)` associated type declaration of a trait body, with a non-reserved member name. */
export function xaoT15AssocDeclP(m: unknown): boolean {
  return (
    pairp(m)
      ? (
        al_truthy(xaoProperListP(m))
          ? (
            al_truthy(xaoT15SymIsP(head(m), ":type"))
              ? (
                pairp(tail(m))
                  ? (
                    al_truthy(xaoT15TvarP(head(tail(m))))
                      ? xaoT15TvarsOkP(tail(tail(m)), new Map(), 0n, 0n)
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
 * Every keyword-headed trait body entry must be a well-formed associated type declaration; `:super` options and
 * method specs are left to the existing member walkers.
 */
// local
function xaoT15TraitBodyOkP(ms: unknown): boolean {
  if ((ms === null)) {
    return true;
  } else if ((!pairp(ms))) {
    return null;
  } else if (al_truthy(xaoTraitSuperKwP(head(ms)))) {
    return xaoT15TraitBodyOkP((pairp(tail(ms)) ? tail(tail(ms)) : null));
  } else if ((pairp(head(ms)) && al_truthy(xaoT15KwSymP(head(head(ms)))))) {
    return (al_truthy(xaoT15AssocDeclP(head(ms))) ? xaoT15TraitBodyOkP(tail(ms)) : null);
  } else {
    return xaoT15TraitBodyOkP(tail(ms));
  }
}

/** Wave-T15 trait declaration `(trait (Name tp1 ... tpN) entry ...)`, N >= 1 distinct type parameters. */
export function xaoT15TraitFormP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("trait"))
          ? (
            al_truthy(xaoProperListP(f))
              ? (
                (xaoProperListLen(f) >= 2n)
                  ? (
                    pairp(head(tail(f)))
                      ? (
                        al_truthy(xaoProperListP(head(tail(f))))
                          ? (
                            al_truthy(xaoT15TvarP(head(head(tail(f)))))
                              ? (
                                al_truthy(xaoT18bTraitParamsOkP(tail(head(tail(f))), new Map(), null))
                                  ? xaoT15TraitBodyOkP(tail(tail(f)))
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

/** Header entries before `:where` (the type, constrained and effect parameters). */
export function xaoT15HdrPre(xs: readonly unknown[]): readonly unknown[] {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaoT15SymIsP(head(xs), ":where"))) {
    return null;
  } else {
    return cons(head(xs), xaoT15HdrPre(tail(xs)));
  }
}

/** Header entries after `:where`, or nil when the header has no `:where` tail. */
export function xaoT15HdrWhere(xs: readonly unknown[]): readonly unknown[] {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaoT15SymIsP(head(xs), ":where"))) {
    if (pairp(tail(xs))) {
      return tail(xs);
    } else {
      return [sym(":where")];
    }
  } else {
    return xaoT15HdrWhere(tail(xs));
  }
}

/** True when a header tail contains a `:where` marker. */
export function xaoT15HdrHasWhereP(xs: readonly unknown[]): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaoT15SymIsP(head(xs), ":where"))) {
    return true;
  } else {
    return xaoT15HdrHasWhereP(tail(xs));
  }
}

/** A type argument of a `:where` constraint: a non-keyword, non-space-led symbol or a symbol-headed type form. */
// local
function xaoT15CtypeOkP(ty: unknown): boolean {
  if (al_truthy(xaoNonNilSymP(ty))) {
    return (al_bool((!al_truthy(xaoT15KwSymP(ty)))) && al_bool((!al_truthy(xaoT15SpaceNameP(al_str(ty))))));
  } else if ((pairp(ty) && al_truthy(xaoProperListP(ty)) && al_truthy(xaoNonNilSymP(head(ty))))) {
    return al_bool((!al_truthy(xaoT15KwSymP(head(ty)))));
  } else {
    return null;
  }
}

/** Validate every argument of a constraint. */
// local
function xaoT15CtypesOkP(ts: unknown, n: bigint): boolean {
  if ((ts === null)) {
    return al_bool((n >= 1n));
  } else if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xaoT15CtypeOkP(head(ts)))) {
    return xaoT15CtypesOkP(tail(ts), al_wrap((n + 1n)));
  } else {
    return null;
  }
}

/** Trait or associated type name of a constraint head: a plain name or a module-qualified `M/Name` (design 2.8). */
// local
function xaoT15CheadP(x: unknown): boolean {
  return (
    al_truthy(xaoNonNilSymP(x))
      ? (
        (!(al_eq(x, true)))
          ? (() => {
            const s = al_str(x);
            return (
              al_bool((al_len(s) > 0n)) &&
              (
                al_bool((!(al_at(s, 0n) === 32n))) &&
                (al_bool((!(al_at(s, 0n) === 58n))) && al_bool((!(al_at(s, 0n) === 33n))))
              )
            );
          })()
          : null
      )
      : null
  );
}

/** One `:where` constraint: `(Trait T1 ... Tn)` or an equality `(= (Assoc T ...) T)`. */
export function xaoT15ConstraintOkP(c: unknown): boolean {
  return (
    pairp(c)
      ? (
        al_truthy(xaoProperListP(c))
          ? (
            al_truthy(xaoT15SymIsP(head(c), "="))
              ? (
                al_truthy(xaoListLenEq(c, 3n))
                  ? (
                    pairp(head(tail(c)))
                      ? (
                        al_truthy(xaoProperListP(head(tail(c))))
                          ? (
                            al_truthy(xaoT15CheadP(head(head(tail(c)))))
                              ? (al_truthy(xaoT15CtypesOkP(tail(head(tail(c))), 0n)) ? xaoT15CtypeOkP(nth(2n, c)) : null)
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : (al_truthy(xaoT15CheadP(head(c))) ? xaoT18bTraitArgsOkP(tail(c), xaoT15CtypeOkP, null) : null)
          )
          : null
      )
      : null
  );
}

/** Validate a non-empty `:where` tail (an empty one, or any non-constraint entry, is rejected). */
// local
function xaoT15ConstraintsOkP(cs: unknown, n: bigint): boolean {
  if ((cs === null)) {
    return al_bool((n > 0n));
  } else if ((!pairp(cs))) {
    return null;
  } else if (al_truthy(xaoT15ConstraintOkP(head(cs)))) {
    return xaoT15ConstraintsOkP(tail(cs), al_wrap((n + 1n)));
  } else {
    return null;
  }
}

/**
 * Validate the `:where` part of a header tail: absent, or present with at least one constraint and at least one
 * header type parameter before it.
 */
export function xaoT15HdrWhereOkP(xs: readonly unknown[]): boolean {
  if ((!al_truthy(xaoT15HdrHasWhereP(xs)))) {
    return true;
  } else {
    return (pairp(xaoT15HdrPre(xs)) ? xaoT15ConstraintsOkP(xaoT15HdrWhere(xs), 0n) : null);
  }
}

/** Most record types one annotation may nest before it is rejected (design 4.1). */
export function xaoT15MaxRecDepth(): unknown {
  return 16n;
}

/** Record nesting depth of a type form, counted through every subform and capped one past the limit. */
export function xaoT15RecDepth(ty: unknown, d: bigint): bigint {
  if ((d > xaoT15MaxRecDepth())) {
    return d;
  } else if ((!pairp(ty))) {
    return d;
  } else {
    const d1 = (al_truthy(xaoT15RecHeadP(head(ty))) ? al_wrap((d + 1n)) : d);
    return xaoT15RecDepthList(tail(ty), d1, d1);
  }
}

/** Maximum nesting depth over a list of subforms. */
// local
function xaoT15RecDepthList(xs: unknown, d: bigint, best: bigint): bigint {
  if ((!pairp(xs))) {
    return best;
  } else {
    const dx = xaoT15RecDepth(head(xs), d);
    return xaoT15RecDepthList(tail(xs), d, ((dx > best) ? dx : best));
  }
}

/** A record key: a keyword symbol with at least one byte after the colon. */
export function xaoT15RecKeyP(k: unknown): boolean {
  return (
    al_truthy(xaoT15KwSymP(k))
      ? (al_bool((al_len(al_str(k)) > 1n)) && al_bool((!(al_truthy(xaoT15SymIsP(k, ":opt"))))))
      : null
  );
}

/**
 * Split and validate the entries of `(record field ... [&open [r]])` into the list of field types, or `'bad`.
 * Keys are distinct after case folding, `&open` comes last with at most one row variable, which must be a header
 * type parameter in `tpset`.
 */
export function xaoT15RecFieldTypes(fs: readonly unknown[], seen: XaoStrSet, tpset: unknown, acc: readonly unknown[]): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if ((!pairp(fs))) {
    return sym("bad");
  } else if (al_truthy(xaoT15SymIsP(head(fs), "&open"))) {
    if ((tail(fs) === null)) {
      return reverse(acc);
    } else if ((pairp(tail(fs)) &&
      (tail(tail(fs)) === null) &&
      al_truthy(xaoT15TvarP(head(tail(fs)))) &&
      (!(tpset === null)) &&
      tpset.has(stringDowncase(al_str(head(tail(fs))))))) {
      return reverse(acc);
    } else {
      return sym("bad");
    }
  } else {
    const f = head(fs);
    const okShape = (
      pairp(f)
        ? (
          al_truthy(xaoProperListP(f))
            ? (
              al_truthy(xaoT15RecKeyP(head(f)))
                ? al_or(
                  (al_truthy(xaoListLenEq(f, 2n)) ? al_bool((!al_truthy(xaoT15KwSymP(head(tail(f)))))) : null),
                  () => (
                    al_truthy(xaoListLenEq(f, 3n))
                      ? (
                        al_truthy(xaoT15SymIsP(head(tail(f)), ":opt"))
                          ? al_bool((!(al_truthy(xaoT15KwSymP(nth(2n, f))))))
                          : null
                      )
                      : null
                  )
                )
                : null
            )
            : null
        )
        : null
    );
    const low = (al_truthy(okShape) ? stringDowncase(al_str(head(f))) : "");
    if (((!al_truthy(okShape)) || seen.has(low))) {
      return sym("bad");
    } else {
      return xaoT15RecFieldTypes(tail(fs), mapPut(seen, low, true), tpset, cons((al_truthy(xaoListLenEq(f, 2n)) ? head(tail(f)) : nth(2n, f)), acc));
    }
  }
}

/**
 * Validate a record application for xao-type-expr-app-step: returns the field types to push (possibly nil) or
 * `'bad`. `!record` is a top-level-only uniqueness form, exactly like `!map`.
 */
export function xaoT15RecAppFields(expr: unknown, intarg: unknown, tpset: unknown): unknown {
  if ((al_truthy(xaoT15SymIsP(head(expr), "!record")) && (!(intarg === null)))) {
    return sym("bad");
  } else if ((xaoT15RecDepth(expr, 0n) > xaoT15MaxRecDepth())) {
    return sym("bad");
  } else {
    return xaoT15RecFieldTypes(tail(expr), new Map(), tpset, null);
  }
}

/** Most type nodes one taint scan visits before it gives up and taints (fail closed). */
// local
function xaoT15TaintBudget(): unknown {
  return 4096n;
}

/**
 * The alias-map key under which a declared associated type name is registered for taint purposes. Space-led keys
 * can never collide with a declared type (those names are rejected).
 */
export function xaoT15AssocKey(s: string): string {
  return (" assoc:" + s);
}

/** Last `/`-separated segment of a lowercased name, so `m/elem` and an import alias `q/elem` resolve like `elem`. */
// local
function xaoT15NameTail(s: string, i: bigint, start: bigint): string {
  if ((i >= al_len(s))) {
    return al_sub(s, start, al_len(s));
  } else if ((al_at(s, i) === 47n)) {
    return xaoT15NameTail(s, al_wrap((i + 1n)), al_wrap((i + 1n)));
  } else {
    return xaoT15NameTail(s, al_wrap((i + 1n)), start);
  }
}

/** True when a type head or bare type name is a declared associated type, so the type is a projection. */
export function xaoT15AssocNameP(x: unknown, aliases: unknown): boolean {
  return (
    al_truthy(xaoNonNilSymP(x))
      ? (
        (!(aliases === null))
          ? (() => {
            const s = stringDowncase(al_str(x));
            return (
              al_bool(aliases.has(xaoT15AssocKey(s))) ||
              al_bool(aliases.has(xaoT15AssocKey(xaoT15NameTail(s, 0n, 0n))))
            );
          })()
          : null
      )
      : null
  );
}

/**
 * Explicit-stack scan over `(type . alias-scope)` pairs. Mode `'taint`: does a type mention `int`/`num` or an
 * associated type (anywhere, so `(? (Elem c))` and `(list Elem)` count)? Mode `'rec`: does it reach a structural
 * record? Mode `'assoc`: does it mention an associated type anywhere? Aliases are followed in their defining module's scope and struct/data definitions through their field
 * specs (so a generic `(Box num)` whose field is `(record (:v a))` is seen). Exhausting the budget answers t, so a
 * pathological annotation can only block rewrites.
 */
// local
function xaoT15Scan(stk: readonly unknown[], mode: string, visiting: XaoStrSet, budget: bigint): boolean {
  if ((stk === null)) {
    return null;
  } else if ((budget <= 0n)) {
    return true;
  } else {
    const e = head(head(stk));
    const al = tail(head(stk));
    const rem = tail(stk);
    if (pairp(e)) {
      if ((al_eq(mode, sym("rec")) && al_truthy(xaoT15RecHeadP(head(e))))) {
        return true;
      } else if ((al_truthy(member(mode, [sym("taint"), sym("assoc")])) &&
        al_truthy(xaoT15AssocNameP(head(e), al)))) {
        return true;
      } else {
        return xaoT15Scan(cons(cons(head(e), al), cons(cons(tail(e), al), rem)), mode, visiting, al_wrap((budget - 1n)));
      }
    } else if (al_truthy(xaoNonNilSymP(e))) {
      const s = stringDowncase(al_str(e));
      if ((al_eq(mode, sym("taint")) &&
        (al_equal(s, "int") || al_equal(s, "integer") || al_equal(s, "num") || al_equal(s, "number")))) {
        return true;
      } else if ((al_truthy(member(mode, [sym("taint"), sym("assoc")])) && al_truthy(xaoT15AssocNameP(e, al)))) {
        return true;
      } else if (((!(al === null)) && al.has(s) && (!visiting.has(s)))) {
        const entry = (al.get(s) ?? null);
        const eal = (
          ((al_len(entry) > 3n) &&
            vecp(entry) &&
            (!(symbolp(al_at(entry, 3n)))) &&
            (!(al_at(entry, 3n) === null)))
            ? al_at(entry, 3n)
            : al
        );
        return xaoT15Scan(cons(cons(al_at(entry, 2n), eal), rem), mode, mapPut(visiting, s, true), al_wrap((budget - 1n)));
      } else {
        return xaoT15Scan(rem, mode, visiting, al_wrap((budget - 1n)));
      }
    } else {
      return xaoT15Scan(rem, mode, visiting, al_wrap((budget - 1n)));
    }
  }
}

/** Taint scan of a list of types under one alias map (see xao-t15-scan). */
// local
function xaoT15TaintScan(tys: readonly unknown[], aliases: unknown, visiting: XaoStrSet, budget: bigint): boolean {
  return xaoT15Scan(xaoT15Scoped(tys, aliases, null), sym("taint"), visiting, budget);
}

/** Record-reachability scan of a list of types under one alias map (see xao-t15-scan). */
// local
function xaoT15HasRecScan(tys: readonly unknown[], aliases: unknown, visiting: XaoStrSet, budget: bigint): boolean {
  return xaoT15Scan(xaoT15Scoped(tys, aliases, null), sym("rec"), visiting, budget);
}

/** Pair every type with an alias scope. */
// local
function xaoT15Scoped(tys: unknown, al: unknown, acc: unknown): unknown {
  if ((!pairp(tys))) {
    return reverse(acc);
  } else {
    return xaoT15Scoped(tail(tys), al, cons(cons(head(tys), al), acc));
  }
}

/**
 * Collect the bound types of a generic alias substitution, so a record body reached through `(Box int)` also sees
 * the `int` bound to its parameter.
 */
// local
function xaoT15SubstVals(subst: unknown): readonly unknown[] {
  if (((subst === null) || (!mapp(subst)))) {
    return null;
  } else {
    return xaoT15SubstValsLoop(mapKeys(subst), subst, null);
  }
}

/** Loop of xao-t15-subst-vals. */
// local
function xaoT15SubstValsLoop(ks: unknown, subst: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaoT15SubstValsLoop(tail(ks), subst, cons((subst.get(head(ks)) ?? null), acc));
  }
}

/**
 * Wave-T15 kind of a declared annotation: `'num` when it is an associated type projection (or a bare associated type
 * name) or when it reaches a record whose fields may hold an `int`/`num`, else nil. Field reads (`get` of a record)
 * carry no type of their own in the optimizer, so the whole binder fails closed instead.
 */
export function xaoT15DeclKind(ty: unknown, subst: unknown, aliases: unknown): unknown {
  if (al_truthy(xaoT15AssocNameP((pairp(ty) ? head(ty) : ty), aliases))) {
    return sym("num");
  } else if (al_truthy(xaoT15Scan([cons(ty, aliases)], sym("assoc"), new Map(), xaoT15TaintBudget()))) {
    return sym("num");
  } else if ((!(al_truthy(xaoT15HasRecScan([ty], aliases, new Map(), xaoT15TaintBudget()))))) {
    return null;
  } else if (al_truthy(xaoT15TaintScan(cons(ty, xaoT15SubstVals(subst)), aliases, new Map(), xaoT15TaintBudget()))) {
    return sym("num");
  } else {
    return null;
  }
}

/** Register the associated type names of one trait body (bare and module-qualified) in an alias map. */
// local
function xaoT15RegAssocMembers(ms: unknown, mpfx: string, aliases: unknown): unknown {
  if ((!pairp(ms))) {
    return aliases;
  } else if (al_truthy(xaoT15AssocDeclP(head(ms)))) {
    const s = stringDowncase(al_str(head(tail(head(ms)))));
    const a1 = mapPut(aliases, xaoT15AssocKey(s), [sym("alias"), null, sym("num")]);
    const a2 = (
      al_equal(mpfx, "")
        ? a1
        : mapPut(a1, xaoT15AssocKey((mpfx + "/" + s)), [sym("alias"), null, sym("num")])
    );
    return xaoT15RegAssocMembers(tail(ms), mpfx, a2);
  } else {
    return xaoT15RegAssocMembers(tail(ms), mpfx, aliases);
  }
}

/**
 * Register every associated type declared by any trait of a program, module bodies included, so a projection
 * anywhere (bare, qualified or imported) is recognized and tainted.
 */
export function xaoT15RegAssoc(forms: unknown, mpfx: string, aliases: unknown): unknown {
  if ((!pairp(forms))) {
    return aliases;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("trait")) && al_truthy(xaoProperListP(f)))) {
      return xaoT15RegAssoc(tail(forms), mpfx, xaoT15RegAssocMembers(tail(tail(f)), mpfx, aliases));
    } else if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      al_truthy(xaoProperListP(f)))) {
      return xaoT15RegAssoc(tail(forms), mpfx, xaoT15RegAssoc(tail(tail(f)), stringDowncase(al_str(head(tail(f)))), aliases));
    } else {
      return xaoT15RegAssoc(tail(forms), mpfx, aliases);
    }
  }
}

/** A declaration head whose name is space-led (struct, data, type, defstruct). */
// local
function xaoT15SpaceDeclP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")]))
          ? (
            pairp(tail(f))
              ? (() => {
                const h = (pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)));
                return (al_truthy(xaoNonNilSymP(h)) ? xaoT15SpaceNameP(al_str(h)) : null);
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * True when a program holds a trait or impl the optimizer cannot read (its method names would then fail to shadow
 * same-named builtins) or a reserved space-led declaration: the guarded entry keeps such a program verbatim.
 */
export function xaoT15UnsafeFormsP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else {
    const f = head(forms);
    if ((!pairp(f))) {
      return xaoT15UnsafeFormsP(tail(forms));
    } else if ((al_eq(head(f), sym("trait")) && (!al_truthy(xaoOptTraitFormP(f))))) {
      return true;
    } else if ((al_eq(head(f), sym("impl")) &&
      (!al_truthy(xaoOptImplFormP(f))) &&
      (!al_truthy(xaoOptParamImplFormP(f))))) {
      return true;
    } else if (al_truthy(xaoT15SpaceDeclP(f))) {
      return true;
    } else if ((al_eq(head(f), sym("module")) &&
      pairp(tail(f)) &&
      al_truthy(xaoProperListP(f)) &&
      al_truthy(xaoT15UnsafeFormsP(tail(tail(f)))))) {
      return true;
    } else {
      return xaoT15UnsafeFormsP(tail(forms));
    }
  }
}

/** Builtin names the law relies on; any lexical or top-level shadowing of one disables the law at that point. */
export function xaoT15LitgetNames(): unknown {
  return [sym("get"), sym("map-get"), sym("map"), sym("make-map"), sym("map-put"), sym("put"), sym("quote")];
}

/** True when any law builtin is shadowed in `shadow`. */
// local
function xaoT15LitgetShadowedP(shadow: unknown): boolean {
  return xaoT15AnyShadowedP(xaoT15LitgetNames(), shadow);
}

/** Loop of xao-t15-litget-shadowed-p. */
// local
function xaoT15AnyShadowedP(ns: unknown, shadow: unknown): boolean {
  if ((ns === null)) {
    return null;
  } else if (shadow.has(head(ns))) {
    return true;
  } else {
    return xaoT15AnyShadowedP(tail(ns), shadow);
  }
}

/** A literal key: `(quote s)` of a non-nil, non-t symbol; its runtime identity is the case-folded name. */
export function xaoT15LitKeyP(k: unknown): boolean {
  return (
    pairp(k)
      ? (
        al_eq(head(k), sym("quote"))
          ? (
            al_truthy(xaoListLenEq(k, 2n))
              ? (al_truthy(xaoNonNilSymP(head(tail(k)))) ? al_bool((!(al_eq(head(tail(k)), true)))) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Runtime identity of a literal key: the reader interns symbols case-folded, so `':A` and `':a` are one key. */
export function xaoT15LitKeyName(k: unknown): string {
  return stringDowncase(al_str(head(tail(k))));
}

/** Tail-recursively flatten nested `put`/`map-put` chains onto a literal map base in O(N) time. */
// local
function xaoT15LitmapEntriesLoop(m: unknown, tail_2: unknown): unknown {
  if ((!(pairp(m) && al_truthy(xaoProperListP(m))))) {
    return sym("bad");
  } else if ((al_truthy(member(head(m), [sym("make-map"), sym("map")])) && (tail(m) === null))) {
    return tail_2;
  } else if (al_eq(head(m), sym("map"))) {
    const ps = xaoT15LitmapPairs(tail(m), null);
    if (al_eq(ps, sym("bad"))) {
      return sym("bad");
    } else {
      return xaoAppendFast(ps, tail_2);
    }
  } else if ((al_truthy(member(head(m), [sym("map-put"), sym("put")])) &&
    al_truthy(xaoListLenEq(m, 4n)) &&
    al_truthy(xaoT15LitKeyP(nth(2n, m))))) {
    return xaoT15LitmapEntriesLoop(head(tail(m)), cons(cons(nth(2n, m), nth(3n, m)), tail_2));
  } else {
    return sym("bad");
  }
}

/**
 * Flatten a literal map construction into an ordered `((key . value) ...)` list, or `'bad`: `(map 'k v ...)` with
 * an even argument count, `(make-map)`, `(map)`, and `map-put` / `put` chains over one of those.
 */
export function xaoT15LitmapEntries(m: unknown): unknown {
  return xaoT15LitmapEntriesLoop(m, null);
}

/** Pair up the arguments of a `map` literal, every key a literal key. */
// local
function xaoT15LitmapPairs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) && pairp(tail(xs)) && al_truthy(xaoT15LitKeyP(head(xs))))) {
    return xaoT15LitmapPairs(tail(tail(xs)), cons(cons(head(xs), head(tail(xs))), acc));
  } else {
    return sym("bad");
  }
}

/** True when no two entries share a runtime key. */
// local
function xaoT15KeysDistinctP(es: unknown, seen: XaoStrSet): boolean {
  if ((es === null)) {
    return true;
  } else if (seen.has(xaoT15LitKeyName(head(head(es))))) {
    return null;
  } else {
    return xaoT15KeysDistinctP(tail(es), mapPut(seen, xaoT15LitKeyName(head(head(es))), true));
  }
}

/** True when every value other than the selected key's is pure and total, so dropping it is unobservable. */
// local
function xaoT15OthersDroppableP(es: unknown, kn: string, shadow: unknown, intVars: unknown, impureFns: unknown): boolean {
  if ((es === null)) {
    return true;
  } else if (al_equal(xaoT15LitKeyName(head(head(es))), kn)) {
    return xaoT15OthersDroppableP(tail(es), kn, shadow, intVars, impureFns);
  } else if ((al_truthy(xaoPureExprShP(tail(head(es)), shadow, impureFns)) &&
    al_truthy(xaoTotalExprP(tail(head(es)), shadow, intVars)))) {
    return xaoT15OthersDroppableP(tail(es), kn, shadow, intVars, impureFns);
  } else {
    return null;
  }
}

/** Value stored under a runtime key name, or `'absent`. */
// local
function xaoT15EntryFor(es: unknown, kn: string): unknown {
  if ((es === null)) {
    return sym("absent");
  } else if (al_equal(xaoT15LitKeyName(head(head(es))), kn)) {
    return tail(head(es));
  } else {
    return xaoT15EntryFor(tail(es), kn);
  }
}

/**
 * Rewrite one candidate redex `(get M 'k)` / `(map-get M 'k)`: the selected value when every law condition holds,
 * else `'none`. Absent keys are never folded.
 */
export function xaoT15LitgetStep(e: unknown, shadow: unknown, intVars: unknown, impureFns: unknown): unknown {
  if ((!(pairp(e) &&
    al_truthy(member(head(e), [sym("get"), sym("map-get")])) &&
    al_truthy(xaoListLenEq(e, 3n)) &&
    al_truthy(xaoT15LitKeyP(nth(2n, e))) &&
    (!al_truthy(xaoT15LitgetShadowedP(shadow)))))) {
    return sym("none");
  } else {
    const es = xaoT15LitmapEntries(head(tail(e)));
    const kn = xaoT15LitKeyName(nth(2n, e));
    if (al_eq(es, sym("bad"))) {
      return sym("none");
    } else if ((!(al_truthy(xaoT15KeysDistinctP(es, new Map()))))) {
      return sym("none");
    } else if (al_eq(xaoT15EntryFor(es, kn), sym("absent"))) {
      return sym("none");
    } else if ((!(al_truthy(xaoT15OthersDroppableP(es, kn, shadow, intVars, impureFns))))) {
      return sym("none");
    } else {
      return xaoT15EntryFor(es, kn);
    }
  }
}

/** Binder symbols of a `let`/`let*`/`par-let` binding list. */
// local
function xaoT15LetBinders(bs: unknown, shadow: unknown): unknown {
  if ((!pairp(bs))) {
    return shadow;
  } else {
    const s = xaoBindVarSym(head(bs));
    return xaoT15LetBinders(tail(bs), (al_truthy(xaoNonNilSymP(s)) ? mapPut(shadow, s, true) : shadow));
  }
}

/**
 * Every symbol bound by a `match` pattern (including record puns and default binders), entered as `'type`:
 * it shadows a builtin of that name without trusting it as a value.
 */
// local
function xaoT15PatSyms(p: unknown, shadow: unknown): unknown {
  return xaoT15AddTypeSyms(xaoCollectMatchPatVars(p, null), shadow);
}

/** Marks a list of bound symbols as `'type` in `shadow` for the literal-get pass. */
// local
function xaoT15AddTypeSyms(vs: unknown, shadow: unknown): unknown {
  if ((vs === null)) {
    return shadow;
  } else {
    return xaoT15AddTypeSyms(tail(vs), mapPut(shadow, head(vs), sym("type")));
  }
}

/** Marks bound pattern symbols across all clauses of a `match` as `'type` in `shadow`. */
// local
function xaoT15ClsPatSyms(cls: unknown, shadow: unknown): unknown {
  if ((!pairp(cls))) {
    return shadow;
  } else {
    const cl = head(cls);
    return xaoT15ClsPatSyms(tail(cls), (pairp(cl) ? xaoT15PatSyms(head(cl), shadow) : shadow));
  }
}

/**
 * Names a binding form introduces for its body (let binders, lambda / bind / mv-let parameters, match pattern
 * symbols), or nil for any other form.
 */
export function xaoT15BinderNames(e: unknown): unknown {
  if ((!(pairp(e) && pairp(tail(e))))) {
    return null;
  } else if (al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")]))) {
    return xaoT15LetNames(head(tail(e)), null);
  } else if (al_truthy(member(head(e), [sym("lambda"), sym("bind"), sym("mv-let")]))) {
    return xaoT15ParamNames(head(tail(e)), null);
  } else if (al_eq(head(e), sym("match"))) {
    return mapKeys(xaoT15ClsPatSyms(tail(tail(e)), new Map()));
  } else {
    return null;
  }
}

/** Binder names of a let binding list. */
// local
function xaoT15LetNames(bs: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return acc;
  } else {
    const s = xaoBindVarSym(head(bs));
    return xaoT15LetNames(tail(bs), (al_truthy(xaoNonNilSymP(s)) ? cons(s, acc) : acc));
  }
}

/** Parameter names of a lambda / bind parameter list (type annotations are not names). */
// local
function xaoT15ParamNames(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const s = xaoParamSym(head(ps));
    return xaoT15ParamNames(tail(ps), (al_truthy(xaoNonNilSymP(s)) ? cons(s, acc) : acc));
  }
}

/** Integer facts in force inside a binding form's body: a rebound name loses its outer i64 fact. */
export function xaoT15FormIv(e: unknown, intVars: unknown): unknown {
  return xaoIntvarsDelSyms(xaoT15BinderNames(e), intVars);
}

/** Rewrite the forms of a list iteratively (O(1) stack across wide calls) under one shadow map and depth cap. */
// local
function xaoT15LgListLoop(xs: unknown, orig: unknown, shadow: unknown, intVars: unknown, impureFns: unknown, depth: bigint, acc: unknown, cnt: bigint): unknown {
  if ((!pairp(xs))) {
    return cons(((cnt === 0n) ? orig : reverse(acc)), cnt);
  } else {
    const a = xaoT15LgExprD(head(xs), shadow, intVars, impureFns, depth);
    return xaoT15LgListLoop(tail(xs), orig, shadow, intVars, impureFns, depth, cons(head(a), acc), al_wrap((cnt + tail(a))));
  }
}

/** Rewrite the forms of a list under one shadow map, returning `(new-list . count)`. */
// local
function xaoT15LgList(xs: unknown, shadow: unknown, intVars: unknown, impureFns: unknown, depth: bigint): unknown {
  return xaoT15LgListLoop(xs, xs, shadow, intVars, impureFns, depth, null, 0n);
}

/** Rewrite the bodies of `match` clauses iteratively (O(1) stack across wide match forms), each under its pattern's binders. */
// local
function xaoT15LgClausesLoop(cls: unknown, orig: unknown, shadow: unknown, intVars: unknown, impureFns: unknown, depth: bigint, acc: unknown, cnt: bigint): unknown {
  if ((!pairp(cls))) {
    return cons(((cnt === 0n) ? orig : reverse(acc)), cnt);
  } else {
    const cl = head(cls);
    const a = (
      (pairp(cl) && al_truthy(xaoProperListP(cl)))
        ? (() => {
          const r = xaoT15LgList(tail(cl), xaoT15PatSyms(head(cl), shadow), xaoIntvarsDelSyms(mapKeys(xaoT15PatSyms(head(cl), new Map())), intVars), impureFns, depth);
          return cons(((tail(r) === 0n) ? cl : cons(head(cl), head(r))), tail(r));
        })()
        : cons(cl, 0n)
    );
    return xaoT15LgClausesLoop(tail(cls), orig, shadow, intVars, impureFns, depth, cons(head(a), acc), al_wrap((cnt + tail(a))));
  }
}

/** Rewrite the bodies of `match` clauses, each under its pattern's binders. */
// local
function xaoT15LgClauses(cls: unknown, shadow: unknown, intVars: unknown, impureFns: unknown, depth: bigint): unknown {
  return xaoT15LgClausesLoop(cls, cls, shadow, intVars, impureFns, depth, null, 0n);
}

/** Rewrite a binding form whose binders (in `binder-part`) shadow names for the remaining subforms. */
// local
function xaoT15LgBinding(e: unknown, nskip: bigint, sh2: unknown, shadow: unknown, intVars: unknown, impureFns: unknown, depth: bigint): unknown {
  const head_2 = xaoT15Take(e, nskip);
  const tailf = xaoT15Drop(e, nskip);
  const r = xaoT15LgList(tailf, sh2, intVars, impureFns, depth);
  if ((tail(r) === 0n)) {
    return cons(e, 0n);
  } else {
    return cons(xaoAppendFast(head_2, head(r)), tail(r));
  }
}

/** First `n` elements of a list. */
// local
function xaoT15Take(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return null;
  } else {
    return cons(head(xs), xaoT15Take(tail(xs), al_wrap((n - 1n))));
  }
}

/** The list after its first `n` elements. */
// local
function xaoT15Drop(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return xs;
  } else {
    return xaoT15Drop(tail(xs), al_wrap((n - 1n)));
  }
}

/** Depth-bounded literal-get rewriter (capped at depth 512 so hostile deep ASTs stay untouched without stack overflow). */
export function xaoT15LgExprD(e: unknown, shadow: unknown, intVars: unknown, impureFns: unknown, depth: bigint): unknown {
  if ((depth >= 512n)) {
    return cons(e, 0n);
  } else if ((!(pairp(e) && al_truthy(xaoProperListP(e))))) {
    return cons(e, 0n);
  } else if ((!symbolp(head(e)))) {
    return xaoT15LgList(e, shadow, intVars, impureFns, al_wrap((depth + 1n)));
  } else if (al_eq(head(e), sym("pack-dyn"))) {
    return xaoT18bLitgetPackD(e, shadow, intVars, impureFns, al_wrap((depth + 1n)));
  } else if (al_truthy(xaoT15LgOpaqueHeadP(head(e)))) {
    return cons(e, 0n);
  } else if (al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")]))) {
    if (pairp(tail(e))) {
      return xaoT15LgBinding(e, 2n, xaoT15LetBinders(head(tail(e)), shadow), shadow, xaoT15FormIv(e, intVars), impureFns, al_wrap((depth + 1n)));
    } else {
      return cons(e, 0n);
    }
  } else if (al_eq(head(e), sym("lambda"))) {
    if ((pairp(tail(e)) && al_truthy(xaoProperListP(head(tail(e)))))) {
      return xaoT15LgBinding(e, 2n, xaoShadowAddParams(head(tail(e)), shadow), shadow, xaoT15FormIv(e, intVars), impureFns, al_wrap((depth + 1n)));
    } else {
      return cons(e, 0n);
    }
  } else if (al_truthy(member(head(e), [sym("bind"), sym("mv-let")]))) {
    if ((pairp(tail(e)) && pairp(tail(tail(e))) && al_truthy(xaoProperListP(head(tail(e)))))) {
      return xaoT15LgBinding(e, 3n, xaoShadowAddParams(head(tail(e)), shadow), shadow, xaoT15FormIv(e, intVars), impureFns, al_wrap((depth + 1n)));
    } else {
      return cons(e, 0n);
    }
  } else if (al_eq(head(e), sym("match"))) {
    if (pairp(tail(e))) {
      const s = xaoT15LgExprD(head(tail(e)), shadow, intVars, impureFns, al_wrap((depth + 1n)));
      const c = xaoT15LgClauses(tail(tail(e)), shadow, intVars, impureFns, al_wrap((depth + 1n)));
      if (((tail(s) === 0n) && (tail(c) === 0n))) {
        return cons(e, 0n);
      } else {
        return cons(cons(sym("match"), cons(head(s), head(c))), al_wrap((tail(s) + tail(c))));
      }
    } else {
      return cons(e, 0n);
    }
  } else if (shadow.has(head(e))) {
    const r = xaoT15LgList(tail(e), shadow, intVars, impureFns, al_wrap((depth + 1n)));
    if ((tail(r) === 0n)) {
      return cons(e, 0n);
    } else {
      return cons(cons(head(e), head(r)), tail(r));
    }
  } else {
    const v = xaoT15LitgetStep(e, shadow, intVars, impureFns);
    if (al_eq(v, sym("none"))) {
      const r = xaoT15LgList(tail(e), shadow, intVars, impureFns, al_wrap((depth + 1n)));
      if ((tail(r) === 0n)) {
        return cons(e, 0n);
      } else {
        return cons(cons(head(e), head(r)), tail(r));
      }
    } else {
      const r = xaoT15LgExprD(v, shadow, intVars, impureFns, al_wrap((depth + 1n)));
      return cons(head(r), al_wrap((tail(r) + 1n)));
    }
  }
}

/**
 * Rewrite literal-get redexes bottom-up inside one expression, tracking the binders of `let`, `let*`, `par-let`,
 * `lambda`, `bind`, `mv-let` and `match`; quoted data and the forms the optimizer never enters are left alone.
 * Returns `(new-expr . count)`.
 */
export function xaoT15LgExpr(e: unknown, shadow: unknown, intVars: unknown, impureFns: unknown): unknown {
  return xaoT15LgExprD(e, shadow, intVars, impureFns, 0n);
}

/**
 * Shadow map in force for the subforms of `e`: the outer map extended by every binder `e` introduces when it is a
 * binding form. The verifier uses it for all subforms; the rewriter never rewrites the subforms outside a binder's
 * scope (initializers, producers), so a verified rewrite always lies inside the scope this map describes.
 */
export function xaoT15FormShadow(e: unknown, shadow: unknown): unknown {
  if ((!(pairp(e) && pairp(tail(e))))) {
    return shadow;
  } else if (al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")]))) {
    return xaoT15LetBinders(head(tail(e)), shadow);
  } else if (al_truthy(member(head(e), [sym("lambda"), sym("bind"), sym("mv-let")]))) {
    if (al_truthy(xaoProperListP(head(tail(e))))) {
      return xaoShadowAddParams(head(tail(e)), shadow);
    } else {
      return shadow;
    }
  } else if (al_eq(head(e), sym("match"))) {
    return xaoT15ClsPatSyms(tail(tail(e)), shadow);
  } else {
    return shadow;
  }
}

/** Heads whose subforms the literal-get rewriter never enters. */
export function xaoT15LgOpaqueHeadP(h: unknown): boolean {
  return (
    symbolp(h) &&
    al_bool((!(member(
      h,
      [
        sym("quote"),
        sym("quasiquote"),
        sym("unquote"),
        sym("unquote-splicing"),
        sym("->>"),
        sym("module"),
        sym("import"),
        sym("defvar"),
        sym("defmacro"),
        sym("recv-match"),
        sym("if-some"),
        sym("when-some"),
        sym("if-match"),
        sym("when-match")
      ]
    ) === null)))
  );
}

/**
 * Apply the literal-get law to a def body (a list of forms), returning `(new-body . count)`. The law is disabled
 * outright when any law builtin is shadowed at the def's scope (a parameter or a top-level definition).
 */
export function xaoT15LitgetBody(body: unknown, shadow: unknown, intVars: unknown, impureFns: unknown): unknown {
  if (al_truthy(xaoT15LitgetShadowedP(shadow))) {
    return cons(body, 0n);
  } else {
    return xaoT15LgList(body, shadow, intVars, impureFns, 0n);
  }
}

/**
 * Sentinel entry in the builtin-law name map that enables the literal-get law. Its space-led name can never be a
 * law name (custom law names that start with a space are rejected), and it is added only outside both certifying
 * paths (`--emit-lean-proof` and `--equiv-orig`).
 */
export function xaoT15LitgetFlag(): unknown {
  return sym(" litget");
}

/** True when the literal-get law may run for a def: never under the Lean-certificate mode and only when enabled. */
export function xaoT15LitgetOnP(requireLeanCert: boolean, bmap: unknown): boolean {
  return (
    al_bool((!al_truthy(requireLeanCert))) &&
    (al_bool((!(bmap === null))) && al_bool(bmap.has(xaoT15LitgetFlag())))
  );
}

/** One `(:type Name T)` associated type binding of an impl body. */
export function xaoT15AssocBindingP(m: unknown): boolean {
  return (
    pairp(m)
      ? (
        al_truthy(xaoProperListP(m))
          ? (
            al_truthy(xaoListLenEq(m, 3n))
              ? (al_truthy(xaoT15SymIsP(head(m), ":type")) ? xaoT15TvarP(head(tail(m))) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Impl members without their associated type bindings, which are declarations rather than calls (so the macro
 * guard must not read them as top-level macro invocations).
 */
export function xaoT15DropAssocBindings(ms: unknown): unknown {
  if ((!pairp(ms))) {
    return null;
  } else if (al_truthy(xaoT15AssocBindingP(head(ms)))) {
    return xaoT15DropAssocBindings(tail(ms));
  } else {
    return cons(head(ms), xaoT15DropAssocBindings(tail(ms)));
  }
}

