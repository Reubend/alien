// [Alien pure view (ts) | 47 fns, 0 structs | 0 effectful]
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

/** True when `f` is a raw `(newtype ...)` or `(macros/newtype ...)` declaration (or `<alias>/newtype`). */
// local
function xanT21aRawHeadP(f: unknown, aliases: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_truthy(xanProperListP(f))
          ? (
            symbolp(head(f))
              ? (
                (!(head(f) === null))
                  ? (() => {
                    const h = stringDowncase(al_str(head(f)));
                    return (
                      al_equal(h, "newtype") ||
                      (al_equal(h, "macros/newtype") || (al_bool((!(aliases === null))) && al_bool(aliases.has(h))))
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
 * True when `f` is a compiler `--macroexpand` carrier `(struct hdr (field (__xa_ntbase base)))`
 * or post-refinement-desugar carrier `(struct hdr (field (__xa_ntbase base) pred ...))`.
 */
// local
function xanT21aCarrierP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        al_truthy(xanProperListP(f))
          ? (
            (xanProperListLen(f) === 3n)
              ? (
                symbolp(head(f))
                  ? (
                    (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct")))
                      ? (() => {
                        const fld = nth(2n, f);
                        return (
                          pairp(fld)
                            ? (
                              al_truthy(xanProperListP(fld))
                                ? (
                                  (xanProperListLen(fld) >= 2n)
                                    ? (
                                      symbolp(head(fld))
                                        ? (
                                          (!(head(fld) === null))
                                            ? (() => {
                                              const bt = head(tail(fld));
                                              return (
                                                pairp(bt)
                                                  ? (
                                                    al_truthy(xanProperListP(bt))
                                                      ? (
                                                        al_bool((xanProperListLen(bt) === 2n)) &&
                                                        (symbolp(head(bt)) && al_equal(stringDowncase(al_str(head(bt))), "__xa_ntbase"))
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
      )
      : null
  );
}

/** Collects `"<alias>/newtype"` keys from `(import macros :as <alias>)` forms in the current scope. */
// local
function xanT21aMacroAliases(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    return xanT21aMacroAliases(tail(forms), (
      (pairp(f) &&
        al_truthy(xanProperListP(f)) &&
        (xanProperListLen(f) >= 4n) &&
        symbolp(head(f)) &&
        al_equal(stringDowncase(al_str(head(f))), "import") &&
        symbolp(nth(1n, f)) &&
        al_equal(stringDowncase(al_str(nth(1n, f))), "macros") &&
        symbolp(nth(2n, f)) &&
        al_equal(stringDowncase(al_str(nth(2n, f))), ":as") &&
        symbolp(nth(3n, f)) &&
        (!(nth(3n, f) === null)))
        ? mapPut(acc, (stringDowncase(al_str(nth(3n, f))) + "/newtype"), true)
        : acc
    ));
  }
}

/** Fast-path check: true when `forms` (top-level or directly inside any `(module ...)`) contains a newtype or carrier. */
export function xanT21aPresentP(forms: unknown, aliases: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else if ((al_truthy(xanT21aRawHeadP(head(forms), aliases)) || al_truthy(xanT21aCarrierP(head(forms))))) {
    return true;
  } else if ((pairp(head(forms)) &&
    al_truthy(xanProperListP(head(forms))) &&
    al_eq(head(head(forms)), sym("module")) &&
    pairp(tail(head(forms))) &&
    al_truthy((() => {
      const mb = tail(tail(head(forms)));
      return xanT21aPresentP(mb, xanT21aMacroAliases(mb, aliases));
    })()))) {
    return true;
  } else {
    return xanT21aPresentP(tail(forms), aliases);
  }
}

/** Reserved type names that a newtype declaration cannot shadow (matching Section 2.2 / lib/macros.aln). */
// local
function xanT21aReservedTypeP(s: string): boolean {
  return al_or(
    xanBuiltinTypeNameP(s),
    () => (
      al_equal(s, "or") ||
      (
        al_equal(s, "?") ||
        (
          al_equal(s, "tuple") ||
          (
            al_equal(s, "fn") ||
            (
              al_equal(s, "function") ||
              (
                al_equal(s, "record") ||
                (
                  al_equal(s, "!record") ||
                  (
                    al_equal(s, "values") ||
                    (
                      al_equal(s, "dyn") ||
                      (al_equal(s, "t") || (al_equal(s, "nil") || (al_equal(s, "_") || al_equal(s, "newtype"))))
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

/** True for a valid newtype name symbol (plain identifier, not reserved, not keyword or `!`/`&`-prefixed). */
// local
function xanT21aValidTypeNameP(s: unknown): boolean {
  return (
    symbolp(s)
      ? (
        (!(s === null))
          ? (
            (!(al_eq(s, true)))
              ? (() => {
                const low = stringDowncase(al_str(s));
                return (
                  al_bool((al_len(low) > 0n)) &&
                  (
                    al_bool((!(al_at(low, 0n) === 58n))) &&
                    (
                      al_bool((!(al_at(low, 0n) === 33n))) &&
                      (al_bool((!(al_at(low, 0n) === 38n))) && al_bool((!al_truthy(xanT21aReservedTypeP(low)))))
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

/** True for a valid newtype parameter: plain type variable `a` or effect variable `!e` (not a capability or FBIP base). */
// local
function xanT21aValidTparamP(p: unknown): boolean {
  return (
    symbolp(p)
      ? (
        (!(p === null))
          ? (
            (!(al_eq(p, true)))
              ? (() => {
                const low = stringDowncase(al_str(p));
                if ((al_len(low) === 0n)) {
                  return null;
                } else if ((al_at(low, 0n) === 33n)) {
                  const rest = al_sub(low, 1n, al_len(low));
                  return (
                    al_bool((al_len(rest) > 0n)) &&
                    (
                      al_bool((!(al_equal(rest, "pure")))) &&
                      (
                        al_bool((!(al_equal(rest, "unique")))) &&
                        (
                          al_bool((!al_truthy(xanBangBaseP(rest)))) &&
                          (
                            al_bool((!(al_equal(rest, "strbuf")))) &&
                            al_bool((!(al_truthy(member(rest, ["io", "fs", "fs-ro", "fs-rw", "net", "exec", "actors", "jit", "try", "dyn", "ffi"])))))
                          )
                        )
                      )
                    )
                  );
                } else {
                  return (
                    al_bool((!(al_at(low, 0n) === 58n))) &&
                    (al_bool((!(al_at(low, 0n) === 38n))) && al_bool((!al_truthy(xanT21aReservedTypeP(low)))))
                  );
                }
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Validates a non-empty list of newtype type parameters with no duplicates. */
// local
function xanT21aChkTparams(tps: unknown, seen: unknown): XanRespair {
  if ((tps === null)) {
    return cons(true, true);
  } else if ((!pairp(tps))) {
    return cons(null, "newtype: invalid type header");
  } else if ((!al_truthy(xanT21aValidTparamP(head(tps))))) {
    return cons(null, ("newtype: invalid type parameter " + al_str(head(tps))));
  } else if (seen.has(stringDowncase(al_str(head(tps))))) {
    return cons(null, ("newtype: duplicate type parameter " + al_str(head(tps))));
  } else {
    return xanT21aChkTparams(tail(tps), mapPut(seen, stringDowncase(al_str(head(tps))), true));
  }
}

/** Validates a newtype header `Name` or `(Name tparam ...)`, returning `(cons t (cons name tparams))`. */
// local
function xanT21aChkHdr(hdr: unknown): XanRespair {
  if (symbolp(hdr)) {
    if (al_truthy(xanT21aValidTypeNameP(hdr))) {
      return cons(true, cons(hdr, null));
    } else {
      return cons(null, ("newtype: invalid type name " + al_str(hdr)));
    }
  } else if ((pairp(hdr) && al_truthy(xanProperListP(hdr)))) {
    if ((!al_truthy(xanT21aValidTypeNameP(head(hdr))))) {
      return cons(null, ("newtype: invalid type name " + al_str(head(hdr))));
    } else if ((tail(hdr) === null)) {
      return cons(null, ("newtype: generic type header expects at least 1 type parameter " + al_str(hdr)));
    } else {
      return xanLetOk((_ok(xanT21aChkTparams(tail(hdr), new Map())))(), cons(true, cons(head(hdr), tail(hdr))));
    }
  } else {
    return cons(null, ("newtype: invalid type header " + al_str(hdr)));
  }
}

/** True for a valid `!`-prefixed atomic base type (e.g. `!vec`, `!map`, `!strbuf`, `!i64-vec`). */
// local
function xanT21aValidBangSymP(low: string): boolean {
  return (
    (al_len(low) > 1n)
      ? (
        (al_at(low, 0n) === 33n)
          ? (() => {
            const rest = al_sub(low, 1n, al_len(low));
            return al_or(xanBangBaseP(rest), () => (al_equal(rest, "strbuf") || al_equal(rest, "record")));
          })()
          : null
      )
      : null
  );
}

/** Validates the surface base type expression of a newtype declaration. */
// local
function xanT21aChkBase(base: unknown): XanRespair {
  if ((symbolp(base) && (!(base === null)) && (!(al_eq(base, true))))) {
    const low = stringDowncase(al_str(base));
    if (((al_at(low, 0n) === 33n) && (!al_truthy(xanT21aValidBangSymP(low))))) {
      return cons(null, ("newtype: invalid base type " + al_str(base)));
    } else {
      return cons(true, base);
    }
  } else if ((pairp(base) && al_truthy(xanProperListP(base)) && (!(head(base) === null)))) {
    return cons(true, base);
  } else {
    return cons(null, ("newtype: invalid base type " + al_str(base)));
  }
}

/** Validates the optional field name of a newtype declaration (rejecting `p`, `_`, keywords, booleans). */
// local
function xanT21aChkField(fld: unknown): XanRespair {
  if ((symbolp(fld) &&
    (!(fld === null)) &&
    (!(al_eq(fld, true))) &&
    al_truthy((() => {
      const low = stringDowncase(al_str(fld));
      return (
        al_bool((al_len(low) > 0n)) &&
        (
          al_bool((!(al_equal(low, "p")))) &&
          (
            al_bool((!(al_equal(low, "_")))) &&
            (
              al_bool((!(al_at(low, 0n) === 58n))) &&
              (al_bool((!(al_at(low, 0n) === 33n))) && al_bool((!(al_at(low, 0n) === 38n))))
            )
          )
        )
      );
    })()))) {
    return cons(true, fld);
  } else {
    return cons(null, ("newtype: invalid field name " + al_str(fld)));
  }
}

/** Rejects any newtype header type parameter used as a vector length index in `base` (Section 2.1, message 17). */
// local
function xanT21aChkNoLenParam(stk: unknown, tpSet: unknown): XanRespair {
  if ((stk === null)) {
    return cons(true, true);
  } else if (pairp(head(stk))) {
    const e = head(stk);
    if ((al_truthy(xanProperListP(e)) && symbolp(head(e)) && (!(head(e) === null)))) {
      const h = xanUnbangTypeStr(head(e));
      const ln = xanProperListLen(e);
      if (((al_equal(h, "vec") || al_equal(h, "vector")) &&
        (ln === 3n) &&
        symbolp(nth(2n, e)) &&
        tpSet.has(stringDowncase(al_str(nth(2n, e)))))) {
        return cons(
          null,
          ("newtype: length parameter " + al_str(nth(2n, e)) + " is not supported in a newtype header")
        );
      } else if ((al_truthy(xanPackedVecBaseP(h)) &&
        (ln === 2n) &&
        symbolp(nth(1n, e)) &&
        tpSet.has(stringDowncase(al_str(nth(1n, e)))))) {
        return cons(
          null,
          ("newtype: length parameter " + al_str(nth(1n, e)) + " is not supported in a newtype header")
        );
      } else {
        return xanT21aChkNoLenParam(xanAppendFast(tail(e), tail(stk)), tpSet);
      }
    } else {
      return xanT21aChkNoLenParam(cons(head(e), cons(tail(e), tail(stk))), tpSet);
    }
  } else {
    return xanT21aChkNoLenParam(tail(stk), tpSet);
  }
}

/** Builds a lowercase string set from a list of parameter symbols. */
// local
function xanT21aSymSet(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xanT21aSymSet(tail(xs), mapPut(acc, stringDowncase(al_str(head(xs))), true));
  }
}

/**
 * Parses either a raw `(newtype hdr base [field])` or carrier `(struct hdr (field (__xa_ntbase base)))`
 * into `(cons t (vec name tparams hdr base field))`, or `(cons nil err)`.
 */
// local
function xanT21aParseDecl(f: unknown): XanRespair {
  const isCar = xanT21aCarrierP(f);
  const ln = xanProperListLen(f);
  if (((!al_truthy(isCar)) && (!((ln === 3n) || (ln === 4n))))) {
    return cons(null, "newtype: expected (newtype Name BaseType [field-name])");
  } else {
    const hdr = nth(1n, f);
    const cfld = (al_truthy(isCar) ? nth(2n, f) : null);
    const base = (
      al_truthy(isCar)
        ? (() => {
          const inner = head(tail(head(tail(cfld))));
          if ((xanProperListLen(cfld) === 2n)) {
            return inner;
          } else {
            const rr = xanT12RefineFacts([head(cfld), tail(tail(cfld))], sym("nt-b"), ("newtype " + al_str(hdr)), null);
            return cons(
              inner,
              cons(
                sym("nt-b"),
                (
                  al_truthy(head(rr))
                    ? tail(rr)
                    : xanT12SubstPredList(tail(tail(cfld)), head(cfld), sym("nt-b"), null)
                )
              )
            );
          }
        })()
        : nth(2n, f)
    );
    const fld = (al_truthy(isCar) ? head(cfld) : ((ln === 4n) ? nth(3n, f) : sym("val")));
    return xanLetOk(
      hp(xanT21aChkHdr(hdr))(
        _b(xanT21aChkBase(base)),
        _f(xanT21aChkField(fld)),
        _l(xanT21aChkNoLenParam([base], xanT21aSymSet(tail(hp), new Map())))
      ),
      cons(true, [head(hp), tail(hp), hdr, base, fld])
    );
  }
}

/** Extracts the unrefined base type head from `base` (stripping `(Base binder pred ...)` if refined). */
// local
function xanT21aUnrefine(base: unknown): unknown {
  if (al_truthy(xanT12RefineShapeP(base, null))) {
    return head(base);
  } else {
    return base;
  }
}

/** True when `base` is an affine `!` container type (`!vec`, `(!vec T)`, `!map`, `!strbuf`, packed `!*-vec`). */
// local
function xanT21aDirectAffineP(base: unknown): boolean {
  const u = xanT21aUnrefine(base);
  if ((symbolp(u) && (!(u === null)))) {
    const s = stringDowncase(al_str(u));
    return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
  } else if ((pairp(u) && symbolp(head(u)) && (!(head(u) === null)))) {
    const s = stringDowncase(al_str(head(u)));
    return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
  } else {
    return null;
  }
}

/** Follows a chain of local newtype declarations to find the underlying base type, failing on any cycle. */
// local
function xanT21aResolveBase(nm: string, ntmap: ReadonlyMap<string, unknown>, vis: readonly string[]): XanRespair {
  if (al_truthy(member(nm, vis))) {
    return cons(null, ("newtype: cyclic newtype definition " + stringJoin(reverse(cons(nm, vis)), " -> ")));
  } else {
    const d = (ntmap.get(nm) ?? null);
    const base = xanT21aUnrefine(al_at(d, 3n));
    const bhead = ((symbolp(base) && (!(base === null))) ? stringDowncase(al_str(base)) : ((pairp(base) && symbolp(head(base)) && (!(head(base) === null))) ? stringDowncase(al_str(head(base))) : ""));
    if (((al_len(bhead) > 0n) && ntmap.has(bhead))) {
      return xanT21aResolveBase(bhead, ntmap, cons(nm, vis));
    } else {
      return cons(true, base);
    }
  }
}

/** Validates that no declared newtype in `names` forms a cycle and builds `nm -> resolved-base`. */
// local
function xanT21aCheckCycles(names: unknown, ntmap: unknown, acc: unknown): XanRespair {
  if ((names === null)) {
    return cons(true, acc);
  } else {
    return xanLetOk(
      (rb(xanT21aResolveBase(head(names), ntmap, null)))(),
      xanT21aCheckCycles(tail(names), ntmap, mapPut(acc, head(names), rb))
    );
  }
}

/**
 * Builds the representation-test expression for `<n>-p` over parameter `vsym` from the erased base type `rb`.
 * Returns `(cons t expr)` or fails closed with `(cons nil err)` for unmodelled bases (never falling back to `t`
 * except when `rb` is literally `any`/`val` or a type parameter in `tp-set`).
 */
// local
function xanT21aPredExpr(rb: unknown, vsym: unknown, tpSet: unknown, sdmap: unknown, amap: unknown, depth: bigint): XanRespair {
  if ((depth <= 0n)) {
    return cons(null, ("Unmodelled newtype predicate: base type alias chain too deep for " + al_str(rb)));
  } else if (al_truthy(xanT12SymlitP(rb))) {
    return cons(true, [sym("and"), [sym("symbolp"), vsym], [sym("eq"), vsym, rb]]);
  } else if ((symbolp(rb) && (!(rb === null)))) {
    const s = stringDowncase(al_str(rb));
    if ((tpSet.has(s) || al_equal(s, "any") || al_equal(s, "val"))) {
      return cons(true, true);
    } else if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
      return cons(true, [sym("fixnump"), vsym]);
    } else if ((al_equal(s, "int") || al_equal(s, "integer"))) {
      return cons(true, [sym("numberp"), vsym]);
    } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
      return cons(true, [sym("f64p"), vsym]);
    } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
      return cons(true, [sym("or"), [sym("numberp"), vsym], [sym("f64p"), vsym]]);
    } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
      return cons(true, [sym("stringp"), vsym]);
    } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
      return cons(true, [sym("symbolp"), vsym]);
    } else if ((al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "null") ||
      al_equal(s, "nil") ||
      al_equal(s, "pvec"))) {
      return cons(true, true);
    } else if (al_equal(s, "pair")) {
      return cons(true, [sym("pairp"), vsym]);
    } else if (al_equal(s, "list")) {
      return cons(true, [sym("or"), [sym("null"), vsym], [sym("pairp"), vsym]]);
    } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
      return cons(true, [sym("vecp"), vsym]);
    } else if (al_equal(s, "map")) {
      return cons(true, [sym("mapp"), vsym]);
    } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
      return cons(true, [sym("functionp"), vsym]);
    } else if (al_equal(s, "pid")) {
      return cons(true, [sym("pidp"), vsym]);
    } else if (al_equal(s, "slice")) {
      return cons(true, [sym("slicep"), vsym]);
    } else if (al_equal(s, "i64-vec")) {
      return cons(true, [sym("i64-vecp"), vsym]);
    } else if (al_equal(s, "i32-vec")) {
      return cons(true, [sym("i32-vecp"), vsym]);
    } else if (al_equal(s, "u8-vec")) {
      return cons(true, [sym("u8-vecp"), vsym]);
    } else if (al_equal(s, "f32-vec")) {
      return cons(true, [sym("f32-vecp"), vsym]);
    } else if (al_equal(s, "f64-vec")) {
      return cons(true, [sym("f64-vecp"), vsym]);
    } else if (sdmap.has(s)) {
      return cons(true, [stringToSymbol((al_str((sdmap.get(s) ?? null)) + "-p")), vsym]);
    } else if (amap.has(s)) {
      return xanT21aPredExpr(xanT21aUnrefine((amap.get(s) ?? null)), vsym, tpSet, sdmap, amap, al_wrap((depth - 1n)));
    } else {
      return cons(null, ("Unmodelled newtype predicate for base type " + al_str(rb)));
    }
  } else if ((pairp(rb) && al_truthy(xanProperListP(rb)) && symbolp(head(rb)) && (!(head(rb) === null)))) {
    const h = stringDowncase(al_str(head(rb)));
    const n = xanProperListLen(rb);
    if ((al_equal(h, "?") ||
      al_equal(h, "or") ||
      al_equal(h, "record") ||
      al_equal(h, "tuple") ||
      al_equal(h, "pvec"))) {
      return cons(true, true);
    } else if ((al_equal(h, "vec") || al_equal(h, "vector"))) {
      if ((n === 3n)) {
        return cons(true, true);
      } else {
        return cons(true, [sym("vecp"), vsym]);
      }
    } else if (al_equal(h, "list")) {
      return cons(true, [sym("or"), [sym("null"), vsym], [sym("pairp"), vsym]]);
    } else if (al_equal(h, "pair")) {
      return cons(true, [sym("pairp"), vsym]);
    } else if (al_equal(h, "map")) {
      return cons(true, [sym("mapp"), vsym]);
    } else if ((al_equal(h, "fn") || al_equal(h, "function"))) {
      return cons(true, [sym("functionp"), vsym]);
    } else if (al_equal(h, "pid")) {
      return cons(true, [sym("pidp"), vsym]);
    } else if ((al_equal(h, "i64-vec") ||
      al_equal(h, "i32-vec") ||
      al_equal(h, "u8-vec") ||
      al_equal(h, "f32-vec") ||
      al_equal(h, "f64-vec"))) {
      if ((n === 2n)) {
        return cons(true, true);
      } else {
        return cons(true, [stringToSymbol((h + "p")), vsym]);
      }
    } else if (sdmap.has(h)) {
      return cons(true, [stringToSymbol((al_str((sdmap.get(h) ?? null)) + "-p")), vsym]);
    } else if (amap.has(h)) {
      return xanT21aPredExpr(xanT21aUnrefine((amap.get(h) ?? null)), vsym, tpSet, sdmap, amap, al_wrap((depth - 1n)));
    } else {
      return cons(null, ("Unmodelled newtype predicate for base type " + al_str(rb)));
    }
  } else {
    return cons(null, ("Unmodelled newtype predicate for base type " + al_str(rb)));
  }
}

/** Recognizes a declared struct predicate `<S>-p` or ADT predicate `<D>-p`, returning `(cons 'struct S)` / `(cons 'data D)` or nil. */
export function xanT21aNomPredTarget(hd: unknown, smap: unknown, dmap: unknown): unknown {
  if ((!(symbolp(hd) && (!(hd === null))))) {
    return null;
  } else {
    const s = stringDowncase(al_str(hd));
    const n = al_len(s);
    if (((n > 2n) && al_equal(al_sub(s, al_wrap((n - 2n)), n), "-p"))) {
      const base = stringToSymbol(al_sub(s, 0n, al_wrap((n - 2n))));
      if (((!(smap === null)) && smap.has(base))) {
        return cons(sym("struct"), base);
      } else if (((!(dmap === null)) && dmap.has(base))) {
        return cons(sym("data"), base);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Classifies whether one atomic kind `m` matches nominal predicate target `(cons kind-tag name)`: `'yes`, `'no`, or `'maybe`. */
// local
function xanT21aNomKindMatch(target: unknown, m: unknown): unknown {
  const tk = head(target);
  const tn = tail(target);
  if ((al_eq(m, sym("any")) || (pairp(m) && al_eq(head(m), sym("tparam"))))) {
    return sym("maybe");
  } else if ((pairp(m) && al_eq(head(m), tk) && al_eq(head(tail(m)), tn))) {
    return sym("yes");
  } else if ((al_truthy(xanVecKindP(m)) ||
    al_truthy(xanTupleKindP(m)) ||
    al_eq(m, sym("pvec")) ||
    (pairp(m) && al_eq(head(m), sym("pvec"))))) {
    return sym("maybe");
  } else {
    return sym("no");
  }
}

/** Filters atomic member kinds `ms` under nominal predicate `target` with branch `polarity` (`t` keeps `'yes`/`'maybe`, `nil` keeps `'no`/`'maybe`). */
// local
function xanT21aFilterNomMembers(target: unknown, polarity: unknown, ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const m = head(ms);
    const r = xanT21aNomKindMatch(target, m);
    const keep = (al_truthy(polarity) ? al_bool((!(al_eq(r, sym("no"))))) : al_bool((!(al_eq(r, sym("yes"))))));
    return xanT21aFilterNomMembers(target, polarity, tail(ms), (al_truthy(keep) ? cons(m, acc) : acc));
  }
}

/** Evaluates a 1-arg nominal predicate `(<S>-p x)` / `(<D>-p x)` on one evaluated argument branch `(vec vid k st)`. */
// local
function xanT21aEvalNomOne(target: unknown, hd: unknown, br: unknown, acc: unknown): unknown {
  const vid = al_at(br, 0n);
  const k = al_at(br, 1n);
  const st = al_at(br, 2n);
  const rootVid = xanVcNarrowRootVid(vid, al_at(st, 1n));
  const ar = xanStApp(st, ("pred:" + al_str(hd)), cons(sym("pred"), hd), [rootVid], sym("bool"));
  const pid = head(ar);
  const s1 = tail(ar);
  const tBase = xanStAddTne(
    xanStAssertValTagEq(xanStAddTne(s1, pid, xanStFalseId()), rootVid, 16n),
    rootVid,
    xanStFalseId()
  );
  const fBase = xanStAddTeq(s1, pid, xanStFalseId());
  if (al_truthy(xanUtdP(k))) {
    return cons([xanStFalseId(), sym("bool"), fBase], cons([xanStTrueId(), sym("bool"), tBase], acc));
  } else {
    const ms = xanKindAtomicMembers(k);
    const posMs = xanT21aFilterNomMembers(target, true, ms, null);
    const negMs = xanT21aFilterNomMembers(target, null, ms, null);
    const negK = ((negMs === null) ? null : xanMakeUnionKind(negMs));
    const ntag = ((negK === null) ? null : xanKindDisjointTag(negK));
    const fSt0 = (((negK === null) || (ntag === null)) ? fBase : xanStAssertValTagEq(fBase, rootVid, ntag));
    const fSt = (al_eq(negK, sym("null")) ? xanStAddTeq(fSt0, rootVid, xanStFalseId()) : fSt0);
    const a1 = ((posMs === null) ? acc : cons([xanStTrueId(), sym("bool"), tBase], acc));
    if ((negMs === null)) {
      return a1;
    } else {
      return cons([xanStFalseId(), sym("bool"), fSt], a1);
    }
  }
}

/** Evaluates a 1-arg nominal struct/ADT predicate call across all argument evaluation branches. */
// local
function xanT21aEvalNomLoop(target: unknown, hd: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanT21aEvalNomLoop(target, hd, tail(brs), xanT21aEvalNomOne(target, hd, head(brs), acc));
  }
}

/** Symbolic evaluator entry for `<Struct>-p` and `<Data>-p` calls reached from `xan-vc-eval-app-b`. */
export function xanT21aEvalNomPred(target: unknown, hd: unknown, args: unknown, env: unknown, st: unknown, genv: unknown): XanRespair {
  return xanLetOk(
    (brs(xanVcEval(head(args), env, st, genv, null)))(),
    xanT21aEvalNomLoop(target, hd, brs, null)
  );
}

/** True when symbol `s` (case-insensitively) occurs anywhere in type expression `ty`. */
// local
function xanT21aMentionsSymP(stk: unknown, target: string): boolean {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_equal(stringDowncase(al_str(head(stk))), target))) {
    return true;
  } else if (pairp(head(stk))) {
    return xanT21aMentionsSymP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), target);
  } else {
    return xanT21aMentionsSymP(tail(stk), target);
  }
}

/** Filters `tparams` to those actually mentioned in `base` (dropping phantom parameters for helper headers). */
// local
function xanT21aUsedTparams(tps: unknown, base: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    return xanT21aUsedTparams(tail(tps), base, (
      al_truthy(xanT21aMentionsSymP([base], stringDowncase(al_str(head(tps)))))
        ? cons(head(tps), acc)
        : acc
    ));
  }
}

/** Allocates a clean non-`__xa_` parameter name avoiding any symbol in `avoid`. */
// local
function xanT21aFreshSym(pfx: string, k: bigint, avoid: unknown): unknown {
  const cand = ((k === 0n) ? pfx : (pfx + al_str(k)));
  if (avoid.has(cand)) {
    return xanT21aFreshSym(pfx, al_wrap((k + 1n)), avoid);
  } else {
    return stringToSymbol(cand);
  }
}

/** Wraps each substituted refinement predicate in `(requires p)`. */
// local
function xanT21aReqClauses(preds: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return reverse(acc);
  } else {
    return xanT21aReqClauses(tail(preds), cons([sym("requires"), head(preds)], acc));
  }
}

/** Builds a `def` header: bare `fn-sym` when `tps` is empty, or `(fn-sym ,@tps)` when generic. */
// local
function xanT21aDefHdr(fnSym: unknown, tps: unknown): unknown {
  if ((tps === null)) {
    return fnSym;
  } else {
    return cons(fnSym, tps);
  }
}

/**
 * Synthesizes `(type ...)`, `make-<n>`, `<n>-<field>`, `<n>-with-<field>`, and (unless affine) `<n>-p`
 * for one validated newtype declaration `d = (vec name tparams hdr base field)` with resolved base `rb`.
 */
// local
function xanT21aSynthOne(d: unknown, rb: unknown, sdmap: unknown, amap: unknown): XanRespair {
  const name = al_at(d, 0n);
  const tparams = al_at(d, 1n);
  const hdr = al_at(d, 2n);
  const base = al_at(d, 3n);
  const fld = al_at(d, 4n);
  const nlow = stringDowncase(al_str(name));
  const flow = stringDowncase(al_str(fld));
  const isRef = xanT12RefineShapeP(base, null);
  const baseUnr = (al_truthy(isRef) ? head(base) : base);
  const refB = (al_truthy(isRef) ? head(tail(base)) : null);
  const refPs = (al_truthy(isRef) ? tail(tail(base)) : null);
  const usedTps = xanT21aUsedTparams(tparams, baseUnr, null);
  const allUsed = al_bool((xanProperListLen(usedTps) === xanProperListLen(tparams)));
  const ntTy = ((tparams === null) ? name : (al_truthy(allUsed) ? hdr : baseUnr));
  const avoid0 = xanT21aSymSet(tparams, mapPut(mapPut(new Map(), nlow, true), flow, true));
  const selfS = xanT21aFreshSym("nt-self", 0n, avoid0);
  const newS = xanT21aFreshSym("nt-new", 0n, mapPut(avoid0, al_str(selfS), true));
  const valS = xanT21aFreshSym("nt-v", 0n, avoid0);
  const tpSet = xanT21aSymSet(tparams, new Map());
  const isBoolB = xanT21aBoolBaseP(rb);
  const mkBody = (al_truthy(isBoolB) ? [sym("__xan_nt_bool_id"), fld] : fld);
  const accBody = (al_truthy(isBoolB) ? [sym("__xan_nt_bool_id"), selfS] : selfS);
  const withBody = (al_truthy(isBoolB) ? [sym("__xan_nt_bool_id"), newS] : newS);
  const typeForm = [sym("type"), hdr, base];
  const isAff = xanT21aDirectAffineP(rb);
  const pTvar = xanT21aFreshSym("nt-t", 0n, mapPut(avoid0, al_str(valS), true));
  return xanLetOk(
    (mkPs(
      (
        al_truthy(isRef)
          ? xanT12RefineFacts([refB, refPs], fld, ("newtype " + nlow), null)
          : cons(true, null)
      )
    ))(
      wiPs(
        (
          al_truthy(isRef)
            ? xanT12RefineFacts([refB, refPs], newS, ("newtype " + nlow), null)
            : cons(true, null)
        )
      )
    ),
    (() => {
      const mkReqs = (al_truthy(isRef) ? xanT21aReqClauses(mkPs, null) : null);
      const wiReqs = (al_truthy(isRef) ? xanT21aReqClauses(wiPs, null) : null);
      const mkForm = cons(
        sym("def"),
        cons(
          xanT21aDefHdr(stringToSymbol(("make-" + nlow)), usedTps),
          cons([[fld, baseUnr]], cons(sym("->"), cons(ntTy, xanAppendFast(mkReqs, [mkBody]))))
        )
      );
      const accForm = [
        sym("def"),
        xanT21aDefHdr(stringToSymbol((nlow + "-" + flow)), usedTps),
        [[selfS, ntTy]],
        sym("->"),
        baseUnr,
        accBody
      ];
      const withForm = cons(
        sym("def"),
        cons(
          xanT21aDefHdr(stringToSymbol((nlow + "-with-" + flow)), usedTps),
          cons(
            [[selfS, ntTy], [newS, baseUnr]],
            cons(sym("->"), cons(ntTy, xanAppendFast(wiReqs, [withBody])))
          )
        )
      );
      if (al_truthy(isAff)) {
        return cons(true, [typeForm, mkForm, accForm, withForm]);
      } else {
        return xanLetOk(
          (pexpr(xanT21aPredExpr(rb, valS, tpSet, sdmap, amap, 32n)))(),
          (() => {
            const predForm = [sym("def"), [stringToSymbol((nlow + "-p")), pTvar], [[valS, pTvar]], sym("->"), sym("bool"), pexpr];
            return cons(true, [typeForm, mkForm, accForm, withForm, predForm]);
          })()
        );
      }
    })()
  );
}

/** Strips leading `&` or `!` from a symbol naming a declared newtype in `ntmap` (or application `(&N ...)` / `(!N ...)`). */
// local
function xanT21aEraseNtType(ty: unknown, ntmap: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)))) {
    const s = stringDowncase(al_str(ty));
    if (((al_len(s) > 1n) &&
      ((al_at(s, 0n) === 38n) || (al_at(s, 0n) === 33n)) &&
      ntmap.has(al_sub(s, 1n, al_len(s))))) {
      return stringToSymbol(al_sub(al_str(ty), 1n, al_len(al_str(ty))));
    } else {
      return ty;
    }
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)))) {
    const hd = head(ty);
    if ((symbolp(hd) && (!(hd === null)))) {
      const s = stringDowncase(al_str(hd));
      if (((al_len(s) > 1n) &&
        ((al_at(s, 0n) === 38n) || (al_at(s, 0n) === 33n)) &&
        ntmap.has(al_sub(s, 1n, al_len(s))))) {
        return cons(
          stringToSymbol(al_sub(al_str(hd), 1n, al_len(al_str(hd)))),
          xanT21aEraseNtTypes(tail(ty), ntmap, null)
        );
      } else {
        return cons(hd, xanT21aEraseNtTypes(tail(ty), ntmap, null));
      }
    } else {
      return ty;
    }
  } else {
    return ty;
  }
}

/** Maps `xan-t21a-erase-nt-type` over a list of type expressions. */
// local
function xanT21aEraseNtTypes(xs: unknown, ntmap: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xanT21aEraseNtTypes(tail(xs), ntmap, cons(xanT21aEraseNtType(head(xs), ntmap), acc));
  }
}

/** Erases `&N`/`!N` on parameter type annotations of a `def`/`def-` parameter list. */
// local
function xanT21aEraseParams(ps: unknown, ntmap: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return xanT18cRevTail(acc, ps);
  } else {
    const p = head(ps);
    return xanT21aEraseParams(tail(ps), ntmap, cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(head(p), cons(xanT21aEraseNtType(head(tail(p)), ntmap), tail(tail(p))))
          : p
      ),
      acc
    ));
  }
}

/** Erases `&N`/`!N` in a `def`/`def-` return type annotation (if `-> RetType` is present). */
// local
function xanT21aEraseRet(rest: unknown, ntmap: unknown): unknown {
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    al_equal(stringDowncase(al_str(head(rest))), "->") &&
    pairp(tail(rest)))) {
    return cons(head(rest), cons(xanT21aEraseNtType(head(tail(rest)), ntmap), tail(tail(rest))));
  } else {
    return rest;
  }
}

/** Applies `&N`/`!N` erasure to a single non-newtype form when declared newtypes exist in scope. */
// local
function xanT21aEraseForm(f: unknown, ntmap: unknown): unknown {
  if ((al_len(ntmap) === 0n)) {
    return f;
  } else if ((!(pairp(f) &&
    al_truthy(xanProperListP(f)) &&
    symbolp(head(f)) &&
    (!(head(f) === null)) &&
    pairp(tail(f))))) {
    return f;
  } else {
    const h = stringDowncase(al_str(head(f)));
    if (((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) &&
      pairp(tail(tail(f))))) {
      return cons(
        head(f),
        cons(
          head(tail(f)),
          cons(xanT21aEraseParams(nth(2n, f), ntmap, null), xanT21aEraseRet(tail(tail(tail(f))), ntmap))
        )
      );
    } else {
      return f;
    }
  }
}

/** Collects declared `struct`/`defstruct`/`data` names into `sdmap` (`low -> sym`) and 0-arity `type` aliases into `amap` (`low -> target`) for one scope. */
// local
function xanT21aCollectTypeEnv(forms: unknown, aliases: unknown, sdmap: unknown, amap: unknown): unknown {
  if ((!pairp(forms))) {
    return cons(sdmap, amap);
  } else {
    const f = head(forms);
    if ((al_truthy(xanT21aRawHeadP(f, aliases)) || al_truthy(xanT21aCarrierP(f)))) {
      return xanT21aCollectTypeEnv(tail(forms), aliases, sdmap, amap);
    } else if ((pairp(f) && al_truthy(xanProperListP(f)) && symbolp(head(f)) && pairp(tail(f)))) {
      const h = stringDowncase(al_str(head(f)));
      const hdr = head(tail(f));
      if ((al_equal(h, "struct") || al_equal(h, "defstruct") || al_equal(h, "data"))) {
        const nm = (pairp(hdr) ? head(hdr) : hdr);
        return xanT21aCollectTypeEnv(tail(forms), aliases, ((symbolp(nm) && (!(nm === null))) ? mapPut(sdmap, stringDowncase(al_str(nm)), nm) : sdmap), amap);
      } else if ((al_equal(h, "type") && (xanProperListLen(f) === 3n) && symbolp(hdr) && (!(hdr === null)))) {
        return xanT21aCollectTypeEnv(tail(forms), aliases, sdmap, mapPut(amap, stringDowncase(al_str(hdr)), nth(2n, f)));
      } else {
        return xanT21aCollectTypeEnv(tail(forms), aliases, sdmap, amap);
      }
    } else {
      return xanT21aCollectTypeEnv(tail(forms), aliases, sdmap, amap);
    }
  }
}

/**
 * First pass over one scope (top-level or module body): parses and validates every newtype/carrier, returning
 * `(cons t (vec ntmap order parsed-by-pos))` where `ntmap` maps lowercase name -> parsed decl vec.
 */
// local
function xanT21aCollectScope(forms: unknown, aliases: unknown, ntmap: unknown, order: unknown): XanRespair {
  if ((!pairp(forms))) {
    return cons(true, [ntmap, reverse(order)]);
  } else {
    const f = head(forms);
    if ((al_truthy(xanT21aRawHeadP(f, aliases)) || al_truthy(xanT21aCarrierP(f)))) {
      return xanLetOk(
        d(xanT21aParseDecl(f))(),
        (() => {
          const nlow = stringDowncase(al_str(al_at(d, 0n)));
          return xanT21aCollectScope(tail(forms), aliases, mapPut(ntmap, nlow, d), cons(nlow, order));
        })()
      );
    } else {
      return xanT21aCollectScope(tail(forms), aliases, ntmap, order);
    }
  }
}

/**
 * Second pass over one scope: replaces each newtype/carrier with its synthesized `(type ...)` + helper forms,
 * erases `&N`/`!N` on sibling defs, and recursively desugars `(module ...)` bodies.
 */
// local
function xanT21aRewriteScope(forms: unknown, aliases: unknown, ntmap: unknown, rbmap: unknown, sdmap: unknown, amap: unknown, acc: unknown): XanRespair {
  if ((!pairp(forms))) {
    return cons(true, reverse(acc));
  } else {
    const f = head(forms);
    if ((al_truthy(xanT21aRawHeadP(f, aliases)) || al_truthy(xanT21aCarrierP(f)))) {
      return xanLetOk(
        d(xanT21aParseDecl(f))(),
        (() => {
          const nlow = stringDowncase(al_str(al_at(d, 0n)));
          const rb = (rbmap.get(nlow) ?? null);
          return xanLetOk(
            (emitted(xanT21aSynthOne(d, rb, sdmap, amap)))(),
            xanT21aRewriteScope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, xanRevAppend(emitted, acc))
          );
        })()
      );
    } else if ((pairp(f) && al_truthy(xanProperListP(f)) && al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      return xanLetOk(
        (mb2(xanT21aDesugarScope(tail(tail(f)), xanT21aMacroAliases(tail(tail(f)), aliases))))(),
        xanT21aRewriteScope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, cons(cons(sym("module"), cons(head(tail(f)), mb2)), acc))
      );
    } else if ((pairp(f) &&
      al_truthy(xanProperListP(f)) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "__xa_newtype_meta"))) {
      return xanT21aRewriteScope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, acc);
    } else {
      return xanT21aRewriteScope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, cons(xanT21aEraseForm(f, ntmap), acc));
    }
  }
}

/** Desugars all newtype declarations and carriers in one scope (top-level or module body). */
// local
function xanT21aDesugarScope(forms: unknown, aliases: unknown): XanRespair {
  const tenv = xanT21aCollectTypeEnv(forms, aliases, new Map(), new Map());
  return xanLetOk(
    (col(xanT21aCollectScope(forms, aliases, new Map(), null)))(rbmap(xanT21aCheckCycles(al_at(col, 1n), al_at(col, 0n), new Map()))),
    xanT21aRewriteScope(forms, aliases, al_at(col, 0n), rbmap, head(tenv), tail(tenv), null)
  );
}

/** True when a resolved newtype base is `bool` or `(? bool)`, whose erased helpers perform no runtime validation. */
// local
function xanT21aBoolBaseP(rb: unknown): boolean {
  if ((symbolp(rb) && (!(rb === null)))) {
    const s = stringDowncase(al_str(rb));
    return (al_equal(s, "bool") || al_equal(s, "boolean"));
  } else if ((pairp(rb) &&
    al_truthy(xanProperListP(rb)) &&
    (xanProperListLen(rb) === 2n) &&
    symbolp(head(rb)) &&
    al_equal(stringDowncase(al_str(head(rb))), "?") &&
    symbolp(head(tail(rb))) &&
    (!(head(tail(rb)) === null)))) {
    const s = stringDowncase(al_str(head(tail(rb))));
    return (al_equal(s, "bool") || al_equal(s, "boolean"));
  } else {
    return null;
  }
}

/** True if any form in `stk` mentions the internal `__xan_nt_bool_id` marker (forbidden in user source). */
// local
function xanT21aUsesBoolIdP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else if (al_eq(head(stk), sym("__xan_nt_bool_id"))) {
    return true;
  } else if (pairp(head(stk))) {
    return xanT21aUsesBoolIdP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else {
    return xanT21aUsesBoolIdP(tail(stk));
  }
}

/** Top-level Wave-T21 Pillar A desugar pass for alien-verify: fast-paths when no newtype or carrier is present. */
export function xanT21aDesugar(forms: unknown): XanRespair {
  if (al_truthy(xanT21aUsesBoolIdP(forms))) {
    return cons(null, "Reserved internal form __xan_nt_bool_id is not allowed in user code");
  } else {
    const aliases = xanT21aMacroAliases(forms, new Map());
    if ((!(al_truthy(xanT21aPresentP(forms, aliases))))) {
      return cons(true, forms);
    } else {
      return xanT21aDesugarScope(forms, aliases);
    }
  }
}

/**
 * Lowercase names (module-qualified `mod/name` inside a module body) of the non-generic newtypes over a scalar the
 * trait desugar models exactly (`i64`, `int`, `bool`, `str`, refined or not). Wave-T9C admits these as impl types:
 * each keeps its own nominal receiver key, while every value stays the erased base in the verification conditions.
 */
export function xanT21aNominalScalars(forms: unknown): ReadonlyMap<string, boolean> {
  return xanT21aNominalLoop(forms, xanT21aMacroAliases(forms, new Map()), "", new Map());
}

/** Scope walk of `xan-t21a-nominal-scalars`: `pfx` is `""` at top level and `"mod/"` inside a module body. */
// local
function xanT21aNominalLoop(forms: unknown, aliases: unknown, pfx: string, acc: unknown): ReadonlyMap<string, boolean> {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    return xanT21aNominalLoop(tail(forms), aliases, pfx, ((al_truthy(xanT21aRawHeadP(f, aliases)) || al_truthy(xanT21aCarrierP(f))) ? (() => {
      const r = xanT21aParseDecl(f);
      if ((al_truthy(head(r)) &&
        (al_at(tail(r), 1n) === null) &&
        al_truthy(xanT21aScalarBaseP(xanT21aUnrefine(al_at(tail(r), 3n)))))) {
        return mapPut(acc, (pfx + stringDowncase(al_str(al_at(tail(r), 0n)))), true);
      } else {
        return acc;
      }
    })() : ((pairp(f) &&
      al_truthy(xanProperListP(f)) &&
      al_eq(head(f), sym("module")) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      (!(head(tail(f)) === null))) ? xanT21aNominalLoop(tail(tail(f)), xanT21aMacroAliases(tail(tail(f)), aliases), (stringDowncase(al_str(head(tail(f)))) + "/"), acc) : acc)));
  }
}

/** True for an unrefined base the trait desugar models exactly as a scalar. */
// local
function xanT21aScalarBaseP(b: unknown): boolean {
  return (
    symbolp(b)
      ? (
        (!(b === null))
          ? (() => {
            const s = stringDowncase(al_str(b));
            return (
              al_equal(s, "i64") ||
              (
                al_equal(s, "int") ||
                (
                  al_equal(s, "fixnum") ||
                  (
                    al_equal(s, "bool") ||
                    (al_equal(s, "boolean") || (al_equal(s, "str") || al_equal(s, "string")))
                  )
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

