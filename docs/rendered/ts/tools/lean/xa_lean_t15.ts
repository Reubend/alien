// [Alien pure view (ts) | 309 fns, 0 structs | 0 effectful]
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

/** Case-folded name test, the reader's symbol identity. */
// local
function xalT15Is(x: unknown, name: string): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), name)));
}

/** Keyword symbol (`:host`, `:where`, `:type`, `:opt`). */
export function xalT15KwP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (() => {
            const s = al_str(x);
            return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 58n)));
          })()
          : null
      )
      : null
  );
}

/** Declared names may never start with a space (design 4.3): the checker's record encoding reserves them. */
export function xalT15SpaceSymP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (() => {
            const s = al_str(x);
            return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 32n)));
          })()
          : null
      )
      : null
  );
}

/** The reserved-name diagnostic of design 4.3. */
// local
function xalT15SpaceErr(x: unknown): unknown {
  return cons(
    null,
    ("Type error: type name |" + al_str(x) + "| is reserved: names may not start with a space")
  );
}

/** Prefix of every synthesized record struct; user source may never spell it. */
export function xalT15RecPfx(): unknown {
  return "__xal_rec_";
}

/** Hex digit of a nibble. */
// local
function xalT15Hexd(v: bigint): string {
  return al_sub("0123456789abcdef", v, al_wrap((v + 1n)));
}

/** FNV-1a-32 of a string, over its bytes. */
// local
function xalT15FnvLoop(s: string, i: bigint, h: bigint): bigint {
  if ((i >= al_len(s))) {
    return h;
  } else {
    return xalT15FnvLoop(s, al_wrap((i + 1n)), (al_wrap(((h ^ al_at(s, i)) * 16777619n)) & 4294967295n));
  }
}

/** Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name). */
export function xalT15Fnv32Hex(s: string): string {
  return xalT15Hex8(xalT15FnvLoop(s, 0n, 2166136261n), 7n, "");
}

/** Format the low 32 bits of `h` as eight hex digits. */
// local
function xalT15Hex8(h: bigint, i: bigint, acc: string): string {
  if ((i < 0n)) {
    return acc;
  } else {
    return xalT15Hex8((h >> 4n), al_wrap((i - 1n)), (xalT15Hexd((h & 15n)) + acc));
  }
}

/** Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped. */
// local
function xalT15FindSym(stk: unknown, needle: string): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xalT15FindSym(tail(stk), needle);
    } else {
      return xalT15FindSym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle);
    }
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(xalStrContainsP(stringDowncase(al_str(head(stk))), needle)))) {
    return head(stk);
  } else {
    return xalT15FindSym(tail(stk), needle);
  }
}

/** Recognize a `(record ...)` / `(!record ...)` type form. */
export function xalT15RecFormP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xalProperListP(x))
          ? al_or(xalT15Is(head(x), "record"), () => xalT15Is(head(x), "!record"))
          : null
      )
      : null
  );
}

/** Most record types one annotation may nest (design 4.1). */
// local
function xalT15RecDepthCap(): unknown {
  return 16n;
}

/**
 * Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
 * `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
 * `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
 */
// local
function xalT15Rctx(ralias: unknown, reg: unknown, canon: unknown, refs: unknown, aliases: unknown, defs: unknown): unknown {
  return [ralias, reg, canon, refs, aliases, defs];
}

/** Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key. */
// local
function xalT15Rinfo(sname: unknown, closed: unknown, fields: unknown): unknown {
  return [sname, closed, fields];
}

/** Value-field name of record field `idx`. */
// local
function xalT15Kfield(idx: bigint): string {
  return ("k" + al_str(idx));
}

/** Presence-flag field name of optional record field `idx`. */
// local
function xalT15Hfield(idx: bigint): string {
  return ("h" + al_str(idx));
}

/** Accessor or updater symbol of a synthesized record struct. */
export function xalT15RecOp(sname: string, op: string): unknown {
  return stringToSymbol((stringDowncase(sname) + "-" + op));
}

/** Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`. */
// local
function xalT15RefineShape(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    (xalProperListLen(ty) >= 3n) &&
    symbolp(head(ty)) &&
    al_truthy(xalT15cNameSymP(head(tail(ty)))) &&
    (!al_truthy(xalT15KwP(head(tail(ty))))) &&
    pairp(nth(2n, ty)))) {
    return [head(ty), head(tail(ty)), tail(tail(ty))];
  } else {
    return null;
  }
}

/**
 * Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
 * already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
 */
// local
function xalT15FieldRefine(ty: unknown, refs: unknown, aliases: unknown, depth: bigint): unknown {
  if ((depth > 32n)) {
    return null;
  } else if ((symbolp(ty) && (!(ty === null)) && aliases.has(stringDowncase(al_str(ty))))) {
    const r = xalT15RefineShape((aliases.get(stringDowncase(al_str(ty))) ?? null));
    if ((r === null)) {
      return null;
    } else {
      return xalT15RefineMerge(r, refs, aliases, depth);
    }
  } else {
    const r = xalT15RefineShape(ty);
    if ((r === null)) {
      return null;
    } else {
      return xalT15RefineMerge(r, refs, aliases, depth);
    }
  }
}

/** Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours. */
// local
function xalT15RefineMerge(r: unknown, refs: unknown, aliases: unknown, depth: bigint): unknown {
  const inner = xalT15FieldRefine(head(r), refs, aliases, al_wrap((depth + 1n)));
  if ((inner === null)) {
    return r;
  } else {
    return [
      head(inner),
      head(tail(r)),
      xalAppendFast(xalT15SubstSymList(nth(2n, inner), head(tail(inner)), head(tail(r))), nth(2n, r))
    ];
  }
}

/** Substitute a symbol by a term in every form of a list (quoted data untouched). */
export function xalT15SubstSymList(xs: unknown, from: unknown, to_2: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xalT15SubstSym(head(xs), from, to_2), xalT15SubstSymList(tail(xs), from, to_2));
  }
}

/** Substitute a symbol by a term in one form (quoted data untouched). */
export function xalT15SubstSym(e: unknown, from: unknown, to_2: unknown): unknown {
  if ((symbolp(e) && al_eq(e, from))) {
    return to_2;
  } else if ((!pairp(e))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return e;
  } else {
    return cons(xalT15SubstSym(head(e), from, to_2), xalT15SubstSymList(tail(e), from, to_2));
  }
}

/**
 * True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
 * symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
 */
// local
function xalT15NestedRecP(ty: unknown, rc: unknown, top: boolean, depth: bigint): boolean {
  if ((depth > 64n)) {
    return true;
  } else if (al_truthy(xalT15RecFormP(ty))) {
    return al_bool((!al_truthy(top)));
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const s = stringDowncase(al_str(ty));
    return (
      ((!al_truthy(top)) && (al_at(rc, 0n)).has(s))
        ? true
        : ((!al_truthy(top)) ? stringEqAt(s, 0n, xalT15RecPfx()) : null)
    );
  } else if ((pairp(ty) && al_eq(head(ty), sym("quote")))) {
    return null;
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)))) {
    return xalT15NestedRecListP(tail(ty), rc, depth);
  } else {
    return null;
  }
}

/** xal-t15-nested-rec-p over the arguments of a container type. */
// local
function xalT15NestedRecListP(xs: unknown, rc: unknown, depth: bigint): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT15NestedRecP(head(xs), rc, null, al_wrap((depth + 1n))))) {
    return true;
  } else {
    return xalT15NestedRecListP(tail(xs), rc, depth);
  }
}

/**
 * Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
 * are beyond the direct-field boundary of design 4.7 and fail closed.
 */
// local
function xalT15NestedT12P(ty: unknown, aliases: unknown, top: boolean, depth: bigint): boolean {
  if ((depth > 64n)) {
    return true;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    return (
      al_bool((!al_truthy(top))) &&
      (
        al_bool(aliases.has(stringDowncase(al_str(ty)))) &&
        al_bool((!(xalT15RefineShape((aliases.get(stringDowncase(al_str(ty))) ?? null)) === null)))
      )
    );
  } else if ((!(pairp(ty) && al_truthy(xalProperListP(ty))))) {
    return null;
  } else if (al_eq(head(ty), sym("quote"))) {
    return al_bool((!al_truthy(top)));
  } else if (((!al_truthy(top)) && (!(xalT15RefineShape(ty) === null)))) {
    return true;
  } else if ((al_truthy(xalT15Is(head(ty), "vec")) && (xalProperListLen(ty) === 3n) && symbolp(nth(2n, ty)))) {
    return true;
  } else if (al_truthy(xalT15Is(head(ty), "or"))) {
    return xalT15NestedT12ListP(tail(ty), aliases, top, depth);
  } else {
    return xalT15NestedT12ListP(tail(ty), aliases, null, depth);
  }
}

/** xal-t15-nested-t12-p over a list of type arguments. */
// local
function xalT15NestedT12ListP(xs: unknown, aliases: unknown, top: boolean, depth: bigint): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT15NestedT12P(head(xs), aliases, top, al_wrap((depth + 1n))))) {
    return true;
  } else {
    return xalT15NestedT12ListP(tail(xs), aliases, top, depth);
  }
}

/** Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error. */
// local
function xalT15ParseFields(fs: unknown, seen: ReadonlyMap<string, boolean>, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, cons(true, reverse(acc)));
  } else if (al_truthy(xalT15Is(head(fs), "&open"))) {
    if ((tail(fs) === null)) {
      return cons(true, cons(null, reverse(acc)));
    } else if ((pairp(tail(fs)) &&
      (tail(tail(fs)) === null) &&
      symbolp(head(tail(fs))) &&
      (!al_truthy(xalT15KwP(head(tail(fs))))))) {
      return cons(null, ("Unmodelled record operation: row variable " + al_str(head(tail(fs)))));
    } else {
      return cons(null, "Type error: &open must end a record type");
    }
  } else {
    const f = head(fs);
    if ((!(pairp(f) && al_truthy(xalProperListP(f))))) {
      return cons(
        null,
        ("Type error: malformed record field " + formatSexp(f) + ", expected (:key T) or (:key :opt T)")
      );
    } else if ((!al_truthy(xalT15KwP(head(f))))) {
      return cons(null, ("Type error: record key must be a keyword symbol, got " + formatSexp(head(f))));
    } else if ((!(((xalProperListLen(f) === 2n) && (!al_truthy(xalT15KwP(head(tail(f)))))) ||
      ((xalProperListLen(f) === 3n) &&
        al_truthy(xalT15Is(head(tail(f)), ":opt")) &&
        (!(al_truthy(xalT15KwP(nth(2n, f))))))))) {
      return cons(
        null,
        ("Type error: malformed record field " + formatSexp(f) + ", expected (:key T) or (:key :opt T)")
      );
    } else if (seen.has(stringDowncase(al_str(head(f))))) {
      return cons(null, ("Type error: duplicate record key " + stringDowncase(al_str(head(f)))));
    } else {
      return xalT15ParseFields(tail(fs), mapPut(seen, stringDowncase(al_str(head(f))), true), cons(
        [
          stringDowncase(al_str(head(f))),
          al_bool((xalProperListLen(f) === 2n)),
          ((xalProperListLen(f) === 2n) ? head(tail(f)) : nth(2n, f))
        ],
        acc
      ));
    }
  }
}

/** Insert one parsed field into a key-sorted list. */
// local
function xalT15InsField(f: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return [f];
  } else if (al_truthy(xalT15StrLt(al_at(f, 0n), al_at(head(xs), 0n), 0n))) {
    return cons(f, xs);
  } else {
    return cons(head(xs), xalT15InsField(f, tail(xs)));
  }
}

/** Bytewise string order (shorter prefix first), the canonical key order. */
export function xalT15StrLt(a: string, b: string, i: bigint): boolean {
  if ((i >= al_len(b))) {
    return null;
  } else if ((i >= al_len(a))) {
    return true;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xalT15StrLt(a, b, al_wrap((i + 1n)));
  }
}

/** Sort parsed fields by key. */
// local
function xalT15SortFields(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xalT15SortFields(tail(xs), xalT15InsField(head(xs), acc));
  }
}

/** True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil. */
// local
function xalT15NullableP(ty: unknown): boolean {
  return (
    (ty === null)
      ? true
      : al_or(
        xalT15Is(ty, "any"),
        () => al_or(
          xalT15Is(ty, "nil"),
          () => (
            pairp(ty)
              ? al_or(
                xalT15Is(head(ty), "?"),
                () => (al_truthy(xalT15Is(head(ty), "or")) ? al_bool((!(member(null, tail(ty)) === null))) : null)
              )
              : null
          )
        )
      )
  );
}

/**
 * Canonicalize a record form, registering it (and every record nested in a field) in the context. Returns
 * `(vec ok sname-or-error rc)`.
 */
export function xalT15CanonRec(r: unknown, rc: unknown, depth: bigint): unknown {
  if ((depth > xalT15RecDepthCap())) {
    return [null, "Type error: record type nests deeper than 16 levels", rc];
  } else {
    const pf = xalT15ParseFields(tail(r), new Map(), null);
    if ((head(pf) === null)) {
      return [null, tail(pf), rc];
    } else {
      const fr = xalT15CanonFields(xalT15SortFields(tail(tail(pf)), null), rc, depth, 0n, null);
      if ((al_at(fr, 0n) === null)) {
        return fr;
      } else {
        return xalT15Register(head(tail(pf)), al_at(fr, 1n), al_at(fr, 2n));
      }
    }
  }
}

/** True when a canonical field type names a registered record shape any of whose fields (recursively) is refined. */
export function xalT15RefinedRecP(ty: unknown, rc: unknown): boolean {
  const ri = (
    (symbolp(ty) && (!(ty === null)))
      ? al_map_get_or(al_at(rc, 1n), stringDowncase(al_str(ty)), null)
      : null
  );
  return ((!(ri === null)) ? xalT15RefinedFieldsP(al_at(ri, 2n), rc) : null);
}

/** True when some field carries refinement predicates or is itself a refined nested record. */
// local
function xalT15RefinedFieldsP(fs: unknown, rc: unknown): boolean {
  if ((fs === null)) {
    return null;
  } else if ((!(al_at(head(fs), 5n) === null))) {
    return true;
  } else if (al_truthy(xalT15RefinedRecP(al_at(head(fs), 2n), rc))) {
    return true;
  } else {
    return xalT15RefinedFieldsP(tail(fs), rc);
  }
}

/**
 * Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
 * their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
 */
// local
function xalT15CanonFields(fs: unknown, rc: unknown, depth: bigint, idx: bigint, acc: unknown): unknown {
  if ((fs === null)) {
    return [true, reverse(acc), rc];
  } else {
    const f = head(fs);
    const raw = al_at(f, 2n);
    const aliases = al_at(rc, 4n);
    const rr = xalT15CanonFtype(raw, rc, depth);
    if ((al_at(rr, 0n) === null)) {
      return rr;
    } else if (al_truthy(xalT15NestedRecP(al_at(rr, 1n), al_at(rr, 2n), true, 0n))) {
      return [
        null,
        ("Unmodelled record operation: record nested inside a container in field " + al_at(f, 0n)),
        rc
      ];
    } else if (al_truthy(xalT15NestedT12P(raw, aliases, true, 0n))) {
      return [
        null,
        ("Unmodelled record operation: Wave-T12 type nested inside record field " + al_at(f, 0n)),
        rc
      ];
    } else if (al_truthy(xalT15RefinedRecP(al_at(rr, 1n), al_at(rr, 2n)))) {
      return [
        null,
        ("Unmodelled record operation: record with refined fields nested in record field " + al_at(f, 0n)),
        rc
      ];
    } else {
      const ref = xalT15FieldRefine(raw, al_at(rc, 3n), aliases, 0n);
      const ty = ((ref === null) ? al_at(rr, 1n) : head(ref));
      const preds = ((ref === null) ? null : xalT15SubstSymList(nth(2n, ref), head(tail(ref)), sym("__xal_fld")));
      return xalT15CanonFields(tail(fs), al_at(rr, 2n), depth, al_wrap((idx + 1n)), cons([al_at(f, 0n), al_at(f, 1n), ty, idx, xalT15NullableP(ty), preds], acc));
    }
  }
}

/** Canonicalize one field type: a direct record form or record alias becomes its struct name. */
// local
function xalT15CanonFtype(raw: unknown, rc: unknown, depth: bigint): unknown {
  if (al_truthy(xalT15RecFormP(raw))) {
    return xalT15CanonRec(raw, rc, al_wrap((depth + 1n)));
  } else if ((symbolp(raw) && (!(raw === null)) && (al_at(rc, 0n)).has(stringDowncase(al_str(raw))))) {
    return [true, stringToSymbol(((al_at(rc, 0n)).get(stringDowncase(al_str(raw))) ?? null)), rc];
  } else if ((pairp(raw) && al_truthy(xalProperListP(raw)) && al_truthy(xalT15FindRecForm([raw])))) {
    return [null, "Unmodelled record operation: record nested inside a container", rc];
  } else {
    return [true, raw, rc];
  }
}

/** True when a record form occurs anywhere inside a type. */
// local
function xalT15FindRecForm(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else if (al_truthy(xalT15RecFormP(head(stk)))) {
    return true;
  } else if (pairp(head(stk))) {
    return xalT15FindRecForm(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else {
    return xalT15FindRecForm(tail(stk));
  }
}

/** Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included). */
// local
function xalT15CanonText(closed: boolean, fs: unknown): string {
  return formatSexp(cons(sym("record"), xalT15CanonTextFields(fs, (al_truthy(closed) ? null : [sym("&open")]))));
}

/** Field part of xal-t15-canon-text. */
// local
function xalT15CanonTextFields(fs: unknown, tail_2: unknown): unknown {
  if ((fs === null)) {
    return tail_2;
  } else {
    const f = head(fs);
    return cons(
      [
        stringToSymbol(al_at(f, 0n)),
        (al_truthy(al_at(f, 1n)) ? sym(":req") : sym(":opt")),
        al_at(f, 2n),
        al_at(f, 5n)
      ],
      xalT15CanonTextFields(tail(fs), tail_2)
    );
  }
}

/** Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions). */
// local
function xalT15Register(closed: boolean, fs: unknown, rc: unknown): unknown {
  const txt = xalT15CanonText(closed, fs);
  if ((al_at(rc, 2n)).has(txt)) {
    return [true, ((al_at(rc, 2n)).get(txt) ?? null), rc];
  } else {
    const nm = xalT15FreshName((xalT15RecPfx() + xalT15Fnv32Hex(txt)), al_at(rc, 1n), 1n);
    return [
      true,
      nm,
      xalT15Rctx(al_at(rc, 0n), mapPut(al_at(rc, 1n), nm, xalT15Rinfo(nm, closed, fs)), mapPut(al_at(rc, 2n), txt, nm), al_at(rc, 3n), al_at(rc, 4n), al_at(rc, 5n))
    ];
  }
}

/** First free struct name for a hash (the base, then `_2`, `_3`, ...). */
// local
function xalT15FreshName(base: string, reg: unknown, n: bigint): string {
  const nm = ((n === 1n) ? base : (base + "_" + al_str(n)));
  if (reg.has(nm)) {
    return xalT15FreshName(base, reg, al_wrap((n + 1n)));
  } else {
    return nm;
  }
}

/** Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases). */
// local
function xalT15CollectAliases(forms: unknown, aliases: unknown): unknown {
  if ((forms === null)) {
    return aliases;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("type")) &&
    al_truthy(xalProperListP(head(forms))) &&
    (xalProperListLen(head(forms)) === 3n) &&
    symbolp(head(tail(head(forms)))))) {
    return xalT15CollectAliases(tail(forms), mapPut(aliases, stringDowncase(al_str(head(tail(head(forms))))), nth(2n, head(forms))));
  } else {
    return xalT15CollectAliases(tail(forms), aliases);
  }
}

/** Register every record alias, following alias-of-alias chains; generic record aliases fail closed. */
// local
function xalT15RegAliases(ks: unknown, rc: unknown): unknown {
  if ((ks === null)) {
    return [true, null, rc];
  } else {
    const r = xalT15AliasRec(head(ks), rc, 0n);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15RegAliases(tail(ks), al_at(r, 2n));
    }
  }
}

/** Resolve one alias: when it reaches a record, register the shape and map the alias to the struct. */
// local
function xalT15AliasRec(k: string, rc: unknown, depth: bigint): unknown {
  const body = ((al_at(rc, 4n)).get(k) ?? null);
  if ((depth > 32n)) {
    return [true, null, rc];
  } else if ((al_at(rc, 0n)).has(k)) {
    return [true, ((al_at(rc, 0n)).get(k) ?? null), rc];
  } else if (al_truthy(xalT15RecFormP(body))) {
    const r = xalT15CanonRec(body, rc, 0n);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rc2 = al_at(r, 2n);
      return [
        true,
        al_at(r, 1n),
        xalT15Rctx(mapPut(al_at(rc2, 0n), k, al_at(r, 1n)), al_at(rc2, 1n), al_at(rc2, 2n), al_at(rc2, 3n), al_at(rc2, 4n), al_at(rc2, 5n))
      ];
    }
  } else if ((symbolp(body) && (!(body === null)) && (al_at(rc, 4n)).has(stringDowncase(al_str(body))))) {
    const r = xalT15AliasRec(stringDowncase(al_str(body)), rc, al_wrap((depth + 1n)));
    if (((al_at(r, 0n) === null) || (al_at(r, 1n) === null))) {
      return r;
    } else {
      const rc2 = al_at(r, 2n);
      return [
        true,
        al_at(r, 1n),
        xalT15Rctx(mapPut(al_at(rc2, 0n), k, al_at(r, 1n)), al_at(rc2, 1n), al_at(rc2, 2n), al_at(rc2, 3n), al_at(rc2, 4n), al_at(rc2, 5n))
      ];
    }
  } else {
    return [true, null, rc];
  }
}

/** Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset. */
// local
function xalT15GenericRecAlias(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("type")) &&
    pairp(tail(head(forms))) &&
    pairp(head(tail(head(forms)))) &&
    al_truthy(xalT15FindRecForm(tail(tail(head(forms))))))) {
    return head(head(tail(head(forms))));
  } else {
    return xalT15GenericRecAlias(tail(forms));
  }
}

/**
 * Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
 * `(vec ok form-or-err rc)`.
 */
