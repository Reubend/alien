// [Alien pure view (ts) | 259 fns, 0 structs | 3 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}

/**
 * Caps the monomorphization chain so mutually instantiating constrained generics fail closed instead of
 * specializing forever.
 */
export function xaTrDepthCap(): unknown {
  return 16n;
}

/**
 * Tests whether a character code is ASCII lowercase or a digit, the bytes a z-encoded component keeps verbatim
 * (`z` itself excepted, which `xa-tr-zenc-loop` doubles).
 */
export function xaTrMangleOkP(c: unknown): unknown {
  return ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || (al_bool((c >= 48n)) && al_bool((c <= 57n))));
}

/** Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape. */
export function xaTrHexDigit(v: unknown): unknown {
  return al_sub("0123456789abcdef", v, (v + 1n));
}

/**
 * Z-encodes a lowercased component byte by byte: `z` doubles to `zz`, `[a-y0-9]` is kept and any other byte
 * becomes `z` plus its two hex digits. Decoding is left to right and unambiguous (a `z` is followed by `z` or by
 * a hex digit), and the result never contains `_`, the separator of every generated name.
 */
export function xaTrZencLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    return xaTrZencLoop(s, (i + 1n), n, (acc + (al_equal(c, 122n) ? "zz" : (al_truthy(xaTrMangleOkP(c)) ? al_sub(s, i, (i + 1n)) : ("z" + (xaTrHexDigit(al_div(c, 16n)) + xaTrHexDigit((c - (16n * al_div(c, 16n))))))))));
  }
}

/** Lowercases a trait, type or method name and z-encodes it into one component of a generated name. */
export function xaTrZenc(s: unknown): unknown {
  const low = stringDowncase(s);
  return xaTrZencLoop(low, 0n, al_len(low), "");
}

/** Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte. */
export function xaTrHexVal(c: unknown): unknown {
  if (((c >= 48n) && (c <= 57n))) {
    return (c - 48n);
  } else if (((c >= 97n) && (c <= 102n))) {
    return (c - 87n);
  } else {
    return -1n;
  }
}

/**
 * Decodes one z-encoded component left to right, the inverse of `xa-tr-zenc-loop` (`zz` is `z`, `z<hh>` the byte
 * with those hex digits, any other byte itself); nil when the component is not a well-formed encoding.
 */
export function xaTrZdecLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else if ((!(al_equal(al_at(s, i), 122n)))) {
    return xaTrZdecLoop(s, (i + 1n), n, (acc + al_sub(s, i, (i + 1n))));
  } else if ((((i + 1n) < n) && al_equal(al_at(s, (i + 1n)), 122n))) {
    return xaTrZdecLoop(s, (i + 2n), n, (acc + "z"));
  } else if (((i + 2n) >= n)) {
    return null;
  } else {
    const hi = xaTrHexVal(al_at(s, (i + 1n)));
    const lo = xaTrHexVal(al_at(s, (i + 2n)));
    if (((hi < 0n) || (lo < 0n))) {
      return null;
    } else {
      return xaTrZdecLoop(s, (i + 3n), n, (acc + bytesByte(((hi * 16n) + lo))));
    }
  }
}

/**
 * Returns the trait-name start offset in an impl helper (`__xat_impl_` -> 11) or parameterized-impl template
 * (`__xat_bimpl_` -> 12), or 0 for any other symbol name.
 */
export function xaTrHelperTraitOff(nm: unknown): unknown {
  if (((al_len(nm) > 11n) &&
    al_equal(al_at(nm, 0n), 95n) &&
    al_equal(al_at(nm, 4n), 116n) &&
    al_equal(al_sub(nm, 0n, 11n), "__xat_impl_"))) {
    return 11n;
  } else if (((al_len(nm) > 12n) &&
    al_equal(al_at(nm, 0n), 95n) &&
    al_equal(al_at(nm, 4n), 116n) &&
    al_equal(al_sub(nm, 0n, 12n), "__xat_bimpl_"))) {
    return 12n;
  } else {
    return 0n;
  }
}

/**
 * Trait an impl helper `__xat_impl_<trait>_<type>_<method>` or parameterized-impl template
 * `__xat_bimpl_<trait>_<ctor>_<method>` implements a method of, decoded from the first component (`mz2ford` -> `m/ord`),
 * or nil for any other name. Module privacy checks a helper reference as this trait (`xa-mod-priv-fail`).
 */
export function xaTrHelperTrait(nm: unknown): unknown {
  const off = xaTrHelperTraitOff(nm);
  if ((off === 0n)) {
    return null;
  } else {
    const e = stringFind(nm, "_", off);
    if ((e <= off)) {
      return null;
    } else {
      return xaTrZdecLoop(al_sub(nm, off, e), 0n, (e - off), "");
    }
  }
}

/**
 * Base name of a possibly module-qualified lowercase name: everything after the last `/`, the name itself when
 * it carries no module prefix.
 */
export function xaTrBaseName(nm: unknown): unknown {
  const sl = xaModLastSlash(nm, 0n, -1n);
  if ((sl < 0n)) {
    return nm;
  } else {
    return al_sub(nm, (sl + 1n), al_len(nm));
  }
}

/** Module a qualified lowercase name belongs to, or nil for an unqualified one. */
export function xaTrNameMod(nm: unknown): unknown {
  const sl = xaModLastSlash(nm, 0n, -1n);
  if ((sl <= 0n)) {
    return null;
  } else {
    return al_sub(nm, 0n, sl);
  }
}

/**
 * Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
 * gives a declaration written inside `(module ...)`: one `/`, a valid module name before it and a non-empty base
 * name after it. User source can spell neither (`xa-mod-rw-mem-name` rejects a `/` in a declared name), so this
 * keeps a forged qualified name out of the trait table.
 */
export function xaTrQualNameOkP(nm: unknown): unknown {
  const sl = xaModLastSlash(nm, 0n, -1n);
  if (al_equal(al_len(nm), 0n)) {
    return null;
  } else if ((sl < 0n)) {
    return true;
  } else if ((al_equal(sl, 0n) || al_equal(sl, (al_len(nm) - 1n)))) {
    return null;
  } else if ((stringFind(al_sub(nm, 0n, sl), "/", 0n) >= 0n)) {
    return null;
  } else {
    return xaModValidNameP(al_sub(nm, 0n, sl));
  }
}

/**
 * Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract from an
 * already-mangled type component, which is one z-encoded name for a named target and the `_`-joined components
 * of the constructor and its arguments for a structured one (`list_i64`).
 */
export function xaTrImplNameC(tr: unknown, comp: unknown, m: unknown): unknown {
  return ("__xat_impl_" + (xaTrZenc(tr) + ("_" + (comp + ("_" + xaTrZenc(xaTrBaseName(m)))))));
}

/**
 * Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` of the shared naming contract. The method
 * component is the trait's own base name: a trait declared inside `(module m ...)` names its methods `m/cmp`
 * and an impl written inside another module defines them under its own prefix, while both describe the one
 * method `cmp` of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other
 * trait's.
 */
export function xaTrImplName(tr: unknown, ty: unknown, m: unknown): unknown {
  return xaTrImplNameC(tr, xaTrZenc(ty), m);
}

/**
 * Name of the template definition one method of a parameterized impl lowers to. The template is an ordinary
 * constrained generic over the impl's own type parameters, from which Pass B monomorphizes the
 * `__xat_impl_<trait>_<target>_<method>` helper of each concrete target type it is asked for.
 */
export function xaTrBimplName(tr: unknown, hcomp: unknown, m: unknown): unknown {
  return ("__xat_bimpl_" + (xaTrZenc(tr) + ("_" + (hcomp + ("_" + xaTrZenc(xaTrBaseName(m)))))));
}

/**
 * Tests whether a lowered name is a parameterized impl's method template. Pass B registers one as a
 * constrained generic even when the impl constrains none of its type parameters, so an unconstrained blanket
 * impl is monomorphized through the same worklist as a constrained one.
 */
export function xaTrBimplNameP(nm: unknown): unknown {
  return (
    al_bool((!(nm === null))) &&
    (al_bool((al_len(nm) > 12n)) && al_equal(al_sub(nm, 0n, 12n), "__xat_bimpl_"))
  );
}

/** Appends one `_<component>` per concrete type argument of a monomorphized instance. */
export function xaTrSpecSfx(comps: unknown, acc: unknown): unknown {
  if ((comps === null)) {
    return acc;
  } else {
    return xaTrSpecSfx(tail(comps), (acc + ("_" + head(comps))));
  }
}

/**
 * Builds the specialization name `<fn>__xat_<type>...` of the shared naming contract from the mangled
 * components of its concrete type arguments.
 */
export function xaTrSpecName(fn: unknown, comps: unknown): unknown {
  return (stringDowncase(fn) + ("__xat" + xaTrSpecSfx(comps, "")));
}

/**
 * Builds the name `<fn>__xat__chk` of a template's abstract check copy. Its empty first type component sets it
 * apart from every specialization, whose components are never empty.
 */
export function xaTrChkName(fn: unknown): unknown {
  return (stringDowncase(fn) + "__xat__chk");
}

/**
 * Primitive types a trait may be implemented for, alongside named struct and ADT types. `int` and `num` are the
 * long-form spellings of the numeric builtins: an impl may target either, and a trait method signature or a
 * specialization may name either. Each keys as itself, so `int` and `i64` never share one impl.
 */
export function xaTrPrimTypeP(s: unknown): unknown {
  return xaStrIn(s, "i64", "f64", "str", "sym", "bool", "int", "num");
}

/**
 * Tests whether a type expression is a `(struct X)` reference, the spelling the alias expander gives a bare struct
 * or ADT name inside an alias body.
 */
export function xaTrStructRefP(ty: unknown): unknown {
  return (
    pairp(ty) &&
    (
      symbolp(head(ty)) &&
      (
        al_bool((!(head(ty) === null))) &&
        (
          al_equal(stringDowncase(al_str(head(ty))), "struct") &&
          (
            pairp(tail(ty)) &&
            (
              al_bool((tail(tail(ty)) === null)) &&
              (symbolp(head(tail(ty))) && al_bool((!(head(tail(ty)) === null))))
            )
          )
        )
      )
    )
  );
}

/**
 * Returns the lowercase name of a named type expression (a `(struct X)` reference names `x`), or nil for compound
 * and non-type shapes.
 */
export function xaTrTyname(ty: unknown): unknown {
  if ((ty === null)) {
    return null;
  } else if (symbolp(ty)) {
    return stringDowncase(al_str(ty));
  } else if (al_truthy(xaTrStructRefP(ty))) {
    return stringDowncase(al_str(head(tail(ty))));
  } else {
    return null;
  }
}

/** Renders a type expression for an error message or for structural type comparison. */
export function xaTrTyShow(ty: unknown): unknown {
  if ((ty === null)) {
    return "?";
  } else if (symbolp(ty)) {
    return al_str(ty);
  } else if (stringp(ty)) {
    return ty;
  } else {
    return formatSexp(ty);
  }
}

/**
 * Case-insensitive structural key of a type expression, the comparison used by every signature check. A
 * `(struct X)` reference left by alias expansion keys as `x`, the type it names, and every structural record keys
 * in its canonical field order, so two spellings of one record type share one key.
 */
export function xaTrTyKey(ty: unknown): unknown {
  return stringDowncase(xaTrTyShow(xaTrUnstruct(xaTrRecCanon(ty), null)));
}

/**
 * Canonical spelling of a type expression: every `(record ...)` inside it with its fields sorted by key label
 * (`&open`, its row variable and `!record` kept, via Feature B's `xa-rec-sort-raw`); the identity when none.
 */
export function xaTrRecCanon(ty: unknown): unknown {
  if (al_truthy(xaTrHasRecP([ty]))) {
    return xaRecSortRaw(ty);
  } else {
    return ty;
  }
}

/** Explicit-stack test for a `record` / `!record` head anywhere inside a type expression. */
export function xaTrHasRecP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaTrHasRecP(tail(stk));
  } else if (al_truthy(xaRecTypeP(head(stk)))) {
    return true;
  } else {
    return xaTrHasRecP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  }
}

/**
 * Replaces every `(struct X)` reference inside a type expression with `X` itself, unless `X` is one of the type
 * variables `tvs` in scope (there the reference is what keeps the struct apart from the variable).
 */
export function xaTrUnstruct(ty: unknown, tvs: unknown): unknown {
  if ((pairp(ty) === null)) {
    return ty;
  } else if (al_truthy(xaTrStructRefP(ty))) {
    if (al_truthy(xaStrInListP(stringDowncase(al_str(head(tail(ty)))), tvs))) {
      return ty;
    } else {
      return head(tail(ty));
    }
  } else {
    return xaTrUnstructList(ty, tvs, null);
  }
}

/** Spine walk of `xa-tr-unstruct`, preserving a dotted tail. */
export function xaTrUnstructList(xs: unknown, tvs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaTrRevOnto(acc, xs);
  } else {
    return xaTrUnstructList(tail(xs), tvs, cons(xaTrUnstruct(head(xs), tvs), acc));
  }
}

/**
 * Canonical identity of an impl target type: the lowercase name of a named type, or the structural key of a
 * constructor application such as `(list i64)`. It keys the `i:` impl table and the `im:` method table, so a
 * concrete impl and the call site that dispatches to it always agree on one spelling for one type.
 */
export function xaTrTyIdent(ty: unknown): unknown {
  const nm = xaTrTyname(ty);
  if ((!(nm === null))) {
    return nm;
  } else if (pairp(ty)) {
    return xaTrTyKey(ty);
  } else {
    return null;
  }
}

/**
 * Mangled name component of a type expression: a named type gives its own z-encoding, and a constructor
 * application joins the z-encoded head and arguments with `_`, so `(list i64)` reads `list_i64` and
 * `(pair i64 str)` reads `pair_i64_str`. A `_` separator is the one byte a component may contain that a
 * z-encoded name may not, so two types of different nesting could in principle share a component;
 * `xa-tr-chk-impl-name-uniq` and `xa-tr-enqueue` compare the canonical owner key and reject that fail-closed,
 * which keeps one generated helper from silently answering two targets. Records mangle in canonical field order,
 * and the empty closed record `(record)` reads `record`. An argument no component spells gets one anyway
 * (`xa-tr-ty-arg-comp`), so `(list (fn (i64) i64))` reads `list_fn_z28i64z29_i64`. Every `(struct X)` reference is
 * read as `X` first, as `xa-tr-ty-key` reads it, so an alias-expanded `(fn ((struct Pt) i64) i64)` and the written
 * `(fn (Pt i64) i64)` share one component. nil for a non-type shape.
 */
export function xaTrTyComp(ty: unknown): unknown {
  return xaTrTyComp1(xaTrUnstruct(xaTrRecCanon(ty), null));
}

/** Worker of `xa-tr-ty-comp` over an already canonical type expression with no `(struct X)` reference. */
export function xaTrTyComp1(ty: unknown): unknown {
  const nm = xaTrTyname(ty);
  if ((!(nm === null))) {
    return xaTrZenc(nm);
  } else if ((al_truthy(xaRecTypeP(ty)) && (tail(ty) === null))) {
    return xaTrZenc(stringDowncase(al_str(head(ty))));
  } else if ((pairp(ty) &&
    al_truthy(xaProperListP(ty)) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    pairp(tail(ty)))) {
    return xaTrTyCompArgs(tail(ty), xaTrZenc(al_str(head(ty))));
  } else {
    return null;
  }
}

/** Appends one `_<component>` per type argument of a constructor application (`xa-tr-ty-arg-comp`). */
export function xaTrTyCompArgs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (((pairp(xs) === null) || (acc === null))) {
    return null;
  } else {
    return xaTrTyCompArgs(tail(xs), xaTrTyCompJoin(acc, xaTrTyArgComp(head(xs))));
  }
}

/**
 * Component of one constructor argument: its own (`xa-tr-ty-comp-1`), else the z-encoding of its printed form (`()`
 * for nil) for a shape no component spells, such as a `fn` type's parameter list `(i64)`, `()` or
 * `((list i64) str)`, a pure `()` effect set or a literal vector length. Printing is injective under the One Reader
 * rule and the encoding holds no `_`, so no two such arguments share a component; a printed form can still meet a type
 * name (`(i64)` and a struct named `|(i64)|`) or a `_` join, which the owner-key checks above and in
 * `xa-trdyn-thunk` reject.
 */
export function xaTrTyArgComp(x: unknown): unknown {
  const c = xaTrTyComp1(x);
  if ((!(c === null))) {
    return c;
  } else if ((x === null)) {
    return xaTrZenc("()");
  } else {
    return xaTrZenc(formatSexp(x));
  }
}

/** Joins one more mangled component onto a constructor's; a nil component (none since `xa-tr-ty-arg-comp`) propagates. */
export function xaTrTyCompJoin(acc: unknown, c: unknown): unknown {
  if ((c === null)) {
    return null;
  } else {
    return (acc + ("_" + c));
  }
}

/**
 * Arity of a built-in impl target constructor, or -1 when the head names no built-in container. These are the
 * container types a parameterized or structured impl may target besides the program's own generic types.
 */
export function xaTrCtorArity(h: unknown): unknown {
  if (al_truthy(xaStrIn(h, "list", "vec", "pvec", "?"))) {
    return 1n;
  } else if (al_equal(h, "pair")) {
    return 2n;
  } else {
    return -1n;
  }
}

/** Diagnostic for a structured impl target whose constructor is applied to the wrong number of arguments. */
export function xaTrCtorArityErr(h: unknown, n: unknown, tdisp: unknown, tydisp: unknown): unknown {
  throw new Error(("Impl error: target " + (tydisp + (" of trait " + (tdisp + (" applies " + (h + (" to " + (al_str(n) + " type arguments")))))))));
}

/**
 * Validates the constructor of a structured impl target: one of the built-in containers at its own arity, or a
 * declared generic struct or ADT at its declared arity. A type seeded from a sibling interface publishes no
 * arity, so any non-empty one is accepted there and the typechecker reports a wrong one.
 */
export function xaTrChkCtor(h: unknown, n: unknown, tdisp: unknown, tydisp: unknown, ctx: unknown): unknown {
  const a = xaTrCtorArity(h);
  const hit = xaAvlGet(("tyn:" + h), ctx);
  if ((a >= 0n)) {
    if (al_equal(a, n)) {
      return true;
    } else {
      return xaTrCtorArityErr(h, n, tdisp, tydisp);
    }
  } else if ((xaSbHasP(("ty:" + h), ctx) === null)) {
    throw new Error(("Impl error: unknown target constructor " + (h + (" in " + (tydisp + (" for trait " + tdisp))))));
  } else if (((hit === null) || al_equal(tail(hit), n))) {
    return true;
  } else {
    return xaTrCtorArityErr(h, n, tdisp, tydisp);
  }
}

/**
 * Records the program's type aliases in the trait table when it has any: its own `(type ...)` declarations and the
 * `__xa_type_meta` records of the sibling interface `xa-tr-seed-ctx` stashed, with the struct and ADT names they
 * may not shadow. Pass A runs before the alias pass, so it expands trait signatures, impl signatures and field
 * types with the same tables the alias pass then applies to the rest of the program.
 */
export function xaTrAliasEnv(forms: unknown, ctx: unknown): unknown {
  const hit = xaAvlGet(" ?ifm", ctx);
  const ifm = ((hit === null) ? null : tail(hit));
  if ((xaTaHasAliasP(forms, ifm) === null)) {
    return ctx;
  } else {
    const sdmap = xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, null));
    const tamap = head(xaTaCollectAliases(forms, sdmap, xaTaSeedMetas(ifm, sdmap, null), null));
    const ctx1 = xaAvlPut(" ?ta", cons(sdmap, tamap), ctx);
    return xaTrExpSeeded(xaAvlKeysStk([ctx1], null), ctx1);
  }
}

/**
 * Re-reads every trait seeded from a sibling interface through the alias tables, so a sibling's signature written
 * against an alias it exports compares like this unit's own (expansion is idempotent on expanded types).
 */
export function xaTrExpSeeded(ks: unknown, ctx: unknown): unknown {
  if ((ks === null)) {
    return ctx;
  } else {
    const k = head(ks);
    const hit = (
      (stringp(k) && (al_len(k) > 2n) && al_equal(al_sub(k, 0n, 2n), "t:"))
        ? xaAvlGet(k, ctx)
        : null
    );
    return xaTrExpSeeded(tail(ks), (
      (hit === null)
        ? ctx
        : (() => {
          const rec = tail(hit);
          return xaAvlPut(
            k,
            cons(
              nth(0n, rec),
              cons(
                nth(1n, rec),
                cons(xaTrExpRecs(nth(2n, rec), xaTrmpTrecTps(rec), ctx, null), tail(tail(tail(rec))))
              )
            ),
            ctx
          );
        })()
    ));
  }
}

/**
 * Expands the type aliases of one type expression the trait passes compare, the type variables `tvs` in scope
 * shadowing aliases of the same name, and unwraps the `(struct X)` references expansion writes. The identity
 * when the program declares no alias.
 */
export function xaTrExpTy(ty: unknown, tvs: unknown, ctx: unknown): unknown {
  const ta = xaAvlGet(" ?ta", ctx);
  if (((ta === null) || (ty === null))) {
    return ty;
  } else {
    return xaTrUnstruct(xaTaRwType(ty, xaTaTpsetSubmap(tvs, null), head(tail(ta)), tail(tail(ta)), xaTaTypeLim(0n)), tvs);
  }
}

/** Expands the declared type of every `(name . type)` parameter pair. */
export function xaTrExpParams(ps: unknown, tvs: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrExpParams(tail(ps), tvs, ctx, cons(cons(head(head(ps)), xaTrExpTy(tail(head(ps)), tvs, ctx)), acc));
  }
}

