// [Alien pure view (ts) | 332 fns, 0 structs | 0 effectful]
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
function xanT15Is(x: unknown, name: string): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), name)));
}

/** Keyword symbol (`:host`, `:where`, `:type`, `:opt`). */
export function xanT15KwP(x: unknown): boolean {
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
export function xanT15SpaceSymP(x: unknown): boolean {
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
function xanT15SpaceErr(x: unknown): unknown {
  return cons(
    null,
    ("Type error: type name |" + al_str(x) + "| is reserved: names may not start with a space")
  );
}

/** Prefix of every synthesized record struct; user source may never spell it. */
export function xanT15RecPfx(): unknown {
  return "__xan_rec_";
}

/** Hex digit of a nibble. */
// local
function xanT15Hexd(v: bigint): string {
  return al_sub("0123456789abcdef", v, al_wrap((v + 1n)));
}

/** FNV-1a-32 of a string, over its bytes. */
// local
function xanT15FnvLoop(s: string, i: bigint, h: bigint): bigint {
  if ((i >= al_len(s))) {
    return h;
  } else {
    return xanT15FnvLoop(s, al_wrap((i + 1n)), (al_wrap(((h ^ al_at(s, i)) * 16777619n)) & 4294967295n));
  }
}

/** Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name). */
export function xanT15Fnv32Hex(s: string): string {
  return xanT15Hex8(xanT15FnvLoop(s, 0n, 2166136261n), 7n, "");
}

/** Format the low 32 bits of `h` as eight hex digits. */
// local
function xanT15Hex8(h: bigint, i: bigint, acc: string): string {
  if ((i < 0n)) {
    return acc;
  } else {
    return xanT15Hex8((h >> 4n), al_wrap((i - 1n)), (xanT15Hexd((h & 15n)) + acc));
  }
}

/** Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped. */
// local
function xanT15FindSym(stk: unknown, needle: string): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xanT15FindSym(tail(stk), needle);
    } else {
      return xanT15FindSym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle);
    }
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(xanStrContainsP(stringDowncase(al_str(head(stk))), needle)))) {
    return head(stk);
  } else {
    return xanT15FindSym(tail(stk), needle);
  }
}

/** Recognize a `(record ...)` / `(!record ...)` type form. */
export function xanT15RecFormP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xanProperListP(x))
          ? al_or(xanT15Is(head(x), "record"), () => xanT15Is(head(x), "!record"))
          : null
      )
      : null
  );
}

/** Most record types one annotation may nest (design 4.1). */
// local
function xanT15RecDepthCap(): unknown {
  return 16n;
}

/**
 * Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
 * `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
 * `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
 */
// local
function xanT15Rctx(ralias: unknown, reg: unknown, canon: unknown, refs: unknown, aliases: unknown, defs: unknown): unknown {
  return [ralias, reg, canon, refs, aliases, defs];
}

/** Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key. */
// local
function xanT15Rinfo(sname: unknown, closed: unknown, fields: unknown): unknown {
  return [sname, closed, fields];
}

/** Value-field name of record field `idx`. */
// local
function xanT15Kfield(idx: bigint): string {
  return ("k" + al_str(idx));
}

/** Presence-flag field name of optional record field `idx`. */
// local
function xanT15Hfield(idx: bigint): string {
  return ("h" + al_str(idx));
}

/** Accessor or updater symbol of a synthesized record struct. */
export function xanT15RecOp(sname: string, op: string): unknown {
  return stringToSymbol((stringDowncase(sname) + "-" + op));
}

/** Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`. */
// local
function xanT15RefineShape(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_truthy(xanProperListP(ty)) &&
    (xanProperListLen(ty) >= 3n) &&
    symbolp(head(ty)) &&
    al_truthy(xanNameSymP(head(tail(ty)))) &&
    (!al_truthy(xanT15KwP(head(tail(ty))))) &&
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
function xanT15FieldRefine(ty: unknown, refs: unknown, aliases: unknown, depth: bigint): unknown {
  if ((depth > 32n)) {
    return null;
  } else if ((symbolp(ty) && (!(ty === null)) && aliases.has(stringDowncase(al_str(ty))))) {
    const r = xanT18RecFollowRefine(ty, aliases, 0n);
    if ((r === null)) {
      return null;
    } else {
      return xanT15RefineMerge(r, refs, aliases, depth);
    }
  } else {
    const r = xanT15RefineShape(ty);
    if ((r === null)) {
      return null;
    } else {
      return xanT15RefineMerge(r, refs, aliases, depth);
    }
  }
}

/** Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours. */
// local
function xanT15RefineMerge(r: unknown, refs: unknown, aliases: unknown, depth: bigint): unknown {
  const inner = xanT15FieldRefine(head(r), refs, aliases, al_wrap((depth + 1n)));
  if ((inner === null)) {
    return r;
  } else {
    return [
      head(inner),
      head(tail(r)),
      xanAppendFast(xanT15SubstSymList(nth(2n, inner), head(tail(inner)), head(tail(r))), nth(2n, r))
    ];
  }
}

/** Substitute a symbol by a term in every form of a list (quoted data untouched). */
export function xanT15SubstSymList(xs: unknown, from: unknown, to_2: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xanT15SubstSym(head(xs), from, to_2), xanT15SubstSymList(tail(xs), from, to_2));
  }
}

/** Substitute a symbol by a term in one form, leaving quoted data and shadowed `let`/`let*` scopes untouched. */
export function xanT15SubstSym(e: unknown, from: unknown, to_2: unknown): unknown {
  return xanT12SubstPred(e, from, to_2);
}

/**
 * True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
 * symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
 */
// local
function xanT15NestedRecP(ty: unknown, rc: unknown, top: boolean, depth: bigint): boolean {
  if ((depth > 64n)) {
    return true;
  } else if (al_truthy(xanT15RecFormP(ty))) {
    return al_bool((!al_truthy(top)));
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const s = stringDowncase(al_str(ty));
    return (
      ((!al_truthy(top)) && (al_at(rc, 0n)).has(s))
        ? true
        : ((!al_truthy(top)) ? stringEqAt(s, 0n, xanT15RecPfx()) : null)
    );
  } else if ((pairp(ty) && al_eq(head(ty), sym("quote")))) {
    return null;
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)))) {
    return xanT15NestedRecListP(tail(ty), rc, depth);
  } else {
    return null;
  }
}

/** xan-t15-nested-rec-p over the arguments of a container type. */
// local
function xanT15NestedRecListP(xs: unknown, rc: unknown, depth: bigint): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xanT15NestedRecP(head(xs), rc, null, al_wrap((depth + 1n))))) {
    return true;
  } else {
    return xanT15NestedRecListP(tail(xs), rc, depth);
  }
}

/**
 * Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
 * are beyond the direct-field boundary of design 4.7 and fail closed.
 */
// local
function xanT15NestedT12P(ty: unknown, aliases: unknown, top: boolean, depth: bigint): boolean {
  if ((depth > 64n)) {
    return true;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    return (al_bool((!al_truthy(top))) && al_bool((!(xanT18RecFollowRefine(ty, aliases, 0n) === null))));
  } else if ((!(pairp(ty) && al_truthy(xanProperListP(ty))))) {
    return null;
  } else if (al_eq(head(ty), sym("quote"))) {
    return al_bool((!al_truthy(top)));
  } else if (((!al_truthy(top)) && (!(xanT15RefineShape(ty) === null)))) {
    return true;
  } else if ((al_truthy(xanT15Is(head(ty), "vec")) && (xanProperListLen(ty) === 3n) && symbolp(nth(2n, ty)))) {
    return true;
  } else if (al_truthy(xanT15Is(head(ty), "or"))) {
    return xanT15NestedT12ListP(tail(ty), aliases, top, depth);
  } else {
    return xanT15NestedT12ListP(tail(ty), aliases, null, depth);
  }
}

/** xan-t15-nested-t12-p over a list of type arguments. */
// local
function xanT15NestedT12ListP(xs: unknown, aliases: unknown, top: boolean, depth: bigint): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xanT15NestedT12P(head(xs), aliases, top, al_wrap((depth + 1n))))) {
    return true;
  } else {
    return xanT15NestedT12ListP(tail(xs), aliases, top, depth);
  }
}

/** Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error. */
// local
function xanT15ParseFields(fs: unknown, seen: ReadonlyMap<string, boolean>, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(true, cons(true, reverse(acc)));
  } else if (al_truthy(xanT15Is(head(fs), "&open"))) {
    if ((tail(fs) === null)) {
      return cons(true, cons(null, reverse(acc)));
    } else if ((pairp(tail(fs)) &&
      (tail(tail(fs)) === null) &&
      symbolp(head(tail(fs))) &&
      (!al_truthy(xanT15KwP(head(tail(fs))))))) {
      return cons(null, ("Unmodelled record operation: row variable " + al_str(head(tail(fs)))));
    } else {
      return cons(null, "Type error: &open must end a record type");
    }
  } else {
    const f = head(fs);
    if ((!(pairp(f) && al_truthy(xanProperListP(f))))) {
      return cons(
        null,
        ("Type error: malformed record field " + formatSexp(f) + ", expected (:key T) or (:key :opt T)")
      );
    } else if ((!al_truthy(xanT15KwP(head(f))))) {
      return cons(null, ("Type error: record key must be a keyword symbol, got " + formatSexp(head(f))));
    } else if ((!(((xanProperListLen(f) === 2n) && (!al_truthy(xanT15KwP(head(tail(f)))))) ||
      ((xanProperListLen(f) === 3n) &&
        al_truthy(xanT15Is(head(tail(f)), ":opt")) &&
        (!(al_truthy(xanT15KwP(nth(2n, f))))))))) {
      return cons(
        null,
        ("Type error: malformed record field " + formatSexp(f) + ", expected (:key T) or (:key :opt T)")
      );
    } else if (seen.has(stringDowncase(al_str(head(f))))) {
      return cons(null, ("Type error: duplicate record key " + stringDowncase(al_str(head(f)))));
    } else {
      return xanT15ParseFields(tail(fs), mapPut(seen, stringDowncase(al_str(head(f))), true), cons(
        [
          stringDowncase(al_str(head(f))),
          al_bool((xanProperListLen(f) === 2n)),
          ((xanProperListLen(f) === 2n) ? head(tail(f)) : nth(2n, f))
        ],
        acc
      ));
    }
  }
}

/** Insert one parsed field into a key-sorted list. */
// local
function xanT15InsField(f: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return [f];
  } else if (al_truthy(xanT15StrLt(al_at(f, 0n), al_at(head(xs), 0n), 0n))) {
    return cons(f, xs);
  } else {
    return cons(head(xs), xanT15InsField(f, tail(xs)));
  }
}

/** Bytewise string order (shorter prefix first), the canonical key order. */
export function xanT15StrLt(a: string, b: string, i: bigint): boolean {
  if ((i >= al_len(b))) {
    return null;
  } else if ((i >= al_len(a))) {
    return true;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xanT15StrLt(a, b, al_wrap((i + 1n)));
  }
}

/** Sort parsed fields by key. */
// local
function xanT15SortFields(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xanT15SortFields(tail(xs), xanT15InsField(head(xs), acc));
  }
}

/** True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil. */
// local
function xanT15NullableP(ty: unknown): boolean {
  return (
    (ty === null)
      ? true
      : al_or(
        xanT15Is(ty, "any"),
        () => al_or(
          xanT15Is(ty, "nil"),
          () => (
            pairp(ty)
              ? al_or(
                xanT15Is(head(ty), "?"),
                () => (al_truthy(xanT15Is(head(ty), "or")) ? al_bool((!(member(null, tail(ty)) === null))) : null)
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
export function xanT15CanonRec(r: unknown, rc: unknown, depth: bigint): unknown {
  if ((depth > xanT15RecDepthCap())) {
    return [null, "Type error: record type nests deeper than 16 levels", rc];
  } else {
    const pf = xanT15ParseFields(tail(r), new Map(), null);
    if ((head(pf) === null)) {
      return [null, tail(pf), rc];
    } else {
      const fr = xanT15CanonFields(xanT15SortFields(tail(tail(pf)), null), rc, depth, 0n, null);
      if ((al_at(fr, 0n) === null)) {
        return fr;
      } else {
        return xanT15Register(head(tail(pf)), al_at(fr, 1n), al_at(fr, 2n));
      }
    }
  }
}

/** True when a canonical field type names a registered record shape any of whose fields (recursively) is refined. */
export function xanT15RefinedRecP(ty: unknown, rc: unknown): boolean {
  const ri = (
    (symbolp(ty) && (!(ty === null)))
      ? al_map_get_or(al_at(rc, 1n), stringDowncase(al_str(ty)), null)
      : null
  );
  return ((!(ri === null)) ? xanT15RefinedFieldsP(al_at(ri, 2n), rc) : null);
}

/** True when some field carries refinement predicates or is itself a refined nested record. */
// local
function xanT15RefinedFieldsP(fs: unknown, rc: unknown): boolean {
  if ((fs === null)) {
    return null;
  } else if ((!(al_at(head(fs), 5n) === null))) {
    return true;
  } else if (al_truthy(xanT15RefinedRecP(al_at(head(fs), 2n), rc))) {
    return true;
  } else {
    return xanT15RefinedFieldsP(tail(fs), rc);
  }
}

/**
 * Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
 * their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
 */
// local
function xanT15CanonFields(fs: unknown, rc: unknown, depth: bigint, idx: bigint, acc: unknown): unknown {
  if ((fs === null)) {
    return [true, reverse(acc), rc];
  } else {
    const f = head(fs);
    const raw = al_at(f, 2n);
    const aliases = al_at(rc, 4n);
    const rr = xanT15CanonFtype(raw, rc, depth);
    if ((al_at(rr, 0n) === null)) {
      return rr;
    } else if (al_truthy(xanT15NestedRecP(al_at(rr, 1n), al_at(rr, 2n), true, 0n))) {
      return [
        null,
        ("Unmodelled record operation: record nested inside a container in field " + al_at(f, 0n)),
        rc
      ];
    } else if (al_truthy(xanT15NestedT12P(raw, aliases, true, 0n))) {
      return [
        null,
        ("Unmodelled record operation: Wave-T12 type nested inside record field " + al_at(f, 0n)),
        rc
      ];
    } else if (al_truthy(xanT15RefinedRecP(al_at(rr, 1n), al_at(rr, 2n)))) {
      return [
        null,
        ("Unmodelled record operation: record with refined fields nested in record field " + al_at(f, 0n)),
        rc
      ];
    } else {
      const ref = xanT15FieldRefine(raw, al_at(rc, 3n), aliases, 0n);
      const ty = ((ref === null) ? al_at(rr, 1n) : head(ref));
      const preds = ((ref === null) ? null : xanT15SubstSymList(nth(2n, ref), head(tail(ref)), sym("__xan_fld")));
      return xanT15CanonFields(tail(fs), al_at(rr, 2n), depth, al_wrap((idx + 1n)), cons([al_at(f, 0n), al_at(f, 1n), ty, idx, xanT15NullableP(ty), preds], acc));
    }
  }
}

/** Canonicalize one field type: a direct record form or record alias becomes its struct name. */
// local
function xanT15CanonFtype(raw: unknown, rc: unknown, depth: bigint): unknown {
  if (al_truthy(xanT15RecFormP(raw))) {
    return xanT15CanonRec(raw, rc, al_wrap((depth + 1n)));
  } else if ((symbolp(raw) && (!(raw === null)) && (al_at(rc, 0n)).has(stringDowncase(al_str(raw))))) {
    return [true, stringToSymbol(((al_at(rc, 0n)).get(stringDowncase(al_str(raw))) ?? null)), rc];
  } else if ((pairp(raw) && al_truthy(xanProperListP(raw)) && al_truthy(xanT15FindRecForm([raw])))) {
    return [null, "Unmodelled record operation: record nested inside a container", rc];
  } else {
    return [true, raw, rc];
  }
}

/** True when a record form occurs anywhere inside a type. */
// local
function xanT15FindRecForm(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else if (al_truthy(xanT15RecFormP(head(stk)))) {
    return true;
  } else if (pairp(head(stk))) {
    return xanT15FindRecForm(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else {
    return xanT15FindRecForm(tail(stk));
  }
}

/** Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included). */
// local
function xanT15CanonText(closed: boolean, fs: unknown): string {
  return formatSexp(cons(sym("record"), xanT15CanonTextFields(fs, (al_truthy(closed) ? null : [sym("&open")]))));
}

/** Field part of xan-t15-canon-text. */
// local
function xanT15CanonTextFields(fs: unknown, tail_2: unknown): unknown {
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
      xanT15CanonTextFields(tail(fs), tail_2)
    );
  }
}

/** Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions). */
// local
function xanT15Register(closed: boolean, fs: unknown, rc: unknown): unknown {
  const txt = xanT15CanonText(closed, fs);
  if ((al_at(rc, 2n)).has(txt)) {
    return [true, ((al_at(rc, 2n)).get(txt) ?? null), rc];
  } else {
    const nm = xanT15FreshName((xanT15RecPfx() + xanT15Fnv32Hex(txt)), al_at(rc, 1n), 1n);
    return [
      true,
      nm,
      xanT15Rctx(al_at(rc, 0n), mapPut(al_at(rc, 1n), nm, xanT15Rinfo(nm, closed, fs)), mapPut(al_at(rc, 2n), txt, nm), al_at(rc, 3n), al_at(rc, 4n), al_at(rc, 5n))
    ];
  }
}

/** First free struct name for a hash (the base, then `_2`, `_3`, ...). */
// local
function xanT15FreshName(base: string, reg: unknown, n: bigint): string {
  const nm = ((n === 1n) ? base : (base + "_" + al_str(n)));
  if (reg.has(nm)) {
    return xanT15FreshName(base, reg, al_wrap((n + 1n)));
  } else {
    return nm;
  }
}

/** Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases). */
// local
function xanT15CollectAliases(forms: unknown, aliases: unknown): unknown {
  if ((forms === null)) {
    return aliases;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("type")) &&
    al_truthy(xanProperListP(head(forms))) &&
    (xanProperListLen(head(forms)) === 3n) &&
    symbolp(head(tail(head(forms)))))) {
    return xanT15CollectAliases(tail(forms), mapPut(aliases, stringDowncase(al_str(head(tail(head(forms))))), nth(2n, head(forms))));
  } else {
    return xanT15CollectAliases(tail(forms), aliases);
  }
}

/** Register every record alias, following alias-of-alias chains; generic record aliases fail closed. */
// local
function xanT15RegAliases(ks: unknown, rc: unknown): unknown {
  if ((ks === null)) {
    return [true, null, rc];
  } else {
    const r = xanT15AliasRec(head(ks), rc, 0n);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15RegAliases(tail(ks), al_at(r, 2n));
    }
  }
}

/** Resolve one alias: when it reaches a record, register the shape and map the alias to the struct. */
// local
function xanT15AliasRec(k: string, rc: unknown, depth: bigint): unknown {
  const body = ((al_at(rc, 4n)).get(k) ?? null);
  if ((depth > 32n)) {
    return [true, null, rc];
  } else if ((al_at(rc, 0n)).has(k)) {
    return [true, ((al_at(rc, 0n)).get(k) ?? null), rc];
  } else if (al_truthy(xanT15RecFormP(body))) {
    const r = xanT15CanonRec(body, rc, 0n);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rc2 = al_at(r, 2n);
      return [
        true,
        al_at(r, 1n),
        xanT15Rctx(mapPut(al_at(rc2, 0n), k, al_at(r, 1n)), al_at(rc2, 1n), al_at(rc2, 2n), al_at(rc2, 3n), al_at(rc2, 4n), al_at(rc2, 5n))
      ];
    }
  } else if ((symbolp(body) && (!(body === null)) && (al_at(rc, 4n)).has(stringDowncase(al_str(body))))) {
    const r = xanT15AliasRec(stringDowncase(al_str(body)), rc, al_wrap((depth + 1n)));
    if (((al_at(r, 0n) === null) || (al_at(r, 1n) === null))) {
      return r;
    } else {
      const rc2 = al_at(r, 2n);
      return [
        true,
        al_at(r, 1n),
        xanT15Rctx(mapPut(al_at(rc2, 0n), k, al_at(r, 1n)), al_at(rc2, 1n), al_at(rc2, 2n), al_at(rc2, 3n), al_at(rc2, 4n), al_at(rc2, 5n))
      ];
    }
  } else {
    return [true, null, rc];
  }
}

/** Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset. */
// local
function xanT15GenericRecAlias(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("type")) &&
    pairp(tail(head(forms))) &&
    pairp(head(tail(head(forms)))) &&
    al_truthy(xanT15FindRecForm(tail(tail(head(forms))))))) {
    return head(head(tail(head(forms))));
  } else {
    return xanT15GenericRecAlias(tail(forms));
  }
}

/**
 * Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
 * `(vec ok form-or-err rc)`.
 */
export function xanT15RwTypes(e: unknown, rc: unknown): unknown {
  if (al_truthy(xanT15RecFormP(e))) {
    const r = xanT15CanonRec(e, rc, 0n);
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
    const a = xanT15RwTypes(head(e), rc);
    if ((al_at(a, 0n) === null)) {
      return a;
    } else {
      const d = xanT15RwTypes(tail(e), al_at(a, 2n));
      if ((al_at(d, 0n) === null)) {
        return d;
      } else {
        return [true, cons(al_at(a, 1n), al_at(d, 1n)), al_at(d, 2n)];
      }
    }
  }
}

/** Struct declaration of one record shape: a value field per key and a presence flag per optional key. */
// local
function xanT15StructDecl(ri: unknown): unknown {
  return cons(
    sym("struct"),
    cons(
      stringToSymbol(al_at(ri, 0n)),
      xanT18RecOpenStructFields(ri, xanT15StructFields(al_at(ri, 2n), null))
    )
  );
}

/** Field list of xan-t15-struct-decl. */
// local
function xanT15StructFields(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    const ty = ((al_truthy(al_at(f, 1n)) || al_truthy(al_at(f, 4n))) ? al_at(f, 2n) : [sym("?"), al_at(f, 2n)]);
    const a1 = cons([stringToSymbol(xanT15Kfield(al_at(f, 3n))), ty], acc);
    return xanT15StructFields(tail(fs), (
      al_truthy(al_at(f, 1n))
        ? a1
        : cons([stringToSymbol(xanT15Hfield(al_at(f, 3n))), sym("bool")], a1)
    ));
  }
}

/** Struct declarations of every registered shape, dependencies (nested shapes) first. */
// local
function xanT15StructDecls(rc: unknown): unknown {
  return xanT15StructDeclsLoop(mapKeys(al_at(rc, 1n)), rc, new Map(), null);
}

/** Depth-first emission of shapes so a nested shape is declared before its container. */
// local
function xanT15StructDeclsLoop(ks: unknown, rc: unknown, done: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const r = xanT15EmitShape(head(ks), rc, done, acc);
    return xanT15StructDeclsLoop(tail(ks), rc, head(r), tail(r));
  }
}

/** Emit one shape after the shapes its fields name. */
// local
function xanT15EmitShape(nm: string, rc: unknown, done: unknown, acc: unknown): unknown {
  if (done.has(nm)) {
    return cons(done, acc);
  } else {
    const ri = ((al_at(rc, 1n)).get(nm) ?? null);
    const r = xanT15EmitDeps(al_at(ri, 2n), rc, mapPut(done, nm, true), acc);
    return cons(head(r), cons(xanT15StructDecl(ri), tail(r)));
  }
}

/** Emit the shapes named by a field list. */
// local
function xanT15EmitDeps(fs: unknown, rc: unknown, done: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(done, acc);
  } else {
    const ty = al_at(head(fs), 2n);
    if ((symbolp(ty) && (!(ty === null)) && (al_at(rc, 1n)).has(al_str(ty)))) {
      const r = xanT15EmitShape(al_str(ty), rc, done, acc);
      return xanT15EmitDeps(tail(fs), rc, head(r), tail(r));
    } else {
      return xanT15EmitDeps(tail(fs), rc, done, acc);
    }
  }
}

/** Struct name a (rewritten) type denotes when it is exactly a record, following record aliases. */
export function xanT15TyRec(ty: unknown, rc: unknown): unknown {
  if ((!(symbolp(ty) && (!(ty === null))))) {
    return null;
  } else if ((al_at(rc, 1n)).has(al_str(ty))) {
    return al_str(ty);
  } else if ((al_at(rc, 0n)).has(stringDowncase(al_str(ty)))) {
    return ((al_at(rc, 0n)).get(stringDowncase(al_str(ty))) ?? null);
  } else {
    return null;
  }
}

