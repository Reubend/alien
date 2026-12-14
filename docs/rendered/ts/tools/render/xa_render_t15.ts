// [Alien pure view (ts) | 347 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * xa_render_t15.aln: surface grammar, structural record types and static witness selection.
 * Identify a reserved keyword without confusing it with a type or declaration name.
 */
// local
function xarT15KeywordP(x: unknown): boolean {
  return (symbolp(x) ? ((!(x === null)) ? stringEqAt(al_str(x), 0n, ":") : null) : null);
}

/** Recognize all four definition spellings, including private impl methods. */
// local
function xarT15DefHeadP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (() => {
        const s = xarKeyBase(stringDowncase(al_str(x)));
        return al_or(xarStrEq2(s, "def", "def-"), () => xarStrEq2(s, "defun", "defun-local"));
      })()
      : null
  );
}

/** Normalize bare impl parameters to one-element shorthand groups for unary-era render helpers. */
export function xarT15ImplParams(f: unknown): unknown {
  if (al_truthy(xarT15ParamImplP(f))) {
    return xarMapList(
      head(tail(f)),
      ((p) => {
        if (pairp(p)) {
          return p;
        } else {
          return [p];
        }
      })
    );
  } else {
    return null;
  }
}

/** Distinguish parameterized headers from ordinary definition and associated-type entries. */
export function xarT15ParamImplP(f: unknown): boolean {
  const h = nth(2n, f);
  return (
    pairp(h)
      ? (
        al_truthy(xarProperListP(h))
          ? (
            symbolp(head(h)) &&
            (
              al_bool((!(head(h) === null))) &&
              (
                al_bool((!al_truthy(xarT15KeywordP(head(h))))) &&
                al_bool((!al_truthy(xarT15DefHeadP(head(h)))))
              )
            )
          )
          : null
      )
      : null
  );
}

/** Stop header parameters at the first keyword, returning the separate constraint tail. */
// local
function xarT15SplitWhere(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(acc), null];
  } else if (al_eq(head(xs), sym(":where"))) {
    return [reverse(acc), tail(xs)];
  } else {
    return xarT15SplitWhere(tail(xs), cons(head(xs), acc));
  }
}

/** Return just the old-style type parameter declarations in a function header. */
export function xarT15HeaderParams(hdr: unknown): unknown {
  if (pairp(hdr)) {
    const [ps, _cs] = xarT15SplitWhere(tail(hdr), null);
    return ps;
  } else {
    return null;
  }
}

/** Return explicit constraints without treating their heads as type parameters. */
export function xarT15Where(hdr: unknown): unknown {
  if (pairp(hdr)) {
    const [_ps, cs] = xarT15SplitWhere(tail(hdr), null);
    return cs;
  } else {
    return null;
  }
}

/** Check the whole header, including the optional, nonempty constraint tail. */
export function xarT15FnHdrTailP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return al_bool((xs === null));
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
  } else if (al_truthy(xarT15KeywordP(head(xs)))) {
    return null;
  } else if ((symbolp(head(xs)) || al_truthy(xarTparamConstrainedP(head(xs))))) {
    return xarT15FnHdrTailP(tail(xs));
  } else {
    return null;
  }
}

/** Keep native AST symbols in the declaration order used by the witness tuple. */
export function xarT15TraitParams(f: unknown): unknown {
  if (pairp(head(tail(f)))) {
    return tail(head(tail(f)));
  } else {
    return null;
  }
}

/** Keep all target positions; the legacy unary accessor exposes only the first. */
export function xarT15ImplTypes(f: unknown): unknown {
  return tail((al_truthy(xarT15ParamImplP(f)) ? nth(2n, f) : head(tail(f))));
}

/** Find the trait name without throwing away the original casing. */
export function xarT15ImplTrait(f: unknown): unknown {
  return head((al_truthy(xarT15ParamImplP(f)) ? nth(2n, f) : head(tail(f))));
}

/** Recognize associated declarations and bindings independently of method headers. */
export function xarT15AssocP(x: unknown): boolean {
  return (pairp(x) && (al_eq(head(x), sym(":type")) && (pairp(tail(x)) && symbolp(head(tail(x))))));
}

/** Extract associated entries in source order, preserving declaration bounds or impl types. */
export function xarT15Assocs(f: unknown): unknown {
  return xarFilter(
    (
      (al_eq(head(f), sym("impl")) && al_truthy(xarT15ParamImplP(f)))
        ? tail(tail(tail(f)))
        : tail(tail(f))
    ),
    xarT15AssocP
  );
}

/** Select the T15 path while keeping unary traits without associated types on the old path. */
export function xarT15TraitP(f: unknown): boolean {
  return (
    al_truthy(xarTraitFormP(f))
      ? (pairp(tail(xarT15TraitParams(f))) || pairp(xarT15Assocs(f)))
      : null
  );
}

/** Identify impls which must never use the unary dispatcher or unary mangling. */
export function xarT15ImplP(f: unknown, env: unknown, stbl: unknown): boolean {
  return (
    pairp(tail(xarT15ImplTypes(f)))
      ? true
      : (
        pairp(xarT15Assocs(f))
          ? true
          : (
            al_truthy(stbl)
              ? xarT15TraitP(xarTraitFormOf(xarResolveTraitKeyEnv(al_str(xarT15ImplTrait(f)), env, stbl), stbl))
              : null
          )
      )
  );
}

/** Label a constructor pattern by its head, not its local type variable names. */
// local
function xarT15PatternLabel(ty: unknown): string {
  return xarLabelIdent(stringDowncase(al_str((pairp(ty) ? head(ty) : ty))));
}

/** Build a stable witness stem from every impl target position. */
export function xarT15WitnessRaw(trait: unknown, patterns: unknown): string {
  return (xarLabelIdent(al_str(trait)) + "_" + stringJoin(xarMapList(patterns, xarT15PatternLabel), "_"));
}

/** Identify record type syntax before generic application handling or uniqueness erasure. */
export function xarT15RecordP(ty: unknown): boolean {
  return (
    pairp(ty) &&
    (
      al_eq(head(ty), sym("record")) ||
      (al_eq(head(ty), sym("!record")) || al_eq(head(ty), sym("&record")))
    )
  );
}

/** Distinguish an optional field from a required field whose value can be nil. */
export function xarT15RecordOptionalP(f: unknown): boolean {
  return al_eq(head(tail(f)), sym(":opt"));
}

/** Return the field's value type without interpreting an optional marker as a type. */
export function xarT15RecordFieldType(f: unknown): unknown {
  if (al_truthy(xarT15RecordOptionalP(f))) {
    return nth(2n, f);
  } else {
    return head(tail(f));
  }
}

/** Compare keyword labels bytewise for a stable field order independent of input order. */
// local
function xarT15KeyLessP(a: string, b: string, i: bigint): boolean {
  if ((i >= al_len(a))) {
    return al_bool((i < al_len(b)));
  } else if ((i >= al_len(b))) {
    return null;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xarT15KeyLessP(a, b, al_wrap((i + 1n)));
  }
}

/** Insert one field into canonical order, rejecting repeated runtime key labels. */
// local
function xarT15RecordInsert(f: unknown, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return xarRevAppend(acc, [f]);
  } else {
    const a = stringDowncase(al_str(head(f)));
    const b = stringDowncase(al_str(caar(fields)));
    if (al_equal(a, b)) {
      throw new Error(("render: duplicate record key " + a));
    } else if (al_truthy(xarT15KeyLessP(a, b, 0n))) {
      return xarRevAppend(acc, cons(f, fields));
    } else {
      return xarT15RecordInsert(f, tail(fields), cons(head(fields), acc));
    }
  }
}

/** Validate field shapes and split the optional row tail away from canonical field data. */
// local
function xarT15RecordParts(xs: unknown, fields: unknown, unique: unknown): unknown {
  if ((xs === null)) {
    return [fields, null, null, unique];
  } else if ((!pairp(xs))) {
    throw new Error("render: improper record type");
  } else if (al_eq(head(xs), sym("&open"))) {
    if (((tail(xs) === null) ||
      (pairp(tail(xs)) && symbolp(head(tail(xs))) && (tail(tail(xs)) === null)))) {
      return [fields, true, head(tail(xs)), unique];
    } else {
      throw new Error("render: &open must be the last record item, optionally followed by a row variable");
    }
  } else {
    const f = head(xs);
    const n = xarProperListLen(f);
    if ((pairp(f) &&
      al_truthy(xarT15KeywordP(head(f))) &&
      (al_len(al_str(head(f))) > 1n) &&
      al_truthy((al_truthy(xarT15RecordOptionalP(f)) ? al_bool((n === 3n)) : al_bool((n === 2n)))))) {
      return xarT15RecordParts(tail(xs), xarT15RecordInsert(f, fields, null), unique);
    } else {
      throw new Error(("render: malformed record field " + formatSexp(f)));
    }
  }
}

/** Resolve record aliases and return (sorted-fields open-p row-symbol unique-p). */
export function xarT15RecordInfo(ty: unknown, env: unknown, stbl: unknown): unknown {
  const rt = ((al_truthy(stbl) && symbolp(ty)) ? xarExpandTyAlias(ty, env, stbl, 8n) : ty);
  if (al_truthy(xarT15RecordP(rt))) {
    return xarT15RecordParts(tail(rt), null, al_eq(head(rt), sym("!record")));
  } else {
    return null;
  }
}

/** Find a canonical field by its literal keyword label, or nil for a missing field. */
export function xarT15RecordField(info: unknown, key: unknown): unknown {
  return xarT15RecordFieldLoop(head(info), stringDowncase(al_str(key)));
}

/** Walk the canonical shape without sending labels through identifier sanitization. */
// local
function xarT15RecordFieldLoop(fs: unknown, key: string): unknown {
  if ((!pairp(fs))) {
    return null;
  } else if (al_equal(stringDowncase(al_str(caar(fs))), key)) {
    return head(fs);
  } else {
    return xarT15RecordFieldLoop(tail(fs), key);
  }
}

/** Render a field value with the same type printer used for normal parameters on its target. */
export function xarT15TypeIn(ty: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  if (al_equal(lang, "go")) {
    return xarGoRenderTypeTp(ty, kw, env, stbl, tpset);
  } else if (al_equal(lang, "cpp")) {
    return xarCppRenderTypeTp(ty, kw, env, stbl, tpset);
  } else if (al_equal(lang, "erl")) {
    return xarErlRenderType(ty, env, stbl, tpset);
  } else if (al_equal(lang, "swift")) {
    return xarSwRenderTypeTp(ty, kw, env, stbl, tpset);
  } else if (al_equal(lang, "kotlin")) {
    return xarKtRenderTypeTp(ty, kw, env, stbl, tpset);
  } else {
    return xarRenderTypeIn(ty, lang, kw, env, stbl);
  }
}

/** Keep embedded comment terminators, newlines and nested comments out of type comments. */
// local
function xarT15CommentSafe(s: string): string {
  return xarCppSanitizeComment(xarStripBlkCmts(s), true);
}

/** Format one field with target-specific required/optional notation. */
// local
function xarT15RecordFieldText(f: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const key = al_str(head(f));
  const ty = xarT15RecordFieldType(f);
  const opt = xarT15RecordOptionalP(f);
  const rt = xarT15TypeIn(ty, lang, kw, env, stbl, tpset);
  if (al_equal(lang, "ts")) {
    return (xarEscapeStr(key) + (al_truthy(opt) ? "?: " : ": ") + rt + ((al_truthy(opt) && (!al_truthy(xarTyOptP(ty)))) ? " | null" : ""));
  } else if (al_equal(lang, "py")) {
    if (al_truthy(opt)) {
      return (xarEscapeStr(key) + "?: " + rt);
    } else {
      return (key + " " + formatSexp(ty));
    }
  } else if (al_equal(lang, "erl")) {
    return (xarErlEscapeAtomQ(key) + (al_truthy(opt) ? " => " : " := ") + rt);
  } else {
    return (xarT15CommentSafe(key) + (al_truthy(opt) ? "?: " : (al_equal(lang, "go") ? " " : ": ")) + xarT15CommentSafe(rt));
  }
}

/** Project structural information while retaining the target's native heterogeneous map ABI. */
export function xarT15RenderRecord(ty: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const info = xarT15RecordInfo(ty, env, stbl);
  const open = head(tail(info));
  const uq = nth(3n, info);
  if (al_equal(lang, "js")) {
    return "Map<symbol, *>";
  } else if (al_equal(lang, "compact")) {
    return formatSexp(ty);
  } else if ((al_equal(lang, "ts") && al_truthy(open))) {
    return ((al_truthy(uq) ? "/** @unique */ " : "") + "ReadonlyMap<unknown, unknown>");
  } else {
    const base = (al_equal(lang, "go") ? "map[any]any" : (al_equal(lang, "rust") ? "HashMap<Val, Val>" : (al_equal(lang, "cpp") ? "AlMap" : (al_equal(lang, "swift") ? "[AnyHashable: Any]" : "Map<Any, Any?>"))));
    const fs = xarMapList(
      head(info),
      ((f) => {
        return xarT15RecordFieldText(f, lang, kw, env, stbl, tpset);
      })
    );
    const s = stringJoin(fs, (al_truthy(xarStrEq2(lang, "ts", "go")) ? "; " : ", "));
    if (al_equal(lang, "ts")) {
      return ((al_truthy(uq) ? "/** @unique */ " : "") + "AlRecord<{ " + s + " }>");
    } else if (al_equal(lang, "erl")) {
      return ("#{" + s + (al_truthy(open) ? (al_truthy(fs) ? ", _ => term()" : "_ => term()") : "") + "}");
    } else if (al_equal(lang, "py")) {
      return ("Annotated[dict[" + (al_truthy(open) ? "Any" : "_AlSym") + ", Any], " + xarEscapeStr(("record " + s + (al_truthy(open) ? " open" : "") + (al_truthy(uq) ? " @unique" : ""))) + "]");
    } else {
      return (base + " /* record {" + s + "}" + (al_truthy(open) ? " open" : "") + ((al_truthy(uq) && al_equal(lang, "swift")) ? " inout" : "") + " */");
    }
  }
}

/** Collect row variables only from record row positions, never field labels or field types. */
// local
function xarT15RowVars(todo: unknown, acc: unknown): unknown {
  if ((!pairp(todo))) {
    return acc;
  } else {
    const x = head(todo);
    const rest = tail(todo);
    if (al_truthy(xarT15RecordP(x))) {
      const info = xarT15RecordParts(tail(x), null, al_eq(head(x), sym("!record")));
      return xarT15RowVars(xarRevAppend(xarMapList(head(info), xarT15RecordFieldType), rest), (al_truthy(nth(2n, info)) ? mapPut(acc, al_str(nth(2n, info)), true) : acc));
    } else if (pairp(x)) {
      return xarT15RowVars(xarPushListRev(x, rest), acc);
    } else {
      return xarT15RowVars(rest, acc);
    }
  }
}

/** Detect a row variable used in a value type before erasing its target-side generic. */
// local
function xarT15RowValueUse(xs: unknown, rows: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    const x = head(xs);
    const rest = tail(xs);
    if (al_truthy(xarT15RecordP(x))) {
      const fs = head(xarT15RecordInfo(x, null, null));
      return xarT15RowValueUse(xarRevAppend(xarMapList(fs, xarT15RecordFieldType), rest), rows);
    } else if (pairp(x)) {
      return xarT15RowValueUse(xarPushListRev(x, rest), rows);
    } else if ((symbolp(x) && rows.has(stringDowncase(al_str(x))))) {
      return x;
    } else {
      return xarT15RowValueUse(rest, rows);
    }
  }
}

/** Remove runtime-erased row variables without reordering type variables or constraints. */
// local
function xarT15EraseRowHeader(hdr: unknown, typedForms: unknown): unknown {
  if ((!pairp(hdr))) {
    return hdr;
  } else {
    const rows = xarT15RowVars(typedForms, new Map());
    const ps = xarFilter(
      xarT15HeaderParams(hdr),
      ((x) => {
        return al_bool((!rows.has(xarTparamEltName(x))));
      })
    );
    const cs = xarT15Where(hdr);
    const bad = (pairp(mapKeys(rows)) ? xarT15RowValueUse(typedForms, rows) : null);
    if (al_truthy(bad)) {
      throw new Error(("render: row variable " + al_str(bad) + " also occurs as a value type"));
    } else if (al_truthy(cs)) {
      return cons(head(hdr), xarAppendFast(ps, cons(sym(":where"), cs)));
    } else if (al_truthy(ps)) {
      return cons(head(hdr), ps);
    } else {
      return head(hdr);
    }
  }
}

/** Extract a shallow application head for the inference and registry passes. */
// local
function xarT15Head(x: unknown): string {
  if ((pairp(x) && symbolp(head(x)))) {
    return stringDowncase(al_str(head(x)));
  } else {
    return "";
  }
}

/** Attach the lexical module to a local declaration key without double-qualifying imports. */
// local
function xarT15Key(scope: string, x: unknown): string {
  const raw = stringDowncase(al_str(x));
  if ((al_equal(scope, "") || al_truthy(xarKeyMod(raw)))) {
    return raw;
  } else {
    return (scope + "/" + raw);
  }
}

/** Resolve the canonical declaration key through a scope's import aliases and unqualified imports. */
// local
function xarT15ImportKey(rg: unknown, ns: string, x: unknown, scope: string, ctx: unknown): string {
  const raw = stringDowncase(al_str(x));
  const home = xarKeyMod(raw);
  const local = xarT15Key(scope, x);
  const member = xarKeyBase(raw);
  if (al_truthy(home)) {
    return (al_map_get_or(ctx, ("__al_" + home), home) + "/" + member);
  } else if (rg.has((ns + local))) {
    return local;
  } else {
    const from = (ctx.get(("__uq_" + raw)) ?? null);
    if ((al_truthy(from) && rg.has((ns + from + "/" + raw)))) {
      return (from + "/" + raw);
    } else {
      return raw;
    }
  }
}

/** Look up a declaration in the current scope through one common import-resolution rule. */
// local
function xarT15Find(rg: unknown, ns: string, x: unknown, scope: string, ctx: unknown): unknown {
  return (rg.get((ns + xarT15ImportKey(rg, ns, x, scope, ctx))) ?? null);
}

/** Read annotated parameter types without dropping untyped entries and their argument positions. */
// local
function xarT15FormalTypes(ps: unknown): unknown {
  return xarMapList(
    xarStripRestMarker(ps, null),
    ((p) => {
      const [_nm, _ht, ty] = xarSplitTypedItem(p);
      return ty;
    })
  );
}

/** Read return annotations even on bodyless method forms. */
// local
function xarT15Return(xs: unknown): unknown {
  if ((pairp(xs) && al_eq(head(xs), sym("->")) && pairp(tail(xs)))) {
    return head(tail(xs));
  } else {
    return null;
  }
}

/** Find a declaration header by method's unqualified source name. */
// local
function xarT15MethodDecl(ds: unknown, method: string): unknown {
  if ((!pairp(ds))) {
    return null;
  } else if (al_equal(xarT15BindKey(caar(ds)), method)) {
    return head(ds);
  } else {
    return xarT15MethodDecl(tail(ds), method);
  }
}

/** Instantiate call parameter types for target-specific argument adaptation (pairs, optionals, records). */
export function xarT15CallFormalTypes(info: unknown, method: unknown, env: unknown, stbl: unknown): unknown {
  const key = xarResolveTraitKeyEnv(al_str(head(info)), env, stbl);
  const tf = xarTraitFormOf(key, stbl);
  const d = xarT15MethodDecl(xarTraitMethods(tf), xarKeyBase(xarT15BindKey(method)));
  const vars = xarT15ZipBindings(xarT15TraitParams(tf), nth(2n, info), new Map());
  if (al_truthy(d)) {
    return xarMapList(
      xarT15FormalTypes(head(tail(d))),
      ((ty) => {
        return xarT15Subst(ty, vars);
      })
    );
  } else {
    return null;
  }
}

/** Find a declaration's trait methods and the owner of each associated type for late resolution. */
// local
function xarT15IndexTrait(f: unknown, scope: string, rg: unknown): unknown {
  const [raw, _tp] = xarTraitHdr(f);
  const key = xarT15Key(scope, raw);
  const __th_1 = f;
  const __th_2 = mapPut(rg, ("trait/" + key), __th_1);
  const __th_3 = xarT15IndexMethods(xarTraitMethods(f), key, scope, __th_2);
  return xarT15IndexAssocs(xarT15Assocs(f), key, scope, __th_3);
}

/** Key trait methods separately from ordinary call sites. */
// local
function xarT15IndexMethods(ds: unknown, key: string, scope: string, rg: unknown): unknown {
  if ((!pairp(ds))) {
    return rg;
  } else {
    const d = head(ds);
    return xarT15IndexMethods(tail(ds), key, scope, mapPut(rg, ("method/" + xarT15Key(scope, head(d))), [key, d]));
  }
}

/** Key associated types in the same lexical scope as their declaring trait. */
// local
function xarT15IndexAssocs(ds: unknown, key: string, scope: string, rg: unknown): unknown {
  if ((!pairp(ds))) {
    return rg;
  } else {
    return xarT15IndexAssocs(tail(ds), key, scope, mapPut(rg, ("assoc/" + xarT15Key(scope, head(tail(head(ds))))), key));
  }
}

/** Index constructor parameter types so nested calls can use the enclosing field's expected type. */
// local
function xarT15IndexCtor(hdr: unknown, fs: unknown, scope: string, rg: unknown): unknown {
  const nm = (pairp(hdr) ? head(hdr) : hdr);
  const sig = [hdr, xarT15FormalTypes(fs), hdr];
  const key = xarT15Key(scope, nm);
  const mk = xarT15Key(scope, ("make-" + al_str(nm)));
  return mapPut(mapPut(rg, ("sig/" + key), sig), ("sig/" + mk), sig);
}

/** Record each ADT constructor with the owner type's annotated result. */
// local
function xarT15IndexVariants(xs: unknown, hdr: unknown, scope: string, rg: unknown): unknown {
  if ((!pairp(xs))) {
    return rg;
  } else {
    const v = head(xs);
    const nm = (pairp(v) ? head(v) : v);
    const sig = [hdr, (pairp(v) ? xarT15FormalTypes(tail(v)) : null), hdr];
    return xarT15IndexVariants(tail(xs), hdr, scope, mapPut(rg, ("sig/" + xarT15Key(scope, nm)), sig));
  }
}

/** Index one scope before rewriting expressions, so forward references resolve identically. */
// local
function xarT15Index(forms: unknown, scope: string, rg: unknown): unknown {
  if ((!pairp(forms))) {
    return rg;
  } else {
    const f = head(forms);
    const h = xarT15Head(f);
    const rg1 = ((al_equal(h, "module") && symbolp(head(tail(f)))) ? xarT15Index(tail(tail(f)), xarT15Key(scope, head(tail(f))), rg) : (al_truthy(xarTraitFormP(f)) ? xarT15IndexTrait(f, scope, rg) : (al_truthy(xarImplFormP(f)) ? rg : ((pairp(f) &&
      al_truthy(xarT15DefHeadP(head(f))) &&
      pairp(tail(tail(f))) &&
      al_truthy(xarFnHdrP(head(tail(f))))) ? (() => {
      const hdr = head(tail(f));
      const nm = (pairp(hdr) ? head(hdr) : hdr);
      return mapPut(rg, ("sig/" + xarT15Key(scope, nm)), [hdr, xarT15FormalTypes(nth(2n, f)), xarT15Return(tail(tail(tail(f))))]);
    })() : ((al_equal(h, "type") && symbolp(head(tail(f))) && pairp(tail(tail(f)))) ? mapPut(rg, ("alias/" + xarT15Key(scope, head(tail(f)))), nth(2n, f)) : ((al_truthy(xarStrEq2(h, "struct", "defstruct")) && pairp(tail(f))) ? xarT15IndexCtor(head(tail(f)), tail(tail(f)), scope, rg) : ((al_truthy(xarStrEq2(h, "data", "deftype")) && pairp(tail(f))) ? xarT15IndexVariants(tail(tail(f)), head(tail(f)), scope, rg) : rg)))))));
    return xarT15Index(tail(forms), scope, rg1);
  }
}

/** Build the ordinary stbl projection-owner entry during the renderer's trait prescan. */
export function xarT15RegisterProjections(f: unknown, key: string, stbl: unknown): unknown {
  return xarT15RegisterProjectionsLoop(xarT15Assocs(f), stringToSymbol(key), stbl);
}

/** Preserve raw owner names in the lookup consumed by target type printers. */
// local
function xarT15RegisterProjectionsLoop(as: unknown, owner: unknown, stbl: unknown): unknown {
  if ((!pairp(as))) {
    return stbl;
  } else {
    return xarT15RegisterProjectionsLoop(tail(as), owner, (() => {
      const name = xarT15BindKey(head(tail(head(as))));
      const home = xarKeyMod(al_str(owner));
      const table = mapPut(stbl, ("__t15_assoc_" + name), owner);
      if (al_truthy(home)) {
        return mapPut(table, ("__t15_assoc_" + home + "/" + name), owner);
      } else {
        return table;
      }
    })());
  }
}

/** Identify a projection in a type, leaving ordinary generic constructors alone. */
export function xarT15ProjectionTrait(ty: unknown, stbl: unknown): unknown {
  if ((al_truthy(stbl) && pairp(ty) && symbolp(head(ty)))) {
    return (stbl.get(("__t15_assoc_" + stringDowncase(al_str(head(ty))))) ?? null);
  } else {
    return null;
  }
}

/** Spell projected types natively for Rust, as the in-scope trait assoc parameter when bound, else synthetic `ElemC`. */
export function xarT15RenderProjection(ty: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown): string {
  const owner = xarT15ProjectionTrait(ty, stbl);
  const tpset = xarEffTpset(null, stbl);
  const bound = ((tpset === null) ? null : (tpset.get(stringDowncase(al_str(head(ty)))) ?? null));
  if ((al_equal(lang, "rust") && pairp(tail(ty)))) {
    const params = xarRenderTypeListIn(tail(ty), lang, kw, env, stbl, null);
    const name = xarTraitPascalIn(al_str(owner), env, stbl, kw, lang);
    const suffix = (pairp(tail(params)) ? ("<" + stringJoin(tail(params), ", ") + ">") : "");
    return ("<" + head(params) + " as " + name + suffix + ">::" + xarPascalIdent(al_str(head(ty)), kw));
  } else if ((!(bound === null))) {
    return bound;
  } else {
    return xarT15ProjectionParam(ty);
  }
}

/** Name an unresolved abstract projection without confusing it with an application constructor. */
export function xarT15ProjectionParam(ty: unknown): string {
  return bytesConcat(
    xarMapList(
      ty,
      ((p) => {
        return xarPascalIdent(xarTyExprLabel(p), new Map());
      })
    )
  );
}

/** Infer a declared field after a literal-key read, retaining the distinction between absence and nil. */
// local
function xarT15InferField(x: unknown, h: string, stbl: unknown): unknown {
  const raw = xarT15Infer(head(tail(x)), stbl);
  const info = xarT15RecordInfo(raw, null, stbl);
  const k = xarT15QuotedKey(nth(2n, x));
  const f = ((al_truthy(info) && al_truthy(k)) ? xarT15RecordField(info, k) : null);
  if ((!al_truthy(f))) {
    return null;
  } else {
    const ty = xarT15RecordFieldType(f);
    if ((al_truthy(xarStrEq2(h, "get", "map-get")) &&
      al_truthy(xarT15RecordOptionalP(f)) &&
      (!al_truthy(xarTyOptP(ty))))) {
      return [sym("?"), ty];
    } else {
      return ty;
    }
  }
}

/** Read a native pair element type while preserving dynamic fallback for proper lists. */
export function xarT15PairItemType(expr: unknown, i: bigint, stbl: unknown): unknown {
  const ty = xarInferArgTy(expr, stbl);
  if (al_equal(xarT15Head(ty), "pair")) {
    return nth(al_wrap((i + 1n)), ty);
  } else {
    return null;
  }
}

/** Read native returns and record field types for backends that need typed map operations. */
export function xarT15Infer(x: unknown, stbl: unknown): unknown {
  const h = xarT15Head(x);
  if (al_equal(h, "__xar_t15_call")) {
    return nth(5n, head(tail(x)));
  } else if ((al_truthy(xarStrEq2(h, "get", "map-get")) || al_truthy(xarStrEq2(h, "get-or", "map-get-or")))) {
    return xarT15InferField(x, h, stbl);
  } else if ((al_truthy(xarStrEq2(h, "put", "map-put")) || al_truthy(xarStrEq2(h, "del", "map-del")))) {
    return xarT15Infer(head(tail(x)), stbl);
  } else if ((pairp(x) && symbolp(head(x)))) {
    return al_or(
      xarInferArgTy(x, stbl),
      () => (al_truthy(stbl) ? (stbl.get(("__t15_ret_" + h)) ?? null) : null)
    );
  } else {
    return xarInferArgTy(x, stbl);
  }
}

/** Keep known record returns available to later nested field reads. */
export function xarT15RegisterRecordReturn(f: unknown, rt: unknown, stbl: unknown): unknown {
  if ((al_truthy(rt) && al_truthy(xarT15RecordInfo(rt, null, stbl)))) {
    const [_sym, raw, _tps] = xarSplitFnHdr(head(tail(f)));
    return mapPut(stbl, ("__t15_ret_" + stringDowncase(raw)), rt);
  } else {
    return stbl;
  }
}

/** Extract a declared variable name from either a bare declaration or shorthand bounds. */
// local
function xarT15TpSym(x: unknown): unknown {
  if (pairp(x)) {
    return head(x);
  } else {
    return x;
  }
}

/** Keep bound lookup case-insensitive while preserving source AST on reconstruction. */
// local
function xarT15BindKey(x: unknown): string {
  return stringDowncase(al_str(x));
}

/** Treat dynamic and unparameterized container types as evidence-free, not as bindings. */
// local
function xarT15ImpreciseP(x: unknown): boolean {
  return (
    (x === null)
      ? true
      : (
        symbolp(x)
          ? (() => {
            const n = xarT15BindKey(x);
            return al_or(
              xarStrEq2(n, "any", "val"),
              () => al_or(
                xarStrEq2(n, "map", "vec"),
                () => al_or(xarStrEq2(n, "list", "pvec"), () => al_equal(n, "pair"))
              )
            );
          })()
          : null
      )
  );
}

/** Canonicalize only interchangeable primitive spellings, never erase their Alien distinctions. */
// local
function xarT15PrimKey(x: unknown): string {
  const n = xarT15BindKey(x);
  if (al_equal(n, "fixnum")) {
    return "i64";
  } else if (al_equal(n, "string")) {
    return "str";
  } else if (al_equal(n, "float")) {
    return "f64";
  } else if (al_equal(n, "boolean")) {
    return "bool";
  } else if (al_equal(n, "symbol")) {
    return "sym";
  } else {
    return n;
  }
}

/** Transform record fields while preserving the row tail as syntax. */
// local
function xarT15MapRecordItems(xs: unknown, f: unknown): unknown {
  if (((!pairp(xs)) || al_eq(head(xs), sym("&open")))) {
    return xs;
  } else {
    return cons(f(head(xs)), xarT15MapRecordItems(tail(xs), f));
  }
}

/** Apply an instance substitution through nested type expressions without replacing constructors. */
// local
function xarT15Subst(ty: unknown, bs: unknown): unknown {
  if (symbolp(ty)) {
    return al_map_get_or(bs, xarT15BindKey(ty), ty);
  } else if (al_truthy(xarT15QuotedP(ty))) {
    return ty;
  } else if (al_truthy(xarT15RecordP(ty))) {
    return cons(
      head(ty),
      xarT15MapRecordItems(tail(ty), ((x) => {
        return xarT15Subst(x, bs);
      }))
    );
  } else if (pairp(ty)) {
    return cons(
      (symbolp(head(ty)) ? head(ty) : xarT15Subst(head(ty), bs)),
      xarMapList(
        tail(ty),
        ((x) => {
          return xarT15Subst(x, bs);
        })
      )
    );
  } else {
    return ty;
  }
}

/** Associate equal projections with their declared equality target. */
// local
function xarT15Equality(ty: unknown, cs: unknown): unknown {
  if ((!pairp(cs))) {
    return null;
  } else if ((al_eq(caar(cs), sym("=")) && al_equal(ty, head(tail(head(cs)))))) {
    return nth(2n, head(cs));
  } else {
    return xarT15Equality(ty, tail(cs));
  }
}

/** Normalize aliases and explicit projection equalities before matching shapes. */
// local
function xarT15ResolveType(ty: unknown, st: unknown, depth: bigint): unknown {
  if (((ty === null) || (depth >= 16n))) {
    return ty;
  } else {
    const rg = (st.get("registry") ?? null);
    const sc = (st.get("scope") ?? null);
    const ctx = (st.get("imports") ?? null);
    const alias = (symbolp(ty) ? xarT15Find(rg, "alias/", ty, sc, ctx) : null);
    const eqty = (pairp(ty) ? xarT15Equality(ty, (st.get("where") ?? null)) : null);
    const projection = ((pairp(ty) && symbolp(head(ty))) ? xarT15Find(rg, "assoc/", head(ty), sc, ctx) : null);
    if (al_truthy(xarT12RefineP(ty, (st.get("renderer-stbl") ?? null), ctx))) {
      return xarT15ResolveType(xarT12RefineBase(ty), st, al_wrap((depth + 1n)));
    } else if (al_truthy(eqty)) {
      return xarT15ResolveType(eqty, st, al_wrap((depth + 1n)));
    } else if (al_truthy(alias)) {
      return xarT15ResolveType(alias, st, al_wrap((depth + 1n)));
    } else if ((al_truthy(projection) && (!st.has("match-impl")))) {
      const fs = xarT15KnownImpls(projection, st);
      const hit = xarT15SelectImpl(fs, tail(ty), st, null);
      const binding = (pairp(hit) ? xarT15FindBinding(xarT15Assocs(head(hit)), head(ty)) : null);
      if (al_truthy(binding)) {
        return xarT15ResolveType(xarT15Subst(binding, head(tail(hit))), st, al_wrap((depth + 1n)));
      } else {
        return ty;
      }
    } else if (al_truthy(xarT15RecordP(ty))) {
      return cons(
        head(ty),
        xarT15MapRecordItems(tail(ty), ((x) => {
          return xarT15ResolveType(x, st, al_wrap((depth + 1n)));
        }))
      );
    } else if ((pairp(ty) && (!(al_eq(head(ty), sym("quote")))) && al_truthy(xarProperListP(ty)))) {
      return cons(
        (symbolp(head(ty)) ? head(ty) : xarT15ResolveType(head(ty), st, al_wrap((depth + 1n)))),
        xarMapList(
          tail(ty),
          ((x) => {
            return xarT15ResolveType(x, st, al_wrap((depth + 1n)));
          })
        )
      );
    } else {
      return ty;
    }
  }
}

/** Read an associated type's binding from a selected impl. */
// local
function xarT15FindBinding(xs: unknown, name: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_equal(xarT15BindKey(head(tail(head(xs)))), xarKeyBase(xarT15BindKey(name)))) {
    return nth(2n, head(xs));
  } else {
    return xarT15FindBinding(tail(xs), name);
  }
}

/**
 * True for a quoted singleton symbol type `'circle`: a literal that names no alias or type variable, even when it
 * case-folds to an alias name (matching it as a reference recursed through `(type Circle (record (:kind 'circle)))`).
 */