export function xalT15RwTypes(e: unknown, rc: unknown): unknown {
  if (al_truthy(xalT15RecFormP(e))) {
    const r = xalT15CanonRec(e, rc, 0n);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return [true, stringToSymbol(al_at(r, 1n)), al_at(r, 2n)];
    }
  } else if ((!pairp(e))) {
    return [true, e, rc];
  } else if (al_eq(head(e), sym("quote"))) {
    return [true, e, rc];
  } else {
    const a = xalT15RwTypes(head(e), rc);
    if ((al_at(a, 0n) === null)) {
      return a;
    } else {
      const d = xalT15RwTypes(tail(e), al_at(a, 2n));
      if ((al_at(d, 0n) === null)) {
        return d;
      } else {
        return [true, cons(al_at(a, 1n), al_at(d, 1n)), al_at(d, 2n)];
      }
    }
  }
}

/** Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing. */
export function xalT15PatSyms(p: unknown, acc: unknown): unknown {
  if ((symbolp(p) && (!(p === null)) && (!(al_eq(p, true))) && (!al_truthy(xalT15KwP(p))))) {
    return cons(p, acc);
  } else if ((!pairp(p))) {
    return acc;
  } else if (al_eq(head(p), sym("quote"))) {
    return acc;
  } else {
    return xalT15PatSyms(tail(p), xalT15PatSyms(head(p), acc));
  }
}

/** Shadow every listed name (bound to a non-record local). */
export function xalT15EnvNone(syms: unknown, env: unknown): unknown {
  if ((syms === null)) {
    return env;
  } else {
    return xalT15EnvNone(tail(syms), mapPut(env, head(syms), sym("none")));
  }
}

/** Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix. */
// local
function xalT15SplitTail(tail_2: unknown): unknown {
  const hasRet = (pairp(tail_2) ? (al_truthy(xalArrowSymP(head(tail_2))) ? pairp(tail(tail_2)) : null) : null);
  const r1 = (al_truthy(hasRet) ? tail(tail(tail_2)) : tail_2);
  const hasCap = (pairp(r1) ? (al_truthy(xalT15cCapFormP(head(r1))) ? pairp(tail(r1)) : null) : null);
  return cons(
    xalAppendFast(
      (al_truthy(hasRet) ? [head(tail_2), head(tail(tail_2))] : null),
      (al_truthy(hasCap) ? [head(r1)] : null)
    ),
    (al_truthy(hasCap) ? tail(r1) : r1)
  );
}

/** Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil. */
// local
function xalT15ParamTy(p: unknown): unknown {
  if ((pairp(p) && pairp(tail(p)))) {
    return head(tail(p));
  } else {
    return null;
  }
}

/** Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures). */
// local
function xalT15ParamTys(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if (al_truthy(xalT15Is(head(ps), "&rest"))) {
    return reverse(cons(sym("&rest"), acc));
  } else {
    return xalT15ParamTys(tail(ps), cons(xalT15ParamTy(head(ps)), acc));
  }
}

/** The list after its first `n` elements. */
export function xalT15Dropn(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return xs;
  } else {
    return xalT15Dropn(tail(xs), al_wrap((n - 1n)));
  }
}

/** First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names). */
// local
function xalT15SpaceIn(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    return xalT15SpaceIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else if (al_truthy(xalT15SpaceSymP(head(stk)))) {
    return head(stk);
  } else {
    return xalT15SpaceIn(tail(stk));
  }
}

/**
 * Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
 * associated type names included.
 */
// local
function xalT15SpaceDecls(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((!(pairp(head(forms)) && pairp(tail(head(forms)))))) {
    return xalT15SpaceDecls(tail(forms));
  } else {
    const f = head(forms);
    const hit = (al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")])) ? xalT15SpaceIn([head(tail(f))]) : (al_eq(head(f), sym("trait")) ? xalT15SpaceIn([head(tail(f)), xalT15AssocNames(tail(tail(f)))]) : (al_eq(head(f), sym("impl")) ? xalT15SpaceIn([head(tail(f)), (pairp(tail(tail(f))) ? nth(2n, f) : null)]) : (al_truthy(xalT15cDefHeadP(head(f))) ? (pairp(head(tail(f))) ? xalT15SpaceIn([tail(head(tail(f)))]) : null) : null))));
    if ((hit === null)) {
      return xalT15SpaceDecls(tail(forms));
    } else {
      return hit;
    }
  }
}

/** Associated type names declared in a trait body. */
// local
function xalT15AssocNames(ms: unknown): unknown {
  if ((!pairp(ms))) {
    return null;
  } else if ((pairp(head(ms)) && al_truthy(xalT15Is(head(head(ms)), ":type")) && pairp(tail(head(ms))))) {
    return cons(head(tail(head(ms))), xalT15AssocNames(tail(ms)));
  } else {
    return xalT15AssocNames(tail(ms));
  }
}

/** Canonical key of a type expression (the reader already case-folds symbols). */
// local
function xalT15Tkey(ty: unknown): string {
  return formatSexp(ty);
}

/**
 * Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
 * `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
 * `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
 * to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
 * `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
 */
// local
function xalT15Gt(traits: unknown, mmap: unknown, insts: unknown, pimpls: unknown, gens: unknown, legacy: unknown, assocs: unknown, sigs: unknown): unknown {
  return [traits, mmap, insts, pimpls, gens, legacy, assocs, sigs];
}

/** Header type parameters of a trait form, or nil. */
// local
function xalT15TraitTps(f: unknown): unknown {
  if ((pairp(tail(f)) && pairp(head(tail(f))) && al_truthy(xalProperListP(head(tail(f)))))) {
    return tail(head(tail(f)));
  } else {
    return null;
  }
}

/** True when a trait body declares an associated type. */
// local
function xalT15HasAssocP(ms: unknown): boolean {
  if ((!pairp(ms))) {
    return null;
  } else if ((pairp(head(ms)) && al_truthy(xalT15Is(head(head(ms)), ":type")))) {
    return true;
  } else {
    return xalT15HasAssocP(tail(ms));
  }
}

/** A Wave-T15 trait: two or more parameters, or associated types. */
export function xalT15TraitP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("trait"))
          ? (
            al_truthy(xalProperListP(f))
              ? ((xalProperListLen(xalT15TraitTps(f)) >= 2n) ? true : xalT15HasAssocP(tail(tail(f))))
              : null
          )
          : null
      )
      : null
  );
}

/** A generic header with a `:where` tail. */
// local
function xalT15WhereHdrP(hdr: unknown): boolean {
  return (
    pairp(hdr)
      ? (
        al_truthy(xalProperListP(hdr))
          ? al_bool((!(member(sym(":where"), tail(hdr)) === null)))
          : null
      )
      : null
  );
}

/** Program-level presence test for the trait pass. */
// local
function xalT15TraitsPresentP(forms: unknown): boolean {
  if ((forms === null)) {
    return null;
  } else if (al_truthy(xalT15TraitP(head(forms)))) {
    return true;
  } else if ((pairp(head(forms)) &&
    al_truthy(xalT15cDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    al_truthy(xalT15WhereHdrP(head(tail(head(forms))))))) {
    return true;
  } else {
    return xalT15TraitsPresentP(tail(forms));
  }
}

/** Shared parameterized-impl rule (design 2.2). */
export function xalT15PimplP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            al_truthy(xalProperListP(f))
              ? (
                (xalProperListLen(f) >= 3n)
                  ? (() => {
                    const y = nth(2n, f);
                    return (
                      pairp(y)
                        ? (
                          al_truthy(xalProperListP(y))
                            ? (
                              symbolp(head(y)) &&
                              (
                                al_bool((!(head(y) === null))) &&
                                (al_bool((!al_truthy(xalT15cDefHeadP(head(y))))) && al_bool((!al_truthy(xalT15KwP(head(y))))))
                              )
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
      )
      : null
  );
}

/** Validate a distinct, non-keyword, non-space type-variable list. */
// local
function xalT15ChkTvars(xs: unknown, seen: ReadonlyMap<string, boolean>, what: string): unknown {
  if ((xs === null)) {
    return cons(true, null);
  } else if ((!(symbolp(head(xs)) && (!(head(xs) === null))))) {
    return cons(null, ("Type error: malformed type parameter in " + what));
  } else if (al_truthy(xalT15SpaceSymP(head(xs)))) {
    return xalT15SpaceErr(head(xs));
  } else if (al_truthy(xalT15KwP(head(xs)))) {
    return cons(null, ("Type error: keyword " + al_str(head(xs)) + " is not a type parameter"));
  } else if (seen.has(al_str(head(xs)))) {
    return cons(null, ("Trait error: " + what + " declares type parameter " + al_str(head(xs)) + " twice"));
  } else {
    return xalT15ChkTvars(tail(xs), mapPut(seen, al_str(head(xs)), true), what);
  }
}

/** True when a symbol occurs in a type outside every projection argument. */
// local
function xalT15MentionsP(ty: unknown, v: string, assocs: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_equal(al_str(ty), v);
  } else if ((!pairp(ty))) {
    return null;
  } else if ((symbolp(head(ty)) && assocs.has(al_str(head(ty))))) {
    return null;
  } else {
    return xalT15MentionsListP(tail(ty), v, assocs);
  }
}

/** xal-t15-mentions-p over a list of types. */
// local
function xalT15MentionsListP(xs: unknown, v: string, assocs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT15MentionsP(head(xs), v, assocs))) {
    return true;
  } else {
    return xalT15MentionsListP(tail(xs), v, assocs);
  }
}

/**
 * Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
 * `#(name params ret tail default)`.
 */
// local
function xalT15ParseMethod(m: unknown): unknown {
  const isDef = xalT15cDefHeadP(head(m));
  const nm = (al_truthy(isDef) ? head(tail(m)) : head(m));
  const ps = (al_truthy(isDef) ? nth(2n, m) : head(tail(m)));
  const rest = (al_truthy(isDef) ? tail(tail(tail(m))) : tail(tail(m)));
  const rt = (
    (pairp(rest) && al_truthy(xalArrowSymP(head(rest))) && pairp(tail(rest)))
      ? head(tail(rest))
      : null
  );
  return [stringDowncase(al_str(nm)), ps, rt, rest, (al_truthy(isDef) ? m : null)];
}

/**
 * Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
 * supertrait index maps.
 */
// local
function xalT15AddTrait(f: unknown, gt: unknown): unknown {
  const nm = stringDowncase(al_str(head(head(tail(f)))));
  const tps = xalT15TraitTps(f);
  return xalLetOk(
    (_n(
      (
        al_truthy(xalT15SpaceSymP(head(head(tail(f)))))
          ? xalT15SpaceErr(head(head(tail(f))))
          : cons(true, null)
      )
    ))(
      _p(xalT15ChkTvars(tps, new Map(), ("trait " + nm))),
      body(xalT15TraitBody(tail(tail(f)), new Map(), null, null, null))
    ),
    (() => {
      const assocs = al_at(body, 0n);
      const methods = al_at(body, 1n);
      const supers = al_at(body, 2n);
      return xalLetOk(
        (_m(xalT15ChkMethods(methods, tps, assocs, nm)))(
          _s(xalT15ChkSupers(supers, tps, nm)),
          _c(
            (() => {
              const mc = xalT15NameClash(xalT15Mnames(methods, null), al_at(gt, 1n));
              const ac = xalT15NameClash(mapKeys(assocs), al_at(gt, 6n));
              if ((!(mc === null))) {
                return cons(
                  null,
                  ("Trait error: method " + mc + " is declared by traits " + ((al_at(gt, 1n)).get(mc) ?? null) + " and " + nm)
                );
              } else if ((!(ac === null))) {
                return cons(
                  null,
                  ("Trait error: associated type " + ac + " is declared by traits " + ((al_at(gt, 6n)).get(ac) ?? null) + " and " + nm)
                );
              } else if ((al_at(gt, 0n)).has(nm)) {
                return cons(null, ("Trait error: duplicate trait " + nm));
              } else {
                return cons(true, null);
              }
            })()
          )
        ),
        cons(
          true,
          xalT15Gt(mapPut(al_at(gt, 0n), nm, [nm, xalT15Strs(tps), assocs, methods, supers]), xalT15RegMethods(methods, nm, al_at(gt, 1n)), al_at(gt, 2n), al_at(gt, 3n), al_at(gt, 4n), al_at(gt, 5n), xalT15RegAssocs(mapKeys(assocs), nm, al_at(gt, 6n)), al_at(gt, 7n))
        )
      );
    })()
  );
}

/** Names of a symbol list as strings. */
// local
function xalT15Strs(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(al_str(head(xs)), xalT15Strs(tail(xs)));
  }
}

/** Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds). */
// local
function xalT15TraitBody(ms: unknown, assocs: unknown, methods: unknown, supers: unknown, err: unknown): unknown {
  if ((!pairp(ms))) {
    return cons(true, [assocs, reverse(methods), supers]);
  } else if (al_truthy(xalT15Is(head(ms), ":super"))) {
    if ((!pairp(tail(ms)))) {
      return cons(null, "Trait error: :super needs a supertrait");
    } else {
      return xalT15TraitBody(tail(tail(ms)), assocs, methods, xalT15SuperList(head(tail(ms))), err);
    }
  } else if ((pairp(head(ms)) && al_truthy(xalT15Is(head(head(ms)), ":type")))) {
    const d = head(ms);
    if ((!(pairp(tail(d)) && symbolp(head(tail(d))) && (!(head(tail(d)) === null))))) {
      return cons(null, "Trait error: malformed associated type");
    } else if (al_truthy(xalT15SpaceSymP(head(tail(d))))) {
      return xalT15SpaceErr(head(tail(d)));
    } else if (assocs.has(al_str(head(tail(d))))) {
      return cons(null, ("Trait error: associated type " + al_str(head(tail(d))) + " declared twice"));
    } else {
      return xalT15TraitBody(tail(ms), mapPut(assocs, al_str(head(tail(d))), xalT15Strs(tail(tail(d)))), methods, supers, err);
    }
  } else if ((pairp(head(ms)) && symbolp(head(head(ms))) && al_truthy(xalProperListP(head(ms))))) {
    return xalT15TraitBody(tail(ms), assocs, cons(xalT15ParseMethod(head(ms)), methods), supers, err);
  } else {
    return cons(null, "Trait error: malformed trait entry");
  }
}

/** Normalize a `:super` spec to a list of `(Super tp ...)` forms. */
// local
function xalT15SuperList(sv: unknown): unknown {
  if ((pairp(sv) && pairp(head(sv)))) {
    return sv;
  } else if (pairp(sv)) {
    return [sv];
  } else {
    return [[sv]];
  }
}

/** Every method mentions every trait parameter outside projections and carries a non-reserved name. */
// local
function xalT15ChkMethods(ms: unknown, tps: unknown, assocs: unknown, tn: string): unknown {
  if ((ms === null)) {
    return cons(true, null);
  } else if (al_truthy(xalT15cReservedP(stringToSymbol(al_at(head(ms), 0n))))) {
    return cons(null, ("Trait error: method name " + al_at(head(ms), 0n) + " is reserved"));
  } else {
    const miss = xalT15FirstUnmentioned(tps, head(ms), assocs);
    if ((miss === null)) {
      return xalT15ChkMethods(tail(ms), tps, assocs, tn);
    } else {
      return cons(
        null,
        ("Trait error: method " + al_at(head(ms), 0n) + " of trait " + tn + " does not mention type parameter " + miss)
      );
    }
  }
}

/** First trait parameter a method's signature never mentions. */
// local
function xalT15FirstUnmentioned(tps: unknown, m: unknown, assocs: unknown): unknown {
  if ((tps === null)) {
    return null;
  } else if ((al_truthy(xalT15MentionsListP(xalT15ParamTys(al_at(m, 1n), null), al_str(head(tps)), assocs)) ||
    al_truthy(xalT15MentionsP(al_at(m, 2n), al_str(head(tps)), assocs)))) {
    return xalT15FirstUnmentioned(tail(tps), m, assocs);
  } else {
    return al_str(head(tps));
  }
}

/** Every supertrait argument is one of the declaring trait's parameters. */
// local
function xalT15ChkSupers(ss: unknown, tps: unknown, tn: string): unknown {
  if ((ss === null)) {
    return cons(true, null);
  } else if ((!(pairp(head(ss)) && symbolp(head(head(ss))) && al_truthy(xalT15AllIn(tail(head(ss)), tps))))) {
    return cons(null, ("Trait error: malformed supertrait of " + tn));
  } else {
    return xalT15ChkSupers(tail(ss), tps, tn);
  }
}

/** True when every element of `xs` is a member of `ys`. */
// local
function xalT15AllIn(xs: unknown, ys: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(member(head(xs), ys))) {
    return xalT15AllIn(tail(xs), ys);
  } else {
    return null;
  }
}

/** Register a trait's method names. */
// local
function xalT15RegMethods(ms: unknown, tn: string, mmap: unknown): unknown {
  if ((ms === null)) {
    return mmap;
  } else {
    return xalT15RegMethods(tail(ms), tn, mapPut(mmap, al_at(head(ms), 0n), tn));
  }
}

/** First name already registered by another trait (methods and associated types share one namespace per kind). */
// local
function xalT15NameClash(names: unknown, m: ReadonlyMap<string, string>): unknown {
  if ((names === null)) {
    return null;
  } else if (m.has(head(names))) {
    return head(names);
  } else {
    return xalT15NameClash(tail(names), m);
  }
}

/** Method names of a method record list. */
// local
function xalT15Mnames(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xalT15Mnames(tail(ms), cons(al_at(head(ms), 0n), acc));
  }
}

/** Register a trait's associated type names. */
// local
function xalT15RegAssocs(ks: unknown, tn: string, amap: unknown): unknown {
  if ((ks === null)) {
    return amap;
  } else {
    return xalT15RegAssocs(tail(ks), tn, mapPut(amap, head(ks), tn));
  }
}

/** Substitute type variables (a string-keyed map to types) in a type. */
export function xalT15Tsubst(ty: unknown, bm: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && bm.has(al_str(ty)))) {
    return (bm.get(al_str(ty)) ?? null);
  } else if ((!pairp(ty))) {
    return ty;
  } else if (al_eq(head(ty), sym("quote"))) {
    return ty;
  } else {
    return cons(xalT15Tsubst(head(ty), bm), xalT15TsubstList(tail(ty), bm));
  }
}

/** xal-t15-tsubst over a list. */
// local
function xalT15TsubstList(xs: unknown, bm: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xalT15Tsubst(head(xs), bm), xalT15TsubstList(tail(xs), bm));
  }
}

/** An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1). */
// local
function xalT15WildP(aty: unknown): boolean {
  return ((aty === null) ? true : al_or(xalT15Is(aty, "any"), () => al_eq(aty, 0n)));
}

/**
 * Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
 * constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
 */
export function xalT15Match(pty: unknown, aty: unknown, vars: unknown, bm: unknown, assocs: unknown): unknown {
  if (al_truthy(xalT15WildP(aty))) {
    return cons(true, bm);
  } else if ((symbolp(pty) && (!(pty === null)) && al_truthy(member(al_str(pty), vars)))) {
    if ((!bm.has(al_str(pty)))) {
      return cons(true, mapPut(bm, al_str(pty), aty));
    } else if (al_equal(xalT15Tkey((bm.get(al_str(pty)) ?? null)), xalT15Tkey(aty))) {
      return cons(true, bm);
    } else {
      return cons(null, bm);
    }
  } else if ((pairp(pty) && symbolp(head(pty)) && assocs.has(al_str(head(pty))))) {
    return cons(true, bm);
  } else if ((symbolp(pty) && (!(pty === null)) && assocs.has(al_str(pty)))) {
    return cons(true, bm);
  } else if ((!pairp(pty))) {
    return cons(al_equal(xalT15Tkey(pty), xalT15Tkey(aty)), bm);
  } else if ((symbolp(aty) && al_truthy(xalT15Is(aty, stringDowncase(al_str(head(pty))))))) {
    return cons(true, bm);
  } else if ((!(pairp(aty) &&
    al_truthy(xalProperListP(aty)) &&
    al_eq(head(aty), head(pty)) &&
    (xalProperListLen(aty) === xalProperListLen(pty))))) {
    return cons(null, bm);
  } else {
    return xalT15MatchList(tail(pty), tail(aty), vars, bm, assocs);
  }
}

/** xal-t15-match over two equal-length lists. */
// local
function xalT15MatchList(ps: unknown, as: unknown, vars: unknown, bm: unknown, assocs: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(true, bm);
  } else {
    const r = xalT15Match(head(ps), head(as), vars, bm, assocs);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalT15MatchList(tail(ps), tail(as), vars, tail(r), assocs);
    }
  }
}

/** Most normalization steps one top-level form may spend (design 2.6 step 7). */
// local
function xalT15Budget(): unknown {
  return 4096n;
}

/**
 * Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
 * Unresolvable projections fail closed; the step budget bounds cyclic bindings.
 */
export function xalT15Norm(ty: unknown, gt: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return cons(null, "Type error: trait resolution exceeded its work budget");
  } else if ((!pairp(ty))) {
    return cons(true, ty);
  } else if (al_eq(head(ty), sym("quote"))) {
    return cons(true, ty);
  } else {
    const args = xalT15NormList(tail(ty), gt, al_wrap((fuel - 1n)), null);
    if ((head(args) === null)) {
      return args;
    } else if ((symbolp(head(ty)) && (al_at(gt, 6n)).has(al_str(head(ty))))) {
      const b = xalT15ProjBinding(al_str(head(ty)), tail(args), gt);
      if ((head(b) === null)) {
        return b;
      } else {
        return xalT15Norm(tail(b), gt, al_wrap((fuel - 8n)));
      }
    } else {
      return cons(true, cons(head(ty), tail(args)));
    }
  }
}

/** xal-t15-norm over a list of types. */
// local
function xalT15NormList(xs: unknown, gt: unknown, fuel: bigint, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(true, reverse(acc));
  } else {
    const r = xalT15Norm(head(xs), gt, fuel);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalT15NormList(tail(xs), gt, fuel, cons(tail(r), acc));
    }
  }
}

/** The binding of associated type `a` at a concrete tuple, through the instance table. */
// local
function xalT15ProjBinding(a: string, tuple_2: unknown, gt: unknown): unknown {
  const tn = ((al_at(gt, 6n)).get(a) ?? null);
  const inst = xalT15FindInst(tn, tuple_2, gt);
  if ((inst === null)) {
    return cons(null, ("Type error: projection (" + a + " " + xalT15TupleText(tuple_2) + ") has no impl"));
  } else {
    return cons(true, al_map_get_or(al_at(inst, 3n), a, null));
  }
}