/**
 * Walker environment: #(vars rc sigs) where `vars` maps a bound name to its record kind (`'none` when bound but
 * not a record, `'clo` when bound to a closure result) and `sigs` maps a def or constructor name to
 * `(param-types ret-type)`.
 */
// local
function xanT15Wenv(vars: unknown, rc: unknown, sigs: unknown): unknown {
  return [vars, rc, sigs];
}

/** Look up a field of a record by key. */
// local
function xanT15FieldOf(ri: unknown, k: string): unknown {
  return xanT15FieldOfLoop(al_at(ri, 2n), k);
}

/** Loop of xan-t15-field-of. */
// local
function xanT15FieldOfLoop(fs: unknown, k: string): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(al_at(head(fs), 0n), k)) {
    return head(fs);
  } else {
    return xanT15FieldOfLoop(tail(fs), k);
  }
}

/** Literal record key `(quote :k)`, case-folded, or nil. */
// local
function xanT15LitKey(k: unknown): unknown {
  if ((pairp(k) &&
    al_eq(head(k), sym("quote")) &&
    pairp(tail(k)) &&
    (tail(tail(k)) === null) &&
    al_truthy(xanT15KwP(head(tail(k)))))) {
    return stringDowncase(al_str(head(tail(k))));
  } else {
    return null;
  }
}

/** Walk result constructors: success `(vec t expr kind)` or failure `(vec nil msg nil)`. */
// local
function xanT15Ok(e: unknown, k: unknown): unknown {
  return [true, e, k];
}

/** Failure result of the record walker. */
// local
function xanT15Bad(msg: string): unknown {
  return [null, msg, null];
}

/** Rewrite a list of argument forms, each with no record context, returning `(vec ok exprs kinds)`. */
// local
function xanT15RwArgs(xs: unknown, wenv: unknown, acc: unknown, kacc: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), reverse(kacc)];
  } else {
    const r = xanT15RwExpr(head(xs), wenv, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15RwArgs(tail(xs), wenv, cons(al_at(r, 1n), acc), cons(al_at(r, 2n), kacc));
    }
  }
}

/** True when any kind in a list is a record (a record value escaping into an unmodelled position). */
// local
function xanT15AnyRecK(ks: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else if (stringp(head(ks))) {
    return true;
  } else {
    return xanT15AnyRecK(tail(ks));
  }
}

/** A map literal `(map ':k v ...)` with literal keyword keys. */
// local
function xanT15MapLitP(e: unknown): boolean {
  return (
    pairp(e)
      ? (
        al_truthy(xanProperListP(e))
          ? (al_eq(head(e), sym("map")) ? xanT15LitPairsP(tail(e)) : null)
          : null
      )
      : null
  );
}

/** Even list whose keys are literal keywords. */
// local
function xanT15LitPairsP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && pairp(tail(xs)) && (!(xanT15LitKey(head(xs)) === null)))) {
    return xanT15LitPairsP(tail(tail(xs)));
  } else {
    return null;
  }
}

/**
 * Rewrite an expression expected to produce record `want` (a struct name or nil): a literal map becomes a checked
 * struct construction, anything else is rewritten normally.
 */
export function xanT15RwExpr(e: unknown, wenv: unknown, want: unknown): unknown {
  if ((stringp(want) && al_truthy(xanT15MapLitP(e)))) {
    return xanT15RwLit(e, wenv, want);
  } else if (symbolp(e)) {
    const k = (((!(e === null)) && (al_at(wenv, 0n)).has(e)) ? ((al_at(wenv, 0n)).get(e) ?? null) : null);
    return xanT15Ok(e, ((stringp(k) || al_eq(k, sym("clo"))) ? k : null));
  } else if ((!(pairp(e) && al_truthy(xanProperListP(e))))) {
    return xanT15Ok(e, null);
  } else if ((!symbolp(head(e)))) {
    const r = xanT15RwArgs(e, wenv, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else if (al_truthy(xanT15AnyRecK(al_at(r, 2n)))) {
      return xanT15Bad("Unmodelled record operation: record value in a dynamic call");
    } else {
      return xanT15Ok(al_at(r, 1n), null);
    }
  } else if (al_eq(head(e), sym("quote"))) {
    return xanT15Ok(e, null);
  } else {
    return xanT15RwForm(e, wenv, want);
  }
}

/** Dispatch a symbol-headed form: binders, control flow, record operations, known calls and everything else. */
// local
function xanT15RwForm(e: unknown, wenv: unknown, want: unknown): unknown {
  const hd = head(e);
  if ((al_at(wenv, 0n)).has(hd)) {
    return xanT15RwGeneric(e, wenv);
  } else if (al_truthy(member(hd, [sym("let"), sym("let*"), sym("par-let")]))) {
    return xanT15RwLet(e, wenv, want);
  } else if (al_truthy(member(hd, [sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
    return xanT15RwScoped(e, wenv, want);
  } else if (al_eq(hd, sym("lambda"))) {
    return xanT15RwLambda(e, wenv);
  } else if (al_truthy(member(hd, [sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
    return xanT15RwCtl(e, wenv, want);
  } else if (al_eq(hd, sym("cond"))) {
    return xanT15RwCond(e, wenv, want);
  } else if (al_truthy(member(hd, [sym("funcall"), sym("apply")]))) {
    const r = xanT15RwGeneric(e, wenv);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Ok(al_at(r, 1n), sym("clo"));
    }
  } else if ((al_truthy(xanT15RecOpNameP(hd)) && (!((al_at(wenv, 2n)).has(stringDowncase(al_str(hd))))))) {
    return xanT15RwRecop(e, wenv);
  } else if ((al_at(wenv, 2n)).has(stringDowncase(al_str(hd)))) {
    return xanT15RwCall(e, wenv);
  } else {
    return xanT15RwGeneric(e, wenv);
  }
}

/** Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing. */
export function xanT15PatSyms(p: unknown, acc: unknown): unknown {
  if ((symbolp(p) && (!(p === null)) && (!(al_eq(p, true))) && (!al_truthy(xanT15KwP(p))))) {
    return cons(p, acc);
  } else if ((!pairp(p))) {
    return acc;
  } else if (al_eq(head(p), sym("quote"))) {
    return acc;
  } else {
    return xanT15PatSyms(tail(p), xanT15PatSyms(head(p), acc));
  }
}

/** Shadow every listed name (bound to a non-record local). */
export function xanT15EnvNone(syms: unknown, env: unknown): unknown {
  if ((syms === null)) {
    return env;
  } else {
    return xanT15EnvNone(tail(syms), mapPut(env, head(syms), sym("none")));
  }
}

/**
 * `bind` / `mv-let` / `match` / `case`: the producer or scrutinee keeps the outer scope, the names a binder or
 * pattern introduces shadow outer bindings in the bodies, and `case` datums are never rewritten.
 */
// local
function xanT15RwScoped(e: unknown, wenv: unknown, want: unknown): unknown {
  if ((!(pairp(tail(e)) && pairp(tail(tail(e)))))) {
    return xanT15RwGeneric(e, wenv);
  } else if (al_truthy(member(head(e), [sym("bind"), sym("mv-let")]))) {
    const pr = xanT15RwExpr(nth(2n, e), wenv, null);
    if ((al_at(pr, 0n) === null)) {
      return pr;
    } else if (al_truthy(xanT15ReckP(al_at(pr, 2n)))) {
      return xanT15Bad("Unmodelled record operation: record value in a bind producer");
    } else {
      const w2 = xanT15Wenv(xanT15EnvNone(xanT15PatSyms(head(tail(e)), null), al_at(wenv, 0n)), al_at(wenv, 1n), al_at(wenv, 2n));
      const r = xanT15RwTails(tail(tail(tail(e))), w2, want, null, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Ok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1n), al_at(r, 1n)))), al_at(r, 2n));
      }
    }
  } else {
    const sr = xanT15RwExpr(head(tail(e)), wenv, null);
    if ((al_at(sr, 0n) === null)) {
      return sr;
    } else if ((al_eq(head(e), sym("match")) &&
      stringp(al_at(sr, 2n)) &&
      al_truthy(xanT18aT15ArmsP(tail(tail(e)))))) {
      return xanT18aT15Match(e, sr, wenv, want);
    } else if (al_truthy(xanT15ReckP(al_at(sr, 2n)))) {
      return xanT15Bad("Unmodelled record operation: record value as a match or case scrutinee");
    } else {
      const r = xanT15RwArms(tail(tail(e)), wenv, want, al_eq(head(e), sym("match")), null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Ok(cons(head(e), cons(al_at(sr, 1n), al_at(r, 1n))), xanT15JoinKinds(al_at(r, 2n)));
      }
    }
  }
}

/** Clauses of `match` (pattern names shadow) or `case` (datums kept verbatim); every body is a tail. */
// local
function xanT15RwArms(cls: unknown, wenv: unknown, want: unknown, pat: boolean, acc: unknown, ks: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), ks];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl))))) {
      return xanT15Bad("Unmodelled record operation: malformed match or case clause");
    } else {
      const w2 = (
        al_truthy(pat)
          ? xanT15Wenv(xanT15EnvNone(xanT15PatSyms(head(cl), null), al_at(wenv, 0n)), al_at(wenv, 1n), al_at(wenv, 2n))
          : wenv
      );
      const br = xanT15RwTails(tail(cl), w2, want, null, null, null);
      if ((al_at(br, 0n) === null)) {
        return br;
      } else {
        return xanT15RwArms(tail(cls), wenv, want, pat, cons(cons(head(cl), al_at(br, 1n)), acc), cons(al_at(br, 2n), ks));
      }
    }
  }
}

/** Builtins that read or update maps: the record operations of design 4.4. */
// local
function xanT15RecOpNameP(hd: unknown): boolean {
  return al_bool((!(member(
    hd,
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
      sym("map-merge"),
      sym("map-keys"),
      sym("map-vals")
    ]
  ) === null)));
}

/** An ordinary form: rewrite the arguments; a record argument here would escape the model, so it fails closed. */
// local
function xanT15RwGeneric(e: unknown, wenv: unknown): unknown {
  const r = xanT15RwArgs(tail(e), wenv, null, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else if (al_truthy(xanT15AnyRecK(al_at(r, 2n)))) {
    return xanT15Bad(("Unmodelled record operation: record value passed to " + al_str(head(e))));
  } else {
    return xanT15Ok(cons(head(e), al_at(r, 1n)), null);
  }
}

/** `if` / `progn` / `when` / `unless`: tails inherit the expected record and must agree on their record kind. */
// local
function xanT15RwCtl(e: unknown, wenv: unknown, want: unknown): unknown {
  const n = xanProperListLen(e);
  if ((n < 2n)) {
    return xanT15Ok(e, null);
  } else {
    const c = (al_eq(head(e), sym("progn")) ? null : xanT15RwExpr(head(tail(e)), wenv, null));
    if (((!(c === null)) && (al_at(c, 0n) === null))) {
      return c;
    } else {
      const head_2 = (al_eq(head(e), sym("progn")) ? [sym("progn")] : [head(e), al_at(c, 1n)]);
      const rest = (al_eq(head(e), sym("progn")) ? tail(e) : tail(tail(e)));
      const r = xanT15RwTails(rest, wenv, want, al_eq(head(e), sym("if")), null, null);
      const implicitNil = al_or(
        member(head(e), [sym("when"), sym("unless")]),
        () => (al_eq(head(e), sym("if")) && al_bool((n === 3n)))
      );
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Ok(xanAppendFast(head_2, al_at(r, 1n)), (al_truthy(implicitNil) ? xanT15JoinKinds([al_at(r, 2n), null]) : al_at(r, 2n)));
      }
    }
  }
}

/**
 * Rewrite body forms: non-final forms of a sequence carry no record context; for `if` every branch is a tail.
 * Returns `(vec ok exprs kind)`; tails that disagree on their record kind yield no kind.
 */
// local
function xanT15RwTails(xs: unknown, wenv: unknown, want: unknown, allTails: boolean, acc: unknown, ks: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), xanT15JoinKinds(ks)];
  } else {
    const tailP = (al_truthy(allTails) ? allTails : al_bool((tail(xs) === null)));
    const r0 = xanT15RwExpr(head(xs), wenv, (al_truthy(tailP) ? want : null));
    const co = (
      (al_truthy(tailP) &&
        al_truthy(al_at(r0, 0n)) &&
        stringp(want) &&
        stringp(al_at(r0, 2n)) &&
        (!(al_equal(al_at(r0, 2n), want))))
        ? xanT18RecCoerceOpen(al_at(r0, 1n), al_at(r0, 2n), want, al_at(wenv, 1n))
        : null
    );
    const r = ((co === null) ? r0 : co);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else if (((!al_truthy(tailP)) && stringp(al_at(r, 2n)))) {
      return xanT15Bad("Unmodelled record operation: discarded record value");
    } else {
      return xanT15RwTails(tail(xs), wenv, want, allTails, cons(al_at(r, 1n), acc), (al_truthy(tailP) ? cons(al_at(r, 2n), ks) : ks));
    }
  }
}

/** One record kind when every tail agrees on it, else nil (the caller then treats the value as unmodelled). */
// local
function xanT15JoinKinds(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if ((!stringp(head(ks)))) {
    if (al_truthy(xanT15AnyRecK(ks))) {
      return sym("mixed");
    } else {
      return null;
    }
  } else if ((tail(ks) === null)) {
    return head(ks);
  } else if (al_equal(head(ks), xanT15JoinKinds(tail(ks)))) {
    return head(ks);
  } else {
    return sym("mixed");
  }
}

/** `cond` clauses: tests carry no record context, bodies are tails. */
// local
function xanT15RwCond(e: unknown, wenv: unknown, want: unknown): unknown {
  const r = xanT15RwClauses(tail(e), wenv, want, null, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xanT15Ok(cons(sym("cond"), al_at(r, 1n)), xanT15JoinKinds(al_at(r, 2n)));
  }
}

/** Loop of xan-t15-rw-cond. */
// local
function xanT15RwClauses(cls: unknown, wenv: unknown, want: unknown, acc: unknown, ks: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), ks];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl))))) {
      return xanT15RwClauses(tail(cls), wenv, want, cons(cl, acc), ks);
    } else {
      const tr = (
        (al_eq(head(cl), true) || al_truthy(xanT15Is(head(cl), "else")))
          ? xanT15Ok(head(cl), null)
          : xanT15RwExpr(head(cl), wenv, null)
      );
      if ((al_at(tr, 0n) === null)) {
        return tr;
      } else {
        const br = xanT15RwTails(tail(cl), wenv, want, null, null, null);
        if ((al_at(br, 0n) === null)) {
          return br;
        } else {
          return xanT15RwClauses(tail(cls), wenv, want, cons(cons(al_at(tr, 1n), al_at(br, 1n)), acc), cons(al_at(br, 2n), ks));
        }
      }
    }
  }
}

/** True for a kind that carries a record (a struct name, or tails disagreeing on one). */
// local
function xanT15ReckP(k: unknown): boolean {
  return (stringp(k) || al_eq(k, sym("mixed")));
}

/** Bind one let binder (`x` or `(x T)`) given its rewritten initializer's kind, enforcing the no-cast rule. */
// local
function xanT15BindOne(b: unknown, wenv: unknown, initR: unknown): unknown {
  const typed = pairp(head(b));
  const nm = (al_truthy(typed) ? head(head(b)) : head(b));
  const want = (al_truthy(typed) ? xanT15TyRec(head(tail(head(b))), al_at(wenv, 1n)) : null);
  const co = (
    (stringp(want) && stringp(al_at(initR, 2n)) && (!(al_equal(want, al_at(initR, 2n)))))
      ? xanT18RecCoerceOpen(al_at(initR, 1n), al_at(initR, 2n), want, al_at(wenv, 1n))
      : null
  );
  const ir = ((co === null) ? initR : co);
  const k = al_at(ir, 2n);
  if ((al_at(ir, 0n) === null)) {
    return ir;
  } else if (al_eq(k, sym("mixed"))) {
    return xanT15Bad("Unmodelled record operation: record value with an ambiguous shape");
  } else if ((stringp(want) && (!(al_equal(want, k))))) {
    return xanT15Bad(("Type error: cannot cast an untyped value into (record ...) at a let binder; pass it" + " through a typed function parameter"));
  } else if ((al_truthy(typed) && stringp(k) && (!(al_equal(want, k))))) {
    return xanT15Bad(("Unmodelled record operation: record bound to " + al_str(nm) + " at another type"));
  } else {
    return xanT15Ok([head(b), al_at(ir, 1n)], (stringp(k) ? k : (al_eq(k, sym("clo")) ? sym("clo") : sym("none"))));
  }
}

/**
 * Rewrite let/let* bindings: `seq` threads the environment through the initializers (let*), otherwise every
 * initializer sees the outer environment. Returns `(vec ok binds vars)`.
 */
// local
function xanT15RwBinds(bs: unknown, wenv: unknown, seq: boolean, vars: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [true, reverse(acc), vars];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)))) {
      return xanT15RwBinds(tail(bs), wenv, seq, vars, cons(b, acc));
    } else {
      const ienv = (al_truthy(seq) ? xanT15Wenv(vars, al_at(wenv, 1n), al_at(wenv, 2n)) : wenv);
      const want = (pairp(head(b)) ? xanT15TyRec(head(tail(head(b))), al_at(wenv, 1n)) : null);
      const ir = xanT15RwExpr(head(tail(b)), ienv, want);
      if ((al_at(ir, 0n) === null)) {
        return ir;
      } else {
        const br = xanT15BindOne(b, wenv, ir);
        if ((al_at(br, 0n) === null)) {
          return br;
        } else {
          const nm = (pairp(head(b)) ? head(head(b)) : head(b));
          return xanT15RwBinds(tail(bs), wenv, seq, (symbolp(nm) ? mapPut(vars, nm, al_at(br, 2n)) : vars), cons(al_at(br, 1n), acc));
        }
      }
    }
  }
}

/** `let` / `let*`: bind, then rewrite the body with the record expectation on its tail. */
// local
function xanT15RwLet(e: unknown, wenv: unknown, want: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xanProperListP(head(tail(e))))))) {
    return xanT15RwGeneric(e, wenv);
  } else {
    const br = xanT15RwBinds(head(tail(e)), wenv, al_eq(head(e), sym("let*")), al_at(wenv, 0n), null);
    if ((al_at(br, 0n) === null)) {
      return br;
    } else {
      const r = xanT15RwTails(tail(tail(e)), xanT15Wenv(al_at(br, 2n), al_at(wenv, 1n), al_at(wenv, 2n)), want, null, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Ok(cons(head(e), cons(al_at(br, 1n), al_at(r, 1n))), al_at(r, 2n));
      }
    }
  }
}

/**
 * Bind a parameter list: a parameter of record type carries its record kind (guarded at the boundary), every other
 * parameter shadows outer bindings of its name.
 */
// local
function xanT15BindParams(ps: unknown, rc: unknown, vars: unknown): unknown {
  if ((!pairp(ps))) {
    return vars;
  } else if (symbolp(head(ps))) {
    return xanT15BindParams(tail(ps), rc, ((head(ps) === null) ? vars : mapPut(vars, head(ps), sym("none"))));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    const k = xanT15TyRec(head(tail(head(ps))), rc);
    return xanT15BindParams(tail(ps), rc, mapPut(vars, head(head(ps)), (stringp(k) ? k : sym("none"))));
  } else {
    return xanT15BindParams(tail(ps), rc, vars);
  }
}

/** `lambda`: parameters bind, an annotated record return is the body's expectation; the closure itself is no record. */
// local
function xanT15RwLambda(e: unknown, wenv: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xanProperListP(head(tail(e))))))) {
    return xanT15RwGeneric(e, wenv);
  } else {
    const hasRet = (
      pairp(tail(tail(e)))
        ? (al_truthy(xanArrowSymP(nth(2n, e))) ? pairp(tail(tail(tail(e)))) : null)
        : null
    );
    const want = (al_truthy(hasRet) ? xanT15TyRec(nth(3n, e), al_at(wenv, 1n)) : null);
    const head_2 = (
      al_truthy(hasRet)
        ? [sym("lambda"), head(tail(e)), nth(2n, e), nth(3n, e)]
        : [sym("lambda"), head(tail(e))]
    );
    const body = (al_truthy(hasRet) ? tail(tail(tail(tail(e)))) : tail(tail(e)));
    const r = xanT15RwTails(body, xanT15Wenv(xanT15BindParams(head(tail(e)), al_at(wenv, 1n), al_at(wenv, 0n)), al_at(wenv, 1n), al_at(wenv, 2n)), want, null, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Ok(xanAppendFast(head_2, al_at(r, 1n)), null);
    }
  }
}

/**
 * A call to a known def, constructor, accessor or updater: each argument meets its parameter's record type, a
 * record never flows into a non-record parameter, and the result carries the declared return's record kind.
 */
// local
function xanT15RwCall(e: unknown, wenv: unknown): unknown {
  const sig = ((al_at(wenv, 2n)).get(stringDowncase(al_str(head(e)))) ?? null);
  const pts = head(sig);
  if (((!(xanProperListLen(pts) === xanProperListLen(tail(e)))) ||
    (!(member(sym("&rest"), pts) === null)))) {
    return xanT15RwGeneric(e, wenv);
  } else {
    const r = xanT15RwCallArgs(tail(e), pts, wenv, head(e), 1n, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Ok(cons(head(e), al_at(r, 1n)), xanT15TyRec(head(tail(sig)), al_at(wenv, 1n)));
    }
  }
}

/** Loop of xan-t15-rw-call over arguments and parameter types. */
// local
function xanT15RwCallArgs(as: unknown, pts: unknown, wenv: unknown, f: unknown, i: bigint, acc: unknown): unknown {
  if ((!pairp(as))) {
    return [true, reverse(acc), null];
  } else {
    const want = xanT15TyRec(head(pts), al_at(wenv, 1n));
    const r0 = xanT15RwExpr(head(as), wenv, want);
    const co = (
      (al_truthy(al_at(r0, 0n)) &&
        stringp(want) &&
        stringp(al_at(r0, 2n)) &&
        (!(al_equal(al_at(r0, 2n), want))))
        ? xanT18RecCoerceOpen(al_at(r0, 1n), al_at(r0, 2n), want, al_at(wenv, 1n))
        : null
    );
    const r = ((co === null) ? r0 : co);
    const k = al_at(r, 2n);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else if ((al_truthy(xanT15ReckP(k)) && (!(al_equal(k, want))))) {
      return xanT15Bad(("Unmodelled record operation: record value passed as argument " + al_str(i) + " of " + al_str(f) + (stringp(want) ? " at another record shape" : "")));
    } else if ((stringp(want) && al_eq(k, sym("clo")))) {
      return xanT15Bad(("Unmodelled record operation: record obtained from a closure result (argument " + al_str(i) + " of " + al_str(f) + ")"));
    } else {
      return xanT15RwCallArgs(tail(as), tail(pts), wenv, f, al_wrap((i + 1n)), cons(al_at(r, 1n), acc));
    }
  }
}

/** Check a literal record construction against its declared shape and build it in source evaluation order. */
// local
function xanT15RwLit(e: unknown, wenv: unknown, want: string): unknown {
  const ri = ((al_at(al_at(wenv, 1n), 1n)).get(want) ?? null);
  return xanT15LitLoop(tail(e), ri, wenv, 0n, null, null, new Map());
}

/** Bind every literal value to a temporary in source order, then construct the struct from the bound fields. */
// local
function xanT15LitLoop(xs: unknown, ri: unknown, wenv: unknown, i: bigint, binds: unknown, got: unknown, seen: ReadonlyMap<string, boolean>): unknown {
  if ((xs === null)) {
    return xanT15LitFinish(ri, reverse(binds), got);
  } else {
    const k = xanT15LitKey(head(xs));
    const f = xanT15FieldOf(ri, k);
    if (seen.has(k)) {
      return xanT15Bad(("Type error: duplicate record key " + k));
    } else if (((f === null) && al_truthy(al_at(ri, 1n)))) {
      return xanT15Bad(("Type error: closed record does not accept key " + k));
    } else if ((f === null)) {
      const r = xanT15RwExpr(head(tail(xs)), wenv, null);
      const tmp = stringToSymbol(("__xan_m" + al_str(i)));
      if ((al_at(r, 0n) === null)) {
        return r;
      } else if (al_truthy(xanT15ReckP(al_at(r, 2n)))) {
        return xanT15Bad(("Unmodelled record operation: record value in extra key " + k));
      } else {
        return xanT15LitLoop(tail(tail(xs)), ri, wenv, al_wrap((i + 1n)), cons([tmp, al_at(r, 1n)], binds), got, mapPut(seen, k, true));
      }
    } else {
      const want = xanT15TyRec(al_at(f, 2n), al_at(wenv, 1n));
      const r = xanT15RwExpr(head(tail(xs)), wenv, want);
      const tmp = stringToSymbol(("__xan_m" + al_str(i)));
      if ((al_at(r, 0n) === null)) {
        return r;
      } else if ((al_truthy(xanT15ReckP(al_at(r, 2n))) && (!(al_equal(al_at(r, 2n), want))))) {
        return xanT15Bad(("Unmodelled record operation: record value in field " + k));
      } else {
        return xanT15LitLoop(tail(tail(xs)), ri, wenv, al_wrap((i + 1n)), cons([tmp, (al_truthy(al_at(f, 1n)) ? al_at(r, 1n) : xanT15OptVal(f, al_at(r, 1n)))], binds), mapPut(((got === null) ? new Map() : got), k, tmp), mapPut(seen, k, true));
      }
    }
  }
}