/**
 * Re-reads a trait's method signatures after alias expansion (the trait parameter shadowing any alias of the same
 * name), so call sites, impl checks and interface metadata all see the types the alias pass gives the program: a
 * `(k Num)` parameter under `(type Num i64)` then accepts an `i64` argument as an ordinary function does. A
 * defaulted method keeps its body in the eighth slot untouched: only its signature is expanded.
 */
export function xaTrExpRecs(recs: unknown, tp: unknown, ctx: unknown, acc: unknown): unknown {
  if ((xaAvlGet(" ?ta", ctx) === null)) {
    return recs;
  } else if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    const tvs = (pairp(tp) ? tp : [tp]);
    return xaTrExpRecs(tail(recs), tp, ctx, cons(
      [
        nth(0n, r),
        nth(1n, r),
        xaTrExpParams(nth(2n, r), tvs, ctx, null),
        xaTrExpTy(nth(3n, r), tvs, ctx),
        nth(4n, r),
        nth(5n, r),
        xaNthSafe(6n, r),
        xaNthSafe(7n, r),
        xaNthSafe(8n, r)
      ],
      acc
    ));
  }
}

/** Lowercase names of the type parameters of a struct or ADT header `(Name a ...)`, nil for a plain name. */
export function xaTrHdrTvs(hdr: unknown, acc: unknown): unknown {
  if ((pairp(hdr) === null)) {
    return reverse(acc);
  } else if ((symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return xaTrHdrTvs(tail(hdr), cons(stringDowncase(al_str(head(hdr))), acc));
  } else {
    return xaTrHdrTvs(tail(hdr), acc);
  }
}

/** Tests whether any `!`-prefixed uniqueness or effect token appears inside a type expression. */
export function xaTrHasBangLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaTrHasBangLoop(rem);
    } else if (symbolp(x)) {
      if ((al_truthy(xaSymBangP(x)) && (xaTrefEfftokP(x) === null))) {
        return true;
      } else {
        return xaTrHasBangLoop(rem);
      }
    } else if (pairp(x)) {
      return xaTrHasBangLoop(cons(head(x), cons(tail(x), rem)));
    } else {
      return xaTrHasBangLoop(rem);
    }
  }
}

/** Entry point of the `!unique` / `!effect` ban inside trait method parameter and return types. */
export function xaTrHasBangP(x: unknown): unknown {
  return xaTrHasBangLoop([x]);
}