/** Space-separated type keys of a tuple. */
// local
function xalT15TupleText(tuple_2: unknown): string {
  if ((tuple_2 === null)) {
    return "";
  } else if ((tail(tuple_2) === null)) {
    return xalT15Tkey(head(tuple_2));
  } else {
    return (xalT15Tkey(head(tuple_2)) + " " + xalT15TupleText(tail(tuple_2)));
  }
}

/** Instance of trait `tn` at an exact tuple, or nil. */
export function xalT15FindInst(tn: string, tuple_2: unknown, gt: unknown): unknown {
  return xalT15FindInstLoop(al_map_get_or(al_at(gt, 2n), tn, null), xalT15Tkey(tuple_2));
}

/** Loop of xal-t15-find-inst. */
// local
function xalT15FindInstLoop(is: unknown, k: string): unknown {
  if ((is === null)) {
    return null;
  } else if (al_equal(xalT15Tkey(al_at(head(is), 1n)), k)) {
    return head(is);
  } else {
    return xalT15FindInstLoop(tail(is), k);
  }
}

/** Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type). */
// local
function xalT15ImplMembers(ms: unknown, defs: unknown, binds: unknown, tn: string): unknown {
  if ((!pairp(ms))) {
    return cons(true, [defs, binds]);
  } else if ((pairp(head(ms)) &&
    al_truthy(xalT15cDefHeadP(head(head(ms)))) &&
    pairp(tail(head(ms))) &&
    symbolp(head(tail(head(ms)))))) {
    const mn = stringDowncase(al_str(head(tail(head(ms)))));
    if (defs.has(mn)) {
      return cons(null, ("Impl error: method " + mn + " defined twice in an impl of " + tn));
    } else {
      return xalT15ImplMembers(tail(ms), mapPut(defs, mn, head(ms)), binds, tn);
    }
  } else if ((pairp(head(ms)) &&
    al_truthy(xalT15Is(head(head(ms)), ":type")) &&
    (xalProperListLen(head(ms)) === 3n) &&
    symbolp(head(tail(head(ms)))))) {
    const an = al_str(head(tail(head(ms))));
    if (binds.has(an)) {
      return cons(null, ("Impl error: associated type " + an + " bound twice in an impl of " + tn));
    } else {
      return xalT15ImplMembers(tail(ms), defs, mapPut(binds, an, nth(2n, head(ms))), tn);
    }
  } else {
    return cons(null, ("Impl error: malformed impl member in an impl of " + tn));
  }
}

/** Every method is defined or defaulted, every defined name is a method, and every associated type is bound once. */
// local
function xalT15ChkImpl(tr: unknown, defs: unknown, binds: unknown, what: string): unknown {
  const missing = xalT15MissingMethod(al_at(tr, 3n), defs);
  const unknown = xalT15UnknownKey(mapKeys(defs), xalT15MethodNames(al_at(tr, 3n), new Map()));
  const unbound = xalT15UnknownKey(mapKeys(al_at(tr, 2n)), binds);
  const stray = xalT15UnknownKey(mapKeys(binds), al_at(tr, 2n));
  if ((!(missing === null))) {
    return cons(
      null,
      ("Impl error: impl of trait " + al_at(tr, 0n) + " for " + what + " does not define method " + missing)
    );
  } else if ((!(unknown === null))) {
    return cons(null, ("Impl error: " + unknown + " is not a method of trait " + al_at(tr, 0n)));
  } else if ((!(unbound === null))) {
    return cons(
      null,
      ("Impl error: impl of trait " + al_at(tr, 0n) + " for " + what + " does not bind associated type " + unbound)
    );
  } else if ((!(stray === null))) {
    return cons(null, ("Impl error: " + stray + " is not an associated type of trait " + al_at(tr, 0n)));
  } else {
    return cons(true, null);
  }
}

/** First method with neither an impl definition nor a default. */
// local
function xalT15MissingMethod(ms: unknown, defs: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((defs.has(al_at(head(ms), 0n)) || (!(al_at(head(ms), 4n) === null)))) {
    return xalT15MissingMethod(tail(ms), defs);
  } else {
    return al_at(head(ms), 0n);
  }
}

/** Method names as a set. */
// local
function xalT15MethodNames(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xalT15MethodNames(tail(ms), mapPut(acc, al_at(head(ms), 0n), true));
  }
}

/** First key absent from a map. */
// local
function xalT15UnknownKey(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (m.has(head(ks))) {
    return xalT15UnknownKey(tail(ks), m);
  } else {
    return head(ks);
  }
}

/** An impl target: a non-space type name or a symbol-headed type, never a structural record. */
// local
function xalT15TargetBad(ts: unknown): unknown {
  if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xalT15SpaceSymP(head(ts)))) {
    return ("Type error: type name |" + al_str(head(ts)) + "| is reserved: names may not start with a space");
  } else if (al_truthy(xalT15RecFormP(head(ts)))) {
    return "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
  } else if ((!((symbolp(head(ts)) && (!(head(ts) === null)) && (!al_truthy(xalT15KwP(head(ts))))) ||
    (pairp(head(ts)) && al_truthy(xalProperListP(head(ts))) && symbolp(head(head(ts))))))) {
    return "Impl error: malformed impl target";
  } else {
    return xalT15TargetBad(tail(ts));
  }
}

/** Collect one concrete impl of a Wave-T15 trait as an instance. */
// local
function xalT15AddCimpl(f: unknown, gt: unknown): unknown {
  const tn = stringDowncase(al_str(head(head(tail(f)))));
  const tr = ((al_at(gt, 0n)).get(tn) ?? null);
  const tuple_2 = tail(head(tail(f)));
  if ((!(xalProperListLen(tuple_2) === xalProperListLen(al_at(tr, 1n))))) {
    return cons(
      null,
      ("Type error: trait " + tn + " expects " + al_str(xalProperListLen(al_at(tr, 1n))) + " type arguments, got " + al_str(xalProperListLen(tuple_2)))
    );
  } else if ((!(xalT15TargetBad(tuple_2) === null))) {
    return cons(null, xalT15TargetBad(tuple_2));
  } else {
    return xalLetOk(
      (mb(xalT15ImplMembers(tail(tail(f)), new Map(), new Map(), tn)))(_c(xalT15ChkImpl(tr, al_at(mb, 0n), al_at(mb, 1n), xalT15TupleText(tuple_2)))),
      cons(
        true,
        xalT15Gt(al_at(gt, 0n), al_at(gt, 1n), mapPut(al_at(gt, 2n), tn, xalAppendFast(
          al_map_get_or(al_at(gt, 2n), tn, null),
          [[tn, tuple_2, al_at(mb, 0n), al_at(mb, 1n), sym("concrete")]]
        )), al_at(gt, 3n), al_at(gt, 4n), al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n))
      )
    );
  }
}

/** Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`. */
// local
function xalT15Pdecls(ds: unknown, acc: unknown): unknown {
  if ((!pairp(ds))) {
    return reverse(acc);
  } else if (pairp(head(ds))) {
    return xalT15Pdecls(tail(ds), cons(xalT15Strs(head(ds)), acc));
  } else {
    return xalT15Pdecls(tail(ds), cons([al_str(head(ds))], acc));
  }
}

/** Every impl variable occurring in a pattern list, in order (so repeats are visible). */
// local
function xalT15PatVars(ps: unknown, vars: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)) && al_truthy(member(al_str(head(ps)), vars)))) {
    return xalT15PatVars(tail(ps), vars, cons(al_str(head(ps)), acc));
  } else if (pairp(head(ps))) {
    return xalT15PatVars(tail(ps), vars, xalT15PatVars(tail(head(ps)), vars, acc));
  } else {
    return xalT15PatVars(tail(ps), vars, acc);
  }
}

/** First repeated element of a list. */
// local
function xalT15FirstDup(xs: unknown, seen: ReadonlyMap<string, boolean>): unknown {
  if ((xs === null)) {
    return null;
  } else if (seen.has(head(xs))) {
    return head(xs);
  } else {
    return xalT15FirstDup(tail(xs), mapPut(seen, head(xs), true));
  }
}

/** True when some pattern position is not a bare impl variable. */
// local
function xalT15AnchoredP(ps: unknown, vars: unknown): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if ((symbolp(head(ps)) && al_truthy(member(al_str(head(ps)), vars)))) {
    return xalT15AnchoredP(tail(ps), vars);
  } else {
    return true;
  }
}

/** Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables. */
// local
function xalT15AddPimpl(f: unknown, gt: unknown): unknown {
  const head_2 = nth(2n, f);
  const tn = stringDowncase(al_str(head(head_2)));
  const tr = ((al_at(gt, 0n)).get(tn) ?? null);
  const decls = xalT15Pdecls(head(tail(f)), null);
  const vars = xalT15MapCar(decls);
  const pats = tail(head_2);
  return xalLetOk(
    (_v(xalT15ChkTvars(xalT15Syms(vars), new Map(), ("an impl of " + tn))))(mb(xalT15ImplMembers(xalT15Dropn(f, 3n), new Map(), new Map(), tn))),
    ((!(xalProperListLen(pats) === xalProperListLen(al_at(tr, 1n)))) ? cons(
      null,
      ("Type error: trait " + tn + " expects " + al_str(xalProperListLen(al_at(tr, 1n))) + " type arguments, got " + al_str(xalProperListLen(pats)))
    ) : ((!(xalT15TargetBad(pats) === null)) ? cons(null, xalT15TargetBad(pats)) : ((!(xalT15FirstDup(xalT15PatVars(pats, vars, null), new Map()) === null)) ? cons(
      null,
      ("Impl error: impl variable " + xalT15FirstDup(xalT15PatVars(pats, vars, null), new Map()) + " occurs twice in the target of trait " + tn)
    ) : ((!(al_truthy(xalT15AnchoredP(pats, vars)))) ? cons(null, ("Impl error: impl of " + tn + " must anchor at least one position")) : xalLetOk(
      (_c(xalT15ChkImpl(tr, al_at(mb, 0n), al_at(mb, 1n), xalT15TupleText(pats))))(),
      cons(
        true,
        xalT15Gt(al_at(gt, 0n), al_at(gt, 1n), al_at(gt, 2n), mapPut(al_at(gt, 3n), tn, cons([tn, decls, pats, al_at(mb, 0n), al_at(mb, 1n)], al_map_get_or(al_at(gt, 3n), tn, null))), al_at(gt, 4n), al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n))
      )
    )))))
  );
}

/** First elements of a list of lists. */
// local
function xalT15MapCar(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(head(head(xs)), xalT15MapCar(tail(xs)));
  }
}

/** Strings as symbols. */
// local
function xalT15Syms(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(stringToSymbol(head(xs)), xalT15Syms(tail(xs)));
  }
}

/** Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold. */
// local
function xalT15PimplTry(pi: unknown, tuple_2: unknown, gt: unknown): unknown {
  const vars = xalT15MapCar(al_at(pi, 1n));
  const m = xalT15MatchList(al_at(pi, 2n), tuple_2, vars, new Map(), new Map());
  if (((head(m) === null) ||
    (!(al_truthy(xalT15AllBound(vars, tail(m))))) ||
    (!(al_truthy(xalT15BoundsOk(al_at(pi, 1n), tail(m), gt)))))) {
    return null;
  } else {
    return [
      al_at(pi, 0n),
      tuple_2,
      xalT15SubstDefs(mapKeys(al_at(pi, 3n)), al_at(pi, 3n), tail(m), new Map()),
      xalT15SubstBinds(mapKeys(al_at(pi, 4n)), al_at(pi, 4n), tail(m), new Map()),
      sym("param")
    ];
  }
}

/** True when every variable is bound. */
// local
function xalT15AllBound(vars: unknown, bm: unknown): boolean {
  if ((vars === null)) {
    return true;
  } else if (bm.has(head(vars))) {
    return xalT15AllBound(tail(vars), bm);
  } else {
    return null;
  }
}

/** Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances. */
// local
function xalT15BoundsOk(decls: unknown, bm: unknown, gt: unknown): boolean {
  if ((decls === null)) {
    return true;
  } else if (al_truthy(xalT15HasAll(tail(head(decls)), (bm.get(head(head(decls))) ?? null), gt))) {
    return xalT15BoundsOk(tail(decls), bm, gt);
  } else {
    return null;
  }
}

/** True when a type implements every listed single-parameter trait. */
// local
function xalT15HasAll(trs: unknown, ty: unknown, gt: unknown): boolean {
  if ((trs === null)) {
    return true;
  } else if (al_truthy(xalT15HasImpl1(head(trs), ty, gt))) {
    return xalT15HasAll(tail(trs), ty, gt);
  } else {
    return null;
  }
}

/**
 * True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
 * parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
 */
export function xalT15HasImpl1(tn: string, ty: unknown, gt: unknown): boolean {
  return (
    al_bool((!(member(xalT15Tkey(ty), al_map_get_or(al_at(gt, 5n), tn, null)) === null))) ||
    al_bool((!(xalT15FindInst(tn, [ty], gt) === null)))
  );
}

/** Substitute impl variables in the parameter and return annotations of every member def. */
// local
function xalT15SubstDefs(ks: unknown, defs: unknown, bm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xalT15SubstDefs(tail(ks), defs, bm, mapPut(acc, head(ks), xalT15SubstDef((defs.get(head(ks)) ?? null), bm)));
  }
}

/** Substitute impl variables in the bound types of associated types. */
// local
function xalT15SubstBinds(ks: unknown, binds: unknown, bm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xalT15SubstBinds(tail(ks), binds, bm, mapPut(acc, head(ks), xalT15Tsubst((binds.get(head(ks)) ?? null), bm)));
  }
}

/** Substitute type variables in a def's annotations (value symbols of the same spelling are untouched). */
export function xalT15SubstDef(d: unknown, bm: unknown): unknown {
  return xalT15MapAnnots(d, ((ty) => {
    return xalT15Tsubst(ty, bm);
  }));
}

/**
 * Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
 * lambda parameters and returns in the body.
 */
export function xalT15MapAnnots(d: unknown, fn: unknown): unknown {
  const sp = xalT15SplitTail(tail(tail(tail(d))));
  return xalAppendFast(
    [head(d), head(tail(d)), xalT15MaParams(nth(2n, d), fn)],
    xalAppendFast(xalT15MaPrefix(head(sp), fn), xalT15MaBodyList(tail(sp), fn))
  );
}

/** Map the `-> R` part of a def prefix. */
// local
function xalT15MaPrefix(pre: unknown, fn: unknown): unknown {
  if ((pairp(pre) && al_truthy(xalArrowSymP(head(pre))) && pairp(tail(pre)))) {
    return cons(head(pre), cons(fn(head(tail(pre))), tail(tail(pre))));
  } else {
    return pre;
  }
}

/** Map the types of a parameter list. */
// local
function xalT15MaParams(ps: unknown, fn: unknown): unknown {
  if ((!pairp(ps))) {
    return ps;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return cons(
      cons(head(head(ps)), cons(fn(head(tail(head(ps)))), tail(tail(head(ps))))),
      xalT15MaParams(tail(ps), fn)
    );
  } else {
    return cons(head(ps), xalT15MaParams(tail(ps), fn));
  }
}

/** Map the annotations of a list of body forms. */
// local
function xalT15MaBodyList(xs: unknown, fn: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xalT15MaBody(head(xs), fn), xalT15MaBodyList(tail(xs), fn));
  }
}

/** Map the annotations of one body form. */
// local
function xalT15MaBody(e: unknown, fn: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return e;
  } else if ((al_truthy(member(head(e), [sym("let"), sym("let*")])) &&
    pairp(tail(e)) &&
    al_truthy(xalProperListP(head(tail(e)))))) {
    return cons(head(e), cons(xalT15MaBinders(head(tail(e)), fn), xalT15MaBodyList(tail(tail(e)), fn)));
  } else if ((al_eq(head(e), sym("lambda")) && pairp(tail(e)) && al_truthy(xalProperListP(head(tail(e)))))) {
    return cons(
      sym("lambda"),
      cons(
        xalT15MaParams(head(tail(e)), fn),
        (
          (pairp(tail(tail(e))) && al_truthy(xalArrowSymP(nth(2n, e))) && pairp(tail(tail(tail(e)))))
            ? cons(nth(2n, e), cons(fn(nth(3n, e)), xalT15MaBodyList(tail(tail(tail(tail(e)))), fn)))
            : xalT15MaBodyList(tail(tail(e)), fn)
        )
      )
    );
  } else {
    return cons(head(e), xalT15MaBodyList(tail(e), fn));
  }
}

/** Map typed let binders. */
// local
function xalT15MaBinders(bs: unknown, fn: unknown): unknown {
  if ((!pairp(bs))) {
    return bs;
  } else if ((pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs)))))) {
    return cons(
      cons([head(head(head(bs))), fn(head(tail(head(head(bs)))))], xalT15MaBodyList(tail(head(bs)), fn)),
      xalT15MaBinders(tail(bs), fn)
    );
  } else {
    return cons(xalT15MaBodyList(head(bs), fn), xalT15MaBinders(tail(bs), fn));
  }
}

/** Two impl target positions unify (a bare impl variable unifies with anything). */
// local
function xalT15UnifyPos(p: unknown, q: unknown, vp: unknown, vq: unknown): boolean {
  if ((symbolp(p) && (!(p === null)) && al_truthy(member(al_str(p), vp)))) {
    return true;
  } else if ((symbolp(q) && (!(q === null)) && al_truthy(member(al_str(q), vq)))) {
    return true;
  } else if ((pairp(p) &&
    pairp(q) &&
    al_eq(head(p), head(q)) &&
    (xalProperListLen(p) === xalProperListLen(q)))) {
    return xalT15UnifyList(tail(p), tail(q), vp, vq);
  } else {
    return al_equal(xalT15Tkey(p), xalT15Tkey(q));
  }
}

/** xal-t15-unify-pos over two equal-length position lists. */
// local
function xalT15UnifyList(ps: unknown, qs: unknown, vp: unknown, vq: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else if (al_truthy(xalT15UnifyPos(head(ps), head(qs), vp, vq))) {
    return xalT15UnifyList(tail(ps), tail(qs), vp, vq);
  } else {
    return null;
  }
}

/** Coherence (design 2.5): no two impls of one trait may have unifying target tuples. */
// local
function xalT15ChkOverlap(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    const tn = head(tns);
    const pats = xalAppendFast(
      xalT15InstPats(al_map_get_or(al_at(gt, 2n), tn, null), null),
      xalT15PimplPats(al_map_get_or(al_at(gt, 3n), tn, null), null)
    );
    const bad = xalT15FirstOverlap(pats);
    if ((bad === null)) {
      return xalT15ChkOverlap(tail(tns), gt);
    } else {
      return cons(null, ("Impl error: overlapping impls of trait " + tn + " for " + bad));
    }
  }
}

/** Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern). */
// local
function xalT15InstPats(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else if (al_eq(al_at(head(is), 4n), sym("concrete"))) {
    return xalT15InstPats(tail(is), cons(cons(al_at(head(is), 1n), null), acc));
  } else {
    return xalT15InstPats(tail(is), acc);
  }
}

/** Parameterized impl targets as `(patterns . vars)`. */
// local
function xalT15PimplPats(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xalT15PimplPats(tail(ps), cons(cons(al_at(head(ps), 2n), xalT15MapCar(al_at(head(ps), 1n))), acc));
  }
}

/** First overlapping pair, described as `<t1> and <t2>`. */
// local
function xalT15FirstOverlap(pats: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else {
    const hit = xalT15OverlapWith(head(pats), tail(pats));
    if ((hit === null)) {
      return xalT15FirstOverlap(tail(pats));
    } else {
      return hit;
    }
  }
}

/** Overlap of one target with any later one. */
// local
function xalT15OverlapWith(p: unknown, qs: unknown): unknown {
  if ((qs === null)) {
    return null;
  } else if (al_truthy(xalT15UnifyList(head(p), head(head(qs)), tail(p), tail(head(qs))))) {
    return ("(" + xalT15TupleText(head(p)) + ") and (" + xalT15TupleText(head(head(qs))) + ")");
  } else {
    return xalT15OverlapWith(p, tail(qs));
  }
}

/** A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection. */
// local
function xalT15ModelledTyP(ty: unknown): boolean {
  if (symbolp(ty)) {
    return al_bool((!(al_truthy(xalSymBangP(ty)) || al_truthy(xalT15Is(ty, "fn")))));
  } else if ((!(pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty))))) {
    return null;
  } else if ((al_truthy(xalT15Is(head(ty), "fn")) ||
    al_truthy(xalSymBangP(head(ty))) ||
    al_eq(head(ty), sym("quote")))) {
    return null;
  } else {
    return xalT15ModelledListP(tail(ty));
  }
}

/** xal-t15-modelled-ty-p over type arguments. */
// local
function xalT15ModelledListP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else if (al_truthy(xalT15ModelledTyP(head(xs)))) {
    return xalT15ModelledListP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
 * modelled and meeting their declared bounds).
 */
// local
function xalT15ChkInsts(is: unknown, gt: unknown): unknown {
  if ((is === null)) {
    return cons(true, null);
  } else {
    const inst = head(is);
    const tr = ((al_at(gt, 0n)).get(al_at(inst, 0n)) ?? null);
    return xalLetOk(
      (_s(xalT15ChkInstSupers(al_at(tr, 4n), tr, inst, gt)))(_b(xalT15ChkInstBinds(mapKeys(al_at(tr, 2n)), tr, inst, gt))),
      xalT15ChkInsts(tail(is), gt)
    );
  }
}

/** Supertrait obligations of one instance. */
// local
function xalT15ChkInstSupers(ss: unknown, tr: unknown, inst: unknown, gt: unknown): unknown {
  if ((ss === null)) {
    return cons(true, null);
  } else {
    const sup = stringDowncase(al_str(head(head(ss))));
    const bm = xalT15ZipMap(al_at(tr, 1n), al_at(inst, 1n), new Map());
    const tup = xalT15TsubstList(tail(head(ss)), bm);
    const ok = (
      (al_at(gt, 0n)).has(sup)
        ? al_bool((!(xalT15FindInst(sup, tup, gt) === null)))
        : ((xalProperListLen(tup) === 1n) ? xalT15HasImpl1(sup, head(tup), gt) : null)
    );
    if (al_truthy(ok)) {
      return xalT15ChkInstSupers(tail(ss), tr, inst, gt);
    } else {
      return cons(
        null,
        ("Type error: types (" + xalT15TupleText(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0n) + " for (" + xalT15TupleText(al_at(inst, 1n)) + ")")
      );
    }
  }
}