// local
function xarT15QuotedP(x: unknown): boolean {
  return (pairp(x) && al_eq(head(x), sym("quote")));
}

/** Match checked constructor trees; nil is mismatch and a map is successful bindings. */
// local
function xarT15Match(p: unknown, actual: unknown, vars: unknown, bs: unknown, st: unknown): unknown {
  const a = xarT15ResolveType(actual, st, 0n);
  const p_2 = ((symbolp(p) && (!vars.has(xarT15BindKey(p)))) ? xarT15ResolveType(p, st, 0n) : p);
  if ((bs === null)) {
    return null;
  } else if ((al_truthy(xarT15ImpreciseP(a)) || (p_2 === null))) {
    return bs;
  } else if ((al_truthy(xarT15QuotedP(p_2)) || al_truthy(xarT15QuotedP(a)))) {
    if (al_equal(p_2, a)) {
      return bs;
    } else {
      return null;
    }
  } else if ((symbolp(p_2) && vars.has(xarT15BindKey(p_2)))) {
    const k = xarT15BindKey(p_2);
    const old = (bs.get(k) ?? null);
    if ((old === null)) {
      return mapPut(bs, k, a);
    } else {
      return xarT15Match(old, a, new Map(), bs, st);
    }
  } else if ((symbolp(p_2) && symbolp(a))) {
    if (al_equal(xarT15PrimKey(p_2), xarT15PrimKey(a))) {
      return bs;
    } else {
      return null;
    }
  } else if ((al_truthy(xarT15RecordP(p_2)) && al_truthy(xarT15RecordP(a)))) {
    const pi = xarT15RecordInfo(p_2, null, null);
    const ai = xarT15RecordInfo(a, null, null);
    if ((al_eq(head(tail(pi)), head(tail(ai))) && al_eq(nth(3n, pi), nth(3n, ai)))) {
      return xarT15MatchRecordFields(head(pi), head(ai), vars, bs, st);
    } else {
      return null;
    }
  } else if ((pairp(p_2) &&
    al_truthy(xarT15Find((st.get("registry") ?? null), "assoc/", head(p_2), (st.get("scope") ?? null), (st.get("imports") ?? null))))) {
    return bs;
  } else if ((pairp(p_2) && pairp(a) && al_equal(xarT15Head(p_2), xarT15Head(a)))) {
    return xarT15MatchList(tail(p_2), tail(a), vars, bs, st);
  } else if (al_equal(p_2, a)) {
    return bs;
  } else {
    return null;
  }
}

/** Match record fields canonically while ignoring the erased row and ownership metadata. */
// local
function xarT15MatchRecordFields(ps: unknown, as: unknown, vars: unknown, bs: unknown, st: unknown): unknown {
  if ((bs === null)) {
    return null;
  } else if (((ps === null) && (as === null))) {
    return bs;
  } else if ((pairp(ps) &&
    pairp(as) &&
    al_equal(xarT15BindKey(caar(ps)), xarT15BindKey(caar(as))) &&
    al_eq(xarT15RecordOptionalP(head(ps)), xarT15RecordOptionalP(head(as))))) {
    return xarT15MatchRecordFields(tail(ps), tail(as), vars, xarT15Match(xarT15RecordFieldType(head(ps)), xarT15RecordFieldType(head(as)), vars, bs, st), st);
  } else {
    return null;
  }
}

/** Check constructor arity and propagate repeated variable bindings across arguments. */
// local
function xarT15MatchList(ps: unknown, as: unknown, vars: unknown, bs: unknown, st: unknown): unknown {
  if ((bs === null)) {
    return null;
  } else if (((ps === null) && (as === null))) {
    return bs;
  } else if ((pairp(ps) && pairp(as))) {
    return xarT15MatchList(tail(ps), tail(as), vars, xarT15Match(head(ps), head(as), vars, bs, st), st);
  } else {
    return null;
  }
}

/** Build the type variable set shared by checked matching and expected-type substitution. */
// local
function xarT15BindingSet(tps: unknown): unknown {
  return xarTparamStrsToSet(xarTparamStrs(tps, null), new Map());
}

/** Use the renderer's prescanned impl records so module imports and external impl sites agree. */
// local
function xarT15KnownImpls(key: string, st: unknown): unknown {
  return xarMapList(
    xarTraitImplRecs(key, (st.get("renderer-stbl") ?? null)),
    ((r) => {
      return al_at(r, 0n);
    })
  );
}

/** Only one checked impl may be selected for a fully determined tuple. */
// local
function xarT15SelectImpl(fs: unknown, tuple_2: unknown, st: unknown, hit: unknown): unknown {
  if ((!pairp(fs))) {
    return hit;
  } else {
    const f = head(fs);
    const ps = xarT15ImplTypes(f);
    const vars = xarT15BindingSet(xarImplCons(f));
    const bs = xarT15MatchList(ps, tuple_2, vars, new Map(), mapPut(mapPut(st, "where", null), "match-impl", true));
    if ((!al_truthy(bs))) {
      return xarT15SelectImpl(tail(fs), tuple_2, st, hit);
    } else if (al_truthy(hit)) {
      return null;
    } else {
      return xarT15SelectImpl(tail(fs), tuple_2, st, [f, bs]);
    }
  }
}

/** Assign deterministic witness argument names to actual trait constraints, skipping equalities. */
// local
function xarT15ScopeConstraints(xs: unknown, i: bigint, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if (al_eq(caar(xs), sym("="))) {
    return xarT15ScopeConstraints(tail(xs), i, acc);
  } else {
    return xarT15ScopeConstraints(tail(xs), al_wrap((i + 1n)), cons(cons(stringToSymbol(("__xar_w" + al_str(i))), head(xs)), acc));
  }
}

/** Find a unique scope witness by checking every known tuple position against the constraint. */
// local
function xarT15ScopeMatch(xs: unknown, key: string, tuple_2: unknown, st: unknown, hit: unknown): unknown {
  if ((!pairp(xs))) {
    return hit;
  } else {
    const item = head(xs);
    const c = tail(item);
    if ((al_equal(xarT15TraitKey(head(c), st), key) &&
      al_truthy(xarT15MatchList(tail(c), tuple_2, new Map(), new Map(), st)))) {
      if (al_truthy(hit)) {
        return null;
      } else {
        return xarT15ScopeMatch(tail(xs), key, tuple_2, st, item);
      }
    } else {
      return xarT15ScopeMatch(tail(xs), key, tuple_2, st, hit);
    }
  }
}

/** Resolve a selected generic impl's own bound witnesses, with a recursion cap on cyclic bounds. */
// local
function xarT15ImplBoundInfo(cs: unknown, bs: unknown, st: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    const k = xarT15TraitKey(head(c), st);
    const tuple_2 = xarMapList(
      tail(c),
      ((x) => {
        return xarT15Subst(x, bs);
      })
    );
    const info = xarT15CallInfo(k, tuple_2, null, st);
    if (al_truthy(info)) {
      return xarT15ImplBoundInfo(tail(cs), bs, st, cons(info, acc));
    } else {
      return xarT15WitnessError(head(c), st);
    }
  }
}

/** Tell target emitters exactly which dictionary or specialization to name. */
// local
function xarT15CallInfo(key: string, tuple_2: unknown, ret: unknown, st: unknown): unknown {
  const rg = (st.get("registry") ?? null);
  const tf = (rg.get(("trait/" + key)) ?? null);
  const depth = al_map_get_or(st, "bound-depth", 0n);
  const trait = (al_equal((st.get("lang") ?? null), "cpp") ? stringToSymbol(key) : (pairp(head(tail(tf))) ? head(head(tail(tf))) : head(tail(tf))));
  const scoped = xarT15ScopeMatch((st.get("dictionaries") ?? null), key, tuple_2, st, null);
  const chosen = (al_truthy(scoped) ? tail(tail(scoped)) : tuple_2);
  if (((tf === null) || (depth >= 16n))) {
    return null;
  } else if ((al_truthy(scoped) && al_truthy(head(scoped)))) {
    return [trait, chosen, chosen, null, head(scoped), ret, null];
  } else if (al_truthy(xarAllP(
    chosen,
    ((a) => {
      return al_bool((!al_truthy(xarT15ImpreciseP(a))));
    })
  ))) {
    const hit = xarT15SelectImpl(xarT15KnownImpls(key, st), chosen, st, null);
    if (al_truthy(hit)) {
      const f = head(hit);
      const bs = head(tail(hit));
      const ps = xarImplCons(f);
      const inst = xarMapList(
        ps,
        ((p) => {
          return (bs.get(xarT15BindKey(xarT15TpSym(p))) ?? null);
        })
      );
      const cs = xarT15ShorthandWhere(ps, null);
      const sub = xarT15ImplBoundInfo(cs, bs, mapPut(st, "bound-depth", al_wrap((depth + 1n))), null);
      return [trait, xarT15ImplTypes(f), chosen, inst, null, ret, sub];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Preserve a literal keyword AST for record element selection. */
// local
function xarT15QuotedKey(x: unknown): unknown {
  if ((pairp(x) &&
    al_eq(head(x), sym("quote")) &&
    pairp(tail(x)) &&
    al_truthy(xarT15KeywordP(head(tail(x)))))) {
    return head(tail(x));
  } else {
    return null;
  }
}

/** Supply every constructor argument's structural expected type where the syntax determines it. */
// local
function xarT15CtorWant(h: string, args: unknown, want: unknown, i: bigint): unknown {
  const want_2 = ((al_truthy(xarTyOptP(want)) && (!(al_equal(h, "?")))) ? head(tail(want)) : want);
  const wh = xarT15Head(want_2);
  if ((al_equal(h, "cons") && al_equal(wh, "pair"))) {
    return nth(al_wrap((i + 1n)), want_2);
  } else if ((al_equal(h, "cons") && al_equal(wh, "list"))) {
    if ((i === 0n)) {
      return head(tail(want_2));
    } else {
      return want_2;
    }
  } else if (((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) &&
    (al_equal(wh, "list") || al_equal(wh, "vec") || al_equal(wh, "pvec")))) {
    return head(tail(want_2));
  } else if (((al_equal(h, "vec") || al_equal(h, "values") || al_equal(h, "tuple")) &&
    (al_equal(wh, "tuple") || al_equal(wh, "values")))) {
    return nth(al_wrap((i + 1n)), want_2);
  } else if ((al_equal(h, "map") && (al_mod(i, 2n) === 1n) && al_truthy(xarT15RecordP(want_2)))) {
    const k = xarT15QuotedKey(nth(al_wrap((i - 1n)), args));
    const f = (al_truthy(k) ? xarT15RecordField(xarT15RecordInfo(want_2, null, null), k) : null);
    if (al_truthy(f)) {
      return xarT15RecordFieldType(f);
    } else {
      return null;
    }
  } else if ((al_equal(h, "map") && al_equal(wh, "map"))) {
    return nth(al_wrap((al_mod(i, 2n) + 1n)), want_2);
  } else if ((al_equal(h, "?") && al_equal(wh, "?"))) {
    return head(tail(want_2));
  } else {
    return null;
  }
}

/** Erase a callee's unbound variables before exposing its parameter type to a nested call. */
// local
function xarT15WantSubst(ty: unknown, vars: unknown, bs: unknown): unknown {
  if (symbolp(ty)) {
    const k = xarT15BindKey(ty);
    if (vars.has(k)) {
      if (mapp(bs)) {
        return (bs.get(k) ?? null);
      } else {
        return null;
      }
    } else {
      return ty;
    }
  } else if (al_truthy(xarT15RecordP(ty))) {
    return cons(
      head(ty),
      xarT15MapRecordItems(tail(ty), ((x) => {
        return xarT15WantSubst(x, vars, bs);
      }))
    );
  } else if (pairp(ty)) {
    return cons(
      head(ty),
      xarMapList(
        tail(ty),
        ((x) => {
          return xarT15WantSubst(x, vars, bs);
        })
      )
    );
  } else {
    return ty;
  }
}

/** Walk actual parameters once, checking each against the declared shape as information becomes available. */
// local
function xarT15WalkArgs(xs: unknown, fs: unknown, vars: unknown, bs: unknown, st: unknown, whole: unknown, want: unknown, i: bigint, ea: unknown, ta: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(ea), reverse(ta), bs];
  } else {
    const formal = (pairp(fs) ? head(fs) : null);
    const rawWant = (
      al_truthy(formal)
        ? xarT15WantSubst(formal, vars, bs)
        : xarT15CtorWant(xarT15Head(whole), tail(whole), want, i)
    );
    const [e, ty] = xarT15Expr(head(xs), rawWant, st);
    const bs1 = (al_truthy(formal) ? xarT15Match(formal, ty, vars, bs, st) : bs);
    const bs2 = (mapp(bs1) ? bs1 : bs);
    return xarT15WalkArgs(tail(xs), (pairp(fs) ? tail(fs) : null), vars, bs2, st, whole, want, al_wrap((i + 1n)), cons(e, ea), cons(ty, ta));
  }
}

/** Expose return-only errors at the renderer boundary instead of guessing from implementation count. */
// local
function xarT15WitnessError(method: unknown, st: unknown): unknown {
  throw new Error(("render: return-only call to " + al_str(method) + " needs an explicit witness in " + (st.get("lang") ?? null)));
}

/** Rewrite bare associated names in trait signatures into full projections before inference. */
// local
function xarT15MethodAssocs(xs: unknown, tps: unknown, prefix: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    const a = head(tail(head(xs)));
    const head_2 = (al_truthy(prefix) ? stringToSymbol((prefix + "/" + al_str(a))) : a);
    return xarT15MethodAssocs(tail(xs), tps, prefix, mapPut(acc, xarT15BindKey(a), cons(head_2, tps)));
  }
}

/** Resolve T15 methods using argument evidence, then return evidence, then scoped constraints. */
// local
function xarT15WalkMethod(x: unknown, info: unknown, tf: unknown, want: unknown, st: unknown): unknown {
  const key = head(info);
  const d = head(tail(info));
  const tps = xarT15TraitParams(tf);
  const prefix = (al_equal((st.get("lang") ?? null), "cpp") ? xarKeyMod(al_str(head(x))) : null);
  const vars = xarT15BindingSet(tps);
  const as = xarT15MethodAssocs(xarT15Assocs(tf), tps, prefix, new Map());
  const r = xarT15Subst(xarT15Return(tail(tail(d))), as);
  const ps = xarMapList(
    xarT15FormalTypes(head(tail(d))),
    ((p) => {
      return xarT15Subst(p, as);
    })
  );
  const resolvedWant = xarT15ResolveType(want, st, 0n);
  const wantBase = (al_truthy(xarTyOptP(resolvedWant)) ? head(tail(resolvedWant)) : resolvedWant);
  const expected = (((!al_truthy(xarTyOptP(r))) && al_truthy(xarTyOptP(resolvedWant))) ? wantBase : resolvedWant);
  const [es, _tys, bs0] = xarT15WalkArgs(tail(x), ps, vars, new Map(), st, x, null, 0n, null, null);
  const bs = ((al_truthy(bs0) && al_truthy(expected)) ? xarT15Match(r, expected, vars, bs0, st) : bs0);
  const tuple_2 = (
    al_truthy(bs)
      ? xarMapList(
        tps,
        ((p) => {
          return (bs.get(xarT15BindKey(p)) ?? null);
        })
      )
      : null
  );
  const hit = (al_truthy(bs) ? xarT15CallInfo(key, tuple_2, null, st) : null);
  if (al_truthy(hit)) {
    const chosen = nth(2n, hit);
    const sub = xarT15ZipBindings(tps, chosen, new Map());
    const rr = xarT15ResolveType(xarT15Subst(r, sub), st, 0n);
    const meta = [head(hit), head(tail(hit)), chosen, nth(3n, hit), nth(4n, hit), rr, nth(6n, hit)];
    return [cons(sym("__xar_t15_call"), cons(meta, cons(head(x), es))), rr];
  } else {
    return xarT15WitnessError(head(x), st);
  }
}

/** Pair declaration-order parameters with their determined argument or return types. */
// local
function xarT15ZipBindings(ps: unknown, ts: unknown, bs: unknown): unknown {
  if ((pairp(ps) && pairp(ts))) {
    return xarT15ZipBindings(tail(ps), tail(ts), mapPut(bs, xarT15BindKey(head(ps)), head(ts)));
  } else {
    return bs;
  }
}

/** Determine every witness passed to a constrained generic without inventing a fallback. */
// local
function xarT15GenericWitnesses(cs: unknown, vars: unknown, bs: unknown, st: unknown, fn: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else if (al_eq(caar(cs), sym("="))) {
    return xarT15GenericWitnesses(tail(cs), vars, bs, st, fn, acc);
  } else {
    const c = head(cs);
    const key = xarT15TraitKey(head(c), st);
    const tuple_2 = xarMapList(
      tail(c),
      ((v) => {
        return xarT15WantSubst(v, vars, bs);
      })
    );
    const hit = xarT15CallInfo(key, tuple_2, null, st);
    if (al_truthy(hit)) {
      return xarT15GenericWitnesses(tail(cs), vars, bs, st, fn, cons(hit, acc));
    } else {
      return xarT15WitnessError(fn, st);
    }
  }
}

/** Locate the owning trait key behind a local or qualified constraint head. */
// local
function xarT15TraitKey(x: unknown, st: unknown): string {
  return xarT15ImportKey((st.get("registry") ?? null), "trait/", x, (st.get("scope") ?? null), (st.get("imports") ?? null));
}

/** Classify backends which materialize runtime dictionary parameters on generic declarations. */
// local
function xarT15DictionaryTargetP(lang: string): boolean {
  return al_bool((!(al_truthy(xarStrEq2(lang, "rust", "cpp")))));
}

/** Infer structural values and primitive operations not covered by the old local type inferencer. */
// local
function xarT15ApplicationResult(x: unknown, tys: unknown, want: unknown, st: unknown): unknown {
  const h = xarT15Head(x);
  const cty = head(tys);
  const ch = xarT15Head(cty);
  const ctype = xarT15ResolveType(cty, st, 0n);
  if (al_equal(h, "cons")) {
    if (al_equal(xarT15Head(want), "list")) {
      return want;
    } else if ((al_truthy(head(tys)) && al_truthy(head(tail(tys))))) {
      return [sym("pair"), head(tys), head(tail(tys))];
    } else {
      return null;
    }
  } else if (al_equal(h, "values")) {
    return cons(sym("values"), tys);
  } else if (((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) &&
    al_truthy(head(tys)) &&
    al_truthy(xarAllP(
      tail(tys),
      ((ty) => {
        return al_equal(ty, head(tys));
      })
    )))) {
    return [stringToSymbol(h), head(tys)];
  } else if ((al_equal(h, "car") && al_equal(ch, "pair"))) {
    return head(tail(cty));
  } else if ((al_equal(h, "cdr") && al_equal(ch, "pair"))) {
    return nth(2n, cty);
  } else if ((al_equal(h, "has") || al_equal(h, "map-has") || al_equal(h, "mapp"))) {
    return sym("bool");
  } else if ((al_equal(h, "number-to-string") || al_equal(h, "str"))) {
    return sym("str");
  } else if (((al_equal(h, "get") ||
      al_equal(h, "map-get") ||
      al_equal(h, "get-or") ||
      al_equal(h, "map-get-or")) &&
    al_truthy(xarT15RecordP(ctype)))) {
    const info = xarT15RecordInfo(ctype, null, null);
    const k = xarT15QuotedKey(nth(2n, x));
    const f = (al_truthy(k) ? xarT15RecordField(info, k) : null);
    if (al_truthy(f)) {
      const rt = xarT15RecordFieldType(f);
      const read = xarStrEq2(h, "get", "map-get");
      const fallback = nth(3n, x);
      const dt = nth(2n, tys);
      if ((al_truthy(xarT15RecordOptionalP(f)) &&
        (!al_truthy(xarTyOptP(rt))) &&
        (al_truthy(read) || al_truthy(xarTyNilMemberP(fallback))))) {
        return [sym("?"), rt];
      } else if (((!al_truthy(read)) &&
        al_truthy(xarT15RecordOptionalP(f)) &&
        al_truthy(dt) &&
        (!(al_equal(dt, rt))))) {
        return [sym("or"), rt, dt];
      } else {
        return rt;
      }
    } else {
      return null;
    }
  } else if ((al_equal(h, "map") && al_truthy(xarT15RecordP(want)))) {
    return want;
  } else {
    return xarT15Infer(x, st);
  }
}

/** Materialize owned string literals before native deduction would infer a borrowed string type. */
// local
function xarT15OwnedArgs(es: unknown, formals: unknown, vars: unknown, bs: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    const e = head(es);
    const formal = (pairp(formals) ? head(formals) : null);
    const ty = xarT15WantSubst(formal, vars, bs);
    return xarT15OwnedArgs(tail(es), (pairp(formals) ? tail(formals) : null), vars, bs, cons(((stringp(e) && symbolp(ty) && al_equal(xarT15PrimKey(ty), "str")) ? [sym("str"), e] : e), acc));
  }
}

/** Keep an owned Rust value available when a later constructor argument also references it. */
// local
function xarT15RustCloneConstructor(x: unknown, args: unknown, st: unknown): unknown {
  const a = head(args);
  if ((al_equal((st.get("lang") ?? null), "rust") &&
    al_equal(xarT15Head(x), "cons") &&
    symbolp(a) &&
    al_truthy(xarT15RustNeedsCloneP(a, head(tail(args)), st)))) {
    return cons(sym("cons"), cons([sym("__xar_t15_clone"), a], tail(args)));
  } else {
    return cons(head(x), args);
  }
}

/** Clone only a generic receiver whose Rust where clause supplies Clone. */
// local
function xarT15RustNeedsCloneP(x: unknown, later: unknown, st: unknown): boolean {
  const ty = xarInferArgTy(x, st);
  return (
    al_truthy(ty)
      ? (
        pairp(later)
          ? (
            al_equal(xarT15Head(later), "__xar_t15_call")
              ? (
                al_truthy(member(x, tail(tail(tail(later)))))
                  ? xarT15RustTypeBoundedP(ty, (st.get("where") ?? null))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Look for the receiver type in an explicit trait constraint rather than in an equality. */
// local
function xarT15RustTypeBoundedP(ty: unknown, cs: unknown): boolean {
  if ((!pairp(cs))) {
    return null;
  } else {
    return (
      ((!(al_eq(caar(cs), sym("=")))) && al_equal(ty, head(tail(head(cs)))))
        ? true
        : xarT15RustTypeBoundedP(ty, tail(cs))
    );
  }
}

/** Rewrite ordinary calls with instantiated argument expectations and optional witness arguments. */
// local
function xarT15WalkCall(x: unknown, sig: unknown, want: unknown, st: unknown): unknown {
  const hdr = head(sig);
  const decl = nth(2n, sig);
  const vars = xarT15BindingSet(xarT15HeaderParams(hdr));
  const needed = xarT15ResolveType(want, st, 0n);
  const constraints = xarT15Where(hdr);
  const bs0 = al_or(
    ((al_truthy(decl) && al_truthy(needed)) ? xarT15Match(decl, needed, vars, new Map(), st) : null),
    () => new Map()
  );
  const [es, tys, bs] = xarT15WalkArgs(tail(x), head(tail(sig)), vars, bs0, st, x, needed, 0n, null, null);
  const native = (al_truthy(constraints) ? xarStrEq2((st.get("lang") ?? null), "rust", "cpp") : null);
  const es1 = (
    al_truthy(native)
      ? xarT15OwnedArgs(es, head(tail(sig)), vars, (al_truthy(bs) ? bs : bs0), null)
      : es
  );
  const e = xarT15RustCloneConstructor(x, es1, st);
  const rt = (
    al_truthy(decl)
      ? xarT15ResolveType(xarT15Subst(decl, (al_truthy(bs) ? bs : bs0)), st, 0n)
      : xarT15ApplicationResult(e, tys, needed, st)
  );
  if ((al_truthy(constraints) && al_truthy(xarT15DictionaryTargetP((st.get("lang") ?? null))))) {
    const info = xarT15GenericWitnesses(constraints, vars, (al_truthy(bs) ? bs : bs0), st, head(x), null);
    return [(al_truthy(info) ? cons(sym("__xar_t15_generic"), cons(head(x), cons(info, es))) : e), rt];
  } else {
    return [e, rt];
  }
}

/** Rewrite a sequence with an expected type only at its tail position. */
// local
function xarT15WalkBody(xs: unknown, want: unknown, st: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(acc), null];
  } else if ((tail(xs) === null)) {
    const [e, ty] = xarT15Expr(head(xs), want, st);
    return [reverse(cons(e, acc)), ty];
  } else {
    const [e, _ty] = xarT15Expr(head(xs), null, st);
    return xarT15WalkBody(tail(xs), want, st, cons(e, acc));
  }
}

/** Record a new binder even when its annotation and inferred type are unknown. */
// local
function xarT15Var(st: unknown, name: unknown, ty: unknown): unknown {
  const vt = al_map_get_or(st, "__cur_var_tys", new Map());
  return mapPut(st, "__cur_var_tys", mapPut(vt, xarT15BindKey(name), ty));
}

/** Type a parallel or sequential set of let initializers and preserve their original binder syntax. */
// local
function xarT15WalkLet(xs: unknown, outer: unknown, inner: unknown, star: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(acc), inner];
  } else {
    const b = head(xs);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xarT15WalkLet(tail(xs), outer, inner, star, cons(b, acc));
    } else {
      const [nm, _ht, ty] = xarSplitLetLhs(head(b));
      const [e, inferred] = xarT15Expr(head(tail(b)), ty, (al_truthy(star) ? inner : outer));
      return xarT15WalkLet(tail(xs), outer, xarT15Var(inner, nm, (al_truthy(ty) ? ty : inferred)), star, cons([head(b), e], acc));
    }
  }
}

/** Project bind annotations onto the producer's result tuple without mistaking binders for expressions. */
// local
function xarT15BindVars(vs: unknown, tys: unknown, st: unknown): unknown {
  if ((!pairp(vs))) {
    return st;
  } else {
    const [nm, _ht, ty] = xarSplitLetLhs(head(vs));
    return xarT15BindVars(tail(vs), (pairp(tys) ? tail(tys) : null), xarT15Var(st, nm, (al_truthy(ty) ? ty : head(tys))));
  }
}

/** Keep branch patterns and case keys data while typing their body results (shadowing match pattern binders). */
// local
function xarT15WalkClauses(xs: unknown, want: unknown, st: unknown, mode: string, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    const c = head(xs);
    if ((!pairp(c))) {
      return xarT15WalkClauses(tail(xs), want, st, mode, cons(c, acc));
    } else {
      const [hd, _ty] = (al_equal(mode, "cond") ? xarT15Expr(head(c), null, st) : [head(c), null]);
      const bst = (al_equal(mode, "match") ? xarT15MatchPatSt(hd, st) : st);
      const [body, _rt] = xarT15WalkBody(tail(c), want, bst, null);
      return xarT15WalkClauses(tail(xs), want, st, mode, cons(cons(hd, body), acc));
    }
  }
}

/** Check lexical binding before using a global function or method with the same name. */
// local
function xarT15ShadowedP(x: unknown, st: unknown): boolean {
  return al_bool((al_map_get_or(st, "__cur_var_tys", new Map())).has(xarT15BindKey(x)));
}

/** Walk a typed lambda tail under its own parameters and return annotation. */
// local
function xarT15Lambda(x: unknown, st: unknown): unknown {
  const ps = head(tail(x));
  const rest = tail(tail(x));
  const r = xarT15Return(rest);
  const bs = (al_truthy(r) ? tail(tail(rest)) : rest);
  const [es, rt] = xarT15WalkBody(bs, r, xarStblWithParamTys(st, ps), null);
  return [cons(head(x), cons(ps, (al_truthy(r) ? cons(sym("->"), cons(r, es)) : es))), [sym("fn"), xarT15FormalTypes(ps), (al_truthy(r) ? r : rt)]];
}

/** Carry constructor and lexical expected types without letting them leak to unrelated expressions. */
// local
function xarT15Expr(x: unknown, want: unknown, st: unknown): unknown {
  const h = xarT15Head(x);
  if (((!pairp(x)) || al_truthy(xarStrEq2(h, "quote", "quasiquote")))) {
    return [x, xarT15Infer(x, st)];
  } else if ((!al_truthy(xarProperListP(x)))) {
    return [x, null];
  } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
    const [bs, inner] = xarT15WalkLet(head(tail(x)), st, st, al_equal(h, "let*"), null);
    const [es, ty] = xarT15WalkBody(tail(tail(x)), want, inner, null);
    return [cons(head(x), cons(bs, es)), ty];
  } else if ((al_equal(h, "bind") || al_equal(h, "mv-let"))) {
    const vs = head(tail(x));
    const ts = xarMapList(
      vs,
      ((v) => {
        const [_n, _ht, ty] = xarSplitLetLhs(v);
        return ty;
      })
    );
    const wt = ((pairp(ts) && (tail(ts) === null)) ? head(ts) : cons(sym("values"), ts));
    const [producer, pt] = xarT15Expr(nth(2n, x), wt, st);
    const inner = xarT15BindVars(vs, (al_equal(xarT15Head(pt), "values") ? tail(pt) : [pt]), st);
    const [es, ty] = xarT15WalkBody(tail(tail(tail(x))), want, inner, null);
    return [cons(head(x), cons(vs, cons(producer, es))), ty];
  } else if (al_truthy(xarStrEq2(h, "lambda", "fn"))) {
    return xarT15Lambda(x, st);
  } else if (al_equal(h, "progn")) {
    const [es, ty] = xarT15WalkBody(tail(x), want, st, null);
    return [cons(head(x), es), ty];
  } else if (al_equal(h, "if")) {
    const [c, _ct] = xarT15Expr(head(tail(x)), null, st);
    const [es, ty] = xarT15WalkBranches(tail(tail(x)), want, st, null, null);
    return [cons(head(x), cons(c, es)), ty];
  } else if (al_equal(h, "cond")) {
    return [cons(head(x), xarT15WalkClauses(tail(x), want, st, h, null)), want];
  } else if ((al_equal(h, "case") || al_equal(h, "match"))) {
    const [e, _ty] = xarT15Expr(head(tail(x)), null, st);
    return [cons(head(x), cons(e, xarT15WalkClauses(tail(tail(x)), want, st, h, null))), want];
  } else if (al_truthy(xarT18bDynFormP(h))) {
    return xarT18bWalkT15Dyn(
      x,
      ((e) => {
        const [e2, _t] = xarT15Expr(e, null, st);
        return e2;
      })
    );
  } else {
    return xarT15OrdinaryExpr(x, want, st);
  }
}

/** Carry the same expected result into both branch values. */
// local
function xarT15WalkBranches(xs: unknown, want: unknown, st: unknown, acc: unknown, ty: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(acc), (al_truthy(want) ? want : ty)];
  } else {
    const [e, it] = xarT15Expr(head(xs), want, st);
    return xarT15WalkBranches(tail(xs), want, st, cons(e, acc), (((acc === null) || al_equal(ty, it)) ? it : null));
  }
}

/** Apply trait resolution only to a known unshadowed method of a Wave-T15 declaration. */
// local
function xarT15OrdinaryExpr(x: unknown, want: unknown, st: unknown): unknown {
  const rg = (st.get("registry") ?? null);
  const scope = (st.get("scope") ?? null);
  const fn = head(x);
  const free = (symbolp(fn) && al_bool((!(al_truthy(xarT15ShadowedP(fn, st))))));
  const mi = (al_truthy(free) ? xarT15Find(rg, "method/", fn, scope, (st.get("imports") ?? null)) : null);
  const tf = (al_truthy(mi) ? (rg.get(("trait/" + head(mi))) ?? null) : null);
  const fs = (al_truthy(free) ? xarT15Find(rg, "sig/", fn, scope, (st.get("imports") ?? null)) : null);
  if ((al_truthy(mi) && al_truthy(xarT15TraitP(tf)))) {
    return xarT15WalkMethod(x, mi, tf, want, st);
  } else {
    return xarT15WalkCall(x, fs, want, st);
  }
}

/** Keep the legacy path unchanged unless this file actually contains T15 syntax. */
// local
function xarT15ActiveP(todo: unknown): boolean {
  if ((!pairp(todo))) {
    return null;
  } else {
    const x = head(todo);
    const h = xarT15Head(x);
    if ((al_equal(h, "quote") || al_equal(h, "quasiquote"))) {
      return xarT15ActiveP(tail(todo));
    } else if ((al_truthy(xarT15RecordP(x)) ||
      al_truthy(xarT15TraitP(x)) ||
      (pairp(x) && al_truthy(xarT15DefHeadP(head(x))) && al_truthy(xarT15Where(head(tail(x))))))) {
      return true;
    } else if (pairp(x)) {
      return xarT15ActiveP(xarPushListRev(x, tail(todo)));
    } else {
      return xarT15ActiveP(tail(todo));
    }
  }
}

/** Apply a trait impl's bare associated-type aliases to annotated parameter types. */
// local
function xarT15AnnotateParams(ps: unknown, aliases: unknown): unknown {
  return xarMapList(
    ps,
    ((p) => {
      if ((pairp(p) && pairp(tail(p)))) {
        return cons(head(p), cons(xarT15Subst(head(tail(p)), aliases), tail(tail(p))));
      } else {
        return p;
      }
    })
  );
}

/** Index bare associated members within one impl without changing the declaration's bindings. */
// local
function xarT15AssocAliases(ds: unknown, out: unknown): unknown {
  if ((!pairp(ds))) {
    return out;
  } else {
    const d = head(ds);
    return xarT15AssocAliases(tail(ds), mapPut(out, xarT15BindKey(head(tail(d))), nth(2n, d)));
  }
}

/** Read explicit or shorthand constraints on a parameterized impl's own variables. */
// local
function xarT15ShorthandWhere(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xarT15ShorthandWhere(tail(ps), (
      pairp(p)
        ? xarRevAppend(
          xarMapList(
            tail(p),
            ((tr) => {
              return [tr, head(p)];
            })
          ),
          acc
        )
        : acc
    ));
  }
}

/** Collect concrete self and supertrait tuples available inside an impl/default copy. */
// local
function xarT15ImplScope(f: unknown, tf: unknown): unknown {
  if ((!al_truthy(xarT15TraitP(tf)))) {
    return null;
  } else {
    const ps = xarT15TraitParams(tf);
    const ts = xarT15ImplTypes(f);
    const bs = xarT15ZipBindings(ps, ts, new Map());
    const sup = xarTraitSupers(tf);
    return cons(
      cons(null, cons(xarT15ImplTrait(f), ts)),
      xarMapList(
        sup,
        ((s) => {
          return cons(null, xarT15Subst(s, bs));
        })
      )
    );
  }
}

/** Rewrite definition tails with typed parameters, declared constraints and the annotated result. */
// local
function xarT15WalkDef(f: unknown, st: unknown, aliases: unknown, extra: unknown): unknown {
  const hdr = head(tail(f));
  const ps = xarT15AnnotateParams(nth(2n, f), aliases);
  const rest = tail(tail(tail(f)));
  const rt = xarT15Return(rest);
  const r = xarT15Subst(rt, aliases);
  const rawCs = xarT15Where(hdr);
  const cs = xarAppendFast(rawCs, extra);
  const local = xarStblWithParamTys(
    mapPut(mapPut(st, "where", cs), "dictionaries", xarAppendFast(xarT15ScopeConstraints(rawCs, 0n, null), (st.get("impl-scope") ?? null))),
    ps
  );
  const r2 = xarT15ResolveType(r, local, 0n);
  const xs = (al_truthy(rt) ? tail(tail(rest)) : rest);
  const hd = xarT15EraseRowHeader(hdr, cons(r, xarT15FormalTypes(ps)));
  const [es, _tr] = xarT15WalkBody(xs, r2, local, null);
  return cons(head(f), cons(hd, cons(ps, (al_truthy(rt) ? cons(sym("->"), cons(r, es)) : es))));
}