/** Constructor call over the bound temporaries; a missing required key is the design's checked-literal error. */
// local
function xanT15LitFinish(ri: unknown, binds: unknown, got: unknown): unknown {
  const args = xanT15LitArgs(al_at(ri, 2n), ((got === null) ? new Map() : got), null);
  if (stringp(args)) {
    return xanT15Bad(("Type error: record is missing required key " + args));
  } else {
    return xanT15Ok([
      sym("let*"),
      binds,
      cons(stringToSymbol(("make-" + stringDowncase(al_at(ri, 0n)))), xanT18RecOpenLitArgs(ri, args))
    ], al_at(ri, 0n));
  }
}

/**
 * Constructor arguments in struct field order: a required key's temporary, an optional key's temporary and `t`
 * when present or `nil nil` when absent; the first missing required key is returned as a string instead.
 */
// local
function xanT15LitArgs(fs: unknown, got: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (got.has(al_at(head(fs), 0n))) {
    const v = (got.get(al_at(head(fs), 0n)) ?? null);
    return xanT15LitArgs(tail(fs), got, (al_truthy(al_at(head(fs), 1n)) ? cons(v, acc) : cons(true, cons(v, acc))));
  } else if (al_truthy(al_at(head(fs), 1n))) {
    return al_at(head(fs), 0n);
  } else {
    return xanT15LitArgs(tail(fs), got, cons(null, cons(null, acc)));
  }
}

/**
 * Rewrite a record operation whose receiver is a validated record; any other receiver keeps the plain map
 * operation (which the kernel does not model, so it still fails closed downstream).
 */
// local
function xanT15RwRecop(e: unknown, wenv: unknown): unknown {
  const r0 = (pairp(tail(e)) ? xanT15RwExpr(head(tail(e)), wenv, null) : xanT15Ok(null, null));
  if ((al_at(r0, 0n) === null)) {
    return r0;
  } else if (al_eq(al_at(r0, 2n), sym("clo"))) {
    return xanT15Bad(("Unmodelled record operation: record obtained from a closure result in " + al_str(head(e))));
  } else if (al_eq(al_at(r0, 2n), sym("mixed"))) {
    return xanT15Bad("Unmodelled record operation: record value with an ambiguous shape");
  } else if ((!(stringp(al_at(r0, 2n))))) {
    return xanT15RwGeneric(e, wenv);
  } else {
    return xanT15RecopOn(head(e), al_at(r0, 1n), ((al_at(al_at(wenv, 1n), 1n)).get(al_at(r0, 2n)) ?? null), tail(tail(e)), wenv);
  }
}

/** Dispatch one record operation by its (case-folded) builtin name. */
// local
function xanT15RecopOn(op: unknown, rx: unknown, ri: unknown, rest: unknown, wenv: unknown): unknown {
  const s = stringDowncase(al_str(op));
  if (al_truthy(member(op, [sym("map-merge")]))) {
    return xanT15OpMerge(rx, ri, rest, wenv);
  } else if (al_truthy(member(op, [sym("len"), sym("map-len")]))) {
    return xanT15OpLen(rx, ri, rest);
  } else if (al_truthy(member(op, [sym("map-keys"), sym("map-vals")]))) {
    return xanT15Bad(("Unmodelled record operation: " + s + " of a record"));
  } else if ((!(pairp(rest) && (!(xanT15LitKey(head(rest)) === null))))) {
    return xanT15Bad(("Unmodelled record operation: dynamic key in " + s));
  } else {
    const k = xanT15LitKey(head(rest));
    const f = xanT15FieldOf(ri, k);
    if (((f === null) &&
      (!(al_truthy(al_at(ri, 1n)))) &&
      (!(al_truthy(member(op, [sym("put"), sym("map-put")])))))) {
      return xanT15Bad(("Unmodelled record operation: undeclared key " + k + " of an open record in " + s));
    } else if (al_truthy(member(op, [sym("get"), sym("map-get")]))) {
      return xanT15OpGet(rx, ri, f, k, tail(rest));
    } else if (al_truthy(member(op, [sym("get-or"), sym("map-get-or")]))) {
      return xanT15OpGetOr(rx, ri, f, k, tail(rest), wenv);
    } else if (al_truthy(member(op, [sym("has"), sym("map-has")]))) {
      return xanT15OpHas(rx, ri, f, tail(rest));
    } else if (al_truthy(member(op, [sym("put"), sym("map-put")]))) {
      return xanT15OpPut(rx, ri, f, k, tail(rest), wenv);
    } else {
      return xanT15OpDel(rx, ri, f, k, tail(rest));
    }
  }
}

/** The declared keys of a record, for the unknown-key diagnostic. */
// local
function xanT15KeysText(fs: unknown, acc: string): string {
  if ((fs === null)) {
    return acc;
  } else {
    return xanT15KeysText(tail(fs), (al_equal(acc, "") ? al_at(head(fs), 0n) : (acc + ", " + al_at(head(fs), 0n))));
  }
}

/** Unknown-key diagnostic of design 4.8. */
// local
function xanT15NoKey(ri: unknown, k: string): unknown {
  return xanT15Bad(("Type error: record has no key " + k + " (declared keys: " + xanT15KeysText(al_at(ri, 2n), "") + ")"));
}

/** Struct name of a canonicalized field type that is itself a record, else nil. */
// local
function xanT15SnameOf(ty: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && al_truthy(stringEqAt(al_str(ty), 0n, xanT15RecPfx())))) {
    return al_str(ty);
  } else {
    return null;
  }
}

/** Value accessor of a field. */
// local
function xanT15Kacc(ri: unknown, f: unknown): unknown {
  return xanT15RecOp(al_at(ri, 0n), xanT15Kfield(al_at(f, 3n)));
}

/** Presence accessor of an optional field. */
// local
function xanT15Hacc(ri: unknown, f: unknown): unknown {
  return xanT15RecOp(al_at(ri, 0n), xanT15Hfield(al_at(f, 3n)));
}

/**
 * `(get r 'k)`: the field (nil when absent, which the struct holds for an absent optional key). A required nested
 * record field stays a validated record.
 */
// local
function xanT15OpGet(rx: unknown, ri: unknown, f: unknown, k: string, more: unknown): unknown {
  if ((!(more === null))) {
    return xanT15Bad("Unmodelled record operation: get with extra arguments");
  } else if ((f === null)) {
    return xanT15NoKey(ri, k);
  } else {
    return xanT15Ok([xanT15Kacc(ri, f), rx], (al_truthy(al_at(f, 1n)) ? xanT15SnameOf(al_at(f, 2n)) : null));
  }
}

/** `(get-or r 'k d)`: every argument is evaluated once, left to right; presence decides the result. */
// local
function xanT15OpGetOr(rx: unknown, ri: unknown, f: unknown, k: string, more: unknown, wenv: unknown): unknown {
  if ((!(pairp(more) && (tail(more) === null)))) {
    return xanT15Bad("Unmodelled record operation: get-or needs exactly one default");
  } else {
    const dr = xanT15RwExpr(head(more), wenv, null);
    if ((al_at(dr, 0n) === null)) {
      return dr;
    } else if (al_truthy(xanT15ReckP(al_at(dr, 2n)))) {
      return xanT15Bad("Unmodelled record operation: record value as a get-or default");
    } else if ((f === null)) {
      return xanT15NoKey(ri, k);
    } else if (al_truthy(al_at(f, 1n))) {
      return xanT15Ok([
        sym("let"),
        [[sym("__xan_r"), rx], [sym("__xan_d"), al_at(dr, 1n)]],
        [xanT15Kacc(ri, f), sym("__xan_r")]
      ], xanT15SnameOf(al_at(f, 2n)));
    } else if (al_truthy(xanT15NonnilTyP(al_at(f, 2n)))) {
      return xanT15Ok([
        sym("let"),
        [[sym("__xan_r"), rx], [sym("__xan_d"), al_at(dr, 1n)]],
        [
          sym("let"),
          [[sym("__xan_v"), [xanT15Kacc(ri, f), sym("__xan_r")]]],
          [sym("if"), [sym("null"), sym("__xan_v")], sym("__xan_d"), sym("__xan_v")]
        ]
      ], null);
    } else {
      return xanT15Ok([
        sym("let"),
        [[sym("__xan_r"), rx], [sym("__xan_d"), al_at(dr, 1n)]],
        [
          sym("if"),
          [xanT15Hacc(ri, f), sym("__xan_r")],
          [xanT15Kacc(ri, f), sym("__xan_r")],
          sym("__xan_d")
        ]
      ], null);
    }
  }
}

/** Field types whose values are never nil (`false`, `'()` and nullable types all are, or may be, nil). */
// local
function xanT15NonnilTyP(ty: unknown): boolean {
  return (
    symbolp(ty) &&
    (
      al_bool((!(ty === null))) &&
      al_bool((!(member(
        stringDowncase(al_str(ty)),
        ["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
      ) === null)))
    )
  );
}

/**
 * `(has r 'k)`: a required key is always present, an optional key reads its flag, an undeclared key of a closed
 * record is never present.
 */
// local
function xanT15OpHas(rx: unknown, ri: unknown, f: unknown, more: unknown): unknown {
  if ((!(more === null))) {
    return xanT15Bad("Unmodelled record operation: has with extra arguments");
  } else if ((f === null)) {
    return xanT15Ok([sym("progn"), rx, null], null);
  } else if (al_truthy(al_at(f, 1n))) {
    return xanT15Ok([sym("progn"), rx, true], null);
  } else {
    return xanT15Ok([sym("if"), [xanT15Hacc(ri, f), rx], true, null], null);
  }
}

/**
 * `(put r 'k v)`: a declared key only; the value meets the field type through the struct updater (whose kind
 * check is the verifier's), and an optional key becomes present. Refinement facts of the field are not carried.
 */
// local
function xanT15OpPut(rx: unknown, ri: unknown, f: unknown, k: string, more: unknown, wenv: unknown): unknown {
  if ((!(pairp(more) && (tail(more) === null)))) {
    return xanT15Bad("Unmodelled record operation: put needs exactly one value");
  } else if ((f === null)) {
    if (al_truthy(al_at(ri, 1n))) {
      return xanT15NoKey(ri, k);
    } else {
      return xanT15Bad(("Type error: record has no key " + k + " (an open record's row may hold it at another type)"));
    }
  } else {
    const want = xanT15TyRec(al_at(f, 2n), al_at(wenv, 1n));
    const vr = xanT15RwExpr(head(more), wenv, want);
    const updK = xanT15RecOp(al_at(ri, 0n), ("with-" + xanT15Kfield(al_at(f, 3n))));
    if ((al_at(vr, 0n) === null)) {
      return vr;
    } else if ((al_truthy(xanT15ReckP(al_at(vr, 2n))) && (!(al_equal(al_at(vr, 2n), want))))) {
      return xanT15Bad(("Type error: record key " + k + " expects " + formatSexp(al_at(f, 2n)) + ", got a record"));
    } else if ((stringp(want) && (!(al_equal(al_at(vr, 2n), want))))) {
      return xanT15Bad(("Unmodelled record operation: unvalidated value stored in record field " + k));
    } else if (al_truthy(al_at(f, 1n))) {
      return xanT15Ok([updK, rx, al_at(vr, 1n)], al_at(ri, 0n));
    } else {
      return xanT15Ok([
        xanT15RecOp(al_at(ri, 0n), ("with-" + xanT15Hfield(al_at(f, 3n)))),
        [updK, rx, xanT15OptVal(f, al_at(vr, 1n))],
        true
      ], al_at(ri, 0n));
    }
  }
}

/**
 * A value stored under a present optional key meets the declared field type itself (the struct slot is widened
 * to `(? T)` only so an absent key can hold nil), so `nil` is rejected for a non-nullable optional field.
 */
// local
function xanT15OptVal(f: unknown, v: unknown): unknown {
  if (al_truthy(al_at(f, 4n))) {
    return v;
  } else {
    return [sym("let"), [[[sym("__xan_ov"), al_at(f, 2n)], v]], sym("__xan_ov")];
  }
}

/** `(del r 'k)`: deleting a required or undeclared key is rejected (design 4.4); an optional key becomes absent. */
// local
function xanT15OpDel(rx: unknown, ri: unknown, f: unknown, k: string, more: unknown): unknown {
  if ((!(more === null))) {
    return xanT15Bad("Unmodelled record operation: del with extra arguments");
  } else if ((f === null)) {
    return xanT15Bad(("Type error: record has no key " + k + " to delete"));
  } else if (al_truthy(al_at(f, 1n))) {
    return xanT15Bad(("Type error: cannot delete required record key " + k));
  } else {
    return xanT15Ok([
      xanT15RecOp(al_at(ri, 0n), ("with-" + xanT15Hfield(al_at(f, 3n)))),
      [xanT15RecOp(al_at(ri, 0n), ("with-" + xanT15Kfield(al_at(f, 3n)))), rx, null],
      null
    ], al_at(ri, 0n));
  }
}

/** `(len r)` of a closed record: its required key count plus one per present optional key. */
// local
function xanT15OpLen(rx: unknown, ri: unknown, rest: unknown): unknown {
  if ((!(rest === null))) {
    return xanT15Bad("Unmodelled record operation: len with extra arguments");
  } else if ((!(al_truthy(al_at(ri, 1n))))) {
    return xanT15Bad("Unmodelled record operation: len of an open record");
  } else {
    return xanT15Ok([
      sym("let"),
      [[sym("__xan_r"), rx]],
      xanT15LenSum(al_at(ri, 2n), ri, xanT15CountReq(al_at(ri, 2n), 0n))
    ], null);
  }
}

/** Number of required fields. */
// local
function xanT15CountReq(fs: unknown, n: bigint): bigint {
  if ((fs === null)) {
    return n;
  } else if (al_truthy(al_at(head(fs), 1n))) {
    return xanT15CountReq(tail(fs), al_wrap((n + 1n)));
  } else {
    return xanT15CountReq(tail(fs), n);
  }
}

/** Sum term adding one per present optional field to the required count. */
// local
function xanT15LenSum(fs: unknown, ri: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else if (al_truthy(al_at(head(fs), 1n))) {
    return xanT15LenSum(tail(fs), ri, acc);
  } else {
    return xanT15LenSum(tail(fs), ri, [sym("+"), acc, [sym("if"), [xanT15Hacc(ri, head(fs)), sym("__xan_r")], 1n, 0n]]);
  }
}

/**
 * `(map-merge r1 r2)` of two closed records: per key, a right required field wins, a right optional field falls
 * back to the left one (both must have one type), and the result shape must be a declared record shape.
 */
// local
function xanT15OpMerge(rx: unknown, ri: unknown, rest: unknown, wenv: unknown): unknown {
  if ((!(pairp(rest) && (tail(rest) === null)))) {
    return xanT15Bad("Unmodelled record operation: map-merge needs two records");
  } else {
    const r2 = xanT15RwExpr(head(rest), wenv, null);
    if ((al_at(r2, 0n) === null)) {
      return r2;
    } else if ((!(stringp(al_at(r2, 2n))))) {
      return xanT15Bad("Unmodelled record operation: map-merge of a record and an unvalidated map");
    } else {
      const rj = ((al_at(al_at(wenv, 1n), 1n)).get(al_at(r2, 2n)) ?? null);
      if ((!(al_truthy(al_at(ri, 1n)) && al_truthy(al_at(rj, 1n))))) {
        return xanT15Bad("Unmodelled record operation: map-merge of an open record");
      } else {
        return xanT15MergeBuild(rx, al_at(r2, 1n), ri, rj, al_at(wenv, 1n));
      }
    }
  }
}

/** Compute the merged shape, look it up among the declared shapes and emit its construction. */
// local
function xanT15MergeBuild(ra: unknown, rb: unknown, ri: unknown, rj: unknown, rc: unknown): unknown {
  const mf = xanT15MergeFields(al_at(ri, 2n), al_at(rj, 2n), null);
  if (stringp(mf)) {
    return xanT15Bad(mf);
  } else {
    const fs = xanT15Renumber(xanT15SortFields(mf, null), 0n, null);
    const txt = xanT15CanonText(true, fs);
    if ((!((al_at(rc, 2n)).has(txt)))) {
      return xanT15Bad(("Unmodelled record operation: map-merge result shape " + txt + " is not a declared record type"));
    } else {
      const nm = ((al_at(rc, 2n)).get(txt) ?? null);
      return xanT15Ok([
        sym("let"),
        [[sym("__xan_a"), ra], [sym("__xan_b"), rb]],
        cons(stringToSymbol(("make-" + stringDowncase(nm))), xanT15MergeArgs(fs, ri, rj, null))
      ], nm);
    }
  }
}

/** Merged field records `#(key req type idx nullable preds)` (indices assigned later), or an error string. */
// local
function xanT15MergeFields(fa: unknown, fb: unknown, acc: unknown): unknown {
  if ((fa === null)) {
    return xanAppendFast(reverse(acc), xanT15OnlyFields(fb, null));
  } else {
    const f = head(fa);
    const g = xanT15FieldOfLoop(fb, al_at(f, 0n));
    if ((g === null)) {
      return xanT15MergeFields(tail(fa), fb, cons(f, acc));
    } else if (al_truthy(al_at(g, 1n))) {
      return xanT15MergeFields(tail(fa), xanT15DropKey(fb, al_at(f, 0n)), cons(g, acc));
    } else if ((!(al_equal(al_at(f, 2n), al_at(g, 2n)) && al_equal(al_at(f, 5n), al_at(g, 5n))))) {
      return ("Unmodelled record operation: map-merge joins key " + al_at(f, 0n) + " at two types");
    } else {
      return xanT15MergeFields(tail(fa), xanT15DropKey(fb, al_at(f, 0n)), cons([al_at(f, 0n), al_at(f, 1n), al_at(f, 2n), 0n, al_at(f, 4n), al_at(f, 5n)], acc));
    }
  }
}

/** Copy of a field list. */
// local
function xanT15OnlyFields(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xanT15OnlyFields(tail(fs), cons(head(fs), acc));
  }
}

/** A field list without one key. */
// local
function xanT15DropKey(fs: unknown, k: string): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(al_at(head(fs), 0n), k)) {
    return tail(fs);
  } else {
    return cons(head(fs), xanT15DropKey(tail(fs), k));
  }
}

/** Reassign field indices in key order. */
// local
function xanT15Renumber(fs: unknown, i: bigint, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    return xanT15Renumber(tail(fs), al_wrap((i + 1n)), cons([al_at(f, 0n), al_at(f, 1n), al_at(f, 2n), i, al_at(f, 4n), al_at(f, 5n)], acc));
  }
}

/** Constructor arguments of a merge, in the merged struct's field order. */
// local
function xanT15MergeArgs(fs: unknown, ri: unknown, rj: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const k = al_at(head(fs), 0n);
    const fa = xanT15FieldOf(ri, k);
    const fb = xanT15FieldOf(rj, k);
    const va = ((fa === null) ? null : [xanT15Kacc(ri, fa), sym("__xan_a")]);
    const vb = ((fb === null) ? null : [xanT15Kacc(rj, fb), sym("__xan_b")]);
    const ha = (
      ((fa === null) || al_truthy(al_at(fa, 1n)))
        ? al_bool((!(fa === null)))
        : [xanT15Hacc(ri, fa), sym("__xan_a")]
    );
    const hb = (
      ((fb === null) || al_truthy(al_at(fb, 1n)))
        ? al_bool((!(fb === null)))
        : [xanT15Hacc(rj, fb), sym("__xan_b")]
    );
    const v = ((fb === null) ? va : ((fa === null) ? vb : (al_truthy(al_at(fb, 1n)) ? vb : [sym("if"), hb, vb, va])));
    const h = ((fb === null) ? ha : ((fa === null) ? hb : (al_truthy(al_at(fb, 1n)) ? true : [sym("if"), [sym("or"), hb, ha], true, null])));
    return xanT15MergeArgs(tail(fs), ri, rj, (al_truthy(al_at(head(fs), 1n)) ? cons(v, acc) : cons(h, cons(v, acc))));
  }
}

/**
 * Contract clauses binding a refined record field at a boundary (design 4.7): for each refined field of `subj`'s
 * record, its predicates over the field read, guarded by the presence flag for an optional key.
 */
// local
function xanT15RefClauses(head_2: unknown, ri: unknown, subj: unknown, acc: unknown): unknown {
  return xanT18RecRefClauses(head_2, ri, subj, acc);
}

/** `requires` clauses for every record parameter with refined fields. */
// local
function xanT15ParamRefReqs(ps: unknown, rc: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else if ((pairp(head(ps)) &&
    symbolp(head(head(ps))) &&
    pairp(tail(head(ps))) &&
    stringp(xanT15TyRec(head(tail(head(ps))), rc)))) {
    return xanT15ParamRefReqs(tail(ps), rc, xanT15RefClauses(sym("requires"), ((al_at(rc, 1n)).get(xanT15TyRec(head(tail(head(ps))), rc)) ?? null), head(head(ps)), acc));
  } else {
    return xanT15ParamRefReqs(tail(ps), rc, acc);
  }
}

/** Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix. */
// local
function xanT15SplitTail(tail_2: unknown): unknown {
  const hasRet = (pairp(tail_2) ? (al_truthy(xanArrowSymP(head(tail_2))) ? pairp(tail(tail_2)) : null) : null);
  const r1 = (al_truthy(hasRet) ? tail(tail(tail_2)) : tail_2);
  const hasCap = (pairp(r1) ? (al_truthy(xanCapFormP(head(r1))) ? pairp(tail(r1)) : null) : null);
  return cons(
    xanAppendFast(
      (al_truthy(hasRet) ? [head(tail_2), head(tail(tail_2))] : null),
      (al_truthy(hasCap) ? [head(r1)] : null)
    ),
    (al_truthy(hasCap) ? tail(r1) : r1)
  );
}

/** True for a contract clause head. */
// local
function xanT15ContractP(x: unknown): boolean {
  return (
    pairp(x) &&
    al_bool((!(member(head(x), [sym("requires"), sym("ensures"), sym("decreases")]) === null)))
  );
}