/** Map from names to values, pairwise. */
export function xalT15ZipMap(ks: unknown, vs: unknown, acc: unknown): unknown {
  if (((!pairp(ks)) || (!pairp(vs)))) {
    return acc;
  } else {
    return xalT15ZipMap(tail(ks), tail(vs), mapPut(acc, head(ks), head(vs)));
  }
}

/** Associated type bindings of one instance. */
// local
function xalT15ChkInstBinds(as: unknown, tr: unknown, inst: unknown, gt: unknown): unknown {
  if ((as === null)) {
    return cons(true, null);
  } else {
    const a = head(as);
    const n = xalT15Norm(al_map_get_or(al_at(inst, 3n), a, null), gt, xalT15Budget());
    if ((head(n) === null)) {
      return n;
    } else if ((!al_truthy(xalT15ModelledTyP(tail(n))))) {
      return cons(
        null,
        ("Unmodelled associated type binding: " + a + " = " + xalT15Tkey(tail(n)) + " in the impl of " + al_at(tr, 0n) + " for (" + xalT15TupleText(al_at(inst, 1n)) + ")")
      );
    } else if ((!(al_truthy(xalT15HasAll(((al_at(tr, 2n)).get(a) ?? null), tail(n), gt))))) {
      return cons(
        null,
        ("Type error: associated type " + a + " = " + xalT15Tkey(tail(n)) + " does not meet its bounds")
      );
    } else {
      return xalT15ChkInstBinds(tail(as), tr, inst, gt);
    }
  }
}

/** Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`. */
// local
function xalT15SplitWhere(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(reverse(acc), sym("none"));
  } else if (al_eq(head(xs), sym(":where"))) {
    return cons(reverse(acc), tail(xs));
  } else {
    return xalT15SplitWhere(tail(xs), cons(head(xs), acc));
  }
}

/** Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`. */
// local
function xalT15PreVars(ps: unknown, vars: unknown, cs: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(reverse(vars), reverse(cs));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))))) {
    return xalT15PreVars(tail(ps), cons(al_str(head(head(ps))), vars), xalT15Shorthand(tail(head(ps)), head(head(ps)), cs));
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    (!al_truthy(xalSymBangP(head(ps)))) &&
    (!numberp(head(ps))))) {
    return xalT15PreVars(tail(ps), cons(al_str(head(ps)), vars), cs);
  } else {
    return xalT15PreVars(tail(ps), vars, cs);
  }
}

/** `(a Ord Eq)` means `(Ord a) (Eq a)`. */
// local
function xalT15Shorthand(trs: unknown, v: unknown, cs: unknown): unknown {
  if ((!pairp(trs))) {
    return cs;
  } else {
    return xalT15Shorthand(tail(trs), v, cons([head(trs), v], cs));
  }
}

/** True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here. */
// local
function xalT15GenP(hdr: unknown, gt: unknown): boolean {
  return (
    pairp(hdr)
      ? (
        al_truthy(xalProperListP(hdr))
          ? (() => {
            const sw = xalT15SplitWhere(tail(hdr), null);
            return (
              (!(al_eq(tail(sw), sym("none"))))
                ? true
                : xalT15CsT15P(tail(xalT15PreVars(head(sw), null, null)), gt)
            );
          })()
          : null
      )
      : null
  );
}

/** True when some constraint names a Wave-T15 trait. */
// local
function xalT15CsT15P(cs: unknown, gt: unknown): boolean {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    (al_at(gt, 0n)).has(stringDowncase(al_str(head(head(cs))))))) {
    return true;
  } else {
    return xalT15CsT15P(tail(cs), gt);
  }
}

/** True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C). */
// local
function xalT15LegacyOnlyP(cs: unknown, vars: unknown, gt: unknown): boolean {
  if ((!pairp(cs))) {
    return true;
  } else if ((pairp(head(cs)) &&
    (xalProperListLen(head(cs)) === 2n) &&
    symbolp(head(head(cs))) &&
    (!(al_eq(head(head(cs)), sym("=")))) &&
    (!((al_at(gt, 0n)).has(stringDowncase(al_str(head(head(cs))))))) &&
    symbolp(head(tail(head(cs)))) &&
    al_truthy(member(al_str(head(tail(head(cs)))), vars)))) {
    return xalT15LegacyOnlyP(tail(cs), vars, gt);
  } else {
    return null;
  }
}

/** Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`. */
// local
function xalT15ToShorthand(hdr: unknown, cs: unknown): unknown {
  return cons(head(hdr), xalT15ShorthandParams(head(xalT15SplitWhere(tail(hdr), null)), cs));
}

/** Attach every constraint on a variable to its header entry. */
// local
function xalT15ShorthandParams(ps: unknown, cs: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else {
    const p = head(ps);
    const v = (pairp(p) ? head(p) : p);
    const old = (pairp(p) ? tail(p) : null);
    const more = xalT15TraitsOn(v, cs);
    return cons(
      (((old === null) && (more === null)) ? p : cons(v, xalAppendFast(old, more))),
      xalT15ShorthandParams(tail(ps), cs)
    );
  }
}

/** Trait names constraining one variable. */
// local
function xalT15TraitsOn(v: unknown, cs: unknown): unknown {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) && al_eq(head(tail(head(cs))), v))) {
    return cons(head(head(cs)), xalT15TraitsOn(v, tail(cs)));
  } else {
    return xalT15TraitsOn(v, tail(cs));
  }
}

/**
 * Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
 * malformed entries are rejected.
 */
// local
function xalT15ChkCs(cs: unknown, gt: unknown, g: string): unknown {
  if ((cs === null)) {
    return cons(true, null);
  } else if ((!(pairp(head(cs)) && al_truthy(xalProperListP(head(cs))) && symbolp(head(head(cs)))))) {
    return cons(null, ("Type error: malformed constraint in " + g));
  } else if (al_eq(head(head(cs)), sym("="))) {
    if (((xalProperListLen(head(cs)) === 3n) &&
      pairp(head(tail(head(cs)))) &&
      symbolp(head(head(tail(head(cs))))) &&
      (al_at(gt, 6n)).has(al_str(head(head(tail(head(cs)))))))) {
      return xalT15ChkCs(tail(cs), gt, g);
    } else {
      return cons(null, ("Type error: malformed equality constraint in " + g));
    }
  } else if ((al_at(gt, 0n)).has(stringDowncase(al_str(head(head(cs)))))) {
    const n = xalProperListLen(al_at(((al_at(gt, 0n)).get(stringDowncase(al_str(head(head(cs))))) ?? null), 1n));
    if ((n === xalProperListLen(tail(head(cs))))) {
      return xalT15ChkCs(tail(cs), gt, g);
    } else {
      return cons(
        null,
        ("Type error: trait " + stringDowncase(al_str(head(head(cs)))) + " expects " + al_str(n) + " type arguments, got " + al_str(xalProperListLen(tail(head(cs)))))
      );
    }
  } else if ((xalProperListLen(head(cs)) === 2n)) {
    return xalT15ChkCs(tail(cs), gt, g);
  } else {
    return cons(null, ("Type error: constraint " + formatSexp(head(cs)) + " names no known trait"));
  }
}

/** First header variable that occurs in no parameter type and no return type outside projections (design A10). */
// local
function xalT15Undetermined(vars: unknown, ptys: unknown, rt: unknown, assocs: unknown): unknown {
  if ((vars === null)) {
    return null;
  } else if ((al_truthy(xalT15MentionsListP(ptys, head(vars), assocs)) ||
    al_truthy(xalT15MentionsP(rt, head(vars), assocs)))) {
    return xalT15Undetermined(tail(vars), ptys, rt, assocs);
  } else {
    return head(vars);
  }
}

/** Projections in a list of types: `((assoc . args) ...)`. */
// local
function xalT15Projs(stk: unknown, assocs: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!pairp(head(stk)))) {
    return xalT15Projs(tail(stk), assocs, acc);
  } else if ((symbolp(head(head(stk))) && assocs.has(al_str(head(head(stk)))))) {
    return xalT15Projs(tail(stk), assocs, cons(head(stk), acc));
  } else {
    return xalT15Projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), assocs, acc);
  }
}

/** Every projection in a signature is entailed by a constraint naming its trait (design 3.4). */
// local
function xalT15ChkEntail(prs: unknown, cs: unknown, gt: unknown): unknown {
  if ((prs === null)) {
    return cons(true, null);
  } else if (al_truthy(xalT15EntailedP(((al_at(gt, 6n)).get(al_str(head(head(prs)))) ?? null), tail(head(prs)), cs))) {
    return xalT15ChkEntail(tail(prs), cs, gt);
  } else {
    return cons(
      null,
      ("Type error: projection " + formatSexp(head(prs)) + " requires a (" + ((al_at(gt, 6n)).get(al_str(head(head(prs)))) ?? null) + " " + xalT15TupleText(tail(head(prs))) + ") constraint")
    );
  }
}

/** True when some constraint is exactly `(Trait args...)`. */
// local
function xalT15EntailedP(tn: string, args: unknown, cs: unknown): boolean {
  if ((cs === null)) {
    return null;
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    al_equal(stringDowncase(al_str(head(head(cs)))), tn) &&
    al_equal(xalT15Tkey(tail(head(cs))), xalT15Tkey(args)))) {
    return true;
  } else {
    return xalT15EntailedP(tn, args, tail(cs));
  }
}

/** Most instances one generic may have (closed-world enumeration cap, as Wave-T9C). */
// local
function xalT15InstCap(): unknown {
  return 64n;
}

/**
 * Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
 * constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
 */
// local
function xalT15Solve(cs: unknown, vars: unknown, sols: unknown, gt: unknown): unknown {
  if ((sols === null)) {
    return null;
  } else if ((cs === null)) {
    return sols;
  } else if ((xalProperListLen(sols) > xalT15InstCap())) {
    return sols;
  } else {
    return xalT15Solve(tail(cs), vars, xalT15SolveOne(head(cs), vars, sols, gt, null), gt);
  }
}

/** Extend or filter every solution by one constraint. */
// local
function xalT15SolveOne(c: unknown, vars: unknown, sols: unknown, gt: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return acc;
  } else {
    return xalT15SolveOne(c, vars, tail(sols), gt, xalAppendFast(xalT15Extend(c, vars, head(sols), gt), acc));
  }
}

/** All extensions of one solution by one constraint. */
// local
function xalT15Extend(c: unknown, vars: unknown, s: unknown, gt: unknown): unknown {
  const tn = stringDowncase(al_str(head(c)));
  if (al_eq(head(c), sym("="))) {
    if (al_truthy(xalT15EqHolds(head(tail(c)), nth(2n, c), s, gt))) {
      return [s];
    } else {
      return null;
    }
  } else if ((al_at(gt, 0n)).has(tn)) {
    return xalT15ExtInsts(tail(c), vars, s, al_map_get_or(al_at(gt, 2n), tn, null), null);
  } else if ((symbolp(head(tail(c))) && s.has(al_str(head(tail(c)))))) {
    if (al_truthy(xalT15HasImpl1(tn, (s.get(al_str(head(tail(c)))) ?? null), gt))) {
      return [s];
    } else {
      return null;
    }
  } else if (symbolp(head(tail(c)))) {
    return xalT15ExtLegacy(al_str(head(tail(c))), s, al_map_get_or(al_at(gt, 5n), tn, null), null);
  } else {
    return null;
  }
}

/** Extensions of a solution through every instance of a Wave-T15 trait. */
// local
function xalT15ExtInsts(args: unknown, vars: unknown, s: unknown, is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    const m = xalT15MatchList(args, al_at(head(is), 1n), vars, s, new Map());
    return xalT15ExtInsts(args, vars, s, tail(is), (al_truthy(head(m)) ? cons(tail(m), acc) : acc));
  }
}

/** Extensions of a solution through every concrete legacy impl type of a single-parameter trait. */
// local
function xalT15ExtLegacy(v: string, s: unknown, keys: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else if (al_truthy(stringEqAt(head(keys), 0n, "ctor:"))) {
    return xalT15ExtLegacy(v, s, tail(keys), acc);
  } else {
    const pr = tryParseLisp(head(keys));
    return xalT15ExtLegacy(v, s, tail(keys), (al_eq(al_at(pr, 0n), sym("ok")) ? cons(mapPut(s, v, al_at(pr, 1n)), acc) : acc));
  }
}

/** An equality constraint holds under a solution when both sides normalize to one type. */
// local
function xalT15EqHolds(lhs: unknown, rhs: unknown, s: unknown, gt: unknown): boolean {
  const a = xalT15Norm(xalT15Tsubst(lhs, s), gt, xalT15Budget());
  const b = xalT15Norm(xalT15Tsubst(rhs, s), gt, xalT15Budget());
  return (
    al_truthy(head(a))
      ? (al_truthy(head(b)) ? al_equal(xalT15Tkey(tail(a)), xalT15Tkey(tail(b))) : null)
      : null
  );
}

/** Variables a constraint list mentions (they must all be bound by every solution). */
// local
function xalT15CsVars(cs: unknown, vars: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xalT15CsVars(tail(cs), vars, xalT15VarsIn([head(cs)], vars, acc));
  }
}

/** Header variables occurring in a form list. */
// local
function xalT15VarsIn(stk: unknown, vars: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    return xalT15VarsIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), vars, acc);
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(member(al_str(head(stk)), vars)) &&
    (!(al_truthy(member(al_str(head(stk)), acc)))))) {
    return xalT15VarsIn(tail(stk), vars, cons(al_str(head(stk)), acc));
  } else {
    return xalT15VarsIn(tail(stk), vars, acc);
  }
}

/**
 * Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
 * variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
 * target must check at least one instance).
 */