/** Specialize omitted default definitions against the concrete impl tuple before resolving their calls. */
// local
function xarT15FillDefaults(f: unknown, tf: unknown): unknown {
  const ms = xarMapList(
    xarImplMembers(f),
    ((d) => {
      return stringDowncase(xarImplMemberName(d));
    })
  );
  const sub = xarT15ZipBindings(xarT15TraitParams(tf), xarT15ImplTypes(f), new Map());
  const ds = xarFilter(
    xarTraitDefaults(tf),
    ((d) => {
      return al_bool((!(al_truthy(xarStrInListP(xarT15BindKey(head(tail(d))), ms)))));
    })
  );
  return xarAppendFast(
    f,
    xarMapList(
      ds,
      ((d) => {
        return xarT15SubstDefault(d, sub);
      })
    )
  );
}

/** Bind type positions in a copied default without replacing unrelated variable references. */
// local
function xarT15SubstDefault(d: unknown, sub: unknown): unknown {
  const ps = xarT15AnnotateParams(nth(2n, d), sub);
  const rest = tail(tail(tail(d)));
  const r = xarT15Return(rest);
  return cons(
    head(d),
    cons(
      head(tail(d)),
      cons(ps, (al_truthy(r) ? cons(sym("->"), cons(xarT15Subst(r, sub), tail(tail(rest)))) : rest))
    )
  );
}

/** Keep T15 impl grammar intact, while making method bodies and missing defaults concrete enough to render. */
// local
function xarT15WalkImpl(f: unknown, st: unknown): unknown {
  const key = xarT15TraitKey(xarT15ImplTrait(f), st);
  const tf = ((st.get("registry") ?? null).get(("trait/" + key)) ?? null);
  const full = (al_truthy(xarT15TraitP(tf)) ? xarT15FillDefaults(f, tf) : f);
  const aliases = xarT15AssocAliases(xarT15Assocs(f), new Map());
  const extra = xarT15ShorthandWhere(xarImplCons(f), null);
  const inner = mapPut(st, "impl-scope", xarT15ImplScope(f, tf));
  return cons(
    head(full),
    cons(
      head(tail(full)),
      xarMapList(
        tail(tail(full)),
        ((d) => {
          if ((pairp(d) && al_truthy(xarT15DefHeadP(head(d))) && pairp(tail(tail(d))))) {
            return xarT15WalkDef(d, inner, aliases, extra);
          } else {
            return d;
          }
        })
      )
    )
  );
}

/** Erase row binders on data/type declaration headers while keeping full record shape annotations. */
// local
function xarT15WalkTypeDecl(f: unknown): unknown {
  return cons(head(f), cons(xarT15EraseRowHeader(head(tail(f)), tail(tail(f))), tail(tail(f))));
}

/** Rewrite one top-level form without mixing a module's imports into its parent scope. */
// local
function xarT15WalkForm(f: unknown, st: unknown): unknown {
  const h = xarT15Head(f);
  if ((al_equal(h, "module") && symbolp(head(tail(f))))) {
    const scope = xarT15Key((st.get("scope") ?? null), head(tail(f)));
    const inner = mapPut(mapPut(st, "scope", scope), "imports", xarModCtxEmpty(scope));
    return cons(head(f), cons(head(tail(f)), xarT15WalkForms(tail(tail(f)), inner, null)));
  } else if ((pairp(f) &&
    al_truthy(xarT15DefHeadP(head(f))) &&
    pairp(tail(tail(f))) &&
    al_truthy(xarFnHdrP(head(tail(f)))))) {
    return xarT15WalkDef(f, st, new Map(), null);
  } else if (al_truthy(xarImplFormP(f))) {
    return xarT15WalkImpl(f, st);
  } else if ((al_truthy(xarStrEq2(h, "struct", "defstruct")) ||
    al_truthy(xarStrEq2(h, "data", "deftype")) ||
    al_equal(h, "type"))) {
    return xarT15WalkTypeDecl(f);
  } else if ((al_truthy(xarTraitFormP(f)) ||
    al_equal(h, "export") ||
    al_equal(h, "newtype") ||
    al_equal(h, "defmacro") ||
    al_truthy(xarStrEq2(h, "defextern", "defvar")))) {
    return f;
  } else {
    const [e, _ty] = xarT15Expr(f, null, st);
    return e;
  }
}

/** Thread source-order imports while retaining declaration and docblock positions. */
// local
function xarT15WalkForms(forms: unknown, st: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if (al_equal(xarT15Head(f), "import")) {
      return xarT15WalkForms(tail(forms), mapPut(st, "imports", xarModCtxApplyImport((st.get("imports") ?? null), f, (st.get("renderer-stbl") ?? null))), cons(f, acc));
    } else {
      return xarT15WalkForms(tail(forms), st, cons(xarT15WalkForm(f, st), acc));
    }
  }
}

/** Compute language-sensitive signatures for native impls that lack explicit witness namespaces. */
// local
function xarT15ErasedType(ty: unknown, vars: unknown, st: unknown): string {
  const resolved = xarT15ResolveType(ty, st, 0n);
  const lang = (st.get("lang") ?? null);
  const r = xarT15TypeIn(resolved, lang, new Map(), null, xarStblWithTpset(new Map(), vars), vars);
  return xarStripBlkCmts(r);
}

/** Detect erasure in the namespace the backend actually emits; named witnesses keep tuple distinctions. */
// local
function xarT15ErasedImplKey(rec: unknown, owner: string, st: unknown): string {
  const f = xarImplRecForm(rec);
  const lang = (st.get("lang") ?? null);
  const ts = xarT15ImplTypes(f);
  const stem = xarT15WitnessRaw(owner, ts);
  if (al_equal(lang, "cpp")) {
    return xarCppErasedT15ImplKey(rec, owner, st);
  } else if (al_equal(lang, "rust")) {
    const vars = xarT15BindingSet(xarImplCons(f));
    return (owner + "/" + stringJoin(
      xarMapList(
        ts,
        ((ty) => {
          return xarT15ErasedType(ty, vars, st);
        })
      ),
      ","
    ));
  } else if ((al_equal(lang, "go") || al_equal(lang, "kotlin"))) {
    return xarNameNorm(stem);
  } else {
    return stringDowncase(stem);
  }
}

/** Describe both source tuples when a target declaration would overwrite or duplicate another. */
// local
function xarT15ErasureError(f: unknown, other: unknown, owner: string, st: unknown): unknown {
  throw new Error(("render: impls " + al_str(xarT15ImplTrait(other)) + " " + formatSexp(xarT15ImplTypes(other)) + " and " + al_str(xarT15ImplTrait(f)) + " " + formatSexp(xarT15ImplTypes(f)) + " collide after erasure in " + (st.get("lang") ?? null)));
}

/** Reject helper-name collisions before Python or Erlang can bind two methods to the same body. */
// local
function xarT15CheckMethodNames(ds: unknown, f: unknown, owner: string, st: unknown, seen: unknown): unknown {
  const lang = (st.get("lang") ?? null);
  if ((pairp(ds) && al_equal(lang, "py"))) {
    const raw = xarImplMemberName(head(ds));
    const n = xarSanitizeIdentBase(raw, "py", new Map());
    const previous = (seen.get(n) ?? null);
    if (al_truthy(previous)) {
      throw new Error(("render: impls " + owner + " " + formatSexp(xarT15ImplTypes(f)) + ": helpers " + previous + " and " + raw + " collide after erasure in " + lang));
    } else {
      return xarT15CheckMethodNames(tail(ds), f, owner, st, mapPut(seen, n, raw));
    }
  } else {
    return seen;
  }
}

/** Reject duplicate erased declarations before emitting code that cannot be compiled. */
// local
function xarT15CheckImpls(fs: unknown, owner: string, st: unknown, seen: unknown): unknown {
  if ((!pairp(fs))) {
    return seen;
  } else {
    const f = xarImplRecForm(head(fs));
    const k = xarT15ErasedImplKey(head(fs), owner, st);
    const old = (seen.get(k) ?? null);
    if (al_truthy(old)) {
      return xarT15ErasureError(f, old, owner, st);
    } else {
      const checked = xarT15CheckMethodNames(xarImplMembers(f), f, owner, st, new Map());
      const next = (al_truthy(checked) ? mapPut(seen, k, f) : seen);
      return xarT15CheckImpls(tail(fs), owner, st, (al_equal((st.get("lang") ?? null), "cpp") ? xarCppCheckT15Labels(f, owner, st, next) : next));
    }
  }
}

/** Check T15 impl declarations by canonical owner while preserving legacy unary behavior. */
// local
function xarT15CheckErasure(ks: unknown, st: unknown, seen: unknown): unknown {
  if ((!pairp(ks))) {
    return seen;
  } else {
    const k = head(ks);
    const rg = (st.get("registry") ?? null);
    if (al_truthy(stringEqAt(k, 0n, "trait/"))) {
      const owner = al_sub(k, 6n, al_len(k));
      const tf = (rg.get(k) ?? null);
      const fs = xarTraitImplRecs(owner, (st.get("renderer-stbl") ?? null));
      const ownerSt = mapPut(st, "scope", al_or(xarKeyMod(owner), () => ""));
      return xarT15CheckErasure(tail(ks), st, (al_truthy(xarT15TraitP(tf)) ? xarT15CheckImpls(fs, owner, ownerSt, seen) : seen));
    } else {
      return xarT15CheckErasure(tail(ks), st, seen);
    }
  }
}

/** Resolve T15-only calls before language output; compact is intentionally not lowered. */
export function xarT15Prepare(forms: unknown, lang: string): unknown {
  if ((al_equal(lang, "compact") || (!al_truthy(xarT15ActiveP(forms))))) {
    return forms;
  } else {
    const rg = xarT15Index(forms, "", new Map());
    const stbl = al_at(xarPrescanWithCases(forms, new Map()), 7n);
    const st = mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), "scope", ""), "registry", rg), "lang", lang), "renderer-stbl", stbl), "imports", xarModCtxEmpty(null));
    const checked = xarT15CheckErasure(mapKeys(rg), st, new Map());
    if (al_truthy(checked)) {
      return xarT15WalkForms(forms, st, null);
    } else {
      return forms;
    }
  }
}

/** Collect `(= proj rhs)` equality constraints from a `:where` list into a `projection-param -> rhs` map. */
export function xarT15NatEqMap(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return acc;
  } else if ((pairp(head(cs)) &&
    al_eq(head(head(cs)), sym("=")) &&
    pairp(tail(head(cs))) &&
    pairp(tail(tail(head(cs)))) &&
    pairp(head(tail(head(cs)))))) {
    return xarT15NatEqMap(tail(cs), mapPut(acc, xarT15ProjectionParam(head(tail(head(cs)))), nth(2n, head(cs))));
  } else {
    return xarT15NatEqMap(tail(cs), acc);
  }
}

/** Keep only trait constraints from a `:where` list, dropping `(= ...)` equality constraints. */
export function xarT15NatNonEqWhere(cs: unknown): unknown {
  return xarFilter(
    cs,
    ((c) => {
      return (pairp(c) && al_bool((!(al_eq(head(c), sym("="))))));
    })
  );
}

/** Resolve a trait symbol in `env`/`stbl` and return its raw trait form, or `nil` when absent. */
export function xarT15NatTraitForm(traitSym: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (traitSym === null))) {
    return null;
  } else {
    const tkey = xarResolveTraitKeyEnv(al_str(traitSym), env, stbl);
    return xarTraitFormOf(tkey, stbl);
  }
}

/** Return the raw associated-type name symbols declared in a trait or impl form in source order. */
export function xarT15NatTraitAssocNames(tf: unknown): unknown {
  if ((tf === null)) {
    return null;
  } else {
    return xarMapList(
      xarT15Assocs(tf),
      ((a) => {
        return head(tail(a));
      })
    );
  }
}

/** Look up the RHS type bound to associated type `assoc-raw` in `impl-form`, or `nil` if unbound. */
export function xarT15NatImplAssocBinding(implForm: unknown, assocRaw: unknown): unknown {
  const want = stringDowncase(al_str(assocRaw));
  return xarT15NatFindAssocLoop(xarT15Assocs(implForm), want);
}

/** Tail-recursive search over raw `(:type Name T)` impl entries. */
// local
function xarT15NatFindAssocLoop(as: unknown, want: string): unknown {
  if ((!pairp(as))) {
    return null;
  } else if ((pairp(head(as)) &&
    pairp(tail(head(as))) &&
    pairp(tail(tail(head(as)))) &&
    al_equal(stringDowncase(al_str(head(tail(head(as))))), want))) {
    return nth(2n, head(as));
  } else {
    return xarT15NatFindAssocLoop(tail(as), want);
  }
}

/** Extract lowercased generic variable names declared on a parameterized impl in declaration order. */
export function xarT15NatImplConsVars(f: unknown): unknown {
  return xarMapList(
    xarImplCons(f),
    ((c) => {
      return stringDowncase(al_str((pairp(c) ? head(c) : c)));
    })
  );
}

/** Extract shorthand trait constraints `((Show a) ...)` from a parameterized impl's variable header. */
export function xarT15NatImplConsWhere(f: unknown): unknown {
  return xarT15NatConsWhereLoop(xarImplCons(f), null);
}

/** Tail-recursive collector expanding `(a Show Eq)` impl headers into `((Show a) (Eq a))`. */
// local
function xarT15NatConsWhereLoop(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    return xarT15NatConsWhereLoop(tail(cs), (
      (pairp(c) && pairp(tail(c)))
        ? xarRevAppend(
          xarMapList(
            tail(c),
            ((tr) => {
              return [tr, head(c)];
            })
          ),
          acc
        )
        : acc
    ));
  }
}

/** Label one impl target position by its head identifier for witness and Erlang helper naming. */
export function xarT15NatPatternLabel(ty: unknown): string {
  return xarLabelIdent(stringDowncase(al_str((pairp(ty) ? head(ty) : ty))));
}

/** Pair lowercased variable names with replacement type ASTs into a substitution map. */
export function xarT15NatZipSubst(vars: unknown, vals: unknown, acc: unknown): unknown {
  if ((pairp(vars) && pairp(vals))) {
    return xarT15NatZipSubst(tail(vars), tail(vals), mapPut(acc, stringDowncase(al_str(head(vars))), head(vals)));
  } else {
    return acc;
  }
}

/** Substitute lowercased type variable symbols throughout a raw Alien type expression. */
export function xarT15NatSubstTy(ty: unknown, bs: unknown): unknown {
  if ((bs === null)) {
    return ty;
  } else if (symbolp(ty)) {
    return al_map_get_or(bs, stringDowncase(al_str(ty)), ty);
  } else if (pairp(ty)) {
    return cons(
      (symbolp(head(ty)) ? head(ty) : xarT15NatSubstTy(head(ty), bs)),
      xarMapList(
        tail(ty),
        ((x) => {
          return xarT15NatSubstTy(x, bs);
        })
      )
    );
  } else {
    return ty;
  }
}

/** Locate the impl form matching `(trait, patterns)` in `stbl`, or `nil` when not declared locally. */
export function xarT15NatFindImplFor(trait: unknown, patterns: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (trait === null))) {
    return null;
  } else {
    const tkey = xarResolveTraitKeyEnv(al_str(trait), env, stbl);
    const want = stringDowncase(xarT15WitnessRaw(trait, patterns));
    return xarT15NatFindImplLoop(xarTraitImpls(tkey, stbl), trait, want);
  }
}

/** Tail-recursive search over a trait's impl forms by canonical witness stem. */
// local
function xarT15NatFindImplLoop(impls: unknown, trait: unknown, want: string): unknown {
  if ((!pairp(impls))) {
    return null;
  } else if (al_equal(stringDowncase(xarT15WitnessRaw(trait, xarT15ImplTypes(head(impls)))), want)) {
    return head(impls);
  } else {
    return xarT15NatFindImplLoop(tail(impls), trait, want);
  }
}

/** Check whether an AST expression is a quoted keyword literal `':k` and return its symbol, else `nil`. */
export function xarT15NatQuotedKw(x: unknown): unknown {
  if ((pairp(x) &&
    al_eq(head(x), sym("quote")) &&
    pairp(tail(x)) &&
    symbolp(head(tail(x))) &&
    (al_len(al_str(head(tail(x)))) > 1n) &&
    (al_at(al_str(head(tail(x))), 0n) === 58n))) {
    return head(tail(x));
  } else {
    return null;
  }
}

/** Render a T15 trait method name in exported Go PascalCase (`convert` -> `Convert`, `seq-head` -> `SeqHead`). */
export function xarT15GoMethodName(mraw: string, kw: unknown): string {
  return xarGoFieldName(mraw, kw);
}

/** Convert an underscore-separated witness stem (`Convert_i64_str`) into lowerCamelCase Go identifier (`convertI64Str`). */
// local
function xarT15GoCamelLoop(s: string, i: bigint, n: bigint, capNext: boolean, acc: unknown): string {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const cc = al_at(s, i);
    if (((cc === 95n) || (cc === 45n))) {
      return xarT15GoCamelLoop(s, al_wrap((i + 1n)), n, al_bool((!(acc === null))), acc);
    } else if ((acc === null)) {
      const ch = (((cc >= 65n) && (cc <= 90n)) ? bytesByte(al_wrap((cc + 32n))) : bytesByte(cc));
      return xarT15GoCamelLoop(s, al_wrap((i + 1n)), n, null, cons(ch, acc));
    } else if ((al_truthy(capNext) && (cc >= 97n) && (cc <= 122n))) {
      return xarT15GoCamelLoop(s, al_wrap((i + 1n)), n, null, cons(xarCapCc(cc), acc));
    } else {
      return xarT15GoCamelLoop(s, al_wrap((i + 1n)), n, null, cons(bytesByte(cc), acc));
    }
  }
}

/** Build a collision-free Go witness struct identifier for a T15 impl (`Convert_i64_str` -> `convertI64Str`). */
export function xarT15GoWitnessName(trait: unknown, patterns: unknown, kw: unknown, stbl: unknown): string {
  const raw = xarT15WitnessRaw(trait, patterns);
  const cam = xarT15GoCamelLoop(raw, 0n, al_len(raw), null, null);
  return xarT11Fresh(xarGoFixHead(cam, kw), stbl);
}

/** Render a Go projection type `(Elem c)`, using in-scope trait assoc param or `:where` equality target before `ElemC`. */
export function xarT15GoProjType(ty: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const bound = ((tpset === null) ? null : (tpset.get(stringDowncase(al_str(head(ty)))) ?? null));
  const pname = xarT15ProjectionParam(ty);
  const eqm = ((stbl === null) ? null : (stbl.get("__t15_go_eqs") ?? null));
  const rhs = ((eqm === null) ? null : (eqm.get(pname) ?? null));
  if ((!(bound === null))) {
    return bound;
  } else if ((!(rhs === null))) {
    return xarGoRenderTypeTp(rhs, kw, env, stbl, tpset);
  } else {
    return pname;
  }
}

/** Render a Go interface constraint type `Trait[Arg1, ..., Assoc1, ...]` for a `:where` or impl bound. */
export function xarT15GoConstraintType(c: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const tr = head(c);
  const cargs = tail(c);
  const tname = xarGoTraitNameIn(al_str(tr), env, stbl, kw);
  const rargs = xarStripBlkCmtsList(xarGoRenderTypeList(cargs, kw, env, stbl, tpset, null), null);
  const tf = xarT15NatTraitForm(tr, env, stbl);
  const assocs = xarT15NatTraitAssocNames(tf);
  const aparms = xarMapList(
    assocs,
    ((a) => {
      return xarT15GoProjType(cons(a, cargs), kw, env, stbl, tpset);
    })
  );
  const all = xarAppendFast(rargs, aparms);
  if ((all === null)) {
    return tname;
  } else {
    return (tname + "[" + stringJoin(all, ", ") + "]");
  }
}

/** Collect synthetic Go projection type parameters (`ElemC`, ...) introduced by `:where` constraints not fixed by `=`. */
export function xarT15GoExtraProjParams(cs: unknown, env: unknown, stbl: unknown, eqm: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    const tf = ((pairp(c) && (!(al_eq(head(c), sym("="))))) ? xarT15NatTraitForm(head(c), env, stbl) : null);
    const assocs = xarT15NatTraitAssocNames(tf);
    const [seen2, acc2] = xarT15GoAddProjParams(assocs, tail(c), eqm, seen, acc);
    return xarT15GoExtraProjParams(tail(cs), env, stbl, eqm, seen2, acc2);
  }
}

/** Append unseen, non-equated projection parameter names for one trait constraint. */
// local
function xarT15GoAddProjParams(assocs: unknown, cargs: unknown, eqm: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(assocs))) {
    return [seen, acc];
  } else {
    const pn = xarT15ProjectionParam(cons(head(assocs), cargs));
    if ((eqm.has(pn) || seen.has(pn))) {
      return xarT15GoAddProjParams(tail(assocs), cargs, eqm, seen, acc);
    } else {
      return xarT15GoAddProjParams(tail(assocs), cargs, eqm, mapPut(seen, pn, true), cons(pn, acc));
    }
  }
}

/** Build Go witness parameter names (`__xar_w0`, ...) and interface types for non-equality `:where` constraints. */
export function xarT15GoDictParams(cs: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, idx: bigint, accN: unknown, accT: unknown): unknown {
  if ((!pairp(cs))) {
    return [reverse(accN), reverse(accT)];
  } else {
    const c = head(cs);
    const nm = ("__xar_w" + al_str(idx));
    const ty = xarT15GoConstraintType(c, kw, env, stbl, tpset);
    return xarT15GoDictParams(tail(cs), kw, env, stbl, tpset, al_wrap((idx + 1n)), cons(nm, accN), cons(ty, accT));
  }
}

/** Compute extra Go projection type params, witness parameter names/types, and equality-annotated `stbl` for a `:where` header. */
export function xarT15GoDefunWhere(hdr: unknown, tvars: unknown, tpset: unknown, env: unknown, stbl: unknown): unknown {
  const cs = xarT15Where(hdr);
  if ((cs === null)) {
    return [tvars, null, null, stbl];
  } else {
    const kw = xarEnvKw(env);
    const eqm = xarT15NatEqMap(cs, new Map());
    const stbl1 = mapPut(((stbl === null) ? new Map() : stbl), "__t15_go_eqs", eqm);
    const extras = xarT15GoExtraProjParams(cs, env, stbl1, eqm, new Map(), null);
    const allTvars = xarAppendFast(tvars, extras);
    const tcs = xarT15NatNonEqWhere(cs);
    const [dnames, dtypes] = xarT15GoDictParams(tcs, kw, env, stbl1, tpset, 0n, null, null);
    return [allTvars, dnames, dtypes, stbl1];
  }
}

/** Bind Go dictionary parameter names into an environment's local `rmap` and `used` sets. */
export function xarT15GoBindDictsEnv(dnames: unknown, env: unknown): unknown {
  if ((!pairp(dnames))) {
    return env;
  } else {
    const dn = head(dnames);
    const nrm = mapPut(xarEnvRmap(env), dn, dn);
    const nused = mapPut(xarEnvUsed(env), dn, true);
    const env2 = [nrm, nused, xarEnvKw(env), xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)];
    return xarT15GoBindDictsEnv(tail(dnames), env2);
  }
}

/** Bind Go witness struct fields (`__xar_w0` -> `__xar_self.__xar_w0`) into `env` for parameterized impl methods. */
// local
function xarT15GoBindSelfDicts(dnames: unknown, env: unknown): unknown {
  if ((!pairp(dnames))) {
    return env;
  } else {
    const dn = head(dnames);
    const nrm = mapPut(xarEnvRmap(env), dn, ("__xar_self." + dn));
    const env2 = [nrm, xarEnvUsed(env), xarEnvKw(env), xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)];
    return xarT15GoBindSelfDicts(tail(dnames), env2);
  }
}

/** Emit PascalCase method signatures for a Go Wave-T15 trait interface. */
// local
function xarT15GoTraitMethods(ms: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    return xarT15GoTraitMethods(tail(ms), env, stbl, kw, tpset, cons(
      ("\t" + xarT15GoMethodName(mraw, kw) + "(" + xarGoSigParams(params, env, stbl, kw, tpset, null) + ") " + (al_truthy(hasRet) ? xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) : "any") + "\n"),
      acc
    ));
  }
}

/** Format supertrait interface embeddings for a Go T15 trait, commenting out duplicate-method embeds that Go rejects. */
// local
function xarT15GoTraitSupers(supers: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, seenMs: unknown, acc: unknown): string {
  if ((!pairp(supers))) {
    return bytesConcat(reverse(acc));
  } else {
    const sup = head(supers);
    const stype = xarT15GoConstraintType(sup, kw, env, stbl, tpset);
    const stf = xarT15NatTraitForm(head(sup), env, stbl);
    const mlows = (
      (stf === null)
        ? null
        : xarMapList(
          xarTraitMethods(stf),
          ((m) => {
            return stringDowncase(al_str(head(m)));
          })
        )
    );
    const clash = xarT15GoAnySeenP(mlows, seenMs);
    const seen2 = (al_truthy(clash) ? seenMs : xarT15GoAddSeen(mlows, seenMs));
    const line = (al_truthy(clash) ? ("\t// super: " + stype + "\n") : ("\t" + stype + "\n"));
    return xarT15GoTraitSupers(tail(supers), env, stbl, kw, tpset, seen2, cons(line, acc));
  }
}

/** Check whether any method name in `ms` is already present in `seen`. */
// local
function xarT15GoAnySeenP(ms: unknown, seen: unknown): boolean {
  if ((!pairp(ms))) {
    return null;
  } else if (seen.has(head(ms))) {
    return true;
  } else {
    return xarT15GoAnySeenP(tail(ms), seen);
  }
}

/** Record a list of lowercased method names into `seen`. */
// local
function xarT15GoAddSeen(ms: unknown, seen: unknown): unknown {
  if ((!pairp(ms))) {
    return seen;
  } else {
    return xarT15GoAddSeen(tail(ms), mapPut(seen, head(ms), true));
  }
}

/** Render a Wave-T15 trait (multi-param or associated-type) as a parameterized Go interface. */
export function xarT15GoRenderTrait(f: unknown, env: unknown, stbl: unknown): string {
  const [traw, _tyvar] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const tname = xarGoTraitNameIn(traw, env, stbl, kw);
  const tps = xarMapList(
    xarT15TraitParams(f),
    ((p) => {
      return stringDowncase(al_str(p));
    })
  );
  const as = xarMapList(
    xarT15NatTraitAssocNames(f),
    ((a) => {
      return stringDowncase(al_str(a));
    })
  );
  const allRaw = xarAppendFast(tps, as);
  const [tvars, tpset] = xarDisambigTparams(allRaw, kw, true);
  const stblTp = xarStblWithTpset(stbl, tpset);
  const tdecl = xarGoFmtTparamsDecl(tvars, null);
  const sups = xarT15GoTraitSupers(xarTraitSupers(f), env, stblTp, kw, tpset, new Map(), null);
  const body = xarT15GoTraitMethods(xarTraitMethods(f), env, stblTp, kw, tpset, null);
  return ("// Alien trait " + tname + xarGoFmtTparamsUse(tvars) + "\n" + "type " + tname + tdecl + " interface {\n" + sups + body + "}\n\n");
}

/** Render one T15 impl member directly as a Go method on the witness struct receiver. */
// local
function xarT15GoRenderImplMethod(d: unknown, recv: string, dnames: unknown, env0: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env0);
  const mname = xarT15GoMethodName(xarImplMemberName(d), kw);
  const params = head(tail(tail(d)));
  const rest = tail(tail(tail(d)));
  const modCtx = xarEnvToModCtx(env0);
  const tpset = xarEffTpset(null, stbl);
  const [hasRet, rawRet, _hc, _cs, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, null);
  const [retTyExpr, hasRpred, rpred] = (al_truthy(hasRet) ? xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx) : [null, null, null]);
  const [pnames, ptypes, hasRest, paramReqs, _uniq, env1Raw] = xarGoBindParams(params, null, env0, stbl);
  const env1 = xarT15GoBindSelfDicts(dnames, env1Raw);
  const stblFn0 = xarGoRecordParamTypes(pnames, ptypes, stbl);
  const stblFn = xarT15GoRecordParamAtys(pnames, params, stblFn0);
  const reqs = xarAppendFast(paramReqs, reqs0);
  const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
  const inferredMv = (al_truthy(hasRet) ? 0n : xarGoBodyValuesArity(body));
  const multiRet = al_or(
    (al_truthy(hasRet) ? xarGoMultiRetTyP(retTyExpr) : null),
    () => al_bool((inferredMv >= 2n))
  );
  const retAnn = (al_truthy(hasRet) ? xarGoRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset) : ((inferredMv >= 2n) ? xarGoAnyTuple(inferredMv, null) : "any"));
  const retMode = ((al_equal(retAnn, "any") || (al_len(retAnn) === 0n)) ? "ret" : "ret-typed");
  const stblBody = (
    (al_equal(retMode, "ret-typed") && (!al_truthy(multiRet)))
      ? mapPut(stblFn, "__go_cur_ret_ty", retAnn)
      : mapPut(stblFn, "__go_cur_ret_ty", null)
  );
  const retSp = ((al_len(retAnn) === 0n) ? "" : (" " + retAnn));
  const decS = xarGoRenderContractComments(decs, "decreases", env1, stblFn, null);
  const reqS = xarGoRenderContractAsserts(reqs, "requires", env1, stblFn, null);
  const pstr = xarGoFmtParams(pnames, ptypes, hasRest, null);
  const bstr = xarGoRenderStmts(body, retMode, 1n, env1, stblBody, multiRet, null);
  return ("func (" + recv + ") " + mname + "(" + pstr + ")" + retSp + " {\n" + decS + reqS + ((ens === null) ? "" : xarGoRenderContractComments(ens, "ensures", env1, stblFn, null)) + bstr + "}\n\n");
}

/** Render all methods of a Go T15 witness struct in declaration order. */
// local
function xarT15GoRenderImplMethods(ds: unknown, recv: string, dnames: unknown, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!pairp(ds))) {
    return bytesConcat(reverse(acc));
  } else {
    return xarT15GoRenderImplMethods(tail(ds), recv, dnames, env, stbl, cons(xarT15GoRenderImplMethod(head(ds), recv, dnames, env, stbl), acc));
  }
}

/** Render `// type Elem = int64` comments for an impl's associated type bindings in Go. */
// local
function xarT15GoAssocComments(as: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(as))) {
    return bytesConcat(reverse(acc));
  } else {
    const a = head(as);
    const anm = xarGoPascalIdent(al_str(head(tail(a))), kw);
    const aty = xarGoRenderTypeTp(nth(2n, a), kw, env, stbl, tpset);
    return xarT15GoAssocComments(tail(as), kw, env, stbl, tpset, cons(("// type " + anm + " = " + xarSanitizeComment(aty, null) + "\n"), acc));
  }
}

/** Format dictionary fields inside a parameterized Go witness struct. */
// local
function xarT15GoDictFields(dnames: unknown, dtypes: unknown, acc: unknown): string {
  if ((!pairp(dnames))) {
    return bytesConcat(reverse(acc));
  } else {
    return xarT15GoDictFields(tail(dnames), tail(dtypes), cons(("\t" + head(dnames) + " " + head(dtypes) + "\n"), acc));
  }
}

/** Render a Wave-T15 impl in Go as a witness struct with methods and a compile-time interface check. */
export function xarT15GoRenderImpl(f: unknown, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const trait = xarT15ImplTrait(f);
  const patterns = xarT15ImplTypes(f);
  const tname = xarGoTraitNameIn(al_str(trait), env, stbl, kw);
  const wname = xarT15GoWitnessName(trait, patterns, kw, stbl);
  const ivars = xarT15NatImplConsVars(f);
  const icons = xarT15NatImplConsWhere(f);
  const tf = xarT15NatTraitForm(trait, env, stbl);
  const [tvars0, tpset] = xarDisambigTparams(ivars, kw, true);
  const stblIp = xarStblWithTpset(stbl, tpset);
  const extras = xarT15GoExtraProjParams(icons, env, stblIp, new Map(), new Map(), null);
  const tvars = xarAppendFast(tvars0, extras);
  const [dnames, dtypes] = xarT15GoDictParams(icons, kw, env, stblIp, tpset, 0n, null, null);
  const tdecl = xarGoFmtTparamsDecl(tvars, null);
  const tuse = xarGoFmtTparamsUse(tvars);
  const recv = ((dnames === null) ? (wname + tuse) : ("__xar_self " + wname + tuse));
  const sdef = (
    (dnames === null)
      ? ("type " + wname + tdecl + " struct{}\n\n")
      : ("type " + wname + tdecl + " struct {\n" + xarT15GoDictFields(dnames, dtypes, null) + "}\n\n")
  );
  const acmt = xarT15GoAssocComments(xarT15Assocs(f), kw, env, stblIp, tpset, null);
  const mcode = xarT15GoRenderImplMethods(xarImplMembers(f), recv, dnames, env, stblIp, null);
  const conf = (
    ((tf === null) || (!(tvars === null)))
      ? ""
      : (() => {
        const ptys = xarStripBlkCmtsList(xarGoRenderTypeList(patterns, kw, env, stblIp, tpset, null), null);
        const atys = xarMapList(
          xarT15NatTraitAssocNames(tf),
          ((a) => {
            const b = xarT15NatImplAssocBinding(f, a);
            if ((b === null)) {
              return "any";
            } else {
              return xarStripBlkCmts(xarGoRenderTypeTp(b, kw, env, stblIp, tpset));
            }
          })
        );
        const all = xarAppendFast(ptys, atys);
        return ("var _ " + tname + "[" + stringJoin(all, ", ") + "] = " + wname + "{}\n\n");
      })()
  );
  return ("// Alien impl (" + tname + " " + xarSanitizeComment(stringJoin(xarMapList(patterns, xarTyExprLabel), " "), null) + ")\n" + acmt + sdef + mcode + conf);
}

/** Compute the concrete Go interface type `Trait[Tuple..., Assocs...]` for wrapping a witness argument. */
// local
function xarT15GoIfaceForMeta(meta: unknown, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const trait = head(meta);
  const patterns = head(tail(meta));
  const tuple_2 = nth(2n, meta);
  const implTypes = nth(3n, meta);
  const tname = xarGoTraitNameIn(al_str(trait), env, stbl, kw);
  const ttys = xarStripBlkCmtsList(xarGoRenderTypeList(tuple_2, kw, env, stbl, null, null), null);
  const tf = xarT15NatTraitForm(trait, env, stbl);
  const assocs = xarT15NatTraitAssocNames(tf);
  const implF = ((assocs === null) ? null : xarT15NatFindImplFor(trait, patterns, env, stbl));
  const bs = (
    ((!(implF === null)) && (!(implTypes === null)))
      ? xarT15NatZipSubst(xarT15NatImplConsVars(implF), implTypes, new Map())
      : null
  );
  const atys = xarMapList(
    assocs,
    ((a) => {
      const b = ((implF === null) ? null : xarT15NatImplAssocBinding(implF, a));
      if ((b === null)) {
        return xarT15GoProjType(cons(a, tuple_2), kw, env, stbl, null);
      } else {
        return xarStripBlkCmts(xarGoRenderTypeTp(xarT15NatSubstTy(b, bs), kw, env, stbl, null));
      }
    })
  );
  const all = xarAppendFast(ttys, atys);
  if ((all === null)) {
    return tname;
  } else {
    return (tname + "[" + stringJoin(all, ", ") + "]");
  }
}

