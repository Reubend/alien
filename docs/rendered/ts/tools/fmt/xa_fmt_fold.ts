// [Alien pure view (ts) | 154 fns, 0 structs | 0 effectful]
// effects: pmap=2
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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

/** Exact match with lib/macros.aln valid-binder-p on lowercased symbol name. */
export function xafValidMacroBinderP(low: unknown): unknown {
  if ((low === null)) {
    return null;
  } else {
    const n = al_len(low);
    if ((n === 0n)) {
      return null;
    } else if (al_equal(low, "nil")) {
      return null;
    } else if (al_equal(low, "|nil")) {
      return null;
    } else if (al_equal(low, "|")) {
      return null;
    } else if (al_equal(low, "t")) {
      return null;
    } else if ((al_at(low, 0n) === 58n)) {
      return null;
    } else if ((al_at(low, 0n) === 33n)) {
      return null;
    } else if (al_equal(low, "&rest")) {
      return null;
    } else if (al_equal(low, "quote")) {
      return null;
    } else if (al_equal(low, "quasiquote")) {
      return null;
    } else if (al_equal(low, "unquote")) {
      return null;
    } else if (al_equal(low, "unquote-splicing")) {
      return null;
    } else if (((n >= 5n) && al_equal(al_sub(low, 0n, 5n), "__xa_"))) {
      return null;
    } else if (((n >= 6n) && al_equal(al_sub(low, 0n, 6n), "__xam_"))) {
      return null;
    } else if (((n >= 7n) && al_equal(al_sub(low, 0n, 7n), "xa-std-"))) {
      return null;
    } else if ((bytesFindByte(low, 0n, 47n) >= 0n)) {
      return null;
    } else {
      return true;
    }
  }
}

/** Check whether a lowercased symbol ends with `#` (auto-gensym suffix syntax). */
export function xafHasTrailingHashP(low: unknown): unknown {
  if ((low === null)) {
    return null;
  } else {
    const n = al_len(low);
    return (al_bool((n >= 2n)) && al_bool((al_at(low, al_wrap((n - 1n))) === 35n)));
  }
}

/** Test whether a CST node is a symbol ending with `#`. */
export function xafHasTrailingHashNodeP(nd: unknown): unknown {
  return (al_truthy(xafIsSymNode(nd)) ? xafHasTrailingHashP(al_at(nd, 2n)) : null);
}

/** Identify valid auto-gensym names (`foo#`, excluding keywords, caps, and qualified paths). */
export function xafIsGsSymP(low: unknown): unknown {
  if ((low === null)) {
    return null;
  } else {
    const n = al_len(low);
    return (
      al_bool((n >= 2n)) &&
      (
        al_bool((al_at(low, al_wrap((n - 1n))) === 35n)) &&
        (
          al_bool((!(al_at(low, 0n) === 58n))) &&
          (al_bool((!(al_at(low, 0n) === 33n))) && al_bool((bytesFindByte(low, 0n, 47n) < 0n)))
        )
      )
    );
  }
}

/** Test whether a CST node is a valid auto-gensym symbol. */
export function xafIsGsNodeP(nd: unknown): unknown {
  return (al_truthy(xafIsSymNode(nd)) ? xafIsGsSymP(al_at(nd, 2n)) : null);
}

/** Extract the parameter name from either a plain symbol or a typed `(name Type)` parameter. */
export function xafParamLhsSym(nd: unknown): unknown {
  if (al_truthy(xafIsSymNode(nd))) {
    return al_at(nd, 2n);
  } else if ((al_eq(al_at(nd, 0n), sym("list")) &&
    pairp(al_at(nd, 1n)) &&
    al_truthy(xafIsSymNode(xafItemNode(head(al_at(nd, 1n))))))) {
    return al_at(xafItemNode(head(al_at(nd, 1n))), 2n);
  } else {
    return null;
  }
}

/** Unwrap the template body of either `` `form `` or `(quasiquote form)`. */
export function xafQqInner(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if ((al_eq(k, sym("quote")) && al_equal(al_at(nd, 1n), "`"))) {
    return xafItemNode(al_at(nd, 2n));
  } else if ((al_eq(k, sym("list")) &&
    (xafListLen(al_at(nd, 1n)) === 2n) &&
    al_equal(xafListHeadLow(nd), "quasiquote"))) {
    return xafItemNode(head(tail(al_at(nd, 1n))));
  } else {
    return null;
  }
}

/** Unwrap the expression inside either `,expr` or `(unquote expr)`. */
export function xafUnqInner(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if ((al_eq(k, sym("quote")) && al_equal(al_at(nd, 1n), ","))) {
    return xafItemNode(al_at(nd, 2n));
  } else if ((al_eq(k, sym("list")) &&
    (xafListLen(al_at(nd, 1n)) === 2n) &&
    al_equal(xafListHeadLow(nd), "unquote"))) {
    return xafItemNode(head(tail(al_at(nd, 1n))));
  } else {
    return null;
  }
}

/** Detect unquote-splicing forms (`,@x` or `(unquote-splicing x)`), which Tier 2 templates forbid. */
export function xafIsUnqSpliceP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  return (
    (al_eq(k, sym("quote")) && al_equal(al_at(nd, 1n), ",@")) ||
    (al_eq(k, sym("list")) && al_equal(xafListHeadLow(nd), "unquote-splicing"))
  );
}

/** Detect nested quasiquote forms, which Tier 2 template validation rejects. */
export function xafIsAnyQqP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  return (
    (al_eq(k, sym("quote")) && al_equal(al_at(nd, 1n), "`")) ||
    (al_eq(k, sym("list")) && al_equal(xafListHeadLow(nd), "quasiquote"))
  );
}

/** Sum AST node counts across a list of CST items for shrinkage gating. */
export function xafAstNodeCountItems(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    return xafAstNodeCountItems(tail(items), al_wrap((acc + xafAstNodeCount(xafItemNode(head(items))))));
  }
}

/** Count total CST nodes in a subtree to ensure macro folds strictly reduce AST size. */
export function xafAstNodeCount(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return 1n;
  } else if (al_eq(k, sym("quote"))) {
    return al_wrap((1n + xafAstNodeCount(xafItemNode(al_at(nd, 2n)))));
  } else if ((al_eq(k, sym("list")) || al_eq(k, sym("vec")))) {
    return xafAstNodeCountItems(al_at(nd, 1n), 1n);
  } else if (al_eq(k, sym("dot"))) {
    return al_wrap((xafAstNodeCountItems(al_at(nd, 1n), 1n) + xafAstNodeCount(xafItemNode(al_at(nd, 2n)))));
  } else {
    return 1n;
  }
}

/** Accumulate comment strings from a trivia list in source order. */
export function xafCstCmtsAppendTriv(triv: unknown, acc: unknown): unknown {
  if ((triv === null)) {
    return acc;
  } else {
    const t0 = head(triv);
    return xafCstCmtsAppendTriv(tail(triv), (al_eq(head(t0), sym("cmt")) ? cons(tail(t0), acc) : acc));
  }
}

/** Collect all comments attached to a CST item (leading trivia, inner node, and EOL). */
export function xafCstItemCmts(it: unknown, acc: unknown): unknown {
  const a1 = xafCstCmtsAppendTriv(xafItemTriv(it), acc);
  const a2 = xafCstNodeCmtsAcc(xafItemNode(it), a1);
  const eol = xafItemEol(it);
  if ((al_len(eol) > 0n)) {
    return cons(eol, a2);
  } else {
    return a2;
  }
}

/** Collect all comments across a sequence of CST items in source order. */
export function xafCstItemsCmts(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    return xafCstItemsCmts(tail(items), xafCstItemCmts(head(items), acc));
  }
}

/** Recursively collect every comment inside a CST node to verify lossless preservation. */
export function xafCstNodeCmtsAcc(nd: unknown, acc: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return acc;
  } else if (al_eq(k, sym("quote"))) {
    return xafCstItemCmts(al_at(nd, 2n), acc);
  } else if ((al_eq(k, sym("list")) || al_eq(k, sym("vec")))) {
    return xafCstCmtsAppendTriv(al_at(nd, 2n), xafCstItemsCmts(al_at(nd, 1n), acc));
  } else if (al_eq(k, sym("dot"))) {
    return xafCstCmtsAppendTriv(al_at(nd, 3n), xafCstItemCmts(al_at(nd, 2n), xafCstItemsCmts(al_at(nd, 1n), acc)));
  } else {
    return acc;
  }
}

/** Fast-path check for whether a trivia list holds any `'cmt` entry so macro folding can skip comment-diffing when none exist. */
export function xafTrivHasCmtP(triv: unknown): unknown {
  if ((triv === null)) {
    return null;
  } else if (al_eq(head(head(triv)), sym("cmt"))) {
    return true;
  } else {
    return xafTrivHasCmtP(tail(triv));
  }
}

/** Check whether a CST item carries leading, end-of-line, or nested comments so lossless folding can short-circuit on comment-free nodes. */
export function xafCstItemHasCmtsP(it: unknown): unknown {
  return al_or(
    xafTrivHasCmtP(xafItemTriv(it)),
    () => ((al_len(xafItemEol(it)) > 0n) ? true : xafCstHasCmtsP(xafItemNode(it)))
  );
}

/** Return true on the first CST item in a list that contains any comment. */
export function xafCstItemsHasCmtsP(items: unknown): unknown {
  if ((items === null)) {
    return null;
  } else if (al_truthy(xafCstItemHasCmtsP(head(items)))) {
    return true;
  } else {
    return xafCstItemsHasCmtsP(tail(items));
  }
}

/** Recursively detect whether any comment lives inside a CST node (quotes, lists, vectors, and dotted pairs). */
export function xafCstHasCmtsP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return null;
  } else if (al_eq(k, sym("quote"))) {
    return xafCstItemHasCmtsP(al_at(nd, 2n));
  } else if ((al_eq(k, sym("list")) || al_eq(k, sym("vec")))) {
    return al_or(xafTrivHasCmtP(al_at(nd, 2n)), () => xafCstItemsHasCmtsP(al_at(nd, 1n)));
  } else if (al_eq(k, sym("dot"))) {
    return al_or(
      xafTrivHasCmtP(al_at(nd, 3n)),
      () => al_or(xafCstItemHasCmtsP(al_at(nd, 2n)), () => xafCstItemsHasCmtsP(al_at(nd, 1n)))
    );
  } else {
    return null;
  }
}

/** Return the ordered list of all comment strings inside a CST node for equality checking. */
export function xafCstNodeCmts(nd: unknown): unknown {
  return reverse(xafCstNodeCmtsAcc(nd, null));
}

/**
 * Check whether a trait method declaration or an impl member definition in this file binds a name.
 * This set only ever blocks a fold (a call to such a name resolves to the method, not to a macro);
 * it is deliberately separate from `topdefs`, which `xaf-tmpl-sym-mod-unsafe-p` also reads to permit folds.
 */
// local
function xafTimShadowedP(sym_2: unknown, bound: unknown): unknown {
  if (((sym_2 === null) || (bound === null))) {
    return null;
  } else {
    const m = (bound.get("__xaf_tim_defs__") ?? null);
    return (al_bool((!(m === null))) && al_bool((!((m.get(sym_2) ?? null) === null))));
  }
}

/** Verify a core operator or target macro name is not shadowed by locals, top-level defs, or macros. */
export function xafCoreUnshadowedP(sym_2: unknown, bound: unknown, fctx: unknown): unknown {
  const topdefs = al_at(fctx, 2n);
  const mcnts = al_at(fctx, 3n);
  return (
    al_bool(((bound.get(sym_2) ?? null) === null)) &&
    (
      al_bool(((topdefs.get(sym_2) ?? null) === null)) &&
      (
        al_bool(((mcnts.get(sym_2) ?? null) === null)) &&
        (
          al_bool((!(al_truthy(xafTimShadowedP(sym_2, bound))))) &&
          al_bool((!(al_truthy(xafHasMacP(sym_2, bound)))))
        )
      )
    )
  );
}