// local
function xalT15ParseGen(f: unknown, gt: unknown): unknown {
  const hdr = head(tail(f));
  const g = stringDowncase(al_str(head(hdr)));
  const sw = xalT15SplitWhere(tail(hdr), null);
  const pv = xalT15PreVars(head(sw), null, null);
  const vars = head(pv);
  const cs = xalAppendFast(tail(pv), (al_eq(tail(sw), sym("none")) ? null : tail(sw)));
  const sp = xalT15SplitTail(tail(tail(tail(f))));
  const rt = ((pairp(head(sp)) && al_truthy(xalArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
  const ptys = xalT15ParamTys(nth(2n, f), null);
  return xalLetOk(
    (_v(xalT15ChkTvars(xalT15Syms(vars), new Map(), ("generic " + g))))(
      _e(
        (
          ((!(al_eq(tail(sw), sym("none")))) && (tail(sw) === null))
            ? cons(null, "Type error: :where needs at least one constraint")
            : cons(true, null)
        )
      ),
      _c(xalT15ChkCs(cs, gt, g)),
      _d(
        (() => {
          const u = xalT15Undetermined(vars, ptys, rt, al_at(gt, 6n));
          if ((u === null)) {
            return cons(true, null);
          } else {
            return cons(
              null,
              ("Type error: type parameter " + u + " of " + g + " is not determined by its parameters or result" + " (it appears only in :where or inside projections)")
            );
          }
        })()
      ),
      _n(xalT15ChkEntail(xalT15Projs(cons(rt, ptys), al_at(gt, 6n), null), cs, gt))
    ),
    (() => {
      const cvars = xalT15CsVars(cs, vars, null);
      const sols = xalT15FullSols(xalT15Solve(cs, vars, [new Map()], gt), cvars, null);
      if ((xalProperListLen(sols) > xalT15InstCap())) {
        return cons(null, ("Too many monomorphic instances of constrained generic " + g + " (limit 64)"));
      } else if ((sols === null)) {
        return cons(
          null,
          ("Verification target " + g + " has zero checked instances: no impl satisfies its constraints")
        );
      } else {
        return cons(true, [g, vars, cvars, cs, f, sols]);
      }
    })()
  );
}

/** Keep the solutions binding every constrained variable, de-duplicated by their binding key. */
// local
function xalT15FullSols(sols: unknown, cvars: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return reverse(acc);
  } else if ((!(al_truthy(xalT15AllBound(cvars, head(sols)))))) {
    return xalT15FullSols(tail(sols), cvars, acc);
  } else if (al_truthy(xalT15SolMember(xalT15SolKey(head(sols), cvars), acc, cvars))) {
    return xalT15FullSols(tail(sols), cvars, acc);
  } else {
    return xalT15FullSols(tail(sols), cvars, cons(head(sols), acc));
  }
}

/** Binding key of a solution over the constrained variables. */
// local
function xalT15SolKey(s: unknown, cvars: unknown): string {
  return xalT15Tkey(xalT15SolTuple(s, cvars));
}

/** Bound types of the constrained variables, in order. */
// local
function xalT15SolTuple(s: unknown, cvars: unknown): unknown {
  if ((cvars === null)) {
    return null;
  } else {
    return cons((s.get(head(cvars)) ?? null), xalT15SolTuple(s, tail(cvars)));
  }
}

/** True when a solution with this key is already present. */
// local
function xalT15SolMember(k: string, sols: unknown, cvars: unknown): boolean {
  if ((sols === null)) {
    return null;
  } else if (al_equal(xalT15SolKey(head(sols), cvars), k)) {
    return true;
  } else {
    return xalT15SolMember(k, tail(sols), cvars);
  }
}

/** Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys). */
export function xalT15ImplName(tn: string, tuple_2: unknown, m: string): unknown {
  return stringToSymbol(("__xt15_impl_" + xalT15cZenc(tn) + "_" + xalT15Comps(tuple_2) + "_" + xalT15cZenc(m)));
}

/** Tuple components joined by `__`. */
// local
function xalT15Comps(tuple_2: unknown): string {
  if ((tail(tuple_2) === null)) {
    return xalT15cZenc(xalT15Tkey(head(tuple_2)));
  } else {
    return (xalT15cZenc(xalT15Tkey(head(tuple_2))) + "__" + xalT15Comps(tail(tuple_2)));
  }
}

/** Name of a generic's instance at a solution tuple. */
export function xalT15GenInstName(g: string, tuple_2: unknown): unknown {
  return stringToSymbol((g + "__xt15_" + ((tuple_2 === null) ? "unit" : xalT15Comps(tuple_2))));
}

/**
 * Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
 * `(trait . tuple)` a parameterized impl may still supply.
 */
// local
function xalT15Wok(e: unknown, ty: unknown): unknown {
  return [true, e, ty, null];
}

/** Failure result of the trait walker. */
// local
function xalT15Wbad(msg: string, need: unknown): unknown {
  return [null, msg, null, need];
}

/** Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection. */
// local
function xalT15TraitBm(tr: unknown, tuple_2: unknown): unknown {
  return xalT15AssocBm(mapKeys(al_at(tr, 2n)), tuple_2, xalT15ZipMap(al_at(tr, 1n), tuple_2, new Map()));
}

/** Add `a -> (a t1 ... tn)` for every associated type name. */
// local
function xalT15AssocBm(as: unknown, tuple_2: unknown, bm: unknown): unknown {
  if ((as === null)) {
    return bm;
  } else {
    return xalT15AssocBm(tail(as), tuple_2, mapPut(bm, head(as), cons(stringToSymbol(head(as)), tuple_2)));
  }
}

/** Normalized type or nil (resolution failures read as unknown, which only weakens inference). */
// local
function xalT15NormOrNil(ty: unknown, gt: unknown): unknown {
  const r = xalT15Norm(ty, gt, xalT15Budget());
  if (al_truthy(head(r))) {
    return tail(r);
  } else {
    return null;
  }
}

/**
 * Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
 * expected result type, projection arguments checked last, no unique-impl fallback.
 */
// local
function xalT15ResMethod(tr: unknown, mrec: unknown, atys: unknown, want: unknown, gt: unknown): unknown {
  const tps = al_at(tr, 1n);
  const ptys = xalT15ParamTys(al_at(mrec, 1n), null);
  const m1 = xalT15MatchList(ptys, atys, tps, new Map(), al_at(gt, 6n));
  const m2 = (
    (al_truthy(head(m1)) && (!(want === null)) && (!(al_at(mrec, 2n) === null)))
      ? xalT15Match(al_at(mrec, 2n), want, tps, tail(m1), al_at(gt, 6n))
      : m1
  );
  if ((head(m1) === null)) {
    return xalT15Wbad(("Type error: arguments of trait method " + al_at(mrec, 0n) + " do not match its declared types"), null);
  } else if ((head(m2) === null)) {
    return xalT15Wbad(("Type error: result of trait method " + al_at(mrec, 0n) + " does not match the expected type"), null);
  } else if ((!(al_truthy(xalT15AllBound(tps, tail(m2)))))) {
    return xalT15Wbad(("Type error: cannot determine type parameter " + xalT15FirstUnbound(tps, tail(m2)) + " of trait " + al_at(tr, 0n) + " at call to " + al_at(mrec, 0n) + "; annotate the expected result type"), null);
  } else {
    const tuple_2 = xalT15SolTuple(tail(m2), tps);
    const inst = xalT15FindInst(al_at(tr, 0n), tuple_2, gt);
    const bm = xalT15TraitBm(tr, tuple_2);
    if ((inst === null)) {
      return xalT15Wbad(("Type error: types (" + xalT15TupleText(tuple_2) + ") do not implement trait " + al_at(tr, 0n)), cons(al_at(tr, 0n), tuple_2));
    } else if ((!(al_truthy(xalT15ProjArgsOk(ptys, atys, bm, gt))))) {
      return xalT15Wbad(("Type error: an argument of trait method " + al_at(mrec, 0n) + " does not match its associated type"), null);
    } else {
      return xalT15Wok(xalT15ImplName(al_at(tr, 0n), tuple_2, al_at(mrec, 0n)), xalT15NormOrNil(xalT15Tsubst(al_at(mrec, 2n), bm), gt));
    }
  }
}

/** First unbound variable. */
// local
function xalT15FirstUnbound(vars: unknown, bm: unknown): unknown {
  if ((vars === null)) {
    return "?";
  } else if (bm.has(head(vars))) {
    return xalT15FirstUnbound(tail(vars), bm);
  } else {
    return head(vars);
  }
}

/** Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known. */
// local
function xalT15ProjArgsOk(ptys: unknown, atys: unknown, bm: unknown, gt: unknown): boolean {
  if ((!pairp(ptys))) {
    return true;
  } else if ((al_truthy(xalT15WildP(head(atys))) ||
    (xalT15Projs([head(ptys)], al_at(gt, 6n), null) === null) ||
    (symbolp(head(ptys)) && (!((al_at(gt, 6n)).has(al_str(head(ptys)))))))) {
    return xalT15ProjArgsOk(tail(ptys), tail(atys), bm, gt);
  } else {
    const n = xalT15NormOrNil(xalT15Tsubst(head(ptys), bm), gt);
    return (
      (!(n === null))
        ? (
          al_equal(xalT15Tkey(n), xalT15Tkey(head(atys)))
            ? xalT15ProjArgsOk(tail(ptys), tail(atys), bm, gt)
            : null
        )
        : null
    );
  }
}

/** Resolve a call to a constrained generic to one of its instances. */
// local
function xalT15ResGen(gr: unknown, atys: unknown, want: unknown, gt: unknown): unknown {
  const f = al_at(gr, 4n);
  const ptys = xalT15ParamTys(nth(2n, f), null);
  const sp = xalT15SplitTail(tail(tail(tail(f))));
  const rt = ((pairp(head(sp)) && al_truthy(xalArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
  const m1 = xalT15MatchList(ptys, atys, al_at(gr, 1n), new Map(), al_at(gt, 6n));
  const m2 = (
    (al_truthy(head(m1)) && (!(want === null)) && (!(rt === null)))
      ? xalT15Match(rt, want, al_at(gr, 1n), tail(m1), al_at(gt, 6n))
      : m1
  );
  if ((!(al_truthy(head(m1)) && al_truthy(head(m2))))) {
    return xalT15Wbad(("Type error: arguments of " + al_at(gr, 0n) + " do not match its declared types"), null);
  } else if ((!(al_truthy(xalT15AllBound(al_at(gr, 2n), tail(m2)))))) {
    return xalT15Wbad(("Type error: cannot determine type parameter " + xalT15FirstUnbound(al_at(gr, 2n), tail(m2)) + " of " + al_at(gr, 0n) + " at this call; annotate the expected result type"), null);
  } else {
    const tuple_2 = xalT15SolTuple(tail(m2), al_at(gr, 2n));
    const sol = xalT15FindSol(al_at(gr, 5n), xalT15Tkey(tuple_2), al_at(gr, 2n));
    if ((sol === null)) {
      return xalT15Wbad(xalT15GenMiss(gr, tail(m2), gt), null);
    } else {
      return xalT15Wok(xalT15GenInstName(al_at(gr, 0n), tuple_2), xalT15NormOrNil(xalT15Tsubst(rt, tail(m2)), gt));
    }
  }
}

/** Solution with a given binding key. */
// local
function xalT15FindSol(sols: unknown, k: string, cvars: unknown): unknown {
  if ((sols === null)) {
    return null;
  } else if (al_equal(xalT15SolKey(head(sols), cvars), k)) {
    return head(sols);
  } else {
    return xalT15FindSol(tail(sols), k, cvars);
  }
}

/** Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one. */
// local
function xalT15GenMiss(gr: unknown, bm: unknown, gt: unknown): string {
  const eqc = xalT15FailingEq(al_at(gr, 3n), bm, gt);
  if ((eqc === null)) {
    return ("Type error: types (" + xalT15TupleText(xalT15SolTuple(bm, al_at(gr, 2n))) + ") do not satisfy the constraints of " + al_at(gr, 0n));
  } else {
    return ("Type error: " + formatSexp(xalT15Tsubst(head(tail(eqc)), bm)) + " is " + (() => {
      const n = xalT15NormOrNil(xalT15Tsubst(head(tail(eqc)), bm), gt);
      if ((n === null)) {
        return "unresolved";
      } else {
        return xalT15Tkey(n);
      }
    })() + ", but " + al_at(gr, 0n) + " requires " + xalT15Tkey(nth(2n, eqc)));
  }
}

/** First equality constraint that fails under a binding. */
// local
function xalT15FailingEq(cs: unknown, bm: unknown, gt: unknown): unknown {
  if ((cs === null)) {
    return null;
  } else if ((al_eq(head(head(cs)), sym("=")) &&
    (!(al_truthy(xalT15EqHolds(head(tail(head(cs))), nth(2n, head(cs)), bm, gt)))))) {
    return head(cs);
  } else {
    return xalT15FailingEq(tail(cs), bm, gt);
  }
}

/** Type of a builtin call from the verifier's own operator tables (nil when unknown). */
// local
function xalT15BuiltinTy(hd: unknown, atys: unknown): unknown {
  const s = stringDowncase(al_str(hd));
  if (al_truthy(xalT15cBoolOpP(s))) {
    return sym("bool");
  } else if (al_truthy(xalT15cIntOpP(s))) {
    return sym("i64");
  } else if (al_truthy(xalT15cStrOpP(s))) {
    return sym("str");
  } else if ((al_truthy(xalT15cRingOpP(s)) && pairp(atys) && al_truthy(xalT15AllTy(atys, sym("i64"))))) {
    return sym("i64");
  } else if ((al_equal(s, "car") && pairp(atys))) {
    return xalT15cCarTy(head(atys));
  } else if ((al_equal(s, "cdr") && pairp(atys))) {
    return xalT15cCdrTy(head(atys));
  } else if ((al_equal(s, "cons") &&
    (xalProperListLen(atys) === 2n) &&
    (!(head(atys) === null)) &&
    (!(head(tail(atys)) === null)))) {
    if ((pairp(head(tail(atys))) &&
      al_eq(head(head(tail(atys))), sym("list")) &&
      al_equal(xalT15Tkey(head(tail(head(tail(atys))))), xalT15Tkey(head(atys))))) {
      return head(tail(atys));
    } else {
      return [sym("pair"), head(atys), head(tail(atys))];
    }
  } else if ((al_equal(s, "list") &&
    pairp(atys) &&
    (!(head(atys) === null)) &&
    al_truthy(xalT15AllTy(atys, head(atys))))) {
    return [sym("list"), head(atys)];
  } else {
    return null;
  }
}

/** True when every type of a list has the key of `ty`. */
// local
function xalT15AllTy(tys: unknown, ty: unknown): boolean {
  if ((tys === null)) {
    return true;
  } else if (((!(head(tys) === null)) && al_equal(xalT15Tkey(head(tys)), xalT15Tkey(ty)))) {
    return xalT15AllTy(tail(tys), ty);
  } else {
    return null;
  }
}

/** Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`. */
// local
function xalT15TwArgs(xs: unknown, wants: unknown, env: unknown, gt: unknown, acc: unknown, tacc: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), reverse(tacc), null];
  } else {
    const r = xalT15Tw(head(xs), env, (pairp(wants) ? head(wants) : null), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15TwArgs(tail(xs), (pairp(wants) ? tail(wants) : null), env, gt, cons(al_at(r, 1n), acc), cons(al_at(r, 2n), tacc));
    }
  }
}

/** Expected types for a call's arguments: the declared parameter types that mention no type variable. */
// local
function xalT15ClosedWants(ptys: unknown, vars: unknown, assocs: unknown): unknown {
  if ((!pairp(ptys))) {
    return null;
  } else if (((head(ptys) === null) ||
    (!(xalT15VarsIn([head(ptys)], vars, null) === null)) ||
    (!(xalT15Projs([head(ptys)], assocs, null) === null)))) {
    return cons(null, xalT15ClosedWants(tail(ptys), vars, assocs));
  } else {
    return cons(head(ptys), xalT15ClosedWants(tail(ptys), vars, assocs));
  }
}

/**
 * Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
 * and the expected type `want`) into its monomorphic instance, threading local types through binders.
 */
export function xalT15Tw(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  if (numberp(e)) {
    return xalT15Wok(e, (al_truthy(xalT15cBigintP(e)) ? sym("int") : sym("i64")));
  } else if (stringp(e)) {
    return xalT15Wok(e, sym("str"));
  } else if (al_eq(e, true)) {
    return xalT15Wok(e, sym("bool"));
  } else if (symbolp(e)) {
    return xalT15Wok(e, (
      ((!(e === null)) && env.has(e) && (!(al_eq((env.get(e) ?? null), sym("none")))))
        ? (env.get(e) ?? null)
        : null
    ));
  } else if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return xalT15Wok(e, null);
  } else if (al_eq(head(e), sym("quote"))) {
    return xalT15Wok(e, ((pairp(tail(e)) && symbolp(head(tail(e)))) ? sym("sym") : null));
  } else if ((!symbolp(head(e)))) {
    const r = xalT15TwArgs(e, null, env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok(al_at(r, 1n), null);
    }
  } else if (env.has(head(e))) {
    return xalT15TwPlain(e, env, gt);
  } else if (al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")]))) {
    return xalT15TwLet(e, env, want, gt);
  } else if (al_truthy(member(head(e), [sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
    return xalT15TwScoped(e, env, gt);
  } else if (al_eq(head(e), sym("lambda"))) {
    return xalT15TwLambda(e, env, gt);
  } else if (al_truthy(member(head(e), [sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
    return xalT15TwCtl(e, env, want, gt);
  } else if (al_eq(head(e), sym("cond"))) {
    return xalT15TwCond(e, env, want, gt);
  } else {
    return xalT15TwCall(e, env, want, gt);
  }
}

/**
 * `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
 * binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
 */
// local
function xalT15TwScoped(e: unknown, env: unknown, gt: unknown): unknown {
  if ((!(pairp(tail(e)) && pairp(tail(tail(e)))))) {
    return xalT15TwPlain(e, env, gt);
  } else {
    const bindP = member(head(e), [sym("bind"), sym("mv-let")]);
    const pr = xalT15Tw((al_truthy(bindP) ? nth(2n, e) : head(tail(e))), env, null, gt);
    if ((al_at(pr, 0n) === null)) {
      return pr;
    } else if (al_truthy(bindP)) {
      const r = xalT15TwTails(tail(tail(tail(e))), xalT15EnvNone(xalT15PatSyms(head(tail(e)), null), env), null, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT15Wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1n), al_at(r, 1n)))), null);
      }
    } else {
      const r = xalT15TwArms(tail(tail(e)), env, al_eq(head(e), sym("match")), gt, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT15Wok(cons(head(e), cons(al_at(pr, 1n), al_at(r, 1n))), null);
      }
    }
  }
}

/** Clauses of `match` / `case` for the trait walker. */
// local
function xalT15TwArms(cls: unknown, env: unknown, pat: boolean, gt: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), null, null];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return [null, "Trait error: malformed match or case clause"];
    } else {
      const r = xalT15TwTails(tail(cl), (al_truthy(pat) ? xalT15EnvNone(xalT15PatSyms(head(cl), null), env) : env), null, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT15TwArms(tail(cls), env, pat, gt, cons(cons(head(cl), al_at(r, 1n)), acc));
      }
    }
  }
}

/** A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables. */
// local
function xalT15TwPlain(e: unknown, env: unknown, gt: unknown): unknown {
  const r = xalT15TwArgs(tail(e), null, env, gt, null, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xalT15Wok(cons(head(e), al_at(r, 1n)), (env.has(head(e)) ? null : xalT15BuiltinTy(head(e), al_at(r, 2n))));
  }
}

/** Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else. */
// local
function xalT15TwCall(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  const h = stringDowncase(al_str(head(e)));
  if ((al_at(gt, 1n)).has(h)) {
    const tr = ((al_at(gt, 0n)).get(((al_at(gt, 1n)).get(h) ?? null)) ?? null);
    const mrec = xalT15FindMrec(al_at(tr, 3n), h);
    const r = xalT15TwArgs(tail(e), xalT15ClosedWants(xalT15ParamTys(al_at(mrec, 1n), null), al_at(tr, 1n), al_at(gt, 6n)), env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rr = xalT15ResMethod(tr, mrec, al_at(r, 2n), want, gt);
      if ((al_at(rr, 0n) === null)) {
        return rr;
      } else {
        return xalT15Wok(cons(al_at(rr, 1n), al_at(r, 1n)), al_at(rr, 2n));
      }
    }
  } else if ((al_at(gt, 4n)).has(h)) {
    const gr = ((al_at(gt, 4n)).get(h) ?? null);
    const r = xalT15TwArgs(tail(e), xalT15ClosedWants(xalT15ParamTys(nth(2n, al_at(gr, 4n)), null), al_at(gr, 1n), al_at(gt, 6n)), env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rr = xalT15ResGen(gr, al_at(r, 2n), want, gt);
      if ((al_at(rr, 0n) === null)) {
        return rr;
      } else {
        return xalT15Wok(cons(al_at(rr, 1n), al_at(r, 1n)), al_at(rr, 2n));
      }
    }
  } else if ((al_at(gt, 7n)).has(h)) {
    const sig = ((al_at(gt, 7n)).get(h) ?? null);
    const r = xalT15TwArgs(tail(e), xalT15ClosedWants(head(tail(sig)), head(sig), al_at(gt, 6n)), env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok(cons(head(e), al_at(r, 1n)), (
        ((!(nth(2n, sig) === null)) && (xalT15VarsIn([nth(2n, sig)], head(sig), null) === null))
          ? nth(2n, sig)
          : null
      ));
    }
  } else {
    return xalT15TwPlain(e, env, gt);
  }
}

/** Method record by name. */
// local
function xalT15FindMrec(ms: unknown, h: string): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_equal(al_at(head(ms), 0n), h)) {
    return head(ms);
  } else {
    return xalT15FindMrec(tail(ms), h);
  }
}

/** let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one. */
// local
function xalT15TwLet(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xalProperListP(head(tail(e))))))) {
    return xalT15TwPlain(e, env, gt);
  } else {
    const br = xalT15TwBinds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, gt, null);
    if ((al_at(br, 0n) === null)) {
      return br;
    } else {
      const r = xalT15TwTails(tail(tail(e)), al_at(br, 2n), want, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT15Wok(cons(head(e), cons(al_at(br, 1n), al_at(r, 1n))), al_at(r, 2n));
      }
    }
  }
}

/** Rewrite bindings; returns `(vec ok binds env need)`. */
// local
function xalT15TwBinds(bs: unknown, env: unknown, seq: boolean, outer: unknown, gt: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [true, reverse(acc), env, null];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)))) {
      return xalT15TwBinds(tail(bs), env, seq, outer, gt, cons(b, acc));
    } else {
      const typed = pairp(head(b));
      const nm = (al_truthy(typed) ? head(head(b)) : head(b));
      const ty = (al_truthy(typed) ? head(tail(head(b))) : null);
      const r = xalT15Tw(head(tail(b)), (al_truthy(seq) ? env : outer), ty, gt);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT15TwBinds(tail(bs), (
          symbolp(nm)
            ? mapPut(env, nm, (al_truthy(typed) ? ty : ((al_at(r, 2n) === null) ? sym("none") : al_at(r, 2n))))
            : env
        ), seq, outer, gt, cons([head(b), al_at(r, 1n)], acc));
      }
    }
  }
}

/** Body forms; the last (or every branch of an `if`) is a tail that inherits the expected type. */
// local
function xalT15TwTails(xs: unknown, env: unknown, want: unknown, gt: unknown, acc: unknown, ty: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), ty, null];
  } else {
    const r = xalT15Tw(head(xs), env, ((tail(xs) === null) ? want : null), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15TwTails(tail(xs), env, want, gt, cons(al_at(r, 1n), acc), al_at(r, 2n));
    }
  }
}

/** if / progn / when / unless. */
// local
function xalT15TwCtl(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  if (al_eq(head(e), sym("progn"))) {
    const r = xalT15TwTails(tail(e), env, want, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok(cons(sym("progn"), al_at(r, 1n)), al_at(r, 2n));
    }
  } else if ((!pairp(tail(e)))) {
    return xalT15Wok(e, null);
  } else {
    const c = xalT15Tw(head(tail(e)), env, null, gt);
    if ((al_at(c, 0n) === null)) {
      return c;
    } else {
      const r = xalT15TwBranches(tail(tail(e)), env, want, gt, null, null, al_eq(head(e), sym("if")));
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT15Wok(cons(head(e), cons(al_at(c, 1n), al_at(r, 1n))), al_at(r, 2n));
      }
    }
  }
}

/** Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`. */
// local
function xalT15TwBranches(xs: unknown, env: unknown, want: unknown, gt: unknown, acc: unknown, tys: unknown, all: boolean): unknown {
  if ((!pairp(xs))) {
    return [
      true,
      reverse(acc),
      ((al_truthy(all) && pairp(tys) && al_truthy(xalT15AllTy(tys, head(tys)))) ? head(tys) : (al_truthy(all) ? null : (pairp(tys) ? head(tys) : null))),
      null
    ];
  } else {
    const r = xalT15Tw(head(xs), env, ((al_truthy(all) || (tail(xs) === null)) ? want : null), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15TwBranches(tail(xs), env, want, gt, cons(al_at(r, 1n), acc), cons(al_at(r, 2n), tys), all);
    }
  }
}

/** cond. */
// local
function xalT15TwCond(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  const r = xalT15TwCls(tail(e), env, want, gt, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xalT15Wok(cons(sym("cond"), al_at(r, 1n)), null);
  }
}

/** Loop of xal-t15-tw-cond. */
// local
function xalT15TwCls(cls: unknown, env: unknown, want: unknown, gt: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), null, null];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalT15TwCls(tail(cls), env, want, gt, cons(cl, acc));
    } else {
      const r = xalT15TwArgs(cl, cons(null, xalT15LastWant(tail(cl), want)), env, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xalT15TwCls(tail(cls), env, want, gt, cons(al_at(r, 1n), acc));
      }
    }
  }
}

/** Expected types for a clause body: only its last form inherits. */
// local
function xalT15LastWant(xs: unknown, want: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((tail(xs) === null)) {
    return [want];
  } else {
    return cons(null, xalT15LastWant(tail(xs), want));
  }
}

/** Bind typed parameters to their types and shadow untyped ones. */
// local
function xalT15ParamEnv(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xalT15ParamEnv(tail(ps), mapPut(env, head(ps), sym("none")));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    return xalT15ParamEnv(tail(ps), mapPut(env, head(head(ps)), head(tail(head(ps)))));
  } else {
    return xalT15ParamEnv(tail(ps), env);
  }
}

/** lambda. */
// local
function xalT15TwLambda(e: unknown, env: unknown, gt: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xalProperListP(head(tail(e))))))) {
    return xalT15TwPlain(e, env, gt);
  } else {
    const hasRet = (
      pairp(tail(tail(e)))
        ? (al_truthy(xalArrowSymP(nth(2n, e))) ? pairp(tail(tail(tail(e)))) : null)
        : null
    );
    const head_2 = (
      al_truthy(hasRet)
        ? [sym("lambda"), head(tail(e)), nth(2n, e), nth(3n, e)]
        : [sym("lambda"), head(tail(e))]
    );
    const body = (al_truthy(hasRet) ? tail(tail(tail(tail(e)))) : tail(tail(e)));
    const r = xalT15TwTails(body, xalT15ParamEnv(head(tail(e)), env), (al_truthy(hasRet) ? nth(3n, e) : null), gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok(xalAppendFast(head_2, al_at(r, 1n)), null);
    }
  }
}

/** Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation. */
export function xalT15TwDef(d: unknown, gt: unknown): unknown {
  if ((!(al_truthy(xalProperListP(d)) &&
    (xalProperListLen(d) >= 4n) &&
    al_truthy(xalProperListP(nth(2n, d)))))) {
    return xalT15Wok(d, null);
  } else {
    const sp = xalT15SplitTail(tail(tail(tail(d))));
    const rt = ((pairp(head(sp)) && al_truthy(xalArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
    const env = xalT15ParamEnv(nth(2n, d), new Map());
    const r = xalT15TwTails(tail(sp), env, rt, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok(xalAppendFast([head(d), head(tail(d)), nth(2n, d)], xalAppendFast(head(sp), al_at(r, 1n))), null);
    }
  }
}

/** Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects. */
// local
function xalT15NormDef(d: unknown, gt: unknown): unknown {
  return xalT15MapAnnots(d, ((ty) => {
    const r = xalT15Norm(ty, gt, xalT15Budget());
    if (al_truthy(head(r))) {
      return tail(r);
    } else {
      return sym("__xal_unresolved");
    }
  }));
}

/** Finish an emitted def: normalize, reject unresolved projections, rewrite its calls. */
// local
function xalT15FinishDef(d: unknown, gt: unknown): unknown {
  const nd = xalT15NormDef(d, gt);
  if ((!(xalT15FindSym([nd], "__xal_unresolved") === null))) {
    return xalT15Wbad(("Unmodelled associated type binding: unresolved projection in " + formatSexp(head(tail(d)))), null);
  } else {
    return xalT15TwDef(nd, gt);
  }
}

/** Emit every method of one instance as a monomorphic def. */
// local
function xalT15EmitInst(inst: unknown, gt: unknown, acc: unknown): unknown {
  const tr = ((al_at(gt, 0n)).get(al_at(inst, 0n)) ?? null);
  return xalT15EmitMethods(al_at(tr, 3n), tr, inst, gt, acc);
}

/** Loop of xal-t15-emit-inst over the trait's methods (impl definitions first, then defaults). */
// local
function xalT15EmitMethods(ms: unknown, tr: unknown, inst: unknown, gt: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return [true, acc, null, null];
  } else {
    const m = head(ms);
    const own = al_map_get_or(al_at(inst, 2n), al_at(m, 0n), null);
    const bm = xalT15BindAssocs(mapKeys(al_at(tr, 2n)), inst, ((own === null) ? xalT15ZipMap(al_at(tr, 1n), al_at(inst, 1n), new Map()) : new Map()));
    const d = xalT15SubstDef(((own === null) ? al_at(m, 4n) : own), bm);
    const r = xalT15FinishDef(cons(head(d), cons(xalT15ImplName(al_at(tr, 0n), al_at(inst, 1n), al_at(m, 0n)), tail(tail(d)))), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15EmitMethods(tail(ms), tr, inst, gt, cons(al_at(r, 1n), acc));
    }
  }
}

/** Map each bare associated type name to the instance's binding. */
// local
function xalT15BindAssocs(as: unknown, inst: unknown, bm: unknown): unknown {
  if ((as === null)) {
    return bm;
  } else {
    return xalT15BindAssocs(tail(as), inst, mapPut(bm, head(as), al_map_get_or(al_at(inst, 3n), head(as), null)));
  }
}

/** Emit every instance of one constrained generic. */
// local
function xalT15EmitGen(gr: unknown, sols: unknown, gt: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return [true, acc, null, null];
  } else {
    const f = al_at(gr, 4n);
    const tuple_2 = xalT15SolTuple(head(sols), al_at(gr, 2n));
    const free = xalT15FreeVars(al_at(gr, 1n), al_at(gr, 2n));
    const nm = xalT15GenInstName(al_at(gr, 0n), tuple_2);
    const d = xalT15SubstDef(f, head(sols));
    const r = xalT15FinishDef(cons(head(d), cons(((free === null) ? nm : cons(nm, xalT15Syms(free))), tail(tail(d)))), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15EmitGen(gr, tail(sols), gt, cons(al_at(r, 1n), acc));
    }
  }
}

/** Header variables no constraint binds (they stay ordinary type parameters of every instance). */
// local
function xalT15FreeVars(vars: unknown, cvars: unknown): unknown {
  if ((vars === null)) {
    return null;
  } else if (al_truthy(member(head(vars), cvars))) {
    return xalT15FreeVars(tail(vars), cvars);
  } else {
    return cons(head(vars), xalT15FreeVars(tail(vars), cvars));
  }
}

/** True for an impl form of a Wave-T15 trait (either shape). */
// local
function xalT15T15ImplP(f: unknown, gt: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            al_truthy(xalProperListP(f))
              ? (
                (xalProperListLen(f) >= 2n)
                  ? (() => {
                    const h = (al_truthy(xalT15PimplP(f)) ? nth(2n, f) : head(tail(f)));
                    return (
                      pairp(h) &&
                      (symbolp(head(h)) && al_bool((al_at(gt, 0n)).has(stringDowncase(al_str(head(h))))))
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
 * Rewrite one program form for emission: Wave-T15 declarations vanish (their instances are emitted separately),
 * legacy `:where` headers become Wave-T9C shorthand, and every def body is rewritten.
 */
// local
function xalT15EmitForm(f: unknown, gt: unknown): unknown {
  if ((!pairp(f))) {
    return xalT15Wok([f], null);
  } else if (al_truthy(xalT15TraitP(f))) {
    return xalT15Wok(null, null);
  } else if (al_truthy(xalT15T15ImplP(f, gt))) {
    return xalT15Wok(null, null);
  } else if ((al_truthy(xalT15cDefHeadP(head(f))) &&
    pairp(tail(f)) &&
    pairp(head(tail(f))) &&
    (al_at(gt, 4n)).has(stringDowncase(al_str(head(head(tail(f)))))))) {
    return xalT15Wok(null, null);
  } else if ((al_truthy(xalT15cDefHeadP(head(f))) &&
    pairp(tail(f)) &&
    al_truthy(xalT15WhereHdrP(head(tail(f)))))) {
    const sw = xalT15SplitWhere(tail(head(tail(f))), null);
    const r = xalT15TwDef(cons(head(f), cons(xalT15ToShorthand(head(tail(f)), tail(sw)), tail(tail(f)))), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok([al_at(r, 1n)], null);
    }
  } else if (al_truthy(xalT15cDefHeadP(head(f)))) {
    const r = xalT15TwDef(f, gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok([al_at(r, 1n)], null);
    }
  } else if ((al_truthy(member(head(f), [sym("impl"), sym("trait")])) && al_truthy(xalProperListP(f)))) {
    const r = xalT15TwMembers(tail(f), gt, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15Wok([cons(head(f), al_at(r, 1n))], null);
    }
  } else {
    return xalT15Wok([f], null);
  }
}

/** Rewrite the defs among legacy impl and trait members. */
// local
function xalT15TwMembers(ms: unknown, gt: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return [true, reverse(acc), null, null];
  } else if ((pairp(head(ms)) && al_truthy(xalT15cDefHeadP(head(head(ms)))))) {
    const r = xalT15TwDef(head(ms), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15TwMembers(tail(ms), gt, cons(al_at(r, 1n), acc));
    }
  } else {
    return xalT15TwMembers(tail(ms), gt, cons(head(ms), acc));
  }
}

/** Emit a whole program for one instance universe. */
// local
function xalT15EmitAll(forms: unknown, gt: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return [true, reverse(acc), null, null];
  } else {
    const r = xalT15EmitForm(head(forms), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15EmitAll(tail(forms), gt, xalRevAppend(al_at(r, 1n), acc));
    }
  }
}

/** Emit every Wave-T15 instance method and generic instance. */
// local
function xalT15EmitGenerated(gt: unknown): unknown {
  const r = xalT15EmitInstsOf(mapKeys(al_at(gt, 2n)), gt, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xalT15EmitGensOf(mapKeys(al_at(gt, 4n)), gt, al_at(r, 1n));
  }
}

/** Instances of every trait. */
// local
function xalT15EmitInstsOf(tns: unknown, gt: unknown, acc: unknown): unknown {
  if ((tns === null)) {
    return [true, acc, null, null];
  } else {
    const r = xalT15EmitInstList(((al_at(gt, 2n)).get(head(tns)) ?? null), gt, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15EmitInstsOf(tail(tns), gt, al_at(r, 1n));
    }
  }
}

/** Instances of one trait. */
// local
function xalT15EmitInstList(is: unknown, gt: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return [true, acc, null, null];
  } else {
    const r = xalT15EmitInst(head(is), gt, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15EmitInstList(tail(is), gt, al_at(r, 1n));
    }
  }
}

/** Instances of every generic. */
// local
function xalT15EmitGensOf(gns: unknown, gt: unknown, acc: unknown): unknown {
  if ((gns === null)) {
    return [true, acc, null, null];
  } else {
    const gr = ((al_at(gt, 4n)).get(head(gns)) ?? null);
    const r = xalT15EmitGen(gr, al_at(gr, 5n), gt, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT15EmitGensOf(tail(gns), gt, al_at(r, 1n));
    }
  }
}

/** Collect every Wave-T15 trait. */
// local
function xalT15CollectTraits(forms: unknown, gt: unknown): unknown {
  if ((forms === null)) {
    return cons(true, gt);
  } else if (al_truthy(xalT15TraitP(head(forms)))) {
    return xalLetOk((g2(xalT15AddTrait(head(forms), gt)))(), xalT15CollectTraits(tail(forms), g2));
  } else {
    return xalT15CollectTraits(tail(forms), gt);
  }
}

/** Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls. */
// local
function xalT15CollectLegacy(forms: unknown, gt: unknown): unknown {
  if ((forms === null)) {
    return gt;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("impl")) &&
    al_truthy(xalProperListP(head(forms))) &&
    (xalProperListLen(head(forms)) >= 2n) &&
    (!(al_truthy(xalT15T15ImplP(head(forms), gt)))))) {
    const f = head(forms);
    const pi = xalT15PimplP(f);
    const h = (al_truthy(pi) ? nth(2n, f) : head(tail(f)));
    if ((pairp(h) && symbolp(head(h)) && pairp(tail(h)))) {
      const tn = stringDowncase(al_str(head(h)));
      const k = (
        (al_truthy(pi) && pairp(head(tail(h))))
          ? ("ctor:" + stringDowncase(al_str(head(head(tail(h))))))
          : xalT15Tkey(head(tail(h)))
      );
      return xalT15CollectLegacy(tail(forms), xalT15Gt(al_at(gt, 0n), al_at(gt, 1n), al_at(gt, 2n), al_at(gt, 3n), al_at(gt, 4n), mapPut(al_at(gt, 5n), tn, cons(k, al_map_get_or(al_at(gt, 5n), tn, null))), al_at(gt, 6n), al_at(gt, 7n)));
    } else {
      return xalT15CollectLegacy(tail(forms), gt);
    }
  } else {
    return xalT15CollectLegacy(tail(forms), gt);
  }
}

/** Collect every impl of a Wave-T15 trait. */
// local
function xalT15CollectImpls(forms: unknown, gt: unknown): unknown {
  if ((forms === null)) {
    return cons(true, gt);
  } else if (al_truthy(xalT15T15ImplP(head(forms), gt))) {
    return xalLetOk(
      (g2(
        (
          al_truthy(xalT15PimplP(head(forms)))
            ? xalT15AddPimpl(head(forms), gt)
            : xalT15AddCimpl(head(forms), gt)
        )
      ))(),
      xalT15CollectImpls(tail(forms), g2)
    );
  } else {
    return xalT15CollectImpls(tail(forms), gt);
  }
}

/** Signatures of plain (unconstrained) defs: `(tvars param-types ret)`. */
// local
function xalT15CollectPsigs(forms: unknown, gt: unknown, sigs: unknown): unknown {
  if ((forms === null)) {
    return sigs;
  } else if ((pairp(head(forms)) &&
    al_truthy(xalT15cDefHeadP(head(head(forms)))) &&
    (xalProperListLen(head(forms)) >= 4n) &&
    al_truthy(xalProperListP(nth(2n, head(forms)))) &&
    (!(al_truthy(xalT15GenP(head(tail(head(forms))), gt)))))) {
    const f = head(forms);
    const hdr = head(tail(f));
    const nm = (pairp(hdr) ? head(hdr) : hdr);
    const sp = xalT15SplitTail(tail(tail(tail(f))));
    const rt = ((pairp(head(sp)) && al_truthy(xalArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
    return xalT15CollectPsigs(tail(forms), gt, (
      symbolp(nm)
        ? mapPut(sigs, stringDowncase(al_str(nm)), [
          (pairp(hdr) ? head(xalT15PreVars(tail(hdr), null, null)) : null),
          xalT15ParamTys(nth(2n, f), null),
          rt
        ])
        : sigs
    ));
  } else {
    return xalT15CollectPsigs(tail(forms), gt, sigs);
  }
}

/** Parse every Wave-T15 constrained generic (solutions over the current instance universe). */
// local
function xalT15CollectGens(forms: unknown, gt: unknown, gens: unknown): unknown {
  if ((forms === null)) {
    return cons(true, gens);
  } else if ((pairp(head(forms)) &&
    al_truthy(xalT15cDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    pairp(head(tail(head(forms)))) &&
    al_truthy(xalT15GenP(head(tail(head(forms))), gt)) &&
    al_truthy((() => {
      const sw = xalT15SplitWhere(tail(head(tail(head(forms)))), null);
      return al_bool((!(pairp(tail(sw)) &&
        al_truthy(xalT15LegacyOnlyP(tail(sw), head(xalT15PreVars(head(sw), null, null)), gt)) &&
        al_truthy(xalT15LegacyOnlyP(tail(xalT15PreVars(head(sw), null, null)), head(xalT15PreVars(head(sw), null, null)), gt)) &&
        (xalT15Projs(tail(head(forms)), al_at(gt, 6n), null) === null))));
    })()))) {
    return xalLetOk(
      (gr(xalT15ParseGen(head(forms), gt)))(),
      xalT15CollectGens(tail(forms), gt, mapPut(gens, al_at(gr, 0n), gr))
    );
  } else {
    return xalT15CollectGens(tail(forms), gt, gens);
  }
}

/** Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls. */
// local
function xalT15Demand(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) &&
    al_truthy(xalT15cDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    symbolp(head(tail(head(forms)))) &&
    (xalProperListLen(head(forms)) >= 4n))) {
    const d = head(forms);
    const sp = xalT15SplitTail(tail(tail(tail(d))));
    const rt = ((pairp(head(sp)) && al_truthy(xalArrowSymP(head(head(sp))))) ? [head(tail(head(sp)))] : null);
    return xalT15Demand(tail(forms), xalT15Subterms(xalAppendFast(xalT15ParamTys(nth(2n, d), null), xalAppendFast(rt, xalT15BodyAnnots(tail(sp), null))), acc));
  } else {
    return xalT15Demand(tail(forms), acc);
  }
}

/** Types annotated on let binders and lambda parameters inside body forms. */
// local
function xalT15BodyAnnots(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!(pairp(head(stk)) && al_truthy(xalProperListP(head(stk)))))) {
    return xalT15BodyAnnots(tail(stk), acc);
  } else if (al_eq(head(head(stk)), sym("quote"))) {
    return xalT15BodyAnnots(tail(stk), acc);
  } else if ((al_truthy(member(head(head(stk)), [sym("let"), sym("let*")])) && pairp(tail(head(stk))))) {
    return xalT15BodyAnnots(xalAppendFast(tail(tail(head(stk))), tail(stk)), xalT15BinderTys(head(tail(head(stk))), acc));
  } else if ((al_eq(head(head(stk)), sym("lambda")) && pairp(tail(head(stk))))) {
    return xalT15BodyAnnots(xalAppendFast(tail(tail(head(stk))), tail(stk)), xalAppendFast(xalT15ParamTys(head(tail(head(stk))), null), acc));
  } else {
    return xalT15BodyAnnots(xalAppendFast(tail(head(stk)), tail(stk)), acc);
  }
}

/** Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting). */
// local
function xalT15BinderTys(bs: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return acc;
  } else if ((pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs)))))) {
    return xalT15BinderTys(tail(bs), cons(head(tail(head(head(bs)))), acc));
  } else {
    return xalT15BinderTys(tail(bs), acc);
  }
}

/** Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key. */
// local
function xalT15Subterms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((pairp(head(stk)) && al_truthy(xalProperListP(head(stk))) && symbolp(head(head(stk))))) {
    return xalT15Subterms(xalAppendFast(tail(head(stk)), tail(stk)), xalT15AddTy(head(stk), acc));
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)) && (!al_truthy(xalT15KwP(head(stk)))))) {
    return xalT15Subterms(tail(stk), xalT15AddTy(head(stk), acc));
  } else {
    return xalT15Subterms(tail(stk), acc);
  }
}

/** Add a type to a key-deduplicated list. */
// local
function xalT15AddTy(ty: unknown, acc: unknown): unknown {
  if (al_truthy(xalT15TyMember(xalT15Tkey(ty), acc))) {
    return acc;
  } else {
    return cons(ty, acc);
  }
}

/** True when a type with this key is present. */
// local
function xalT15TyMember(k: string, tys: unknown): boolean {
  if ((tys === null)) {
    return null;
  } else if (al_equal(xalT15Tkey(head(tys)), k)) {
    return true;
  } else {
    return xalT15TyMember(k, tail(tys));
  }
}

/** Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types. */
// local
function xalT15PimplCands(pats: unknown, vars: unknown, dem: unknown): unknown {
  if ((pats === null)) {
    return [null];
  } else {
    const rest = xalT15PimplCands(tail(pats), vars, dem);
    const here = xalT15PosCands(head(pats), vars, dem, null);
    return xalT15Cross(here, rest, null);
  }
}

/** Demanded types matching one pattern position. */
// local
function xalT15PosCands(p: unknown, vars: unknown, dem: unknown, acc: unknown): unknown {
  if ((dem === null)) {
    return acc;
  } else if (al_truthy(head(xalT15Match(p, head(dem), vars, new Map(), new Map())))) {
    return xalT15PosCands(p, vars, tail(dem), cons(head(dem), acc));
  } else {
    return xalT15PosCands(p, vars, tail(dem), acc);
  }
}

/** Cartesian product step, capped. */
// local
function xalT15Cross(xs: unknown, rest: unknown, acc: unknown): unknown {
  if (((xs === null) || (xalProperListLen(acc) > 256n))) {
    return acc;
  } else {
    return xalT15Cross(tail(xs), rest, xalAppendFast(xalT15ConsEach(head(xs), rest, null), acc));
  }
}

/** Prefix one element onto each tuple. */
// local
function xalT15ConsEach(x: unknown, ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xalT15ConsEach(x, tail(ts), cons(cons(x, head(ts)), acc));
  }
}

/** Add an instance unless its tuple is already present. */
// local
function xalT15AddInst(inst: unknown, gt: unknown): unknown {
  if (((inst === null) || (!(xalT15FindInst(al_at(inst, 0n), al_at(inst, 1n), gt) === null)))) {
    return gt;
  } else {
    return xalT15Gt(al_at(gt, 0n), al_at(gt, 1n), mapPut(al_at(gt, 2n), al_at(inst, 0n), xalAppendFast(al_map_get_or(al_at(gt, 2n), al_at(inst, 0n), null), [inst])), al_at(gt, 3n), al_at(gt, 4n), al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n));
  }
}

/** Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept. */
// local
function xalT15Instantiate(tns: unknown, dem: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return gt;
  } else {
    return xalT15Instantiate(tail(tns), dem, xalT15InstPimpls(((al_at(gt, 3n)).get(head(tns)) ?? null), dem, gt));
  }
}

/** Loop of xal-t15-instantiate over one trait's parameterized impls. */
// local
function xalT15InstPimpls(pis: unknown, dem: unknown, gt: unknown): unknown {
  if ((pis === null)) {
    return gt;
  } else {
    return xalT15InstPimpls(tail(pis), dem, xalT15InstTuples(al_at(head(pis), 0n), head(pis), xalT15PimplCands(al_at(head(pis), 2n), xalT15MapCar(al_at(head(pis), 1n)), dem), gt));
  }
}

/** Add the instances of one parameterized impl at candidate tuples. */
// local
function xalT15InstTuples(tn: string, pi: unknown, tuples: unknown, gt: unknown): unknown {
  if ((tuples === null)) {
    return gt;
  } else {
    return xalT15InstTuples(tn, pi, tail(tuples), xalT15AddInst(xalT15PimplTry(pi, head(tuples), gt), gt));
  }
}

/** A missing instance request served by a parameterized impl, or nil. */
// local
function xalT15ServeNeed(need: unknown, gt: unknown): unknown {
  return xalT15ServeLoop(al_map_get_or(al_at(gt, 3n), head(need), null), tail(need), gt);
}

/** Loop of xal-t15-serve-need. */
// local
function xalT15ServeLoop(pis: unknown, tuple_2: unknown, gt: unknown): unknown {
  if ((pis === null)) {
    return null;
  } else {
    const i = xalT15PimplTry(head(pis), tuple_2, gt);
    if ((i === null)) {
      return xalT15ServeLoop(tail(pis), tuple_2, gt);
    } else {
      return i;
    }
  }
}

/** Every parameterized impl has at least one checked instance (design 6.1 per-target rule). */
// local
function xalT15ChkPimplUsed(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    const bad = xalT15UnusedPimpl(((al_at(gt, 3n)).get(head(tns)) ?? null), al_map_get_or(al_at(gt, 2n), head(tns), null));
    if ((bad === null)) {
      return xalT15ChkPimplUsed(tail(tns), gt);
    } else {
      return cons(
        null,
        ("Verification target impl of " + head(tns) + " for (" + xalT15TupleText(al_at(bad, 2n)) + ") has zero checked instances")
      );
    }
  }
}

/** A trait whose default methods no instance ever instantiates is a target with zero checked instances. */
// local
function xalT15ChkDefaultUsed(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else if ((!(xalT15UnusedDefault(al_at(((al_at(gt, 0n)).get(head(tns)) ?? null), 3n), al_map_get_or(al_at(gt, 2n), head(tns), null)) === null))) {
    return cons(
      null,
      ("Verification target default method " + xalT15UnusedDefault(al_at(((al_at(gt, 0n)).get(head(tns)) ?? null), 3n), al_map_get_or(al_at(gt, 2n), head(tns), null)) + " of trait " + head(tns) + " has zero checked instances (every instance overrides it)")
    );
  } else {
    return xalT15ChkDefaultUsed(tail(tns), gt);
  }
}

/** True when some method carries a default body. */
// local
function xalT15HasDefault(ms: unknown): boolean {
  if ((ms === null)) {
    return null;
  } else if ((!(al_at(head(ms), 4n) === null))) {
    return true;
  } else {
    return xalT15HasDefault(tail(ms));
  }
}

/** First default method that no instance inherits (each instance overrides it, or there is none), or nil. */
// local
function xalT15UnusedDefault(ms: unknown, is: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (((!(al_at(head(ms), 4n) === null)) && (!(al_truthy(xalT15InheritsP(al_at(head(ms), 0n), is)))))) {
    return al_at(head(ms), 0n);
  } else {
    return xalT15UnusedDefault(tail(ms), is);
  }
}

/** True when some instance does not override method `m`. */
// local
function xalT15InheritsP(m: string, is: unknown): boolean {
  if ((is === null)) {
    return null;
  } else if ((!((al_at(head(is), 2n)).has(m)))) {
    return true;
  } else {
    return xalT15InheritsP(m, tail(is));
  }
}

/** First parameterized impl no instance came from. */
// local
function xalT15UnusedPimpl(pis: unknown, is: unknown): unknown {
  if ((pis === null)) {
    return null;
  } else if (al_truthy(xalT15SomeInstOf(head(pis), is))) {
    return xalT15UnusedPimpl(tail(pis), is);
  } else {
    return head(pis);
  }
}

/** True when some parameterized-impl instance matches this impl's patterns. */
// local
function xalT15SomeInstOf(pi: unknown, is: unknown): boolean {
  if ((is === null)) {
    return null;
  } else if ((al_eq(al_at(head(is), 4n), sym("param")) &&
    al_truthy(head(xalT15MatchList(al_at(pi, 2n), al_at(head(is), 1n), xalT15MapCar(al_at(pi, 1n)), new Map(), new Map()))))) {
    return true;
  } else {
    return xalT15SomeInstOf(pi, tail(is));
  }
}

/**
 * One emission round over the current universe; a missing instance a parameterized impl can supply triggers
 * another round (bounded).
 */
// local
function xalT15Rounds(forms: unknown, gt: unknown, n: bigint): unknown {
  return xalLetOk(
    (_o(xalT15ChkOverlap(mapKeys(al_at(gt, 0n)), gt)))(
      _i(xalT15ChkAllInsts(mapKeys(al_at(gt, 2n)), gt)),
      gens(xalT15CollectGens(forms, gt, new Map())),
      _a(((n === 0n) ? xat9AuditT15Gens(forms, gens) : cons(true, null)))
    ),
    (() => {
      const gt2 = xalT15Gt(al_at(gt, 0n), al_at(gt, 1n), al_at(gt, 2n), al_at(gt, 3n), gens, al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n));
      const r = xalT15EmitAll(forms, gt2, null);
      const g = (al_truthy(al_at(r, 0n)) ? xalT15EmitGenerated(gt2) : r);
      if ((al_truthy(al_at(r, 0n)) && al_truthy(al_at(g, 0n)))) {
        return xalLetOk(
          (_u(xalT15ChkPimplUsed(mapKeys(al_at(gt, 3n)), gt2)))(_d(xalT15ChkDefaultUsed(mapKeys(al_at(gt, 0n)), gt2))),
          cons(true, xalAppendFast(al_at(r, 1n), reverse(al_at(g, 1n))))
        );
      } else if (((!(al_at(g, 3n) === null)) && (n < 8n) && (!(xalT15ServeNeed(al_at(g, 3n), gt) === null)))) {
        return xalT15Rounds(forms, xalT15AddInst(xalT15ServeNeed(al_at(g, 3n), gt), gt), al_wrap((n + 1n)));
      } else {
        return cons(null, al_at(g, 1n));
      }
    })()
  );
}