/** Render a Go witness expression from a `__xar_t15_call` / `__xar_t15_generic` metadata tuple. */
export function xarT15GoWitnessExpr(meta: unknown, env: unknown, stbl: unknown, wrapIface: boolean): string {
  const kw = xarEnvKw(env);
  const trait = head(meta);
  const patterns = head(tail(meta));
  const implTypes = nth(3n, meta);
  const dict_2 = nth(4n, meta);
  if ((!(dict_2 === null))) {
    return xarGoEnvLookup(al_str(dict_2), env, stbl);
  } else {
    const tf = xarT15NatTraitForm(trait, env, stbl);
    const isT15 = al_or(xarT15TraitP(tf), () => pairp(tail(patterns)));
    const wname = (
      al_truthy(isT15)
        ? xarT15GoWitnessName(trait, patterns, kw, stbl)
        : xarT11Fresh(
          xarGoFixHead(
            (xarGoTraitNameIn(al_str(trait), env, stbl, kw) + xarGoPascalIdent(xarGoImplTyLabel(head(patterns), env, stbl), kw)),
            kw
          ),
          stbl
        )
    );
    const targs = (
      (implTypes === null)
        ? ""
        : ("[" + stringJoin(
          xarStripBlkCmtsList(xarGoRenderTypeList(implTypes, kw, env, stbl, null, null), null),
          ", "
        ) + "]")
    );
    const wits = ((xarProperListLen(meta) >= 7n) ? nth(6n, meta) : null);
    const wstrs = (
      (wits === null)
        ? null
        : xarMapList(
          wits,
          ((w) => {
            return xarT15GoWitnessExpr(w, env, stbl, null);
          })
        )
    );
    const lit = (wname + targs + "{" + stringJoin(wstrs, ", ") + "}");
    if (al_truthy(wrapIface)) {
      return (xarT15GoIfaceForMeta(meta, env, stbl) + "(" + lit + ")");
    } else {
      return lit;
    }
  }
}

/** Render a Go expression adapted to an expected Go type string (`struct{ Head ... }` for `cons`, `[]T{...}` for `list`/`vec`). */
export function xarT15GoRenderTypedArg(arg: unknown, gty: string, env: unknown, stbl: unknown): string {
  const gc = xarStripBlkCmts(gty);
  if ((al_truthy(stringEqAt(gc, 0n, "struct{ Head ")) &&
    pairp(arg) &&
    symbolp(head(arg)) &&
    al_equal(al_str(head(arg)), "cons") &&
    (xarProperListLen(tail(arg)) === 2n))) {
    return (gc + "{Head: " + xarGoRenderExpr(head(tail(arg)), env, stbl) + ", Tail: " + xarGoRenderExpr(head(tail(tail(arg))), env, stbl) + "}");
  } else if ((al_truthy(stringEqAt(gc, 0n, "[]")) &&
    (!(al_equal(gc, "[]any"))) &&
    pairp(arg) &&
    symbolp(head(arg)) &&
    (al_equal(al_str(head(arg)), "list") ||
      al_equal(al_str(head(arg)), "vec") ||
      al_equal(al_str(head(arg)), "__xa_vec_lit")))) {
    const vals = xarGoRenderExprList(tail(arg), env, stbl, null);
    return xarFmtDelim((gc + "{"), "}", vals, "\t", true, 96n);
  } else {
    return xarGoRenderExpr(arg, env, stbl);
  }
}

/** Render a list of Go call arguments against optional expected Go type strings. */
// local
function xarT15GoRenderTypedArgs(args: unknown, gtys: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    const gt = (pairp(gtys) ? head(gtys) : null);
    const s = (
      (stringp(gt) && (al_len(gt) > 0n))
        ? xarT15GoRenderTypedArg(head(args), gt, env, stbl)
        : xarGoRenderExpr(head(args), env, stbl)
    );
    return xarT15GoRenderTypedArgs(tail(args), (pairp(gtys) ? tail(gtys) : null), env, stbl, cons(s, acc));
  }
}

/** Look up the declaring trait method's formal parameter types substituted with the call's `tuple`. */
export function xarT15NatMethodFormalTys(trait: unknown, tuple_2: unknown, method: unknown, env: unknown, stbl: unknown): unknown {
  const tf = xarT15NatTraitForm(trait, env, stbl);
  const mlow = stringDowncase(al_str(method));
  const decls = (
    (tf === null)
      ? null
      : xarFilter(
        xarTraitMethods(tf),
        ((d) => {
          return al_equal(stringDowncase(al_str(head(d))), mlow);
        })
      )
  );
  if ((decls === null)) {
    return null;
  } else {
    const [_mr, params, _hr, _rt] = xarTraitMethodParts(head(decls));
    const bs = xarT15NatZipSubst(xarT15TraitParams(tf), tuple_2, new Map());
    return xarMapList(
      params,
      ((p) => {
        const [_ps, hasTy, ty] = xarSplitTypedItem(p);
        if (al_truthy(hasTy)) {
          return xarT15NatSubstTy(ty, bs);
        } else {
          return null;
        }
      })
    );
  }
}

/** Render a `(__xar_t15_call meta method arg...)` expression in Go via the resolved witness receiver. */
export function xarT15GoRenderCall(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const method = head(tail(args));
  const cargs = tail(tail(args));
  const kw = xarEnvKw(env);
  const trait = head(meta);
  const patterns = head(tail(meta));
  const tuple_2 = nth(2n, meta);
  const tf = xarT15NatTraitForm(trait, env, stbl);
  const isT15 = al_or(xarT15TraitP(tf), () => pairp(tail(patterns)));
  const wexpr = xarT15GoWitnessExpr(meta, env, stbl, null);
  const mname = (
    al_truthy(isT15)
      ? xarT15GoMethodName(al_str(method), kw)
      : xarGoSanitizeIdent(al_str(method), kw)
  );
  const ftys = xarT15NatMethodFormalTys(trait, tuple_2, method, env, stbl);
  const gtys = xarMapList(
    ftys,
    ((ty) => {
      if ((ty === null)) {
        return "";
      } else {
        return xarGoRenderTypeTp(ty, kw, env, stbl, null);
      }
    })
  );
  const vals = xarT15GoRenderTypedArgs(cargs, gtys, env, stbl, null);
  return (wexpr + "." + mname + "(" + stringJoin(vals, ", ") + ")");
}

/** Build a type-variable substitution map for a `:where`-constrained callee from its witness `dinfos`. */
// local
function xarT15NatGenericSubst(whereCs: unknown, dinfos: unknown, bs: unknown): unknown {
  if (((!pairp(whereCs)) || (!pairp(dinfos)))) {
    return bs;
  } else {
    const c = head(whereCs);
    const di = head(dinfos);
    const tuple_2 = nth(2n, di);
    return xarT15NatGenericSubst(tail(whereCs), tail(dinfos), xarT15NatZipSubst(tail(c), tuple_2, bs));
  }
}

/** Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Go, injecting interface-typed witnesses first. */
export function xarT15GoRenderGeneric(args: unknown, env: unknown, stbl: unknown): string {
  const fn = head(args);
  const dinfos = head(tail(args));
  const oargs = tail(tail(args));
  const kw = xarEnvKw(env);
  const wexprs = xarMapList(
    dinfos,
    ((di) => {
      return xarT15GoWitnessExpr(di, env, stbl, true);
    })
  );
  const cm = xarEnvCurmod(env);
  const low = stringDowncase(al_str(fn));
  const ptys = (
    (stbl === null)
      ? null
      : al_or(
        ((cm === null) ? null : (stbl.get(("__go_fn_ptys_" + cm + "/" + low)) ?? null)),
        () => (stbl.get(("__go_fn_ptys_" + low)) ?? null)
      )
  );
  const wcs = (
    (stbl === null)
      ? null
      : al_or(
        ((cm === null) ? null : (stbl.get(("__go_fn_where_" + cm + "/" + low)) ?? null)),
        () => (stbl.get(("__go_fn_where_" + low)) ?? null)
      )
  );
  const bs = xarT15NatGenericSubst(xarT15NatNonEqWhere(wcs), dinfos, new Map());
  const gtys = xarMapList(
    ptys,
    ((ty) => {
      if ((ty === null)) {
        return "";
      } else {
        return xarGoRenderTypeTp(xarT15NatSubstTy(ty, bs), kw, env, stbl, null);
      }
    })
  );
  const vals = xarT15GoRenderTypedArgs(oargs, gtys, env, stbl, null);
  const fnStr = xarGoEnvLookup(al_str(fn), env, stbl);
  return xarFmtDelim((fnStr + "("), ")", xarAppendFast(wexprs, vals), "\t", true, 96n);
}

/** Record raw Alien parameter types in `stbl` so Go record `get` / `get-or` calls know their field types. */
export function xarT15GoRecordParamAtys(pnames: unknown, rawParams: unknown, stbl: unknown): unknown {
  if (((!pairp(pnames)) || (!pairp(rawParams)) || (stbl === null))) {
    return stbl;
  } else if ((symbolp(head(rawParams)) && al_equal(stringDowncase(al_str(head(rawParams))), "&rest"))) {
    return xarT15GoRecordParamAtys(pnames, tail(rawParams), stbl);
  } else {
    const [_ps, hasTy, ty, _hp, _pr] = xarSplitTypedParam(head(rawParams));
    const nm = head(pnames);
    return xarT15GoRecordParamAtys(tail(pnames), tail(rawParams), ((al_truthy(hasTy) && (!(al_equal(nm, "_")))) ? mapPut(stbl, ("__go_aty_" + nm), ty) : stbl));
  }
}

/** Infer the concrete Go type of a record `get` / `get-or` call when the receiver is a known record binding. */
export function xarT15GoRecordOpTy(hn: string, args: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!pairp(args)) || (!pairp(tail(args))) || (!symbolp(head(args))))) {
    return null;
  } else {
    const vnm = xarGoEnvLookup(al_str(head(args)), env, stbl);
    const aty = (stbl.get(("__go_aty_" + vnm)) ?? null);
    const info = ((aty === null) ? null : xarT15RecordInfo(aty, env, stbl));
    const kwSym = ((info === null) ? null : xarT15NatQuotedKw(head(tail(args))));
    const fld = ((kwSym === null) ? null : xarT15RecordField(info, kwSym));
    if ((fld === null)) {
      return null;
    } else {
      const ft = xarT15RecordFieldType(fld);
      const opt = xarT15RecordOptionalP(fld);
      const isGet = xarStrEq2(hn, "get", "map-get");
      const defNil = (
        al_bool((!al_truthy(isGet))) &&
        (pairp(tail(tail(args))) && al_bool((head(tail(tail(args))) === null)))
      );
      const resTy = (
        (al_truthy(opt) && (al_truthy(isGet) || al_truthy(defNil)) && (!al_truthy(xarTyOptP(ft))))
          ? [sym("?"), ft]
          : ft
      );
      const gty = xarStripBlkCmts(xarGoRenderTypeTp(resTy, xarEnvKw(env), env, stbl, null));
      if ((al_equal(gty, "any") || (al_len(gty) === 0n))) {
        return null;
      } else {
        return gty;
      }
    }
  }
}

/** Render a Go `get` / `map-get` / `get-or` / `map-get-or` call, supporting typed `map[K]V` reads and `alNarrow[T]` for records. */
export function xarT15GoRenderMapRead(hn: string, args: unknown, env: unknown, stbl: unknown): string {
  const isGet = xarStrEq2(hn, "get", "map-get");
  const vals = xarGoRenderExprList(args, env, stbl, null);
  const lt = (
    (al_truthy(isGet) && pairp(args) && symbolp(head(args)) && (!(stbl === null)))
      ? (stbl.get(("__go_ltype_" + xarGoEnvLookup(al_str(head(args)), env, stbl))) ?? null)
      : null
  );
  const ltC = (stringp(lt) ? xarStripBlkCmts(lt) : "");
  if ((al_truthy(stringEqAt(ltC, 0n, "map[")) && (!(al_equal(ltC, "map[any]any"))))) {
    return (head(vals) + "[" + head(tail(vals)) + "]");
  } else {
    const helper = (al_truthy(isGet) ? "alGet" : "alMapGetOr");
    const base = (helper + "(" + stringJoin(vals, ", ") + ")");
    const gty = xarT15GoRecordOpTy(hn, args, env, stbl);
    if ((gty === null)) {
      return base;
    } else {
      return ("alNarrow[" + gty + "](" + base + ")");
    }
  }
}

/** Narrow a Go tail return expression for typed pairs, typed maps, optional pointers (`*T`), slice heads, and map ops. */
export function xarT15GoRenderRetHook(expr: unknown, rty: string, env: unknown, stbl: unknown): unknown {
  const rtyC = xarStripBlkCmts(rty);
  if ((al_truthy(stringEqAt(rtyC, 0n, "struct{ Head ")) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_equal(al_str(head(expr)), "cons") &&
    (xarProperListLen(tail(expr)) === 2n))) {
    return (rtyC + "{Head: " + xarGoRenderExpr(head(tail(expr)), env, stbl) + ", Tail: " + xarGoRenderExpr(head(tail(tail(expr))), env, stbl) + "}");
  } else if ((al_truthy(stringEqAt(rtyC, 0n, "map[")) &&
    (!(al_equal(rtyC, "map[any]any"))) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_equal(al_str(head(expr)), "map"))) {
    if ((tail(expr) === null)) {
      return (rtyC + "{}");
    } else {
      const vals = xarGoRenderExprList(tail(expr), env, stbl, null);
      const pairs = xarGoRenderMapPairs(vals, null);
      return xarFmtDelim((rtyC + "{"), "}", pairs, "\t", true, 96n);
    }
  } else if ((symbolp(expr) && (!(stbl === null)))) {
    const vnm = xarGoEnvLookup(al_str(expr), env, stbl);
    const lt = (stbl.get(("__go_ltype_" + vnm)) ?? null);
    if ((stringp(lt) && al_equal(lt, ("*" + rtyC)))) {
      return ("*" + vnm);
    } else {
      return null;
    }
  } else if ((al_truthy(stringEqAt(rtyC, 0n, "*")) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_equal(al_str(head(expr)), "car") &&
    (xarProperListLen(tail(expr)) === 1n) &&
    symbolp(head(tail(expr))) &&
    (!(stbl === null)) &&
    al_truthy((() => {
      const lt = (stbl.get(("__go_ltype_" + xarGoEnvLookup(al_str(head(tail(expr))), env, stbl))) ?? null);
      return (stringp(lt) ? stringEqAt(lt, 0n, "[]") : null);
    })()))) {
    return ("alSliceHeadOpt(" + xarGoRenderExpr(head(tail(expr)), env, stbl) + ")");
  } else if (((al_len(rtyC) > 0n) &&
    (!(al_equal(rtyC, "any"))) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_truthy((() => {
      const hn = al_str(head(expr));
      return al_or(
        xarStrEq2(hn, "get", "map-get"),
        () => al_or(
          xarStrEq2(hn, "get-or", "map-get-or"),
          () => al_or(
            xarStrEq2(hn, "put", "map-put"),
            () => al_or(
              xarStrEq2(hn, "del", "map-del"),
              () => (
                al_truthy(stringEqAt(rtyC, 0n, "*"))
                  ? (al_equal(hn, "at") || (al_equal(hn, "byte") || al_equal(hn, "char-code-at")))
                  : null
              )
            )
          )
        )
      );
    })()))) {
    const s = xarGoRenderExpr(expr, env, stbl);
    if ((al_truthy(stringEqAt(s, 0n, "alNarrow[")) ||
      al_truthy(stringEqAt(s, 0n, "alTypedGetOr(")) ||
      ((!(al_truthy(stringEqAt(s, 0n, "alGet(")))) &&
        (!(al_truthy(stringEqAt(s, 0n, "alMapGetOr(")))) &&
        (!(al_truthy(stringEqAt(s, 0n, "alPut(")))) &&
        (!(al_truthy(stringEqAt(s, 0n, "alDel(")))) &&
        (!(al_truthy(stringEqAt(s, 0n, "alAt("))))))) {
      return s;
    } else {
      return ("alNarrow[" + rtyC + "](" + s + ")");
    }
  } else {
    return null;
  }
}

/** Infer the Go type string of a `let` RHS when it is a `__xar_t15_call` returning an optional type `(? T)`. */
export function xarT15GoLetInferredTy(rhs: unknown, env: unknown, stbl: unknown): unknown {
  if ((pairp(rhs) &&
    symbolp(head(rhs)) &&
    al_equal(al_str(head(rhs)), "__xar_t15_call") &&
    pairp(tail(rhs)) &&
    pairp(head(tail(rhs))))) {
    const rt = nth(5n, head(tail(rhs)));
    if ((rt === null)) {
      return null;
    } else {
      return xarStripBlkCmts(xarGoRenderTypeTp(rt, xarEnvKw(env), env, stbl, null));
    }
  } else {
    return null;
  }
}

/** Render `car`/`cdr` directly as `.Head`/`.Tail` on Go typed `struct{ Head A; Tail B }` pair variables. */
export function xarT15GoPairFieldAccess(hn: string, arg: unknown, env: unknown, stbl: unknown): unknown {
  if ((symbolp(arg) && (!(stbl === null)))) {
    const vnm = xarGoEnvLookup(al_str(arg), env, stbl);
    const lt = (stbl.get(("__go_ltype_" + vnm)) ?? null);
    if ((stringp(lt) && al_truthy(stringEqAt(lt, 0n, "struct{ Head ")))) {
      return (vnm + (al_equal(hn, "car") ? ".Head" : ".Tail"));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Build a collision-free injective Erlang function name `<mangled-method>_<tuple-labels>` for a T15 impl method. */
export function xarT15ErlImplFnRaw(method: unknown, patterns: unknown, kw: unknown, stbl: unknown): string {
  return xarT11Fresh(
    (xarErlAtomIdent(al_str(method), kw) + "_" + stringJoin(xarMapList(patterns, xarT15NatPatternLabel), "_")),
    stbl
  );
}

/** Format `% where Convert(A, B), Elem(C) = integer()` comments for Erlang generic functions. */
export function xarT15ErlWhereComment(hdr: unknown, env: unknown, stbl: unknown): string {
  const cs = xarT15Where(hdr);
  if ((cs === null)) {
    return "";
  } else {
    return ("% where " + xarSanitizeComment(
      stringJoin(
        xarMapList(
          cs,
          ((c) => {
            return xarT15ErlFmtConstraint(c, env, stbl, null);
          })
        ),
        ", "
      ),
      null
    ) + "\n");
  }
}

/** Format one `:where` constraint for an Erlang `% where` or `% requires` comment. */
// local
function xarT15ErlFmtConstraint(c: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  if ((pairp(c) && al_eq(head(c), sym("=")) && pairp(tail(c)) && pairp(tail(tail(c))))) {
    const lhs = head(tail(c));
    const rhs = nth(2n, c);
    return ((
      pairp(lhs)
        ? (xarPascalIdent(al_str(head(lhs)), new Map()) + "(" + stringJoin(
          xarMapList(
            tail(lhs),
            ((x) => {
              return xarErlRenderType(x, env, stbl, tpset);
            })
          ),
          ", "
        ) + ")")
        : xarErlRenderType(lhs, env, stbl, tpset)
    ) + " = " + xarErlRenderType(rhs, env, stbl, tpset));
  } else {
    return (xarPascalIdent(al_str(head(c)), new Map()) + "(" + stringJoin(
      xarMapList(
        tail(c),
        ((x) => {
          return xarErlRenderType(x, env, stbl, tpset);
        })
      ),
      ", "
    ) + ")");
  }
}

/** Render a Wave-T15 trait in Erlang as `% trait Name(A, B)`, `% type Elem`, and `% -callback` comments. */
export function xarT15ErlRenderTrait(f: unknown, env: unknown, stbl: unknown, doc: unknown, annotate: unknown): string {
  const [traw, _tyvar] = xarTraitHdr(f);
  const kw = xarErlEnvKw(env);
  const cm = xarErlEnvCurmod(env);
  const tkey = xarResolveTraitKeyRaw(traw, cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl);
  const tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xarTraitKeyBase(tkey, stbl));
  const tname = (
    ((!(cm === null)) && (!(al_truthy(xarErlIsSingleModP(cm, stbl)))))
      ? (xarErlModAtom(cm, kw) + "__" + tbase)
      : tbase
  );
  const tps = xarMapList(
    xarT15TraitParams(f),
    ((p) => {
      return stringDowncase(al_str(p));
    })
  );
  const as = xarMapList(
    xarT15NatTraitAssocNames(f),
    ((a) => {
      return stringDowncase(al_str(a));
    })
  );
  const tvs = xarMapList(tps, xarErlTvarName);
  const tpset = xarTparamStrsToSet(xarAppendFast(tps, as), new Map());
  const stblTp = xarStblWithTpset(stbl, tpset);
  const ann = (al_truthy(annotate) ? xarErlAnnotateLine(f) : "");
  const acmt = bytesConcat(
    xarMapList(
      xarT15NatTraitAssocNames(f),
      ((a) => {
        return ("% type " + xarErlTvarName(stringDowncase(al_str(a))) + "\n");
      })
    )
  );
  return (doc + ann + "% trait " + tname + "(" + stringJoin(tvs, ", ") + ")\n" + xarErlTraitSupersNote(f, tname, stbl) + acmt + xarErlTraitCallbacks(xarTraitMethods(f), env, stblTp, kw, tpset, null) + "\n");
}

/** Rename every member of a T15 impl to `<mangled-method>_<tuple-labels>`, preserving impl generic vars for `-spec` formatting. */
export function xarT15ErlImplRenamedMembers(f: unknown, kw: unknown, stbl: unknown): unknown {
  const patterns = xarT15ImplTypes(f);
  const ivars = xarMapList(xarT15NatImplConsVars(f), sym);
  return xarMapList(
    xarImplMembers(f),
    ((d) => {
      const nsym = stringToSymbol(xarT15ErlImplFnRaw(xarImplMemberName(d), patterns, kw, stbl));
      const nhdr = ((ivars === null) ? nsym : cons(nsym, ivars));
      return cons(head(d), cons(nhdr, tail(tail(d))));
    })
  );
}

/** Count non-equality `:where` constraints on a function header for Erlang witness parameter arity. */
export function xarT15ErlWhereArity(hdr: unknown): bigint {
  return xarProperListLen(xarT15NatNonEqWhere(xarT15Where(hdr)));
}

/** Build typed `((__xar_w0 map) ...)` Erlang witness parameters for every non-equality `:where` constraint. */
export function xarT15ErlWhereParams(hdr: unknown): unknown {
  return xarT15ErlWhereParamsLoop(xarT15NatNonEqWhere(xarT15Where(hdr)), 0n, null);
}

/** Tail-recursive constructor for Erlang `__xar_wN` witness map parameter entries. */
// local
function xarT15ErlWhereParamsLoop(cs: unknown, i: bigint, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    return xarT15ErlWhereParamsLoop(tail(cs), al_wrap((i + 1n)), cons([stringToSymbol(("__xar_w" + al_str(i))), sym("map")], acc));
  }
}

/** Collect T15 impl member defs for `xar-erl-collect-funs-loop` without synthesizing ambiguous bare dispatchers. */
export function xarT15ErlCollectImplFuns(f: unknown, _tkey: unknown, _curmod: unknown, kw: unknown, stbl: unknown): unknown {
  return [xarT15ErlImplRenamedMembers(f, kw, stbl), null];
}

/** Render a Wave-T15 impl in Erlang with assoc/constraint comments and `<method>_<tuple>` functions. */
export function xarT15ErlRenderImpl(f: unknown, env: unknown, stbl: unknown, doc: unknown, annotate: unknown): string {
  const cm = xarErlEnvCurmod(env);
  const kw = xarErlEnvKw(env);
  const trait = xarT15ImplTrait(f);
  const patterns = xarT15ImplTypes(f);
  const tkey = xarResolveTraitKeyRaw(al_str(trait), cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xarTraitKeyBase(tkey, stbl));
  const tname = (
    ((!(tmod === null)) && (!(al_truthy(xarErlIsSingleModP(tmod, stbl)))))
      ? (xarErlModAtom(tmod, kw) + "__" + tbase)
      : tbase
  );
  const ann = (al_truthy(annotate) ? xarErlAnnotateLine(f) : "");
  const mems = xarT15ErlImplRenamedMembers(f, kw, stbl);
  const ivars = xarT15NatImplConsVars(f);
  const tpset = ((ivars === null) ? null : xarTparamStrsToSet(ivars, new Map()));
  const icons = xarT15NatImplConsWhere(f);
  const reqCmt = (
    (icons === null)
      ? ""
      : ("% requires: " + xarSanitizeComment(
        stringJoin(
          xarMapList(
            icons,
            ((c) => {
              return xarT15ErlFmtConstraint(c, env, stbl, tpset);
            })
          ),
          ", "
        ),
        null
      ) + "\n")
  );
  const acmt = bytesConcat(
    xarMapList(
      xarT15Assocs(f),
      ((a) => {
        return ("% type " + xarErlTvarName(stringDowncase(al_str(head(tail(a))))) + " = " + xarSanitizeComment(xarErlRenderType(nth(2n, a), env, stbl, tpset), null) + "\n");
      })
    )
  );
  return (doc + ann + "% Alien impl (" + tname + " " + xarSanitizeComment(stringJoin(xarMapList(patterns, xarTyExprLabel), " "), null) + ") [" + stringDowncase(xarT15WitnessRaw(trait, patterns)) + "]\n" + reqCmt + acmt + xarErlRenderImplDefs(mems, env, stbl, annotate, null));
}

/** Locate the impl record `(vec form mod al uq)` matching `(trait, patterns)` in `stbl`. */
// local
function xarT15ErlFindImplRec(recs: unknown, trait: unknown, want: string): unknown {
  if ((!pairp(recs))) {
    return null;
  } else if (al_equal(stringDowncase(xarT15WitnessRaw(trait, xarT15ImplTypes(xarImplRecForm(head(recs))))), want)) {
    return head(recs);
  } else {
    return xarT15ErlFindImplRec(tail(recs), trait, want);
  }
}

/** Format `method => fun impl_fn/arity` map entries for an Erlang runtime witness dictionary. */
// local
function xarT15ErlWitnessEntries(ds: unknown, tkey: string, imod: unknown, patterns: unknown, isT15: boolean, kw: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(ds))) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const mraw = xarImplMemberName(d);
    const matom = xarErlAtomIdent(mraw, kw);
    const arity = xarErlCountParamsLoop(head(tail(tail(d))), null, 0n);
    const fnRaw = (
      al_truthy(isT15)
        ? xarT15ErlImplFnRaw(mraw, patterns, kw, stbl)
        : (xarImplBaseRawIn(tkey, imod, head(patterns)) + "-" + stringDowncase(mraw))
    );
    const fnName = xarErlFlatFnName(fnRaw, imod, kw, stbl);
    return xarT15ErlWitnessEntries(tail(ds), tkey, imod, patterns, isT15, kw, stbl, cons((matom + " => fun " + fnName + "/" + al_str(arity)), acc));
  }
}

/** Render an Erlang runtime witness expression: scoped dict variable when forwarded, else `#{m => fun impl/N}`. */
export function xarT15ErlWitnessExpr(meta: unknown, env: unknown, stbl: unknown): string {
  const kw = xarErlEnvKw(env);
  const cm = xarErlEnvCurmod(env);
  const trait = head(meta);
  const patterns = head(tail(meta));
  const dict_2 = nth(4n, meta);
  if ((!(dict_2 === null))) {
    const lhit = (xarErlEnvRmap(env).get(al_str(dict_2)) ?? null);
    if ((!(lhit === null))) {
      return lhit;
    } else {
      return xarErlVarBase(al_str(dict_2));
    }
  } else {
    const tkey = xarResolveTraitKeyRaw(al_str(trait), cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl);
    const tf = xarTraitFormOf(tkey, stbl);
    const isT15 = al_or(xarT15TraitP(tf), () => pairp(tail(patterns)));
    const want = stringDowncase(xarT15WitnessRaw(trait, patterns));
    const rec = xarT15ErlFindImplRec(xarTraitImplRecs(tkey, stbl), trait, want);
    const implF = ((rec === null) ? null : xarImplRecForm(rec));
    const imod = ((rec === null) ? cm : xarImplRecMod(rec));
    const entries = (
      (!(implF === null))
        ? xarT15ErlWitnessEntries(xarImplMembers(implF), tkey, imod, patterns, isT15, kw, stbl, null)
        : null
    );
    return ("#{" + stringJoin(entries, ", ") + "}");
  }
}

/** Render a `(__xar_t15_call meta method arg...)` call in Erlang via concrete impl or runtime witness map dispatch. */
export function xarT15ErlRenderCall(args: unknown, env: unknown, stbl: unknown, lvl: unknown): unknown {
  const meta = head(args);
  const method = head(tail(args));
  const cargs = tail(tail(args));
  const kw = xarErlEnvKw(env);
  const patterns = head(tail(meta));
  const dict_2 = nth(4n, meta);
  const [avals, u1] = xarErlExprList(cargs, env, stbl, null);
  if ((dict_2 === null)) {
    const target = xarErlResolveCallTarget(xarT15ErlImplFnRaw(method, patterns, kw, stbl), env, stbl);
    return [xarErlFmtDelim((target + "("), ")", avals, lvl, 100n), u1];
  } else {
    const lhit = (xarErlEnvRmap(env).get(al_str(dict_2)) ?? null);
    const dvar = ((!(lhit === null)) ? lhit : xarErlVarBase(al_str(dict_2)));
    const matom = xarErlAtomIdent(al_str(method), kw);
    return [xarErlFmtDelim(("(maps:get(" + matom + ", " + dvar + "))("), ")", avals, lvl, 100n), u1];
  }
}

/** Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Erlang, prepending runtime witness maps. */
export function xarT15ErlRenderGeneric(args: unknown, env: unknown, stbl: unknown, lvl: unknown): unknown {
  const fn = head(args);
  const dinfos = head(tail(args));
  const oargs = tail(tail(args));
  const wvals = xarMapList(
    dinfos,
    ((di) => {
      return xarT15ErlWitnessExpr(di, env, stbl);
    })
  );
  const target = xarErlResolveCallTarget(al_str(fn), env, stbl);
  const [avals, u1] = xarErlExprList(oargs, env, stbl, null);
  return [xarErlFmtDelim((target + "("), ")", xarAppendFast(wvals, avals), lvl, 100n), u1];
}

/** Validate that every field value type of an Alien record is `erlc`-safe inside a real Erlang `-type` attribute. */
export function xarT15ErlRecordSafeP(ty: unknown, env: unknown, stbl: unknown, tpset: unknown, safeSet: unknown): boolean {
  const info = xarT15RecordInfo(ty, env, stbl);
  if ((info === null)) {
    return null;
  } else {
    return xarAllP(
      head(info),
      ((f) => {
        return xarErlTypeSafeP(xarT15RecordFieldType(f), env, stbl, tpset, safeSet);
      })
    );
  }
}

/** Check whether a generic type parameter appears inside any field value type of an Alien record type. */
export function xarT15ErlRecordTvarUsedP(tp: unknown, ty: unknown): boolean {
  const info = xarT15RecordInfo(ty, null, null);
  if ((info === null)) {
    return null;
  } else {
    return xarT15ErlAnyFieldUsesP(tp, head(info));
  }
}

/** Tail-recursive check over record fields for type variable usage. */
// local
function xarT15ErlAnyFieldUsesP(tp: unknown, fs: unknown): boolean {
  if ((!pairp(fs))) {
    return null;
  } else if (al_truthy(xarErlTvarUsedP(tp, xarT15RecordFieldType(head(fs))))) {
    return true;
  } else {
    return xarT15ErlAnyFieldUsesP(tp, tail(fs));
  }
}

/** Render a Wave-T15 trait in C++20 as a primary class template declaration `template <typename ...> struct Trait;`. */
export function xarT15CppRenderTrait(f: unknown, env: unknown, stbl: unknown): string {
  const [traw, _tyvar] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const cname = xarCppTraitNameIn(traw, env, stbl, kw);
  const tps = xarMapList(
    xarT15TraitParams(f),
    ((p) => {
      return stringDowncase(al_str(p));
    })
  );
  const as = xarT15NatTraitAssocNames(f);
  const [tvars, _tpset] = xarCppDisambigTparams(tps, kw, env, stbl, [cname]);
  const acmt = (
    (as === null)
      ? ""
      : (" (associated types: " + stringJoin(
        xarMapList(
          as,
          ((a) => {
            return xarCppPascalIdent(al_str(a), kw);
          })
        ),
        ", "
      ) + ")")
  );
  return ("// Alien trait " + cname + xarCppFmtTparamsUse(tvars) + acmt + "\n" + xarCppFmtTparamsDecl(tvars, null) + "struct " + cname + ";\n\n");
}

/** Build C++20 `requires` terms for a single T15 trait constraint `(Trait arg1 ... argN)` using `std::declval`. */
// local
function xarT15CppT15ConstraintReq(c: unknown, tf: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const tname = xarCppTraitNameIn(al_str(head(c)), env, stbl, kw);
  const cargs = tail(c);
  const rargs = xarStripBlkCmtsList(xarCppRenderTypeList(cargs, kw, env, stbl, tpset, null), null);
  const spec = (tname + "<" + stringJoin(rargs, ", ") + ">");
  const tps = ((tf === null) ? null : xarT15TraitParams(tf));
  const as = xarT15NatTraitAssocNames(tf);
  const bs0 = xarT15NatZipSubst(tps, cargs, new Map());
  const bs = xarT15CppAddAssocSubst(as, cargs, bs0);
  const areqs = xarMapList(
    as,
    ((a) => {
      return ("typename " + spec + "::" + xarCppPascalIdent(al_str(a), kw) + ";");
    })
  );
  const mreqs = (
    (tf === null)
      ? null
      : xarMapList(
        xarTraitMethods(tf),
        ((m) => {
          return xarT15CppMethodReq(spec, m, bs, kw, env, stbl, tpset);
        })
      )
  );
  const all = xarAppendFast(areqs, mreqs);
  if ((all === null)) {
    return ("requires { sizeof(" + spec + ") > 0; }");
  } else {
    return ("requires { " + stringJoin(all, " ") + " }");
  }
}

/** Map bare assoc names `elem` -> `(Elem cargs...)` so trait method signatures inside `requires` resolve cleanly. */
// local
function xarT15CppAddAssocSubst(as: unknown, cargs: unknown, bs: unknown): unknown {
  if ((!pairp(as))) {
    return bs;
  } else {
    return xarT15CppAddAssocSubst(tail(as), cargs, mapPut(bs, stringDowncase(al_str(head(as))), cons(head(as), cargs)));
  }
}