/** Substitutes one type-parameter name with a concrete type inside a declared type expression. */
export function xaTrSubstTp(ty: unknown, tp: unknown, tysym: unknown): unknown {
  if ((tp === null)) {
    return xaTrmpSubstMode(ty, tysym);
  } else if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    if (al_equal(stringDowncase(al_str(ty)), tp)) {
      return tysym;
    } else {
      return ty;
    }
  } else if (pairp(ty)) {
    return cons(xaTrSubstTp1(head(ty), tp, tysym), xaTrSubstTp1(tail(ty), tp, tysym));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-tr-subst-tp` free of non-tail direct self-recursion. */
export function xaTrSubstTp1(ty: unknown, tp: unknown, tysym: unknown): unknown {
  return xaTrSubstTp(ty, tp, tysym);
}

/** Substitutes a whole type-parameter environment inside a declared type expression. */
export function xaTrSubstEnv(ty: unknown, tyenv: unknown): unknown {
  if ((ty === null)) {
    return ty;
  } else if (symbolp(ty)) {
    const hit = xaAvlGet(stringDowncase(al_str(ty)), tyenv);
    if ((hit === null)) {
      return ty;
    } else {
      return tail(hit);
    }
  } else if (pairp(ty)) {
    return cons(xaTrSubstOne(head(ty), tyenv), xaTrSubstOne(tail(ty), tyenv));
  } else {
    return ty;
  }
}

/** Indirection keeping `xa-tr-subst-env` free of non-tail direct self-recursion. */
export function xaTrSubstOne(ty: unknown, tyenv: unknown): unknown {
  return xaTrSubstEnv(ty, tyenv);
}

/** Flattens a `(!io !fs)` capability list into lowercase names for order-insensitive comparison. */
export function xaTrNormEffsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xaTrNormEffsLoop(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  } else {
    return reverse(acc);
  }
}

/** Normalizes the optional effect clause of a trait or impl method into a comparable name list. */
export function xaTrNormEffs(has: unknown, raw: unknown): unknown {
  if ((has === null)) {
    return null;
  } else if (symbolp(raw)) {
    return [stringDowncase(al_str(raw))];
  } else {
    return xaTrNormEffsLoop(raw, null);
  }
}

/** Tests membership of one effect name inside a normalized clause. */
export function xaTrEffMemberP(e: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(e, head(xs))) {
    return true;
  } else {
    return xaTrEffMemberP(e, tail(xs));
  }
}

/** Tests that every effect of the first clause appears in the second. */
export function xaTrEffSubsetP(as: unknown, bs: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (al_truthy(xaTrEffMemberP(head(as), bs))) {
    return xaTrEffSubsetP(tail(as), bs);
  } else {
    return null;
  }
}

/** Compares two effect clauses as sets so declaration order never changes acceptance. */
export function xaTrEffSameP(as: unknown, bs: unknown): unknown {
  return (al_truthy(xaTrEffSubsetP(as, bs)) ? xaTrEffSubsetP(bs, as) : null);
}

/**
 * Validates one typed trait method parameter, returning `(name . type)`. A parameter may not be named `result`,
 * the name a contract gives the return value: carried onto an impl, an `ensures` clause would read the argument.
 */
export function xaTrParseParam(p: unknown, mdisp: unknown, tdisp: unknown): unknown {
  if ((pairp(p) &&
    al_truthy(xaProperListP(p)) &&
    symbolp(head(p)) &&
    pairp(tail(p)) &&
    (tail(tail(p)) === null))) {
    if (al_equal(stringDowncase(al_str(head(p))), "result")) {
      throw new Error(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " may not name a parameter result (result names the return value in contracts)")))));
    } else {
      return cons(stringDowncase(al_str(head(p))), nth(1n, p));
    }
  } else {
    throw new Error(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " requires typed parameters ((x a) ...)")))));
  }
}

/** Tests whether a parameter list binds the name `result`. */
export function xaTrParamsBindResultP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else if ((symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "result"))) {
    return true;
  } else if ((pairp(head(ps)) &&
    symbolp(head(head(ps))) &&
    al_equal(stringDowncase(al_str(head(head(ps)))), "result"))) {
    return true;
  } else {
    return xaTrParamsBindResultP(tail(ps));
  }
}

/** Collects and validates the typed parameter list of one trait method. */
export function xaTrParseParams(ps: unknown, mdisp: unknown, tdisp: unknown, seen: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    throw new Error(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " has a malformed parameter list")))));
  } else {
    const pr = xaTrParseParam(head(ps), mdisp, tdisp);
    const _dup = (
      al_truthy(xaSbHasP(head(pr), seen))
        ? (() => { throw new Error(("Trait error: duplicate parameter " + (head(pr) + (" in method " + (mdisp + (" of trait " + tdisp)))))); })()
        : true
    );
    return xaTrParseParams(tail(ps), mdisp, tdisp, xaAvlPut(head(pr), true, seen), cons(pr, acc));
  }
}

/** Index of the first parameter declared with the trait's own type parameter: the dispatch position. */
export function xaTrDispIdx(ps: unknown, tp: unknown, i: unknown): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaTrTyname(tail(head(ps))), tp)) {
    return i;
  } else {
    return xaTrDispIdx(tail(ps), tp, (i + 1n));
  }
}

/**
 * Tests whether a lowercase name belongs to the language itself: a runtime builtin, a special form or definition
 * keyword, a builtin type, a public embedded-stdlib helper, or a contract or declaration keyword. Calls resolve
 * by head name, so a trait method so named would redirect every ordinary call of the builtin (in this unit and in
 * every sibling seeded with the trait) to an impl of the trait author's choosing.
 */
export function xaTrBuiltinNameP(nm: unknown): unknown {
  return (
    (!(xaBuiltinInfo(nm) === null))
      ? true
      : al_or(
        xaMacThreadBadHeadP(nm),
        () => al_or(
          xaChkShapeSpecialP(nm),
          () => al_or(
            xaBuiltinTypeNameP(nm),
            () => al_or(
              xaPubStdNameP(nm),
              () => xaStrIn(
                nm,
                "t",
                "nil",
                "result",
                "requires",
                "ensures",
                "decreases",
                "trait",
                "impl",
                "type",
                "extern-c",
                "export-c",
                "law",
                "bidi-law",
                "verify-theorem",
                "->"
              )
            )
          )
        )
      )
  );
}

/** Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one. */
export function xaTrCapSpecP(x: unknown): unknown {
  return al_or(xaSymBangP(x), () => (pairp(x) ? xaSymBangP(head(x)) : null));
}

/**
 * Validates the contract clauses that may follow a trait method's return type and effect clause: each must be a
 * `(requires e)`, `(ensures e)` or `(decreases e ...)` form; anything else is a malformed effect clause.
 */
export function xaTrChkContracts(cs: unknown, mdisp: unknown, tdisp: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if ((pairp(cs) &&
    pairp(head(cs)) &&
    al_truthy(xaProperListP(head(cs))) &&
    symbolp(head(head(cs))) &&
    pairp(tail(head(cs))) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(cs)))), "requires", "ensures", "decreases")))) {
    return xaTrChkContracts(tail(cs), mdisp, tdisp);
  } else {
    throw new Error(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " has a malformed effect clause")))));
  }
}

/**
 * Validates one trait method form `(m ((x a) ...) -> R [!eff] [(requires ...) (ensures ...) ...])` into
 * `(mlow mdisp params ret effs dispatch-index contracts)`. The method name may not contain `/`, take a reserved
 * `__xat_` name, or name a builtin, so a trait can never capture a module helper or a builtin call.
 */
export function xaTrParseMethod(m: unknown, tdisp: unknown, tp: unknown): unknown {
  const _sh = (
    (pairp(m) &&
      al_truthy(xaProperListP(m)) &&
      symbolp(head(m)) &&
      (!(head(m) === null)) &&
      pairp(tail(m)))
      ? true
      : (() => { throw new Error(("Trait error: malformed method in trait " + tdisp)); })()
  );
  const mdisp = al_str(head(m));
  const mlow = stringDowncase(mdisp);
  const _nm = ((al_equal(al_len(mdisp), 0n) ||
    (xaTrQualNameOkP(mlow) === null) ||
    al_truthy(xaSymBangP(head(m)))) ? (() => { throw new Error(("Trait error: invalid method name " + (mdisp + (" in trait " + tdisp)))); })() : (al_truthy(xaTrReservedNameP(mlow)) ? (() => { throw new Error(("Trait error: forbidden internal compiler name " + (mlow + ": the __xat_ prefix is reserved for trait lowering"))); })() : (al_truthy(xaTrBuiltinNameP(xaTrBaseName(mlow))) ? (() => { throw new Error(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " may not take the name of a builtin, special form or keyword"))))); })() : true)));
  const ps = nth(1n, m);
  const rest = tail(tail(m));
  const _ret = (
    (pairp(rest) && symbolp(head(rest)) && al_equal(al_str(head(rest)), "->") && pairp(tail(rest)))
      ? true
      : (() => { throw new Error(("Trait error: method " + (mdisp + (" of trait " + (tdisp + " must declare a return type"))))); })()
  );
  const ret = nth(1n, rest);
  const tail_2 = tail(tail(rest));
  const has = (pairp(tail_2) ? xaTrCapSpecP(head(tail_2)) : null);
  const ctrs = (al_truthy(has) ? tail(tail_2) : tail_2);
  const _eok = xaTrChkContracts(ctrs, mdisp, tdisp);
  const effs = xaTrNormEffs(has, (al_truthy(has) ? head(tail_2) : null));
  const _bor = xaBorChkTraitSig(ps, ret, mdisp, tdisp);
  const _bang = (
    (al_truthy(xaTrHasBangP(ps)) || al_truthy(xaTrHasBangP(ret)))
      ? (() => { throw new Error(("Trait error: uniqueness annotation ! is not supported in the signature of method " + (mdisp + (" of trait " + tdisp)))); })()
      : true
  );
  const params = xaTrParseParams(ps, mdisp, tdisp, null, null);
  const idx = xaTrDispIdx(params, tp, 0n);
  const _idx = (
    (al_truthy(tp) && (idx < 0n))
      ? (() => { throw new Error(("Trait error: method " + (mdisp + (" of trait " + (tdisp + (" must take a parameter of type " + tp)))))); })()
      : true
  );
  return [mlow, mdisp, params, ret, effs, idx, ctrs];
}

/**
 * Tests whether a trait body entry is a default method definition rather than a body-less method header. The
 * head is matched by base name: module flattening qualifies the method name (`m/le`) and leaves the `def`
 * keyword bare, but a lowered form carrying an older qualified head (`m/def`) still reads as a default.
 */
export function xaTrDmethodP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        al_truthy(xaProperListP(m))
          ? (
            symbolp(head(m))
              ? (
                (!(head(m) === null))
                  ? (
                    al_truthy(xaStrIn(xaTrBaseName(stringDowncase(al_str(head(m)))), "def", "defun"))
                      ? (
                        pairp(tail(m)) &&
                        (symbolp(nth(1n, m)) && (al_bool((!(nth(1n, m) === null))) && pairp(tail(tail(m)))))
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
 * Splits the leading `requires` / `ensures` / `decreases` clauses off a default method body, returning
 * `(contract-clauses . remaining-body)`.
 */
export function xaTrSplitCtrs(body: unknown, acc: unknown): unknown {
  if ((pairp(body) &&
    pairp(head(body)) &&
    symbolp(head(head(body))) &&
    (!(head(head(body)) === null)) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(body)))), "requires", "ensures", "decreases")))) {
    return xaTrSplitCtrs(tail(body), cons(head(body), acc));
  } else {
    return cons(reverse(acc), body);
  }
}

/**
 * Validates one default method `(def m ((x a) ...) -> R [!eff] [contracts] body ...)` written inside a trait.
 * Its signature is rebuilt into the body-less header shape and validated by `xa-tr-parse-method`, so a default
 * is held to the same rules as a required method (declared return type, typed parameters, no `!unique`, a
 * parameter at the trait's own type parameter). The record's eighth slot keeps the body, which an impl that
 * omits the method inherits at its own target type.
 */
export function xaTrParseDmethod(m: unknown, tdisp: unknown, tp: unknown): unknown {
  const mdisp = al_str(nth(1n, m));
  const sig = xaSplitDefunSig(tail(tail(tail(m))));
  const _r = (
    al_truthy(nth(0n, sig))
      ? true
      : (() => { throw new Error(("Trait error: default method " + (mdisp + (" of trait " + (tdisp + " must declare a return type"))))); })()
  );
  const sp = xaTrSplitCtrs(nth(4n, sig), null);
  const body = tail(sp);
  const _b = (
    pairp(body)
      ? true
      : (() => { throw new Error(("Trait error: default method " + (mdisp + (" of trait " + (tdisp + " has no body"))))); })()
  );
  const hdr = xaAppendFast(
    [nth(1n, m), nth(2n, m), sym("->"), nth(1n, sig)],
    xaAppendFast((al_truthy(nth(2n, sig)) ? [nth(3n, sig)] : null), head(sp))
  );
  return xaAppendFast(xaTrParseMethod(hdr, tdisp, tp), [body]);
}

/**
 * Validates every method of one trait, rejecting duplicates and collisions with other traits in scope. A
 * `(def m ...)` entry declares a default method, a bare `(m ((x a) ...) -> R)` entry a required one.
 * True for the two definition heads a `(trait ...)` body may use to introduce a default method. A trait method
 * is always a member of the trait, so the private `def-` and `defun-local` heads are not among them. Module
 * flattening, the interface scanner, the CLI scanners, the self-test audit and Stage-0 all answer this same
 * question, so none of them ever reads an entry as a default method that Pass A then rejects.
 */
export function xaTrTraitDefHeadP(hn: unknown): unknown {
  return xaStrIn(xaTrBaseName(hn), "def", "defun");
}

/**
 * Rejects a `def-` or `defun-local` entry in a trait body by name, instead of letting it fall through to the
 * bare-signature parser and be reported as a method called `def-`.
 */
export function xaTrChkTraitEntry(m: unknown, tdisp: unknown): unknown {
  if ((pairp(m) &&
    symbolp(head(m)) &&
    (!(head(m) === null)) &&
    al_truthy(xaStrIn(xaTrBaseName(stringDowncase(al_str(head(m)))), "def-", "defun-local")))) {
    throw new Error(("Trait error: trait " + (tdisp + (" may not declare a private " + (al_str(head(m)) + " method; every method of a trait is a member of it, so a default method is written (def ...)")))));
  } else {
    return true;
  }
}

/** Parses and validates all required and default method entries of a trait declaration, rejecting duplicates. */
export function xaTrParseMethods(ms: unknown, tdisp: unknown, tp: unknown, ctx: unknown, seen: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else if ((pairp(ms) === null)) {
    throw new Error(("Trait error: malformed trait " + tdisp));
  } else {
    const _pv = xaTrChkTraitEntry(head(ms), tdisp);
    const rec = (
      al_truthy(xaTrDmethodP(head(ms)))
        ? xaTrParseDmethod(head(ms), tdisp, tp)
        : xaTrParseMethod(head(ms), tdisp, tp)
    );
    const mlow = nth(0n, rec);
    const _bal = xaBorChkTraitRec(rec, tdisp, ctx);
    const _dup = (
      al_truthy(xaSbHasP(mlow, seen))
        ? (() => { throw new Error(("Trait error: duplicate method " + (nth(1n, rec) + (" in trait " + tdisp)))); })()
        : true
    );
    const hit = (
      al_truthy(xaSbHasP(("at:" + mlow), ctx))
        ? xaAvlGet(("at:" + mlow), ctx)
        : xaAvlGet(("m:" + mlow), ctx)
    );
    const _col = (
      (hit === null)
        ? true
        : (() => { throw new Error(("Trait error: method " + (nth(1n, rec) + (" of trait " + (tdisp + (" collides with trait " + tail(hit))))))); })()
    );
    return xaTrParseMethods(tail(ms), tdisp, tp, ctx, xaAvlPut(mlow, true, seen), cons(rec, acc));
  }
}

/** Registers each method of a trait in the global method-to-trait index. */
export function xaTrAddMethods(recs: unknown, tlow: unknown, ctx: unknown): unknown {
  if ((recs === null)) {
    return ctx;
  } else {
    return xaTrAddMethods(tail(recs), tlow, xaAvlPut(("m:" + nth(0n, head(recs))), tlow, ctx));
  }
}

/**
 * Fails closed when a trait method is not owned by the trait's own module: module flattening qualifies every
 * method of a trait declared inside `(module m ...)` with that module, so a record naming another module (or a
 * qualified method on an unqualified trait) could only come from a forged lowered form. A default method is
 * the one exception: module flattening puts the module prefix on the `def` keyword that heads its entry
 * rather than on the method name, so its name arrives unqualified and stays a plain global call name.
 */
export function xaTrChkMethodMods(recs: unknown, tmod: unknown, tdisp: unknown): unknown {
  if ((recs === null)) {
    return true;
  } else if (al_equal(xaTrNameMod(nth(0n, head(recs))), tmod)) {
    return xaTrChkMethodMods(tail(recs), tmod, tdisp);
  } else if (((!(xaNthSafe(7n, head(recs)) === null)) && (xaTrNameMod(nth(0n, head(recs))) === null))) {
    return xaTrChkMethodMods(tail(recs), tmod, tdisp);
  } else {
    throw new Error(("Trait error: method " + (nth(1n, head(recs)) + (" of trait " + (tdisp + " is not owned by the module declaring the trait")))));
  }
}

/** Bound on the supertrait closure walk, so a forged or future cyclic trait table stops instead of looping. */
export function xaTrSuperCap(): unknown {
  return 256n;
}

/** Tests whether a trait body entry is the `:super` keyword introducing the supertrait clause. */
export function xaTrSuperKwP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":super")));
}

/**
 * Splits an optional `:super <spec>` clause off a trait body, returning `(spec-entries . remaining-methods)`.
 * A single supertrait may be written `(Eq a)` and several `((Eq a) (Show a))`; the two are told apart by
 * whether the first element of the spec is the trait name or a nested clause.
 */
export function xaTrSplitSuper(xs: unknown, disp: unknown): unknown {
  if (((pairp(xs) ? xaTrSuperKwP(head(xs)) : null) === null)) {
    return cons(null, xs);
  } else {
    const _p = (
      pairp(tail(xs))
        ? true
        : (() => { throw new Error(("Trait error: trait " + (disp + " declares :super with no supertrait"))); })()
    );
    const spec = nth(1n, xs);
    const _s = (
      (pairp(spec) && al_truthy(xaProperListP(spec)))
        ? true
        : (() => { throw new Error(("Trait error: trait " + (disp + " has a malformed :super clause"))); })()
    );
    const entries = (symbolp(head(spec)) ? [spec] : spec);
    return cons(entries, tail(tail(xs)));
  }
}

/**
 * Validates one `(Super a)` entry of a `:super` clause into the supertrait's lowercase name: the name must be
 * a trait already declared (a module-qualified `m/Eq` included) and must be applied to the declaring trait's
 * own type parameter, so a supertrait can never constrain an unrelated type.
 */
export function xaTrSuperName(e: unknown, disp: unknown, tp: unknown, low: unknown, ctx: unknown): unknown {
  const _sh = (
    (pairp(e) &&
      al_truthy(xaProperListP(e)) &&
      symbolp(head(e)) &&
      (!(head(e) === null)) &&
      pairp(tail(e)) &&
      (tail(tail(e)) === null) &&
      symbolp(nth(1n, e)) &&
      (!(nth(1n, e) === null)))
      ? true
      : (() => { throw new Error(("Trait error: trait " + (disp + " has a malformed :super clause"))); })()
  );
  const sdisp = al_str(head(e));
  const slow = stringDowncase(sdisp);
  const _tv = (
    al_equal(stringDowncase(al_str(nth(1n, e))), tp)
      ? true
      : (() => { throw new Error(("Trait error: supertrait " + (sdisp + (" of trait " + (disp + (" must be applied to the type parameter " + tp)))))); })()
  );
  const _self = (
    al_equal(slow, low)
      ? (() => { throw new Error(("Trait error: trait " + (disp + " is its own supertrait"))); })()
      : true
  );
  const _k = (
    al_truthy(xaSbHasP(("t:" + slow), ctx))
      ? true
      : (() => { throw new Error(("Trait error: unknown supertrait " + (sdisp + (" of trait " + disp)))); })()
  );
  const _cy = (
    al_truthy(xaTrEffMemberP(low, xaTrAllSupers(slow, ctx)))
      ? (() => { throw new Error(("Trait error: supertrait cycle between " + (disp + (" and " + sdisp)))); })()
      : true
  );
  return slow;
}

/** Validates every entry of a `:super` clause, dropping a repeated supertrait. */
export function xaTrSuperNames(es: unknown, disp: unknown, tp: unknown, low: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pairp(es) === null)) {
    return reverse(acc);
  } else {
    const s = xaTrSuperName(head(es), disp, tp, low, ctx);
    return xaTrSuperNames(tail(es), disp, tp, low, ctx, (al_truthy(xaTrEffMemberP(s, acc)) ? acc : cons(s, acc)));
  }
}

/**
 * Direct supertraits recorded for one trait, nil for a trait with none and for one seeded from a sibling
 * interface (the XIF1 metadata carries no supertrait slot, so a seeded trait is read as having none).
 */
export function xaTrSupersOf(tlow: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("t:" + tlow), ctx);
  if ((h === null)) {
    return null;
  } else {
    return xaNthSafe(3n, tail(h));
  }
}

/** Breadth-first supertrait closure of a work list, each trait visited once and the walk bounded. */
export function xaTrSuperClose(work: unknown, ctx: unknown, seen: unknown, acc: unknown, n: unknown): unknown {
  if (((pairp(work) === null) || (n > xaTrSuperCap()))) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(head(work), seen))) {
    return xaTrSuperClose(tail(work), ctx, seen, acc, (n + 1n));
  } else {
    return xaTrSuperClose(xaAppendFast(tail(work), xaTrSupersOf(head(work), ctx)), ctx, xaAvlPut(head(work), true, seen), cons(head(work), acc), (n + 1n));
  }
}

/**
 * Every supertrait of one trait, transitively and without the trait itself: the constraints a `(a Ord)` bound
 * implies and the impls an `(impl (Ord T) ...)` must find for `T`.
 */
export function xaTrAllSupers(tlow: unknown, ctx: unknown): unknown {
  return xaTrSuperClose(xaTrSupersOf(tlow, ctx), ctx, xaAvlPut(tlow, true, null), null, 0n);
}

/** Display name of a declared trait, falling back to its lowercase name for one seeded without a record. */
export function xaTrTraitDisp(tlow: unknown, ctx: unknown): unknown {
  const h = xaAvlGet(("t:" + tlow), ctx);
  if ((h === null)) {
    return tlow;
  } else {
    return nth(0n, tail(h));
  }
}

/** Validates one `(trait (Name a) [:super ...] (method ...) ...)` declaration into the shared trait table. */
export function xaTrAddTrait(f: unknown, ctx: unknown): unknown {
  if (al_truthy(xaTrmpTraitFormP(f))) {
    return xaTrmpAddTrait(f, ctx);
  } else {
    return xaTrAddTrait1(f, ctx);
  }
}

/** The Wave-T11 single-parameter path of `xa-tr-add-trait`. */
export function xaTrAddTrait1(f: unknown, ctx: unknown): unknown {
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      pairp(hdr) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)))
      ? true
      : (() => { throw new Error("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)"); })()
  );
  const disp = al_str(head(hdr));
  const low = stringDowncase(disp);
  const _sp = xaRecChkDeclName(disp);
  const tps = tail(hdr);
  const _np = (
    (pairp(tps) && (tail(tps) === null) && symbolp(head(tps)))
      ? true
      : (() => { throw new Error(("Trait error: trait " + (disp + " expects exactly 1 type parameter"))); })()
  );
  const _eff = ((xaSymBangP(head(tps)) === null) ? true : (al_truthy(xaTrefEvarName(head(tps))) ? (() => { throw new Error(("Trait error: trait " + (disp + " expects at least 1 type parameter"))); })() : (() => { throw new Error(("Trait error: invalid effect parameter " + (al_str(head(tps)) + (" in the header of trait " + disp)))); })()));
  const tpraw = al_str(head(tps));
  const tp = stringDowncase(tpraw);
  const _tpok = (
    (al_truthy(xaPrimTypeNameP(tp)) || (stringFind(tpraw, "/", 0n) >= 0n))
      ? (() => { throw new Error(("Trait error: invalid type parameter " + (tpraw + (" in trait " + disp)))); })()
      : true
  );
  const _nmok = (
    (al_truthy(xaBuiltinTypeNameP(xaTrBaseName(low))) ||
      (xaTrQualNameOkP(low) === null) ||
      al_truthy(xaDeclNameBadP(head(hdr))))
      ? (() => { throw new Error(("Trait error: invalid trait name " + disp)); })()
      : true
  );
  const _dup = (
    al_truthy(xaSbHasP(("t:" + low), ctx))
      ? (() => { throw new Error(("Trait error: duplicate trait " + disp)); })()
      : true
  );
  const sp = xaTrSplitSuper(tail(tail(f)), disp);
  const supers = xaTrSuperNames(head(sp), disp, tp, low, ctx, null);
  const ms = tail(sp);
  const _m0 = (
    pairp(ms)
      ? true
      : (() => { throw new Error(("Trait error: trait " + (disp + " declares no methods"))); })()
  );
  const recs = xaTrExpRecs(xaTrParseMethods(ms, disp, tp, ctx, null, null), tp, ctx, null);
  const _mm = xaTrChkMethodMods(recs, xaTrNameMod(low), disp);
  const _ef = xaTrefChkTrait(recs, null, disp);
  const ctx1 = xaAvlPut(("t:" + low), [disp, tp, recs, supers], ctx);
  return xaTrAddMethods(recs, low, ctx1);
}

/**
 * Records a struct or variant field accessor so monomorphization can infer the type it reads back (after alias
 * expansion, the owner's type parameters `tvs` shadowing aliases of the same name).
 */
export function xaTrAddFields(owner: unknown, fields: unknown, tvs: unknown, ctx: unknown): unknown {
  if ((pairp(fields) === null)) {
    return ctx;
  } else {
    const fl = head(fields);
    const fname = (symbolp(fl) ? stringDowncase(al_str(fl)) : ((pairp(fl) && symbolp(head(fl))) ? stringDowncase(al_str(head(fl))) : null));
    const fty = ((pairp(fl) && pairp(tail(fl))) ? xaTrExpTy(xaNtStripMarker(nth(1n, fl)), tvs, ctx) : null);
    const ctx1 = ((fname === null) ? ctx : xaAvlPut(("acc:" + (owner + ("-" + fname))), fty, ctx));
    return xaTrAddFields(owner, tail(fields), tvs, ctx1);
  }
}

/** Records every ADT variant constructor and its accessors under the owning data type. */
export function xaTrAddVariants(tlow: unknown, vars: unknown, tvs: unknown, ctx: unknown): unknown {
  if ((pairp(vars) === null)) {
    return ctx;
  } else {
    const v = head(vars);
    const vlow = (symbolp(v) ? stringDowncase(al_str(v)) : ((pairp(v) && symbolp(head(v))) ? stringDowncase(al_str(head(v))) : null));
    const ctx1 = ((vlow === null) ? ctx : xaAvlPut(("var:" + vlow), tlow, ctx));
    const ctx2 = (
      (al_truthy(vlow) && pairp(v))
        ? xaTrmpNoteFields(("vf:" + vlow), tlow, tvs, tail(v), xaTrAddFields(vlow, tail(v), tvs, ctx1))
        : ctx1
    );
    return xaTrAddVariants(tlow, tail(vars), tvs, ctx2);
  }
}

/** Display name of a user type header, or nil when the header is malformed. */
export function xaTrHdrDisp(hdr: unknown): unknown {
  if ((hdr === null)) {
    return null;
  } else if (symbolp(hdr)) {
    return al_str(hdr);
  } else if ((pairp(hdr) && symbolp(head(hdr)))) {
    return al_str(head(hdr));
  } else {
    return null;
  }
}

/** Collects every user type name, constructor and accessor a trait impl or type inference may name. */
export function xaTrCollectTypes(forms: unknown, ctx: unknown): unknown {
  if ((forms === null)) {
    return ctx;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      const disp = xaTrHdrDisp(nth(1n, f));
      if ((al_truthy(disp) && (al_equal(hn, "struct") || al_equal(hn, "defstruct")))) {
        const low = stringDowncase(disp);
        const tvs = xaTrHdrTvs((pairp(nth(1n, f)) ? tail(nth(1n, f)) : null), null);
        const c1 = xaAvlPut(("ty:" + low), disp, ctx);
        const c2 = xaAvlPut(("tyn:" + low), xaListLen(tvs), xaAvlPut(("mk:make-" + low), low, c1));
        return xaTrCollectTypes(tail(forms), xaTrmpNoteFields(
          ("mkf:make-" + low),
          low,
          tvs,
          tail(tail(f)),
          xaTrAddFields(low, tail(tail(f)), tvs, c2)
        ));
      } else if ((al_truthy(disp) && al_equal(hn, "data"))) {
        const low = stringDowncase(disp);
        const tvs = xaTrHdrTvs((pairp(nth(1n, f)) ? tail(nth(1n, f)) : null), null);
        const c1 = xaAvlPut(("tyn:" + low), xaListLen(tvs), xaAvlPut(("ty:" + low), disp, ctx));
        return xaTrCollectTypes(tail(forms), xaTrAddVariants(low, tail(tail(f)), tvs, c1));
      } else if ((al_equal(hn, "__xa_struct_meta") && stringp(nth(1n, f)))) {
        const low = stringDowncase(nth(1n, f));
        return xaTrCollectTypes(tail(forms), xaAvlPut(("mk:make-" + low), low, xaAvlPut(("ty:" + low), low, ctx)));
      } else if ((al_equal(hn, "__xa_data_meta") && stringp(nth(1n, f)))) {
        const low = stringDowncase(nth(1n, f));
        return xaTrCollectTypes(tail(forms), xaAvlPut(("ty:" + low), low, ctx));
      } else if ((al_truthy(disp) && al_equal(hn, "type"))) {
        return xaTrCollectTypes(tail(forms), xaTratNoteAlias(f, disp, ctx));
      } else {
        return xaTrCollectTypes(tail(forms), ctx);
      }
    } else {
      return xaTrCollectTypes(tail(forms), ctx);
    }
  }
}

/** Collects and validates every `(trait ...)` declaration of the program. */
export function xaTrCollectTraits(forms: unknown, ctx: unknown): unknown {
  if ((forms === null)) {
    return ctx;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "trait"))) {
      return xaTrCollectTraits(tail(forms), xaTrAddTrait(f, ctx));
    } else {
      return xaTrCollectTraits(tail(forms), ctx);
    }
  }
}

/** Display name of an impl target type, falling back to the lowercase name for primitives. */
export function xaTrTypeDisp(tylow: unknown, ctx: unknown): unknown {
  const hit = ((tylow === null) ? null : xaAvlGet(("ty:" + tylow), ctx));
  if ((hit === null)) {
    if ((tylow === null)) {
      return "?";
    } else {
      return tylow;
    }
  } else {
    return tail(hit);
  }
}

/** Looks up one declared method of a trait by its lowercase name. */
export function xaTrFindMethod(recs: unknown, mlow: unknown): unknown {
  if ((recs === null)) {
    return null;
  } else if (al_equal(nth(0n, head(recs)), mlow)) {
    return head(recs);
  } else if (al_equal(xaTrBaseName(nth(0n, head(recs))), xaTrBaseName(mlow))) {
    return head(recs);
  } else {
    return xaTrFindMethod(tail(recs), mlow);
  }
}

/**
 * Lowercase names of a parameterized impl's type parameters, read from its lowered header parameters `hps` (`a` or
 * `(a Trait ...)`), so the impl's method signatures expand aliases with those variables shadowing same-named aliases.
 */
export function xaTrHpsNames(hps: unknown, acc: unknown): unknown {
  if ((pairp(hps) === null)) {
    return reverse(acc);
  } else if (pairp(head(hps))) {
    return xaTrHpsNames(tail(hps), cons(stringDowncase(al_str(head(head(hps)))), acc));
  } else {
    return xaTrHpsNames(tail(hps), cons(stringDowncase(al_str(head(hps))), acc));
  }
}

/**
 * Validates that an impl method's declared parameters match the trait signature at the target type, both sides
 * compared after type alias expansion (the impl's type variables `tvs` shadowing aliases of the same name).
 */
export function xaTrChkParams(ips: unknown, tps: unknown, tp: unknown, tysym: unknown, mdisp: unknown, tdisp: unknown, tydisp: unknown, i: unknown, ctx: unknown, tvs: unknown): unknown {
  if (((ips === null) && (tps === null))) {
    return true;
  } else if (((ips === null) || (tps === null))) {
    throw new Error(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " has the wrong parameter count")))))));
  } else {
    const ip = head(ips);
    const want = xaTrSubstTp(tail(head(tps)), tp, tysym);
    const _sh = (
      (pairp(ip) && al_truthy(xaProperListP(ip)) && symbolp(head(ip)) && pairp(tail(ip)))
        ? true
        : (() => { throw new Error(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " requires typed parameters"))))))); })()
    );
    const _ty = (
      al_equal(xaTrTyKey(xaTrExpTy(nth(1n, ip), tvs, ctx)), xaTrTyKey(want))
        ? true
        : (() => { throw new Error(("Impl error: parameter " + (al_str(head(ip)) + (" of method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + (" must have type " + xaTrTyShow(want))))))))))); })()
    );
    return xaTrChkParams(tail(ips), tail(tps), tp, tysym, mdisp, tdisp, tydisp, (i + 1n), ctx, tvs);
  }
}

/**
 * Generated name of one lowered impl method: the shared `__xat_impl_` contract for a concrete target, or the
 * `__xat_bimpl_` template name when `hps` names the type parameters of a parameterized impl.
 */
export function xaTrMethodSym(tlow: unknown, tycomp: unknown, mlow: unknown, hps: unknown): unknown {
  return stringToSymbol(((hps === null) ? xaTrImplNameC(tlow, tycomp, mlow) : xaTrBimplName(tlow, tycomp, mlow)));
}

/**
 * Header of one lowered impl method: the bare helper name, or a constrained generic header over the type
 * parameters of a parameterized impl.
 */
export function xaTrMethodHdr(nm: unknown, hps: unknown): unknown {
  if ((hps === null)) {
    return nm;
  } else {
    return cons(nm, hps);
  }
}

/** Lowers one impl method `def` to its mangled definition after checking it against the trait signature. */
export function xaTrLowerMethod(d: unknown, trec: unknown, tlow: unknown, tdisp: unknown, tycomp: unknown, tydisp: unknown, tysym: unknown, hps: unknown, seen: unknown, ctx: unknown): unknown {
  const _sh = (
    (pairp(d) &&
      symbolp(head(d)) &&
      al_truthy(xaProperListP(d)) &&
      al_truthy(xaStrIn(stringDowncase(al_str(head(d))), "def", "defun", "def-", "defun-local")) &&
      pairp(tail(d)) &&
      symbolp(nth(1n, d)) &&
      pairp(tail(tail(d))))
      ? true
      : (() => { throw new Error(("Impl error: expected (def method ((x T) ...) -> R body) in impl of trait " + (tdisp + (" for " + tydisp)))); })()
  );
  const mdisp = al_str(nth(1n, d));
  const mlow0 = stringDowncase(mdisp);
  const tp = nth(1n, trec);
  const mrec = xaTrFindMethod(nth(2n, trec), mlow0);
  const mlow = ((mrec === null) ? mlow0 : nth(0n, mrec));
  const _known = (
    (mrec === null)
      ? (() => { throw new Error(("Impl error: trait " + (tdisp + (" has no method " + mdisp)))); })()
      : true
  );
  const _dup = (
    al_truthy(xaSbHasP(mlow, seen))
      ? (() => { throw new Error(("Impl error: duplicate method " + (mdisp + (" in impl of trait " + (tdisp + (" for " + tydisp)))))); })()
      : true
  );
  const ips = nth(2n, d);
  const sig = xaSplitDefunSig(tail(tail(tail(d))));
  const hasret = nth(0n, sig);
  const rawret = nth(1n, sig);
  const hascap = nth(2n, sig);
  const rawcap = nth(3n, sig);
  const body = nth(4n, sig);
  const _r = (
    al_truthy(hasret)
      ? true
      : (() => { throw new Error(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " must declare a return type"))))))); })()
  );
  const _b = (
    pairp(body)
      ? true
      : (() => { throw new Error(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " has no body"))))))); })()
  );
  const _res = (
    al_truthy(xaTrParamsBindResultP(ips))
      ? (() => { throw new Error(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " may not name a parameter result (result names the return value in contracts)"))))))); })()
      : true
  );
  const tvs = xaTrHpsNames(hps, null);
  const _p = xaTrChkParams(ips, nth(2n, mrec), tp, tysym, mdisp, tdisp, tydisp, 0n, ctx, tvs);
  const _cc = xaTrChkCtrCapture(xaNthSafe(6n, mrec), nth(2n, mrec), ips, mdisp, tdisp, tydisp, xaTrRefTn(ctx));
  const want = xaTrSubstTp(nth(3n, mrec), tp, tysym);
  const _rt = (
    al_equal(xaTrTyKey(xaTrExpTy(rawret, tvs, ctx)), xaTrTyKey(want))
      ? true
      : (() => { throw new Error(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + (" must return " + xaTrTyShow(want))))))))); })()
  );
  const _ef = (
    al_truthy(xaTrefSetEqP(xaTrefNorm((al_truthy(hascap) ? rawcap : null), null), xaTrefNorm(nth(4n, mrec), null)))
      ? true
      : (() => { throw new Error(("Impl error: method " + (mdisp + (" of trait " + (tdisp + (" for " + (tydisp + " declares effects that differ from the trait"))))))); })()
  );
  const nm = xaTrMethodSym(tlow, tycomp, mlow, hps);
  const tctr = xaTrCarryCtrs(xaNthSafe(6n, mrec), xaTrCtrBinds(nth(2n, mrec), ips, null), null);
  const body2 = xaAppendFast(tctr, body);
  const tail_2 = (al_truthy(hascap) ? cons(rawcap, body2) : body2);
  return cons(
    mlow,
    cons(sym("def"), cons(xaTrMethodHdr(nm, hps), cons(ips, cons(sym("->"), cons(rawret, tail_2)))))
  );
}

/**
 * Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
 * `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
 */
export function xaTrCtrBinds(tps: unknown, ips: unknown, acc: unknown): unknown {
  if (((pairp(tps) === null) || (pairp(ips) === null))) {
    return reverse(acc);
  } else {
    const tn = head(head(tps));
    const ip = head(ips);
    const in_ = ((pairp(ip) && symbolp(head(ip)) && (!(head(ip) === null))) ? head(ip) : null);
    return xaTrCtrBinds(tail(tps), tail(ips), (
      ((in_ === null) ||
        (tn === null) ||
        al_equal(tn, stringDowncase(al_str(in_))) ||
        al_equal(tn, "result"))
        ? acc
        : cons([stringToSymbol(tn), in_], acc)
    ));
  }
}

/** Pushes the reversed prefix back onto a list tail, rebuilding a list in source order. */
export function xaTrRevOnto(acc: unknown, tail_2: unknown): unknown {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xaTrRevOnto(tail(acc), cons(head(acc), tail_2));
  }
}

/**
 * Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
 * like any other free name they read. The clauses run inside the impl method, where that parameter shadows the name: a
 * trait method refined with `Even`, or written `(requires (even-p y))` or `(requires (funcall even-p y))`, reached an
 * impl parameter `even-p` instead, waiving the contract or trapping "Not callable" on valid data. A trait parameter's
 * name is exempt, since the carried clause rebinds it to the impl argument in its slot (`xa-tr-ctr-binds`). `tn` holds
 * the unit's ADT variants (`xa-tr-ref-tn`), so a nullary variant `F1` in a carried `match` arm is a constructor, not a
 * pattern variable that hid the arm's `(F1)` call from the check.
 */
export function xaTrChkCtrCapture(cs: unknown, tps: unknown, ips: unknown, mdisp: unknown, tdisp: unknown, tydisp: unknown, tn: unknown): unknown {
  const tset = xaTrPnameSet(tps, null);
  const iset = xaRefFvAddNames(ips, null);
  const hit = xaTrCtrCaptureHit(cs, tset, iset, null, tn);
  const vhit = ((hit === null) ? xaTrCtrCaptureHit(cs, tset, iset, true, tn) : null);
  if (((hit === null) && (vhit === null))) {
    return true;
  } else {
    throw new Error(("Impl error: a contract of method " + (mdisp + (" of trait " + (tdisp + (" carried onto its impl for " + (tydisp + (((hit === null) ? " references " : " calls ") + (((hit === null) ? vhit : hit) + ", which an impl parameter of the same name shadows there; rename that parameter")))))))));
  }
}