/** Whitelist side-effect-free pure operations safe to duplicate when collapsing repeated macro parameters. */
export function xafPureOpP(hn: unknown): unknown {
  return (
    al_equal(hn, "+") ||
    (
      al_equal(hn, "-") ||
      (
        al_equal(hn, "*") ||
        (
          al_equal(hn, "fx+") ||
          (
            al_equal(hn, "fx-") ||
            (
              al_equal(hn, "fx*") ||
              (
                al_equal(hn, "f64+") ||
                (
                  al_equal(hn, "f64-") ||
                  (
                    al_equal(hn, "f64*") ||
                    (
                      al_equal(hn, "bitand") ||
                      (
                        al_equal(hn, "bitor") ||
                        (
                          al_equal(hn, "bitxor") ||
                          (
                            al_equal(hn, "shl") ||
                            (
                              al_equal(hn, "shr") ||
                              (
                                al_equal(hn, "fxand") ||
                                (
                                  al_equal(hn, "fxor") ||
                                  (
                                    al_equal(hn, "fxxor") ||
                                    (
                                      al_equal(hn, "fxshl") ||
                                      (
                                        al_equal(hn, "fxshr") ||
                                        (
                                          al_equal(hn, "=") ||
                                          (
                                            al_equal(hn, "<") ||
                                            (
                                              al_equal(hn, ">") ||
                                              (
                                                al_equal(hn, "<=") ||
                                                (
                                                  al_equal(hn, ">=") ||
                                                  (
                                                    al_equal(hn, "fx=") ||
                                                    (
                                                      al_equal(hn, "fx<") ||
                                                      (
                                                        al_equal(hn, "fx>") ||
                                                        (
                                                          al_equal(hn, "fx<=") ||
                                                          (
                                                            al_equal(hn, "fx>=") ||
                                                            (
                                                              al_equal(hn, "f64=") ||
                                                              (
                                                                al_equal(hn, "f64<") ||
                                                                (
                                                                  al_equal(hn, "f64>") ||
                                                                  (
                                                                    al_equal(hn, "f64<=") ||
                                                                    (
                                                                      al_equal(hn, "f64>=") ||
                                                                      (
                                                                        al_equal(hn, "eq") ||
                                                                        (
                                                                          al_equal(hn, "equal") ||
                                                                          (
                                                                            al_equal(hn, "null") ||
                                                                            (
                                                                              al_equal(hn, "not") ||
                                                                              (
                                                                                al_equal(hn, "pairp") ||
                                                                                (
                                                                                  al_equal(hn, "symbolp") ||
                                                                                  (
                                                                                    al_equal(hn, "stringp") ||
                                                                                    (
                                                                                      al_equal(hn, "numberp") ||
                                                                                      (
                                                                                        al_equal(hn, "vecp") ||
                                                                                        (
                                                                                          al_equal(hn, "mapp") ||
                                                                                          (
                                                                                            al_equal(hn, "cons") ||
                                                                                            (
                                                                                              al_equal(hn, "list") ||
                                                                                              (
                                                                                                al_equal(hn, "vec") ||
                                                                                                (
                                                                                                  al_equal(hn, "len") ||
                                                                                                  (
                                                                                                    al_equal(hn, "cat") ||
                                                                                                    (
                                                                                                      al_equal(hn, "str") ||
                                                                                                      (
                                                                                                        al_equal(hn, "string-downcase") ||
                                                                                                        (
                                                                                                          al_equal(hn, "string-upcase") ||
                                                                                                          (
                                                                                                            al_equal(hn, "reverse") ||
                                                                                                            (al_equal(hn, "append") || (al_equal(hn, "and") || (al_equal(hn, "or") || al_equal(hn, "if"))))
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

/** Identify built-in core symbols and keywords that remain safe even in scopes with opaque imports. */
export function xafIsCoreSymP(s: unknown): unknown {
  return (
    al_equal(s, "t")
      ? true
      : (
        al_equal(s, "nil")
          ? true
          : (
            al_equal(s, "else")
              ? true
              : (
                al_equal(s, "otherwise")
                  ? true
                  : (
                    al_equal(s, "_")
                      ? true
                      : (
                        ((al_len(s) > 0n) && (al_at(s, 0n) === 58n))
                          ? true
                          : al_or(
                            xafThreadBadHeadP(s),
                            () => al_or(
                              xafIsCoreFnP(s),
                              () => al_or(
                                xafPureOpP(s),
                                () => (
                                  al_equal(s, "f64/")
                                    ? true
                                    : (
                                      al_equal(s, "bytes-concat")
                                        ? true
                                        : (
                                          al_equal(s, "bytes-find-byte")
                                            ? true
                                            : (
                                              al_equal(s, "string-find")
                                                ? true
                                                : (
                                                  al_equal(s, "char-code-at")
                                                    ? true
                                                    : (
                                                      al_equal(s, "read-file")
                                                        ? true
                                                        : (
                                                          al_equal(s, "write-file")
                                                            ? true
                                                            : (
                                                              al_equal(s, "map-keys")
                                                                ? true
                                                                : (
                                                                  al_equal(s, "map-len")
                                                                    ? true
                                                                    : (
                                                                      al_equal(s, "map-get")
                                                                        ? true
                                                                        : (
                                                                          al_equal(s, "map-has")
                                                                            ? true
                                                                            : (
                                                                              al_equal(s, "map-put")
                                                                                ? true
                                                                                : (
                                                                                  al_equal(s, "map-del")
                                                                                    ? true
                                                                                    : (
                                                                                      al_equal(s, "make-map")
                                                                                        ? true
                                                                                        : (
                                                                                          al_equal(s, "vec-len")
                                                                                            ? true
                                                                                            : (
                                                                                              al_equal(s, "vec-ref")
                                                                                                ? true
                                                                                                : al_or(
                                                                                                  xafT21VecBuiltinP(s),
                                                                                                  () => (
                                                                                                    al_equal(s, "pvecp") ||
                                                                                                    (
                                                                                                      al_equal(s, "pvec-empty") ||
                                                                                                      (
                                                                                                        al_equal(s, "pvec-len") ||
                                                                                                        (
                                                                                                          al_equal(s, "pvec-ref") ||
                                                                                                          (
                                                                                                            al_equal(s, "pvec-set") ||
                                                                                                            (
                                                                                                              al_equal(s, "pvec-push") ||
                                                                                                              (
                                                                                                                al_equal(s, "i64") ||
                                                                                                                (
                                                                                                                  al_equal(s, "f64") ||
                                                                                                                  (
                                                                                                                    al_equal(s, "num") ||
                                                                                                                    (
                                                                                                                      al_equal(s, "number") ||
                                                                                                                      (
                                                                                                                        al_equal(s, "bool") ||
                                                                                                                        (
                                                                                                                          al_equal(s, "any") ||
                                                                                                                          (
                                                                                                                            al_equal(s, "pvec") ||
                                                                                                                            (
                                                                                                                              al_equal(s, "f64-vec") ||
                                                                                                                              (
                                                                                                                                al_equal(s, "i64-vec") ||
                                                                                                                                (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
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
          )
      )
  );
}

/** Reject template symbols that module qualification or opaque imports could rebind at expansion time. */
export function xafTmplSymModUnsafeP(sym_2: unknown, fctx: unknown): unknown {
  if (((fctx === null) || (sym_2 === null))) {
    return null;
  } else {
    const sl = xafFindLastSlash(sym_2, al_wrap((al_len(sym_2) - 1n)));
    if (((sl > 0n) &&
      (!(al_equal(sym_2, "/"))) &&
      (!(al_equal(sym_2, "fx/"))) &&
      (!(al_equal(sym_2, "f64/"))))) {
      return al_bool((al_at(fctx, 6n)).has(al_sub(sym_2, 0n, sl)));
    } else {
      const modLocals = al_at(fctx, 4n);
      const impSyms = al_at(fctx, 5n);
      const hasOpaque = al_at(fctx, 7n);
      const fileTopdefs = al_at(fctx, 8n);
      return (
        ((!(modLocals === null)) && modLocals.has(sym_2))
          ? true
          : (
            impSyms.has(sym_2)
              ? true
              : (
                al_truthy(hasOpaque)
                  ? (al_bool((!al_truthy(xafIsCoreSymP(sym_2)))) && al_bool((!fileTopdefs.has(sym_2))))
                  : null
              )
          )
      );
    }
  }
}

/** Reject literal binders in templates or `when-let` that would shadow module-local or imported symbols. */
export function xafBinderModUnsafeP(v: unknown, fctx: unknown): unknown {
  if (((fctx === null) || (v === null))) {
    return null;
  } else {
    const modLocals = al_at(fctx, 4n);
    const impSyms = al_at(fctx, 5n);
    const hasOpaque = al_at(fctx, 7n);
    return (
      al_truthy(hasOpaque)
        ? hasOpaque
        : ((al_bool((!(modLocals === null))) && al_bool(modLocals.has(v))) || al_bool(impSyms.has(v)))
    );
  }
}

/**
 * Verify a `match` pattern binds no symbol (including Wave-T18 record puns and typed patterns)
 * that collides with module-local or imported names.
 */
export function xafPatBindersModOkP(patNd: unknown, fctx: unknown): unknown {
  if ((fctx === null)) {
    return true;
  } else {
    return xafAllP(
      mapKeys(xafBindPatVars(patNd, new Map())),
      ((v) => {
        return (al_equal(v, "t") || al_bool((!(al_truthy(xafBinderModUnsafeP(v, fctx))))));
      })
    );
  }
}

/** Check that every argument item in a call is provably side-effect-free. */
export function xafExprPureItemsP(items: unknown, bound: unknown, fctx: unknown): unknown {
  if ((items === null)) {
    return true;
  } else if (al_truthy(xafExprPureP(xafItemNode(head(items)), bound, fctx))) {
    return xafExprPureItemsP(tail(items), bound, fctx);
  } else {
    return null;
  }
}

/** Determine if an expression is provably pure so duplicating it across repeated macro parameters preserves semantics. */
export function xafExprPureP(nd: unknown, bound: unknown, fctx: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return true;
  } else if (al_eq(k, sym("quote"))) {
    return al_equal(al_at(nd, 1n), "'");
  } else if (al_eq(k, sym("vec"))) {
    return true;
  } else if (al_eq(k, sym("list"))) {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return null;
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if ((hn === null)) {
        return null;
      } else if (al_equal(hn, "quote")) {
        return xafCoreUnshadowedP("quote", bound, fctx);
      } else if ((al_truthy(xafPureOpP(hn)) &&
        al_truthy(xafCoreUnshadowedP(hn, bound, fctx)) &&
        (!(al_truthy(xafIsUserMacP(hn, bound)))))) {
        return xafExprPureItemsP(tail(items), bound, fctx);
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Add all pattern-bound variables across a list of sub-patterns to the lexical bound map. */
export function xafBindPatVarsItems(items: unknown, bound: unknown): unknown {
  if ((items === null)) {
    return bound;
  } else {
    return xafBindPatVarsItems(tail(items), xafBindPatVars(xafItemNode(head(items)), bound));
  }
}

/** Collect variables bound by a `match` pattern into the lexical scope map. */
export function xafBindPatVars(patNd: unknown, bound: unknown): unknown {
  const k = al_at(patNd, 0n);
  if (al_eq(k, sym("atom"))) {
    if (al_truthy(xafIsSymNode(patNd))) {
      const low = al_at(patNd, 2n);
      if ((al_equal(low, "_") || al_equal(low, "nil") || ((al_len(low) > 0n) && (al_at(low, 0n) === 58n)))) {
        return bound;
      } else {
        return mapPut(bound, low, true);
      }
    } else {
      return bound;
    }
  } else if (al_eq(k, sym("quote"))) {
    return bound;
  } else if (al_eq(k, sym("vec"))) {
    return xafBindPatVarsItems(al_at(patNd, 1n), bound);
  } else if (al_eq(k, sym("dot"))) {
    return xafBindPatVars(xafItemNode(al_at(patNd, 2n)), xafBindPatVarsItems(al_at(patNd, 1n), bound));
  } else if (al_eq(k, sym("list"))) {
    const items = al_at(patNd, 1n);
    if ((items === null)) {
      return bound;
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (al_equal(hn, "quote")) {
        return bound;
      } else if ((al_equal(hn, ":") && pairp(tail(items)))) {
        return xafBindPatVars(xafItemNode(head(tail(items))), bound);
      } else if (al_equal(hn, "record")) {
        return xafT18BindRecPatVars(tail(items), bound);
      } else {
        return xafBindPatVarsItems(tail(items), bound);
      }
    }
  } else {
    return bound;
  }
}

/**
 * Scope definition & macro harvesting for Tier 1 and Tier 2
 * Extract the type or field name from either a plain symbol or parameterized `(Name T...)` header.
 */
export function xafTypeHdrName(nd: unknown): unknown {
  if (al_truthy(xafIsSymNode(nd))) {
    return al_at(nd, 2n);
  } else if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
    return xafSymLow(xafItemNode(head(al_at(nd, 1n))));
  } else {
    return null;
  }
}

/**
 * Resolve one generic header element to its type variable: bare `a` or constrained `(a Ord Show)`.
 * Returns nil for `!`-prefixed effect variables and anything that is not a type variable.
 */
// local
function xafTparamName(pn: unknown): unknown {
  const snd = (al_truthy(xafIsSymNode(pn)) ? pn : ((al_eq(al_at(pn, 0n), sym("list")) && pairp(al_at(pn, 1n))) ? (() => {
    const h = xafItemNode(head(al_at(pn, 1n)));
    if (al_truthy(xafIsSymNode(h))) {
      return h;
    } else {
      return null;
    }
  })() : null));
  if ((snd === null)) {
    return null;
  } else {
    const s = al_at(snd, 2n);
    if (((al_len(s) > 0n) && (!(al_at(s, 0n) === 33n)))) {
      return s;
    } else {
      return null;
    }
  }
}

/** Collect value type parameter names from a header list, stopping at `:where` and skipping `!`-prefixed effect variables. */
export function xafBindTparamsMap(pitems: unknown, bmap: unknown): unknown {
  if (((pitems === null) || al_equal(xafSymLow(xafItemNode(head(pitems))), ":where"))) {
    return bmap;
  } else {
    const nm = xafTparamName(xafItemNode(head(pitems)));
    if ((nm === null)) {
      return xafBindTparamsMap(tail(pitems), bmap);
    } else {
      return xafBindTparamsMap(tail(pitems), mapPut(bmap, nm, true));
    }
  }
}

/** Collect generic value type parameter names from a parameterized `def`/`struct`/`data` header (excluding `!e` effect vars). */
export function xafTypeHdrTparams(nd: unknown): unknown {
  if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)) && pairp(tail(al_at(nd, 1n))))) {
    return xafBindTparamsMap(tail(al_at(nd, 1n)), new Map());
  } else {
    return new Map();
  }
}

/** Recognize built-in, `!Type`, singleton, compound, or type-parameter annotations in struct field specs. */
export function xafIsBuiltinTypeNodeP(nd: unknown, tparams: unknown): unknown {
  if (al_eq(al_at(nd, 0n), sym("list"))) {
    return true;
  } else if (al_truthy(xafIsSingletonTypeP(nd))) {
    return true;
  } else if (al_truthy(xafIsSymNode(nd))) {
    const s = al_at(nd, 2n);
    return (
      al_bool(tparams.has(s)) ||
      (
        (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n))) ||
        (
          al_equal(s, "int") ||
          (
            al_equal(s, "i64") ||
            (
              al_equal(s, "f64") ||
              (
                al_equal(s, "num") ||
                (
                  al_equal(s, "number") ||
                  (
                    al_equal(s, "str") ||
                    (
                      al_equal(s, "string") ||
                      (
                        al_equal(s, "bool") ||
                        (
                          al_equal(s, "any") ||
                          (
                            al_equal(s, "list") ||
                            (
                              al_equal(s, "vec") ||
                              (
                                al_equal(s, "pvec") ||
                                (
                                  al_equal(s, "map") ||
                                  (
                                    al_equal(s, "pair") ||
                                    (
                                      al_equal(s, "tuple") ||
                                      (
                                        al_equal(s, "future") ||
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
                                                    al_equal(s, "bytes") ||
                                                    (
                                                      al_equal(s, "chan") ||
                                                      (al_equal(s, "pid") || (al_equal(s, "symbol") || (al_equal(s, "sym") || al_equal(s, "fn"))))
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
  } else {
    return null;
  }
}

/** Register generated `struct-field` accessor and `struct-with-field` updater names in topdefs. */
export function xafAddStructField(sname: unknown, fn: unknown, topdefs: unknown): unknown {
  if ((fn === null)) {
    return topdefs;
  } else {
    return mapPut(mapPut(topdefs, (sname + "-" + fn), true), (sname + "-with-" + fn), true);
  }
}

/** Register field accessors/updaters for every field spec in a `struct` definition. */
export function xafAddStructTopdefs(sname: unknown, fields: unknown, topdefs: unknown): unknown {
  if ((fields === null)) {
    return topdefs;
  } else {
    const fnd = xafItemNode(head(fields));
    const fn = xafTypeHdrName(fnd);
    return xafAddStructTopdefs(sname, tail(fields), xafAddStructField(sname, fn, topdefs));
  }
}

/** Register constructor, predicate, and field helpers generated by a `struct`/`defstruct` form. */
export function xafAddStructFormDefs(sn: unknown, hdrNd: unknown, r2: unknown, topdefs: unknown): unknown {
  const t1 = mapPut(mapPut(mapPut(topdefs, sn, true), ("make-" + sn), true), (sn + "-p"), true);
  if ((r2 === null)) {
    return t1;
  } else if (((tail(r2) === null) && al_eq(al_at(xafItemNode(head(r2)), 0n), sym("list")))) {
    const f0its = al_at(xafItemNode(head(r2)), 1n);
    if ((f0its === null)) {
      return t1;
    } else if (al_eq(al_at(xafItemNode(head(f0its)), 0n), sym("list"))) {
      return xafAddStructTopdefs(sn, f0its, t1);
    } else if ((!(xafListLen(f0its) === 2n))) {
      return xafAddStructTopdefs(sn, f0its, t1);
    } else {
      const tparams = xafTypeHdrTparams(hdrNd);
      const a0 = xafSymLow(xafItemNode(head(f0its)));
      const bNd = xafItemNode(head(tail(f0its)));
      const t2 = xafAddStructField(sn, a0, t1);
      if (al_truthy(xafIsBuiltinTypeNodeP(bNd, tparams))) {
        return t2;
      } else {
        return xafAddStructField(sn, xafSymLow(bNd), t2);
      }
    }
  } else {
    return xafAddStructTopdefs(sn, r2, t1);
  }
}

/** Register field accessor names generated for an ADT variant's payload fields. */
export function xafAddDataVarFields(vname: unknown, fspecs: unknown, topdefs: unknown): unknown {
  if ((fspecs === null)) {
    return topdefs;
  } else {
    const fnd = xafItemNode(head(fspecs));
    const fn = xafTypeHdrName(fnd);
    return xafAddDataVarFields(vname, tail(fspecs), ((fn === null) ? topdefs : mapPut(topdefs, (vname + "-" + fn), true)));
  }
}

/** Register constructors, predicates, and field accessors for every variant of a `data` definition. */
export function xafAddDataTopdefs(vars: unknown, topdefs: unknown): unknown {
  if ((vars === null)) {
    return topdefs;
  } else {
    const vnd = xafItemNode(head(vars));
    const vn = xafTypeHdrName(vnd);
    if ((vn === null)) {
      return xafAddDataTopdefs(tail(vars), topdefs);
    } else {
      const t1 = mapPut(mapPut(topdefs, vn, true), (vn + "-p"), true);
      const t2 = (
        (al_eq(al_at(vnd, 0n), sym("list")) && pairp(tail(al_at(vnd, 1n))))
          ? xafAddDataVarFields(vn, tail(al_at(vnd, 1n)), t1)
          : t1
      );
      return xafAddDataTopdefs(tail(vars), t2);
    }
  }
}

/** Harvest all top-level/module value definitions and macro occurrence counts for shadowing checks. */
export function xafCollectScopeDefs(items: unknown, topdefs: unknown, mcnts: unknown): unknown {
  if ((items === null)) {
    return [topdefs, mcnts];
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "defmacro") && pairp(tail(xs)))) {
        const mn = xafSymLow(xafItemNode(head(tail(xs))));
        if ((mn === null)) {
          return xafCollectScopeDefs(tail(items), topdefs, mcnts);
        } else {
          return xafCollectScopeDefs(tail(items), topdefs, mapPut(mcnts, mn, al_wrap((al_map_get_or(mcnts, mn, 0n) + 1n))));
        }
      } else if ((al_truthy(xafDefunHeadP(hn)) && pairp(tail(xs)))) {
        const fn = xafTypeHdrName(xafItemNode(head(tail(xs))));
        return xafCollectScopeDefs(tail(items), ((fn === null) ? topdefs : mapPut(topdefs, fn, true)), mcnts);
      } else if ((al_equal(hn, "defvar") && pairp(tail(xs)))) {
        const fn = xafSymLow(xafItemNode(head(tail(xs))));
        return xafCollectScopeDefs(tail(items), ((fn === null) ? topdefs : mapPut(topdefs, fn, true)), mcnts);
      } else if (((al_equal(hn, "struct") || al_equal(hn, "defstruct")) && pairp(tail(xs)))) {
        const hdrNd = xafItemNode(head(tail(xs)));
        const sn = xafTypeHdrName(hdrNd);
        const t2 = ((sn === null) ? topdefs : xafAddStructFormDefs(sn, hdrNd, tail(tail(xs)), topdefs));
        return xafCollectScopeDefs(tail(items), t2, mcnts);
      } else if ((al_equal(hn, "newtype") && pairp(tail(xs)))) {
        const sn = xafTypeHdrName(xafItemNode(head(tail(xs))));
        const t2 = ((sn === null) ? topdefs : xafT21aAddNewtypeDefs(sn, tail(tail(xs)), topdefs));
        return xafCollectScopeDefs(tail(items), t2, mcnts);
      } else if ((al_equal(hn, "data") && pairp(tail(xs)))) {
        const dn = xafTypeHdrName(xafItemNode(head(tail(xs))));
        const t1 = ((dn === null) ? topdefs : mapPut(mapPut(topdefs, dn, true), (dn + "-p"), true));
        const t2 = xafAddDataTopdefs(tail(tail(xs)), t1);
        return xafCollectScopeDefs(tail(items), t2, mcnts);
      } else if ((al_equal(hn, "type") && pairp(tail(xs)))) {
        const tn = xafTypeHdrName(xafItemNode(head(tail(xs))));
        return xafCollectScopeDefs(tail(items), ((tn === null) ? topdefs : mapPut(topdefs, tn, true)), mcnts);
      } else {
        return xafCollectScopeDefs(tail(items), topdefs, mcnts);
      }
    } else {
      return xafCollectScopeDefs(tail(items), topdefs, mcnts);
    }
  }
}

/** Insert a list of string keys into a HAMT map with value `t`. */
export function xafPutStrList(ks: XafStrlist, m: XafStrset): XafStrset {
  if ((ks === null)) {
    return m;
  } else {
    return xafPutStrList(tail(ks), mapPut(m, head(ks), true));
  }
}

/** Return the canonical list of macro names exported by standard `lib/macros.aln`. */
export function xafMacrosExportsList(): XafStrlist {
  return [
    "when",
    "unless",
    "if-let",
    "when-let",
    "->",
    "doto",
    "let-ok",
    "cond-let",
    "some->",
    "as->",
    "cond->",
    "and-let*",
    "let-result",
    "let-some",
    "do-with"
  ];
}

/** Validate a module alias or `:only` symbol name (non-keyword, non-cap, unqualified). */
export function xafValidAliasSymP(low: unknown): unknown {
  return (
    al_bool((!(low === null))) &&
    (
      al_bool((al_len(low) > 0n)) &&
      (
        al_bool((!(al_at(low, 0n) === 58n))) &&
        (al_bool((!(al_at(low, 0n) === 33n))) && al_bool((bytesFindByte(low, 0n, 47n) < 0n)))
      )
    )
  );
}

/** Parse the symbol list following `:only` in an `(import ...)` form. */
export function xafParseOnlySyms(items: unknown, acc: unknown, ks: unknown): unknown {
  if ((items === null)) {
    return [true, acc, reverse(ks)];
  } else {
    const s = xafSymLow(xafItemNode(head(items)));
    if (((!(s === null)) && al_truthy(xafValidAliasSymP(s)))) {
      return xafParseOnlySyms(tail(items), mapPut(acc, s, true), cons(s, ks));
    } else {
      return [null, null, null];
    }
  }
}

/** Parse `:as` and `:only` options on an `(import ...)` form, failing closed on unknown options. */
export function xafParseMacrosImpOpts(opts: unknown, alias: unknown, onlymap: unknown, onlykeys: unknown, hasOnly: unknown): unknown {
  if ((opts === null)) {
    return [true, alias, onlymap, onlykeys, hasOnly];
  } else {
    const kw = xafSymLow(xafItemNode(head(opts)));
    if (al_equal(kw, ":as")) {
      if (((!(alias === null)) || (tail(opts) === null))) {
        return [null, null, null, null, null];
      } else {
        const al = xafSymLow(xafItemNode(head(tail(opts))));
        if ((!al_truthy(xafValidAliasSymP(al)))) {
          return [null, null, null, null, null];
        } else {
          return xafParseMacrosImpOpts(tail(tail(opts)), al, onlymap, onlykeys, hasOnly);
        }
      }
    } else if (al_equal(kw, ":only")) {
      if ((al_truthy(hasOnly) || (tail(opts) === null))) {
        return [null, null, null, null, null];
      } else {
        const ond = xafItemNode(head(tail(opts)));
        if ((!(al_eq(al_at(ond, 0n), sym("list"))))) {
          return [null, null, null, null, null];
        } else {
          const [ok, om, oks] = xafParseOnlySyms(al_at(ond, 1n), new Map(), null);
          if ((ok === null)) {
            return [null, null, null, null, null];
          } else {
            return xafParseMacrosImpOpts(tail(tail(opts)), alias, om, oks, true);
          }
        }
      }
    } else {
      return [null, null, null, null, null];
    }
  }
}

/** Extract the `:as` alias symbol from an import option list, if present. */
export function xafFindImpAlias(opts: unknown): unknown {
  if ((opts === null)) {
    return null;
  } else {
    const kw = xafSymLow(xafItemNode(head(opts)));
    if ((al_equal(kw, ":as") && pairp(tail(opts)))) {
      return xafSymLow(xafItemNode(head(tail(opts))));
    } else {
      return xafFindImpAlias(tail(opts));
    }
  }
}

/** Detect module alias collisions across imports so Tier 1 folding never emits an ambiguous prefix. */
export function xafCollectAliasConflicts(items: unknown, mmods: unknown, amap: unknown): unknown {
  if ((items === null)) {
    return amap;
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if ((al_equal(hn, "import") && pairp(tail(xs)))) {
        const modn = xafSymLow(xafItemNode(head(tail(xs))));
        if ((modn === null)) {
          return xafCollectAliasConflicts(tail(items), mmods, amap);
        } else {
          const al0 = xafFindImpAlias(tail(tail(xs)));
          const al = ((al0 === null) ? modn : al0);
          const prev = (amap.get(al) ?? null);
          const val = ((mmods.has(al) && (!(al_equal(al, modn)))) ? "__conflict__" : (((!(prev === null)) && (!(al_equal(prev, modn)))) ? "__conflict__" : modn));
          return xafCollectAliasConflicts(tail(items), mmods, mapPut(amap, al, val));
        }
      } else {
        return xafCollectAliasConflicts(tail(items), mmods, amap);
      }
    } else {
      return xafCollectAliasConflicts(tail(items), mmods, amap);
    }
  }
}

/** Activate a Tier 1 macro (`when`/`unless`/`when-let`/`if-let`) in the fold table unless shadowed or filtered. */
export function xafT1PutIfAllowed(t1Map: XafStrmap, cname: string, pfx: string, onlymap: unknown, hasOnly: unknown, impSyms: XafStrset, alias: unknown): XafStrmap {
  if ((t1Map.has(cname) ||
    ((alias === null) && impSyms.has(cname)) ||
    (al_truthy(hasOnly) && ((onlymap.get(cname) ?? null) === null)))) {
    return t1Map;
  } else {
    return mapPut(t1Map, cname, (pfx + cname));
  }
}

/** Update the fold context in source order upon encountering an `(import ...)` form. */
export function xafApplyImportToFctx(nd: unknown, fctx: unknown, mmods: unknown, modExports: unknown, aconf: unknown): unknown {
  if (((fctx === null) || (!(al_eq(al_at(nd, 0n), sym("list")))))) {
    return fctx;
  } else {
    const xs = al_at(nd, 1n);
    if (((xs === null) ||
      (tail(xs) === null) ||
      (!(al_equal(xafSymLow(xafItemNode(head(xs))), "import"))))) {
      return fctx;
    } else {
      const t1Map = al_at(fctx, 0n);
      const t2List = al_at(fctx, 1n);
      const topdefs = al_at(fctx, 2n);
      const mcnts = al_at(fctx, 3n);
      const modLocals = al_at(fctx, 4n);
      const impSyms = al_at(fctx, 5n);
      const impAliases = al_at(fctx, 6n);
      const hasOpaque = al_at(fctx, 7n);
      const fileTopdefs = al_at(fctx, 8n);
      const modn = xafSymLow(xafItemNode(head(tail(xs))));
      if ((modn === null)) {
        return [t1Map, t2List, topdefs, mcnts, modLocals, impSyms, impAliases, true, fileTopdefs];
      } else {
        const [ok, alias, onlymap, onlykeys, hasOnly] = xafParseMacrosImpOpts(tail(tail(xs)), null, null, null, null);
        if ((ok === null)) {
          const al0 = xafFindImpAlias(tail(tail(xs)));
          const aliases2 = ((al0 === null) ? impAliases : mapPut(impAliases, al0, true));
          return [t1Map, t2List, topdefs, mcnts, modLocals, impSyms, aliases2, true, fileTopdefs];
        } else {
          const aliases2 = ((alias === null) ? impAliases : mapPut(impAliases, alias, true));
          const isLocalMod = al_bool(modExports.has(modn));
          const isStdMacros = (
            al_equal(modn, "macros") &&
            (al_bool((!mmods.has("macros"))) && al_bool((!al_truthy(isLocalMod))))
          );
          const t1New = (
            (al_truthy(isStdMacros) && ((alias === null) || al_equal((aconf.get(alias) ?? null), "macros")))
              ? (() => {
                const pfx = ((alias === null) ? "" : (alias + "/"));
                const m1 = xafT1PutIfAllowed(t1Map, "when", pfx, onlymap, hasOnly, impSyms, alias);
                const m2 = xafT1PutIfAllowed(m1, "unless", pfx, onlymap, hasOnly, impSyms, alias);
                const m3 = xafT1PutIfAllowed(m2, "when-let", pfx, onlymap, hasOnly, impSyms, alias);
                const m4 = xafT1PutIfAllowed(m3, "if-let", pfx, onlymap, hasOnly, impSyms, alias);
                return m4;
              })()
              : t1Map
          );
          if ((!(alias === null))) {
            return [t1New, t2List, topdefs, mcnts, modLocals, impSyms, aliases2, hasOpaque, fileTopdefs];
          } else if (al_truthy(hasOnly)) {
            return [
              t1New,
              t2List,
              topdefs,
              mcnts,
              modLocals,
              xafPutStrList(onlykeys, impSyms),
              aliases2,
              hasOpaque,
              fileTopdefs
            ];
          } else if (al_truthy(isLocalMod)) {
            return [
              t1New,
              t2List,
              topdefs,
              mcnts,
              modLocals,
              xafPutStrList((modExports.get(modn) ?? null), impSyms),
              aliases2,
              hasOpaque,
              fileTopdefs
            ];
          } else if (al_truthy(isStdMacros)) {
            return [
              t1New,
              t2List,
              topdefs,
              mcnts,
              modLocals,
              xafPutStrList(xafMacrosExportsList(), impSyms),
              aliases2,
              hasOpaque,
              fileTopdefs
            ];
          } else {
            return [t1New, t2List, topdefs, mcnts, modLocals, impSyms, aliases2, true, fileTopdefs];
          }
        }
      }
    }
  }
}

/** Check whether a head symbol matches any currently active Tier 1 macro name (bare or aliased). */
export function xafT1UsesNameP(t1Map: XafStrmap, nm: string): boolean {
  return (
    al_equal((t1Map.get("when") ?? null), nm) ||
    (
      al_equal((t1Map.get("unless") ?? null), nm) ||
      (al_equal((t1Map.get("when-let") ?? null), nm) || al_equal((t1Map.get("if-let") ?? null), nm))
    )
  );
}

/** Test whether a list head is an active Tier 1 macro in the current lexical scope. */
export function xafIsT1ActiveHeadP(hn: unknown, bound: unknown): unknown {
  const fctx = (bound.get("__xaf_fold_ctx__") ?? null);
  if (((fctx === null) || (hn === null))) {
    return null;
  } else {
    return xafT1UsesNameP(al_at(fctx, 0n), hn);
  }
}

/** Resolve the emitted name for a Tier 1 macro if imported and unshadowed in the current scope. */
export function xafT1Target(cname: unknown, bound: unknown, fctx: unknown): unknown {
  const target = ((al_at(fctx, 0n)).get(cname) ?? null);
  if ((target === null)) {
    return null;
  } else if (al_truthy(xafCoreUnshadowedP(target, bound, fctx))) {
    return target;
  } else {
    return null;
  }
}

/**
 * Tier 2 harvesting: validate pure quasiquote template macros
 * Check string membership in a list (used for gensym scope tracking).
 */
export function xafListMemStr(xs: XafStrlist, s: string): boolean {
  return xafAnyP(
    xs,
    ((x) => {
      return al_equal(x, s);
    })
  );
}

/** Reject special forms, contracts, and proof directives as Tier 2 foldable macro names. */
export function xafT2ReservedNameP(nm: unknown): unknown {
  return al_or(
    xafThreadBadHeadP(nm),
    () => (
      al_equal(nm, "requires") ||
      (
        al_equal(nm, "ensures") ||
        (
          al_equal(nm, "decreases") ||
          (
            al_equal(nm, "invariant") ||
            (
              al_equal(nm, "law") ||
              (
                al_equal(nm, "bidi-law") ||
                (al_equal(nm, "verify-theorem") || (al_equal(nm, "nil") || al_equal(nm, "t")))
              )
            )
          )
        )
      )
    )
  );
}

/** Validate a Tier 2 macro's parameter list (unique plain binders, no `&rest` or `#` suffix). */
export function xafT2ParseParams(pitems: unknown, seen: unknown, acc: unknown): unknown {
  if ((pitems === null)) {
    if ((acc === null)) {
      return [null, null, null];
    } else {
      return [true, reverse(acc), seen];
    }
  } else {
    const pnd = xafItemNode(head(pitems));
    if ((!al_truthy(xafIsSymNode(pnd)))) {
      return [null, null, null];
    } else {
      const low = al_at(pnd, 2n);
      if (((!al_truthy(xafValidMacroBinderP(low))) ||
        al_truthy(xafHasTrailingHashP(low)) ||
        seen.has(low))) {
        return [null, null, null];
      } else {
        return xafT2ParseParams(tail(pitems), mapPut(seen, low, true), cons(low, acc));
      }
    }
  }
}

/** Check that all items inside a quoted list literal in a template contain no unquotes or `#` symbols. */
export function xafT2QuoteLiteralOkItems(items: readonly (readonly unknown[])[]): boolean {
  return xafAllP(
    items,
    ((it) => {
      return xafT2QuoteLiteralOkP(xafItemNode(it));
    })
  );
}

/** Verify a quoted datum inside a Tier 2 template is a pure constant without unquotes or gensym suffixes. */
export function xafT2QuoteLiteralOkP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return al_bool((!al_truthy(xafHasTrailingHashNodeP(nd))));
  } else if (al_eq(k, sym("quote"))) {
    return (al_equal(al_at(nd, 1n), "'") ? xafT2QuoteLiteralOkP(xafItemNode(al_at(nd, 2n))) : null);
  } else if (al_eq(k, sym("list"))) {
    return (
      (!al_truthy(xafIsUnqSpliceP(nd)))
        ? (
          (!al_truthy(xafIsAnyQqP(nd)))
            ? ((xafUnqInner(nd) === null) ? xafT2QuoteLiteralOkItems(al_at(nd, 1n)) : null)
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Validate `let`/`let*` bindings in a Tier 2 template, tracking in-scope auto-gensyms and module safety. */
export function xafT2ValidateLetBnds(bitems: unknown, pset: unknown, gsScope: unknown, seqP: unknown, used: unknown, seenLhs: unknown, newGs: unknown, fctx: unknown): unknown {
  if ((bitems === null)) {
    return [true, used, (al_truthy(seqP) ? gsScope : xafAppend(newGs, gsScope))];
  } else {
    const bnd = xafItemNode(head(bitems));
    if (((!(al_eq(al_at(bnd, 0n), sym("list")))) || (!(xafListLen(al_at(bnd, 1n)) === 2n)))) {
      return [null, null, null];
    } else {
      const lhs = xafItemNode(head(al_at(bnd, 1n)));
      const rhs = xafItemNode(head(tail(al_at(bnd, 1n))));
      const [ok1, u1] = xafT2ValidateTmpl(rhs, pset, gsScope, used, fctx);
      if ((ok1 === null)) {
        return [null, null, null];
      } else if (al_truthy(xafIsGsNodeP(lhs))) {
        const gs = al_at(lhs, 2n);
        if ((al_truthy(xafListMemStr(gsScope, gs)) || al_truthy(xafListMemStr(seenLhs, gs)))) {
          return [null, null, null];
        } else {
          return xafT2ValidateLetBnds(tail(bitems), pset, (al_truthy(seqP) ? cons(gs, gsScope) : gsScope), seqP, u1, cons(gs, seenLhs), cons(gs, newGs), fctx);
        }
      } else {
        const [ok2, u2] = xafT2ValidateBinderNode(lhs, pset, gsScope, u1, fctx);
        if ((ok2 === null)) {
          return [null, null, null];
        } else {
          return xafT2ValidateLetBnds(tail(bitems), pset, gsScope, seqP, u2, seenLhs, newGs, fctx);
        }
      }
    }
  }
}

/** Verify that a list of CST items inside a Tier-2 static type position is static and module-safe. */
export function xafT2StaticTypeItemsOkP(items: unknown, fctx: unknown): unknown {
  if ((items === null)) {
    return true;
  } else if (al_truthy(xafT2StaticTypeOkP(xafItemNode(head(items)), fctx))) {
    return xafT2StaticTypeItemsOkP(tail(items), fctx);
  } else {
    return null;
  }
}

/**
 * Verify that a Tier-2 template static type CST node (lambda return type or typed binder annotation)
 * is purely static (allowing singleton `'sym` types, rejecting `,`, `,@`, `` ` ``, or `x#`) and module-safe.
 */
export function xafT2StaticTypeOkP(nd: unknown, fctx: unknown): unknown {
  if ((!(xafUnqInner(nd) === null))) {
    return null;
  } else if (al_truthy(xafIsUnqSpliceP(nd))) {
    return null;
  } else if (al_truthy(xafIsAnyQqP(nd))) {
    return null;
  } else if (al_truthy(xafHasTrailingHashNodeP(nd))) {
    return null;
  } else if (al_eq(al_at(nd, 0n), sym("quote"))) {
    return (
      al_equal(al_at(nd, 1n), "'")
        ? (() => {
          const inner = xafItemNode(al_at(nd, 2n));
          return (al_truthy(xafIsSymNode(inner)) ? al_bool((!al_truthy(xafHasTrailingHashNodeP(inner)))) : null);
        })()
        : null
    );
  } else if (al_eq(al_at(nd, 0n), sym("atom"))) {
    if (al_truthy(xafIsSymNode(nd))) {
      return al_bool((!(al_truthy(xafTmplSymModUnsafeP(al_at(nd, 2n), fctx)))));
    } else {
      return true;
    }
  } else if (al_eq(al_at(nd, 0n), sym("list"))) {
    if (al_equal(xafListHeadLow(nd), "quote")) {
      const xs = al_at(nd, 1n);
      return (
        pairp(tail(xs))
          ? (
            (tail(tail(xs)) === null)
              ? (() => {
                const inner = xafItemNode(head(tail(xs)));
                return (al_truthy(xafIsSymNode(inner)) ? al_bool((!al_truthy(xafHasTrailingHashNodeP(inner)))) : null);
              })()
              : null
          )
          : null
      );
    } else {
      return xafT2StaticTypeItemsOkP(al_at(nd, 1n), fctx);
    }
  } else if (al_eq(al_at(nd, 0n), sym("vec"))) {
    return xafT2StaticTypeItemsOkP(al_at(nd, 1n), fctx);
  } else if (al_eq(al_at(nd, 0n), sym("dot"))) {
    return (
      al_truthy(xafT2StaticTypeItemsOkP(al_at(nd, 1n), fctx))
        ? xafT2StaticTypeOkP(xafItemNode(al_at(nd, 2n)), fctx)
        : null
    );
  } else {
    return null;
  }
}

/** Validate a non-gensym, non-&rest Tier-2 binder (unquoted param, plain sym, or typed `(var Type)` with static type). */
// local
function xafT2ValidateBinderNode(nd: unknown, pset: unknown, gsScope: unknown, used: unknown, fctx: unknown): unknown {
  if ((!(xafUnqInner(nd) === null))) {
    return xafT2ValidateTmpl(nd, pset, gsScope, used, fctx);
  } else if (al_truthy(xafIsSymNode(nd))) {
    const bnm = al_at(nd, 2n);
    if ((al_truthy(xafValidMacroBinderP(bnm)) &&
      (!al_truthy(xafHasTrailingHashP(bnm))) &&
      (!(al_truthy(xafBinderModUnsafeP(bnm, fctx)))) &&
      (!(al_truthy(xafTmplSymModUnsafeP(bnm, fctx)))))) {
      return [true, used];
    } else {
      return [null, null];
    }
  } else if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)) && pairp(tail(al_at(nd, 1n))))) {
    const v0 = xafItemNode(head(al_at(nd, 1n)));
    if ((!al_truthy(xafIsSymNode(v0)))) {
      return [null, null];
    } else {
      const bnm = al_at(v0, 2n);
      if ((al_truthy(xafValidMacroBinderP(bnm)) &&
        (!al_truthy(xafHasTrailingHashP(bnm))) &&
        (!(al_truthy(xafBinderModUnsafeP(bnm, fctx)))) &&
        (!(al_truthy(xafTmplSymModUnsafeP(bnm, fctx)))) &&
        al_truthy(xafT2StaticTypeItemsOkP(tail(al_at(nd, 1n)), fctx)))) {
        return [true, used];
      } else {
        return [null, null];
      }
    }
  } else {
    return [null, null];
  }
}

/** Validate `lambda`/`bind` parameter lists in a Tier 2 template for unique gensyms, static typed binders, and trailing `&rest`. */
export function xafT2ValidateSymBinders(vitems: unknown, pset: unknown, gsScope: unknown, used: unknown, seenLhs: unknown, newGs: unknown, fctx: unknown, allowRest: unknown): unknown {
  if ((vitems === null)) {
    return [true, used, xafAppend(newGs, gsScope)];
  } else {
    const vnd = xafItemNode(head(vitems));
    if ((al_truthy(xafIsSymNode(vnd)) && al_equal(al_at(vnd, 2n), "&rest"))) {
      if ((al_truthy(allowRest) && pairp(tail(vitems)) && (tail(tail(vitems)) === null))) {
        return xafT2ValidateSymBinders(tail(vitems), pset, gsScope, used, seenLhs, newGs, fctx, null);
      } else {
        return [null, null, null];
      }
    } else if (al_truthy(xafIsGsNodeP(vnd))) {
      const gs = al_at(vnd, 2n);
      if ((al_truthy(xafListMemStr(gsScope, gs)) || al_truthy(xafListMemStr(seenLhs, gs)))) {
        return [null, null, null];
      } else {
        return xafT2ValidateSymBinders(tail(vitems), pset, gsScope, used, cons(gs, seenLhs), cons(gs, newGs), fctx, allowRest);
      }
    } else {
      const [ok1, u1] = xafT2ValidateBinderNode(vnd, pset, gsScope, used, fctx);
      if ((ok1 === null)) {
        return [null, null, null];
      } else {
        return xafT2ValidateSymBinders(tail(vitems), pset, gsScope, u1, seenLhs, newGs, fctx, allowRest);
      }
    }
  }
}

/** Validate `case` clauses in a Tier 2 template, allowing constant tags or unquoted parameter tags. */
export function xafT2ValidateCaseCls(cls: unknown, pset: unknown, gsScope: unknown, used: unknown, fctx: unknown): unknown {
  if ((cls === null)) {
    return [true, used];
  } else {
    const cnd = xafItemNode(head(cls));
    if (((!(al_eq(al_at(cnd, 0n), sym("list")))) || (al_at(cnd, 1n) === null))) {
      return [null, null];
    } else {
      const tag = xafItemNode(head(al_at(cnd, 1n)));
      const body = tail(al_at(cnd, 1n));
      if ((!(xafUnqInner(tag) === null))) {
        const [okt, ut] = xafT2ValidateTmpl(tag, pset, gsScope, used, fctx);
        if ((okt === null)) {
          return [null, null];
        } else {
          const [okb, ub] = xafT2ValidateItems(body, pset, gsScope, ut, fctx);
          if ((okb === null)) {
            return [null, null];
          } else {
            return xafT2ValidateCaseCls(tail(cls), pset, gsScope, ub, fctx);
          }
        }
      } else if ((!al_truthy(xafT2QuoteLiteralOkP(tag)))) {
        return [null, null];
      } else {
        const [okb, ub] = xafT2ValidateItems(body, pset, gsScope, used, fctx);
        if ((okb === null)) {
          return [null, null];
        } else {
          return xafT2ValidateCaseCls(tail(cls), pset, gsScope, ub, fctx);
        }
      }
    }
  }
}

/** Validate `match`/`recv-match` clauses in a Tier 2 template, checking pattern binder safety. */
export function xafT2ValidateMatchCls(cls: unknown, pset: unknown, gsScope: unknown, used: unknown, fctx: unknown, isRecv: unknown): unknown {
  if ((cls === null)) {
    return [true, used];
  } else {
    const cnd = xafItemNode(head(cls));
    if (((!(al_eq(al_at(cnd, 0n), sym("list")))) ||
      (al_at(cnd, 1n) === null) ||
      (tail(al_at(cnd, 1n)) === null))) {
      return [null, null];
    } else {
      const pat = xafItemNode(head(al_at(cnd, 1n)));
      const rest = tail(al_at(cnd, 1n));
      const isAfter = (
        al_truthy(isRecv)
          ? (
            al_eq(al_at(pat, 0n), sym("list")) &&
            (pairp(al_at(pat, 1n)) && al_equal(xafSymLow(xafItemNode(head(al_at(pat, 1n)))), ":after"))
          )
          : null
      );
      if (((!al_truthy(isAfter)) && (!(al_truthy(xafPatBindersModOkP(pat, fctx)))))) {
        return [null, null];
      } else {
        const [okp, up] = xafT2ValidateTmpl(pat, pset, gsScope, used, fctx);
        if ((okp === null)) {
          return [null, null];
        } else {
          const [okb, ub] = xafT2ValidateItems(rest, pset, gsScope, up, fctx);
          if ((okb === null)) {
            return [null, null];
          } else {
            return xafT2ValidateMatchCls(tail(cls), pset, gsScope, ub, fctx, isRecv);
          }
        }
      }
    }
  }
}

/** Validate every item in a Tier 2 template list and accumulate which macro parameters are referenced. */
export function xafT2ValidateItems(items: unknown, pset: unknown, gsScope: unknown, used: unknown, fctx: unknown): unknown {
  if ((items === null)) {
    return [true, used];
  } else {
    const [ok1, u1] = xafT2ValidateTmpl(xafItemNode(head(items)), pset, gsScope, used, fctx);
    if ((ok1 === null)) {
      return [null, null];
    } else {
      return xafT2ValidateItems(tail(items), pset, gsScope, u1, fctx);
    }
  }
}

/** Certify that a quasiquoted `defmacro` body is a pure, hygienic Tier 2 template safe for anti-unification. */
export function xafT2ValidateTmpl(nd: unknown, pset: unknown, gsScope: unknown, used: unknown, fctx: unknown): unknown {
  if ((al_truthy(xafIsUnqSpliceP(nd)) || al_truthy(xafIsAnyQqP(nd)))) {
    return [null, null];
  } else if ((!(xafUnqInner(nd) === null))) {
    const u = xafUnqInner(nd);
    if ((al_truthy(xafIsSymNode(u)) && pset.has(al_at(u, 2n)))) {
      return [true, mapPut(used, al_at(u, 2n), true)];
    } else {
      return [null, null];
    }
  } else {
    const k = al_at(nd, 0n);
    if (al_eq(k, sym("atom"))) {
      if (al_truthy(xafIsGsNodeP(nd))) {
        if (al_truthy(xafListMemStr(gsScope, al_at(nd, 2n)))) {
          return [true, used];
        } else {
          return [null, null];
        }
      } else if (al_truthy(xafHasTrailingHashNodeP(nd))) {
        return [null, null];
      } else if ((al_truthy(xafIsSymNode(nd)) && al_truthy(xafTmplSymModUnsafeP(al_at(nd, 2n), fctx)))) {
        return [null, null];
      } else {
        return [true, used];
      }
    } else if (al_eq(k, sym("quote"))) {
      if ((al_equal(al_at(nd, 1n), "'") && al_truthy(xafT2QuoteLiteralOkP(xafItemNode(al_at(nd, 2n)))))) {
        return [true, used];
      } else {
        return [null, null];
      }
    } else if (al_eq(k, sym("list"))) {
      const items = al_at(nd, 1n);
      if ((items === null)) {
        return [true, used];
      } else {
        const hd = xafItemNode(head(items));
        const hn = xafSymLow(hd);
        if (al_equal(hn, "quote")) {
          if (((xafListLen(items) === 2n) && al_truthy(xafT2QuoteLiteralOkP(xafItemNode(head(tail(items))))))) {
            return [true, used];
          } else {
            return [null, null];
          }
        } else if (((al_equal(hn, "let") ||
            al_equal(hn, "let*") ||
            (al_equal(hn, "par-let") &&
              (xafListLen(items) >= 3n) &&
              al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")) &&
              al_truthy(xafAllBndsValidP(al_at(xafItemNode(head(tail(items))), 1n))))) &&
          (xafListLen(items) >= 3n) &&
          al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
          const [okb, ub, gs2] = xafT2ValidateLetBnds(al_at(xafItemNode(head(tail(items))), 1n), pset, gsScope, al_equal(hn, "let*"), used, null, null, fctx);
          if ((okb === null)) {
            return [null, null];
          } else {
            return xafT2ValidateItems(tail(tail(items)), pset, gs2, ub, fctx);
          }
        } else if ((al_equal(hn, "lambda") &&
          (xafListLen(items) >= 3n) &&
          al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
          const [okp, up, gs2] = xafT2ValidateSymBinders(al_at(xafItemNode(head(tail(items))), 1n), pset, gsScope, used, null, null, fctx, true);
          if ((okp === null)) {
            return [null, null];
          } else {
            const [lhdr, lbody] = xafSkipLambdaHeader(tail(tail(items)));
            if ((!(al_truthy(xafT2StaticTypeItemsOkP(lhdr, fctx))))) {
              return [null, null];
            } else {
              return xafT2ValidateItems(lbody, pset, gs2, up, fctx);
            }
          }
        } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
          (xafListLen(items) >= 4n) &&
          al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
          const [okpr, upr] = xafT2ValidateTmpl(xafItemNode(nth(2n, items)), pset, gsScope, used, fctx);
          if ((okpr === null)) {
            return [null, null];
          } else {
            const [okv, uv, gs2] = xafT2ValidateSymBinders(al_at(xafItemNode(head(tail(items))), 1n), pset, gsScope, upr, null, null, fctx, null);
            if ((okv === null)) {
              return [null, null];
            } else {
              return xafT2ValidateItems(tail(tail(tail(items))), pset, gs2, uv, fctx);
            }
          }
        } else if ((al_equal(hn, "case") && (xafListLen(items) >= 2n))) {
          const [okk, uk] = xafT2ValidateTmpl(xafItemNode(head(tail(items))), pset, gsScope, used, fctx);
          if ((okk === null)) {
            return [null, null];
          } else {
            return xafT2ValidateCaseCls(tail(tail(items)), pset, gsScope, uk, fctx);
          }
        } else if ((al_equal(hn, "match") && (xafListLen(items) >= 2n))) {
          const [oks, us] = xafT2ValidateTmpl(xafItemNode(head(tail(items))), pset, gsScope, used, fctx);
          if ((oks === null)) {
            return [null, null];
          } else {
            return xafT2ValidateMatchCls(tail(tail(items)), pset, gsScope, us, fctx, null);
          }
        } else if (al_equal(hn, "recv-match")) {
          return xafT2ValidateMatchCls(tail(items), pset, gsScope, used, fctx, true);
        } else {
          return xafT2ValidateItems(items, pset, gsScope, used, fctx);
        }
      }
    } else {
      return [null, null];
    }
  }
}

/** Ensure every declared Tier 2 macro parameter appears at least once in its template. */
export function xafT2AllParamsUsedP(params: unknown, used: unknown): unknown {
  if ((params === null)) {
    return true;
  } else if (used.has(head(params))) {
    return xafT2AllParamsUsedP(tail(params), used);
  } else {
    return null;
  }
}

/**
 * Recognize a bare type-variable symbol valid in a parameterized `impl` constraint list
 * (plain non-builtin, non-keyword, non-`!`, unqualified identifier).
 */
// local
function xafImplTyvarSymP(nd: readonly unknown[]): boolean {
  return (
    al_truthy(xafIsSymNode(nd))
      ? (() => {
        const s = al_at(nd, 2n);
        return (
          al_bool((al_len(s) > 0n)) &&
          (
            al_bool((!(al_at(s, 0n) === 58n))) &&
            (
              al_bool((!(al_at(s, 0n) === 33n))) &&
              (al_bool((bytesFindByte(s, 0n, 47n) < 0n)) && al_bool((!al_truthy(xafIsBuiltinTypeNameP(s)))))
            )
          )
        );
      })()
      : null
  );
}

/** Recognize a trait name symbol inside a `(tyvar Trait ...)` constraint clause. */
// local
function xafImplTraitSymP(nd: readonly unknown[]): boolean {
  return (
    al_truthy(xafIsSymNode(nd))
      ? (() => {
        const s = al_at(nd, 2n);
        return (
          al_bool((al_len(s) > 0n)) &&
          (al_bool((!(al_at(s, 0n) === 58n))) && al_bool((!(al_at(s, 0n) === 33n))))
        );
      })()
      : null
  );
}

/** Check whether one element of an `impl` constraint list is `(tyvar Trait ...)`, a bare tyvar, or an `!e` effect var. */
// local
function xafImplConsElemP(it: readonly unknown[]): boolean {
  const nd = xafItemNode(it);
  if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
    const xs = al_at(nd, 1n);
    return (
      al_truthy(xafImplTyvarSymP(xafItemNode(head(xs))))
        ? xafAllP(
          tail(xs),
          ((tIt) => {
            return xafImplTraitSymP(xafItemNode(tIt));
          })
        )
        : null
    );
  } else if (al_truthy(xafImplTyvarSymP(nd))) {
    return true;
  } else if (al_truthy(xafIsSymNode(nd))) {
    const s = al_at(nd, 2n);
    return (
      al_bool((al_len(s) > 1n)) &&
      (al_bool((al_at(s, 0n) === 33n)) && al_bool((!al_truthy(xafCapSymP(s)))))
    );
  } else {
    return null;
  }
}

/**
 * Recognize the leading constraint list `((a Ord) ...)` (or single bare tyvar `(a)`) of a parameterized `impl`,
 * distinguishing it from concrete `(Trait Type ...)` headers even when the first body form is a macro call.
 */
// local
function xafImplConsShapeP(nd: readonly unknown[]): boolean {
  return (
    al_eq(al_at(nd, 0n), sym("list"))
      ? (
        pairp(al_at(nd, 1n))
          ? (() => {
            const xs = al_at(nd, 1n);
            const x0 = xafItemNode(head(xs));
            return (
              (al_eq(al_at(x0, 0n), sym("list")) || (tail(xs) === null))
                ? xafAllP(
                  xs,
                  ((it) => {
                    return xafImplConsElemP(it);
                  })
                )
                : null
            );
          })()
          : null
      )
      : null
  );
}

/**
 * Split the arguments after `trait` or `impl` into `(values hdr-items member-items)`, keeping
 * `:super <arg>` on `trait` and a leading `<constraints> <trait-app>` pair on parameterized `impl` as header.
 */
// local
function xafSplitTraitImplHdr(hn: string, args: readonly (readonly unknown[])[]): unknown {
  if ((args === null)) {
    return [null, null];
  } else {
    const a0 = head(args);
    const rest = tail(args);
    if ((al_equal(hn, "trait") &&
      pairp(rest) &&
      al_equal(xafSymLow(xafItemNode(head(rest))), ":super") &&
      pairp(tail(rest)))) {
      return [[a0, head(rest), head(tail(rest))], tail(tail(rest))];
    } else if ((al_equal(hn, "impl") &&
      pairp(rest) &&
      al_truthy(xafT15PimplHdrP(xafItemNode(a0), xafItemNode(head(rest)))))) {
      return [[a0, head(rest)], tail(rest)];
    } else {
      return [[a0], rest];
    }
  }
}

/**
 * Name bound by one `trait` or `impl` member: the head of a bodyless method declaration, an associated
 * type `(:type Name ...)`, or the defined name of a `def`/`def-`/`defun`/`defun-local` member.
 */
// local
function xafTraitImplMemberName(nd: unknown): unknown {
  if ((!(al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n))))) {
    return null;
  } else {
    const xs = al_at(nd, 1n);
    const hn = xafSymLow(xafItemNode(head(xs)));
    if ((hn === null)) {
      return null;
    } else if (al_equal(hn, ":type")) {
      return xafT15AssocMemberName(nd);
    } else if (al_truthy(xafDefunHeadP(hn))) {
      if (pairp(tail(xs))) {
        return xafTypeHdrName(xafItemNode(head(tail(xs))));
      } else {
        return null;
      }
    } else {
      return hn;
    }
  }
}

/**
 * Collect the member names declared by every `trait` and defined by every `impl` in top-level and direct
 * `(module ...)` bodies (capped at one module level) so folding never emits a call those methods would capture.
 */
// local
function xafCollectTraitImplDefsIn(items: unknown, acc: unknown, inMod: boolean): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(items));
    if ((!(al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n))))) {
      return xafCollectTraitImplDefsIn(tail(items), acc, inMod);
    } else {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if (((!al_truthy(inMod)) && al_equal(hn, "module") && pairp(tail(xs)))) {
        return xafCollectTraitImplDefsIn(tail(items), xafCollectTraitImplDefsIn(tail(tail(xs)), acc, true), null);
      } else if ((al_truthy(xafTraitImplHeadP(hn)) && pairp(tail(xs)))) {
        const [_hdr, members] = xafSplitTraitImplHdr(hn, tail(xs));
        return xafCollectTraitImplDefsIn(tail(items), xafCollectMemberNames(members, acc), inMod);
      } else {
        return xafCollectTraitImplDefsIn(tail(items), acc, inMod);
      }
    }
  }
}

/** Entry point collecting trait/impl member names for fold-shadowing checks. */
// local
function xafCollectTraitImplDefs(items: unknown, acc: unknown): unknown {
  return xafCollectTraitImplDefsIn(items, acc, null);
}

/** Fold one trait/impl body into the shadow set, skipping members that declare no name. */
// local
function xafCollectMemberNames(members: unknown, acc: unknown): unknown {
  if ((members === null)) {
    return acc;
  } else {
    const nm = xafTraitImplMemberName(xafItemNode(head(members)));
    return xafCollectMemberNames(tail(members), ((nm === null) ? acc : mapPut(acc, nm, true)));
  }
}

/**
 * Recognize the `trait` and `impl` declaration heads, whose headers and method declarations
 * are never expression sites for rewriting, folding, or discovery.
 */
// local
function xafTraitImplHeadP(name: unknown): unknown {
  return (al_equal(name, "trait") || al_equal(name, "impl"));
}

/** Reject top-level definition forms, quotes, and unquoted heads as Tier 2 template roots. */
export function xafT2BadTmplHeadP(hd: unknown): unknown {
  return (
    (!(xafUnqInner(hd) === null))
      ? true
      : al_or(
        xafIsUnqSpliceP(hd),
        () => al_or(
          xafIsAnyQqP(hd),
          () => al_or(
            xafHasTrailingHashNodeP(hd),
            () => (() => {
              const hn = xafSymLow(hd);
              return (
                al_equal(hn, "def")
                  ? true
                  : (
                    al_equal(hn, "defun")
                      ? true
                      : (
                        al_equal(hn, "def-")
                          ? true
                          : (
                            al_equal(hn, "defun-local")
                              ? true
                              : (
                                al_equal(hn, "defmacro")
                                  ? true
                                  : (
                                    al_equal(hn, "defvar")
                                      ? true
                                      : (
                                        al_equal(hn, "struct")
                                          ? true
                                          : (
                                            al_equal(hn, "defstruct")
                                              ? true
                                              : (
                                                al_equal(hn, "data")
                                                  ? true
                                                  : (
                                                    al_equal(hn, "module")
                                                      ? true
                                                      : (
                                                        al_equal(hn, "import")
                                                          ? true
                                                          : (
                                                            al_equal(hn, "export")
                                                              ? true
                                                              : (
                                                                al_equal(hn, "extern-c")
                                                                  ? true
                                                                  : (
                                                                    al_equal(hn, "export-c")
                                                                      ? true
                                                                      : al_or(
                                                                        xafTraitImplHeadP(hn),
                                                                        () => (
                                                                          al_equal(hn, "pack-dyn") ||
                                                                          (
                                                                            al_equal(hn, "quote") ||
                                                                            (al_equal(hn, "quasiquote") || (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")))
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
          )
        )
      )
  );
}

/** Harvest unique, unshadowed pure quasiquote `defmacro` definitions in a scope as Tier 2 fold specs. */
export function xafCollectT2Macros(items: unknown, topdefs: unknown, mcnts: unknown, fctx0: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) &&
      (xafListLen(al_at(nd, 1n)) === 4n) &&
      al_equal(xafListHeadLow(nd), "defmacro"))) {
      const xs = al_at(nd, 1n);
      const mnd = xafItemNode(head(tail(xs)));
      const pnd = xafItemNode(nth(2n, xs));
      const bnd = xafItemNode(nth(3n, xs));
      const mlow = xafSymLow(mnd);
      if (((!(mlow === null)) &&
        al_truthy(xafValidMacroBinderP(mlow)) &&
        (!al_truthy(xafT2ReservedNameP(mlow))) &&
        ((mcnts.get(mlow) ?? null) === 1n) &&
        ((topdefs.get(mlow) ?? null) === null) &&
        al_eq(al_at(pnd, 0n), sym("list")))) {
        const [okp, params, pset] = xafT2ParseParams(al_at(pnd, 1n), new Map(), null);
        const tmpl = (al_truthy(okp) ? xafQqInner(bnd) : null);
        if ((al_truthy(okp) &&
          (!(tmpl === null)) &&
          al_eq(al_at(tmpl, 0n), sym("list")) &&
          pairp(al_at(tmpl, 1n)) &&
          (!(al_truthy(xafT2BadTmplHeadP(xafItemNode(head(al_at(tmpl, 1n))))))))) {
          const [okt, used] = xafT2ValidateTmpl(tmpl, pset, null, new Map(), fctx0);
          if ((al_truthy(okt) && al_truthy(xafT2AllParamsUsedP(params, used)))) {
            return xafCollectT2Macros(tail(items), topdefs, mcnts, fctx0, cons([al_at(mnd, 1n), mlow, params, tmpl, xafDiscTmplFreeSyms(tmpl, new Map(), null)], acc));
          } else {
            return xafCollectT2Macros(tail(items), topdefs, mcnts, fctx0, acc);
          }
        } else {
          return xafCollectT2Macros(tail(items), topdefs, mcnts, fctx0, acc);
        }
      } else {
        return xafCollectT2Macros(tail(items), topdefs, mcnts, fctx0, acc);
      }
    } else {
      return xafCollectT2Macros(tail(items), topdefs, mcnts, fctx0, acc);
    }
  }
}

/** Initialize a scope's fold context with harvested definitions, module-local tables, and Tier 2 macro specs. */
export function xafBuildFoldCtxInit(items: unknown, isMod: unknown, fileTopdefs: unknown): unknown {
  const [topdefs, mcnts] = xafCollectScopeDefs(items, new Map(), new Map());
  const modLocals = (al_truthy(isMod) ? xafPutStrList(mapKeys(mcnts), topdefs) : null);
  const ftd = ((fileTopdefs === null) ? topdefs : fileTopdefs);
  const fctx0 = [new Map(), null, topdefs, mcnts, modLocals, new Map(), new Map(), null, ftd];
  const t2List = xafCollectT2Macros(items, topdefs, mcnts, fctx0, null);
  return [new Map(), t2List, topdefs, mcnts, modLocals, new Map(), new Map(), null, ftd];
}

/**
 * Tier 1 Folding: when, unless, when-let, if-let
 * Check whether a `(progn ...)` branch can be spliced into `when`/`unless`/`when-let` without losing comments.
 */
export function xafPrognUnwrapOkP(nd: unknown, it: unknown, nb: unknown, fctx: unknown): unknown {
  return (
    al_eq(al_at(nd, 0n), sym("list"))
      ? (
        al_equal(xafListHeadLow(nd), "progn")
          ? (
            pairp(tail(al_at(nd, 1n)))
              ? (
                al_truthy(xafCoreUnshadowedP("progn", nb, fctx))
                  ? (
                    al_bool((!(al_truthy(xafItemHasCmtsP(head(al_at(nd, 1n))))))) &&
                    (
                      al_bool((xafStripBlankTriv(al_at(nd, 2n), null) === null)) &&
                      al_bool((al_len(xafItemEol(it)) === 0n))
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

/** Tier 1 fold: rewrite `(if c body nil)` to `when` and `(if c nil body)` to `unless` with shrinkage/comment checks. */
export function xafTryFoldIfT1(nd: unknown, bound: unknown): unknown {
  const fctx = (bound.get("__xaf_fold_ctx__") ?? null);
  if (((fctx === null) ||
    (!(al_eq(al_at(nd, 0n), sym("list")))) ||
    (!(xafListLen(al_at(nd, 1n)) === 4n)))) {
    return [null, nd];
  } else {
    const items = al_at(nd, 1n);
    const hdIt = head(items);
    const cIt = head(tail(items));
    const thnIt = nth(2n, items);
    const elsIt = nth(3n, items);
    const thnNd = xafItemNode(thnIt);
    const elsNd = xafItemNode(elsIt);
    const thnNil = al_equal(xafSymLow(thnNd), "nil");
    const elsNil = al_equal(xafSymLow(elsNd), "nil");
    if (((!(al_equal(xafSymLow(xafItemNode(hdIt)), "if"))) ||
      al_truthy(xafItemHasCmtsP(hdIt)) ||
      (!(al_truthy(xafCoreUnshadowedP("if", bound, fctx)))) ||
      (!(al_truthy(xafCoreUnshadowedP("nil", bound, fctx)))))) {
      return [null, nd];
    } else if ((al_truthy(elsNil) && (!al_truthy(thnNil)))) {
      const tgt = xafT1Target("when", bound, fctx);
      if (((tgt === null) || al_truthy(xafItemHasCmtsP(elsIt)))) {
        return [null, nd];
      } else {
        const bodyIts = (
          al_truthy(xafPrognUnwrapOkP(thnNd, thnIt, bound, fctx))
            ? (() => {
              const pargs = tail(al_at(thnNd, 1n));
              const plead = xafStripBlankTriv(xafItemTriv(thnIt), null);
              if ((plead === null)) {
                return pargs;
              } else {
                return cons(xafPrependTrivToItem(plead, head(pargs)), tail(pargs));
              }
            })()
            : [thnIt]
        );
        const res = xafMkListNode(cons(xafMkSymItem(tgt), cons(cIt, bodyIts)), al_at(nd, 2n));
        if (((xafAstNodeCount(res) < xafAstNodeCount(nd)) &&
          al_equal(xafCstNodeCmts(nd), xafCstNodeCmts(res)))) {
          return [true, res];
        } else {
          return [null, nd];
        }
      }
    } else if ((al_truthy(thnNil) && (!al_truthy(elsNil)))) {
      const tgt = xafT1Target("unless", bound, fctx);
      if (((tgt === null) || al_truthy(xafItemHasCmtsP(thnIt)))) {
        return [null, nd];
      } else {
        const bodyIts = (
          al_truthy(xafPrognUnwrapOkP(elsNd, elsIt, bound, fctx))
            ? (() => {
              const pargs = tail(al_at(elsNd, 1n));
              const plead = xafStripBlankTriv(xafItemTriv(elsIt), null);
              if ((plead === null)) {
                return pargs;
              } else {
                return cons(xafPrependTrivToItem(plead, head(pargs)), tail(pargs));
              }
            })()
            : [elsIt]
        );
        const res = xafMkListNode(cons(xafMkSymItem(tgt), cons(cIt, bodyIts)), al_at(nd, 2n));
        if (((xafAstNodeCount(res) < xafAstNodeCount(nd)) &&
          al_equal(xafCstNodeCmts(nd), xafCstNodeCmts(res)))) {
          return [true, res];
        } else {
          return [null, nd];
        }
      }
    } else {
      return [null, nd];
    }
  }
}

/** Tier 1 fold: rewrite `(let ((v expr)) (if v then else))` to `when-let` or `if-let` when hygiene and comments hold. */
export function xafTryFoldLetT1(nd: unknown, bound: unknown, flags: unknown): unknown {
  const fctx = (bound.get("__xaf_fold_ctx__") ?? null);
  if (((fctx === null) ||
    (!(al_eq(al_at(nd, 0n), sym("list")))) ||
    (!(xafListLen(al_at(nd, 1n)) === 3n)))) {
    return [null, nd];
  } else {
    const items = al_at(nd, 1n);
    const hdIt = head(items);
    const bndsIt = head(tail(items));
    const bodyIt = nth(2n, items);
    const bndsNd = xafItemNode(bndsIt);
    const bodyNd = xafItemNode(bodyIt);
    if (((!(al_equal(xafSymLow(xafItemNode(hdIt)), "let"))) ||
      (!(al_eq(al_at(bndsNd, 0n), sym("list")))) ||
      (!(xafListLen(al_at(bndsNd, 1n)) === 1n)) ||
      (!(al_eq(al_at(bodyNd, 0n), sym("list")))) ||
      (!(xafListLen(al_at(bodyNd, 1n)) === 4n)) ||
      (!(al_equal(xafListHeadLow(bodyNd), "if"))) ||
      al_truthy(xafItemHasCmtsP(hdIt)) ||
      al_truthy(xafItemHasCmtsP(bndsIt)) ||
      (!(xafStripBlankTriv(al_at(bndsNd, 2n), null) === null)) ||
      (al_len(xafItemEol(bodyIt)) > 0n) ||
      (!(xafStripBlankTriv(al_at(bodyNd, 2n), null) === null)) ||
      (!(al_truthy(xafCoreUnshadowedP("let", bound, fctx)))) ||
      (!(al_truthy(xafCoreUnshadowedP("if", bound, fctx)))) ||
      (!(al_truthy(xafCoreUnshadowedP("nil", bound, fctx)))))) {
      return [null, nd];
    } else {
      const bi = head(al_at(bndsNd, 1n));
      const bndNd = xafItemNode(bi);
      const v = xafBndPlainSym(bndNd);
      const ifIts = al_at(bodyNd, 1n);
      const ifHdIt = head(ifIts);
      const condIt = head(tail(ifIts));
      const thnIt = nth(2n, ifIts);
      const elsIt = nth(3n, ifIts);
      const condSym = xafSymLow(xafItemNode(condIt));
      const thnNd = xafItemNode(thnIt);
      const elsNd = xafItemNode(elsIt);
      const thnNil = al_equal(xafSymLow(thnNd), "nil");
      const elsNil = al_equal(xafSymLow(elsNd), "nil");
      if (((v === null) ||
        (!al_truthy(xafValidMacroBinderP(v))) ||
        al_truthy(xafBinderModUnsafeP(v, fctx)) ||
        al_equal(v, "if") ||
        al_equal(v, "let") ||
        (!(al_equal(condSym, v))) ||
        al_truthy(xafItemHasCmtsP(ifHdIt)) ||
        al_truthy(xafItemHasCmtsP(condIt)))) {
        return [null, nd];
      } else {
        const nb = mapPut(bound, v, true);
        const lhsIt = head(al_at(bndNd, 1n));
        const rhsIt = head(tail(al_at(bndNd, 1n)));
        const bodyLead = xafStripBlankTriv(xafItemTriv(bodyIt), null);
        if ((al_truthy(elsNil) && (!al_truthy(thnNil)))) {
          const tgt = xafT1Target("when-let", bound, fctx);
          if (((tgt === null) || al_truthy(xafItemHasCmtsP(elsIt)))) {
            return [null, nd];
          } else {
            const [rchg, rhs2] = xafXformNode(xafItemNode(rhsIt), bound, flags);
            const bi2 = (
              al_truthy(rchg)
                ? xafItemWithNode(bi, xafMkListNode([lhsIt, xafItemWithNode(rhsIt, rhs2)], al_at(bndNd, 2n)))
                : bi
            );
            if (al_truthy(xafPrognUnwrapOkP(thnNd, thnIt, nb, fctx))) {
              const [pchg, pbody2] = xafXformItems(tail(al_at(thnNd, 1n)), nb, flags);
              const lead = xafAppend(bodyLead, xafStripBlankTriv(xafItemTriv(thnIt), null));
              const bIts = ((lead === null) ? pbody2 : cons(xafPrependTrivToItem(lead, head(pbody2)), tail(pbody2)));
              const res = xafMkListNode(cons(xafMkSymItem(tgt), cons(bi2, bIts)), al_at(nd, 2n));
              const postCnt = al_wrap((9n + al_wrap((xafAstNodeCount(xafItemNode(bi2)) + xafAstNodeCountItems(pbody2, 0n)))));
              if (((xafAstNodeCount(res) < postCnt) && al_equal(xafCstNodeCmts(nd), xafCstNodeCmts(res)))) {
                return [true, res];
              } else {
                return [null, nd];
              }
            } else {
              const [tchg, thn2] = xafXformNode(thnNd, nb, flags);
              const thnIt2 = xafPrependTrivToItem(bodyLead, (al_truthy(tchg) ? xafItemWithNode(thnIt, thn2) : thnIt));
              const res = xafMkListNode([xafMkSymItem(tgt), bi2, thnIt2], al_at(nd, 2n));
              const postCnt = al_wrap((7n + al_wrap((xafAstNodeCount(xafItemNode(bi2)) + xafAstNodeCount(thn2)))));
              if (((!(al_equal(xafSymLow(thn2), "nil"))) &&
                (xafAstNodeCount(res) < postCnt) &&
                al_equal(xafCstNodeCmts(nd), xafCstNodeCmts(res)))) {
                return [true, res];
              } else {
                return [null, nd];
              }
            }
          }
        } else if ((!al_truthy(elsNil))) {
          const tgt = xafT1Target("if-let", bound, fctx);
          if (((tgt === null) ||
            al_truthy(xafMentionsSym(elsNd, v)) ||
            al_truthy(xafHasUserMacCallP(elsNd, bound)))) {
            return [null, nd];
          } else {
            const [rchg, rhs2] = xafXformNode(xafItemNode(rhsIt), bound, flags);
            const [tchg, thn2] = xafXformNode(thnNd, nb, flags);
            const [echg, els2] = xafXformNode(elsNd, nb, flags);
            if ((al_equal(xafSymLow(els2), "nil") || al_truthy(xafMentionsSym(els2, v)))) {
              return [null, nd];
            } else {
              const bi2 = (
                al_truthy(rchg)
                  ? xafItemWithNode(bi, xafMkListNode([lhsIt, xafItemWithNode(rhsIt, rhs2)], al_at(bndNd, 2n)))
                  : bi
              );
              const thnIt2 = xafPrependTrivToItem(bodyLead, (al_truthy(tchg) ? xafItemWithNode(thnIt, thn2) : thnIt));
              const elsIt2 = (al_truthy(echg) ? xafItemWithNode(elsIt, els2) : elsIt);
              const res = xafMkListNode([xafMkSymItem(tgt), bi2, thnIt2, elsIt2], al_at(nd, 2n));
              const postCnt = al_wrap((6n + al_wrap((xafAstNodeCount(xafItemNode(bi2)) + al_wrap((xafAstNodeCount(thn2) + xafAstNodeCount(els2)))))));
              if (((xafAstNodeCount(res) < postCnt) && al_equal(xafCstNodeCmts(nd), xafCstNodeCmts(res)))) {
                return [true, res];
              } else {
                return [null, nd];
              }
            }
          }
        } else {
          return [null, nd];
        }
      }
    }
  }
}

/**
 * Tier 2 Folding: Pure Template Macro Anti-Unification + Self-Certifying Round-Trip
 * menv = #(bound fctx gs-scope tloc)
 * mst  = #(pmap gsmap revgs)  (pmap maps param -> (cons nd bound))
 * Check whether a template literal symbol is shadowed by an in-scope auto-gensym binding.
 */
export function xafGsScopeCollidesSymP(sym_2: unknown, gsScope: unknown, gsmap: unknown): unknown {
  if ((gsScope === null)) {
    return null;
  } else if (al_equal((gsmap.get(head(gsScope)) ?? null), sym_2)) {
    return true;
  } else {
    return xafGsScopeCollidesSymP(sym_2, tail(gsScope), gsmap);
  }
}

/** Check whether a matched macro argument references a local variable bound by an enclosing template gensym. */
export function xafGsScopeCapturedByArgP(argNd: unknown, gsScope: unknown, gsmap: unknown): unknown {
  if ((gsScope === null)) {
    return null;
  } else if (al_truthy((() => {
    const mapped = (gsmap.get(head(gsScope)) ?? null);
    return ((!(mapped === null)) ? xafMentionsSym(argNd, mapped) : null);
  })())) {
    return true;
  } else {
    return xafGsScopeCapturedByArgP(argNd, tail(gsScope), gsmap);
  }
}

/** Match a template auto-gensym binder against a source symbol, enforcing a 1-to-1 bijection across bindings. */
export function xafMatchGsBinder(gs: unknown, candNd: unknown, gsmap: unknown, revgs: unknown, newGs: unknown): unknown {
  if (((!al_truthy(xafIsSymNode(candNd))) || al_truthy(xafListMemStr(newGs, gs)))) {
    return [null, null, null, null];
  } else {
    const sym_2 = al_at(candNd, 2n);
    if ((!al_truthy(xafValidMacroBinderP(sym_2)))) {
      return [null, null, null, null];
    } else {
      const prev = (gsmap.get(gs) ?? null);
      if ((!(prev === null))) {
        if (al_equal(prev, sym_2)) {
          return [true, gsmap, revgs, cons(gs, newGs)];
        } else {
          return [null, null, null, null];
        }
      } else if (revgs.has(sym_2)) {
        return [null, null, null, null];
      } else {
        return [true, mapPut(gsmap, gs, sym_2), mapPut(revgs, sym_2, gs), cons(gs, newGs)];
      }
    }
  }
}

/** Match a non-gensym template binder (plain, typed, or unquoted param) against a source binding LHS. */
export function xafMatchLiteralBinderNode(tlhs: unknown, nlhs: unknown, evalMenv: unknown, mst: unknown): unknown {
  if ((!(xafUnqInner(tlhs) === null))) {
    const name = xafSymLow(nlhs);
    const fctx = al_at(evalMenv, 1n);
    if (((al_truthy(xafValidMacroBinderP(name)) && (!al_truthy(xafHasTrailingHashP(name)))) ||
      (al_eq(al_at(nlhs, 0n), sym("list")) &&
        pairp(al_at(nlhs, 1n)) &&
        pairp(tail(al_at(nlhs, 1n))) &&
        al_truthy((() => {
          const pnm = xafParamLhsSym(nlhs);
          return (al_truthy(xafValidMacroBinderP(pnm)) ? al_bool((!al_truthy(xafHasTrailingHashP(pnm)))) : null);
        })()) &&
        al_truthy(xafT2StaticTypeItemsOkP(tail(al_at(nlhs, 1n)), fctx)) &&
        (al_at(fctx, 4n) === null) &&
        (al_at(fctx, 7n) === null) &&
        (mapKeys(al_at(fctx, 5n)) === null) &&
        (mapKeys(al_at(fctx, 6n)) === null)))) {
      return xafMatchTmpl(tlhs, nlhs, evalMenv, mst, null);
    } else {
      return null;
    }
  } else if ((al_eq(al_at(tlhs, 0n), sym("list")) &&
    al_eq(al_at(nlhs, 0n), sym("list")) &&
    pairp(al_at(tlhs, 1n)) &&
    pairp(al_at(nlhs, 1n)) &&
    (xafListLen(al_at(tlhs, 1n)) === xafListLen(al_at(nlhs, 1n))))) {
    const mst1 = xafMatchTmpl(xafItemNode(head(al_at(tlhs, 1n))), xafItemNode(head(al_at(nlhs, 1n))), evalMenv, mst, null);
    if (((!(mst1 === null)) &&
      al_truthy(xafNodeStructEqList(tail(al_at(tlhs, 1n)), tail(al_at(nlhs, 1n)))))) {
      return mst1;
    } else {
      return null;
    }
  } else {
    return xafMatchTmpl(tlhs, nlhs, evalMenv, mst, null);
  }
}

/** Unify `let`/`let*`/`par-let` binding lists between a Tier 2 template and candidate AST while updating scope. */
export function xafMatchLetBnds(titems: unknown, nitems: unknown, outerMenv: unknown, curMenv: unknown, mst: unknown, seqP: unknown, newGs: unknown, seenPar: unknown): unknown {
  if (((titems === null) && (nitems === null))) {
    const ogs = al_at(outerMenv, 2n);
    const cbound = al_at(curMenv, 0n);
    const fctx = al_at(curMenv, 1n);
    const cgs = al_at(curMenv, 2n);
    const ctloc = al_at(curMenv, 3n);
    const finGs = (al_truthy(seqP) ? cgs : xafAppend(newGs, ogs));
    return [mst, [cbound, fctx, finGs, ctloc]];
  } else if (((titems === null) || (nitems === null))) {
    return [null, null];
  } else {
    const tb = xafItemNode(head(titems));
    const nb = xafItemNode(head(nitems));
    if (((!(al_eq(al_at(tb, 0n), sym("list")))) ||
      (!(al_eq(al_at(nb, 0n), sym("list")))) ||
      (!(xafListLen(al_at(tb, 1n)) === 2n)) ||
      (!(xafListLen(al_at(nb, 1n)) === 2n)))) {
      return [null, null];
    } else {
      const tlhs = xafItemNode(head(al_at(tb, 1n)));
      const trhs = xafItemNode(head(tail(al_at(tb, 1n))));
      const nlhs = xafItemNode(head(al_at(nb, 1n)));
      const nrhs = xafItemNode(head(tail(al_at(nb, 1n))));
      const bnm = xafBndLhsSym(nb);
      const fctx = al_at(curMenv, 1n);
      if (((!al_truthy(seqP)) && (!(bnm === null)) && seenPar.has(bnm))) {
        return [null, null];
      } else {
        const seenPar2 = ((al_truthy(seqP) || (bnm === null)) ? seenPar : mapPut(seenPar, bnm, true));
        const evalMenv = (al_truthy(seqP) ? curMenv : outerMenv);
        const mst1 = xafMatchTmpl(trhs, nrhs, evalMenv, mst, null);
        if ((mst1 === null)) {
          return [null, null];
        } else {
          const cbound = al_at(curMenv, 0n);
          const cgs = al_at(curMenv, 2n);
          const ctloc = al_at(curMenv, 3n);
          if (al_truthy(xafIsGsNodeP(tlhs))) {
            const [ok2, g2, r2, ng2] = xafMatchGsBinder(al_at(tlhs, 2n), nlhs, al_at(mst1, 1n), al_at(mst1, 2n), newGs);
            if ((ok2 === null)) {
              return [null, null];
            } else {
              const mst2 = [al_at(mst1, 0n), g2, r2];
              const cbound2 = ((bnm === null) ? cbound : mapPut(cbound, bnm, true));
              const cgs2 = (al_truthy(seqP) ? cons(al_at(tlhs, 2n), cgs) : cgs);
              const cur2 = [cbound2, fctx, cgs2, ctloc];
              return xafMatchLetBnds(tail(titems), tail(nitems), outerMenv, cur2, mst2, seqP, ng2, seenPar2);
            }
          } else {
            const tbnm = xafBndLhsSym(tb);
            if ((((xafUnqInner(tlhs) === null) &&
                (!(tbnm === null)) &&
                al_truthy(xafBinderModUnsafeP(tbnm, fctx))) ||
              ((!(xafUnqInner(tlhs) === null)) &&
                (!(bnm === null)) &&
                al_truthy(xafBinderModUnsafeP(bnm, fctx))))) {
              return [null, null];
            } else {
              const mst2 = xafMatchLiteralBinderNode(tlhs, nlhs, evalMenv, mst1);
              if ((mst2 === null)) {
                return [null, null];
              } else {
                const cbound2 = ((bnm === null) ? cbound : mapPut(cbound, bnm, true));
                const ctloc2 = (((xafUnqInner(tlhs) === null) && (!(tbnm === null))) ? mapPut(ctloc, tbnm, true) : ctloc);
                const cur2 = [cbound2, fctx, cgs, ctloc2];
                return xafMatchLetBnds(tail(titems), tail(nitems), outerMenv, cur2, mst2, seqP, newGs, seenPar2);
              }
            }
          }
        }
      }
    }
  }
}

/** Unify `lambda`/`mv-let`/`bind` parameter lists between a Tier 2 template and candidate AST. */
export function xafMatchSymBinders(titems: unknown, nitems: unknown, outerMenv: unknown, curMenv: unknown, mst: unknown, newGs: unknown, seenPar: unknown, allowRest: unknown): unknown {
  if (((titems === null) && (nitems === null))) {
    const cbound = al_at(curMenv, 0n);
    const fctx = al_at(curMenv, 1n);
    const ctloc = al_at(curMenv, 3n);
    return [mst, [cbound, fctx, xafAppend(newGs, al_at(outerMenv, 2n)), ctloc]];
  } else if (((titems === null) || (nitems === null))) {
    return [null, null];
  } else {
    const tn = xafItemNode(head(titems));
    const nn = xafItemNode(head(nitems));
    const tRest = (al_truthy(xafIsSymNode(tn)) ? al_equal(al_at(tn, 2n), "&rest") : null);
    const nRest = (al_truthy(xafIsSymNode(nn)) ? al_equal(al_at(nn, 2n), "&rest") : null);
    if ((al_truthy(tRest) || al_truthy(nRest))) {
      if ((al_truthy(allowRest) &&
        al_truthy(tRest) &&
        al_truthy(nRest) &&
        pairp(tail(titems)) &&
        (tail(tail(titems)) === null) &&
        pairp(tail(nitems)) &&
        (tail(tail(nitems)) === null))) {
        return xafMatchSymBinders(tail(titems), tail(nitems), outerMenv, curMenv, mst, newGs, seenPar, null);
      } else {
        return [null, null];
      }
    } else {
      const bnm = xafParamLhsSym(nn);
      const cbound = al_at(curMenv, 0n);
      const fctx = al_at(curMenv, 1n);
      const cgs = al_at(curMenv, 2n);
      const ctloc = al_at(curMenv, 3n);
      if (((!(bnm === null)) && seenPar.has(bnm))) {
        return [null, null];
      } else {
        const seenPar2 = ((bnm === null) ? seenPar : mapPut(seenPar, bnm, true));
        if (al_truthy(xafIsGsNodeP(tn))) {
          const [ok1, g1, r1, ng1] = xafMatchGsBinder(al_at(tn, 2n), nn, al_at(mst, 1n), al_at(mst, 2n), newGs);
          if ((ok1 === null)) {
            return [null, null];
          } else {
            const mst1 = [al_at(mst, 0n), g1, r1];
            const cbound2 = ((bnm === null) ? cbound : mapPut(cbound, bnm, true));
            const cur2 = [cbound2, fctx, cgs, ctloc];
            return xafMatchSymBinders(tail(titems), tail(nitems), outerMenv, cur2, mst1, ng1, seenPar2, allowRest);
          }
        } else {
          const tbnm = xafParamLhsSym(tn);
          if ((((xafUnqInner(tn) === null) && (!(tbnm === null)) && al_truthy(xafBinderModUnsafeP(tbnm, fctx))) ||
            ((!(xafUnqInner(tn) === null)) &&
              (!(bnm === null)) &&
              al_truthy(xafBinderModUnsafeP(bnm, fctx))))) {
            return [null, null];
          } else {
            const mst1 = xafMatchLiteralBinderNode(tn, nn, outerMenv, mst);
            if ((mst1 === null)) {
              return [null, null];
            } else {
              const cbound2 = ((bnm === null) ? cbound : mapPut(cbound, bnm, true));
              const ctloc2 = (((xafUnqInner(tn) === null) && (!(tbnm === null))) ? mapPut(ctloc, tbnm, true) : ctloc);
              const cur2 = [cbound2, fctx, cgs, ctloc2];
              return xafMatchSymBinders(tail(titems), tail(nitems), outerMenv, cur2, mst1, newGs, seenPar2, allowRest);
            }
          }
        }
      }
    }
  }
}

/** Unify `case` clauses between a Tier 2 template and candidate AST. */
export function xafMatchCaseCls(tcls: unknown, ncls: unknown, menv: unknown, mst: unknown): unknown {
  if (((tcls === null) && (ncls === null))) {
    return mst;
  } else if (((tcls === null) || (ncls === null))) {
    return null;
  } else {
    const tc = xafItemNode(head(tcls));
    const nc = xafItemNode(head(ncls));
    if (((!(al_eq(al_at(tc, 0n), sym("list")))) ||
      (!(al_eq(al_at(nc, 0n), sym("list")))) ||
      (al_at(tc, 1n) === null) ||
      (al_at(nc, 1n) === null) ||
      (!(xafListLen(al_at(tc, 1n)) === xafListLen(al_at(nc, 1n)))))) {
      return null;
    } else {
      const ttag = xafItemNode(head(al_at(tc, 1n)));
      const ntag = xafItemNode(head(al_at(nc, 1n)));
      const tbody = tail(al_at(tc, 1n));
      const nbody = tail(al_at(nc, 1n));
      const mst1 = ((!(xafUnqInner(ttag) === null)) ? xafMatchTmpl(ttag, ntag, menv, mst, null) : ((al_truthy(xafT2QuoteLiteralOkP(ttag)) && al_truthy(xafNodeStructEq(ttag, ntag))) ? mst : null));
      if ((mst1 === null)) {
        return null;
      } else {
        const mst2 = xafMatchTmplItems(tbody, nbody, menv, mst1);
        if ((mst2 === null)) {
          return null;
        } else {
          return xafMatchCaseCls(tail(tcls), tail(ncls), menv, mst2);
        }
      }
    }
  }
}

/** Unify `match`/`recv-match` clauses between a Tier 2 template and candidate AST, binding pattern vars. */
export function xafMatchMatchCls(tcls: unknown, ncls: unknown, menv: unknown, mst: unknown, isRecv: unknown): unknown {
  if (((tcls === null) && (ncls === null))) {
    return mst;
  } else if (((tcls === null) || (ncls === null))) {
    return null;
  } else {
    const tc = xafItemNode(head(tcls));
    const nc = xafItemNode(head(ncls));
    if (((!(al_eq(al_at(tc, 0n), sym("list")))) ||
      (!(al_eq(al_at(nc, 0n), sym("list")))) ||
      (al_at(tc, 1n) === null) ||
      (al_at(nc, 1n) === null) ||
      (tail(al_at(tc, 1n)) === null) ||
      (tail(al_at(nc, 1n)) === null) ||
      (!(xafListLen(al_at(tc, 1n)) === xafListLen(al_at(nc, 1n)))))) {
      return null;
    } else {
      const tpat = xafItemNode(head(al_at(tc, 1n)));
      const npat = xafItemNode(head(al_at(nc, 1n)));
      const trest = tail(al_at(tc, 1n));
      const nrest = tail(al_at(nc, 1n));
      const fctx = al_at(menv, 1n);
      const isAfter = (
        al_truthy(isRecv)
          ? (
            al_eq(al_at(tpat, 0n), sym("list")) &&
            (pairp(al_at(tpat, 1n)) && al_equal(xafSymLow(xafItemNode(head(al_at(tpat, 1n)))), ":after"))
          )
          : null
      );
      if (((!al_truthy(isAfter)) &&
        ((!(al_truthy(xafPatBindersModOkP(tpat, fctx)))) ||
          (!(al_truthy(xafPatBindersModOkP(npat, fctx))))))) {
        return null;
      } else {
        const mst1 = xafMatchTmpl(tpat, npat, menv, mst, null);
        if ((mst1 === null)) {
          return null;
        } else {
          const bmenv = (
            al_truthy(isAfter)
              ? menv
              : [
                xafBindPatVars(npat, al_at(menv, 0n)),
                fctx,
                al_at(menv, 2n),
                xafBindPatVars(tpat, al_at(menv, 3n))
              ]
          );
          const mst2 = xafMatchTmplItems(trest, nrest, bmenv, mst1);
          if ((mst2 === null)) {
            return null;
          } else {
            return xafMatchMatchCls(tail(tcls), tail(ncls), menv, mst2, isRecv);
          }
        }
      }
    }
  }
}

/** Sequentially unify corresponding items of a template list and candidate list. */
export function xafMatchTmplItems(titems: unknown, nitems: unknown, menv: unknown, mst: unknown): unknown {
  if (((titems === null) && (nitems === null))) {
    return mst;
  } else if (((titems === null) || (nitems === null))) {
    return null;
  } else {
    const mst1 = xafMatchTmpl(xafItemNode(head(titems)), xafItemNode(head(nitems)), menv, mst, null);
    if ((mst1 === null)) {
      return null;
    } else {
      return xafMatchTmplItems(tail(titems), tail(nitems), menv, mst1);
    }
  }
}

/** Match an atom template node against a candidate atom node, checking gensyms, shadowing, and literals. */
// local
function xafMatchTmplAtom(tnd: unknown, nd: unknown, menv: unknown, mst: unknown, isHead: unknown): unknown {
  const bound = al_at(menv, 0n);
  const fctx = al_at(menv, 1n);
  const gsScope = al_at(menv, 2n);
  const tloc = al_at(menv, 3n);
  const gsmap = al_at(mst, 1n);
  if (al_truthy(xafIsGsNodeP(tnd))) {
    const gs = al_at(tnd, 2n);
    if ((al_truthy(xafListMemStr(gsScope, gs)) &&
      al_truthy(xafIsSymNode(nd)) &&
      ((!al_truthy(isHead)) || (!(al_truthy(xafIsCoreSymP(al_at(nd, 2n)))))) &&
      al_equal(al_at(nd, 2n), (gsmap.get(gs) ?? null)))) {
      return mst;
    } else {
      return null;
    }
  } else if (al_truthy(xafHasTrailingHashNodeP(tnd))) {
    return null;
  } else if (al_truthy(xafIsSymNode(tnd))) {
    const sym_2 = al_at(tnd, 2n);
    if ((al_truthy(xafIsSymNode(nd)) &&
      al_equal(sym_2, al_at(nd, 2n)) &&
      (!(al_truthy(xafGsScopeCollidesSymP(sym_2, gsScope, gsmap)))) &&
      ((!al_truthy(isHead)) || ((bound.get(sym_2) ?? null) === null) || tloc.has(sym_2)) &&
      (tloc.has(sym_2) || (!(al_truthy(xafTmplSymModUnsafeP(sym_2, fctx))))))) {
      return mst;
    } else {
      return null;
    }
  } else {
    if (((!al_truthy(xafIsSymNode(nd))) && al_equal(al_at(tnd, 2n), al_at(nd, 2n)))) {
      return mst;
    } else {
      return null;
    }
  }
}

/** Match a list template node against a candidate list node, extending binder scopes on special forms. */
// local
function xafMatchTmplList(tnd: unknown, nd: unknown, menv: unknown, mst: unknown): unknown {
  const bound = al_at(menv, 0n);
  const fctx = al_at(menv, 1n);
  const tits = al_at(tnd, 1n);
  const nits = al_at(nd, 1n);
  if (((tits === null) && (nits === null))) {
    return mst;
  } else if (((tits === null) || (nits === null))) {
    return null;
  } else {
    const tlen = xafListLen(tits);
    if ((!(tlen === xafListLen(nits)))) {
      return null;
    } else {
      const thd = xafItemNode(head(tits));
      const nhd = xafItemNode(head(nits));
      const thn = xafSymLow(thd);
      if (al_equal(thn, "quote")) {
        if (((tlen === 2n) &&
          al_truthy(xafCoreUnshadowedP("quote", bound, fctx)) &&
          al_truthy(xafT2QuoteLiteralOkP(xafItemNode(head(tail(tits))))) &&
          al_truthy(xafNodeStructEq(tnd, nd)))) {
          return mst;
        } else {
          return null;
        }
      } else {
        const mst1 = xafMatchTmpl(thd, nhd, menv, mst, true);
        if ((mst1 === null)) {
          return null;
        } else if (((al_equal(thn, "let") ||
            al_equal(thn, "let*") ||
            (al_equal(thn, "par-let") &&
              (tlen >= 3n) &&
              al_eq(al_at(xafItemNode(head(tail(tits))), 0n), sym("list")) &&
              al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")) &&
              al_truthy(xafAllBndsValidP(al_at(xafItemNode(head(tail(tits))), 1n))) &&
              al_truthy(xafAllBndsValidP(al_at(xafItemNode(head(tail(nits))), 1n))))) &&
          (tlen >= 3n) &&
          al_eq(al_at(xafItemNode(head(tail(tits))), 0n), sym("list")) &&
          al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")) &&
          al_truthy(xafCoreUnshadowedP(thn, bound, fctx)))) {
          const [mst2, bmenv] = xafMatchLetBnds(al_at(xafItemNode(head(tail(tits))), 1n), al_at(xafItemNode(head(tail(nits))), 1n), menv, menv, mst1, al_equal(thn, "let*"), null, new Map());
          if ((mst2 === null)) {
            return null;
          } else {
            return xafMatchTmplItems(tail(tail(tits)), tail(tail(nits)), bmenv, mst2);
          }
        } else if ((al_equal(thn, "lambda") &&
          (tlen >= 3n) &&
          al_eq(al_at(xafItemNode(head(tail(tits))), 0n), sym("list")) &&
          al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")) &&
          al_truthy(xafCoreUnshadowedP("lambda", bound, fctx)))) {
          const [lhdrT, lbodyT] = xafSkipLambdaHeader(tail(tail(tits)));
          const [lhdrN, lbodyN] = xafSkipLambdaHeader(tail(tail(nits)));
          if ((!(al_truthy(xafNodeStructEqList(lhdrT, lhdrN))))) {
            return null;
          } else {
            const [mst2, bmenv] = xafMatchSymBinders(al_at(xafItemNode(head(tail(tits))), 1n), al_at(xafItemNode(head(tail(nits))), 1n), menv, menv, mst1, null, new Map(), true);
            if ((mst2 === null)) {
              return null;
            } else {
              return xafMatchTmplItems(lbodyT, lbodyN, bmenv, mst2);
            }
          }
        } else if (((al_equal(thn, "mv-let") || al_equal(thn, "bind")) &&
          (tlen >= 4n) &&
          al_eq(al_at(xafItemNode(head(tail(tits))), 0n), sym("list")) &&
          al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")) &&
          al_truthy(xafCoreUnshadowedP(thn, bound, fctx)))) {
          const mst2 = xafMatchTmpl(xafItemNode(nth(2n, tits)), xafItemNode(nth(2n, nits)), menv, mst1, null);
          if ((mst2 === null)) {
            return null;
          } else {
            const [mst3, bmenv] = xafMatchSymBinders(al_at(xafItemNode(head(tail(tits))), 1n), al_at(xafItemNode(head(tail(nits))), 1n), menv, menv, mst2, null, new Map(), null);
            if ((mst3 === null)) {
              return null;
            } else {
              return xafMatchTmplItems(tail(tail(tail(tits))), tail(tail(tail(nits))), bmenv, mst3);
            }
          }
        } else if ((al_equal(thn, "case") && (tlen >= 2n) && al_truthy(xafCoreUnshadowedP("case", bound, fctx)))) {
          const mst2 = xafMatchTmpl(xafItemNode(head(tail(tits))), xafItemNode(head(tail(nits))), menv, mst1, null);
          if ((mst2 === null)) {
            return null;
          } else {
            return xafMatchCaseCls(tail(tail(tits)), tail(tail(nits)), menv, mst2);
          }
        } else if ((al_equal(thn, "match") && (tlen >= 2n) && al_truthy(xafCoreUnshadowedP("match", bound, fctx)))) {
          const mst2 = xafMatchTmpl(xafItemNode(head(tail(tits))), xafItemNode(head(tail(nits))), menv, mst1, null);
          if ((mst2 === null)) {
            return null;
          } else {
            return xafMatchMatchCls(tail(tail(tits)), tail(tail(nits)), menv, mst2, null);
          }
        } else if ((al_equal(thn, "recv-match") && al_truthy(xafCoreUnshadowedP("recv-match", bound, fctx)))) {
          return xafMatchMatchCls(tail(tits), tail(nits), menv, mst1, true);
        } else {
          return xafMatchTmplItems(tail(tits), tail(nits), menv, mst1);
        }
      }
    }
  }
}

/** Anti-unify a Tier 2 macro template against a candidate CST node with capture, purity, and shadowing guards. */
export function xafMatchTmpl(tnd: unknown, nd: unknown, menv: unknown, mst: unknown, isHead: unknown): unknown {
  const unq = xafUnqInner(tnd);
  const bound = al_at(menv, 0n);
  const fctx = al_at(menv, 1n);
  const gsScope = al_at(menv, 2n);
  if ((!(unq === null))) {
    const p = al_at(unq, 2n);
    const pmap = al_at(mst, 0n);
    const gsmap = al_at(mst, 1n);
    const revgs = al_at(mst, 2n);
    if ((al_truthy(xafGsScopeCapturedByArgP(nd, gsScope, gsmap)) ||
      ((!(gsScope === null)) && al_truthy(xafHasUserMacCallP(nd, bound))))) {
      return null;
    } else if (pmap.has(p)) {
      const prev = (pmap.get(p) ?? null);
      if ((al_truthy(xafNodeStructEq(head(prev), nd)) &&
        al_truthy(xafExprPureP(head(prev), tail(prev), fctx)) &&
        al_truthy(xafExprPureP(nd, bound, fctx)))) {
        return mst;
      } else {
        return null;
      }
    } else {
      return [mapPut(pmap, p, cons(nd, bound)), gsmap, revgs];
    }
  } else {
    const tk = al_at(tnd, 0n);
    const nk = al_at(nd, 0n);
    if ((!(al_eq(tk, nk)))) {
      return null;
    } else if (al_eq(tk, sym("atom"))) {
      return xafMatchTmplAtom(tnd, nd, menv, mst, isHead);
    } else if (al_eq(tk, sym("quote"))) {
      if ((al_equal(al_at(tnd, 1n), "'") &&
        al_truthy(xafT2QuoteLiteralOkP(xafItemNode(al_at(tnd, 2n)))) &&
        al_truthy(xafNodeStructEq(tnd, nd)))) {
        return mst;
      } else {
        return null;
      }
    } else if (al_eq(tk, sym("list"))) {
      return xafMatchTmplList(tnd, nd, menv, mst);
    } else {
      return null;
    }
  }
}

/** Instantiate every item of a template list for round-trip certification. */
export function xafInstTmplItems(titems: unknown, pmap: unknown, gsmap: unknown, acc: unknown): unknown {
  if ((titems === null)) {
    return reverse(acc);
  } else {
    const nd2 = xafInstTmpl(xafItemNode(head(titems)), pmap, gsmap);
    return xafInstTmplItems(tail(titems), pmap, gsmap, cons(xafMkItem(null, nd2, ""), acc));
  }
}

/** Re-expand a matched Tier 2 template with its captured arguments and gensyms to certify structural equality. */
export function xafInstTmpl(tnd: unknown, pmap: unknown, gsmap: unknown): unknown {
  const unq = xafUnqInner(tnd);
  if ((!(unq === null))) {
    return head((pmap.get(al_at(unq, 2n)) ?? null));
  } else {
    const k = al_at(tnd, 0n);
    if (al_eq(k, sym("atom"))) {
      if (al_truthy(xafIsGsNodeP(tnd))) {
        const mapped = (gsmap.get(al_at(tnd, 2n)) ?? null);
        return [sym("atom"), mapped, mapped, -1n, -1n, -1n, true];
      } else {
        return tnd;
      }
    } else if (al_eq(k, sym("quote"))) {
      return tnd;
    } else if (al_eq(k, sym("list"))) {
      if (al_equal(xafListHeadLow(tnd), "quote")) {
        return tnd;
      } else {
        return xafMkListNode(xafInstTmplItems(al_at(tnd, 1n), pmap, gsmap, null), null);
      }
    } else {
      return tnd;
    }
  }
}

/** Assemble the ordered macro call argument items from a matched parameter map. */
export function xafBuildT2Args(params: unknown, pmap: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return [true, reverse(acc)];
  } else {
    const p = head(params);
    if ((!pmap.has(p))) {
      return [null, null];
    } else {
      return xafBuildT2Args(tail(params), pmap, cons(xafMkItem(null, head((pmap.get(p) ?? null)), ""), acc));
    }
  }
}

/** Core Tier 2 macro-folding matcher that checks shadowing, opaque imports, hygiene, AST shrinkage, comment preservation, and round-trip structural equality. */
export function xafTryOneT2Core(spec: unknown, nd: unknown, bound: unknown, fctx: unknown, skipTmplInt: unknown, fileHasInt: unknown, siteHasCmts: unknown, knownSz: unknown): unknown {
  const mRaw = al_at(spec, 0n);
  const mLow = al_at(spec, 1n);
  const params = al_at(spec, 2n);
  const tmpl = al_at(spec, 3n);
  if (((!((bound.get(mLow) ?? null) === null)) ||
    al_truthy(xafTimShadowedP(mLow, bound)) ||
    al_truthy(al_at(fctx, 7n)) ||
    al_truthy(xafT1UsesNameP(al_at(fctx, 0n), mLow)) ||
    (al_at(fctx, 5n)).has(mLow))) {
    return [null, null, 0n];
  } else {
    const em = new Map();
    const menv0 = [bound, fctx, null, em];
    const mst0 = [em, em, em];
    const mst = xafMatchTmpl(tmpl, nd, menv0, mst0, null);
    if (((mst === null) ||
      al_truthy(xafHasUserMacCallP(tmpl, bound)) ||
      ((!al_truthy(skipTmplInt)) && al_truthy(xafHasInternalSymLoop([tmpl]))))) {
      return [null, null, 0n];
    } else {
      const pmap = al_at(mst, 0n);
      const gsmap = al_at(mst, 1n);
      const [oka, argIts] = xafBuildT2Args(params, pmap, null);
      if (((oka === null) || (al_truthy(fileHasInt) && al_truthy(xafItemsHaveInternalSymP(argIts))))) {
        return [null, null, 0n];
      } else {
        const oldCnt = ((knownSz > 0n) ? knownSz : xafAstNodeCount(nd));
        const newCnt = al_wrap((2n + xafAstNodeCountItems(argIts, 0n)));
        if ((!(newCnt < oldCnt))) {
          return [null, null, 0n];
        } else {
          const callNd = xafMkListNode(cons(xafMkSymItem(mRaw), argIts), al_at(nd, 2n));
          if ((al_truthy(siteHasCmts) &&
            al_truthy(xafCstHasCmtsP(nd)) &&
            (!(al_equal(xafCstNodeCmts(nd), xafCstNodeCmts(callNd)))))) {
            return [null, null, 0n];
          } else {
            const inst = xafInstTmpl(tmpl, pmap, gsmap);
            if (al_truthy(xafNodeStructEq(inst, nd))) {
              return [true, callNd, newCnt];
            } else {
              return [null, null, 0n];
            }
          }
        }
      }
    }
  }
}

/** Attempt to fold a CST node with one Tier 2 macro spec and verify round-trip equality, shrinkage, and comments. */
export function xafTryOneT2(spec: unknown, nd: unknown, bound: unknown, fctx: unknown): unknown {
  return xafTryOneT2Core(spec, nd, bound, fctx, null, true, true, 0n);
}

/** Try all candidate Tier 2 macros against a node and pick the smallest valid fold. */
export function xafTryFoldT2Loop(specs: unknown, nd: unknown, bound: unknown, fctx: unknown, discoveryP: unknown, bestNd: unknown, bestCnt: unknown): unknown {
  if ((specs === null)) {
    if ((bestNd === null)) {
      return [null, nd];
    } else {
      return [true, bestNd];
    }
  } else {
    const spec = head(specs);
    if ((al_truthy(discoveryP) && al_truthy(xafDiscCapturesBoundP(al_at(spec, 4n), bound)))) {
      return xafTryFoldT2Loop(tail(specs), nd, bound, fctx, discoveryP, bestNd, bestCnt);
    } else {
      const [ok, cand, cnt] = xafTryOneT2(spec, nd, bound, fctx);
      if ((al_truthy(ok) && ((bestNd === null) || (cnt < bestCnt)))) {
        return xafTryFoldT2Loop(tail(specs), nd, bound, fctx, discoveryP, cand, cnt);
      } else {
        return xafTryFoldT2Loop(tail(specs), nd, bound, fctx, discoveryP, bestNd, bestCnt);
      }
    }
  }
}

/** Entry point attempting Tier 2 macro folding on a list node when a fold context is active. */
export function xafTryFoldT2(nd: unknown, bound: unknown, discoveryP: unknown): unknown {
  const fctx = (bound.get("__xaf_fold_ctx__") ?? null);
  if (((fctx === null) || (!(al_eq(al_at(nd, 0n), sym("list")))) || (al_at(fctx, 1n) === null))) {
    return [null, nd];
  } else {
    return xafTryFoldT2Loop(al_at(fctx, 1n), nd, bound, fctx, discoveryP, null, 0n);
  }
}

/** Finalize a transformed list node and optionally run Tier 2 macro folding when enabled. */
export function xafFinishListNode(chg: unknown, items: unknown, trail: unknown, orig: unknown, bound: unknown, flags: unknown): unknown {
  const cur = (al_truthy(chg) ? xafMkListNode(items, trail) : orig);
  if ((al_truthy(al_at(flags, 4n)) && (!(al_truthy(al_at(flags, 5n)))))) {
    const [fchg, fnd] = xafTryFoldT2(cur, bound, null);
    if (al_truthy(fchg)) {
      return [true, fnd];
    } else {
      return [chg, cur];
    }
  } else {
    return [chg, cur];
  }
}

/**
 * ->> steps: a symbol-headed step is never macro-expanded by the expander, so only
 * transform its arguments, never the step node itself (no fold of the step head).
 */
export function xafXformThreadSteps(items: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((items === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const it = head(items);
    const snd = xafItemNode(it);
    if ((al_eq(al_at(snd, 0n), sym("list")) &&
      pairp(al_at(snd, 1n)) &&
      al_truthy(xafIsSymNode(xafItemNode(head(al_at(snd, 1n))))))) {
      const [chg, args2] = xafXformItems(tail(al_at(snd, 1n)), bound, flags);
      const it2 = (
        al_truthy(chg)
          ? xafItemWithNode(it, xafMkListNode(cons(head(al_at(snd, 1n)), args2), al_at(snd, 2n)))
          : it
      );
      return xafXformThreadSteps(tail(items), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      const [chg, nd2] = xafXformNode(snd, bound, flags);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
      return xafXformThreadSteps(tail(items), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    }
  }
}

/** Transform siblings bottom-up, then reverse the rebuilt list after the first edit. */
// local
function xafXformItemsChanged(items: readonly (readonly unknown[])[], bound: ReadonlyMap<unknown, unknown>, flags: readonly unknown[], acc: readonly (readonly unknown[])[]): unknown {
  if ((items === null)) {
    return [true, reverse(acc)];
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    if (al_eq(al_at(nd, 0n), sym("list"))) {
      const [chg, nd2] = xafXformNode(nd, bound, flags);
      return xafXformItemsChanged(tail(items), bound, flags, cons((al_truthy(chg) ? xafItemWithNode(it, nd2) : it), acc));
    } else {
      return xafXformItemsChanged(tail(items), bound, flags, cons(it, acc));
    }
  }
}

/** Copy only the prefix that precedes an actual rewrite. */
// local
function xafXformItemsPrefix(items: readonly (readonly unknown[])[], n: bigint, acc: readonly (readonly unknown[])[]): readonly (readonly unknown[])[] {
  if ((n === 0n)) {
    return acc;
  } else {
    return xafXformItemsPrefix(tail(items), al_wrap((n - 1n)), cons(head(items), acc));
  }
}

/** Scan unchanged siblings without allocating; only list nodes are transformable. */
// local
function xafXformItemsLoop(items: readonly (readonly unknown[])[], bound: ReadonlyMap<unknown, unknown>, flags: readonly unknown[], orig: readonly (readonly unknown[])[], n: bigint): unknown {
  if ((items === null)) {
    return [null, orig];
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    if (al_eq(al_at(nd, 0n), sym("list"))) {
      const [chg, nd2] = (
  al_truthy(al_at(flags, 4n))
    ? xafXformNode(nd, bound, flags)
    : xafXformNodeInner(nd, bound, flags)
);
      if (al_truthy(chg)) {
        return xafXformItemsChanged(tail(items), bound, flags, cons(xafItemWithNode(it, nd2), xafXformItemsPrefix(orig, n, null)));
      } else {
        return xafXformItemsLoop(tail(items), bound, flags, orig, al_wrap((n + 1n)));
      }
    } else {
      return xafXformItemsLoop(tail(items), bound, flags, orig, al_wrap((n + 1n)));
    }
  }
}

/** Transform siblings under one lexical scope, sharing the input list when no node changed. */
// local
function xafXformItems(items: readonly (readonly unknown[])[], bound: ReadonlyMap<unknown, unknown>, flags: readonly unknown[]): unknown {
  return xafXformItemsLoop(items, bound, flags, items, 0n);
}

/** Recognize function definition heads (`def`, `defun`, `def-`, `defun-local`). */
export function xafDefunHeadP(name: unknown): unknown {
  return (
    al_equal(name, "def") ||
    (al_equal(name, "defun") || (al_equal(name, "def-") || al_equal(name, "defun-local")))
  );
}

/** Mark single-line predicate list items that exceed the column budget as synthetic so the emitter wraps them. */
// local
function xafMarkOverColItems(items: unknown, src: unknown, limit: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    const it2 = (
      (al_eq(al_at(nd, 0n), sym("list")) &&
        pairp(al_at(nd, 1n)) &&
        pairp(tail(al_at(nd, 1n))) &&
        al_truthy(xafNodeOverColP(nd, src, limit)))
        ? xafItemWithNode(it, xafMkListNode(al_at(nd, 1n), al_at(nd, 2n)))
        : it
    );
    return xafMarkOverColItems(tail(items), src, limit, cons(it2, acc));
  }
}

/** Transform predicate expressions inside a refinement type `(Base b p1 p2 ...)` using ordinary expression rules. */
// local
function xafXformRefinementType(nd: unknown, items: unknown, bound: unknown, flags: unknown, src: unknown): unknown {
  const baseIt = head(items);
  const bIt = head(tail(items));
  const preds = tail(tail(items));
  const bnm = al_at(xafItemNode(bIt), 2n);
  const pbound = mapPut(bound, bnm, true);
  const pflags = [al_at(flags, 0n), al_at(flags, 1n), al_at(flags, 2n), al_at(flags, 3n), null, null];
  const [pchg, preds2] = xafXformItems(preds, pbound, pflags);
  const over = ((!al_truthy(pchg)) ? xafNodeOverColP(nd, src, 88n) : null);
  if ((al_truthy(pchg) || al_truthy(over))) {
    const preds3 = (al_truthy(over) ? xafMarkOverColItems(preds2, src, 88n, null) : preds2);
    return [true, xafMkListNode(cons(baseIt, cons(bIt, preds3)), al_at(nd, 2n))];
  } else {
    return [null, nd];
  }
}

/** Transform a list of sibling type-expression items, preserving unchanged items verbatim. */
// local
function xafXformTypeItems(items: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((items === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    if (al_eq(al_at(nd, 0n), sym("list"))) {
      const [chg, nd2] = xafXformTypeNode(nd, bound, flags);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
      return xafXformTypeItems(tail(items), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xafXformTypeItems(tail(items), bound, flags, cons(it, acc), anyChg);
    }
  }
}

/** Transform parameter and return types inside a `(fn (A ...) R [eff])` function type. */
// local
function xafXformFnType(nd: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  const pIt = head(tail(items));
  const pNd = xafItemNode(pIt);
  const rest = tail(tail(items));
  const [pchg, pIt2] = (
  al_eq(al_at(pNd, 0n), sym("list"))
    ? (() => {
      const [c, ps2] = xafXformTypeItems(al_at(pNd, 1n), bound, flags, null, null);
      if (al_truthy(c)) {
        return [true, xafItemWithNode(pIt, xafMkListNode(ps2, al_at(pNd, 2n)))];
      } else {
        return [null, pIt];
      }
    })()
    : [null, pIt]
);
  const [rchg, rest2] = (
  pairp(rest)
    ? (() => {
      const [c, r2] = xafXformTypeNode(xafItemNode(head(rest)), bound, flags);
      if (al_truthy(c)) {
        return [true, cons(xafItemWithNode(head(rest), r2), tail(rest))];
      } else {
        return [null, rest];
      }
    })()
    : [null, rest]
);
  return xafRetListIf(
    (al_truthy(pchg) ? pchg : rchg),
    cons(head(items), cons(pIt2, rest2)),
    al_at(nd, 2n),
    nd
  );
}

/** Transform a type expression: format refinement predicates and wrap over-wide singleton unions at 88 cols. */
// local
function xafXformTypeNode(nd: unknown, bound: unknown, flags: unknown): unknown {
  if ((al_truthy(al_at(flags, 5n)) || (!(al_eq(al_at(nd, 0n), sym("list")))))) {
    return [null, nd];
  } else {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return [null, nd];
    } else {
      const tmap = (bound.get("__xaf_types__") ?? null);
      const src = (bound.get("__xaf_src__") ?? null);
      const hdIt = head(items);
      const hn = xafSymLow(xafItemNode(hdIt));
      if (al_truthy(xafIsRefinementTypeP(nd, tmap))) {
        return xafXformRefinementType(nd, items, bound, flags, src);
      } else if ((al_equal(hn, "or") && pairp(tail(items)))) {
        const [chg, args2] = xafXformTypeItems(tail(items), bound, flags, null, null);
        const newArgs = (al_truthy(chg) ? args2 : tail(items));
        const hasSing = xafItemsHaveSingletonTypeP(newArgs);
        const wrapP = (
          (!al_truthy(chg))
            ? (pairp(tail(tail(items))) ? (al_truthy(hasSing) ? xafNodeOverColP(nd, src, 88n) : null) : null)
            : null
        );
        if ((al_truthy(chg) || al_truthy(wrapP))) {
          return [true, (
            al_truthy(hasSing)
              ? xafMkTypeOrNode(cons(hdIt, newArgs), al_at(nd, 2n))
              : xafMkListNode(cons(hdIt, newArgs), al_at(nd, 2n))
          )];
        } else {
          return [null, nd];
        }
      } else if (al_truthy(xafT15RecordHeadP(hn))) {
        return xafT15XformRecordType(nd, items, bound, flags, src);
      } else if (((!(hn === null)) && al_truthy(xafT21VecnHeadP(hn)))) {
        return xafT21XformVecnType(nd, items, bound, flags, src);
      } else if (((al_equal(hn, "fn") || al_equal(hn, "function")) && pairp(tail(items)))) {
        return xafXformFnType(nd, items, bound, flags);
      } else if (al_equal(hn, "quote")) {
        return [null, nd];
      } else {
        const [chg, args2] = xafXformTypeItems(tail(items), bound, flags, null, null);
        return xafRetListIf(chg, cons(hdIt, args2), al_at(nd, 2n), nd);
      }
    }
  }
}

/** Transform the RHS type of a top-level or module `(type Name RHS)` alias declaration. */
export function xafXformTypeDeclNode(nd: unknown, bound: unknown, flags: unknown): unknown {
  if ((al_truthy(al_at(flags, 5n)) ||
    (!(al_eq(al_at(nd, 0n), sym("list")))) ||
    (!(xafListLen(al_at(nd, 1n)) === 3n)))) {
    return [null, nd];
  } else {
    const items = al_at(nd, 1n);
    const hdrNd = xafItemNode(head(tail(items)));
    const rhsIt = nth(2n, items);
    const b1 = (
      (al_eq(al_at(hdrNd, 0n), sym("list")) &&
        pairp(al_at(hdrNd, 1n)) &&
        pairp(tail(al_at(hdrNd, 1n))))
        ? mapPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(tail(al_at(hdrNd, 1n)), al_map_get_or(bound, "__xaf_fn_tparams__", new Map())))
        : bound
    );
    const [chg, rhs2] = xafXformTypeNode(xafItemNode(rhsIt), b1, flags);
    return xafRetListIf(chg, [head(items), head(tail(items)), xafItemWithNode(rhsIt, rhs2)], al_at(nd, 2n), nd);
  }
}

/** Transform the type annotation inside a single `(var Type)` binder item when present. */
// local
function xafXformTypedBinderItem(it: unknown, bound: unknown, flags: unknown): unknown {
  const nd = xafItemNode(it);
  if ((al_eq(al_at(nd, 0n), sym("list")) &&
    al_truthy((() => {
      const xs = al_at(nd, 1n);
      return (
        pairp(xs)
          ? (
            pairp(tail(xs))
              ? ((tail(tail(xs)) === null) ? xafIsSymNode(xafItemNode(head(xs))) : null)
              : null
          )
          : null
      );
    })()))) {
    const xs = al_at(nd, 1n);
    const tyIt = head(tail(xs));
    const [chg, ty2] = xafXformTypeNode(xafItemNode(tyIt), bound, flags);
    if (al_truthy(chg)) {
      return [true, xafItemWithNode(it, xafMkListNode([head(xs), xafItemWithNode(tyIt, ty2)], al_at(nd, 2n)))];
    } else {
      return [null, it];
    }
  } else {
    return [null, it];
  }
}

/** Transform type annotations across a list of parameter or `bind` binder items. */
// local
function xafXformTypedBindersLoop(items: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((items === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const [chg, it2] = xafXformTypedBinderItem(head(items), bound, flags);
    return xafXformTypedBindersLoop(tail(items), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Transform type annotations inside a parenthesized parameter or `bind` binder list node. */
// local
function xafXformTypedBindersNode(nd: unknown, bound: unknown, flags: unknown): unknown {
  if ((!(al_eq(al_at(nd, 0n), sym("list"))))) {
    return [null, nd];
  } else {
    const [chg, xs2] = xafXformTypedBindersLoop(al_at(nd, 1n), bound, flags, null, null);
    return xafRetListIf(chg, xs2, al_at(nd, 2n), nd);
  }
}

/** Detect whether a return-type CST node contains a singleton union or refinement under the active scope `tmap`. */
// local
function xafTypeHasWrapP(nd: unknown, tmap: unknown): unknown {
  if ((!(al_eq(al_at(nd, 0n), sym("list"))))) {
    return null;
  } else {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return null;
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if ((al_equal(hn, "or") && pairp(tail(items)) && al_truthy(xafItemsHaveSingletonTypeP(tail(items))))) {
        return true;
      } else if (al_truthy(xafIsRefinementTypeP(nd, tmap))) {
        return true;
      } else if (al_truthy(xafT15RecordHeadP(hn))) {
        return true;
      } else if (((!(hn === null)) && al_truthy(xafT21VecnHeadP(hn)))) {
        return (
          al_truthy(xafT21PolyVecHeadP(hn))
            ? (pairp(tail(items)) ? xafTypeHasWrapP(xafItemNode(head(tail(items))), tmap) : null)
            : null
        );
      } else {
        return xafAnyP(
          tail(items),
          ((it) => {
            return xafTypeHasWrapP(xafItemNode(it), tmap);
          })
        );
      }
    }
  }
}

/** Tag the `->` atom of a rebuilt `def`/`lambda` return header when its return type follows the 88-col budget. */
// local
function xafTagT12RetHdr(hdr: unknown, tmap: unknown): unknown {
  if ((pairp(hdr) &&
    pairp(tail(hdr)) &&
    al_equal(xafSymLow(xafItemNode(head(hdr))), "->") &&
    al_truthy(xafTypeHasWrapP(xafItemNode(head(tail(hdr))), tmap)))) {
    const aIt = head(hdr);
    const aNd = xafItemNode(aIt);
    const tagged = [
      sym("atom"),
      al_at(aNd, 1n),
      al_at(aNd, 2n),
      al_at(aNd, 3n),
      al_at(aNd, 4n),
      al_at(aNd, 5n),
      al_at(aNd, 6n),
      sym("t12-ret")
    ];
    return cons(xafItemWithNode(aIt, tagged), tail(hdr));
  } else {
    return hdr;
  }
}

/** Test whether a declaration head (`struct`/`defstruct`/`data`) is shadowed by a local binder or top-level def. */
// local
function xafDeclShadowedP(hn: string, bound: ReadonlyMap<unknown, unknown>): boolean {
  return (
    (!((bound.get(hn) ?? null) === null))
      ? true
      : (() => {
        const ls = (bound.get("__xaf_ldef_set__") ?? null);
        return (al_bool((!(ls === null))) && al_bool(ls.has(hn)));
      })()
  );
}

/** Transform the return type inside an optional `(-> RetType [!caps])` header list. */
// local
function xafXformRetHdr(hdr: unknown, bound: unknown, flags: unknown): unknown {
  if ((pairp(hdr) && pairp(tail(hdr)) && al_equal(xafSymLow(xafItemNode(head(hdr))), "->"))) {
    const rIt = head(tail(hdr));
    const [chg, r2] = xafXformTypeNode(xafItemNode(rIt), bound, flags);
    if (al_truthy(chg)) {
      return [true, cons(head(hdr), cons(xafItemWithNode(rIt, r2), tail(tail(hdr))))];
    } else {
      return [null, hdr];
    }
  } else {
    return [null, hdr];
  }
}

/** Transform field type annotations inside a `struct` or `data` variant field list. */
// local
function xafXformStructFields(fields: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((fields === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const [chg, it2] = xafXformTypedBinderItem(head(fields), bound, flags);
    return xafXformStructFields(tail(fields), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Transform field type annotations inside a `struct`/`defstruct` declaration without touching field names. */
// local
function xafXformStructForm(nd: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  if (((tail(items) === null) || (tail(tail(items)) === null))) {
    return [null, nd];
  } else {
    const hdrNd = xafItemNode(head(tail(items)));
    const fields = tail(tail(items));
    const b1 = (
      (al_eq(al_at(hdrNd, 0n), sym("list")) &&
        pairp(al_at(hdrNd, 1n)) &&
        pairp(tail(al_at(hdrNd, 1n))))
        ? mapPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(tail(al_at(hdrNd, 1n)), al_map_get_or(bound, "__xaf_fn_tparams__", new Map())))
        : bound
    );
    if (((tail(fields) === null) &&
      al_truthy((() => {
        const f0 = xafItemNode(head(fields));
        return (
          al_eq(al_at(f0, 0n), sym("list")) &&
          (pairp(al_at(f0, 1n)) && al_eq(al_at(xafItemNode(head(al_at(f0, 1n))), 0n), sym("list")))
        );
      })()))) {
      const f0It = head(fields);
      const f0Nd = xafItemNode(head(fields));
      const [chg, fs2] = xafXformStructFields(al_at(f0Nd, 1n), b1, flags, null, null);
      return xafRetListIf(
        chg,
        [head(items), head(tail(items)), xafItemWithNode(f0It, xafMkListNode(fs2, al_at(f0Nd, 2n)))],
        al_at(nd, 2n),
        nd
      );
    } else {
      const [chg, fs2] = xafXformStructFields(fields, b1, flags, null, null);
      return xafRetListIf(chg, cons(head(items), cons(head(tail(items)), fs2)), al_at(nd, 2n), nd);
    }
  }
}

/** Transform payload field types across all variants of a `data` declaration. */
// local
function xafXformDataVariants(vars: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((vars === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const it = head(vars);
    const vnd = xafItemNode(it);
    if ((al_eq(al_at(vnd, 0n), sym("list")) && pairp(al_at(vnd, 1n)) && pairp(tail(al_at(vnd, 1n))))) {
      const xs = al_at(vnd, 1n);
      const [chg, fs2] = xafXformStructFields(tail(xs), bound, flags, null, null);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, xafMkListNode(cons(head(xs), fs2), al_at(vnd, 2n))) : it);
      return xafXformDataVariants(tail(vars), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xafXformDataVariants(tail(vars), bound, flags, cons(it, acc), anyChg);
    }
  }
}

/** Transform variant field type annotations inside a `data` ADT declaration. */
// local
function xafXformDataForm(nd: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  if (((tail(items) === null) || (tail(tail(items)) === null))) {
    return [null, nd];
  } else {
    const hdrNd = xafItemNode(head(tail(items)));
    const b1 = (
      (al_eq(al_at(hdrNd, 0n), sym("list")) &&
        pairp(al_at(hdrNd, 1n)) &&
        pairp(tail(al_at(hdrNd, 1n))))
        ? mapPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(tail(al_at(hdrNd, 1n)), al_map_get_or(bound, "__xaf_fn_tparams__", new Map())))
        : bound
    );
    const [chg, vs2] = xafXformDataVariants(tail(tail(items)), b1, flags, null, null);
    return xafRetListIf(chg, cons(head(items), cons(head(tail(items)), vs2)), al_at(nd, 2n), nd);
  }
}

/** Transform top-level or direct `(module ...)` declaration items, formatting `(type ...)` RHS refinements and unions. */
export function xafXformDeclItems(items: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((items === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    if (al_truthy(xafNodeDepthGtP(nd, 2048n))) {
      return xafXformDeclItems(tail(items), bound, flags, cons(it, acc), anyChg);
    } else if (al_equal(xafListHeadLow(nd), "type")) {
      const [chg, nd2] = xafXformTypeDeclNode(nd, bound, flags);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
      return xafXformDeclItems(tail(items), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      const [chg, nd2] = xafXformNode(nd, bound, flags);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
      return xafXformDeclItems(tail(items), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    }
  }
}

/** Transform top-level or module items in source order, updating the fold context at each `import`. */
export function xafXformScopeItems(items: unknown, bound: unknown, flags: unknown, mmods: unknown, mexports: unknown, aconf: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((items === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    const name = xafListHeadLow(nd);
    if (al_equal(name, "import")) {
      const fctx2 = xafApplyImportToFctx(nd, (bound.get("__xaf_fold_ctx__") ?? null), mmods, mexports, aconf);
      const b2 = mapPut(bound, "__xaf_fold_ctx__", fctx2);
      return xafXformScopeItems(tail(items), b2, flags, mmods, mexports, aconf, cons(it, acc), anyChg);
    } else if (al_truthy(xafNodeDepthGtP(nd, 2048n))) {
      return xafXformScopeItems(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), anyChg);
    } else if (al_equal(name, "type")) {
      if (al_truthy(al_at(flags, 5n))) {
        return xafXformScopeItems(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), anyChg);
      } else {
        const [chg, nd2] = xafXformTypeDeclNode(nd, bound, flags);
        const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
        return xafXformScopeItems(tail(items), bound, flags, mmods, mexports, aconf, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
      }
    } else if ((al_truthy(al_at(flags, 5n)) && (!al_truthy(xafDefunHeadP(name))))) {
      return xafXformScopeItems(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), anyChg);
    } else {
      const [chg, nd2] = xafXformNode(nd, bound, flags);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
      return xafXformScopeItems(tail(items), bound, flags, mmods, mexports, aconf, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    }
  }
}

/** Transform typed LHS annotations and RHS expressions of `let`/`let*`/`par-let` bindings under lexical scope. */
export function xafXformLetBnds(bitems: unknown, evalBound: unknown, curBound: unknown, seqP: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((bitems === null)) {
    return [anyChg, reverse(acc), curBound];
  } else {
    const bi = head(bitems);
    const bnd = xafItemNode(bi);
    if ((al_eq(al_at(bnd, 0n), sym("list")) &&
      al_truthy((() => {
        const bs = al_at(bnd, 1n);
        return (pairp(bs) && (pairp(tail(bs)) && al_bool((tail(tail(bs)) === null))));
      })()))) {
      const bs = al_at(bnd, 1n);
      const lhsIt = head(bs);
      const rhsIt = head(tail(bs));
      const lhsNd = xafItemNode(lhsIt);
      const rhsNd = xafItemNode(rhsIt);
      const nm = (al_truthy(xafIsSymNode(lhsNd)) ? al_at(lhsNd, 2n) : ((al_eq(al_at(lhsNd, 0n), sym("list")) &&
        pairp(al_at(lhsNd, 1n)) &&
        al_truthy(xafIsSymNode(xafItemNode(head(al_at(lhsNd, 1n)))))) ? al_at(xafItemNode(head(al_at(lhsNd, 1n))), 2n) : null));
      const tag = (
        (al_eq(al_at(lhsNd, 0n), sym("list")) && al_truthy(xafLhsIsUniqP(lhsNd, curBound)))
          ? sym("uniq")
          : true
      );
      const eb = (al_truthy(seqP) ? curBound : evalBound);
      const nb = ((nm === null) ? curBound : mapPut(curBound, nm, tag));
      const [lchg, lhsIt2] = xafXformTypedBinderItem(lhsIt, eb, flags);
      const [rchg, rhs2] = (al_eq(al_at(rhsNd, 0n), sym("list")) ? xafXformNode(rhsNd, eb, flags) : [null, rhsNd]);
      const chg = (al_truthy(lchg) ? lchg : rchg);
      const bi2 = (
        al_truthy(chg)
          ? xafItemWithNode(
            bi,
            xafMkListNode([lhsIt2, (al_truthy(rchg) ? xafItemWithNode(rhsIt, rhs2) : rhsIt)], al_at(bnd, 2n))
          )
          : bi
      );
      return xafXformLetBnds(tail(bitems), evalBound, nb, seqP, flags, cons(bi2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xafXformLetBnds(tail(bitems), evalBound, curBound, seqP, flags, cons(bi, acc), anyChg);
    }
  }
}

/** Transform clause expressions, skipping the literal key in `case` but visiting the test in `cond`. */
// local
function xafXformClauses(keepKey: boolean, cls: readonly (readonly unknown[])[], bound: ReadonlyMap<unknown, unknown>, flags: readonly unknown[], acc: readonly (readonly unknown[])[], anyChg: boolean): unknown {
  if ((cls === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const ci = head(cls);
    const cnd = xafItemNode(ci);
    if ((al_eq(al_at(cnd, 0n), sym("list")) && ((!al_truthy(keepKey)) || pairp(al_at(cnd, 1n))))) {
      const items = al_at(cnd, 1n);
      const [chg, body] = xafXformItems((al_truthy(keepKey) ? tail(items) : items), bound, flags);
      const ci2 = (
        al_truthy(chg)
          ? xafItemWithNode(
            ci,
            xafMkListNode((al_truthy(keepKey) ? cons(head(items), body) : body), al_at(cnd, 2n))
          )
          : ci
      );
      return xafXformClauses(keepKey, tail(cls), bound, flags, cons(ci2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xafXformClauses(keepKey, tail(cls), bound, flags, cons(ci, acc), anyChg);
    }
  }
}

/** Mark rewrite targets found in a pattern as shadowed in its clause. */
// local
function xafBindPatSpecialsLoop(patNd: unknown, bound: ReadonlyMap<unknown, unknown>, names: XafStrlist): ReadonlyMap<unknown, unknown> {
  if ((names === null)) {
    return bound;
  } else {
    const name = head(names);
    return xafBindPatSpecialsLoop(patNd, (al_truthy(xafMentionsSym(patNd, name)) ? mapPut(bound, name, true) : bound), tail(names));
  }
}

/** Keep formatter-introduced special forms from capturing pattern variables (including record puns). */
export function xafBindPatSpecials(patNd: unknown, bound: unknown): unknown {
  return xafT18BindPatPunSpecials(
    patNd,
    xafBindPatSpecialsLoop(patNd, bound, ["t", "cond", "and", "or", "->>", "let*"])
  );
}

/** Transform `match`/`recv-match` clause patterns (record/type/defaults), guards, and bodies with pattern variables bound. */
export function xafXformMatchCls(cls: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((cls === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const ci = head(cls);
    const cnd = xafItemNode(ci);
    if ((al_eq(al_at(cnd, 0n), sym("list")) && pairp(al_at(cnd, 1n)) && pairp(tail(al_at(cnd, 1n))))) {
      const patIt = head(al_at(cnd, 1n));
      const patNd = xafItemNode(patIt);
      const b1 = xafBindPatSpecials(patNd, bound);
      const b2 = (al_truthy(al_at(flags, 4n)) ? xafBindPatVars(patNd, b1) : b1);
      const rest = tail(al_at(cnd, 1n));
      const [pchg, patNd2] = xafT18XformPat(patNd, bound, flags);
      const patIt2 = (al_truthy(pchg) ? xafItemWithNode(patIt, patNd2) : patIt);
      if ((al_equal(xafSymLow(xafItemNode(head(rest))), ":when") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest))))) {
        const [chg1, g2] = xafXformNode(xafItemNode(head(tail(rest))), b2, flags);
        const [chg2, bd2] = xafXformItems(tail(tail(rest)), b2, flags);
        const chg = (al_truthy(pchg) ? pchg : (al_truthy(chg1) ? chg1 : chg2));
        const ci2 = (
          al_truthy(chg)
            ? xafItemWithNode(
              ci,
              xafMkListNode(
                cons(patIt2, cons(head(rest), cons(xafItemWithNode(head(tail(rest)), g2), bd2))),
                al_at(cnd, 2n)
              )
            )
            : ci
        );
        return xafXformMatchCls(tail(cls), bound, flags, cons(ci2, acc), (al_truthy(anyChg) ? anyChg : chg));
      } else {
        const [chg0, bd2] = xafXformItems(rest, b2, flags);
        const chg = (al_truthy(pchg) ? pchg : chg0);
        const ci2 = (al_truthy(chg) ? xafItemWithNode(ci, xafMkListNode(cons(patIt2, bd2), al_at(cnd, 2n))) : ci);
        return xafXformMatchCls(tail(cls), bound, flags, cons(ci2, acc), (al_truthy(anyChg) ? anyChg : chg));
      }
    } else {
      return xafXformMatchCls(tail(cls), bound, flags, cons(ci, acc), anyChg);
    }
  }
}

/** Orchestrate Tier 1 let-folding, iterative `let`/`let*` flattening, `->>` threading, and Tier 2 folding on let forms. */
export function xafXformLetForm(nd: unknown, hn: unknown, bound: unknown, flags: unknown): unknown {
  const items = al_at(nd, 1n);
  const bndsIt = head(tail(items));
  const bndsNd = xafItemNode(bndsIt);
  const body = tail(tail(items));
  const isStar = al_equal(hn, "let*");
  if ((!(al_eq(al_at(bndsNd, 0n), sym("list"))))) {
    return [null, nd];
  } else {
    const [lt1Chg, lt1Nd] = (
  (al_truthy(al_at(flags, 4n)) && (!(al_truthy(al_at(flags, 5n)))) && al_equal(hn, "let"))
    ? xafTryFoldLetT1(nd, bound, flags)
    : [null, nd]
);
    if (al_truthy(lt1Chg)) {
      return [true, lt1Nd];
    } else {
      const [flatChg, fnd] = (
  (al_truthy(al_at(flags, 0n)) &&
    (!bound.has("let*")) &&
    (al_equal(hn, "let") || al_equal(hn, "let*")))
    ? xafFlattenLetLoop(nd, null, null, null, bound)
    : [null, nd]
);
      const fitems = al_at(fnd, 1n);
      const fhn = xafSymLow(xafItemNode(head(fitems)));
      const fbndsIt = head(tail(fitems));
      const fbndsNd = xafItemNode(fbndsIt);
      const fbody = tail(tail(fitems));
      const fstar = al_equal(fhn, "let*");
      const [bchg, b2, nb] = xafXformLetBnds(al_at(fbndsNd, 1n), bound, bound, fstar, flags, null, null);
      const [bdchg, bd2] = xafXformItems(fbody, nb, flags);
      const any1 = (al_truthy(flatChg) ? flatChg : (al_truthy(bchg) ? bchg : bdchg));
      const cur = (
        al_truthy(any1)
          ? xafMkListNode(
            cons(
              head(fitems),
              cons(
                xafItemWithNode(fbndsIt, (al_truthy(bchg) ? xafMkListNode(b2, al_at(fbndsNd, 2n)) : fbndsNd)),
                bd2
              )
            ),
            al_at(fnd, 2n)
          )
          : nd
      );
      const [flat2, fnd2] = (
  (al_truthy(bdchg) &&
    al_truthy(al_at(flags, 0n)) &&
    (!bound.has("let*")) &&
    (al_equal(fhn, "let") || al_equal(fhn, "let*")))
    ? xafFlattenLetLoop(cur, null, null, null, bound)
    : [null, cur]
);
      const any2 = (al_truthy(any1) ? any1 : flat2);
      const c2items = al_at(fnd2, 1n);
      const c2hn = xafSymLow(xafItemNode(head(c2items)));
      const c2bnds = xafItemNode(head(tail(c2items)));
      const c2body = tail(tail(c2items));
      const [resChg, resNd] = (
  (al_truthy(al_at(flags, 1n)) &&
    al_equal(c2hn, "let*") &&
    pairp(c2body) &&
    (tail(c2body) === null) &&
    al_eq(al_at(c2bnds, 0n), sym("list")))
    ? (() => {
      const [tchg, tnd] = xafTryThreadLetstar(head(c2items), head(tail(c2items)), head(c2body), al_at(fnd2, 2n), bound);
      if (al_truthy(tchg)) {
        return [true, tnd];
      } else {
        return [any2, fnd2];
      }
    })()
    : [any2, fnd2]
);
      if ((al_truthy(al_at(flags, 4n)) && (!(al_truthy(al_at(flags, 5n)))))) {
        const [m2chg, m2nd] = xafTryFoldT2(resNd, bound, null);
        if (al_truthy(m2chg)) {
          return [true, m2nd];
        } else {
          return [resChg, resNd];
        }
      } else {
        return [resChg, resNd];
      }
    }
  }
}

/** Orchestrate then-guard `and` folding, else-if `cond` flattening, and Tier 1/Tier 2 folding on `if` forms. */
export function xafXformIfForm(nd: unknown, bound: unknown, flags: unknown): unknown {
  const items = al_at(nd, 1n);
  const [achg, a2] = xafXformItems(tail(items), bound, flags);
  const cur = (al_truthy(achg) ? xafMkListNode(cons(head(items), a2), al_at(nd, 2n)) : nd);
  const [gchg, gnd] = (al_truthy(al_at(flags, 3n)) ? xafTryThenGuard(cur, bound) : [null, cur]);
  const cur2 = (al_truthy(gchg) ? gnd : cur);
  const [cchg, cnd] = (al_truthy(al_at(flags, 2n)) ? xafTryElseifToCond(cur2, bound) : [null, cur2]);
  const cur3 = (al_truthy(cchg) ? cnd : cur2);
  const any1 = (al_truthy(achg) ? achg : (al_truthy(gchg) ? gchg : cchg));
  if (((!(al_truthy(al_at(flags, 4n)))) || al_truthy(al_at(flags, 5n)))) {
    return [any1, cur3];
  } else {
    const [t1chg, t1nd] = (al_equal(xafListHeadLow(cur3), "if") ? xafTryFoldIfT1(cur3, bound) : [null, cur3]);
    if (al_truthy(t1chg)) {
      return [true, t1nd];
    } else {
      const [t2chg, t2nd] = xafTryFoldT2(cur3, bound, null);
      if (al_truthy(t2chg)) {
        return [true, t2nd];
      } else {
        return [any1, cur3];
      }
    }
  }
}

/** Partition optional `-> RetType` and `!cap` annotations from a function definition's body items. */
export function xafSkipDefunHeader(rest: unknown): unknown {
  const h1 = (
    (pairp(rest) &&
      al_equal(xafSymLow(xafItemNode(head(rest))), "->") &&
      pairp(tail(rest)) &&
      pairp(tail(tail(rest))))
      ? [head(rest), head(tail(rest))]
      : null
  );
  const r1 = ((h1 === null) ? rest : tail(tail(rest)));
  const c0 = ((pairp(r1) && pairp(tail(r1))) ? xafItemNode(head(r1)) : null);
  const isCap = (
    (!(c0 === null))
      ? al_or(
        (
          al_truthy(xafIsSymNode(c0))
            ? (al_bool((al_len(al_at(c0, 2n)) > 0n)) && al_bool((al_at(al_at(c0, 2n), 0n) === 33n)))
            : null
        ),
        () => (
          al_eq(al_at(c0, 0n), sym("list"))
            ? (
              pairp(al_at(c0, 1n))
                ? (() => {
                  const s = xafSymLow(xafItemNode(head(al_at(c0, 1n))));
                  return (al_bool((!(s === null))) && (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n))));
                })()
                : null
            )
            : null
        )
      )
      : null
  );
  if (al_truthy(isCap)) {
    return [xafAppend(h1, [head(r1)]), tail(r1)];
  } else {
    return [h1, r1];
  }
}

/** Partition an optional `-> RetType` return-type annotation from a `lambda` body list. */
export function xafSkipLambdaHeader(rest: unknown): unknown {
  if ((pairp(rest) &&
    al_equal(xafSymLow(xafItemNode(head(rest))), "->") &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest))))) {
    return [[head(rest), head(tail(rest))], tail(tail(rest))];
  } else {
    return [null, rest];
  }
}

/** Separate leading `requires`/`ensures`/`decreases`/`invariant` contracts so formatting does not rewrite them. */
export function xafSkipDefunContracts(rest: unknown, acc: unknown): unknown {
  if ((pairp(rest) && pairp(tail(rest)))) {
    const hn = xafListHeadLow(xafItemNode(head(rest)));
    if ((al_equal(hn, "requires") ||
      al_equal(hn, "ensures") ||
      al_equal(hn, "decreases") ||
      al_equal(hn, "invariant"))) {
      return xafSkipDefunContracts(tail(rest), cons(head(rest), acc));
    } else {
      return [reverse(acc), rest];
    }
  } else {
    return [reverse(acc), rest];
  }
}

/** Transform parameter and return type annotations inside a bodyless trait method declaration. */
// local
function xafXformTraitMethodDecl(nd: unknown, bound: unknown, flags: unknown): unknown {
  const xs = al_at(nd, 1n);
  if (((tail(xs) === null) || (!(al_eq(al_at(xafItemNode(head(tail(xs))), 0n), sym("list")))))) {
    return [null, nd];
  } else {
    const [pchg, ps2] = xafXformTypedBindersNode(xafItemNode(head(tail(xs))), bound, flags);
    const [hchg, rest2] = xafXformRetHdr(tail(tail(xs)), bound, flags);
    return xafRetListIf(
      (al_truthy(pchg) ? pchg : hchg),
      cons(
        head(xs),
        cons((al_truthy(pchg) ? xafItemWithNode(head(tail(xs)), ps2) : head(tail(xs))), rest2)
      ),
      al_at(nd, 2n),
      nd
    );
  }
}

/**
 * Transform member definitions (`def`, `def-`, `defun`, `defun-local`) and bodyless `trait` method type
 * signatures while leaving `impl` non-def forms untouched.
 */
// local
function xafXformTraitMembers(items: unknown, isTrait: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((items === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    const xs = ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n))) ? al_at(nd, 1n) : null);
    const defp = (
      (!(xs === null))
        ? (
          al_truthy(xafDefunHeadP(xafSymLow(xafItemNode(head(xs)))))
            ? ((xafListLen(xs) >= 4n) ? xafParamSpecNodeP(xafItemNode(nth(2n, xs))) : null)
            : null
        )
        : null
    );
    if (al_truthy(xafT15AssocEntryP(nd))) {
      return xafXformTraitMembers(tail(items), isTrait, bound, flags, cons(it, acc), anyChg);
    } else if (al_truthy(defp)) {
      const [chg, nd2] = xafXformNode(nd, bound, flags);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
      return xafXformTraitMembers(tail(items), isTrait, bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else if ((al_truthy(isTrait) && (!(xs === null)))) {
      const [chg, nd2] = xafXformTraitMethodDecl(nd, bound, flags);
      const it2 = (al_truthy(chg) ? xafItemWithNode(it, nd2) : it);
      return xafXformTraitMembers(tail(items), isTrait, bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xafXformTraitMembers(tail(items), isTrait, bound, flags, cons(it, acc), anyChg);
    }
  }
}

/**
 * Declaration-level handler for `(trait (C a) [:super ...] ...)` and `(impl [<constraints>] (C T) ...)`:
 * never rewrite or fold the form itself, its header, or a bodyless method declaration; only descend into member bodies.
 */
// local
function xafXformTraitImplForm(nd: unknown, hn: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  const [hdr, members] = xafSplitTraitImplHdr(hn, tail(items));
  const h0 = xafItemNode(head(hdr));
  const b0 = ((al_equal(hn, "trait") &&
    al_eq(al_at(h0, 0n), sym("list")) &&
    pairp(al_at(h0, 1n)) &&
    pairp(tail(al_at(h0, 1n)))) ? mapPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(tail(al_at(h0, 1n)), al_map_get_or(bound, "__xaf_fn_tparams__", new Map()))) : ((al_equal(hn, "impl") &&
    pairp(tail(hdr)) &&
    al_eq(al_at(h0, 0n), sym("list")) &&
    pairp(al_at(h0, 1n))) ? mapPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(al_at(h0, 1n), al_map_get_or(bound, "__xaf_fn_tparams__", new Map()))) : bound));
  const [chg, ms] = xafXformTraitMembers(members, al_equal(hn, "trait"), b0, (al_truthy(xafT15NoFoldTraitImplP(hn, hdr, members)) ? xafT15FlagsNoFold(flags) : flags), null, null);
  return xafRetListIf(
    (al_truthy(chg) ? chg : xafT18bTraitHdrChangeP(hdr, bound)),
    cons(head(items), xafAppend(hdr, ms)),
    al_at(nd, 2n),
    nd
  );
}

/** Top-level CST node transformer; folds discovered templates in preorder before descending. */
export function xafXformNode(nd: unknown, bound: unknown, flags: unknown): unknown {
  if ((al_truthy(al_at(flags, 5n)) && al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
    const head_2 = xafItemNode(head(al_at(nd, 1n)));
    const name = xafSymLow(head_2);
    if (((name === null) ||
      al_truthy(xafDiscSkipFormP(name, bound)) ||
      al_truthy(xafT2BadTmplHeadP(head_2)))) {
      return xafXformNodeInner(nd, bound, flags);
    } else {
      const [folded, result] = xafTryFoldT2(nd, bound, true);
      if (al_truthy(folded)) {
        return [true, result];
      } else {
        return xafXformNodeInner(nd, bound, flags);
      }
    }
  } else {
    return xafXformNodeInner(nd, bound, flags);
  }
}

/** Check whether a head symbol belongs to the skip-untouched special/declaration forms (fast first-byte dispatch). */
// local
function xafSkipHeadP(hn: string, c0: bigint): boolean {
  switch (c0) {
    case 113n:
    {
      return (al_equal(hn, "quote") || al_equal(hn, "quasiquote"));
    }
    case 117n:
    {
      return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
    }
    case 100n:
    {
      return al_equal(hn, "defmacro");
    }
    case 95n:
    {
      return al_equal(hn, "__xa_vec_lit");
    }
    case 101n:
    {
      return (al_equal(hn, "export") || (al_equal(hn, "extern-c") || al_equal(hn, "export-c")));
    }
    case 105n:
    {
      return al_equal(hn, "import");
    }
    case 108n:
    {
      return al_equal(hn, "law");
    }
    case 98n:
    {
      return al_equal(hn, "bidi-law");
    }
    case 118n:
    {
      return al_equal(hn, "verify-theorem");
    }
    default:
    {
      return null;
    }
  }
}

/** Transform a normal function-call list node, skipping head inspection and `xaf-finish-list-node` in standard mode. */
// local
function xafXformCallDefault(nd: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  if (((!(al_truthy(al_at(flags, 4n)))) &&
    (!(al_eq(al_at(xafItemNode(head(items)), 0n), sym("list")))))) {
    const [chg, xs2] = xafXformItems(tail(items), bound, flags);
    if (al_truthy(chg)) {
      return [true, xafMkListNode(cons(head(items), xs2), al_at(nd, 2n))];
    } else {
      return [null, nd];
    }
  } else {
    const [chg, xs2] = xafXformItems(items, bound, flags);
    return xafFinishListNode(chg, xs2, al_at(nd, 2n), nd, bound, flags);
  }
}

/** Recognize a `def` or `lambda` parameter-list node: a parenthesized list, `nil`, or a bare rest symbol. */
// local
function xafParamSpecNodeP(nd: unknown): unknown {
  return (al_eq(al_at(nd, 0n), sym("list")) ? true : xafIsSymNode(nd));
}

/** Extend `bmap` with all parameter names from a list, empty `nil`, or bare rest-symbol parameter spec. */
// local
function xafBindParamSpec(nd: unknown, bmap: unknown): unknown {
  if (al_eq(al_at(nd, 0n), sym("list"))) {
    return xafBindParamsMap(al_at(nd, 1n), bmap);
  } else if (al_truthy(xafIsSymNode(nd))) {
    const s = al_at(nd, 2n);
    if (al_equal(s, "nil")) {
      return bmap;
    } else {
      return mapPut(bmap, s, true);
    }
  } else {
    return bmap;
  }
}

/** Transform a `def`/`def-`/`defun`/`defun-local` parameter types, return type, and body after binding tparams/params. */
// local
function xafXformDefunForm(nd: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  const hdrNd = xafItemNode(head(tail(items)));
  const pIt = nth(2n, items);
  const pNd = xafItemNode(pIt);
  const b1 = (
    (al_eq(al_at(hdrNd, 0n), sym("list")) &&
      pairp(al_at(hdrNd, 1n)) &&
      pairp(tail(al_at(hdrNd, 1n))))
      ? mapPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(tail(al_at(hdrNd, 1n)), al_map_get_or(bound, "__xaf_fn_tparams__", new Map())))
      : bound
  );
  const b2 = xafBindParamSpec(pNd, b1);
  const [wchg, hdrNd2] = xafT15XformWhereHdr(hdrNd, bound);
  const [pchg, pNd2] = xafXformTypedBindersNode(pNd, b1, flags);
  const [hdr, rest1] = xafSkipDefunHeader(tail(tail(tail(items))));
  const [hchg, hdr2] = xafXformRetHdr(hdr, b1, flags);
  const [ctrs, body] = xafSkipDefunContracts(rest1, null);
  const [bchg, body2] = xafXformItems(body, b2, flags);
  return xafRetListIf(
    (al_truthy(wchg) ? wchg : (al_truthy(pchg) ? pchg : (al_truthy(hchg) ? hchg : bchg))),
    cons(
      head(items),
      cons(
        (al_truthy(wchg) ? xafItemWithNode(head(tail(items)), hdrNd2) : head(tail(items))),
        cons(
          (al_truthy(pchg) ? xafItemWithNode(pIt, pNd2) : pIt),
          xafAppend(xafTagT12RetHdr(hdr2, (b1.get("__xaf_types__") ?? null)), xafAppend(ctrs, body2))
        )
      )
    ),
    al_at(nd, 2n),
    nd
  );
}

/** Transform a `(module name ...)` body with module-scoped macros, types, and optional fold context. */
// local
function xafXformModuleForm(nd: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  const modn = xafSymLow(xafItemNode(head(tail(items))));
  const mmacs = xafCollectModMacs(tail(tail(items)), null);
  const mtypes = (bound.get("__xaf_mtypes__") ?? null);
  const mb00 = xafAddMacNames(null, mmacs, bound);
  const mb0 = (
    ((!(modn === null)) && (!(mtypes === null)) && mtypes.has(modn))
      ? mapPut(mb00, "__xaf_types__", (mtypes.get(modn) ?? null))
      : mb00
  );
  if (al_truthy(al_at(flags, 4n))) {
    const mmods = (bound.get("__xaf_mmods__") ?? null);
    const mexports = (bound.get("__xaf_mexports__") ?? null);
    const ftd = (bound.get("__xaf_file_topdefs__") ?? null);
    const mfctx = xafBuildFoldCtxInit(tail(tail(items)), true, ftd);
    const maconf = xafCollectAliasConflicts(tail(tail(items)), mmods, new Map());
    const mb = mapPut(mb0, "__xaf_fold_ctx__", mfctx);
    const [chg, b2] = xafXformScopeItems(tail(tail(items)), mb, flags, mmods, mexports, maconf, null, null);
    return xafRetListIf(chg, cons(head(items), cons(head(tail(items)), b2)), al_at(nd, 2n), nd);
  } else {
    const [chg, b2] = xafXformDeclItems(tail(tail(items)), mb0, flags, null, null);
    return xafRetListIf(chg, cons(head(items), cons(head(tail(items)), b2)), al_at(nd, 2n), nd);
  }
}

/** Transform a `(mv-let ...)` or `(bind ...)` form, formatting typed binders and extending bound for the body. */
// local
function xafXformMvletForm(nd: unknown, items: unknown, bound: unknown, flags: unknown): unknown {
  const vIt = head(tail(items));
  const vNd = xafItemNode(vIt);
  const b2 = xafBindParamsMap(al_at(vNd, 1n), bound);
  const [vchg, vNd2] = xafXformTypedBindersNode(vNd, bound, flags);
  const [chg1, p2] = xafXformNode(xafItemNode(nth(2n, items)), bound, flags);
  const [chg2, bd2] = xafXformItems(tail(tail(tail(items))), b2, flags);
  return xafFinishListNode((al_truthy(vchg) ? vchg : (al_truthy(chg1) ? chg1 : chg2)), cons(
    head(items),
    cons(
      (al_truthy(vchg) ? xafItemWithNode(vIt, vNd2) : vIt),
      cons((al_truthy(chg1) ? xafItemWithNode(nth(2n, items), p2) : nth(2n, items)), bd2)
    )
  ), al_at(nd, 2n), nd, bound, flags);
}

/** Dispatch lexical-scope-aware AST transformations across all Alien special forms and function calls. */
export function xafXformNodeInner(nd: unknown, bound: unknown, flags: unknown): unknown {
  const k = al_at(nd, 0n);
  if ((!(al_eq(k, sym("list"))))) {
    return [null, nd];
  } else {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return [null, nd];
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (((hn === null) || (al_len(hn) === 0n))) {
        return xafXformCallDefault(nd, items, bound, flags);
      } else {
        const c0 = al_at(hn, 0n);
        if ((al_truthy(xafSkipHeadP(hn, c0)) ||
          al_truthy(xafIsUserMacP(hn, bound)) ||
          (al_truthy(al_at(flags, 4n)) &&
            (al_equal(hn, "requires") ||
              al_equal(hn, "ensures") ||
              al_equal(hn, "decreases") ||
              al_equal(hn, "invariant") ||
              al_truthy(xafIsT1ActiveHeadP(hn, bound)))))) {
          return [null, nd];
        } else {
          switch (c0) {
            case 100n:
            {
              if ((al_truthy(xafDefunHeadP(hn)) &&
                (xafListLen(items) >= 4n) &&
                al_truthy(xafParamSpecNodeP(xafItemNode(nth(2n, items)))))) {
                return xafXformDefunForm(nd, items, bound, flags);
              } else if (al_equal(hn, "defstruct")) {
                if (al_truthy(xafDeclShadowedP(hn, bound))) {
                  return [null, nd];
                } else {
                  return xafXformStructForm(nd, items, bound, flags);
                }
              } else if (al_equal(hn, "data")) {
                if (al_truthy(xafDeclShadowedP(hn, bound))) {
                  return [null, nd];
                } else {
                  return xafXformDataForm(nd, items, bound, flags);
                }
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 110n:
            {
              if (al_equal(hn, "newtype")) {
                if (al_truthy(xafDeclShadowedP(hn, bound))) {
                  return [null, nd];
                } else {
                  return xafT21aXformNewtype(nd, items, bound, flags);
                }
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 115n:
            {
              if (al_equal(hn, "struct")) {
                if (al_truthy(xafDeclShadowedP(hn, bound))) {
                  return [null, nd];
                } else {
                  return xafXformStructForm(nd, items, bound, flags);
                }
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 109n:
            {
              if ((al_equal(hn, "module") && (xafListLen(items) >= 3n))) {
                return xafXformModuleForm(nd, items, bound, flags);
              } else if ((al_equal(hn, "mv-let") &&
                (xafListLen(items) >= 4n) &&
                al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
                return xafXformMvletForm(nd, items, bound, flags);
              } else if ((al_equal(hn, "match") && (xafListLen(items) >= 2n))) {
                const [chg1, s2] = xafXformNode(xafItemNode(head(tail(items))), bound, flags);
                const [chg2, c2] = xafXformMatchCls(tail(tail(items)), bound, flags, null, null);
                return xafFinishListNode((al_truthy(chg1) ? chg1 : chg2), cons(head(items), cons(xafItemWithNode(head(tail(items)), s2), c2)), al_at(nd, 2n), nd, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 108n:
            {
              if (((al_equal(hn, "let") || al_equal(hn, "let*")) && (xafListLen(items) >= 3n))) {
                return xafXformLetForm(nd, hn, bound, flags);
              } else if ((al_equal(hn, "lambda") &&
                (xafListLen(items) >= 3n) &&
                al_truthy(xafParamSpecNodeP(xafItemNode(head(tail(items))))))) {
                const pIt = head(tail(items));
                const pNd = xafItemNode(pIt);
                const b2 = xafBindParamSpec(pNd, bound);
                const [pchg, pNd2] = xafXformTypedBindersNode(pNd, bound, flags);
                const [lhdr, lbody] = xafSkipLambdaHeader(tail(tail(items)));
                const [hchg, lhdr2] = xafXformRetHdr(lhdr, bound, flags);
                const [chg, bd2] = xafXformItems(lbody, b2, flags);
                const any = (al_truthy(pchg) ? pchg : (al_truthy(hchg) ? hchg : chg));
                return xafFinishListNode(any, cons(
                  head(items),
                  cons(
                    (al_truthy(pchg) ? xafItemWithNode(pIt, pNd2) : pIt),
                    xafAppend(
                      (al_truthy(any) ? xafTagT12RetHdr(lhdr2, (bound.get("__xaf_types__") ?? null)) : lhdr2),
                      bd2
                    )
                  )
                ), al_at(nd, 2n), nd, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 112n:
            {
              if (al_equal(hn, "pack-dyn")) {
                return xafT18bXformPack(nd, items, bound, flags);
              } else if ((al_equal(hn, "par-let") && (xafListLen(items) >= 3n))) {
                return xafXformLetForm(nd, hn, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 98n:
            {
              if ((al_equal(hn, "bind") &&
                (xafListLen(items) >= 4n) &&
                al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
                return xafXformMvletForm(nd, items, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 105n:
            {
              if (al_equal(hn, "if")) {
                return xafXformIfForm(nd, bound, flags);
              } else if ((al_equal(hn, "if-some") || al_equal(hn, "if-match"))) {
                return xafT18XformForm(nd, hn, items, bound, flags);
              } else if ((al_equal(hn, "impl") && ((bound.get(hn) ?? null) === null) && (xafListLen(items) >= 2n))) {
                return xafXformTraitImplForm(nd, hn, items, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 119n:
            {
              if ((al_equal(hn, "when-some") || al_equal(hn, "when-match"))) {
                return xafT18XformForm(nd, hn, items, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 116n:
            {
              if ((al_equal(hn, "trait") && ((bound.get(hn) ?? null) === null) && (xafListLen(items) >= 2n))) {
                return xafXformTraitImplForm(nd, hn, items, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 99n:
            {
              if (al_equal(hn, "cond")) {
                const [chg, cls2] = xafXformClauses(null, tail(items), bound, flags, null, null);
                return xafFinishListNode(chg, cons(head(items), cls2), al_at(nd, 2n), nd, bound, flags);
              } else if ((al_equal(hn, "case") && (xafListLen(items) >= 2n))) {
                const [chg1, k2] = xafXformNode(xafItemNode(head(tail(items))), bound, flags);
                const [chg2, c2] = xafXformClauses(true, tail(tail(items)), bound, flags, null, null);
                return xafFinishListNode((al_truthy(chg1) ? chg1 : chg2), cons(head(items), cons(xafItemWithNode(head(tail(items)), k2), c2)), al_at(nd, 2n), nd, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 114n:
            {
              if (al_equal(hn, "recv-match")) {
                const [chg, c2] = xafXformMatchCls(tail(items), bound, flags, null, null);
                return xafFinishListNode(chg, cons(head(items), c2), al_at(nd, 2n), nd, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 45n:
            {
              if ((al_equal(hn, "->>") && pairp(tail(items)))) {
                const [chg1, init2] = xafXformNode(xafItemNode(head(tail(items))), bound, flags);
                const [chg2, steps2] = xafXformThreadSteps(tail(tail(items)), bound, flags, null, null);
                return xafFinishListNode((al_truthy(chg1) ? chg1 : chg2), cons(
                  head(items),
                  cons((al_truthy(chg1) ? xafItemWithNode(head(tail(items)), init2) : head(tail(items))), steps2)
                ), al_at(nd, 2n), nd, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            case 97n:
            case 111n:
            {
              if ((al_truthy(al_at(flags, 3n)) &&
                (al_equal(hn, "and") || al_equal(hn, "or")) &&
                (!bound.has(hn)) &&
                pairp(tail(items)))) {
                const [achg, a2] = xafXformItems(tail(items), bound, flags);
                const [fchg, flatA, ftrail] = xafFlattenAndorItems(a2, hn, null, null, al_at(nd, 2n), null);
                return xafFinishListNode((al_truthy(achg) ? achg : fchg), cons(head(items), flatA), ftrail, nd, bound, flags);
              } else {
                return xafXformCallDefault(nd, items, bound, flags);
              }
            }
            default:
            {
              return xafXformCallDefault(nd, items, bound, flags);
            }
          }
        }
      }
    }
  }
}

/** Splice nested same-operator `(and ...)` or `(or ...)` children while preserving comments and skipping 0-arg forms. */
export function xafFlattenAndorItems(items: unknown, op: unknown, acc: unknown, accTrail: unknown, origTrail: unknown, chg: unknown): unknown {
  if ((items === null)) {
    return [chg, reverse(acc), xafAppend(accTrail, origTrail)];
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    if ((al_equal(xafListHeadLow(nd), op) && pairp(tail(al_at(nd, 1n))))) {
      const cargs = tail(al_at(nd, 1n));
      const lead = xafAppend(xafStripBlankTriv(xafItemTriv(it), null), xafItemExtraCmts(head(al_at(nd, 1n))));
      const eol = xafItemEol(it);
      const cargs2 = ((lead === null) ? cargs : cons(xafPrependTrivToItem(lead, head(cargs)), tail(cargs)));
      const ctrail0 = xafStripBlankTriv(al_at(nd, 2n), null);
      const ctrail = ((al_len(eol) > 0n) ? xafAppend(ctrail0, [cons(sym("cmt"), eol)]) : ctrail0);
      const rem = tail(items);
      if ((pairp(rem) && (!(ctrail === null)))) {
        return xafFlattenAndorItems(cons(xafPrependTrivToItem(ctrail, head(rem)), tail(rem)), op, xafRevAppend(cargs2, acc), accTrail, origTrail, true);
      } else {
        return xafFlattenAndorItems(rem, op, xafRevAppend(cargs2, acc), xafAppend(accTrail, ctrail), origTrail, true);
      }
    } else {
      return xafFlattenAndorItems(tail(items), op, cons(it, acc), accTrail, origTrail, chg);
    }
  }
}