/** Format one static method call check `Spec::m(std::declval<T1>(), ...);` for a C++20 `requires` expression. */
// local
function xarT15CppMethodReq(spec: string, m: unknown, bs: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const [mraw, params, _hr, _rt] = xarTraitMethodParts(m);
  const mnm = xarCppSanitizeIdent(mraw, kw);
  const dargs = xarMapList(
    params,
    ((p) => {
      const [_ps, hasTy, ty] = xarSplitTypedItem(p);
      const ct = (
        al_truthy(hasTy)
          ? xarStripBlkCmts(xarCppRenderTypeTp(xarT15NatSubstTy(ty, bs), kw, env, stbl, tpset))
          : "AlVal"
      );
      return ("std::declval<" + ct + ">()");
    })
  );
  return (spec + "::" + mnm + "(" + stringJoin(dargs, ", ") + ");");
}

/** Render one `:where` constraint (equality or trait) into a C++20 boolean requirement term. */
// local
function xarT15CppWhereTerm(c: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  if ((pairp(c) && al_eq(head(c), sym("=")) && pairp(tail(c)) && pairp(tail(tail(c))))) {
    return ("std::same_as<" + xarStripBlkCmts(xarCppRenderTypeTp(head(tail(c)), kw, env, stbl, tpset)) + ", " + xarStripBlkCmts(xarCppRenderTypeTp(nth(2n, c), kw, env, stbl, tpset)) + ">");
  } else if (pairp(c)) {
    const tf = xarT15NatTraitForm(head(c), env, stbl);
    if ((al_truthy(xarT15TraitP(tf)) || pairp(tail(tail(c))))) {
      return xarT15CppT15ConstraintReq(c, tf, kw, env, stbl, tpset);
    } else {
      return (xarCppTraitNameIn(al_str(head(c)), env, stbl, kw) + "<" + xarStripBlkCmts(xarCppRenderTypeTp(head(tail(c)), kw, env, stbl, tpset)) + ">");
    }
  } else {
    return "true";
  }
}

/** Format a C++20 template header with `:where` and shorthand constraints, identical for both prototype and definition. */
export function xarT15CppTparamsDecl(hdr: unknown, tvars: unknown, bounds: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown): string {
  const cs = xarT15Where(hdr);
  const bterms = (
    al_truthy(xarAnyBoundsP(bounds))
      ? xarCppRequiresTerms(tvars, bounds, env, stbl, kw, null)
      : null
  );
  const wterms = xarMapList(
    cs,
    ((c) => {
      return xarT15CppWhereTerm(c, kw, env, stbl, tpset);
    })
  );
  const allTerms = xarAppendFast(bterms, wterms);
  const tdecl = xarCppFmtTparamsDecl(tvars, null);
  if ((allTerms === null)) {
    return tdecl;
  } else {
    return (tdecl + "requires (" + stringJoin(allTerms, " && ") + ")\n");
  }
}

/** Compute shared C++20 specialization header pieces for a T15 impl declaration and its out-of-line method definitions. */
// local
function xarT15CppImplParts(f: unknown, env: unknown, stbl: unknown): unknown {
  const kw = xarEnvKw(env);
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  const trait = xarT15ImplTrait(f);
  const patterns = xarT15ImplTypes(f);
  const tkey = xarResolveTraitKeyEnv(al_str(trait), env, stbl);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const nsWrap = (((cm === null) && (!(tmod === null))) ? xarCppFmtModPath(tmod, kw) : null);
  const tname = (
    (!(nsWrap === null))
      ? xarPascalIdent(al_map_get_or(stbl, ("__trait_pascal_" + tkey), xarTraitKeyBase(tkey, stbl)), kw)
      : xarCppTraitNameIn(al_str(trait), env, stbl, kw)
  );
  const ivars = xarT15NatImplConsVars(f);
  const icons = xarT15NatImplConsWhere(f);
  const [tvars, tpset] = xarCppDisambigTparams(ivars, kw, env, stbl, [tname]);
  const stblIp = xarStblWithTpset(stbl, tpset);
  const rterms = (
    (icons === null)
      ? null
      : xarMapList(
        icons,
        ((c) => {
          return xarT15CppWhereTerm(c, kw, env, stblIp, tpset);
        })
      )
  );
  const tplHdr = ((tvars === null) ? "template <>\n" : ((rterms === null) ? xarCppFmtTparamsDecl(tvars, null) : (xarCppFmtTparamsDecl(tvars, null) + "requires (" + stringJoin(rterms, " && ") + ")\n")));
  const ptys = xarStripBlkCmtsList(xarCppRenderTypeList(patterns, kw, env, stblIp, tpset, null), null);
  const specTy = (tname + "<" + stringJoin(ptys, ", ") + ">");
  return [tplHdr, specTy, tvars, tpset, stblIp, nsWrap];
}

/** Format one `[[nodiscard]] static Ret method(Params...);` prototype inside a C++20 T15 specialization struct. */
// local
function xarT15CppImplMemberProto(d: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const kw = xarEnvKw(env);
  const mnm = xarCppSanitizeIdent(xarImplMemberName(d), kw);
  const params = head(tail(tail(d)));
  const rest = tail(tail(tail(d)));
  const modCtx = xarEnvToModCtx(env);
  const [hasRet, rawRet, _hc, _cs, _rq, _en, _dc, body] = xarSplitDefunPartsEv(rest, null);
  const [retTyExpr, _hrp, _rpred] = (al_truthy(hasRet) ? xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx) : [null, null, null]);
  const [pnames, ptypes, hasRest, _pr, _up, env1] = xarCppBindParams(params, null, env, stbl);
  const inferredMv = (al_truthy(hasRet) ? 0n : xarCppBodyValuesArity(body));
  const retAnn = (al_truthy(hasRet) ? xarCppRenderRetTypeTp(retTyExpr, kw, env1, stbl, tpset) : ((inferredMv >= 2n) ? xarCppTupleAlvalLoop(inferredMv, null) : "AlVal"));
  const pstr = xarCppFmtParams(pnames, ptypes, hasRest, null);
  return ("  [[nodiscard]] static " + retAnn + " " + mnm + "(" + pstr + ");\n");
}

/** Emit the C++20 specialization struct declaration (with `using Assoc = ...;` and static method prototypes) before `fn-fwds`. */
export function xarT15CppImplDecl(f: unknown, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const [tplHdr, specTy, _tvars, tpset, stblIp, nsWrap] = xarT15CppImplParts(f, env, stbl);
  const usings = bytesConcat(
    xarMapList(
      xarT15Assocs(f),
      ((a) => {
        return ("  using " + xarCppPascalIdent(al_str(head(tail(a))), kw) + " = " + xarCppRenderTypeTp(nth(2n, a), kw, env, stblIp, tpset) + ";\n");
      })
    )
  );
  const protos = bytesConcat(
    xarMapList(
      xarImplMembers(f),
      ((d) => {
        return xarT15CppImplMemberProto(d, env, stblIp, tpset);
      })
    )
  );
  const blk = (tplHdr + "struct " + specTy + " {\n" + usings + protos + "};\n\n");
  if ((nsWrap === null)) {
    return blk;
  } else {
    return ("namespace " + nsWrap + " {\n\n" + blk + "}  // namespace " + nsWrap + "\n\n");
  }
}

/** Emit C++20 T15 specialization struct declarations for every T15 impl in a scope before function forward decls. */
export function xarT15CppCollectImplDecls(forms: unknown, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!pairp(forms))) {
    return bytesConcat(reverse(acc));
  } else {
    const f = head(forms);
    return xarT15CppCollectImplDecls(tail(forms), env, stbl, (
      (al_truthy(xarImplFormP(f)) && al_truthy(xarT15ImplP(f, env, stbl)))
        ? cons(xarT15CppImplDecl(f, env, stbl), acc)
        : acc
    ));
  }
}

/** Render one out-of-line static member definition `Spec::method(...) { ... }` for a C++20 T15 impl. */
// local
function xarT15CppImplMemberDef(d: unknown, tplHdr: string, specTy: string, isParam: boolean, env0: unknown, stbl: unknown, tpset: unknown): string {
  const kw = xarEnvKw(env0);
  const mnm = xarCppSanitizeIdent(xarImplMemberName(d), kw);
  const params = head(tail(tail(d)));
  const rest = tail(tail(tail(d)));
  const modCtx = xarEnvToModCtx(env0);
  const [hasRet, rawRet, _hc, _cs, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, null);
  const [retTyExpr, hasRpred, rpred] = (al_truthy(hasRet) ? xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx) : [null, null, null]);
  const [pnames, ptypes, hasRest, paramReqs, _uniq, env1] = xarCppBindParams(params, null, env0, stbl);
  const reqs = xarAppendFast(paramReqs, reqs0);
  const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
  const wantPs = ((params === null) ? null : xarCppParamRawSet(params, null, new Map()));
  const [muts0, used0] = xarCppCollectMutsAndUsed(body, wantPs, new Map(), new Map());
  const muts = ((al_len(mapKeys(muts0)) === 0n) ? null : muts0);
  const stblIn = mapPut(mapPut(xarCppStblInFn(stbl), "__cpp_muts", muts), "__cpp_cur_ret_ty", null);
  const stblFn0 = xarCppRecordParamTypes(pnames, ptypes, stblIn);
  const stblFn = xarCppRecordParamLists(pnames, params, null, env1, stblFn0);
  const inferredMv = (al_truthy(hasRet) ? 0n : xarCppBodyValuesArity(body));
  const multiRet = al_or(
    (al_truthy(hasRet) ? xarCppMultiRetTyP(retTyExpr) : null),
    () => al_bool((inferredMv >= 2n))
  );
  const retAnn = (al_truthy(hasRet) ? xarCppRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset) : ((inferredMv >= 2n) ? xarCppTupleAlvalLoop(inferredMv, null) : "AlVal"));
  const retMode = ((al_equal(retAnn, "AlVal") || (al_len(retAnn) === 0n)) ? "ret" : "ret-typed");
  const stblBody = (
    al_equal(retMode, "ret-typed")
      ? mapPut(stblFn, "__cpp_cur_ret_ty", retAnn)
      : mapPut(stblFn, "__cpp_cur_ret_ty", null)
  );
  const used1 = (((wantPs === null) || (reqs === null)) ? used0 : xarCppCollectFormRefsIn(reqs, wantPs, used0));
  const used2 = (((wantPs === null) || (ens === null)) ? used1 : xarCppCollectFormRefsIn(ens, wantPs, used1));
  const usedSyms = (((wantPs === null) || (decs === null)) ? used2 : xarCppCollectFormRefsIn(decs, wantPs, used2));
  const decS = xarCppRenderContractComments(decs, "decreases", env1, stblFn, null);
  const reqS = xarCppRenderContractAsserts(reqs, "requires", env1, stblFn, null);
  const pstr = xarCppFmtParamsDef(pnames, ptypes, params, hasRest, usedSyms, null);
  const bstr = xarCppRenderStmts(body, retMode, 1n, env1, stblBody, multiRet, null);
  const hdrPfx = (al_truthy(isParam) ? tplHdr : "");
  return (hdrPfx + "[[nodiscard]] inline " + retAnn + " " + specTy + "::" + mnm + "(" + pstr + ") {\n" + decS + reqS + ((ens === null) ? "" : xarCppRenderContractComments(ens, "ensures", env1, stblFn, null)) + bstr + "}\n\n");
}

/** Render the Pass-2 out-of-line static method definitions for a C++20 Wave-T15 impl specialization. */
export function xarT15CppRenderImpl(f: unknown, env: unknown, stbl: unknown): string {
  const [tplHdr, specTy, tvars, tpset, stblIp, nsWrap] = xarT15CppImplParts(f, env, stbl);
  const isParam = al_bool((!(tvars === null)));
  const defs = bytesConcat(
    xarMapList(
      xarImplMembers(f),
      ((d) => {
        return xarT15CppImplMemberDef(d, tplHdr, specTy, isParam, env, stblIp, tpset);
      })
    )
  );
  if ((nsWrap === null)) {
    return defs;
  } else {
    return ("namespace " + nsWrap + " {\n\n" + defs + "}  // namespace " + nsWrap + "\n\n");
  }
}

/** Render a C++20 call argument list against expected raw Alien types when known. */
// local
function xarT15CppRenderTypedArgs(args: unknown, ftys: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    const ft = (pairp(ftys) ? head(ftys) : null);
    const rty = ((ft === null) ? null : xarCppRenderType(ft, xarEnvKw(env), env, stbl));
    const s = (
      (stringp(rty) && (al_len(rty) > 0n))
        ? xarCppRenderTypedExpr(head(args), rty, env, stbl)
        : xarCppRenderExpr(head(args), env, stbl)
    );
    return xarT15CppRenderTypedArgs(tail(args), (pairp(ftys) ? tail(ftys) : null), env, stbl, cons(s, acc));
  }
}

/** Render a `(__xar_t15_call meta method arg...)` call in C++20 as `Trait<T1, ...>::method(args...)`. */
export function xarT15CppRenderCall(args: unknown, env: unknown, stbl: unknown): string {
  const meta = head(args);
  const method = head(tail(args));
  const cargs = tail(tail(args));
  const kw = xarEnvKw(env);
  const trait = head(meta);
  const tuple_2 = nth(2n, meta);
  const tname = xarCppTraitNameIn(al_str(trait), env, stbl, kw);
  const ttys = xarStripBlkCmtsList(xarCppRenderTypeList(tuple_2, kw, env, stbl, null, null), null);
  const raw = xarKeyBase(al_str(method));
  const mname = xarCppSanitizeIdent(raw, kw);
  const ftys = xarT15NatMethodFormalTys(trait, tuple_2, raw, env, stbl);
  const vals = xarT15CppRenderTypedArgs(cargs, ftys, env, stbl, null);
  return (tname + "<" + stringJoin(ttys, ", ") + ">::" + mname + "(" + stringJoin(vals, ", ") + ")");
}

/** Match a declared return type AST against a rendered C++20 type string to bind template type variables. */
// local
function xarT15CppMatchRetTy(pat: unknown, actual: string, vset: unknown, bs: unknown): unknown {
  const ac = xarStripBlkCmts(actual);
  if ((symbolp(pat) && vset.has(stringDowncase(al_str(pat))))) {
    return mapPut(bs, stringDowncase(al_str(pat)), ac);
  } else if ((pairp(pat) && symbolp(head(pat)))) {
    const hn = stringDowncase(al_str(head(pat)));
    const lb = stringFind(ac, "<", 0n);
    if (((lb > 0n) && (al_at(ac, al_wrap((al_len(ac) - 1n))) === 62n))) {
      return xarT15CppMatchRetList(tail(pat), xarCppSplitTargs(al_sub(ac, lb, al_len(ac))), vset, bs);
    } else {
      return bs;
    }
  } else {
    return bs;
  }
}

/** Pairwise match of return-type AST arguments against split C++20 template argument strings. */
// local
function xarT15CppMatchRetList(ps: unknown, as: unknown, vset: unknown, bs: unknown): unknown {
  if ((pairp(ps) && pairp(as))) {
    return xarT15CppMatchRetList(tail(ps), tail(as), vset, xarT15CppMatchRetTy(head(ps), head(as), vset, bs));
  } else {
    return bs;
  }
}

/** Deduce explicit `<T1, T2>` template arguments for a C++20 call to a `:where` generic with return-only type params. */
export function xarT15CppGenericTargs(hn: string, rtyRes: string, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!stringp(rtyRes)) || (al_len(rtyRes) === 0n))) {
    return null;
  } else {
    const rmap = (stbl.get("__cpp_fn_t15_ret") ?? null);
    const cm = ((env === null) ? null : xarEnvCurmod(env));
    const low = stringDowncase(hn);
    const entry = (
      (rmap === null)
        ? null
        : al_or(
          ((cm === null) ? null : (rmap.get((cm + "/" + low)) ?? null)),
          () => (rmap.get(low) ?? null)
        )
    );
    if ((entry === null)) {
      return null;
    } else {
      const vtps = al_at(entry, 0n);
      const retAst = al_at(entry, 1n);
      const vset = xarTparamStrsToSet(vtps, new Map());
      const bs = xarT15CppMatchRetTy(retAst, rtyRes, vset, new Map());
      const resolved = xarMapList(
        vtps,
        ((v) => {
          return (bs.get(v) ?? null);
        })
      );
      if (al_truthy(xarAllP(
        resolved,
        ((x) => {
          return (stringp(x) && al_bool((al_len(x) > 0n)));
        })
      ))) {
        return ("<" + stringJoin(resolved, ", ") + ">");
      } else {
        return null;
      }
    }
  }
}

/**
 * ---- Shared Swift/Kotlin Wave-T15 Helpers ----
 * Locate the last `.` byte in a qualified target type name, or `-1` when unqualified.
 */
// local
function xarT15SkLastDot(s: string, i: bigint, n: bigint, best: bigint): bigint {
  if ((i >= n)) {
    return best;
  } else {
    return xarT15SkLastDot(s, al_wrap((i + 1n)), n, ((al_at(s, i) === 46n) ? i : best));
  }
}

/** Split a possibly module-qualified target type name into `(values "Mod." "Bare")` or `(values "" "Bare")`. */
// local
function xarT15SkSplitQual(s: string): unknown {
  const n = al_len(s);
  const d = xarT15SkLastDot(s, 0n, n, -1n);
  if ((d < 0n)) {
    return ["", s];
  } else {
    return [al_sub(s, 0n, al_wrap((d + 1n))), al_sub(s, al_wrap((d + 1n)), n)];
  }
}

/** Join leading witness parameter declarations with an optional rendered user parameter string. */
export function xarT15SkJoinParams(wparams: unknown, ustr: string): string {
  if ((wparams === null)) {
    return ustr;
  } else if ((al_len(ustr) === 0n)) {
    return stringJoin(wparams, ", ");
  } else {
    return (stringJoin(wparams, ", ") + ", " + ustr);
  }
}

/** Trim one trailing blank line from a rendered method block inside a witness `enum`/`struct`/`object`/`class`. */
// local
function xarT15SkTrimTrailNl(s: string): string {
  const n = al_len(s);
  if (((n >= 2n) && (al_at(s, al_wrap((n - 1n))) === 10n) && (al_at(s, al_wrap((n - 2n))) === 10n))) {
    return al_sub(s, 0n, al_wrap((n - 1n)));
  } else {
    return s;
  }
}

/** Count non-equality trait constraints in a `:where` tail to size witness names cleanly. */
// local
function xarT15SkCountWhereTraits(cs: unknown, acc: bigint): bigint {
  if ((!pairp(cs))) {
    return acc;
  } else if (al_eq(caar(cs), sym("="))) {
    return xarT15SkCountWhereTraits(tail(cs), acc);
  } else {
    return xarT15SkCountWhereTraits(tail(cs), al_wrap((acc + 1n)));
  }
}

/** Collect lowercased raw parameter names of a function so witness value params never shadow them. */
// local
function xarT15SkRawParamSet(params: unknown, acc: unknown): ReadonlyMap<unknown, unknown> {
  if ((!pairp(params))) {
    return acc;
  } else if ((symbolp(head(params)) && al_equal(stringDowncase(al_str(head(params))), "&rest"))) {
    return xarT15SkRawParamSet(tail(params), acc);
  } else {
    const [psym, _ht, _ty, _hp, _pr] = xarSplitTypedParam(head(params));
    return xarT15SkRawParamSet(tail(params), (symbolp(psym) ? mapPut(acc, stringDowncase(al_str(psym)), true) : acc));
  }
}

/** Pick the first numbered candidate `<base><k>` absent from `taken`. */
// local
function xarT15SkFreshNum(base: string, k: bigint, taken: unknown): string {
  const cand = (base + al_str(k));
  if (taken.has(cand)) {
    return xarT15SkFreshNum(base, al_wrap((k + 1n)), taken);
  } else {
    return cand;
  }
}

/** Allocate a fresh witness type or value identifier (`base` when sole constraint, else `<base><wi>`). */
// local
function xarT15SkFreshW(base: string, wi: bigint, nw: bigint, taken: unknown): string {
  if (((nw === 1n) && (!taken.has(base)))) {
    return base;
  } else {
    return xarT15SkFreshNum(base, wi, taken);
  }
}

/** Compare two raw Alien type ASTs structurally with case-insensitive symbol matching. */
// local
function xarT15SkTyEqP(a: unknown, b: unknown): boolean {
  if ((symbolp(a) && symbolp(b))) {
    return al_equal(stringDowncase(al_str(a)), stringDowncase(al_str(b)));
  } else if ((pairp(a) && pairp(b))) {
    return (al_truthy(xarT15SkTyEqP(head(a), head(b))) ? xarT15SkTyEqP(tail(a), tail(b)) : null);
  } else {
    return al_equal(a, b);
  }
}

/** Collect `(= proj target)` equality pairs from a `:where` constraint list. */
// local
function xarT15SkCollectEqs(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else if ((pairp(head(cs)) && al_eq(caar(cs), sym("=")) && pairp(cdar(cs)) && pairp(tail(tail(head(cs)))))) {
    return xarT15SkCollectEqs(tail(cs), cons(cons(head(tail(head(cs))), nth(2n, head(cs))), acc));
  } else {
    return xarT15SkCollectEqs(tail(cs), acc);
  }
}

/** Look up an equality constraint binding for projection AST `ty`, or return `nil`. */
// local
function xarT15SkFindEq(ty: unknown, eqs: unknown): unknown {
  if ((!pairp(eqs))) {
    return null;
  } else if (al_truthy(xarT15SkTyEqP(ty, caar(eqs)))) {
    return cdar(eqs);
  } else {
    return xarT15SkFindEq(ty, tail(eqs));
  }
}

/** Merge an enclosing `stbl` type-parameter map with a declaration's own map (inner wins). */
export function xarT15SkMergeTpset(outer: unknown, inner: unknown): unknown {
  if ((outer === null)) {
    return inner;
  } else if ((inner === null)) {
    return outer;
  } else {
    return xarMergeMap(outer, inner);
  }
}

/** Record a `let`/`let*` binding's declared or inferred raw Alien type in `stbl["__cur_var_tys"]`. */
export function xarT15SkBindVarTy(stbl: unknown, sym_2: unknown, hasTy: unknown, ty: unknown, rhs: unknown): unknown {
  if (((stbl === null) || (!symbolp(sym_2)) || al_equal(al_str(sym_2), "_"))) {
    return stbl;
  } else {
    const ity = (al_truthy(hasTy) ? ty : xarT15Infer(rhs, stbl));
    const vt = al_map_get_or(stbl, "__cur_var_tys", new Map());
    return mapPut(stbl, "__cur_var_tys", mapPut(vt, stringDowncase(al_str(sym_2)), ity));
  }
}

/** Resolve the canonical record field entry for `(get m ':k)` / `(get-or m ':k d)`, expanding aliases. */
export function xarT15SkRecordFieldFor(mExpr: unknown, kExpr: unknown, env: unknown, stbl: unknown): unknown {
  if ((!(pairp(kExpr) &&
    al_eq(head(kExpr), sym("quote")) &&
    pairp(tail(kExpr)) &&
    symbolp(head(tail(kExpr))) &&
    al_truthy(stringEqAt(al_str(head(tail(kExpr))), 0n, ":"))))) {
    return null;
  } else {
    const mty0 = xarT15Infer(mExpr, stbl);
    const mty = ((al_truthy(stbl) && symbolp(mty0)) ? xarExpandTyAlias(mty0, env, stbl, 8n) : mty0);
    const rinfo = ((mty === null) ? null : xarT15RecordInfo(mty, env, stbl));
    if ((rinfo === null)) {
      return null;
    } else {
      return xarT15RecordField(rinfo, head(tail(kExpr)));
    }
  }
}

/** Format a single-line comment describing a T15 trait's `:super` constraints, or `""` when none exist. */
// local
function xarT15SkSupersCmt(supers: unknown, pad: string): string {
  if ((supers === null)) {
    return "";
  } else {
    const items = xarMapList(
      supers,
      ((s) => {
        return (al_str(head(s)) + "(" + stringJoin(
          xarMapList(
            tail(s),
            ((x) => {
              return al_str(x);
            })
          ),
          ", "
        ) + ")");
      })
    );
    return (pad + "// supertraits: " + xarSanitizeComment(stringJoin(items, ", "), null) + "\n");
  }
}

/** Find an impl's `(:type Name T)` entry matching lowercased associated type name `alow`. */
// local
function xarT15SkFindAssocEntry(alow: string, entries: unknown): unknown {
  if ((!pairp(entries))) {
    return null;
  } else if (al_equal(stringDowncase(al_str(head(tail(head(entries))))), alow)) {
    return head(entries);
  } else {
    return xarT15SkFindAssocEntry(alow, tail(entries));
  }
}

/** Order an impl's associated type bindings to match its trait's declaration order. */
// local
function xarT15SkOrderedAssocs(tf: unknown, implAssocs: unknown): unknown {
  const decls = ((tf === null) ? null : xarT15Assocs(tf));
  if ((decls === null)) {
    return implAssocs;
  } else {
    return xarT15SkOrderAssocsLoop(decls, implAssocs, null);
  }
}

/** Tail-recursive alignment loop for `xar-t15-sk-ordered-assocs`. */
// local
function xarT15SkOrderAssocsLoop(decls: unknown, implAssocs: unknown, acc: unknown): unknown {
  if ((!pairp(decls))) {
    return reverse(acc);
  } else {
    const hit = xarT15SkFindAssocEntry(stringDowncase(al_str(head(tail(head(decls))))), implAssocs);
    return xarT15SkOrderAssocsLoop(tail(decls), implAssocs, ((hit === null) ? acc : cons(hit, acc)));
  }
}

/** Seed a set map from a list of string keys. */
// local
function xarT15SkStrSet(xs: unknown, acc: unknown): ReadonlyMap<unknown, unknown> {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xarT15SkStrSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** Extract a module qualifier prefix from a method symbol like `m/convert` when the trait name lacked one. */
// local
function xarT15SkMethodModPfx(method: unknown, lang: string, env: unknown, kw: unknown): string {
  if ((!symbolp(method))) {
    return "";
  } else {
    const ms = al_str(method);
    const sl = xarLastSlashLoop(ms, 0n, al_len(ms), -1n);
    if ((sl <= 0n)) {
      return "";
    } else {
      const mlow = stringDowncase(al_sub(ms, 0n, sl));
      const cm = xarEnvCurmod(env);
      if (((!(cm === null)) && al_equal(cm, mlow))) {
        return "";
      } else {
        return ((al_equal(lang, "swift") ? xarSwModNs(mlow, kw) : xarKtModNs(mlow, kw)) + ".");
      }
    }
  }
}

/** Extract the base symbol name from a raw `impl` constraint entry (`a` or `(a Show ...)`). */
// local
function xarT15SkConsSym(c: unknown): unknown {
  if (pairp(c)) {
    return head(c);
  } else {
    return c;
  }
}

/** Format a `// requires: ...` note for parameterized impl shorthand bounds, or `""` when unconstrained. */
// local
function xarT15SkRequiresCmt(consList: unknown, tpset: unknown, pad: string): string {
  const parts = xarT15SkReqParts(consList, tpset, null);
  if ((parts === null)) {
    return "";
  } else {
    return (pad + "// requires: " + xarSanitizeComment(stringJoin(parts, ", "), null) + "\n");
  }
}

/** Collect `A: Show` constraint strings from a parameterized impl's constraint list. */
// local
function xarT15SkReqParts(cs: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    if ((pairp(c) && pairp(tail(c)))) {
      const tv = al_map_get_or(tpset, stringDowncase(al_str(head(c))), al_str(head(c)));
      const bs = stringJoin(
        xarMapList(
          tail(c),
          ((b) => {
            return al_str(b);
          })
        ),
        " & "
      );
      return xarT15SkReqParts(tail(cs), tpset, cons((tv + ": " + bs), acc));
    } else {
      return xarT15SkReqParts(tail(cs), tpset, acc);
    }
  }
}

/**
 * ---- Swift Wave-T15 Support ----
 * Render a typed Swift record field read (`(c[":host"] as! String)` or `(c[":timeout"] as? Int64)`), or `nil`.
 */
export function xarT15SwRecordGet(mExpr: unknown, kExpr: unknown, env: unknown, stbl: unknown): unknown {
  const fld = xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl);
  if ((fld === null)) {
    return null;
  } else {
    const opt = xarT15RecordOptionalP(fld);
    const fty = xarT15RecordFieldType(fld);
    const isOptTy = xarTyOptP(fty);
    const bty = (al_truthy(isOptTy) ? head(tail(fty)) : fty);
    const rty = xarStripBlkCmts(xarSwRenderTypeTp(bty, xarEnvKw(env), env, stbl, null));
    const recv = xarSwWrapRecv(xarSwRenderExpr(mExpr, env, stbl));
    const ks = xarSwRenderExpr(kExpr, env, stbl);
    const base = (recv + "[" + ks + "]");
    if ((al_equal(rty, "Any") || al_equal(rty, "Any?"))) {
      return base;
    } else if ((al_truthy(opt) || al_truthy(isOptTy))) {
      return ("(" + base + " as? " + rty + ")");
    } else {
      return ("(" + base + " as! " + rty + ")");
    }
  }
}

/** Render a typed Swift record `get-or` read preserving presence semantics for optional nullable fields, or `nil`. */
export function xarT15SwRecordGetOr(mExpr: unknown, kExpr: unknown, dExpr: unknown, env: unknown, stbl: unknown): unknown {
  const fld = xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl);
  if ((fld === null)) {
    return null;
  } else {
    const fty = xarT15RecordFieldType(fld);
    const isOptTy = xarTyOptP(fty);
    const bty = (al_truthy(isOptTy) ? head(tail(fty)) : fty);
    const rty = xarStripBlkCmts(xarSwRenderTypeTp(bty, xarEnvKw(env), env, stbl, null));
    const recv = xarSwWrapRecv(xarSwRenderExpr(mExpr, env, stbl));
    const ks = xarSwRenderExpr(kExpr, env, stbl);
    const ds = xarSwRenderExpr(dExpr, env, stbl);
    if ((al_equal(rty, "Any") || al_equal(rty, "Any?"))) {
      return null;
    } else if (al_truthy(isOptTy)) {
      return ("(" + recv + ".index(forKey: " + ks + ") != nil ? (" + recv + "[" + ks + "] as? " + rty + ") : " + ds + ")");
    } else {
      return ("(" + recv + "[" + ks + "] as? " + rty + " ?? " + ds + ")");
    }
  }
}

/** Build the Swift witness type name (`Convert_i64_str` concrete, `ConvertPairStr` parameterized) with optional module prefix. */
// local
function xarT15SwWitnessName(trait: unknown, patterns: unknown, isParam: boolean, declP: boolean, method: unknown, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const bareTr = stringToSymbol(xarKeyBase(al_str(trait)));
  const tqual = xarSwLookupPascal(al_str(trait), env, stbl, kw);
  const raw = xarT15WitnessRaw(bareTr, patterns);
  const [mpfx0, bare] = xarT15SkSplitQual(tqual);
  const mpfx = (al_truthy(declP) ? "" : ((al_len(mpfx0) > 0n) ? mpfx0 : xarT15SkMethodModPfx(method, "swift", env, kw)));
  if (al_truthy(isParam)) {
    return (mpfx + xarSwPascalIdent(raw, kw));
  } else {
    const plen = al_len(xarLabelIdent(al_str(bareTr)));
    const suf = ((plen < al_len(raw)) ? al_sub(raw, plen, al_len(raw)) : "");
    return (mpfx + bare + suf);
  }
}

/** Render a Swift concrete or generic witness type expression (`Convert_i64_str` or `ConvertPairStr<Int64, String>`). */
// local
function xarT15SwWitnessType(trait: unknown, patterns: unknown, implTypes: unknown, method: unknown, env: unknown, stbl: unknown): string {
  const base = xarT15SwWitnessName(trait, patterns, pairp(implTypes), null, method, env, stbl);
  if (pairp(implTypes)) {
    const targs = xarSwRenderTypeList(implTypes, xarEnvKw(env), env, stbl, null, null);
    return (base + "<" + stringJoin(targs, ", ") + ">");
  } else {
    return base;
  }
}

/** Match a projection's owning trait and arguments against active Swift witness constraints in `stbl`. */
// local
function xarT15SwMatchWitness(wlist: unknown, owner: string, projArgs: unknown, exactOnly: unknown): unknown {
  if ((!pairp(wlist))) {
    return null;
  } else {
    const w = head(wlist);
    const wkey = al_at(w, 1n);
    const sameTr = (al_equal(wkey, owner) || al_equal(xarKeyBase(wkey), xarKeyBase(owner)));
    if ((al_truthy(sameTr) &&
      ((!al_truthy(exactOnly)) || al_truthy(xarT15SkTyEqP(al_at(w, 2n), projArgs))))) {
      return al_at(w, 0n);
    } else {
      return xarT15SwMatchWitness(tail(wlist), owner, projArgs, exactOnly);
    }
  }
}

/** Render a Wave-T15 associated type projection in Swift (`Elem` inside its protocol, `W.Elem` in generic scope). */
export function xarT15SwRenderProjection(ty: unknown, kw: unknown, env: unknown, stbl: unknown, effTp: unknown): string {
  const alow = xarKeyBase(stringDowncase(al_str(head(ty))));
  const apas = xarSwPascalIdent(xarKeyBase(al_str(head(ty))), kw);
  if (((!(effTp === null)) && effTp.has(alow))) {
    return (effTp.get(alow) ?? null);
  } else {
    const owner = xarT15ProjectionTrait(ty, stbl);
    const okey = ((owner === null) ? "" : stringDowncase(al_str(owner)));
    const wlist = ((stbl === null) ? null : (stbl.get("__sw_t15_wlist") ?? null));
    const hit = al_or(
      xarT15SwMatchWitness(wlist, okey, tail(ty), true),
      () => xarT15SwMatchWitness(wlist, okey, tail(ty), null)
    );
    if ((!(hit === null))) {
      return (hit + "." + apas);
    } else {
      return xarT15ProjectionParam(ty);
    }
  }
}

/** Emit `associatedtype` lines for a Swift T15 protocol's own type parameters. */
// local
function xarT15SwTpAssocLines(tvars: unknown, lvl: bigint, acc: unknown): string {
  if ((!pairp(tvars))) {
    return bytesConcat(reverse(acc));
  } else {
    return xarT15SwTpAssocLines(tail(tvars), lvl, cons((xarSwIndent(lvl) + "associatedtype " + head(tvars) + "\n"), acc));
  }
}

/** Emit `associatedtype` lines (with optional protocol bounds) for a trait's `(:type ...)` entries. */
// local
function xarT15SwAssocLines(assocs: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((!pairp(assocs))) {
    return bytesConcat(reverse(acc));
  } else {
    const a = head(assocs);
    const aname = xarSwPascalIdent(al_str(head(tail(a))), kw);
    const bs = xarMapList(
      tail(tail(a)),
      ((b) => {
        return xarSwLookupPascal(al_str(b), env, stbl, kw);
      })
    );
    const bsuf = ((bs === null) ? "" : (": " + stringJoin(bs, " & ")));
    return xarT15SwAssocLines(tail(assocs), lvl, env, stbl, kw, cons((xarSwIndent(lvl) + "associatedtype " + aname + bsuf + "\n"), acc));
  }
}

/** Register a trait's associated type names in `tpset` so bare `Elem` resolves inside protocol method signatures. */
// local
function xarT15SwBindAssocsTp(assocs: unknown, kw: unknown, tpset: unknown): ReadonlyMap<unknown, unknown> {
  if ((!pairp(assocs))) {
    return tpset;
  } else {
    const nm = al_str(head(tail(head(assocs))));
    const apas = xarSwPascalIdent(nm, kw);
    return xarT15SwBindAssocsTp(tail(assocs), kw, mapPut(tpset, stringDowncase(nm), apas));
  }
}