/** Per-instance checks over every trait. */
// local
function xalT15ChkAllInsts(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (_c(xalT15ChkInsts(((al_at(gt, 2n)).get(head(tns)) ?? null), gt)))(),
      xalT15ChkAllInsts(tail(tns), gt)
    );
  }
}

/** Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`). */
export function xalT15AliasNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) && al_eq(head(head(forms)), sym("type")) && pairp(tail(head(forms))))) {
    const h = (pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms))));
    return xalT15AliasNames(tail(forms), ((symbolp(h) && (!(h === null))) ? mapPut(acc, stringDowncase(al_str(h)), true) : acc));
  } else {
    return xalT15AliasNames(tail(forms), acc);
  }
}

/** Lowercased names of every declared trait (Wave-T15 and legacy). */
export function xalT15TraitNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) && al_eq(head(head(forms)), sym("trait")) && pairp(tail(head(forms))))) {
    const h = (pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms))));
    return xalT15TraitNames(tail(forms), ((symbolp(h) && (!(h === null))) ? mapPut(acc, stringDowncase(al_str(h)), true) : acc));
  } else {
    return xalT15TraitNames(tail(forms), acc);
  }
}

/** True when a type expression mentions a type alias name. */
export function xalT15MentionsAliasP(ty: unknown, aliases: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_bool(aliases.has(stringDowncase(al_str(ty))));
  } else if (pairp(ty)) {
    return al_or(xalT15MentionsAliasP(head(ty), aliases), () => xalT15MentionsAliasP(tail(ty), aliases));
  } else {
    return null;
  }
}

/**
 * Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
 * alias could hide an overlap.
 */
export function xalT15AliasTargets(forms: unknown, aliases: unknown, tnames: unknown): unknown {
  if ((forms === null)) {
    return cons(true, null);
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("impl")) &&
    pairp(tail(head(forms))) &&
    pairp(head(tail(head(forms)))))) {
    const f = head(forms);
    const concrete = (
      symbolp(head(head(tail(f)))) &&
      al_bool(tnames.has(stringDowncase(al_str(head(head(tail(f)))))))
    );
    const app = (al_truthy(concrete) ? head(tail(f)) : (pairp(tail(tail(f))) ? nth(2n, f) : null));
    if ((pairp(app) && al_truthy(xalT15MentionsAliasP(tail(app), aliases)))) {
      return cons(
        null,
        ("Unmodelled trait: impl target " + formatSexp(app) + " names a type alias; write the aliased type (coherence is checked on spelled types)")
      );
    } else {
      return xalT15AliasTargets(tail(forms), aliases, tnames);
    }
  } else {
    return xalT15AliasTargets(tail(forms), aliases, tnames);
  }
}

/**
 * Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
 * constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
 */
export function xalT15Traits(forms: unknown): unknown {
  if ((!al_truthy(xalT15TraitsPresentP(forms)))) {
    return cons(true, forms);
  } else {
    return xalLetOk(
      (_a(xalT15AliasTargets(forms, xalT15AliasNames(forms, new Map()), xalT15TraitNames(forms, new Map()))))(g1(xalT15CollectTraits(forms, xalT15Gt(new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map())))),
      (() => {
        const g2 = xalT15CollectLegacy(forms, g1);
        return xalLetOk(
          (g3(xalT15CollectImpls(forms, g2)))(),
          (() => {
            const g4 = xalT15Gt(al_at(g3, 0n), al_at(g3, 1n), al_at(g3, 2n), al_at(g3, 3n), al_at(g3, 4n), al_at(g3, 5n), al_at(g3, 6n), xalT15CollectPsigs(forms, g3, new Map()));
            const g5 = xalT15Instantiate(mapKeys(al_at(g4, 3n)), xalT15Demand(forms, null), g4);
            return xalT15Rounds(forms, g5, 0n);
          })()
        );
      })()
    );
  }
}

/**
 * True for a generated record shape type name: `__xal_rec_` followed only by lowercase hex digits and `_`, so the
 * Lean predicate name spliced from it can never carry other Lean text.
 */
export function xalT15RecSymOkP(s: string): boolean {
  return (
    (al_len(s) > 10n)
      ? (al_truthy(stringEqAt(s, 0n, "__xal_rec_")) ? xalT15HexishP(s, 10n) : null)
      : null
  );
}

/** Loop of xal-t15-rec-sym-ok-p over the suffix bytes. */
// local
function xalT15HexishP(s: string, i: bigint): boolean {
  if ((i >= al_len(s))) {
    return true;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (
      (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
      ((al_bool((c >= 97n)) && al_bool((c <= 102n))) || al_bool((c === 95n)))
    );
  })())) {
    return xalT15HexishP(s, al_wrap((i + 1n)));
  } else {
    return null;
  }
}

/** Definition heads. */
export function xalT15cDefHeadP(hd: unknown): boolean {
  return (
    al_eq(hd, sym("def")) ||
    (al_eq(hd, sym("defun")) || (al_eq(hd, sym("def-")) || al_eq(hd, sym("defun-local"))))
  );
}

/** A name symbol (non-nil, non-t). */
// local
function xalT15cNameSymP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_bool((!(al_eq(x, true))))));
}

/** A capability annotation in a def header (`!cap` or `(!cap ...)`). */
// local
function xalT15cCapFormP(c0: unknown): boolean {
  return al_or(xalSymBangP(c0), () => (pairp(c0) ? xalSymBangP(head(c0)) : null));
}

/** An integer literal outside the signed 64-bit range (an exact BigInt). */
// local
function xalT15cBigintP(v: unknown): boolean {
  return (
    numberp(v) &&
    (al_bool((v > 9223372036854775807n)) || al_bool((v < (0n - 9223372036854775808n))))
  );
}

/** Hex digit of a nibble. */
// local
function xalT15cHex(v: unknown): unknown {
  return al_sub("0123456789abcdef", v, al_wrap((v + 1n)));
}

/** Z-encode a lowercased name component exactly as the compiler's `xa-tr-zenc` (injective, never contains `_`). */
export function xalT15cZenc(s: unknown): unknown {
  return xalT15cZencLoop(s, 0n, al_len(s), 0n, null);
}

/** Loop of xal-t15c-zenc using O(N) chunk accumulation and `bytes-concat`. */
// local
function xalT15cZencLoop(s: unknown, i: unknown, n: unknown, seg: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(((seg < n) ? cons(al_sub(s, seg, n), acc) : acc)));
    }
  } else {
    const c = al_at(s, i);
    if (((!(c === 122n)) && (((c >= 97n) && (c <= 122n)) || ((c >= 48n) && (c <= 57n))))) {
      return xalT15cZencLoop(s, al_wrap((i + 1n)), n, seg, acc);
    } else {
      const acc1 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
      const esc = ((c === 122n) ? "zz" : ("z" + xalT15cHex((c >> 4n)) + xalT15cHex((c & 15n))));
      return xalT15cZencLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(esc, acc1));
    }
  }
}

/** Head name of a type application, or "". */
// local
function xalT15cTyHead(ty: unknown): unknown {
  if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return stringDowncase(al_str(head(ty)));
  } else {
    return "";
  }
}

/** Element type `car` reads from a list, pvec or pair type. */
// local
function xalT15cCarTy(ty: unknown): unknown {
  const h = xalT15cTyHead(ty);
  const n = xalProperListLen(ty);
  if (((n === 2n) && (al_equal(h, "list") || al_equal(h, "pvec")))) {
    return nth(1n, ty);
  } else if (((n === 3n) && al_equal(h, "pair"))) {
    return nth(1n, ty);
  } else {
    return null;
  }
}

/** Type `cdr` returns from a list or pair type. */
// local
function xalT15cCdrTy(ty: unknown): unknown {
  const h = xalT15cTyHead(ty);
  const n = xalProperListLen(ty);
  if (((n === 2n) && al_equal(h, "list"))) {
    return ty;
  } else if (((n === 3n) && al_equal(h, "pair"))) {
    return nth(2n, ty);
  } else {
    return null;
  }
}

/** Builtins whose result is a boolean. */
// local
function xalT15cBoolOpP(s: unknown): boolean {
  return al_bool((!(member(
    s,
    ["not", "null", "=", "<", ">", "<=", ">=", "fx=", "fx<", "fx>", "fx<=", "fx>=", "equal", "eq"]
  ) === null)));
}

/** Total builtins whose result is an exact integer. */
// local
function xalT15cIntOpP(s: unknown): boolean {
  return al_bool((!(member(
    s,
    [
      "fx+",
      "fx-",
      "fx*",
      "fxand",
      "fxor",
      "fxxor",
      "fxshl",
      "fxshr",
      "len",
      "string-length",
      "char-code"
    ]
  ) === null)));
}

/** Builtins whose result is a string. */
// local
function xalT15cStrOpP(s: unknown): boolean {
  return al_bool((!(member(s, ["cat", "str", "string-append"]) === null)));
}

/** Ring operators (integer-typed only when every operand is). */
// local
function xalT15cRingOpP(s: unknown): boolean {
  return al_bool((!(member(s, ["+", "-", "*"]) === null)));
}

/** A trait method name may never take a builtin, special form or reserved-prefix name. */
// local
function xalT15cReservedP(nm: unknown): boolean {
  return al_or(
    xalPureBuiltinP(nm),
    () => al_or(
      xalPureSpecialP(nm),
      () => al_or(
        stringEqAt(stringDowncase(al_str(nm)), 0n, "__"),
        () => al_bool((!(member(stringDowncase(al_str(nm)), ["type", "trait", "impl", "result", "t", "nil", "_", "record"]) === null)))
      )
    )
  );
}

/** Literal record key `(quote :k)`, case-folded, or nil. */
// local
function xalT15LitKey(k: unknown): unknown {
  if ((pairp(k) &&
    al_eq(head(k), sym("quote")) &&
    pairp(tail(k)) &&
    (tail(tail(k)) === null) &&
    al_truthy(xalT15KwP(head(tail(k)))))) {
    return stringDowncase(al_str(head(tail(k))));
  } else {
    return null;
  }
}

/**
 * Lean guard predicate (an `AVal -> Bool` expression) of a canonicalized field type, or nil when the field type
 * has no runtime guard; `'bad` for a field type the record model does not cover (fail closed).
 */
export function xalT15FieldGuard(ty: unknown): unknown {
  const s = (symbolp(ty) ? stringDowncase(al_str(ty)) : "");
  if ((ty === null)) {
    return null;
  } else if ((symbolp(ty) && al_truthy(stringEqAt(s, 0n, xalT15RecPfx())))) {
    return ("aIsRec_" + al_sub(s, al_len(xalT15RecPfx()), al_len(s)));
  } else if (al_truthy(member(s, ["bool", "boolean", "any", "val"]))) {
    return null;
  } else if (al_truthy(member(s, ["i64", "fixnum"]))) {
    return "aIn61";
  } else if (al_truthy(member(s, ["int", "integer"]))) {
    return "aIsInt";
  } else if (al_truthy(member(s, ["num", "number"]))) {
    return "aIsNum";
  } else if (al_truthy(member(s, ["str", "string"]))) {
    return "aIsStr";
  } else if (al_truthy(member(s, ["sym", "symbol"]))) {
    return "aIsSym";
  } else if (al_equal(s, "map")) {
    return "aIsMap";
  } else if (al_equal(s, "list")) {
    return "aIsList";
  } else if (al_equal(s, "pair")) {
    return "aIsPair";
  } else if (al_truthy(member(s, ["vec", "vector"]))) {
    return "aIsVec";
  } else if ((pairp(ty) && al_truthy(xalT15Is(head(ty), "?")) && pairp(tail(ty)))) {
    const g = xalT15FieldGuard(head(tail(ty)));
    if (al_eq(g, sym("bad"))) {
      return sym("bad");
    } else if ((g === null)) {
      return null;
    } else {
      return ("(aIsOpt " + g + ")");
    }
  } else if ((pairp(ty) && al_truthy(xalT15Is(head(ty), "list")))) {
    return "aIsList";
  } else if ((pairp(ty) && al_truthy(xalT15Is(head(ty), "map")))) {
    return "aIsMap";
  } else if ((pairp(ty) && al_truthy(xalT15Is(head(ty), "pair")))) {
    return "aIsPair";
  } else if ((pairp(ty) && al_truthy(xalT15Is(head(ty), "vec")))) {
    return "aIsVec";
  } else {
    return sym("bad");
  }
}

/** Lean text of one key literal. */
// local
function xalT15LeanKey(k: string): string {
  return ("(AVal.sym \"" + k + "\")");
}

/** Conjuncts of a record predicate: presence and field guard per required key, guarded field per optional key. */
// local
function xalT15RecConjs(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(fs);
    const k = xalT15LeanKey(al_at(f, 0n));
    const g = xalT15FieldGuard(al_at(f, 2n));
    const read = ("(aMapGet v " + k + ")");
    if (al_eq(g, sym("bad"))) {
      return cons(
        null,
        ("Unmodelled record operation: field " + al_at(f, 0n) + " of type " + formatSexp(al_at(f, 2n)))
      );
    } else if (al_truthy(al_at(f, 1n))) {
      return xalT15RecConjs(tail(fs), cons(((g === null) ? ("aMapHasB v " + k) : ("aMapHasB v " + k + " && " + g + " " + read)), acc));
    } else {
      return xalT15RecConjs(tail(fs), ((g === null) ? acc : cons(("(!aMapHasB v " + k + " || " + g + " " + read + ")"), acc)));
    }
  }
}

/** Exactness conjunct of a closed record: the entry count equals the required count plus the present optional keys. */
// local
function xalT15RecLen(fs: unknown, nreq: bigint, opts: string): string {
  if ((fs === null)) {
    return ("decide (aMapLenN v = " + al_str(nreq) + opts + ")");
  } else if (al_truthy(al_at(head(fs), 1n))) {
    return xalT15RecLen(tail(fs), al_wrap((nreq + 1n)), opts);
  } else {
    return xalT15RecLen(tail(fs), nreq, (opts + " + (if aMapHasB v " + xalT15LeanKey(al_at(head(fs), 0n)) + " then 1 else 0)"));
  }
}

/**
 * Lean definition of one record shape's predicate (design 6.1): map, no duplicate keys, the key conjuncts, and for
 * a closed record the exact entry count.
 */
export function xalT15RecPredDef(ri: unknown): unknown {
  const cj = xalT15RecConjs(al_at(ri, 2n), null);
  if ((head(cj) === null)) {
    return cj;
  } else {
    return cons(
      true,
      ("@[simp] def aIsRec_" + al_sub((al_at(ri, 0n)), al_len(xalT15RecPfx()), al_len(al_at(ri, 0n))) + " (v : AVal) : Bool :=\n  " + xalJoin(
        xalAppendFast(
          ["aIsMap v", "aMapNoDup v"],
          xalAppendFast(tail(cj), (al_truthy(al_at(ri, 1n)) ? [xalT15RecLen(al_at(ri, 2n), 0n, "")] : null))
        ),
        " && "
      ) + "\n")
    );
  }
}

/**
 * Lean Bool of one refinement predicate over the field read `rd`: comparisons of the binder with integer
 * literals combined by and/or/not; anything else is `'bad` (fail closed).
 */
export function xalT15RefLean(p: unknown, rd: string): unknown {
  if ((pairp(p) && al_truthy(member(head(p), [sym("and"), sym("or")])) && pairp(tail(p)))) {
    return xalT15RefLeanJoin(tail(p), rd, (al_eq(head(p), sym("and")) ? " && " : " || "), null);
  } else if ((pairp(p) && al_eq(head(p), sym("not")) && pairp(tail(p)) && (tail(tail(p)) === null))) {
    const r = xalT15RefLean(head(tail(p)), rd);
    if (al_eq(r, sym("bad"))) {
      return sym("bad");
    } else {
      return ("(!" + r + ")");
    }
  } else if ((pairp(p) &&
    al_truthy(member(head(p), [sym("<"), sym("<="), sym(">"), sym(">="), sym("=")])) &&
    (xalProperListLen(p) === 3n) &&
    al_eq(head(tail(p)), sym("__xal_fld")) &&
    numberp(nth(2n, p)) &&
    (!(f64p(nth(2n, p)))))) {
    return ("(match " + rd + " with | AVal.int x => decide (x " + (al_eq(head(p), sym("=")) ? "=" : al_str(head(p))) + " " + al_str(nth(2n, p)) + ") | _ => false)");
  } else {
    return sym("bad");
  }
}

/** Join translated predicates with a Lean connective. */
// local
function xalT15RefLeanJoin(ps: unknown, rd: string, op: string, acc: unknown): unknown {
  if ((ps === null)) {
    return ("(" + xalJoin(reverse(acc), op) + ")");
  } else {
    const r = xalT15RefLean(head(ps), rd);
    if (al_eq(r, sym("bad"))) {
      return sym("bad");
    } else {
      return xalT15RefLeanJoin(tail(ps), rd, op, cons(r, acc));
    }
  }
}

/** Refinement conjuncts of a shape's fields (optional keys guarded by presence), or a diagnostic string list head. */
// local
function xalT15RefConjs(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(fs);
    const k = xalT15LeanKey(al_at(f, 0n));
    const preds = al_at(f, 5n);
    const rd = ("(aMapGet v " + k + ")");
    const r = ((preds === null) ? null : xalT18RecFieldRefLean(al_at(f, 2n), preds, rd));
    if (al_eq(r, sym("bad"))) {
      return cons(
        null,
        ("Unmodelled record operation: refinement of record field " + al_at(f, 0n) + " is outside the modelled subset")
      );
    } else if ((r === null)) {
      return xalT15RefConjs(tail(fs), acc);
    } else if (al_truthy(al_at(f, 1n))) {
      return xalT15RefConjs(tail(fs), cons(r, acc));
    } else {
      return xalT15RefConjs(tail(fs), cons(("(!aMapHasB v " + k + " || " + r + ")"), acc));
    }
  }
}

/** Translate every predicate of one field. */
// local
function xalT15RefList(ps: unknown, rd: string, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const r = xalT15RefLean(head(ps), rd);
    if (al_eq(r, sym("bad"))) {
      return sym("bad");
    } else {
      return xalT15RefList(tail(ps), rd, cons(r, acc));
    }
  }
}

/**
 * Refinement predicate of a shape with refined fields: the shape predicate plus its field refinements (the design
 * 4.7 binder contract as a Lean Bool, for proofs about record values; never used as a runtime guard). Nil text
 * when no field is refined.
 */
export function xalT15RecRefDef(ri: unknown): unknown {
  const rc = xalT15RefConjs(al_at(ri, 2n), null);
  const h = al_sub((al_at(ri, 0n)), al_len(xalT15RecPfx()), al_len(al_at(ri, 0n)));
  if ((head(rc) === null)) {
    return rc;
  } else if ((tail(rc) === null)) {
    return cons(true, "");
  } else {
    return cons(
      true,
      ("@[simp] def aIsRecRef_" + h + " (v : AVal) : Bool :=\n  aIsRec_" + h + " v && " + xalJoin(tail(rc), " && ") + "\n")
    );
  }
}

/** Predicates of every registered shape, nested shapes first. */
// local
function xalT15RecPreds(rc: unknown): unknown {
  return xalT15RecPredsLoop(mapKeys(al_at(rc, 1n)), rc, new Map(), "");
}

/** Depth-first emission of shape predicates. */
// local
function xalT15RecPredsLoop(ks: unknown, rc: unknown, done: unknown, acc: string): unknown {
  if ((ks === null)) {
    return cons(true, acc);
  } else {
    const r = xalT15RecPredOne(head(ks), rc, done, acc);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalT15RecPredsLoop(tail(ks), rc, head(tail(r)), tail(tail(r)));
    }
  }
}

/** Emit one shape's predicate after the shapes its fields name; returns `(cons ok (cons done text))`. */
// local
function xalT15RecPredOne(nm: string, rc: unknown, done: unknown, acc: string): unknown {
  if (done.has(nm)) {
    return cons(true, cons(done, acc));
  } else {
    const ri = ((al_at(rc, 1n)).get(nm) ?? null);
    const dr = xalT15RecPredDeps(al_at(ri, 2n), rc, mapPut(done, nm, true), acc);
    if ((head(dr) === null)) {
      return dr;
    } else {
      const pd = xalT15RecPredDef(ri);
      const rd = xalT15RecRefDef(ri);
      if ((head(pd) === null)) {
        return pd;
      } else if ((head(rd) === null)) {
        return rd;
      } else {
        return cons(true, cons(head(tail(dr)), (tail(tail(dr)) + tail(pd) + tail(rd))));
      }
    }
  }
}

/** Emit the shapes a field list names. */
// local
function xalT15RecPredDeps(fs: unknown, rc: unknown, done: unknown, acc: string): unknown {
  if ((fs === null)) {
    return cons(true, cons(done, acc));
  } else {
    const ty = al_at(head(fs), 2n);
    if ((symbolp(ty) && (!(ty === null)) && (al_at(rc, 1n)).has(al_str(ty)))) {
      const r = xalT15RecPredOne(al_str(ty), rc, done, acc);
      if ((head(r) === null)) {
        return r;
      } else {
        return xalT15RecPredDeps(tail(fs), rc, head(tail(r)), tail(tail(r)));
      }
    } else {
      return xalT15RecPredDeps(tail(fs), rc, done, acc);
    }
  }
}

/** Shape name a (rewritten) type denotes when it is exactly a record, following record aliases. */
export function xalT15TyRec(ty: unknown, rc: unknown): unknown {
  if ((!(symbolp(ty) && (!(ty === null))))) {
    return null;
  } else if ((al_at(rc, 1n)).has(stringDowncase(al_str(ty)))) {
    return stringDowncase(al_str(ty));
  } else if ((al_at(rc, 0n)).has(stringDowncase(al_str(ty)))) {
    return ((al_at(rc, 0n)).get(stringDowncase(al_str(ty))) ?? null);
  } else {
    return null;
  }
}

/** Field record of a shape by key. */
// local
function xalT15Lfield(ri: unknown, k: string): unknown {
  return xalT15LfieldLoop(al_at(ri, 2n), k);
}

/** Loop of xal-t15-lfield. */
// local
function xalT15LfieldLoop(fs: unknown, k: string): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(al_at(head(fs), 0n), k)) {
    return head(fs);
  } else {
    return xalT15LfieldLoop(tail(fs), k);
  }
}

