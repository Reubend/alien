// [Alien pure view (ts) | 143 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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

/** Report a representational gap instead of printing a call or pattern that cannot work. */
export function xarT18Unsupported(construct: string, lang: string): unknown {
  throw new Error(("render: " + construct + " is not supported in " + lang));
}

/** Recognize the new binding special forms in syntax and thread-step validation. */
export function xarT18BindingP(h: unknown): boolean {
  return (
    al_eq(h, sym("if-some")) ||
    (al_eq(h, sym("when-some")) || (al_eq(h, sym("if-match")) || al_eq(h, sym("when-match"))))
  );
}

/** Distinguish new pattern heads from ordinary calls and literals. */
// local
function xarT18HeadP(p: unknown): boolean {
  return (pairp(p) && (al_eq(head(p), sym("record")) || al_eq(head(p), sym(":"))));
}

/** Detect a new pattern even under an existing pattern constructor, excluding quoted data. */
// local
function xarT18PatternP(p: unknown): boolean {
  return (
    pairp(p)
      ? (
        (!(al_eq(head(p), sym("quote"))))
          ? al_or(xarT18HeadP(p), () => xarT18PatternListP(tail(p)))
          : null
      )
      : null
  );
}

/** Scan the children of a legacy compound pattern, never scanning quoted literals. */
// local
function xarT18PatternListP(ps: unknown): boolean {
  return (pairp(ps) ? al_or(xarT18PatternP(head(ps)), () => xarT18PatternListP(tail(ps))) : null);
}

/** Select the new lowering only for matches that use the new syntax. */
// local
function xarT18ClausesP(cs: unknown): boolean {
  return (
    pairp(cs)
      ? al_or((pairp(head(cs)) ? xarT18PatternP(caar(cs)) : null), () => xarT18ClausesP(tail(cs)))
      : null
  );
}

/** Check pattern heads, not arbitrary expression subtrees inside a clause. */
// local
function xarT18TopP(cs: unknown): boolean {
  return (
    pairp(cs)
      ? al_or((pairp(head(cs)) ? xarT18HeadP(caar(cs)) : null), () => xarT18TopP(tail(cs)))
      : null
  );
}

/** Index variant owners as well as nominal members so typed matches can mix declarations. */
// local
function xarT18Variants(vs: unknown, owner: unknown, index: ReadonlyMap<unknown, unknown>, acc: unknown): ReadonlyMap<unknown, unknown> {
  if ((!pairp(vs))) {
    return mapPut(index, ("data:" + al_str(owner)), reverse(acc));
  } else {
    const name = (pairp(head(vs)) ? caar(vs) : head(vs));
    return xarT18Variants(tail(vs), owner, mapPut(index, ("variant:" + al_str(name)), owner), cons(name, acc));
  }
}

/** Drop prior declaration keys for a type name when an inner module or generic header shadows it. */
// local
function xarT18ClearTypeKeys(acc: ReadonlyMap<unknown, unknown>, name: string): ReadonlyMap<unknown, unknown> {
  const ns = al_str(name);
  return mapDel(mapDel(mapDel(mapDel(acc, name), ("newtype:" + ns)), ("struct:" + ns)), ("data:" + ns));
}

/**
 * Keep raw aliases, newtypes, and nominal declarations available before target erasure; parameterized `data`
 * and `struct` headers index under their constructor name, while parameterized `type` and `newtype` clear keys.
 */
// local
function xarT18Aliases(forms: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const h = (pairp(f) ? head(f) : null);
    const raw = ((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null);
    const name = (
      (pairp(raw) &&
        (!(al_eq(h, sym("type")))) &&
        (!(al_eq(h, sym("newtype")))) &&
        symbolp(head(raw)))
        ? head(raw)
        : raw
    );
    return xarT18Aliases(tail(forms), ((al_eq(h, sym("type")) && symbolp(name) && pairp(tail(tail(f)))) ? mapPut(xarT18ClearTypeKeys(acc, name), name, nth(2n, f)) : ((al_eq(h, sym("type")) && pairp(raw) && symbolp(head(raw))) ? xarT18ClearTypeKeys(acc, head(raw)) : ((al_eq(h, sym("newtype")) && symbolp(name) && pairp(tail(tail(f)))) ? mapPut(xarT18ClearTypeKeys(acc, name), ("newtype:" + al_str(name)), nth(2n, f)) : ((al_eq(h, sym("newtype")) && pairp(raw) && symbolp(head(raw))) ? xarT18ClearTypeKeys(acc, head(raw)) : (((al_eq(h, sym("data")) || al_eq(h, sym("deftype"))) && symbolp(name)) ? xarT18Variants(tail(tail(f)), name, xarT18ClearTypeKeys(acc, name), null) : (((al_eq(h, sym("struct")) || al_eq(h, sym("defstruct"))) && symbolp(name)) ? mapPut(xarT18ClearTypeKeys(acc, name), ("struct:" + al_str(name)), true) : acc)))))));
  }
}

/** Detect typed fallthrough even when there is no new explicit pattern head. */
// local
function xarT18MixedP(cs: unknown, index: ReadonlyMap<unknown, unknown>, owner: unknown, hasNil: unknown): boolean {
  if ((!pairp(cs))) {
    return (al_truthy(owner) ? hasNil : null);
  } else {
    const pat = (pairp(head(cs)) ? caar(cs) : sym("_"));
    const name = (pairp(pat) ? head(pat) : pat);
    const hit = (symbolp(name) ? (index.get(("variant:" + al_str(name))) ?? null) : null);
    return al_or(
      (al_truthy(owner) ? (al_truthy(hit) ? al_bool((!(al_eq(owner, hit)))) : null) : null),
      () => xarT18MixedP(tail(cs), index, (al_truthy(owner) ? owner : hit), (al_truthy(hasNil) ? hasNil : al_bool((pat === null))))
    );
  }
}

/** Decide the fallthrough independently of whether nested syntax needs a new emitter. */
// local
function xarT18TypedP(cs: unknown, index: ReadonlyMap<unknown, unknown>): boolean {
  return al_or(xarT18TopP(cs), () => xarT18MixedP(cs, index, null, null));
}

/** Trigger lowering for new nested patterns and mixed ADT dispatch. */
// local
function xarT18MatchP(e: unknown, index: ReadonlyMap<unknown, unknown>): boolean {
  return (
    al_eq(head(e), sym("match"))
      ? al_or(xarT18ClausesP(tail(tail(e))), () => xarT18MixedP(tail(tail(e)), index, null, null))
      : null
  );
}

/** Reserve source spellings when allocating generated bindings. */
// local
function xarT18Fresh(used: ReadonlyMap<unknown, unknown>): string {
  return stringToSymbol(xarT15SkFreshNum("__xar_t18_tmp", al_len(used), used));
}

/** Assemble an Alien conditional, eliding only compile-time-constant tests. */
// local
function xarT18If(test: unknown, yes: unknown, no: unknown): unknown {
  if (al_eq(test, true)) {
    return yes;
  } else if ((test === null)) {
    return no;
  } else {
    return [sym("if"), test, yes, no];
  }
}

/** Preserve lexical scope with the existing let emitters, without empty host blocks. */
// local
function xarT18Let(bs: unknown, body: unknown): unknown {
  if ((bs === null)) {
    return body;
  } else {
    return [sym("let"), bs, body];
  }
}

/** Preserve multi-expression bodies and their final value. */
// local
function xarT18Body(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return cons(sym("progn"), xs);
  }
}

/** Seal internal forms with a raw map, which the source reader never inserts as an AST argument. */
// local
function xarT18Seal(head_2: unknown, operands: unknown): unknown {
  return cons(head_2, xarAppendFast(operands, [new Map()]));
}

/** Keep marker operands in the same positions as the target dispatcher expects. */
// local
function xarT18Op(head_2: unknown, ...operands: readonly unknown[]): unknown {
  return xarT18Seal(head_2, operands);
}

/** A source spelling alone is never sufficient to identify an internal renderer operation. */
// local
function xarT18SealedP(args: unknown): boolean {
  return (pairp(args) ? ((tail(args) === null) ? mapp(head(args)) : xarT18SealedP(tail(args))) : null);
}

/** Keep kind checks separate from ordinary user calls and host truthiness. */
// local
function xarT18Kind(ty: unknown, v: unknown): unknown {
  return xarT18Op(sym("__xar_t18_kind"), ty, v);
}

/** Build an ordered nominal union from the target-visible declared variant headers. */
// local
function xarT18NominalAny(names: unknown, v: unknown, acc: unknown): unknown {
  if ((names === null)) {
    if ((acc === null)) {
      return null;
    } else if ((tail(acc) === null)) {
      return head(acc);
    } else {
      return cons(sym("or"), reverse(acc));
    }
  } else {
    return xarT18NominalAny(tail(names), v, cons(xarT18Op(sym("__xar_t18_nominal"), head(names), v), acc));
  }
}

/** Drop a constant true from a structural conjunction without reordering its real tests. */
// local
function xarT18RealTests(tests: unknown, acc: unknown): unknown {
  if ((tests === null)) {
    return reverse(acc);
  } else if (al_eq(head(tests), true)) {
    return xarT18RealTests(tail(tests), acc);
  } else {
    return xarT18RealTests(tail(tests), cons(head(tests), acc));
  }
}

/** Combine short-circuit structural tests without emitting unary or redundant logical operators. */
// local
function xarT18All(tests: unknown): unknown {
  const xs = xarT18RealTests(tests, null);
  if ((xs === null)) {
    return true;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return cons(sym("and"), xs);
  }
}

/** Match a sequence of alternative type predicates, preserving their short-circuit order. */
// local
function xarT18TypeAny(ts: unknown, v: unknown, aliases: unknown, seen: unknown, lang: string, acc: unknown): unknown {
  if ((ts === null)) {
    if ((acc === null)) {
      return null;
    } else if ((tail(acc) === null)) {
      return head(acc);
    } else {
      return cons(sym("or"), reverse(acc));
    }
  } else {
    return xarT18TypeAny(tail(ts), v, aliases, seen, lang, cons(xarT18TypeTest(head(ts), v, aliases, seen, lang), acc));
  }
}

/** Emit a closed-record size check using presence rather than the truth value of fields. */
// local
function xarT18SizeTest(v: unknown, ps: unknown): unknown {
  return xarT18Seal(sym("__xar_t18_exact"), cons(v, ps));
}

/** Structural equality must not call a user definition named equal. */
// local
function xarT18Equal(a: unknown, b: unknown): unknown {
  return xarT18Op(sym("__xar_t18_equal"), a, b);
}

/** Validate/translate a record type's fields, only testing present optional fields. */
// local
function xarT18RecordType(fs: unknown, v: unknown, aliases: unknown, seen: unknown, lang: string, checks: unknown, counts: unknown): unknown {
  if ((!pairp(fs))) {
    return xarT18All(reverse(cons(xarT18SizeTest(v, counts), checks)));
  } else if (al_eq(head(fs), sym("&open"))) {
    return xarT18All(reverse(checks));
  } else if ((!(pairp(head(fs)) && pairp(tail(head(fs)))))) {
    return xarT18RecordType(tail(fs), v, aliases, seen, lang, checks, counts);
  } else {
    const f = head(fs);
    const key = [sym("quote"), head(f)];
    const opt = (al_eq(head(tail(f)), sym(":opt")) && pairp(tail(tail(f))));
    const has = xarT18Op(sym("__xar_t18_map_has"), v, key);
    const ty = (al_truthy(opt) ? nth(2n, f) : head(tail(f)));
    const test = xarT18TypeTest(ty, xarT18Op(sym("__xar_t18_map_get"), v, key), aliases, seen, lang);
    return xarT18RecordType(tail(fs), v, aliases, seen, lang, cons((al_truthy(opt) ? [sym("or"), [sym("not"), has], test] : [sym("and"), has, test]), checks), cons((al_truthy(opt) ? [sym("if"), has, 1n, 0n] : 1n), counts));
  }
}