/** Render `static func` requirement lines for a Swift T15 witness protocol. */
// local
function xarT15SwTraitMethods(ms: unknown, lvl: bigint, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    const [pn, pt, _hr, _pr, _uq, _e2] = xarSwBindParams(params, null, env, stbl);
    const rty = (al_truthy(hasRet) ? xarSwRenderTypeTp(ret, kw, env, stbl, tpset) : "Any");
    return xarT15SwTraitMethods(tail(ms), lvl, env, stbl, kw, tpset, cons(
      (xarSwIndent(lvl) + "static func " + xarSwSanitizeIdent(mraw, kw) + "(" + xarSwFmtFnParams(pn, pt, null, null) + ") -> " + rty + "\n"),
      acc
    ));
  }
}

/** Render a multi-parameter or associated-type `(trait ...)` as a Swift witness `protocol`. */
export function xarT15SwRenderTrait(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [traw, _tv] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const pad = xarSwIndent(lvl);
  const tname = xarSwLookupPascal(traw, env, stbl, kw);
  const tps = xarTparamStrs(xarT15TraitParams(f), null);
  const assocs = xarT15Assocs(f);
  const scmt = xarT15SkSupersCmt(xarTraitSupers(f), pad);
  const [tvars, tpset0] = xarDisambigTparams(tps, kw, true);
  const tpset = xarT15SwBindAssocsTp(assocs, kw, ((tpset0 === null) ? new Map() : tpset0));
  const stblTp = xarStblWithTpset(stbl, tpset);
  const blvl = al_wrap((lvl + 1n));
  return (scmt + pad + "protocol " + tname + " {\n" + xarT15SwTpAssocLines(tvars, blvl, null) + xarT15SwAssocLines(assocs, blvl, env, stbl, kw, null) + xarT15SwTraitMethods(xarTraitMethods(f), blvl, env, stblTp, kw, tpset, null) + pad + "}\n\n");
}

/** Keep only non-T15 protocol bounds for Swift generic witness struct constraints (`A: Show`). */
// local
function xarT15SwFilterProtoBounds(bs: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return reverse(acc);
  } else {
    const braw = al_str(head(bs));
    const tf = xarTraitFormOf(xarResolveTraitKeyEnv(braw, env, stbl), stbl);
    return xarT15SwFilterProtoBounds(tail(bs), env, stbl, kw, (
      ((!(tf === null)) && al_truthy(xarT15TraitP(tf)))
        ? acc
        : cons(xarSwLookupPascal(braw, env, stbl, kw), acc)
    ));
  }
}

/** Build disambiguated Swift generic parameter declarations for a parameterized witness `struct`. */
// local
function xarT15SwImplTparamsLoop(cs: unknown, taken: unknown, kw: unknown, env: unknown, stbl: unknown, accD: unknown, accTp: unknown): unknown {
  if ((!pairp(cs))) {
    return [reverse(accD), accTp];
  } else {
    const c = head(cs);
    const low = stringDowncase(al_str(xarT15SkConsSym(c)));
    const base = xarSwPascalIdent(low, kw);
    const tv = (taken.has(base) ? xarTparamFresh(base, 2n, taken) : base);
    const bs = ((pairp(c) && pairp(tail(c))) ? xarT15SwFilterProtoBounds(tail(c), env, stbl, kw, null) : null);
    const decl = ((bs === null) ? tv : (tv + ": " + stringJoin(bs, " & ")));
    return xarT15SwImplTparamsLoop(tail(cs), mapPut(taken, tv, true), kw, env, stbl, cons(decl, accD), mapPut(accTp, low, tv));
  }
}

/** Emit `typealias Name = Type` lines pairing protocol associatedtype names with impl types. */
// local
function xarT15SwTypealiasLines(anames: unknown, tys: unknown, lvl: bigint, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): string {
  if (((!pairp(anames)) || (!pairp(tys)))) {
    return bytesConcat(reverse(acc));
  } else {
    const rhs = xarSwRenderTypeTp(head(tys), kw, env, stbl, tpset);
    return xarT15SwTypealiasLines(tail(anames), tail(tys), lvl, kw, env, stbl, tpset, cons((xarSwIndent(lvl) + "typealias " + head(anames) + " = " + rhs + "\n"), acc));
  }
}

/** Emit `typealias Elem = Type` lines for an impl's `(:type Name T)` bindings. */
// local
function xarT15SwAssocBindings(assocs: unknown, lvl: bigint, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(assocs))) {
    return bytesConcat(reverse(acc));
  } else {
    const a = head(assocs);
    const aname = xarSwPascalIdent(al_str(head(tail(a))), kw);
    const rhs = xarSwRenderTypeTp(nth(2n, a), kw, env, stbl, tpset);
    return xarT15SwAssocBindings(tail(assocs), lvl, kw, env, stbl, tpset, cons((xarSwIndent(lvl) + "typealias " + aname + " = " + rhs + "\n"), acc));
  }
}

/** Render each method of a Swift T15 witness `enum`/`struct` as a `static func`. */
// local
function xarT15SwImplMethods(ds: unknown, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!pairp(ds))) {
    return xarT15SkTrimTrailNl(bytesConcat(reverse(acc)));
  } else {
    return xarT15SwImplMethods(tail(ds), lvl, env, stbl, cons(xarSwRenderDefunEnv(head(ds), "pub", lvl, true, env, stbl), acc));
  }
}

/** Render a Wave-T15 `(impl ...)` as a Swift witness `enum` (concrete) or generic `struct` (parameterized). */
export function xarT15SwRenderImpl(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const pad = xarSwIndent(lvl);
  const traitSym = xarT15ImplTrait(f);
  const tname = xarSwLookupPascal(al_str(traitSym), env, stbl, kw);
  const tf = xarTraitFormOf(xarResolveTraitKeyEnv(al_str(traitSym), env, stbl), stbl);
  const implTys = xarT15ImplTypes(f);
  const consList = xarImplCons(f);
  const isParam = pairp(consList);
  const wname = xarT15SwWitnessName(traitSym, implTys, isParam, true, null, env, stbl);
  const tfTps = ((tf === null) ? null : xarTparamStrs(xarT15TraitParams(tf), null));
  const assocs = xarT15SkOrderedAssocs(tf, xarT15Assocs(f));
  const blvl = al_wrap((lvl + 1n));
  const [protoTvs, _ptm] = xarDisambigTparams(tfTps, kw, true);
  const taken0 = xarT15SkStrSet(xarAppendFast(
    protoTvs,
    xarMapList(
      assocs,
      ((a) => {
        return xarSwPascalIdent(al_str(head(tail(a))), kw);
      })
    )
  ), new Map());
  const [idecls, implTp] = (
  al_truthy(isParam)
    ? xarT15SwImplTparamsLoop(consList, taken0, kw, env, stbl, null, new Map())
    : [null, null]
);
  const tdecl = ((idecls === null) ? "" : ("<" + stringJoin(idecls, ", ") + ">"));
  const kwDecl = (al_truthy(isParam) ? "struct " : "enum ");
  const stblIm = xarStblWithTpset(stbl, implTp);
  return (pad + kwDecl + wname + tdecl + ": " + tname + " {\n" + xarT15SwTypealiasLines(protoTvs, implTys, blvl, kw, env, stblIm, implTp, null) + xarT15SwAssocBindings(assocs, blvl, kw, env, stblIm, implTp, null) + xarT15SwImplMethods(xarImplMembers(f), blvl, env, stblIm, null) + pad + "}\n\n");
}

/** Build `W.A == A`, `W.B == B` Swift `where` equalities pairing a protocol's associatedtypes with constraint args. */
// local
function xarT15SwWhereTraitEqs(wname: string, protoTvs: unknown, cargs: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): unknown {
  if (((!pairp(protoTvs)) || (!pairp(cargs)))) {
    return reverse(acc);
  } else {
    const rhs = xarSwRenderTypeTp(head(cargs), kw, env, stbl, tpset);
    return xarT15SwWhereTraitEqs(wname, tail(protoTvs), tail(cargs), kw, env, stbl, tpset, cons((wname + "." + head(protoTvs) + " == " + rhs), acc));
  }
}

/** Walk `:where` trait constraints to synthesize Swift witness type/value parameters, `where` clauses, and lookup tables. */
// local
function xarT15SwPrepWhereLoop(cs: unknown, wi: bigint, nw: bigint, takenT: unknown, takenV: unknown, tpset: unknown, env: unknown, stbl: unknown, wtps: unknown, wps: unknown, wcls: unknown, dmap: unknown, wlist: unknown): unknown {
  if ((!pairp(cs))) {
    return [reverse(wtps), reverse(wps), reverse(wcls), dmap, reverse(wlist)];
  } else {
    const c = head(cs);
    if (al_eq(head(c), sym("="))) {
      return xarT15SwPrepWhereLoop(tail(cs), wi, nw, takenT, takenV, tpset, env, stbl, wtps, wps, wcls, dmap, wlist);
    } else {
      const kw = xarEnvKw(env);
      const traw = al_str(head(c));
      const pname = xarSwLookupPascal(traw, env, stbl, kw);
      const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
      const tf = xarTraitFormOf(tkey, stbl);
      const wty = xarT15SkFreshW("W", wi, nw, takenT);
      const wval = xarT15SkFreshW("w", wi, nw, takenV);
      const tfTps = ((tf === null) ? null : xarTparamStrs(xarT15TraitParams(tf), null));
      const [protoTvs, _ptm] = xarDisambigTparams(tfTps, kw, true);
      const eqs = xarT15SwWhereTraitEqs(wty, protoTvs, tail(c), kw, env, stbl, tpset, null);
      const wcls2 = xarRevAppend(eqs, wcls);
      const dmap2 = mapPut(dmap, ("__xar_w" + al_str(wi)), [wty, wval]);
      const wlist2 = cons([wty, tkey, tail(c)], wlist);
      return xarT15SwPrepWhereLoop(tail(cs), al_wrap((wi + 1n)), nw, mapPut(takenT, wty, true), mapPut(takenV, wval, true), tpset, env, stbl, cons((wty + ": " + pname), wtps), cons(("_ " + wval + ": " + wty + ".Type"), wps), wcls2, dmap2, wlist2);
    }
  }
}

/** Append rendered `(= proj target)` equalities (`W.Elem == Int64`) to a Swift `where` clause list. */
// local
function xarT15SwEqClauses(eqs: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(eqs))) {
    return reverse(acc);
  } else {
    const p = head(eqs);
    const ls = xarSwRenderTypeTp(head(p), kw, env, stbl, tpset);
    const rs = xarSwRenderTypeTp(tail(p), kw, env, stbl, tpset);
    return xarT15SwEqClauses(tail(eqs), kw, env, stbl, tpset, cons((ls + " == " + rs), acc));
  }
}

/** Prepare Swift `:where` witness generics, leading witness parameters, `where` clause suffix, and scoped `stbl`. */
export function xarT15SwPrepWhere(whereCs: unknown, tvars: unknown, rawParams: unknown, tpset: unknown, env: unknown, stbl: unknown): unknown {
  if ((whereCs === null)) {
    return [tvars, null, "", stbl];
  } else {
    const nw = xarT15SkCountWhereTraits(whereCs, 0n);
    const takenT = xarT15SkStrSet(tvars, new Map());
    const takenV = xarT15SkRawParamSet(rawParams, new Map());
    const [wtps, wps, wcls0, dmap, wlist] = xarT15SwPrepWhereLoop(whereCs, 0n, nw, takenT, takenV, tpset, env, stbl, null, null, null, new Map(), null);
    const stblW = mapPut(mapPut(stbl, "__sw_t15_dict_map", dmap), "__sw_t15_wlist", wlist);
    const eqs = xarT15SkCollectEqs(whereCs, null);
    const eqCls = xarT15SwEqClauses(eqs, xarEnvKw(env), env, stblW, tpset, null);
    const allCls = xarAppendFast(wcls0, eqCls);
    const wstr = ((allCls === null) ? "" : (" where " + stringJoin(allCls, ", ")));
    return [xarAppendFast(tvars, wtps), wps, wstr, stblW];
  }
}

/** Render a Wave-T15 static or scoped witness method call in Swift (`Convert_i64_str.convert(x)` or `W.convert(x)`). */
export function xarT15SwRenderCall(args: unknown, env: unknown, stbl: unknown): string {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return "nil";
  } else {
    const info = head(args);
    const method = head(tail(args));
    const cargs = xarSwRenderExprList(tail(tail(args)), env, stbl, null);
    const kw = xarEnvKw(env);
    const mname = xarSwSanitizeIdent(xarKeyBase(al_str(method)), kw);
    const dict_2 = nth(4n, info);
    const dmap = ((stbl === null) ? null : (stbl.get("__sw_t15_dict_map") ?? null));
    const recv = (
      (!(dict_2 === null))
        ? (() => {
          const hit = ((dmap === null) ? null : (dmap.get(al_str(dict_2)) ?? null));
          if ((!(hit === null))) {
            return al_at(hit, 0n);
          } else {
            return xarSwPascalIdent(al_str(dict_2), kw);
          }
        })()
        : xarT15SwWitnessType(nth(0n, info), nth(1n, info), nth(3n, info), method, env, stbl)
    );
    return xarFmtDelim((recv + "." + mname + "("), ")", cargs, "    ", null, 96n);
  }
}

/** Render one Swift witness metatype argument (`Convert_i64_str.self`, `SeqList<Int64>.self`, or scoped `w`). */
// local
function xarT15SwWitnessArg(wi: unknown, fn: unknown, env: unknown, stbl: unknown): string {
  const dict_2 = nth(4n, wi);
  const dmap = ((stbl === null) ? null : (stbl.get("__sw_t15_dict_map") ?? null));
  if ((!(dict_2 === null))) {
    const hit = ((dmap === null) ? null : (dmap.get(al_str(dict_2)) ?? null));
    if ((!(hit === null))) {
      return al_at(hit, 1n);
    } else {
      return xarSwSanitizeIdent(al_str(dict_2), xarEnvKw(env));
    }
  } else {
    return (xarT15SwWitnessType(nth(0n, wi), nth(1n, wi), nth(3n, wi), fn, env, stbl) + ".self");
  }
}

/** Render a call to a Swift constrained generic injecting witness metatype arguments before user arguments. */
export function xarT15SwRenderGenericCall(args: unknown, env: unknown, stbl: unknown): string {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return "nil";
  } else {
    const fn = head(args);
    const infos = head(tail(args));
    const wargs = xarMapList(
      infos,
      ((wi) => {
        return xarT15SwWitnessArg(wi, fn, env, stbl);
      })
    );
    const uargs = xarSwRenderExprList(tail(tail(args)), env, stbl, null);
    const fname = xarSwEnvLookup(al_str(fn), env, stbl);
    return xarFmtDelim((fname + "("), ")", xarAppendFast(wargs, uargs), "    ", null, 96n);
  }
}

/**
 * ---- Kotlin Wave-T15 Support ----
 * Check whether an expression is a Kotlin `Int`-returning length call needing `.toLong()` in `Long` return position.
 */