/** Collect declared record field key names for O(N) comma joining. */
// local
function xalT15LkeysList(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xalT15LkeysList(tail(fs), cons(al_at(head(fs), 0n), acc));
  }
}

/** Declared keys, comma separated. */
// local
function xalT15Lkeys(fs: unknown, acc: string): string {
  const joined = stringJoin(xalT15LkeysList(fs, null), ", ");
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return (acc + ", " + joined);
  }
}

/** Check one record operation on a record-typed variable; nil when it is modelled, else the diagnostic. */
// local
function xalT15LchkOp(op: unknown, ri: unknown, rest: unknown): unknown {
  const s = stringDowncase(al_str(op));
  if (al_truthy(member(s, ["map-keys", "map-vals"]))) {
    return ("Unmodelled record operation: " + s + " of a record");
  } else if (al_truthy(member(s, ["len", "map-len"]))) {
    if (al_truthy(al_at(ri, 1n))) {
      return null;
    } else {
      return "Unmodelled record operation: len of an open record";
    }
  } else if (al_truthy(member(s, ["map-merge"]))) {
    return null;
  } else if ((!(pairp(rest) && (!(xalT15LitKey(head(rest)) === null))))) {
    return ("Unmodelled record operation: dynamic key in " + s);
  } else {
    const k = xalT15LitKey(head(rest));
    const f = xalT15Lfield(ri, k);
    if (((f === null) && al_truthy(member(s, ["put", "map-put"])))) {
      return ("Type error: record has no key " + k + " (declared keys: " + xalT15Lkeys(al_at(ri, 2n), "") + ")");
    } else if (((f === null) && (!(al_truthy(al_at(ri, 1n)))))) {
      return ("Unmodelled record operation: undeclared key " + k + " of an open record in " + s);
    } else if (((f === null) && al_truthy(member(s, ["get", "map-get", "get-or", "map-get-or"])))) {
      return ("Type error: record has no key " + k + " (declared keys: " + xalT15Lkeys(al_at(ri, 2n), "") + ")");
    } else if (((!(f === null)) && al_truthy(al_at(f, 1n)) && al_truthy(member(s, ["del", "map-del"])))) {
      return ("Type error: cannot delete required record key " + k);
    } else {
      return null;
    }
  }
}

/** Check a map literal against a record shape (design 4.3 checked literals). */
// local
function xalT15LchkLit(xs: unknown, ri: unknown, seen: ReadonlyMap<string, boolean>): unknown {
  if ((xs === null)) {
    return xalT15LchkMissing(al_at(ri, 2n), seen);
  } else if ((!(pairp(xs) && pairp(tail(xs)) && (!(xalT15LitKey(head(xs)) === null))))) {
    return "Unmodelled record operation: record literal with a dynamic key";
  } else {
    const k = xalT15LitKey(head(xs));
    if (seen.has(k)) {
      return ("Type error: duplicate record key " + k);
    } else if (((xalT15Lfield(ri, k) === null) && al_truthy(al_at(ri, 1n)))) {
      return ("Type error: closed record does not accept key " + k);
    } else {
      return xalT15LchkLit(tail(tail(xs)), ri, mapPut(seen, k, true));
    }
  }
}

/** First required key a literal omits, as a diagnostic. */
// local
function xalT15LchkMissing(fs: unknown, seen: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((al_truthy(al_at(head(fs), 1n)) && (!(seen.has(al_at(head(fs), 0n)))))) {
    return ("Type error: record is missing required key " + al_at(head(fs), 0n));
  } else {
    return xalT15LchkMissing(tail(fs), seen);
  }
}

/**
 * A value bound or returned at record type `nm`: a map literal is checked; a closure result or an untyped value
 * at a typed binder is the unguarded cast of design 4.3.
 */
// local
function xalT15LchkInto(e: unknown, nm: string, vars: unknown, rc: unknown, binder: boolean): unknown {
  if ((pairp(e) && al_eq(head(e), sym("map")))) {
    return xalT15LchkLit(tail(e), ((al_at(rc, 1n)).get(nm) ?? null), new Map());
  } else if ((pairp(e) && al_truthy(member(head(e), [sym("funcall"), sym("apply")])))) {
    return "Unmodelled record operation: record obtained from a closure result";
  } else if ((al_truthy(binder) && (!(al_equal(xalT15Lkind(e, vars, rc), nm))))) {
    return "Type error: cannot cast an untyped value into (record ...) at a let binder; pass it through a typed function parameter";
  } else {
    return null;
  }
}

/**
 * Record shape an expression statically has, or nil: a record-typed variable, `put` / `del` of a record (the shape
 * is kept), a call to a def with a declared record return, or an `if` whose branches agree.
 */
export function xalT15Lkind(e: unknown, vars: unknown, rc: unknown): unknown {
  if ((symbolp(e) && (!(e === null)))) {
    const k = al_map_get_or(vars, e, null);
    if (stringp(k)) {
      return k;
    } else {
      return null;
    }
  } else if ((!(pairp(e) && al_truthy(xalProperListP(e)) && symbolp(head(e)) && (!(head(e) === null))))) {
    return null;
  } else if (vars.has(head(e))) {
    return null;
  } else if ((al_truthy(member(head(e), [sym("put"), sym("map-put"), sym("del"), sym("map-del")])) &&
    pairp(tail(e)))) {
    return xalT15Lkind(head(tail(e)), vars, rc);
  } else if ((al_map_get_or(vars, " sigs", new Map())).has(stringDowncase(al_str(head(e))))) {
    return ((vars.get(" sigs") ?? null).get(stringDowncase(al_str(head(e)))) ?? null);
  } else if ((al_eq(head(e), sym("if")) && (xalProperListLen(e) === 4n))) {
    const a = xalT15Lkind(nth(2n, e), vars, rc);
    if ((stringp(a) && al_equal(a, xalT15Lkind(nth(3n, e), vars, rc)))) {
      return a;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Walk an expression checking every operation on a record-typed value and every typed record binder. */
export function xalT15Lchk(e: unknown, vars: unknown, rc: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return null;
  } else if (al_eq(head(e), sym("quote"))) {
    return null;
  } else if ((al_truthy(member(head(e), [sym("let"), sym("let*")])) &&
    pairp(tail(e)) &&
    al_truthy(xalProperListP(head(tail(e)))))) {
    return xalT15LchkLet(head(tail(e)), tail(tail(e)), vars, vars, rc, al_eq(head(e), sym("let*")));
  } else if ((al_eq(head(e), sym("lambda")) && pairp(tail(e)) && al_truthy(xalProperListP(head(tail(e)))))) {
    return xalT15LchkList(tail(tail(e)), xalT15LbindParams(head(tail(e)), rc, vars), rc);
  } else if ((symbolp(head(e)) &&
    (!vars.has(head(e))) &&
    pairp(tail(e)) &&
    stringp(xalT15Lkind(head(tail(e)), vars, rc)) &&
    al_truthy(member(
      head(e),
      [
        sym("get"),
        sym("map-get"),
        sym("get-or"),
        sym("map-get-or"),
        sym("has"),
        sym("map-has"),
        sym("put"),
        sym("map-put"),
        sym("del"),
        sym("map-del"),
        sym("len"),
        sym("map-len"),
        sym("map-keys"),
        sym("map-vals"),
        sym("map-merge")
      ]
    )))) {
    const bad = xalT15LchkOp(head(e), ((al_at(rc, 1n)).get(xalT15Lkind(head(tail(e)), vars, rc)) ?? null), tail(tail(e)));
    if ((bad === null)) {
      return xalT15LchkList(tail(e), vars, rc);
    } else {
      return bad;
    }
  } else {
    return xalT15LchkList(e, vars, rc);
  }
}

/** xal-t15-lchk over a list of forms. */
// local
function xalT15LchkList(xs: unknown, vars: unknown, rc: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    const r = xalT15Lchk(head(xs), vars, rc);
    if ((r === null)) {
      return xalT15LchkList(tail(xs), vars, rc);
    } else {
      return r;
    }
  }
}

/** let / let*: typed record binders are checked at their initializers, then the body under the new bindings. */
// local
function xalT15LchkLet(bs: unknown, body: unknown, vars: unknown, outer: unknown, rc: unknown, seq: boolean): unknown {
  if ((!pairp(bs))) {
    return xalT15LchkList(body, vars, rc);
  } else {
    const b = head(bs);
    const okShape = (pairp(b) && pairp(tail(b)));
    const nm = ((al_truthy(okShape) && pairp(head(b))) ? head(head(b)) : (al_truthy(okShape) ? head(b) : null));
    const want = (
      (al_truthy(okShape) && pairp(head(b)) && pairp(tail(head(b))))
        ? xalT15TyRec(head(tail(head(b))), rc)
        : null
    );
    const ienv = (al_truthy(seq) ? vars : outer);
    const r1 = (al_truthy(okShape) ? xalT15Lchk(head(tail(b)), ienv, rc) : null);
    const r2 = (((r1 === null) && stringp(want)) ? xalT15LchkInto(head(tail(b)), want, ienv, rc, true) : null);
    if ((!(r1 === null))) {
      return r1;
    } else if ((!(r2 === null))) {
      return r2;
    } else {
      return xalT15LchkLet(tail(bs), body, (symbolp(nm) ? mapPut(vars, nm, (stringp(want) ? want : sym("none"))) : vars), outer, rc, seq);
    }
  }
}

/** Bind a parameter list: record-typed parameters carry their shape (validated at the boundary). */
// local
function xalT15LbindParams(ps: unknown, rc: unknown, vars: unknown): unknown {
  if ((!pairp(ps))) {
    return vars;
  } else if (symbolp(head(ps))) {
    return xalT15LbindParams(tail(ps), rc, ((head(ps) === null) ? vars : mapPut(vars, head(ps), sym("none"))));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    const k = xalT15TyRec(head(tail(head(ps))), rc);
    return xalT15LbindParams(tail(ps), rc, mapPut(vars, head(head(ps)), (stringp(k) ? k : sym("none"))));
  } else {
    return xalT15LbindParams(tail(ps), rc, vars);
  }
}

/** True when a def's header prefix carries no non-pure capability annotation. */
// local
function xalT15LrecPureP(pre: unknown): boolean {
  const rest = ((pairp(pre) && al_truthy(xalArrowSymP(head(pre))) && pairp(tail(pre))) ? tail(tail(pre)) : pre);
  if ((rest === null)) {
    return true;
  } else {
    const cv = xalParseFnCapSpec(head(rest));
    return (al_bool((!(cv === null))) && al_eq(al_at(cv, 0n), sym("pure")));
  }
}

/** Builds implicit `(requires (__xal_t18_rec 'sname p))` clauses for refined-field record parameters. */
// local
function xalT15RefRecReqs(ps: unknown, rc: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    const sn = xalT15TyRec(head(tail(head(ps))), rc);
    if ((stringp(sn) &&
      al_truthy(xalT15RefinedFieldsP(al_at(((al_at(rc, 1n)).get(sn) ?? null), 2n), rc)))) {
      return xalT15RefRecReqs(tail(ps), rc, cons(
        [sym("requires"), [sym("__xal_t18_rec"), [sym("quote"), stringToSymbol(sn)], head(head(ps))]],
        acc
      ));
    } else {
      return xalT15RefRecReqs(tail(ps), rc, acc);
    }
  } else {
    return xalT15RefRecReqs(tail(ps), rc, acc);
  }
}

/** True when a refined-field record shape appears anywhere inside `ty`. */
// local
function xalT15ContainsRefRecP(ty: unknown, rc: unknown): boolean {
  if (symbolp(ty)) {
    const sn = xalT15TyRec(ty, rc);
    return (stringp(sn) ? xalT15RefinedFieldsP(al_at(((al_at(rc, 1n)).get(sn) ?? null), 2n), rc) : null);
  } else if (pairp(ty)) {
    return al_or(xalT15ContainsRefRecP(head(ty), rc), () => xalT15ContainsRefRecP(tail(ty), rc));
  } else {
    return null;
  }
}

/** Returns an error if a refined-field record appears nested inside a compound param or return type. */
// local
function xalT15NestedRefRecErr(ps: unknown, rt: unknown, rc: unknown): unknown {
  if ((pairp(rt) && al_truthy(xalT15ContainsRefRecP(rt, rc)))) {
    return ("Unmodelled record operation: refined record nested inside compound type " + formatSexp(rt));
  } else if ((!pairp(ps))) {
    return null;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    pairp(head(tail(head(ps)))) &&
    al_truthy(xalT15ContainsRefRecP(head(tail(head(ps))), rc)))) {
    return ("Unmodelled record operation: refined record nested inside compound type " + formatSexp(head(tail(head(ps)))));
  } else {
    return xalT15NestedRefRecErr(tail(ps), null, rc);
  }
}

/** Check one def's record operations and attach refined-record boundary contracts for Wave-T18D. */
// local
function xalT15LrecDef(f: unknown, rc: unknown, sigs: unknown): unknown {
  if ((!(al_truthy(xalProperListP(f)) &&
    (xalProperListLen(f) >= 4n) &&
    al_truthy(xalProperListP(nth(2n, f)))))) {
    return cons(true, f);
  } else {
    const ps = nth(2n, f);
    const sp = xalT15SplitTail(tail(tail(tail(f))));
    const rt = ((pairp(head(sp)) && al_truthy(xalArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
    const rk = xalT15TyRec(rt, rc);
    const nerr = xalT15NestedRefRecErr(ps, rt, rc);
    const vars = xalT15LbindParams(ps, rc, mapPut(new Map(), " sigs", sigs));
    const bad = ((nerr === null) ? xalT15LchkList(tail(sp), vars, rc) : nerr);
    const tail_2 = xalT15LastForm(tail(sp));
    const bad2 = (((bad === null) && stringp(rk)) ? xalT15LchkInto(tail_2, rk, vars, rc, null) : bad);
    if ((!(bad2 === null))) {
      return cons(null, bad2);
    } else {
      const reqs = (al_truthy(xalT15LrecPureP(head(sp))) ? xalT15RefRecReqs(ps, rc, null) : null);
      const ens = (
        (stringp(rk) &&
          al_truthy(xalT15RefinedFieldsP(al_at(((al_at(rc, 1n)).get(rk) ?? null), 2n), rc)))
          ? [[sym("ensures"), [sym("__xal_t18_rec"), [sym("quote"), stringToSymbol(rk)], sym("result")]]]
          : null
      );
      const cforms = xalAppendFast(reqs, ens);
      if ((cforms === null)) {
        return cons(true, f);
      } else {
        return cons(
          true,
          xalAppendFast(
            [head(f), head(tail(f)), ps],
            xalAppendFast(head(sp), xalAppendFast(cforms, tail(sp)))
          )
        );
      }
    }
  }
}

/** Record return shapes of every def (impl and trait members included), by lowercased name. */
// local
function xalT15Lsigs(forms: unknown, rc: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    return xalT15Lsigs(tail(forms), rc, ((pairp(f) && al_truthy(xalT15cDefHeadP(head(f)))) ? xalT15LsigOne(f, rc, acc) : ((pairp(f) &&
      al_truthy(member(head(f), [sym("impl"), sym("trait")])) &&
      al_truthy(xalProperListP(f))) ? xalT15Lsigs(tail(f), rc, acc) : acc)));
  }
}

/** Record one def's return shape. */
// local
function xalT15LsigOne(f: unknown, rc: unknown, acc: unknown): unknown {
  if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 4n)))) {
    return acc;
  } else {
    const sp = xalT15SplitTail(tail(tail(tail(f))));
    const rt = ((pairp(head(sp)) && al_truthy(xalArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
    const rk = xalT15TyRec(rt, rc);
    const nm = (pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)));
    if ((stringp(rk) && symbolp(nm) && (!(nm === null)))) {
      return mapPut(acc, stringDowncase(al_str(nm)), rk);
    } else {
      return acc;
    }
  }
}

/** Last form of a list. */
// local
function xalT15LastForm(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xalT15LastForm(tail(xs));
  }
}

/** Check and annotate every def, impl member and trait default method. */
// local
function xalT15LrecForms(forms: unknown, rc: unknown, sigs: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xalT15cDefHeadP(head(f))))) {
      return xalLetOk((nf(xalT15LrecDef(f, rc, sigs)))(), xalT15LrecForms(tail(forms), rc, sigs, cons(nf, acc)));
    } else if ((pairp(f) &&
      al_truthy(member(head(f), [sym("impl"), sym("trait")])) &&
      al_truthy(xalProperListP(f)))) {
      return xalLetOk(
        (ms(xalT15LrecMembers(tail(f), rc, sigs, null)))(),
        xalT15LrecForms(tail(forms), rc, sigs, cons(cons(head(f), ms), acc))
      );
    } else if ((pairp(f) &&
      al_truthy(member(head(f), [sym("struct"), sym("data"), sym("defstruct")])) &&
      al_truthy(xalProperListP(f)) &&
      al_truthy(xalT15ContainsRefRecP(tail(tail(f)), rc)))) {
      return cons(
        null,
        ("Unmodelled record operation: refined record inside " + al_str(head(f)) + " declaration")
      );
    } else {
      return xalT15LrecForms(tail(forms), rc, sigs, cons(f, acc));
    }
  }
}

/** Defs among impl or trait members. */
// local
function xalT15LrecMembers(ms: unknown, rc: unknown, sigs: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return cons(true, reverse(acc));
  } else if ((pairp(head(ms)) && al_truthy(xalT15cDefHeadP(head(head(ms)))))) {
    return xalLetOk(
      (nf(xalT15LrecDef(head(ms), rc, sigs)))(),
      xalT15LrecMembers(tail(ms), rc, sigs, cons(nf, acc))
    );
  } else {
    return xalT15LrecMembers(tail(ms), rc, sigs, cons(head(ms), acc));
  }
}

/** Program-level presence test (quoted data excluded). */
// local
function xalT15LrecPresentP(forms: unknown): boolean {
  return xalT15FindRecForm(xalT15Lstrip(forms));
}

/** A program with quoted data removed. */
// local
function xalT15Lstrip(e: unknown): unknown {
  if ((!pairp(e))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return null;
  } else {
    return cons(xalT15Lstrip(head(e)), xalT15Lstrip(tail(e)));
  }
}

/** True when the program defines a function named `record`. */
// local
function xalT15LdefinesRecordP(forms: unknown): boolean {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_truthy(xalT15cDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    al_truthy(xalT15Is((pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms)))), "record")))) {
    return true;
  } else {
    return xalT15LdefinesRecordP(tail(forms));
  }
}

/**
 * Wave-T15 record pass for alien-lean: canonical shapes, `__xal_rec_<h>` boundary types guarded by the emitted
 * `aIsRec_<h>` predicates, checked record operations and refinement contracts. Returns `(cons t (vec forms
 * lean-text rec-reg))`.
 */
export function xalT15Records(forms: unknown): unknown {
  if ((!al_truthy(xalT15LrecPresentP(forms)))) {
    return cons(true, [forms, "", new Map()]);
  } else if (al_truthy(xalT15LdefinesRecordP(forms))) {
    return cons(null, "Unmodelled record operation: a function named record shadows the record type head");
  } else if ((!(xalT15FindSym([forms], "__xal_rec_") === null))) {
    return cons(
      null,
      ("Reserved extractor name is not allowed in source: " + al_str(xalT15FindSym([forms], "__xal_rec_")))
    );
  } else if ((!(xalT15GenericRecAlias(forms) === null))) {
    return cons(
      null,
      ("Unmodelled record operation: generic record alias " + al_str(xalT15GenericRecAlias(forms)))
    );
  } else {
    const aliases = xalT15CollectAliases(forms, new Map());
    const ra = xalT15RegAliases(mapKeys(aliases), xalT15Rctx(new Map(), new Map(), new Map(), new Map(), aliases, null));
    if ((al_at(ra, 0n) === null)) {
      return cons(null, al_at(ra, 1n));
    } else {
      const tr = xalT15RwTypes(forms, al_at(ra, 2n));
      if ((al_at(tr, 0n) === null)) {
        return cons(null, al_at(tr, 1n));
      } else {
        return xalLetOk(
          (nf(xalT15LrecForms(al_at(tr, 1n), al_at(tr, 2n), xalT15Lsigs(al_at(tr, 1n), al_at(tr, 2n), new Map()), null)))(txt(xalT15RecPreds(al_at(tr, 2n)))),
          cons(true, [nf, txt, al_at(al_at(tr, 2n), 1n)])
        );
      }
    }
  }
}

/**
 * Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
 * for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
 */
export function xalT15RecImplErr(forms: unknown): unknown {
  if ((!pairp(forms))) {
    return null;
  } else if ((pairp(head(forms)) && al_eq(head(head(forms)), sym("impl")) && pairp(tail(head(forms))))) {
    const f = head(forms);
    const hdr = (al_truthy(xalT15PimplP(f)) ? nth(2n, f) : head(tail(f)));
    if ((pairp(hdr) && al_truthy(xalT15RecTargetP(tail(hdr))))) {
      return "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
    } else {
      return xalT15RecImplErr(tail(forms));
    }
  } else {
    return xalT15RecImplErr(tail(forms));
  }
}

/** True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form. */
// local
function xalT15RecTargetP(ts: unknown): boolean {
  if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xalT15RecFormP(head(ts)))) {
    return true;
  } else {
    return xalT15RecTargetP(tail(ts));
  }
}

/**
 * Wave-T15 desugar for alien-lean, run before the Wave-T9C pass: reserved-name checks, traits, then records.
 * Returns `(cons t (cons forms record-predicate-lean-text))`.
 */
export function xalT15Desugar(forms: unknown): unknown {
  const sp = xalT15SpaceDecls(forms);
  const rs = xalT15FindSym([forms], "__xt15_");
  const rr = xalT15FindSym([forms], "__xal_rec");
  if ((!(sp === null))) {
    return xalT15SpaceErr(sp);
  } else if ((!(rs === null))) {
    return cons(null, ("Trait error: symbol " + al_str(rs) + " uses the reserved __xt15_ namespace"));
  } else if ((!(rr === null))) {
    return cons(null, ("Reserved extractor name is not allowed in source: " + al_str(rr)));
  } else if ((!(xalT15RecImplErr(forms) === null))) {
    return cons(null, xalT15RecImplErr(forms));
  } else {
    return xalLetOk(tf(xalT15Traits(forms))(), xalT15Records(tf));
  }
}