/** Lowercase names of a trait method's parsed `(name . type)` parameters as a lookup set. */
export function xaTrPnameSet(tps: unknown, acc: unknown): unknown {
  if ((pairp(tps) === null)) {
    return acc;
  } else {
    return xaTrPnameSet(tail(tps), xaAvlPut(head(head(tps)), true, acc));
  }
}

/**
 * First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
 * that an impl parameter of `iset` binds and no trait parameter of `tset` does, or nil.
 */
export function xaTrCtrCaptureHit(cs: unknown, tset: unknown, iset: unknown, refs: unknown, tn: unknown): unknown {
  if ((pairp(cs) === null)) {
    return null;
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(cs)))), "requires", "ensures")))) {
    const hit = xaTrCapturePreds(tail(head(cs)), tset, iset, refs, tn);
    if ((hit === null)) {
      return xaTrCtrCaptureHit(tail(cs), tset, iset, refs, tn);
    } else {
      return hit;
    }
  } else {
    return xaTrCtrCaptureHit(tail(cs), tset, iset, refs, tn);
  }
}

/**
 * `xa-tr-ctr-capture-hit` over the predicates of one clause, each read for its free call heads (`xa-ref-hy-heads`) or,
 * with `refs`, for every free name, a function passed by value included (`xa-ref-free-refs`).
 */
export function xaTrCapturePreds(ps: unknown, tset: unknown, iset: unknown, refs: unknown, tn: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else {
    const ns = (al_truthy(refs) ? xaRefFreeRefs(head(ps), tn) : xaRefHyHeads(head(ps), tn));
    const hit = xaTrCaptureKey(xaAvlKeysStk([ns], null), tset, iset);
    if ((hit === null)) {
      return xaTrCapturePreds(tail(ps), tset, iset, refs, tn);
    } else {
      return hit;
    }
  }
}

/**
 * The unit's ADT variant names under `__data_var:`, the key the refinement scans read (`xa-ref-collect-vars`), as Pass
 * A records them under `" ?rtn"`, or nil.
 */
export function xaTrRefTn(ctx: unknown): unknown {
  const h = xaAvlGet(" ?rtn", ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/** First key of `ks` that `iset` binds and `tset` does not, or nil. */
export function xaTrCaptureKey(ks: unknown, tset: unknown, iset: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (((!(xaSbHasP(head(ks), iset) === null)) && (xaSbHasP(head(ks), tset) === null))) {
    return head(ks);
  } else {
    return xaTrCaptureKey(tail(ks), tset, iset);
  }
}

/** Wraps every predicate of one contract clause in the `let` of `binds`. */
export function xaTrWrapPreds(ps: unknown, binds: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrWrapPreds(tail(ps), binds, cons([sym("let"), binds, head(ps)], acc));
  }
}

/**
 * The `requires`/`ensures` clauses of a trait method carried onto one impl, in declaration order, every predicate
 * in scope of the trait's parameter names bound to the impl's: capture-free by construction (a local binder of the
 * contract shadows nothing it should not), the meaning alien-lean's capture-avoiding substitution gives the same
 * contract. They precede the impl's own contracts in its lowered body, so `--check-contracts` checks every impl
 * against the trait; a `decreases` clause only describes the trait and is skipped.
 */
export function xaTrCarryCtrs(cs: unknown, binds: unknown, acc: unknown): unknown {
  if ((pairp(cs) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaStrIn(stringDowncase(al_str(head(head(cs)))), "requires", "ensures"))) {
    return xaTrCarryCtrs(tail(cs), binds, cons(
      ((binds === null) ? head(cs) : cons(head(head(cs)), xaTrWrapPreds(tail(head(cs)), binds, null))),
      acc
    ));
  } else {
    return xaTrCarryCtrs(tail(cs), binds, acc);
  }
}

/** Lowers each method of one impl, returning `(lowered-defs . implemented-method-set)`. */
export function xaTrLowerMethods(ds: unknown, trec: unknown, tlow: unknown, tdisp: unknown, tycomp: unknown, tydisp: unknown, tysym: unknown, hps: unknown, seen: unknown, acc: unknown, ctx: unknown): unknown {
  if ((ds === null)) {
    return cons(reverse(acc), seen);
  } else {
    const r = xaTrLowerMethod(head(ds), trec, tlow, tdisp, tycomp, tydisp, tysym, hps, seen, ctx);
    return xaTrLowerMethods(tail(ds), trec, tlow, tdisp, tycomp, tydisp, tysym, hps, xaAvlPut(head(r), true, seen), cons(tail(r), acc), ctx);
  }
}

/**
 * Typed parameters of an inherited default method at one impl's target type: the trait's own parameter names
 * keep their spelling, so the default body binds exactly the names it was written against.
 */
export function xaTrDefaultParams(ps: unknown, tp: unknown, tysym: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrDefaultParams(tail(ps), tp, tysym, cons([stringToSymbol(head(head(ps))), xaTrSubstTp(tail(head(ps)), tp, tysym)], acc));
  }
}

/**
 * Substitutes the trait's type parameter `tp` with one impl's target type inside every type annotation of an
 * inherited default method body. Module flattening already qualified the body's member references when the
 * trait was declared inside `(module m ...)` (`xa-mod-rw-trait-method` rewrites a default entry exactly as an
 * impl method), so nothing here touches a call head, a binder name or quoted data: re-qualifying them here
 * renamed the `cmp` of `(let ((cmp ...)) ...)` into a module member and unbound the body's own local.
 */
export function xaTrDmSubst(xs: unknown, tp: unknown, tysym: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xs;
  } else {
    return xaTrDmList(xs, tp, tysym, null);
  }
}

/** Rewrites each element of a form's spine, preserving a dotted tail. */
export function xaTrDmList(xs: unknown, tp: unknown, tysym: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaTrRevOnto(acc, xs);
  } else {
    return xaTrDmList(tail(xs), tp, tysym, cons(xaTrDmExpr(head(xs), tp, tysym), acc));
  }
}

/**
 * Rewrites one expression, descending into the binding forms that carry type annotations and stopping at
 * quoted data.
 */
export function xaTrDmExpr(x: unknown, tp: unknown, tysym: unknown): unknown {
  if ((pairp(x) === null)) {
    return x;
  } else {
    const hn = (symbolp(head(x)) ? stringDowncase(al_str(head(x))) : null);
    if ((hn === null)) {
      return xaTrDmList(x, tp, tysym, null);
    } else if (al_truthy(xaStrIn(hn, "quote", "quasiquote", "__xa_vec_lit"))) {
      return x;
    } else if ((al_truthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(tail(x)) && pairp(nth(1n, x)))) {
      return cons(
        head(x),
        cons(xaTrDmBnds(nth(1n, x), tp, tysym, null), xaTrDmList(tail(tail(x)), tp, tysym, null))
      );
    } else if ((al_equal(hn, "lambda") && pairp(tail(x)))) {
      return xaTrDmLambda(x, tp, tysym);
    } else if ((al_truthy(xaStrIn(hn, "bind", "mv-let")) && pairp(tail(x)) && pairp(tail(tail(x))))) {
      return cons(
        head(x),
        cons(xaTrDmBinders(nth(1n, x), tp, tysym, null), xaTrDmList(tail(tail(x)), tp, tysym, null))
      );
    } else {
      return xaTrDmList(x, tp, tysym, null);
    }
  }
}

/**
 * Rewrites one `let`/`let*`/`par-let` binding list: a typed `((x T) init)` binder substitutes `T` and every
 * initializer is rewritten, while the binder's own name is left exactly as written.
 */
export function xaTrDmBnds(bs: unknown, tp: unknown, tysym: unknown, acc: unknown): unknown {
  if ((pairp(bs) === null)) {
    return reverse(acc);
  } else {
    return xaTrDmBnds(tail(bs), tp, tysym, cons(xaTrDmBnd(head(bs), tp, tysym), acc));
  }
}

/** Rewrites one binding entry's binder and initializer. */
export function xaTrDmBnd(b: unknown, tp: unknown, tysym: unknown): unknown {
  if ((pairp(b) === null)) {
    return b;
  } else {
    return cons(xaTrDmBinder(head(b), tp, tysym), xaTrDmList(tail(b), tp, tysym, null));
  }
}

/**
 * Rewrites one binder: `(x T)` and `(x T pred)` substitute `T` (and rewrite the refinement predicate); a bare
 * `x` is a value name and is never substituted, so a local spelled like the type parameter keeps its name.
 */
export function xaTrDmBinder(v: unknown, tp: unknown, tysym: unknown): unknown {
  if ((pairp(v) && pairp(tail(v)))) {
    return cons(head(v), cons(xaTrSubstTp(nth(1n, v), tp, tysym), xaTrDmList(tail(tail(v)), tp, tysym, null)));
  } else {
    return v;
  }
}

/** Rewrites a typed binder list (`lambda` parameters, `bind` and `mv-let` binders). */
export function xaTrDmBinders(ps: unknown, tp: unknown, tysym: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    return xaTrRevOnto(acc, ps);
  } else {
    return xaTrDmBinders(tail(ps), tp, tysym, cons(xaTrDmBinder(head(ps), tp, tysym), acc));
  }
}

/** Rewrites a nested `lambda`: its typed parameters, then its optional `-> R` return annotation and body. */
export function xaTrDmLambda(x: unknown, tp: unknown, tysym: unknown): unknown {
  return cons(
    head(x),
    cons(xaTrDmBinders(nth(1n, x), tp, tysym, null), xaTrDmLamRest(tail(tail(x)), tp, tysym))
  );
}

/** Rewrites a lambda's optional `-> R` return annotation and then everything after it. */
export function xaTrDmLamRest(rest: unknown, tp: unknown, tysym: unknown): unknown {
  if ((pairp(rest) && symbolp(head(rest)) && al_equal(al_str(head(rest)), "->") && pairp(tail(rest)))) {
    return cons(
      head(rest),
      cons(xaTrSubstTp(nth(1n, rest), tp, tysym), xaTrDmList(tail(tail(rest)), tp, tysym, null))
    );
  } else {
    return xaTrDmList(rest, tp, tysym, null);
  }
}

/**
 * Capability clause of an inherited default method, or nil when the trait declares it pure: the clause a `def`
 * takes, which names no capability at all for a pure method.
 */
export function xaTrDefaultCaps(effs: unknown): unknown {
  if ((effs === null)) {
    return null;
  } else if ((tail(effs) === null)) {
    return stringToSymbol(head(effs));
  } else {
    return xaTrSyms(effs, null);
  }
}

/**
 * Builds the lowered definition one impl inherits for a defaulted trait method it omits: the trait's own
 * parameter names, signature, contracts and body at the impl's target type, under the impl helper name of the
 * shared naming contract. Every parameter is concrete there, so Pass B resolves the sibling and supertrait
 * method calls of the body to the target's own impls and the inherited method dispatches no more than a
 * written one. The trait's `requires`/`ensures`/`decreases` clauses travel with the body, exactly as
 * `xa-tr-lower-method` carries them onto a written impl method, and the trait's type parameter is substituted
 * through every type annotation the body declares.
 */
export function xaTrDefaultDef(mrec: unknown, tlow: unknown, tp: unknown, tycomp: unknown, tysym: unknown, hps: unknown, ctx: unknown): unknown {
  const nm = xaTrMethodSym(tlow, tycomp, nth(0n, mrec), hps);
  const ps = xaTrDefaultParams(nth(2n, mrec), tp, tysym, null);
  const ret = xaTrSubstTp(nth(3n, mrec), tp, tysym);
  const cap = xaTrDefaultCaps(nth(4n, mrec));
  const ctrs = xaTrDmSubst(xaTrCarryCtrs(xaNthSafe(6n, mrec), null, null), tp, tysym);
  const body = xaTrDmSubst(nth(7n, mrec), tp, tysym);
  const body2 = xaAppendFast(ctrs, body);
  const tail_2 = ((cap === null) ? body2 : cons(cap, body2));
  return cons(sym("def"), cons(xaTrMethodHdr(nm, hps), cons(ps, cons(sym("->"), cons(ret, tail_2)))));
}

/**
 * Fails closed when an impl leaves a required trait method unimplemented, and generates the inherited
 * definition of every defaulted method it omits.
 */
export function xaTrInheritMethods(recs: unknown, seen: unknown, tlow: unknown, tp: unknown, tdisp: unknown, tycomp: unknown, tydisp: unknown, tysym: unknown, hps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(nth(0n, head(recs)), seen))) {
    return xaTrInheritMethods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, acc);
  } else if ((xaNthSafe(7n, head(recs)) === null)) {
    return xaTrInheritMethods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, cons(xaTrxuInheritX(head(recs), tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx), acc));
  } else {
    return xaTrInheritMethods(tail(recs), seen, tlow, tp, tdisp, tycomp, tydisp, tysym, hps, ctx, cons(xaTrDefaultDef(head(recs), tlow, tp, tycomp, tysym, hps, ctx), acc));
  }
}

/**
 * Fail-closed backstop for the naming contract: rejects two distinct `(trait, type, method)` triples that would
 * generate one `__xat_impl_` name. The z-encoding of `xa-tr-zenc` is injective, so `(impl (Ord A-B) ...)` and
 * `(impl (Ord A_B) ...)` lower to `__xat_impl_ord_az2db_cmp` and `__xat_impl_ord_az5fb_cmp` and this never fires;
 * it keeps a later generated `def` from silently answering both dispatch sites should the encoding ever regress.
 */
export function xaTrChkImplNameUniq(mangled: unknown, owner: unknown, ctx: unknown): unknown {
  const prev = xaAvlGet(("mn:" + mangled), ctx);
  if (((prev === null) || al_equal(tail(prev), owner))) {
    return xaAvlPut(("mn:" + mangled), owner, ctx);
  } else {
    throw new Error(("Impl error: trait impl methods " + (tail(prev) + (" and " + (owner + (" both generate " + (mangled + "; rename one so the generated names stay distinct")))))));
  }
}

/**
 * Binds each of a trait's methods for one impl target to its generated helper name, checking first that no
 * other impl method already claims that name.
 */
export function xaTrRegImplMethods(recs: unknown, tlow: unknown, tyident: unknown, tycomp: unknown, ctx: unknown): unknown {
  if ((recs === null)) {
    return ctx;
  } else {
    const m = nth(0n, head(recs));
    const owner = xaTrK3(tlow, tyident, m);
    const mangled = xaTrImplNameC(tlow, tycomp, m);
    const ctx1 = xaTrChkImplNameUniq(mangled, owner, ctx);
    return xaTrRegImplMethods(tail(recs), tlow, tyident, tycomp, xaAvlPut(("im:" + owner), mangled, ctx1));
  }
}

/** Records one impl of the program for the supertrait check that runs once the whole top level is lowered. */
export function xaTrNoteImpl(tlow: unknown, tdisp: unknown, tysym: unknown, tydisp: unknown, pat: unknown, ctx: unknown): unknown {
  return xaAvlPut(" ?impls", cons([tlow, tdisp, tysym, tydisp, pat], xaTrImplNotes(ctx)), ctx);
}

/** The impl records noted so far, in reverse declaration order. */
export function xaTrImplNotes(ctx: unknown): unknown {
  const h = xaAvlGet(" ?impls", ctx);
  if ((h === null)) {
    return null;
  } else {
    return tail(h);
  }
}

/**
 * Validates one `(impl (Trait Type) (def method ...) ...)` and returns `(lowered-defs . ctx)`. The target is a
 * named type: a structured one such as `(list i64)` is implemented through a parameterized impl of its
 * constructor (`xa-tr-lower-pimpl`), which keeps one impl per trait and constructor and so keeps coherence
 * decidable without an overlap search.
 */
export function xaTrLowerImpl(f: unknown, ctx: unknown): unknown {
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      pairp(hdr) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)) &&
      pairp(tail(hdr)) &&
      (tail(tail(hdr)) === null))
      ? true
      : (() => { throw new Error("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)"); })()
  );
  const tdisp = al_str(head(hdr));
  const tlow = stringDowncase(tdisp);
  const trhit = xaAvlGet(("t:" + tlow), ctx);
  const _tk = (
    (trhit === null)
      ? (() => { throw new Error(("Impl error: unknown trait " + tdisp)); })()
      : true
  );
  const trec = tail(trhit);
  const tysym = nth(1n, hdr);
  const tydisp = xaTrTyShow(tysym);
  const tylow = xaTrTyname(tysym);
  const tyhit = ((tylow === null) ? null : xaAvlGet(("ty:" + tylow), ctx));
  const _tyk = (
    ((al_truthy(tylow) && al_truthy(xaTrPrimTypeP(tylow))) || (!(tyhit === null)))
      ? true
      : (() => { throw new Error(("Impl error: invalid target type " + (tydisp + (" for trait " + (tdisp + "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)"))))); })()
  );
  const tycomp = xaTrZenc(tylow);
  const ikey = ("i:" + xaTrK2(tlow, tylow));
  const _dup = (
    al_truthy(xaSbHasP(ikey, ctx))
      ? (() => { throw new Error(("Impl error: duplicate impl of trait " + (tdisp + (" for " + tydisp)))); })()
      : true
  );
  const ds = tail(tail(f));
  const _d0 = (
    pairp(ds)
      ? true
      : (() => { throw new Error(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + " has no methods"))))); })()
  );
  const lr = xaTrLowerMethods(ds, trec, tlow, tdisp, tycomp, tydisp, tysym, null, null, null, ctx);
  const inh = xaTrInheritMethods(nth(2n, trec), tail(lr), tlow, nth(1n, trec), tdisp, tycomp, tydisp, tysym, null, ctx, null);
  const ctx1 = xaAvlPut(ikey, tydisp, ctx);
  return cons(
    xaAppendFast(head(lr), inh),
    xaTrRegImplMethods(nth(2n, trec), tlow, tylow, tycomp, xaTrNoteImpl(tlow, tdisp, tysym, tydisp, null, xaTrNoteInherited(inh, xaTrNameMod(tlow), ctx1)))
  );
}

/**
 * Tests whether an `(impl ...)` form is parameterized: its second element is the trait application and its
 * first the type-parameter list, where a concrete impl already holds a method definition.
 */
export function xaTrPimplFormP(f: unknown): unknown {
  return xaTrmpPimplFormP(f);
}

/**
 * Parses the type-parameter list of a parameterized impl into `((name Trait ...) ...)` in declaration order,
 * accepting a bare `a` for an unconstrained parameter and `(a Ord ...)` for a constrained one.
 */
export function xaTrPimplTps(xs: unknown, disp: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    throw new Error(("Impl error: malformed type parameter list of impl of trait " + disp));
  } else {
    const p = head(xs);
    const s = ((symbolp(p) && (!(p === null))) ? p : ((pairp(p) && al_truthy(xaProperListP(p)) && symbolp(head(p)) && (!(head(p) === null))) ? head(p) : (() => { throw new Error(("Impl error: malformed type parameter list of impl of trait " + disp)); })()));
    const nm = stringDowncase(al_str(s));
    const _v = (
      (al_truthy(xaPrimTypeNameP(nm)) ||
        al_truthy(xaSymBangP(s)) ||
        (stringFind(al_str(s), "/", 0n) >= 0n) ||
        al_truthy(xaSbHasP(nm, seen)))
        ? (() => { throw new Error(("Impl error: invalid type parameter " + (al_str(s) + (" of impl of trait " + disp)))); })()
        : true
    );
    const ts = (pairp(p) ? xaTrCnames(tail(p), ("impl of trait " + disp), al_str(s), null) : null);
    return xaTrPimplTps(tail(xs), disp, xaAvlPut(nm, true, seen), cons(cons(nm, ts), acc));
  }
}

/** Header type parameters of the templates one parameterized impl lowers to, mirroring its own declaration. */
export function xaTrPimplHps(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    const p = head(tps);
    return xaTrPimplHps(tail(tps), cons(
      (
        (tail(p) === null)
          ? stringToSymbol(head(p))
          : cons(stringToSymbol(head(p)), xaTrSyms(tail(p), null))
      ),
      acc
    ));
  }
}

/**
 * Lowercase names of the target arguments of a parameterized impl `(C a b)`, or nil when any argument is not a
 * distinct type parameter the impl declares: a blanket impl abstracts over its whole target, never over part.
 */
export function xaTrTargNames(xs: unknown, tps: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return null;
  } else if (((symbolp(head(xs)) && al_bool((!(head(xs) === null)))) === null)) {
    return null;
  } else {
    const nm = stringDowncase(al_str(head(xs)));
    if (((xaTrCpMemberP(nm, tps) === null) || al_truthy(xaSbHasP(nm, seen)))) {
      return null;
    } else {
      return xaTrTargNames(tail(xs), tps, xaAvlPut(nm, true, seen), cons(nm, acc));
    }
  }
}

/** Validates every constraint of a parameterized impl's type parameters against the declared traits. */
export function xaTrChkPimplTps(tps: unknown, disp: unknown, ctx: unknown): unknown {
  if ((tps === null)) {
    return true;
  } else {
    const _c = xaTrChkTraits(tail(head(tps)), head(head(tps)), ("impl of trait " + disp), ctx);
    return xaTrChkPimplTps(tail(tps), disp, ctx);
  }
}

/**
 * Validates one `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` and returns
 * `(method-templates . ctx)`. Coherence is enforced here: one parameterized impl per trait and constructor,
 * and never alongside a concrete impl of the same trait for a target of that constructor.
 */