/** True when a normalized primitive type name is provably disjoint from `str`/`string`/`slice` and `bool`/`boolean`. */
// local
function xarT18StrDisjointPrimP(nm: string): boolean {
  return (
    al_equal(nm, "nil") ||
    (
      al_equal(nm, "i64") ||
      (
        al_equal(nm, "fixnum") ||
        (
          al_equal(nm, "int") ||
          (
            al_equal(nm, "f64") ||
            (
              al_equal(nm, "float") ||
              (
                al_equal(nm, "f32") ||
                (
                  al_equal(nm, "num") ||
                  (
                    al_equal(nm, "number") ||
                    (
                      al_equal(nm, "sym") ||
                      (
                        al_equal(nm, "symbol") ||
                        (
                          al_equal(nm, "i64-vec") ||
                          (
                            al_equal(nm, "f64-vec") ||
                            (
                              al_equal(nm, "f32-vec") ||
                              (
                                al_equal(nm, "i32-vec") ||
                                (
                                  al_equal(nm, "u8-vec") ||
                                  (
                                    al_equal(nm, "map") ||
                                    (
                                      al_equal(nm, "vec") ||
                                      (
                                        al_equal(nm, "vector") ||
                                        (
                                          al_equal(nm, "pvec") ||
                                          (
                                            al_equal(nm, "list") ||
                                            (
                                              al_equal(nm, "pair") ||
                                              (
                                                al_equal(nm, "tuple") ||
                                                (al_equal(nm, "fn") || (al_equal(nm, "pid") || al_equal(nm, "future")))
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

/** True when a compound type head always builds a non-string runtime representation. */
// local
function xarT18StrDisjointHeadP(hn: string): boolean {
  return (
    al_equal(hn, "record") ||
    (
      al_equal(hn, "map") ||
      (
        al_equal(hn, "vec") ||
        (
          al_equal(hn, "vector") ||
          (
            al_equal(hn, "pvec") ||
            (
              al_equal(hn, "list") ||
              (
                al_equal(hn, "pair") ||
                (
                  al_equal(hn, "tuple") ||
                  (al_equal(hn, "fn") || (al_equal(hn, "pid") || al_equal(hn, "future")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Verify every alternative in a union type is provably disjoint from `str`. */
// local
function xarT18StrDisjointAllP(ts: unknown, aliases: ReadonlyMap<unknown, unknown>, fuel: bigint): boolean {
  if ((ts === null)) {
    return true;
  } else if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xarT18StrDisjointP(head(ts), aliases, fuel))) {
    return xarT18StrDisjointAllP(tail(ts), aliases, fuel);
  } else {
    return null;
  }
}

/**
 * Return `t` only when every runtime value in `raw-ty` provably cannot be a `str`/`string`/`slice`;
 * fails closed (`nil`) on `str`, `any`, unknown type variables, fuel exhaustion, or unrecognized forms.
 */
// local
function xarT18StrDisjointP(rawTy: unknown, aliases: ReadonlyMap<unknown, unknown>, fuel: bigint): boolean {
  if ((fuel <= 0n)) {
    return null;
  } else if ((rawTy === null)) {
    return true;
  } else if (symbolp(rawTy)) {
    const ns = al_str(rawTy);
    if (aliases.has(rawTy)) {
      return xarT18StrDisjointP((aliases.get(rawTy) ?? null), aliases, al_wrap((fuel - 1n)));
    } else if (aliases.has(("newtype:" + ns))) {
      return xarT18StrDisjointP((aliases.get(("newtype:" + ns)) ?? null), aliases, al_wrap((fuel - 1n)));
    } else if ((aliases.has(("struct:" + ns)) || aliases.has(("data:" + ns)))) {
      return true;
    } else {
      return xarT18StrDisjointPrimP(xarT18StTyName(rawTy));
    }
  } else if (pairp(rawTy)) {
    const hd = head(rawTy);
    if (al_eq(hd, sym("quote"))) {
      return (
        pairp(tail(rawTy)) &&
        (al_bool((tail(tail(rawTy)) === null)) && al_bool((!stringp(head(tail(rawTy))))))
      );
    } else if (al_eq(hd, sym("?"))) {
      return (
        pairp(tail(rawTy))
          ? (
            (tail(tail(rawTy)) === null)
              ? xarT18StrDisjointP(head(tail(rawTy)), aliases, al_wrap((fuel - 1n)))
              : null
          )
          : null
      );
    } else if (al_eq(hd, sym("or"))) {
      return (pairp(tail(rawTy)) ? xarT18StrDisjointAllP(tail(rawTy), aliases, al_wrap((fuel - 1n))) : null);
    } else if ((symbolp(hd) && (aliases.has(("struct:" + al_str(hd))) || aliases.has(("data:" + al_str(hd)))))) {
      return true;
    } else if ((symbolp(hd) && al_truthy(xarT18StrDisjointHeadP(xarT18StTyName(hd))))) {
      return true;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when expression `v` has a known static type in `aliases` that is provably disjoint from `str`. */
// local
function xarT18ValueStrDisjointP(v: unknown, aliases: ReadonlyMap<unknown, unknown>): boolean {
  const rawTy = xarT18ValueType(v, aliases);
  return ((!(rawTy === null)) ? xarT18StrDisjointP(rawTy, aliases, 24n) : null);
}

/** True when Swift or Kotlin tests `sym`/`symbol` on a value whose static type excludes `str`. */
// local
function xarT18SkSymDisjointP(ty: unknown, v: unknown, aliases: ReadonlyMap<unknown, unknown>, lang: string): boolean {
  return (
    (al_equal(lang, "swift") || al_equal(lang, "kotlin"))
      ? (
        al_truthy(xarStrEq2(xarT18StTyName(ty), "sym", "symbol"))
          ? xarT18ValueStrDisjointP(v, aliases)
          : null
      )
      : null
  );
}

/** Expand aliases and composite predicates before sending runtime kinds to target emitters. */
// local
function xarT18TypeTest(ty: unknown, v: unknown, aliases: ReadonlyMap<unknown, unknown>, seen: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  if (al_eq(ty, sym("any"))) {
    return true;
  } else if ((symbolp(ty) && aliases.has(ty))) {
    if (seen.has(ty)) {
      return xarT18Unsupported("recursive record type pattern", lang);
    } else {
      return xarT18TypeTest((aliases.get(ty) ?? null), v, aliases, mapPut(seen, ty, true), lang);
    }
  } else if ((symbolp(ty) && aliases.has(("data:" + al_str(ty))))) {
    return xarT18NominalAny((aliases.get(("data:" + al_str(ty))) ?? null), v, null);
  } else if ((symbolp(ty) && aliases.has(("struct:" + al_str(ty))))) {
    return xarT18Op(sym("__xar_t18_nominal"), ty, v);
  } else if ((!pairp(ty))) {
    if (al_truthy(xarT18SkSymDisjointP(ty, v, aliases, lang))) {
      return xarT18Op(sym("__xar_t18_sym_kind"), v);
    } else {
      return xarT18Kind(ty, v);
    }
  } else if (al_eq(head(ty), sym("quote"))) {
    return xarT18Equal(v, ty);
  } else if ((symbolp(head(ty)) && aliases.has(("data:" + al_str(head(ty)))))) {
    return xarT18NominalAny((aliases.get(("data:" + al_str(head(ty)))) ?? null), v, null);
  } else if ((symbolp(head(ty)) && aliases.has(("struct:" + al_str(head(ty)))))) {
    return xarT18Op(sym("__xar_t18_nominal"), head(ty), v);
  } else if (al_eq(head(ty), sym("?"))) {
    return [sym("or"), xarT18Kind(null, v), xarT18TypeTest(head(tail(ty)), v, aliases, seen, lang)];
  } else if (al_eq(head(ty), sym("or"))) {
    return xarT18TypeAny(tail(ty), v, aliases, seen, lang, null);
  } else if (al_eq(head(ty), sym("record"))) {
    return xarT18RecordType(tail(ty), v, aliases, seen, lang, [xarT18Kind(sym("map"), v)], null);
  } else if (al_eq(head(ty), sym("tuple"))) {
    return xarT18Kind(sym("vec"), v);
  } else if ((al_eq(head(ty), sym("map")) ||
    al_eq(head(ty), sym("vec")) ||
    al_eq(head(ty), sym("list")) ||
    al_eq(head(ty), sym("fn")) ||
    al_eq(head(ty), sym("pid")) ||
    al_eq(head(ty), sym("future")))) {
    return xarT18Kind(head(ty), v);
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty)), lang);
  }
}

/** Narrow a plain binder to a host representation only after the successful predicate. */
// local
function xarT18Narrow(ty: unknown, v: unknown): unknown {
  if ((al_eq(ty, sym("i64")) ||
    al_eq(ty, sym("fixnum")) ||
    al_eq(ty, sym("int")) ||
    al_eq(ty, sym("f64")) ||
    al_eq(ty, sym("str")))) {
    return xarT18Op(sym("__xar_t18_as"), ty, v);
  } else {
    return v;
  }
}

/** Narrow a typed-pattern binder, emitting the str-disjoint symbol narrow for Swift and Kotlin only on plain binders. */
// local
function xarT18NarrowFor(pat: unknown, ty: unknown, v: unknown, aliases: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  const base = xarT18BaseType(ty, aliases, 24n);
  if ((symbolp(pat) &&
    (!(pat === null)) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, sym("_")))) &&
    al_truthy(xarT18SkSymDisjointP(base, v, aliases, lang)))) {
    return xarT18Op(sym("__xar_t18_sym_as"), v);
  } else {
    return xarT18Narrow(ty, v);
  }
}

/** Match records and types recursively; each plan carries a pure test and ordered bindings. */
// local
function xarT18Plan(p: unknown, v: unknown, aliases: unknown, lang: string): unknown {
  if (al_eq(p, sym("_"))) {
    return [true, null];
  } else if ((p === null)) {
    return [xarT18Kind(null, v), null];
  } else if (al_eq(p, true)) {
    return [xarT18Equal(v, true), null];
  } else if (symbolp(p)) {
    return [true, [[p, v]]];
  } else if ((!pairp(p))) {
    return [xarT18Equal(v, p), null];
  } else if (al_eq(head(p), sym("quote"))) {
    return [xarT18Equal(v, p), null];
  } else if (al_eq(head(p), sym(":"))) {
    if ((!(xarProperListLen(p) === 3n))) {
      throw new Error(("Match error: type pattern expects (: pattern type), got " + formatSexp(p)));
    } else {
      const ty = nth(2n, p);
      const sub = xarT18Plan(head(tail(p)), xarT18NarrowFor(head(tail(p)), ty, v, aliases, lang), aliases, lang);
      return [xarT18All([xarT18TypeTest(ty, v, aliases, new Map(), lang), al_at(sub, 0n)]), al_at(sub, 1n)];
    }
  } else if (al_eq(head(p), sym("record"))) {
    return xarT18RecordPlan(tail(p), v, aliases, lang, new Map(), [xarT18Kind(sym("map"), v)], null, null);
  } else if (al_eq(head(p), sym("or"))) {
    return xarT18OrPlan(tail(p), v, aliases, lang, null);
  } else {
    return xarT18Unsupported(("nested pattern " + formatSexp(p)), lang);
  }
}

/** A default belongs to the whole arm and has no defined order inside an alternative. */
// local
function xarT18DefaultBindsP(bs: unknown): boolean {
  return (pairp(bs) ? al_or(nth(2n, head(bs)), () => xarT18DefaultBindsP(tail(bs))) : null);
}

/** Match refutable alternatives that bind nothing; binding alternatives need a selection slot. */
// local
function xarT18OrPlan(ps: unknown, v: unknown, aliases: unknown, lang: string, ts: unknown): unknown {
  if ((ps === null)) {
    if ((ts === null)) {
      throw new Error("Match error: invalid or-pattern");
    } else {
      return [cons(sym("or"), reverse(ts)), null];
    }
  } else if ((!pairp(ps))) {
    throw new Error("Match error: invalid or-pattern");
  } else {
    const p = xarT18Plan(head(ps), v, aliases, lang);
    const bs = al_at(p, 1n);
    if (al_truthy(xarT18DefaultBindsP(bs))) {
      throw new Error("Match error: record pattern defaults are not allowed inside an or pattern");
    } else if ((!(bs === null))) {
      return xarT18Unsupported("binding or pattern within a typed arm", lang);
    } else {
      return xarT18OrPlan(tail(ps), v, aliases, lang, cons(al_at(p, 0n), ts));
    }
  }
}

/** Decode a field without treating keys, type expressions, or defaults as pattern binders. */
// local
function xarT18Field(f: unknown): unknown {
  const n = xarProperListLen(f);
  const k = (pairp(f) ? head(f) : null);
  const ks = (symbolp(k) ? al_str(k) : "");
  const opt = (pairp(f) && (pairp(tail(f)) && al_eq(head(tail(f)), sym(":opt"))));
  if (((!pairp(f)) ||
    (n < 1n) ||
    (n > 4n) ||
    (al_truthy(opt) && (n < 3n)) ||
    ((!al_truthy(opt)) && (n > 2n)))) {
    throw new Error(("Match error: malformed record field pattern " + formatSexp(f) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
  } else if ((!((al_len(ks) > 1n) && al_truthy(stringEqAt(ks, 0n, ":"))))) {
    throw new Error(("Match error: record pattern key must be a keyword symbol, got " + formatSexp(k)));
  } else {
    const dflt = al_bool((n === 4n));
    const pat = ((n === 1n) ? stringToSymbol(al_sub(ks, 1n, al_len(ks))) : (al_truthy(opt) ? nth(2n, f) : head(tail(f))));
    if ((al_truthy(dflt) && (!((pat === null) || symbolp(pat))))) {
      throw new Error(("Match error: record pattern default for " + ks + " needs a binder or _ (a refutable pattern cannot follow a default)"));
    } else if (((al_truthy(dflt) || (n === 1n)) &&
      (al_eq(pat, true) || (pat === null) || (symbolp(pat) && al_equal(al_str(pat), "nil"))))) {
      throw new Error(("Match error: record pattern pun " + formatSexp(f) + " cannot bind " + ((pat === null) ? "nil" : al_str(pat)) + "; write (" + ks + " name)"));
    } else {
      return [k, pat, opt, dflt, (al_truthy(dflt) ? nth(3n, f) : null)];
    }
  }
}

/** Retain local parameter annotations for native fields that would otherwise erase to host `any`. */
// local
function xarT18Parameters(ps: unknown, index: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((!pairp(ps))) {
    return index;
  } else {
    const p = head(ps);
    return xarT18Parameters(tail(ps), ((pairp(p) && symbolp(head(p))) ? mapPut(index, ("value:" + al_str(head(p))), head(tail(p))) : (symbolp(p) ? mapPut(index, ("value:" + al_str(p)), null) : index)));
  }
}

/** Chase raw aliases independently of the types rendered into host signatures. */
// local
function xarT18BaseType(ty: unknown, index: ReadonlyMap<unknown, unknown>, fuel: bigint): unknown {
  if (((fuel > 0n) && symbolp(ty) && index.has(ty))) {
    return xarT18BaseType((index.get(ty) ?? null), index, al_wrap((fuel - 1n)));
  } else {
    return ty;
  }
}

/** Find a declared field type; `any` means that the declaration cannot narrow this key. */
// local
function xarT18FieldType(raw: unknown, key: unknown, index: ReadonlyMap<unknown, unknown>): unknown {
  const ty = xarT18BaseType(raw, index, 24n);
  if ((pairp(ty) && al_eq(head(ty), sym("record")))) {
    return xarT18FieldTypeLoop(tail(ty), key);
  } else if ((pairp(ty) && al_eq(head(ty), sym("map")))) {
    return nth(2n, ty);
  } else if ((pairp(ty) && al_eq(head(ty), sym("?")))) {
    return xarT18FieldType(head(tail(ty)), key, index);
  } else if ((pairp(ty) && al_eq(head(ty), sym("or")))) {
    return xarT18FieldTypeUnion(tail(ty), key, index, null);
  } else {
    return sym("any");
  }
}

/** Search record fields, distinguishing impossible keys in closed records from unknown open rows. */
// local
function xarT18FieldTypeLoop(fs: unknown, key: unknown): unknown {
  if ((!pairp(fs))) {
    return null;
  } else if (al_eq(head(fs), sym("&open"))) {
    return sym("any");
  } else if ((!(pairp(head(fs)) && pairp(tail(head(fs)))))) {
    return sym("any");
  } else if (al_eq(caar(fs), key)) {
    if ((al_eq(head(tail(head(fs))), sym(":opt")) && pairp(tail(tail(head(fs)))))) {
      return nth(2n, head(fs));
    } else {
      return head(tail(head(fs)));
    }
  } else {
    return xarT18FieldTypeLoop(tail(fs), key);
  }
}

/** Keep a native field type only when all possible union projections agree on it. */
// local
function xarT18FieldTypeUnion(ts: unknown, key: unknown, index: ReadonlyMap<unknown, unknown>, hit: unknown): unknown {
  if ((!pairp(ts))) {
    return hit;
  } else {
    const ty = xarT18FieldType(head(ts), key, index);
    if ((ty === null)) {
      return xarT18FieldTypeUnion(tail(ts), key, index, hit);
    } else if (((hit === null) || al_equal(ty, hit))) {
      return xarT18FieldTypeUnion(tail(ts), key, index, ty);
    } else {
      return sym("any");
    }
  }
}

/** Recover the raw type of the scrutinee, a narrowed/nonnil wrapper, or a nested record projection. */
// local
function xarT18ValueType(v: unknown, index: ReadonlyMap<unknown, unknown>): unknown {
  if (symbolp(v)) {
    return (index.get(("value:" + al_str(v))) ?? null);
  } else if ((pairp(v) && al_eq(head(v), sym("__xar_t18_map_get")))) {
    return xarT18FieldType(xarT18ValueType(head(tail(v)), index), head(tail(nth(2n, v))), index);
  } else if ((pairp(v) && al_eq(head(v), sym("__xar_t18_nonnil")))) {
    const inner = xarT18ValueType(head(tail(v)), index);
    if ((inner === null)) {
      return null;
    } else {
      return xarT18NonnilType(inner, index);
    }
  } else if ((pairp(v) && al_eq(head(v), sym("__xar_t18_as")))) {
    return head(tail(v));
  } else if ((pairp(v) && al_eq(head(v), sym("__xar_t18_sym_as")))) {
    return sym("sym");
  } else {
    return null;
  }
}

/** Use projected scalar types only in hosts that require an explicit narrowing conversion. */
// local
function xarT18NativeField(lang: string, key: unknown, v: unknown, rhs: unknown, index: ReadonlyMap<unknown, unknown>): unknown {
  if ((al_equal(lang, "go") ||
    al_equal(lang, "cpp") ||
    al_equal(lang, "swift") ||
    al_equal(lang, "kotlin"))) {
    return xarT18Narrow(xarT18BaseType(xarT18FieldType(xarT18ValueType(v, index), key, index), index, 24n), rhs);
  } else {
    return rhs;
  }
}

/** Append a field's test and delayed binding, checking closed-map size after all field tests. */
// local
function xarT18RecordPlan(fs: unknown, v: unknown, aliases: unknown, lang: string, seen: unknown, tests: unknown, counts: unknown, bs: unknown): unknown {
  if ((fs === null)) {
    return [xarT18All(reverse(cons(xarT18SizeTest(v, counts), tests))), reverse(bs)];
  } else if ((!pairp(fs))) {
    throw new Error("Match error: malformed record pattern");
  } else if (al_eq(head(fs), sym("&open"))) {
    if ((tail(fs) === null)) {
      return [xarT18All(reverse(tests)), reverse(bs)];
    } else {
      throw new Error("Match error: &open must end a record pattern");
    }
  } else {
    const f = xarT18Field(head(fs));
    const k = al_at(f, 0n);
    const pat = al_at(f, 1n);
    const opt = al_at(f, 2n);
    const dflt = al_at(f, 3n);
    const key = [sym("quote"), k];
    const hasKey = xarT18Op(sym("__xar_t18_map_has"), v, key);
    const read = xarT18Op((
      (al_equal(lang, "rust") && (al_truthy(dflt) || (!al_truthy(opt))))
        ? sym("__xar_t18_map_get_req")
        : sym("__xar_t18_map_get")
    ), v, key);
    const canNarrow = (
      al_truthy(dflt)
        ? dflt
        : (
          al_bool((!al_truthy(opt))) &&
          (
            symbolp(pat) &&
            (
              al_bool((!(pat === null))) &&
              (al_bool((!(al_eq(pat, true)))) && al_bool((!(al_eq(pat, sym("_"))))))
            )
          )
        )
    );
    const sub = (al_truthy(dflt) ? [
      true,
      [[pat, xarT18NativeField(lang, k, v, [sym("if"), hasKey, read, al_at(f, 4n)], aliases), true]]
    ] : (al_truthy(canNarrow) ? xarT18Plan(pat, xarT18NativeField(lang, k, v, read, aliases), aliases, lang) : xarT18Plan(pat, read, aliases, lang)));
    if (seen.has(k)) {
      throw new Error(("Match error: duplicate record pattern key " + formatSexp(k)));
    } else {
      return xarT18RecordPlan(tail(fs), v, aliases, lang, mapPut(seen, k, true), cons((al_truthy(opt) ? al_at(sub, 0n) : xarT18All([hasKey, al_at(sub, 0n)])), tests), cons((al_truthy(opt) ? [sym("if"), hasKey, 1n, 0n] : 1n), counts), xarRevAppend(al_at(sub, 1n), bs));
    }
  }
}

/** Allocate temporaries for defaults before introducing user binders in guard/body scope. */
// local
function xarT18Binds(bs: unknown, used: ReadonlyMap<unknown, unknown>, gate: unknown, observe: unknown, outer: unknown, local: unknown): unknown {
  if ((bs === null)) {
    return [reverse(outer), reverse(local), used];
  } else {
    const b = head(bs);
    const name = head(b);
    const rhs = head(tail(b));
    if (al_truthy(nth(2n, b))) {
      const live = ((!(al_eq(name, sym("_")))) ? xarT18UsesP(name, observe) : null);
      const tmp = (al_truthy(live) ? xarT18Fresh(used) : sym("_"));
      return xarT18Binds(tail(bs), (al_truthy(live) ? mapPut(used, al_str(tmp), true) : used), gate, observe, cons([tmp, xarT18If(gate, rhs, null)], outer), (al_truthy(live) ? cons([name, tmp], local) : local));
    } else {
      return xarT18Binds(tail(bs), used, gate, observe, outer, cons(b, local));
    }
  }
}

/** Find a generated source binder use when deciding whether its target needs a declaration. */
// local
function xarT18UsesP(x: unknown, e: unknown): boolean {
  if (al_eq(x, e)) {
    return true;
  } else if ((!pairp(e))) {
    return null;
  } else if (al_eq(head(e), sym("quote"))) {
    return null;
  } else {
    return al_or(xarT18UsesP(x, head(e)), () => xarT18UsesP(x, tail(e)));
  }
}

/** Preserve order and omit dead pattern locals (defaults still evaluate in their own phase). */
// local
function xarT18LiveBinds(bs: unknown, e: unknown): unknown {
  if ((bs === null)) {
    return null;
  } else if (al_truthy(xarT18UsesP(caar(bs), e))) {
    return cons(head(bs), xarT18LiveBinds(tail(bs), e));
  } else {
    return xarT18LiveBinds(tail(bs), e);
  }
}

/** Emit one typed arm, with guards running after defaults and fallback outside every user binder. */
// local
function xarT18Arm(p: unknown, tst: unknown, body: unknown, guard: unknown, next: unknown, used: ReadonlyMap<unknown, unknown>): unknown {
  if ((guard === null)) {
    const bs = xarT18Binds(p, used, true, body, null, null);
    return xarT18If(tst, xarT18Let(al_at(bs, 0n), xarT18Let(xarT18LiveBinds(al_at(bs, 1n), body), body)), next);
  } else {
    const ok = xarT18Fresh(used);
    const bs = xarT18Binds(p, mapPut(used, al_str(ok), true), ok, [head(guard), body], null, null);
    return xarT18Let([[ok, tst]], xarT18Let(al_at(bs, 0n), xarT18If([sym("and"), ok, xarT18Let(xarT18LiveBinds(al_at(bs, 1n), head(guard)), head(guard))], xarT18Let(xarT18LiveBinds(al_at(bs, 1n), body), body), next)));
  }
}

/** Track the structural prefix, its private temporaries, and the delayed user bindings. */
// local
function xarT18ProbeState(gate: unknown, steps: unknown, bs: unknown, used: ReadonlyMap<unknown, unknown>): readonly unknown[] {
  return [gate, steps, bs, used];
}

/** Schedule a structural test behind the previous successful prefix, keeping later probes lazy. */
// local
function xarT18ProbeTest(test: unknown, state: readonly unknown[]): readonly unknown[] {
  const gate = al_at(state, 0n);
  return xarT18ProbeState((al_eq(test, true) ? gate : (al_eq(gate, true) ? test : [sym("and"), gate, test])), al_at(state, 1n), al_at(state, 2n), al_at(state, 3n));
}

/** Materialize one temporary in the phase that owns it without introducing a pattern binder. */
// local
function xarT18ProbeSlot(rhs: unknown, state: readonly unknown[]): unknown {
  const used = al_at(state, 3n);
  const tmp = xarT18Fresh(used);
  return [tmp, xarT18ProbeState(al_at(state, 0n), cons([tmp, rhs], al_at(state, 1n)), al_at(state, 2n), mapPut(used, al_str(tmp), true))];
}

/** Cache a gate before its expression is shared by several subsequent structural operations. */
// local
function xarT18ProbeGate(state: readonly unknown[]): readonly unknown[] {
  const gate = al_at(state, 0n);
  if ((!pairp(gate))) {
    return state;
  } else {
    const [g, s] = xarT18ProbeSlot(gate, state);
    return xarT18ProbeState(g, al_at(s, 1n), al_at(s, 2n), al_at(s, 3n));
  }
}

/** Save the existing non-record plan's bindings after checking its predicate. */
// local
function xarT18ProbePlan(plan: readonly unknown[], state: readonly unknown[]): readonly unknown[] {
  const s = xarT18ProbeTest(al_at(plan, 0n), state);
  return xarT18ProbeState(al_at(s, 0n), al_at(s, 1n), xarRevAppend(al_at(plan, 1n), al_at(s, 2n)), al_at(s, 3n));
}

/** Descend through a type predicate before projecting any structural children of its pattern. */
// local
function xarT18ProbePattern(p: unknown, v: unknown, aliases: unknown, lang: string, state: readonly unknown[]): readonly unknown[] {
  if ((pairp(p) && al_eq(head(p), sym("record")))) {
    return xarT18ProbeFields(tail(p), v, aliases, lang, xarT18ProbeTest(xarT18Kind(sym("map"), v), state), new Map(), null);
  } else if ((pairp(p) && al_eq(head(p), sym(":")) && (xarProperListLen(p) === 3n))) {
    const ty = nth(2n, p);
    return xarT18ProbePattern(head(tail(p)), xarT18Narrow(ty, v), aliases, lang, xarT18ProbeTest(xarT18TypeTest(ty, v, aliases, new Map(), lang), state));
  } else if ((pairp(p) && al_truthy(xarT18KnownNominalP(head(p), aliases)))) {
    return xarT18ProbeNominal(tail(p), head(p), v, 0n, aliases, lang, xarT18ProbeTest(xarT18Op(sym("__xar_t18_nominal"), head(p), v), state));
  } else if ((symbolp(p) && al_truthy(xarT18Owner(p, aliases)))) {
    return xarT18ProbeTest(xarT18Op(sym("__xar_t18_nominal"), p, v), state);
  } else {
    return xarT18ProbePlan(xarT18Plan(p, v, aliases, lang), state);
  }
}

/** Only declared structs and variants have a stable target projection. */
// local
function xarT18KnownNominalP(h: unknown, index: ReadonlyMap<unknown, unknown>): boolean {
  return (symbolp(h) ? (index.has(("struct:" + al_str(h))) ? true : xarT18Owner(h, index)) : null);
}

/** Descend through nominal fields in source order without executing an outer binder early. */
// local
function xarT18ProbeNominal(ps: unknown, name: unknown, v: unknown, i: bigint, aliases: unknown, lang: string, state: readonly unknown[]): readonly unknown[] {
  if ((!pairp(ps))) {
    return state;
  } else {
    return xarT18ProbeNominal(tail(ps), name, v, al_wrap((i + 1n)), aliases, lang, xarT18ProbePattern(head(ps), xarT18Op(sym("__xar_t18_field"), name, v, i), aliases, lang, state));
  }
}

/** Read each field once. Presence is looked up separately only for a nil read. */
// local
function xarT18ProbeField(f: unknown, v: unknown, aliases: unknown, lang: string, state: readonly unknown[]): unknown {
  const s = xarT18ProbeGate(state);
  const gate = al_at(s, 0n);
  const key = [sym("quote"), al_at(f, 0n)];
  const pat = al_at(f, 1n);
  const [read, rs] = xarT18ProbeSlot(xarT18If(gate, xarT18Op(sym("__xar_t18_map_get"), v, key), null), s);
  const [present, ps] = xarT18ProbeSlot(xarT18If(gate, [sym("if"), xarT18Kind(null, read), xarT18Op(sym("__xar_t18_map_has"), v, key), true], null), rs);
  return [present, (
    al_truthy(al_at(f, 3n))
      ? xarT18ProbeState(gate, al_at(ps, 1n), cons([pat, [sym("if"), present, read, al_at(f, 4n)], true], al_at(ps, 2n)), al_at(ps, 3n))
      : xarT18ProbePattern(pat, read, aliases, lang, (al_truthy(al_at(f, 2n)) ? ps : xarT18ProbeTest(present, ps)))
  )];
}

/** Preserve written, depth-first structural order, with exactness checked last for closed records. */
// local
function xarT18ProbeFields(fs: unknown, v: unknown, aliases: unknown, lang: string, state: readonly unknown[], seen: ReadonlyMap<unknown, unknown>, counts: unknown): readonly unknown[] {
  if ((fs === null)) {
    return xarT18ProbeTest(xarT18SizeTest(v, counts), state);
  } else if ((!pairp(fs))) {
    throw new Error("Match error: malformed record pattern");
  } else if (al_eq(head(fs), sym("&open"))) {
    if ((tail(fs) === null)) {
      return state;
    } else {
      throw new Error("Match error: &open must end a record pattern");
    }
  } else {
    const f = xarT18Field(head(fs));
    const k = al_at(f, 0n);
    if (seen.has(k)) {
      throw new Error(("Match error: duplicate record pattern key " + formatSexp(k)));
    } else {
      const [present, next] = xarT18ProbeField(f, v, aliases, lang, state);
      return xarT18ProbeFields(tail(fs), v, aliases, lang, next, mapPut(seen, k, true), cons((al_truthy(al_at(f, 2n)) ? [sym("if"), present, 1n, 0n] : 1n), counts));
    }
  }
}

/** Scope each structural slot over the next one in its source evaluation order. */
// local
function xarT18ProbeWrap(steps: unknown, body: unknown): unknown {
  if ((steps === null)) {
    return body;
  } else {
    return xarT18ProbeWrap(tail(steps), xarT18Let([head(steps)], body));
  }
}

/** The universal dynamic views can represent cached values and their nil sentinel directly. */
// local
function xarT18CachedP(lang: string): boolean {
  return (
    al_equal(lang, "py") ||
    (al_equal(lang, "js") || (al_equal(lang, "ts") || al_equal(lang, "erl")))
  );
}

/** Share the arm implementation across cached and native structural projections. */
// local
function xarT18ArmPlan(pat: unknown, v: unknown, body: unknown, guard: unknown, next: unknown, aliases: unknown, used: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  if (al_truthy(xarT18CachedP(lang))) {
    const state = xarT18ProbePattern(pat, v, aliases, lang, xarT18ProbeState(true, null, null, used));
    const result = xarT18Arm(reverse(al_at(state, 2n)), al_at(state, 0n), body, guard, next, al_at(state, 3n));
    return xarT18ProbeWrap(al_at(state, 1n), result);
  } else {
    const plan = xarT18Plan(pat, v, aliases, lang);
    return xarT18Arm(al_at(plan, 1n), al_at(plan, 0n), body, guard, next, used);
  }
}

/** Look up the variant owner for either a nullary or an applied pattern. */
// local
function xarT18Owner(pat: unknown, index: ReadonlyMap<unknown, unknown>): unknown {
  const name = (pairp(pat) ? head(pat) : pat);
  if (symbolp(name)) {
    return (index.get(("variant:" + al_str(name))) ?? null);
  } else {
    return null;
  }
}

/** Lower the ordered arms into one decision chain on the already bound scrutinee. */
// local
function xarT18Arms(cs: unknown, v: unknown, end: unknown, aliases: unknown, used: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  if ((cs === null)) {
    return end;
  } else {
    const [pat, hasGuard, guard, body] = xarSplitMatchClause(head(cs));
    const next = xarT18Arms(tail(cs), v, end, aliases, used, lang);
    if (((!al_truthy(xarT18PatternP(pat))) &&
      (al_truthy(xarT18Owner(pat, aliases)) || (pairp(pat) && (!(al_eq(head(pat), sym("quote")))))))) {
      if ((al_truthy(xarT18Owner(pat, aliases)) && al_equal(lang, "rust"))) {
        return xarT18Unsupported("mixed nominal match", lang);
      } else {
        return [sym("match"), v, head(cs), [sym("_"), next]];
      }
    } else {
      return xarT18ArmPlan((al_eq(pat, sym("else")) ? sym("_") : pat), v, xarT18Body(body), (al_truthy(hasGuard) ? [guard] : null), next, aliases, used, lang);
    }
  }
}

/** Bind the scrutinee once and distinguish typed fallthrough from an ordinary anonymous match. */
// local
function xarT18Match(e: unknown, aliases: unknown, used: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  const v = xarT18Fresh(used);
  const cs = tail(tail(e));
  const end = (
    al_truthy(xarT18TypedP(cs, aliases))
      ? (
        (al_equal(lang, "py") || al_equal(lang, "erl"))
          ? xarT18Op(sym("__xar_t18_failure"))
          : [sym("error"), "Match failure"]
      )
      : null
  );
  const scrut = head(tail(e));
  const index = mapPut(aliases, ("value:" + al_str(v)), xarT18ValueType(scrut, aliases));
  return xarT18Let([[v, scrut]], xarT18Arms(cs, v, end, index, mapPut(used, al_str(v), true), lang));
}

/** Recover the symbol of an optional binder without imposing its static annotation at runtime. */
// local
function xarT18SomeName(b: unknown): unknown {
  const x = head(b);
  if (pairp(x)) {
    return head(x);
  } else {
    return x;
  }
}

/** Check binding-list shape before constructing conditional let scopes. */
// local
function xarT18SomeBindingsP(bs: unknown): boolean {
  if ((bs === null)) {
    return true;
  } else {
    return (
      pairp(bs)
        ? (
          pairp(head(bs))
            ? (
              (xarProperListLen(head(bs)) === 2n)
                ? (
                  al_truthy((() => {
                    const x = xarT18SomeName(head(bs));
                    return (symbolp(x) && (al_bool((!(x === null))) && al_bool((!(al_eq(x, true))))));
                  })())
                    ? (
                      ((!pairp(caar(bs))) || (xarProperListLen(caar(bs)) === 2n))
                        ? xarT18SomeBindingsP(tail(bs))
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

/** Keep the latest optional binding when a later entry shadows the same source name. */
// local
function xarT18SomeShadow(name: unknown, bs: unknown): unknown {
  if ((bs === null)) {
    return null;
  } else if (al_eq(caar(bs), name)) {
    return xarT18SomeShadow(name, tail(bs));
  } else {
    return cons(head(bs), xarT18SomeShadow(name, tail(bs)));
  }
}

/** Optional binders expose the base type after the nil check, whether or not the binder spells it. */
// local
function xarT18NonnilType(ty: unknown, index: ReadonlyMap<unknown, unknown>): unknown {
  const base = xarT18BaseType(ty, index, 24n);
  if ((pairp(base) && al_eq(head(base), sym("?")))) {
    return head(tail(base));
  } else {
    return base;
  }
}

/** Infer only the simple numeric initializer shapes that direct native arithmetic can represent. */
// local
function xarT18InitType(e: unknown, index: ReadonlyMap<unknown, unknown>): unknown {
  if (al_truthy(fixnump(e))) {
    return sym("i64");
  } else if (f64p(e)) {
    return sym("f64");
  } else if (stringp(e)) {
    return sym("str");
  } else if ((pairp(e) && (al_eq(head(e), sym("+")) || al_eq(head(e), sym("-")) || al_eq(head(e), sym("*"))))) {
    return xarT18ArithType(tail(e), index, null);
  } else {
    return xarT18ValueType(e, index);
  }
}

/** Native arithmetic needs one concrete representation; do not guess across erased operands. */
// local
function xarT18ArithType(es: unknown, index: ReadonlyMap<unknown, unknown>, seen: unknown): unknown {
  if ((es === null)) {
    return (al_truthy(seen) ? seen : sym("i64"));
  } else {
    const ty = xarT18NonnilType(xarT18InitType(head(es), index), index);
    if (((al_eq(ty, sym("i64")) || al_eq(ty, sym("f64"))) && ((seen === null) || al_eq(ty, seen)))) {
      return xarT18ArithType(tail(es), index, ty);
    } else {
      return null;
    }
  }
}

/** Each initializer sees exactly the previously successful names; the one else has outer scope. */
// local
function xarT18SomeLoop(bs: unknown, yes: unknown, no: unknown, last: unknown, names: unknown, used: ReadonlyMap<unknown, unknown>, index: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  if ((bs === null)) {
    return xarT18If(xarT18Kind(null, last), no, xarT18Let(xarT18LiveBinds(names, yes), yes));
  } else {
    const b = head(bs);
    const g = xarT18Fresh(used);
    const init = head(tail(b));
    const raw = xarT18InitType(init, index);
    const rhs0 = xarT18Let(xarT18LiveBinds(names, init), init);
    const rawBase = xarT18BaseType(raw, index, 24n);
    const rustOpt = (al_truthy(last) ? (al_equal(lang, "rust") && al_bool((!(rawBase === null)))) : null);
    const rhs = (
      (al_truthy(rustOpt) && (!al_truthy(xarTyOptP(xarCanonOrNilTy(rawBase)))))
        ? xarT18Op(sym("__xar_t18_rs_some"), rhs0)
        : rhs0
    );
    const val = ((last === null) ? rhs : xarT18If(xarT18Kind(null, last), null, rhs));
    const name = xarT18SomeName(b);
    const ty = (pairp(head(b)) ? head(tail(head(b))) : xarT18NonnilType(raw, index));
    const nn = xarT18Op(sym("__xar_t18_nonnil"), g);
    const bound = ((pairp(head(b)) || (al_truthy(last) && al_equal(lang, "go"))) ? xarT18Narrow(ty, nn) : nn);
    if (((al_equal(lang, "go") || al_equal(lang, "swift") || al_equal(lang, "kotlin")) &&
      pairp(init) &&
      (al_eq(head(init), sym("+")) || al_eq(head(init), sym("-")) || al_eq(head(init), sym("*"))) &&
      (raw === null))) {
      return xarT18Unsupported("optional binding with erased numeric operands", lang);
    } else {
      const lhs = (al_truthy(rustOpt) ? [g, (al_truthy(xarTyOptP(xarCanonOrNilTy(rawBase))) ? rawBase : [sym("?"), rawBase])] : (((val === null) && al_equal(lang, "go")) ? [g, sym("any")] : g));
      return xarT18Let([[lhs, val]], xarT18SomeLoop(tail(bs), yes, no, g, cons([name, bound], xarT18SomeShadow(name, names)), mapPut(used, al_str(g), true), mapPut(index, ("value:" + al_str(name)), ty), lang));
    }
  }
}

/** Translate optional binding and match binding before ordinary renderer analysis. */
// local
function xarT18Binding(e: unknown, aliases: unknown, used: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  const h = head(e);
  const n = xarProperListLen(e);
  const ifP = (al_eq(h, sym("if-match")) || al_eq(h, sym("if-some")));
  if ((al_eq(h, sym("if-match")) || al_eq(h, sym("when-match")))) {
    if (((n < 4n) || (al_truthy(ifP) && (n > 5n)))) {
      throw new Error((
  al_truthy(ifP)
    ? "if-match: expected (if-match pattern expr then [else])"
    : "when-match: expected (when-match pattern expr body ...)"
));
    } else {
      const yes = (al_truthy(ifP) ? nth(3n, e) : xarT18Body(tail(tail(tail(e)))));
      const no = ((al_truthy(ifP) && (n === 5n)) ? nth(4n, e) : null);
      const m = [sym("match"), nth(2n, e), [head(tail(e)), yes], [sym("_"), no]];
      if (al_truthy(xarT18ClausesP(tail(tail(m))))) {
        return xarT18Match(m, aliases, used, lang);
      } else {
        return m;
      }
    }
  } else {
    const arg = head(tail(e));
    const bs = ((pairp(arg) && pairp(head(arg))) ? arg : [arg]);
    if (((n < 3n) || (!al_truthy(xarT18SomeBindingsP(bs))))) {
      throw new Error((al_str(h) + ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
    } else if ((al_truthy(ifP) && (n > 4n))) {
      throw new Error("if-some: expected at most 1 else expression");
    } else {
      return xarT18SomeLoop(bs, (al_truthy(ifP) ? nth(2n, e) : xarT18Body(tail(tail(e)))), ((al_truthy(ifP) && (n === 4n)) ? nth(3n, e) : null), null, null, used, aliases, lang);
    }
  }
}

/** Detect a rewrite opportunity without allocating new list spines for existing programs. */
// local
function xarT18PresentP(e: unknown, index: ReadonlyMap<unknown, unknown>): boolean {
  return (
    pairp(e)
      ? (
        (!(al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote"))))
          ? al_or(
            xarT18BindingP(head(e)),
            () => al_or(
              xarT18MatchP(e, index),
              () => al_or(
                (al_eq(head(e), sym("recv-match")) ? xarT18ClausesP(tail(e)) : null),
                () => al_or(xarT18PresentP(head(e), index), () => xarT18PresentP(tail(e), index))
              )
            )
          )
          : null
      )
      : null
  );
}

/** Recognize source shadowing before a native record field is assigned a host type. */
// local
function xarT18LetTypes(bs: unknown, outer: ReadonlyMap<unknown, unknown>, index: ReadonlyMap<unknown, unknown>, sequential: unknown): ReadonlyMap<unknown, unknown> {
  if ((!pairp(bs))) {
    return index;
  } else {
    const b = head(bs);
    const lhs = (pairp(b) ? head(b) : b);
    const name = (pairp(lhs) ? head(lhs) : lhs);
    const rhs = (pairp(b) ? head(tail(b)) : null);
    const ty = (pairp(lhs) ? head(tail(lhs)) : xarT18ValueType(rhs, outer));
    const next = (symbolp(name) ? mapPut(index, ("value:" + al_str(name)), ty) : index);
    return xarT18LetTypes(tail(bs), (al_truthy(sequential) ? next : outer), next, sequential);
  }
}

/** Walk an argument or form sequence without interpreting its spine as a call. */
// local
function xarT18WalkList(xs: unknown, index: ReadonlyMap<unknown, unknown>, used: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  if ((!pairp(xs))) {
    return xs;
  } else {
    const hd = xarT18Walk(head(xs), index, used, lang);
    const tl = xarT18WalkList(tail(xs), index, used, lang);
    if ((al_eq(hd, head(xs)) && al_eq(tl, tail(xs)))) {
      return xs;
    } else {
      return cons(hd, tl);
    }
  }
}

/** Only the expression side of a let binder may contain a Wave-T18 call; thread sequential types for let*. */
// local
function xarT18WalkBindings(bs: unknown, index: ReadonlyMap<unknown, unknown>, used: ReadonlyMap<unknown, unknown>, lang: string, sequential: unknown): unknown {
  if ((!pairp(bs))) {
    return bs;
  } else {
    const b = head(bs);
    const wb = (pairp(b) ? cons(head(b), xarT18WalkList(tail(b), index, used, lang)) : b);
    const next = (al_truthy(sequential) ? xarT18LetTypes([b], index, index, true) : index);
    return cons(wb, xarT18WalkBindings(tail(bs), next, used, lang, sequential));
  }
}

/** Clear outer type declarations shadowed by a generic function, trait, or parameterized impl's type parameters. */
// local
function xarT18ClearTparams(tps: unknown, index: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if (((!pairp(tps)) || al_eq(head(tps), sym(":where")))) {
    return index;
  } else {
    const tp = head(tps);
    const tn = (pairp(tp) ? head(tp) : tp);
    return xarT18ClearTparams(tail(tps), (
      (symbolp(tn) && (!(tn === null)) && (!(al_truthy(stringEqAt(al_str(tn), 0n, "!")))))
        ? xarT18ClearTypeKeys(index, tn)
        : index
    ));
  }
}

/** Clear outer value-type bindings shadowed by a list of match sub-patterns, including dotted tails. */
// local
function xarT18ClearPatList(ps: unknown, index: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ps === null)) {
    return index;
  } else if (pairp(ps)) {
    return xarT18ClearPatList(tail(ps), xarT18ClearPatBinders(head(ps), index));
  } else {
    return xarT18ClearPatBinders(ps, index);
  }
}

/** Clear outer value-type bindings shadowed by `(record ...)` pattern fields (puns, required, and optional). */
// local
function xarT18ClearRecBinders(fs: unknown, index: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((!pairp(fs))) {
    return index;
  } else {
    const f = head(fs);
    return xarT18ClearRecBinders(tail(fs), (al_eq(f, sym("&open")) ? index : ((symbolp(f) && (al_len(al_str(f)) > 1n) && al_truthy(stringEqAt(al_str(f), 0n, ":"))) ? xarT18ClearPatBinders(stringToSymbol(al_sub(al_str(f), 1n, al_len(al_str(f)))), index) : (pairp(f) ? (() => {
      const n = xarProperListLen(f);
      const k = head(f);
      const ks = (symbolp(k) ? al_str(k) : "");
      const opt = (pairp(tail(f)) && al_eq(head(tail(f)), sym(":opt")));
      if (((n === 1n) && (al_len(ks) > 1n) && al_truthy(stringEqAt(ks, 0n, ":")))) {
        return xarT18ClearPatBinders(stringToSymbol(al_sub(ks, 1n, al_len(ks))), index);
      } else if ((al_truthy(opt) && pairp(tail(tail(f))))) {
        return xarT18ClearPatBinders(nth(2n, f), index);
      } else if (((!al_truthy(opt)) && pairp(tail(f)))) {
        return xarT18ClearPatBinders(head(tail(f)), index);
      } else {
        return index;
      }
    })() : index))));
  }
}

/** Clear outer value-type bindings shadowed by any variable binder introduced in match pattern `pat`. */
// local
function xarT18ClearPatBinders(pat: unknown, index: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return index;
  } else if (symbolp(pat)) {
    const s = al_str(pat);
    if ((al_equal(s, "_") ||
      al_equal(s, "else") ||
      al_equal(s, "nil") ||
      al_equal(s, "t") ||
      al_equal(s, "&rest") ||
      al_equal(s, "&open") ||
      al_truthy(stringEqAt(s, 0n, ":")))) {
      return index;
    } else {
      return mapPut(index, ("value:" + s), null);
    }
  } else if ((!pairp(pat))) {
    return index;
  } else if (symbolp(head(pat))) {
    const h = head(pat);
    if ((al_eq(h, sym("quote")) || al_eq(h, sym("quasiquote")))) {
      return index;
    } else if (al_eq(h, sym(":"))) {
      if (pairp(tail(pat))) {
        return xarT18ClearPatBinders(head(tail(pat)), index);
      } else {
        return index;
      }
    } else if (al_eq(h, sym("record"))) {
      return xarT18ClearRecBinders(tail(pat), index);
    } else {
      return xarT18ClearPatList(tail(pat), index);
    }
  } else {
    return xarT18ClearPatList(pat, index);
  }
}

/** Walk match/case/recv-match clauses; clear pattern binders before guard/body except for datum `case`. */
// local
function xarT18WalkClauses(cs: unknown, index: ReadonlyMap<unknown, unknown>, used: ReadonlyMap<unknown, unknown>, lang: string, bindP: boolean): unknown {
  if ((!pairp(cs))) {
    return cs;
  } else {
    const c = head(cs);
    return cons(
      (
        pairp(c)
          ? (() => {
            const inner = (al_truthy(bindP) ? xarT18ClearPatBinders(head(c), index) : index);
            return cons(head(c), xarT18WalkList(tail(c), inner, used, lang));
          })()
          : c
      ),
      xarT18WalkClauses(tail(cs), index, used, lang, bindP)
    );
  }
}

/** Reattach two fixed syntax fields in front of an already-walked tail. */
// local
function xarT18List2(a: unknown, b: unknown, tail_2: unknown): unknown {
  return cons(a, cons(b, tail_2));
}

/** Reattach a function's head, name and parameter list without interpreting declarations as calls. */
// local
function xarT18List3(a: unknown, b: unknown, c: unknown, tail_2: unknown): unknown {
  return cons(a, cons(b, cons(c, tail_2)));
}

/** Validate original thread steps before lowering a reserved binding head to an ordinary let. */
// local
function xarT18CheckThread(steps: unknown): unknown {
  if ((!pairp(steps))) {
    return true;
  } else {
    const s = head(steps);
    const head_2 = (pairp(s) ? head(s) : s);
    if (al_truthy(xarT18BindingP(head_2))) {
      throw new Error(("Invalid ->> step: " + formatSexp(s)));
    } else {
      return xarT18CheckThread(tail(steps));
    }
  }
}

/** Rewrite actual expression positions and preserve untouched quoting, signatures and patterns. */
// local
function xarT18Walk(e: unknown, index: ReadonlyMap<unknown, unknown>, used: ReadonlyMap<unknown, unknown>, lang: string): unknown {
  if ((!(al_truthy(xarT18PresentP(e, index))))) {
    return e;
  } else {
    const h = head(e);
    if (al_truthy(xarT18BindingP(h))) {
      return xarT18Walk(xarT18Binding(e, index, used, lang), index, used, lang);
    } else if (al_truthy(xarT18MatchP(e, index))) {
      return xarT18Walk(xarT18Match(e, index, used, lang), index, used, lang);
    } else if ((al_eq(h, sym("recv-match")) && al_truthy(xarT18ClausesP(tail(e))))) {
      return xarT18Unsupported("Wave-T18 recv-match pattern", lang);
    } else if (al_eq(h, sym("->>"))) {
      xarT18CheckThread(tail(tail(e)));
      return xarT18WalkList(e, index, used, lang);
    } else if (al_eq(h, sym("recv-match"))) {
      return cons(h, xarT18WalkClauses(tail(e), index, used, lang, true));
    } else if (al_eq(h, sym("match"))) {
      return xarT18List2(h, xarT18Walk(head(tail(e)), index, used, lang), xarT18WalkClauses(tail(tail(e)), index, used, lang, true));
    } else if (al_eq(h, sym("case"))) {
      return xarT18List2(h, xarT18Walk(head(tail(e)), index, used, lang), xarT18WalkClauses(tail(tail(e)), index, used, lang, null));
    } else if (al_eq(h, sym("module"))) {
      const inside = xarT18Aliases(tail(tail(e)), index);
      return xarT18List2(h, head(tail(e)), xarT18WalkList(tail(tail(e)), inside, used, lang));
    } else if (al_eq(h, sym("impl"))) {
      if (al_truthy(xarT15ParamImplP(e))) {
        const scoped = xarT18ClearTparams(xarImplCons(e), index);
        return xarT18List3(h, head(tail(e)), nth(2n, e), xarT18WalkList(tail(tail(tail(e))), scoped, used, lang));
      } else {
        return xarT18List2(h, head(tail(e)), xarT18WalkList(tail(tail(e)), index, used, lang));
      }
    } else if (al_eq(h, sym("trait"))) {
      const hdr = head(tail(e));
      const scoped = (pairp(hdr) ? xarT18ClearTparams(tail(hdr), index) : index);
      return xarT18List2(h, hdr, xarT18WalkList(tail(tail(e)), scoped, used, lang));
    } else if ((al_eq(h, sym("type")) ||
      al_eq(h, sym("struct")) ||
      al_eq(h, sym("defstruct")) ||
      al_eq(h, sym("data")) ||
      al_eq(h, sym("newtype")) ||
      al_eq(h, sym("import")) ||
      al_eq(h, sym("export")))) {
      return e;
    } else if ((al_eq(h, sym("def")) ||
      al_eq(h, sym("def-")) ||
      al_eq(h, sym("defun")) ||
      al_eq(h, sym("defun-local")) ||
      al_eq(h, sym("defmacro")))) {
      const hdr = head(tail(e));
      const params = nth(2n, e);
      const scoped = (pairp(hdr) ? xarT18ClearTparams(tail(hdr), index) : index);
      return xarT18List3(h, hdr, params, xarT18WalkList(tail(tail(tail(e))), xarT18Parameters(params, scoped), used, lang));
    } else if (al_eq(h, sym("lambda"))) {
      return xarT18List2(h, head(tail(e)), xarT18WalkList(tail(tail(e)), xarT18Parameters(head(tail(e)), index), used, lang));
    } else if ((al_eq(h, sym("let")) || al_eq(h, sym("let*")) || al_eq(h, sym("par-let")))) {
      const bs = head(tail(e));
      const star = al_eq(h, sym("let*"));
      const inner = xarT18LetTypes(bs, index, index, star);
      return xarT18List2(h, xarT18WalkBindings(bs, index, used, lang, star), xarT18WalkList(tail(tail(e)), inner, used, lang));
    } else if ((al_eq(h, sym("mv-let")) || al_eq(h, sym("bind")))) {
      return xarT18List3(h, head(tail(e)), xarT18Walk(nth(2n, e), index, used, lang), xarT18WalkList(tail(tail(tail(e))), xarT18Parameters(head(tail(e)), index), used, lang));
    } else {
      return xarT18WalkList(e, index, used, lang);
    }
  }
}

/** Lower Wave-T18 forms before the established match and target-specific analyses. */
export function xarT18Forms(forms: unknown, lang: string): unknown {
  if (al_equal(lang, "compact")) {
    return forms;
  } else {
    const index = xarT18Aliases(forms, new Map());
    if ((!(al_truthy(xarT18PresentP(forms, index))))) {
      return forms;
    } else {
      return xarT18WalkList(forms, index, xarThreadUsedLoop([forms], new Map()), lang);
    }
  }
}

/** Identify internal-only target operations emitted by match lowering. */
export function xarT18MarkerP(e: unknown): boolean {
  return (
    pairp(e)
      ? (() => {
        const h = head(e);
        return (
          (al_eq(h, sym("__xar_t18_kind")) ||
            al_eq(h, sym("__xar_t18_as")) ||
            al_eq(h, sym("__xar_t18_sym_kind")) ||
            al_eq(h, sym("__xar_t18_sym_as")) ||
            al_eq(h, sym("__xar_t18_map_has")) ||
            al_eq(h, sym("__xar_t18_map_get")) ||
            al_eq(h, sym("__xar_t18_map_get_req")) ||
            al_eq(h, sym("__xar_t18_map_size")) ||
            al_eq(h, sym("__xar_t18_failure")) ||
            al_eq(h, sym("__xar_t18_nominal")) ||
            al_eq(h, sym("__xar_t18_field")) ||
            al_eq(h, sym("__xar_t18_equal")) ||
            al_eq(h, sym("__xar_t18_exact")) ||
            al_eq(h, sym("__xar_t18_nonnil")) ||
            al_eq(h, sym("__xar_t18_rs_some")))
            ? xarT18SealedP(tail(e))
            : null
        );
      })()
      : null
  );
}

/** Let host condition emitters consume raw predicates without Alien truth conversion. */
export function xarT18PredicateP(e: unknown): boolean {
  return (
    al_truthy(xarT18MarkerP(e))
      ? (
        al_eq(head(e), sym("__xar_t18_kind")) ||
        (
          al_eq(head(e), sym("__xar_t18_sym_kind")) ||
          (
            al_eq(head(e), sym("__xar_t18_map_has")) ||
            (
              al_eq(head(e), sym("__xar_t18_nominal")) ||
              (al_eq(head(e), sym("__xar_t18_equal")) || al_eq(head(e), sym("__xar_t18_exact")))
            )
          )
        )
      )
      : null
  );
}

/** Dispatch subexpressions through the target's existing lexical and type environment. */
export function xarT18RenderOperand(expr: unknown, env: unknown, stbl: unknown, lang: string): string {
  if (al_equal(lang, "go")) {
    return xarGoRenderExpr(expr, env, stbl);
  } else if (al_equal(lang, "cpp")) {
    return xarCppRenderExpr(expr, env, stbl);
  } else if (al_equal(lang, "swift")) {
    return xarSwRenderExpr(expr, env, stbl);
  } else if (al_equal(lang, "kotlin")) {
    return xarKtRenderExpr(expr, env, stbl);
  } else if (al_equal(lang, "erl")) {
    const [s, _used] = xarErlExpr(expr, env, stbl, null, 0n);
    return s;
  } else {
    return xarRenderExpr(expr, env, stbl, lang);
  }
}

/** Emit Python kind tests, never confusing the host bool subclass with Alien integers. */
// local
function xarT18PyKind(ty: unknown, v: string): string {
  if ((ty === null)) {
    return ("(" + v + " is None)");
  } else if ((al_eq(ty, sym("i64")) || al_eq(ty, sym("fixnum")))) {
    return ("(type(" + v + ") is int and -(1 << 60) <= " + v + " < (1 << 60))");
  } else if (al_eq(ty, sym("int"))) {
    return ("(type(" + v + ") is int)");
  } else if (al_eq(ty, sym("f64"))) {
    return ("(type(" + v + ") is float)");
  } else if (al_eq(ty, sym("num"))) {
    return ("(type(" + v + ") in (int, float))");
  } else if (al_eq(ty, sym("str"))) {
    return ("(isinstance(" + v + ", str))");
  } else if (al_eq(ty, sym("bool"))) {
    return ("(" + v + " is True or " + v + " is None)");
  } else if (al_eq(ty, sym("sym"))) {
    return ("(" + v + " is True or type(" + v + ") is type(sym(\"t\")))");
  } else if (al_eq(ty, sym("map"))) {
    return ("(isinstance(" + v + ", dict))");
  } else if (al_eq(ty, sym("fn"))) {
    return ("callable(" + v + ")");
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty)), "py");
  }
}

/** Emit JS and TS kind tests using their exact BigInt representation. */
// local
function xarT18JsKind(ty: unknown, v: string, lang: string): string {
  if ((ty === null)) {
    return ("(" + v + " === null)");
  } else if ((al_eq(ty, sym("i64")) || al_eq(ty, sym("fixnum")))) {
    return ("(typeof " + v + " === \"bigint\" && " + v + " >= -(1n << 60n) && " + v + " < (1n << 60n))");
  } else if (al_eq(ty, sym("int"))) {
    return ("(typeof " + v + " === \"bigint\")");
  } else if (al_eq(ty, sym("f64"))) {
    return ("(typeof " + v + " === \"number\")");
  } else if (al_eq(ty, sym("num"))) {
    return ("(typeof " + v + " === \"bigint\" || typeof " + v + " === \"number\")");
  } else if (al_eq(ty, sym("str"))) {
    return ("(typeof " + v + " === \"string\")");
  } else if (al_eq(ty, sym("sym"))) {
    return ("(" + v + " === true || typeof " + v + " === \"symbol\")");
  } else if (al_eq(ty, sym("bool"))) {
    return ("(" + v + " === true || " + v + " === null)");
  } else if (al_eq(ty, sym("map"))) {
    return ("(" + v + " instanceof Map)");
  } else if (al_eq(ty, sym("fn"))) {
    return ("(typeof " + v + " === \"function\")");
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty)), lang);
  }
}

/** Keep ordinary Alien symbols named true/false disjoint from BEAM's boolean atoms. */
export function xarT18ErlSymbolSpelling(raw: string): string {
  const prefix = "$alien:sym:";
  if ((al_equal(raw, "true") || al_equal(raw, "false") || al_truthy(stringEqAt(raw, 0n, prefix)))) {
    return (prefix + raw);
  } else {
    return raw;
  }
}

/** Emit BEAM predicates, keeping nil separate from strict symbols and integers. */
// local
function xarT18ErlKind(ty: unknown, v: string): string {
  if ((ty === null)) {
    return ("(" + v + " =:= nil orelse " + v + " =:= false)");
  } else if ((al_eq(ty, sym("i64")) || al_eq(ty, sym("fixnum")))) {
    return ("(is_integer(" + v + ") andalso " + v + " >= -(1 bsl 60) andalso " + v + " < (1 bsl 60))");
  } else if (al_eq(ty, sym("int"))) {
    return ("is_integer(" + v + ")");
  } else if (al_eq(ty, sym("f64"))) {
    return ("is_float(" + v + ")");
  } else if (al_eq(ty, sym("num"))) {
    return ("is_number(" + v + ")");
  } else if (al_eq(ty, sym("sym"))) {
    return ("(is_atom(" + v + ") andalso " + v + " =/= nil andalso " + v + " =/= false)");
  } else if (al_eq(ty, sym("bool"))) {
    return ("(" + v + " =:= nil orelse " + v + " =:= false orelse " + v + " =:= true)");
  } else if (al_eq(ty, sym("map"))) {
    return ("is_map(" + v + ")");
  } else if (al_eq(ty, sym("fn"))) {
    return ("is_function(" + v + ")");
  } else if (al_eq(ty, sym("pid"))) {
    return ("is_pid(" + v + ")");
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty)), "erl");
  }
}

/** Render primitive operations on a dynamic host value, using membership independently of nil. */
// local
function xarT18DynamicExpr(e: unknown, env: unknown, stbl: unknown, lang: string): string {
  const h = head(e);
  const py = al_equal(lang, "py");
  const erl = al_equal(lang, "erl");
  const kind = (al_eq(h, sym("__xar_t18_kind")) || al_eq(h, sym("__xar_t18_as")));
  const v = xarT18RenderOperand((al_truthy(kind) ? nth(2n, e) : head(tail(e))), env, stbl, lang);
  if (al_eq(h, sym("__xar_t18_failure"))) {
    if (al_truthy(py)) {
      return "raise_err(\"Match failure\")";
    } else if (al_truthy(erl)) {
      return "erlang:error(match_failure)";
    } else {
      return "(() => { throw new Error(\"Match failure\"); })()";
    }
  } else if (al_eq(h, sym("__xar_t18_as"))) {
    if (al_equal(lang, "ts")) {
      const ty = head(tail(e));
      return ("(" + v + " as " + (al_eq(ty, sym("str")) ? "string" : (al_eq(ty, sym("f64")) ? "number" : "bigint")) + ")");
    } else {
      return v;
    }
  } else if (al_eq(h, sym("__xar_t18_kind"))) {
    if (al_truthy(py)) {
      return xarT18PyKind(head(tail(e)), v);
    } else if (al_truthy(erl)) {
      return xarT18ErlKind(head(tail(e)), v);
    } else {
      return xarT18JsKind(head(tail(e)), v, lang);
    }
  } else if (al_eq(h, sym("__xar_t18_map_size"))) {
    if (al_truthy(py)) {
      return ("len(" + v + ")");
    } else if (al_truthy(erl)) {
      return ("map_size(" + v + ")");
    } else {
      return ("BigInt((" + v + ").size)");
    }
  } else {
    const k = xarT18RenderOperand(nth(2n, e), env, stbl, lang);
    if (al_eq(h, sym("__xar_t18_map_has"))) {
      if (al_truthy(py)) {
        return ("(" + k + " in " + v + ")");
      } else if (al_truthy(erl)) {
        return ("is_map_key(" + k + ", " + v + ")");
      } else {
        return ("(" + v + ").has(" + k + ")");
      }
    } else if (al_truthy(py)) {
      return ("(" + v + ").get(" + k + ")");
    } else if (al_truthy(erl)) {
      return ("maps:get(" + k + ", " + v + ", nil)");
    } else {
      return ("((" + v + ").get(" + k + ") ?? null)");
    }
  }
}

/** Check a nominal constructor using the same tag/header representation as the existing match emitter. */
// local
function xarT18NominalExpr(e: unknown, env: unknown, stbl: unknown, lang: string): string {
  const name = al_str(head(tail(e)));
  const v = xarT18RenderOperand(nth(2n, e), env, stbl, lang);
  if (al_equal(lang, "erl")) {
    const [ak, _bk, member, _mod] = xarResolveAdtVar(name, env, stbl);
    if (al_truthy(ak)) {
      return ("(is_tuple(" + v + ") andalso tuple_size(" + v + ") > 0 andalso element(1, " + v + ") =:= " + xarErlAdtTag(member, xarErlEnvKw(env)) + ")");
    } else {
      return ("is_record(" + v + ", " + xarErlStructRecName(name, env, stbl) + ", " + al_str(al_wrap((1n + xarProperListLen(xarStblGetFieldsIn(name, env, stbl))))) + ")");
    }
  } else if ((al_equal(lang, "py") || al_equal(lang, "js") || al_equal(lang, "ts"))) {
    return xarPjtrMPatStructIn(name, null, null, v, env, stbl, lang);
  } else {
    return xarT18Unsupported(("nominal type pattern " + name), lang);
  }
}

/** Select a known nominal field only after the enclosing header predicate has succeeded. */
// local
function xarT18FieldExpr(e: unknown, env: unknown, stbl: unknown, lang: string): string {
  const name = al_str(head(tail(e)));
  const v = xarT18RenderOperand(nth(2n, e), env, stbl, lang);
  const i = nth(3n, e);
  const fs = xarStblGetFieldsIn(name, env, stbl);
  if (((!al_truthy(fixnump(i))) || (i < 0n) || (i >= xarProperListLen(fs)))) {
    return xarT18Unsupported(("nominal pattern field of " + name), lang);
  } else if (al_equal(lang, "erl")) {
    return ("element(" + al_str(al_wrap((i + 2n))) + ", " + v + ")");
  } else if ((al_equal(lang, "py") || al_equal(lang, "js") || al_equal(lang, "ts"))) {
    const f = xarSanitizeIdent(al_str(nth(i, fs)), lang, xarStblKw(stbl, lang));
    return ("(" + (al_equal(lang, "ts") ? ("(" + v + " as any)") : v) + ")." + f);
  } else {
    return xarT18Unsupported(("nested nominal pattern " + name), lang);
  }
}

/** Render structural equality directly, avoiding lexical shadowing by source names. */
// local
function xarT18EqualExpr(e: unknown, env: unknown, stbl: unknown, lang: string): string {
  const a = xarT18RenderOperand(head(tail(e)), env, stbl, lang);
  const b = xarT18RenderOperand(nth(2n, e), env, stbl, lang);
  if (al_equal(lang, "py")) {
    return ("(al_equal(" + a + ", " + b + ") is True)");
  } else if ((al_equal(lang, "js") || al_equal(lang, "ts"))) {
    return ("(al_equal(" + a + ", " + b + ") === true)");
  } else if (al_equal(lang, "erl")) {
    return ("(" + a + " =:= " + b + ")");
  } else if (al_equal(lang, "go")) {
    if (al_truthy(fixnump(nth(2n, e)))) {
      return ("func(v any) bool { switch n := v.(type) { case int64: return n == int64(" + b + "); " + "case int: return int64(n) == int64(" + b + "); case *int64: return n != nil && *n == int64(" + b + "); " + "default: return false } }(" + a + ")");
    } else {
      return ("alEqual(" + a + ", " + b + ")");
    }
  } else if (al_equal(lang, "cpp")) {
    return ("al_equal(" + a + ", " + b + ")");
  } else if (al_equal(lang, "kotlin")) {
    return ("((" + a + " as Any?) == (" + b + " as Any?))");
  } else if (al_equal(lang, "swift")) {
    return ("({ (x: Any?, y: Any?) -> Bool in " + "guard let x = x, let y = y else { return x == nil && y == nil }; " + "func integer(_ v: Any) -> Int64? { if type(of: v) == Int64.self { return v as? Int64 }; " + "if type(of: v) == Int.self, let i = v as? Int { return Int64(i) }; return nil }; " + "if let a = integer(x), let b = integer(y) { return a == b }; " + "guard type(of: x) == type(of: y), let a = x as? AnyHashable, let b = y as? AnyHashable " + "else { return false }; return a == b })(" + a + ", " + b + ")");
  } else if (al_equal(lang, "rust")) {
    const cls = xarT18StRsClassify(xarT18StRsInferOp(head(tail(e)), env, stbl), env, stbl);
    if (al_eq(al_at(cls, 0n), sym("opt"))) {
      return ("(" + a + ").as_ref().map_or(false, |v| *v == " + b + ")");
    } else {
      return ("(" + a + " == " + b + ")");
    }
  } else {
    return ("(" + a + " == " + b + ")");
  }
}

/** Compute closedness using native size and host integer counts, not source operators. */
// local
function xarT18ExactExpr(e: unknown, env: unknown, stbl: unknown, lang: string): string {
  const size = xarT18Expr(xarT18Op(sym("__xar_t18_map_size"), head(tail(e))), env, stbl, lang);
  const parts = xarT18ExactParts(tail(tail(e)), env, stbl, lang, null);
  const zero = ((al_equal(lang, "js") || al_equal(lang, "ts")) ? "0n" : (al_equal(lang, "kotlin") ? "0L" : "0"));
  return ("(" + size + (al_equal(lang, "erl") ? " =:= " : ((al_equal(lang, "js") || al_equal(lang, "ts")) ? " === " : " == ")) + ((parts === null) ? zero : ("(" + stringJoin(parts, " + ") + ")")) + ")");
}

/** Render one count contribution in the same host integer type as the map size. */
// local
function xarT18ExactPart(x: unknown, env: unknown, stbl: unknown, lang: string): string {
  if ((al_equal(lang, "go") && pairp(x) && al_eq(head(x), sym("if")))) {
    return ("func() int { if " + xarGoRenderCond(head(tail(x)), env, stbl) + " { return 1 }; return 0 }()");
  } else if (al_equal(lang, "erl")) {
    return ("(" + xarT18RenderOperand(x, env, stbl, lang) + ")");
  } else {
    return ("(" + xarT18RenderOperand(x, env, stbl, lang) + ")");
  }
}

/** Render the count contributions (each exactly zero or one) in the host numeral convention. */
// local
function xarT18ExactParts(xs: unknown, env: unknown, stbl: unknown, lang: string, acc: unknown): unknown {
  if (((xs === null) || mapp(head(xs)))) {
    return reverse(acc);
  } else {
    return xarT18ExactParts(tail(xs), env, stbl, lang, cons(xarT18ExactPart(head(xs), env, stbl, lang), acc));
  }
}

/** Remember source types inherited by generated Go lets so pointer-backed optionals can be unwrapped. */
export function xarT18GoLetType(name: unknown, rhs: unknown, env: unknown, stbl: unknown): unknown {
  if ((symbolp(name) &&
    al_truthy(stringEqAt(al_str(name), 0n, "__xar_t18_tmp")) &&
    symbolp(rhs) &&
    (!(stbl === null)))) {
    return (stbl.get(("__go_ltype_" + xarGoEnvLookup(al_str(rhs), env, stbl))) ?? null);
  } else {
    return null;
  }
}

/** Emit Swift's typed optional projection only for generated bodies that use it. */
export function xarT18SwiftPrelude(body: string): string {
  if (al_truthy(xarStrContainsP(body, "__alienT18Unwrap("))) {
    return "private func __alienT18Unwrap<T>(_ value: T?) -> T { value! }\n\n";
  } else {
    return "";
  }
}

/** Seed Rust host types for T18 projections, leaving unchanged functions on their existing path. */
export function xarT18RustFnTypes(lang: string, body: unknown, bounds: unknown, stbl: unknown, params: unknown): unknown {
  if (al_equal(lang, "rust")) {
    if (al_truthy(xarT18MarkerTreeP(body))) {
      return xarStblWithParamTys(mapPut(stbl, "__xar_t18_rust_scope", true), params);
    } else if (al_truthy(bounds)) {
      return xarStblWithParamTys(stbl, params);
    } else {
      return stbl;
    }
  } else {
    return stbl;
  }
}

/** Scope type tracking only to functions containing the lowered syntax. */
// local
function xarT18MarkerTreeP(e: unknown): boolean {
  return (
    pairp(e)
      ? (
        (!(al_eq(head(e), sym("quote"))))
          ? al_or(
            xarT18MarkerP(e),
            () => al_or(xarT18MarkerTreeP(head(e)), () => xarT18MarkerTreeP(tail(e)))
          )
          : null
      )
      : null
  );
}

/** Remove the host nullable wrapper, not the Alien value, once its nonnil test has succeeded. */
// local
function xarT18NonnilExpr(e: unknown, env: unknown, stbl: unknown, lang: string): string {
  const arg = head(tail(e));
  const v = xarT18RenderOperand(arg, env, stbl, lang);
  if ((al_equal(lang, "go") && symbolp(arg) && (!(stbl === null)))) {
    const tgt = (stbl.get(("__go_ltype_" + v)) ?? null);
    if ((stringp(tgt) && al_truthy(stringEqAt(tgt, 0n, "*")))) {
      return ("(*" + v + ")");
    } else {
      return v;
    }
  } else if (al_equal(lang, "cpp")) {
    return ("([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(" + v + ")");
  } else if (al_equal(lang, "swift")) {
    return ("__alienT18Unwrap(" + v + ")");
  } else if (al_equal(lang, "kotlin")) {
    return ("(" + v + "!!)");
  } else if (al_equal(lang, "rust")) {
    const c = xarT18StRsClassify(xarT18StRsInferOp(arg, env, stbl), env, stbl);
    if (al_eq(al_at(c, 0n), sym("opt"))) {
      return ("(" + v + ").as_ref().expect(\"non-nil binding\").clone()");
    } else {
      return v;
    }
  } else {
    return v;
  }
}

/** Central marker dispatch keeps target expression emitters limited to a single thin arm. */
export function xarT18Expr(e: unknown, env: unknown, stbl: unknown, lang: string): string {
  if (al_eq(head(e), sym("__xar_t18_rs_some"))) {
    return ("Some(" + xarT18RenderOperand(head(tail(e)), env, stbl, lang) + ")");
  } else if (al_eq(head(e), sym("__xar_t18_nonnil"))) {
    return xarT18NonnilExpr(e, env, stbl, lang);
  } else if (al_eq(head(e), sym("__xar_t18_equal"))) {
    return xarT18EqualExpr(e, env, stbl, lang);
  } else if (al_eq(head(e), sym("__xar_t18_exact"))) {
    return xarT18ExactExpr(e, env, stbl, lang);
  } else if (al_eq(head(e), sym("__xar_t18_nominal"))) {
    return xarT18NominalExpr(e, env, stbl, lang);
  } else if (al_eq(head(e), sym("__xar_t18_field"))) {
    return xarT18FieldExpr(e, env, stbl, lang);
  } else if ((al_equal(lang, "py") || al_equal(lang, "js") || al_equal(lang, "ts") || al_equal(lang, "erl"))) {
    return xarT18DynamicExpr(e, env, stbl, lang);
  } else {
    return xarT18StaticExpr(e, env, stbl, lang);
  }
}

/** Normalize a type symbol to lowercase with any leading uniqueness sigil stripped, or "nil"/"". */
// local
function xarT18StTyName(ty: unknown): string {
  if ((ty === null)) {
    return "nil";
  } else if (symbolp(ty)) {
    const [_b, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return nm;
  } else {
    return "";
  }
}

/** Expand bare non-refinement type aliases before classifying a kind or narrow target. */
// local
function xarT18StResolveTy(ty: unknown, env: unknown, stbl: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && (!(stbl === null)))) {
    return xarExpandTyAlias(ty, env, stbl, 8n);
  } else {
    return ty;
  }
}

/** Return the canonical stbl key when `ty` names a monomorphic user struct or ADT, else nil. */
// local
function xarT18StMonoNominalKey(ty: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!symbolp(ty)) || (ty === null))) {
    return null;
  } else {
    const raw = al_str(ty);
    const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
    const key = ((!(tmod === null)) ? (tmod + "/" + stringDowncase(mem)) : stringDowncase(raw));
    if (((stbl.has(("__is_struct_" + key)) || stbl.has(("__adt_dtag_" + key))) &&
      (!(stbl.has(("__type_tparams_" + key)))))) {
      return key;
    } else {
      return null;
    }
  }
}

/** Map a packed vector Alien type name to its concrete target spelling, or nil if not packed. */
// local
function xarT18StPackedVecType(nm: string, lang: string): unknown {
  if (al_equal(lang, "go")) {
    if (al_equal(nm, "i64-vec")) {
      return "[]int64";
    } else if (al_equal(nm, "f64-vec")) {
      return "[]float64";
    } else if (al_equal(nm, "f32-vec")) {
      return "[]float32";
    } else if (al_equal(nm, "i32-vec")) {
      return "[]int32";
    } else if (al_equal(nm, "u8-vec")) {
      return "[]uint8";
    } else {
      return null;
    }
  } else if (al_equal(lang, "cpp")) {
    if (al_equal(nm, "i64-vec")) {
      return "std::vector<int64_t>";
    } else if (al_equal(nm, "f64-vec")) {
      return "std::vector<double>";
    } else if (al_equal(nm, "f32-vec")) {
      return "std::vector<float>";
    } else if (al_equal(nm, "i32-vec")) {
      return "std::vector<int32_t>";
    } else if (al_equal(nm, "u8-vec")) {
      return "std::vector<uint8_t>";
    } else {
      return null;
    }
  } else if (al_equal(lang, "swift")) {
    if (al_equal(nm, "i64-vec")) {
      return "[Int64]";
    } else if (al_equal(nm, "f64-vec")) {
      return "[Double]";
    } else if (al_equal(nm, "f32-vec")) {
      return "[Float]";
    } else if (al_equal(nm, "i32-vec")) {
      return "[Int32]";
    } else if (al_equal(nm, "u8-vec")) {
      return "[UInt8]";
    } else {
      return null;
    }
  } else if (al_equal(lang, "kotlin")) {
    if (al_equal(nm, "i64-vec")) {
      return "LongArray";
    } else if (al_equal(nm, "f64-vec")) {
      return "DoubleArray";
    } else if (al_equal(nm, "f32-vec")) {
      return "FloatArray";
    } else if (al_equal(nm, "i32-vec")) {
      return "IntArray";
    } else if (al_equal(nm, "u8-vec")) {
      return "ByteArray";
    } else {
      return null;
    }
  } else if (al_equal(lang, "rust")) {
    if (al_equal(nm, "i64-vec")) {
      return "Vec<i64>";
    } else if (al_equal(nm, "f64-vec")) {
      return "Vec<f64>";
    } else if (al_equal(nm, "f32-vec")) {
      return "Vec<f32>";
    } else if (al_equal(nm, "i32-vec")) {
      return "Vec<i32>";
    } else if (al_equal(nm, "u8-vec")) {
      return "Vec<u8>";
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Look up the static Go local type recorded in `stbl` when `op-expr` is a tracked variable. */
// local
function xarT18StGoLtype(opExpr: unknown, env: unknown, stbl: unknown): unknown {
  if ((symbolp(opExpr) && (!(stbl === null)))) {
    const lt = (stbl.get(("__go_ltype_" + xarGoEnvLookup(al_str(opExpr), env, stbl))) ?? null);
    if (stringp(lt)) {
      return xarStripBlkCmts(lt);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Emit a Go `nil` test handling both untyped `any` values and typed pointer optionals `*T`. */
// local
function xarT18StGoNilKind(opExpr: unknown, v: string, env: unknown, stbl: unknown): string {
  const lt = xarT18StGoLtype(opExpr, env, stbl);
  if ((stringp(lt) && (al_len(lt) > 1n) && (al_at(lt, 0n) === 42n))) {
    if (al_equal(lt, "*bool")) {
      return ("(" + v + " == nil || !*" + v + ")");
    } else {
      return ("(" + v + " == nil)");
    }
  } else {
    return ("func(x any) bool { switch p := x.(type) { " + "case nil: return true; case bool: return !p; " + "case *int64: return p == nil; case *int: return p == nil; " + "case *float64: return p == nil; case *string: return p == nil; " + "case *bool: return p == nil || !*p; case *AlSym: return p == nil; " + "case *map[any]any: return p == nil; default: return false } }(" + v + ")");
  }
}

/** Emit a Go host-bool kind guard enforcing strict bool, fix61 range, and distinct `AlSym`. */
// local
function xarT18StGoKind(ty0: unknown, opExpr: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const lt = xarT18StGoLtype(opExpr, env, stbl);
  const pv = xarT18StPackedVecType(nm, "go");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return xarT18StGoNilKind(opExpr, v, env, stbl);
  } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return ("func(x any) bool { switch n := x.(type) { " + "case int64: return n >= -(int64(1)<<60) && n < (int64(1)<<60); " + "case int: m := int64(n); return m >= -(int64(1)<<60) && m < (int64(1)<<60); " + "case *int64: return n != nil && *n >= -(int64(1)<<60) && *n < (int64(1)<<60); " + "default: return false } }(" + v + ")");
  } else if (al_equal(nm, "int")) {
    return ("func(x any) bool { switch n := x.(type) { " + "case int64, int: return true; case *int64: return n != nil; default: return false } }(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("func(x any) bool { switch n := x.(type) { " + "case float64: return true; case *float64: return n != nil; default: return false } }(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
    return ("func(x any) bool { switch n := x.(type) { " + "case int64, int, float64: return true; case *int64: return n != nil; " + "case *float64: return n != nil; default: return false } }(" + v + ")");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string"))) {
    return ("func(x any) bool { switch s := x.(type) { " + "case string: return true; case *string: return s != nil; default: return false } }(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
    return ("func(x any) bool { switch s := x.(type) { " + "case AlSym: return true; case *AlSym: return s != nil; " + "case bool: return s; case *bool: return s != nil && *s; default: return false } }(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("func(x any) bool { switch p := x.(type) { " + "case nil, bool, *bool: return true; " + "case *int64: return p == nil; case *int: return p == nil; " + "case *float64: return p == nil; case *string: return p == nil; " + "case *AlSym: return p == nil; case *map[any]any: return p == nil; " + "default: return false } }(" + v + ")");
  } else if (al_equal(nm, "map")) {
    return xarT18StGoMapKind(lt, v);
  } else if (al_equal(nm, "pair")) {
    return ("func(x any) bool { switch p := x.(type) { " + "case AlPair: return true; case *AlPair: return p != nil; default: return false } }(" + v + ")");
  } else if ((!(pv === null))) {
    return ("func(x any) bool { _, ok := x.(" + pv + "); return ok }(" + v + ")");
  } else if ((!(nom === null))) {
    const tn = xarGoLookupPascal(al_str(ty), env, stbl, xarGoStblKw(stbl));
    return ("func(x any) bool { switch p := x.(type) { case " + tn + ": return true; case *" + tn + ": return p != nil; default: return false } }(" + v + ")");
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "go");
  }
}

/** Emit a Go narrowing conversion after a successful type guard, unwrapping pointer optionals. */
// local
function xarT18StGoAs(ty0: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const pv = xarT18StPackedVecType(nm, "go");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if ((al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int"))) {
    return ("alNarrow[int64](" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("func(x any) float64 { if p, ok := x.(*float64); ok && p != nil { return *p }; return x.(float64) }(" + v + ")");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return ("func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("func(x any) bool { switch b := x.(type) { case bool: return b; case *bool: return b != nil && *b; default: return false } }(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
    return ("func(x any) AlSym { switch s := x.(type) { case AlSym: return s; case *AlSym: if s != nil { return *s }; case bool: if s { return alSym(\"t\") } }; return x.(AlSym) }(" + v + ")");
  } else if ((al_equal(nm, "map") || al_truthy(xarT15RecordP(ty)))) {
    return ("func(x any) map[any]any { if p, ok := x.(*map[any]any); ok && p != nil { return *p }; return x.(map[any]any) }(" + v + ")");
  } else if ((al_equal(nm, "num") || al_equal(nm, "number") || al_equal(nm, "any") || al_equal(nm, "val"))) {
    return ("any(" + v + ")");
  } else if (al_equal(nm, "nil")) {
    return "nil";
  } else if (al_equal(nm, "pair")) {
    return ("func(x any) AlPair { if p, ok := x.(*AlPair); ok && p != nil { return *p }; return x.(AlPair) }(" + v + ")");
  } else if ((!(pv === null))) {
    return ("func(x any) " + pv + " { return x.(" + pv + ") }(" + v + ")");
  } else if ((!(nom === null))) {
    const tn = xarGoLookupPascal(al_str(ty), env, stbl, xarGoStblKw(stbl));
    return ("func(x any) " + tn + " { if p, ok := x.(*" + tn + "); ok && p != nil { return *p }; return x.(" + tn + ") }(" + v + ")");
  } else {
    return xarT18Unsupported(("type narrow " + formatSexp(ty0)), "go");
  }
}

/** Emit a Go map-kind guard handling `map[any]any`, `map[AlSym]any`, pointer optionals, and typed maps. */
// local
function xarT18StGoMapKind(lt: unknown, v: string): string {
  if ((stringp(lt) && al_truthy(stringEqAt(lt, 0n, "map[")))) {
    return ("(" + v + " != nil)");
  } else {
    return ("func(x any) bool { switch m := x.(type) { " + "case map[any]any: return m != nil; " + "case *map[any]any: return m != nil && *m != nil; " + "case map[AlSym]any: return m != nil; " + "case *map[AlSym]any: return m != nil && *m != nil; " + "default: return false } }(" + v + ")");
  }
}

/** True when a Go local type string is a typed map whose key type accepts `AlSym` (`map[AlSym]...`). */
// local
function xarT18StGoAlsymMapP(lt: unknown): boolean {
  return (stringp(lt) ? stringEqAt(lt, 0n, "map[AlSym]") : null);
}

/** True when a Go local type string is a typed map with a non-`any`, non-`AlSym` key type. */
// local
function xarT18StGoOtherMapP(lt: unknown): boolean {
  return (
    stringp(lt)
      ? (
        al_truthy(stringEqAt(lt, 0n, "map["))
          ? (
            al_bool((!(al_truthy(stringEqAt(lt, 0n, "map[any]"))))) &&
            al_bool((!(al_truthy(stringEqAt(lt, 0n, "map[AlSym]")))))
          )
          : null
      )
      : null
  );
}

/** Dispatch all Wave-T18 internal markers for Go. */
// local
function xarT18StGoExpr(expr: unknown, env: unknown, stbl: unknown): string {
  const h = head(expr);
  if (al_eq(h, sym("__xar_t18_failure"))) {
    return "func() any { panic(\"Match failure\") }()";
  } else if (al_eq(h, sym("__xar_t18_kind"))) {
    return xarT18StGoKind(head(tail(expr)), nth(2n, expr), xarT18RenderOperand(nth(2n, expr), env, stbl, "go"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_as"))) {
    return xarT18StGoAs(head(tail(expr)), xarT18RenderOperand(nth(2n, expr), env, stbl, "go"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_map_has"))) {
    const mop = head(tail(expr));
    const lt = xarT18StGoLtype(mop, env, stbl);
    const m = xarT18RenderOperand(mop, env, stbl, "go");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "go");
    if (al_truthy(xarT18StGoAlsymMapP(lt))) {
      return ("func() bool { if " + m + " == nil { return false }; _, ok := " + m + "[" + k + "]; return ok }()");
    } else if (al_truthy(xarT18StGoOtherMapP(lt))) {
      return "false";
    } else {
      return ("func(m any, k any) bool { switch mp := m.(type) { " + "case map[any]any: _, ok := mp[k]; return ok; " + "case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; " + "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; " + "case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; " + "default: return false } }(" + m + ", " + k + ")");
    }
  } else if (al_eq(h, sym("__xar_t18_map_get"))) {
    const mop = head(tail(expr));
    const lt = xarT18StGoLtype(mop, env, stbl);
    const m = xarT18RenderOperand(mop, env, stbl, "go");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "go");
    if (al_truthy(xarT18StGoAlsymMapP(lt))) {
      return ("func() any { if " + m + " == nil { return nil }; v, ok := " + m + "[" + k + "]; if !ok { return nil }; return v }()");
    } else if (al_truthy(xarT18StGoOtherMapP(lt))) {
      return "nil";
    } else {
      return ("func(m any, k any) any { switch mp := m.(type) { " + "case map[any]any: return mp[k]; " + "case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; " + "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; " + "case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; " + "default: return nil } }(" + m + ", " + k + ")");
    }
  } else if (al_eq(h, sym("__xar_t18_map_size"))) {
    const mop = head(tail(expr));
    const lt = xarT18StGoLtype(mop, env, stbl);
    const m = xarT18RenderOperand(mop, env, stbl, "go");
    if ((stringp(lt) && al_truthy(stringEqAt(lt, 0n, "map[")))) {
      return ("func() int { if " + m + " == nil { return -1 }; return len(" + m + ") }()");
    } else {
      return ("func(m any) int { switch mp := m.(type) { " + "case map[any]any: return len(mp); " + "case *map[any]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); " + "case map[AlSym]any: return len(mp); " + "case *map[AlSym]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); " + "default: return -1 } }(" + m + ")");
    }
  } else {
    return xarT18Unsupported(("marker " + formatSexp(h)), "go");
  }
}

/** Emit a C++20 host-bool kind guard handling `AlVal`, `std::optional`, and concrete types cleanly. */
// local
function xarT18StCppKind(ty0: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const pv = xarT18StPackedVecType(nm, "cpp");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return ("al_is_null(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_integral_v<_D> && !std::is_same_v<_D, bool>) { " + "const int64_t _n = static_cast<int64_t>(_x); return _n >= -(int64_t{1} << 60) && _n < (int64_t{1} << 60); } " + "else if constexpr (std::is_same_v<_D, AlVal>) { " + "return _x.is_int() && _x.iv >= -(int64_t{1} << 60) && _x.iv < (int64_t{1} << 60); } " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " + "const AlVal _v(*_x); return _v.is_int() && _v.iv >= -(int64_t{1} << 60) && _v.iv < (int64_t{1} << 60); } " + "else { (void)_x; return false; } }(" + v + "))");
  } else if (al_equal(nm, "int")) {
    return ("al_is_int(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("al_is_f64(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
    return ("([&](const auto& _x) -> bool { return al_is_int(_x) || al_is_f64(_x); }(" + v + "))");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string"))) {
    return ("al_is_str(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
    return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, bool>) return _x; " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.is_sym() || _x.kind == AlVal::Kind::Bool; " + "else if constexpr (requires { _x.name; requires std::is_same_v<std::decay_t<decltype(_x.name)>, std::string>; }) { (void)_x; return true; } " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " + "const AlVal _v(*_x); return _v.is_sym() || _v.kind == AlVal::Kind::Bool; } " + "else { (void)_x; return false; } }(" + v + "))");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, bool> || std::is_same_v<_D, std::nullptr_t>) { (void)_x; return true; } " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Nil || _x.kind == AlVal::Kind::Bool; " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return true; " + "const AlVal _v(*_x); return _v.kind == AlVal::Kind::Nil || _v.kind == AlVal::Kind::Bool; } " + "else { (void)_x; return false; } }(" + v + "))");
  } else if (al_equal(nm, "map")) {
    return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " + "using _E = std::decay_t<decltype(*_x)>; " + "if constexpr (requires { typename _E::mapped_type; }) return true; " + "else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; " + "else return false; } " + "else { (void)_x; return false; } }(" + v + "))");
  } else if (al_equal(nm, "pair")) {
    return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, AlPair> || requires { _x.first; _x.second; }) { (void)_x; return true; } " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlPair>() != nullptr; " + "else if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is_pair(*_x); " + "else { (void)_x; return false; } }(" + v + "))");
  } else if ((!(pv === null))) {
    return ("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<" + pv + ">(*_x); else return al_is<" + pv + ">(_x); }(" + v + "))");
  } else if ((!(nom === null))) {
    const tn = xarCppLookupPascal(al_str(ty), env, stbl, xarCppStblKw(stbl));
    return ("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<" + tn + ">(*_x); else return al_is<" + tn + ">(_x); }(" + v + "))");
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "cpp");
  }
}

/** Emit a C++20 narrowing conversion through `al_narrow<T>`, keeping `AlSym` handling for `true`. */
// local
function xarT18StCppAs(ty0: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const pv = xarT18StPackedVecType(nm, "cpp");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if ((al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int"))) {
    return ("al_narrow<int64_t>(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("al_narrow<double>(" + v + ")");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return ("al_narrow<std::string>(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("al_narrow<bool>(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
    return ("([&](const auto& _x) -> AlSym { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, bool>) return al_sym(_x ? \"t\" : \"nil\"); " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Bool ? al_sym(\"t\") : AlSym{_x.sv}; " + "else return al_narrow<AlSym>(_x); }(" + v + "))");
  } else if ((al_equal(nm, "map") || al_truthy(xarT15RecordP(ty)))) {
    return ("al_narrow<AlMap>(" + v + ")");
  } else if ((al_equal(nm, "num") || al_equal(nm, "number") || al_equal(nm, "any") || al_equal(nm, "val"))) {
    return ("AlVal(" + v + ")");
  } else if (al_equal(nm, "nil")) {
    return "nullptr";
  } else if (al_equal(nm, "pair")) {
    return ("al_narrow<AlPair>(" + v + ")");
  } else if ((!(pv === null))) {
    return ("al_narrow<" + pv + ">(" + v + ")");
  } else if ((!(nom === null))) {
    return ("al_narrow<" + xarCppLookupPascal(al_str(ty), env, stbl, xarCppStblKw(stbl)) + ">(" + v + ")");
  } else {
    return xarT18Unsupported(("type narrow " + formatSexp(ty0)), "cpp");
  }
}

/** Dispatch all Wave-T18 internal markers for C++20. */
// local
function xarT18StCppExpr(expr: unknown, env: unknown, stbl: unknown): string {
  const h = head(expr);
  if (al_eq(h, sym("__xar_t18_failure"))) {
    return "al_error(\"Match failure\")";
  } else if (al_eq(h, sym("__xar_t18_kind"))) {
    return xarT18StCppKind(head(tail(expr)), xarT18RenderOperand(nth(2n, expr), env, stbl, "cpp"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_as"))) {
    return xarT18StCppAs(head(tail(expr)), xarT18RenderOperand(nth(2n, expr), env, stbl, "cpp"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_map_has"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "cpp");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "cpp");
    return ("([&](const auto& _m, const auto& _k) -> bool { " + "if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); " + "else return al_has(_m, _k); }(" + m + ", " + k + "))");
  } else if (al_eq(h, sym("__xar_t18_map_get"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "cpp");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "cpp");
    return ("([&](const auto& _m, const auto& _k) -> AlVal { " + "if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; " + "else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(" + m + ", " + k + "))");
  } else if (al_eq(h, sym("__xar_t18_map_size"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "cpp");
    return ("([&](const auto& _m) -> int64_t { using _D = std::decay_t<decltype(_m)>; " + "if constexpr (requires { typename _D::mapped_type; _m.size(); }) return static_cast<int64_t>(_m.size()); " + "else if constexpr (std::is_same_v<_D, AlVal>) { if (const auto* _mp = _m.template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } " + "else if constexpr (requires { _m.has_value(); *_m; }) { if (!_m.has_value()) return -1; " + "using _E = std::decay_t<decltype(*_m)>; " + "if constexpr (requires { typename _E::mapped_type; _m->size(); }) return static_cast<int64_t>(_m->size()); " + "else if constexpr (std::is_same_v<_E, AlVal>) { if (const auto* _mp = _m->template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } " + "else return -1; } else { (void)_m; return -1; } }(" + m + "))");
  } else {
    return xarT18Unsupported(("marker " + formatSexp(h)), "cpp");
  }
}

/** Emit a Swift host-Bool kind guard; fails closed on `sym` since Swift erases symbols to `String`. */
// local
function xarT18StSwKind(ty0: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const pv = xarT18StPackedVecType(nm, "swift");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; " + "if let b = v as? Bool { return !b }; " + "if case Optional<Any>.none = v { return true }; return false }(" + v + "))");
  } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; " + "if let n = v as? Int64 { return n >= -(Int64(1) << 60) && n < (Int64(1) << 60) }; " + "if let n = v as? Int { let m = Int64(n); return m >= -(Int64(1) << 60) && m < (Int64(1) << 60) }; " + "return false }(" + v + "))");
  } else if (al_equal(nm, "int")) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) }(" + v + "))");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is Double }(" + v + "))");
  } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) || (v is Double) }(" + v + "))");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is String }(" + v + "))");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; " + "if v is Bool { return true }; if case Optional<Any>.none = v { return true }; return false }(" + v + "))");
  } else if (al_equal(nm, "map")) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is [AnyHashable: Any] }(" + v + "))");
  } else if ((!(pv === null))) {
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is " + pv + " }(" + v + "))");
  } else if ((!(nom === null))) {
    const tn = xarSwLookupPascal(al_str(ty), env, stbl, xarSwStblKw(stbl));
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is " + tn + " }(" + v + "))");
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "swift");
  }
}

/** Emit a Swift narrowing conversion that accepts both `Any`/`T` and `Any?`/`T?` without cast warnings. */
// local
function xarT18StSwAs(ty0: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const pv = xarT18StPackedVecType(nm, "swift");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return ("({ (_ x: Any?) -> Int64 in if let n = x as? Int64 { return n }; " + "if let n = x as? Int { return Int64(n) }; fatalError(\"Match narrow failed\") }(" + v + "))");
  } else if (al_equal(nm, "int")) {
    return ("({ (_ x: Any?) -> Int in if let n = x as? Int { return n }; " + "if let n = x as? Int64 { return Int(n) }; fatalError(\"Match narrow failed\") }(" + v + "))");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("({ (_ x: Any?) -> Double in x as! Double }(" + v + "))");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return ("({ (_ x: Any?) -> String in x as! String }(" + v + "))");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("({ (_ x: Any?) -> Bool in (x as? Bool) ?? false }(" + v + "))");
  } else if ((al_equal(nm, "map") || al_truthy(xarT15RecordP(ty)))) {
    return ("({ (_ x: Any?) -> [AnyHashable: Any] in x as! [AnyHashable: Any] }(" + v + "))");
  } else if ((al_equal(nm, "num") || al_equal(nm, "number") || al_equal(nm, "any") || al_equal(nm, "val"))) {
    return ("(" + v + ")");
  } else if (al_equal(nm, "nil")) {
    return "nil";
  } else if ((!(pv === null))) {
    return ("({ (_ x: Any?) -> " + pv + " in x as! " + pv + " }(" + v + "))");
  } else if ((!(nom === null))) {
    const tn = xarSwLookupPascal(al_str(ty), env, stbl, xarSwStblKw(stbl));
    return ("({ (_ x: Any?) -> " + tn + " in x as! " + tn + " }(" + v + "))");
  } else {
    return xarT18Unsupported(("type narrow " + formatSexp(ty0)), "swift");
  }
}

/** Dispatch all Wave-T18 internal markers for Swift, unwrapping boxed `Optional<Any>.none` on reads. */
// local
function xarT18StSwExpr(expr: unknown, env: unknown, stbl: unknown): string {
  const h = head(expr);
  if (al_eq(h, sym("__xar_t18_failure"))) {
    return "fatalError(\"Match failure\")";
  } else if (al_eq(h, sym("__xar_t18_kind"))) {
    return xarT18StSwKind(head(tail(expr)), xarT18RenderOperand(nth(2n, expr), env, stbl, "swift"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_as"))) {
    return xarT18StSwAs(head(tail(expr)), xarT18RenderOperand(nth(2n, expr), env, stbl, "swift"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_sym_kind"))) {
    const v = xarT18RenderOperand(head(tail(expr)), env, stbl, "swift");
    return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; " + "if v is String { return true }; if let b = v as? Bool { return b }; return false }(" + v + "))");
  } else if (al_eq(h, sym("__xar_t18_sym_as"))) {
    const v = xarT18RenderOperand(head(tail(expr)), env, stbl, "swift");
    return ("({ (_ x: Any?) -> String in if let s = x as? String { return s }; " + "if let b = x as? Bool, b { return \"t\" }; fatalError(\"Match narrow failed\") }(" + v + "))");
  } else if (al_eq(h, sym("__xar_t18_map_has"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "swift");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "swift");
    return ("({ (_ m: Any?, _ k: AnyHashable) -> Bool in " + "guard let d = m as? [AnyHashable: Any] else { return false }; " + "return d.index(forKey: k) != nil }(" + m + ", " + k + "))");
  } else if (al_eq(h, sym("__xar_t18_map_get"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "swift");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "swift");
    return ("({ (_ m: Any?, _ k: AnyHashable) -> Any? in " + "guard let d = m as? [AnyHashable: Any], let v = d[k] else { return nil }; " + "if case Optional<Any>.none = v { return nil }; return v }(" + m + ", " + k + "))");
  } else if (al_eq(h, sym("__xar_t18_map_size"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "swift");
    return ("({ (_ m: Any?) -> Int64 in " + "guard let d = m as? [AnyHashable: Any] else { return -1 }; " + "return Int64(d.count) }(" + m + "))");
  } else {
    return xarT18Unsupported(("marker " + formatSexp(h)), "swift");
  }
}

/** Emit a Kotlin host-Boolean kind guard; fails closed on `sym` since Kotlin erases symbols to `String`. */
// local
function xarT18StKtKind(ty0: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const pv = xarT18StPackedVecType(nm, "kotlin");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return ("((" + v + " as Any?).let { _x -> _x == null || _x == false })");
  } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return ("((" + v + " as Any?).let { _x -> when (_x) { " + "is Long -> _x >= -(1L shl 60) && _x < (1L shl 60); " + "is Int -> true; else -> false } })");
  } else if (al_equal(nm, "int")) {
    return ("((" + v + " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger })");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("((" + v + " as Any?) is Double)");
  } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
    return ("((" + v + " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger || _x is Double })");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return ("((" + v + " as Any?) is String)");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("((" + v + " as Any?).let { _x -> _x == null || _x is Boolean })");
  } else if (al_equal(nm, "map")) {
    return ("((" + v + " as Any?) is Map<*, *>)");
  } else if (al_equal(nm, "pair")) {
    return ("((" + v + " as Any?) is Pair<*, *>)");
  } else if (al_equal(nm, "fn")) {
    return ("((" + v + " as Any?) is Function<*>)");
  } else if ((!(pv === null))) {
    return ("((" + v + " as Any?) is " + pv + ")");
  } else if ((!(nom === null))) {
    return ("((" + v + " as Any?) is " + xarKtLookupPascal(al_str(ty), env, stbl, xarKtStblKw(stbl)) + ")");
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "kotlin");
  }
}

/** Emit a Kotlin narrowing cast after a successful type guard, widening `Int` to `Long` when needed. */
// local
function xarT18StKtAs(ty0: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const pv = xarT18StPackedVecType(nm, "kotlin");
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if ((al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int"))) {
    return ("((" + v + " as Any?).let { _x -> when (_x) { is Long -> _x; is Int -> _x.toLong(); else -> _x as Long } })");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("((" + v + " as Any?) as Double)");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return ("((" + v + " as Any?) as String)");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("((" + v + " as Any?).let { _x -> (_x as? Boolean) ?: false })");
  } else if ((al_equal(nm, "map") || al_truthy(xarT15RecordP(ty)))) {
    return ("((" + v + " as Any?) as Map<Any?, Any?>)");
  } else if ((al_equal(nm, "num") || al_equal(nm, "number") || al_equal(nm, "any") || al_equal(nm, "val"))) {
    return ("(" + v + " as Any?)");
  } else if (al_equal(nm, "nil")) {
    return "null";
  } else if (al_equal(nm, "pair")) {
    return ("((" + v + " as Any?) as Pair<Any?, Any?>)");
  } else if ((!(pv === null))) {
    return ("((" + v + " as Any?) as " + pv + ")");
  } else if ((!(nom === null))) {
    return ("((" + v + " as Any?) as " + xarKtLookupPascal(al_str(ty), env, stbl, xarKtStblKw(stbl)) + ")");
  } else {
    return xarT18Unsupported(("type narrow " + formatSexp(ty0)), "kotlin");
  }
}

/** Dispatch all Wave-T18 internal markers for Kotlin. */
// local
function xarT18StKtExpr(expr: unknown, env: unknown, stbl: unknown): string {
  const h = head(expr);
  if (al_eq(h, sym("__xar_t18_failure"))) {
    return "error(\"Match failure\")";
  } else if (al_eq(h, sym("__xar_t18_kind"))) {
    return xarT18StKtKind(head(tail(expr)), xarT18RenderOperand(nth(2n, expr), env, stbl, "kotlin"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_as"))) {
    return xarT18StKtAs(head(tail(expr)), xarT18RenderOperand(nth(2n, expr), env, stbl, "kotlin"), env, stbl);
  } else if (al_eq(h, sym("__xar_t18_sym_kind"))) {
    const v = xarT18RenderOperand(head(tail(expr)), env, stbl, "kotlin");
    return ("((" + v + " as Any?).let { _x -> _x is String || _x == true })");
  } else if (al_eq(h, sym("__xar_t18_sym_as"))) {
    const v = xarT18RenderOperand(head(tail(expr)), env, stbl, "kotlin");
    return ("((" + v + " as Any?).let { _x -> when (_x) { is String -> _x; true -> \"t\"; else -> _x as String } })");
  } else if (al_eq(h, sym("__xar_t18_map_has"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "kotlin");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "kotlin");
    return ("((" + m + " as Any?).let { _m -> _m is Map<*, *> && _m.containsKey(" + k + ") })");
  } else if (al_eq(h, sym("__xar_t18_map_get"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "kotlin");
    const k = xarT18RenderOperand(nth(2n, expr), env, stbl, "kotlin");
    return ("((" + m + " as Any?).let { _m -> if (_m is Map<*, *>) _m[" + k + "] else null })");
  } else if (al_eq(h, sym("__xar_t18_map_size"))) {
    const m = xarT18RenderOperand(head(tail(expr)), env, stbl, "kotlin");
    return ("((" + m + " as Any?).let { _m -> if (_m is Map<*, *>) _m.size.toLong() else -1L })");
  } else {
    return xarT18Unsupported(("marker " + formatSexp(h)), "kotlin");
  }
}

/** True when every alternative of a flattened `(or ...)` union resolves to a structural record. */
// local
function xarT18StRsAllRecordsP(ms: unknown, env: unknown, stbl: unknown): boolean {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xarT15RecordP(xarT18StResolveTy(head(ms), env, stbl)))) {
    return xarT18StRsAllRecordsP(tail(ms), env, stbl);
  } else {
    return null;
  }
}

/** Infer the raw Alien type of an operand expression in Rust, looking through T18 internal wrappers. */
// local
function xarT18StRsInferOp(opExpr: unknown, env: unknown, stbl: unknown): unknown {
  if ((pairp(opExpr) && al_eq(head(opExpr), sym("__xar_t18_nonnil")))) {
    const raw = xarT18StRsInferOp(head(tail(opExpr)), env, stbl);
    const cls = xarT18StRsClassify(raw, env, stbl);
    if (al_eq(al_at(cls, 0n), sym("opt"))) {
      return al_at(cls, 1n);
    } else {
      return raw;
    }
  } else if ((pairp(opExpr) && al_eq(head(opExpr), sym("__xar_t18_as")))) {
    return head(tail(opExpr));
  } else if ((pairp(opExpr) &&
    (al_eq(head(opExpr), sym("__xar_t18_map_get")) ||
      al_eq(head(opExpr), sym("__xar_t18_map_get_req"))))) {
    const mc0 = xarT18StRsClassify(xarT18StRsInferOp(head(tail(opExpr)), env, stbl), env, stbl);
    const mc = (al_eq(al_at(mc0, 0n), sym("opt")) ? xarT18StRsClassify(al_at(mc0, 1n), env, stbl) : mc0);
    const vty = al_at(mc, 1n);
    if ((!(al_eq(al_at(mc, 0n), sym("hmap"))))) {
      return sym("any");
    } else if ((al_eq(head(opExpr), sym("__xar_t18_map_get_req")) ||
      al_truthy(xarTyOptP(xarCanonOrNilTy(vty))))) {
      return vty;
    } else {
      return [sym("?"), vty];
    }
  } else {
    return xarInferArgTy(opExpr, stbl);
  }
}

/** Classify a resolved Alien type into `(vec tag detail)` describing its concrete Rust representation. */
// local
function xarT18StRsClassify(rawTy: unknown, env: unknown, stbl: unknown): readonly unknown[] {
  const ty = xarCanonOrNilTy(xarT18StResolveTy(rawTy, env, stbl));
  if ((ty === null)) {
    return [sym("dyn"), null];
  } else if (al_truthy(xarT15RecordP(ty))) {
    return [sym("umap"), null];
  } else if (symbolp(ty)) {
    const nm = xarT18StTyName(ty);
    const nom = xarT18StMonoNominalKey(ty, env, stbl);
    if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return [sym("i64"), null];
    } else if (al_equal(nm, "int")) {
      return [sym("int"), null];
    } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
      return [sym("f64"), null];
    } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
      return [sym("num"), null];
    } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
      return [sym("bool"), null];
    } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
      return [sym("str"), null];
    } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
      return [sym("sym"), null];
    } else if (al_equal(nm, "map")) {
      return [sym("umap"), null];
    } else if ((!(xarT18StPackedVecType(nm, "rust") === null))) {
      return [sym("pvec"), nm];
    } else if ((!(nom === null))) {
      return [sym("nom"), nom];
    } else {
      return [sym("dyn"), null];
    }
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_b, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    if ((al_equal(hn, "?") && pairp(tail(ty)))) {
      return [sym("opt"), head(tail(ty))];
    } else if (al_equal(hn, "map")) {
      const vt = ((pairp(tail(ty)) && pairp(tail(tail(ty)))) ? nth(2n, ty) : sym("any"));
      const vc = xarT18StRsClassify(vt, env, stbl);
      if (al_eq(al_at(vc, 0n), sym("dyn"))) {
        return [sym("umap"), null];
      } else {
        return [sym("hmap"), vt];
      }
    } else if ((al_equal(hn, "or") &&
      pairp(tail(ty)) &&
      al_truthy(xarT18StRsAllRecordsP(xarFlattenOrArgs(tail(ty)), env, stbl)))) {
      return [sym("umap"), null];
    } else {
      return [sym("dyn"), null];
    }
  } else {
    return [sym("dyn"), null];
  }
}

/** True when `ty` names a concrete Rust-decidable kind (used to return `false` on disjoint concrete values). */
// local
function xarT18StRsKnownKindP(nm: string, ty: unknown, env: unknown, stbl: unknown): boolean {
  return (
    al_equal(nm, "nil")
      ? true
      : al_or(
        xarStrEq2(nm, "i64", "fixnum"),
        () => (
          al_equal(nm, "int")
            ? true
            : al_or(
              xarStrEq2(nm, "f64", "float"),
              () => al_or(
                xarStrEq2(nm, "num", "number"),
                () => al_or(
                  xarStrEq2(nm, "bool", "boolean"),
                  () => (
                    al_equal(nm, "str")
                      ? true
                      : (
                        al_equal(nm, "string")
                          ? true
                          : (
                            al_equal(nm, "slice")
                              ? true
                              : al_or(
                                xarStrEq2(nm, "sym", "symbol"),
                                () => (
                                  al_equal(nm, "map") ||
                                  (
                                    al_bool((!(xarT18StPackedVecType(nm, "rust") === null))) ||
                                    al_bool((!(xarT18StMonoNominalKey(ty, env, stbl) === null)))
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

/** Emit a Rust kind test on a known non-`Option` concrete type, failing closed on unknown kinds. */
// local
function xarT18StRsKindConcrete(cls: readonly unknown[], ty0: unknown, ty: unknown, nm: string, v: string, env: unknown, stbl: unknown): string {
  const tag = al_at(cls, 0n);
  const det = al_at(cls, 1n);
  const nname = xarT11NumName(stbl);
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if ((!(al_truthy(xarT18StRsKnownKindP(nm, ty, env, stbl))))) {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "rust");
  } else if (al_eq(tag, sym("i64"))) {
    if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return ("((" + v + ") >= -(1_i64 << 60) && (" + v + ") < (1_i64 << 60))");
    } else if ((al_equal(nm, "int") || al_truthy(xarStrEq2(nm, "num", "number")))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("int"))) {
    if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return ("((" + v + ") >= -(1_i128 << 60) && (" + v + ") < (1_i128 << 60))");
    } else if ((al_equal(nm, "int") || al_truthy(xarStrEq2(nm, "num", "number")))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("num"))) {
    if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return ("matches!(" + v + ", " + nname + "::Int(__n) if __n >= -(1_i128 << 60) && __n < (1_i128 << 60))");
    } else if (al_equal(nm, "int")) {
      return ("matches!(" + v + ", " + nname + "::Int(_))");
    } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
      return ("matches!(" + v + ", " + nname + "::F64(_))");
    } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("f64"))) {
    if ((al_truthy(xarStrEq2(nm, "f64", "float")) || al_truthy(xarStrEq2(nm, "num", "number")))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("bool"))) {
    if (al_equal(nm, "nil")) {
      return ("(!(" + v + "))");
    } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
      return "true";
    } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
      return ("(" + v + ")");
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("str"))) {
    if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("sym"))) {
    if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
      return "true";
    } else {
      return "false";
    }
  } else if ((al_eq(tag, sym("hmap")) || al_eq(tag, sym("umap")))) {
    if (al_equal(nm, "map")) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("pvec"))) {
    if (al_equal(det, nm)) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, sym("nom"))) {
    if (((!(nom === null)) && al_equal(det, nom))) {
      return "true";
    } else {
      return "false";
    }
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "rust");
  }
}

/** Emit a Rust view-mode kind predicate on a universal value (matching `xa_render_py_js_ts_rust_expr` predicates). */
// local
function xarT18StRsKindDyn(nm: string, v: string): string {
  if (al_equal(nm, "nil")) {
    return ("(" + v + ").is_none()");
  } else if (al_equal(nm, "map")) {
    return ("mapp(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return ("fixnump(" + v + ")");
  } else if (al_equal(nm, "int")) {
    return ("intp(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return ("f64p(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
    return ("numberp(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    return ("boolp(" + v + ")");
  } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
    return ("stringp(" + v + ")");
  } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
    return ("symbolp(" + v + ")");
  } else if (al_equal(nm, "vec")) {
    return ("vecp(" + v + ")");
  } else if (al_equal(nm, "list")) {
    return ("listp(" + v + ")");
  } else {
    return ("al_is_" + xarSanitizeIdent(nm, "rust", new Map()) + "(" + v + ")");
  }
}

/** Emit a Rust kind test on `Option<Inner>`, preserving fix61, strict bool, and `Some(false)` nil. */
// local
function xarT18StRsKindOpt(innerTy: unknown, ty0: unknown, ty: unknown, nm: string, v: string, env: unknown, stbl: unknown): string {
  const ic = xarT18StRsClassify(innerTy, env, stbl);
  const itag = al_at(ic, 0n);
  const idet = al_at(ic, 1n);
  const nname = xarT11NumName(stbl);
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if (al_eq(itag, sym("dyn"))) {
    if (al_equal(nm, "nil")) {
      return ("(" + v + ").is_none()");
    } else {
      return ("(" + v + ").as_ref().map_or(false, |__v| " + xarT18StRsKindDyn(nm, "__v") + ")");
    }
  } else if ((!(al_truthy(xarT18StRsKnownKindP(nm, ty, env, stbl))))) {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "rust");
  } else if (al_equal(nm, "nil")) {
    if (al_eq(itag, sym("bool"))) {
      return ("(" + v + ").map_or(true, |__b| !__b)");
    } else {
      return ("(" + v + ").is_none()");
    }
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    if (al_eq(itag, sym("bool"))) {
      return "true";
    } else {
      return ("(" + v + ").is_none()");
    }
  } else if (al_eq(itag, sym("i64"))) {
    if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return ("(" + v + ").map_or(false, |__n| __n >= -(1_i64 << 60) && __n < (1_i64 << 60))");
    } else if ((al_equal(nm, "int") || al_truthy(xarStrEq2(nm, "num", "number")))) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("int"))) {
    if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return ("(" + v + ").map_or(false, |__n| __n >= -(1_i128 << 60) && __n < (1_i128 << 60))");
    } else if ((al_equal(nm, "int") || al_truthy(xarStrEq2(nm, "num", "number")))) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("num"))) {
    if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return ("(" + v + ").as_ref().map_or(false, |__v| matches!(__v, " + nname + "::Int(__n) if *__n >= -(1_i128 << 60) && *__n < (1_i128 << 60)))");
    } else if (al_equal(nm, "int")) {
      return ("(" + v + ").as_ref().map_or(false, |__v| matches!(__v, " + nname + "::Int(_)))");
    } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
      return ("(" + v + ").as_ref().map_or(false, |__v| matches!(__v, " + nname + "::F64(_)))");
    } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("bool"))) {
    if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
      return ("(" + v + ").unwrap_or(false)");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("f64"))) {
    if ((al_truthy(xarStrEq2(nm, "f64", "float")) || al_truthy(xarStrEq2(nm, "num", "number")))) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("str"))) {
    if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("sym"))) {
    if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if ((al_eq(itag, sym("hmap")) || al_eq(itag, sym("umap")))) {
    if (al_equal(nm, "map")) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("pvec"))) {
    if (al_equal(idet, nm)) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, sym("nom"))) {
    if (((!(nom === null)) && al_equal(idet, nom))) {
      return ("(" + v + ").is_some()");
    } else {
      return "false";
    }
  } else {
    return xarT18Unsupported(("type pattern " + formatSexp(ty0)), "rust");
  }
}