/** Rewrite leading contract clauses (with `result` bound to the return's record kind in `ensures`). */
// local
function xanT15RwContracts(xs: unknown, wenv: unknown, rk: unknown, acc: unknown): unknown {
  if ((!(pairp(xs) && al_truthy(xanT15ContractP(head(xs))) && pairp(tail(xs))))) {
    return [true, reverse(acc), xs];
  } else {
    const cl = head(xs);
    const env2 = (
      al_eq(head(cl), sym("ensures"))
        ? xanT15Wenv(mapPut(al_at(wenv, 0n), sym("result"), (stringp(rk) ? rk : sym("none"))), al_at(wenv, 1n), al_at(wenv, 2n))
        : wenv
    );
    const r = xanT15RwArgs(tail(cl), env2, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else if (al_truthy(xanT15AnyRecK(al_at(r, 2n)))) {
      return xanT15Bad("Unmodelled record operation: record value as a contract");
    } else {
      return xanT15RwContracts(tail(xs), wenv, rk, cons(cons(head(cl), al_at(r, 1n)), acc));
    }
  }
}

/**
 * Rewrite one def: bind its parameters, rewrite contracts and body, add the refinement contracts of record
 * parameters and of a record return, and keep every record value inside record-typed positions.
 */
export function xanT15RecDef(f: unknown, rc: unknown, sigs: unknown): unknown {
  if ((!(al_truthy(xanProperListP(f)) &&
    (xanProperListLen(f) >= 4n) &&
    al_truthy(xanProperListP(nth(2n, f)))))) {
    return xanT15Ok(f, null);
  } else {
    const ps = nth(2n, f);
    const sp = xanT15SplitTail(tail(tail(tail(f))));
    const rt = ((pairp(head(sp)) && al_truthy(xanArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
    const rk = xanT15TyRec(rt, rc);
    const wenv = xanT15Wenv(xanT15BindParams(ps, rc, new Map()), rc, sigs);
    const cr = xanT15RwContracts(tail(sp), wenv, rk, null);
    if ((al_at(cr, 0n) === null)) {
      return cr;
    } else {
      const br = xanT15RwTails(al_at(cr, 2n), wenv, rk, null, null, null);
      if ((al_at(br, 0n) === null)) {
        return br;
      } else if ((al_truthy(xanT15ReckP(al_at(br, 2n))) && (!(al_equal(al_at(br, 2n), rk))))) {
        return xanT15Bad(("Unmodelled record operation: record value returned by " + formatSexp(head(tail(f)))));
      } else if ((stringp(rk) && al_eq(al_at(br, 2n), sym("clo")))) {
        return xanT15Bad(("Unmodelled record operation: record obtained from a closure result returned by " + formatSexp(head(tail(f)))));
      } else {
        const extra = xanT15ParamRefReqs(ps, rc, (
          stringp(rk)
            ? xanT15RefClauses(sym("ensures"), ((al_at(rc, 1n)).get(rk) ?? null), sym("result"), null)
            : null
        ));
        return xanT15Ok(xanAppendFast(
          [head(f), head(tail(f)), ps],
          xanAppendFast(head(sp), xanAppendFast(reverse(extra), xanAppendFast(al_at(cr, 1n), al_at(br, 1n))))
        ), null);
      }
    }
  }
}

/** Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil. */
// local
function xanT15ParamTy(p: unknown): unknown {
  if ((pairp(p) && pairp(tail(p)))) {
    return head(tail(p));
  } else {
    return null;
  }
}

/** Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures). */
// local
function xanT15ParamTys(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if (al_truthy(xanT15Is(head(ps), "&rest"))) {
    return reverse(cons(sym("&rest"), acc));
  } else {
    return xanT15ParamTys(tail(ps), cons(xanT15ParamTy(head(ps)), acc));
  }
}

/** Signatures of a struct declaration's constructor, accessors and functional updaters. */
// local
function xanT15StructSigs(nm: unknown, fields: unknown, sigs: unknown): unknown {
  const ns = stringDowncase(al_str(nm));
  const ftys = xanT15FieldTys(fields, null);
  return xanT15StructAccSigs(ns, nm, fields, mapPut(sigs, ("make-" + ns), [ftys, nm]));
}

/** Field types of struct field specs. */
// local
function xanT15FieldTys(fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else if ((pairp(head(fs)) && pairp(tail(head(fs))))) {
    return xanT15FieldTys(tail(fs), cons(head(tail(head(fs))), acc));
  } else {
    return xanT15FieldTys(tail(fs), cons(null, acc));
  }
}

/** Accessor and updater signatures of each struct field. */
// local
function xanT15StructAccSigs(ns: string, nm: unknown, fields: unknown, sigs: unknown): unknown {
  if ((!pairp(fields))) {
    return sigs;
  } else if ((pairp(head(fields)) && symbolp(head(head(fields))) && pairp(tail(head(fields))))) {
    const fnm = stringDowncase(al_str(head(head(fields))));
    const fty = head(tail(head(fields)));
    return xanT15StructAccSigs(ns, nm, tail(fields), mapPut(mapPut(sigs, (ns + "-" + fnm), [[nm], fty]), (ns + "-with-" + fnm), [[nm, fty], nm]));
  } else {
    return xanT15StructAccSigs(ns, nm, tail(fields), sigs);
  }
}

/** Signatures of every top-level def and struct (records already rewritten to their structs). */
// local
function xanT15CollectSigs(forms: unknown, sigs: unknown): unknown {
  if ((forms === null)) {
    return sigs;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_truthy(xanDefHeadP(head(f))) &&
      (xanProperListLen(f) >= 4n) &&
      al_truthy(xanProperListP(nth(2n, f))))) {
      const hdr = head(tail(f));
      const nm = (pairp(hdr) ? head(hdr) : hdr);
      const sp = xanT15SplitTail(tail(tail(tail(f))));
      const rt = ((pairp(head(sp)) && al_truthy(xanArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
      return xanT15CollectSigs(tail(forms), (
        symbolp(nm)
          ? mapPut(sigs, stringDowncase(al_str(nm)), [xanT15ParamTys(nth(2n, f), null), rt])
          : sigs
      ));
    } else if ((pairp(f) &&
      al_truthy(member(head(f), [sym("struct"), sym("defstruct")])) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))))) {
      return xanT15CollectSigs(tail(forms), xanT15StructSigs(head(tail(f)), tail(tail(f)), sigs));
    } else {
      return xanT15CollectSigs(tail(forms), sigs);
    }
  }
}

/** Rewrite the defs of a member list (impl bodies, trait default methods), leaving other entries alone. */
// local
function xanT15RecMembers(ms: unknown, rc: unknown, sigs: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return [true, reverse(acc), null];
  } else {
    const m = head(ms);
    if ((pairp(m) && al_truthy(xanDefHeadP(head(m))))) {
      const r = xanT15RecDef(m, rc, sigs);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15RecMembers(tail(ms), rc, sigs, cons(al_at(r, 1n), acc));
      }
    } else {
      return xanT15RecMembers(tail(ms), rc, sigs, cons(m, acc));
    }
  }
}

/** Rewrite every def of a program, impl members and trait default methods included. */
// local
function xanT15RecForms(forms: unknown, rc: unknown, sigs: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return [true, reverse(acc), null];
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xanDefHeadP(head(f))))) {
      const r = xanT15RecDef(f, rc, sigs);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15RecForms(tail(forms), rc, sigs, cons(al_at(r, 1n), acc));
      }
    } else if ((pairp(f) && al_truthy(member(head(f), [sym("impl"), sym("trait")])) && pairp(tail(f)))) {
      const skip = (
        (al_eq(head(f), sym("impl")) &&
          pairp(tail(tail(f))) &&
          pairp(nth(2n, f)) &&
          (!(al_truthy(xanDefHeadP(head(nth(2n, f)))))) &&
          (!(al_truthy(xanT15KwP(head(nth(2n, f)))))))
          ? 3n
          : 2n
      );
      const r = xanT15RecMembers(xanT15Dropn(f, skip), rc, sigs, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15RecForms(tail(forms), rc, sigs, cons(xanAppendFast(xanT15Taken(f, skip), al_at(r, 1n)), acc));
      }
    } else {
      return xanT15RecForms(tail(forms), rc, sigs, cons(f, acc));
    }
  }
}

/** First `n` elements of a list. */
export function xanT15Taken(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return null;
  } else {
    return cons(head(xs), xanT15Taken(tail(xs), al_wrap((n - 1n))));
  }
}

/** The list after its first `n` elements. */
export function xanT15Dropn(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return xs;
  } else {
    return xanT15Dropn(tail(xs), al_wrap((n - 1n)));
  }
}

/** A struct field whose record carries refinement predicates is beyond the direct-field boundary (design 4.7). */
// local
function xanT15StructRefRec(forms: unknown, rc: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_truthy(member(head(head(forms)), [sym("struct"), sym("defstruct"), sym("data")])))) {
    const bad = xanT15RefRecIn(tail(tail(head(forms))), rc);
    if ((bad === null)) {
      return xanT15StructRefRec(tail(forms), rc);
    } else {
      return bad;
    }
  } else {
    return xanT15StructRefRec(tail(forms), rc);
  }
}

/** First record struct name with refined fields mentioned in a declaration body. */
// local
function xanT15RefRecIn(stk: unknown, rc: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    return xanT15RefRecIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), rc);
  } else if ((stringp(xanT15TyRec(head(stk), rc)) &&
    al_truthy(xanT15HasPreds(al_at(((al_at(rc, 1n)).get(xanT15TyRec(head(stk), rc)) ?? null), 2n))))) {
    return al_str(head(stk));
  } else {
    return xanT15RefRecIn(tail(stk), rc);
  }
}

/** True when a field list carries any refinement predicate. */
// local
function xanT15HasPreds(fs: unknown): boolean {
  if ((fs === null)) {
    return null;
  } else if ((!(al_at(head(fs), 5n) === null))) {
    return true;
  } else {
    return xanT15HasPreds(tail(fs));
  }
}

/**
 * True when a program mentions a record type at all (a record form or a record alias), so other programs take the
 * untouched fast path.
 */
// local
function xanT15RecordsPresentP(forms: unknown): boolean {
  return xanT15FindRecForm(xanT15StripQuotes(forms));
}

/** A program with quoted data removed (quoted lists are values, never types). */
// local
function xanT15StripQuotes(e: unknown): unknown {
  if ((!pairp(e))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return null;
  } else {
    return cons(xanT15StripQuotes(head(e)), xanT15StripQuotes(tail(e)));
  }
}

/** True when the program defines a function named `record`, whose calls a type rewrite could not tell apart. */
// local
function xanT15DefinesRecordP(forms: unknown): boolean {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_truthy(xanDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    al_truthy(xanT15Is((pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms)))), "record")))) {
    return true;
  } else {
    return xanT15DefinesRecordP(tail(forms));
  }
}

/**
 * Wave-T15 record pass: canonicalize every record type into a synthesized struct, rewrite record operations onto
 * it with the presence and refinement facts of design 4.7, and fail closed outside the modelled subset.
 */
export function xanT15Records(forms: unknown): unknown {
  if ((!al_truthy(xanT15RecordsPresentP(forms)))) {
    return cons(true, forms);
  } else if ((!(xanT15FindSym([forms], "__xan_") === null))) {
    return cons(
      null,
      ("Reserved verifier name is not allowed in source: " + al_str(xanT15FindSym([forms], "__xan_")))
    );
  } else if (al_truthy(xanT15DefinesRecordP(forms))) {
    return cons(null, "Unmodelled record operation: a function named record shadows the record type head");
  } else if ((!(xanT15GenericRecAlias(forms) === null))) {
    return cons(
      null,
      ("Unmodelled record operation: generic record alias " + al_str(xanT15GenericRecAlias(forms)))
    );
  } else {
    const aliases = xanT15CollectAliases(forms, new Map());
    const ra = xanT15RegAliases(mapKeys(aliases), xanT15Rctx(new Map(), new Map(), new Map(), new Map(), aliases, null));
    if ((al_at(ra, 0n) === null)) {
      return cons(null, al_at(ra, 1n));
    } else {
      const tr = xanT15RwTypes(forms, al_at(ra, 2n));
      if ((al_at(tr, 0n) === null)) {
        return cons(null, al_at(tr, 1n));
      } else {
        const rc = al_at(tr, 2n);
        const bad = xanT15StructRefRec(al_at(tr, 1n), rc);
        if ((!(bad === null))) {
          return cons(null, ("Unmodelled record operation: refined record fields inside struct field type " + bad));
        } else {
          const wr = xanT15RecForms(al_at(tr, 1n), rc, xanT15CollectSigs(al_at(tr, 1n), new Map()), null);
          if ((al_at(wr, 0n) === null)) {
            return cons(null, al_at(wr, 1n));
          } else {
            return cons(true, xanAppendFast(xanT15StructDecls(rc), al_at(wr, 1n)));
          }
        }
      }
    }
  }
}

/** First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names). */
// local
function xanT15SpaceIn(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    return xanT15SpaceIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else if (al_truthy(xanT15SpaceSymP(head(stk)))) {
    return head(stk);
  } else {
    return xanT15SpaceIn(tail(stk));
  }
}

/**
 * Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
 * associated type names included.
 */
// local
function xanT15SpaceDecls(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else if ((!(pairp(head(forms)) && pairp(tail(head(forms)))))) {
    return xanT15SpaceDecls(tail(forms));
  } else {
    const f = head(forms);
    const hit = (al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")])) ? xanT15SpaceIn([head(tail(f))]) : (al_eq(head(f), sym("trait")) ? xanT15SpaceIn([head(tail(f)), xanT15AssocNames(tail(tail(f)))]) : (al_eq(head(f), sym("impl")) ? xanT15SpaceIn([head(tail(f)), (pairp(tail(tail(f))) ? nth(2n, f) : null)]) : (al_truthy(xanDefHeadP(head(f))) ? (pairp(head(tail(f))) ? xanT15SpaceIn([tail(head(tail(f)))]) : null) : null))));
    if ((hit === null)) {
      return xanT15SpaceDecls(tail(forms));
    } else {
      return hit;
    }
  }
}

/** Associated type names declared in a trait body. */
// local
function xanT15AssocNames(ms: unknown): unknown {
  if ((!pairp(ms))) {
    return null;
  } else if ((pairp(head(ms)) && al_truthy(xanT15Is(head(head(ms)), ":type")) && pairp(tail(head(ms))))) {
    return cons(head(tail(head(ms))), xanT15AssocNames(tail(ms)));
  } else {
    return xanT15AssocNames(tail(ms));
  }
}

/**
 * Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
 * for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
 */
export function xanT15RecImplErr(forms: unknown): unknown {
  if ((!pairp(forms))) {
    return null;
  } else if ((pairp(head(forms)) && al_eq(head(head(forms)), sym("impl")) && pairp(tail(head(forms))))) {
    const f = head(forms);
    const hdr = (al_truthy(xanT15PimplP(f)) ? nth(2n, f) : head(tail(f)));
    if ((pairp(hdr) && al_truthy(xanT15RecTargetP(tail(hdr))))) {
      return "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
    } else {
      return xanT15RecImplErr(tail(forms));
    }
  } else {
    return xanT15RecImplErr(tail(forms));
  }
}

/** True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form. */
// local
function xanT15RecTargetP(ts: unknown): boolean {
  if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xanT15RecFormP(head(ts)))) {
    return true;
  } else {
    return xanT15RecTargetP(tail(ts));
  }
}

/**
 * Wave-T15 desugar run before the Wave-T9C one: reserved-name checks, then traits (so record arguments reach plain
 * monomorphic defs), then records.
 */
export function xanT15Desugar(forms: unknown): unknown {
  const sp = xanT15SpaceDecls(forms);
  const rs = xanT15FindSym([forms], "__xt15_");
  if ((!(sp === null))) {
    return xanT15SpaceErr(sp);
  } else if ((!(rs === null))) {
    return cons(null, ("Trait error: symbol " + al_str(rs) + " uses the reserved __xt15_ namespace"));
  } else if ((!(xanT15RecImplErr(forms) === null))) {
    return cons(null, xanT15RecImplErr(forms));
  } else {
    return xanLetOk(tf(xanT15Traits(forms))(), xanT15Records(tf));
  }
}

/** Canonical key of a type expression (the reader already case-folds symbols). */
// local
function xanT15Tkey(ty: unknown): string {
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
function xanT15Gt(traits: unknown, mmap: unknown, insts: unknown, pimpls: unknown, gens: unknown, legacy: unknown, assocs: unknown, sigs: unknown): unknown {
  return [traits, mmap, insts, pimpls, gens, legacy, assocs, sigs];
}

/** Header type parameters of a trait form, or nil. */
// local
function xanT15TraitTps(f: unknown): unknown {
  if ((pairp(tail(f)) && pairp(head(tail(f))) && al_truthy(xanProperListP(head(tail(f)))))) {
    return tail(head(tail(f)));
  } else {
    return null;
  }
}

/** True when a trait body declares an associated type. */
// local
function xanT15HasAssocP(ms: unknown): boolean {
  if ((!pairp(ms))) {
    return null;
  } else if ((pairp(head(ms)) && al_truthy(xanT15Is(head(head(ms)), ":type")))) {
    return true;
  } else {
    return xanT15HasAssocP(tail(ms));
  }
}

/** A Wave-T15 trait: two or more parameters, or associated types. */
export function xanT15TraitP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("trait"))
          ? (
            al_truthy(xanProperListP(f))
              ? ((xanProperListLen(xanT15TraitTps(f)) >= 2n) ? true : xanT15HasAssocP(tail(tail(f))))
              : null
          )
          : null
      )
      : null
  );
}

/** A generic header with a `:where` tail. */
// local
function xanT15WhereHdrP(hdr: unknown): boolean {
  return (
    pairp(hdr)
      ? (
        al_truthy(xanProperListP(hdr))
          ? al_bool((!(member(sym(":where"), tail(hdr)) === null)))
          : null
      )
      : null
  );
}