export function xaTrLowerPimpl(f: unknown, ctx: unknown): unknown {
  const tpsraw = nth(1n, f);
  const hdr = nth(2n, f);
  const _sh = (
    (al_truthy(xaProperListP(f)) &&
      al_truthy(xaProperListP(hdr)) &&
      symbolp(head(hdr)) &&
      pairp(tail(hdr)) &&
      (tail(tail(hdr)) === null))
      ? true
      : (() => { throw new Error("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)"); })()
  );
  const tdisp = al_str(head(hdr));
  const tlow = stringDowncase(tdisp);
  const trhit = xaAvlGet(("t:" + tlow), ctx);
  const _tk = (
    (trhit === null)
      ? (() => { throw new Error(("Impl error: unknown trait " + tdisp)); })()
      : true
  );
  const trec = tail(trhit);
  const psplit = xaTrefPimplSplit(tpsraw, tdisp, null, null, null);
  const tps0 = xaTrPimplTps(head(psplit), tdisp, null, null);
  const _ct = xaTrChkPimplTps(tps0, tdisp, ctx);
  const _cs = xaTrefChkShorthand(tps0, ("impl of trait " + tdisp), ctx);
  const wcons = xaTrefWcons(nth(2n, psplit), nth(1n, psplit), ("impl of trait " + tdisp), ctx, null);
  const _dt = xaTrefChkDetermined(nth(1n, psplit), wcons, tdisp);
  const tps = xaTrefMergeIvars(tps0, wcons, null);
  const tysym = nth(1n, hdr);
  const tydisp = xaTrTyShow(tysym);
  const _tc = (
    (pairp(tysym) &&
      al_truthy(xaProperListP(tysym)) &&
      symbolp(head(tysym)) &&
      (!(head(tysym) === null)) &&
      pairp(tail(tysym)))
      ? true
      : (() => { throw new Error(("Impl error: invalid target type " + (tydisp + (" for trait " + tdisp)))); })()
  );
  const chead = stringDowncase(al_str(head(tysym)));
  const targs = xaTrTargNames(tail(tysym), tps, null, null);
  const _ta = (
    (al_truthy(targs) && al_equal(xaListLen(targs), xaListLen(tps)))
      ? true
      : (() => { throw new Error(("Impl error: target " + (tydisp + (" of trait " + (tdisp + " must apply its constructor to each declared type parameter exactly once"))))); })()
  );
  const _ca = xaTrChkCtor(chead, xaListLen(targs), tdisp, tydisp, ctx);
  const pkey = ("p:" + xaTrK2(tlow, chead));
  const _dup = (
    al_truthy(xaSbHasP(pkey, ctx))
      ? (() => { throw new Error(("Impl error: overlapping impls of trait " + (tdisp + (" for " + (tydisp + " and for an earlier target of the same constructor"))))); })()
      : true
  );
  const hps = xaTrefPimplHps(xaTrPimplHps(tps0, null), nth(1n, psplit), nth(2n, psplit));
  const hcomp = xaTrZenc(chead);
  const ds = tail(tail(tail(f)));
  const _d0 = (
    pairp(ds)
      ? true
      : (() => { throw new Error(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + " has no methods"))))); })()
  );
  const lr = xaTrLowerMethods(ds, trec, tlow, tdisp, hcomp, tydisp, tysym, hps, null, null, ctx);
  const inh = xaTrInheritMethods(nth(2n, trec), tail(lr), tlow, nth(1n, trec), tdisp, hcomp, tydisp, tysym, hps, ctx, null);
  const ctx1 = xaAvlPut(pkey, [tps, targs, tysym, tydisp], ctx);
  return cons(
    xaAppendFast(head(lr), inh),
    xaTrNoteImpl(tlow, tdisp, tysym, tydisp, tps, xaTrNoteInherited(inh, xaTrNameMod(tlow), ctx1))
  );
}

/** Tests whether any header parameter carries a `(a Trait ...)` constraint list. */
export function xaTrCparamListP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((pairp(ps) === null)) {
    return null;
  } else if (pairp(head(ps))) {
    return true;
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    al_equal(stringDowncase(al_str(head(ps))), ":where"))) {
    return true;
  } else {
    return xaTrCparamListP(tail(ps));
  }
}

/** Tests whether a `def` header declares at least one trait-constrained type parameter. */
export function xaTrCparamHdrP(hdr: unknown): unknown {
  if ((pairp(hdr) && al_truthy(xaProperListP(hdr)))) {
    return xaTrCparamListP(tail(hdr));
  } else {
    return null;
  }
}

/**
 * Lowercase name a `def`/`def-`/`defun`/`defun-local` header declares, or nil for a malformed header; both the
 * plain `(def f ...)` and the generic `(def (f a) ...)` spellings are accepted without validating them yet.
 */
export function xaTrDefName(f: unknown): unknown {
  const nm = xaDefHdrName(nth(1n, f));
  if (((nm === null) || (symbolp(nm) === null))) {
    return null;
  } else {
    return stringDowncase(al_str(nm));
  }
}

/**
 * Tests whether a name intrudes on the `__xat_` namespace the trait lowering owns (impl helpers
 * `__xat_impl_<trait>_<type>_<method>`, specializations `<fn>__xat_<type>...` and template checks).
 */
export function xaTrReservedNameP(nm: unknown): unknown {
  if ((nm === null)) {
    return null;
  } else {
    return al_bool((stringFind(nm, "__xat_", 0n) >= 0n));
  }
}

/**
 * Lowercase names of the fields of a struct or of one ADT variant (`f` or `(f T)` entries): every generated
 * accessor and updater name is derived from one of them.
 */
export function xaTrFieldNames(fields: unknown, acc: unknown): unknown {
  if ((pairp(fields) === null)) {
    return acc;
  } else {
    const fl = head(fields);
    const nm = ((symbolp(fl) && (!(fl === null))) ? stringDowncase(al_str(fl)) : ((pairp(fl) && symbolp(head(fl)) && (!(head(fl) === null))) ? stringDowncase(al_str(head(fl))) : null));
    return xaTrFieldNames(tail(fields), ((nm === null) ? acc : cons(nm, acc)));
  }
}

/** Lowercase names the variants of one `data` declaration bind: each constructor and its field names. */
export function xaTrVariantNames(vars: unknown, acc: unknown): unknown {
  if ((pairp(vars) === null)) {
    return acc;
  } else {
    const v = head(vars);
    return xaTrVariantNames(tail(vars), ((symbolp(v) && (!(v === null))) ? cons(stringDowncase(al_str(v)), acc) : ((pairp(v) && symbolp(head(v)) && (!(head(v) === null))) ? xaTrFieldNames(tail(v), cons(stringDowncase(al_str(head(v))), acc)) : acc)));
  }
}

/**
 * Lowercase names of the methods a trait declaration introduces as global call names, a default method's own
 * name included (its entry is headed by the `def` keyword, not by the method name).
 */
export function xaTrMethodNames(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return acc;
  } else {
    return xaTrMethodNames(tail(ms), xaTrConsMethodName(head(ms), acc));
  }
}

/**
 * Name one trait body entry binds as a global call name, or the accumulator unchanged for an entry that binds
 * none (the `:super` keyword and the supertrait clauses that follow it).
 */
export function xaTrConsMethodName(m: unknown, acc: unknown): unknown {
  if (al_truthy(xaTrDmethodP(m))) {
    return cons(stringDowncase(al_str(nth(1n, m))), acc);
  } else if ((pairp(m) && symbolp(head(m)) && (!(head(m) === null)))) {
    return cons(stringDowncase(al_str(head(m))), acc);
  } else {
    return acc;
  }
}

/**
 * Lowercase names one top-level form binds: a definition, macro, FFI import or `defvar` name, a struct or ADT
 * with its fields, variants and variant fields, a type alias, or a trait with its methods. A form left wrapped
 * by module flattening is read through its `__xa_mod_top` wrapper. Every name a generated helper (`make-`, `-p`,
 * accessor, updater, constructor) can be derived from is included.
 */
export function xaTrBinderNames(f: unknown): unknown {
  if (((pairp(f) && (symbolp(head(f)) && pairp(tail(f)))) === null)) {
    return null;
  } else {
    const hn = stringDowncase(al_str(head(f)));
    const disp = xaTrHdrDisp(nth(1n, f));
    if (al_equal(hn, "__xa_mod_top")) {
      if (pairp(tail(tail(f)))) {
        return xaTrBinderNames(nth(2n, f));
      } else {
        return null;
      }
    } else if (al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local"))) {
      const nm = xaTrDefName(f);
      if ((nm === null)) {
        return null;
      } else {
        return [nm];
      }
    } else if (al_truthy(xaStrIn(hn, "defmacro", "extern-c", "defvar"))) {
      if ((symbolp(nth(1n, f)) && (!(nth(1n, f) === null)))) {
        return [stringDowncase(al_str(nth(1n, f)))];
      } else {
        return null;
      }
    } else if ((disp === null)) {
      return null;
    } else if (al_truthy(xaStrIn(hn, "struct", "defstruct"))) {
      return xaTrFieldNames(tail(tail(f)), [stringDowncase(disp)]);
    } else if (al_equal(hn, "data")) {
      return xaTrVariantNames(tail(tail(f)), [stringDowncase(disp)]);
    } else if (al_equal(hn, "type")) {
      return [stringDowncase(disp)];
    } else if (al_equal(hn, "trait")) {
      return xaTrMethodNames(tail(tail(f)), [stringDowncase(disp)]);
    } else {
      return null;
    }
  }
}

/** First name of a list that intrudes on the reserved `__xat_` namespace, or nil. */
export function xaTrFirstReserved(nms: unknown): unknown {
  if ((nms === null)) {
    return null;
  } else if (al_truthy(xaTrReservedNameP(head(nms)))) {
    return head(nms);
  } else {
    return xaTrFirstReserved(tail(nms));
  }
}

/**
 * Fails closed before the trait passes lower anything when user source binds a `__xat_` name at the top level:
 * a definition, an ADT constructor or field, a struct, macro, FFI import or alias so named would otherwise
 * silently take the place of a generated impl helper or specialization. Only binders are rejected, so a program
 * may still call a generated name by the shared naming contract.
 */
export function xaTrChkReserved(forms: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else {
    const bad = xaTrFirstReserved(xaTrBinderNames(head(forms)));
    if ((bad === null)) {
      return xaTrChkReserved(tail(forms));
    } else {
      throw new Error(("Trait error: forbidden internal compiler name " + (bad + ": the __xat_ prefix is reserved for trait lowering")));
    }
  }
}

/**
 * Detects forms the compiler itself prepared: the embedded stdlib region `(__xa_std_begin)` is only added by
 * `xa-prep-std-forms` after a full expansion, and user source can never spell an `__xa_` form. The sandbox and
 * JIT front ends re-scan their own expansion through `xa-scan-top-loop`, so this marks a second run in which
 * every `__xat_` definition is a helper the first run generated.
 */
export function xaTrPreparedP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) && al_equal(head(head(forms)), sym("__xa_std_begin")))) {
    return true;
  } else {
    return xaTrPreparedP(tail(forms));
  }
}

/** Scans the top level for trait syntax, constrained generic headers, or a binder taking a reserved name. */
export function xaTrNeedsLoop(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "trait") || al_equal(hn, "impl"))) {
        return true;
      } else if ((al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
        al_truthy(xaTrCparamHdrP(nth(1n, f))))) {
        return true;
      } else if ((!(xaTrFirstReserved(xaTrBinderNames(f)) === null))) {
        return true;
      } else if (al_truthy(xaTrdynNeedsP([f], 0n))) {
        return true;
      } else {
        return xaTrNeedsLoop(tail(forms));
      }
    } else {
      return xaTrNeedsLoop(tail(forms));
    }
  }
}

/**
 * Whole-program gate: both trait passes are skipped unless the program uses the feature at all. A binder taking
 * a reserved `__xat_` name counts, so Pass A reaches it and rejects it even in a trait-free program. Forms the
 * compiler already expanded (`xa-tr-prepared-p`) never need the passes again: re-running Pass A there would
 * reject the impl helpers and specializations the first run generated, so the passes are idempotent.
 */
export function xaTrNeedsP(forms: unknown): unknown {
  if (al_truthy(xaTrPreparedP(forms))) {
    return null;
  } else {
    return xaTrNeedsLoop(forms);
  }
}

/**
 * Separate-compilation gate: a unit with no trait syntax of its own still needs both passes when a sibling's
 * XIF1 preamble carries trait or impl metadata, which is the only way its trait-method calls resolve.
 */
export function xaTrIfmNeedsP(ifm: unknown): unknown {
  if ((ifm === null)) {
    return null;
  } else {
    const f = head(ifm);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_truthy(xaStrIn(
        stringDowncase(al_str(head(f))),
        "__xa_trait_meta",
        "__xa_impl_meta",
        "__xa_trait_meta2",
        "__xa_impl_meta2"
      )))) {
      return true;
    } else {
      return xaTrIfmNeedsP(tail(ifm));
    }
  }
}

/**
 * Module a surface `(impl ...)` block was written in: the prefix module flattening gave its method definitions,
 * or nil for an impl written at the top level. The lowered helpers of a module's impl keep that module's
 * privacy, so its methods may call the module's own private helpers exactly as its functions do.
 */
export function xaTrImplOwner(f: unknown): unknown {
  return xaTrImplOwnerLoop(tail(f));
}

/**
 * First module prefix a method definition inside an impl block carries, skipping the header forms that
 * precede it (a parameterized impl writes its type parameters and target before the first `def`).
 */
export function xaTrImplOwnerLoop(xs: unknown): unknown {
  if ((pairp(xs) === null)) {
    return null;
  } else if ((pairp(head(xs)) &&
    symbolp(head(head(xs))) &&
    (!(head(head(xs)) === null)) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(xs)))), "def", "defun", "def-", "defun-local")) &&
    pairp(tail(head(xs))) &&
    symbolp(nth(1n, head(xs))) &&
    (!(nth(1n, head(xs)) === null)))) {
    return xaTrNameMod(stringDowncase(al_str(nth(1n, head(xs)))));
  } else {
    return xaTrImplOwnerLoop(tail(xs));
  }
}

/**
 * Records the module that wrote one impl against each helper its methods lowered to, under the `io:` keys
 * `xa-tr-own-privs` reads back. The helpers carry the shared global naming contract, so their own names cannot
 * say which module's private helpers their bodies may call.
 */
export function xaTrNoteOwners(ds: unknown, owner: unknown, ctx: unknown): unknown {
  if ((ds === null)) {
    return ctx;
  } else {
    const nm = xaTrDefName(head(ds));
    return xaTrNoteOwners(tail(ds), owner, (
      ((nm === null) || al_truthy(xaSbHasP(("io:" + nm), ctx)))
        ? ctx
        : xaAvlPut(("io:" + nm), owner, ctx)
    ));
  }
}

/**
 * Records the trait's own module as the owner of every default method body an impl inherits. That body is the
 * trait declaration's code, copied verbatim from inside `(module m ...)`, so it keeps the privacy of the
 * module that wrote it and may call that module's `def-` helpers even when the impl itself is written outside
 * `m`. A written impl method records the module that wrote the impl instead, which `xa-tr-lower-loop` does
 * afterwards and which never overwrites an owner recorded here.
 */
export function xaTrNoteInherited(ds: unknown, tmod: unknown, ctx: unknown): unknown {
  if ((tmod === null)) {
    return ctx;
  } else {
    return xaTrNoteOwners(ds, tmod, ctx);
  }
}

/** Rewrites the program, dropping trait declarations and replacing each impl with its lowered methods. */
export function xaTrLowerLoop(forms: unknown, ctx: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(acc), ctx);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "trait")) {
        return xaTrLowerLoop(tail(forms), ctx, acc);
      } else if (al_equal(hn, "impl")) {
        const _rt = xaTrmpChkRecTargets(f, ctx);
        const r = (al_truthy(xaTrmpImplFormP(f, ctx)) ? xaTrmpLowerImpl(f, ctx) : (al_truthy(xaTrPimplFormP(f)) ? xaTrLowerPimpl(f, ctx) : xaTrLowerImpl(f, ctx)));
        const own = xaTrImplOwner(f);
        const ctx1 = ((own === null) ? tail(r) : xaTrNoteOwners(head(r), own, tail(r)));
        return xaTrLowerLoop(tail(forms), ctx1, xaAppendFast(reverse(head(r)), acc));
      } else {
        return xaTrLowerLoop(tail(forms), ctx, cons(f, acc));
      }
    } else {
      return xaTrLowerLoop(tail(forms), ctx, cons(f, acc));
    }
  }
}

/**
 * Tests whether a type implements a trait through a registered impl of its exact shape, or through the
 * parameterized impl of its constructor: the structural coherence question a supertrait obligation asks.
 */
export function xaTrHasAnyImplP(tlow: unknown, ty: unknown, ctx: unknown): unknown {
  const ident = xaTrTyIdent(ty);
  const head_2 = xaTrTyHead(ty);
  return al_or(
    (al_truthy(ident) ? xaSbHasP(("i:" + xaTrK2(tlow, ident)), ctx) : null),
    () => (pairp(ty) ? (al_truthy(head_2) ? xaSbHasP(("p:" + xaTrK2(tlow, head_2)), ctx) : null) : null)
  );
}

/** Fails closed when one impl's target type implements the trait but not every supertrait the trait requires. */
export function xaTrChkSuperList(ss: unknown, rec: unknown, ctx: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy(xaTrSuperOkP(head(ss), rec, ctx))) {
    return xaTrChkSuperList(tail(ss), rec, ctx);
  } else {
    throw new Error(("Impl error: type " + (nth(3n, rec) + (" must implement supertrait " + (xaTrTraitDisp(head(ss), ctx) + (" required by " + nth(1n, rec)))))));
  }
}

/**
 * Tests one supertrait obligation of one impl. A concrete impl asks only whether its target implements the
 * supertrait; a parameterized impl is held to the same obligation structurally, over its whole constructor.
 */
export function xaTrSuperOkP(slow: unknown, rec: unknown, ctx: unknown): unknown {
  const ty = nth(2n, rec);
  const cps = xaNthSafe(4n, rec);
  if ((cps === null)) {
    return xaTrHasAnyImplP(slow, ty, ctx);
  } else {
    return xaTrPsuperOkP(slow, ty, cps, ctx);
  }
}

/**
 * Tests the supertrait obligation of a parameterized impl `(impl ((a Bounds) ...) (Trait (C a ...)) ...)`.
 * A concrete impl of the exact target satisfies it; otherwise the supertrait needs a parameterized impl of
 * the same constructor whose own element constraints this impl's bounds already entail. That is what rejects
 * `(impl (a) (Ord (list a)) ...)` beside `(impl ((a Eq)) (Eq (list a)) ...)`: the unconstrained `a` cannot
 * promise the `Eq a` the supertrait's impl demands, so no `Eq (list a)` exists for every `a`.
 */
export function xaTrPsuperOkP(slow: unknown, ty: unknown, cps: unknown, ctx: unknown): unknown {
  const ident = xaTrTyIdent(ty);
  const head_2 = ((pairp(ty) && al_truthy(xaProperListP(ty))) ? xaTrTyHead(ty) : null);
  const hit = ((head_2 === null) ? null : xaAvlGet(("p:" + xaTrK2(slow, head_2)), ctx));
  if ((al_truthy(ident) && al_truthy(xaSbHasP(("i:" + xaTrK2(slow, ident)), ctx)))) {
    return true;
  } else if ((hit === null)) {
    return null;
  } else {
    return xaTrEntailArgs(nth(0n, tail(hit)), tail(ty), cps, ctx);
  }
}

/**
 * Tests that every element constraint the supertrait's parameterized impl places on its type argument in one
 * position is already carried by the bound this impl declares on the parameter in that position.
 */
export function xaTrEntailArgs(stps: unknown, targs: unknown, cps: unknown, ctx: unknown): unknown {
  if ((stps === null)) {
    return true;
  } else if ((pairp(targs) === null)) {
    return null;
  } else if (al_truthy(xaTrEntailOne(tail(head(stps)), head(targs), cps, ctx))) {
    return xaTrEntailArgs(tail(stps), tail(targs), cps, ctx);
  } else {
    return null;
  }
}

/**
 * Tests that the bounds this impl declares on one of its type parameters cover every trait `need` lists, the
 * supertrait closure of those bounds included.
 */
export function xaTrEntailOne(need: unknown, a: unknown, cps: unknown, ctx: unknown): unknown {
  const nm = ((symbolp(a) && (!(a === null))) ? stringDowncase(al_str(a)) : null);
  const hit = ((nm === null) ? null : xaTrCpAssoc(nm, cps));
  const have = ((hit === null) ? null : xaTrLowList(xaTrCloseBounds(tail(hit), ctx), null));
  return xaTrTraitsCoverP(xaTrLowList(need, null), have);
}

/** The `(name . bounds)` entry one type parameter has in a constraint list, or nil when it is not there. */
export function xaTrCpAssoc(nm: unknown, cps: unknown): unknown {
  if ((cps === null)) {
    return null;
  } else if (al_equal(nm, head(head(cps)))) {
    return head(cps);
  } else {
    return xaTrCpAssoc(nm, tail(cps));
  }
}

/** Tests that every lowercase trait name of `need` occurs in `have`. */
export function xaTrTraitsCoverP(need: unknown, have: unknown): unknown {
  if ((need === null)) {
    return true;
  } else if (al_truthy(xaTrEffMemberP(head(need), have))) {
    return xaTrTraitsCoverP(tail(need), have);
  } else {
    return null;
  }
}

/**
 * Checks the supertrait obligation of every impl the unit lowered, concrete and parameterized alike. It runs
 * once the whole top level is lowered, so an `(impl (Eq T) ...)` may be written after the `(impl (Ord T) ...)`
 * whose supertrait it satisfies, and a parameterized target is satisfied by a parameterized supertrait impl of
 * the same constructor.
 */
