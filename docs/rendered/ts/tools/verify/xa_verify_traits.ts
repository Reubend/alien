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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Canonical lowercase spelling of a trait, type, method, or binder symbol, used as the key of every T9C table. */
export function xanT9cLc(x: unknown): unknown {
  return stringDowncase(al_str(x));
}

/**
 * Canonical key of a type an impl may be written for. A named type keys by its lowercase spelling; a
 * container type keys by the lowercase rendering of its whole expression, so `(list i64)` names exactly one
 * impl and can never collide with a declared name (a declared name holds no parenthesis).
 */
export function xanT9cTyKey(ty: unknown): unknown {
  const c = xanCanonPrimTypeExpr(ty);
  if (symbolp(c)) {
    return xanT9cLc(c);
  } else {
    return stringDowncase(formatSexp(c));
  }
}

/** Membership of a type in a list of types, compared by canonical key so container types compare structurally. */
export function xanT9cTyMemP(ty: unknown, tys: unknown): unknown {
  if ((tys === null)) {
    return null;
  } else if (al_equal(xanT9cTyKey(ty), xanT9cTyKey(head(tys)))) {
    return true;
  } else {
    return xanT9cTyMemP(ty, tail(tys));
  }
}

/**
 * The scalars this verifier models exactly, the base case of every modelled type. Wave-T11 adds the exact
 * unbounded `int`; `num` and `f64` stay out, so an impl on either fails closed as unmodelled.
 */
export function xanT9cScalarTypeP(s: unknown): unknown {
  return (al_equal(s, "i64") || (al_equal(s, "int") || (al_equal(s, "bool") || al_equal(s, "str"))));
}

/**
 * Only types this verifier models exactly may carry a trait impl, so no obligation is discharged vacuously:
 * the modelled scalars plus the declared pure struct and data types collected in `mts`.
 */
export function xanT9cModeledTypeP(ty: unknown, mts: unknown): unknown {
  return (
    al_truthy(xanNameSymP(ty))
      ? (() => {
        const s = xanT9cTyKey(ty);
        return al_or(xanT9cScalarTypeP(s), () => al_bool(mts.has(s)));
      })()
      : null
  );
}

/**
 * A readable type expression: a plain symbol, or a proper list of such shapes and numeric lengths. Anything
 * else (a sigil, a qualified name, a value) is refused so no junk can reach the receiver resolver.
 */
export function xanT9cTypeExprP(ty: unknown): unknown {
  if (al_truthy(xanNameSymP(ty))) {
    return (al_bool((!al_truthy(xanSymBangP(ty)))) && al_bool((!al_truthy(xanHasSlashP(al_str(ty))))));
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)))) {
    return xanT9cTypeExprsP(ty);
  } else {
    return null;
  }
}

/** Component check of `xan-t9c-type-expr-p`; a numeric component is the length of a `(vec T N)`. */
export function xanT9cTypeExprsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if (numberp(head(xs))) {
    return xanT9cTypeExprsP(tail(xs));
  } else if ((!al_truthy(xanT9cTypeExprP(head(xs))))) {
    return null;
  } else {
    return xanT9cTypeExprsP(tail(xs));
  }
}

/** Canonical head of a container type expression, or the empty string for anything else. */
export function xanT9cTyHead(ty: unknown): unknown {
  if ((pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return xanT9cLc(head(ty));
  } else {
    return "";
  }
}

/**
 * Type `car` reads: the element of a `(list T)` or `(pvec T)`, or the left component of a `(pair A B)`.
 * This mirrors the compiler's own `xa-tr-elem-ty`, so the verifier types the receiver it will lower.
 */
export function xanT9cCarTy(ty: unknown): unknown {
  const h = xanT9cTyHead(ty);
  const n = xanProperListLen(ty);
  if (((n === 2n) && (al_equal(h, "list") || al_equal(h, "pvec")))) {
    return nth(1n, ty);
  } else if (((n === 3n) && al_equal(h, "pair"))) {
    return nth(1n, ty);
  } else {
    return null;
  }
}

/** Type `cdr` returns: a list spine keeps its own type, a `(pair A B)` yields its right component. */
export function xanT9cCdrTy(ty: unknown): unknown {
  const h = xanT9cTyHead(ty);
  const n = xanProperListLen(ty);
  if (((n === 2n) && al_equal(h, "list"))) {
    return ty;
  } else if (((n === 3n) && al_equal(h, "pair"))) {
    return nth(2n, ty);
  } else {
    return null;
  }
}

/** Element type `at`/`vec-ref` reads from a `(vec T)`, a length-indexed `(vec T N)`, or a `(pvec T)`. */
export function xanT9cVecElemTy(ty: unknown): unknown {
  const h = xanT9cTyHead(ty);
  const n = xanProperListLen(ty);
  if (((n === 2n) && (al_equal(h, "vec") || al_equal(h, "pvec")))) {
    return nth(1n, ty);
  } else if (((n === 3n) && al_equal(h, "vec") && numberp(nth(2n, ty)))) {
    return nth(1n, ty);
  } else {
    return null;
  }
}

/**
 * A type the receiver environment may carry: a modelled type, or a container of modelled types whose
 * elements `car`, `cdr`, `at` and `vec-ref` can be read back at a known type.
 */
export function xanT9cEnvTypeP(ty: unknown, mts: unknown): unknown {
  if (al_truthy(xanT9cModeledTypeP(ty, mts))) {
    return true;
  } else if ((!pairp(ty))) {
    return null;
  } else {
    const h = xanT9cTyHead(ty);
    const n = xanProperListLen(ty);
    if (((n === 2n) && (al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")))) {
      return xanT9cEnvTypeP(nth(1n, ty), mts);
    } else if (((n === 3n) && al_equal(h, "vec") && numberp(nth(2n, ty)))) {
      return xanT9cEnvTypeP(nth(1n, ty), mts);
    } else if (((n === 3n) && al_equal(h, "pair"))) {
      return (al_truthy(xanT9cEnvTypeP(nth(1n, ty), mts)) ? xanT9cEnvTypeP(nth(2n, ty), mts) : null);
    } else {
      return null;
    }
  }
}

/**
 * Field types one struct declaration declares, paired with a readability flag: a field spec that is not a
 * `(name type ...)` pair leaves the whole declaration unmodelled rather than modelled with a guessed field.
 */
export function xanT9cMtsSfields(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, reverse(acc));
  } else if ((!(pairp(fs) &&
    pairp(head(fs)) &&
    al_truthy(xanProperListP(head(fs))) &&
    (xanProperListLen(head(fs)) >= 2n) &&
    symbolp(head(head(fs))) &&
    (!(head(head(fs)) === null))))) {
    return cons(null, null);
  } else {
    return xanT9cMtsSfields(tail(fs), cons(nth(1n, head(fs)), acc));
  }
}

/** Field types of every variant of one data declaration, with the same readability flag. */
export function xanT9cMtsDfields(vars: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return cons(true, acc);
  } else if (al_truthy(xanNameSymP(head(vars)))) {
    return xanT9cMtsDfields(tail(vars), acc);
  } else if ((pairp(head(vars)) &&
    al_truthy(xanProperListP(head(vars))) &&
    symbolp(head(head(vars))) &&
    (!(head(head(vars)) === null)))) {
    const r = xanT9cMtsSfields(tail(head(vars)), null);
    if ((head(r) === null)) {
      return cons(null, null);
    } else {
      return xanT9cMtsDfields(tail(vars), xanAppendFast(acc, tail(r)));
    }
  } else {
    return cons(null, null);
  }
}

/**
 * Candidate declared types with their field types. A parameterized header or an unreadable field shape is
 * left out of the candidate set, so such a type is never modelled and every impl on it fails closed.
 */
export function xanT9cMtsCands(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    return xanT9cMtsCands(tail(forms), (
      (!(pairp(f) &&
        al_truthy(xanProperListP(f)) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy(xanNameSymP(head(tail(f))))))
        ? acc
        : (() => {
          const hd = head(f);
          const nm = head(tail(f));
          if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
            const r = xanT9cMtsSfields(tail(tail(f)), null);
            if (al_truthy(head(r))) {
              return mapPut(acc, xanT9cLc(nm), tail(r));
            } else {
              return acc;
            }
          } else if (al_eq(hd, sym("data"))) {
            const r = xanT9cMtsDfields(tail(tail(f)), null);
            if (al_truthy(head(r))) {
              return mapPut(acc, xanT9cLc(nm), tail(r));
            } else {
              return acc;
            }
          } else {
            return acc;
          }
        })()
    ));
  }
}

/** Seed the fixpoint with every candidate, which the removal rounds then narrow. */
export function xanT9cMtsSeed(keys: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    return xanT9cMtsSeed(tail(keys), mapPut(acc, head(keys), true));
  }
}

/** True when every field type of one candidate is a modelled scalar or a type still in the candidate set. */
export function xanT9cMtsFieldsOkP(tys: unknown, cur: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if ((!(al_truthy(xanNameSymP(head(tys))) &&
    al_truthy((() => {
      const s = xanT9cLc(head(tys));
      return al_or(xanT9cScalarTypeP(s), () => al_bool(cur.has(s)));
    })())))) {
    return null;
  } else {
    return xanT9cMtsFieldsOkP(tail(tys), cur);
  }
}

/** One removal round over the surviving set, dropping every type that declares an unmodelled field type. */
export function xanT9cMtsRound(keys: unknown, cands: unknown, cur: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    return xanT9cMtsRound(tail(keys), cands, cur, (
      al_truthy(xanT9cMtsFieldsOkP(al_map_get_or(cands, head(keys), null), cur))
        ? mapPut(acc, head(keys), true)
        : acc
    ));
  }
}

/**
 * Greatest fixpoint of the removal round: a declared type survives only when every field type is modelled,
 * so one unmodelled field (f64, pid, future, a container, an unknown name) removes its owner and every
 * type that reaches it, while mutually recursive declarations of modelled fields stay modelled.
 */
export function xanT9cMtsFix(cands: unknown, cur: unknown, fuel: unknown): unknown {
  const nxt = xanT9cMtsRound(mapKeys(cur), cands, cur, new Map());
  if (((al_len(nxt) === al_len(cur)) || (fuel <= 0n))) {
    return nxt;
  } else {
    return xanT9cMtsFix(cands, nxt, al_wrap((fuel - 1n)));
  }
}

/**
 * Adds the Wave-T21 newtypes over a modelled scalar (`xan-t21a-nominal-scalars`) as field-free candidates, so
 * `(impl (Trait UserId) ...)`, a struct field of such a type and the `dyn` ADT a `(pack-dyn Trait (make-port p))`
 * generates all resolve on the newtype's own nominal key.
 */
export function xanT9cMtsAddNominal(ks: unknown, cands: unknown): unknown {
  if ((ks === null)) {
    return cands;
  } else {
    return xanT9cMtsAddNominal(tail(ks), mapPut(cands, head(ks), null));
  }
}

/** Declared struct and data types (plus the nominal newtypes `nts`) this verifier models exactly, keyed by name. */
export function xanT9cMts(forms: unknown, nts: unknown): unknown {
  const cands = xanT9cMtsAddNominal(mapKeys(nts), xanT9cMtsCands(forms, new Map()));
  const ks = mapKeys(cands);
  return xanT9cMtsFix(cands, xanT9cMtsSeed(ks, new Map()), xanProperListLen(ks));
}

/** Result types of the accessors and functional updaters one struct declaration generates. */
export function xanT9cSopFields(nstr: unknown, nm: unknown, fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const fnm = xanT9cLc(head(head(fs)));
    const fty = nth(1n, head(fs));
    return xanT9cSopFields(nstr, nm, tail(fs), mapPut((al_truthy(xanT9cTypeExprP(fty)) ? mapPut(acc, (nstr + "-" + fnm), fty) : acc), (nstr + "-with-" + fnm), nm));
  }
}

/**
 * Result types of every operation one struct declaration generates, so a trait call on a field read or on a
 * freshly constructed record resolves at the type the compiler gives it.
 */
export function xanT9cSopStruct(nm: unknown, fs: unknown, acc: unknown): unknown {
  const nstr = xanT9cLc(nm);
  return xanT9cSopFields(nstr, nm, fs, xanT9cPutSymKeys(xanStructMakeSyms(nm), nm, mapPut(acc, (nstr + "-p"), sym("bool"))));
}

/** Result types of the constructor, predicate and accessors of one data variant. */
export function xanT9cSopVar(dnm: unknown, v: unknown, acc: unknown): unknown {
  if (al_truthy(xanNameSymP(v))) {
    return mapPut(mapPut(acc, xanT9cLc(v), dnm), (xanT9cLc(v) + "-p"), sym("bool"));
  } else {
    const vstr = xanT9cLc(head(v));
    return xanT9cSopVfields(vstr, tail(v), mapPut(mapPut(acc, vstr, dnm), (vstr + "-p"), sym("bool")));
  }
}

/** Accessor result types of one data variant's fields. */
export function xanT9cSopVfields(vstr: unknown, fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const fnm = xanT9cLc(head(head(fs)));
    const fty = nth(1n, head(fs));
    return xanT9cSopVfields(vstr, tail(fs), (al_truthy(xanT9cTypeExprP(fty)) ? mapPut(acc, (vstr + "-" + fnm), fty) : acc));
  }
}

/** Result types of every operation one data declaration generates, variant by variant. */
export function xanT9cSopData(nm: unknown, vars: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return acc;
  } else {
    return xanT9cSopData(nm, tail(vars), xanT9cSopVar(nm, head(vars), acc));
  }
}

/** Index the operations every readable struct and data declaration generates with their result types. */
export function xanT9cSops(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    return xanT9cSops(tail(forms), (
      (!(pairp(f) &&
        al_truthy(xanProperListP(f)) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy(xanNameSymP(head(tail(f))))))
        ? acc
        : (() => {
          const hd = head(f);
          const nm = head(tail(f));
          if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
            const r = xanT9cMtsSfields(tail(tail(f)), null);
            if (al_truthy(head(r))) {
              return xanT9cSopStruct(nm, tail(tail(f)), acc);
            } else {
              return acc;
            }
          } else if (al_eq(hd, sym("data"))) {
            const r = xanT9cMtsDfields(tail(tail(f)), null);
            if (al_truthy(head(r))) {
              return xanT9cSopData(nm, tail(tail(f)), mapPut(acc, (xanT9cLc(nm) + "-p"), sym("bool")));
            } else {
              return acc;
            }
          } else {
            return acc;
          }
        })()
    ));
  }
}

/** Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract. */
export function xanT9cHex(v: unknown): unknown {
  return al_sub("0123456789abcdef", v, al_wrap((v + 1n)));
}

/**
 * Z-encodes one lowercased name component exactly as the compiler's `xa-tr-zenc` does: `[a-y0-9]` is kept, `z`
 * doubles and every other byte becomes `z<hh>`, so components never contain `_` and the names are injective.
 */
export function xanT9cZencLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    return xanT9cZencLoop(s, al_wrap((i + 1n)), n, (acc + ((c === 122n) ? "zz" : ((((c >= 97n) && (c <= 122n)) || ((c >= 48n) && (c <= 57n))) ? al_sub(s, i, al_wrap((i + 1n))) : ("z" + xanT9cHex(al_div(c, 16n)) + xanT9cHex(al_mod(c, 16n)))))));
  }
}

/** Z-encoded component of a generated name. */
export function xanT9cZenc(s: unknown): unknown {
  return xanT9cZencLoop(s, 0n, al_len(s), "");
}

/**
 * Index just past the last `__` of a flattened name, or 0 when it carries none. Module flattening joins a
 * module name to a member name with exactly that separator.
 */
export function xanT9cLastUu(s: unknown, i: unknown, last: unknown): unknown {
  if ((al_wrap((i + 1n)) >= al_len(s))) {
    return last;
  } else if (((al_at(s, i) === 95n) && (al_at(s, al_wrap((i + 1n))) === 95n))) {
    return xanT9cLastUu(s, al_wrap((i + 2n)), al_wrap((i + 2n)));
  } else {
    return xanT9cLastUu(s, al_wrap((i + 1n)), last);
  }
}

/**
 * Method component of a lowered impl name: the method's own base name, with its trait's module prefix
 * stripped. The trait component already carries that prefix, so stripping it keeps the generated name both
 * injective and identical to the compiler's, which also names the method by its base name.
 */
export function xanT9cMethBase(trlc: unknown, mlc: unknown): unknown {
  const cut = xanT9cLastUu(trlc, 0n, 0n);
  if (((cut > 0n) && (al_len(mlc) > cut) && al_truthy(stringEqAt(mlc, 0n, al_sub(trlc, 0n, cut))))) {
    return al_sub(mlc, cut, al_len(mlc));
  } else {
    return mlc;
  }
}

/**
 * Mangled name of a lowered impl method, the only entry point through which a trait call is ever verified. It is
 * the compiler's own `__xat_impl_<trait>_<type>_<method>` name, so a verified model names the binary's function.
 */
export function xanT9cImplName(trlc: unknown, tylc: unknown, mlc: unknown): unknown {
  return stringToSymbol(("__xat_impl_" + xanT9cZenc(trlc) + "_" + xanT9cZenc(tylc) + "_" + xanT9cZenc(xanT9cMethBase(trlc, mlc))));
}

/** Suffix accumulator naming one monomorphic instance, one `_<type>` per constrained type parameter. */
export function xanT9cInstSfx(tys: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return acc;
  } else {
    return xanT9cInstSfx(tail(tys), (acc + "_" + xanT9cZenc(xanT9cTyKey(head(tys)))));
  }
}

/** Mangled name of one monomorphic instance of a constrained generic, for example max-of__xat_i64. */
export function xanT9cInstName(f: unknown, tys: unknown): unknown {
  return stringToSymbol((al_str(f) + "__xat" + xanT9cInstSfx(tys, "")));
}

/** Impl table key pairing a trait with the concrete type it is implemented for. */
export function xanT9cImplKey(trlc: unknown, tylc: unknown): unknown {
  return (trlc + "|" + tylc);
}

/** Impl table key of one lowered method inside a (trait, type) impl block. */
export function xanT9cMethKey(trlc: unknown, tylc: unknown, mlc: unknown): unknown {
  return (trlc + "|" + tylc + "|" + mlc);
}

/** Declared traits, keyed by canonical trait name. */
export function xanT9cGtTraits(gt: unknown): unknown {
  return al_at(gt, 0n);
}

/** Owning trait of every globally unique trait method name. */
export function xanT9cGtMmap(gt: unknown): unknown {
  return al_at(gt, 1n);
}

/** Set of (trait, type) pairs that have an impl block. */
export function xanT9cGtImplset(gt: unknown): unknown {
  return al_at(gt, 2n);
}

/** Lowered record of every impl method, keyed by trait, type, and method. */
export function xanT9cGtImplmeth(gt: unknown): unknown {
  return al_at(gt, 3n);
}

/** Constrained generic records, keyed by canonical function name. */
export function xanT9cGtGmap(gt: unknown): unknown {
  return al_at(gt, 5n);
}

/** Declared return types of every callable name, used to infer trait receivers through calls. */
export function xanT9cGtRmap(gt: unknown): unknown {
  return al_at(gt, 6n);
}

/** Concrete type tuples each constrained generic is monomorphized at. */
export function xanT9cGtImap(gt: unknown): unknown {
  return al_at(gt, 7n);
}

/** Declared struct and data types this verifier models exactly, the types an impl may be written for. */
export function xanT9cGtMts(gt: unknown): unknown {
  return al_at(gt, 8n);
}

/** Signatures of the program's plain parametric defs, so a call through one still types its result. */
export function xanT9cGtSmap(gt: unknown): unknown {
  return al_at(gt, 9n);
}

/** Name of a plain or parameterized def header without validating it, for error context and collision checks. */
export function xanT9cHdrName(hdr: unknown): unknown {
  if (symbolp(hdr)) {
    return hdr;
  } else if ((pairp(hdr) && symbolp(head(hdr)))) {
    return head(hdr);
  } else {
    return null;
  }
}

/** Scan a def header's parameter list for a `(tyvar Trait ...)` constraint list that marks the header as constrained. */
export function xanT9cAnyConstraintP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((pairp(head(ps)) && al_truthy(xanProperListP(head(ps))) && (xanProperListLen(head(ps)) >= 2n))) {
    return true;
  } else {
    return xanT9cAnyConstraintP(tail(ps));
  }
}

/** A def header is a constrained generic exactly when it binds at least one (tyvar Trait) constraint pair. */
export function xanT9cConstrainedHdrP(hdr: unknown): unknown {
  return (
    pairp(hdr)
      ? (
        al_truthy(xanProperListP(hdr))
          ? (symbolp(head(hdr)) ? xanT9cAnyConstraintP(tail(hdr)) : null)
          : null
      )
      : null
  );
}

/** True when a program uses any Wave-T9C form, so programs without traits take the untouched fast path. */
export function xanT9cPresentP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((!(pairp(head(forms)) && al_truthy(xanProperListP(head(forms))) && symbolp(head(head(forms)))))) {
    return xanT9cPresentP(tail(forms));
  } else {
    const f = head(forms);
    if ((al_eq(head(f), sym("trait")) || al_eq(head(f), sym("impl")))) {
      return true;
    } else if ((al_truthy(xanDefHeadP(head(f))) &&
      pairp(tail(f)) &&
      al_truthy(xanT9cConstrainedHdrP(head(tail(f)))))) {
      return true;
    } else {
      return xanT9cPresentP(tail(forms));
    }
  }
}

/** Push a vector literal's elements onto a traversal stack so the reserved-name scan sees vector contents too. */
export function xanT9cPushVec(v: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xanT9cPushVec(v, al_wrap((i - 1n)), cons(al_at(v, i), acc));
  }
}

/** Find any source symbol inside the reserved __xat_ namespace, which would let a program forge a lowered name. */
export function xanT9cScanReserved(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if (pairp(e)) {
      return xanT9cScanReserved(cons(head(e), cons(tail(e), tail(stk))));
    } else if (vecp(e)) {
      return xanT9cScanReserved(xanT9cPushVec(e, al_wrap((al_len(e) - 1n)), tail(stk)));
    } else if ((symbolp(e) && (!(e === null)) && al_truthy(xanStrContainsP(xanT9cLc(e), "__xat_")))) {
      return al_str(e);
    } else {
      return xanT9cScanReserved(tail(stk));
    }
  }
}