/** Program-level presence test for the trait pass. */
// local
function xanT15TraitsPresentP(forms: unknown): boolean {
  if ((forms === null)) {
    return null;
  } else if (al_truthy(xanT15TraitP(head(forms)))) {
    return true;
  } else if ((pairp(head(forms)) &&
    al_truthy(xanDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    al_truthy(xanT15WhereHdrP(head(tail(head(forms))))))) {
    return true;
  } else {
    return xanT15TraitsPresentP(tail(forms));
  }
}

/** Shared parameterized-impl rule (design 2.2). */
export function xanT15PimplP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            al_truthy(xanProperListP(f))
              ? (
                (xanProperListLen(f) >= 3n)
                  ? (() => {
                    const y = nth(2n, f);
                    return (
                      pairp(y)
                        ? (
                          al_truthy(xanProperListP(y))
                            ? (
                              symbolp(head(y)) &&
                              (
                                al_bool((!(head(y) === null))) &&
                                (al_bool((!al_truthy(xanDefHeadP(head(y))))) && al_bool((!al_truthy(xanT15KwP(head(y))))))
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
function xanT15ChkTvars(xs: unknown, seen: ReadonlyMap<string, boolean>, what: string): unknown {
  if ((xs === null)) {
    return cons(true, null);
  } else if ((!(symbolp(head(xs)) && (!(head(xs) === null))))) {
    return cons(null, ("Type error: malformed type parameter in " + what));
  } else if (al_truthy(xanT15SpaceSymP(head(xs)))) {
    return xanT15SpaceErr(head(xs));
  } else if (al_truthy(xanT15KwP(head(xs)))) {
    return cons(null, ("Type error: keyword " + al_str(head(xs)) + " is not a type parameter"));
  } else if (seen.has(al_str(head(xs)))) {
    return cons(null, ("Trait error: " + what + " declares type parameter " + al_str(head(xs)) + " twice"));
  } else {
    return xanT15ChkTvars(tail(xs), mapPut(seen, al_str(head(xs)), true), what);
  }
}

/** True when a symbol occurs in a type outside every projection argument. */
// local
function xanT15MentionsP(ty: unknown, v: string, assocs: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_equal(al_str(ty), v);
  } else if ((!pairp(ty))) {
    return null;
  } else if ((symbolp(head(ty)) && assocs.has(al_str(head(ty))))) {
    return null;
  } else {
    return xanT15MentionsListP(tail(ty), v, assocs);
  }
}

/** xan-t15-mentions-p over a list of types. */
// local
function xanT15MentionsListP(xs: unknown, v: string, assocs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xanT15MentionsP(head(xs), v, assocs))) {
    return true;
  } else {
    return xanT15MentionsListP(tail(xs), v, assocs);
  }
}

/**
 * Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
 * `#(name params ret tail default)`.
 */
// local
function xanT15ParseMethod(m: unknown): unknown {
  const isDef = xanDefHeadP(head(m));
  const nm = (al_truthy(isDef) ? head(tail(m)) : head(m));
  const ps = (al_truthy(isDef) ? nth(2n, m) : head(tail(m)));
  const rest = (al_truthy(isDef) ? tail(tail(tail(m))) : tail(tail(m)));
  const rt = (
    (pairp(rest) && al_truthy(xanArrowSymP(head(rest))) && pairp(tail(rest)))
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
function xanT15AddTrait(f: unknown, gt: unknown): unknown {
  const nm = stringDowncase(al_str(head(head(tail(f)))));
  const tps = xanT15TraitTps(f);
  return xanLetOk(
    (_n(
      (
        al_truthy(xanT15SpaceSymP(head(head(tail(f)))))
          ? xanT15SpaceErr(head(head(tail(f))))
          : cons(true, null)
      )
    ))(
      _p(xanT15ChkTvars(tps, new Map(), ("trait " + nm))),
      body(xanT15TraitBody(tail(tail(f)), new Map(), null, null, null))
    ),
    (() => {
      const assocs = al_at(body, 0n);
      const methods = al_at(body, 1n);
      const supers = al_at(body, 2n);
      return xanLetOk(
        (_m(xanT15ChkMethods(methods, tps, assocs, nm)))(
          _s(xanT15ChkSupers(supers, tps, nm)),
          _c(
            (() => {
              const mc = xanT15NameClash(xanT15Mnames(methods, null), al_at(gt, 1n));
              const ac = xanT15NameClash(mapKeys(assocs), al_at(gt, 6n));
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
          xanT15Gt(mapPut(al_at(gt, 0n), nm, [nm, xanT15Strs(tps), assocs, methods, supers]), xanT15RegMethods(methods, nm, al_at(gt, 1n)), al_at(gt, 2n), al_at(gt, 3n), al_at(gt, 4n), al_at(gt, 5n), xanT15RegAssocs(mapKeys(assocs), nm, al_at(gt, 6n)), al_at(gt, 7n))
        )
      );
    })()
  );
}

/** Names of a symbol list as strings. */
// local
function xanT15Strs(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(al_str(head(xs)), xanT15Strs(tail(xs)));
  }
}

/** Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds). */
// local
function xanT15TraitBody(ms: unknown, assocs: unknown, methods: unknown, supers: unknown, err: unknown): unknown {
  if ((!pairp(ms))) {
    return cons(true, [assocs, reverse(methods), supers]);
  } else if (al_truthy(xanT15Is(head(ms), ":super"))) {
    if ((!pairp(tail(ms)))) {
      return cons(null, "Trait error: :super needs a supertrait");
    } else {
      return xanT15TraitBody(tail(tail(ms)), assocs, methods, xanT15SuperList(head(tail(ms))), err);
    }
  } else if ((pairp(head(ms)) && al_truthy(xanT15Is(head(head(ms)), ":type")))) {
    const d = head(ms);
    if ((!(pairp(tail(d)) && symbolp(head(tail(d))) && (!(head(tail(d)) === null))))) {
      return cons(null, "Trait error: malformed associated type");
    } else if (al_truthy(xanT15SpaceSymP(head(tail(d))))) {
      return xanT15SpaceErr(head(tail(d)));
    } else if (assocs.has(al_str(head(tail(d))))) {
      return cons(null, ("Trait error: associated type " + al_str(head(tail(d))) + " declared twice"));
    } else {
      return xanT15TraitBody(tail(ms), mapPut(assocs, al_str(head(tail(d))), xanT15Strs(tail(tail(d)))), methods, supers, err);
    }
  } else if ((pairp(head(ms)) && symbolp(head(head(ms))) && al_truthy(xanProperListP(head(ms))))) {
    return xanT15TraitBody(tail(ms), assocs, cons(xanT15ParseMethod(head(ms)), methods), supers, err);
  } else {
    return cons(null, "Trait error: malformed trait entry");
  }
}

/** Normalize a `:super` spec to a list of `(Super tp ...)` forms. */
// local
function xanT15SuperList(sv: unknown): unknown {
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
function xanT15ChkMethods(ms: unknown, tps: unknown, assocs: unknown, tn: string): unknown {
  if ((ms === null)) {
    return cons(true, null);
  } else if (al_truthy(xanT9cReservedNameP(stringToSymbol(al_at(head(ms), 0n))))) {
    return cons(null, ("Trait error: method name " + al_at(head(ms), 0n) + " is reserved"));
  } else {
    const miss = xanT15FirstUnmentioned(tps, head(ms), assocs);
    if ((miss === null)) {
      return xanT15ChkMethods(tail(ms), tps, assocs, tn);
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
function xanT15FirstUnmentioned(tps: unknown, m: unknown, assocs: unknown): unknown {
  if ((tps === null)) {
    return null;
  } else if ((al_truthy(xanT15MentionsListP(xanT15ParamTys(al_at(m, 1n), null), al_str(head(tps)), assocs)) ||
    al_truthy(xanT15MentionsP(al_at(m, 2n), al_str(head(tps)), assocs)))) {
    return xanT15FirstUnmentioned(tail(tps), m, assocs);
  } else {
    return al_str(head(tps));
  }
}

/** Every supertrait argument is one of the declaring trait's parameters. */
// local
function xanT15ChkSupers(ss: unknown, tps: unknown, tn: string): unknown {
  if ((ss === null)) {
    return cons(true, null);
  } else if ((!(pairp(head(ss)) && symbolp(head(head(ss))) && al_truthy(xanT15AllIn(tail(head(ss)), tps))))) {
    return cons(null, ("Trait error: malformed supertrait of " + tn));
  } else {
    return xanT15ChkSupers(tail(ss), tps, tn);
  }
}

/** True when every element of `xs` is a member of `ys`. */
// local
function xanT15AllIn(xs: unknown, ys: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(member(head(xs), ys))) {
    return xanT15AllIn(tail(xs), ys);
  } else {
    return null;
  }
}

/** Register a trait's method names. */
// local
function xanT15RegMethods(ms: unknown, tn: string, mmap: unknown): unknown {
  if ((ms === null)) {
    return mmap;
  } else {
    return xanT15RegMethods(tail(ms), tn, mapPut(mmap, al_at(head(ms), 0n), tn));
  }
}

/** First name already registered by another trait (methods and associated types share one namespace per kind). */
// local
function xanT15NameClash(names: unknown, m: ReadonlyMap<string, string>): unknown {
  if ((names === null)) {
    return null;
  } else if (m.has(head(names))) {
    return head(names);
  } else {
    return xanT15NameClash(tail(names), m);
  }
}

/** Method names of a method record list. */
// local
function xanT15Mnames(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xanT15Mnames(tail(ms), cons(al_at(head(ms), 0n), acc));
  }
}

/** Register a trait's associated type names. */
// local
function xanT15RegAssocs(ks: unknown, tn: string, amap: unknown): unknown {
  if ((ks === null)) {
    return amap;
  } else {
    return xanT15RegAssocs(tail(ks), tn, mapPut(amap, head(ks), tn));
  }
}

/** Substitute type variables (a string-keyed map to types) in a type. */
export function xanT15Tsubst(ty: unknown, bm: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && bm.has(al_str(ty)))) {
    return (bm.get(al_str(ty)) ?? null);
  } else if ((!pairp(ty))) {
    return ty;
  } else if (al_eq(head(ty), sym("quote"))) {
    return ty;
  } else {
    return cons(xanT15Tsubst(head(ty), bm), xanT15TsubstList(tail(ty), bm));
  }
}

/** xan-t15-tsubst over a list. */
// local
function xanT15TsubstList(xs: unknown, bm: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xanT15Tsubst(head(xs), bm), xanT15TsubstList(tail(xs), bm));
  }
}

/** An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1). */
// local
function xanT15WildP(aty: unknown): boolean {
  return ((aty === null) ? true : al_or(xanT15Is(aty, "any"), () => al_eq(aty, 0n)));
}

/**
 * Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
 * constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
 */
export function xanT15Match(pty: unknown, aty: unknown, vars: unknown, bm: unknown, assocs: unknown): unknown {
  if (al_truthy(xanT15WildP(aty))) {
    return cons(true, bm);
  } else if ((symbolp(pty) && (!(pty === null)) && al_truthy(member(al_str(pty), vars)))) {
    if ((!bm.has(al_str(pty)))) {
      return cons(true, mapPut(bm, al_str(pty), aty));
    } else if (al_equal(xanT15Tkey((bm.get(al_str(pty)) ?? null)), xanT15Tkey(aty))) {
      return cons(true, bm);
    } else {
      return cons(null, bm);
    }
  } else if ((pairp(pty) && symbolp(head(pty)) && assocs.has(al_str(head(pty))))) {
    return cons(true, bm);
  } else if ((symbolp(pty) && (!(pty === null)) && assocs.has(al_str(pty)))) {
    return cons(true, bm);
  } else if ((!pairp(pty))) {
    return cons(al_equal(xanT15Tkey(pty), xanT15Tkey(aty)), bm);
  } else if ((symbolp(aty) && al_truthy(xanT15Is(aty, stringDowncase(al_str(head(pty))))))) {
    return cons(true, bm);
  } else if ((!(pairp(aty) &&
    al_truthy(xanProperListP(aty)) &&
    al_eq(head(aty), head(pty)) &&
    (xanProperListLen(aty) === xanProperListLen(pty))))) {
    return cons(null, bm);
  } else {
    return xanT15MatchList(tail(pty), tail(aty), vars, bm, assocs);
  }
}

/** xan-t15-match over two equal-length lists. */
// local
function xanT15MatchList(ps: unknown, as: unknown, vars: unknown, bm: unknown, assocs: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(true, bm);
  } else {
    const r = xanT15Match(head(ps), head(as), vars, bm, assocs);
    if ((head(r) === null)) {
      return r;
    } else {
      return xanT15MatchList(tail(ps), tail(as), vars, tail(r), assocs);
    }
  }
}

/** Most normalization steps one top-level form may spend (design 2.6 step 7). */
// local
function xanT15Budget(): unknown {
  return 4096n;
}

/**
 * Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
 * Unresolvable projections fail closed; the step budget bounds cyclic bindings.
 */
export function xanT15Norm(ty: unknown, gt: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return cons(null, "Type error: trait resolution exceeded its work budget");
  } else if ((!pairp(ty))) {
    return cons(true, ty);
  } else if (al_eq(head(ty), sym("quote"))) {
    return cons(true, ty);
  } else {
    const args = xanT15NormList(tail(ty), gt, al_wrap((fuel - 1n)), null);
    if ((head(args) === null)) {
      return args;
    } else if ((symbolp(head(ty)) && (al_at(gt, 6n)).has(al_str(head(ty))))) {
      const b = xanT15ProjBinding(al_str(head(ty)), tail(args), gt);
      if ((head(b) === null)) {
        return b;
      } else {
        return xanT15Norm(tail(b), gt, al_wrap((fuel - 8n)));
      }
    } else {
      return cons(true, cons(head(ty), tail(args)));
    }
  }
}

/** xan-t15-norm over a list of types. */
// local
function xanT15NormList(xs: unknown, gt: unknown, fuel: bigint, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(true, reverse(acc));
  } else {
    const r = xanT15Norm(head(xs), gt, fuel);
    if ((head(r) === null)) {
      return r;
    } else {
      return xanT15NormList(tail(xs), gt, fuel, cons(tail(r), acc));
    }
  }
}

/** The binding of associated type `a` at a concrete tuple, through the instance table. */
// local
function xanT15ProjBinding(a: string, tuple_2: unknown, gt: unknown): unknown {
  const tn = ((al_at(gt, 6n)).get(a) ?? null);
  const inst = xanT15FindInst(tn, tuple_2, gt);
  if ((inst === null)) {
    return cons(null, ("Type error: projection (" + a + " " + xanT15TupleText(tuple_2) + ") has no impl"));
  } else {
    return cons(true, al_map_get_or(al_at(inst, 3n), a, null));
  }
}

/** Space-separated type keys of a tuple. */
// local
function xanT15TupleText(tuple_2: unknown): string {
  if ((tuple_2 === null)) {
    return "";
  } else if ((tail(tuple_2) === null)) {
    return xanT15Tkey(head(tuple_2));
  } else {
    return (xanT15Tkey(head(tuple_2)) + " " + xanT15TupleText(tail(tuple_2)));
  }
}

/** Instance of trait `tn` at an exact tuple, or nil. */
export function xanT15FindInst(tn: string, tuple_2: unknown, gt: unknown): unknown {
  return xanT15FindInstLoop(al_map_get_or(al_at(gt, 2n), tn, null), xanT15Tkey(tuple_2));
}

/** Loop of xan-t15-find-inst. */
// local
function xanT15FindInstLoop(is: unknown, k: string): unknown {
  if ((is === null)) {
    return null;
  } else if (al_equal(xanT15Tkey(al_at(head(is), 1n)), k)) {
    return head(is);
  } else {
    return xanT15FindInstLoop(tail(is), k);
  }
}

/** Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type). */
// local
function xanT15ImplMembers(ms: unknown, defs: unknown, binds: unknown, tn: string): unknown {
  if ((!pairp(ms))) {
    return cons(true, [defs, binds]);
  } else if ((pairp(head(ms)) &&
    al_truthy(xanDefHeadP(head(head(ms)))) &&
    pairp(tail(head(ms))) &&
    symbolp(head(tail(head(ms)))))) {
    const mn = stringDowncase(al_str(head(tail(head(ms)))));
    if (defs.has(mn)) {
      return cons(null, ("Impl error: method " + mn + " defined twice in an impl of " + tn));
    } else {
      return xanT15ImplMembers(tail(ms), mapPut(defs, mn, head(ms)), binds, tn);
    }
  } else if ((pairp(head(ms)) &&
    al_truthy(xanT15Is(head(head(ms)), ":type")) &&
    (xanProperListLen(head(ms)) === 3n) &&
    symbolp(head(tail(head(ms)))))) {
    const an = al_str(head(tail(head(ms))));
    if (binds.has(an)) {
      return cons(null, ("Impl error: associated type " + an + " bound twice in an impl of " + tn));
    } else {
      return xanT15ImplMembers(tail(ms), defs, mapPut(binds, an, nth(2n, head(ms))), tn);
    }
  } else {
    return cons(null, ("Impl error: malformed impl member in an impl of " + tn));
  }
}

/** Every method is defined or defaulted, every defined name is a method, and every associated type is bound once. */
// local
function xanT15ChkImpl(tr: unknown, defs: unknown, binds: unknown, what: string): unknown {
  const missing = xanT15MissingMethod(al_at(tr, 3n), defs);
  const unknown = xanT15UnknownKey(mapKeys(defs), xanT15MethodNames(al_at(tr, 3n), new Map()));
  const unbound = xanT15UnknownKey(mapKeys(al_at(tr, 2n)), binds);
  const stray = xanT15UnknownKey(mapKeys(binds), al_at(tr, 2n));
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
function xanT15MissingMethod(ms: unknown, defs: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((defs.has(al_at(head(ms), 0n)) || (!(al_at(head(ms), 4n) === null)))) {
    return xanT15MissingMethod(tail(ms), defs);
  } else {
    return al_at(head(ms), 0n);
  }
}

/** Method names as a set. */
// local
function xanT15MethodNames(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xanT15MethodNames(tail(ms), mapPut(acc, al_at(head(ms), 0n), true));
  }
}

/** First key absent from a map. */
// local
function xanT15UnknownKey(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (m.has(head(ks))) {
    return xanT15UnknownKey(tail(ks), m);
  } else {
    return head(ks);
  }
}

/** An impl target: a non-space type name or a symbol-headed type, never a structural record. */
// local
function xanT15TargetBad(ts: unknown): unknown {
  if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xanT15SpaceSymP(head(ts)))) {
    return ("Type error: type name |" + al_str(head(ts)) + "| is reserved: names may not start with a space");
  } else if (al_truthy(xanT15RecFormP(head(ts)))) {
    return "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
  } else if ((!((symbolp(head(ts)) && (!(head(ts) === null)) && (!al_truthy(xanT15KwP(head(ts))))) ||
    (pairp(head(ts)) && al_truthy(xanProperListP(head(ts))) && symbolp(head(head(ts))))))) {
    return "Impl error: malformed impl target";
  } else {
    return xanT15TargetBad(tail(ts));
  }
}

/** Collect one concrete impl of a Wave-T15 trait as an instance. */
// local
function xanT15AddCimpl(f: unknown, gt: unknown): unknown {
  const tn = stringDowncase(al_str(head(head(tail(f)))));
  const tr = ((al_at(gt, 0n)).get(tn) ?? null);
  const tuple_2 = tail(head(tail(f)));
  if ((!(xanProperListLen(tuple_2) === xanProperListLen(al_at(tr, 1n))))) {
    return cons(
      null,
      ("Type error: trait " + tn + " expects " + al_str(xanProperListLen(al_at(tr, 1n))) + " type arguments, got " + al_str(xanProperListLen(tuple_2)))
    );
  } else if ((!(xanT15TargetBad(tuple_2) === null))) {
    return cons(null, xanT15TargetBad(tuple_2));
  } else {
    return xanLetOk(
      (mb(xanT15ImplMembers(tail(tail(f)), new Map(), new Map(), tn)))(_c(xanT15ChkImpl(tr, al_at(mb, 0n), al_at(mb, 1n), xanT15TupleText(tuple_2)))),
      cons(
        true,
        xanT15Gt(al_at(gt, 0n), al_at(gt, 1n), mapPut(al_at(gt, 2n), tn, xanAppendFast(
          al_map_get_or(al_at(gt, 2n), tn, null),
          [[tn, tuple_2, al_at(mb, 0n), al_at(mb, 1n), sym("concrete")]]
        )), al_at(gt, 3n), al_at(gt, 4n), al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n))
      )
    );
  }
}

/** Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`. */
// local
function xanT15Pdecls(ds: unknown, acc: unknown): unknown {
  if ((!pairp(ds))) {
    return reverse(acc);
  } else if (pairp(head(ds))) {
    return xanT15Pdecls(tail(ds), cons(xanT15Strs(head(ds)), acc));
  } else {
    return xanT15Pdecls(tail(ds), cons([al_str(head(ds))], acc));
  }
}

/** Every impl variable occurring in a pattern list, in order (so repeats are visible). */
// local
function xanT15PatVars(ps: unknown, vars: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)) && al_truthy(member(al_str(head(ps)), vars)))) {
    return xanT15PatVars(tail(ps), vars, cons(al_str(head(ps)), acc));
  } else if (pairp(head(ps))) {
    return xanT15PatVars(tail(ps), vars, xanT15PatVars(tail(head(ps)), vars, acc));
  } else {
    return xanT15PatVars(tail(ps), vars, acc);
  }
}

/** First repeated element of a list. */
// local
function xanT15FirstDup(xs: unknown, seen: ReadonlyMap<string, boolean>): unknown {
  if ((xs === null)) {
    return null;
  } else if (seen.has(head(xs))) {
    return head(xs);
  } else {
    return xanT15FirstDup(tail(xs), mapPut(seen, head(xs), true));
  }
}

/** True when some pattern position is not a bare impl variable. */
// local
function xanT15AnchoredP(ps: unknown, vars: unknown): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if ((symbolp(head(ps)) && al_truthy(member(al_str(head(ps)), vars)))) {
    return xanT15AnchoredP(tail(ps), vars);
  } else {
    return true;
  }
}

/** Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables. */
// local
function xanT15AddPimpl(f: unknown, gt: unknown): unknown {
  const head_2 = nth(2n, f);
  const tn = stringDowncase(al_str(head(head_2)));
  const tr = ((al_at(gt, 0n)).get(tn) ?? null);
  const decls = xanT15Pdecls(head(tail(f)), null);
  const vars = xanT15MapCar(decls);
  const pats = tail(head_2);
  return xanLetOk(
    (_v(xanT15ChkTvars(xanT15Syms(vars), new Map(), ("an impl of " + tn))))(mb(xanT15ImplMembers(xanT15Dropn(f, 3n), new Map(), new Map(), tn))),
    ((!(xanProperListLen(pats) === xanProperListLen(al_at(tr, 1n)))) ? cons(
      null,
      ("Type error: trait " + tn + " expects " + al_str(xanProperListLen(al_at(tr, 1n))) + " type arguments, got " + al_str(xanProperListLen(pats)))
    ) : ((!(xanT15TargetBad(pats) === null)) ? cons(null, xanT15TargetBad(pats)) : ((!(xanT15FirstDup(xanT15PatVars(pats, vars, null), new Map()) === null)) ? cons(
      null,
      ("Impl error: impl variable " + xanT15FirstDup(xanT15PatVars(pats, vars, null), new Map()) + " occurs twice in the target of trait " + tn)
    ) : ((!(al_truthy(xanT15AnchoredP(pats, vars)))) ? cons(null, ("Impl error: impl of " + tn + " must anchor at least one position")) : xanLetOk(
      (_c(xanT15ChkImpl(tr, al_at(mb, 0n), al_at(mb, 1n), xanT15TupleText(pats))))(),
      cons(
        true,
        xanT15Gt(al_at(gt, 0n), al_at(gt, 1n), al_at(gt, 2n), mapPut(al_at(gt, 3n), tn, cons([tn, decls, pats, al_at(mb, 0n), al_at(mb, 1n)], al_map_get_or(al_at(gt, 3n), tn, null))), al_at(gt, 4n), al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n))
      )
    )))))
  );
}

/** First elements of a list of lists. */
// local
function xanT15MapCar(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(head(head(xs)), xanT15MapCar(tail(xs)));
  }
}

/** Strings as symbols. */
// local
function xanT15Syms(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(stringToSymbol(head(xs)), xanT15Syms(tail(xs)));
  }
}

/** Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold. */
// local
function xanT15PimplTry(pi: unknown, tuple_2: unknown, gt: unknown): unknown {
  const vars = xanT15MapCar(al_at(pi, 1n));
  const m = xanT15MatchList(al_at(pi, 2n), tuple_2, vars, new Map(), new Map());
  if (((head(m) === null) ||
    (!(al_truthy(xanT15AllBound(vars, tail(m))))) ||
    (!(al_truthy(xanT15BoundsOk(al_at(pi, 1n), tail(m), gt)))))) {
    return null;
  } else {
    return [
      al_at(pi, 0n),
      tuple_2,
      xanT15SubstDefs(mapKeys(al_at(pi, 3n)), al_at(pi, 3n), tail(m), new Map()),
      xanT15SubstBinds(mapKeys(al_at(pi, 4n)), al_at(pi, 4n), tail(m), new Map()),
      sym("param")
    ];
  }
}

/** True when every variable is bound. */
// local
function xanT15AllBound(vars: unknown, bm: unknown): boolean {
  if ((vars === null)) {
    return true;
  } else if (bm.has(head(vars))) {
    return xanT15AllBound(tail(vars), bm);
  } else {
    return null;
  }
}

/** Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances. */
// local
function xanT15BoundsOk(decls: unknown, bm: unknown, gt: unknown): boolean {
  if ((decls === null)) {
    return true;
  } else if (al_truthy(xanT15HasAll(tail(head(decls)), (bm.get(head(head(decls))) ?? null), gt))) {
    return xanT15BoundsOk(tail(decls), bm, gt);
  } else {
    return null;
  }
}

/** True when a type implements every listed single-parameter trait. */
// local
function xanT15HasAll(trs: unknown, ty: unknown, gt: unknown): boolean {
  if ((trs === null)) {
    return true;
  } else if (al_truthy(xanT15HasImpl1(head(trs), ty, gt))) {
    return xanT15HasAll(tail(trs), ty, gt);
  } else {
    return null;
  }
}

/**
 * True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
 * parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
 */
export function xanT15HasImpl1(tn: string, ty: unknown, gt: unknown): boolean {
  return (
    al_bool((!(member(xanT15Tkey(ty), al_map_get_or(al_at(gt, 5n), tn, null)) === null))) ||
    al_bool((!(xanT15FindInst(tn, [ty], gt) === null)))
  );
}

/** Substitute impl variables in the parameter and return annotations of every member def. */
// local
function xanT15SubstDefs(ks: unknown, defs: unknown, bm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xanT15SubstDefs(tail(ks), defs, bm, mapPut(acc, head(ks), xanT15SubstDef((defs.get(head(ks)) ?? null), bm)));
  }
}

/** Substitute impl variables in the bound types of associated types. */
// local
function xanT15SubstBinds(ks: unknown, binds: unknown, bm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xanT15SubstBinds(tail(ks), binds, bm, mapPut(acc, head(ks), xanT15Tsubst((binds.get(head(ks)) ?? null), bm)));
  }
}

/** Substitute type variables in a def's annotations (value symbols of the same spelling are untouched). */
export function xanT15SubstDef(d: unknown, bm: unknown): unknown {
  return xanT15MapAnnots(d, ((ty) => {
    return xanT15Tsubst(ty, bm);
  }));
}

/**
 * Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
 * lambda parameters and returns in the body.
 */
export function xanT15MapAnnots(d: unknown, fn: unknown): unknown {
  const sp = xanT15SplitTail(tail(tail(tail(d))));
  return xanAppendFast(
    [head(d), head(tail(d)), xanT15MaParams(nth(2n, d), fn)],
    xanAppendFast(xanT15MaPrefix(head(sp), fn), xanT15MaBodyList(tail(sp), fn))
  );
}

/** Map the `-> R` part of a def prefix. */
// local
function xanT15MaPrefix(pre: unknown, fn: unknown): unknown {
  if ((pairp(pre) && al_truthy(xanArrowSymP(head(pre))) && pairp(tail(pre)))) {
    return cons(head(pre), cons(fn(head(tail(pre))), tail(tail(pre))));
  } else {
    return pre;
  }
}

/** Map the types of a parameter list. */
// local
function xanT15MaParams(ps: unknown, fn: unknown): unknown {
  if ((!pairp(ps))) {
    return ps;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return cons(
      cons(head(head(ps)), cons(fn(head(tail(head(ps)))), tail(tail(head(ps))))),
      xanT15MaParams(tail(ps), fn)
    );
  } else {
    return cons(head(ps), xanT15MaParams(tail(ps), fn));
  }
}

/** Map the annotations of a list of body forms. */
// local
function xanT15MaBodyList(xs: unknown, fn: unknown): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    return cons(xanT15MaBody(head(xs), fn), xanT15MaBodyList(tail(xs), fn));
  }
}

/** Map the annotations of one body form. */
// local
function xanT15MaBody(e: unknown, fn: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xanProperListP(e))))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return e;
  } else if ((al_truthy(member(head(e), [sym("let"), sym("let*")])) &&
    pairp(tail(e)) &&
    al_truthy(xanProperListP(head(tail(e)))))) {
    return cons(head(e), cons(xanT15MaBinders(head(tail(e)), fn), xanT15MaBodyList(tail(tail(e)), fn)));
  } else if ((al_eq(head(e), sym("lambda")) && pairp(tail(e)) && al_truthy(xanProperListP(head(tail(e)))))) {
    return cons(
      sym("lambda"),
      cons(
        xanT15MaParams(head(tail(e)), fn),
        (
          (pairp(tail(tail(e))) && al_truthy(xanArrowSymP(nth(2n, e))) && pairp(tail(tail(tail(e)))))
            ? cons(nth(2n, e), cons(fn(nth(3n, e)), xanT15MaBodyList(tail(tail(tail(tail(e)))), fn)))
            : xanT15MaBodyList(tail(tail(e)), fn)
        )
      )
    );
  } else {
    return cons(head(e), xanT15MaBodyList(tail(e), fn));
  }
}

/** Map typed let binders. */
// local
function xanT15MaBinders(bs: unknown, fn: unknown): unknown {
  if ((!pairp(bs))) {
    return bs;
  } else if ((pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs)))))) {
    return cons(
      cons([head(head(head(bs))), fn(head(tail(head(head(bs)))))], xanT15MaBodyList(tail(head(bs)), fn)),
      xanT15MaBinders(tail(bs), fn)
    );
  } else {
    return cons(xanT15MaBodyList(head(bs), fn), xanT15MaBinders(tail(bs), fn));
  }
}

/** Two impl target positions unify (a bare impl variable unifies with anything). */
// local
function xanT15UnifyPos(p: unknown, q: unknown, vp: unknown, vq: unknown): boolean {
  if ((symbolp(p) && (!(p === null)) && al_truthy(member(al_str(p), vp)))) {
    return true;
  } else if ((symbolp(q) && (!(q === null)) && al_truthy(member(al_str(q), vq)))) {
    return true;
  } else if ((pairp(p) &&
    pairp(q) &&
    al_eq(head(p), head(q)) &&
    (xanProperListLen(p) === xanProperListLen(q)))) {
    return xanT15UnifyList(tail(p), tail(q), vp, vq);
  } else {
    return al_equal(xanT15Tkey(p), xanT15Tkey(q));
  }
}

/** xan-t15-unify-pos over two equal-length position lists. */
// local
function xanT15UnifyList(ps: unknown, qs: unknown, vp: unknown, vq: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else if (al_truthy(xanT15UnifyPos(head(ps), head(qs), vp, vq))) {
    return xanT15UnifyList(tail(ps), tail(qs), vp, vq);
  } else {
    return null;
  }
}

/** Coherence (design 2.5): no two impls of one trait may have unifying target tuples. */
// local
function xanT15ChkOverlap(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    const tn = head(tns);
    const pats = xanAppendFast(
      xanT15InstPats(al_map_get_or(al_at(gt, 2n), tn, null), null),
      xanT15PimplPats(al_map_get_or(al_at(gt, 3n), tn, null), null)
    );
    const bad = xanT15FirstOverlap(pats);
    if ((bad === null)) {
      return xanT15ChkOverlap(tail(tns), gt);
    } else {
      return cons(null, ("Impl error: overlapping impls of trait " + tn + " for " + bad));
    }
  }
}

/** Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern). */
// local
function xanT15InstPats(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else if (al_eq(al_at(head(is), 4n), sym("concrete"))) {
    return xanT15InstPats(tail(is), cons(cons(al_at(head(is), 1n), null), acc));
  } else {
    return xanT15InstPats(tail(is), acc);
  }
}

/** Parameterized impl targets as `(patterns . vars)`. */
// local
function xanT15PimplPats(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xanT15PimplPats(tail(ps), cons(cons(al_at(head(ps), 2n), xanT15MapCar(al_at(head(ps), 1n))), acc));
  }
}

/** First overlapping pair, described as `<t1> and <t2>`. */
// local
function xanT15FirstOverlap(pats: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else {
    const hit = xanT15OverlapWith(head(pats), tail(pats));
    if ((hit === null)) {
      return xanT15FirstOverlap(tail(pats));
    } else {
      return hit;
    }
  }
}

/** Overlap of one target with any later one. */
// local
function xanT15OverlapWith(p: unknown, qs: unknown): unknown {
  if ((qs === null)) {
    return null;
  } else if (al_truthy(xanT15UnifyList(head(p), head(head(qs)), tail(p), tail(head(qs))))) {
    return ("(" + xanT15TupleText(head(p)) + ") and (" + xanT15TupleText(head(head(qs))) + ")");
  } else {
    return xanT15OverlapWith(p, tail(qs));
  }
}

/** A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection. */
// local
function xanT15ModelledTyP(ty: unknown): boolean {
  if (symbolp(ty)) {
    return al_bool((!(al_truthy(xanSymBangP(ty)) || al_truthy(xanT15Is(ty, "fn")))));
  } else if ((!(pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty))))) {
    return null;
  } else if ((al_truthy(xanT15Is(head(ty), "fn")) ||
    al_truthy(xanSymBangP(head(ty))) ||
    al_eq(head(ty), sym("quote")))) {
    return null;
  } else {
    return xanT15ModelledListP(tail(ty));
  }
}

/** xan-t15-modelled-ty-p over type arguments. */
// local
function xanT15ModelledListP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else if (al_truthy(xanT15ModelledTyP(head(xs)))) {
    return xanT15ModelledListP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
 * modelled and meeting their declared bounds).
 */
// local
function xanT15ChkInsts(is: unknown, gt: unknown): unknown {
  if ((is === null)) {
    return cons(true, null);
  } else {
    const inst = head(is);
    const tr = ((al_at(gt, 0n)).get(al_at(inst, 0n)) ?? null);
    return xanLetOk(
      (_s(xanT15ChkInstSupers(al_at(tr, 4n), tr, inst, gt)))(_b(xanT15ChkInstBinds(mapKeys(al_at(tr, 2n)), tr, inst, gt))),
      xanT15ChkInsts(tail(is), gt)
    );
  }
}

/** Supertrait obligations of one instance. */
// local
function xanT15ChkInstSupers(ss: unknown, tr: unknown, inst: unknown, gt: unknown): unknown {
  if ((ss === null)) {
    return cons(true, null);
  } else {
    const sup = stringDowncase(al_str(head(head(ss))));
    const bm = xanT15ZipMap(al_at(tr, 1n), al_at(inst, 1n), new Map());
    const tup = xanT15TsubstList(tail(head(ss)), bm);
    const ok = (
      (al_at(gt, 0n)).has(sup)
        ? al_bool((!(xanT15FindInst(sup, tup, gt) === null)))
        : ((xanProperListLen(tup) === 1n) ? xanT15HasImpl1(sup, head(tup), gt) : null)
    );
    if (al_truthy(ok)) {
      return xanT15ChkInstSupers(tail(ss), tr, inst, gt);
    } else {
      return cons(
        null,
        ("Type error: types (" + xanT15TupleText(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0n) + " for (" + xanT15TupleText(al_at(inst, 1n)) + ")")
      );
    }
  }
}

/** Map from names to values, pairwise. */
export function xanT15ZipMap(ks: unknown, vs: unknown, acc: unknown): unknown {
  if (((!pairp(ks)) || (!pairp(vs)))) {
    return acc;
  } else {
    return xanT15ZipMap(tail(ks), tail(vs), mapPut(acc, head(ks), head(vs)));
  }
}

/** Associated type bindings of one instance. */
// local
function xanT15ChkInstBinds(as: unknown, tr: unknown, inst: unknown, gt: unknown): unknown {
  if ((as === null)) {
    return cons(true, null);
  } else {
    const a = head(as);
    const n = xanT15Norm(al_map_get_or(al_at(inst, 3n), a, null), gt, xanT15Budget());
    if ((head(n) === null)) {
      return n;
    } else if ((!al_truthy(xanT15ModelledTyP(tail(n))))) {
      return cons(
        null,
        ("Unmodelled associated type binding: " + a + " = " + xanT15Tkey(tail(n)) + " in the impl of " + al_at(tr, 0n) + " for (" + xanT15TupleText(al_at(inst, 1n)) + ")")
      );
    } else if ((!(al_truthy(xanT15HasAll(((al_at(tr, 2n)).get(a) ?? null), tail(n), gt))))) {
      return cons(
        null,
        ("Type error: associated type " + a + " = " + xanT15Tkey(tail(n)) + " does not meet its bounds")
      );
    } else {
      return xanT15ChkInstBinds(tail(as), tr, inst, gt);
    }
  }
}

/** Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`. */
// local
function xanT15SplitWhere(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(reverse(acc), sym("none"));
  } else if (al_eq(head(xs), sym(":where"))) {
    return cons(reverse(acc), tail(xs));
  } else {
    return xanT15SplitWhere(tail(xs), cons(head(xs), acc));
  }
}

/** Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`. */
// local
function xanT15PreVars(ps: unknown, vars: unknown, cs: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(reverse(vars), reverse(cs));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))))) {
    return xanT15PreVars(tail(ps), cons(al_str(head(head(ps))), vars), xanT15Shorthand(tail(head(ps)), head(head(ps)), cs));
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    (!al_truthy(xanSymBangP(head(ps)))) &&
    (!numberp(head(ps))))) {
    return xanT15PreVars(tail(ps), cons(al_str(head(ps)), vars), cs);
  } else {
    return xanT15PreVars(tail(ps), vars, cs);
  }
}

/** `(a Ord Eq)` means `(Ord a) (Eq a)`. */
// local
function xanT15Shorthand(trs: unknown, v: unknown, cs: unknown): unknown {
  if ((!pairp(trs))) {
    return cs;
  } else {
    return xanT15Shorthand(tail(trs), v, cons([head(trs), v], cs));
  }
}

/** True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here. */
// local
function xanT15GenP(hdr: unknown, gt: unknown): boolean {
  return (
    pairp(hdr)
      ? (
        al_truthy(xanProperListP(hdr))
          ? (() => {
            const sw = xanT15SplitWhere(tail(hdr), null);
            return (
              (!(al_eq(tail(sw), sym("none"))))
                ? true
                : xanT15CsT15P(tail(xanT15PreVars(head(sw), null, null)), gt)
            );
          })()
          : null
      )
      : null
  );
}

/** True when some constraint names a Wave-T15 trait. */
// local
function xanT15CsT15P(cs: unknown, gt: unknown): boolean {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    (al_at(gt, 0n)).has(stringDowncase(al_str(head(head(cs))))))) {
    return true;
  } else {
    return xanT15CsT15P(tail(cs), gt);
  }
}

/** True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C). */
// local
function xanT15LegacyOnlyP(cs: unknown, vars: unknown, gt: unknown): boolean {
  if ((!pairp(cs))) {
    return true;
  } else if ((pairp(head(cs)) &&
    (xanProperListLen(head(cs)) === 2n) &&
    symbolp(head(head(cs))) &&
    (!(al_eq(head(head(cs)), sym("=")))) &&
    (!((al_at(gt, 0n)).has(stringDowncase(al_str(head(head(cs))))))) &&
    symbolp(head(tail(head(cs)))) &&
    al_truthy(member(al_str(head(tail(head(cs)))), vars)))) {
    return xanT15LegacyOnlyP(tail(cs), vars, gt);
  } else {
    return null;
  }
}

/** Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`. */
// local
function xanT15ToShorthand(hdr: unknown, cs: unknown): unknown {
  return cons(head(hdr), xanT15ShorthandParams(head(xanT15SplitWhere(tail(hdr), null)), cs));
}

/** Attach every constraint on a variable to its header entry. */
// local
function xanT15ShorthandParams(ps: unknown, cs: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else {
    const p = head(ps);
    const v = (pairp(p) ? head(p) : p);
    const old = (pairp(p) ? tail(p) : null);
    const more = xanT15TraitsOn(v, cs);
    return cons(
      (((old === null) && (more === null)) ? p : cons(v, xanAppendFast(old, more))),
      xanT15ShorthandParams(tail(ps), cs)
    );
  }
}

/** Trait names constraining one variable. */
// local
function xanT15TraitsOn(v: unknown, cs: unknown): unknown {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) && al_eq(head(tail(head(cs))), v))) {
    return cons(head(head(cs)), xanT15TraitsOn(v, tail(cs)));
  } else {
    return xanT15TraitsOn(v, tail(cs));
  }
}

/**
 * Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
 * malformed entries are rejected.
 */
// local
function xanT15ChkCs(cs: unknown, gt: unknown, g: string): unknown {
  if ((cs === null)) {
    return cons(true, null);
  } else if ((!(pairp(head(cs)) && al_truthy(xanProperListP(head(cs))) && symbolp(head(head(cs)))))) {
    return cons(null, ("Type error: malformed constraint in " + g));
  } else if (al_eq(head(head(cs)), sym("="))) {
    if (((xanProperListLen(head(cs)) === 3n) &&
      pairp(head(tail(head(cs)))) &&
      symbolp(head(head(tail(head(cs))))) &&
      (al_at(gt, 6n)).has(al_str(head(head(tail(head(cs)))))))) {
      return xanT15ChkCs(tail(cs), gt, g);
    } else {
      return cons(null, ("Type error: malformed equality constraint in " + g));
    }
  } else if ((al_at(gt, 0n)).has(stringDowncase(al_str(head(head(cs)))))) {
    const n = xanProperListLen(al_at(((al_at(gt, 0n)).get(stringDowncase(al_str(head(head(cs))))) ?? null), 1n));
    if ((n === xanProperListLen(tail(head(cs))))) {
      return xanT15ChkCs(tail(cs), gt, g);
    } else {
      return cons(
        null,
        ("Type error: trait " + stringDowncase(al_str(head(head(cs)))) + " expects " + al_str(n) + " type arguments, got " + al_str(xanProperListLen(tail(head(cs)))))
      );
    }
  } else if ((xanProperListLen(head(cs)) === 2n)) {
    return xanT15ChkCs(tail(cs), gt, g);
  } else {
    return cons(null, ("Type error: constraint " + formatSexp(head(cs)) + " names no known trait"));
  }
}

/** First header variable that occurs in no parameter type and no return type outside projections (design A10). */
// local
function xanT15Undetermined(vars: unknown, ptys: unknown, rt: unknown, assocs: unknown): unknown {
  if ((vars === null)) {
    return null;
  } else if ((al_truthy(xanT15MentionsListP(ptys, head(vars), assocs)) ||
    al_truthy(xanT15MentionsP(rt, head(vars), assocs)))) {
    return xanT15Undetermined(tail(vars), ptys, rt, assocs);
  } else {
    return head(vars);
  }
}

/** Projections in a list of types: `((assoc . args) ...)`. */
// local
function xanT15Projs(stk: unknown, assocs: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!pairp(head(stk)))) {
    return xanT15Projs(tail(stk), assocs, acc);
  } else if ((symbolp(head(head(stk))) && assocs.has(al_str(head(head(stk)))))) {
    return xanT15Projs(tail(stk), assocs, cons(head(stk), acc));
  } else {
    return xanT15Projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), assocs, acc);
  }
}

/** Every projection in a signature is entailed by a constraint naming its trait (design 3.4). */
// local
function xanT15ChkEntail(prs: unknown, cs: unknown, gt: unknown): unknown {
  if ((prs === null)) {
    return cons(true, null);
  } else if (al_truthy(xanT15EntailedP(((al_at(gt, 6n)).get(al_str(head(head(prs)))) ?? null), tail(head(prs)), cs))) {
    return xanT15ChkEntail(tail(prs), cs, gt);
  } else {
    return cons(
      null,
      ("Type error: projection " + formatSexp(head(prs)) + " requires a (" + ((al_at(gt, 6n)).get(al_str(head(head(prs)))) ?? null) + " " + xanT15TupleText(tail(head(prs))) + ") constraint")
    );
  }
}

/** True when some constraint is exactly `(Trait args...)`. */
// local
function xanT15EntailedP(tn: string, args: unknown, cs: unknown): boolean {
  if ((cs === null)) {
    return null;
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    al_equal(stringDowncase(al_str(head(head(cs)))), tn) &&
    al_equal(xanT15Tkey(tail(head(cs))), xanT15Tkey(args)))) {
    return true;
  } else {
    return xanT15EntailedP(tn, args, tail(cs));
  }
}

/** Most instances one generic may have (closed-world enumeration cap, as Wave-T9C). */
// local
function xanT15InstCap(): unknown {
  return 64n;
}

/**
 * Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
 * constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
 */
// local
function xanT15Solve(cs: unknown, vars: unknown, sols: unknown, gt: unknown): unknown {
  if ((sols === null)) {
    return null;
  } else if ((cs === null)) {
    return sols;
  } else if ((xanProperListLen(sols) > xanT15InstCap())) {
    return sols;
  } else {
    return xanT15Solve(tail(cs), vars, xanT15SolveOne(head(cs), vars, sols, gt, null), gt);
  }
}

/** Extend or filter every solution by one constraint. */
// local
function xanT15SolveOne(c: unknown, vars: unknown, sols: unknown, gt: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return acc;
  } else {
    return xanT15SolveOne(c, vars, tail(sols), gt, xanAppendFast(xanT15Extend(c, vars, head(sols), gt), acc));
  }
}

/** All extensions of one solution by one constraint. */
// local
function xanT15Extend(c: unknown, vars: unknown, s: unknown, gt: unknown): unknown {
  const tn = stringDowncase(al_str(head(c)));
  if (al_eq(head(c), sym("="))) {
    if (al_truthy(xanT15EqHolds(head(tail(c)), nth(2n, c), s, gt))) {
      return [s];
    } else {
      return null;
    }
  } else if ((al_at(gt, 0n)).has(tn)) {
    return xanT15ExtInsts(tail(c), vars, s, al_map_get_or(al_at(gt, 2n), tn, null), null);
  } else if ((symbolp(head(tail(c))) && s.has(al_str(head(tail(c)))))) {
    if (al_truthy(xanT15HasImpl1(tn, (s.get(al_str(head(tail(c)))) ?? null), gt))) {
      return [s];
    } else {
      return null;
    }
  } else if (symbolp(head(tail(c)))) {
    return xanT15ExtLegacy(al_str(head(tail(c))), s, al_map_get_or(al_at(gt, 5n), tn, null), null);
  } else {
    return null;
  }
}

/** Extensions of a solution through every instance of a Wave-T15 trait. */
// local
function xanT15ExtInsts(args: unknown, vars: unknown, s: unknown, is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    const m = xanT15MatchList(args, al_at(head(is), 1n), vars, s, new Map());
    return xanT15ExtInsts(args, vars, s, tail(is), (al_truthy(head(m)) ? cons(tail(m), acc) : acc));
  }
}

/** Extensions of a solution through every concrete legacy impl type of a single-parameter trait. */
// local
function xanT15ExtLegacy(v: string, s: unknown, keys: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else if (al_truthy(stringEqAt(head(keys), 0n, "ctor:"))) {
    return xanT15ExtLegacy(v, s, tail(keys), acc);
  } else {
    const pr = tryParseLisp(head(keys));
    return xanT15ExtLegacy(v, s, tail(keys), (al_eq(al_at(pr, 0n), sym("ok")) ? cons(mapPut(s, v, al_at(pr, 1n)), acc) : acc));
  }
}

/** An equality constraint holds under a solution when both sides normalize to one type. */
// local
function xanT15EqHolds(lhs: unknown, rhs: unknown, s: unknown, gt: unknown): boolean {
  const a = xanT15Norm(xanT15Tsubst(lhs, s), gt, xanT15Budget());
  const b = xanT15Norm(xanT15Tsubst(rhs, s), gt, xanT15Budget());
  return (
    al_truthy(head(a))
      ? (al_truthy(head(b)) ? al_equal(xanT15Tkey(tail(a)), xanT15Tkey(tail(b))) : null)
      : null
  );
}

/** Variables a constraint list mentions (they must all be bound by every solution). */
// local
function xanT15CsVars(cs: unknown, vars: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xanT15CsVars(tail(cs), vars, xanT15VarsIn([head(cs)], vars, acc));
  }
}

/** Header variables occurring in a form list. */
// local
function xanT15VarsIn(stk: unknown, vars: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    return xanT15VarsIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), vars, acc);
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(member(al_str(head(stk)), vars)) &&
    (!(al_truthy(member(al_str(head(stk)), acc)))))) {
    return xanT15VarsIn(tail(stk), vars, cons(al_str(head(stk)), acc));
  } else {
    return xanT15VarsIn(tail(stk), vars, acc);
  }
}

/**
 * Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
 * variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
 * target must check at least one instance).
 */