export function xaTrChkSupers(notes: unknown, ctx: unknown): unknown {
  if ((notes === null)) {
    return true;
  } else {
    const _c = xaTrChkSuperList(xaTrAllSupers(nth(0n, head(notes)), ctx), head(notes), ctx);
    return xaTrChkSupers(tail(notes), ctx);
  }
}

/**
 * Pass A entry point: `(forms . ctx)` with traits validated, impls lowered and declarations removed. The unit's ADT
 * variants ride in the context for the carried-contract capture check (`xa-tr-ref-tn`).
 */
export function xaTrPassA(forms: unknown, seedctx: unknown): unknown {
  const _rsv = xaTrChkReserved(forms);
  const ctx00 = xaTrAliasEnv(forms, seedctx);
  const ctx0 = xaAvlPut(" ?rtn", xaRefCollectVars(forms, null), ctx00);
  const r = xaTrdynPassA(
    forms,
    xaTrLowerLoop(forms, xaTrCollectTraits(forms, xaTrCollectTypes(forms, ctx0)), null)
  );
  const _sup = xaTrChkSupers(xaTrImplNotes(tail(r)), tail(r));
  const _msup = xaTrmpChkSupers(xaTrmpNotes(tail(r)), tail(r));
  return xaTrxuPassAPost(forms, r);
}

/**
 * Renders one trait method as its metadata tuple `(<method> ((<param> <type>) ...) <ret> (<effect> ...))`, with a
 * fifth `((requires ...) (ensures ...) ...)` slot when the method declares contracts, so an impl in a sibling
 * unit carries the trait's contracts exactly as an impl in the declaring unit does.
 */
export function xaTrMetaMethods(recs: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    const ctrs = xaNthSafe(6n, r);
    const base = [nth(1n, r), xaTrMetaParams(nth(2n, r), null), nth(3n, r), nth(4n, r)];
    return xaTrMetaMethods(tail(recs), cons(((ctrs === null) ? base : xaAppendFast(base, [ctrs])), acc));
  }
}

/**
 * Renders a trait method's parameters as `(<name> <type>)` lists, the one shape the XIF1 line protocol, the
 * linker's validator and `xa-tr-seed-params` all agree on (the trait table's own `(name . type)` pairs never
 * cross a unit boundary).
 */
export function xaTrMetaParams(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrMetaParams(tail(ps), cons([head(head(ps)), tail(head(ps))], acc));
  }
}

/** Rebuilds the `(name . type)` parameter pairs of a seeded trait method from its metadata tuple. */
export function xaTrSeedParams(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    return xaTrSeedParams(tail(ps), cons(cons(nth(0n, head(ps)), nth(1n, head(ps))), acc));
  }
}

/**
 * Metadata record of one trait the unit declares itself, read back from the validated trait table. A trait
 * with supertraits carries them in a sixth slot, so a sibling unit's `(impl (Ord T) ...)` is held to the same
 * supertrait obligation as one written beside the declaration; a trait with none keeps the five-slot record.
 */
export function xaTrTraitMeta(tlow: unknown, ctx: unknown): unknown {
  const hit = xaAvlGet(("t:" + tlow), ctx);
  if ((hit === null)) {
    return null;
  } else {
    const v = tail(hit);
    const sup = xaNthSafe(3n, v);
    const base = [sym("__xa_trait_meta"), tlow, nth(0n, v), nth(1n, v), xaTrMetaMethods(nth(2n, v), null)];
    if ((sup === null)) {
      return base;
    } else {
      return xaAppendFast(base, [sup]);
    }
  }
}

/**
 * Metadata record of one impl the unit provides, naming each method it defines under the shared mangling contract,
 * read from the impl block itself rather than the trait table. A parameterized impl passes its type-parameter list as `bp`: its record names the target CONSTRUCTOR, lists the `__xat_bimpl_` templates and carries a fifth constraint slot, so the linker rejects two units implementing one trait for one whole constructor.
 */
export function xaTrImplMeta(f: unknown, tlow: unknown, tylow: unknown, bp: unknown): unknown {
  const ms = (
    (tylow === null)
      ? null
      : xaTrImplMetaMethods((al_truthy(bp) ? tail(tail(tail(f))) : tail(tail(f))), tlow, tylow, bp, null)
  );
  if ((ms === null)) {
    return null;
  } else if (al_truthy(bp)) {
    return [sym("__xa_impl_meta"), tlow, tylow, ms, xaTrBimplCons(bp, null)];
  } else {
    return [sym("__xa_impl_meta"), tlow, tylow, ms];
  }
}

/** Collects the `(<method> <mangled>)` pairs of the methods one impl block defines. */
export function xaTrImplMetaMethods(ds: unknown, tlow: unknown, tylow: unknown, bp: unknown, acc: unknown): unknown {
  if ((pairp(ds) === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const nm = (
      (pairp(d) &&
        symbolp(head(d)) &&
        pairp(tail(d)) &&
        symbolp(nth(1n, d)) &&
        al_truthy(xaStrIn(stringDowncase(al_str(head(d))), "def", "defun", "def-", "defun-local")))
        ? xaTrBaseName(stringDowncase(al_str(nth(1n, d))))
        : null
    );
    return xaTrImplMetaMethods(tail(ds), tlow, tylow, bp, (
      (nm === null)
        ? acc
        : cons(
          [nm, (al_truthy(bp) ? xaTrBimplName(tlow, xaTrZenc(tylow), nm) : xaTrImplName(tlow, tylow, nm))],
          acc
        )
    ));
  }
}

/**
 * Walks the unit's own top level, emitting one metadata record per `trait` and per `impl` it declares. A trait
 * or impl seeded from a sibling's interface is deliberately not re-emitted: exactly one unit owns each, which
 * is what lets the linker reject a duplicate across units.
 */
export function xaTrMetasLoop(forms: unknown, ctx: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      const hdr = nth(1n, f);
      const hok = (pairp(hdr) && symbolp(head(hdr)));
      if ((al_equal(hn, "trait") && al_truthy(hok))) {
        return xaTrMetasLoop(tail(forms), ctx, xaTrConsMeta(xaTrmpTraitMetaAny(stringDowncase(al_str(head(hdr))), ctx), acc));
      } else if (al_equal(hn, "impl")) {
        return xaTrMetasLoop(tail(forms), ctx, xaTrConsMeta(xaTrmpImplMetaAny(f, hdr, ctx), acc));
      } else {
        return xaTrMetasLoop(tail(forms), ctx, acc);
      }
    } else {
      return xaTrMetasLoop(tail(forms), ctx, acc);
    }
  }
}

/**
 * Accumulates one metadata record, dropping the nil a malformed declaration yields (the unit's own compile
 * reports it; interface derivation never turns a diagnostic into a crash).
 */
export function xaTrConsMeta(m: unknown, acc: unknown): unknown {
  if ((m === null)) {
    return acc;
  } else {
    return cons(m, acc);
  }
}

/**
 * Exposes a unit's own trait and impl metadata for cross-unit seeding, nil for the common unit that declares
 * neither. `xa-xao-iface` emits each record as an XIF1 `M` line.
 */
export function xaTrMetas(forms: unknown): unknown {
  if ((xaTrDeclP(forms) === null)) {
    return null;
  } else {
    return xaTrMetasLoop(forms, xaTrCollectTraits(forms, xaAvlPut(" ?iface", true, xaTrAliasEnv(forms, null))), null);
  }
}

/** Cheap gate: does the unit declare any `trait` or `impl` of its own? */
export function xaTrDeclP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    pairp(tail(head(forms))) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(forms)))), "trait", "impl")))) {
    return true;
  } else {
    return xaTrDeclP(tail(forms));
  }
}

/**
 * Rebuilds the trait table of a sibling unit from its `__xa_trait_meta` records, the supertraits of its
 * optional sixth slot included, so a supertrait obligation a sibling unit declared is enforced on an impl
 * written here exactly as on one written beside the declaration.
 */
export function xaTrSeedTrait(f: unknown, ctx: unknown): unknown {
  const tlow = nth(1n, f);
  const recs = xaTrSeedMethods(nth(4n, f), nth(3n, f), null);
  const sup = xaTrSeedSupers(xaNthSafe(5n, f), null);
  const ctx1 = xaAvlPut(("t:" + tlow), [nth(2n, f), nth(3n, f), recs, sup], ctx);
  return xaTrAddMethods(recs, tlow, ctx1);
}

/** Lowercases the supertrait names of a seeded trait record; the trait table holds every trait name lowercased. */
export function xaTrSeedSupers(ss: unknown, acc: unknown): unknown {
  if ((pairp(ss) === null)) {
    return reverse(acc);
  } else if (stringp(head(ss))) {
    return xaTrSeedSupers(tail(ss), cons(stringDowncase(head(ss)), acc));
  } else {
    return xaTrSeedSupers(tail(ss), acc);
  }
}

/**
 * Rebuilds the method records of a seeded trait, recomputing each dispatch index and keeping the contracts its
 * optional fifth slot carries.
 */
export function xaTrSeedMethods(ms: unknown, tp: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const m = head(ms);
    const ps = xaTrSeedParams(nth(1n, m), null);
    return xaTrSeedMethods(tail(ms), tp, cons(
      [
        stringDowncase(nth(0n, m)),
        nth(0n, m),
        ps,
        nth(2n, m),
        nth(3n, m),
        xaTrDispIdx(ps, tp, 0n),
        xaNthSafe(4n, m)
      ],
      acc
    ));
  }
}

/**
 * Registers one seeded `__xa_impl_meta` record so its methods dispatch like a local impl. Seeded impls always name a
 * plain type, so the mangled component is that name's own z-encoding; a 5-slot blanket-impl coherence record names a constructor, not a type, and seeds nothing (the linker alone enforces it).
 */
export function xaTrSeedImpl(f: unknown, ctx: unknown): unknown {
  const trhit = xaAvlGet(("t:" + nth(1n, f)), ctx);
  if (((trhit === null) || al_equal(xaListLen(f), 5n))) {
    return ctx;
  } else {
    return xaTrmpSeedNoteOld(
      f,
      tail(trhit),
      xaTrRegImplMethods(nth(2n, tail(trhit)), nth(1n, f), nth(2n, f), xaTrZenc(nth(2n, f)), xaAvlPut(("i:" + xaTrK2(nth(1n, f), nth(2n, f))), nth(2n, f), ctx))
    );
  }
}

/**
 * Tests whether a metadata slot holds a non-empty string, the shape every name slot of a trait or impl record
 * must take before it may seed this unit's trait table.
 */
export function xaTrMetaStrP(x: unknown): unknown {
  return (stringp(x) && al_bool((al_len(x) > 0n)));
}

/** Validates the `(("<param>" <type>) ...)` parameter list of one seeded trait method. */
export function xaTrValidParamsP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else if ((pairp(head(ps)) &&
    al_truthy(xaProperListP(head(ps))) &&
    al_equal(xaListLen(head(ps)), 2n) &&
    al_truthy(xaTrMetaStrP(head(head(ps)))))) {
    return xaTrValidParamsP(tail(ps));
  } else {
    return null;
  }
}

/** Validates the effect clause of one seeded trait method: a list of lowercase effect names. */
export function xaTrValidEffsP(es: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if ((pairp(es) === null)) {
    return null;
  } else if (al_truthy(xaTrMetaStrP(head(es)))) {
    return xaTrValidEffsP(tail(es));
  } else {
    return null;
  }
}

/**
 * Validates the optional contract slot of a seeded trait method: a non-empty proper list of `requires` / `ensures`
 * / `decreases` clauses, each a proper list with at least one predicate.
 */
export function xaTrValidCtrsP(cs: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if ((pairp(cs) === null)) {
    return null;
  } else if ((pairp(head(cs)) &&
    al_truthy(xaProperListP(head(cs))) &&
    symbolp(head(head(cs))) &&
    pairp(tail(head(cs))) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(head(cs)))), "requires", "ensures", "decreases")))) {
    return xaTrValidCtrsP(tail(cs));
  } else {
    return null;
  }
}

/**
 * Validates the optional supertrait slot of a seeded `__xa_trait_meta` record: a proper list of non-empty
 * trait names. It mirrors `xal-xif-trait-supers-p` in `tools/xa_xao_linker.aln` exactly, so both ends of the
 * XIF1 interface accept the same records.
 */
export function xaTrValidSupersP(ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if ((pairp(ss) === null)) {
    return null;
  } else if (al_truthy(xaTrMetaStrP(head(ss)))) {
    return xaTrValidSupersP(tail(ss));
  } else {
    return null;
  }
}

/** Validates the method list of a seeded `__xa_trait_meta` record (four slots, or five with contracts). */
export function xaTrValidMethodsP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if ((pairp(ms) === null)) {
    return null;
  } else if ((pairp(head(ms)) &&
    al_truthy(xaProperListP(head(ms))) &&
    (al_equal(xaListLen(head(ms)), 4n) ||
      (al_equal(xaListLen(head(ms)), 5n) &&
        pairp(nth(4n, head(ms))) &&
        al_truthy(xaTrValidCtrsP(nth(4n, head(ms)))))) &&
    al_truthy(xaTrMetaStrP(nth(0n, head(ms)))) &&
    al_truthy(xaTrValidParamsP(nth(1n, head(ms)))) &&
    (!(nth(2n, head(ms)) === null)) &&
    al_truthy(xaTrValidEffsP(nth(3n, head(ms)))))) {
    return xaTrValidMethodsP(tail(ms));
  } else {
    return null;
  }
}

/** Validates the `(("<method>" "<mangled>") ...)` list of a seeded `__xa_impl_meta` record. */
export function xaTrValidImplMethodsP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if ((pairp(ms) === null)) {
    return null;
  } else if ((pairp(head(ms)) &&
    al_truthy(xaProperListP(head(ms))) &&
    al_equal(xaListLen(head(ms)), 2n) &&
    al_truthy(xaTrMetaStrP(nth(0n, head(ms)))) &&
    al_truthy(xaTrMetaStrP(nth(1n, head(ms)))))) {
    return xaTrValidImplMethodsP(tail(ms));
  } else {
    return null;
  }
}

/**
 * Tests whether a sibling unit's interface record is a well-formed trait or impl record; `xa-xao-chk-ifitems`
 * fails closed on anything else, so `xa-tr-seed-ctx` only ever walks shapes it can trust. The checks mirror
 * `xal-xif-valid-meta-p` in `tools/xa_xao_linker.aln` exactly, so both ends accept the same records.
 */