/** True when a lowercased name holds at least one ASCII letter, so a punctuation operator never passes. */
export function xanT9cHasLetterP(s: unknown, i: unknown): unknown {
  if ((i >= al_len(s))) {
    return null;
  } else if (((al_at(s, i) >= 97n) && (al_at(s, i) <= 122n))) {
    return true;
  } else {
    return xanT9cHasLetterP(s, al_wrap((i + 1n)));
  }
}

/**
 * Reader sugar, compiler special forms, declaration keywords, and standard macro heads: syntax the verifier
 * either models itself or refuses as unknown. Capturing one would turn a guard into an impl of the author's
 * choosing, so none of them may name a trait method or a constrained generic.
 */
export function xanT9cSyntaxNameP(s: unknown): unknown {
  return (
    al_equal(s, "when") ||
    (
      al_equal(s, "unless") ||
      (
        al_equal(s, "assert") ||
        (
          al_equal(s, "defmacro") ||
          (
            al_equal(s, "quasiquote") ||
            (
              al_equal(s, "unquote") ||
              (
                al_equal(s, "unquote-splicing") ||
                (
                  al_equal(s, "setq") ||
                  (
                    al_equal(s, "defvar") ||
                    (
                      al_equal(s, "while") ||
                      (
                        al_equal(s, "loop") ||
                        (
                          al_equal(s, "dotimes") ||
                          (
                            al_equal(s, "catch-return") ||
                            (
                              al_equal(s, "return-val") ||
                              (
                                al_equal(s, "future") ||
                                (
                                  al_equal(s, "recv-match") ||
                                  (
                                    al_equal(s, "try") ||
                                    (
                                      al_equal(s, "xa-try") ||
                                      (
                                        al_equal(s, "throw") ||
                                        (
                                          al_equal(s, "newtype") ||
                                          (
                                            al_equal(s, "uniq") ||
                                            (
                                              al_equal(s, "if-let") ||
                                              (
                                                al_equal(s, "when-let") ||
                                                (
                                                  al_equal(s, "and-let*") ||
                                                  (
                                                    al_equal(s, "cond-let") ||
                                                    (
                                                      al_equal(s, "let-ok") ||
                                                      (
                                                        al_equal(s, "let-result") ||
                                                        (
                                                          al_equal(s, "let-some") ||
                                                          (
                                                            al_equal(s, "doto") ||
                                                            (
                                                              al_equal(s, "do-with") ||
                                                              (
                                                                al_equal(s, "as->") ||
                                                                (
                                                                  al_equal(s, "some->") ||
                                                                  (
                                                                    al_equal(s, "cond->") ||
                                                                    (
                                                                      al_equal(s, "->") ||
                                                                      (
                                                                        al_equal(s, "->>") ||
                                                                        (
                                                                          al_equal(s, "extern-c") ||
                                                                          (
                                                                            al_equal(s, "export-c") ||
                                                                            (
                                                                              al_equal(s, "law") ||
                                                                              (
                                                                                al_equal(s, "bidi-law") ||
                                                                                (al_equal(s, "verify-theorem") || (al_equal(s, "with-arena") || al_equal(s, "par-let")))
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
 * A trait method or constrained generic may never take the name of a builtin, special form, declaration
 * keyword, contract clause, or standard macro: the rewriter resolves calls by head name, so such a name
 * would silently redirect ordinary calls (contracts included) to an impl and model a program the compiler
 * never produces. Operator-shaped and reserved-prefix names are refused structurally, not by enumeration.
 */
export function xanT9cReservedNameP(nm: unknown): unknown {
  return al_or(
    xanReservedOpP(nm),
    () => (() => {
      const s = xanT9cLc(nm);
      return (
        al_equal(s, "type")
          ? true
          : (
            al_equal(s, "trait")
              ? true
              : (
                al_equal(s, "impl")
                  ? true
                  : (
                    al_equal(s, "result")
                      ? true
                      : (
                        al_equal(s, "->")
                          ? true
                          : (
                            al_equal(s, "&rest")
                              ? true
                              : (
                                al_equal(s, "_")
                                  ? true
                                  : (
                                    al_equal(s, "t")
                                      ? true
                                      : (
                                        al_equal(s, "nil")
                                          ? true
                                          : al_or(
                                            xanBuiltinTypeNameP(s),
                                            () => al_or(
                                              xanT9cSyntaxNameP(s),
                                              () => al_or(stringEqAt(s, 0n, "__"), () => al_bool((!(al_truthy(xanT9cHasLetterP(s, 0n))))))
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
  );
}

/**
 * True for an inline refinement type spelling `(T (>= result 0))`: a named base type followed by a
 * refinement predicate, read exactly as the compiler's return splitter reads it so a container type
 * such as `(list (list i64))` is never mistaken for one.
 */
export function xanT9cRefinedTyP(ty: unknown): boolean {
  return (
    pairp(ty)
      ? (
        al_truthy(xanProperListP(ty))
          ? (
            (xanProperListLen(ty) === 2n)
              ? (al_truthy(xanNameSymP(head(ty))) ? xanCcRetPredHeadP(head(tail(ty))) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Base type of a possibly inline-refined spelling: the refinement rides into the lowered function,
 * while every trait/impl signature comparison looks at the base type alone.
 */
export function xanT9cTyBase(ty: unknown): unknown {
  if (al_truthy(xanT9cRefinedTyP(ty))) {
    return head(ty);
  } else {
    return ty;
  }
}

/** A trait method parameter or return type is either the trait's own type variable or a modelled type. */
export function xanT9cMtypeOkP(ty: unknown, tvlc: unknown, mts: unknown): unknown {
  const b = xanT9cTyBase(ty);
  return al_or(
    (al_truthy(xanNameSymP(b)) ? al_equal(xanT9cLc(b), tvlc) : null),
    () => xanT9cModeledTypeP(b, mts)
  );
}

/** Validate a trait method's typed parameter list: unique names, no sigils, and only modelled or self types. */
export function xanT9cParseMparams(ps: unknown, tvlc: unknown, seen: unknown, acc: unknown, ctx: unknown, mts: unknown): unknown {
  if ((ps === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(ps))) {
    return xanErrCat("Malformed parameter list in ", ctx);
  } else {
    const p = head(ps);
    if ((!(pairp(p) &&
      al_truthy(xanProperListP(p)) &&
      (xanProperListLen(p) === 2n) &&
      al_truthy(xanNameSymP(head(p))) &&
      (!al_truthy(xanSymBangP(head(p))))))) {
      return xanErrCat("Every parameter must be a typed (name type) pair in ", ctx);
    } else if (seen.has(xanT9cLc(head(p)))) {
      return xanErrCat("Duplicate parameter in ", ctx);
    } else if (al_equal(xanT9cLc(head(p)), "result")) {
      return xanErrCat(
        "A trait method may not name a parameter result (result names the return value in contracts) in ",
        ctx
      );
    } else if ((!(al_truthy(xanT9cMtypeOkP(nth(1n, p), tvlc, mts))))) {
      return xanErrCat("Unmodelled trait method parameter type in ", ctx);
    } else {
      return xanT9cParseMparams(tail(ps), tvlc, mapPut(seen, xanT9cLc(head(p)), true), cons(p, acc), ctx, mts);
    }
  }
}

/** Collect the requires/ensures clauses of a trait method, refusing bodies and any capability annotation. */
export function xanT9cParseContracts(tail_2: unknown, acc: unknown, ctx: unknown): unknown {
  if ((tail_2 === null)) {
    return cons(true, reverse(acc));
  } else {
    const c = head(tail_2);
    if (al_truthy(xanCapFormP(c))) {
      return xanErrCat("Impure trait method: capability annotations are not allowed in ", ctx);
    } else if ((pairp(c) &&
      al_truthy(xanProperListP(c)) &&
      symbolp(head(c)) &&
      (al_eq(head(c), sym("requires")) || al_eq(head(c), sym("ensures"))))) {
      return xanT9cParseContracts(tail(tail_2), cons(c, acc), ctx);
    } else {
      return xanErrCat("Only requires/ensures clauses may follow the return type in ", ctx);
    }
  }
}

/** Supertraits a trait declares, canonical and in declaration order. */
export function xanT9cTrecSupers(trec: unknown): unknown {
  if ((al_len(trec) >= 4n)) {
    return al_at(trec, 3n);
  } else {
    return null;
  }
}

/** Default body of a trait method, or nil for a bodyless declaration an impl must supply. */
export function xanT9cMrecDefault(mrec: unknown): unknown {
  if ((al_len(mrec) >= 5n)) {
    return al_at(mrec, 4n);
  } else {
    return null;
  }
}

/** Validate one bodyless trait method spec and return its (vec name params ret contracts nil) record. */
export function xanT9cParseMethod(spec: unknown, tvlc: unknown, tname: unknown, mts: unknown): unknown {
  const ctx = ("trait method in trait " + al_str(tname));
  if ((!(pairp(spec) && al_truthy(xanProperListP(spec)) && (xanProperListLen(spec) >= 4n)))) {
    return xanErrCat("Malformed ", ctx);
  } else if ((!(al_truthy(xanNameSymP(head(spec))) &&
    (!al_truthy(xanSymBangP(head(spec)))) &&
    (!al_truthy(xanHasSlashP(al_str(head(spec)))))))) {
    return xanErrCat("Invalid method name in ", ctx);
  } else if (al_truthy(xanT9cReservedNameP(head(spec)))) {
    return xanErrCat("A trait method may not redefine a builtin or special name: ", al_str(head(spec)));
  } else if ((!(al_truthy(xanProperListP(nth(1n, spec)))))) {
    return xanErrCat("Malformed parameter list in ", (ctx + (": " + al_str(head(spec)))));
  } else if ((nth(1n, spec) === null)) {
    return xanErrCat("A trait method needs a receiver parameter in ", (ctx + (": " + al_str(head(spec)))));
  } else if ((!(al_truthy(xanArrowSymP(nth(2n, spec)))))) {
    return xanErrCat("Missing -> return type in ", (ctx + (": " + al_str(head(spec)))));
  } else if ((!(al_truthy(xanT9cMtypeOkP(nth(3n, spec), tvlc, mts))))) {
    return xanErrCat("Unmodelled trait method return type in ", (ctx + (": " + al_str(head(spec)))));
  } else {
    const mctx = (ctx + (": " + al_str(head(spec))));
    return xanLetOk(
      (pv(xanT9cParseMparams(nth(1n, spec), tvlc, new Map(), null, mctx, mts)))(cs(xanT9cParseContracts(tail(tail(tail(tail(spec)))), null, mctx))),
      (
        (!(al_equal(xanT9cLc(nth(1n, head(pv))), tvlc)))
          ? xanErrCat("A trait method must take the trait type as its first parameter in ", mctx)
          : cons(true, [head(spec), pv, nth(3n, spec), cs, null])
      )
    );
  }
}

/**
 * Validate one Wave-T11 default trait method `(def m ((x a) ...) -> R contract... body...)`. Its signature is
 * checked exactly as a bodyless spec; the body is kept so every impl that omits the method inherits it and
 * proves the trait's contracts at its own concrete type.
 */
export function xanT9cParseDefaultMethod(d: unknown, tvlc: unknown, tname: unknown, mts: unknown): unknown {
  const ctx = ("default method in trait " + al_str(tname));
  if ((!(al_truthy(xanProperListP(d)) && (xanProperListLen(d) >= 5n)))) {
    return xanErrCat("Malformed ", ctx);
  } else {
    return xanLetOk(
      (mr(xanT9cParseMethodSig(tail(d), tvlc, tname, mts, ctx)))(sp(xanT9cSplitImplTail(tail(tail(tail(tail(tail(d))))), null, (ctx + (": " + al_str(head(tail(d)))))))),
      cons(true, [al_at(mr, 0n), al_at(mr, 1n), al_at(mr, 2n), head(sp), tail(sp)])
    );
  }
}

/**
 * Shared signature check of a trait method, over the `(name params -> ret ...)` tail both the bodyless and
 * the default spellings share. It returns the record without contracts or body, which each caller fills in.
 */
export function xanT9cParseMethodSig(spec: unknown, tvlc: unknown, tname: unknown, mts: unknown, ctx: unknown): unknown {
  if ((!(pairp(spec) && al_truthy(xanProperListP(spec)) && (xanProperListLen(spec) >= 4n)))) {
    return xanErrCat("Malformed ", ctx);
  } else if ((!(symbolp(head(spec)) &&
    (!(head(spec) === null)) &&
    (!(al_eq(head(spec), true))) &&
    (!al_truthy(xanSymBangP(head(spec)))) &&
    (!al_truthy(xanHasSlashP(al_str(head(spec)))))))) {
    return xanErrCat("Invalid method name in ", ctx);
  } else if (al_truthy(xanT9cReservedNameP(head(spec)))) {
    return xanErrCat("A trait method may not redefine a builtin or special name: ", al_str(head(spec)));
  } else if ((!(al_truthy(xanProperListP(nth(1n, spec)))))) {
    return xanErrCat("Malformed parameter list in ", (ctx + (": " + al_str(head(spec)))));
  } else if ((nth(1n, spec) === null)) {
    return xanErrCat("A trait method needs a receiver parameter in ", (ctx + (": " + al_str(head(spec)))));
  } else if ((!(al_truthy(xanArrowSymP(nth(2n, spec)))))) {
    return xanErrCat("Missing -> return type in ", (ctx + (": " + al_str(head(spec)))));
  } else if ((!(al_truthy(xanT9cMtypeOkP(nth(3n, spec), tvlc, mts))))) {
    return xanErrCat("Unmodelled trait method return type in ", (ctx + (": " + al_str(head(spec)))));
  } else {
    const mctx = (ctx + (": " + al_str(head(spec))));
    return xanLetOk(
      (pv(xanT9cParseMparams(nth(1n, spec), tvlc, new Map(), null, mctx, mts)))(),
      (
        (!(al_equal(xanT9cLc(nth(1n, head(pv))), tvlc)))
          ? xanErrCat("A trait method must take the trait type as its first parameter in ", mctx)
          : cons(true, [head(spec), pv, nth(3n, spec)])
      )
    );
  }
}

/** Dispatch one trait member to the bodyless or the default-method parser. */
export function xanT9cParseTraitItem(spec: unknown, tvlc: unknown, tname: unknown, mts: unknown): unknown {
  if ((pairp(spec) &&
    al_truthy(xanProperListP(spec)) &&
    symbolp(head(spec)) &&
    al_truthy(xanDefHeadP(head(spec))))) {
    return xanT9cParseDefaultMethod(spec, tvlc, tname, mts);
  } else {
    return xanT9cParseMethod(spec, tvlc, tname, mts);
  }
}

/** Validate every method spec of a trait, refusing duplicate method names inside the declaration. */
export function xanT9cParseMethods(ms: unknown, tvlc: unknown, tname: unknown, seen: unknown, acc: unknown, mts: unknown): unknown {
  if ((ms === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (m(xanT9cParseTraitItem(head(ms), tvlc, tname, mts)))(),
      (
        seen.has(xanT9cLc(al_at(m, 0n)))
          ? xanErrCat("Duplicate trait method ", (al_str(al_at(m, 0n)) + (" in trait " + al_str(tname))))
          : xanT9cParseMethods(tail(ms), tvlc, tname, mapPut(seen, xanT9cLc(al_at(m, 0n)), true), cons(m, acc), mts)
      )
    );
  }
}

/** Register a trait's methods as globally unique call names so every trait call has exactly one owning trait. */
export function xanT9cRegMethods(ms: unknown, trlc: unknown, mmap: unknown): unknown {
  if ((ms === null)) {
    return cons(true, mmap);
  } else {
    const mlc = xanT9cLc(al_at(head(ms), 0n));
    if (mmap.has(mlc)) {
      return xanErrCat("Trait method name is not unique across traits: ", mlc);
    } else {
      return xanT9cRegMethods(tail(ms), trlc, mapPut(mmap, mlc, trlc));
    }
  }
}

/**
 * Validate one `:super` entry `(Eq a)`: the supertrait must already be declared and must be applied to the
 * declaring trait's own type variable, which keeps a supertrait graph acyclic by construction (a trait can
 * only name traits declared before it).
 */
export function xanT9cParseSuper(e: unknown, traits: unknown, tvlc: unknown, tname: unknown): unknown {
  if ((!(pairp(e) &&
    al_truthy(xanProperListP(e)) &&
    (xanProperListLen(e) === 2n) &&
    symbolp(head(e)) &&
    symbolp(nth(1n, e))))) {
    return xanErrCat("Malformed :super entry in trait ", al_str(tname));
  } else if ((!traits.has(xanT9cLc(head(e))))) {
    return xanErrCat("Undeclared supertrait in trait ", (al_str(tname) + (": " + al_str(head(e)))));
  } else if (al_equal(xanT9cLc(head(e)), xanT9cLc(tname))) {
    return xanErrCat("A trait may not be its own supertrait: ", al_str(tname));
  } else if ((!(al_equal(xanT9cLc(nth(1n, e)), tvlc)))) {
    return xanErrCat("A supertrait must be applied to the trait's own type parameter in ", al_str(tname));
  } else {
    return cons(true, xanT9cLc(head(e)));
  }
}

/** Collect every `:super` entry of one trait, refusing duplicates. */
export function xanT9cParseSupersLoop(es: unknown, traits: unknown, tvlc: unknown, tname: unknown, seen: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (sl(xanT9cParseSuper(head(es), traits, tvlc, tname)))(),
      (
        seen.has(sl)
          ? xanErrCat("Duplicate supertrait in trait ", (al_str(tname) + (": " + sl)))
          : xanT9cParseSupersLoop(tail(es), traits, tvlc, tname, mapPut(seen, sl, true), cons(sl, acc))
      )
    );
  }
}

/** Read a `:super` option in either the single `(Eq a)` or the grouped `((Eq a) (Show a))` spelling. */
export function xanT9cParseSupers(sv: unknown, traits: unknown, tvlc: unknown, tname: unknown): unknown {
  if ((!(pairp(sv) && al_truthy(xanProperListP(sv))))) {
    return xanErrCat("Malformed :super option in trait ", al_str(tname));
  } else if (symbolp(head(sv))) {
    return xanT9cParseSupersLoop([sv], traits, tvlc, tname, new Map(), null);
  } else {
    return xanT9cParseSupersLoop(sv, traits, tvlc, tname, new Map(), null);
  }
}

/** Add one trait and all of its supertraits to a bound set, bounded by `fuel` so no table can loop the walk. */
export function xanT9cSuperAdd(trlc: unknown, traits: unknown, acc: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return acc;
  } else if (al_truthy(xanTypeMemberP(trlc, acc))) {
    return acc;
  } else if ((!traits.has(trlc))) {
    return cons(trlc, acc);
  } else {
    return xanT9cSuperList(xanT9cTrecSupers((traits.get(trlc) ?? null)), traits, cons(trlc, acc), al_wrap((fuel - 1n)));
  }
}

/** Walk a list of supertraits during the closure. */
export function xanT9cSuperList(trlcs: unknown, traits: unknown, acc: unknown, fuel: unknown): unknown {
  if ((trlcs === null)) {
    return acc;
  } else {
    return xanT9cSuperList(tail(trlcs), traits, xanT9cSuperAdd(head(trlcs), traits, acc, fuel), fuel);
  }
}

/**
 * Transitive supertrait closure of a bound list: a bound on `Ord` grants every trait `Ord` declares as a
 * supertrait, so a supertrait method call inside a constrained generic is justified by the bound written.
 */
export function xanT9cSuperClosure(trlcs: unknown, traits: unknown): unknown {
  return reverse(xanT9cSuperList(trlcs, traits, null, 64n));
}

/**
 * Every concrete type carrying an impl of `trlc` must also carry one of each supertrait, so a trait call the
 * supertrait bound justifies always has a lowered target.
 */
export function xanT9cCheckSuperTypes(tys: unknown, sups: unknown, trlc: unknown, implset: unknown): unknown {
  if ((tys === null)) {
    return cons(true, null);
  } else if ((!(al_truthy(xanT9cHasAllImpls(sups, xanT9cTyKey(head(tys)), implset))))) {
    return xanErrCat("Missing supertrait impl for ", (trlc + (" at type " + xanT9cTyKey(head(tys)))));
  } else {
    return xanT9cCheckSuperTypes(tail(tys), sups, trlc, implset);
  }
}

/** Check the supertrait obligation of every declared trait against the program's impl set. */
export function xanT9cCheckSuperImpls(trkeys: unknown, traits: unknown, impltypes: unknown, implset: unknown): unknown {
  if ((trkeys === null)) {
    return cons(true, null);
  } else {
    const sups = xanT9cTrecSupers((traits.get(head(trkeys)) ?? null));
    if ((sups === null)) {
      return xanT9cCheckSuperImpls(tail(trkeys), traits, impltypes, implset);
    } else {
      return xanLetOk(
        (_c(xanT9cCheckSuperTypes(al_map_get_or(impltypes, head(trkeys), null), sups, head(trkeys), implset)))(),
        xanT9cCheckSuperImpls(tail(trkeys), traits, impltypes, implset)
      );
    }
  }
}

/** Validate a (trait (Name a) [:super ...] method ...) declaration and register its globally unique method names. */
export function xanT9cAddTrait(f: unknown, traits: unknown, mmap: unknown, mts: unknown): unknown {
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  const rest = (pairp(tail(f)) ? tail(tail(f)) : null);
  const supP = (
    pairp(rest) &&
    (symbolp(head(rest)) && (al_equal(xanT9cLc(head(rest)), ":super") && pairp(tail(rest))))
  );
  const supV = (al_truthy(supP) ? head(tail(rest)) : null);
  const ms = (al_truthy(supP) ? tail(tail(rest)) : rest);
  if ((!(pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) === 2n) &&
    symbolp(head(hdr)) &&
    symbolp(nth(1n, hdr))))) {
    return cons(null, "Invalid trait header: expected (trait (Name a) method ...)");
  } else if (((head(hdr) === null) ||
    al_eq(head(hdr), true) ||
    al_truthy(xanSymBangP(head(hdr))) ||
    al_truthy(xanHasSlashP(al_str(head(hdr)))) ||
    al_truthy(xanDeclReservedTypeNameP(xanT9cLc(head(hdr)))))) {
    return xanErrCat("Invalid trait name: ", al_str(head(hdr)));
  } else if (((nth(1n, hdr) === null) ||
    al_eq(nth(1n, hdr), true) ||
    al_truthy(xanSymBangP(nth(1n, hdr))) ||
    al_truthy(xanHasSlashP(al_str(nth(1n, hdr)))) ||
    al_truthy(xanBuiltinTypeNameP(xanT9cLc(nth(1n, hdr)))))) {
    return xanErrCat("Invalid trait type parameter in trait ", al_str(head(hdr)));
  } else if (traits.has(xanT9cLc(head(hdr)))) {
    return xanErrCat("Duplicate trait declaration: ", al_str(head(hdr)));
  } else if ((ms === null)) {
    return xanErrCat("Trait declares no methods: ", al_str(head(hdr)));
  } else {
    return xanLetOk(
      (sups(
        (
          al_truthy(supP)
            ? xanT9cParseSupers(supV, traits, xanT9cLc(nth(1n, hdr)), head(hdr))
            : cons(true, null)
        )
      ))(
        mr(xanT9cParseMethods(ms, xanT9cLc(nth(1n, hdr)), head(hdr), new Map(), null, mts)),
        nm(xanT9cRegMethods(mr, xanT9cLc(head(hdr)), mmap))
      ),
      cons(true, cons(mapPut(traits, xanT9cLc(head(hdr)), [head(hdr), nth(1n, hdr), mr, sups]), nm))
    );
  }
}

/** Look up one method record of a trait by its canonical name. */
export function xanT9cFindMethod(ms: unknown, mlc: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_equal(xanT9cLc(al_at(head(ms), 0n)), mlc)) {
    return head(ms);
  } else {
    return xanT9cFindMethod(tail(ms), mlc);
  }
}

/** Compare an impl member's typed parameters against the trait's, requiring identical names and substituted types. */
export function xanT9cParamsMatchP(ips: unknown, tps: unknown, tvlc: unknown, tylc: unknown): unknown {
  if (((ips === null) && (tps === null))) {
    return true;
  } else if (((ips === null) || (tps === null))) {
    return null;
  } else if ((!(pairp(head(ips)) &&
    al_truthy(xanProperListP(head(ips))) &&
    ((xanProperListLen(head(ips)) === 2n) ||
      ((xanProperListLen(head(ips)) === 3n) && al_truthy(xanCcRetPredHeadP(nth(2n, head(ips)))))) &&
    symbolp(head(head(ips))) &&
    al_truthy(xanT9cTypeExprP(nth(1n, head(ips))))))) {
    return null;
  } else if ((!(al_equal(xanT9cLc(head(head(ips))), xanT9cLc(head(head(tps))))))) {
    return null;
  } else if ((!(al_equal(xanT9cTyKey(nth(1n, head(ips))), (al_equal(xanT9cTyKey(nth(1n, head(tps))), tvlc) ? tylc : xanT9cTyKey(nth(1n, head(tps)))))))) {
    return null;
  } else {
    return xanT9cParamsMatchP(tail(ips), tail(tps), tvlc, tylc);
  }
}

/** Split an impl member's tail into its contract clauses and its body, refusing capability annotations. */
export function xanT9cSplitImplTail(tail_2: unknown, acc: unknown, ctx: unknown): unknown {
  if ((tail_2 === null)) {
    return xanErrCat("Empty impl method body in ", ctx);
  } else if (al_truthy(xanCapFormP(head(tail_2)))) {
    return xanErrCat("Impure trait method: capability annotations are not allowed in ", ctx);
  } else if ((pairp(head(tail_2)) &&
    al_truthy(xanProperListP(head(tail_2))) &&
    symbolp(head(head(tail_2))) &&
    (al_eq(head(head(tail_2)), sym("requires")) ||
      al_eq(head(head(tail_2)), sym("ensures")) ||
      al_eq(head(head(tail_2)), sym("decreases"))))) {
    return xanT9cSplitImplTail(tail(tail_2), cons(head(tail_2), acc), ctx);
  } else {
    return cons(true, cons(reverse(acc), tail_2));
  }
}

/** Tests whether a parameter list binds the name `result`, which a contract reads as the return value. */
export function xanT9cBindsResultP(ps: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if ((pairp(head(ps)) &&
    symbolp(head(head(ps))) &&
    (!(head(head(ps)) === null)) &&
    al_equal(xanT9cLc(head(head(ps))), "result"))) {
    return true;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)) && al_equal(xanT9cLc(head(ps)), "result"))) {
    return true;
  } else {
    return xanT9cBindsResultP(tail(ps));
  }
}

/** Validate one impl member against its trait method spec and return its lowered record. */
export function xanT9cParseImplDef(d: unknown, trec: unknown, trlc: unknown, tylc: unknown, tname: unknown): unknown {
  const ctx = ("impl (" + (al_str(tname) + (" " + (tylc + ")"))));
  if ((!(pairp(d) &&
    al_truthy(xanProperListP(d)) &&
    (xanProperListLen(d) >= 6n) &&
    symbolp(head(d)) &&
    al_eq(head(d), sym("def"))))) {
    return xanErrCat("Every member must be a plain typed (def ...) method in ", ctx);
  } else if ((!al_truthy(xanNameSymP(head(tail(d)))))) {
    return xanErrCat("An impl method may not carry type parameters in ", ctx);
  } else if ((xanT9cFindMethod(al_at(trec, 2n), xanT9cLc(head(tail(d)))) === null)) {
    return xanErrCat("Unknown trait method in ", (ctx + (": " + al_str(head(tail(d))))));
  } else {
    const mrec = xanT9cFindMethod(al_at(trec, 2n), xanT9cLc(head(tail(d))));
    const mctx = (ctx + (": " + al_str(head(tail(d)))));
    const ps = nth(2n, d);
    const tvlc = xanT9cLc(al_at(trec, 1n));
    if ((!al_truthy(xanProperListP(ps)))) {
      return xanErrCat("Malformed parameter list in ", mctx);
    } else if (al_truthy(xanT9cBindsResultP(ps))) {
      return xanErrCat(
        "An impl method may not name a parameter result (result names the return value in contracts) in ",
        mctx
      );
    } else if ((!(al_truthy(xanT9cParamsMatchP(ps, al_at(mrec, 1n), tvlc, tylc))))) {
      return xanErrCat("Impl method signature does not match its trait method in ", mctx);
    } else if ((!(al_truthy(xanArrowSymP(nth(3n, d)))))) {
      return xanErrCat("Missing -> return type in ", mctx);
    } else if ((!(al_equal(xanT9cTyKey(xanT9cTyBase(nth(4n, d))), (() => {
      const b = xanT9cTyBase(al_at(mrec, 2n));
      if (al_equal(xanT9cTyKey(b), tvlc)) {
        return tylc;
      } else {
        return xanT9cTyKey(b);
      }
    })())))) {
      return xanErrCat("Impl method return type does not match its trait method in ", mctx);
    } else {
      return xanLetOk(
        (sp(xanT9cSplitImplTail(tail(tail(tail(tail(tail(d))))), null, mctx)))(),
        cons(
          true,
          [
            head(tail(d)),
            ps,
            nth(4n, d),
            xanAppendFast(al_at(mrec, 3n), head(sp)),
            tail(sp),
            xanT9cImplName(trlc, tylc, xanT9cLc(head(tail(d))))
          ]
        )
      );
    }
  }
}

/** Validate every member of an impl block and index the lowered records by trait, type, and method. */
export function xanT9cParseImplDefs(ds: unknown, trec: unknown, trlc: unknown, tylc: unknown, tname: unknown, seen: unknown, implmeth: unknown): unknown {
  if ((ds === null)) {
    return cons(true, cons(seen, implmeth));
  } else {
    return xanLetOk(
      (r(xanT9cParseImplDef(head(ds), trec, trlc, tylc, tname)))(),
      (() => {
        const mlc = xanT9cLc(al_at(r, 0n));
        if (seen.has(mlc)) {
          return xanErrCat("Duplicate impl method ", (mlc + (" for " + tylc)));
        } else {
          return xanT9cParseImplDefs(tail(ds), trec, trlc, tylc, tname, mapPut(seen, mlc, true), mapPut(implmeth, xanT9cMethKey(trlc, tylc, mlc), r));
        }
      })()
    );
  }
}

/**
 * Verify that an impl block implements every method its trait declares, failing closed on a missing one.
 * A method the trait gives a Wave-T11 default body may be omitted: the default is instantiated instead.
 */
export function xanT9cCheckComplete(ms: unknown, seen: unknown, trlc: unknown, tylc: unknown): unknown {
  if ((ms === null)) {
    return cons(true, null);
  } else if ((seen.has(xanT9cLc(al_at(head(ms), 0n))) || (!(xanT9cMrecDefault(head(ms)) === null)))) {
    return xanT9cCheckComplete(tail(ms), seen, trlc, tylc);
  } else {
    return xanErrCat(
      "Missing impl method ",
      (xanT9cLc(al_at(head(ms), 0n)) + (" for " + (trlc + (" " + tylc))))
    );
  }
}

/**
 * Instantiate every default method an impl block omitted at that impl's concrete type, so the lowered
 * function the trait call resolves to exists and carries the trait's own contracts at that type.
 */
export function xanT9cFillDefaults(ms: unknown, seen: unknown, trlc: unknown, tylc: unknown, tyexpr: unknown, tvlc: unknown, implmeth: unknown, mts: unknown): unknown {
  if ((ms === null)) {
    return cons(true, implmeth);
  } else {
    const m = head(ms);
    const mlc = xanT9cLc(al_at(m, 0n));
    const body = xanT9cMrecDefault(m);
    if ((seen.has(mlc) || (body === null))) {
      return xanT9cFillDefaults(tail(ms), seen, trlc, tylc, tyexpr, tvlc, implmeth, mts);
    } else {
      const tymap = mapPut(new Map(), tvlc, tyexpr);
      const rec = [
        al_at(m, 0n),
        xanT9cSubstParams(al_at(m, 1n), tymap, null, mts),
        xanT9cSubstTy(al_at(m, 2n), tymap),
        xanT9cSubstBodyList(al_at(m, 3n), tymap, null, mts),
        xanT9cSubstBodyList(body, tymap, null, mts),
        xanT9cImplName(trlc, tylc, mlc)
      ];
      return xanT9cFillDefaults(tail(ms), seen, trlc, tylc, tyexpr, tvlc, mapPut(implmeth, xanT9cMethKey(trlc, tylc, mlc), rec), mts);
    }
  }
}

/** Append one concrete type to a trait's impl list, keeping monomorphization deterministic. */
export function xanT9cAddImplType(impltypes: unknown, trlc: unknown, ty: unknown): unknown {
  return mapPut(impltypes, trlc, xanAppendFast(al_map_get_or(impltypes, trlc, null), [ty]));
}

/** Validate an (impl (Trait Type) def ...) block and lower each member into a verifiable __xat_impl_ function. */
export function xanT9cAddImpl(f: unknown, traits: unknown, implset: unknown, implmeth: unknown, impltypes: unknown, mts: unknown): unknown {
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  const ds = (pairp(tail(f)) ? tail(tail(f)) : null);
  if ((!(pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) === 2n) &&
    symbolp(head(hdr))))) {
    return cons(null, "Invalid impl header: expected (impl (Trait Type) def ...)");
  } else if ((!traits.has(xanT9cLc(head(hdr))))) {
    return xanErrCat("Impl for undeclared trait: ", al_str(head(hdr)));
  } else if ((!(al_truthy(xanT9cEnvTypeP(nth(1n, hdr), mts))))) {
    return xanErrCat("Unmodelled trait type in impl of ", al_str(head(hdr)));
  } else if (implset.has(xanT9cImplKey(xanT9cLc(head(hdr)), xanT9cTyKey(nth(1n, hdr))))) {
    return xanErrCat("Duplicate impl: ", xanT9cImplKey(xanT9cLc(head(hdr)), xanT9cTyKey(nth(1n, hdr))));
  } else if ((ds === null)) {
    return xanErrCat("Impl block declares no methods: ", al_str(head(hdr)));
  } else {
    const trlc = xanT9cLc(head(hdr));
    const tylc = xanT9cTyKey(nth(1n, hdr));
    const trec = (traits.get(trlc) ?? null);
    return xanLetOk(
      (pr(xanT9cParseImplDefs(ds, trec, trlc, tylc, head(hdr), new Map(), implmeth)))(
        _c(xanT9cCheckComplete(al_at(trec, 2n), head(pr), trlc, tylc)),
        fm(xanT9cFillDefaults(al_at(trec, 2n), head(pr), trlc, tylc, nth(1n, hdr), xanT9cLc(al_at(trec, 1n)), tail(pr), mts))
      ),
      cons(
        true,
        [
          mapPut(implset, xanT9cImplKey(trlc, tylc), true),
          fm,
          xanT9cAddImplType(impltypes, trlc, (symbolp(nth(1n, hdr)) ? stringToSymbol(tylc) : nth(1n, hdr)))
        ]
      )
    );
  }
}

/**
 * Nesting depth of a type expression, the measure Wave-T11 caps when it monomorphizes a parameterized impl
 * on demand, so `(Ord (list a))` can never build an unbounded tower of list types.
 */
export function xanT9cTyDepth(ty: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xanProperListP(ty))))) {
    return 0n;
  } else {
    return al_wrap((1n + xanT9cTyDepthList(tail(ty), 0n)));
  }
}

/** Deepest component of a container type expression. */
export function xanT9cTyDepthList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const d = xanT9cTyDepth(head(xs));
    return xanT9cTyDepthList(tail(xs), ((d > acc) ? d : acc));
  }
}

/** Deepest type a parameterized impl may be monomorphized at. */
export function xanT9cPimplDepthCap(): unknown {
  return 16n;
}

/** Most monomorphic instances of parameterized impls one program may demand. */
export function xanT9cPimplCap(): unknown {
  return 64n;
}

/**
 * True for the Wave-T11 parameterized impl spelling `(impl ((a Ord)) (Ord (list a)) def ...)`, whose first
 * element is a constraint list rather than the `(Trait Type)` header of a plain impl.
 */
export function xanT9cPimplFormP(f: unknown): unknown {
  return (
    pairp(tail(f))
      ? (
        pairp(head(tail(f)))
          ? (al_truthy(xanProperListP(head(tail(f)))) ? pairp(head(head(tail(f)))) : null)
          : null
      )
      : null
  );
}

/**
 * True when every type parameter a parameterized impl binds really occurs in the type it implements, so no
 * instance is ever selected with an unsolved parameter.
 */
export function xanT9cTvsAllUsedP(tvs: unknown, tmpl: unknown): unknown {
  if ((tvs === null)) {
    return true;
  } else if ((!(al_truthy(xanTypeMemberP(xanT9cLc(head(tvs)), xanT9cTyTvs(tmpl, tvs, null)))))) {
    return null;
  } else {
    return xanT9cTvsAllUsedP(tail(tvs), tmpl);
  }
}

/** Validate one parameterized impl and return its (vec trlc tyvars bounds template defs trait-sym) record. */
export function xanT9cParsePimpl(f: unknown, traits: unknown): unknown {
  const cps = head(tail(f));
  const hdr = (pairp(tail(tail(f))) ? nth(2n, f) : null);
  const ds = (pairp(tail(tail(f))) ? tail(tail(tail(f))) : null);
  if ((!(pairp(hdr) &&
    al_truthy(xanProperListP(hdr)) &&
    (xanProperListLen(hdr) === 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null))))) {
    return cons(
      null,
      "Invalid parameterized impl header: expected (impl ((a Trait)) (Trait (list a)) def ...)"
    );
  } else if ((!traits.has(xanT9cLc(head(hdr))))) {
    return xanErrCat("Impl for undeclared trait: ", al_str(head(hdr)));
  } else if ((ds === null)) {
    return xanErrCat("Impl block declares no methods: ", al_str(head(hdr)));
  } else {
    return xanLetOk(
      (hv(xanT9cParseGhdr(cps, traits, head(hdr), new Map(), null, null, null)))(),
      (() => {
        const tvs = al_at(hv, 0n);
        const tmpl = nth(1n, hdr);
        if ((!(al_at(hv, 2n) === null))) {
          return cons(null, "A parameterized impl may not bind an effect parameter");
        } else if ((tvs === null)) {
          return cons(null, "A parameterized impl must bind at least one constrained type parameter");
        } else if ((!(pairp(tmpl) && al_truthy(xanT9cTypeExprP(tmpl))))) {
          return xanErrCat("A parameterized impl needs a container type in impl of ", al_str(head(hdr)));
        } else if ((!(al_truthy(xanT9cTvsAllUsedP(tvs, tmpl))))) {
          return xanErrCat("Every type parameter must occur in the implemented type in impl of ", al_str(head(hdr)));
        } else {
          return xanLetOk(
            (pr(xanT9cParseImplDefs(ds, (traits.get(xanT9cLc(head(hdr))) ?? null), xanT9cLc(head(hdr)), xanT9cTyKey(tmpl), head(hdr), new Map(), new Map())))(_c(xanT9cCheckComplete(al_at((traits.get(xanT9cLc(head(hdr))) ?? null), 2n), head(pr), xanT9cLc(head(hdr)), xanT9cTyKey(tmpl)))),
            cons(true, [xanT9cLc(head(hdr)), tvs, al_at(hv, 1n), tmpl, ds, head(hdr)])
          );
        }
      })()
    );
  }
}

/**
 * Overlap key of a parameterized impl: its trait plus the head and arity of the type it implements. Two
 * impls sharing one would both match a single concrete type, so the later one is refused.
 */
export function xanT9cPimplKey(pi: unknown): unknown {
  return (al_at(pi, 0n) + "|" + xanT9cTyHead(al_at(pi, 3n)) + "/" + al_str(xanProperListLen(al_at(pi, 3n))));
}

/** Reject a second parameterized impl whose type could match the same concrete types as an earlier one. */
export function xanT9cCheckPimplOverlap(pis: unknown, seen: unknown): unknown {
  if ((pis === null)) {
    return cons(true, null);
  } else if (seen.has(xanT9cPimplKey(head(pis)))) {
    return xanErrCat("Overlapping parameterized impls for ", xanT9cPimplKey(head(pis)));
  } else {
    return xanT9cCheckPimplOverlap(tail(pis), mapPut(seen, xanT9cPimplKey(head(pis)), true));
  }
}

/** True when every type parameter of a parameterized impl was solved by matching its type. */
export function xanT9cBmCompleteP(tvs: unknown, bm: unknown): unknown {
  if ((tvs === null)) {
    return true;
  } else if ((!bm.has(xanT9cLc(head(tvs))))) {
    return null;
  } else {
    return xanT9cBmCompleteP(tail(tvs), bm);
  }
}

/**
 * True when every solved type argument of a parameterized impl implements the bounds declared on it, so an
 * instance is built only where each element type already carries the impls its methods will call.
 */
export function xanT9cBoundsOkP(tvs: unknown, trs: unknown, bm: unknown, implset: unknown): unknown {
  if (((tvs === null) || (trs === null))) {
    return true;
  } else if ((!(al_truthy(xanT9cHasAllImpls(head(trs), xanT9cTyKey((bm.get(xanT9cLc(head(tvs))) ?? null)), implset))))) {
    return null;
  } else {
    return xanT9cBoundsOkP(tail(tvs), tail(trs), bm, implset);
  }
}

/**
 * Substitute solved type arguments through one impl member, covering its parameter types, its return type
 * and every type position its contracts and body hold.
 */
export function xanT9cSubstDef(d: unknown, tymap: unknown, tvs: unknown, mts: unknown): unknown {
  if ((!(pairp(d) &&
    al_truthy(xanProperListP(d)) &&
    (xanProperListLen(d) >= 4n) &&
    al_truthy(xanProperListP(nth(2n, d)))))) {
    return d;
  } else {
    return cons(
      head(d),
      cons(
        head(tail(d)),
        cons(
          xanT9cSubstParams(nth(2n, d), tymap, null, mts),
          xanT9cSubstTail(tail(tail(tail(d))), tymap, tvs, mts)
        )
      )
    );
  }
}

/** Substitute through every member of a parameterized impl block. */
export function xanT9cSubstDefs(ds: unknown, tymap: unknown, tvs: unknown, mts: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    return xanT9cSubstDefs(tail(ds), tymap, tvs, mts, cons(xanT9cSubstDef(head(ds), tymap, tvs, mts), acc));
  }
}

/**
 * Monomorphize one parameterized impl at one demanded concrete type, or leave the tables untouched when the
 * type does not match its template or its element types do not carry the bounds it declares.
 */
export function xanT9cPimplTry(pi: unknown, ty: unknown, traits: unknown, implset: unknown, implmeth: unknown, impltypes: unknown, genkeys: unknown, mts: unknown): unknown {
  if ((genkeys.has(xanT9cImplKey(al_at(pi, 0n), xanT9cTyKey(ty))) ||
    (xanT9cTyDepth(ty) > xanT9cPimplDepthCap()))) {
    return cons(true, null);
  } else {
    const u = xanT9cUnifyTy(al_at(pi, 3n), ty, al_at(pi, 1n), new Map());
    if (((head(u) === null) ||
      (!(al_truthy(xanT9cBmCompleteP(al_at(pi, 1n), tail(u))))) ||
      (!(al_equal(xanT9cTyKey(xanT9cSubstTy(al_at(pi, 3n), tail(u))), xanT9cTyKey(ty)))) ||
      (!(al_truthy(xanT9cBoundsOkP(al_at(pi, 1n), al_at(pi, 2n), tail(u), implset)))))) {
      return cons(true, null);
    } else if (implset.has(xanT9cImplKey(al_at(pi, 0n), xanT9cTyKey(ty)))) {
      return xanErrCat(
        "Overlapping parameterized and concrete impls for ",
        xanT9cImplKey(al_at(pi, 0n), xanT9cTyKey(ty))
      );
    } else {
      return xanT9cAddImpl(cons(
        sym("impl"),
        cons([al_at(pi, 5n), ty], xanT9cSubstDefs(al_at(pi, 4n), tail(u), al_at(pi, 1n), mts, null))
      ), traits, implset, implmeth, impltypes, mts);
    }
  }
}

/** Try every demanded type against one parameterized impl, accumulating the instances it produces. */
export function xanT9cPimplTys(pi: unknown, tys: unknown, traits: unknown, st: unknown, mts: unknown): unknown {
  if ((tys === null)) {
    return cons(true, st);
  } else {
    return xanLetOk(
      (r(xanT9cPimplTry(pi, head(tys), traits, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 6n), mts)))(),
      ((r === null) ? xanT9cPimplTys(pi, tail(tys), traits, st, mts) : ((al_at(st, 3n) >= xanT9cPimplCap()) ? cons(null, "Too many monomorphic instances of parameterized impls (limit 64)") : xanT9cPimplTys(pi, tail(tys), traits, [
        al_at(r, 0n),
        al_at(r, 1n),
        al_at(r, 2n),
        al_wrap((al_at(st, 3n) + 1n)),
        true,
        cons(cons(al_at(pi, 0n), xanT9cTyKey(head(tys))), al_at(st, 5n)),
        mapPut(al_at(st, 6n), xanT9cImplKey(al_at(pi, 0n), xanT9cTyKey(head(tys))), true)
      ], mts)))
    );
  }
}

/** One monomorphization round over every parameterized impl. */
export function xanT9cPimplRound(pis: unknown, tys: unknown, traits: unknown, st: unknown, mts: unknown): unknown {
  if ((pis === null)) {
    return cons(true, st);
  } else {
    return xanLetOk(
      (r(xanT9cPimplTys(head(pis), tys, traits, st, mts)))(),
      xanT9cPimplRound(tail(pis), tys, traits, r, mts)
    );
  }
}

/**
 * Monomorphize parameterized impls to a fixed point: each round may make a deeper type instantiable (an
 * `(Ord (list a))` impl gives `(list i64)` an impl, which the next round turns into `(list (list i64))`),
 * and the rounds stop at the depth cap or as soon as one adds nothing.
 */
export function xanT9cPimplFix(pis: unknown, tys: unknown, traits: unknown, st: unknown, mts: unknown, fuel: unknown): unknown {
  if (((pis === null) || (fuel <= 0n))) {
    return cons(true, st);
  } else {
    return xanLetOk(
      (r(xanT9cPimplRound(pis, tys, traits, [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), null, al_at(st, 5n), al_at(st, 6n)], mts)))(),
      (
        (al_at(r, 4n) === null)
          ? cons(true, r)
          : xanT9cPimplFix(pis, tys, traits, r, mts, al_wrap((fuel - 1n)))
      )
    );
  }
}

/**
 * Record one candidate receiver type and, so a nested instance can be built from the inside out, every
 * container type nested inside it.
 */
export function xanT9cDemandAdd(ty: unknown, acc: unknown): unknown {
  if (((!pairp(ty)) || (!al_truthy(xanT9cTypeExprP(ty))) || al_truthy(xanT9cTyMemP(ty, acc)))) {
    return acc;
  } else {
    return xanT9cDemandAddList(tail(ty), cons(ty, acc));
  }
}

/** Walk the components of a collected type, recording the container types nested in it. */
export function xanT9cDemandAddList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xanT9cDemandAddList(tail(xs), xanT9cDemandAdd(head(xs), acc));
  }
}

/**
 * Collect every container type expression a program mentions, the only receiver types a trait call can
 * resolve to. Over-collection is harmless: a candidate that matches no template, or whose element types
 * carry no impl, simply builds nothing.
 */
export function xanT9cCollectDemand(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    if (vecp(e)) {
      return xanT9cCollectDemand(xanT9cPushVec(e, al_wrap((al_len(e) - 1n)), tail(stk)), acc);
    } else if ((!pairp(e))) {
      return xanT9cCollectDemand(tail(stk), acc);
    } else if ((!al_truthy(xanProperListP(e)))) {
      return xanT9cCollectDemand(cons(head(e), cons(tail(e), tail(stk))), acc);
    } else {
      return xanT9cCollectDemand(xanRevAppend(e, tail(stk)), (al_truthy(xanT9cContainerTyP(e)) ? xanT9cDemandAdd(e, acc) : acc));
    }
  }
}

/** True for a readable container type expression, the shape a parameterized impl's template can match. */
export function xanT9cContainerTyP(e: unknown): unknown {
  return (
    al_truthy(xanT9cTypeExprP(e))
      ? (() => {
        const h = xanT9cTyHead(e);
        return (al_equal(h, "list") || (al_equal(h, "vec") || (al_equal(h, "pvec") || al_equal(h, "pair"))));
      })()
      : null
  );
}

/** Detect a &rest parameter, which monomorphization does not model. */
export function xanT9cRestParamP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((symbolp(head(ps)) && al_equal(xanT9cLc(head(ps)), "&rest"))) {
    return true;
  } else {
    return xanT9cRestParamP(tail(ps));
  }
}

/** Validate one type parameter's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds. */
export function xanT9cParseTraitBounds(ts: unknown, traits: unknown, seen: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else {
    const tr = head(ts);
    if ((!al_truthy(xanNameSymP(tr)))) {
      return xanErrCat("Malformed trait constraint in ", ctx);
    } else if ((!traits.has(xanT9cLc(tr)))) {
      return xanErrCat("Undeclared trait constraint in ", (ctx + (": " + al_str(tr))));
    } else if (seen.has(xanT9cLc(tr))) {
      return xanErrCat("Duplicate trait constraint in ", (ctx + (": " + al_str(tr))));
    } else {
      const tlc = xanT9cLc(tr);
      return xanT9cParseTraitBounds(tail(ts), traits, mapPut(seen, tlc, true), ctx, cons(tlc, acc));
    }
  }
}

/**
 * Trait bounds of one constrained type parameter, closed under supertraits: writing `(a Ord)` where `Ord`
 * declares `:super (Eq a)` bounds `a` by both, so a supertrait method call on `a` is justified and every
 * monomorphic instance is built only at types implementing the whole chain.
 */
export function xanT9cParseBoundsClosed(ts: unknown, traits: unknown, ctx: unknown): unknown {
  return xanLetOk(
    (bs(xanT9cParseTraitBounds(ts, traits, new Map(), ctx, null)))(),
    cons(true, xanT9cSuperClosure(bs, traits))
  );
}

/** Validate the parameters of a constrained generic header: every value parameter carries one or more trait bounds. */
export function xanT9cParseGhdr(ps: unknown, traits: unknown, gname: unknown, seen: unknown, tvs: unknown, trs: unknown, eps: unknown): unknown {
  if ((ps === null)) {
    return cons(true, [reverse(tvs), reverse(trs), reverse(eps)]);
  } else {
    const p = head(ps);
    const ctx = ("constrained generic " + al_str(gname));
    if ((symbolp(p) && al_truthy(xanSymBangP(p)))) {
      if ((!al_truthy(xanEffVarP(p)))) {
        return xanErrCat("Invalid effect parameter in ", ctx);
      } else if (seen.has(xanT9cLc(p))) {
        return xanErrCat("Duplicate effect parameter in ", ctx);
      } else {
        return xanT9cParseGhdr(tail(ps), traits, gname, mapPut(seen, xanT9cLc(p), true), tvs, trs, cons(p, eps));
      }
    } else if (symbolp(p)) {
      return xanErrCat("Every value type parameter must carry a trait constraint in ", ctx);
    } else if ((!(pairp(p) && al_truthy(xanProperListP(p)) && (xanProperListLen(p) >= 2n) && symbolp(head(p))))) {
      return xanErrCat("Malformed type parameter constraint in ", ctx);
    } else if (((head(p) === null) ||
      al_eq(head(p), true) ||
      al_truthy(xanSymBangP(head(p))) ||
      al_truthy(xanHasSlashP(al_str(head(p)))) ||
      al_truthy(xanBuiltinTypeNameP(xanT9cLc(head(p)))))) {
      return xanErrCat("Invalid constrained type parameter in ", ctx);
    } else if (seen.has(xanT9cLc(head(p)))) {
      return xanErrCat("Duplicate type parameter in ", ctx);
    } else {
      return xanLetOk(
        (bnds(xanT9cParseBoundsClosed(tail(p), traits, ctx)))(),
        xanT9cParseGhdr(tail(ps), traits, gname, mapPut(seen, xanT9cLc(head(p)), true), cons(head(p), tvs), cons(bnds, trs), eps)
      );
    }
  }
}

/** Validate a constrained generic def and return its (vec head name tyvars traits eparams params tail) record. */
export function xanT9cParseGeneric(f: unknown, traits: unknown): unknown {
  const hdr = head(tail(f));
  const gname = xanT9cHdrName(hdr);
  const ps = nth(2n, f);
  if (((gname === null) || al_eq(gname, true) || al_truthy(xanHasSlashP(al_str(gname))))) {
    return cons(null, "Invalid constrained generic function name");
  } else if (al_truthy(xanT9cReservedNameP(gname))) {
    return xanErrCat("A constrained generic may not redefine a builtin or special name: ", al_str(gname));
  } else if ((!al_truthy(xanProperListP(ps)))) {
    return xanErrCat("Malformed parameter list in constrained generic ", al_str(gname));
  } else if (al_truthy(xanT9cRestParamP(ps))) {
    return xanErrCat("&rest is not supported in constrained generic ", al_str(gname));
  } else {
    return xanLetOk(
      (hv(xanT9cParseGhdr(tail(hdr), traits, gname, new Map(), null, null, null)))(),
      cons(true, [head(f), gname, al_at(hv, 0n), al_at(hv, 1n), al_at(hv, 2n), ps, tail(tail(tail(f)))])
    );
  }
}

/**
 * Unwrap an inline refined scalar return type `(T pred)` to `T` only when `T` is a modelled type or a
 * type variable in `tvs`, so parameterized types such as `(vec (or i64 str))` are never misread as refinements.
 */
export function xanT9cRetRefP(rt: unknown, tvs: unknown, mts: unknown): unknown {
  return (
    pairp(rt)
      ? (
        al_truthy(xanProperListP(rt))
          ? (
            (xanProperListLen(rt) === 2n)
              ? (
                symbolp(head(rt))
                  ? (
                    pairp(head(tail(rt)))
                      ? al_or(
                        xanT9cModeledTypeP(head(rt), mts),
                        () => ((!(tvs === null)) ? xanT9cMemberLcP(head(rt), tvs) : null)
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

/** Unwrap an inline refined scalar return type `(T pred)` to its base symbol `T`, leaving other shapes untouched. */
export function xanT9cRetBase(rt: unknown, tvs: unknown, mts: unknown): unknown {
  if (al_truthy(xanT9cRetRefP(rt, tvs, mts))) {
    return head(rt);
  } else {
    return rt;
  }
}

/**
 * Declared return type of a plain def form, container types included, or nil when it declares none or is
 * itself parameterized: a parametric def is typed from its signature record, never from an open return type.
 */
export function xanT9cDefRet(f: unknown, mts: unknown): unknown {
  const tail_2 = tail(tail(tail(f)));
  if ((pairp(tail_2) &&
    al_truthy(xanArrowSymP(head(tail_2))) &&
    pairp(tail(tail_2)) &&
    symbolp(head(tail(f))))) {
    const base = xanT9cRetBase(head(tail(tail_2)), null, mts);
    if (al_truthy(xanT9cTypeExprP(base))) {
      return base;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** A struct field spec must be a typed (name type) pair before its operator names can be derived. */
export function xanT9cFieldspecsOkP(es: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((!pairp(es))) {
    return null;
  } else if ((!(pairp(head(es)) &&
    al_truthy(xanProperListP(head(es))) &&
    (xanProperListLen(head(es)) >= 2n) &&
    symbolp(head(head(es)))))) {
    return null;
  } else {
    return xanT9cFieldspecsOkP(tail(es));
  }
}

/** Accessor names a data variant's fields introduce. */
export function xanT9cVarFieldNames(vlc: unknown, fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    return xanT9cVarFieldNames(vlc, tail(fs), cons(stringToSymbol((vlc + "-" + xanT9cLc(head(head(fs))))), acc));
  }
}

/**
 * Every call head a data declaration introduces: variant constructors, their predicates, and their accessors.
 * An unrecognized variant shape fails the whole program closed rather than leaving a capturable name.
 */
export function xanT9cDataNames(vars: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return cons(true, acc);
  } else if ((symbolp(head(vars)) && (!(head(vars) === null)))) {
    return xanT9cDataNames(tail(vars), cons(stringToSymbol((xanT9cLc(head(vars)) + "-p")), cons(head(vars), acc)));
  } else if ((pairp(head(vars)) &&
    al_truthy(xanProperListP(head(vars))) &&
    symbolp(head(head(vars))) &&
    al_truthy(xanT9cFieldspecsOkP(tail(head(vars)))))) {
    const vlc = xanT9cLc(head(head(vars)));
    return xanT9cDataNames(tail(vars), xanT9cVarFieldNames(vlc, tail(head(vars)), cons(stringToSymbol((vlc + "-p")), cons(head(head(vars)), acc))));
  } else {
    return cons(null, "Unsupported data variant shape in a program that declares traits");
  }
}

/**
 * Every call head a top-level declaration introduces, so no trait method or generic can capture one.
 * Declaration shapes this check cannot read fail closed: silence here would hand the rewriter a free name.
 */
export function xanT9cDeclNames(f: unknown): unknown {
  const hd = head(f);
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  const nm = xanT9cHdrName(hdr);
  const rest = (pairp(tail(f)) ? tail(tail(f)) : null);
  if ((nm === null)) {
    return cons(true, null);
  } else if (al_eq(hd, sym("data"))) {
    return xanT9cDataNames(rest, [nm, stringToSymbol((xanT9cLc(nm) + "-p"))]);
  } else if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")))) {
    if (al_truthy(xanT9cFieldspecsOkP(rest))) {
      return cons(true, cons(nm, xanStructOpSyms(nm, rest)));
    } else {
      return cons(null, "Unsupported struct field shape in a program that declares traits");
    }
  } else {
    return cons(true, [nm]);
  }
}

/** Names a module body contributes to the top level once it is flattened or imported unqualified. */
export function xanT9cModuleNames(body: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return cons(true, acc);
  } else {
    const f = head(body);
    if ((!(pairp(f) && al_truthy(xanProperListP(f)) && symbolp(head(f))))) {
      return xanT9cModuleNames(tail(body), acc);
    } else if ((al_eq(head(f), sym("export")) || al_eq(head(f), sym("export-c")))) {
      return xanT9cModuleNames(tail(body), xanRevAppend(tail(f), acc));
    } else if ((al_truthy(xanDefHeadP(head(f))) ||
      al_eq(head(f), sym("struct")) ||
      al_eq(head(f), sym("defstruct")) ||
      al_eq(head(f), sym("data")) ||
      al_eq(head(f), sym("type")) ||
      al_eq(head(f), sym("extern-c")))) {
      return xanLetOk(ns(xanT9cDeclNames(f))(), xanT9cModuleNames(tail(body), xanRevAppend(ns, acc)));
    } else {
      return xanT9cModuleNames(tail(body), acc);
    }
  }
}

/** Record declaration-introduced names in the clash table with no return type, so they only ever fail closed. */
export function xanT9cAddDeclNames(syms: unknown, defret: unknown): unknown {
  if ((syms === null)) {
    return defret;
  } else {
    return xanT9cAddDeclNames(tail(syms), (symbolp(head(syms)) ? mapPut(defret, xanT9cLc(head(syms)), cons(null, null)) : defret));
  }
}

/** Collect every trait, impl, constrained generic, and plain def return type in one pass over the top level. */
export function xanT9cCollectLoop(forms: unknown, traits: unknown, mmap: unknown, implset: unknown, implmeth: unknown, impltypes: unknown, gmap: unknown, defret: unknown, smap: unknown, mts: unknown): unknown {
  if ((forms === null)) {
    return cons(true, [traits, mmap, implset, implmeth, impltypes, gmap, defret, smap]);
  } else {
    const f = head(forms);
    if ((!(pairp(f) && al_truthy(xanProperListP(f)) && symbolp(head(f))))) {
      return xanT9cCollectLoop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts);
    } else if (al_eq(head(f), sym("trait"))) {
      return xanLetOk(
        (tr(xanT9cAddTrait(f, traits, mmap, mts)))(),
        xanT9cCollectLoop(tail(forms), head(tr), tail(tr), implset, implmeth, impltypes, gmap, defret, smap, mts)
      );
    } else if ((al_eq(head(f), sym("impl")) && al_truthy(xanT9cPimplFormP(f)))) {
      return xanT9cCollectLoop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts);
    } else if (al_eq(head(f), sym("impl"))) {
      return xanLetOk(
        (ir(xanT9cAddImpl(f, traits, implset, implmeth, impltypes, mts)))(),
        xanT9cCollectLoop(tail(forms), traits, mmap, al_at(ir, 0n), al_at(ir, 1n), al_at(ir, 2n), gmap, defret, smap, mts)
      );
    } else if ((al_eq(head(f), sym("struct")) ||
      al_eq(head(f), sym("defstruct")) ||
      al_eq(head(f), sym("data")) ||
      al_eq(head(f), sym("type")) ||
      al_eq(head(f), sym("extern-c")) ||
      al_eq(head(f), sym("export")) ||
      al_eq(head(f), sym("export-c")) ||
      al_eq(head(f), sym("import")))) {
      return xanLetOk(
        (ns(
          (
            (al_eq(head(f), sym("export")) || al_eq(head(f), sym("export-c")))
              ? cons(true, tail(f))
              : xanT9cDeclNames(f)
          )
        ))(),
        xanT9cCollectLoop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, xanT9cAddDeclNames(ns, defret), smap, mts)
      );
    } else if (al_eq(head(f), sym("module"))) {
      return xanLetOk(
        (ns(xanT9cModuleNames(tail(tail(f)), null)))(),
        xanT9cCollectLoop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, xanT9cAddDeclNames(cons(xanT9cHdrName(head(tail(f))), ns), defret), smap, mts)
      );
    } else if ((al_truthy(xanDefHeadP(head(f))) &&
      (xanProperListLen(f) >= 4n) &&
      al_truthy(xanT9cConstrainedHdrP(head(tail(f)))))) {
      return xanLetOk(
        (g(xanT9cParseGeneric(f, traits)))(),
        (
          gmap.has(xanT9cLc(al_at(g, 1n)))
            ? xanErrCat("Duplicate constrained generic: ", al_str(al_at(g, 1n)))
            : xanT9cCollectLoop(tail(forms), traits, mmap, implset, implmeth, impltypes, mapPut(gmap, xanT9cLc(al_at(g, 1n)), g), defret, smap, mts)
        )
      );
    } else if ((al_truthy(xanDefHeadP(head(f))) &&
      (xanProperListLen(f) >= 4n) &&
      (!(xanT9cHdrName(head(tail(f))) === null)))) {
      return xanT9cCollectLoop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, mapPut(defret, xanT9cLc(xanT9cHdrName(head(tail(f)))), xanT9cDefRet(f, mts)), xanT9cAddSig(f, smap, mts), mts);
    } else {
      return xanT9cCollectLoop(tail(forms), traits, mmap, implset, implmeth, impltypes, gmap, defret, smap, mts);
    }
  }
}

/** Collect and validate every parameterized impl template of a program, in declaration order. */
export function xanT9cCollectPimpls(forms: unknown, traits: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(forms);
    if ((!(pairp(f) &&
      al_truthy(xanProperListP(f)) &&
      symbolp(head(f)) &&
      al_eq(head(f), sym("impl")) &&
      al_truthy(xanT9cPimplFormP(f))))) {
      return xanT9cCollectPimpls(tail(forms), traits, acc);
    } else {
      return xanLetOk(
        (pi(xanT9cParsePimpl(f, traits)))(),
        xanT9cCollectPimpls(tail(forms), traits, cons(pi, acc))
      );
    }
  }
}

/**
 * Emit the lowered functions of every impl the monomorphization fixpoint generated, in the order it built
 * them, so an instance of a parameterized impl is verified exactly like a hand-written one.
 */
export function xanT9cEmitGeninsts(pairs: unknown, gt: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return cons(true, reverse(acc));
  } else {
    const trlc = head(head(pairs));
    const tylc = tail(head(pairs));
    const trec = (xanT9cGtTraits(gt).get(trlc) ?? null);
    return xanLetOk(
      (ds(xanT9cEmitImpl(al_at(trec, 2n), trlc, tylc, xanT9cGtImplmeth(gt), gt, null)))(),
      xanT9cEmitGeninsts(tail(pairs), gt, xanRevAppend(ds, acc))
    );
  }
}

/**
 * Type variables of a plain parametric def header, effect variables excluded; nil when the header holds a
 * shape this pass does not read, which leaves the definition without a signature and its calls untyped.
 */
export function xanT9cHdrTvs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!al_truthy(xanNameSymP(head(xs))))) {
    return null;
  } else if (al_truthy(xanSymBangP(head(xs)))) {
    return xanT9cHdrTvs(tail(xs), acc);
  } else {
    return xanT9cHdrTvs(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Index one plain parametric def's signature, so a call through it types its result from the call site:
 * `(singletons xs nil)` on a `(list i64)` yields `(list (list i64))`, the receiver its caller dispatches on.
 */
export function xanT9cAddSig(f: unknown, smap: unknown, mts: unknown): unknown {
  const hdr = head(tail(f));
  const nm = xanT9cHdrName(hdr);
  const tvs = ((pairp(hdr) && al_truthy(xanProperListP(hdr))) ? xanT9cHdrTvs(tail(hdr), null) : null);
  const ps = nth(2n, f);
  const tail_2 = tail(tail(tail(f)));
  const rt = (
    (pairp(tail_2) && al_truthy(xanArrowSymP(head(tail_2))) && pairp(tail(tail_2)))
      ? xanT9cRetBase(head(tail(tail_2)), tvs, mts)
      : null
  );
  if (((nm === null) ||
    (tvs === null) ||
    (rt === null) ||
    (!al_truthy(xanProperListP(ps))) ||
    (!al_truthy(xanT9cTypeExprP(rt))))) {
    return smap;
  } else {
    return mapPut(smap, xanT9cLc(nm), [tvs, ps, rt]);
  }
}

/** Refuse a trait method or generic whose name is also an ordinary definition, which would make a call ambiguous. */
export function xanT9cCheckNameClashes(keys: unknown, other: unknown, what: unknown): unknown {
  if ((keys === null)) {
    return cons(true, null);
  } else if (other.has(head(keys))) {
    return xanErrCat((what + " name collides with another definition: "), head(keys));
  } else {
    return xanT9cCheckNameClashes(tail(keys), other, what);
  }
}

/** Prefix one concrete type onto every tuple of the remaining constraints. */
export function xanT9cTupleCons(ty: unknown, rest: unknown, acc: unknown): unknown {
  if ((rest === null)) {
    return acc;
  } else {
    return xanT9cTupleCons(ty, tail(rest), cons(cons(ty, head(rest)), acc));
  }
}

/** Join one constraint's impl types with the tuples of the remaining constraints. */
export function xanT9cTupleJoin(tys: unknown, rest: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xanT9cTupleJoin(tail(tys), rest, xanT9cTupleCons(head(tys), rest, acc));
  }
}

/** Filter a candidate concrete type list to those that also appear in `other`, preserving order. */
export function xanT9cFilterTypes(tys: unknown, other: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else if (al_truthy(xanT9cTyMemP(head(tys), other))) {
    return xanT9cFilterTypes(tail(tys), other, cons(head(tys), acc));
  } else {
    return xanT9cFilterTypes(tail(tys), other, acc);
  }
}

/** Concrete types implementing every trait in `tr-list`, in declaration order of the first trait. */
export function xanT9cIntersectTypesLoop(trs: unknown, impltypes: unknown, cur: unknown): unknown {
  if (((trs === null) || (cur === null))) {
    return cur;
  } else {
    return xanT9cIntersectTypesLoop(tail(trs), impltypes, xanT9cFilterTypes(cur, al_map_get_or(impltypes, head(trs), null), null));
  }
}

/** Concrete types satisfying all trait bounds of one constrained type parameter. */
export function xanT9cIntersectTypes(trList: unknown, impltypes: unknown): unknown {
  if ((trList === null)) {
    return null;
  } else {
    return xanT9cIntersectTypesLoop(tail(trList), impltypes, al_map_get_or(impltypes, head(trList), null));
  }
}

/** Cartesian product of the impl types satisfying each constraint: the exact set of instances that must be verified. */
export function xanT9cTuples(trs: unknown, impltypes: unknown): unknown {
  if ((trs === null)) {
    return [null];
  } else {
    return xanT9cTupleJoin(xanT9cIntersectTypes(head(trs), impltypes), xanT9cTuples(tail(trs), impltypes), null);
  }
}

/** Every constraint set of a generic needs at least one concrete type implementing all its traits. */
export function xanT9cCheckConstraints(trs: unknown, impltypes: unknown, gname: unknown): unknown {
  if ((trs === null)) {
    return cons(true, null);
  } else if ((xanT9cIntersectTypes(head(trs), impltypes) === null)) {
    return xanErrCat("Missing impl for trait constraint ", (head(head(trs)) + (" of " + al_str(gname))));
  } else {
    return xanT9cCheckConstraints(tail(trs), impltypes, gname);
  }
}

/** Bind a generic's type variables to one concrete tuple for substitution. */
export function xanT9cBindTymap(tvs: unknown, tys: unknown, acc: unknown): unknown {
  if (((tvs === null) || (tys === null))) {
    return acc;
  } else {
    return xanT9cBindTymap(tail(tvs), tail(tys), mapPut(acc, xanT9cLc(head(tvs)), head(tys)));
  }
}

/** Substitute concrete types for type variables inside one type expression. */
export function xanT9cSubstTy(ty: unknown, tymap: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_map_get_or(tymap, xanT9cLc(ty), ty);
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)))) {
    return xanT9cSubstTyList(ty, tymap, null);
  } else {
    return ty;
  }
}

/** Substitute inside each element of a compound type expression. */
export function xanT9cSubstTyList(tys: unknown, tymap: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xanT9cSubstTyList(tail(tys), tymap, cons(xanT9cSubstTy(head(tys), tymap), acc));
  }
}

/** Substitute type variables in a typed or inline-refined parameter list, leaving parameter names untouched. */
export function xanT9cSubstParams(ps: unknown, tymap: unknown, acc: unknown, mts: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xanT9cSubstParams(tail(ps), tymap, cons(
      ((pairp(p) && al_truthy(xanProperListP(p)) && (xanProperListLen(p) === 2n) && symbolp(head(p))) ? [head(p), xanT9cSubstTy(nth(1n, p), tymap)] : ((pairp(p) && al_truthy(xanProperListP(p)) && (xanProperListLen(p) === 3n) && symbolp(head(p))) ? [head(p), xanT9cSubstTy(nth(1n, p), tymap), xanT9cSubstBody(nth(2n, p), tymap, mts)] : p)),
      acc
    ), mts);
  }
}

/** Substitute type variables in typed let binders, the only type positions a body can hold besides lambdas. */
export function xanT9cSubstBinds(bs: unknown, tymap: unknown, acc: unknown, mts: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const b = head(bs);
    return xanT9cSubstBinds(tail(bs), tymap, cons(
      (
        (pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) === 2n))
          ? [
            (
              (pairp(head(b)) &&
                al_truthy(xanProperListP(head(b))) &&
                (xanProperListLen(head(b)) === 2n) &&
                symbolp(head(head(b))))
                ? [head(head(b)), xanT9cSubstTy(nth(1n, head(b)), tymap)]
                : head(b)
            ),
            xanT9cSubstBody(nth(1n, b), tymap, mts)
          ]
          : b
      ),
      acc
    ), mts);
  }
}

/**
 * Substitute type variables in the type positions of a body expression, never touching value symbols so a
 * binder that happens to share a type variable's name keeps its meaning.
 */
export function xanT9cSubstBody(e: unknown, tymap: unknown, mts: unknown): unknown {
  if ((!pairp(e))) {
    return e;
  } else if ((!al_truthy(xanProperListP(e)))) {
    return e;
  } else if ((!symbolp(head(e)))) {
    return xanT9cSubstBodyList(e, tymap, null, mts);
  } else if (al_eq(head(e), sym("quote"))) {
    return e;
  } else if (((al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
    (xanProperListLen(e) >= 3n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return cons(
      head(e),
      cons(
        xanT9cSubstBinds(head(tail(e)), tymap, null, mts),
        xanT9cSubstBodyList(tail(tail(e)), tymap, null, mts)
      )
    );
  } else if (((al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
    (xanProperListLen(e) >= 4n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return cons(
      head(e),
      cons(
        xanT9cSubstParams(head(tail(e)), tymap, null, mts),
        cons(
          xanT9cSubstBody(nth(2n, e), tymap, mts),
          xanT9cSubstBodyList(tail(tail(tail(e))), tymap, null, mts)
        )
      )
    );
  } else if ((al_eq(head(e), sym("lambda")) &&
    (xanProperListLen(e) >= 3n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return cons(
      head(e),
      cons(
        xanT9cSubstParams(head(tail(e)), tymap, null, mts),
        xanT9cSubstTail(tail(tail(e)), tymap, null, mts)
      )
    );
  } else {
    return xanT9cSubstBodyList(e, tymap, null, mts);
  }
}

/** Substitute inside each element of a body form list. */
export function xanT9cSubstBodyList(es: unknown, tymap: unknown, acc: unknown, mts: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xanT9cSubstBodyList(tail(es), tymap, cons(xanT9cSubstBody(head(es), tymap, mts), acc), mts);
  }
}

/** Substitute type variables across a def tail, covering plain and refined return types and body type positions. */
export function xanT9cSubstTail(tail_2: unknown, tymap: unknown, tvs: unknown, mts: unknown): unknown {
  if ((pairp(tail_2) && al_truthy(xanArrowSymP(head(tail_2))) && pairp(tail(tail_2)))) {
    const rt = head(tail(tail_2));
    return cons(
      head(tail_2),
      cons(
        (
          al_truthy(xanT9cRetRefP(rt, tvs, mts))
            ? [xanT9cSubstTy(head(rt), tymap), xanT9cSubstBody(head(tail(rt)), tymap, mts)]
            : xanT9cSubstTy(rt, tymap)
        ),
        xanT9cSubstBodyList(tail(tail(tail_2)), tymap, null, mts)
      )
    );
  } else {
    return xanT9cSubstBodyList(tail_2, tymap, null, mts);
  }
}

/** Declared return base type of a constrained generic, before substitution. */
export function xanT9cGret(g: unknown, mts: unknown): unknown {
  const tail_2 = al_at(g, 6n);
  if ((pairp(tail_2) && al_truthy(xanArrowSymP(head(tail_2))) && pairp(tail(tail_2)))) {
    return xanT9cRetBase(head(tail(tail_2)), al_at(g, 2n), mts);
  } else {
    return null;
  }
}

/**
 * Total builtin predicates whose result is a boolean, keeping common receivers inferable. `and`/`or` are
 * deliberately absent: they return their last operand, not a boolean, so inferring bool from them is unsound.
 */
export function xanT9cBoolOpP(s: unknown): unknown {
  return (
    al_equal(s, "not") ||
    (
      al_equal(s, "null") ||
      (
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
                      (al_equal(s, "fx<=") || (al_equal(s, "fx>=") || (al_equal(s, "equal") || al_equal(s, "eq"))))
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

/** Total builtin operators whose result is an exact integer. */
export function xanT9cIntOpP(s: unknown): unknown {
  return (
    al_equal(s, "fx+") ||
    (
      al_equal(s, "fx-") ||
      (
        al_equal(s, "fx*") ||
        (
          al_equal(s, "fxand") ||
          (
            al_equal(s, "fxor") ||
            (
              al_equal(s, "fxxor") ||
              (
                al_equal(s, "fxshl") ||
                (
                  al_equal(s, "fxshr") ||
                  (al_equal(s, "len") || (al_equal(s, "string-length") || al_equal(s, "char-code")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Total builtin operators whose result is a string. */
export function xanT9cStrOpP(s: unknown): unknown {
  return (al_equal(s, "cat") || (al_equal(s, "str") || al_equal(s, "string-append")));
}

/** Membership test over a list of type variables by canonical name. */
export function xanT9cMemberLcP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(xanT9cLc(x), xanT9cLc(head(xs)))) {
    return true;
  } else {
    return xanT9cMemberLcP(x, tail(xs));
  }
}

/**
 * Exact integer arithmetic is i64-typed only when every operand is already known to be an integer, so a float
 * or unknown operand never selects an impl.
 */
export function xanT9cRingOpP(s: unknown): unknown {
  return (al_equal(s, "+") || (al_equal(s, "-") || al_equal(s, "*")));
}

/** True when every argument expression statically types as i64 (an empty list counts), so a ring op stays i64. */
export function xanT9cAllI64P(args: unknown, env: unknown, gt: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if ((!pairp(args))) {
    return null;
  } else {
    const ty = xanT9cTypeof(head(args), env, gt);
    return (
      (!(ty === null))
        ? (al_equal(xanT9cLc(ty), "i64") ? xanT9cAllI64P(tail(args), env, gt) : null)
        : null
    );
  }
}

/**
 * Static type of an expression restricted to the modelled types an impl may be selected on; a container or
 * unknown type leaves the receiver unresolved, which fails the trait call closed.
 */
export function xanT9cTypeof(e: unknown, env: unknown, gt: unknown): unknown {
  const ty = xanT9cFtypeof(e, env, gt);
  if (al_truthy(xanT9cEnvTypeP(ty, xanT9cGtMts(gt)))) {
    return ty;
  } else {
    return null;
  }
}

/**
 * Full static type of an expression, container types included: what `car`, `cdr`, `at` and `vec-ref` read
 * back out of a `(list T)`, `(vec T)`, `(vec T N)` or `(pair A B)`, and what solves a generic's type
 * arguments. Anything unknown stays nil, so every consumer of a type still fails closed.
 */
export function xanT9cFtypeof(e: unknown, env: unknown, gt: unknown): unknown {
  if (numberp(e)) {
    if (al_truthy(xanBigintLitP(e))) {
      return sym("int");
    } else {
      return sym("i64");
    }
  } else if (stringp(e)) {
    return sym("str");
  } else if (al_eq(e, true)) {
    return sym("bool");
  } else if ((e === null)) {
    return null;
  } else if (symbolp(e)) {
    return al_map_get_or(env, xanT9cLc(e), null);
  } else if ((!pairp(e))) {
    return null;
  } else if ((!al_truthy(xanProperListP(e)))) {
    return null;
  } else if ((!symbolp(head(e)))) {
    return null;
  } else {
    return xanT9cFtypeofCall(e, env, gt);
  }
}

/** Homogeneous list literals supply the element type for a generic parameter `(list T)`. */
export function xanT9cListElements(xs: unknown, ty: unknown, env: unknown, gt: unknown): unknown {
  if ((xs === null)) {
    return [sym("list"), ty];
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!(al_equal(ty, xanT9cFtypeof(head(xs), env, gt))))) {
    return null;
  } else {
    return xanT9cListElements(tail(xs), ty, env, gt);
  }
}

/**
 * Return type of a call: trait methods and generics resolve through their records, known functions through their
 * declared return type or signature, container reads through their receiver, and total builtins through a table.
 */
export function xanT9cFtypeofCall(e: unknown, env: unknown, gt: unknown): unknown {
  const hd = head(e);
  const hlc = xanT9cLc(head(e));
  if (xanT9cGtMmap(gt).has(hlc)) {
    const trec = (xanT9cGtTraits(gt).get((xanT9cGtMmap(gt).get(hlc) ?? null)) ?? null);
    const mrec = xanT9cFindMethod(al_at(trec, 2n), hlc);
    if ((mrec === null)) {
      return null;
    } else if ((!(al_equal(xanT9cLc(al_at(mrec, 2n)), xanT9cLc(al_at(trec, 1n)))))) {
      return al_at(mrec, 2n);
    } else if ((!pairp(tail(e)))) {
      return null;
    } else {
      return xanT9cTypeof(head(tail(e)), env, gt);
    }
  } else if (xanT9cGtGmap(gt).has(hlc)) {
    const g = (xanT9cGtGmap(gt).get(hlc) ?? null);
    const sol = xanT9cSolve(g, tail(e), env, gt);
    if ((head(sol) === null)) {
      return null;
    } else {
      const rt = xanT9cSubstTy(xanT9cGret(g, xanT9cGtMts(gt)), xanT9cBindTymap(al_at(g, 2n), tail(sol), new Map()));
      if (al_truthy(xanT9cTypeExprP(rt))) {
        return rt;
      } else {
        return null;
      }
    }
  } else if (xanT9cGtSmap(gt).has(hlc)) {
    return xanT9cSigRet((xanT9cGtSmap(gt).get(hlc) ?? null), tail(e), env, gt);
  } else if (xanT9cGtRmap(gt).has(hlc)) {
    return (xanT9cGtRmap(gt).get(hlc) ?? null);
  } else if ((al_eq(hd, sym("list")) && pairp(tail(e)))) {
    const ty = xanT9cFtypeof(head(tail(e)), env, gt);
    if (al_truthy(ty)) {
      return xanT9cListElements(tail(tail(e)), ty, env, gt);
    } else {
      return null;
    }
  } else if (al_truthy(xanT9cBoolOpP(hlc))) {
    return sym("bool");
  } else if (al_truthy(xanT9cIntOpP(hlc))) {
    return sym("i64");
  } else if (al_truthy(xanT9cStrOpP(hlc))) {
    return sym("str");
  } else if ((al_truthy(xanT9cRingOpP(hlc)) && pairp(tail(e)) && al_truthy(xanT9cAllI64P(tail(e), env, gt)))) {
    return sym("i64");
  } else if (((xanProperListLen(e) === 2n) && (al_equal(hlc, "car") || al_equal(hlc, "cdr")))) {
    const rty = xanT9cFtypeof(head(tail(e)), env, gt);
    if (al_equal(hlc, "car")) {
      return xanT9cCarTy(rty);
    } else {
      return xanT9cCdrTy(rty);
    }
  } else if (((xanProperListLen(e) === 3n) && (al_equal(hlc, "at") || al_equal(hlc, "vec-ref")))) {
    return xanT9cVecElemTy(xanT9cFtypeof(head(tail(e)), env, gt));
  } else if ((al_eq(hd, sym("if")) && (xanProperListLen(e) === 4n))) {
    const a = xanT9cFtypeof(nth(2n, e), env, gt);
    const b = xanT9cFtypeof(nth(3n, e), env, gt);
    if (((!(a === null)) && (!(b === null)) && al_equal(xanT9cLc(a), xanT9cLc(b)))) {
      return a;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Result type of a call to a plain parametric def: its declared return type with every type parameter the
 * argument types solve substituted in, or nil while one stays open, exactly as the compiler's `xa-tr-inst-ret`.
 */
export function xanT9cSigRet(sig: unknown, args: unknown, env: unknown, gt: unknown): unknown {
  if ((!(xanProperListLen(args) === xanProperListLen(al_at(sig, 1n))))) {
    return null;
  } else {
    const u = xanT9cUnifyParams(al_at(sig, 1n), args, al_at(sig, 0n), new Map(), env, gt);
    if ((head(u) === null)) {
      return null;
    } else {
      const rt = xanT9cSubstTy(al_at(sig, 2n), tail(u));
      if ((al_truthy(xanT9cTypeExprP(rt)) && (xanT9cTyTvs(rt, al_at(sig, 0n), null) === null))) {
        return rt;
      } else {
        return null;
      }
    }
  }
}

/**
 * Lowercase names of the type variables of `tvs` a type expression mentions, so a constraint carried by a
 * container element is checked and an unsolved parameter is detected.
 */
export function xanT9cTyTvs(ty: unknown, tvs: unknown, acc: unknown): unknown {
  if (al_truthy(xanNameSymP(ty))) {
    if ((al_truthy(xanT9cMemberLcP(ty, tvs)) && (!(al_truthy(xanTypeMemberP(xanT9cLc(ty), acc)))))) {
      return cons(xanT9cLc(ty), acc);
    } else {
      return acc;
    }
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)))) {
    return xanT9cTyTvsList(ty, tvs, acc);
  } else {
    return acc;
  }
}

/** Component walk of `xan-t9c-ty-tvs`. */
export function xanT9cTyTvsList(xs: unknown, tvs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xanT9cTyTvsList(tail(xs), tvs, xanT9cTyTvs(head(xs), tvs, acc));
  }
}

/**
 * Bind type variables by matching one declared type against one inferred type, position by position, keeping
 * the first binding of each variable. Unknown components and shape mismatches bind nothing, so a type the
 * resolver cannot see through leaves its parameter unsolved and the call fails closed.
 */
export function xanT9cUnifyTy(pty: unknown, aty: unknown, tvs: unknown, bm: unknown): unknown {
  if ((aty === null)) {
    return cons(true, bm);
  } else if ((symbolp(pty) && (!(pty === null)) && al_truthy(xanT9cMemberLcP(pty, tvs)))) {
    const lc = xanT9cLc(pty);
    if ((bm.has(lc) && (!(al_equal(xanT9cTyKey((bm.get(lc) ?? null)), xanT9cTyKey(aty)))))) {
      return cons(null, "Inconsistent type arguments at a parameter position");
    } else if (bm.has(lc)) {
      return cons(true, bm);
    } else {
      return cons(true, mapPut(bm, lc, aty));
    }
  } else if (symbolp(pty)) {
    return cons(true, bm);
  } else if ((pairp(pty) &&
    al_truthy(xanProperListP(pty)) &&
    pairp(aty) &&
    al_truthy(xanProperListP(aty)) &&
    (xanProperListLen(pty) === xanProperListLen(aty)) &&
    symbolp(head(pty)) &&
    symbolp(head(aty)) &&
    al_equal(xanT9cLc(head(pty)), xanT9cLc(head(aty))))) {
    return xanT9cUnifyTyList(tail(pty), tail(aty), tvs, bm);
  } else {
    return cons(true, bm);
  }
}

/** Component walk of `xan-t9c-unify-ty`. */
export function xanT9cUnifyTyList(ps: unknown, as: unknown, tvs: unknown, bm: unknown): unknown {
  if (((ps === null) || (as === null))) {
    return cons(true, bm);
  } else {
    return xanLetOk(
      (b1(xanT9cUnifyTy(head(ps), head(as), tvs, bm)))(),
      xanT9cUnifyTyList(tail(ps), tail(as), tvs, b1)
    );
  }
}

/** Unify every declared parameter type of a signature with the inferred type of its argument. */
export function xanT9cUnifyParams(ps: unknown, args: unknown, tvs: unknown, bm: unknown, env: unknown, gt: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return cons(true, bm);
  } else {
    return xanLetOk(
      (b1(xanT9cUnifyTy(xanT9cParamType(head(ps)), xanT9cFtypeof(head(args), env, gt), tvs, bm)))(),
      xanT9cUnifyParams(tail(ps), tail(args), tvs, b1, env, gt)
    );
  }
}

/** Extract the declared type from a typed `(name ty)` or inline-refined `(name ty pred)` parameter, or nil. */
export function xanT9cParamType(p: unknown): unknown {
  if ((pairp(p) &&
    al_truthy(xanProperListP(p)) &&
    symbolp(head(p)) &&
    al_truthy((() => {
      const n = xanProperListLen(p);
      return (al_bool((n === 2n)) || al_bool((n === 3n)));
    })()))) {
    return nth(1n, p);
  } else {
    return null;
  }
}

/**
 * Match declared parameter types against inferred argument types, binding each type variable consistently.
 * A parameter typed at a bare type variable must have an argument whose modelled type is known, exactly as
 * before; a parameter typed at a container of type variables is unified structurally, so `(xs (list a))`
 * solves `a` from a `(list i64)` argument and an unseen shape simply leaves the variable unsolved.
 */
export function xanT9cSolveLoop(ps: unknown, args: unknown, env: unknown, gt: unknown, tvs: unknown, bm: unknown, gname: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return cons(true, bm);
  } else {
    const pty = xanT9cParamType(head(ps));
    if ((symbolp(pty) && (!(pty === null)) && al_truthy(xanT9cMemberLcP(pty, tvs)))) {
      const tvlc = xanT9cLc(pty);
      const aty = xanT9cTypeof(head(args), env, gt);
      if ((aty === null)) {
        return xanErrCat("Cannot infer the concrete type of an argument to constrained generic ", gname);
      } else if ((bm.has(tvlc) && (!(al_equal(xanT9cTyKey((bm.get(tvlc) ?? null)), xanT9cTyKey(aty)))))) {
        return xanErrCat("Inconsistent type arguments for constrained generic ", gname);
      } else {
        return xanT9cSolveLoop(tail(ps), tail(args), env, gt, tvs, mapPut(bm, tvlc, aty), gname);
      }
    } else if ((xanT9cTyTvs(pty, tvs, null) === null)) {
      return xanT9cSolveLoop(tail(ps), tail(args), env, gt, tvs, bm, gname);
    } else {
      const u = xanT9cUnifyTy(pty, xanT9cFtypeof(head(args), env, gt), tvs, bm);
      if ((head(u) === null)) {
        return xanErrCat("Inconsistent type arguments for constrained generic ", gname);
      } else {
        return xanT9cSolveLoop(tail(ps), tail(args), env, gt, tvs, tail(u), gname);
      }
    }
  }
}

/** True when `tylc` implements every trait in `tr-list`. */
export function xanT9cHasAllImpls(trList: unknown, tylc: unknown, implset: unknown): unknown {
  if ((trList === null)) {
    return true;
  } else if ((!(implset.has(xanT9cImplKey(head(trList), tylc))))) {
    return null;
  } else {
    return xanT9cHasAllImpls(tail(trList), tylc, implset);
  }
}

/** Order a solved binding into header order, checking every solution implements every trait bound on it. */
export function xanT9cOrderSol(tvs: unknown, trs: unknown, bm: unknown, gt: unknown, gname: unknown, acc: unknown): unknown {
  if ((tvs === null)) {
    return cons(true, reverse(acc));
  } else if ((!bm.has(xanT9cLc(head(tvs))))) {
    return xanErrCat("Unresolved type parameter in call to constrained generic ", gname);
  } else if ((!(al_truthy(xanT9cHasAllImpls(head(trs), xanT9cTyKey((bm.get(xanT9cLc(head(tvs))) ?? null)), xanT9cGtImplset(gt)))))) {
    return xanErrCat("Missing impl for the type argument of constrained generic ", gname);
  } else {
    return xanT9cOrderSol(tail(tvs), tail(trs), bm, gt, gname, cons((bm.get(xanT9cLc(head(tvs))) ?? null), acc));
  }
}

/** Solve a constrained generic's type variables from the inferred argument types at one call site. */
export function xanT9cSolve(g: unknown, args: unknown, env: unknown, gt: unknown): unknown {
  if ((!(xanProperListLen(args) === xanProperListLen(al_at(g, 5n))))) {
    return xanErrCat("Arity mismatch calling constrained generic ", al_str(al_at(g, 1n)));
  } else {
    return xanLetOk(
      (bm(xanT9cSolveLoop(al_at(g, 5n), args, env, gt, al_at(g, 2n), new Map(), al_str(al_at(g, 1n)))))(),
      xanT9cOrderSol(al_at(g, 2n), al_at(g, 3n), bm, gt, al_str(al_at(g, 1n)), null)
    );
  }
}

/** A map's annotation can solve a type argument without making a map a supported trait receiver. */
export function xanT9cParamEvidenceP(ty: unknown, mts: unknown): unknown {
  return al_or(
    xanT9cEnvTypeP(ty, mts),
    () => (
      al_equal(xanT9cTyHead(ty), "map")
        ? (
          (xanProperListLen(ty) === 3n)
            ? (al_truthy(xanT9cEnvTypeP(nth(1n, ty), mts)) ? xanT9cEnvTypeP(nth(2n, ty), mts) : null)
            : null
        )
        : null
    )
  );
}

/**
 * Type environment of a typed or refined parameter list, holding the modelled types and the containers of
 * modelled types resolution can read an element back out of.
 */
export function xanT9cParamEnv(ps: unknown, env: unknown, mts: unknown): unknown {
  if ((ps === null)) {
    return env;
  } else {
    const p = head(ps);
    const pty = xanT9cParamType(p);
    return xanT9cParamEnv(tail(ps), (((!(pty === null)) && al_truthy(xanT9cParamEvidenceP(pty, mts))) ? mapPut(env, xanT9cLc(head(p)), pty) : ((pairp(p) && symbolp(head(p))) ? mapDel(env, xanT9cLc(head(p))) : (symbolp(p) ? mapDel(env, xanT9cLc(p)) : env))), mts);
  }
}

/**
 * Map each parameter whose declared type mentions type variables to those variables, so a trait or generic
 * call inside a generic body is checked against the constraints the header declares, element reads included:
 * a `(list a)` parameter carries `a` exactly as the compiler's template copy types `(car xs)` as `a`.
 */
export function xanT9cParamTvenv(ps: unknown, tvs: unknown, env: unknown): unknown {
  if ((ps === null)) {
    return env;
  } else {
    const p = head(ps);
    const pty = xanT9cParamType(p);
    const ptvs = xanT9cTyTvs(pty, tvs, null);
    return xanT9cParamTvenv(tail(ps), tvs, (
      ((!(ptvs === null)) && pairp(p) && symbolp(head(p)))
        ? mapPut(env, xanT9cLc(head(p)), ptvs)
        : env
    ));
  }
}

/** Constraint map of a generic header, pairing each type variable with the list of traits it must satisfy. */
export function xanT9cCmap(tvs: unknown, trs: unknown, acc: unknown): unknown {
  if (((tvs === null) || (trs === null))) {
    return acc;
  } else {
    return xanT9cCmap(tail(tvs), tail(trs), mapPut(acc, xanT9cLc(head(tvs)), head(trs)));
  }
}

/** Drop every parameter name from an environment so an inner binder is never read with an outer type. */
export function xanT9cDropParams(ps: unknown, env: unknown): unknown {
  if ((ps === null)) {
    return env;
  } else {
    const p = head(ps);
    return xanT9cDropParams(tail(ps), ((pairp(p) && symbolp(head(p))) ? mapDel(env, xanT9cLc(head(p))) : (symbolp(p) ? mapDel(env, xanT9cLc(p)) : env)));
  }
}

/** Forget every symbol a match pattern may bind, so a shadowed binder is never given a stale type. */
export function xanT9cDropPat(pat: unknown, env: unknown): unknown {
  if (pairp(pat)) {
    return xanT9cDropPat(tail(pat), xanT9cDropPat(head(pat), env));
  } else if ((symbolp(pat) && (!(pat === null)))) {
    return mapDel(env, xanT9cLc(pat));
  } else {
    return env;
  }
}

/**
 * Give every symbol a match pattern may bind the scrutinee's type-variable tags (or forget it when the scrutinee
 * carries none), so a value destructured out of a tagged scrutinee keeps every constraint the scrutinee carries.
 */
export function xanT9cTagPat(pat: unknown, tags: unknown, env: unknown): unknown {
  if ((tags === null)) {
    return xanT9cDropPat(pat, env);
  } else if (pairp(pat)) {
    return xanT9cTagPat(tail(pat), tags, xanT9cTagPat(head(pat), tags, env));
  } else if ((symbolp(pat) && (!(pat === null)) && (!(al_eq(pat, true))))) {
    return mapPut(env, xanT9cLc(pat), tags);
  } else {
    return env;
  }
}

/**
 * A local binder may never shadow a trait method or constrained generic name: the call head would then be
 * rewritten to a monomorphic target the binder was meant to hide.
 */
export function xanT9cCheckShadow(names: unknown, gt: unknown, ctx: unknown): unknown {
  if ((names === null)) {
    return cons(true, null);
  } else if ((!symbolp(head(names)))) {
    return xanT9cCheckShadow(tail(names), gt, ctx);
  } else if (xanT9cGtMmap(gt).has(xanT9cLc(head(names)))) {
    return xanErrCat("A binder may not shadow trait method ", (al_str(head(names)) + (" in " + ctx)));
  } else if (xanT9cGtGmap(gt).has(xanT9cLc(head(names)))) {
    return xanErrCat("A binder may not shadow constrained generic ", (al_str(head(names)) + (" in " + ctx)));
  } else {
    return xanT9cCheckShadow(tail(names), gt, ctx);
  }
}

/** Names bound by a parameter list, used by the shadowing check. */
export function xanT9cParamNames(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xanT9cParamNames(tail(ps), ((pairp(p) && symbolp(head(p))) ? cons(head(p), acc) : (symbolp(p) ? cons(p, acc) : acc)));
  }
}

/** Every symbol a pattern mentions, so a clause can never shadow a trait method name. */
export function xanT9cPatSyms(pat: unknown, acc: unknown): unknown {
  if (pairp(pat)) {
    return xanT9cPatSyms(tail(pat), xanT9cPatSyms(head(pat), acc));
  } else if ((symbolp(pat) && (!(pat === null)))) {
    return cons(pat, acc);
  } else {
    return acc;
  }
}

/** An atom is rewritten only to refuse a trait method or generic used as a value, which has no monomorphic target. */
export function xanT9cRwAtom(e: unknown, env: unknown, gt: unknown, ctx: unknown): unknown {
  if ((!symbolp(e))) {
    return cons(true, e);
  } else if ((e === null)) {
    return cons(true, e);
  } else if (env.has(xanT9cLc(e))) {
    return cons(true, e);
  } else if (xanT9cGtMmap(gt).has(xanT9cLc(e))) {
    return xanErrCat("Trait method used as a value: ", (al_str(e) + (" in " + ctx)));
  } else if (xanT9cGtGmap(gt).has(xanT9cLc(e))) {
    return xanErrCat("Constrained generic used as a value: ", (al_str(e) + (" in " + ctx)));
  } else {
    return cons(true, e);
  }
}

/** Rewrite each element of a form list, preserving order. */
export function xanT9cRwItems(es: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (x(xanT9cRw(head(es), env, tvenv, cmap, gt, ctx)))(),
      xanT9cRwItems(tail(es), env, tvenv, cmap, gt, ctx, cons(x, acc))
    );
  }
}

/** Deduplicated union of two lowercase type-variable tag lists. */
export function xanT9cTvsUnion(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return b;
  } else if (al_truthy(xanTypeMemberP(head(a), b))) {
    return xanT9cTvsUnion(tail(a), b);
  } else {
    return xanT9cTvsUnion(tail(a), cons(head(a), b));
  }
}

/** Final expression of a non-empty body sequence, or nil when empty. */
export function xanT9cLastExpr(es: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if ((tail(es) === null)) {
    return head(es);
  } else {
    return xanT9cLastExpr(tail(es));
  }
}

/** Propagate type-variable tags across `let`/`let*`/`par-let` bindings for expression-level constraint tracking. */
export function xanT9cTvsBinds(bs: unknown, seq: unknown, itv: unknown, ctv: unknown, gt: unknown): unknown {
  if ((bs === null)) {
    return ctv;
  } else {
    const b = head(bs);
    const ut = (al_truthy(seq) ? ctv : itv);
    if ((!(pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) === 2n)))) {
      return xanT9cTvsBinds(tail(bs), seq, itv, ctv, gt);
    } else {
      const nm = (
        (pairp(head(b)) && al_truthy(xanProperListP(head(b))) && symbolp(head(head(b))))
          ? head(head(b))
          : head(b)
      );
      const tags = xanT9cTvsOf(nth(1n, b), ut, gt);
      const ntv = ((!symbolp(nm)) ? ctv : ((tags === null) ? mapDel(ctv, xanT9cLc(nm)) : mapPut(ctv, xanT9cLc(nm), tags)));
      return xanT9cTvsBinds(tail(bs), seq, itv, ntv, gt);
    }
  }
}

/**
 * Give every binder of a `bind`/`mv-let` the same tag set, used when the producer is not a literal
 * `(values ...)` and the pass cannot say which component reaches which binder.
 */
export function xanT9cTvsBindAll(ps: unknown, tags: unknown, env: unknown): unknown {
  if ((ps === null)) {
    return env;
  } else {
    const p = head(ps);
    const nm = ((pairp(p) && symbolp(head(p))) ? head(p) : (symbolp(p) ? p : null));
    return xanT9cTvsBindAll(tail(ps), tags, ((nm === null) ? env : ((tags === null) ? mapDel(env, xanT9cLc(nm)) : mapPut(env, xanT9cLc(nm), tags))));
  }
}

/** Propagate positional `(values ...)` type-variable tags into `bind`/`mv-let` binders. */
export function xanT9cTvsBindVals(ps: unknown, vs: unknown, itv: unknown, ctv: unknown, gt: unknown): unknown {
  if ((ps === null)) {
    return ctv;
  } else {
    const p = head(ps);
    const nm = ((pairp(p) && symbolp(head(p))) ? head(p) : (symbolp(p) ? p : null));
    const tags = (pairp(vs) ? xanT9cTvsOf(head(vs), itv, gt) : null);
    const ntv = ((nm === null) ? ctv : ((tags === null) ? mapDel(ctv, xanT9cLc(nm)) : mapPut(ctv, xanT9cLc(nm), tags)));
    return xanT9cTvsBindVals(tail(ps), (pairp(vs) ? tail(vs) : null), itv, ntv, gt);
  }
}

/** Union of the type-variable tags of every expression in a list. */
export function xanT9cTvsItems(es: unknown, tvenv: unknown, gt: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    return xanT9cTvsItems(tail(es), tvenv, gt, xanT9cTvsUnion(xanT9cTvsOf(head(es), tvenv, gt), acc));
  }
}

/**
 * Union of the tags of every element of a form that is not a proper list with a symbol head (a call through a
 * computed head such as `((lambda (w) w) x)`, or an improper list), walked to its final cdr.
 */
export function xanT9cTvsTree(e: unknown, tvenv: unknown, gt: unknown, acc: unknown): unknown {
  if (pairp(e)) {
    return xanT9cTvsTree(tail(e), tvenv, gt, xanT9cTvsUnion(xanT9cTvsOf(head(e), tvenv, gt), acc));
  } else if ((e === null)) {
    return acc;
  } else {
    return xanT9cTvsUnion(xanT9cTvsOf(e, tvenv, gt), acc);
  }
}

/**
 * Union of type-variable tags produced across every clause of a `cond` expression: a clause's final body form, or
 * the test itself for a body-less clause, which returns the test's own value.
 */
export function xanT9cTvsCond(cls: unknown, tvenv: unknown, gt: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const c = head(cls);
    return xanT9cTvsCond(tail(cls), tvenv, gt, ((!(pairp(c) && al_truthy(xanProperListP(c)))) ? acc : ((tail(c) === null) ? xanT9cTvsUnion(xanT9cTvsOf(head(c), tvenv, gt), acc) : xanT9cTvsUnion(xanT9cTvsOf(xanT9cLastExpr(tail(c)), tvenv, gt), acc))));
  }
}

/** Union of type-variable tags produced across every clause body of a `case` expression. */
export function xanT9cTvsCase(cls: unknown, tvenv: unknown, gt: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const c = head(cls);
    return xanT9cTvsCase(tail(cls), tvenv, gt, (
      (pairp(c) && al_truthy(xanProperListP(c)) && pairp(tail(c)))
        ? xanT9cTvsUnion(xanT9cTvsOf(xanT9cLastExpr(tail(c)), tvenv, gt), acc)
        : acc
    ));
  }
}

/**
 * Union of type-variable tags produced across every arm body of a `match` (or `recv-match`) expression, each arm read
 * with its pattern binders carrying the scrutinee's tags `stags` (none for a received message).
 */
export function xanT9cTvsMatch(cls: unknown, stags: unknown, tvenv: unknown, gt: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else {
    const c = head(cls);
    return xanT9cTvsMatch(tail(cls), stags, tvenv, gt, (
      (pairp(c) && al_truthy(xanProperListP(c)) && pairp(tail(c)))
        ? (() => {
          const ntv = xanT9cTagPat(head(c), stags, tvenv);
          return xanT9cTvsUnion(xanT9cTvsOf(xanT9cLastExpr(tail(c)), ntv, gt), acc);
        })()
        : acc
    ));
  }
}

/**
 * Collect type-variable tags of the arguments passed at parameter positions whose declared type mentions one
 * of the callee type variables in `gtvs`, the variables its return type is built from.
 */
export function xanT9cTvsGenRet(ps: unknown, args: unknown, gtvs: unknown, tvenv: unknown, gt: unknown, acc: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return acc;
  } else {
    const pty = xanT9cParamType(head(ps));
    return xanT9cTvsGenRet(tail(ps), tail(args), gtvs, tvenv, gt, (
      (xanT9cTyTvs(pty, gtvs, null) === null)
        ? acc
        : xanT9cTvsUnion(xanT9cTvsOf(head(args), tvenv, gt), acc)
    ));
  }
}

/**
 * Compute all caller type variables an expression can evaluate to, closing constraint laundering. Binding forms carry
 * tags into their binders (`let`/`let*`/`par-let`, `bind`/`mv-let` over any producer, nested non-literal ones
 * included, `match` binders destructured out of a tagged scrutinee, `lambda` bodies), branching forms union their
 * arms, and a trait method or generic whose declared result is concrete carries none, nor does a total builtin of any
 * argument type with a fixed scalar result (`xan-t9c-poly-scalar-builtin-p`). Every other call or form
 * (containers such as `list`, `vec`, `pvec`, `vec-make`, `vec-set`, `append`, `reverse`, `pvec-push`, `pvec-set`,
 * accessors, helpers, closures and calls through a computed head) conservatively keeps the union of the tags of all
 * its subexpressions, so no wrapper can silently drop a constraint.
 */
export function xanT9cTvsOf(e: unknown, tvenv: unknown, gt: unknown): unknown {
  if (((tvenv === null) || (al_len(tvenv) === 0n))) {
    return null;
  } else if ((symbolp(e) && (!(e === null)))) {
    return al_map_get_or(tvenv, xanT9cLc(e), null);
  } else if ((!pairp(e))) {
    return null;
  } else if ((!(al_truthy(xanProperListP(e)) && symbolp(head(e))))) {
    return xanT9cTvsTree(e, tvenv, gt, null);
  } else {
    const hd = head(e);
    const hlc = xanT9cLc(head(e));
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
      return null;
    } else if ((al_eq(hd, sym("if")) && (xanProperListLen(e) === 4n))) {
      return xanT9cTvsUnion(xanT9cTvsOf(nth(2n, e), tvenv, gt), xanT9cTvsOf(nth(3n, e), tvenv, gt));
    } else if (al_eq(hd, sym("cond"))) {
      return xanT9cTvsCond(tail(e), tvenv, gt, null);
    } else if ((al_eq(hd, sym("case")) && (xanProperListLen(e) >= 2n))) {
      return xanT9cTvsCase(tail(tail(e)), tvenv, gt, null);
    } else if ((al_eq(hd, sym("match")) && (xanProperListLen(e) >= 2n))) {
      return xanT9cTvsMatch(tail(tail(e)), xanT9cTvsOf(head(tail(e)), tvenv, gt), tvenv, gt, null);
    } else if (al_eq(hd, sym("recv-match"))) {
      return xanT9cTvsMatch(tail(e), null, tvenv, gt, null);
    } else if (((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) && pairp(tail(e)))) {
      return xanT9cTvsOf(xanT9cLastExpr(tail(e)), tvenv, gt);
    } else if (al_eq(hd, sym("values"))) {
      return xanT9cTvsItems(tail(e), tvenv, gt, null);
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
      (xanProperListLen(e) >= 3n) &&
      al_truthy(xanProperListP(head(tail(e)))))) {
      return xanT9cTvsOf(xanT9cLastExpr(tail(tail(e))), xanT9cTvsBinds(head(tail(e)), al_eq(hd, sym("let*")), tvenv, tvenv, gt), gt);
    } else if (((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
      (xanProperListLen(e) >= 4n) &&
      al_truthy(xanProperListP(head(tail(e)))))) {
      const prod = nth(2n, e);
      const vs = (
        (pairp(prod) && al_truthy(xanProperListP(prod)) && al_eq(head(prod), sym("values")))
          ? tail(prod)
          : null
      );
      const base = xanT9cDropParams(head(tail(e)), tvenv);
      const ntv = (
        (vs === null)
          ? xanT9cTvsBindAll(head(tail(e)), xanT9cTvsOf(prod, tvenv, gt), base)
          : xanT9cTvsBindVals(head(tail(e)), vs, tvenv, base, gt)
      );
      return xanT9cTvsOf(xanT9cLastExpr(tail(tail(tail(e)))), ntv, gt);
    } else if ((al_eq(hd, sym("lambda")) &&
      (xanProperListLen(e) >= 3n) &&
      al_truthy(xanProperListP(head(tail(e)))))) {
      return xanT9cTvsOf(xanT9cLastExpr(tail(tail(e))), xanT9cDropParams(head(tail(e)), tvenv), gt);
    } else if (xanT9cGtMmap(gt).has(hlc)) {
      const trec = (xanT9cGtTraits(gt).get((xanT9cGtMmap(gt).get(hlc) ?? null)) ?? null);
      const mrec = xanT9cFindMethod(al_at(trec, 2n), hlc);
      if (((!(mrec === null)) && (xanT9cTyTvs(al_at(mrec, 2n), [al_at(trec, 1n)], null) === null))) {
        return null;
      } else {
        return xanT9cTvsItems(tail(e), tvenv, gt, null);
      }
    } else if (xanT9cGtGmap(gt).has(hlc)) {
      const g = (xanT9cGtGmap(gt).get(hlc) ?? null);
      const gr = xanT9cGret(g, xanT9cGtMts(gt));
      const rtvs = xanT9cTyTvs(gr, al_at(g, 2n), null);
      if ((gr === null)) {
        return xanT9cTvsItems(tail(e), tvenv, gt, null);
      } else if ((rtvs === null)) {
        return null;
      } else {
        return xanT9cTvsGenRet(al_at(g, 5n), tail(e), rtvs, tvenv, gt, null);
      }
    } else if (xanT9cGtSmap(gt).has(hlc)) {
      const sig = (xanT9cGtSmap(gt).get(hlc) ?? null);
      const rtvs = xanT9cTyTvs(al_at(sig, 2n), al_at(sig, 0n), null);
      if ((rtvs === null)) {
        return null;
      } else {
        return xanT9cTvsGenRet(al_at(sig, 1n), tail(e), rtvs, tvenv, gt, null);
      }
    } else if (((!tvenv.has(hlc)) &&
      xanT9cGtRmap(gt).has(hlc) &&
      al_truthy((() => {
        const rty = (xanT9cGtRmap(gt).get(hlc) ?? null);
        return (al_bool((!(rty === null))) && al_bool((!al_truthy(xanT9cDynamicAnnP(rty)))));
      })()))) {
      return null;
    } else if (((al_equal(hlc, "get") || al_equal(hlc, "map-get")) &&
      (!tvenv.has(hlc)) &&
      (!xanT9cGtRmap(gt).has(hlc)))) {
      return null;
    } else if ((al_truthy(xanT9cPolyScalarBuiltinP(hlc)) && (!tvenv.has(hlc)) && (!xanT9cGtRmap(gt).has(hlc)))) {
      return null;
    } else {
      return xanT9cTvsItems(e, tvenv, gt, null);
    }
  }
}

/**
 * Total builtins that accept a value of any type and return a fixed scalar type, so their result never carries a
 * caller type variable.
 */
export function xanT9cPolyScalarBuiltinP(hlc: unknown): unknown {
  return al_or(xat9LengthP(hlc), () => al_or(xat9PredicateP(hlc), () => al_equal(hlc, "str")));
}

/** True when every caller type variable in `tvs` declares trait `trlc` in `cmap`. */
export function xanT9cTvsHaveTraitP(tvs: unknown, trlc: unknown, cmap: unknown): unknown {
  if ((tvs === null)) {
    return true;
  } else if ((!(al_truthy(xanTypeMemberP(trlc, al_map_get_or(cmap, head(tvs), null)))))) {
    return null;
  } else {
    return xanT9cTvsHaveTraitP(tail(tvs), trlc, cmap);
  }
}

/** True when every caller type variable in `tvs` declares every trait required in `req-trs`. */
export function xanT9cTvsHaveAllP(tvs: unknown, reqTrs: unknown, cmap: unknown): unknown {
  if ((reqTrs === null)) {
    return true;
  } else if ((!(al_truthy(xanT9cTvsHaveTraitP(tvs, head(reqTrs), cmap))))) {
    return null;
  } else {
    return xanT9cTvsHaveAllP(tvs, tail(reqTrs), cmap);
  }
}

/**
 * Every trait bound the callee type variables of one parameter position carry, so a constraint required
 * through a container element is demanded of the caller exactly as one required directly is.
 */
export function xanT9cTvsBounds(ptvs: unknown, gCmap: unknown, acc: unknown): unknown {
  if ((ptvs === null)) {
    return acc;
  } else {
    return xanT9cTvsBounds(tail(ptvs), gCmap, xanAppendFast(acc, al_map_get_or(gCmap, head(ptvs), null)));
  }
}

/**
 * Verify that every argument carrying a caller type variable satisfies all trait bounds of the callee generic,
 * at a bare type-variable parameter and at a container of them alike, and reject a caller type variable passed
 * at a concrete (non-`any`) parameter that mentions no callee type variable.
 */
export function xanT9cCheckGenArgs(ps: unknown, args: unknown, g: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return cons(true, null);
  } else {
    const pty = xanT9cParamType(head(ps));
    const ptvs = xanT9cTyTvs(pty, al_at(g, 2n), null);
    if ((ptvs === null)) {
      const epty = xat9ExpandAnn(pty, al_at(gt, 11n), new Map());
      if (((!(pty === null)) &&
        (!al_truthy(xanT9cDynamicAnnP(epty))) &&
        (!(xanT9cTvsOf(head(args), tvenv, gt) === null)) &&
        (!(al_truthy(xanT9cArgMixedOkP(epty, head(args), tvenv, gt)))))) {
        return xanErrCat(
          "Unconstrained call to constrained generic ",
          (al_str(al_at(g, 1n)) + (" (caller type variable at concrete parameter) in " + ctx))
        );
      } else {
        return xanT9cCheckGenArgs(tail(ps), tail(args), g, tvenv, cmap, gt, ctx);
      }
    } else {
      const argTvs = xanT9cTvsOf(head(args), tvenv, gt);
      const gCmap = xanT9cCmap(al_at(g, 2n), al_at(g, 3n), new Map());
      const reqTrs = xanT9cTvsBounds(ptvs, gCmap, null);
      if ((!(al_truthy(xanT9cTvsHaveAllP(argTvs, reqTrs, cmap))))) {
        return xanErrCat("Unconstrained call to constrained generic ", (al_str(al_at(g, 1n)) + (" in " + ctx)));
      } else {
        return xanT9cCheckGenArgs(tail(ps), tail(args), g, tvenv, cmap, gt, ctx);
      }
    }
  }
}

/**
 * Rewrite let/let* /par-let bindings, extending the type environment with each binder's declared or inferred type.
 * A parallel `let` or `par-let` reads both environments from the entry scope, so one binder never sees another's tag.
 */
export function xanT9cRwBinds(bs: unknown, cmap: unknown, gt: unknown, ctx: unknown, seq: unknown, ienv: unknown, itv: unknown, cenv: unknown, ctv: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(true, [reverse(acc), cenv, ctv]);
  } else {
    const b = head(bs);
    const ue = (al_truthy(seq) ? cenv : ienv);
    const ut = (al_truthy(seq) ? ctv : itv);
    if ((!(pairp(b) && al_truthy(xanProperListP(b)) && (xanProperListLen(b) === 2n)))) {
      return cons(null, ("Malformed let binding in " + ctx));
    } else {
      return xanLetOk(
        (iv(xanT9cRw(nth(1n, b), ue, ut, cmap, gt, ctx)))(),
        (() => {
          const nm = (
            (pairp(head(b)) && al_truthy(xanProperListP(head(b))) && symbolp(head(head(b))))
              ? head(head(b))
              : head(b)
          );
          const dty = (
            (pairp(head(b)) && al_truthy(xanProperListP(head(b))) && (xanProperListLen(head(b)) === 2n))
              ? nth(1n, head(b))
              : null
          );
          const ty = (al_truthy(xanT9cEnvTypeP(dty, xanT9cGtMts(gt))) ? dty : ((!(dty === null)) ? null : xanT9cFtypeof(nth(1n, b), ue, gt)));
          const tvs = xanT9cTvsOf(nth(1n, b), ut, gt);
          if ((!symbolp(nm))) {
            return cons(null, ("Malformed let binder in " + ctx));
          } else if ((xanT9cGtMmap(gt).has(xanT9cLc(nm)) || xanT9cGtGmap(gt).has(xanT9cLc(nm)))) {
            return xanErrCat("A let binder may not shadow a trait method or constrained generic: ", al_str(nm));
          } else {
            return xanT9cRwBinds(tail(bs), cmap, gt, ctx, seq, ienv, itv, (
              al_truthy(xanT9cEnvTypeP(ty, xanT9cGtMts(gt)))
                ? mapPut(cenv, xanT9cLc(nm), ty)
                : mapDel(cenv, xanT9cLc(nm))
            ), ((!(tvs === null)) ? mapPut(ctv, xanT9cLc(nm), tvs) : mapDel(ctv, xanT9cLc(nm))), cons([head(b), iv], acc));
          }
        })()
      );
    }
  }
}

/** Rewrite a let/let* /par-let form under the environment its own binders establish. */
export function xanT9cRwLet(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  return xanLetOk(
    (br(xanT9cRwBinds(head(tail(e)), cmap, gt, ctx, al_eq(head(e), sym("let*")), env, tvenv, env, tvenv, null)))(),
    xanLetOk(
      (bod(xanT9cRwItems(tail(tail(e)), al_at(br, 1n), al_at(br, 2n), cmap, gt, ctx, null)))(),
      cons(true, cons(head(e), cons(al_at(br, 0n), bod)))
    )
  );
}

/** Rewrite a `bind`/`mv-let` form, rejecting shadowed trait/generic names and updating binder environments. */
export function xanT9cRwBind(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  const ps = head(tail(e));
  const prod = nth(2n, e);
  return xanLetOk(
    (_s(xanT9cCheckShadow(xanT9cParamNames(ps, null), gt, ctx)))(pr(xanT9cRw(prod, env, tvenv, cmap, gt, ctx))),
    (() => {
      const vs = (
        (pairp(prod) && al_truthy(xanProperListP(prod)) && al_eq(head(prod), sym("values")))
          ? tail(prod)
          : null
      );
      const nenv = xanT9cParamEnv(ps, env, xanT9cGtMts(gt));
      const ntv = (
        (vs === null)
          ? xanT9cTvsBindAll(ps, xanT9cTvsOf(prod, tvenv, gt), xanT9cDropParams(ps, tvenv))
          : xanT9cTvsBindVals(ps, vs, tvenv, xanT9cDropParams(ps, tvenv), gt)
      );
      return xanLetOk(
        (bod(xanT9cRwItems(tail(tail(tail(e))), nenv, ntv, cmap, gt, ctx, null)))(),
        cons(true, cons(head(e), cons(ps, cons(pr, bod))))
      );
    })()
  );
}

/** Rewrite a lambda, typing its parameters and shadowing any outer binder of the same name. */
export function xanT9cRwLambda(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  return xanLetOk(
    (_s(xanT9cCheckShadow(xanT9cParamNames(head(tail(e)), null), gt, ctx)))(tl(xanT9cRwItems(tail(tail(e)), xanT9cParamEnv(head(tail(e)), env, xanT9cGtMts(gt)), xanT9cDropParams(head(tail(e)), tvenv), cmap, gt, ctx, null))),
    cons(true, cons(head(e), cons(head(tail(e)), tl)))
  );
}

/**
 * Rewrite each match clause body under an environment with the clause's pattern binders removed from the type
 * environment and given the scrutinee's type-variable tags `stags` (`xan-t9c-tag-pat`).
 */
export function xanT9cRwClauses(cs: unknown, stags: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return cons(true, reverse(acc));
  } else {
    const c = head(cs);
    if ((!(pairp(c) && al_truthy(xanProperListP(c))))) {
      return xanT9cRwClauses(tail(cs), stags, env, tvenv, cmap, gt, ctx, cons(c, acc));
    } else {
      return xanLetOk(
        (_s(xanT9cCheckShadow(xanT9cPatSyms(head(c), null), gt, ctx)))(bod(xanT9cRwItems(tail(c), xanT9cDropPat(head(c), env), xanT9cTagPat(head(c), stags, tvenv), cmap, gt, ctx, null))),
        xanT9cRwClauses(tail(cs), stags, env, tvenv, cmap, gt, ctx, cons(cons(head(c), bod), acc))
      );
    }
  }
}

/** Rewrite each case clause body, leaving every clause key untouched: a key is matched literally, never called. */
export function xanT9cRwCaseClauses(cs: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return cons(true, reverse(acc));
  } else {
    const c = head(cs);
    if ((!(pairp(c) && al_truthy(xanProperListP(c))))) {
      return xanT9cRwCaseClauses(tail(cs), env, tvenv, cmap, gt, ctx, cons(c, acc));
    } else {
      return xanLetOk(
        (bod(xanT9cRwItems(tail(c), env, tvenv, cmap, gt, ctx, null)))(),
        xanT9cRwCaseClauses(tail(cs), env, tvenv, cmap, gt, ctx, cons(cons(head(c), bod), acc))
      );
    }
  }
}

/** Rewrite a case form; its clause keys are data, so rewriting one would silently change which branch matches. */
export function xanT9cRwCase(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  return xanLetOk(
    (sc(xanT9cRw(head(tail(e)), env, tvenv, cmap, gt, ctx)))(cs(xanT9cRwCaseClauses(tail(tail(e)), env, tvenv, cmap, gt, ctx, null))),
    cons(true, cons(head(e), cons(sc, cs)))
  );
}

/** Rewrite a match form, keeping its patterns verbatim; a `match` arm's binders carry the scrutinee's tags. */
export function xanT9cRwMatch(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  return xanLetOk(
    (sc(xanT9cRw(head(tail(e)), env, tvenv, cmap, gt, ctx)))(cs(xanT9cRwClauses(tail(tail(e)), (al_eq(head(e), sym("match")) ? xanT9cTvsOf(head(tail(e)), tvenv, gt) : null), env, tvenv, cmap, gt, ctx, null))),
    cons(true, cons(head(e), cons(sc, cs)))
  );
}

/** Resolve a trait method call to its lowered impl function, failing closed on arity, constraint, and impl gaps. */
export function xanT9cRwTraitCall(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  const m = head(e);
  const mlc = xanT9cLc(head(e));
  const trlc = (xanT9cGtMmap(gt).get(mlc) ?? null);
  const trec = (xanT9cGtTraits(gt).get(trlc) ?? null);
  const mrec = xanT9cFindMethod(al_at(trec, 2n), mlc);
  const args = tail(e);
  if ((!(xanProperListLen(args) === xanProperListLen(al_at(mrec, 1n))))) {
    return xanErrCat("Trait method call arity mismatch for ", (al_str(m) + (" in " + ctx)));
  } else if ((!(al_truthy(xanT9cTvsHaveTraitP(xanT9cTvsOf(head(args), tvenv, gt), trlc, cmap))))) {
    return xanErrCat("Unconstrained trait method call: ", (al_str(m) + (" in " + ctx)));
  } else {
    const rty = xanT9cTypeof(head(args), env, gt);
    const tvlc = xanT9cLc(al_at(trec, 1n));
    if ((rty === null)) {
      return xanErrCat("Unconstrained trait method call (receiver type unknown): ", (al_str(m) + (" in " + ctx)));
    } else if ((!(xanT9cGtImplset(gt).has(xanT9cImplKey(trlc, xanT9cTyKey(rty)))))) {
      return xanErrCat("Missing impl for trait method call ", (al_str(m) + (" at type " + xanT9cTyKey(rty))));
    } else {
      return xanLetOk(
        (_r(xanT9cCheckRecvArgs(al_at(mrec, 1n), args, tvlc, rty, trlc, env, tvenv, cmap, gt, (al_str(m) + (" in " + ctx)))))(as(xanT9cRwItems(args, env, tvenv, cmap, gt, ctx, null))),
        cons(true, cons(xanT9cImplName(trlc, xanT9cTyKey(rty), mlc), as))
      );
    }
  }
}

/**
 * Every argument at a parameter the trait declares at its own type variable is a receiver: each must carry
 * the same modelled type and the same trait constraint, so one impl is selected for all of them exactly as
 * the compiler's own check copy demands. Non-receiver parameters declaring a concrete (non-`any`) type reject
 * arguments carrying a caller type variable.
 */
export function xanT9cCheckRecvArgs(ps: unknown, args: unknown, tvlc: unknown, rty: unknown, trlc: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, what: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return cons(true, null);
  } else if ((!(symbolp(xanT9cParamType(head(ps))) && al_equal(xanT9cLc(xanT9cParamType(head(ps))), tvlc)))) {
    const pty = xanT9cParamType(head(ps));
    const argTvs = xanT9cTvsOf(head(args), tvenv, gt);
    if (((!(pty === null)) && (!(xanT9cTyTvs(pty, [stringToSymbol(tvlc)], null) === null)))) {
      if ((!(al_truthy(xanT9cTvsHaveTraitP(argTvs, trlc, cmap))))) {
        return xanErrCat("Unconstrained trait method call: ", what);
      } else {
        return xanT9cCheckRecvArgs(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what);
      }
    } else if (((!(pty === null)) &&
      al_truthy((() => {
        const epty = xat9ExpandAnn(pty, al_at(gt, 11n), new Map());
        return (
          al_bool((!al_truthy(xanT9cDynamicAnnP(epty)))) &&
          (
            al_bool((!(argTvs === null))) &&
            al_bool((!(al_truthy(xanT9cArgMixedOkP(epty, head(args), tvenv, gt)))))
          )
        );
      })()))) {
      return xanErrCat("Unconstrained trait method call (caller type variable at concrete parameter): ", what);
    } else {
      return xanT9cCheckRecvArgs(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what);
    }
  } else if ((!(al_truthy(xanT9cTvsHaveTraitP(xanT9cTvsOf(head(args), tvenv, gt), trlc, cmap))))) {
    return xanErrCat("Unconstrained trait method call: ", what);
  } else if ((!(al_truthy((() => {
    const aty = xanT9cTypeof(head(args), env, gt);
    return (
      (al_bool((!(aty === null))) && al_equal(xanT9cTyKey(aty), xanT9cTyKey(rty))) ||
      (al_bool((head(args) === null)) && al_equal(xanT9cTyKey(rty), "bool"))
    );
  })())))) {
    return xanErrCat("Inconsistent receiver types in trait method call ", what);
  } else {
    return xanT9cCheckRecvArgs(tail(ps), tail(args), tvlc, rty, trlc, env, tvenv, cmap, gt, what);
  }
}

/**
 * Resolve a call to a constrained generic into the monomorphic instance its argument types select,
 * after checking that any caller type variable passed in satisfies the callee's trait bounds.
 */
export function xanT9cRwGenericCall(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  const g = (xanT9cGtGmap(gt).get(xanT9cLc(head(e))) ?? null);
  return xanLetOk(
    (sol(xanT9cSolve(g, tail(e), env, gt)))(
      _ck(xanT9cCheckGenArgs(al_at(g, 5n), tail(e), g, tvenv, cmap, gt, ctx)),
      as(xanT9cRwItems(tail(e), env, tvenv, cmap, gt, ctx, null))
    ),
    cons(true, cons(xanT9cInstName(al_at(g, 1n), sol), as))
  );
}

/** Rewrite one expression, resolving every trait method call and constrained generic call to a monomorphic target. */
export function xanT9cRw(e: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown): unknown {
  if ((!pairp(e))) {
    return xanT9cRwAtom(e, env, gt, ctx);
  } else if ((!al_truthy(xanProperListP(e)))) {
    return cons(true, e);
  } else if ((!symbolp(head(e)))) {
    return xanT9cRwItems(e, env, tvenv, cmap, gt, ctx, null);
  } else if ((al_eq(head(e), sym("quote")) ||
    al_eq(head(e), sym("__xa_vec_lit")) ||
    al_eq(head(e), sym("__xan_float")))) {
    return cons(true, e);
  } else if (((al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
    (xanProperListLen(e) >= 3n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return xanT9cRwLet(e, env, tvenv, cmap, gt, ctx);
  } else if (((al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
    (xanProperListLen(e) >= 4n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return xanT9cRwBind(e, env, tvenv, cmap, gt, ctx);
  } else if ((al_eq(head(e), sym("lambda")) &&
    (xanProperListLen(e) >= 3n) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return xanT9cRwLambda(e, env, tvenv, cmap, gt, ctx);
  } else if (((al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) &&
    (xanProperListLen(e) >= 2n))) {
    return xanT9cRwMatch(e, env, tvenv, cmap, gt, ctx);
  } else if ((al_eq(head(e), sym("case")) && (xanProperListLen(e) >= 2n))) {
    return xanT9cRwCase(e, env, tvenv, cmap, gt, ctx);
  } else if (xanT9cGtMmap(gt).has(xanT9cLc(head(e)))) {
    return xanT9cRwTraitCall(e, env, tvenv, cmap, gt, ctx);
  } else if (xanT9cGtGmap(gt).has(xanT9cLc(head(e)))) {
    return xanT9cRwGenericCall(e, env, tvenv, cmap, gt, ctx);
  } else {
    return xanT9cRwItems(e, env, tvenv, cmap, gt, ctx, null);
  }
}

/** Rewrite trait/generic calls inside inline parameter refinement predicates `(name ty pred)`. */
export function xanT9cRwParams(ps: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, reverse(acc));
  } else {
    const p = head(ps);
    if ((pairp(p) && al_truthy(xanProperListP(p)) && (xanProperListLen(p) === 3n) && symbolp(head(p)))) {
      return xanLetOk(
        (pr(xanT9cRw(nth(2n, p), env, tvenv, cmap, gt, ctx)))(),
        xanT9cRwParams(tail(ps), env, tvenv, cmap, gt, ctx, cons([head(p), nth(1n, p), pr], acc))
      );
    } else {
      return xanT9cRwParams(tail(ps), env, tvenv, cmap, gt, ctx, cons(p, acc));
    }
  }
}

/** Rewrite a def's contract/body forms, binding `result` to the return type only inside `ensures` clauses. */
export function xanT9cRwDefBody(es: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown, retTy: unknown, retTvs: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return cons(true, reverse(acc));
  } else {
    const e = head(es);
    const isEns = (
      pairp(e)
        ? (
          al_truthy(xanProperListP(e))
            ? (symbolp(head(e)) && al_equal(xanT9cLc(head(e)), "ensures"))
            : null
        )
        : null
    );
    const eEnv = (
      (al_truthy(isEns) && al_truthy(xanT9cEnvTypeP(retTy, xanT9cGtMts(gt))))
        ? mapPut(env, "result", retTy)
        : env
    );
    const eTv = ((al_truthy(isEns) && (!(retTvs === null))) ? mapPut(tvenv, "result", retTvs) : tvenv);
    return xanLetOk(
      (r(xanT9cRw(e, eEnv, eTv, cmap, gt, ctx)))(),
      xanT9cRwDefBody(tail(es), env, tvenv, cmap, gt, ctx, retTy, retTvs, cons(r, acc))
    );
  }
}

/**
 * Rewrite a def tail starting after params: preserve `-> RetType` (rewriting inline refinement preds with `result`),
 * preserve any capability annotation, and rewrite contracts and body forms.
 */
export function xanT9cRwTail(tl: unknown, env: unknown, tvenv: unknown, cmap: unknown, gt: unknown, ctx: unknown, retTvs: unknown): unknown {
  const hasRet = (pairp(tl) ? (al_truthy(xanArrowSymP(head(tl))) ? pairp(tail(tl)) : null) : null);
  const rt = (al_truthy(hasRet) ? head(tail(tl)) : null);
  const mts = xanT9cGtMts(gt);
  const isRef = (al_truthy(hasRet) ? xanT9cRetRefP(rt, null, mts) : null);
  const rbase = (al_truthy(hasRet) ? xanT9cRetBase(rt, null, mts) : null);
  const rest1 = (al_truthy(hasRet) ? tail(tail(tl)) : tl);
  const rEnv = (al_truthy(xanT9cEnvTypeP(rbase, mts)) ? mapPut(env, "result", rbase) : env);
  const rTv = ((!(retTvs === null)) ? mapPut(tvenv, "result", retTvs) : tvenv);
  return xanLetOk(
    (rt2(
      (
        al_truthy(isRef)
          ? xanLetOk((pr(xanT9cRw(head(tail(rt)), rEnv, rTv, cmap, gt, ctx)))(), cons(true, [head(rt), pr]))
          : cons(true, rt)
      )
    ))(bd(xanT9cRwDefBody(rest1, env, tvenv, cmap, gt, ctx, rbase, retTvs, null))),
    cons(true, (al_truthy(hasRet) ? cons(head(tl), cons(rt2, bd)) : bd))
  );
}

/**
 * Emit the lowered functions of one impl block in the order its trait declares them, carrying the trait's
 * contracts ahead of the impl's own so every obligation of the trait is proved at the concrete type.
 */
export function xanT9cEmitImpl(ms: unknown, trlc: unknown, tylc: unknown, implmeth: unknown, gt: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return cons(true, reverse(acc));
  } else {
    const r = (implmeth.get(xanT9cMethKey(trlc, tylc, xanT9cLc(al_at(head(ms), 0n)))) ?? null);
    const nm = al_at(r, 5n);
    const env = xanT9cParamEnv(al_at(r, 1n), new Map(), xanT9cGtMts(gt));
    const ctx = ("impl method " + al_str(nm));
    return xanLetOk(
      (_s(xanT9cCheckShadow(xanT9cParamNames(al_at(r, 1n), null), gt, ctx)))(
        cs(xanT9cRwDefBody(al_at(r, 3n), env, new Map(), new Map(), gt, ctx, al_at(r, 2n), null, null)),
        bd(xanT9cRwItems(al_at(r, 4n), env, new Map(), new Map(), gt, ctx, null))
      ),
      xanT9cEmitImpl(tail(ms), trlc, tylc, implmeth, gt, cons(
        cons(
          sym("def"),
          cons(nm, cons(al_at(r, 1n), cons(sym("->"), cons(al_at(r, 2n), xanAppendFast(cs, bd)))))
        ),
        acc
      ))
    );
  }
}

/** Emit one monomorphic instance of a constrained generic at a concrete type tuple. */
export function xanT9cEmitInst(g: unknown, tys: unknown, gt: unknown): unknown {
  const tymap = xanT9cBindTymap(al_at(g, 2n), tys, new Map());
  const nm = xanT9cInstName(al_at(g, 1n), tys);
  const ps0 = xanT9cSubstParams(al_at(g, 5n), tymap, null, xanT9cGtMts(gt));
  const env = xanT9cParamEnv(ps0, new Map(), xanT9cGtMts(gt));
  const tvenv = xanT9cParamTvenv(al_at(g, 5n), al_at(g, 2n), new Map());
  const cmap = xanT9cCmap(al_at(g, 2n), al_at(g, 3n), new Map());
  const gret = xanT9cGret(g, xanT9cGtMts(gt));
  const retTvs = xanT9cTyTvs(gret, al_at(g, 2n), null);
  const ctx = ("constrained generic instance " + al_str(nm));
  return xanLetOk(
    (_s(xanT9cCheckShadow(xanT9cParamNames(ps0, null), gt, ctx)))(
      ps(xanT9cRwParams(ps0, env, tvenv, cmap, gt, ctx, null)),
      tl(xanT9cRwTail(xanT9cSubstTail(al_at(g, 6n), tymap, al_at(g, 2n), xanT9cGtMts(gt)), env, tvenv, cmap, gt, ctx, retTvs))
    ),
    cons(
      true,
      cons(al_at(g, 0n), cons(((al_at(g, 4n) === null) ? nm : cons(nm, al_at(g, 4n))), cons(ps, tl)))
    )
  );
}

/** Emit every instance a constrained generic needs, one per concrete type tuple of its constraints. */
export function xanT9cEmitInsts(g: unknown, tuples: unknown, gt: unknown, acc: unknown): unknown {
  if ((tuples === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (i(xanT9cEmitInst(g, head(tuples), gt)))(),
      xanT9cEmitInsts(g, tail(tuples), gt, cons(i, acc))
    );
  }
}

/** Rewrite an ordinary def in place so its parameter refinements, contracts, and body call lowered targets. */
export function xanT9cEmitDef(f: unknown, gt0: unknown): unknown {
  const gt = xanT9cMaskGt(gt0, head(tail(f)));
  const ctx = ("function " + al_str(xanT9cHdrName(head(tail(f)))));
  const env = xanT9cParamEnv(nth(2n, f), new Map(), xanT9cGtMts(gt));
  return xanLetOk(
    (_s(xanT9cCheckShadow(xanT9cParamNames(nth(2n, f), null), gt, ctx)))(
      ps(xanT9cRwParams(nth(2n, f), env, new Map(), new Map(), gt, ctx, null)),
      tl(xanT9cRwTail(tail(tail(tail(f))), env, new Map(), new Map(), gt, ctx, null))
    ),
    cons(true, cons(head(f), cons(head(tail(f)), cons(ps, tl))))
  );
}

/** Remove one definition's own type parameter names from the modelled-type set. */
export function xanT9cMaskMts(names: unknown, mts: unknown): unknown {
  if ((!pairp(names))) {
    return mts;
  } else if (al_truthy(xanNameSymP(head(names)))) {
    return xanT9cMaskMts(tail(names), mapDel(mts, xanT9cLc(head(names))));
  } else if ((pairp(head(names)) && symbolp(head(head(names))) && (!(head(head(names)) === null)))) {
    return xanT9cMaskMts(tail(names), mapDel(mts, xanT9cLc(head(head(names)))));
  } else {
    return xanT9cMaskMts(tail(names), mts);
  }
}

/**
 * Table of one definition: inside a parameterized def its own type variables shadow any declared type of
 * the same name, so `(def (id a) ((x a)) -> a x)` never reads `a` as a declared struct and selects its impl.
 */
export function xanT9cMaskGt(gt: unknown, hdr: unknown): unknown {
  if ((!(pairp(hdr) && al_truthy(xanProperListP(hdr)) && pairp(tail(hdr))))) {
    return gt;
  } else {
    return [
      al_at(gt, 0n),
      al_at(gt, 1n),
      al_at(gt, 2n),
      al_at(gt, 3n),
      al_at(gt, 4n),
      al_at(gt, 5n),
      al_at(gt, 6n),
      al_at(gt, 7n),
      xanT9cMaskMts(tail(hdr), xanT9cGtMts(gt)),
      al_at(gt, 9n),
      al_at(gt, 10n),
      al_at(gt, 11n)
    ];
  }
}

/** Rewrite one top-level form at a time, replacing trait and impl blocks and constrained generics with lowerings. */
export function xanT9cEmitLoop(forms: unknown, gt: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(forms);
    if ((!(pairp(f) && al_truthy(xanProperListP(f)) && symbolp(head(f))))) {
      return xanT9cEmitLoop(tail(forms), gt, cons(f, acc));
    } else if (al_eq(head(f), sym("trait"))) {
      return xanT9cEmitLoop(tail(forms), gt, acc);
    } else if ((al_eq(head(f), sym("impl")) && al_truthy(xanT9cPimplFormP(f)))) {
      return xanT9cEmitLoop(tail(forms), gt, acc);
    } else if (al_eq(head(f), sym("impl"))) {
      const trlc = xanT9cLc(head(head(tail(f))));
      const tylc = xanT9cTyKey(nth(1n, head(tail(f))));
      const trec = (xanT9cGtTraits(gt).get(trlc) ?? null);
      return xanLetOk(
        (ds(xanT9cEmitImpl(al_at(trec, 2n), trlc, tylc, xanT9cGtImplmeth(gt), gt, null)))(),
        xanT9cEmitLoop(tail(forms), gt, xanRevAppend(ds, acc))
      );
    } else if ((al_truthy(xanDefHeadP(head(f))) &&
      (xanProperListLen(f) >= 4n) &&
      al_truthy(xanT9cConstrainedHdrP(head(tail(f)))))) {
      const g = (xanT9cGtGmap(gt).get(xanT9cLc(xanT9cHdrName(head(tail(f))))) ?? null);
      return xanLetOk(
        (_raw(xanT9cCheckGenericRaw(g, gt)))(is(xanT9cEmitInsts(g, (xanT9cGtImap(gt).get(xanT9cLc(al_at(g, 1n))) ?? null), gt, null))),
        xanT9cEmitLoop(tail(forms), gt, xanRevAppend(is, acc))
      );
    } else if ((al_truthy(xanDefHeadP(head(f))) &&
      (xanProperListLen(f) >= 4n) &&
      al_truthy(xanProperListP(nth(2n, f))))) {
      return xanLetOk((nf(xanT9cEmitDef(f, gt)))(), xanT9cEmitLoop(tail(forms), gt, cons(nf, acc)));
    } else {
      return xanT9cEmitLoop(tail(forms), gt, cons(f, acc));
    }
  }
}

/** Seed the return-type table from the program's plain defs, keeping every readable declared return type. */
export function xanT9cRmapDefs(keys: unknown, defret: unknown, rmap: unknown): unknown {
  if ((keys === null)) {
    return rmap;
  } else {
    const v = (defret.get(head(keys)) ?? null);
    return xanT9cRmapDefs(tail(keys), defret, mapPut(rmap, head(keys), (al_truthy(xanT9cTypeExprP(v)) ? v : null)));
  }
}

/** Index the lowered impl functions with their concrete return types, so callers infer through a trait call. */
export function xanT9cRmapImpls(keys: unknown, implmeth: unknown, rmap: unknown): unknown {
  if ((keys === null)) {
    return rmap;
  } else {
    const r = (implmeth.get(head(keys)) ?? null);
    return xanT9cRmapImpls(tail(keys), implmeth, mapPut(rmap, xanT9cLc(al_at(r, 5n)), (al_truthy(xanT9cTypeExprP(al_at(r, 2n))) ? al_at(r, 2n) : null)));
  }
}

/** Index every monomorphic instance with its substituted return type. */
export function xanT9cRmapInsts(g: unknown, tuples: unknown, rmap: unknown, mts: unknown): unknown {
  if ((tuples === null)) {
    return rmap;
  } else {
    const rt = xanT9cSubstTy(xanT9cGret(g, mts), xanT9cBindTymap(al_at(g, 2n), head(tuples), new Map()));
    return xanT9cRmapInsts(g, tail(tuples), mapPut(rmap, xanT9cLc(xanT9cInstName(al_at(g, 1n), head(tuples))), (al_truthy(xanT9cTypeExprP(rt)) ? rt : null)), mts);
  }
}

/** Build the instance table of every constrained generic, bounding how many instances one program may demand. */
export function xanT9cBuildImap(gkeys: unknown, gmap: unknown, impltypes: unknown, imap: unknown, rmap: unknown, total: unknown, mts: unknown): unknown {
  if ((gkeys === null)) {
    return cons(true, cons(imap, rmap));
  } else {
    const g = (gmap.get(head(gkeys)) ?? null);
    return xanLetOk(
      (_c(xanT9cCheckConstraints(al_at(g, 3n), impltypes, al_at(g, 1n))))(),
      (
        (xanT9cTupleCount(al_at(g, 3n), impltypes, 1n, 64n) > 64n)
          ? cons(null, "Too many monomorphic instances of constrained generics (limit 64)")
          : (() => {
            const tuples = xanT9cTuples(al_at(g, 3n), impltypes);
            const n = al_wrap((total + xanProperListLen(tuples)));
            if ((n > 64n)) {
              return cons(null, "Too many monomorphic instances of constrained generics (limit 64)");
            } else {
              return xanT9cBuildImap(tail(gkeys), gmap, impltypes, mapPut(imap, head(gkeys), tuples), xanT9cRmapInsts(g, tuples, rmap, mts), n, mts);
            }
          })()
      )
    );
  }
}

/** Size of one generic's instance product, saturating at `cap` so a huge count is reported, never built. */
export function xanT9cTupleCount(trs: unknown, impltypes: unknown, acc: unknown, cap: unknown): unknown {
  if ((trs === null)) {
    return acc;
  } else if ((acc > cap)) {
    return acc;
  } else {
    return xanT9cTupleCount(tail(trs), impltypes, al_wrap((acc * xanProperListLen(xanT9cIntersectTypes(head(trs), impltypes)))), cap);
  }
}

/**
 * Stable partition putting every trait declaration ahead of the rest of the program. Module flattening
 * hoists whole modules above the top level, so without this a module's impl or constrained generic could be
 * collected before the top-level trait it names. Traits keep their order among themselves, so a `:super`
 * still has to name a trait declared before it.
 */
export function xanT9cTraitsFirst(forms: unknown): unknown {
  return xanAppendFast(xanT9cPickTraits(forms, true, null), xanT9cPickTraits(forms, null, null));
}

/** One side of the trait partition: `want` selects the trait declarations, its negation everything else. */
export function xanT9cPickTraits(forms: unknown, want: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const isTr = (
      pairp(head(forms))
        ? (
          al_truthy(xanProperListP(head(forms)))
            ? (symbolp(head(head(forms))) && al_eq(head(head(forms)), sym("trait")))
            : null
        )
        : null
    );
    return xanT9cPickTraits(tail(forms), want, (
      ((al_truthy(want) && al_truthy(isTr)) || ((want === null) && (!al_truthy(isTr))))
        ? cons(head(forms), acc)
        : acc
    ));
  }
}

/**
 * Desugar Wave-T9C traits, impls, and constrained generics into ordinary verifiable functions, or fail closed.
 * It runs after module flattening and thread expansion, so every trait, impl, method and constrained generic
 * it sees already carries its module-qualified name and every threaded receiver is explicit. `nts` holds the newtypes
 * over a modelled scalar, which carry impls on their own nominal key.
 */
export function xanT9cDesugar(forms0: unknown, nts: unknown): unknown {
  if ((!al_truthy(xanT9cPresentP(forms0)))) {
    return cons(true, forms0);
  } else {
    return xanLetOk(
      (forms1(cons(true, forms0)))(),
      (() => {
        const forms = xanT9cTraitsFirst(xanNormStructForms(forms1, null));
        const bad = xanT9cScanReserved([forms]);
        if ((!(bad === null))) {
          return xanErrCat("Reserved Wave-T9C name is not allowed in source: ", bad);
        } else {
          const mts = xanT9cMts(forms, nts);
          const sops = xanT9cSops(forms, new Map());
          return xanLetOk(
            (c(xanT9cCollectLoop(forms, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), mts)))(),
            (() => {
              const traits = al_at(c, 0n);
              const mmap = al_at(c, 1n);
              const gmap = al_at(c, 5n);
              const defret = al_at(c, 6n);
              const smap = al_at(c, 7n);
              return xanLetOk(
                (pis(xanT9cCollectPimpls(forms, traits, null)))(
                  _po(xanT9cCheckPimplOverlap(pis, new Map())),
                  pst(xanT9cPimplFix(pis, xanT9cCollectDemand([forms], null), traits, [al_at(c, 2n), al_at(c, 3n), al_at(c, 4n), 0n, null, null, new Map()], mts, xanT9cPimplDepthCap()))
                ),
                (() => {
                  const implset = al_at(pst, 0n);
                  const implmeth = al_at(pst, 1n);
                  const impltypes = al_at(pst, 2n);
                  const geninsts = reverse(al_at(pst, 5n));
                  return xanLetOk(
                    (_c1(xanT9cCheckNameClashes(mapKeys(mmap), defret, "Trait method")))(
                      _c2(xanT9cCheckNameClashes(mapKeys(gmap), defret, "Constrained generic")),
                      _c3(xanT9cCheckNameClashes(mapKeys(mmap), gmap, "Trait method")),
                      _c4(xanT9cCheckSuperImpls(mapKeys(traits), traits, impltypes, implset)),
                      im(xanT9cBuildImap(mapKeys(gmap), gmap, impltypes, new Map(), xanT9cRmapSops(mapKeys(sops), sops, xanT9cRmapImpls(mapKeys(implmeth), implmeth, xanT9cRmapDefs(mapKeys(defret), defret, new Map()))), 0n, mts))
                    ),
                    (() => {
                      const tsigs = xat9Signatures(forms, new Map());
                      const aerr = xat9AliasError(tsigs);
                      if (al_truthy(aerr)) {
                        return cons(null, aerr);
                      } else {
                        const gt = [
                          traits,
                          mmap,
                          implset,
                          implmeth,
                          impltypes,
                          gmap,
                          tail(im),
                          head(im),
                          mts,
                          smap,
                          xanT9cPmap(forms, new Map()),
                          tsigs
                        ];
                        return xanLetOk(
                          (main(xanT9cEmitLoop(forms, gt, null)))(gen(xanT9cEmitGeninsts(geninsts, gt, null))),
                          cons(true, xanAppendFast(gen, main))
                        );
                      }
                    })()
                  );
                })()
              );
            })()
          );
        }
      })()
    );
  }
}

/**
 * Carry the result types of the operations a struct or data declaration generates into the return-type
 * table, never over a type a definition of the same name already supplied.
 */
export function xanT9cRmapSops(keys: unknown, sops: unknown, rmap: unknown): unknown {
  if ((keys === null)) {
    return rmap;
  } else {
    return xanT9cRmapSops(tail(keys), sops, (
      (al_map_get_or(rmap, head(keys), null) === null)
        ? mapPut(rmap, head(keys), (sops.get(head(keys)) ?? null))
        : rmap
    ));
  }
}

/** Prepare & audit parsed AST forms -> (cons t (vec smap dmap vmap defuns fnmap laws tsigs cg sopmap recursion tmap norm-amap allowed effects)) | (cons nil err) */
export function xanPrepareForms(rawForms0: unknown): unknown {
  return xanLetOk(rf(xanT21RefineDesugar(rawForms0))(), xanPrepareForms1(rf));
}

/** Prepare & audit forms after the Wave-T21 refinement front end (see `xan-prepare-forms`). */
export function xanPrepareForms1(rawForms0: unknown): unknown {
  const structForms = xanNormStructForms(rawForms0, null);
  const nts = xanT21aNominalScalars(structForms);
  return xanLetOk(
    t21af(xanT21aDesugar(structForms))(
      t18f(xanT18aDesugar(t21af)),
      nforms((al_truthy(xanMnormNeededP(t18f, null)) ? xanMnormEval(t18f, null) : cons(true, t18f))),
      flat(xanFlattenModules(nforms)),
      threaded(xanExpandThreadForms(flat)),
      t21f(
        (
          al_truthy(xat21HasDynP([threaded]))
            ? xanT21DynDesugar(threaded, nforms, xanT18bComputeReach(threaded), nts)
            : cons(true, threaded)
        )
      ),
      t18bf(xanT18bDesugar(t21f)),
      t15f(xanT15Desugar(t18bf)),
      forms(xanT9cDesugar(t15f, nts)),
      tav(xanCollectTypeArities(forms, new Map(), new Map(), null, new Map())),
      rr(xanT12CollectRefines(al_at(tav, 2n), al_at(tav, 0n), al_at(tav, 1n), new Map())),
      rawmap(xanT12InheritRefines(al_at(tav, 2n), xanT12MaxRefDepth(), tail(rr), head(rr))),
      _ar(xanT12CheckAliasRefines(al_at(tav, 2n), tail(rr), rawmap)),
      namap0(xanValidateAndNormAliases(al_at(tav, 2n), al_at(tav, 0n), tail(rr))),
      normAmap(xanT12AttachRefines(al_at(tav, 2n), rawmap, namap0, new Map())),
      dv(
        xanCollectDecls(
          forms,
          al_at(tav, 0n),
          normAmap,
          new Map(),
          null,
          new Map(),
          new Map(),
          null,
          new Map(),
          null,
          new Map(),
          new Map(),
          new Map()
        )
      )
    ),
    (() => {
      const tmap = al_at(tav, 0n);
      const smap = al_at(dv, 0n);
      const snames = al_at(dv, 1n);
      const dmap = al_at(dv, 2n);
      const vmap = al_at(dv, 3n);
      const defuns = al_at(dv, 4n);
      const fnmap = al_at(dv, 5n);
      const laws = al_at(dv, 6n);
      const effects = al_at(dv, 7n);
      const allowed = al_at(dv, 8n);
      return xanLetOk(
        (_a1(xanAuditAllDefuns(defuns, allowed, effects, dmap, smap, vmap, tmap, normAmap)))(_a2(xanAuditAllLaws(laws, allowed, effects, dmap, smap, vmap, new Map(), tmap, normAmap))),
        (() => {
          const cg = xanBuildCg(defuns, fnmap, new Map());
          const recursion = xanCgScanTyped(defuns, cg, new Map());
          return xanLetOk(
            (tsigs(xanBuildTsigs(defuns, smap, dmap, recursion, new Map())))(),
            cons(
              true,
              [
                smap,
                dmap,
                vmap,
                defuns,
                fnmap,
                laws,
                tsigs,
                cg,
                xanBuildSopmap(snames, smap, new Map()),
                recursion,
                tmap,
                normAmap,
                allowed,
                effects
              ]
            )
          );
        })()
      );
    })()
  );
}

/**
 * Master Verification Entrypoint for parsed AST forms
 * Returns (cons t (vec defun-cnt spec-cnt law-cnt vc-cnt cert-cnt)) | (cons nil err-msg)
 */
export function xanVerifyForms(rawForms: unknown): unknown {
  return xanLetOk(
    p(xanPrepareForms(rawForms))(),
    (() => {
      const smap = al_at(p, 0n);
      const dmap = al_at(p, 1n);
      const vmap = al_at(p, 2n);
      const defuns = al_at(p, 3n);
      const fnmap = al_at(p, 4n);
      const laws = al_at(p, 5n);
      const tsigs = al_at(p, 6n);
      const cg = al_at(p, 7n);
      const sopmap = al_at(p, 8n);
      const tmap = al_at(p, 10n);
      const normAmap = al_at(p, 11n);
      return xanLetOk(
        (_cv(xanT12CheckCallVlens(defuns, fnmap)))(
          _ec(xanT12CheckEffCtorsIn(defuns, sopmap, vmap, smap, dmap, tsigs)),
          vd(
            xanVerifyAllDefuns(
              defuns,
              smap,
              dmap,
              vmap,
              fnmap,
              tsigs,
              cg,
              sopmap,
              al_at(p, 9n),
              tmap,
              normAmap,
              0n,
              0n,
              0n
            )
          ),
          vl(xanVerifyAllLaws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap, 0n, 0n, 0n))
        ),
        cons(
          true,
          [
            xanProperListLen(defuns),
            al_at(vd, 0n),
            al_at(vl, 0n),
            al_wrap((al_at(vd, 1n) + al_at(vl, 1n))),
            al_wrap((al_at(vd, 2n) + al_at(vl, 2n)))
          ]
        )
      );
    })()
  );
}

/** Parse an Alien source string with pure try-parse-lisp (failing closed on floats) and run full verification. */
export function xanVerifySource(src: string): XanRespair {
  return xanLetOk(forms(xanParseLisp(src))(), xanVerifyForms(xanT18cEraseForms(forms, null)));
}