export function xarT15KtLenCallP(expr: unknown): boolean {
  return (
    pairp(expr)
      ? (
        symbolp(head(expr))
          ? (
            (xarProperListLen(tail(expr)) === 1n)
              ? (() => {
                const hn = al_str(head(expr));
                return (
                  al_equal(hn, "len") ||
                  (
                    al_equal(hn, "string-length") ||
                    (
                      al_equal(hn, "vec-len") ||
                      (
                        al_equal(hn, "map-len") ||
                        (
                          al_equal(hn, "length") ||
                          (
                            al_equal(hn, "i64-vec-len") ||
                            (
                              al_equal(hn, "f64-vec-len") ||
                              (al_equal(hn, "i32-vec-len") || (al_equal(hn, "f32-vec-len") || al_equal(hn, "u8-vec-len")))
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

/** Render a typed Kotlin record field read (`(c[":host"] as String)` or `(c[":timeout"] as? Long)`), or `nil`. */
export function xarT15KtRecordGet(mExpr: unknown, kExpr: unknown, env: unknown, stbl: unknown): unknown {
  const fld = xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl);
  if ((fld === null)) {
    return null;
  } else {
    const opt = xarT15RecordOptionalP(fld);
    const fty = xarT15RecordFieldType(fld);
    const isOptTy = xarTyOptP(fty);
    const bty = (al_truthy(isOptTy) ? head(tail(fty)) : fty);
    const rty = xarStripBlkCmts(xarKtRenderTypeTp(bty, xarEnvKw(env), env, stbl, null));
    const recv = xarKtWrapRecv(xarKtRenderExpr(mExpr, env, stbl));
    const ks = xarKtRenderExpr(kExpr, env, stbl);
    const base = (recv + "[" + ks + "]");
    if ((al_equal(rty, "Any") || al_equal(rty, "Any?"))) {
      return base;
    } else if ((al_truthy(opt) || al_truthy(isOptTy))) {
      return ("(" + base + " as? " + rty + ")");
    } else {
      return ("(" + base + " as " + rty + ")");
    }
  }
}

/** Render a typed Kotlin record `get-or` read preserving presence semantics for optional fields, or `nil`. */
export function xarT15KtRecordGetOr(mExpr: unknown, kExpr: unknown, dExpr: unknown, env: unknown, stbl: unknown): unknown {
  const fld = xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl);
  if ((fld === null)) {
    return null;
  } else {
    const fty = xarT15RecordFieldType(fld);
    const isOptTy = xarTyOptP(fty);
    const bty = (al_truthy(isOptTy) ? head(tail(fty)) : fty);
    const rty = xarStripBlkCmts(xarKtRenderTypeTp(bty, xarEnvKw(env), env, stbl, null));
    const recv = xarKtWrapRecv(xarKtRenderExpr(mExpr, env, stbl));
    const ks = xarKtRenderExpr(kExpr, env, stbl);
    const ds = xarKtRenderExpr(dExpr, env, stbl);
    if ((al_equal(rty, "Any") || al_equal(rty, "Any?"))) {
      return null;
    } else if (al_truthy(isOptTy)) {
      return ("(if (" + recv + ".containsKey(" + ks + ")) (" + recv + "[" + ks + "] as? " + rty + ") else " + ds + ")");
    } else {
      return ("(if (" + recv + ".containsKey(" + ks + ")) (" + recv + "[" + ks + "] as " + rty + ") else " + ds + ")");
    }
  }
}

/** Build the Kotlin witness type name (`ConvertI64Str`, `ConvertPairStr`, `SeqList`) with optional module prefix. */
// local
function xarT15KtWitnessName(trait: unknown, patterns: unknown, declP: boolean, method: unknown, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const bareTr = stringToSymbol(xarKeyBase(al_str(trait)));
  const tqual = xarKtLookupPascal(al_str(trait), env, stbl, kw);
  const raw = xarT15WitnessRaw(bareTr, patterns);
  const [mpfx0, _bare] = xarT15SkSplitQual(tqual);
  const mpfx = (al_truthy(declP) ? "" : ((al_len(mpfx0) > 0n) ? mpfx0 : xarT15SkMethodModPfx(method, "kotlin", env, kw)));
  return (mpfx + xarKtPascalIdent(raw, kw));
}

/** Render a Kotlin witness expression (`ConvertI64Str`, `SeqList<Long>()`, or scoped `w`). */
// local
function xarT15KtWitnessExpr(wi: unknown, method: unknown, env: unknown, stbl: unknown): string {
  const dict_2 = nth(4n, wi);
  const kw = xarEnvKw(env);
  const dmap = ((stbl === null) ? null : (stbl.get("__kt_t15_dict_map") ?? null));
  if ((!(dict_2 === null))) {
    const hit = ((dmap === null) ? null : (dmap.get(al_str(dict_2)) ?? null));
    if ((!(hit === null))) {
      return hit;
    } else {
      return xarKtSanitizeIdent(al_str(dict_2), kw);
    }
  } else {
    const base = xarT15KtWitnessName(nth(0n, wi), nth(1n, wi), null, method, env, stbl);
    const ity = nth(3n, wi);
    if (pairp(ity)) {
      const targs = xarKtRenderTypeList(ity, kw, env, stbl, null, null);
      return (base + "<" + stringJoin(targs, ", ") + ">()");
    } else {
      return base;
    }
  }
}

/** Render a Wave-T15 associated type projection in Kotlin (`Elem` inside interface, target on `=`, else `ElemC`). */
export function xarT15KtRenderProjection(ty: unknown, kw: unknown, env: unknown, stbl: unknown, effTp: unknown): string {
  const alow = xarKeyBase(stringDowncase(al_str(head(ty))));
  if (((!(effTp === null)) && effTp.has(alow))) {
    return (effTp.get(alow) ?? null);
  } else {
    const eqs = ((stbl === null) ? null : (stbl.get("__kt_t15_eqs") ?? null));
    const hit = ((eqs === null) ? null : xarT15SkFindEq(ty, eqs));
    if ((!(hit === null))) {
      return xarKtRenderTypeTp(hit, kw, env, stbl, effTp);
    } else {
      return xarT15ProjectionParam(ty);
    }
  }
}

/** Format a comment noting any bounds declared on a trait's `(:type ...)` entries for Kotlin. */
// local
function xarT15KtAssocBoundsCmt(assocs: unknown, pad: string, acc: unknown): string {
  if ((!pairp(assocs))) {
    return bytesConcat(reverse(acc));
  } else {
    const a = head(assocs);
    const bs = tail(tail(a));
    return xarT15KtAssocBoundsCmt(tail(assocs), pad, (
      (bs === null)
        ? acc
        : cons(
          (pad + "// assoc " + xarSanitizeComment(al_str(head(tail(a))), null) + ": " + xarSanitizeComment(
            stringJoin(
              xarMapList(
                bs,
                ((b) => {
                  return al_str(b);
                })
              ),
              ", "
            ),
            null
          ) + "\n"),
          acc
        )
    ));
  }
}

/** Render a multi-parameter or associated-type `(trait ...)` as a Kotlin `interface<A, B, Elem>`. */
export function xarT15KtRenderTrait(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const [traw, _tv] = xarTraitHdr(f);
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const tname = xarKtLookupPascal(traw, env, stbl, kw);
  const tps = xarTparamStrs(xarT15TraitParams(f), null);
  const assocs = xarT15Assocs(f);
  const atps = xarMapList(
    assocs,
    ((a) => {
      return stringDowncase(al_str(head(tail(a))));
    })
  );
  const scmt = xarT15SkSupersCmt(xarTraitSupers(f), pad);
  const acmt = xarT15KtAssocBoundsCmt(assocs, pad, null);
  const [tvars, tpset] = xarDisambigTparams(xarAppendFast(tps, atps), kw, true);
  const stblTp = xarStblWithTpset(stbl, tpset);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  return (scmt + acmt + pad + "interface " + tname + tdecl + " {\n" + xarKtTraitMethods(xarTraitMethods(f), al_wrap((lvl + 1n)), env, stblTp, kw, tpset, null) + pad + "}\n\n");
}

/** Render each method of a Kotlin T15 witness `object`/`class` as an `override fun`. */
// local
function xarT15KtImplMethods(ds: unknown, lvl: bigint, env: unknown, stbl: unknown, acc: unknown): string {
  if ((!pairp(ds))) {
    return xarT15SkTrimTrailNl(bytesConcat(reverse(acc)));
  } else {
    return xarT15KtImplMethods(tail(ds), lvl, env, stbl, cons(xarKtRenderDefunEnv(head(ds), "override", lvl, env, stbl), acc));
  }
}

/** Render a Wave-T15 `(impl ...)` as a Kotlin `object` (concrete) or generic `class` (parameterized). */
export function xarT15KtRenderImpl(f: unknown, lvl: bigint, env: unknown, stbl: unknown): string {
  const kw = xarEnvKw(env);
  const pad = xarKtIndent(lvl);
  const traitSym = xarT15ImplTrait(f);
  const tname = xarKtLookupPascal(al_str(traitSym), env, stbl, kw);
  const tf = xarTraitFormOf(xarResolveTraitKeyEnv(al_str(traitSym), env, stbl), stbl);
  const implTys = xarT15ImplTypes(f);
  const consList = xarImplCons(f);
  const isParam = pairp(consList);
  const wname = xarT15KtWitnessName(traitSym, implTys, true, null, env, stbl);
  const assocs = xarT15SkOrderedAssocs(tf, xarT15Assocs(f));
  const atys = xarMapList(
    assocs,
    ((a) => {
      return nth(2n, a);
    })
  );
  const rawTps = (al_truthy(isParam) ? xarTparamStrs(xarMapList(consList, xarT15SkConsSym), null) : null);
  const [tvars, implTp] = xarDisambigTparams(rawTps, kw, true);
  const stblIm = xarStblWithTpset(stbl, implTp);
  const iargs = xarKtRenderTypeList(xarAppendFast(implTys, atys), kw, env, stblIm, implTp, null);
  const tdecl = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const rcmt = (
    al_truthy(isParam)
      ? xarT15SkRequiresCmt(consList, ((implTp === null) ? new Map() : implTp), pad)
      : ""
  );
  const kwDecl = (al_truthy(isParam) ? "class " : "object ");
  return (rcmt + pad + kwDecl + wname + tdecl + " : " + tname + "<" + stringJoin(iargs, ", ") + "> {\n" + xarT15KtImplMethods(xarImplMembers(f), al_wrap((lvl + 1n)), env, stblIm, null) + pad + "}\n\n");
}

/** Render a constraint's associated type arguments for Kotlin, adding unresolved projections as synthetic type params. */
// local
function xarT15KtConstraintAssocs(assocs: unknown, cargs: unknown, eqs: unknown, takenT: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown, accArgs: unknown, accExtra: unknown): unknown {
  if ((!pairp(assocs))) {
    return [reverse(accArgs), reverse(accExtra), takenT];
  } else {
    const asym = head(tail(head(assocs)));
    const proj = cons(asym, cargs);
    const eqHit = xarT15SkFindEq(proj, eqs);
    if ((!(eqHit === null))) {
      const ts = xarKtRenderTypeTp(eqHit, kw, env, stbl, tpset);
      return xarT15KtConstraintAssocs(tail(assocs), cargs, eqs, takenT, kw, env, stbl, tpset, cons(ts, accArgs), accExtra);
    } else {
      const sp = xarT15ProjectionParam(proj);
      const addP = al_bool((!takenT.has(sp)));
      return xarT15KtConstraintAssocs(tail(assocs), cargs, eqs, mapPut(takenT, sp, true), kw, env, stbl, tpset, cons(sp, accArgs), (al_truthy(addP) ? cons(sp, accExtra) : accExtra));
    }
  }
}

/** Walk `:where` trait constraints to synthesize Kotlin dictionary parameters, synthetic projection type params, and dict map. */
// local
function xarT15KtPrepWhereLoop(cs: unknown, wi: bigint, nw: bigint, eqs: unknown, takenT: unknown, takenV: unknown, tpset: unknown, env: unknown, stbl: unknown, extraT: unknown, wps: unknown, dmap: unknown): unknown {
  if ((!pairp(cs))) {
    return [reverse(extraT), reverse(wps), dmap];
  } else {
    const c = head(cs);
    if (al_eq(head(c), sym("="))) {
      return xarT15KtPrepWhereLoop(tail(cs), wi, nw, eqs, takenT, takenV, tpset, env, stbl, extraT, wps, dmap);
    } else {
      const kw = xarEnvKw(env);
      const traw = al_str(head(c));
      const tname = xarKtLookupPascal(traw, env, stbl, kw);
      const tf = xarTraitFormOf(xarResolveTraitKeyEnv(traw, env, stbl), stbl);
      const assocs = ((tf === null) ? null : xarT15Assocs(tf));
      const wval = xarT15SkFreshW("w", wi, nw, takenV);
      const rargs = xarKtRenderTypeList(tail(c), kw, env, stbl, tpset, null);
      const [aargs, ex2, takenT2] = xarT15KtConstraintAssocs(assocs, tail(c), eqs, takenT, kw, env, stbl, tpset, null, null);
      const allArgs = xarAppendFast(rargs, aargs);
      const wdecl = (wval + ": " + tname + "<" + stringJoin(allArgs, ", ") + ">");
      const dmap2 = mapPut(dmap, ("__xar_w" + al_str(wi)), wval);
      return xarT15KtPrepWhereLoop(tail(cs), al_wrap((wi + 1n)), nw, eqs, takenT2, mapPut(takenV, wval, true), tpset, env, stbl, xarRevAppend(ex2, extraT), cons(wdecl, wps), dmap2);
    }
  }
}

/** Prepare Kotlin `:where` synthetic projection type params, leading dictionary params, and scoped `stbl`. */
export function xarT15KtPrepWhere(whereCs: unknown, tvars: unknown, rawParams: unknown, tpset: unknown, env: unknown, stbl: unknown): unknown {
  if ((whereCs === null)) {
    return [tvars, null, stbl];
  } else {
    const nw = xarT15SkCountWhereTraits(whereCs, 0n);
    const eqs = xarT15SkCollectEqs(whereCs, null);
    const takenT = xarT15SkStrSet(tvars, new Map());
    const takenV = xarT15SkRawParamSet(rawParams, new Map());
    const [extraT, wps, dmap] = xarT15KtPrepWhereLoop(whereCs, 0n, nw, eqs, takenT, takenV, tpset, env, stbl, null, null, new Map());
    const stblW = mapPut(mapPut(stbl, "__kt_t15_dict_map", dmap), "__kt_t15_eqs", eqs);
    return [xarAppendFast(tvars, extraT), wps, stblW];
  }
}

/** Render a Wave-T15 static or scoped witness method call in Kotlin (`ConvertI64Str.convert(x)` or `w.convert(x)`). */
export function xarT15KtRenderCall(args: unknown, env: unknown, stbl: unknown): string {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return "null";
  } else {
    const info = head(args);
    const method = head(tail(args));
    const cargs = xarKtRenderExprList(tail(tail(args)), env, stbl, null);
    const mname = xarKtSanitizeIdent(xarKeyBase(al_str(method)), xarEnvKw(env));
    const recv = xarT15KtWitnessExpr(info, method, env, stbl);
    return xarFmtDelim((recv + "." + mname + "("), ")", cargs, "    ", null, 96n);
  }
}

/** Render a call to a Kotlin constrained generic injecting witness arguments before user arguments. */
export function xarT15KtRenderGenericCall(args: unknown, env: unknown, stbl: unknown): string {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return "null";
  } else {
    const fn = head(args);
    const infos = head(tail(args));
    const wargs = xarMapList(
      infos,
      ((wi) => {
        return xarT15KtWitnessExpr(wi, fn, env, stbl);
      })
    );
    const uargs = xarKtRenderExprList(tail(tail(args)), env, stbl, null);
    const fname = xarKtEnvLookup(al_str(fn), env, stbl);
    return xarFmtDelim((fname + "("), ")", xarAppendFast(wargs, uargs), "    ", null, 96n);
  }
}

/** Extract the lowercase identifier stem of one impl pattern position (constructor head or type). */
// local
function xarT15PjtrPatLabel(ty: unknown): string {
  return xarLabelIdent(stringDowncase(al_str((pairp(ty) ? head(ty) : ty))));
}

/**
 * Build a target-cased witness name (`Convert_i64_str`, `Convert_pair_str`, `Seq_list`) preserving
 * module scoping and PascalCase trait spelling across Python, JS, and TypeScript.
 */
export function xarT15PjtrWitnessName(traw: string, patterns: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string): string {
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const tbase = xarTraitKeyBase(tkey, stbl);
  const tname = xarTraitPascalIn(traw, env, stbl, kw, lang);
  const stem = (
    (al_equal(lang, "ts") && (!(tmod === null)) && (!(al_equal(xarEnvCurmod(env), tmod))))
      ? (() => {
        const hit = ((stbl === null) ? null : (stbl.get(("__trait_pascal_" + tkey)) ?? null));
        const pbase = xarFixIdentHead(((hit === null) ? xarPascalLoop(tbase, 0n, al_len(tbase), true, null) : hit), kw);
        return xarFixIdentHead((xarModPascalPfx(tmod, kw) + "__" + pbase), kw);
      })()
      : tname
  );
  const psfx = stringJoin(xarMapList(patterns, xarT15PjtrPatLabel), "_");
  return xarT11Fresh((stem + "_" + psfx), stbl);
}

/** Build the lowercase dashed function-name stem for a T15 impl's hoisted member helpers. */
// local
function xarT15PjtrImplFnBase(tkey: string, imod: unknown, patterns: unknown): string {
  const tmod = xarKeyMod(tkey);
  const tbase = xarKeyBase(tkey);
  const tstem = (((tmod === null) || al_equal(tmod, imod)) ? tbase : xarSlashToDash(tkey));
  const psfx = stringJoin(xarMapList(patterns, xarT15PjtrPatLabel), "-");
  return (tstem + "-" + psfx);
}

/**
 * Extract raw `:super` applications `(Super tp1 ...)` from a trait form, supporting both single
 * `(Super a b)` and list `((Super1 a b) (Super2 b a))` forms.
 */
// local
function xarT15PjtrTraitSupersLoop(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((symbolp(head(xs)) && al_equal(stringDowncase(al_str(head(xs))), ":super") && pairp(tail(xs)))) {
    const s = head(tail(xs));
    if ((pairp(s) && pairp(head(s)))) {
      return s;
    } else if (pairp(s)) {
      return [s];
    } else {
      return null;
    }
  } else {
    return xarT15PjtrTraitSupersLoop(tail(xs));
  }
}

/** Return the list of `:super` trait applications declared on trait form `f`. */
// local
function xarT15PjtrTraitSupers(f: unknown): unknown {
  if (pairp(tail(tail(f)))) {
    return xarT15PjtrTraitSupersLoop(tail(tail(f)));
  } else {
    return null;
  }
}

/** Extract the lowercased name of one impl parameter declaration (`a` or `(a Show ...)`). */
// local
function xarT15PjtrImplTpLow(c: unknown): string {
  return stringDowncase(al_str((pairp(c) ? head(c) : c)));
}

/** Extract the lowercased constraint list of one impl parameter declaration (`nil` for bare `a`). */
// local
function xarT15PjtrImplTpBounds(c: unknown): unknown {
  if (pairp(c)) {
    return xarMapList(
      tail(c),
      ((b) => {
        return stringDowncase(al_str(b));
      })
    );
  } else {
    return null;
  }
}

/**
 * Build `(values tvars bounds stbl-ip tpset)` for a T15 parameterized impl, handling bare and
 * constrained type variables uniformly.
 */
// local
function xarT15PjtrImplTparams(f: unknown, stbl: unknown, kw: unknown): unknown {
  const cs = xarImplCons(f);
  const tvars = xarMapList(
    cs,
    ((c) => {
      return xarPascalIdent(xarT15PjtrImplTpLow(c), kw);
    })
  );
  const bounds = xarMapList(cs, xarT15PjtrImplTpBounds);
  const tpset = xarT15PjtrTpsetFromZip(xarMapList(cs, xarT15PjtrImplTpLow), tvars, new Map());
  return [tvars, bounds, ((cs === null) ? stbl : xarStblWithTpset(stbl, tpset)), tpset];
}

/** Insert paired lowercase keys and rendered type names into a `tpset` map. */
// local
function xarT15PjtrTpsetFromZip(ks: unknown, vs: unknown, m: unknown): unknown {
  if (((!pairp(ks)) || (!pairp(vs)))) {
    return m;
  } else {
    return xarT15PjtrTpsetFromZip(tail(ks), tail(vs), mapPut(m, head(ks), head(vs)));
  }
}

/**
 * Strip shorthand bounds from impl constraint entries so TS impl member functions stay assignable
 * to unconstrained generic factory signatures.
 */
// local
function xarT15PjtrBareCons(cs: unknown): unknown {
  return xarMapList(
    cs,
    ((c) => {
      if (pairp(c)) {
        return head(c);
      } else {
        return c;
      }
    })
  );
}

/** Rename a T15 impl's member functions under a collision-free tuple stem so sibling impls and user defs never collide. */
// local
function xarT15PjtrRenamedMembers(f: unknown, tkey: string, cm: unknown, lang: string, kw: unknown, stbl: unknown): unknown {
  const base = xarT15PjtrImplFnBase(tkey, cm, xarT15ImplTypes(f));
  const cs0 = xarImplCons(f);
  const cs = (al_equal(lang, "ts") ? xarT15PjtrBareCons(cs0) : cs0);
  return xarMapList(
    xarImplMembers(f),
    ((d) => {
      const raw = (base + "-" + stringDowncase(xarImplMemberName(d)));
      const fnm = xarImplFnNameFor(raw, cm, cm, lang, kw);
      const safe = xarT11Fresh(fnm, stbl);
      return xarImplMemberRename((al_equal(safe, fnm) ? base : (base + "-xat")), d, cs);
    })
  );
}

/** Build the collision-free rendered helper function names corresponding to a T15 impl's members. */
// local
function xarT15PjtrMemberNames(f: unknown, tkey: string, env: unknown, lang: string, kw: unknown, stbl: unknown): XarStrlist {
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  const base = xarT15PjtrImplFnBase(tkey, cm, xarT15ImplTypes(f));
  return xarMapList(
    xarImplMembers(f),
    ((d) => {
      const mlow = stringDowncase(xarImplMemberName(d));
      const fnm = xarImplFnNameFor((base + "-" + mlow), cm, cm, lang, kw);
      const safe = xarT11Fresh(fnm, stbl);
      if (al_equal(safe, fnm)) {
        return fnm;
      } else {
        return xarImplFnNameFor((base + "-xat-" + mlow), cm, cm, lang, kw);
      }
    })
  );
}

/** Build the scoped `tpset` and rendered parameter/associated-type lists for a T15 trait body. */
// local
function xarT15PjtrTraitScope(rawTps: unknown, assocs: unknown, lang: string, kw: unknown): unknown {
  const isRs = al_equal(lang, "rust");
  const tpLows = xarMapList(
    rawTps,
    ((s) => {
      return stringDowncase(al_str(s));
    })
  );
  const tvars = (
    (al_truthy(isRs) && pairp(tpLows))
      ? cons(
        "Self",
        xarMapList(
          tail(tpLows),
          ((s) => {
            return xarPascalIdent(s, kw);
          })
        )
      )
      : xarMapList(
        tpLows,
        ((s) => {
          return xarPascalIdent(s, kw);
        })
      )
  );
  const aLows = xarMapList(
    assocs,
    ((a) => {
      return stringDowncase(al_str(head(tail(a))));
    })
  );
  const avars = xarMapList(
    aLows,
    ((s) => {
      return xarPascalIdent(s, kw);
    })
  );
  const aVals = (
    al_truthy(isRs)
      ? xarMapList(
        avars,
        ((v) => {
          return ("Self::" + v);
        })
      )
      : avars
  );
  const m0 = xarT15PjtrTpsetFromZip(tpLows, tvars, new Map());
  const m1 = xarT15PjtrTpsetFromZip(aLows, aVals, m0);
  return [tvars, avars, m1];
}

/** Render one supertrait application `(Super a b)` for Python (`Super[A, B]`) or JS/TS (`Super<A, B>`). */
// local
function xarT15PjtrRenderSuperApp(sup: unknown, env: unknown, stblTp: unknown, kw: unknown, lang: string): string {
  const sname = xarTraitPascalIn(al_str(head(sup)), env, stblTp, kw, lang);
  const args = xarRenderTypeListIn(tail(sup), lang, kw, env, stblTp, null);
  const op = (al_equal(lang, "py") ? "[" : "<");
  const cl = (al_equal(lang, "py") ? "]" : ">");
  if ((args === null)) {
    return sname;
  } else {
    return (sname + op + stringJoin(args, ", ") + cl);
  }
}

/** Partition Rust supertrait applications into `Self`-headed trait superbounds and `where` predicates. */
// local
function xarT15PjtrRustSupers(sups: unknown, env: unknown, stblTp: unknown, kw: unknown, selfAcc: unknown, whereAcc: unknown): unknown {
  if ((!pairp(sups))) {
    return [reverse(selfAcc), reverse(whereAcc)];
  } else {
    const sup = head(sups);
    const sname = xarTraitPascalIn(al_str(head(sup)), env, stblTp, kw, "rust");
    const args = xarRenderTypeListIn(tail(sup), "rust", kw, env, stblTp, null);
    const a0 = (pairp(args) ? head(args) : "Self");
    const arest = (pairp(args) ? tail(args) : null);
    const tapp = ((arest === null) ? sname : (sname + "<" + stringJoin(arest, ", ") + ">"));
    if (al_equal(a0, "Self")) {
      return xarT15PjtrRustSupers(tail(sups), env, stblTp, kw, cons(tapp, selfAcc), whereAcc);
    } else {
      return xarT15PjtrRustSupers(tail(sups), env, stblTp, kw, selfAcc, cons((a0 + ": " + tapp), whereAcc));
    }
  }
}

/**
 * Filter TS supertrait applications to distinct base trait names so conflicting same-trait extends
 * (like `Bijection` extending both `Convert<A, B>` and `Convert<B, A>`) stay valid under `tsc`.
 */
// local
function xarT15PjtrTsDistinctSupers(sups: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(sups))) {
    return reverse(acc);
  } else {
    const k = stringDowncase(al_str(head(head(sups))));
    if (seen.has(k)) {
      return xarT15PjtrTsDistinctSupers(tail(sups), seen, acc);
    } else {
      return xarT15PjtrTsDistinctSupers(tail(sups), mapPut(seen, k, true), cons(head(sups), acc));
    }
  }
}

/** Render Rust `type Elem;` or `type Elem: Show + Eq;` items for a trait's associated types. */
// local
function xarT15PjtrRustAssocDecls(assocs: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((!pairp(assocs))) {
    return bytesConcat(reverse(acc));
  } else {
    const a = head(assocs);
    const aname = xarPascalIdent(stringDowncase(al_str(head(tail(a)))), kw);
    const bnds = xarMapList(
      tail(tail(a)),
      ((b) => {
        return xarTraitPascalIn(al_str(b), env, stbl, kw, "rust");
      })
    );
    const line = ("    type " + aname + ((bnds === null) ? "" : (": " + stringJoin(bnds, " + "))) + ";\n");
    return xarT15PjtrRustAssocDecls(tail(assocs), env, stbl, kw, cons(line, acc));
  }
}

/** Format TypeScript trait type parameters with `= unknown` defaults on trailing associated types. */
// local
function xarT15PjtrTsTraitTparams(tvars: unknown, avars: unknown): string {
  const all = xarAppendFast(
    tvars,
    xarMapList(
      avars,
      ((v) => {
        return (v + " = unknown");
      })
    )
  );
  if ((all === null)) {
    return "";
  } else {
    return ("<" + stringJoin(all, ", ") + ">");
  }
}

/** Render a Wave-T15 multi-parameter or associated-type trait across Python, JS, TypeScript, and Rust. */
export function xarT15PjtrTrait(f: unknown, env: unknown, stbl: unknown, lang: string): string {
  const kw = xarEnvKw(env);
  const traw = al_str(head(head(tail(f))));
  const tname = xarTraitPascalIn(traw, env, stbl, kw, lang);
  const rawTps = xarT15TraitParams(f);
  const assocs = xarT15Assocs(f);
  const ms = xarTraitMethods(f);
  const sups = xarT15PjtrTraitSupers(f);
  const note = xarSanitizeComment(xarTraitNote(tname), true);
  const [tvars, avars, tpset] = xarT15PjtrTraitScope(rawTps, assocs, lang, kw);
  const stblTp = xarStblWithTpset(stbl, tpset);
  const tp0Low = (pairp(rawTps) ? stringDowncase(al_str(head(rawTps))) : "");
  const body = xarPjtrMTraitMethods(ms, tp0Low, env, stblTp, lang, kw, null);
  const allTvs = xarAppendFast(tvars, avars);
  if (al_equal(lang, "py")) {
    const supS = xarMapList(
      sups,
      ((s) => {
        return xarT15PjtrRenderSuperApp(s, env, stblTp, kw, "py");
      })
    );
    const proto = ("Protocol[" + stringJoin(allTvs, ", ") + "]");
    const bases = stringJoin(xarAppendFast(supS, [proto]), ", ");
    return ("# " + note + "\nclass " + tname + "(" + bases + "):\n" + ((al_len(body) === 0n) ? "    pass\n" : body) + "\n");
  } else if (al_equal(lang, "js")) {
    const supLines = bytesConcat(
      xarMapList(
        sups,
        ((s) => {
          const sn = xarTraitPascalIn(al_str(head(s)), env, stblTp, kw, "js");
          const sa = xarT15PjtrRenderSuperApp(s, env, stblTp, kw, "js");
          return (" * @see " + sn + " supertrait: every " + tname + " impl also implements " + xarSanitizeComment(sa, true) + "\n");
        })
      )
    );
    return ("/**\n * " + note + "\n" + ((allTvs === null) ? "" : (" * @template " + stringJoin(allTvs, ", ") + "\n")) + " * @typedef {Object} " + tname + "\n" + supLines + body + " */\n\n");
  } else if (al_equal(lang, "ts")) {
    const uniqSups = xarT15PjtrTsDistinctSupers(sups, new Map(), null);
    const extS = (
      (uniqSups === null)
        ? ""
        : (" extends " + stringJoin(
          xarMapList(
            uniqSups,
            ((s) => {
              return xarT15PjtrRenderSuperApp(s, env, stblTp, kw, "ts");
            })
          ),
          ", "
        ))
    );
    return ("/** " + note + " */\nexport interface " + tname + xarT15PjtrTsTraitTparams(tvars, avars) + extS + " {\n" + body + "}\n\n");
  } else {
    const [rsSups, rsWheres] = xarT15PjtrRustSupers(sups, env, stblTp, kw, null, null);
    const rtps = (pairp(tvars) ? tail(tvars) : null);
    const tgen = ((rtps === null) ? "" : ("<" + stringJoin(rtps, ", ") + ">"));
    const supP = ((rsSups === null) ? "" : (": " + stringJoin(rsSups, " + ")));
    const whP = ((rsWheres === null) ? "" : (" where " + stringJoin(rsWheres, ", ")));
    const adecls = xarT15PjtrRustAssocDecls(assocs, env, stblTp, kw, null);
    return ("// " + note + "\npub trait " + tname + tgen + supP + whP + " {\n" + adecls + body + "}\n\n");
  }
}

/** Order an impl's associated-type bindings to match its trait's declaration order when available. */
// local
function xarT15PjtrOrderedAssocs(f: unknown, tf: unknown): unknown {
  const iassocs = xarT15Assocs(f);
  if ((tf === null)) {
    return iassocs;
  } else {
    const tassocs = xarT15Assocs(tf);
    return xarFilter(
      xarMapList(
        tassocs,
        ((ta) => {
          const want = stringDowncase(al_str(head(tail(ta))));
          return head(xarFilter(
            iassocs,
            ((ia) => {
              return al_equal(stringDowncase(al_str(head(tail(ia)))), want);
            })
          ));
        })
      ),
      ((x) => {
        return al_bool((!(x === null)));
      })
    );
  }
}

/** Render Rust `type Name = Ty;` associated-type bindings inside an `impl` block. */
// local
function xarT15PjtrRustAssocImpls(assocs: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): string {
  if ((!pairp(assocs))) {
    return bytesConcat(reverse(acc));
  } else {
    const a = head(assocs);
    const aname = xarPascalIdent(stringDowncase(al_str(head(tail(a)))), kw);
    const tyS = xarRenderTypeIn(nth(2n, a), "rust", kw, env, xarStblRustDyn(stbl, "rust"));
    return xarT15PjtrRustAssocImpls(tail(assocs), env, stbl, kw, cons(("    type " + aname + " = " + tyS + ";\n"), acc));
  }
}

/** Render the type-argument list of a T15 impl's trait annotation (target types plus assoc bindings). */
// local
function xarT15PjtrImplTargs(patterns: unknown, assocs: unknown, env: unknown, stblIp: unknown, kw: unknown, lang: string): XarStrlist {
  const st = xarStblRustDyn(stblIp, lang);
  const tlist = xarRenderTypeListIn(patterns, lang, kw, env, st, null);
  const alist = xarMapList(
    assocs,
    ((a) => {
      return xarRenderTypeIn(nth(2n, a), lang, kw, env, st);
    })
  );
  return xarAppendFast(tlist, alist);
}

/** Format the human-readable comment header describing a T15 impl's full target tuple. */
// local
function xarT15PjtrImplNote(tname: string, patterns: unknown): string {
  return xarSanitizeComment(
    ("Alien impl (" + tname + " " + stringJoin(
      xarMapList(
        patterns,
        ((p) => {
          return formatSexp(p);
        })
      ),
      " "
    ) + ")"),
    true
  );
}

/**
 * Render a Wave-T15 impl declaration across Python, JS, TypeScript, and Rust without legacy
 * unary forwarders.
 */
export function xarT15PjtrImpl(f: unknown, env: unknown, stbl: unknown, lang: string): string {
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const traw = al_str(xarT15ImplTrait(f));
  const patterns = xarT15ImplTypes(f);
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tf = xarTraitFormOf(tkey, stbl);
  const hasTrait = al_bool((!(tf === null)));
  const tname = xarTraitPascalIn(traw, env, stbl, kw, lang);
  const label = xarT15PjtrWitnessName(traw, patterns, env, stbl, kw, lang);
  const ds = xarImplMembers(f);
  const renamed = xarT15PjtrRenamedMembers(f, tkey, cm, lang, kw, stbl);
  const nms = xarT15PjtrMemberNames(f, tkey, env, lang, kw, stbl);
  const tbl = xarImplMemberTable(ds, nms, lang, kw, null);
  const assocs = xarT15PjtrOrderedAssocs(f, tf);
  const note = xarT15PjtrImplNote(tname, patterns);
  const [tvars, bounds, stblIp, _tpset] = xarT15PjtrImplTparams(f, stbl, kw);
  const targs = xarT15PjtrImplTargs(patterns, assocs, env, stblIp, kw, lang);
  const targsS = stringJoin(targs, ", ");
  const cnote = (
    ((!(tvars === null)) && al_truthy(xarAnyBoundsP(bounds)))
      ? (" requires " + xarBoundsNoteIn(tvars, bounds, env, stbl, kw, lang, null))
      : ""
  );
  if (al_equal(lang, "py")) {
    const bodies = xarRenderImplBodies(renamed, env, stbl, "py", null);
    const hdr = (
      (tvars === null)
        ? ("class " + label + (al_truthy(hasTrait) ? ("(" + tname + "[" + targsS + "])") : "") + ":\n")
        : ("class " + label + xarPyTgen(tvars, bounds, env, stbl, kw, null) + ":\n")
    );
    return (bodies + "# " + note + cnote + "\n" + hdr + ((tbl === null) ? "    pass\n" : xarImplPyBinds(tbl, null)) + "\n");
  } else if (al_equal(lang, "js")) {
    const bodies = xarRenderImplBodies(renamed, env, stbl, "js", null);
    const obj = ("Object.freeze({" + ((tbl === null) ? "" : (" " + xarImplObjEntries(tbl, null) + " ")) + "})");
    if ((tvars === null)) {
      return (bodies + "/** " + note + " @type {" + tname + "<" + xarSanitizeComment(targsS, true) + ">} */\n" + "const " + label + " = " + obj + ";\n\n");
    } else {
      return (bodies + "/** " + note + xarSanitizeComment(cnote, true) + " @template " + stringJoin(tvars, ", ") + " @returns {" + tname + "<" + xarSanitizeComment(targsS, true) + ">} */\n" + "const " + label + " = () => " + obj + ";\n\n");
    }
  } else if (al_equal(lang, "ts")) {
    const bodies = xarRenderImplBodies(renamed, env, stbl, "ts", null);
    const ents = ((tbl === null) ? "" : (" " + xarImplObjEntries(tbl, null) + " "));
    const tann = (al_truthy(hasTrait) ? (": " + tname + "<" + targsS + ">") : "");
    if ((tvars === null)) {
      return (bodies + "/** " + note + " */\nexport const " + label + tann + " = {" + ents + "};\n\n");
    } else {
      return (bodies + "/** " + note + xarSanitizeComment(cnote, true) + " */\nexport const " + label + " = <" + stringJoin(tvars, ", ") + ">()" + tann + " => ({" + ents + "});\n\n");
    }
  } else if (al_truthy(hasTrait)) {
    const stD = xarStblRustDyn(stblIp, "rust");
    const selfTy = xarRenderTypeIn(head(patterns), "rust", kw, env, stD);
    const restTys = xarRenderTypeListIn(tail(patterns), "rust", kw, env, stD, null);
    const tapp = ((restTys === null) ? tname : (tname + "<" + stringJoin(restTys, ", ") + ">"));
    const aitems = xarT15PjtrRustAssocImpls(assocs, env, stblIp, kw, null);
    const cs = xarImplCons(f);
    const stM = ((cs === null) ? stbl : mapPut(((stbl === null) ? new Map() : stbl), "__outer_tparams", cs));
    const mitems = xarRenderImplRustItems(ds, env, stM, null);
    return ("// " + note + "\nimpl" + xarBrTgen(tvars, bounds, env, stbl, kw, "rust", null) + " " + tapp + " for " + selfTy + " {\n" + aitems + xarTrimTrailingBlank(mitems) + "}\n\n");
  } else {
    return ("// " + note + " (trait " + tname + " not declared in this unit)\n" + xarRenderImplBodies(renamed, env, stbl, "rust", null));
  }
}

/**
 * Split raw `:where` constraints into trait constraints `(Trait T...)` and equality constraints
 * `(= (Assoc T...) Target)`.
 */
// local
function xarT15PjtrSplitWhereCs(cs: unknown, trAcc: unknown, eqAcc: unknown): unknown {
  if ((!pairp(cs))) {
    return [reverse(trAcc), reverse(eqAcc)];
  } else {
    const c = head(cs);
    if ((pairp(c) && al_eq(head(c), sym("=")))) {
      return xarT15PjtrSplitWhereCs(tail(cs), trAcc, cons(c, eqAcc));
    } else {
      return xarT15PjtrSplitWhereCs(tail(cs), cons(c, trAcc), eqAcc);
    }
  }
}

/** Look up an explicit `(= proj Target)` equality constraint matching projection `proj`, or `nil`. */
// local
function xarT15PjtrFindEq(proj: unknown, eqCs: unknown): unknown {
  if ((!pairp(eqCs))) {
    return null;
  } else if (al_equal(head(tail(head(eqCs))), proj)) {
    return nth(2n, head(eqCs));
  } else {
    return xarT15PjtrFindEq(proj, tail(eqCs));
  }
}

/**
 * Compute rendered associated-type arguments and synthetic type parameters for one `:where` trait
 * constraint `(Trait T1 ... Tn)` in Py/JS/TS.
 */
// local
function xarT15PjtrDictAssocs(assocs: unknown, cargs: unknown, eqCs: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string, argAcc: unknown, synthAcc: unknown): unknown {
  if ((!pairp(assocs))) {
    return [reverse(argAcc), reverse(synthAcc)];
  } else {
    const aname = head(tail(head(assocs)));
    const proj = cons(aname, cargs);
    const eqty = xarT15PjtrFindEq(proj, eqCs);
    if (al_truthy(eqty)) {
      return xarT15PjtrDictAssocs(tail(assocs), cargs, eqCs, env, stbl, kw, lang, cons(xarRenderTypeIn(eqty, lang, kw, env, stbl), argAcc), synthAcc);
    } else {
      const synth = xarT15ProjectionParam(proj);
      return xarT15PjtrDictAssocs(tail(assocs), cargs, eqCs, env, stbl, kw, lang, cons(synth, argAcc), cons(synth, synthAcc));
    }
  }
}

/** Append elements of `xs` into `acc` only when not already present, preserving order. */
// local
function xarT15PjtrDedupAdd(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xarT15PjtrDedupAdd(tail(xs), (al_truthy(xarStrInListP(head(xs), acc)) ? acc : xarAppendFast(acc, [head(xs)])));
  }
}

/**
 * Build dictionary parameters `(__xar_w0 ...)` and synthetic projection type variables for `:where`
 * trait constraints on Py, JS, and TS.
 */
// local
function xarT15PjtrWhereDicts(trCs: unknown, eqCs: unknown, idx: bigint, env: unknown, stbl: unknown, kw: unknown, lang: string, pAcc: unknown, docAcc: unknown, synthAcc: unknown): unknown {
  if ((!pairp(trCs))) {
    return [reverse(pAcc), reverse(docAcc), synthAcc];
  } else {
    const c = head(trCs);
    const traw = al_str(head(c));
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tf = xarTraitFormOf(tkey, stbl);
    const tname = xarTraitPascalIn(traw, env, stbl, kw, lang);
    const cargs = tail(c);
    const targs = xarRenderTypeListIn(cargs, lang, kw, env, stbl, null);
    const assocs = ((tf === null) ? null : xarT15Assocs(tf));
    const wname = ("__xar_w" + al_str(idx));
    const [aargs, synths] = xarT15PjtrDictAssocs(assocs, cargs, eqCs, env, stbl, kw, lang, null, null);
    const allArgs = xarAppendFast(targs, aargs);
    const op = (al_equal(lang, "py") ? "[" : "<");
    const cl = (al_equal(lang, "py") ? "]" : ">");
    const dty = ((allArgs === null) ? tname : (tname + op + stringJoin(allArgs, ", ") + cl));
    const param = (al_equal(lang, "js") ? wname : (wname + ": " + dty));
    const doc = ("@param {" + dty + "} " + wname);
    return xarT15PjtrWhereDicts(tail(trCs), eqCs, al_wrap((idx + 1n)), env, stbl, kw, lang, cons(param, pAcc), cons(doc, docAcc), xarT15PjtrDedupAdd(synths, synthAcc));
  }
}

/** Build Rust `Elem = i64` equality bindings belonging to trait constraint `(Tr T1 ... Tn)`. */
// local
function xarT15PjtrRustEqBinds(assocs: unknown, cargs: unknown, eqCs: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(assocs))) {
    return reverse(acc);
  } else {
    const aname = head(tail(head(assocs)));
    const eqty = xarT15PjtrFindEq(cons(aname, cargs), eqCs);
    return xarT15PjtrRustEqBinds(tail(assocs), cargs, eqCs, env, stbl, kw, (
      al_truthy(eqty)
        ? cons(
          (xarPascalIdent(stringDowncase(al_str(aname)), kw) + " = " + xarRenderTypeIn(eqty, "rust", kw, env, xarStblRustDyn(stbl, "rust"))),
          acc
        )
        : acc
    ));
  }
}

/** Build the Rust ` where ...` clause for `:where` trait and associated-type equality constraints. */
// local
function xarT15PjtrRustWhere(trCs: unknown, eqCs: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): string {
  if ((!pairp(trCs))) {
    if ((acc === null)) {
      return "";
    } else {
      return (" where " + stringJoin(reverse(acc), ", "));
    }
  } else {
    const c = head(trCs);
    const traw = al_str(head(c));
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tf = xarTraitFormOf(tkey, stbl);
    const tname = xarTraitPascalIn(traw, env, stbl, kw, "rust");
    const cargs = tail(c);
    const stD = xarStblRustDyn(stbl, "rust");
    const a0Raw = head(cargs);
    const a0 = xarRenderTypeIn(a0Raw, "rust", kw, env, stD);
    const isTv = (
      symbolp(a0Raw) &&
      (al_bool((!(tpset === null))) && al_bool(tpset.has(stringDowncase(al_str(a0Raw)))))
    );
    const restTys = xarRenderTypeListIn(tail(cargs), "rust", kw, env, stD, null);
    const eqBinds = (
      (tf === null)
        ? null
        : xarT15PjtrRustEqBinds(xarT15Assocs(tf), cargs, eqCs, env, stbl, kw, null)
    );
    const targs = xarAppendFast(restTys, eqBinds);
    const tapp = ((targs === null) ? tname : (tname + "<" + stringJoin(targs, ", ") + ">"));
    const pred = (a0 + ": " + tapp + (al_truthy(isTv) ? " + Clone" : ""));
    return xarT15PjtrRustWhere(tail(trCs), eqCs, env, stbl, kw, tpset, cons(pred, acc));
  }
}

/** Append synthetic projection type parameters (`ElemC`) to an existing Python or TS generic header. */
// local
function xarT15PjtrAppendTgen(tgen: string, synths: unknown, lang: string): string {
  if ((synths === null)) {
    return tgen;
  } else {
    const op = (al_equal(lang, "py") ? "[" : "<");
    const cl = (al_equal(lang, "py") ? "]" : ">");
    const extra = stringJoin(synths, ", ");
    if ((al_len(tgen) === 0n)) {
      return (op + extra + cl);
    } else {
      return (al_sub(tgen, 0n, al_wrap((al_len(tgen) - 1n))) + ", " + extra + cl);
    }
  }
}

/** Prepend dictionary parameters `w-ps` before an existing rendered parameter list `pstr`. */
export function xarT15PjtrPrependParams(wPs: unknown, pstr: string): string {
  if ((wPs === null)) {
    return pstr;
  } else {
    const ws = stringJoin(wPs, ", ");
    if ((al_len(pstr) === 0n)) {
      return ws;
    } else {
      return (ws + ", " + pstr);
    }
  }
}

/** Return true when any parameter annotation in `params` uses a `(pair ...)` type. */
// local
function xarT15PjtrParamsPairP(params: unknown): boolean {
  if ((!pairp(params))) {
    return null;
  } else {
    const [_s, hasTy, ty] = xarSplitTypedItem(head(params));
    if ((al_truthy(hasTy) &&
      pairp(ty) &&
      symbolp(head(ty)) &&
      al_equal(stringDowncase(al_str(head(ty))), "pair"))) {
      return true;
    } else {
      return xarT15PjtrParamsPairP(tail(params));
    }
  }
}

/**
 * Compute Wave-T15 `:where` additions for `xar-render-defun-env-ex`: updated generic parameter
 * lists, leading dictionary parameters, JS JSDoc tags, Rust `where` clause, and param-typed `stbl`.
 */
export function xarT15PjtrDefunWhere(hdr: unknown, params: unknown, env: unknown, stbl: unknown, lang: string, kw: unknown, tgenPy: string, tgenTs: string, tpset: unknown): unknown {
  const wcs = xarT15Where(hdr);
  const stbl2 = (
    (al_equal(lang, "ts") ||
      (!(wcs === null)) ||
      (al_equal(lang, "rust") && (!(stbl === null)) && stbl.has("__in_trait_impl")) ||
      al_truthy(xarT15PjtrParamsPairP(params)))
      ? xarStblWithParamTys(stbl, params)
      : stbl
  );
  if ((wcs === null)) {
    return [tgenPy, tgenTs, null, null, "", stbl2];
  } else {
    const [trCs, eqCs] = xarT15PjtrSplitWhereCs(wcs, null, null);
    if (al_equal(lang, "rust")) {
      return [tgenPy, tgenTs, null, null, xarT15PjtrRustWhere(trCs, eqCs, env, stbl2, kw, tpset, null), stbl2];
    } else {
      const [wPs, wDocs, synths] = xarT15PjtrWhereDicts(trCs, eqCs, 0n, env, stbl2, kw, lang, null, null, null);
      return [xarT15PjtrAppendTgen(tgenPy, synths, "py"), xarT15PjtrAppendTgen(tgenTs, synths, "ts"), wPs, ((synths === null) ? wDocs : cons(("@template " + stringJoin(synths, ", ")), wDocs)), "", stbl2];
    }
  }
}

/** Render a witness expression for Python, JS, or TS from a 6/7-slot T15 call metadata list. */
export function xarT15PjtrWitnessExpr(meta: unknown, env: unknown, stbl: unknown, lang: string): string {
  const trait = nth(0n, meta);
  const patterns = nth(1n, meta);
  const implTypes = nth(3n, meta);
  const dict_2 = nth(4n, meta);
  if ((!(dict_2 === null))) {
    return al_str(dict_2);
  } else {
    const kw = xarEnvKw(env);
    const wname = xarT15PjtrWitnessName(al_str(trait), patterns, env, stbl, kw, lang);
    if ((implTypes === null)) {
      return wname;
    } else if (al_equal(lang, "py")) {
      return wname;
    } else if (al_equal(lang, "js")) {
      return (wname + "()");
    } else {
      return (wname + "<" + stringJoin(xarRenderTypeListIn(implTypes, "ts", kw, env, stbl, null), ", ") + ">()");
    }
  }
}

/**
 * Coerce Rust arguments for a T15 trait method call: `.to_string()` on string literals matching
 * `String`, and `.clone()` only on bare bounded type-parameter identifiers (not projections).
 */
// local
function xarT15PjtrRustCallArgs(rawArgs: unknown, vals: unknown, isScoped: boolean, stbl: unknown, acc: unknown): XarStrlist {
  if ((!pairp(vals))) {
    return reverse(acc);
  } else {
    const v = head(vals);
    const hasR = pairp(rawArgs);
    const r = (al_truthy(hasR) ? head(rawArgs) : null);
    const rty = (al_truthy(hasR) ? xarInferArgTy(r, stbl) : null);
    const tpset = xarEffTpset(null, stbl);
    const isTp = (
      symbolp(rty) &&
      (al_bool((!(tpset === null))) && al_bool(tpset.has(stringDowncase(al_str(rty)))))
    );
    const out = ((al_truthy(hasR) && stringp(r)) ? (v + ".to_string()") : ((al_truthy(isScoped) && al_truthy(xarIdentLikeP(v)) && al_truthy(xarTyIsFnP(rty))) ? ("&" + v) : ((al_truthy(isScoped) && al_truthy(xarIdentLikeP(v)) && al_truthy(isTp)) ? (v + ".clone()") : v)));
    return xarT15PjtrRustCallArgs((al_truthy(hasR) ? tail(rawArgs) : null), tail(vals), isScoped, stbl, cons(out, acc));
  }
}

/**
 * Render `(__xar_t15_call meta method arg...)` as `<Witness>.<method>(...)` in Py/JS/TS or
 * `<SelfTy as Trait<...>>::<method>(...)` in Rust.
 */
export function xarT15PjtrCall(args: unknown, env: unknown, stbl: unknown, lang: string): string {
  const meta = head(args);
  const method = head(tail(args));
  const margs = tail(tail(args));
  const kw = xarEnvKw(env);
  const mnm = xarSanitizeIdent(al_str(method), lang, kw);
  const vals0 = xarRenderExprList(margs, env, stbl, lang, null);
  if (al_equal(lang, "rust")) {
    const trait = nth(0n, meta);
    const tuple_2 = nth(2n, meta);
    const isScoped = al_bool((!(nth(4n, meta) === null)));
    const stD = xarStblRustDyn(stbl, "rust");
    const t0 = xarRenderTypeIn(head(tuple_2), "rust", kw, env, stD);
    const trest = xarRenderTypeListIn(tail(tuple_2), "rust", kw, env, stD, null);
    const tname = xarTraitPascalIn(al_str(trait), env, stbl, kw, "rust");
    const tapp = ((trest === null) ? tname : (tname + "<" + stringJoin(trest, ", ") + ">"));
    const vals = xarT15PjtrRustCallArgs(margs, vals0, isScoped, stbl, null);
    return xarFmtDelim(
      ("<" + t0 + " as " + tapp + ">::" + mnm + "("),
      ")",
      vals,
      xarLangUnit("rust"),
      null,
      100n
    );
  } else {
    const wexpr = xarT15PjtrWitnessExpr(meta, env, stbl, lang);
    return xarFmtDelim((wexpr + "." + mnm + "("), ")", vals0, xarLangUnit(lang), null, 100n);
  }
}

/**
 * Render `(__xar_t15_generic fn (meta...) arg...)` by injecting resolved witness expressions before
 * the call's original arguments.
 */
export function xarT15PjtrGeneric(args: unknown, env: unknown, stbl: unknown, lang: string): string {
  const fnSym = head(args);
  const infos = head(tail(args));
  const cargs = tail(tail(args));
  const fnStr = xarEnvLookupInOpt(al_str(fnSym), env, stbl, lang, null);
  const wstrs = xarMapList(
    infos,
    ((m) => {
      return xarT15PjtrWitnessExpr(m, env, stbl, lang);
    })
  );
  const astrs = xarRenderExprList(cargs, env, stbl, lang, null);
  return xarFmtDelim((fnStr + "("), ")", xarAppendFast(wstrs, astrs), xarLangUnit(lang), null, 100n);
}

/** Resolve a record type or alias to `(sorted-fields open-p row unique)` expanding aliases up to depth 8. */
// local
function xarT15PjtrRecInfo(ty: unknown, env: unknown, stbl: unknown): unknown {
  const rt = ((al_truthy(stbl) && symbolp(ty)) ? xarExpandTyAlias(ty, env, stbl, 8n) : ty);
  return xarT15RecordInfo(rt, env, stbl);
}

/** Seed `:where`-constrained generic function names into `stbl` for Rust string-literal coercion. */
export function xarT15PjtrSeedRustStbl(forms: unknown, stbl: unknown): unknown {
  return xarT15PjtrSeedRustLoop(forms, "", ((stbl === null) ? new Map() : stbl));
}

/** Walk top-level and module defs recording `__t15_wfn_<k>` for every `:where`-constrained function. */
// local
function xarT15PjtrSeedRustLoop(forms: unknown, scope: string, stbl: unknown): unknown {
  if ((!pairp(forms))) {
    return stbl;
  } else {
    const f = head(forms);
    const hn = ((pairp(f) && symbolp(head(f))) ? stringDowncase(al_str(head(f))) : "");
    const st2 = ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f)))) ? (() => {
      const ns = (
        al_equal(scope, "")
          ? stringDowncase(al_str(head(tail(f))))
          : (scope + "/" + stringDowncase(al_str(head(tail(f)))))
      );
      return xarT15PjtrSeedRustLoop(tail(tail(f)), ns, stbl);
    })() : (((al_truthy(xarStrEq2(hn, "def", "def-")) || al_truthy(xarStrEq2(hn, "defun", "defun-local"))) &&
      pairp(tail(tail(f))) &&
      al_truthy(xarFnHdrP(head(tail(f)))) &&
      al_truthy(xarT15Where(head(tail(f))))) ? (() => {
      const nm = stringDowncase(al_str(head(head(tail(f)))));
      const k = (al_equal(scope, "") ? nm : (scope + "/" + nm));
      return mapPut(stbl, ("__t15_wfn_" + k), true);
    })() : stbl));
    return xarT15PjtrSeedRustLoop(tail(forms), scope, st2);
  }
}

/** Return true when `raw-hd` resolves to a `:where`-constrained generic function in `stbl`. */
export function xarT15PjtrRustWhereFnP(rawHd: string, env: unknown, stbl: unknown): boolean {
  if ((stbl === null)) {
    return null;
  } else {
    const low = stringDowncase(rawHd);
    const cm = ((env === null) ? null : xarEnvCurmod(env));
    return (
      (al_bool((!(cm === null))) && al_bool(stbl.has(("__t15_wfn_" + cm + "/" + low)))) ||
      al_bool(stbl.has(("__t15_wfn_" + low)))
    );
  }
}