export function xaTrValidMetaP(m: unknown): unknown {
  const h = stringDowncase(al_str(head(m)));
  if (al_truthy(xaStrIn(h, "__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat"))) {
    return xaTrmpValidMetaP(m);
  } else if (al_equal(h, "__xa_trait_meta")) {
    return (
      al_truthy(xaProperListP(m))
        ? (
          (xaListLen(m) >= 5n)
            ? (
              (xaListLen(m) <= 6n)
                ? (
                  al_truthy(xaTrMetaStrP(nth(1n, m)))
                    ? (
                      al_truthy(xaTrMetaStrP(nth(2n, m)))
                        ? (
                          al_truthy(xaTrMetaStrP(nth(3n, m)))
                            ? (
                              pairp(nth(4n, m))
                                ? (
                                  al_truthy(xaProperListP(nth(4n, m)))
                                    ? (
                                      al_truthy(xaTrValidMethodsP(nth(4n, m)))
                                        ? (
                                          al_equal(xaListLen(m), 5n)
                                            ? true
                                            : (al_truthy(xaProperListP(nth(5n, m))) ? xaTrValidSupersP(nth(5n, m)) : null)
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
  } else if (al_equal(h, "__xa_impl_meta")) {
    return (
      al_truthy(xaProperListP(m))
        ? (
          (xaListLen(m) >= 4n)
            ? (
              (xaListLen(m) <= 5n)
                ? (
                  al_truthy(xaTrMetaStrP(nth(1n, m)))
                    ? (
                      al_truthy(xaTrMetaStrP(nth(2n, m)))
                        ? (
                          pairp(nth(3n, m))
                            ? (
                              al_truthy(xaProperListP(nth(3n, m)))
                                ? (
                                  al_truthy(xaTrValidImplMethodsP(nth(3n, m)))
                                    ? (al_equal(xaListLen(m), 4n) ? true : xaTrValidImplConsP(nth(4n, m)))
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
  } else {
    return null;
  }
}

/**
 * Seeds the trait table from a sibling unit's interface metadata before Pass A validates this unit, stashing the
 * interface forms themselves so `xa-tr-alias-env` can read the type aliases they export.
 */
export function xaTrSeedCtx(forms: unknown, ctx: unknown): unknown {
  return xaTrSeedLoop(xaTrmpImplsLast(forms, null, null), xaAvlPut(" ?ifm", forms, ctx));
}

/**
 * Records the variant constructors of a sibling ADT (`(("<variant>" tag (field ...) ...) ...)` of its
 * `__xa_data_meta`) so a constructor call there infers the data type, as for a local `data` declaration.
 */
export function xaTrSeedVariants(vs: unknown, tlow: unknown, ctx: unknown): unknown {
  if ((pairp(vs) === null)) {
    return ctx;
  } else if ((pairp(head(vs)) && stringp(head(head(vs))))) {
    return xaTrSeedVariants(tail(vs), tlow, xaAvlPut(("var:" + stringDowncase(head(head(vs)))), tlow, ctx));
  } else {
    return xaTrSeedVariants(tail(vs), tlow, ctx);
  }
}

/**
 * Seeds the trait table with every trait and impl the sibling interface exports, and with the struct and ADT types
 * its `__xa_struct_meta` / `__xa_data_meta` records declare, so this unit may implement a trait for a sibling's type.
 */
export function xaTrSeedLoop(forms: unknown, ctx: unknown): unknown {
  if ((forms === null)) {
    return ctx;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "__xa_trait_meta")) {
        return xaTrSeedLoop(tail(forms), xaTrSeedTrait(f, ctx));
      } else if (al_equal(hn, "__xa_impl_meta")) {
        return xaTrSeedLoop(tail(forms), xaTrSeedImpl(f, ctx));
      } else if (al_equal(hn, "__xa_trait_meta2")) {
        return xaTrSeedLoop(tail(forms), xaTrmpSeedTrait2(f, ctx));
      } else if (al_equal(hn, "__xa_impl_meta2")) {
        return xaTrSeedLoop(tail(forms), xaTrmpSeedImpl2(f, ctx));
      } else if (al_truthy(xaTrxuTdefHeadP(hn))) {
        return xaTrSeedLoop(tail(forms), xaTrxuSeedTdef(f, ctx));
      } else if ((al_equal(hn, "__xa_struct_meta") && stringp(nth(1n, f)))) {
        const low = stringDowncase(nth(1n, f));
        return xaTrSeedLoop(tail(forms), xaAvlPut(("mk:make-" + low), low, xaAvlPut(("ty:" + low), low, ctx)));
      } else if ((al_equal(hn, "__xa_data_meta") && stringp(nth(1n, f)))) {
        const low = stringDowncase(nth(1n, f));
        return xaTrSeedLoop(tail(forms), xaTrxuSeedVfields(
          f,
          low,
          xaTrSeedVariants((pairp(tail(tail(tail(f)))) ? nth(3n, f) : null), low, xaAvlPut(("ty:" + low), low, xaTrCollectDmeta(f, ctx)))
        ));
      } else {
        return xaTrSeedLoop(tail(forms), ctx);
      }
    } else {
      return xaTrSeedLoop(tail(forms), ctx);
    }
  }
}

/** Unwraps a definition module flattening left inside a `__xa_mod_top` wrapper. */
export function xaTgxUnwrap(f: unknown): unknown {
  if ((pairp(f) && al_equal(head(f), sym("__xa_mod_top")) && pairp(tail(f)) && pairp(tail(tail(f))))) {
    return nth(2n, f);
  } else {
    return f;
  }
}

/** Lowercase name of a well-formed `def`/`def-`/`defun`/`defun-local` form, or nil for any other form. */
export function xaTgxDefName(f: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))) &&
    al_truthy(xaStrIn(stringDowncase(al_str(head(f))), "def", "def-", "defun", "defun-local")))) {
    return xaTrDefName(f);
  } else {
    return null;
  }
}

/**
 * Maps every definition name of an expanded unit to its form (a later definition wins, as it does when compiled);
 * generated `__xat_` names (impl helpers, blanket templates) never cross a unit boundary this way.
 */
export function xaTgxDefTable(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = xaTgxUnwrap(head(forms));
    const nm = xaTgxDefName(f);
    return xaTgxDefTable(tail(forms), (((nm === null) || al_truthy(xaTrReservedNameP(nm))) ? acc : xaAvlPut(nm, f, acc)));
  }
}

/** Tests whether a definition is public: a `def`/`defun` head the module privacy map does not mark private. */
export function xaTgxPubP(f: unknown, nm: unknown, privmap: unknown): unknown {
  return (
    al_truthy(xaStrIn(stringDowncase(al_str(head(f))), "def", "defun"))
      ? (al_bool((privmap === null)) || al_bool((xaModPrivHit(nm, privmap) === null)))
      : null
  );
}

/** Tests whether a definition is a trait-constrained generic template. */
export function xaTgxTmplP(f: unknown): unknown {
  return xaTrCparamHdrP(nth(1n, f));
}

/** Pushes every element of a (possibly dotted) list onto a walk stack, a non-nil dotted tail included. */
export function xaTgxPushElems(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaTgxPushElems(tail(xs), cons(head(xs), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(xs, stk);
  }
}

/** Explicit-stack walk collecting the lowercase names of every symbol a form mentions outside quoted data. */
export function xaTgxSyms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((symbolp(x) && (!(x === null)))) {
      return xaTgxSyms(rem, xaAvlPut(stringDowncase(al_str(x)), true, acc));
    } else if ((pairp(x) === null)) {
      return xaTgxSyms(rem, acc);
    } else if ((symbolp(head(x)) &&
      (!(head(x) === null)) &&
      al_equal(stringDowncase(al_str(head(x))), "quote"))) {
      return xaTgxSyms(rem, acc);
    } else {
      return xaTgxSyms(xaTgxPushElems(x, rem), acc);
    }
  }
}

/** Sorted lowercase names one definition's parameters, signature and body mention. */
export function xaTgxDefSyms(f: unknown): unknown {
  return xaAvlKeysStk([xaTgxSyms([tail(tail(f))], null)], null);
}

/** Sorts the names one template body mentions into templates still to visit and ordinary unit functions. */
export function xaTgxClassify(ks: unknown, self: unknown, dtab: unknown, work: unknown, fs: unknown): unknown {
  if ((ks === null)) {
    return cons(work, fs);
  } else {
    const k = head(ks);
    const hit = (al_equal(k, self) ? null : xaAvlGet(k, dtab));
    if ((hit === null)) {
      return xaTgxClassify(tail(ks), self, dtab, work, fs);
    } else if (al_truthy(xaTgxTmplP(tail(hit)))) {
      return xaTgxClassify(tail(ks), self, dtab, cons(k, work), fs);
    } else {
      return xaTgxClassify(tail(ks), self, dtab, work, xaAvlPut(k, true, fs));
    }
  }
}

/**
 * Template closure of a worklist: `(templates . functions)`, the templates reachable through template bodies and
 * the ordinary unit functions those bodies name, both as AVL name sets.
 */
export function xaTgxClosure(work: unknown, dtab: unknown, ts: unknown, fs: unknown): unknown {
  if ((work === null)) {
    return cons(ts, fs);
  } else {
    const nm = head(work);
    if (al_truthy(xaSbHasP(nm, ts))) {
      return xaTgxClosure(tail(work), dtab, ts, fs);
    } else {
      const r = xaTgxClassify(xaTgxDefSyms(tail(xaAvlGet(nm, dtab))), nm, dtab, tail(work), fs);
      return xaTgxClosure(head(r), dtab, xaAvlPut(nm, true, ts), tail(r));
    }
  }
}

/**
 * Tests whether an ordinary function a template calls can be linked from a sibling unit: a private one only when
 * module-qualified, and never a variadic or effect-polymorphic definition whose calling convention an untyped
 * extern call cannot reproduce (its `&rest` packing and effect instantiation live in the defining unit).
 */
export function xaTgxLinkableP(nm: unknown, f: unknown, privmap: unknown): unknown {
  const hdr = nth(1n, f);
  const ps = nth(2n, f);
  return (
    al_truthy(xaProperListP(ps))
      ? (
        (xaRestMarkerIdx(ps, 0n) < 0n)
          ? (
            ((pairp(hdr) === null) || (xaXifHdrHasEffvarP(tail(hdr)) === null))
              ? al_or(xaTgxPubP(f, nm, privmap), () => al_bool((stringFind(nm, "/", 0n) > 0n)))
              : null
          )
          : null
      )
      : null
  );
}

/** Tests every function of a closure with `xa-tgx-linkable-p`. */
export function xaTgxAllLinkableP(ks: unknown, dtab: unknown, privmap: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy(xaTgxLinkableP(head(ks), tail(xaAvlGet(head(ks), dtab)), privmap))) {
    return xaTgxAllLinkableP(tail(ks), dtab, privmap);
  } else {
    return null;
  }
}

/** Adds every name of a list to an AVL set. */
export function xaTgxUnion(ks: unknown, set_2: unknown): unknown {
  if ((ks === null)) {
    return set_2;
  } else {
    return xaTgxUnion(tail(ks), xaAvlPut(head(ks), true, set_2));
  }
}

/** Names of the public constrained generics of a unit, the roots of everything it publishes. */
export function xaTgxPubRoots(ks: unknown, dtab: unknown, privmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const f = tail(xaAvlGet(head(ks), dtab));
    return xaTgxPubRoots(tail(ks), dtab, privmap, (
      (al_truthy(xaTgxTmplP(f)) && al_truthy(xaTgxPubP(f, head(ks), privmap)))
        ? cons(head(ks), acc)
        : acc
    ));
  }
}

/**
 * Unions the closures of the roots whose closure is entirely linkable: `(templates functions refused)`, where
 * `refused` pairs every other root with the first function of its closure a sibling unit cannot link.
 */
export function xaTgxPlanRoots(roots: unknown, dtab: unknown, privmap: unknown, ts: unknown, fs: unknown, bad: unknown): unknown {
  if ((roots === null)) {
    return [ts, fs, reverse(bad)];
  } else {
    const c = xaTgxClosure([head(roots)], dtab, null, null);
    const fks = xaAvlKeysStk([tail(c)], null);
    const nk = xaTgxFirstUnlinkable(fks, dtab, privmap);
    return xaTgxPlanRoots(tail(roots), dtab, privmap, ((nk === null) ? xaTgxUnion(xaAvlKeysStk([head(c)], null), ts) : ts), ((nk === null) ? xaTgxUnion(fks, fs) : fs), ((nk === null) ? bad : cons(cons(head(roots), nk), bad)));
  }
}

/** First function of a closure that fails `xa-tgx-linkable-p`, or nil when all of them link. */
export function xaTgxFirstUnlinkable(ks: unknown, dtab: unknown, privmap: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaTgxLinkableP(head(ks), tail(xaAvlGet(head(ks), dtab)), privmap))) {
    return xaTgxFirstUnlinkable(tail(ks), dtab, privmap);
  } else {
    return head(ks);
  }
}

/**
 * `(__xa_tgen_none "<name>" "<reason>")` records for the public constrained generics a unit cannot publish, so a
 * sibling that calls one gets this diagnostic at compile time instead of an unresolved symbol at link time.
 */
export function xaTgxNoneRecords(bad: unknown, acc: unknown): unknown {
  if ((bad === null)) {
    return reverse(acc);
  } else {
    return xaTgxNoneRecords(tail(bad), cons(
      [
        sym("__xa_tgen_none"),
        head(head(bad)),
        ("it calls " + (tail(head(bad)) + ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))
      ],
      acc
    ));
  }
}

/**
 * Link-list entry `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` of one ordinary function a published template
 * calls: the arity, unique-parameter mask and declared capability mask its compiled export carries, and its
 * body-less signature stub (parameters, return type and capability spec), from which a caller's Pass B infers the
 * types the call returns and its compile records the unique, typed and effectful signature, exactly as a sibling's
 * `S` line would (`xa-tgx-ext-items`).
 */
export function xaTgxLinkEntry(nm: unknown, f: unknown, privmap: unknown): unknown {
  const ps = nth(2n, f);
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const caps = (al_truthy(nth(2n, sig)) ? head(head(xaParseFnCapSpecIn(nth(3n, sig), null))) : null);
  const sp = xaXifStripParams(ps, null);
  const ctail = (al_truthy(nth(2n, sig)) ? [nth(3n, sig), null] : [null]);
  const stub = cons(
    sym("defun"),
    cons(
      nth(1n, f),
      cons(sp, (al_truthy(nth(0n, sig)) ? cons(sym("->"), cons(nth(1n, sig), ctail)) : ctail))
    )
  );
  return [
    nm,
    xaXifParamCount(ps, 0n),
    xaXaoPuMask(head(xaParseParamUniques(ps, null, null)), 0n, 0n),
    xaCapsToMask(caps),
    (al_truthy(xaTgxPubP(f, nm, privmap)) ? true : null),
    stub
  ];
}

/** Link list of one template: an entry for every ordinary unit function its body names. */
export function xaTgxLinks(ks: unknown, self: unknown, dtab: unknown, privmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const hit = (al_equal(head(ks), self) ? null : xaAvlGet(head(ks), dtab));
    return xaTgxLinks(tail(ks), self, dtab, privmap, (
      ((hit === null) || al_truthy(xaTgxTmplP(tail(hit))))
        ? acc
        : cons(xaTgxLinkEntry(head(ks), tail(hit), privmap), acc)
    ));
  }
}

/** Builds the `__xa_tgen_meta` records of a set of template names. */
export function xaTgxRecords(ks: unknown, dtab: unknown, privmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const f = tail(xaAvlGet(head(ks), dtab));
    return xaTgxRecords(tail(ks), dtab, privmap, cons(
      [
        sym("__xa_tgen_meta"),
        head(ks),
        (al_truthy(xaTgxPubP(f, head(ks), privmap)) ? true : null),
        f,
        xaTgxLinks(xaTgxDefSyms(f), head(ks), dtab, privmap, null),
        xaTgxFrees(f, dtab)
      ],
      acc
    ));
  }
}

/**
 * Free references of a template outside its own unit's definitions, sorted and lowercased: the stdlib, builtin
 * and sibling-unit names its instances call in the caller's scope. The linker turns exactly these (with the link
 * list) into the caller's candidate references, and the caller refuses to define any of them, so every instance of
 * one specialization resolves them to the same symbols whichever unit emits it.
 */
export function xaTgxFrees(f: unknown, dtab: unknown): unknown {
  const sig = xaSplitDefunSig(tail(tail(tail(f))));
  const bnd = xaSymSetAddList(xaPureParamNames(nth(2n, f), null), null);
  const fv = xaFreeVarsLoop(xaPushExprsWith(bnd, null, nth(4n, sig)), null, null, null);
  return xaTgxFreesKeep(xaAvlKeysStk([xaTgxLowerSet(tail(fv), null)], null), dtab, null);
}

/** Lowercases a list of names into an AVL set. */
export function xaTgxLowerSet(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaTgxLowerSet(tail(xs), xaAvlPut(stringDowncase(al_str(head(xs))), true, acc));
  }
}

/**
 * Keeps the free names that are not definitions of the template's own unit (templates and linked functions
 * travel by their own records), nor the reserved `__xat_` names Pass B generates.
 */
export function xaTgxFreesKeep(ks: unknown, dtab: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else if (((!(xaAvlGet(head(ks), dtab) === null)) ||
    al_truthy(xaTrReservedNameP(head(ks))) ||
    al_equal(head(ks), ""))) {
    return xaTgxFreesKeep(tail(ks), dtab, acc);
  } else {
    return xaTgxFreesKeep(tail(ks), dtab, cons(head(ks), acc));
  }
}

/** The private functions of a set, which the defining unit must compile as linkable symbols. */
export function xaTgxPrivateFns(ks: unknown, dtab: unknown, privmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xaTgxPrivateFns(tail(ks), dtab, privmap, (
      al_truthy(xaTgxPubP(tail(xaAvlGet(head(ks), dtab)), head(ks), privmap))
        ? acc
        : cons(head(ks), acc)
    ));
  }
}

/**
 * Plans a unit's cross-unit templates from its forms before Pass B: `(records linked private)`, the published
 * records, every unit function they call and the private ones among those. Interface derivation and the unit's
 * own compile both call it on the same expansion, so the interface promises exactly the symbols the object defines.
 * `ctx` is the unit's Pass A trait table, from which the Wave-T18E parameterized impls and default methods are
 * planned too (`xa-trxu-plan-xu`).
 */
export function xaTgxPlan(forms: unknown, privmap: unknown, ctx: unknown): unknown {
  const dtab = xaTgxDefTable(forms, null);
  const roots = xaTgxPubRoots(xaAvlKeysStk([dtab], null), dtab, privmap, null);
  const pr = xaTgxPlanRoots(roots, dtab, privmap, null, null, null);
  const xu = xaTrxuPlanXu(forms, dtab, privmap, ctx, nth(0n, pr), nth(1n, pr));
  if (((roots === null) && (nth(0n, xu) === null))) {
    return [null, null, null];
  } else {
    const fks = xaAvlKeysStk([nth(2n, xu)], null);
    return [
      xaAppendFast(
        xaTgxRecords(xaAvlKeysStk([nth(1n, xu)], null), dtab, privmap, null),
        xaAppendFast(xaTgxNoneRecords(nth(2n, pr), null), nth(0n, xu))
      ),
      fks,
      xaTgxPrivateFns(fks, dtab, privmap, null)
    ];
  }
}

/** Cheap gate: does a unit's source (a `module` body included) define any public constrained generic? */
export function xaTgxMaybeP(forms: unknown): unknown {
  if ((pairp(forms) === null)) {
    return null;
  } else if ((pairp(head(forms)) && symbolp(head(head(forms))) && pairp(tail(head(forms))))) {
    const hn = stringDowncase(al_str(head(head(forms))));
    if ((al_truthy(xaStrIn(hn, "def", "defun")) && al_truthy(xaTrCparamHdrP(nth(1n, head(forms)))))) {
      return true;
    } else if (al_truthy(xaTrxuMaybeFormP(hn, head(forms)))) {
      return true;
    } else if ((al_equal(hn, "module") && al_truthy(xaProperListP(head(forms))))) {
      return xaTgxMaybeP(xaAppendFast(tail(tail(head(forms))), tail(forms)));
    } else {
      return xaTgxMaybeP(tail(forms));
    }
  } else {
    return xaTgxMaybeP(tail(forms));
  }
}

/**
 * Whole-program (sibling-free) expansion entry of a unit compile: `(forms . linked)` as
 * `xa-expand-macros-seeded-x` returns it.
 */
export function xaTgxExpandPlain(forms: unknown, privmap: unknown, planP: unknown): unknown {
  if (((xaMacTopNeedsP(forms) === null) && (xaTrNeedsP(forms) === null))) {
    return cons(forms, null);
  } else if (((planP === null) || (xaTgxMaybeP(forms) === null))) {
    return cons(xaExpandMacrosBody(forms, 0n), null);
  } else {
    const pre = xaExpandMacrosPreB(forms, 0n);
    return cons(
      xaExpandMacrosPostB(pre, 0n),
      ((nth(1n, pre) === null) ? null : tail(xaTgxPlan(nth(0n, pre), privmap, tail(nth(1n, pre)))))
    );
  }
}

/**
 * Expanded forms of a unit before Pass B for interface derivation, through the same front end its compile runs
 * (`xa-expand-program-if`, module flattening, seeded or whole-program expansion), paired with its Pass A trait
 * table as `(forms . ctx)`, or nil when it uses no traits.
 */
/** @caps !jit */
export function xaTgxIfacePreB(forms0: unknown, ifm: unknown, pins: unknown): unknown {
  const mf0 = xaExpandProgramIf(forms0, ifm);
  const mf = (al_truthy(xaModHasFormsP(mf0)) ? xaExpandModulesIf(mf0, ifm) : mf0);
  const ifa = xaAppendFast(ifm, pins);
  if (((xaMacTopNeedsP(mf) === null) && (xaTrNeedsP(mf) === null))) {
    return null;
  } else if ((ifa === null)) {
    const pre = xaExpandMacrosPreB(mf, 0n);
    if ((nth(1n, pre) === null)) {
      return null;
    } else {
      return cons(nth(0n, pre), tail(nth(1n, pre)));
    }
  } else {
    const pre = xaExpandSeededPreB(mf, ifa, null);
    if ((tail(pre) === null)) {
      return null;
    } else {
      return cons(head(pre), tail(tail(pre)));
    }
  }
}

/**
 * The `__xa_tgen_meta` records a unit publishes. Without sibling metas (interface phase 1, `partial`) a unit whose
 * templates need sibling declarations cannot expand yet: the attempt is trapped, and the unit publishes the
 * `(__xa_tgen_retry)` marker instead, which makes the linker re-derive its interface with sibling metas (phase 2),
 * where any failure is the real diagnostic its own compile would report.
 */
/** @caps (!jit !try) */
export function xaTgxIfaceRecords(forms0: unknown, ifm: unknown, pins: unknown, privmap: unknown, partial: unknown): unknown {
  if ((xaTgxMaybeP(forms0) === null)) {
    return null;
  } else if (al_truthy(partial)) {
    const r = xaTry(
      (() => {
        return xaTgxIfaceRecordsCore(forms0, ifm, pins, privmap);
      })
    );
    if (al_equal(al_at(r, 0n), sym("ok"))) {
      return al_at(r, 1n);
    } else {
      return [[sym("__xa_tgen_retry")]];
    }
  } else {
    return xaTgxIfaceRecordsCore(forms0, ifm, pins, privmap);
  }
}

/** Untrapped body of `xa-tgx-iface-records`. */
/** @caps !jit */
export function xaTgxIfaceRecordsCore(forms0: unknown, ifm: unknown, pins: unknown, privmap: unknown): unknown {
  const pre = xaTgxIfacePreB(forms0, ifm, pins);
  if ((pre === null)) {
    return null;
  } else {
    return head(xaTgxPlan(head(pre), privmap, tail(pre)));
  }
}

/** Lowercase names of the published templates of a record list, the extra `T` triggers of their unit. */
export function xaTgxTriggerNames(recs: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return acc;
  } else if ((al_truthy(xaStrIn(stringDowncase(al_str(head(head(recs)))), "__xa_tgen_meta", "__xa_tgen_none")) &&
    stringp(nth(1n, head(recs))))) {
    return xaTgxTriggerNames(tail(recs), cons(nth(1n, head(recs)), acc));
  } else {
    return xaTgxTriggerNames(tail(recs), acc);
  }
}

/** The `__xa_tgen_meta` records of a list of interface items, the template imports of a unit compile. */
export function xaTgxPickItems(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    const m = ((al_truthy(xaXifItemKindP(it, "xif-meta")) && pairp(tail(it))) ? nth(1n, it) : null);
    return xaTgxPickItems(tail(items), ((al_truthy(xaTgxMetaP(m)) || al_truthy(xaTrxuTdefHeadP(xaTrxuHead(m)))) ? cons(m, acc) : acc));
  }
}

/**
 * Tests whether a metadata form is a Wave-T14 record (`__xa_tgen_meta`, `__xa_tgen_none` or the
 * `__xa_tgen_retry` marker) or a Wave-T18E parameterized-impl record, case-insensitively: the records that reach
 * Pass B only, never the trait table seeding (`xa-xif-pick-item-metas`).
 */
export function xaTgxMetaP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        symbolp(head(m))
          ? (
            (!(head(m) === null))
              ? al_or(
                xaStrIn(stringDowncase(al_str(head(m))), "__xa_tgen_meta", "__xa_tgen_none", "__xa_tgen_retry"),
                () => xaTrxuPimplHeadP(stringDowncase(al_str(head(m))))
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Tests whether a Wave-T14 record is a refusal (`__xa_tgen_none`). */
export function xaTgxNoneP(m: unknown): unknown {
  return al_equal(stringDowncase(al_str(head(m))), "__xa_tgen_none");
}

/** Splits Wave-T14 records into `(templates . refusals)`. */
export function xaTgxSplitNone(recs: unknown, ts: unknown, ns: unknown): unknown {
  if ((recs === null)) {
    return cons(reverse(ts), reverse(ns));
  } else if (al_truthy(xaTgxNoneP(head(recs)))) {
    return xaTgxSplitNone(tail(recs), ts, cons(head(recs), ns));
  } else {
    return xaTgxSplitNone(tail(recs), cons(head(recs), ts), ns);
  }
}

/** Rejects this unit's call of a constrained generic its defining unit could not publish, with that unit's reason. */
export function xaTgxChkNone(ns: unknown, used: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(nth(1n, head(ns)), used))) {
    throw new Error(("Trait error: constrained generic " + (nth(1n, head(ns)) + (" of a separately compiled unit cannot be instantiated across units: " + nth(2n, head(ns))))));
  } else {
    return xaTgxChkNone(tail(ns), used);
  }
}