// local
function xanT15ParseGen(f: unknown, gt: unknown): unknown {
  const hdr = head(tail(f));
  const g = stringDowncase(al_str(head(hdr)));
  const sw = xanT15SplitWhere(tail(hdr), null);
  const pv = xanT15PreVars(head(sw), null, null);
  const vars = head(pv);
  const cs = xanAppendFast(tail(pv), (al_eq(tail(sw), sym("none")) ? null : tail(sw)));
  const sp = xanT15SplitTail(tail(tail(tail(f))));
  const rt = ((pairp(head(sp)) && al_truthy(xanArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
  const ptys = xanT15ParamTys(nth(2n, f), null);
  return xanLetOk(
    (_v(xanT15ChkTvars(xanT15Syms(vars), new Map(), ("generic " + g))))(
      _e(
        (
          ((!(al_eq(tail(sw), sym("none")))) && (tail(sw) === null))
            ? cons(null, "Type error: :where needs at least one constraint")
            : cons(true, null)
        )
      ),
      _c(xanT15ChkCs(cs, gt, g)),
      _d(
        (() => {
          const u = xanT15Undetermined(vars, ptys, rt, al_at(gt, 6n));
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
      _n(xanT15ChkEntail(xanT15Projs(cons(rt, ptys), al_at(gt, 6n), null), cs, gt))
    ),
    (() => {
      const cvars = xanT15CsVars(cs, vars, null);
      const sols = xanT15FullSols(xanT15Solve(cs, vars, [new Map()], gt), cvars, null);
      if ((xanProperListLen(sols) > xanT15InstCap())) {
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
function xanT15FullSols(sols: unknown, cvars: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return reverse(acc);
  } else if ((!(al_truthy(xanT15AllBound(cvars, head(sols)))))) {
    return xanT15FullSols(tail(sols), cvars, acc);
  } else if (al_truthy(xanT15SolMember(xanT15SolKey(head(sols), cvars), acc, cvars))) {
    return xanT15FullSols(tail(sols), cvars, acc);
  } else {
    return xanT15FullSols(tail(sols), cvars, cons(head(sols), acc));
  }
}

/** Binding key of a solution over the constrained variables. */
// local
function xanT15SolKey(s: unknown, cvars: unknown): string {
  return xanT15Tkey(xanT15SolTuple(s, cvars));
}

/** Bound types of the constrained variables, in order. */
// local
function xanT15SolTuple(s: unknown, cvars: unknown): unknown {
  if ((cvars === null)) {
    return null;
  } else {
    return cons((s.get(head(cvars)) ?? null), xanT15SolTuple(s, tail(cvars)));
  }
}

/** True when a solution with this key is already present. */
// local
function xanT15SolMember(k: string, sols: unknown, cvars: unknown): boolean {
  if ((sols === null)) {
    return null;
  } else if (al_equal(xanT15SolKey(head(sols), cvars), k)) {
    return true;
  } else {
    return xanT15SolMember(k, tail(sols), cvars);
  }
}

/** Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys). */
export function xanT15ImplName(tn: string, tuple_2: unknown, m: string): unknown {
  return stringToSymbol(("__xt15_impl_" + xanT9cZenc(tn) + "_" + xanT15Comps(tuple_2) + "_" + xanT9cZenc(m)));
}

/** Tuple components joined by `__`. */
// local
function xanT15Comps(tuple_2: unknown): string {
  if ((tail(tuple_2) === null)) {
    return xanT9cZenc(xanT15Tkey(head(tuple_2)));
  } else {
    return (xanT9cZenc(xanT15Tkey(head(tuple_2))) + "__" + xanT15Comps(tail(tuple_2)));
  }
}

/** Name of a generic's instance at a solution tuple. */
export function xanT15GenInstName(g: string, tuple_2: unknown): unknown {
  return stringToSymbol((g + "__xt15_" + ((tuple_2 === null) ? "unit" : xanT15Comps(tuple_2))));
}

/**
 * Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
 * `(trait . tuple)` a parameterized impl may still supply.
 */
// local
function xanT15Wok(e: unknown, ty: unknown): unknown {
  return [true, e, ty, null];
}

/** Failure result of the trait walker. */
// local
function xanT15Wbad(msg: string, need: unknown): unknown {
  return [null, msg, null, need];
}

/** Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection. */
// local
function xanT15TraitBm(tr: unknown, tuple_2: unknown): unknown {
  return xanT15AssocBm(mapKeys(al_at(tr, 2n)), tuple_2, xanT15ZipMap(al_at(tr, 1n), tuple_2, new Map()));
}

/** Add `a -> (a t1 ... tn)` for every associated type name. */
// local
function xanT15AssocBm(as: unknown, tuple_2: unknown, bm: unknown): unknown {
  if ((as === null)) {
    return bm;
  } else {
    return xanT15AssocBm(tail(as), tuple_2, mapPut(bm, head(as), cons(stringToSymbol(head(as)), tuple_2)));
  }
}

/** Normalized type or nil (resolution failures read as unknown, which only weakens inference). */
// local
function xanT15NormOrNil(ty: unknown, gt: unknown): unknown {
  const r = xanT15Norm(ty, gt, xanT15Budget());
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
function xanT15ResMethod(tr: unknown, mrec: unknown, atys: unknown, want: unknown, gt: unknown): unknown {
  const tps = al_at(tr, 1n);
  const ptys = xanT15ParamTys(al_at(mrec, 1n), null);
  const m1 = xanT15MatchList(ptys, atys, tps, new Map(), al_at(gt, 6n));
  const m2 = (
    (al_truthy(head(m1)) && (!(want === null)) && (!(al_at(mrec, 2n) === null)))
      ? xanT15Match(al_at(mrec, 2n), want, tps, tail(m1), al_at(gt, 6n))
      : m1
  );
  if ((head(m1) === null)) {
    return xanT15Wbad(("Type error: arguments of trait method " + al_at(mrec, 0n) + " do not match its declared types"), null);
  } else if ((head(m2) === null)) {
    return xanT15Wbad(("Type error: result of trait method " + al_at(mrec, 0n) + " does not match the expected type"), null);
  } else if ((!(al_truthy(xanT15AllBound(tps, tail(m2)))))) {
    return xanT15Wbad(("Type error: cannot determine type parameter " + xanT15FirstUnbound(tps, tail(m2)) + " of trait " + al_at(tr, 0n) + " at call to " + al_at(mrec, 0n) + "; annotate the expected result type"), null);
  } else {
    const tuple_2 = xanT15SolTuple(tail(m2), tps);
    const inst = xanT15FindInst(al_at(tr, 0n), tuple_2, gt);
    const bm = xanT15TraitBm(tr, tuple_2);
    if ((inst === null)) {
      return xanT15Wbad(("Type error: types (" + xanT15TupleText(tuple_2) + ") do not implement trait " + al_at(tr, 0n)), cons(al_at(tr, 0n), tuple_2));
    } else if ((!(al_truthy(xanT15ProjArgsOk(ptys, atys, bm, gt))))) {
      return xanT15Wbad(("Type error: an argument of trait method " + al_at(mrec, 0n) + " does not match its associated type"), null);
    } else {
      return xanT15Wok(xanT15ImplName(al_at(tr, 0n), tuple_2, al_at(mrec, 0n)), xanT15NormOrNil(xanT15Tsubst(al_at(mrec, 2n), bm), gt));
    }
  }
}

/** First unbound variable. */
// local
function xanT15FirstUnbound(vars: unknown, bm: unknown): unknown {
  if ((vars === null)) {
    return "?";
  } else if (bm.has(head(vars))) {
    return xanT15FirstUnbound(tail(vars), bm);
  } else {
    return head(vars);
  }
}

/** Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known. */
// local
function xanT15ProjArgsOk(ptys: unknown, atys: unknown, bm: unknown, gt: unknown): boolean {
  if ((!pairp(ptys))) {
    return true;
  } else if ((al_truthy(xanT15WildP(head(atys))) ||
    (xanT15Projs([head(ptys)], al_at(gt, 6n), null) === null) ||
    (symbolp(head(ptys)) && (!((al_at(gt, 6n)).has(al_str(head(ptys)))))))) {
    return xanT15ProjArgsOk(tail(ptys), tail(atys), bm, gt);
  } else {
    const n = xanT15NormOrNil(xanT15Tsubst(head(ptys), bm), gt);
    return (
      (!(n === null))
        ? (
          al_equal(xanT15Tkey(n), xanT15Tkey(head(atys)))
            ? xanT15ProjArgsOk(tail(ptys), tail(atys), bm, gt)
            : null
        )
        : null
    );
  }
}

/** Resolve a call to a constrained generic to one of its instances. */
// local
function xanT15ResGen(gr: unknown, atys: unknown, want: unknown, gt: unknown): unknown {
  const f = al_at(gr, 4n);
  const ptys = xanT15ParamTys(nth(2n, f), null);
  const sp = xanT15SplitTail(tail(tail(tail(f))));
  const rt = ((pairp(head(sp)) && al_truthy(xanArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
  const m1 = xanT15MatchList(ptys, atys, al_at(gr, 1n), new Map(), al_at(gt, 6n));
  const m2 = (
    (al_truthy(head(m1)) && (!(want === null)) && (!(rt === null)))
      ? xanT15Match(rt, want, al_at(gr, 1n), tail(m1), al_at(gt, 6n))
      : m1
  );
  if ((!(al_truthy(head(m1)) && al_truthy(head(m2))))) {
    return xanT15Wbad(("Type error: arguments of " + al_at(gr, 0n) + " do not match its declared types"), null);
  } else if ((!(al_truthy(xanT15AllBound(al_at(gr, 2n), tail(m2)))))) {
    return xanT15Wbad(("Type error: cannot determine type parameter " + xanT15FirstUnbound(al_at(gr, 2n), tail(m2)) + " of " + al_at(gr, 0n) + " at this call; annotate the expected result type"), null);
  } else {
    const tuple_2 = xanT15SolTuple(tail(m2), al_at(gr, 2n));
    const sol = xanT15FindSol(al_at(gr, 5n), xanT15Tkey(tuple_2), al_at(gr, 2n));
    if ((sol === null)) {
      return xanT15Wbad(xanT15GenMiss(gr, tail(m2), gt), null);
    } else {
      return xanT15Wok(xanT15GenInstName(al_at(gr, 0n), tuple_2), xanT15NormOrNil(xanT15Tsubst(rt, tail(m2)), gt));
    }
  }
}

/** Solution with a given binding key. */
// local
function xanT15FindSol(sols: unknown, k: string, cvars: unknown): unknown {
  if ((sols === null)) {
    return null;
  } else if (al_equal(xanT15SolKey(head(sols), cvars), k)) {
    return head(sols);
  } else {
    return xanT15FindSol(tail(sols), k, cvars);
  }
}

/** Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one. */
// local
function xanT15GenMiss(gr: unknown, bm: unknown, gt: unknown): string {
  const eqc = xanT15FailingEq(al_at(gr, 3n), bm, gt);
  if ((eqc === null)) {
    return ("Type error: types (" + xanT15TupleText(xanT15SolTuple(bm, al_at(gr, 2n))) + ") do not satisfy the constraints of " + al_at(gr, 0n));
  } else {
    return ("Type error: " + formatSexp(xanT15Tsubst(head(tail(eqc)), bm)) + " is " + (() => {
      const n = xanT15NormOrNil(xanT15Tsubst(head(tail(eqc)), bm), gt);
      if ((n === null)) {
        return "unresolved";
      } else {
        return xanT15Tkey(n);
      }
    })() + ", but " + al_at(gr, 0n) + " requires " + xanT15Tkey(nth(2n, eqc)));
  }
}

/** First equality constraint that fails under a binding. */
// local
function xanT15FailingEq(cs: unknown, bm: unknown, gt: unknown): unknown {
  if ((cs === null)) {
    return null;
  } else if ((al_eq(head(head(cs)), sym("=")) &&
    (!(al_truthy(xanT15EqHolds(head(tail(head(cs))), nth(2n, head(cs)), bm, gt)))))) {
    return head(cs);
  } else {
    return xanT15FailingEq(tail(cs), bm, gt);
  }
}

/** Type of a builtin call from the verifier's own operator tables (nil when unknown). */
// local
function xanT15BuiltinTy(hd: unknown, atys: unknown): unknown {
  const s = stringDowncase(al_str(hd));
  if (al_truthy(xanT9cBoolOpP(s))) {
    return sym("bool");
  } else if (al_truthy(xanT9cIntOpP(s))) {
    return sym("i64");
  } else if (al_truthy(xanT9cStrOpP(s))) {
    return sym("str");
  } else if ((al_truthy(xanT9cRingOpP(s)) && pairp(atys) && al_truthy(xanT15AllTy(atys, sym("i64"))))) {
    return sym("i64");
  } else if ((al_equal(s, "car") && pairp(atys))) {
    return xanT9cCarTy(head(atys));
  } else if ((al_equal(s, "cdr") && pairp(atys))) {
    return xanT9cCdrTy(head(atys));
  } else if ((al_equal(s, "cons") &&
    (xanProperListLen(atys) === 2n) &&
    (!(head(atys) === null)) &&
    (!(head(tail(atys)) === null)))) {
    if ((pairp(head(tail(atys))) &&
      al_eq(head(head(tail(atys))), sym("list")) &&
      al_equal(xanT15Tkey(head(tail(head(tail(atys))))), xanT15Tkey(head(atys))))) {
      return head(tail(atys));
    } else {
      return [sym("pair"), head(atys), head(tail(atys))];
    }
  } else if ((al_equal(s, "list") &&
    pairp(atys) &&
    (!(head(atys) === null)) &&
    al_truthy(xanT15AllTy(atys, head(atys))))) {
    return [sym("list"), head(atys)];
  } else {
    return null;
  }
}

/** True when every type of a list has the key of `ty`. */
// local
function xanT15AllTy(tys: unknown, ty: unknown): boolean {
  if ((tys === null)) {
    return true;
  } else if (((!(head(tys) === null)) && al_equal(xanT15Tkey(head(tys)), xanT15Tkey(ty)))) {
    return xanT15AllTy(tail(tys), ty);
  } else {
    return null;
  }
}

/** Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`. */
// local
function xanT15TwArgs(xs: unknown, wants: unknown, env: unknown, gt: unknown, acc: unknown, tacc: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), reverse(tacc), null];
  } else {
    const r = xanT15Tw(head(xs), env, (pairp(wants) ? head(wants) : null), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15TwArgs(tail(xs), (pairp(wants) ? tail(wants) : null), env, gt, cons(al_at(r, 1n), acc), cons(al_at(r, 2n), tacc));
    }
  }
}

/** Expected types for a call's arguments: the declared parameter types that mention no type variable. */
// local
function xanT15ClosedWants(ptys: unknown, vars: unknown, assocs: unknown): unknown {
  if ((!pairp(ptys))) {
    return null;
  } else if (((head(ptys) === null) ||
    (!(xanT15VarsIn([head(ptys)], vars, null) === null)) ||
    (!(xanT15Projs([head(ptys)], assocs, null) === null)))) {
    return cons(null, xanT15ClosedWants(tail(ptys), vars, assocs));
  } else {
    return cons(head(ptys), xanT15ClosedWants(tail(ptys), vars, assocs));
  }
}

/**
 * Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
 * and the expected type `want`) into its monomorphic instance, threading local types through binders.
 */
export function xanT15Tw(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  if (numberp(e)) {
    return xanT15Wok(e, (al_truthy(xanBigintLitP(e)) ? sym("int") : sym("i64")));
  } else if (stringp(e)) {
    return xanT15Wok(e, sym("str"));
  } else if (al_eq(e, true)) {
    return xanT15Wok(e, sym("bool"));
  } else if (symbolp(e)) {
    return xanT15Wok(e, (
      ((!(e === null)) && env.has(e) && (!(al_eq((env.get(e) ?? null), sym("none")))))
        ? (env.get(e) ?? null)
        : null
    ));
  } else if ((!(pairp(e) && al_truthy(xanProperListP(e))))) {
    return xanT15Wok(e, null);
  } else if (al_eq(head(e), sym("quote"))) {
    return xanT15Wok(e, ((pairp(tail(e)) && symbolp(head(tail(e)))) ? sym("sym") : null));
  } else if ((!symbolp(head(e)))) {
    const r = xanT15TwArgs(e, null, env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok(al_at(r, 1n), null);
    }
  } else if (env.has(head(e))) {
    return xanT15TwPlain(e, env, gt);
  } else if (al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")]))) {
    return xanT15TwLet(e, env, want, gt);
  } else if (al_truthy(member(head(e), [sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
    return xanT15TwScoped(e, env, gt);
  } else if (al_eq(head(e), sym("lambda"))) {
    return xanT15TwLambda(e, env, gt);
  } else if (al_truthy(member(head(e), [sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
    return xanT15TwCtl(e, env, want, gt);
  } else if (al_eq(head(e), sym("cond"))) {
    return xanT15TwCond(e, env, want, gt);
  } else {
    return xanT15TwCall(e, env, want, gt);
  }
}

/**
 * `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
 * binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
 */
// local
function xanT15TwScoped(e: unknown, env: unknown, gt: unknown): unknown {
  if ((!(pairp(tail(e)) && pairp(tail(tail(e)))))) {
    return xanT15TwPlain(e, env, gt);
  } else {
    const bindP = member(head(e), [sym("bind"), sym("mv-let")]);
    const pr = xanT15Tw((al_truthy(bindP) ? nth(2n, e) : head(tail(e))), env, null, gt);
    if ((al_at(pr, 0n) === null)) {
      return pr;
    } else if (al_truthy(bindP)) {
      const r = xanT15TwTails(tail(tail(tail(e))), xanT15EnvNone(xanT15PatSyms(head(tail(e)), null), env), null, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1n), al_at(r, 1n)))), null);
      }
    } else {
      const r = xanT15TwArms(tail(tail(e)), env, al_eq(head(e), sym("match")), gt, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Wok(cons(head(e), cons(al_at(pr, 1n), al_at(r, 1n))), null);
      }
    }
  }
}

/** Clauses of `match` / `case` for the trait walker. */
// local
function xanT15TwArms(cls: unknown, env: unknown, pat: boolean, gt: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), null, null];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl))))) {
      return [null, "Trait error: malformed match or case clause"];
    } else {
      const r = xanT15TwTails(tail(cl), (al_truthy(pat) ? xanT15EnvNone(xanT15PatSyms(head(cl), null), env) : env), null, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15TwArms(tail(cls), env, pat, gt, cons(cons(head(cl), al_at(r, 1n)), acc));
      }
    }
  }
}

/** A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables. */
// local
function xanT15TwPlain(e: unknown, env: unknown, gt: unknown): unknown {
  const r = xanT15TwArgs(tail(e), null, env, gt, null, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xanT15Wok(cons(head(e), al_at(r, 1n)), (env.has(head(e)) ? null : xanT15BuiltinTy(head(e), al_at(r, 2n))));
  }
}

/** Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else. */
// local
function xanT15TwCall(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  const h = stringDowncase(al_str(head(e)));
  if ((al_at(gt, 1n)).has(h)) {
    const tr = ((al_at(gt, 0n)).get(((al_at(gt, 1n)).get(h) ?? null)) ?? null);
    const mrec = xanT15FindMrec(al_at(tr, 3n), h);
    const r = xanT15TwArgs(tail(e), xanT15ClosedWants(xanT15ParamTys(al_at(mrec, 1n), null), al_at(tr, 1n), al_at(gt, 6n)), env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rr = xanT15ResMethod(tr, mrec, al_at(r, 2n), want, gt);
      if ((al_at(rr, 0n) === null)) {
        return rr;
      } else {
        return xanT15Wok(cons(al_at(rr, 1n), al_at(r, 1n)), al_at(rr, 2n));
      }
    }
  } else if ((al_at(gt, 4n)).has(h)) {
    const gr = ((al_at(gt, 4n)).get(h) ?? null);
    const r = xanT15TwArgs(tail(e), xanT15ClosedWants(xanT15ParamTys(nth(2n, al_at(gr, 4n)), null), al_at(gr, 1n), al_at(gt, 6n)), env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      const rr = xanT15ResGen(gr, al_at(r, 2n), want, gt);
      if ((al_at(rr, 0n) === null)) {
        return rr;
      } else {
        return xanT15Wok(cons(al_at(rr, 1n), al_at(r, 1n)), al_at(rr, 2n));
      }
    }
  } else if ((al_at(gt, 7n)).has(h)) {
    const sig = ((al_at(gt, 7n)).get(h) ?? null);
    const r = xanT15TwArgs(tail(e), xanT15ClosedWants(head(tail(sig)), head(sig), al_at(gt, 6n)), env, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok(cons(head(e), al_at(r, 1n)), (
        ((!(nth(2n, sig) === null)) && (xanT15VarsIn([nth(2n, sig)], head(sig), null) === null))
          ? nth(2n, sig)
          : null
      ));
    }
  } else {
    return xanT15TwPlain(e, env, gt);
  }
}

/** Method record by name. */
// local
function xanT15FindMrec(ms: unknown, h: string): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_equal(al_at(head(ms), 0n), h)) {
    return head(ms);
  } else {
    return xanT15FindMrec(tail(ms), h);
  }
}

/** let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one. */
// local
function xanT15TwLet(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xanProperListP(head(tail(e))))))) {
    return xanT15TwPlain(e, env, gt);
  } else {
    const br = xanT15TwBinds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, gt, null);
    if ((al_at(br, 0n) === null)) {
      return br;
    } else {
      const r = xanT15TwTails(tail(tail(e)), al_at(br, 2n), want, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Wok(cons(head(e), cons(al_at(br, 1n), al_at(r, 1n))), al_at(r, 2n));
      }
    }
  }
}

/** Rewrite bindings; returns `(vec ok binds env need)`. */
// local
function xanT15TwBinds(bs: unknown, env: unknown, seq: boolean, outer: unknown, gt: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [true, reverse(acc), env, null];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null)))) {
      return xanT15TwBinds(tail(bs), env, seq, outer, gt, cons(b, acc));
    } else {
      const typed = pairp(head(b));
      const nm = (al_truthy(typed) ? head(head(b)) : head(b));
      const ty = (al_truthy(typed) ? head(tail(head(b))) : null);
      const r = xanT15Tw(head(tail(b)), (al_truthy(seq) ? env : outer), ty, gt);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15TwBinds(tail(bs), (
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
function xanT15TwTails(xs: unknown, env: unknown, want: unknown, gt: unknown, acc: unknown, ty: unknown): unknown {
  if ((!pairp(xs))) {
    return [true, reverse(acc), ty, null];
  } else {
    const r = xanT15Tw(head(xs), env, ((tail(xs) === null) ? want : null), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15TwTails(tail(xs), env, want, gt, cons(al_at(r, 1n), acc), al_at(r, 2n));
    }
  }
}

/** if / progn / when / unless. */
// local
function xanT15TwCtl(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  if (al_eq(head(e), sym("progn"))) {
    const r = xanT15TwTails(tail(e), env, want, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok(cons(sym("progn"), al_at(r, 1n)), al_at(r, 2n));
    }
  } else if ((!pairp(tail(e)))) {
    return xanT15Wok(e, null);
  } else {
    const c = xanT15Tw(head(tail(e)), env, null, gt);
    if ((al_at(c, 0n) === null)) {
      return c;
    } else {
      const r = xanT15TwBranches(tail(tail(e)), env, want, gt, null, null, al_eq(head(e), sym("if")));
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15Wok(cons(head(e), cons(al_at(c, 1n), al_at(r, 1n))), al_at(r, 2n));
      }
    }
  }
}

/** Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`. */
// local
function xanT15TwBranches(xs: unknown, env: unknown, want: unknown, gt: unknown, acc: unknown, tys: unknown, all: boolean): unknown {
  if ((!pairp(xs))) {
    return [
      true,
      reverse(acc),
      ((al_truthy(all) && pairp(tys) && al_truthy(xanT15AllTy(tys, head(tys)))) ? head(tys) : (al_truthy(all) ? null : (pairp(tys) ? head(tys) : null))),
      null
    ];
  } else {
    const r = xanT15Tw(head(xs), env, ((al_truthy(all) || (tail(xs) === null)) ? want : null), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15TwBranches(tail(xs), env, want, gt, cons(al_at(r, 1n), acc), cons(al_at(r, 2n), tys), all);
    }
  }
}

/** cond. */
// local
function xanT15TwCond(e: unknown, env: unknown, want: unknown, gt: unknown): unknown {
  const r = xanT15TwCls(tail(e), env, want, gt, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xanT15Wok(cons(sym("cond"), al_at(r, 1n)), null);
  }
}

/** Loop of xan-t15-tw-cond. */
// local
function xanT15TwCls(cls: unknown, env: unknown, want: unknown, gt: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [true, reverse(acc), null, null];
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl))))) {
      return xanT15TwCls(tail(cls), env, want, gt, cons(cl, acc));
    } else {
      const r = xanT15TwArgs(cl, cons(null, xanT15LastWant(tail(cl), want)), env, gt, null, null);
      if ((al_at(r, 0n) === null)) {
        return r;
      } else {
        return xanT15TwCls(tail(cls), env, want, gt, cons(al_at(r, 1n), acc));
      }
    }
  }
}

/** Expected types for a clause body: only its last form inherits. */
// local
function xanT15LastWant(xs: unknown, want: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((tail(xs) === null)) {
    return [want];
  } else {
    return cons(null, xanT15LastWant(tail(xs), want));
  }
}

/** Bind typed parameters to their types and shadow untyped ones. */
// local
function xanT15ParamEnv(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xanT15ParamEnv(tail(ps), mapPut(env, head(ps), sym("none")));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    return xanT15ParamEnv(tail(ps), mapPut(env, head(head(ps)), head(tail(head(ps)))));
  } else {
    return xanT15ParamEnv(tail(ps), env);
  }
}

/** lambda. */
// local
function xanT15TwLambda(e: unknown, env: unknown, gt: unknown): unknown {
  if ((!(pairp(tail(e)) && al_truthy(xanProperListP(head(tail(e))))))) {
    return xanT15TwPlain(e, env, gt);
  } else {
    const hasRet = (
      pairp(tail(tail(e)))
        ? (al_truthy(xanArrowSymP(nth(2n, e))) ? pairp(tail(tail(tail(e)))) : null)
        : null
    );
    const head_2 = (
      al_truthy(hasRet)
        ? [sym("lambda"), head(tail(e)), nth(2n, e), nth(3n, e)]
        : [sym("lambda"), head(tail(e))]
    );
    const body = (al_truthy(hasRet) ? tail(tail(tail(tail(e)))) : tail(tail(e)));
    const r = xanT15TwTails(body, xanT15ParamEnv(head(tail(e)), env), (al_truthy(hasRet) ? nth(3n, e) : null), gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok(xanAppendFast(head_2, al_at(r, 1n)), null);
    }
  }
}

/** Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation. */
export function xanT15TwDef(d: unknown, gt: unknown): unknown {
  if ((!(al_truthy(xanProperListP(d)) &&
    (xanProperListLen(d) >= 4n) &&
    al_truthy(xanProperListP(nth(2n, d)))))) {
    return xanT15Wok(d, null);
  } else {
    const sp = xanT15SplitTail(tail(tail(tail(d))));
    const rt = ((pairp(head(sp)) && al_truthy(xanArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
    const env = xanT15ParamEnv(nth(2n, d), new Map());
    const r = xanT15TwTails(tail(sp), env, rt, gt, null, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok(xanAppendFast([head(d), head(tail(d)), nth(2n, d)], xanAppendFast(head(sp), al_at(r, 1n))), null);
    }
  }
}

/** Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects. */
// local
function xanT15NormDef(d: unknown, gt: unknown): unknown {
  return xanT15MapAnnots(d, ((ty) => {
    const r = xanT15Norm(ty, gt, xanT15Budget());
    if (al_truthy(head(r))) {
      return tail(r);
    } else {
      return sym("__xan_unresolved");
    }
  }));
}

/** Finish an emitted def: normalize, reject unresolved projections, rewrite its calls. */
// local
function xanT15FinishDef(d: unknown, gt: unknown): unknown {
  const nd = xanT15NormDef(d, gt);
  if ((!(xanT15FindSym([nd], "__xan_unresolved") === null))) {
    return xanT15Wbad(("Unmodelled associated type binding: unresolved projection in " + formatSexp(head(tail(d)))), null);
  } else {
    return xanT15TwDef(nd, gt);
  }
}

/** Emit every method of one instance as a monomorphic def. */
// local
function xanT15EmitInst(inst: unknown, gt: unknown, acc: unknown): unknown {
  const tr = ((al_at(gt, 0n)).get(al_at(inst, 0n)) ?? null);
  return xanT15EmitMethods(al_at(tr, 3n), tr, inst, gt, acc);
}

/** Loop of xan-t15-emit-inst over the trait's methods (impl definitions first, then defaults). */
// local
function xanT15EmitMethods(ms: unknown, tr: unknown, inst: unknown, gt: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return [true, acc, null, null];
  } else {
    const m = head(ms);
    const own = al_map_get_or(al_at(inst, 2n), al_at(m, 0n), null);
    const bm = xanT15BindAssocs(mapKeys(al_at(tr, 2n)), inst, ((own === null) ? xanT15ZipMap(al_at(tr, 1n), al_at(inst, 1n), new Map()) : new Map()));
    const d = xanT15SubstDef(((own === null) ? al_at(m, 4n) : own), bm);
    const r = xanT15FinishDef(cons(head(d), cons(xanT15ImplName(al_at(tr, 0n), al_at(inst, 1n), al_at(m, 0n)), tail(tail(d)))), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15EmitMethods(tail(ms), tr, inst, gt, cons(al_at(r, 1n), acc));
    }
  }
}

/** Map each bare associated type name to the instance's binding. */
// local
function xanT15BindAssocs(as: unknown, inst: unknown, bm: unknown): unknown {
  if ((as === null)) {
    return bm;
  } else {
    return xanT15BindAssocs(tail(as), inst, mapPut(bm, head(as), al_map_get_or(al_at(inst, 3n), head(as), null)));
  }
}

/** Emit every instance of one constrained generic. */
// local
function xanT15EmitGen(gr: unknown, sols: unknown, gt: unknown, acc: unknown): unknown {
  if ((sols === null)) {
    return [true, acc, null, null];
  } else {
    const f = al_at(gr, 4n);
    const tuple_2 = xanT15SolTuple(head(sols), al_at(gr, 2n));
    const free = xanT15FreeVars(al_at(gr, 1n), al_at(gr, 2n));
    const nm = xanT15GenInstName(al_at(gr, 0n), tuple_2);
    const d = xanT15SubstDef(f, head(sols));
    const r = xanT15FinishDef(cons(head(d), cons(((free === null) ? nm : cons(nm, xanT15Syms(free))), tail(tail(d)))), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15EmitGen(gr, tail(sols), gt, cons(al_at(r, 1n), acc));
    }
  }
}

/** Header variables no constraint binds (they stay ordinary type parameters of every instance). */
// local
function xanT15FreeVars(vars: unknown, cvars: unknown): unknown {
  if ((vars === null)) {
    return null;
  } else if (al_truthy(member(head(vars), cvars))) {
    return xanT15FreeVars(tail(vars), cvars);
  } else {
    return cons(head(vars), xanT15FreeVars(tail(vars), cvars));
  }
}

/** True for an impl form of a Wave-T15 trait (either shape). */
// local
function xanT15T15ImplP(f: unknown, gt: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            al_truthy(xanProperListP(f))
              ? (
                (xanProperListLen(f) >= 2n)
                  ? (() => {
                    const h = (al_truthy(xanT15PimplP(f)) ? nth(2n, f) : head(tail(f)));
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
function xanT15EmitForm(f: unknown, gt: unknown): unknown {
  if ((!pairp(f))) {
    return xanT15Wok([f], null);
  } else if (al_truthy(xanT15TraitP(f))) {
    return xanT15Wok(null, null);
  } else if (al_truthy(xanT15T15ImplP(f, gt))) {
    return xanT15Wok(null, null);
  } else if ((al_truthy(xanDefHeadP(head(f))) &&
    pairp(tail(f)) &&
    pairp(head(tail(f))) &&
    (al_at(gt, 4n)).has(stringDowncase(al_str(head(head(tail(f)))))))) {
    return xanT15Wok(null, null);
  } else if ((al_truthy(xanDefHeadP(head(f))) && pairp(tail(f)) && al_truthy(xanT15WhereHdrP(head(tail(f)))))) {
    const sw = xanT15SplitWhere(tail(head(tail(f))), null);
    const r = xanT15TwDef(cons(head(f), cons(xanT15ToShorthand(head(tail(f)), tail(sw)), tail(tail(f)))), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok([al_at(r, 1n)], null);
    }
  } else if (al_truthy(xanDefHeadP(head(f)))) {
    const r = xanT15TwDef(f, gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok([al_at(r, 1n)], null);
    }
  } else if ((al_truthy(member(head(f), [sym("impl"), sym("trait")])) && al_truthy(xanProperListP(f)))) {
    const r = xanT15TwMembers(tail(f), gt, null);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15Wok([cons(head(f), al_at(r, 1n))], null);
    }
  } else {
    return xanT15Wok([f], null);
  }
}

/** Rewrite the defs among legacy impl and trait members. */
// local
function xanT15TwMembers(ms: unknown, gt: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return [true, reverse(acc), null, null];
  } else if ((pairp(head(ms)) && al_truthy(xanDefHeadP(head(head(ms)))))) {
    const r = xanT15TwDef(head(ms), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15TwMembers(tail(ms), gt, cons(al_at(r, 1n), acc));
    }
  } else {
    return xanT15TwMembers(tail(ms), gt, cons(head(ms), acc));
  }
}

/** Emit a whole program for one instance universe. */
// local
function xanT15EmitAll(forms: unknown, gt: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return [true, reverse(acc), null, null];
  } else {
    const r = xanT15EmitForm(head(forms), gt);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15EmitAll(tail(forms), gt, xanRevAppend(al_at(r, 1n), acc));
    }
  }
}

/** Emit every Wave-T15 instance method and generic instance. */
// local
function xanT15EmitGenerated(gt: unknown): unknown {
  const r = xanT15EmitInstsOf(mapKeys(al_at(gt, 2n)), gt, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xanT15EmitGensOf(mapKeys(al_at(gt, 4n)), gt, al_at(r, 1n));
  }
}

/** Instances of every trait. */
// local
function xanT15EmitInstsOf(tns: unknown, gt: unknown, acc: unknown): unknown {
  if ((tns === null)) {
    return [true, acc, null, null];
  } else {
    const r = xanT15EmitInstList(((al_at(gt, 2n)).get(head(tns)) ?? null), gt, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15EmitInstsOf(tail(tns), gt, al_at(r, 1n));
    }
  }
}

/** Instances of one trait. */
// local
function xanT15EmitInstList(is: unknown, gt: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return [true, acc, null, null];
  } else {
    const r = xanT15EmitInst(head(is), gt, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15EmitInstList(tail(is), gt, al_at(r, 1n));
    }
  }
}

/** Instances of every generic. */
// local
function xanT15EmitGensOf(gns: unknown, gt: unknown, acc: unknown): unknown {
  if ((gns === null)) {
    return [true, acc, null, null];
  } else {
    const gr = ((al_at(gt, 4n)).get(head(gns)) ?? null);
    const r = xanT15EmitGen(gr, al_at(gr, 5n), gt, acc);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT15EmitGensOf(tail(gns), gt, al_at(r, 1n));
    }
  }
}