/**
 * Seed function parameter and return type annotations into `stbl` for TypeScript record-type
 * inference across function calls and row-preserving updates.
 */
export function xarT15PjtrSeedTsStbl(forms: unknown, stbl: unknown): unknown {
  return xarT15PjtrSeedTsLoop(forms, "", ((stbl === null) ? new Map() : stbl));
}

/** Walk top-level and inline-module definitions to record `__t15_fn_ret_<k>` and `__t15_fn_ps_<k>`. */
// local
function xarT15PjtrSeedTsLoop(forms: unknown, scope: string, stbl: unknown): unknown {
  if ((!pairp(forms))) {
    return stbl;
  } else {
    const f = head(forms);
    const hn = ((pairp(f) && symbolp(head(f))) ? stringDowncase(al_str(head(f))) : "");
    const st2 = ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f)))) ? (() => {
      const ns = (
        al_equal(scope, "")
          ? stringDowncase(al_str(head(tail(f))))
          : (scope + "/" + stringDowncase(al_str(head(tail(f)))))
      );
      return xarT15PjtrSeedTsLoop(tail(tail(f)), ns, stbl);
    })() : (((al_truthy(xarStrEq2(hn, "def", "def-")) || al_truthy(xarStrEq2(hn, "defun", "defun-local"))) &&
      pairp(tail(tail(f))) &&
      al_truthy(xarFnHdrP(head(tail(f))))) ? (() => {
      const hdr = head(tail(f));
      const nm = stringDowncase(al_str((pairp(hdr) ? head(hdr) : hdr)));
      const k = (al_equal(scope, "") ? nm : (scope + "/" + nm));
      const ps = xarMapList(
        xarStripRestMarker(nth(2n, f), null),
        ((p) => {
          const [_n, _h, ty] = xarSplitTypedItem(p);
          return ty;
        })
      );
      const rest = tail(tail(tail(f)));
      const rt = ((pairp(rest) && al_eq(head(rest), sym("->")) && pairp(tail(rest))) ? head(tail(rest)) : null);
      if (al_truthy(rt)) {
        return mapPut(mapPut(stbl, ("__t15_fn_ret_" + k), rt), ("__t15_fn_ps_" + k), ps);
      } else {
        return stbl;
      }
    })() : stbl));
    return xarT15PjtrSeedTsLoop(tail(forms), scope, st2);
  }
}

/**
 * Track `let`/`let*`/`par-let` binding types in `stbl` for TypeScript (extending the Rust-only
 * `xar-stbl-let-tys` helper so record-typed locals propagate to `(get ...)` call sites).
 */
export function xarT15PjtrLetTys(stbl: unknown, bnds: unknown, isStar: boolean, env: unknown, lang: string): unknown {
  if ((al_equal(lang, "ts") && (!(stbl === null)))) {
    if (al_truthy(isStar)) {
      return xarT15PjtrLetstarTysLoop(bnds, env, stbl);
    } else {
      const vt = al_map_get_or(stbl, "__cur_var_tys", new Map());
      return mapPut(stbl, "__cur_var_tys", xarT15PjtrLetTysLoop(bnds, env, stbl, vt));
    }
  } else {
    return xarStblLetTys(stbl, bnds, isStar, lang);
  }
}

/** Update `__cur_var_tys` in parallel for TS `let`/`par-let` bindings using record-aware inference. */
// local
function xarT15PjtrLetTysLoop(bnds: unknown, env: unknown, outerStbl: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return acc;
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const ity = (al_truthy(hasTy) ? ty : xarT15PjtrInferTy(rhs, env, outerStbl));
    return xarT15PjtrLetTysLoop(tail(bnds), env, outerStbl, mapPut(acc, stringDowncase(al_str(sym_2)), ity));
  }
}

/** Update `__cur_var_tys` sequentially for TS `let*` bindings using record-aware inference. */
// local
function xarT15PjtrLetstarTysLoop(bnds: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(bnds))) {
    return stbl;
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const ity = (al_truthy(hasTy) ? ty : xarT15PjtrInferTy(rhs, env, stbl));
    const vt = al_map_get_or(stbl, "__cur_var_tys", new Map());
    const st2 = mapPut(stbl, "__cur_var_tys", mapPut(vt, stringDowncase(al_str(sym_2)), ity));
    return xarT15PjtrLetstarTysLoop(tail(bnds), env, st2);
  }
}

/** Track `mv-let`/`bind` binding types in `stbl` for TypeScript alongside Rust. */
export function xarT15PjtrMvletTys(stbl: unknown, vars: unknown, prod: unknown, lang: string): unknown {
  if ((al_equal(lang, "ts") && (!(stbl === null)) && al_truthy(xarProperListP(vars)))) {
    const vals = ((pairp(prod) && symbolp(head(prod)) && al_equal(stringDowncase(al_str(head(prod))), "values")) ? tail(prod) : ((pairp(vars) && (tail(vars) === null)) ? [prod] : null));
    const vt = al_map_get_or(stbl, "__cur_var_tys", new Map());
    return mapPut(stbl, "__cur_var_tys", xarStblMvletTysLoop(vars, vals, stbl, vt));
  } else {
    return xarStblMvletTys(stbl, vars, prod, lang);
  }
}

/** Track lambda parameter types in `stbl` for TypeScript alongside Rust. */
export function xarT15PjtrLambdaTys(stbl: unknown, params: unknown, lang: string): unknown {
  if ((al_equal(lang, "ts") && (!(stbl === null)))) {
    return xarStblWithParamTys(stbl, params);
  } else {
    return xarStblLambdaTys(stbl, params, lang);
  }
}

/** Match a row-polymorphic function return against an actual argument sharing the same row variable. */
// local
function xarT15PjtrRowRet(rty: unknown, formalPs: unknown, actualArgs: unknown, env: unknown, stbl: unknown): unknown {
  const rinfo = xarT15PjtrRecInfo(rty, env, stbl);
  if ((al_truthy(rinfo) && al_truthy(nth(2n, rinfo)))) {
    const rv = stringDowncase(al_str(nth(2n, rinfo)));
    return xarT15PjtrRowRetLoop(formalPs, actualArgs, rv, rty, env, stbl);
  } else {
    return rty;
  }
}

/** Scan formal/actual parameter pairs to inherit a concrete record type when row variables match. */
// local
function xarT15PjtrRowRetLoop(fps: unknown, args: unknown, rv: string, fallback: unknown, env: unknown, stbl: unknown): unknown {
  if (((!pairp(fps)) || (!pairp(args)))) {
    return fallback;
  } else {
    const pinfo = xarT15PjtrRecInfo(head(fps), env, stbl);
    if ((al_truthy(pinfo) &&
      al_truthy(nth(2n, pinfo)) &&
      al_equal(stringDowncase(al_str(nth(2n, pinfo))), rv))) {
      const aty = xarT15PjtrInferTy(head(args), env, stbl);
      if ((al_truthy(aty) && al_truthy(xarT15PjtrRecInfo(aty, env, stbl)))) {
        return aty;
      } else {
        return fallback;
      }
    } else {
      return xarT15PjtrRowRetLoop(tail(fps), tail(args), rv, fallback, env, stbl);
    }
  }
}

/**
 * Infer the raw Alien type of an expression for TS record accessor dispatch, handling variables,
 * seeded function returns, row-preserving calls, `put`/`del`, nested `get`, and `if`/`progn`.
 */
// local
function xarT15PjtrInferTy(e: unknown, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else if ((pairp(e) && symbolp(head(e)))) {
    const hn = stringDowncase(al_str(head(e)));
    const args = tail(e);
    if (al_equal(hn, "__xar_t15_call")) {
      return nth(5n, head(tail(e)));
    } else if (((al_truthy(xarStrEq2(hn, "put", "map-put")) || al_truthy(xarStrEq2(hn, "del", "map-del"))) &&
      pairp(args))) {
      return xarT15PjtrInferTy(head(args), env, stbl);
    } else if ((al_truthy(xarStrEq2(hn, "get", "map-get")) && pairp(args) && pairp(tail(args)))) {
      const mty = xarT15PjtrInferTy(head(args), env, stbl);
      const info = (al_truthy(mty) ? xarT15PjtrRecInfo(mty, env, stbl) : null);
      const k = head(tail(args));
      if ((al_truthy(info) &&
        pairp(k) &&
        al_eq(head(k), sym("quote")) &&
        pairp(tail(k)) &&
        symbolp(head(tail(k))))) {
        const fld = xarT15RecordField(info, head(tail(k)));
        if (al_truthy(fld)) {
          return xarT15RecordFieldType(fld);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((al_equal(hn, "if") && pairp(args) && pairp(tail(args)))) {
      return al_or(
        xarT15PjtrInferTy(head(tail(args)), env, stbl),
        () => (pairp(tail(tail(args))) ? xarT15PjtrInferTy(head(tail(tail(args))), env, stbl) : null)
      );
    } else if ((al_equal(hn, "progn") && pairp(args))) {
      return xarT15PjtrInferTy(xarListLast(args), env, stbl);
    } else {
      const cm = ((env === null) ? null : xarEnvCurmod(env));
      const k1 = ((cm === null) ? hn : (cm + "/" + hn));
      const rt = al_or(
        (stbl.get(("__t15_fn_ret_" + k1)) ?? null),
        () => (stbl.get(("__t15_fn_ret_" + hn)) ?? null)
      );
      const ps = al_or(
        (stbl.get(("__t15_fn_ps_" + k1)) ?? null),
        () => (stbl.get(("__t15_fn_ps_" + hn)) ?? null)
      );
      if (al_truthy(rt)) {
        return xarT15PjtrRowRet(rt, ps, args, env, stbl);
      } else {
        return xarT15Infer(e, stbl);
      }
    }
  } else {
    return xarT15Infer(e, stbl);
  }
}

/** Deterministic 8-hex FNV-1a hash used to name inline TS record accessors without collisions. */
// local
function xarT15PjtrFnvLoop(s: string, i: bigint, n: bigint, h: bigint): bigint {
  if ((i >= n)) {
    return h;
  } else {
    return xarT15PjtrFnvLoop(s, al_wrap((i + 1n)), n, (al_wrap(((h ^ al_at(s, i)) * 16777619n)) & 4294967295n));
  }
}

/** Format one 4-bit nibble as a lowercase hex digit. */
// local
function xarT15PjtrHex1(d: bigint): string {
  return al_sub("0123456789abcdef", d, al_wrap((d + 1n)));
}

/** Convert a 32-bit hash integer into an 8-character lowercase hex string. */
// local
function xarT15PjtrHex8(h: bigint, k: bigint, acc: unknown): string {
  if ((k <= 0n)) {
    return bytesConcat(acc);
  } else {
    return xarT15PjtrHex8((h >> 4n), al_wrap((k - 1n)), cons(xarT15PjtrHex1((h & 15n)), acc));
  }
}

/** Compute an 8-character lowercase hex digest for `s`. */
// local
function xarT15PjtrHash8(s: string): string {
  return xarT15PjtrHex8(xarT15PjtrFnvLoop(s, 0n, al_len(s), 2166136261n), 8n, null);
}

/** Test whether a raw type expression mentions any active generic type variable in `tpset`. */
// local
function xarT15PjtrHasTvarP(ty: unknown, tpset: unknown): boolean {
  if ((tpset === null)) {
    return null;
  } else if (symbolp(ty)) {
    return al_bool(tpset.has(stringDowncase(al_str(ty))));
  } else if (pairp(ty)) {
    return al_or(xarT15PjtrHasTvarP(head(ty), tpset), () => xarT15PjtrHasTvarP(tail(ty), tpset));
  } else {
    return null;
  }
}

/**
 * Build the TS typed record accessor descriptor `#(inline-p name rec-ts key-str ret-ts nullable-p)`
 * for a `(get r ':k)` call, or `nil` when `r` is not a statically known record with declared `:k`.
 */
// local
function xarT15PjtrTsGetSpec(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return null;
  } else {
    const karg = head(tail(args));
    if ((!(pairp(karg) &&
      al_eq(head(karg), sym("quote")) &&
      pairp(tail(karg)) &&
      symbolp(head(tail(karg))) &&
      al_truthy(stringEqAt(al_str(head(tail(karg))), 0n, ":"))))) {
      return null;
    } else {
      const mty = xarT15PjtrInferTy(head(args), env, stbl);
      const info = (al_truthy(mty) ? xarT15PjtrRecInfo(mty, env, stbl) : null);
      const ksym = head(tail(karg));
      const fld = (al_truthy(info) ? xarT15RecordField(info, ksym) : null);
      if ((fld === null)) {
        return null;
      } else {
        const kw = xarEnvKw(env);
        const kstr = al_str(ksym);
        const klow = stringDowncase(kstr);
        const kstem0 = xarPascalIdent(al_sub(kstr, 1n, al_len(kstr)), kw);
        const kcoll = xarT15KstemCollP(head(info), klow, kstem0, kw);
        const kstem = (al_truthy(kcoll) ? (kstem0 + "_" + al_sub(xarT15PjtrHash8(klow), 0n, 4n)) : kstem0);
        const fty = xarT15RecordFieldType(fld);
        const opt = xarT15RecordOptionalP(fld);
        const isNull = (al_truthy(opt) ? opt : xarTyOptP(fty));
        const rt0 = xarRenderTypeIn(fty, "ts", kw, env, stbl);
        const retTs = (
          (al_truthy(opt) && (!al_truthy(xarTyOptP(fty))))
            ? (
              (al_truthy(xarStrContainsP(rt0, "=>")) && (!al_truthy(xarParenWrappedP(rt0))))
                ? ("(" + rt0 + ") | null")
                : (rt0 + " | null")
            )
            : rt0
        );
        const inMod = al_bool((!(xarEnvCurmod(env) === null)));
        const recTs = (
          (symbolp(mty) && (!al_truthy(inMod)))
            ? xarRenderTypeIn(mty, "ts", kw, env, stbl)
            : xarT15RenderRecord(mty, "ts", kw, env, stbl, null)
        );
        const tpset = xarEffTpset(null, stbl);
        const isGen = al_or(xarT15PjtrHasTvarP(fty, tpset), () => xarT15PjtrHasTvarP(mty, tpset));
        const nm0 = (
          (symbolp(mty) && (!al_truthy(inMod)))
            ? (xarSanitizeIdent(al_str(mty), "ts", kw) + "Get" + kstem)
            : ("alRec" + xarT15PjtrHash8((recTs + "|" + klow + "|" + retTs)) + "Get" + kstem)
        );
        const nm = xarT11Fresh(nm0, stbl);
        return [isGen, nm, recTs, kstr, retTs, isNull];
      }
    }
  }
}

/**
 * Render `(car x)` or `(cdr x)` using tuple indexing (`.0`/`.1` in Rust, `[0]`/`[1]` in Py/JS/TS)
 * when `x` is statically typed as `(pair ...)`, preserving legacy `head(...)`/`tail(...)` otherwise.
 */
export function xarT15PjtrRenderCarcdr(hn: string, arg: unknown, env: unknown, stbl: unknown, lang: string): string {
  const e = xarRenderExpr(arg, env, stbl, lang);
  const ty = xarInferArgTy(arg, stbl);
  const isPair = (pairp(ty) && (symbolp(head(ty)) && al_equal(stringDowncase(al_str(head(ty))), "pair")));
  if ((al_truthy(isPair) && al_equal(lang, "rust"))) {
    return (xarWrapRecv(e) + (al_equal(hn, "car") ? ".0" : ".1"));
  } else if (al_truthy(isPair)) {
    return (xarWrapRecv(e) + (al_equal(hn, "car") ? "[0]" : "[1]"));
  } else {
    return ((al_equal(hn, "car") ? "head(" : "tail(") + e + ")");
  }
}

/**
 * Render `(get m k)` / `(map-get m k)` across Python, JS, TypeScript, and Rust: TypeScript routes
 * statically known record reads through typed accessors, and JS/TS normalize missing keys to `null`.
 */
export function xarT15PjtrRenderGet(args: unknown, env: unknown, stbl: unknown, lang: string): string {
  const spec = (al_equal(lang, "ts") ? xarT15PjtrTsGetSpec(args, env, stbl) : null);
  if ((!(spec === null))) {
    const mstr = xarRenderExpr(head(args), env, stbl, "ts");
    if (al_truthy(al_at(spec, 0n))) {
      const accExpr = (xarWrapRecv(mstr) + ".get(sym(" + xarEscapeStr(al_at(spec, 3n)) + "))");
      if (al_truthy(al_at(spec, 5n))) {
        return ("((" + accExpr + " ?? null) as " + al_at(spec, 4n) + ")");
      } else {
        return ("(" + accExpr + " as " + al_at(spec, 4n) + ")");
      }
    } else {
      return (al_at(spec, 1n) + "(" + mstr + ")");
    }
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return ("(" + xarWrapRecv(xarRenderExpr(head(args), env, stbl, lang)) + ".get(" + xarRenderExpr(head(tail(args)), env, stbl, lang) + ") ?? null)");
  } else {
    return (xarWrapRecv(xarRenderExpr(head(args), env, stbl, lang)) + ".get(" + xarRenderExpr(head(tail(args)), env, stbl, lang) + ")");
  }
}

/** Emit one TypeScript typed record accessor function from its descriptor vector. */
// local
function xarT15PjtrFmtTsAccessor(spec: readonly unknown[]): string {
  const nm = al_at(spec, 1n);
  const recTs = al_at(spec, 2n);
  const kstr = al_at(spec, 3n);
  const retTs = al_at(spec, 4n);
  const isNull = al_at(spec, 5n);
  const getE = ("r.get(sym(" + xarEscapeStr(kstr) + "))");
  const body = (al_truthy(isNull) ? ("(" + getE + " ?? null) as " + retTs) : (getE + " as " + retTs));
  return ("function " + nm + "(r: " + recTs + "): " + retTs + " {\n  return " + body + ";\n}\n\n");
}

/** Walk a list of expressions collecting deduplicated TS typed record accessor descriptors. */
// local
function xarT15PjtrTsCollectList(xs: unknown, env: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return [seen, acc];
  } else {
    const [s1, a1] = xarT15PjtrTsCollectExpr(head(xs), env, stbl, seen, acc);
    return xarT15PjtrTsCollectList(tail(xs), env, stbl, s1, a1);
  }
}

/** Walk `let` / `let*` / `par-let` binding initializers while updating `stbl` identically to rendering. */
// local
function xarT15PjtrTsCollectLet(bnds: unknown, isStar: boolean, env: unknown, outer: unknown, cur: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return [cur, seen, acc];
  } else {
    const b = head(bnds);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const evalSt = (al_truthy(isStar) ? cur : outer);
    const [s1, a1] = xarT15PjtrTsCollectExpr(rhs, env, evalSt, seen, acc);
    const cur2 = xarT15PjtrLetTys(cur, [b], true, env, "ts");
    return xarT15PjtrTsCollectLet(tail(bnds), isStar, env, outer, cur2, s1, a1);
  }
}

/** Walk `cond` / `case` / `match` clauses collecting TS record accessors from guards and bodies. */
// local
function xarT15PjtrTsCollectClauses(cls: unknown, isCond: boolean, env: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return [seen, acc];
  } else {
    const c = head(cls);
    if ((!pairp(c))) {
      return xarT15PjtrTsCollectClauses(tail(cls), isCond, env, stbl, seen, acc);
    } else {
      const [s1, a1] = (al_truthy(isCond) ? xarT15PjtrTsCollectExpr(head(c), env, stbl, seen, acc) : [seen, acc]);
      const [s2, a2] = xarT15PjtrTsCollectList(tail(c), env, stbl, s1, a1);
      return xarT15PjtrTsCollectClauses(tail(cls), isCond, env, stbl, s2, a2);
    }
  }
}

/** Collect TS record accessor descriptors from one expression AST, matching `xar-t15-pjtr-render-get`. */
// local
function xarT15PjtrTsCollectExpr(e: unknown, env: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if (((!pairp(e)) || (!symbolp(head(e))))) {
    if (pairp(e)) {
      return xarT15PjtrTsCollectList(e, env, stbl, seen, acc);
    } else {
      return [seen, acc];
    }
  } else {
    const hn = stringDowncase(al_str(head(e)));
    const args = tail(e);
    if (al_truthy(xarStrEq2(hn, "quote", "quasiquote"))) {
      return [seen, acc];
    } else if ((al_truthy(xarStrEq2(hn, "get", "map-get")) && (xarProperListLen(args) === 2n))) {
      const spec = xarT15PjtrTsGetSpec(args, env, stbl);
      const add = (
        al_truthy(spec)
          ? (al_bool((!(al_truthy(al_at(spec, 0n))))) && al_bool((!(seen.has(al_at(spec, 1n))))))
          : null
      );
      const s1 = (al_truthy(add) ? mapPut(seen, al_at(spec, 1n), true) : seen);
      const a1 = (al_truthy(add) ? cons(spec, acc) : acc);
      return xarT15PjtrTsCollectList(args, env, stbl, s1, a1);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(args))) {
      const [st2, s1, a1] = xarT15PjtrTsCollectLet(head(args), al_equal(hn, "let*"), env, stbl, stbl, seen, acc);
      return xarT15PjtrTsCollectList(tail(args), env, st2, s1, a1);
    } else if ((al_truthy(xarStrEq2(hn, "bind", "mv-let")) && pairp(args) && pairp(tail(args)))) {
      const [s1, a1] = xarT15PjtrTsCollectExpr(head(tail(args)), env, stbl, seen, acc);
      const st2 = xarT15PjtrMvletTys(stbl, head(args), head(tail(args)), "ts");
      return xarT15PjtrTsCollectList(tail(tail(args)), env, st2, s1, a1);
    } else if ((al_truthy(xarStrEq2(hn, "lambda", "fn")) && pairp(args))) {
      const st2 = xarT15PjtrLambdaTys(stbl, head(args), "ts");
      return xarT15PjtrTsCollectList(tail(args), env, st2, seen, acc);
    } else if (al_equal(hn, "cond")) {
      return xarT15PjtrTsCollectClauses(args, true, env, stbl, seen, acc);
    } else if ((al_truthy(xarStrEq2(hn, "case", "match")) && pairp(args))) {
      const [s1, a1] = xarT15PjtrTsCollectExpr(head(args), env, stbl, seen, acc);
      return xarT15PjtrTsCollectClauses(tail(args), null, env, stbl, s1, a1);
    } else if (al_equal(hn, "__xar_t15_call")) {
      return xarT15PjtrTsCollectList(tail(tail(args)), env, stbl, seen, acc);
    } else if (al_equal(hn, "__xar_t15_generic")) {
      return xarT15PjtrTsCollectList(tail(tail(args)), env, stbl, seen, acc);
    } else {
      return xarT15PjtrTsCollectList(args, env, stbl, seen, acc);
    }
  }
}

/** Collect TS record accessors from one `def`/`def-`/`defun`/`defun-local` body under its param types. */
// local
function xarT15PjtrTsCollectDef(f: unknown, env: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  const [_fs, _fr, tparams0] = xarSplitFnHdr(head(tail(f)));
  const [tparams, _ev] = xarPartitionTparams(tparams0);
  const [_tvs, tpset] = xarDisambigTparams(tparams, xarEnvKw(env), null);
  const st1 = xarStblWithParamTys(xarStblWithTpset(stbl, tpset), nth(2n, f));
  const rest = tail(tail(tail(f)));
  const body = ((pairp(rest) && al_eq(head(rest), sym("->")) && pairp(tail(rest))) ? tail(tail(rest)) : rest);
  return xarT15PjtrTsCollectList(body, env, st1, seen, acc);
}

/** Collect TS record accessors across top-level forms, inline modules, and impl member bodies. */
// local
function xarT15PjtrTsCollectForms(forms: unknown, env: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return [seen, acc];
  } else {
    const f = head(forms);
    const hn = ((pairp(f) && symbolp(head(f))) ? stringDowncase(al_str(head(f))) : "");
    const [s1, a1] = ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f)))) ? (() => {
  const cm = xarEnvCurmod(env);
  const nm = stringDowncase(al_str(head(tail(f))));
  const nmod = ((cm === null) ? nm : (cm + "/" + nm));
  const menv = xarEnvWithMod(env, nmod, xarEnvAliases(env), xarEnvUnqual(env));
  return xarT15PjtrTsCollectForms(tail(tail(f)), menv, stbl, seen, acc);
})() : (((al_truthy(xarStrEq2(hn, "def", "def-")) || al_truthy(xarStrEq2(hn, "defun", "defun-local"))) &&
  pairp(tail(tail(f))) &&
  al_truthy(xarFnHdrP(head(tail(f))))) ? xarT15PjtrTsCollectDef(f, env, stbl, seen, acc) : (al_truthy(xarImplFormP(f)) ? xarT15PjtrTsCollectForms(xarImplMembers(f), env, stbl, seen, acc) : ((al_truthy(xarTraitFormP(f)) ||
  al_truthy(xarStrEq2(hn, "struct", "defstruct")) ||
  al_truthy(xarStrEq2(hn, "data", "type")) ||
  al_truthy(xarStrEq2(hn, "import", "export"))) ? [seen, acc] : xarT15PjtrTsCollectExpr(f, env, stbl, seen, acc)))));
    return xarT15PjtrTsCollectForms(tail(forms), env, stbl, s1, a1);
  }
}

/** Emit all deduplicated TypeScript typed record accessor functions needed by `forms`. */
export function xarT15PjtrTsAccessors(forms: unknown, env: unknown, stbl: unknown): string {
  const [_seen, specs] = xarT15PjtrTsCollectForms(forms, env, stbl, new Map(), null);
  if ((specs === null)) {
    return "";
  } else {
    return bytesConcat(xarMapList(reverse(specs), xarT15PjtrFmtTsAccessor));
  }
}

/** Scan `body` for `Protocol[...]` clauses and collect the distinct TypeVar names they reference. */
// local
function xarT15PjtrPyProtoTvarsLoop(body: string, pos: bigint, acc: unknown): unknown {
  const i = stringFind(body, "Protocol[", pos);
  if ((i < 0n)) {
    return acc;
  } else {
    const j = stringFind(body, "]", al_wrap((i + 9n)));
    if ((j < 0n)) {
      return acc;
    } else {
      const inner = al_sub(body, al_wrap((i + 9n)), j);
      const parts = xarT15PjtrSplitCsv(inner, 0n, al_len(inner), 0n, null);
      return xarT15PjtrPyProtoTvarsLoop(body, al_wrap((j + 1n)), xarT15PjtrDedupAdd(parts, acc));
    }
  }
}

/** Strip leading ASCII whitespace from `s` so comma-separated Python TypeVar names never start with spaces. */
// local
function xarT15PjtrLtrim(s: string, i: bigint, n: bigint): string {
  if ((i >= n)) {
    return "";
  } else if ((al_at(s, i) <= 32n)) {
    return xarT15PjtrLtrim(s, al_wrap((i + 1n)), n);
  } else {
    return al_sub(s, i, n);
  }
}

/** Split a comma-separated identifier list (`"A, B, Elem"`) trimming spaces around each entry. */
// local
function xarT15PjtrSplitCsv(s: string, i: bigint, n: bigint, st: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    const tok = xarTrim(xarT15PjtrLtrim(al_sub(s, st, n), 0n, al_wrap((n - st))));
    return reverse(((al_len(tok) > 0n) ? cons(tok, acc) : acc));
  } else if ((al_at(s, i) === 44n)) {
    const tok = xarTrim(xarT15PjtrLtrim(al_sub(s, st, i), 0n, al_wrap((i - st))));
    return xarT15PjtrSplitCsv(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), ((al_len(tok) > 0n) ? cons(tok, acc) : acc));
  } else {
    return xarT15PjtrSplitCsv(s, al_wrap((i + 1n)), n, st, acc);
  }
}

/** Emit Python `TypeVar`, `Annotated`, `Any`, and T15 helpers only when referenced in `body`. */
// local
function xarT15PjtrPreludePy(body: string): string {
  const tvs = xarT15PjtrPyProtoTvarsLoop(body, 0n, null);
  const hasRec = xarStrContainsP(body, "Annotated[dict[");
  const hasT15 = ((!(tvs === null)) ? true : (al_truthy(hasRec) ? hasRec : xarStrContainsP(body, "__xar_w0")));
  const tvS = (
    (tvs === null)
      ? ""
      : ("from typing import TypeVar\n" + bytesConcat(
        xarMapList(
          tvs,
          ((v) => {
            return (v + " = TypeVar(\"" + v + "\")\n");
          })
        )
      ))
  );
  const annS = (al_truthy(hasRec) ? "from typing import Annotated, Any\n" : "");
  const mput = (
    (al_truthy(hasRec) &&
      al_truthy(xarStrContainsP(body, "map_put(")) &&
      (!(al_truthy(xarStrContainsP(body, "def map_put(")))))
      ? "def map_put(m, k, v): return {**m, k: v}\n"
      : ""
  );
  const mdel = (
    (al_truthy(hasRec) &&
      al_truthy(xarStrContainsP(body, "map_del(")) &&
      (!(al_truthy(xarStrContainsP(body, "def map_del(")))))
      ? "def map_del(m, k): return {kk: vv for kk, vv in m.items() if kk != k}\n"
      : ""
  );
  const consS = (
    (al_truthy(hasT15) &&
      al_truthy(xarStrContainsP(body, "cons(")) &&
      (!(al_truthy(xarStrContainsP(body, "def cons(")))))
      ? "def cons(a, b): return (a, b)\n"
      : ""
  );
  return (tvS + annS + mput + mdel + consS);
}

/** Emit TS `AlRecord<T>` alias and JS/TS T15 record/pair helpers only when referenced. */
// local
function xarT15PjtrPreludeJsts(body: string, isTs: boolean): string {
  const hasAlrec = (al_truthy(isTs) ? xarStrContainsP(body, "AlRecord<") : null);
  const hasRec = (
    al_truthy(hasAlrec)
      ? hasAlrec
      : al_or(
        (al_truthy(isTs) ? xarStrContainsP(body, "ReadonlyMap<unknown, unknown>") : null),
        () => ((!al_truthy(isTs)) ? xarStrContainsP(body, "Map<symbol, *>") : null)
      )
  );
  const hasT15 = (
    al_truthy(hasRec)
      ? hasRec
      : al_or(
        xarStrContainsP(body, "__xar_w0"),
        () => al_or(xarStrContainsP(body, "Object.freeze({"), () => xarStrContainsP(body, "export const "))
      )
  );
  const alrecS = (al_truthy(hasAlrec) ? "type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;\n" : "");
  const a = (al_truthy(isTs) ? ": any" : "");
  const mput = (
    (al_truthy(hasRec) &&
      al_truthy(xarStrContainsP(body, "mapPut(")) &&
      (!(al_truthy(xarStrContainsP(body, "function mapPut(")))))
      ? ("function mapPut(m" + a + ", k" + a + ", v" + a + ")" + a + " { const out = new Map(m); out.set(k, v); return out; }\n")
      : ""
  );
  const mdel = (
    (al_truthy(hasRec) &&
      al_truthy(xarStrContainsP(body, "mapDel(")) &&
      (!(al_truthy(xarStrContainsP(body, "function mapDel(")))))
      ? ("function mapDel(m" + a + ", k" + a + ")" + a + " { const out = new Map(m); out.delete(k); return out; }\n")
      : ""
  );
  const consS = (
    (al_truthy(hasT15) &&
      al_truthy(xarStrContainsP(body, "cons(")) &&
      (!(al_truthy(xarStrContainsP(body, "function cons")))))
      ? (
        al_truthy(isTs)
          ? "function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }\n"
          : "function cons(a, b) { return [a, b]; }\n"
      )
      : ""
  );
  return (alrecS + mput + mdel + consS);
}

/** Emit Rust T15 `cons` and `concat` helpers only when T15 traits/impls reference them. */
// local
function xarT15PjtrPreludeRust(body: string): string {
  const hasT15 = al_or(
    xarStrContainsP(body, " where "),
    () => al_or(xarStrContainsP(body, "> for "), () => xarStrContainsP(body, ">::"))
  );
  const consS = (
    (al_truthy(hasT15) &&
      al_truthy(xarStrContainsP(body, "cons(")) &&
      (!(al_truthy(xarStrContainsP(body, "fn cons")))))
      ? "fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }\n"
      : ""
  );
  const catS = (
    (al_truthy(hasT15) &&
      al_truthy(xarStrContainsP(body, "concat(")) &&
      (!(al_truthy(xarStrContainsP(body, "fn concat")))))
      ? "fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!(\"{}{}\", a.as_ref(), b.as_ref()) }\n"
      : ""
  );
  return (consS + catS);
}

/** Emit Wave-T15 target prelude additions needed by `body` (`AlRecord<T>`, Python `TypeVar`/`Annotated`/`Any`). */
export function xarT15PjtrPrelude(body: string, lang: string): string {
  if (al_equal(lang, "py")) {
    return xarT15PjtrPreludePy(body);
  } else if (al_equal(lang, "ts")) {
    return xarT15PjtrPreludeJsts(body, true);
  } else if (al_equal(lang, "js")) {
    return xarT15PjtrPreludeJsts(body, null);
  } else if (al_equal(lang, "rust")) {
    return xarT15PjtrPreludeRust(body);
  } else {
    return "";
  }
}

/** Format wrapped `(record ...)` / `(!record ...)` items with one field per line, keeping `&open [r]` together at the end. */
// local
function xarT15CompactRecordItems(items: unknown, col: bigint, sep: string, acc: unknown): string {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else if ((al_eq(head(items), sym("&open")) && pairp(tail(items)))) {
    return bytesConcat(reverse(cons((sep + "&open " + xarFmtCompactFlat(head(tail(items)))), acc)));
  } else {
    return xarT15CompactRecordItems(tail(items), col, sep, cons(xarFmtCompactNode(head(items), col), cons(sep, acc)));
  }
}

/** Emit the generic Go `alNarrow[T]` helper for typed record field reads and optional pointer wrapping. */
// local
function xarT15GoPreludeNarrow(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "alNarrow"(
      "func alNarrow[T any](x any) T {\n",
      "\tvar zero T\n",
      "\tif x == nil { return zero }\n",
      "\tif v, ok := x.(T); ok { return v }\n",
      "\tswitch any(zero).(type) {\n",
      "\tcase int64:\n",
      "\t\tif n, ok := x.(int); ok { return any(int64(n)).(T) }\n",
      "\t\tif p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }\n",
      "\tcase *int64:\n",
      "\t\tswitch n := x.(type) {\n",
      "\t\tcase int64: return any(&n).(T)\n",
      "\t\tcase int: v := int64(n); return any(&v).(T)\n",
      "\t\t}\n",
      "\tcase *string:\n",
      "\t\tif s, ok := x.(string); ok { return any(&s).(T) }\n",
      "\tcase *bool:\n",
      "\t\tif b, ok := x.(bool); ok { return any(&b).(T) }\n",
      "\tcase *float64:\n",
      "\t\tif f, ok := x.(float64); ok { return any(&f).(T) }\n",
      "\t}\n",
      "\treturn x.(T)\n",
      "}\n"
    ),
    "alSliceHeadOpt"(
      "func alSliceHeadOpt[T any](xs []T) *T {\n",
      "\tif len(xs) == 0 { return nil }\n",
      "\tv := xs[0]\n",
      "\treturn &v\n",
      "}\n"
    )
  );
}