/** Emit a Rust narrowing expression for `Option<Inner>` without moving out of a reused scrutinee. */
// local
function xarT18StRsAsOpt(innerTy: unknown, ty0: unknown, ty: unknown, nm: string, v: string, env: unknown, stbl: unknown): string {
  const ic = xarT18StRsClassify(innerTy, env, stbl);
  const itag = al_at(ic, 0n);
  const idet = al_at(ic, 1n);
  const nname = xarT11NumName(stbl);
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if ((al_eq(itag, sym("i64")) && al_truthy(xarStrEq2(nm, "i64", "fixnum")))) {
    return ("((" + v + ").as_ref().unwrap().clone())");
  } else if ((al_eq(itag, sym("i64")) && al_equal(nm, "int"))) {
    return ("(*((" + v + ").as_ref().unwrap()) as i128)");
  } else if ((al_eq(itag, sym("int")) && al_truthy(xarStrEq2(nm, "i64", "fixnum")))) {
    return ("(*((" + v + ").as_ref().unwrap()) as i64)");
  } else if ((al_eq(itag, sym("int")) && al_equal(nm, "int"))) {
    return ("((" + v + ").as_ref().unwrap().clone())");
  } else if ((al_eq(itag, sym("num")) && al_truthy(xarStrEq2(nm, "i64", "fixnum")))) {
    return ("(match (" + v + ").as_ref().unwrap() { " + nname + "::Int(__n) => *__n as i64, _ => panic!(\"Match narrow failed\") })");
  } else if ((al_eq(itag, sym("num")) && al_equal(nm, "int"))) {
    return ("(match (" + v + ").as_ref().unwrap() { " + nname + "::Int(__n) => *__n, _ => panic!(\"Match narrow failed\") })");
  } else if ((al_eq(itag, sym("num")) && al_truthy(xarStrEq2(nm, "f64", "float")))) {
    return ("(match (" + v + ").as_ref().unwrap() { " + nname + "::F64(__f) => *__f, _ => panic!(\"Match narrow failed\") })");
  } else if ((al_eq(itag, sym("bool")) && al_truthy(xarStrEq2(nm, "bool", "boolean")))) {
    return ("((" + v + ").unwrap_or(false))");
  } else if (((al_eq(itag, sym("f64")) && al_truthy(xarStrEq2(nm, "f64", "float"))) ||
    (al_eq(itag, sym("str")) &&
      (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) ||
    (al_eq(itag, sym("sym")) && al_truthy(xarStrEq2(nm, "sym", "symbol"))) ||
    ((al_eq(itag, sym("hmap")) || al_eq(itag, sym("umap"))) &&
      (al_equal(nm, "map") || al_truthy(xarT15RecordP(ty)))) ||
    (al_eq(itag, sym("pvec")) && al_equal(idet, nm)) ||
    (al_eq(itag, sym("nom")) && (!(nom === null)) && al_equal(idet, nom)))) {
    return ("((" + v + ").as_ref().unwrap().clone())");
  } else {
    return xarT18Unsupported(("type narrow " + formatSexp(ty0) + " on optional"), "rust");
  }
}

/** Emit a Rust narrowing expression on a statically known concrete value, failing closed on `Val`. */
// local
function xarT18StRsAs(ty0: unknown, opExpr: unknown, v: string, env: unknown, stbl: unknown): string {
  const ty = xarT18StResolveTy(ty0, env, stbl);
  const nm = xarT18StTyName(ty);
  const cls = xarT18StRsClassify(xarT18StRsInferOp(opExpr, env, stbl), env, stbl);
  const tag = al_at(cls, 0n);
  const det = al_at(cls, 1n);
  const nname = xarT11NumName(stbl);
  const nom = xarT18StMonoNominalKey(ty, env, stbl);
  if (al_eq(tag, sym("opt"))) {
    return xarT18StRsAsOpt(det, ty0, ty, nm, v, env, stbl);
  } else if (al_eq(tag, sym("dyn"))) {
    return ("((" + v + ").clone())");
  } else if ((al_eq(tag, sym("i64")) && al_truthy(xarStrEq2(nm, "i64", "fixnum")))) {
    return v;
  } else if ((al_eq(tag, sym("i64")) && al_equal(nm, "int"))) {
    return ("((" + v + ") as i128)");
  } else if ((al_eq(tag, sym("int")) && al_truthy(xarStrEq2(nm, "i64", "fixnum")))) {
    return ("((" + v + ") as i64)");
  } else if ((al_eq(tag, sym("int")) && al_equal(nm, "int"))) {
    return v;
  } else if ((al_eq(tag, sym("num")) && al_truthy(xarStrEq2(nm, "i64", "fixnum")))) {
    return ("(match (" + v + ") { " + nname + "::Int(__n) => __n as i64, _ => panic!(\"Match narrow failed\") })");
  } else if ((al_eq(tag, sym("num")) && al_equal(nm, "int"))) {
    return ("(match (" + v + ") { " + nname + "::Int(__n) => __n, _ => panic!(\"Match narrow failed\") })");
  } else if ((al_eq(tag, sym("num")) && al_truthy(xarStrEq2(nm, "f64", "float")))) {
    return ("(match (" + v + ") { " + nname + "::F64(__f) => __f, _ => panic!(\"Match narrow failed\") })");
  } else if ((al_eq(tag, sym("num")) && al_truthy(xarStrEq2(nm, "num", "number")))) {
    return v;
  } else if (((al_eq(tag, sym("f64")) && al_truthy(xarStrEq2(nm, "f64", "float"))) ||
    (al_eq(tag, sym("bool")) && al_truthy(xarStrEq2(nm, "bool", "boolean"))))) {
    return v;
  } else if (((al_eq(tag, sym("str")) &&
      (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) ||
    (al_eq(tag, sym("sym")) && al_truthy(xarStrEq2(nm, "sym", "symbol"))) ||
    ((al_eq(tag, sym("hmap")) || al_eq(tag, sym("umap"))) &&
      (al_equal(nm, "map") || al_truthy(xarT15RecordP(ty)))) ||
    (al_eq(tag, sym("pvec")) && al_equal(det, nm)) ||
    (al_eq(tag, sym("nom")) && (!(nom === null)) && al_equal(det, nom)))) {
    return ("((" + v + ").clone())");
  } else {
    return xarT18Unsupported(("type narrow " + formatSexp(ty0)), "rust");
  }
}

/** Dispatch all Wave-T18 internal markers for Rust, failing closed on ambient `Val`/`AlienVal`. */
// local
function xarT18StRsExpr(expr: unknown, env: unknown, stbl: unknown): string {
  const h = head(expr);
  if (al_eq(h, sym("__xar_t18_failure"))) {
    return "panic!(\"Match failure\")";
  } else if (al_eq(h, sym("__xar_t18_kind"))) {
    const ty0 = head(tail(expr));
    const ty = xarT18StResolveTy(ty0, env, stbl);
    const nm = xarT18StTyName(ty);
    const op = nth(2n, expr);
    const v = xarT18RenderOperand(op, env, stbl, "rust");
    const cls = xarT18StRsClassify(xarT18StRsInferOp(op, env, stbl), env, stbl);
    if (al_eq(al_at(cls, 0n), sym("opt"))) {
      return xarT18StRsKindOpt(al_at(cls, 1n), ty0, ty, nm, v, env, stbl);
    } else if (al_eq(al_at(cls, 0n), sym("dyn"))) {
      return xarT18StRsKindDyn(nm, v);
    } else {
      return xarT18StRsKindConcrete(cls, ty0, ty, nm, v, env, stbl);
    }
  } else if (al_eq(h, sym("__xar_t18_as"))) {
    return xarT18StRsAs(head(tail(expr)), nth(2n, expr), xarT18RenderOperand(nth(2n, expr), env, stbl, "rust"), env, stbl);
  } else if ((al_eq(h, sym("__xar_t18_map_has")) ||
    al_eq(h, sym("__xar_t18_map_get")) ||
    al_eq(h, sym("__xar_t18_map_get_req")) ||
    al_eq(h, sym("__xar_t18_map_size")))) {
    const mOp = head(tail(expr));
    const ms = xarT18RenderOperand(mOp, env, stbl, "rust");
    const mc = xarT18StRsClassify(xarT18StRsInferOp(mOp, env, stbl), env, stbl);
    const tag = al_at(mc, 0n);
    const inner = (al_eq(tag, sym("opt")) ? xarT18StRsClassify(al_at(mc, 1n), env, stbl) : mc);
    const optHmap = (
      al_eq(tag, sym("opt")) &&
      (
        al_eq(al_at(inner, 0n), sym("hmap")) ||
        (al_eq(al_at(inner, 0n), sym("umap")) || al_eq(al_at(inner, 0n), sym("dyn")))
      )
    );
    const valOpt = (al_eq(al_at(inner, 0n), sym("hmap")) ? xarTyOptP(xarCanonOrNilTy(al_at(inner, 1n))) : null);
    if ((!(al_eq(tag, sym("hmap")) ||
      al_eq(tag, sym("umap")) ||
      al_eq(tag, sym("dyn")) ||
      al_truthy(optHmap)))) {
      return xarT18Unsupported("record pattern on universal map", "rust");
    } else if (al_eq(h, sym("__xar_t18_map_size"))) {
      if (al_truthy(optHmap)) {
        return ("(" + ms + ").as_ref().map_or(-1_i64, |__m| __m.len() as i64)");
      } else {
        return ("(((" + ms + ").len()) as i64)");
      }
    } else {
      const ks = xarT18RenderOperand(nth(2n, expr), env, stbl, "rust");
      if (al_eq(h, sym("__xar_t18_map_has"))) {
        if (al_truthy(optHmap)) {
          return ("(" + ms + ").as_ref().map_or(false, |__m| __m.contains_key(&(" + ks + ")))");
        } else {
          return ("((" + ms + ").contains_key(&(" + ks + ")))");
        }
      } else {
        const lookup = (
          al_truthy(optHmap)
            ? ("(" + ms + ").as_ref().and_then(|__m| __m.get(&(" + ks + ")).cloned())")
            : ("((" + ms + ").get(&(" + ks + ")).cloned())")
        );
        if (al_eq(h, sym("__xar_t18_map_get_req"))) {
          return (lookup + ".expect(\"record key present\")");
        } else if (al_truthy(valOpt)) {
          return (lookup + ".flatten()");
        } else {
          return lookup;
        }
      }
    }
  } else {
    return xarT18Unsupported(("marker " + formatSexp(h)), "rust");
  }
}

/** Render a Wave-T18 internal marker expression for Rust, Go, C++20, Swift, or Kotlin. */
export function xarT18StaticExpr(expr: unknown, env: unknown, stbl: unknown, lang: string): string {
  if (al_equal(lang, "go")) {
    return xarT18StGoExpr(expr, env, stbl);
  } else if (al_equal(lang, "cpp")) {
    return xarT18StCppExpr(expr, env, stbl);
  } else if (al_equal(lang, "swift")) {
    return xarT18StSwExpr(expr, env, stbl);
  } else if (al_equal(lang, "kotlin")) {
    return xarT18StKtExpr(expr, env, stbl);
  } else if (al_equal(lang, "rust")) {
    return xarT18StRsExpr(expr, env, stbl);
  } else {
    return xarT18Unsupported(("marker " + formatSexp(head(expr))), lang);
  }
}