/** Collect every Wave-T15 trait. */
// local
function xanT15CollectTraits(forms: unknown, gt: unknown): unknown {
  if ((forms === null)) {
    return cons(true, gt);
  } else if (al_truthy(xanT15TraitP(head(forms)))) {
    return xanLetOk((g2(xanT15AddTrait(head(forms), gt)))(), xanT15CollectTraits(tail(forms), g2));
  } else {
    return xanT15CollectTraits(tail(forms), gt);
  }
}

/** Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls. */
// local
function xanT15CollectLegacy(forms: unknown, gt: unknown): unknown {
  if ((forms === null)) {
    return gt;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("impl")) &&
    al_truthy(xanProperListP(head(forms))) &&
    (xanProperListLen(head(forms)) >= 2n) &&
    (!(al_truthy(xanT15T15ImplP(head(forms), gt)))))) {
    const f = head(forms);
    const pi = xanT15PimplP(f);
    const h = (al_truthy(pi) ? nth(2n, f) : head(tail(f)));
    if ((pairp(h) && symbolp(head(h)) && pairp(tail(h)))) {
      const tn = stringDowncase(al_str(head(h)));
      const k = (
        (al_truthy(pi) && pairp(head(tail(h))))
          ? ("ctor:" + stringDowncase(al_str(head(head(tail(h))))))
          : xanT15Tkey(head(tail(h)))
      );
      return xanT15CollectLegacy(tail(forms), xanT15Gt(al_at(gt, 0n), al_at(gt, 1n), al_at(gt, 2n), al_at(gt, 3n), al_at(gt, 4n), mapPut(al_at(gt, 5n), tn, cons(k, al_map_get_or(al_at(gt, 5n), tn, null))), al_at(gt, 6n), al_at(gt, 7n)));
    } else {
      return xanT15CollectLegacy(tail(forms), gt);
    }
  } else {
    return xanT15CollectLegacy(tail(forms), gt);
  }
}

/** Collect every impl of a Wave-T15 trait. */
// local
function xanT15CollectImpls(forms: unknown, gt: unknown): unknown {
  if ((forms === null)) {
    return cons(true, gt);
  } else if (al_truthy(xanT15T15ImplP(head(forms), gt))) {
    return xanLetOk(
      (g2(
        (
          al_truthy(xanT15PimplP(head(forms)))
            ? xanT15AddPimpl(head(forms), gt)
            : xanT15AddCimpl(head(forms), gt)
        )
      ))(),
      xanT15CollectImpls(tail(forms), g2)
    );
  } else {
    return xanT15CollectImpls(tail(forms), gt);
  }
}

/** Signatures of plain (unconstrained) defs: `(tvars param-types ret)`. */
// local
function xanT15CollectPsigs(forms: unknown, gt: unknown, sigs: unknown): unknown {
  if ((forms === null)) {
    return sigs;
  } else if ((pairp(head(forms)) &&
    al_truthy(xanDefHeadP(head(head(forms)))) &&
    (xanProperListLen(head(forms)) >= 4n) &&
    al_truthy(xanProperListP(nth(2n, head(forms)))) &&
    (!(al_truthy(xanT15GenP(head(tail(head(forms))), gt)))))) {
    const f = head(forms);
    const hdr = head(tail(f));
    const nm = (pairp(hdr) ? head(hdr) : hdr);
    const sp = xanT15SplitTail(tail(tail(tail(f))));
    const rt = ((pairp(head(sp)) && al_truthy(xanArrowSymP(head(head(sp))))) ? head(tail(head(sp))) : null);
    return xanT15CollectPsigs(tail(forms), gt, (
      symbolp(nm)
        ? mapPut(sigs, stringDowncase(al_str(nm)), [
          (pairp(hdr) ? head(xanT15PreVars(tail(hdr), null, null)) : null),
          xanT15ParamTys(nth(2n, f), null),
          rt
        ])
        : sigs
    ));
  } else {
    return xanT15CollectPsigs(tail(forms), gt, sigs);
  }
}

/** Parse every Wave-T15 constrained generic (solutions over the current instance universe). */
// local
function xanT15CollectGens(forms: unknown, gt: unknown, gens: unknown): unknown {
  if ((forms === null)) {
    return cons(true, gens);
  } else if ((pairp(head(forms)) &&
    al_truthy(xanDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    pairp(head(tail(head(forms)))) &&
    al_truthy(xanT15GenP(head(tail(head(forms))), gt)) &&
    al_truthy((() => {
      const sw = xanT15SplitWhere(tail(head(tail(head(forms)))), null);
      return al_bool((!(pairp(tail(sw)) &&
        al_truthy(xanT15LegacyOnlyP(tail(sw), head(xanT15PreVars(head(sw), null, null)), gt)) &&
        al_truthy(xanT15LegacyOnlyP(tail(xanT15PreVars(head(sw), null, null)), head(xanT15PreVars(head(sw), null, null)), gt)) &&
        (xanT15Projs(tail(head(forms)), al_at(gt, 6n), null) === null))));
    })()))) {
    return xanLetOk(
      (gr(xanT15ParseGen(head(forms), gt)))(),
      xanT15CollectGens(tail(forms), gt, mapPut(gens, al_at(gr, 0n), gr))
    );
  } else {
    return xanT15CollectGens(tail(forms), gt, gens);
  }
}

/** Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls. */
// local
function xanT15Demand(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) &&
    al_truthy(xanDefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    symbolp(head(tail(head(forms)))) &&
    (xanProperListLen(head(forms)) >= 4n))) {
    const d = head(forms);
    const sp = xanT15SplitTail(tail(tail(tail(d))));
    const rt = ((pairp(head(sp)) && al_truthy(xanArrowSymP(head(head(sp))))) ? [head(tail(head(sp)))] : null);
    return xanT15Demand(tail(forms), xanT15Subterms(xanAppendFast(xanT15ParamTys(nth(2n, d), null), xanAppendFast(rt, xanT15BodyAnnots(tail(sp), null))), acc));
  } else {
    return xanT15Demand(tail(forms), acc);
  }
}

/** Types annotated on let binders and lambda parameters inside body forms. */
// local
function xanT15BodyAnnots(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!(pairp(head(stk)) && al_truthy(xanProperListP(head(stk)))))) {
    return xanT15BodyAnnots(tail(stk), acc);
  } else if (al_eq(head(head(stk)), sym("quote"))) {
    return xanT15BodyAnnots(tail(stk), acc);
  } else if ((al_truthy(member(head(head(stk)), [sym("let"), sym("let*")])) && pairp(tail(head(stk))))) {
    return xanT15BodyAnnots(xanAppendFast(tail(tail(head(stk))), tail(stk)), xanT15BinderTys(head(tail(head(stk))), acc));
  } else if ((al_eq(head(head(stk)), sym("lambda")) && pairp(tail(head(stk))))) {
    return xanT15BodyAnnots(xanAppendFast(tail(tail(head(stk))), tail(stk)), xanAppendFast(xanT15ParamTys(head(tail(head(stk))), null), acc));
  } else {
    return xanT15BodyAnnots(xanAppendFast(tail(head(stk)), tail(stk)), acc);
  }
}

/** Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting). */
// local
function xanT15BinderTys(bs: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return acc;
  } else if ((pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs)))))) {
    return xanT15BinderTys(tail(bs), cons(head(tail(head(head(bs)))), acc));
  } else {
    return xanT15BinderTys(tail(bs), acc);
  }
}

/** Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key. */
// local
function xanT15Subterms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((pairp(head(stk)) && al_truthy(xanProperListP(head(stk))) && symbolp(head(head(stk))))) {
    return xanT15Subterms(xanAppendFast(tail(head(stk)), tail(stk)), xanT15AddTy(head(stk), acc));
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)) && (!al_truthy(xanT15KwP(head(stk)))))) {
    return xanT15Subterms(tail(stk), xanT15AddTy(head(stk), acc));
  } else {
    return xanT15Subterms(tail(stk), acc);
  }
}

/** Add a type to a key-deduplicated list. */
// local
function xanT15AddTy(ty: unknown, acc: unknown): unknown {
  if (al_truthy(xanT15TyMember(xanT15Tkey(ty), acc))) {
    return acc;
  } else {
    return cons(ty, acc);
  }
}

/** True when a type with this key is present. */
// local
function xanT15TyMember(k: string, tys: unknown): boolean {
  if ((tys === null)) {
    return null;
  } else if (al_equal(xanT15Tkey(head(tys)), k)) {
    return true;
  } else {
    return xanT15TyMember(k, tail(tys));
  }
}

/** Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types. */
// local
function xanT15PimplCands(pats: unknown, vars: unknown, dem: unknown): unknown {
  if ((pats === null)) {
    return [null];
  } else {
    const rest = xanT15PimplCands(tail(pats), vars, dem);
    const here = xanT15PosCands(head(pats), vars, dem, null);
    return xanT15Cross(here, rest, null);
  }
}

/** Demanded types matching one pattern position. */
// local
function xanT15PosCands(p: unknown, vars: unknown, dem: unknown, acc: unknown): unknown {
  if ((dem === null)) {
    return acc;
  } else if (al_truthy(head(xanT15Match(p, head(dem), vars, new Map(), new Map())))) {
    return xanT15PosCands(p, vars, tail(dem), cons(head(dem), acc));
  } else {
    return xanT15PosCands(p, vars, tail(dem), acc);
  }
}

/** Cartesian product step, capped. */
// local
function xanT15Cross(xs: unknown, rest: unknown, acc: unknown): unknown {
  if (((xs === null) || (xanProperListLen(acc) > 256n))) {
    return acc;
  } else {
    return xanT15Cross(tail(xs), rest, xanAppendFast(xanT15ConsEach(head(xs), rest, null), acc));
  }
}

/** Prefix one element onto each tuple. */
// local
function xanT15ConsEach(x: unknown, ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xanT15ConsEach(x, tail(ts), cons(cons(x, head(ts)), acc));
  }
}

/** Add an instance unless its tuple is already present. */
// local
function xanT15AddInst(inst: unknown, gt: unknown): unknown {
  if (((inst === null) || (!(xanT15FindInst(al_at(inst, 0n), al_at(inst, 1n), gt) === null)))) {
    return gt;
  } else {
    return xanT15Gt(al_at(gt, 0n), al_at(gt, 1n), mapPut(al_at(gt, 2n), al_at(inst, 0n), xanAppendFast(al_map_get_or(al_at(gt, 2n), al_at(inst, 0n), null), [inst])), al_at(gt, 3n), al_at(gt, 4n), al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n));
  }
}

/** Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept. */
// local
function xanT15Instantiate(tns: unknown, dem: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return gt;
  } else {
    return xanT15Instantiate(tail(tns), dem, xanT15InstPimpls(((al_at(gt, 3n)).get(head(tns)) ?? null), dem, gt));
  }
}

/** Loop of xan-t15-instantiate over one trait's parameterized impls. */
// local
function xanT15InstPimpls(pis: unknown, dem: unknown, gt: unknown): unknown {
  if ((pis === null)) {
    return gt;
  } else {
    return xanT15InstPimpls(tail(pis), dem, xanT15InstTuples(al_at(head(pis), 0n), head(pis), xanT15PimplCands(al_at(head(pis), 2n), xanT15MapCar(al_at(head(pis), 1n)), dem), gt));
  }
}

/** Add the instances of one parameterized impl at candidate tuples. */
// local
function xanT15InstTuples(tn: string, pi: unknown, tuples: unknown, gt: unknown): unknown {
  if ((tuples === null)) {
    return gt;
  } else {
    return xanT15InstTuples(tn, pi, tail(tuples), xanT15AddInst(xanT15PimplTry(pi, head(tuples), gt), gt));
  }
}

/** A missing instance request served by a parameterized impl, or nil. */
// local
function xanT15ServeNeed(need: unknown, gt: unknown): unknown {
  return xanT15ServeLoop(al_map_get_or(al_at(gt, 3n), head(need), null), tail(need), gt);
}

/** Loop of xan-t15-serve-need. */
// local
function xanT15ServeLoop(pis: unknown, tuple_2: unknown, gt: unknown): unknown {
  if ((pis === null)) {
    return null;
  } else {
    const i = xanT15PimplTry(head(pis), tuple_2, gt);
    if ((i === null)) {
      return xanT15ServeLoop(tail(pis), tuple_2, gt);
    } else {
      return i;
    }
  }
}

/** Every parameterized impl has at least one checked instance (design 6.1 per-target rule). */
// local
function xanT15ChkPimplUsed(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    const bad = xanT15UnusedPimpl(((al_at(gt, 3n)).get(head(tns)) ?? null), al_map_get_or(al_at(gt, 2n), head(tns), null));
    if ((bad === null)) {
      return xanT15ChkPimplUsed(tail(tns), gt);
    } else {
      return cons(
        null,
        ("Verification target impl of " + head(tns) + " for (" + xanT15TupleText(al_at(bad, 2n)) + ") has zero checked instances")
      );
    }
  }
}

/** A trait whose default methods no instance ever instantiates is a target with zero checked instances. */
// local
function xanT15ChkDefaultUsed(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else if ((!(xanT15UnusedDefault(al_at(((al_at(gt, 0n)).get(head(tns)) ?? null), 3n), al_map_get_or(al_at(gt, 2n), head(tns), null)) === null))) {
    return cons(
      null,
      ("Verification target default method " + xanT15UnusedDefault(al_at(((al_at(gt, 0n)).get(head(tns)) ?? null), 3n), al_map_get_or(al_at(gt, 2n), head(tns), null)) + " of trait " + head(tns) + " has zero checked instances (every instance overrides it)")
    );
  } else {
    return xanT15ChkDefaultUsed(tail(tns), gt);
  }
}

/** True when some method carries a default body. */
// local
function xanT15HasDefault(ms: unknown): boolean {
  if ((ms === null)) {
    return null;
  } else if ((!(al_at(head(ms), 4n) === null))) {
    return true;
  } else {
    return xanT15HasDefault(tail(ms));
  }
}

/** First default method that no instance inherits (each instance overrides it, or there is none), or nil. */
// local
function xanT15UnusedDefault(ms: unknown, is: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (((!(al_at(head(ms), 4n) === null)) && (!(al_truthy(xanT15InheritsP(al_at(head(ms), 0n), is)))))) {
    return al_at(head(ms), 0n);
  } else {
    return xanT15UnusedDefault(tail(ms), is);
  }
}

/** True when some instance does not override method `m`. */
// local
function xanT15InheritsP(m: string, is: unknown): boolean {
  if ((is === null)) {
    return null;
  } else if ((!((al_at(head(is), 2n)).has(m)))) {
    return true;
  } else {
    return xanT15InheritsP(m, tail(is));
  }
}

/** First parameterized impl no instance came from. */
// local
function xanT15UnusedPimpl(pis: unknown, is: unknown): unknown {
  if ((pis === null)) {
    return null;
  } else if (al_truthy(xanT15SomeInstOf(head(pis), is))) {
    return xanT15UnusedPimpl(tail(pis), is);
  } else {
    return head(pis);
  }
}

/** True when some parameterized-impl instance matches this impl's patterns. */
// local
function xanT15SomeInstOf(pi: unknown, is: unknown): boolean {
  if ((is === null)) {
    return null;
  } else if ((al_eq(al_at(head(is), 4n), sym("param")) &&
    al_truthy(head(xanT15MatchList(al_at(pi, 2n), al_at(head(is), 1n), xanT15MapCar(al_at(pi, 1n)), new Map(), new Map()))))) {
    return true;
  } else {
    return xanT15SomeInstOf(pi, tail(is));
  }
}

/**
 * One emission round over the current universe; a missing instance a parameterized impl can supply triggers
 * another round (bounded).
 */
// local
function xanT15Rounds(forms: unknown, gt: unknown, n: bigint): unknown {
  return xanLetOk(
    (_o(xanT15ChkOverlap(mapKeys(al_at(gt, 0n)), gt)))(
      _i(xanT15ChkAllInsts(mapKeys(al_at(gt, 2n)), gt)),
      gens(xanT15CollectGens(forms, gt, new Map())),
      _a(((n === 0n) ? xat9AuditT15Gens(forms, gens) : cons(true, null)))
    ),
    (() => {
      const gt2 = xanT15Gt(al_at(gt, 0n), al_at(gt, 1n), al_at(gt, 2n), al_at(gt, 3n), gens, al_at(gt, 5n), al_at(gt, 6n), al_at(gt, 7n));
      const r = xanT15EmitAll(forms, gt2, null);
      const g = (al_truthy(al_at(r, 0n)) ? xanT15EmitGenerated(gt2) : r);
      if ((al_truthy(al_at(r, 0n)) && al_truthy(al_at(g, 0n)))) {
        return xanLetOk(
          (_u(xanT15ChkPimplUsed(mapKeys(al_at(gt, 3n)), gt2)))(_d(xanT15ChkDefaultUsed(mapKeys(al_at(gt, 0n)), gt2))),
          cons(true, xanAppendFast(al_at(r, 1n), reverse(al_at(g, 1n))))
        );
      } else if (((!(al_at(g, 3n) === null)) && (n < 8n) && (!(xanT15ServeNeed(al_at(g, 3n), gt) === null)))) {
        return xanT15Rounds(forms, xanT15AddInst(xanT15ServeNeed(al_at(g, 3n), gt), gt), al_wrap((n + 1n)));
      } else {
        return cons(null, al_at(g, 1n));
      }
    })()
  );
}

/** Per-instance checks over every trait. */
// local
function xanT15ChkAllInsts(tns: unknown, gt: unknown): unknown {
  if ((tns === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (_c(xanT15ChkInsts(((al_at(gt, 2n)).get(head(tns)) ?? null), gt)))(),
      xanT15ChkAllInsts(tail(tns), gt)
    );
  }
}

/** Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`). */
export function xanT15AliasNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) && al_eq(head(head(forms)), sym("type")) && pairp(tail(head(forms))))) {
    const h = (pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms))));
    return xanT15AliasNames(tail(forms), ((symbolp(h) && (!(h === null))) ? mapPut(acc, stringDowncase(al_str(h)), true) : acc));
  } else {
    return xanT15AliasNames(tail(forms), acc);
  }
}

/** Lowercased names of every declared trait (Wave-T15 and legacy). */
export function xanT15TraitNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) && al_eq(head(head(forms)), sym("trait")) && pairp(tail(head(forms))))) {
    const h = (pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms))));
    return xanT15TraitNames(tail(forms), ((symbolp(h) && (!(h === null))) ? mapPut(acc, stringDowncase(al_str(h)), true) : acc));
  } else {
    return xanT15TraitNames(tail(forms), acc);
  }
}

/** True when a type expression mentions a type alias name. */
export function xanT15MentionsAliasP(ty: unknown, aliases: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_bool(aliases.has(stringDowncase(al_str(ty))));
  } else if (pairp(ty)) {
    return al_or(xanT15MentionsAliasP(head(ty), aliases), () => xanT15MentionsAliasP(tail(ty), aliases));
  } else {
    return null;
  }
}

/**
 * Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
 * alias could hide an overlap.
 */
export function xanT15AliasTargets(forms: unknown, aliases: unknown, tnames: unknown): unknown {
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
    if ((pairp(app) && al_truthy(xanT15MentionsAliasP(tail(app), aliases)))) {
      return cons(
        null,
        ("Unmodelled trait: impl target " + formatSexp(app) + " names a type alias; write the aliased type (coherence is checked on spelled types)")
      );
    } else {
      return xanT15AliasTargets(tail(forms), aliases, tnames);
    }
  } else {
    return xanT15AliasTargets(tail(forms), aliases, tnames);
  }
}

/**
 * Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
 * constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
 */
export function xanT15Traits(forms: unknown): unknown {
  if ((!al_truthy(xanT15TraitsPresentP(forms)))) {
    return cons(true, forms);
  } else {
    return xanLetOk(
      (_a(xanT15AliasTargets(forms, xanT15AliasNames(forms, new Map()), xanT15TraitNames(forms, new Map()))))(g1(xanT15CollectTraits(forms, xanT15Gt(new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map())))),
      (() => {
        const g2 = xanT15CollectLegacy(forms, g1);
        return xanLetOk(
          (g3(xanT15CollectImpls(forms, g2)))(),
          (() => {
            const g4 = xanT15Gt(al_at(g3, 0n), al_at(g3, 1n), al_at(g3, 2n), al_at(g3, 3n), al_at(g3, 4n), al_at(g3, 5n), al_at(g3, 6n), xanT15CollectPsigs(forms, g3, new Map()));
            const g5 = xanT15Instantiate(mapKeys(al_at(g4, 3n)), xanT15Demand(forms, null), g4);
            return xanT15Rounds(forms, g5, 0n);
          })()
        );
      })()
    );
  }
}