/** Validates a `(__xa_tgen_none "<name>" "<reason>")` record. */
export function xaTgxValidNoneP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        al_truthy(xaProperListP(m))
          ? (
            al_equal(xaListLen(m), 3n)
              ? (
                symbolp(head(m))
                  ? (
                    al_truthy(xaTgxNoneP(m))
                      ? (
                        al_truthy(xaTgxValidNameP(nth(1n, m)))
                          ? (stringp(nth(2n, m)) && al_bool((al_len(nth(2n, m)) > 0n)))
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
 * Tests whether an imported template or linked function is private to its unit: its record says so, or it is
 * module-qualified and its module's `__xa_mod_meta` (when this unit sees it) does not export it, which wins over a
 * record claiming otherwise.
 */
export function xaTgxPrivP(nm: unknown, pub: unknown, mods: unknown): unknown {
  return (
    (pub === null)
      ? true
      : (() => {
        const m = xaTrNameMod(nm);
        if ((m === null)) {
          return null;
        } else {
          const hit = xaAvlGet(m, mods);
          return (
            al_bool((!(hit === null))) &&
            al_bool((xaSbHasP(tail(xaSplitModPrefix(nm)), nth(0n, tail(hit))) === null))
          );
        }
      })()
  );
}

/**
 * Rejects an imported template or linked function name this unit defines itself: the unit's definition would stand
 * in for the one the template calls, capturing every instance (a public twin is a duplicate definition anyway).
 */
export function xaTgxChkCapture(nm: unknown, own: unknown): unknown {
  if (al_truthy(xaSbHasP(nm, own))) {
    throw new Error(("Trait error: this unit defines " + (nm + ", which a constrained generic of a separately compiled unit calls; rename the local definition")));
  } else {
    return true;
  }
}

/**
 * Rejects every free reference of an imported template that this unit defines privately (`def-`, `defun-local`, a
 * private module member, a private stdlib override): the instance would call this unit's local definition instead
 * of the one every other instance of the same specialization calls. A public definition is the one global symbol of
 * that name in the manifest, so it is exactly what the reference means in every unit.
 */
export function xaTgxChkCaptureAll(names: unknown, own: unknown): unknown {
  if ((pairp(names) === null)) {
    return true;
  } else {
    const hit = xaAvlGet(head(names), own);
    const _c = (
      (al_truthy(hit) && (xaTgxPubP(tail(hit), head(names), null) === null))
        ? xaTgxChkCapture(head(names), own)
        : true
    );
    return xaTgxChkCaptureAll(tail(names), own);
  }
}

/**
 * Folds one template's link list into the private-name set, rejecting any linked name this unit redefines and any
 * entry that claims a module function public which its module does not export (`xa-trxu-chk-pub-link`).
 */
export function xaTgxLinkPrivs(ls: unknown, own: unknown, mods: unknown, priv: unknown): unknown {
  if ((pairp(ls) === null)) {
    return priv;
  } else {
    const e = head(ls);
    const _cap = xaTgxChkCapture(nth(0n, e), own);
    const _pub = xaTrxuChkPubLink(nth(0n, e), nth(4n, e), mods);
    return xaTgxLinkPrivs(tail(ls), own, mods, (al_truthy(xaTgxPrivP(nth(0n, e), nth(4n, e), mods)) ? xaAvlPut(nth(0n, e), true, priv) : priv));
  }
}

/** Prepends the signature stubs of one template's link list onto `acc`. */
export function xaTgxLinkStubs(ls: unknown, acc: unknown): unknown {
  if ((pairp(ls) === null)) {
    return acc;
  } else {
    return xaTgxLinkStubs(tail(ls), cons(nth(5n, head(ls)), acc));
  }
}

/**
 * Collects the imported template definitions with the signature stubs of the functions they link, and the private
 * names among them: `(defs . private-set)`.
 */
export function xaTgxImports(recs: unknown, own: unknown, mods: unknown, defs: unknown, priv: unknown): unknown {
  if ((recs === null)) {
    return cons(reverse(defs), priv);
  } else {
    const r = head(recs);
    const nm = nth(1n, r);
    const _cap = xaTgxChkCapture(nm, own);
    const _fcap = xaTgxChkCaptureAll(nth(5n, r), own);
    const priv1 = (al_truthy(xaTgxPrivP(nm, nth(2n, r), mods)) ? xaAvlPut(nm, true, priv) : priv);
    return xaTgxImports(tail(recs), own, mods, xaTgxLinkStubs(nth(4n, r), cons(nth(3n, r), defs)), xaTgxLinkPrivs(nth(4n, r), own, mods, priv1));
  }
}

/** First name of a sorted list that a private set holds, or nil. */
export function xaTgxFirstPriv(ks: unknown, priv: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaSbHasP(head(ks), priv))) {
    return head(ks);
  } else {
    return xaTgxFirstPriv(tail(ks), priv);
  }
}

/**
 * Templates imported from sibling units for Pass B (`xa-tr-pass-b-x`). This unit's own code (`forms`, before the
 * templates join it) may name neither a private template nor a private linked function, exactly as module privacy
 * forbids in a whole-program build, while the instances Pass B builds from a template keep its module-qualified
 * name and so belong to the template's own module.
 */
export function xaTgxInject(forms: unknown, ifm: unknown, tgen: unknown): unknown {
  if ((tgen === null)) {
    return null;
  } else {
    const own = xaTgxDefTable(forms, null);
    const sp = xaTgxSplitNone(xaTrxuNormRecs(tgen, null), null, null);
    const used = xaTgxSyms([forms], null);
    const _none = xaTgxChkNone(tail(sp), used);
    const r = xaTgxImports(head(sp), own, xaModIfmMods(ifm, null), null, null);
    const hit = ((tail(r) === null) ? null : xaTgxFirstPriv(xaAvlKeysStk([used], null), tail(r)));
    if ((hit === null)) {
      return head(r);
    } else {
      throw new Error(("Module error: " + (hit + " is private to the separately compiled unit that defines it")));
    }
  }
}

/**
 * Rewrites the definitions of a unit's linked private functions to the public `defun` head, after privacy checks
 * and module-private localization ran, so the object defines them as linkable symbols with the ordinary calling
 * convention and guards (no closed-world assumption about their callers).
 */
export function xaTgxGlobalize(forms: unknown, names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return forms;
  } else if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const nm = xaTgxDefName(f);
    return xaTgxGlobalize(tail(forms), names, cons(((al_truthy(nm) && al_truthy(xaSbHasP(nm, names))) ? cons(sym("defun"), tail(f)) : f), acc));
  }
}

/**
 * Records a unit's linked functions `(linked private)` in its globals: every one under `" ?tgx-keep"`, the roots tree
 * shaking keeps (`xa-shake-mod-opts`), and the private ones under `" ?tgx"`, which the name-addressable export table
 * leaves out (`xa-export-names-for`).
 */
export function xaTgxMarkMod(lk: unknown, mod: unknown): unknown {
  if ((head(lk) === null)) {
    return mod;
  } else {
    return xaCmodUpd(
      mod,
      _globs,
      xaSbPut(" ?tgx-keep", head(lk), xaSbPut(" ?tgx", nth(1n, lk), xaCmodXcmglobs(mod)))
    );
  }
}

/** The linked private functions recorded by `xa-tgx-mark-mod` (left out of the export table), or nil. */
export function xaTgxMarked(mod: unknown): unknown {
  const globs = xaCmodXcmglobs(mod);
  if ((globs === null)) {
    return null;
  } else {
    return xaSbGetVal(" ?tgx", globs);
  }
}

/** Every linked function recorded by `xa-tgx-mark-mod`, public ones included (tree-shaking roots), or nil. */
export function xaTgxKeep(mod: unknown): unknown {
  const globs = xaCmodXcmglobs(mod);
  if ((globs === null)) {
    return null;
  } else {
    return xaSbGetVal(" ?tgx-keep", globs);
  }
}

/** Tests whether a value is an integer in `[lo, hi)` (fixnum bounds, so the value is a fixnum). */
export function xaTgxFxInP(x: unknown, lo: unknown, hi: unknown): unknown {
  return (numberp(x) && (al_bool((f64p(x) === null)) && (al_bool((x >= lo)) && al_bool((x < hi)))));
}

/**
 * Validates one generic header entry of a published template: a bare type or effect parameter, or a constrained
 * `(a Trait ...)` list of symbols.
 */
export function xaTgxValidTpP(x: unknown): unknown {
  return (
    (symbolp(x) && (!(x === null)))
      ? true
      : (
        pairp(x)
          ? (al_truthy(xaProperListP(x)) ? (pairp(tail(x)) ? xaTgxAllSymsP(x) : null) : null)
          : null
      )
  );
}

/** Tests whether a proper list holds only non-nil symbols. */
export function xaTgxAllSymsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaTgxAllSymsP(tail(xs));
  } else {
    return null;
  }
}

/** Tests every entry of a generic header tail with `xa-tgx-valid-tp-p`. */
export function xaTgxValidTpsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xaTrmpKwP(head(xs))))) {
    return xaTrmpTgxWhereP(head(xs), tail(xs));
  } else if ((pairp(xs) && al_truthy(xaTgxValidTpP(head(xs))))) {
    return xaTgxValidTpsP(tail(xs));
  } else {
    return null;
  }
}

/** Validates a published name: a non-empty lowercase string outside the reserved `__xat_` namespace. */
export function xaTgxValidNameP(nm: unknown): unknown {
  return (
    stringp(nm) &&
    (
      al_bool((al_len(nm) > 0n)) &&
      (al_equal(nm, stringDowncase(nm)) && al_bool((xaTrReservedNameP(nm) === null)))
    )
  );
}

/**
 * Validates the template definition of a `__xa_tgen_meta` record: a proper `def`/`def-`/`defun`/`defun-local`
 * form defining exactly `nm` under a constrained generic header, with a proper parameter list and a body.
 */
export function xaTgxValidDefP(f: unknown, nm: unknown): unknown {
  return (
    pairp(f)
      ? (
        al_truthy(xaProperListP(f))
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
                                al_truthy(xaProperListP(nth(1n, f)))
                                  ? (
                                    symbolp(head(nth(1n, f)))
                                      ? (
                                        (!(head(nth(1n, f)) === null))
                                          ? (
                                            al_equal(stringDowncase(al_str(head(nth(1n, f)))), nm)
                                              ? (
                                                al_truthy(xaTgxValidTpsP(tail(nth(1n, f))))
                                                  ? (
                                                    al_truthy(xaTrCparamHdrP(nth(1n, f)))
                                                      ? (al_truthy(xaProperListP(nth(2n, f))) ? xaTgxHasBodyP(tail(tail(tail(f)))) : null)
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

/**
 * Tests whether a body follows a definition's parameters, an optional `-> <ret>` and an optional capability spec,
 * mirroring the linker's `xal-tgen-has-body-p`.
 */
export function xaTgxHasBodyP(xs: unknown): unknown {
  const r1 = ((pairp(xs) && al_equal(head(xs), sym("->")) && pairp(tail(xs))) ? tail(tail(xs)) : xs);
  const r2 = ((pairp(r1) && pairp(tail(r1)) && al_truthy(xaTgxCapSpecP(head(r1)))) ? tail(r1) : r1);
  return pairp(r2);
}

/**
 * Validates a template's link list: `("<fn>" <arity> <umask> <cmask> <pub> <stub>)` entries naming functions of the
 * template's own module (a top-level template may link only public top-level functions), with an in-range arity,
 * a unique mask of at most 60 parameter bits, a capability mask of defined bits (0..9) and a body-less `defun` stub
 * of exactly that name and arity.
 */
export function xaTgxValidLinksP(ls: unknown, mod: unknown): unknown {
  if ((ls === null)) {
    return true;
  } else if ((pairp(ls) === null)) {
    return null;
  } else {
    const e = head(ls);
    return (
      pairp(e)
        ? (
          al_truthy(xaProperListP(e))
            ? (
              al_equal(xaListLen(e), 6n)
                ? (
                  al_truthy(xaTgxValidNameP(nth(0n, e)))
                    ? (
                      al_equal(xaTrNameMod(nth(0n, e)), mod)
                        ? (
                          al_truthy(xaTgxFxInP(nth(1n, e), 0n, 4096n))
                            ? (
                              numberp(nth(2n, e))
                                ? (
                                  (f64p(nth(2n, e)) === null)
                                    ? (
                                      al_truthy(xaFixnumFits(nth(2n, e)))
                                        ? (
                                          (nth(2n, e) >= 0n)
                                            ? (
                                              al_truthy(xaTgxFxInP(nth(3n, e), 0n, 1024n))
                                                ? (
                                                  ((nth(4n, e) === null) || al_equal(nth(4n, e), true))
                                                    ? (
                                                      ((!(mod === null)) || al_equal(nth(4n, e), true))
                                                        ? (
                                                          al_truthy(xaTgxValidStubP(nth(5n, e), nth(0n, e), nth(1n, e)))
                                                            ? xaTgxValidLinksP(tail(ls), mod)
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
        )
        : null
    );
  }
}

/**
 * Validates a link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` (a
 * plain or generic header without trait constraints) with `ar` parameters and no `&rest` tail.
 * Validates the tail of a signature stub after its parameter list: an optional `-> <ret>`, an optional capability
 * spec (a `!cap` symbol or a proper list of them), then the `nil` body and nothing else.
 */
export function xaTgxValidStubTailP(xs: unknown): unknown {
  const r1 = ((pairp(xs) && al_equal(head(xs), sym("->")) && pairp(tail(xs))) ? tail(tail(xs)) : xs);
  const r2 = ((pairp(r1) && pairp(tail(r1)) && al_truthy(xaTgxCapSpecP(head(r1)))) ? tail(r1) : r1);
  return (pairp(r2) && (al_bool((head(r2) === null)) && al_bool((tail(r2) === null))));
}

/** A capability spec: a `!cap` symbol or a non-empty proper list of them. */
export function xaTgxCapSpecP(x: unknown): unknown {
  return al_or(
    xaSymBangP(x),
    () => (pairp(x) ? (al_truthy(xaProperListP(x)) ? xaTgxAllBangP(x) : null) : null)
  );
}

/** Tests whether a proper list holds only `!`-prefixed symbols. */
export function xaTgxAllBangP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaSymBangP(head(xs)))) {
    return xaTgxAllBangP(tail(xs));
  } else {
    return null;
  }
}

export function xaTgxValidStubP(st: unknown, nm: unknown, ar: unknown): unknown {
  return (
    pairp(st)
      ? (
        al_truthy(xaProperListP(st))
          ? (
            symbolp(head(st))
              ? (
                al_equal(head(st), sym("defun"))
                  ? (
                    (xaListLen(st) >= 4n)
                      ? (
                        al_truthy(xaTgxValidStubTailP(tail(tail(tail(st)))))
                          ? (
                            al_truthy((() => {
                              const hdr = nth(1n, st);
                              return (
                                (symbolp(hdr) && (!(hdr === null)) && al_equal(stringDowncase(al_str(hdr)), nm))
                                  ? true
                                  : (
                                    pairp(hdr)
                                      ? (
                                        al_truthy(xaProperListP(hdr))
                                          ? (
                                            symbolp(head(hdr))
                                              ? (
                                                (!(head(hdr) === null))
                                                  ? (al_equal(stringDowncase(al_str(head(hdr))), nm) ? xaTgxAllSymsP(tail(hdr)) : null)
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                              );
                            })())
                              ? (
                                al_truthy(xaProperListP(nth(2n, st)))
                                  ? (
                                    al_bool((xaRestMarkerIdx(nth(2n, st), 0n) < 0n)) &&
                                    al_equal(xaXifParamCount(nth(2n, st), 0n), ar)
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
 * Validates a sibling's `__xa_tgen_meta` record before it may join this unit's Pass B, mirroring
 * `xal-tgen-valid-p` in `tools/xao_linker/xa_xao_build.aln`, so both ends accept the same records.
 */
export function xaTgxValidMetaP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        al_truthy(xaProperListP(m))
          ? (
            al_equal(xaListLen(m), 6n)
              ? (
                symbolp(head(m))
                  ? (
                    al_equal(stringDowncase(al_str(head(m))), "__xa_tgen_meta")
                      ? (
                        al_truthy(xaTgxValidNameP(nth(1n, m)))
                          ? (
                            ((nth(2n, m) === null) || al_equal(nth(2n, m), true))
                              ? (
                                al_truthy(xaTgxValidDefP(nth(3n, m), nth(1n, m)))
                                  ? (
                                    al_truthy(xaTgxValidLinksP(nth(4n, m), xaTrNameMod(nth(1n, m))))
                                      ? xaTgxValidFreesP(nth(5n, m))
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

/** Validates a template's free-reference list: a proper list of non-empty lowercase names outside `__xat_`. */
export function xaTgxValidFreesP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xaTgxValidNameP(head(xs))))) {
    return xaTgxValidFreesP(tail(xs));
  } else {
    return null;
  }
}

/** Drops every name an AVL set holds from a list, keeping order. */
export function xaTgxDropNames(names: unknown, set_2: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(head(names), set_2))) {
    return xaTgxDropNames(tail(names), set_2, acc);
  } else {
    return xaTgxDropNames(tail(names), set_2, cons(head(names), acc));
  }
}

/**
 * Check-copy stubs for the imported templates this unit's own template check copies call. A check copy rewrites a
 * call of another template to that template's `<fn>__xat__chk` copy (`xa-tr-rw-generic`), which an imported
 * template never gets here (its defining unit checked it), so each one named is declared as a never-called
 * `defun-local` with the template's abstract header, parameters, return type and capability spec, enough for the
 * caller's check copy to typecheck and capability-check against.
 */
export function xaTgxChkStubs(out: unknown, extra: unknown, ctx: unknown): unknown {
  const used = xaTgxSyms([out], null);
  return xaTgxChkStubsLoop(extra, used, ctx, null);
}

/** Builds one stub per imported template definition whose check-copy name `used` holds. */
export function xaTgxChkStubsLoop(defs: unknown, used: unknown, ctx: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const nm = xaTgxDefName(head(defs));
    const hit = (((nm === null) || (xaTgxTmplP(head(defs)) === null)) ? null : xaAvlGet(("g:" + nm), ctx));
    return xaTgxChkStubsLoop(tail(defs), used, ctx, (
      (al_truthy(hit) && al_truthy(xaSbHasP(xaTrChkName(nm), used)))
        ? cons(xaTgxChkStub(nm, tail(hit), ctx), acc)
        : acc
    ));
  }
}

/** The check-copy stub of one imported template from its Pass B signature record `g`. */
export function xaTgxChkStub(nm: unknown, g: unknown, ctx: unknown): unknown {
  const ab = xaTrmpChkTps(nm, g, xaAvlPut(" ?abs", true, xaTrAbsTps(nth(10n, g), nth(8n, g), null)), ctx);
  const hps = xaAppendFast(xaTrSyms(nth(10n, g), null), xaAppendFast(tail(ab), xaTrEffSyms(nth(11n, g), null)));
  const nhdr = cons(stringToSymbol(xaTrChkName(nm)), hps);
  const body = [[sym("error"), "unreachable: cross-unit template check stub"]];
  const tail_2 = (al_truthy(nth(5n, g)) ? cons(nth(6n, g), body) : body);
  const ret = xaTratFixTy(nth(4n, g), head(ab), ctx);
  const full = (al_truthy(nth(3n, g)) ? cons(sym("->"), cons(head(xaTrSplitRet(ret)), tail_2)) : tail_2);
  return cons(sym("defun-local"), cons(nhdr, cons(xaTrmpFixParams(nth(2n, g), head(ab), ctx, null), full)));
}

/**
 * Interface items of a unit compile extended with one `(xif-sig "<fn>" <arity> <stub>)` item per function the link
 * lists of its imported templates name that no sibling `S` line already covers, so a linked private helper's unique
 * return, typed parameters and capability spec reach the unit's signature tables like any sibling function's.
 */
export function xaTgxExtItems(items: unknown): unknown {
  const recs = xaTrxuNormRecs(xaTgxPickItems(items, null), null);
  if ((recs === null)) {
    return items;
  } else {
    return xaAppendFast(items, xaTgxLinkSigItems(recs, xaTgxSigNames(items, null), null));
  }
}

/** Names the `xif-sig` items of an item list declare, as an AVL set. */
export function xaTgxSigNames(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else if ((al_truthy(xaXifItemKindP(head(items), "xif-sig")) && stringp(nth(1n, head(items))))) {
    return xaTgxSigNames(tail(items), xaAvlPut(stringDowncase(nth(1n, head(items))), true, acc));
  } else {
    return xaTgxSigNames(tail(items), acc);
  }
}

/** Builds the `xif-sig` items of the link lists of a record list, skipping names `seen` already holds. */
export function xaTgxLinkSigItems(recs: unknown, seen: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTgxNoneP(head(recs)))) {
    return xaTgxLinkSigItems(tail(recs), seen, acc);
  } else {
    const r = xaTgxLinkSigOne(nth(4n, head(recs)), seen, acc);
    return xaTgxLinkSigItems(tail(recs), head(r), tail(r));
  }
}

/** Adds one link list's `xif-sig` items: `(seen . acc)`. */
export function xaTgxLinkSigOne(ls: unknown, seen: unknown, acc: unknown): unknown {
  if ((pairp(ls) === null)) {
    return cons(seen, acc);
  } else if (al_truthy(xaSbHasP(nth(0n, head(ls)), seen))) {
    return xaTgxLinkSigOne(tail(ls), seen, acc);
  } else {
    return xaTgxLinkSigOne(tail(ls), xaAvlPut(nth(0n, head(ls)), true, seen), cons([sym("xif-sig"), nth(0n, head(ls)), nth(1n, head(ls)), nth(5n, head(ls))], acc));
  }
}

/** Key part `<len>:<s>`, whose byte-length prefix delimits `s` whatever bytes it holds. */
export function xaTrKlen(s: unknown): unknown {
  return (al_str(al_len(s)) + (":" + s));
}

/**
 * Injective trait-table key of two components, `<len a>:<a>|<b>`. `|` is legal inside a symbol (`a|b` reads as one
 * name), so the old `<a>|<b>` spelling let trait `a|b` at type `c` and trait `a` at type `b|c` share one key (a false
 * duplicate impl, or one impl's method helper answering another impl's call); the length prefix rules that out.
 */
export function xaTrK2(a: unknown, b: unknown): unknown {
  return (xaTrKlen(a) + ("|" + b));
}

/** Injective key of three components (`im:` method helpers, `normalize|` paths): `xa-tr-k2` nested on the last two. */
export function xaTrK3(a: unknown, b: unknown, c: unknown): unknown {
  return xaTrK2(a, xaTrK2(b, c));
}

/** Decimal value of the bytes of `k` in [i, e), or -1 when one of them is not a digit. */
export function xaTrKNum(k: unknown, i: unknown, e: unknown, acc: unknown): unknown {
  if ((i >= e)) {
    return acc;
  } else if (((al_at(k, i) >= 48n) && (al_at(k, i) <= 57n))) {
    return xaTrKNum(k, (i + 1n), e, ((acc * 10n) + (al_at(k, i) - 48n)));
  } else {
    return -1n;
  }
}

/**
 * Components `(a . b)` of the `xa-tr-k2` key that starts at byte `off` of `k` (after its table tag), or nil when the
 * text there is not one.
 */
export function xaTrK2Split(k: unknown, off: unknown): unknown {
  const c = stringFind(k, ":", off);
  const n = ((c > off) ? xaTrKNum(k, off, c, 0n) : -1n);
  const e = (c + (1n + n));
  if (((n < 0n) || (e >= al_len(k)) || (!(al_equal(al_at(k, e), 124n))))) {
    return null;
  } else {
    return cons(al_sub(k, (c + 1n), e), al_sub(k, (e + 1n), al_len(k)));
  }
}

