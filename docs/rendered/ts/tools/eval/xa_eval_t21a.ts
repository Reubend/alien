// [Alien pure view (ts) | 213 fns, 0 structs | 1 effectful]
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
function al_int(x: any): any { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Unforgeable marker function tagging the base type of a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`. */
export function xaeT21aNtbaseTag(): unknown {
  return null;
}

/** True when `x` is a carrier base wrapper `(<xae-t21a-ntbase-tag> Base)`. */
export function xaeT21aNtbaseP(x: unknown): boolean {
  return (
    pairp(x) &&
    (al_eq(head(x), xaeT21aNtbaseTag) && (pairp(tail(x)) && al_bool((tail(tail(x)) === null))))
  );
}

/** True when a struct field-spec list `r2` is a single newtype carrier field `((field (<tag> Base)))`. */
export function xaeT21aCarrierR2P(r2: unknown): boolean {
  return (
    pairp(r2)
      ? (
        (tail(r2) === null)
          ? (() => {
            const f0 = head(r2);
            return (
              pairp(f0)
                ? (
                  symbolp(head(f0))
                    ? (
                      (!(head(f0) === null))
                        ? (pairp(tail(f0)) ? ((tail(tail(f0)) === null) ? xaeT21aNtbaseP(head(tail(f0))) : null) : null)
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
  );
}

/** True when `args` of a `(struct ...)` form is a desugared newtype carrier `(Hdr (field (<tag> Base)))`. */
export function xaeT21aCarrierArgsP(args: unknown): boolean {
  return (pairp(args) ? xaeT21aCarrierR2P(tail(args)) : null);
}

/** True when top-level form `f` is a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`. */
export function xaeT21aCarrierP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            (!(head(f) === null))
              ? (al_equal(stringDowncase(al_str(head(f))), "struct") ? xaeT21aCarrierArgsP(tail(f)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Unwrap a carrier field list `((field (<tag> Base)))` to `((field Base))` for generic struct field readers. */
export function xaeT21aUnwrapCarrierR2(r2: unknown): unknown {
  const f0 = head(r2);
  return [[head(f0), head(tail(head(tail(f0))))]];
}

/** Record newtype base metadata into `smap` during type prescanning when `f` is a desugared newtype carrier. */
export function xaeT21aPrescanCarrier(f: unknown, nm: string, tps: unknown, smap: unknown): unknown {
  if ((!al_truthy(xaeT21aCarrierP(f)))) {
    return smap;
  } else {
    const f0 = nth(2n, f);
    const field = head(f0);
    const base = head(tail(head(tail(f0))));
    const prev = al_map_get_or(smap, sym("__nt_names"), null);
    return mapPut(mapPut(smap, stringToSymbol(("__nt_base:" + nm)), [tps, base, field]), sym("__nt_names"), cons(nm, prev));
  }
}

/** Rejects non-symbols, booleans, keywords, `!`-prefixed names, reader forms, and internal prefixes. */
// local
function xaeT21aValidSymP(s: unknown): boolean {
  if (((symbolp(s) === null) || (s === null) || al_eq(s, true))) {
    return null;
  } else {
    const low = stringDowncase(al_str(s));
    const n = al_len(low);
    if ((n === 0n)) {
      return null;
    } else if ((al_equal(low, "nil") || al_equal(low, "t"))) {
      return null;
    } else if (((al_at(low, 0n) === 58n) || (al_at(low, 0n) === 33n))) {
      return null;
    } else if ((al_equal(low, "&rest") ||
      al_equal(low, "quote") ||
      al_equal(low, "quasiquote") ||
      al_equal(low, "unquote") ||
      al_equal(low, "unquote-splicing"))) {
      return null;
    } else if ((al_truthy(xaeStrPfxP(low, "__xa_")) ||
      al_truthy(xaeStrPfxP(low, "__xam_")) ||
      al_truthy(xaeStrPfxP(low, "xa-std-")))) {
      return null;
    } else {
      return true;
    }
  }
}

/** Restricts `xae-t21a-valid-sym-p` to unqualified local binder names (no `/`). */
// local
function xaeT21aValidBinderP(s: unknown): boolean {
  return (al_truthy(xaeT21aValidSymP(s)) ? al_bool((stringFind(al_str(s), "/", 0n) < 0n)) : null);
}

/** Legal user type or type-parameter identifier: excludes builtins, `_`, and declaration keywords. */
// local
function xaeT21aValidTypeIdentP(s: unknown): boolean {
  return (
    al_truthy(xaeT21aValidBinderP(s))
      ? (() => {
        const low = stringDowncase(al_str(s));
        return (
          al_bool((stringFind(low, "|", 0n) >= 0n)) ||
          al_bool((stringFind(
            "|any|t|nil|_|?|or|tuple|future|i64|int|num|number|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|strbuf|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|defstruct|data|type|newtype|trait|impl|record|dyn|pack-dyn|module|import|export|",
            ("|" + low + "|"),
            0n
          ) < 0n))
        );
      })()
      : null
  );
}

/** Legal `!e` effect parameter in a newtype header (excludes capabilities, `!pure`, `!unique`, and FBIP bases). */
// local
function xaeT21aValidEffParamP(s: unknown): boolean {
  return (
    symbolp(s)
      ? (
        (!(s === null))
          ? (
            (!(al_eq(s, true)))
              ? (() => {
                const low = stringDowncase(al_str(s));
                const n = al_len(low);
                return (
                  (n > 1n)
                    ? (
                      (al_at(low, 0n) === 33n)
                        ? (
                          (stringFind(low, "/", 0n) < 0n)
                            ? (() => {
                              const tail_2 = al_sub(low, 1n, n);
                              return (
                                (!(al_equal(tail_2, "pure")))
                                  ? (
                                    (!(al_equal(tail_2, "unique")))
                                      ? (
                                        (!al_truthy(xaeCapNameValidP(tail_2)))
                                          ? (
                                            (!al_truthy(xaeTypeFbipBaseP(tail_2)))
                                              ? (
                                                (!(al_equal(tail_2, "record")))
                                                  ? ((!(al_equal(tail_2, "strbuf"))) ? xaeT21aValidBinderP(stringToSymbol(tail_2)) : null)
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
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Legal base-type symbol: plain or qualified non-reserved symbols, or `!`-prefixed valid symbols (rejecting `!nil`, `!123`). */
// local
function xaeT21aValidTypeSymP(s: unknown): boolean {
  return (
    symbolp(s)
      ? (
        (!(s === null))
          ? (
            (!(al_eq(s, true)))
              ? (() => {
                const low = stringDowncase(al_str(s));
                const n = al_len(low);
                return (
                  (n > 0n)
                    ? (
                      (!(al_equal(low, "_")))
                        ? (
                          (!(al_at(low, 0n) === 47n))
                            ? (
                              (!(al_at(low, al_wrap((n - 1n))) === 47n))
                                ? (
                                  (al_at(low, 0n) === 33n)
                                    ? (
                                      (n > 1n)
                                        ? (() => {
                                          const base = al_sub(low, 1n, n);
                                          const p = tryParseLisp(base);
                                          return (
                                            (!(al_equal(base, "_")))
                                              ? (
                                                (!(al_at(base, 0n) === 47n))
                                                  ? (
                                                    al_eq(al_at(p, 0n), sym("ok"))
                                                      ? (al_equal(al_at(p, 1n), [stringToSymbol(base)]) ? xaeT21aValidSymP(stringToSymbol(base)) : null)
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          );
                                        })()
                                        : null
                                    )
                                    : xaeT21aValidSymP(s)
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
  );
}

/** Validates newtype header parameters and rejects duplicates (case-insensitively, including the type name). */
// local
function xaeT21aCheckTparams(ps: unknown, seen: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const tp = head(ps);
    const ok = al_or(xaeT21aValidTypeIdentP(tp), () => xaeT21aValidEffParamP(tp));
    const low = (
      al_truthy(ok)
        ? stringDowncase(al_str(tp))
        : xaeRaise(("newtype: invalid type parameter " + xaeFormatSexp(tp)))
    );
    if (seen.has(low)) {
      return xaeRaise(("newtype: duplicate type parameter " + xaeFormatSexp(tp)));
    } else {
      return xaeT21aCheckTparams(tail(ps), mapPut(seen, low, true), cons(low, acc));
    }
  }
}

/** Validates a newtype header (`Name` or `(Name tp1 ...)`), returning the list of lowercased parameter names. */
// local
function xaeT21aCheckHdr(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    if (al_truthy(xaeT21aValidTypeIdentP(hdr))) {
      return null;
    } else {
      return xaeRaise(("newtype: invalid type name " + xaeFormatSexp(hdr)));
    }
  } else if ((pairp(hdr) && al_truthy(xaeProperListP(hdr)) && al_truthy(xaeT21aValidTypeIdentP(head(hdr))))) {
    if (pairp(tail(hdr))) {
      return xaeT21aCheckTparams(tail(hdr), mapPut(new Map(), stringDowncase(al_str(head(hdr))), true), null);
    } else {
      return xaeRaise(("newtype: generic type header expects at least 1 type parameter " + xaeFormatSexp(hdr)));
    }
  } else {
    return xaeRaise(("newtype: invalid type header " + xaeFormatSexp(hdr)));
  }
}

/** Raises message 17 if any symbol inside a vector length expression names a header type parameter in `tpset`. */
// local
function xaeT21aChkLenExpr(e: unknown, tpset: unknown): boolean {
  if ((symbolp(e) && (!(e === null)))) {
    const low = stringDowncase(al_str(e));
    if (tpset.has(low)) {
      return xaeRaise(("newtype: length parameter " + low + " is not supported in a newtype header"));
    } else {
      return true;
    }
  } else if (pairp(e)) {
    xaeT21aChkLenExpr(head(e), tpset);
    return xaeT21aChkLenExpr(tail(e), tpset);
  } else {
    return true;
  }
}

/** Recursively scans a newtype base type for any header type parameter used as a vector length index (message 17). */
// local
function xaeT21aChkNoLenParam(ty: unknown, tpset: unknown): boolean {
  if ((!(pairp(ty) && al_truthy(xaeProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null))))) {
    return true;
  } else {
    const hs = xaeUnbangTypeStr(head(ty));
    const args = tail(ty);
    const n = xaeProperListLenLoop(args, 0n);
    if (((al_equal(hs, "vec") || al_equal(hs, "vector")) && (n === 2n))) {
      xaeT21aChkNoLenParam(head(args), tpset);
      return xaeT21aChkLenExpr(head(tail(args)), tpset);
    } else if ((al_truthy(xaeTypedVecHeadP(hs)) && (n === 1n))) {
      return xaeT21aChkLenExpr(head(args), tpset);
    } else {
      return xaeT21aChkNoLenList(args, tpset);
    }
  }
}

/** Helper walking child type expressions for `xae-t21a-chk-no-len-param`. */
// local
function xaeT21aChkNoLenList(xs: unknown, tpset: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else {
    xaeT21aChkNoLenParam(head(xs), tpset);
    return xaeT21aChkNoLenList(tail(xs), tpset);
  }
}

/** Validates a `(newtype Hdr Base [field])` form (messages 1-8 and 17) and emits `(struct Hdr (field (<tag> Base)))`. */
// local
function xaeT21aDesugarOne(f: unknown): unknown {
  if (((!al_truthy(xaeProperListP(f))) || (!pairp(tail(f))) || (!pairp(tail(tail(f)))))) {
    return xaeRaise("newtype: expected (newtype Name BaseType [field-name])");
  } else {
    const hdr = head(tail(f));
    const base = nth(2n, f);
    const rest = tail(tail(tail(f)));
    const tps = xaeT21aCheckHdr(hdr);
    const _bt = (
      (al_truthy(xaeT21aValidTypeSymP(base)) ||
        (pairp(base) &&
          al_truthy(xaeProperListP(base)) &&
          al_truthy(xaeT21aValidTypeSymP(head(base))) &&
          pairp(tail(base))))
        ? true
        : xaeRaise(("newtype: invalid base type " + xaeFormatSexp(base)))
    );
    const field = ((rest === null) ? sym("val") : ((pairp(rest) && (tail(rest) === null)) ? (() => {
      const fn = head(rest);
      if ((al_truthy(xaeT21aValidBinderP(fn)) &&
        (!(al_equal(al_str(fn), "_"))) &&
        (!(al_equal(stringDowncase(al_str(fn)), "p"))))) {
        return fn;
      } else {
        return xaeRaise(("newtype: invalid field name " + xaeFormatSexp(fn)));
      }
    })() : xaeRaise("newtype: expected (newtype Name BaseType [field-name])")));
    const _nl = ((tps === null) ? true : xaeT21aChkNoLenParam(base, xaeTparamSet(tps, new Map())));
    return [sym("struct"), hdr, [field, [xaeT21aNtbaseTag, base]]];
  }
}

/** True when `hd` names `newtype`, `macros/newtype`, or `<alias>/newtype` for an active `macros` alias in `maliases`. */
// local
function xaeT21aNewtypeHeadP(hd: unknown, maliases: unknown): boolean {
  return (
    symbolp(hd)
      ? (
        (!(hd === null))
          ? (() => {
            const s = stringDowncase(al_str(hd));
            return (
              al_equal(s, "newtype") ||
              (
                al_bool((al_len(s) > 8n)) &&
                (
                  al_equal(al_sub(s, al_wrap((al_len(s) - 8n)), al_len(s)), "/newtype") &&
                  al_bool(maliases.has(al_sub(s, 0n, al_wrap((al_len(s) - 8n)))))
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/** True when `forms` defines an explicit `(module macros ...)` declaration. */
// local
function xaeT21aHasMacrosModP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (!(head(f) === null)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      (!(head(tail(f)) === null)) &&
      al_equal(stringDowncase(al_str(head(tail(f)))), "macros"))) {
      return true;
    } else {
      return xaeT21aHasMacrosModP(tail(forms));
    }
  }
}

/** Extract the `:as` alias from an `(import macros ...)` form, returning `(is-macros-import . alias-or-nil)`. */
// local
function xaeT21aParseMacrosImport(f: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    (!(head(f) === null)) &&
    al_equal(stringDowncase(al_str(head(f))), "import") &&
    pairp(tail(f)) &&
    symbolp(head(tail(f))) &&
    (!(head(tail(f)) === null)) &&
    al_equal(stringDowncase(al_str(head(tail(f)))), "macros") &&
    al_truthy(xaeProperListP(f)))) {
    return cons(true, xaeT21aFindAsAlias(tail(tail(f))));
  } else {
    return cons(null, null);
  }
}

/** Scan import option list for `:as <sym>` and return the lowercased alias string or nil. */
// local
function xaeT21aFindAsAlias(opts: unknown): unknown {
  if ((!pairp(opts))) {
    return null;
  } else if ((symbolp(head(opts)) &&
    (!(head(opts) === null)) &&
    al_equal(stringDowncase(al_str(head(opts))), ":as") &&
    pairp(tail(opts)) &&
    symbolp(head(tail(opts))) &&
    (!(head(tail(opts)) === null)))) {
    return stringDowncase(al_str(head(tail(opts))));
  } else {
    return xaeT21aFindAsAlias(tail(opts));
  }
}

/** Walk `let`/`let*`/`par-let` binding initializers (skipping binding pair heads like `(newtype 5)`) for `xae-t21a-chk-nested`. */
// local
function xaeT21aChkNestedBnds(bnds: unknown, maliases: unknown): boolean {
  if ((!pairp(bnds))) {
    return true;
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)))) {
      xaeT21aChkNestedList(tail(b), maliases);
    } else {
      true;
    }
    return xaeT21aChkNestedBnds(tail(bnds), maliases);
  }
}

/**
 * Reject any nested `(newtype Name Base ...)` declaration (2+ args) in expression position (message 9),
 * while allowing binders, parameters, and 1-arg forms named `newtype`.
 */
// local
function xaeT21aChkNested(e: unknown, maliases: unknown): boolean {
  if ((!pairp(e))) {
    return true;
  } else {
    const hd = head(e);
    if ((symbolp(hd) && (!(hd === null)))) {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") ||
        al_equal(hn, "quasiquote") ||
        al_equal(hn, "__xa_vec_lit") ||
        al_equal(hn, "defmacro") ||
        al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type"))) {
        return true;
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        pairp(tail(e)) &&
        pairp(tail(tail(e))))) {
        return xaeT21aChkNestedList(tail(tail(tail(e))), maliases);
      } else if ((al_equal(hn, "lambda") && pairp(tail(e)))) {
        return xaeT21aChkNestedList(tail(tail(e)), maliases);
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(tail(e)))) {
        xaeT21aChkNestedBnds(head(tail(e)), maliases);
        return xaeT21aChkNestedList(tail(tail(e)), maliases);
      } else if ((al_truthy(xaeT21aNewtypeHeadP(hd, maliases)) && pairp(tail(e)) && pairp(tail(tail(e))))) {
        return xaeRaise("newtype: a newtype declaration is only allowed at top level or directly inside a module");
      } else {
        return xaeT21aChkNestedList(tail(e), maliases);
      }
    } else {
      xaeT21aChkNested(hd, maliases);
      return xaeT21aChkNestedList(tail(e), maliases);
    }
  }
}

/** Walk a list of sub-expressions for `xae-t21a-chk-nested`. */
// local
function xaeT21aChkNestedList(xs: unknown, maliases: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else {
    xaeT21aChkNested(head(xs), maliases);
    return xaeT21aChkNestedList(tail(xs), maliases);
  }
}

/** Desugar one scope's forms (top level or module body), returning `(values out-forms found-newtype-p)`. */
// local
function xaeT21aDesugarScope(forms: unknown, maliases: unknown, hasMm: boolean, inMod: boolean, acc: unknown, found: boolean): unknown {
  if ((!pairp(forms))) {
    return [reverse(acc), found];
  } else {
    const f = head(forms);
    if ((!pairp(f))) {
      return xaeT21aDesugarScope(tail(forms), maliases, hasMm, inMod, cons(f, acc), found);
    } else if (al_truthy(xaeT21aNewtypeHeadP(head(f), maliases))) {
      return xaeT21aDesugarScope(tail(forms), maliases, hasMm, inMod, cons(xaeT21aDesugarOne(f), acc), true);
    } else if (((!al_truthy(inMod)) &&
      symbolp(head(f)) &&
      (!(head(f) === null)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      al_truthy(xaeProperListP(f)))) {
      const [mbody, mfound] = xaeT21aDesugarScope(tail(tail(f)), mapPut(new Map(), "macros", true), hasMm, true, null, null);
      const mbody2 = ((al_truthy(mfound) && (!al_truthy(hasMm))) ? xaeT21aStripMacrosImports(mbody, null) : mbody);
      return xaeT21aDesugarScope(tail(forms), maliases, hasMm, inMod, cons(cons(head(f), cons(head(tail(f)), mbody2)), acc), (al_truthy(found) ? found : mfound));
    } else {
      const mi = xaeT21aParseMacrosImport(f);
      if (al_truthy(head(mi))) {
        const ma2 = ((tail(mi) === null) ? maliases : mapPut(maliases, tail(mi), true));
        return xaeT21aDesugarScope(tail(forms), ma2, hasMm, inMod, cons(f, acc), found);
      } else {
        xaeT21aChkNested(f, maliases);
        return xaeT21aDesugarScope(tail(forms), maliases, hasMm, inMod, cons(f, acc), found);
      }
    }
  }
}

/** Drop synthetic `(import macros ...)` directives when no `(module macros ...)` is defined and newtype was used. */
// local
function xaeT21aStripMacrosImports(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const mi = xaeT21aParseMacrosImport(head(forms));
    return xaeT21aStripMacrosImports(tail(forms), (al_truthy(head(mi)) ? acc : cons(head(forms), acc)));
  }
}

/** Entry point called by `xae-eval-program` to desugar compiler-native `newtype` declarations across top level and modules. */
export function xaeT21aDesugarForms(forms: unknown): unknown {
  const hasMm = xaeT21aHasMacrosModP(forms);
  const [out, found] = xaeT21aDesugarScope(forms, mapPut(new Map(), "macros", true), hasMm, null, null, null);
  if ((al_truthy(found) && (!al_truthy(hasMm)))) {
    return xaeT21aStripMacrosImports(out, null);
  } else {
    return out;
  }
}

/** Extract the base target newtype name of `ty` (unwrapping refinements, `!`, and type aliases), or nil if non-newtype. */
// local
function xaeT21aBaseTarget(ty: unknown, tpset: unknown, smap: unknown, depth: bigint): unknown {
  if ((depth > 32n)) {
    return null;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const s = xaeUnbangTypeStr(ty);
    if (tpset.has(s)) {
      return null;
    } else if (smap.has(stringToSymbol(("__nt_base:" + s)))) {
      return s;
    } else if ((!(xaeLookupAlias(s, smap) === null))) {
      const ar = xaeLookupAlias(s, smap);
      if ((al_at(ar, 0n) === null)) {
        return xaeT21aBaseTarget(al_at(ar, 1n), new Map(), smap, al_wrap((depth + 1n)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    const hs = xaeUnbangTypeStr(head(ty));
    if (smap.has(stringToSymbol(("__nt_base:" + hs)))) {
      return hs;
    } else if (al_truthy(xaeT12RefineP(ty, smap, tpset))) {
      return xaeT21aBaseTarget(head(ty), tpset, smap, al_wrap((depth + 1n)));
    } else if ((!(xaeLookupAlias(hs, smap) === null))) {
      const ar = xaeLookupAlias(hs, smap);
      return xaeT21aBaseTarget(al_at(ar, 1n), xaeTparamSet(al_at(ar, 0n), new Map()), smap, al_wrap((depth + 1n)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Slice an ordered cycle path starting at `target`, returning `("a" "b" ... "a")`. */
// local
function xaeT21aCycleSlice(path: XaeStrList, target: string): XaeStrList {
  if ((!pairp(path))) {
    return [target];
  } else if (al_equal(head(path), target)) {
    return append(path, [target]);
  } else {
    return xaeT21aCycleSlice(tail(path), target);
  }
}

/** True when `target` already appears in `path`. */
// local
function xaeT21aInPathP(path: XaeStrList, target: string): boolean {
  return (
    pairp(path)
      ? (al_equal(head(path), target) ? true : xaeT21aInPathP(tail(path), target))
      : null
  );
}

/** Follow newtype base links from `nm`, raising message 16 on any cycle. */
// local
function xaeT21aCheckOneCycle(nm: string, path: XaeStrList, smap: unknown): boolean {
  const rec = (smap.get(stringToSymbol(("__nt_base:" + nm))) ?? null);
  if ((rec === null)) {
    return true;
  } else {
    const tpset = xaeTparamSet(al_at(rec, 0n), new Map());
    const nxt = xaeT21aBaseTarget(al_at(rec, 1n), tpset, smap, 0n);
    if ((nxt === null)) {
      return true;
    } else if (al_truthy(xaeT21aInPathP(path, nxt))) {
      return xaeRaise(("newtype: cyclic newtype definition " + stringJoin(xaeT21aCycleSlice(path, nxt), " -> ")));
    } else {
      return xaeT21aCheckOneCycle(nxt, append(path, [nxt]), smap);
    }
  }
}

/**
 * True when a newtype's raw base (or chain target) is `!`-prefixed (affine newtype), following newtype chains with the
 * type aliases of each base expanded as the compiler expands them before it collects newtype bases.
 */
// local
function xaeT21aBaseAffineP(ty: unknown, tpset: unknown, smap: unknown, depth: bigint): boolean {
  if ((depth > 32n)) {
    return null;
  } else {
    const ex = xaeT21aUnwrapNt(xaeT21aTaExp(ty, tpset, new Map(), null, smap, 0n), tpset, smap);
    const hd = ((symbolp(ex) && (!(ex === null))) ? ex : ((pairp(ex) && symbolp(head(ex)) && (!(head(ex) === null))) ? head(ex) : null));
    const s = ((hd === null) ? "" : stringDowncase(al_str(hd)));
    if ((hd === null)) {
      return null;
    } else if (al_truthy(xaeSymBangP(hd))) {
      return true;
    } else if ((symbolp(ex) && tpset.has(s))) {
      return null;
    } else if (smap.has(stringToSymbol(("__nt_base:" + s)))) {
      const rec = (smap.get(stringToSymbol(("__nt_base:" + s))) ?? null);
      return xaeT21aBaseAffineP(al_at(rec, 1n), xaeTparamSet(al_at(rec, 0n), new Map()), smap, al_wrap((depth + 1n)));
    } else {
      return null;
    }
  }
}

/**
 * The nominal `N` for a `(struct N)` the alias expansion wrote for newtype `N`, unless the header parameters `tpset`
 * shadow `N`, as the compiler's `xa-ta-unwrap-nt` gives it back at every use site; any other type is unchanged.
 */
// local
function xaeT21aUnwrapNt(ty: unknown, tpset: unknown, smap: unknown): unknown {
  if ((pairp(ty) &&
    symbolp(head(ty)) &&
    al_equal(stringDowncase(al_str(head(ty))), "struct") &&
    pairp(tail(ty)) &&
    (tail(tail(ty)) === null) &&
    symbolp(head(tail(ty))) &&
    (!(head(tail(ty)) === null)))) {
    const s = stringDowncase(al_str(head(tail(ty))));
    if ((smap.has(stringToSymbol(("__nt_base:" + s))) && (!tpset.has(s)))) {
      return head(tail(ty));
    } else {
      return ty;
    }
  } else {
    return ty;
  }
}

/**
 * Type `ty` with its aliases expanded like the compiler's `xa-ta-exp-eval`: an alias becomes its target with the
 * (already expanded) arguments substituted (`sub`), the header parameters `tpset` shadow aliases, and inside an alias
 * body (`inbody`) a bare name of a 0-arity struct, ADT or newtype becomes the capture-free `(struct Name)`, which
 * `xae-t21a-unwrap-nt` turns back into a newtype, so an alias that names a newtype stands for that newtype.
 */
// local
function xaeT21aTaExp(ty: unknown, tpset: unknown, sub: unknown, inbody: boolean, smap: unknown, depth: bigint): unknown {
  if ((depth > 32n)) {
    return ty;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const s = stringDowncase(al_str(ty));
    const ar = ((sub.has(s) || tpset.has(s)) ? null : xaeLookupAlias(s, smap));
    if (sub.has(s)) {
      return (sub.get(s) ?? null);
    } else if (tpset.has(s)) {
      return ty;
    } else if (((!(ar === null)) && (al_at(ar, 0n) === null))) {
      return xaeT21aTaExp(al_at(ar, 1n), new Map(), new Map(), true, smap, al_wrap((depth + 1n)));
    } else if ((al_truthy(inbody) && (ar === null) && al_equal(xaeLookupTdeclArity(s, smap), 0n))) {
      return [sym("struct"), ty];
    } else {
      return ty;
    }
  } else if ((pairp(ty) && al_truthy(xaeProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    const hs = stringDowncase(al_str(head(ty)));
    if ((al_equal(hs, "struct") || al_equal(hs, "quote"))) {
      return ty;
    } else {
      const ar = xaeLookupAlias(hs, smap);
      const args = xaeT21aTaExpList(tail(ty), tpset, sub, inbody, smap, depth, null);
      if (((!(ar === null)) &&
        (xaeProperListLenLoop(al_at(ar, 0n), 0n) === xaeProperListLenLoop(args, 0n)))) {
        return xaeT21aTaExp(al_at(ar, 1n), new Map(), xaeT15rZipMap(al_at(ar, 0n), args, new Map()), true, smap, al_wrap((depth + 1n)));
      } else {
        return cons(head(ty), args);
      }
    }
  } else {
    return ty;
  }
}

/** Each element of type list `ts` expanded by `xae-t21a-ta-exp`, in order. */
// local
function xaeT21aTaExpList(ts: unknown, tpset: unknown, sub: unknown, inbody: boolean, smap: unknown, depth: bigint, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return reverse(acc);
  } else {
    return xaeT21aTaExpList(tail(ts), tpset, sub, inbody, smap, depth, cons(xaeT21aTaExp(head(ts), tpset, sub, inbody, smap, al_wrap((depth + 1n))), acc));
  }
}

/** Compute and memoize the erased runtime descriptor `__nt_erased:<nm>` for one newtype (after cycle checks). */
// local
function xaeT21aEraseOne(nm: string, smap: unknown): unknown {
  const ek = stringToSymbol(("__nt_erased:" + nm));
  if (smap.has(ek)) {
    return smap;
  } else {
    const rec = (smap.get(stringToSymbol(("__nt_base:" + nm))) ?? null);
    if ((rec === null)) {
      return smap;
    } else {
      const tpset = xaeTparamSet(al_at(rec, 0n), new Map());
      const base = al_at(rec, 1n);
      const nxt = xaeT21aBaseTarget(base, tpset, smap, 0n);
      const sm1 = ((nxt === null) ? smap : xaeT21aEraseOne(nxt, smap));
      const pt = xaeNormType(base, tpset, sm1);
      const aff = xaeT21aBaseAffineP(base, tpset, sm1, 0n);
      return mapPut(mapPut(sm1, ek, pt), stringToSymbol(("__nt_affine:" + nm)), aff);
    }
  }
}

/** Check all prescanned newtypes for cycles (message 16) and populate `__nt_erased:<n>` and `__nt_affine:<n>`. */
export function xaeT21aFinalizePrescan(ntNames: unknown, smap: unknown): unknown {
  if ((ntNames === null)) {
    return smap;
  } else {
    const _chk = xaeT21aCheckCyclesAll(ntNames, smap);
    return xaeT21aEraseAll(ntNames, smap);
  }
}

/** Helper running cycle detection over all prescanned newtype names. */
// local
function xaeT21aCheckCyclesAll(nms: unknown, smap: unknown): boolean {
  if ((!pairp(nms))) {
    return true;
  } else {
    xaeT21aCheckOneCycle(head(nms), [head(nms)], smap);
    return xaeT21aCheckCyclesAll(tail(nms), smap);
  }
}

/** Helper computing erased runtime descriptors for all prescanned newtype names. */
// local
function xaeT21aEraseAll(nms: unknown, smap: unknown): unknown {
  if ((!pairp(nms))) {
    return smap;
  } else {
    return xaeT21aEraseAll(tail(nms), xaeT21aEraseOne(head(nms), smap));
  }
}

/** True when `x` is a `&`-prefixed borrow type symbol (`&Buf`, `&Ids`), excluding `&rest` and `&open`. */
export function xaeT21aSymAmpP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (() => {
            const s = stringDowncase(al_str(x));
            return (
              al_bool((al_len(s) > 1n)) &&
              (
                al_bool((al_at(s, 0n) === 38n)) &&
                (al_bool((!(al_equal(s, "&rest")))) && al_bool((!(al_equal(s, "&open")))))
              )
            );
          })()
          : null
      )
      : null
  );
}

/** True when `hd` is a `!`- or `&`-prefixed symbol whose tail names a declared newtype in `smap`. */
export function xaeT21aQualNtHeadP(hd: unknown, smap: unknown): boolean {
  return (
    al_truthy(al_or(xaeSymBangP(hd), () => xaeT21aSymAmpP(hd)))
      ? (() => {
        const s = stringDowncase(al_str(hd));
        return (
          al_bool((al_len(s) > 1n)) &&
          al_bool(smap.has(stringToSymbol(("__nt_erased:" + al_sub(s, 1n, al_len(s))))))
        );
      })()
      : null
  );
}

/** Human-readable erased base name of declared newtype `nm` in `smap` for diagnostics 14 and 15. */
export function xaeT21aErasedName(nm: string, smap: unknown): string {
  const pt = (smap.get(stringToSymbol(("__nt_erased:" + nm))) ?? null);
  if (al_equal(pt, 1n)) {
    return "i64";
  } else if (al_equal(pt, 0n)) {
    return "any";
  } else if (pairp(pt)) {
    if (al_truthy(xaeOrPtP(pt))) {
      return "or";
    } else if (al_truthy(xaeOptPtP(pt))) {
      return "?";
    } else {
      return al_str(head(pt));
    }
  } else if (stringp(pt)) {
    if (al_truthy(xaeStrPfxP(pt, "opt:"))) {
      return ("(? " + al_sub(pt, 4n, al_len(pt)) + ")");
    } else if (al_truthy(xaeStrPfxP(pt, "tup:"))) {
      return "tuple";
    } else if (al_truthy(xaeStrPfxP(pt, "sym:"))) {
      return ("'" + al_sub(pt, 4n, al_len(pt)));
    } else {
      return pt;
    }
  } else {
    return "any";
  }
}

/** Raise diagnostic 14 (`!N`) or 15 (`&N`) when newtype `tail` does not erase to an FBIP container base. */
// local
function xaeT21aRaiseBadQual(isAmp: boolean, tail_2: string, smap: unknown): unknown {
  const bn = xaeT21aErasedName(tail_2, smap);
  if (al_truthy(isAmp)) {
    return xaeRaise(("Type error: &" + tail_2 + " is not a borrow type: newtype " + tail_2 + " erases to " + bn + ", which has no borrowed form"));
  } else {
    return xaeRaise(("Type error: !" + tail_2 + " is not a unique type: newtype " + tail_2 + " erases to " + bn + ", which has no unique form"));
  }
}

/** Validate a bare `!N` or `&N` newtype annotation, enforcing FBIP base eligibility, top-level placement, and 0-arity. */
export function xaeT21aValidateQualSym(isAmp: boolean, tail_2: string, smap: unknown, intarg: unknown): boolean {
  if (((!al_truthy(isAmp)) && al_truthy(intarg))) {
    return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level");
  } else if ((al_truthy(isAmp) && al_truthy(intarg))) {
    return xaeRaise(("Type error: unknown type &" + tail_2));
  } else if ((!(al_truthy(xaeT21aQualNtOkP(isAmp, tail_2, smap))))) {
    return xaeT21aRaiseBadQual(isAmp, tail_2, smap);
  } else {
    const ar = xaeLookupTdeclArity(tail_2, smap);
    if (((!(ar === null)) && (ar === 0n))) {
      return true;
    } else {
      return xaeRaise(("Type error: type " + tail_2 + " expects " + al_str(ar) + ((ar === 1n) ? " type argument, got 0" : " type arguments, got 0")));
    }
  }
}

/** Validate a parameterized `(!N a ...)` or `(&N a ...)` newtype annotation, enforcing FBIP base, arity, and args. */
export function xaeT21aValidateQualApp(isAmp: boolean, tail_2: string, args: unknown, smap: unknown, tpset: unknown, effset: unknown, intarg: unknown): boolean {
  if (((!al_truthy(isAmp)) && al_truthy(intarg))) {
    return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level");
  } else if ((al_truthy(isAmp) && al_truthy(intarg))) {
    return xaeRaise(("Type error: unknown parameterized type &" + tail_2));
  } else if ((!(al_truthy(xaeT21aQualNtOkP(isAmp, tail_2, smap))))) {
    return xaeT21aRaiseBadQual(isAmp, tail_2, smap);
  } else {
    const ar = xaeLookupTdeclArity(tail_2, smap);
    const n = xaeProperListLenLoop(args, 0n);
    if (((ar === null) || (!(n === ar)))) {
      return xaeRaise(("Type error: type " + tail_2 + " expects " + al_str(ar) + ((ar === 1n) ? " type argument, got " : " type arguments, got ") + al_str(n)));
    } else {
      return xaeValidateTargListPos(args, xaeLookupTdeclParams(tail_2, smap), null, tail_2, smap, tpset, effset);
    }
  }
}

/** Rewrite a `!`- or `&`-prefixed type symbol inside a module, qualifying non-builtin user newtype names. */
export function xaeT21aModRwQualSym(texpr: unknown, tpset: unknown, env: unknown): unknown {
  const s = al_str(texpr);
  const low = stringDowncase(s);
  const n = al_len(s);
  if (((n <= 1n) || tpset.has(low))) {
    return texpr;
  } else {
    const pfx = al_sub(s, 0n, 1n);
    const tail_2 = al_sub(s, 1n, n);
    const tlow = al_sub(low, 1n, n);
    if ((al_truthy(xaeTypeFbipBaseP(tlow)) ||
      al_equal(tlow, "record") ||
      al_equal(tlow, "strbuf") ||
      al_equal(tlow, "rest") ||
      al_equal(tlow, "open") ||
      al_equal(tlow, "pure") ||
      al_truthy(xaeCapNameValidP(tlow)))) {
      return texpr;
    } else {
      const rw = xaeModRwSym(stringToSymbol(tail_2), tpset, true, env);
      if (al_equal(stringDowncase(al_str(rw)), tlow)) {
        return texpr;
      } else {
        return stringToSymbol((pfx + al_str(rw)));
      }
    }
  }
}

/** Extract a let/let* typed binding variable while permitting `!N` / `(!N ...)` newtypes validated by `smap`. */
export function xaeT21aExtractBindLhs(lhs: unknown, smap: unknown): unknown {
  if (symbolp(lhs)) {
    return lhs;
  } else if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && (tail(tail(lhs)) === null))) {
    const ty = head(tail(lhs));
    if (((symbolp(ty) && al_truthy(xaeT21aQualNtHeadP(ty, smap))) ||
      (pairp(ty) && symbolp(head(ty)) && al_truthy(xaeT21aQualNtHeadP(head(ty), smap))))) {
      return head(lhs);
    } else {
      return xaeExtractBindLhs(lhs);
    }
  } else {
    return null;
  }
}

/** True when `s` (without leading `!`) names a declared newtype whose erased base is an FBIP container type. */
export function xaeT21aBangNtOkP(s: string, smap: unknown): boolean {
  if ((!(smap.has(stringToSymbol(("__nt_erased:" + s)))))) {
    return null;
  } else {
    const pt = (smap.get(stringToSymbol(("__nt_erased:" + s))) ?? null);
    return (
      stringp(pt)
        ? al_or(
          xaeTypeFbipBaseP(pt),
          () => (
            al_equal(pt, "strbuf")
              ? true
              : al_or(
                xaeStrPfxP(pt, "rec:"),
                () => al_or(
                  xaeStrPfxP(pt, "vecn:"),
                  () => al_or(
                    xaeStrPfxP(pt, "i64vn:"),
                    () => al_or(
                      xaeStrPfxP(pt, "f64vn:"),
                      () => al_or(
                        xaeStrPfxP(pt, "f32vn:"),
                        () => al_or(xaeStrPfxP(pt, "i32vn:"), () => xaeStrPfxP(pt, "u8vn:"))
                      )
                    )
                  )
                )
              )
          )
        )
        : null
    );
  }
}

/**
 * True when `!N` (an affine container base) or `&N` (any container base with a borrowed form, affine or plain)
 * is admissible for newtype `s`, matching the compiler's messages 14 and 15.
 */
export function xaeT21aQualNtOkP(isAmp: boolean, s: string, smap: unknown): boolean {
  return (
    al_truthy(xaeT21aBangNtOkP(s, smap))
      ? (
        al_truthy(isAmp)
          ? isAmp
          : al_bool((!(al_map_get_or(smap, stringToSymbol(("__nt_affine:" + s)), null) === null)))
      )
      : null
  );
}

/** True when lowercase name `low` is a declared newtype in `smap`. */
export function xaeT21aIsNewtypeP(low: string, smap: unknown): boolean {
  return al_bool(smap.has(stringToSymbol(("__nt_erased:" + low))));
}

/**
 * Evaluates a type-pattern runtime test `(: p N)` for declared newtype `low` using its erased base representation
 * (strict `bool` matching `xae-t18-leaf-test`, `t` when base erases to `any`, else `xae-type-ok-p`).
 */
export function xaeT21aTypePatTest(low: string, val: unknown, smap: unknown): boolean {
  const pt = (smap.get(stringToSymbol(("__nt_erased:" + low))) ?? null);
  if ((al_equal(pt, "bool") || al_equal(pt, "opt:bool"))) {
    return (al_eq(val, true) || al_bool((val === null)));
  } else {
    return xaeTypeOkP(pt, val, smap);
  }
}

/** Internal evaluator form `(__xae_b_nt_ok_p base-pt expr)` implementing `<n>-p` as the base representation test. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT21aEvalNtOkP(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const [v, ng1] = xaeEvalNtD(head(tail(args)), lenv, genv, d);
  return [xaeTypeOkP(head(args), v, xaeGenvStructs(ng1)), ng1];
}

/** Evaluates a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`, binding erased guarded identity helpers. */
export function xaeT21aEvalNewtype(args: unknown, genv: unknown): unknown {
  const hinfo = xaeParseTypeHdr(head(args), "Struct error");
  const nstr = al_at(hinfo, 0n);
  const _dchk = xaeChkStructRedecl(nstr, xaeGenvStructs(genv));
  const ntparams = al_at(hinfo, 1n);
  const tparams = al_at(hinfo, 2n);
  const tpset = xaeTparamSet(tparams, new Map());
  const sname = stringToSymbol(nstr);
  const f0 = head(tail(args));
  const fieldSym = head(f0);
  const fstr = stringDowncase(al_str(fieldSym));
  const base = head(tail(head(tail(f0))));
  const smap = xaeGenvStructs(genv);
  const smap0 = xaeSmapAddAllTparams(
    mapPut(mapPut(mapPut(smap, stringToSymbol(("__typ_decl:" + nstr)), ntparams), stringToSymbol(("__typ_params:" + nstr)), tparams), stringToSymbol(("__stype:" + nstr)), true),
    tparams
  );
  const rawFields = [[fieldSym, base]];
  const _vbase = xaeStripParamTypes(rawFields, "newtype", smap0, tpset);
  const basePt = (
    smap0.has(stringToSymbol(("__nt_erased:" + nstr)))
      ? (smap0.get(stringToSymbol(("__nt_erased:" + nstr))) ?? null)
      : xaeNormType(base, tpset, smap0)
  );
  const isAff = al_map_get_or(smap0, stringToSymbol(("__nt_affine:" + nstr)), xaeT21aBaseAffineP(base, tpset, smap0, 0n));
  const freqs = xaeT12FieldReqs(rawFields, [fieldSym], smap0, tpset);
  const fupds = xaeT12FieldUpdReqs(rawFields, smap0, tpset);
  const fens = xaeT12PredsFor(base, smap0, tpset, sym("result"));
  const tsc = xaeT12Tscope(tpset);
  const mp = xaeSplitModPrefix(nstr);
  const mksym = stringToSymbol((head(mp) + "make-" + tail(mp)));
  const accsym = stringToSymbol((nstr + "-" + fstr));
  const updsym = stringToSymbol((nstr + "-with-" + fstr));
  const predsym = stringToSymbol((nstr + "-p"));
  const _rm = xaeChkReservedName(mksym);
  const _ra = xaeChkReservedName(accsym);
  const _ru = xaeChkReservedName(updsym);
  const _rp = xaeChkReservedName(predsym);
  const g1 = xaeGenvWithStructs(genv, smap0);
  const g2 = xaeEnvDefineGlobal(
    mksym,
    xaeMakeCloT(
      [fieldSym],
      [fieldSym],
      tsc,
      g1,
      al_str(mksym),
      freqs,
      null,
      null,
      xaeOptPts([basePt]),
      null
    ),
    g1
  );
  const g3 = xaeEnvDefineGlobal(
    accsym,
    xaeMakeCloT(
      [sym("__xa_sv")],
      [sym("__xa_sv")],
      tsc,
      g2,
      al_str(accsym),
      null,
      fens,
      null,
      xaeOptPts([basePt]),
      null
    ),
    g2
  );
  const g4 = xaeEnvDefineGlobal(
    updsym,
    xaeMakeCloT(
      [sym("__xa_sv"), sym("__xa_snv")],
      [sym("__xa_snv")],
      tsc,
      g3,
      al_str(updsym),
      (pairp(fupds) ? head(fupds) : null),
      null,
      null,
      xaeOptPts([basePt, basePt]),
      null
    ),
    g3
  );
  const g5 = (
    al_truthy(isAff)
      ? g4
      : xaeEnvDefineGlobal(
        predsym,
        xaeMakeClo([sym("v")], [[sym("__xae_b_nt_ok_p"), basePt, sym("v")]], null, g4, al_str(predsym)),
        g4
      )
  );
  return [sname, g5];
}

/**
 * Generated helper names of newtype `nm` in the finalized prescan `smap`: `make-<n>`, `<n>-p` (not for an affine
 * newtype), `<n>-<field>` and `<n>-with-<field>`, exactly the globals `xae-t21a-eval-newtype` binds.
 */
// local
function xaeT21aHelperNames(nm: string, smap: unknown): unknown {
  const rec = (smap.get(stringToSymbol(("__nt_base:" + nm))) ?? null);
  if ((rec === null)) {
    return null;
  } else {
    const fstr = stringDowncase(al_str(al_at(rec, 2n)));
    const mp = xaeSplitModPrefix(nm);
    const tl = [(nm + "-" + fstr), (nm + "-with-" + fstr)];
    return cons(
      (head(mp) + "make-" + tail(mp)),
      (
        al_truthy((smap.get(stringToSymbol(("__nt_affine:" + nm))) ?? null))
          ? tl
          : cons((nm + "-p"), tl)
      )
    );
  }
}

/** Raises the helper collision diagnostic the compiler raises for generated name `h` of newtype `nm`. */
// local
function xaeT21aHelperClash(h: string, nm: string): unknown {
  return xaeRaise(("newtype: helper " + h + " of newtype " + nm + " collides with another definition of " + h + " in this unit"));
}

/**
 * Adds helper names `hs` of newtype `nm` to map `hm` (`helper -> newtype`); a name another newtype or an earlier helper
 * of `nm` itself generates raises (`(newtype Make i64 make)` names its constructor and accessor `make-make`).
 */
// local
function xaeT21aHelperPut(hs: unknown, nm: string, hm: unknown): unknown {
  if ((!pairp(hs))) {
    return hm;
  } else if (hm.has(head(hs))) {
    return xaeT21aHelperClash(head(hs), nm);
  } else {
    return xaeT21aHelperPut(tail(hs), nm, mapPut(hm, head(hs), nm));
  }
}

/**
 * Helper map of the newtype names `nms` in declaration order; a repeated name (`seen`) is skipped, so a redeclared
 * newtype is the duplicate type evaluation reports.
 */
// local
function xaeT21aHelperMap(nms: unknown, smap: unknown, hm: unknown, seen: unknown): unknown {
  if ((!pairp(nms))) {
    return hm;
  } else if (seen.has(head(nms))) {
    return xaeT21aHelperMap(tail(nms), smap, hm, seen);
  } else {
    return xaeT21aHelperMap(tail(nms), smap, xaeT21aHelperPut(xaeT21aHelperNames(head(nms), smap), head(nms), hm), mapPut(seen, head(nms), true));
  }
}

/** Lowercase name of a field or variant spec (a symbol, or the head of a list spec), or "" when it has none. */
// local
function xaeT21aSpecName(spec: unknown): string {
  const x = (pairp(spec) ? head(spec) : spec);
  if ((symbolp(x) && (!(x === null)))) {
    return stringDowncase(al_str(x));
  } else {
    return "";
  }
}

/** Accessor `<s>-<f>` and updater `<s>-with-<f>` names of struct fields `fields`, newest first onto `acc`. */
// local
function xaeT21aFieldNames(s: string, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const fnm = xaeT21aSpecName(head(fields));
    return xaeT21aFieldNames(s, tail(fields), (al_equal(fnm, "") ? acc : cons((s + "-with-" + fnm), cons((s + "-" + fnm), acc))));
  }
}

/** Constructor `<v>`, predicate `<v>-p` and accessor `<v>-<field>` names of ADT variants `vars`, newest first onto `acc`. */
// local
function xaeT21aVariantNames(vars: unknown, acc: unknown): unknown {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    const vn = xaeT21aSpecName(v);
    return xaeT21aVariantNames(tail(vars), (
      al_equal(vn, "")
        ? acc
        : xaeT21aVfieldNames(vn, (pairp(v) ? tail(v) : null), cons((vn + "-p"), cons(vn, acc)))
    ));
  }
}

/** Accessor names `<v>-<field>` of one variant's fields, newest first onto `acc`. */
// local
function xaeT21aVfieldNames(v: string, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const fnm = xaeT21aSpecName(head(fields));
    return xaeT21aVfieldNames(v, tail(fields), (al_equal(fnm, "") ? acc : cons((v + "-" + fnm), acc)));
  }
}

/**
 * Helper names a struct or data declaration `f` (head `hn`) binds, in the compiler's emission order (struct: `make-<s>`,
 * `<s>-p`, then each field's accessor and updater; data: `<t>-p`, then each variant's constructor, predicate and
 * accessors), its fields read as `xae-eval-defstruct` reads them (`xae-defstruct-raw-fields` under the header's type
 * parameters); nil for a malformed header or a type named like a newtype, whose redeclaration evaluation reports.
 */
// local
function xaeT21aDeclNames(hn: string, f: unknown, smap: unknown): unknown {
  const hdr = head(tail(f));
  const h = xaeDefHdrName(hdr);
  const nm = ((h === null) ? "" : stringDowncase(al_str(h)));
  if ((al_equal(nm, "") || (!((smap.get(stringToSymbol(("__nt_base:" + nm))) ?? null) === null)))) {
    return null;
  } else if (al_equal(hn, "data")) {
    return reverse(xaeT21aVariantNames(tail(tail(f)), [(nm + "-p")]));
  } else {
    const mp = xaeSplitModPrefix(nm);
    const tps = (pairp(hdr) ? xaeCollectSymStrs(tail(hdr), null) : null);
    return reverse(xaeT21aFieldNames(nm, xaeDefstructRawFields(tail(tail(f)), xaeTparamSet(tps, new Map()), smap), [(nm + "-p"), (head(mp) + "make-" + tail(mp))]));
  }
}

/**
 * Global names top-level form `f` (head `hn`) binds other than newtype helpers: a `def` family name, or the helpers
 * of a struct or ADT declaration.
 */
// local
function xaeT21aFormNames(hn: string, f: unknown, smap: unknown): unknown {
  if ((al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "defun-local"))) {
    const nm = xaeDefHdrName(head(tail(f)));
    if ((nm === null)) {
      return null;
    } else {
      return [stringDowncase(al_str(nm))];
    }
  } else if (al_truthy(xaeT21aCarrierP(f))) {
    return null;
  } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data"))) {
    return xaeT21aDeclNames(hn, f, smap);
  } else {
    return null;
  }
}

/** Raises when one of `names` is a generated helper of map `hm`. */
// local
function xaeT21aChkNames(names: unknown, hm: unknown): boolean {
  if ((!pairp(names))) {
    return true;
  } else if (hm.has(head(names))) {
    return xaeT21aHelperClash(head(names), (hm.get(head(names)) ?? null));
  } else {
    return xaeT21aChkNames(tail(names), hm);
  }
}

/** Checks every top-level form of `forms` (module wrappers removed, `progn` bodies spliced) against helper map `hm`. */
// local
function xaeT21aChkDefs(forms: unknown, hm: unknown, smap: unknown): boolean {
  if ((!pairp(forms))) {
    return true;
  } else {
    const f = head(forms);
    const hn = (
      (pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f)))
        ? stringDowncase(al_str(head(f)))
        : ""
    );
    if ((al_equal(hn, "__xa_mod_top") && pairp(tail(tail(f))))) {
      return xaeT21aChkDefs(cons(nth(2n, f), tail(forms)), hm, smap);
    } else if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)))) {
      return xaeT21aChkDefs(append(tail(f), tail(forms)), hm, smap);
    } else {
      const _c = xaeT21aChkNames(xaeT21aFormNames(hn, f, smap), hm);
      return xaeT21aChkDefs(tail(forms), hm, smap);
    }
  }
}

/**
 * Rejects a program in which a generated newtype helper shares its name with another top-level definition (a `def`,
 * a struct or ADT helper, or another newtype's helper), like the compiler: compiled code erases every call of such a
 * name to the helper while its checker would type the call with the other definition. Every extern-c binding is then
 * checked against all defined functions (`xae-t21a-chk-externs`). `smap` is the finalized prescan.
 */
export function xaeT21aChkHelperRedefs(forms: unknown, smap: unknown): boolean {
  const nms = al_map_get_or(smap, sym("__nt_names"), null);
  const hm = ((nms === null) ? new Map() : xaeT21aHelperMap(reverse(nms), smap, new Map(), new Map()));
  const _h = ((nms === null) ? true : xaeT21aChkDefs(forms, hm, smap));
  return xaeT21aChkExterns(forms, hm, smap);
}

/**
 * Raises the compiler's `--out-obj` diagnostic for the first extern-c binding (source order) whose name a top-level
 * definition also takes, as FFI validation finds it among the defined functions: a `def`, a struct, ADT or newtype
 * helper (`hm`), or a public function of the embedded stdlib.
 */
// local
function xaeT21aChkExterns(forms: unknown, hm: unknown, smap: unknown): boolean {
  const ext = al_at(xaeT21aTopNames(forms, smap, [null, hm], null), 0n);
  if ((ext === null)) {
    return true;
  } else {
    return xaeT21aChkExternHits(reverse(ext), al_at(xaeT21aTopNames(forms, smap, [null, hm], true), 1n));
  }
}

/**
 * Folds top-level `forms` (module wrappers removed, `progn` bodies spliced) into `#(externs defined)`: the extern-c
 * binding names, newest first, and (only when `defs-p`) the set of every other defined function name.
 */
// local
function xaeT21aTopNames(forms: unknown, smap: unknown, acc: unknown, defsP: boolean): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const hn = (
      (pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f)))
        ? stringDowncase(al_str(head(f)))
        : ""
    );
    if ((al_equal(hn, "__xa_mod_top") && pairp(tail(tail(f))))) {
      return xaeT21aTopNames(cons(nth(2n, f), tail(forms)), smap, acc, defsP);
    } else if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)))) {
      return xaeT21aTopNames(append(tail(f), tail(forms)), smap, acc, defsP);
    } else if ((al_equal(hn, "extern-c") && symbolp(head(tail(f))) && (!(head(tail(f)) === null)))) {
      return xaeT21aTopNames(tail(forms), smap, [cons(head(tail(f)), al_at(acc, 0n)), al_at(acc, 1n)], defsP);
    } else if ((!al_truthy(defsP))) {
      return xaeT21aTopNames(tail(forms), smap, acc, defsP);
    } else {
      return xaeT21aTopNames(tail(forms), smap, [al_at(acc, 0n), xaeT21aPutNames(xaeT21aFormNames(hn, f, smap), al_at(acc, 1n))], defsP);
    }
  }
}

/** Adds each name of `names` to set `m`. */
// local
function xaeT21aPutNames(names: unknown, m: unknown): unknown {
  if ((!pairp(names))) {
    return m;
  } else {
    return xaeT21aPutNames(tail(names), mapPut(m, head(names), true));
  }
}

/** Raises for the first extern-c binding of `exts` named like a member of `defs` or a public stdlib function. */
// local
function xaeT21aChkExternHits(exts: unknown, defs: unknown): boolean {
  if ((!pairp(exts))) {
    return true;
  } else if (al_truthy((() => {
    const low = stringDowncase(al_str(head(exts)));
    return (defs.has(low) ? true : xaeT21aStdFnP(low));
  })())) {
    return xaeRaise(("FFI error: extern-c binding " + al_str(head(exts)) + " collides with a defined function"));
  } else {
    return xaeT21aChkExternHits(tail(exts), defs);
  }
}

/**
 * True for a public function the compiler's embedded stdlib defines in every unit (the `src/xa_stdlib_embed.aln`
 * defuns without an `xa-` prefix), which FFI validation counts among the defined functions.
 */
// local
function xaeT21aStdFnP(low: string): boolean {
  return xaeT21aStrInP(low, [
    "pvec-empty",
    "pvecp",
    "pvec-len",
    "pvec-ref",
    "pvec-set",
    "pvec-push",
    "map-get-or",
    "get-or",
    "vec-get-or",
    "pvec-get-or",
    "list-head-or",
    "try-parse-lisp"
  ]);
}

/**
 * Raises the compiler's `--out-obj` diagnostic when extern-c binding `aname` takes the name of a generated newtype
 * helper of the program (FFI validation finds every helper among the defined functions); returns t otherwise.
 */
export function xaeT21aChkExternName(aname: unknown, smap: unknown): boolean {
  if (al_truthy(xaeT21aHelperOfP(stringDowncase(al_str(aname)), al_map_get_or(smap, sym("__nt_names"), null), smap))) {
    return xaeRaise(("FFI error: extern-c binding " + al_str(aname) + " collides with a defined function"));
  } else {
    return true;
  }
}

/** True when lowercase name `h` is a generated helper of one of the newtype names `nms`. */
// local
function xaeT21aHelperOfP(h: string, nms: unknown, smap: unknown): boolean {
  return (
    pairp(nms)
      ? al_or(
        xaeT21aStrInP(h, xaeT21aHelperNames(head(nms), smap)),
        () => xaeT21aHelperOfP(h, tail(nms), smap)
      )
      : null
  );
}

/** True when string `s` is an element of list `xs`. */
// local
function xaeT21aStrInP(s: string, xs: unknown): boolean {
  return (pairp(xs) ? (al_equal(head(xs), s) ? true : xaeT21aStrInP(s, tail(xs))) : null);
}

/** Prefix of the unforgeable specialization names this pass generates (`__xae_b_` is rejected in user source). */
export function xaeT21nSpecPfx(): string {
  return "__xae_b_nts:";
}

/** Prefix of the unforgeable `pack-dyn` impl-key marker symbol appended as a third `pack-dyn` operand. */
export function xaeT21nKeyPfx(): string {
  return "__xae_b_ntkey:";
}

/** Lowercases every symbol of a raw surface type so newtype names compare by their declared lowercase spelling. */
export function xaeT21nNorm(ty: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)))) {
    return stringToSymbol(stringDowncase(al_str(ty)));
  } else if (pairp(ty)) {
    return cons(xaeT21nNorm(head(ty)), xaeT21nNorm(tail(ty)));
  } else {
    return ty;
  }
}

/** True when normalized type `ty` mentions a declared newtype anywhere. */
export function xaeT21nMentP(ty: unknown, nts: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_bool(nts.has(al_str(ty)));
  } else if (pairp(ty)) {
    return al_or(xaeT21nMentP(head(ty), nts), () => xaeT21nMentP(tail(ty), nts));
  } else {
    return null;
  }
}

/**
 * Expands type aliases (plain and parameterized, at most 16 levels) inside raw type `ty`, so an alias of a newtype
 * is recognized as that newtype.
 */
export function xaeT21nUnalias(ty: unknown, smap: unknown, d: bigint): unknown {
  if ((d > 16n)) {
    return ty;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const a = xaeLookupAlias(stringDowncase(al_str(ty)), smap);
    if ((vecp(a) && (!(pairp(al_at(a, 0n)))))) {
      return xaeT21nUnalias(al_at(a, 1n), smap, al_wrap((d + 1n)));
    } else {
      return ty;
    }
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)) && al_truthy(xaeProperListP(ty)))) {
    const a = xaeLookupAlias(stringDowncase(al_str(head(ty))), smap);
    if ((vecp(a) &&
      pairp(al_at(a, 0n)) &&
      (xaeProperListLenLoop(al_at(a, 0n), 0n) === xaeProperListLenLoop(tail(ty), 0n)))) {
      return xaeT21nUnalias(xaeT15SubstMany(al_at(a, 1n), xaeT21nZip(al_at(a, 0n), tail(ty), new Map())), smap, al_wrap((d + 1n)));
    } else {
      return cons(head(ty), xaeT21nUnaliasList(tail(ty), smap, d, null));
    }
  } else {
    return ty;
  }
}

/** Maps `xae-t21n-unalias` over a list of types. */
export function xaeT21nUnaliasList(xs: unknown, smap: unknown, d: bigint, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT21nUnaliasList(tail(xs), smap, d, cons(xaeT21nUnalias(head(xs), smap, d), acc));
  }
}

/** Static type of expression `e` under `env` (normalized, aliases expanded, specialization substitution applied), or nil. */
export function xaeT21nTy(e: unknown, env: unknown, cx: unknown): unknown {
  const ty = xaeT15InferRawTy(e, env, al_at(cx, 0n));
  if ((ty === null)) {
    return null;
  } else {
    return xaeT21nNorm(xaeT21nUnalias(xaeT15SubstMany(ty, al_at(cx, 4n)), al_at(al_at(cx, 0n), 0n), 0n));
  }
}

/** Static types of a list of expressions. */
export function xaeT21nTys(es: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    return xaeT21nTys(tail(es), env, cx, cons(xaeT21nTy(head(es), env, cx), acc));
  }
}

/** Declared parameter or binder type `texpr` as an environment entry (normalized, aliases expanded, substitution applied). */
export function xaeT21nDeclTy(texpr: unknown, cx: unknown): unknown {
  return xaeT21nNorm(xaeT21nUnalias(xaeT15SubstMany(texpr, al_at(cx, 4n)), al_at(al_at(cx, 0n), 0n), 0n));
}

/**
 * Newtype result of a `[mod/]make-<n>` or `<n>-with-<field>` helper call (`(<n> ...)` of its first operand for a
 * generic newtype), or nil when `h` is no such helper.
 */
export function xaeT21nHelperTy(h: string, args: unknown, env: unknown, ctx: unknown): unknown {
  const smap = al_at(ctx, 0n);
  const mp = xaeSplitModPrefix(h);
  const mk = (
    al_truthy(xaeStrPfxP(tail(mp), "make-"))
      ? (head(mp) + al_sub(tail(mp), 5n, al_len(tail(mp))))
      : ""
  );
  if (((!(al_equal(mk, ""))) && smap.has(stringToSymbol(("__nt_base:" + mk))))) {
    if (pairp(al_at((smap.get(stringToSymbol(("__nt_base:" + mk))) ?? null), 0n))) {
      return null;
    } else {
      return stringToSymbol(mk);
    }
  } else {
    return xaeT21nWithTy(h, stringFind(h, "-with-", 0n), args, env, ctx);
  }
}

/** Tries each `-with-` split point of `h` from index `i` for a newtype updater `<n>-with-<field>`. */
export function xaeT21nWithTy(h: string, i: bigint, args: unknown, env: unknown, ctx: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const smap = al_at(ctx, 0n);
    const n = al_sub(h, 0n, i);
    const nb = (smap.get(stringToSymbol(("__nt_base:" + n))) ?? null);
    if (((!(nb === null)) &&
      al_equal(al_sub(h, al_wrap((i + 6n)), al_len(h)), stringDowncase(al_str(al_at(nb, 2n)))))) {
      if (pairp(al_at(nb, 0n))) {
        if (pairp(args)) {
          return xaeT15InferRawTy(head(args), env, ctx);
        } else {
          return null;
        }
      } else {
        return stringToSymbol(n);
      }
    } else {
      return xaeT21nWithTy(h, stringFind(h, "-with-", al_wrap((i + 1n))), args, env, ctx);
    }
  }
}

/**
 * Entry point from `xae-eval-program`: returns `#(forms default-bodies)`, the rewritten program (generated
 * specializations first) and the map of pre-stamped inherited default method bodies (nil when nothing applies).
 */
export function xaeT21nRewrite(forms: unknown, smap: unknown): unknown {
  const nl = al_map_get_or(smap, sym("__nt_names"), null);
  if ((!(al_truthy(xaeHasTraitP(forms)) && (pairp(nl) || al_truthy(xaeT21nNeedP(forms)))))) {
    return [forms, null];
  } else {
    const t15 = xaeT15CollectProgCtx(forms, smap);
    const heads = xaeT21nNameSet(nl, (al_truthy(xaeT21nOptImplsP(forms)) ? mapPut(new Map(), "?", true) : new Map()));
    const cx = [
      t15,
      heads,
      xaeT21nGens(al_at(t15, 4n), mapKeys(al_at(t15, 4n)), new Map()),
      xaeT21nBimpls(forms, new Map()),
      new Map(),
      new Map(),
      null
    ];
    const out = xaeT21nTopForms(forms, cx, null);
    const dfl = xaeT21nDflts(forms, cx, new Map());
    const roots = xaeT21nScan([out, xaeT21nMapVals(dfl, mapKeys(dfl), null)], new Map());
    const specs = xaeT21nSpecs(roots, 1n, cx, new Map(), null);
    return [append(specs, out), ((al_len(dfl) === 0n) ? null : dfl)];
  }
}

/**
 * True when a top-level form needs this pass even without newtypes: a parameterized impl (its methods are templates
 * the compiler checks abstractly) or a definition with a generic header.
 */
export function xaeT21nNeedP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else if (al_truthy((() => {
    const f = xaeUnwrapModTop(head(forms));
    return (
      pairp(f)
        ? al_or(
          (al_equal(xaeTopHead(f), "impl") ? xaeT15ImplParFormP(tail(f)) : null),
          () => (
            al_truthy(xaeImplDefHeadP(head(f)))
              ? (pairp(tail(f)) && (pairp(head(tail(f))) && pairp(tail(head(tail(f))))))
              : null
          )
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaeT21nNeedP(tail(forms));
  }
}

/**
 * True when a top-level parameterized impl targets the option constructor, `(impl (...) (Trait (? a)) ...)`: run-time
 * dispatch keys on the value, which never shows its option type, so calls at `(? T)` must resolve statically.
 */
export function xaeT21nOptImplsP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else if (al_truthy((() => {
    const f = xaeUnwrapModTop(head(forms));
    const args = (pairp(f) ? tail(f) : null);
    const hdr = (
      (al_equal(xaeTopHead(f), "impl") && al_truthy(xaeT15ImplParFormP(args)))
        ? head(tail(args))
        : null
    );
    const tg = ((pairp(hdr) && pairp(tail(hdr)) && (tail(tail(hdr)) === null)) ? head(tail(hdr)) : null);
    return (
      pairp(tg) &&
      (symbolp(head(tg)) && (al_bool((!(head(tg) === null))) && al_equal(al_str(head(tg)), "?")))
    );
  })())) {
    return true;
  } else {
    return xaeT21nOptImplsP(tail(forms));
  }
}

/** Set of declared newtype names. */
export function xaeT21nNameSet(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xaeT21nNameSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** Values of map `m` for keys `ks`. */
export function xaeT21nMapVals(m: unknown, ks: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    return xaeT21nMapVals(m, tail(ks), cons((m.get(head(ks)) ?? null), acc));
  }
}

/** Constrained generics (a constraint or `:where` clause) of the T15 signature map, by lowercase name. */
export function xaeT21nGens(fsigs: unknown, ks: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const sig = (fsigs.get(head(ks)) ?? null);
    return xaeT21nGens(fsigs, tail(ks), (
      (pairp(al_at(sig, 1n)) && (pairp(al_at(sig, 6n)) || pairp(al_at(sig, 4n))))
        ? mapPut(acc, head(ks), sig)
        : acc
    ));
  }
}

/** Ordered type-parameter names of a parameterized impl's `(a (b Ord) ...)` list. */
export function xaeT21nCsTps(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else if ((symbolp(head(cs)) &&
    (!(head(cs) === null)) &&
    al_equal(stringDowncase(al_str(head(cs))), ":where"))) {
    return reverse(acc);
  } else if ((symbolp(head(cs)) && (!(head(cs) === null)))) {
    return xaeT21nCsTps(tail(cs), cons(stringDowncase(al_str(head(cs))), acc));
  } else if ((pairp(head(cs)) && symbolp(head(head(cs))) && (!(head(head(cs)) === null)))) {
    return xaeT21nCsTps(tail(cs), cons(stringDowncase(al_str(head(head(cs)))), acc));
  } else {
    return xaeT21nCsTps(tail(cs), acc);
  }
}

/**
 * Indexes every top-level parameterized impl over one constructor target as `trait|ctor` ->
 * `#(type-params targets items type-param-set constraints)`, `constraints` the raw `(a (b Ord) ...)` list.
 */
export function xaeT21nBimpls(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    const args = (pairp(f) ? tail(f) : null);
    const hdr = (
      (al_equal(xaeTopHead(f), "impl") && al_truthy(xaeT15ImplParFormP(args)))
        ? head(tail(args))
        : null
    );
    const tg = ((pairp(hdr) && pairp(tail(hdr)) && (tail(tail(hdr)) === null)) ? head(tail(hdr)) : null);
    return xaeT21nBimpls(tail(forms), (
      (pairp(hdr) &&
        symbolp(head(hdr)) &&
        (!(head(hdr) === null)) &&
        pairp(tg) &&
        symbolp(head(tg)) &&
        (!(head(tg) === null)))
        ? mapPut(acc, (stringDowncase(al_str(head(hdr))) + "|" + stringDowncase(al_str(head(tg)))), [
          xaeT21nCsTps(head(args), null),
          [tg],
          tail(tail(args)),
          xaeModCsTpSet(head(args), new Map()),
          head(args)
        ])
        : acc
    ));
  }
}

/** Rewrites every top-level form: definitions and impl methods under their typed parameters, expressions as is. */
export function xaeT21nTopForms(forms: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    return xaeT21nTopForms(tail(forms), cx, cons(xaeT21nTop(head(forms), cx), acc));
  }
}

/**
 * Rewrites one top-level form; declarations other than definitions and impls are kept verbatim. A parameterized impl's
 * methods are rewritten under the impl's abstract context (xae-t21n-impl-cx).
 */
export function xaeT21nTop(f: unknown, cx: unknown): unknown {
  const h = xaeTopHead(f);
  if (al_truthy(xaeImplDefHeadP((pairp(f) ? head(f) : null)))) {
    return xaeT21nDef(f, cx);
  } else if ((al_equal(h, "impl") && al_truthy(xaeProperListP(f)) && pairp(tail(f)))) {
    if (al_truthy(xaeT15ImplParFormP(tail(f)))) {
      return cons(
        head(f),
        cons(head(tail(f)), cons(nth(2n, f), xaeT21nItems(tail(tail(tail(f))), xaeT21nImplCx(f, cx), null)))
      );
    } else {
      return cons(head(f), cons(head(tail(f)), xaeT21nItems(tail(tail(f)), cx, null)));
    }
  } else if ((al_equal(h, "__xa_mod_top") &&
    al_truthy(xaeProperListP(f)) &&
    (xaeProperListLenLoop(f, 0n) === 3n))) {
    return [head(f), head(tail(f)), xaeT21nTop(nth(2n, f), cx)];
  } else if ((al_equal(h, "struct") ||
    al_equal(h, "defstruct") ||
    al_equal(h, "data") ||
    al_equal(h, "type") ||
    al_equal(h, "trait") ||
    al_equal(h, "export") ||
    al_equal(h, "extern-c") ||
    al_equal(h, "export-c") ||
    al_equal(h, "law") ||
    al_equal(h, "bidi-law") ||
    al_equal(h, "verify-theorem") ||
    al_truthy(xaeStrPfxP(h, "__xa_")))) {
    return f;
  } else {
    return xaeT21nEx(f, new Map(), cx);
  }
}

/** Rewrites the method definitions among an impl's items (associated-type bindings are kept). */
export function xaeT21nItems(items: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return reverse(acc);
  } else {
    const it = head(items);
    return xaeT21nItems(tail(items), cx, cons(((pairp(it) && al_truthy(xaeImplDefHeadP(head(it)))) ? xaeT21nDef(it, cx) : it), acc));
  }
}

/**
 * Rewrites one `(def name params [-> ret] ...)`: the body, effect clause and contracts are walked under the typed
 * parameters (and, for an unconstrained generic, its open type variables, xae-t21n-open-tvs, or for a template its
 * abstract context, xae-t21n-def-abs), while the header, parameter list and return type stay verbatim.
 */
export function xaeT21nDef(f: unknown, cx0: unknown): unknown {
  if ((!(al_truthy(xaeProperListP(f)) && (xaeProperListLenLoop(f, 0n) >= 3n)))) {
    return f;
  } else {
    const cx = [
      al_at(cx0, 0n),
      al_at(cx0, 1n),
      al_at(cx0, 2n),
      al_at(cx0, 3n),
      al_at(cx0, 4n),
      (pairp(head(tail(f))) ? xaeT21nOpenTvs(tail(head(tail(f))), new Map()) : new Map()),
      xaeT21nDefAbs(head(tail(f)), cx0)
    ];
    const ps = nth(2n, f);
    const env = xaeT21nParamEnv(ps, new Map(), cx);
    const after = tail(tail(tail(f)));
    return cons(
      head(f),
      cons(
        head(tail(f)),
        cons(
          ps,
          (
            (al_truthy(xaeReturnArrowP(after)) && pairp(tail(after)))
              ? cons(head(after), cons(head(tail(after)), xaeT21nExs(tail(tail(after)), env, cx, null)))
              : xaeT21nExs(after, env, cx, null)
          )
        )
      )
    );
  }
}

/**
 * Abstract context (context slot 6) of a definition with header `hdr`: none inside a specialization (its types are
 * concrete), a constrained generic's own (xae-t21n-abs-ctx), else, for a method of a parameterized impl, the impl's
 * context renamed after the method's template `__xat_bimpl_<trait>_<ctor>_<method>` (xae-t21n-impl-cx).
 */
export function xaeT21nDefAbs(hdr: unknown, cx: unknown): unknown {
  const a = al_at(cx, 6n);
  if ((al_len(al_at(cx, 4n)) > 0n)) {
    return null;
  } else if (pairp(hdr)) {
    if ((symbolp(head(hdr)) &&
      (!(head(hdr) === null)) &&
      (al_len(xaeT21nOpenTvs(tail(hdr), new Map())) === 0n))) {
      return xaeT21nAbsCtx(stringDowncase(al_str(head(hdr))), tail(hdr), cx);
    } else {
      return null;
    }
  } else if (((!(a === null)) && symbolp(hdr) && (!(hdr === null)))) {
    return [
      (al_at(a, 0n) + xaeXatSanitize(xaeBaseName(stringDowncase(al_str(hdr))))),
      al_at(a, 1n),
      al_at(a, 2n),
      al_at(a, 3n)
    ];
  } else {
    return null;
  }
}

/**
 * Context under which the methods of parameterized impl `f` are rewritten: every type variable of the impl is
 * abstract, bounded by the impl's own constraints, and the context name is the template prefix of its methods.
 */
export function xaeT21nImplCx(f: unknown, cx: unknown): unknown {
  const hdr = nth(2n, f);
  const tg = ((pairp(hdr) && pairp(tail(hdr)) && (tail(tail(hdr)) === null)) ? head(tail(hdr)) : null);
  const pfx = (
    (pairp(hdr) &&
      symbolp(head(hdr)) &&
      (!(head(hdr) === null)) &&
      pairp(tg) &&
      symbolp(head(tg)) &&
      (!(head(tg) === null)))
      ? ("__xat_bimpl_" + xaeXatSanitize(stringDowncase(al_str(head(hdr)))) + "_" + xaeXatSanitize(stringDowncase(al_str(head(tg)))) + "_")
      : null
  );
  return [
    al_at(cx, 0n),
    al_at(cx, 1n),
    al_at(cx, 2n),
    al_at(cx, 3n),
    al_at(cx, 4n),
    al_at(cx, 5n),
    ((pfx === null) ? null : xaeT21nAbsCtx(pfx, head(tail(f)), cx))
  ];
}

/**
 * Abstract context `#(name bounds facts eqs)` of the template `name` over type-parameter list `xs`: `bounds` maps each
 * type variable (effect parameters skipped) to the supertrait closure of its inline and unary `:where` traits,
 * `facts` keys each other unary `:where` constraint `(Trait T)` (closed the same way) as `trait|t`, and `eqs` maps
 * each `:where` equality `(= Proj Ty)` from normalized projection key to normalized target type.
 */
export function xaeT21nAbsCtx(name: string, xs: unknown, cx: unknown): unknown {
  const [bs, ws] = xaeT21nAbsTps(xs, new Map());
  const [bs2, fs, eqs] = xaeT21nAbsWhere(ws, bs, null, new Map());
  return [name, xaeT21nAbsClose(mapKeys(bs2), bs2, cx, new Map()), xaeT21nFactClose(fs, cx, null), eqs];
}

/** Raw bounds of the type parameters before `:where` in `xs`: `(values bounds where-tail)`. */
export function xaeT21nAbsTps(xs: unknown, bs: unknown): unknown {
  if ((!pairp(xs))) {
    return [bs, null];
  } else if ((symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    al_equal(stringDowncase(al_str(head(xs))), ":where"))) {
    return [bs, tail(xs)];
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && (!al_truthy(xaeSymBangP(head(xs)))))) {
    const v = stringDowncase(al_str(head(xs)));
    return xaeT21nAbsTps(tail(xs), mapPut(bs, v, al_map_get_or(bs, v, null)));
  } else if ((pairp(head(xs)) && symbolp(head(head(xs))) && (!(head(head(xs)) === null)))) {
    const v = stringDowncase(al_str(head(head(xs))));
    return xaeT21nAbsTps(tail(xs), mapPut(bs, v, append(xaeT21nTrNames(tail(head(xs)), null), al_map_get_or(bs, v, null))));
  } else {
    return xaeT21nAbsTps(tail(xs), bs);
  }
}

/**
 * Adds the unary trait constraints `(Trait T)` and equality constraints `(= Proj Ty)` of `:where` tail `ws`:
 * unary bounds onto a type variable `T` or `(trait . T)` facts, and equalities into `eqs`. Returns `(values bs fs eqs)`.
 */
export function xaeT21nAbsWhere(ws: unknown, bs: unknown, fs: unknown, eqs: unknown): unknown {
  if ((!pairp(ws))) {
    return [bs, fs, eqs];
  } else {
    const w = head(ws);
    const isEq = (
      pairp(w)
        ? (
          al_truthy(xaeProperListP(w))
            ? (
              al_bool((xaeProperListLenLoop(w, 0n) === 3n)) &&
              (symbolp(head(w)) && (al_bool((!(head(w) === null))) && al_equal(al_str(head(w)), "=")))
            )
            : null
        )
        : null
    );
    const ta = (
      ((!al_truthy(isEq)) &&
        pairp(w) &&
        al_truthy(xaeProperListP(w)) &&
        symbolp(head(w)) &&
        (!(head(w) === null)))
        ? xaeT18bStripEffArgs(tail(w))
        : null
    );
    const tn = ((pairp(ta) && (tail(ta) === null)) ? xaeT21nTrName(head(w)) : "");
    const ty = (al_equal(tn, "") ? null : xaeT21nNorm(head(ta)));
    if (al_truthy(isEq)) {
      const lhs = xaeT21nNorm(head(tail(w)));
      const rhs = xaeT21nNorm(nth(2n, w));
      return xaeT21nAbsWhere(tail(ws), bs, fs, mapPut(eqs, stringDowncase(xaeFormatSexp(lhs)), rhs));
    } else if (al_equal(tn, "")) {
      return xaeT21nAbsWhere(tail(ws), bs, fs, eqs);
    } else if ((symbolp(ty) && (!(ty === null)) && bs.has(al_str(ty)))) {
      return xaeT21nAbsWhere(tail(ws), mapPut(bs, al_str(ty), cons(tn, (bs.get(al_str(ty)) ?? null))), fs, eqs);
    } else {
      return xaeT21nAbsWhere(tail(ws), bs, cons(cons(tn, ty), fs), eqs);
    }
  }
}

/**
 * Lowercase name of one trait entry of a constraint (a symbol or lowercase string), or "" for an effect or a malformed
 * entry.
 */
export function xaeT21nTrName(x: unknown): string {
  if (stringp(x)) {
    if (al_truthy(xaeStrPfxP(x, "!"))) {
      return "";
    } else {
      return x;
    }
  } else if ((symbolp(x) && (!(x === null)) && (!al_truthy(xaeSymBangP(x))))) {
    return stringDowncase(al_str(x));
  } else {
    return "";
  }
}

/** Trait names of the entries `trs` (effects and malformed entries dropped), onto `acc`. */
export function xaeT21nTrNames(trs: unknown, acc: unknown): unknown {
  if ((!pairp(trs))) {
    return acc;
  } else if (al_equal(xaeT21nTrName(head(trs)), "")) {
    return xaeT21nTrNames(tail(trs), acc);
  } else {
    return xaeT21nTrNames(tail(trs), cons(xaeT21nTrName(head(trs)), acc));
  }
}

/** Bounds map with each trait list of the keys `ks` replaced by its supertrait closure (xae-t21n-tr-closure). */
export function xaeT21nAbsClose(ks: unknown, bs: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    return xaeT21nAbsClose(tail(ks), bs, cx, mapPut(acc, head(ks), xaeT21nTrClosure((bs.get(head(ks)) ?? null), cx, null)));
  }
}

/** Every trait of `trs` and every supertrait of each, onto `acc`. */
export function xaeT21nTrClosure(trs: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(trs))) {
    return acc;
  } else {
    return xaeT21nTrClosure(tail(trs), cx, cons(head(trs), append(xaeT21nAllSups(head(trs), cx), acc)));
  }
}

/** `trait|type` keys of the `(trait . type)` facts `fs` under the supertrait closure of each trait. */
export function xaeT21nFactClose(fs: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return acc;
  } else {
    return xaeT21nFactClose(tail(fs), cx, xaeT21nFactKeys(xaeT21nTrClosure([head(head(fs))], cx, null), tail(head(fs)), acc));
  }
}

/** `trait|type` key of each trait of `trs` at type `ty`, onto `acc`. */
export function xaeT21nFactKeys(trs: unknown, ty: unknown, acc: unknown): unknown {
  if ((!pairp(trs))) {
    return acc;
  } else {
    return xaeT21nFactKeys(tail(trs), ty, cons(xaeT21nFactKey(head(trs), ty), acc));
  }
}

/** Key of constraint `(tn ty)` among an abstract context's facts. */
export function xaeT21nFactKey(tn: string, ty: unknown): string {
  return (tn + "|" + stringDowncase(xaeFormatSexp(ty)));
}

/**
 * Type variables of an unconstrained generic header's parameter list `(tp ...)` (effect parameters skipped) as a set
 * of lowercase names; an empty map when any parameter carries a constraint or a `:where` clause follows (a constrained
 * generic, whose variables its declared bounds cover). The compiler gives such a variable no trait bounds, so the
 * static checks judge it as a type that implements nothing (xae-t21n-known-ty-p) and never specialize at it.
 */
export function xaeT21nOpenTvs(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else if ((!(symbolp(head(xs)) && (!(head(xs) === null))))) {
    return new Map();
  } else if (al_equal(stringDowncase(al_str(head(xs))), ":where")) {
    return new Map();
  } else if (al_truthy(xaeSymBangP(head(xs)))) {
    return xaeT21nOpenTvs(tail(xs), acc);
  } else {
    return xaeT21nOpenTvs(tail(xs), mapPut(acc, stringDowncase(al_str(head(xs))), true));
  }
}

/** Extends `env` with a parameter list: `(x T)` binds the declared type, a bare name or `&rest` binder binds nil. */
export function xaeT21nParamEnv(ps: unknown, env: unknown, cx: unknown): unknown {
  if ((symbolp(ps) && (!(ps === null)))) {
    return mapPut(env, stringDowncase(al_str(ps)), null);
  } else if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    return xaeT21nParamEnv(tail(ps), ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? mapPut(env, stringDowncase(al_str(head(p))), (pairp(tail(p)) ? xaeT21nDeclTy(head(tail(p)), cx) : null)) : ((symbolp(p) && (!(p === null)) && (!al_truthy(xaeRestMarkerP(p)))) ? mapPut(env, stringDowncase(al_str(p)), null) : env)), cx);
  }
}

/** Positional types from a normalized `bind`/`mv-let` producer type (`(values T1 ...)` -> `(T1 ...)`, else `(T)`). */
export function xaeT21nValuesTys(pty: unknown): unknown {
  if ((pty === null)) {
    return null;
  } else if ((pairp(pty) &&
    al_truthy(xaeProperListP(pty)) &&
    symbolp(head(pty)) &&
    al_equal(stringDowncase(al_str(head(pty))), "values"))) {
    return tail(pty);
  } else {
    return [pty];
  }
}

/** Extends `env` with `bind`/`mv-let` parameters, filling bare binders from positional producer types `ptys`. */
export function xaeT21nBindEnv(ps: unknown, ptys: unknown, env: unknown, cx: unknown): unknown {
  if ((symbolp(ps) && (!(ps === null)))) {
    return mapPut(env, stringDowncase(al_str(ps)), (pairp(ptys) ? head(ptys) : null));
  } else if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    const pty = (pairp(ptys) ? head(ptys) : null);
    return xaeT21nBindEnv(tail(ps), (pairp(ptys) ? tail(ptys) : null), ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? mapPut(env, stringDowncase(al_str(head(p))), (pairp(tail(p)) ? xaeT21nDeclTy(head(tail(p)), cx) : pty)) : ((symbolp(p) && (!(p === null)) && (!al_truthy(xaeRestMarkerP(p)))) ? mapPut(env, stringDowncase(al_str(p)), pty) : env)), cx);
  }
}

/** Rewrites one expression (see T21A.6). */
export function xaeT21nEx(e: unknown, env: unknown, cx: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xaeProperListP(e))))) {
    return e;
  } else if ((symbolp(head(e)) && (!(head(e) === null)))) {
    return xaeT21nForm(stringDowncase(al_str(head(e))), e, tail(e), env, cx);
  } else {
    return xaeT21nExs(e, env, cx, null);
  }
}

/** Rewrites every expression of a list in order. */
export function xaeT21nExs(es: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    return xaeT21nExs(tail(es), env, cx, cons(xaeT21nEx(head(es), env, cx), acc));
  }
}

/**
 * Dispatches one symbol-headed form: binders extend or shadow the environment, a single-parameter trait call or a
 * constrained generic call may be resolved, and every other form has its operands rewritten.
 */
export function xaeT21nForm(h: string, e: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  if ((al_equal(h, "quote") || al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit"))) {
    return e;
  } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
    if (pairp(args)) {
      const [nb, env2] = xaeT21nLetBnds(head(args), env, env, al_equal(h, "let*"), cx, null);
      return cons(head(e), cons(nb, xaeT21nExs(tail(args), env2, cx, null)));
    } else {
      return e;
    }
  } else if ((al_equal(h, "bind") || al_equal(h, "mv-let"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      const ptys = xaeT21nValuesTys(xaeT21nTy(head(tail(args)), env, cx));
      const env2 = xaeT21nBindEnv(head(args), ptys, env, cx);
      return cons(
        head(e),
        cons(
          head(args),
          cons(xaeT21nEx(head(tail(args)), env, cx), xaeT21nExs(tail(tail(args)), env2, cx, null))
        )
      );
    } else {
      return e;
    }
  } else if (al_equal(h, "lambda")) {
    if (pairp(args)) {
      const env2 = xaeT21nParamEnv(head(args), env, cx);
      const after = tail(args);
      return cons(
        head(e),
        cons(
          head(args),
          (
            (al_truthy(xaeReturnArrowP(after)) && pairp(tail(after)))
              ? cons(head(after), cons(head(tail(after)), xaeT21nExs(tail(tail(after)), env2, cx, null)))
              : xaeT21nExs(after, env2, cx, null)
          )
        )
      );
    } else {
      return e;
    }
  } else if (al_equal(h, "match")) {
    if (pairp(args)) {
      return cons(
        head(e),
        cons(
          xaeT21nEx(head(args), env, cx),
          xaeT21nCls(tail(args), env, cx, sym("pat"), xaeT21nTy(head(args), env, cx), null)
        )
      );
    } else {
      return e;
    }
  } else if (al_equal(h, "recv-match")) {
    return cons(head(e), xaeT21nCls(args, env, cx, sym("pat"), null, null));
  } else if (al_equal(h, "case")) {
    if (pairp(args)) {
      return cons(
        head(e),
        cons(xaeT21nEx(head(args), env, cx), xaeT21nCls(tail(args), env, cx, sym("key"), null, null))
      );
    } else {
      return e;
    }
  } else if (al_equal(h, "cond")) {
    return cons(head(e), xaeT21nCls(args, env, cx, sym("cond"), null, null));
  } else if ((al_equal(h, "if-some") || al_equal(h, "when-some"))) {
    return xaeT21nSome(e, args, env, cx);
  } else if ((al_equal(h, "if-match") || al_equal(h, "when-match"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      const env2 = xaeT21nPatEnv(head(args), xaeT21nTy(head(tail(args)), env, cx), env, cx);
      return cons(
        head(e),
        cons(
          head(args),
          cons(
            xaeT21nEx(head(tail(args)), env, cx),
            (
              (al_equal(h, "if-match") && pairp(tail(tail(args))))
                ? cons(xaeT21nEx(nth(2n, args), env2, cx), xaeT21nExs(tail(tail(tail(args))), env, cx, null))
                : xaeT21nExs(tail(tail(args)), env2, cx, null)
            )
          )
        )
      );
    } else {
      return e;
    }
  } else if (al_equal(h, "->>")) {
    if (pairp(args)) {
      return cons(
        head(e),
        cons(
          xaeT21nEx(head(args), env, cx),
          xaeT21nSteps(tail(args), xaeT21nTy(head(args), env, cx), env, cx, null)
        )
      );
    } else {
      return e;
    }
  } else if (al_equal(h, "pack-dyn")) {
    return xaeT21nPack(e, args, env, cx);
  } else if (env.has(h)) {
    return cons(head(e), xaeT21nExs(args, env, cx, null));
  } else if (al_truthy(xaeT21nSpMethodP(h, cx))) {
    return xaeT21nTcall(e, args, env, cx);
  } else if ((al_at(cx, 2n)).has(h)) {
    return xaeT21nGcall(h, e, args, env, cx);
  } else {
    return cons(head(e), xaeT21nExs(args, env, cx, null));
  }
}

/**
 * Rewrites `let`/`let*`/`par-let` bindings, returning `(values bindings body-env)`; a typed binder takes its declared
 * type and an untyped one the static type of its (unrewritten) initializer.
 */
export function xaeT21nLetBnds(bnds: unknown, outer: unknown, cur: unknown, isStar: boolean, cx: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return [reverse(acc), cur];
  } else {
    const b = head(bnds);
    const renv = (al_truthy(isStar) ? cur : outer);
    if ((pairp(b) &&
      pairp(tail(b)) &&
      pairp(head(b)) &&
      symbolp(head(head(b))) &&
      (!(head(head(b)) === null)))) {
      return xaeT21nLetBnds(tail(bnds), outer, mapPut(cur, stringDowncase(al_str(head(head(b)))), (pairp(tail(head(b))) ? xaeT21nDeclTy(head(tail(head(b))), cx) : null)), isStar, cx, cons(cons(head(b), xaeT21nExs(tail(b), renv, cx, null)), acc));
    } else if ((pairp(b) && pairp(tail(b)) && symbolp(head(b)) && (!(head(b) === null)))) {
      return xaeT21nLetBnds(tail(bnds), outer, mapPut(cur, stringDowncase(al_str(head(b))), xaeT21nTy(head(tail(b)), renv, cx)), isStar, cx, cons(cons(head(b), xaeT21nExs(tail(b), renv, cx, null)), acc));
    } else if ((pairp(b) && symbolp(head(b)) && (!(head(b) === null)))) {
      return xaeT21nLetBnds(tail(bnds), outer, mapPut(cur, stringDowncase(al_str(head(b))), null), isStar, cx, cons(b, acc));
    } else if ((symbolp(b) && (!(b === null)))) {
      return xaeT21nLetBnds(tail(bnds), outer, mapPut(cur, stringDowncase(al_str(b)), null), isStar, cx, cons(b, acc));
    } else {
      return xaeT21nLetBnds(tail(bnds), outer, cur, isStar, cx, cons(b, acc));
    }
  }
}

/** Normalizes newly bound raw surface types in `env1` (differing from `env0`) under `cx`. */
// local
function xaeT21nNormEnv(ks: unknown, env0: unknown, env1: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    const v = (env1.get(k) ?? null);
    return xaeT21nNormEnv(tail(ks), env0, env1, cx, (
      ((!(v === null)) && (!(env0.has(k) && al_equal((env0.get(k) ?? null), v))))
        ? mapPut(acc, k, xaeT21nDeclTy(v, cx))
        : acc
    ));
  }
}

/** Binds pattern variables of `pat` against normalized scrutinee type `scr-ty` under `cx`. */
// local
function xaeT21nPatEnv(pat: unknown, scrTy: unknown, env: unknown, cx: unknown): unknown {
  const env1 = xaeT15BindPatEnv(pat, scrTy, env, al_at(cx, 0n));
  return xaeT21nNormEnv(mapKeys(env1), env, env1, cx, env1);
}

/**
 * Rewrites `match`/`recv-match` (`'pat`: pattern variables bind from `scr-ty`), `case` (`'key`: datum keys kept) or `cond`
 * (`'cond`: every element rewritten) clauses.
 */
export function xaeT21nCls(cls: unknown, env: unknown, cx: unknown, mode: string, scrTy: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    return xaeT21nCls(tail(cls), env, cx, mode, scrTy, cons(
      ((!pairp(cl)) ? cl : (al_eq(mode, sym("cond")) ? xaeT21nExs(cl, env, cx, null) : (al_eq(mode, sym("key")) ? cons(head(cl), xaeT21nExs(tail(cl), env, cx, null)) : cons(head(cl), xaeT21nExs(tail(cl), xaeT21nPatEnv(head(cl), scrTy, env, cx), cx, null))))),
      acc
    ));
  }
}

/** Rewrites `(if-some (x e) then [else])` / `(when-some ((x e) ...) body ...)`: binders unwrap `(? T) -> T` sequentially. */
export function xaeT21nSome(e: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  if ((!(pairp(args) && pairp(head(args))))) {
    return cons(head(e), xaeT21nExs(args, env, cx, null));
  } else {
    const spec = head(args);
    const single = (
      (symbolp(head(spec)) && al_bool((!(head(spec) === null)))) ||
      (
        pairp(head(spec)) &&
        (
          symbolp(head(head(spec))) &&
          (
            pairp(tail(head(spec))) &&
            (
              al_bool((tail(tail(head(spec))) === null)) &&
              (pairp(tail(spec)) && al_bool((tail(tail(spec)) === null)))
            )
          )
        )
      )
    );
    const bs = (al_truthy(single) ? [spec] : spec);
    const [nbs, env2] = xaeT21nSomeBnds(bs, env, cx, null);
    const nspec = (al_truthy(single) ? head(nbs) : nbs);
    if ((al_equal(stringDowncase(al_str(head(e))), "if-some") && pairp(tail(args)))) {
      return cons(
        head(e),
        cons(
          nspec,
          cons(xaeT21nEx(head(tail(args)), env2, cx), xaeT21nExs(tail(tail(args)), env, cx, null))
        )
      );
    } else {
      return cons(head(e), cons(nspec, xaeT21nExs(tail(args), env2, cx, null)));
    }
  }
}

/** Rewrites `if-some`/`when-some` bindings sequentially while extending `env` with declared or unwrapped `(? T)` types. */
export function xaeT21nSomeBnds(bs: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [reverse(acc), env];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xaeT21nSomeBnds(tail(bs), env, cx, cons(b, acc));
    } else {
      const lhs = head(b);
      const rhs = head(tail(b));
      const nrhs = xaeT21nExs(tail(b), env, cx, null);
      const env2 = ((pairp(lhs) && symbolp(head(lhs)) && (!(head(lhs) === null)) && pairp(tail(lhs))) ? mapPut(env, stringDowncase(al_str(head(lhs))), xaeT21nDeclTy(head(tail(lhs)), cx)) : ((symbolp(lhs) && (!(lhs === null))) ? (() => {
        const rty = xaeT21nTy(rhs, env, cx);
        const uty = xaeT15UnwrapOptTy(rty, al_at(al_at(cx, 0n), 0n), 0n);
        return mapPut(env, stringDowncase(al_str(lhs)), ((uty === null) ? null : xaeT21nDeclTy(uty, cx)));
      })() : env));
      return xaeT21nSomeBnds(tail(bs), env2, cx, cons(cons(lhs, nrhs), acc));
    }
  }
}

/** True when `h` names a method of a declared single-parameter trait. */
export function xaeT21nSpMethodP(h: string, cx: unknown): boolean {
  const t15 = al_at(cx, 0n);
  const msig = ((al_at(t15, 3n)).get(h) ?? null);
  const tr = ((msig === null) ? null : ((al_at(t15, 1n)).get(al_at(msig, 0n)) ?? null));
  return (al_bool((!(tr === null))) && (pairp(al_at(tr, 1n)) && al_bool((tail(al_at(tr, 1n)) === null))));
}

/** Index of the first parameter declared with the trait's own type variable `tp` (the dispatch receiver), or -1. */
export function xaeT21nSelfIdx(ptys: unknown, tp: string, i: bigint): bigint {
  if ((!pairp(ptys))) {
    return -1n;
  } else if ((symbolp(head(ptys)) &&
    (!(head(ptys) === null)) &&
    al_equal(stringDowncase(al_str(head(ptys))), tp))) {
    return i;
  } else {
    return xaeT21nSelfIdx(tail(ptys), tp, al_wrap((i + 1n)));
  }
}

/**
 * Rewrites a single-parameter trait call `(m arg ...)`: the receiver's static type picks the impl closure (or a
 * parameterized-impl specialization) the compiler would call; an unresolved receiver keeps run-time dispatch.
 */
export function xaeT21nTcall(e: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  const t15 = al_at(cx, 0n);
  const msig = ((al_at(t15, 3n)).get(stringDowncase(al_str(head(e)))) ?? null);
  const tnm = al_at(msig, 0n);
  const tp = stringDowncase(al_str(head(al_at(((al_at(t15, 1n)).get(tnm) ?? null), 1n))));
  const ptys = al_at(msig, 2n);
  const sargs = xaeT21nExs(args, env, cx, null);
  const si = xaeT21nSelfIdx(ptys, tp, 0n);
  if (((si < 0n) || (!(xaeProperListLenLoop(args, 0n) === xaeProperListLenLoop(ptys, 0n))))) {
    return cons(head(e), sargs);
  } else {
    const hit = xaeT21nDisp(tnm, al_at(msig, 1n), xaeT21nTy(nth(si, args), env, cx), cx);
    return cons(((hit === null) ? head(e) : hit), sargs);
  }
}

/** True when trait `tnm` has a concrete (non-parameterized) impl registered under key `k`. */
export function xaeT21nConcImplP(tnm: string, k: string, entries: unknown): boolean {
  if ((!pairp(entries))) {
    return null;
  } else if ((al_equal(al_at(head(entries), 0n), k) && (!(al_truthy(al_at(head(entries), 2n)))))) {
    return true;
  } else {
    return xaeT21nConcImplP(tnm, k, tail(entries));
  }
}

/**
 * Callee symbol of trait method `m` of `tnm` at static receiver type `d`: the newtype's impl closure (a missing impl
 * is the compiler's type error), a specialization of a parameterized impl whose binding mentions an erased head or
 * whose constructor is one (a generic newtype or `?`, so even an inherited default method body resolves at the
 * receiver's type), that impl's closure when the method has no template, or nil to keep run-time dispatch. A
 * structured `d` that mentions an erased head is first checked as the compiler checks the call (xae-t21n-chk-call),
 * since the erased value can no longer show its elements, and one inside a template as the compiler's check copy
 * does (xae-t21n-chk-entail).
 */
export function xaeT21nDisp(tnm: string, m: string, d: unknown, cx: unknown): unknown {
  const _ab = (al_truthy(xaeT21nAbsMentP(d, cx)) ? xaeT21nChkEntail(tnm, d, cx) : true);
  if ((symbolp(d) && (!(d === null)) && (al_at(cx, 1n)).has(al_str(d)))) {
    if (al_truthy(xaeT21nConcImplP(tnm, al_str(d), al_map_get_or(al_at(al_at(cx, 0n), 2n), tnm, null)))) {
      return xaeImplFnSym(tnm, al_str(d), m);
    } else {
      return xaeRaise(("Type error: type " + al_str(d) + " does not implement trait " + tnm + " (calling trait method " + m + ")"));
    }
  } else if ((pairp(d) && symbolp(head(d)) && (!(head(d) === null)))) {
    const hn = al_str(head(d));
    const bi = ((al_at(cx, 3n)).get((tnm + "|" + hn)) ?? null);
    const _ck = (al_truthy(xaeT21nChkP(d, tnm, cx)) ? xaeT21nChkCall(tnm, d, cx) : true);
    if ((bi === null)) {
      return null;
    } else {
      const [ok, b] = xaeT21nTgBind(bi, d, cx);
      const bl = xaeT21nBindsList(al_at(bi, 0n), b, null);
      if (((!al_truthy(ok)) || (bl === null))) {
        return null;
      } else if (((al_truthy(xaeT21nMentP(bl, al_at(cx, 1n))) || (al_at(cx, 1n)).has(hn)) &&
        (!(xaeT21nBdef(bi, tnm, m, cx) === null)))) {
        return stringToSymbol(xaeT21nSpecName("b", (tnm + " " + hn + " " + m), bl));
      } else if ((al_at(cx, 1n)).has(hn)) {
        return xaeImplFnSym(tnm, hn, m);
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/**
 * True when static type `d` is one whose constraints for trait `tn` the static pass checks: it mentions an erased head
 * (a run-time element check cannot see it) or a type variable of the enclosing unconstrained generic (which implements
 * nothing, as in the compiler), has a shape the checks judge (xae-t21n-known-ty-p) and is no `dyn` type (a call on one
 * dispatches through its vtable).
 */
export function xaeT21nChkP(d: unknown, tn: string, cx: unknown): boolean {
  return (
    (!(d === null))
      ? (
        al_truthy(al_or(xaeT21nMentP(d, al_at(cx, 1n)), () => xaeT21nOpenP(d, al_at(cx, 5n))))
          ? (
            al_truthy(xaeT21nKnownTyP(d, tn, cx))
              ? al_bool((!(pairp(d) && al_eq(head(d), sym("dyn")))))
              : null
          )
          : null
      )
      : null
  );
}

/**
 * True when normalized type `ty` is one the static checks for trait `tn` judge as the compiler does: every constructor
 * application `(ctor arg ...)` (Alien has no higher-kinded type variables, so `fn`, option, tuple, record, `dyn` and
 * `future` types are concrete too), a declared newtype, primitive, struct or data name, a type with an impl of `tn` at
 * its key, a built-in type name (xae-t21n-builtin-ty-p), or a type variable of the enclosing unconstrained generic.
 * Only nil (unknown) and the type variables of a constrained generic or impl (covered by their declared bounds) are
 * left to run-time dispatch.
 */
export function xaeT21nKnownTyP(ty: unknown, tn: string, cx: unknown): boolean {
  if (pairp(ty)) {
    return (symbolp(head(ty)) ? ((!(head(ty) === null)) ? xaeProperListP(ty) : null) : null);
  } else if ((symbolp(ty) && (!(ty === null)))) {
    const h = al_str(ty);
    return (
      (al_at(cx, 1n)).has(h)
        ? true
        : al_or(
          xaeImplTargetOkP(h, al_at(al_at(cx, 0n), 0n)),
          () => al_or(
            xaeT21nConcImplP(tn, h, al_map_get_or(al_at(al_at(cx, 0n), 2n), tn, null)),
            () => al_or(xaeT21nBuiltinTyP(h), () => al_bool((al_at(cx, 5n)).has(h)))
          )
        )
    );
  } else {
    return null;
  }
}

/**
 * True for a bare built-in type name, including the compiler's `| dyn:<trait>|` nominal. None is an impl target (an
 * impl targets a primitive, struct or data name), so such a type implements no trait, as in the compiler.
 */
export function xaeT21nBuiltinTyP(h: string): boolean {
  return al_or(
    xaeStrPfxP(h, " dyn:"),
    () => al_or(
      xaeStrPfxP(h, "__struct_ dyn:"),
      () => al_bool((!(member(
        h,
        [
          "any",
          "list",
          "vec",
          "pvec",
          "map",
          "pair",
          "fn",
          "function",
          "tuple",
          "record",
          "future",
          "chan",
          "ref",
          "pid",
          "slice",
          "strbuf",
          "bytes",
          "i64-vec",
          "f64-vec",
          "i32-vec",
          "f32-vec",
          "u8-vec"
        ]
      ) === null)))
    )
  );
}

/**
 * True when normalized type `ty` has an impl of trait `tn` as the compiler's `xa-tr-has-impl-p` resolves one: a
 * concrete impl at its key, or the parameterized impl of its constructor whose every constraint holds at the types its
 * target binds (xae-t21n-cs-ok-p, one level deeper); past the compiler's depth cap (16) it has none, and neither has a
 * type variable of the enclosing unconstrained generic. A type the static pass cannot judge (xae-t21n-known-ty-p)
 * passes and is left to run-time dispatch.
 */
export function xaeT21nImplOkP(tn: string, ty: unknown, cx: unknown, d: bigint): boolean {
  const ents = al_map_get_or(al_at(al_at(cx, 0n), 2n), tn, null);
  if ((d > 16n)) {
    return null;
  } else if ((!(al_truthy(xaeT21nKnownTyP(ty, tn, cx))))) {
    return true;
  } else if (symbolp(ty)) {
    return ((!((al_at(cx, 5n)).has(al_str(ty)))) ? xaeT21nConcImplP(tn, al_str(ty), ents) : null);
  } else if (al_truthy(xaeT21nConcImplP(tn, al_str(head(ty)), ents))) {
    return true;
  } else {
    const bi = ((al_at(cx, 3n)).get((tn + "|" + al_str(head(ty)))) ?? null);
    return (
      (!(bi === null))
        ? (() => {
          const [ok, bm] = xaeT21nTgBind(bi, ty, cx);
          return (al_truthy(ok) ? xaeT21nCsOkP(al_at(bi, 4n), bm, cx, al_wrap((d + 1n)), null) : null);
        })()
        : null
    );
  }
}

/**
 * Binding of the type parameters of parameterized impl `bi` at normalized type `ty`, as the compiler's
 * `xa-tr-has-pimpl-p` zips a target `(ctor p ...)` of distinct parameters with the type's arguments, so a parameter at
 * an `any` argument binds `any` (the pattern matcher leaves it unbound, which would skip its constraints). Any other
 * target shape goes through the pattern matcher. Returns `(values ok binding)`.
 */
export function xaeT21nTgBind(bi: unknown, ty: unknown, cx: unknown): unknown {
  const tg = head(al_at(bi, 1n));
  if ((pairp(tg) &&
    al_truthy(xaeProperListP(ty)) &&
    al_truthy(xaeT21nDistTpsP(tail(tg), al_at(bi, 3n), new Map())) &&
    (xaeProperListLenLoop(tail(tg), 0n) === xaeProperListLenLoop(tail(ty), 0n)))) {
    return [true, xaeT21nZip(tail(tg), tail(ty), new Map())];
  } else {
    return xaeT15MatchTyList(al_at(bi, 1n), [ty], al_at(bi, 3n), al_at(al_at(cx, 0n), 0n), new Map());
  }
}

/** True when `xs` is a proper list of distinct type parameters of `tpset` (`seen` those already met). */
export function xaeT21nDistTpsP(xs: unknown, tpset: unknown, seen: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!(pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null))))) {
    return null;
  } else {
    const s = stringDowncase(al_str(head(xs)));
    return (
      tpset.has(s)
        ? ((!seen.has(s)) ? xaeT21nDistTpsP(tail(xs), tpset, mapPut(seen, s, true)) : null)
        : null
    );
  }
}

/**
 * True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm` (type-parameter
 * name to normalized type) at depth `d` (xae-t21n-impl-ok-p, through xae-t21n-cs-walk). With `raise-p` a failing trait
 * raises the compiler's element diagnostic (xae-t21n-no-impl) instead.
 */
export function xaeT21nCsOkP(cs: unknown, bm: unknown, cx: unknown, d: bigint, raiseP: boolean): boolean {
  return xaeT21nCsWalk(cs, bm, ((trs, bt) => {
    return xaeT21nTrsOkP(trs, bt, cx, d, raiseP);
  }));
}

/**
 * Walks a parameterized impl's raw constraint list `cs` at binding `bm` (type-parameter name to normalized type),
 * calling `chk` with each trait list and the type it constrains: each inline `(tp Trait ...)` and, after `:where`,
 * each constraint `(Trait T)` on one type `T` with the impl's parameters substituted (multi-parameter and equality
 * constraints are left to the impl's own checks). True when every call is.
 */
export function xaeT21nCsWalk(cs: unknown, bm: unknown, chk: unknown): boolean {
  if ((!pairp(cs))) {
    return true;
  } else if ((symbolp(head(cs)) &&
    (!(head(cs) === null)) &&
    al_equal(stringDowncase(al_str(head(cs))), ":where"))) {
    return xaeT21nWcsWalk(tail(cs), bm, chk);
  } else if ((pairp(head(cs)) && symbolp(head(head(cs))) && (!(head(head(cs)) === null)))) {
    return (
      al_truthy(chk(tail(head(cs)), al_map_get_or(bm, stringDowncase(al_str(head(head(cs)))), null)))
        ? xaeT21nCsWalk(tail(cs), bm, chk)
        : null
    );
  } else {
    return xaeT21nCsWalk(tail(cs), bm, chk);
  }
}

/** xae-t21n-cs-walk over the constraints `ws` of a `:where` tail. */
export function xaeT21nWcsWalk(ws: unknown, bm: unknown, chk: unknown): boolean {
  if ((!pairp(ws))) {
    return true;
  } else {
    const w = head(ws);
    const ta = (
      (pairp(w) &&
        al_truthy(xaeProperListP(w)) &&
        symbolp(head(w)) &&
        (!(head(w) === null)) &&
        (!(al_equal(al_str(head(w)), "="))))
        ? xaeT18bStripEffArgs(tail(w))
        : null
    );
    return (
      al_truthy((
        (!(pairp(ta) && (tail(ta) === null)))
          ? true
          : chk([head(w)], xaeT21nNorm(xaeT15SubstMany(head(ta), bm)))
      ))
        ? xaeT21nWcsWalk(tail(ws), bm, chk)
        : null
    );
  }
}

/**
 * True when every trait named in `trs` (symbols or lowercase strings; effect names skipped, xae-t21n-tr-name) has an
 * impl at bound type `bt` (xae-t21n-impl-ok-p at depth `d`); with `raise-p` a missing one raises the compiler's element
 * diagnostic.
 */
export function xaeT21nTrsOkP(trs: unknown, bt: unknown, cx: unknown, d: bigint, raiseP: boolean): boolean {
  if ((!pairp(trs))) {
    return true;
  } else {
    const tn = xaeT21nTrName(head(trs));
    if ((al_equal(tn, "") || al_truthy(xaeT21nImplOkP(tn, bt, cx, d)))) {
      return xaeT21nTrsOkP(tail(trs), bt, cx, d, raiseP);
    } else if (al_truthy(raiseP)) {
      return xaeT21nNoImpl(bt, tn);
    } else {
      return null;
    }
  }
}

/**
 * Raises the compiler's diagnostic for type `ty` lacking an impl of trait `tn`, spelled as the compiler shows it: a
 * type name as itself, any other type as its s-expression, each plain `(dyn T)` as the nominal `| dyn:t|`.
 */
export function xaeT21nNoImpl(ty: unknown, tn: string): boolean {
  const dt = xaeT21nDispTy(ty);
  return xaeRaise(("Type error: type " + stringDowncase((symbolp(dt) ? al_str(dt) : xaeFormatSexp(dt))) + " does not implement trait " + tn));
}

/** Normalized type `ty` with each `(dyn T)` of a plain trait name `T` replaced by the compiler's nominal `| dyn:t|`. */
export function xaeT21nDispTy(ty: unknown): unknown {
  if ((pairp(ty) &&
    al_eq(head(ty), sym("dyn")) &&
    pairp(tail(ty)) &&
    (tail(tail(ty)) === null) &&
    symbolp(head(tail(ty))) &&
    (!(head(tail(ty)) === null)))) {
    return stringToSymbol((" dyn:" + xaeT18bDynNom(al_str(head(tail(ty))))));
  } else if (pairp(ty)) {
    return cons(xaeT21nDispTy(head(ty)), xaeT21nDispTy(tail(ty)));
  } else {
    return ty;
  }
}

/**
 * Checks a call of a method of trait `tn` at static receiver type `d` = `(ctor arg ...)` as the compiler's
 * `xa-tr-rw-bmethod` does: a concrete impl over the constructor needs nothing more; else the constructor's
 * parameterized impl must match `d`, every constraint must hold at the types its target binds (the diagnostic names the
 * element type), and every supertrait of `tn` must have an impl at `d` (`xa-tr-chk-conc-supers`). Raises the
 * compiler's type error.
 */
export function xaeT21nChkCall(tn: string, d: unknown, cx: unknown): boolean {
  const hn = al_str(head(d));
  if (al_truthy(xaeT21nConcImplP(tn, hn, al_map_get_or(al_at(al_at(cx, 0n), 2n), tn, null)))) {
    return true;
  } else {
    const bi = ((al_at(cx, 3n)).get((tn + "|" + hn)) ?? null);
    if ((bi === null)) {
      return xaeT21nNoImpl(d, tn);
    } else {
      const [ok, bm] = xaeT21nTgBind(bi, d, cx);
      if ((!al_truthy(ok))) {
        return xaeT21nNoImpl(d, tn);
      } else {
        return (
          al_truthy(xaeT21nCsOkP(al_at(bi, 4n), bm, cx, 0n, true))
            ? xaeT21nSupsOkP(xaeT21nAllSups(tn, cx), d, tn, cx)
            : null
        );
      }
    }
  }
}

/** Requires an impl at `d` of every supertrait in `ss` of trait `tn`, raising the compiler's supertrait diagnostic. */
export function xaeT21nSupsOkP(ss: unknown, d: unknown, tn: string, cx: unknown): boolean {
  if ((!pairp(ss))) {
    return true;
  } else if (al_truthy(xaeT21nImplOkP(head(ss), d, cx, 0n))) {
    return xaeT21nSupsOkP(tail(ss), d, tn, cx);
  } else {
    return xaeRaise(("Type error: type " + stringDowncase(xaeFormatSexp(d)) + " must implement supertrait " + head(ss) + " required by " + tn));
  }
}

/** Every supertrait of trait `tn`, transitively and once each (`tn` excluded), by lowercase name. */
export function xaeT21nAllSups(tn: string, cx: unknown): unknown {
  return xaeT21nSupsWalk(xaeT21nSupList(tn, cx), cx, mapPut(new Map(), tn, true), null);
}

/** Lowercase names of the direct supertraits of trait `tn` (nil for an unknown trait). */
export function xaeT21nSupList(tn: string, cx: unknown): unknown {
  const tr = ((al_at(al_at(cx, 0n), 1n)).get(tn) ?? null);
  if ((tr === null)) {
    return null;
  } else {
    return xaeT21nSupNames(al_at(tr, 3n), null);
  }
}

/** Breadth-first walk of supertrait work list `wl` (`vis` the traits seen), accumulating each new trait in `acc`. */
export function xaeT21nSupsWalk(wl: unknown, cx: unknown, vis: unknown, acc: unknown): unknown {
  if ((!pairp(wl))) {
    return reverse(acc);
  } else if (vis.has(head(wl))) {
    return xaeT21nSupsWalk(tail(wl), cx, vis, acc);
  } else {
    return xaeT21nSupsWalk(append(tail(wl), xaeT21nSupList(head(wl), cx)), cx, mapPut(vis, head(wl), true), cons(head(wl), acc));
  }
}

/**
 * Checks a `pack-dyn` for trait `tn` at static type `d` as compiled code does: `d` must have an impl of `tn`
 * (xae-t21n-impl-ok-p, the compiler's `xa-trmp-has-impl-p`), and a structured `d` must pass the call check of `tn` and
 * of every supertrait (xae-t21n-chk-call), whose methods its vtable slots instantiate at `d`.
 */
export function xaeT21nChkPack(tn: string, d: unknown, cx: unknown): boolean {
  if ((!(al_truthy(xaeT21nImplOkP(tn, d, cx, 0n))))) {
    return xaeT21nNoImpl(d, tn);
  } else if (pairp(d)) {
    return xaeT21nChkCalls(cons(tn, xaeT21nAllSups(tn, cx)), d, cx);
  } else {
    return true;
  }
}

/** xae-t21n-chk-call of each trait of `trs` at `d`. */
export function xaeT21nChkCalls(trs: unknown, d: unknown, cx: unknown): boolean {
  if ((!pairp(trs))) {
    return true;
  } else {
    return (al_truthy(xaeT21nChkCall(head(trs), d, cx)) ? xaeT21nChkCalls(tail(trs), d, cx) : null);
  }
}

/** True when static type `d` mentions a type variable of the template being rewritten (context slot 6). */
export function xaeT21nAbsMentP(d: unknown, cx: unknown): boolean {
  return ((!(al_at(cx, 6n) === null)) ? xaeT21nOpenP(d, al_at(al_at(cx, 6n), 1n)) : null);
}

/**
 * Checks a call of a method of trait `tn` at receiver `d` over the template's own type variables as the compiler's
 * check copy does: first resolves `:where` projection equalities `(= (Assoc a) Ty)`, accepts `(dyn ...)` vtable
 * receivers, and otherwise verifies type-variable bounds or parameterized-impl entailment. Raises the compiler's error.
 */
export function xaeT21nChkEntail(tn: string, d0: unknown, cx: unknown): boolean {
  const eqs = (
    ((!(al_at(cx, 6n) === null)) && (al_len(al_at(cx, 6n)) > 3n))
      ? al_at(al_at(cx, 6n), 3n)
      : new Map()
  );
  const dk = (pairp(d0) ? stringDowncase(xaeFormatSexp(d0)) : "");
  const d = (((!(al_equal(dk, ""))) && eqs.has(dk)) ? (eqs.get(dk) ?? null) : d0);
  if ((pairp(d) && al_eq(head(d), sym("dyn")))) {
    return true;
  } else if (symbolp(d)) {
    return xaeT21nEntTrs([tn], d, cx);
  } else if ((!(symbolp(head(d)) && (!(head(d) === null)) && al_truthy(xaeProperListP(d))))) {
    return true;
  } else if (al_truthy(xaeT21nConcImplP(tn, al_str(head(d)), al_map_get_or(al_at(al_at(cx, 0n), 2n), tn, null)))) {
    return true;
  } else {
    const bi = ((al_at(cx, 3n)).get((tn + "|" + al_str(head(d)))) ?? null);
    if ((bi === null)) {
      return xaeT21nNoImpl(d, tn);
    } else {
      const [ok, bm] = xaeT21nTgBind(bi, d, cx);
      if (al_truthy(ok)) {
        return xaeT21nCsWalk(al_at(bi, 4n), bm, ((trs, bt) => {
          return xaeT21nEntTrs(trs, bt, cx);
        }));
      } else {
        return xaeT21nNoImpl(d, tn);
      }
    }
  }
}

/**
 * Entailment of the traits `trs` at type `bt` inside a template, as the compiler's `xa-tr-chk-entail` judges an element
 * binding there: a type variable of the template must carry each trait among its bounds, a named type must implement
 * it (xae-t21n-impl-ok-p) and a constructor type needs a parameterized impl of it over its constructor (whose own
 * element constraints are checked where an instance is built). Raises the compiler's error for the first that fails.
 */
export function xaeT21nEntTrs(trs: unknown, bt: unknown, cx: unknown): boolean {
  if ((!pairp(trs))) {
    return true;
  } else {
    const tn = xaeT21nTrName(head(trs));
    const bs = al_at(al_at(cx, 6n), 1n);
    return (
      al_truthy((al_equal(tn, "") ? true : ((symbolp(bt) && (!(bt === null)) && bs.has(al_str(bt))) ? al_or(
        xaeEffMemberP(tn, (bs.get(al_str(bt)) ?? null)),
        () => xaeRaise(("Type error: type parameter " + al_str(bt) + " lacks required trait constraint " + tn))
      ) : ((symbolp(bt) && (!(bt === null))) ? al_or(xaeT21nImplOkP(tn, bt, cx, 0n), () => xaeT21nNoImpl(bt, tn)) : ((pairp(bt) && symbolp(head(bt)) && (!(head(bt) === null))) ? ((al_at(cx, 3n)).has((tn + "|" + al_str(head(bt)))) ? true : xaeT21nNoImpl(bt, tn)) : true)))))
        ? xaeT21nEntTrs(tail(trs), bt, cx)
        : null
    );
  }
}

/**
 * xae-t21n-ent-trs at a constrained generic's binding `bt` when it mentions a type variable of the template; a closed
 * binding is checked when the call runs.
 */
export function xaeT21nEntOpen(trs: unknown, bt: unknown, cx: unknown): boolean {
  return ((!(al_truthy(xaeT21nOpenP(bt, al_at(al_at(cx, 6n), 1n))))) ? true : xaeT21nEntTrs(trs, bt, cx));
}

/**
 * Checks a `pack-dyn` for trait `tn` at receiver `d` over the template's own type variables, as the compiler's
 * `xa-trmp-chk-entailed` does: the constraint `(tn d)` must be entailed (xae-t21n-entailed-p).
 */
export function xaeT21nChkEntailed(tn: string, d: unknown, cx: unknown): boolean {
  return al_or(
    xaeT21nEntailedP(tn, d, cx, 0n),
    () => xaeRaise(("Type error: constraint (" + tn + " " + stringDowncase(xaeFormatSexp(xaeT21nDispTy(d))) + ") is not entailed in " + al_at(al_at(cx, 6n), 0n)))
  );
}

/**
 * Entailment of constraint `(tn ty)` inside the template being rewritten, as the compiler's `xa-trmp-entailed-p`
 * decides it: an in-scope `:where` fact or a type variable's bounds, a closed type through its impls
 * (xae-t21n-impl-ok-p), or an open constructor type through the parameterized impl of its constructor whose element
 * constraints are entailed in turn (at most 16 levels deep, the compiler's depth cap).
 */
export function xaeT21nEntailedP(tn: string, ty: unknown, cx: unknown, d: bigint): boolean {
  const bs = al_at(al_at(cx, 6n), 1n);
  if ((d > 16n)) {
    return null;
  } else if (al_truthy(xaeEffMemberP(xaeT21nFactKey(tn, ty), al_at(al_at(cx, 6n), 2n)))) {
    return true;
  } else if ((symbolp(ty) && (!(ty === null)) && bs.has(al_str(ty)))) {
    return xaeEffMemberP(tn, (bs.get(al_str(ty)) ?? null));
  } else if ((!(al_truthy(xaeT21nOpenP(ty, bs))))) {
    return xaeT21nImplOkP(tn, ty, cx, 0n);
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)) && al_truthy(xaeProperListP(ty)))) {
    const bi = ((al_at(cx, 3n)).get((tn + "|" + al_str(head(ty)))) ?? null);
    return (
      (!(bi === null))
        ? (() => {
          const [ok, bm] = xaeT21nTgBind(bi, ty, cx);
          return (
            al_truthy(ok)
              ? xaeT21nCsWalk(al_at(bi, 4n), bm, ((trs, bt) => {
                return xaeT21nEntAllP(trs, bt, cx, al_wrap((d + 1n)));
              }))
              : null
          );
        })()
        : null
    );
  } else {
    return null;
  }
}

/** xae-t21n-entailed-p of every trait of `trs` at type `bt` (effects skipped). */
export function xaeT21nEntAllP(trs: unknown, bt: unknown, cx: unknown, d: bigint): boolean {
  return (
    (!pairp(trs))
      ? true
      : (() => {
        const tn = xaeT21nTrName(head(trs));
        return (
          al_truthy((al_equal(tn, "") ? true : xaeT21nEntailedP(tn, bt, cx, d)))
            ? xaeT21nEntAllP(tail(trs), bt, cx, d)
            : null
        );
      })()
  );
}

/**
 * Rejects a `pack-dyn` (dyn spec `sp`) whose receiver `d` mentions a type variable of the enclosing unconstrained
 * generic with the compiler's diagnostic (`xa-trdyn-bad-recv-p`), unless it may pack through the one generic instance
 * of blanket impls (`xa-trdyn-erasable-p`): a constructor application whose constructor has, for the trait and every
 * supertrait, a parameterized impl that constrains no element, and a spec with no associated-type binding.
 */
export function xaeT21nChkOpenPack(sp: unknown, d: unknown, cx: unknown): boolean {
  if (((!(al_truthy(xaeT21nOpenP(d, al_at(cx, 5n))))) ||
    ((al_at(sp, 2n) === null) &&
      pairp(d) &&
      al_truthy(xaeT21nFreeImplsP(cons(al_at(sp, 0n), xaeT21nAllSups(al_at(sp, 0n), cx)), al_str(head(d)), cx))))) {
    return true;
  } else {
    return xaeRaise(("Type error: pack-dyn needs a statically known receiver type for trait " + al_at(sp, 0n) + "; annotate the operand"));
  }
}

/** True when each trait of `trs` has a parameterized impl over constructor `hn` that constrains no element. */
export function xaeT21nFreeImplsP(trs: unknown, hn: string, cx: unknown): boolean {
  return (
    (!pairp(trs))
      ? true
      : (() => {
        const bi = ((al_at(cx, 3n)).get((head(trs) + "|" + hn)) ?? null);
        return (
          (!(bi === null))
            ? (al_truthy(xaeT21nCsFreeP(al_at(bi, 4n))) ? xaeT21nFreeImplsP(tail(trs), hn, cx) : null)
            : null
        );
      })()
  );
}

/**
 * True when a parameterized impl's raw constraint list `cs` names no trait or effect: bare type parameters (or `(tp)`)
 * and no `:where` constraint.
 */
export function xaeT21nCsFreeP(cs: unknown): boolean {
  if ((!pairp(cs))) {
    return true;
  } else if ((symbolp(head(cs)) &&
    (!(head(cs) === null)) &&
    al_equal(stringDowncase(al_str(head(cs))), ":where"))) {
    return al_bool((!pairp(tail(cs))));
  } else if ((symbolp(head(cs)) || (pairp(head(cs)) && (tail(head(cs)) === null)))) {
    return xaeT21nCsFreeP(tail(cs));
  } else {
    return null;
  }
}

/** True when normalized type `ty` mentions a name of set `tvs` (a type variable of the enclosing unconstrained generic). */
export function xaeT21nOpenP(ty: unknown, tvs: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_bool(tvs.has(al_str(ty)));
  } else if (pairp(ty)) {
    return al_or(xaeT21nOpenP(head(ty), tvs), () => xaeT21nOpenP(tail(ty), tvs));
  } else {
    return null;
  }
}

/** Bound types of type parameters `tps` (in order) from binding map `b`, or nil when one is unbound. */
export function xaeT21nBindsList(tps: unknown, b: unknown, acc: unknown): unknown {
  if ((!pairp(tps))) {
    return reverse(acc);
  } else if (b.has(head(tps))) {
    return xaeT21nBindsList(tail(tps), b, cons(xaeT21nNorm((b.get(head(tps)) ?? null)), acc));
  } else {
    return null;
  }
}

/**
 * Template of method `m` of parameterized impl `bi` of trait `tnm`: the impl's own clause, else the trait's default
 * with the trait's type variable bound to the impl target (the clause the impl inherits), or nil.
 */
export function xaeT21nBdef(bi: unknown, tnm: string, m: string, cx: unknown): unknown {
  const own = xaeT21nItemDef(al_at(bi, 2n), m);
  if ((!(own === null))) {
    return own;
  } else {
    const tr = ((al_at(al_at(cx, 0n), 1n)).get(tnm) ?? null);
    const d = ((tr === null) ? null : xaeT21nItemDef(al_at(tr, 4n), m));
    if (((d === null) || (!pairp(tail(tail(d)))))) {
      return null;
    } else {
      const tp = stringDowncase(al_str(head(al_at(tr, 1n))));
      const tg = head(al_at(bi, 1n));
      const after = tail(tail(tail(d)));
      return cons(
        head(d),
        cons(
          head(tail(d)),
          cons(
            xaeSubstParamTypes(nth(2n, d), tp, tg, null),
            (
              (al_truthy(xaeReturnArrowP(after)) && pairp(tail(after)))
                ? cons(head(after), cons(xaeSubstTparam(head(tail(after)), tp, tg), tail(tail(after))))
                : after
            )
          )
        )
      );
    }
  }
}

/** The `(def m ...)` method item of an impl named `m` (by base name), or nil. */
export function xaeT21nItemDef(items: unknown, m: string): unknown {
  if ((!pairp(items))) {
    return null;
  } else if (al_truthy((() => {
    const it = head(items);
    return (
      pairp(it)
        ? (
          al_truthy(xaeImplDefHeadP(head(it)))
            ? (
              pairp(tail(it)) &&
              (
                symbolp(head(tail(it))) &&
                (
                  al_bool((!(head(tail(it)) === null))) &&
                  al_equal(xaeBaseName(stringDowncase(al_str(head(tail(it))))), xaeBaseName(m))
                )
              )
            )
            : null
        )
        : null
    );
  })())) {
    return head(items);
  } else {
    return xaeT21nItemDef(tail(items), m);
  }
}

/**
 * Rewrites a call of constrained generic `h`: a type-parameter binding that mentions a newtype selects a
 * specialization whose body resolves trait calls at those types, as the compiler's monomorphizer does.
 */
export function xaeT21nGcall(h: string, e: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  const sargs = xaeT21nExs(args, env, cx, null);
  const g = xaeT21nGspec(h, xaeT21nTys(args, env, cx, null), cx);
  return cons(((g === null) ? head(e) : g), sargs);
}

/**
 * Specialization callee of constrained generic `h` at argument types `atys`, when the type-parameter binding they
 * give mentions an erased head (nil otherwise, or when the argument count differs from the signature). The binding is
 * matched argument by argument (xae-t21n-gmatch: an unknown or mismatched argument binds nothing but leaves the others,
 * and an `any` argument binds `any`, as the compiler infers it). When it, or the argument types alone, mention an
 * erased head (`(? str)` or `(Id str)` at a parameter `(? b)` or `(Id b)`, which cannot show the `str` it binds at run
 * time), every bound parameter is checked against the generic's constraints (xae-t21n-gen-cs-chk), as the compiler
 * checks the instantiation; inside a template, a binding over the template's own type variables must be entailed by
 * their bounds (xae-t21n-ent-open), as in the compiler's check copy. Only a complete binding that mentions an erased
 * head specializes (its header keeps the constraints of the parameters still dispatched at run time,
 * xae-t21n-ghdr-tps); otherwise the template's run-time dispatch sees the elements.
 */
export function xaeT21nGspec(h: string, atys: unknown, cx: unknown): unknown {
  const sig = ((al_at(cx, 2n)).get(h) ?? null);
  const tps = al_at(sig, 1n);
  const ptys = al_at(sig, 2n);
  if ((!(xaeProperListLenLoop(atys, 0n) === xaeProperListLenLoop(ptys, 0n)))) {
    return null;
  } else {
    const [ok, b] = xaeT21nGmatch(ptys, atys, xaeTparamSet(tps, new Map()), al_at(al_at(cx, 0n), 0n), true, new Map());
    const bl = (al_truthy(ok) ? xaeT21nBindsList(tps, b, null) : null);
    const bc = xaeT21nFillUnbound(tps, b);
    const _ab = (
      (!(al_at(cx, 6n) === null))
        ? xaeT21nGcsWalk(al_at(sig, 6n), al_at(sig, 4n), bc, ((trs, bt) => {
          return xaeT21nEntOpen(trs, bt, cx);
        }))
        : true
    );
    if ((al_truthy(xaeT21nMentP(bl, al_at(cx, 1n))) || al_truthy(xaeT21nMentP(atys, al_at(cx, 1n))))) {
      xaeT21nGenCsChk(al_at(sig, 6n), al_at(sig, 4n), bc, cx);
      if (al_truthy(xaeT21nMentP(bl, al_at(cx, 1n)))) {
        return stringToSymbol(xaeT21nSpecName("g", h, bl));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Binding `b` with each type parameter of `tps` it leaves unbound mapped to the unknown type `__xae_b_unbound`, which
 * every check skips: a `:where` constraint substituted with it keeps no bare parameter name, which could otherwise
 * read as a type variable of the caller.
 */
export function xaeT21nFillUnbound(tps: unknown, b: unknown): unknown {
  if ((!pairp(tps))) {
    return b;
  } else if (b.has(head(tps))) {
    return xaeT21nFillUnbound(tail(tps), b);
  } else {
    return xaeT21nFillUnbound(tail(tps), mapPut(b, head(tps), sym("__xae_b_unbound")));
  }
}

/**
 * Binding of a constrained generic's type parameters `tpset` from its parameter types `ps` and argument types `as`,
 * matched pair by pair (xae-t21n-gmatch-1) so one unknown (nil) or mismatched argument binds nothing and drops no other
 * argument's binding. Returns `(values ok binding)`, `ok` when every pair matched.
 */
export function xaeT21nGmatch(ps: unknown, as: unknown, tpset: unknown, smap: unknown, ok: boolean, b: unknown): unknown {
  if ((!pairp(ps))) {
    return [ok, b];
  } else {
    const [ok1, b1] = xaeT21nGmatch1(head(ps), head(as), tpset, smap, b);
    return xaeT21nGmatch(tail(ps), tail(as), tpset, smap, (al_truthy(ok) ? ok1 : null), (al_truthy(ok1) ? b1 : b));
  }
}

/**
 * xae-t15-match-ty of parameter type `p` at argument type `a`, except where `any` meets a type parameter, which
 * binds as the compiler's inference does (the first argument type reaching it wins): an unbound one met at a type
 * mentioning `any` (`any`, `(? any)`, or `any` inside `(Id any)` or `(pair (Id i64) any)`) binds that type, and a bound
 * one keeps its binding at a later type consistent with it when either mentions `any` (xae-t21n-gcons-p; the pattern
 * matcher would compare them as plain types, or leave `any` unbound and skip its constraints). Any other parameter type
 * is matched with such bindings substituted and `(? any)` read as `any`, so `(? c)` at `c := any` accepts an `i64`.
 * A failed pair keeps `b`.
 */
export function xaeT21nGmatch1(p: unknown, a: unknown, tpset: unknown, smap: unknown, b: unknown): unknown {
  const pn = xaeT21nNorm(xaeT21nUnalias(p, smap, 0n));
  if ((!(al_truthy(xaeT21nAnyP(a)) || al_truthy(xaeT21nAnybP(pn, b))))) {
    return xaeT15MatchTy(p, a, tpset, smap, b);
  } else if ((symbolp(pn) && (!(pn === null)) && tpset.has(al_str(pn)))) {
    if (b.has(al_str(pn))) {
      return [xaeT21nGconsP((b.get(al_str(pn)) ?? null), a, smap), b];
    } else {
      return [true, mapPut(b, al_str(pn), a)];
    }
  } else if ((pairp(pn) &&
    pairp(a) &&
    al_truthy(xaeProperListP(pn)) &&
    al_truthy(xaeProperListP(a)) &&
    symbolp(head(pn)) &&
    (!(head(pn) === null)) &&
    al_eq(head(pn), head(a)) &&
    (al_len(pn) === al_len(a)) &&
    (!tpset.has(al_str(head(pn)))) &&
    (xaeT15LookupAssoc(al_str(head(pn)), smap) === null) &&
    (!al_truthy(xaeT15RecordFormP(pn))))) {
    const [ok1, b1] = xaeT21nGmatch(tail(pn), tail(a), tpset, smap, true, b);
    return [ok1, (al_truthy(ok1) ? b1 : b)];
  } else {
    const ps = xaeT21nUnopt(xaeT21nAnysub(pn, b));
    return xaeT15MatchTy((al_equal(ps, pn) ? p : ps), a, tpset, smap, b);
  }
}

/** True when normalized type `ty` mentions a type parameter that binding `b` binds to a type mentioning `any`. */
export function xaeT21nAnybP(ty: unknown, b: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return xaeT21nAnyP(al_map_get_or(b, al_str(ty), null));
  } else if (pairp(ty)) {
    return al_or(xaeT21nAnybP(head(ty), b), () => xaeT21nAnybP(tail(ty), b));
  } else {
    return null;
  }
}

/** Normalized type `ty` with each type parameter that binding `b` binds to a type mentioning `any` replaced by it. */
export function xaeT21nAnysub(ty: unknown, b: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && al_truthy(xaeT21nAnyP(al_map_get_or(b, al_str(ty), null))))) {
    return (b.get(al_str(ty)) ?? null);
  } else if (pairp(ty)) {
    return cons(xaeT21nAnysub(head(ty), b), xaeT21nAnysub(tail(ty), b));
  } else {
    return ty;
  }
}

/**
 * Gradual consistency of argument type `a` with binding `bt`, as compiled code's argument check reads them: `any` and
 * `(? any)` (a nullable `any`) match any type at any depth, so `(f u (? any) 2)` and `(f u 2 (? any))` both run.
 */
export function xaeT21nGconsP(bt: unknown, a: unknown, smap: unknown): boolean {
  const [ok, _b] = xaeT15MatchTy(xaeT21nUnopt(bt), xaeT21nUnopt(a), new Map(), smap, new Map());
  return ok;
}

/** Normalized type `ty` with every `(? any)` inside it read as `any`. */
export function xaeT21nUnopt(ty: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xaeProperListP(ty))))) {
    return ty;
  } else if ((symbolp(head(ty)) &&
    al_equal(al_str(head(ty)), "?") &&
    (al_len(ty) === 2n) &&
    al_eq(xaeT21nUnopt(head(tail(ty))), sym("any")))) {
    return sym("any");
  } else {
    return xaeT21nUnoptList(ty, null);
  }
}

/** Maps `xae-t21n-unopt` over a list of types. */
export function xaeT21nUnoptList(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT21nUnoptList(tail(xs), cons(xaeT21nUnopt(head(xs)), acc));
  }
}

/** True when normalized type `ty` mentions the type `any`. */
export function xaeT21nAnyP(ty: unknown): boolean {
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_eq(ty, sym("any"));
  } else if (pairp(ty)) {
    return al_or(xaeT21nAnyP(head(ty)), () => xaeT21nAnyP(tail(ty)));
  } else {
    return null;
  }
}

/**
 * Checks a constrained generic's constraints at binding `b` as the compiler's `xa-tr-chk-impls` does, raising the
 * compiler's diagnostic for the first type without an impl (xae-t21n-impl-ok-p, through xae-t21n-gcs-walk).
 */
export function xaeT21nGenCsChk(cns: unknown, wcons: unknown, b: unknown, cx: unknown): boolean {
  return xaeT21nGcsWalk(cns, wcons, b, ((trs, bt) => {
    return xaeT21nTrsOkP(trs, bt, cx, 0n, true);
  }));
}

/**
 * Walks a constrained generic's constraints at binding `b` (type-parameter name to normalized type), calling `chk` with
 * each trait list and the type it constrains: each `(tp trait ...)` entry of `cns` (inline and unary `:where`
 * constraints, lowercase), then each `:where` trait constraint on one type in `wcons` with the binding substituted.
 * True when every call is.
 */
export function xaeT21nGcsWalk(cns: unknown, wcons: unknown, b: unknown, chk: unknown): boolean {
  if (pairp(cns)) {
    return (
      al_truthy((
        (!pairp(head(cns)))
          ? true
          : chk(tail(head(cns)), al_map_get_or(b, al_str(head(head(cns))), null))
      ))
        ? xaeT21nGcsWalk(tail(cns), wcons, b, chk)
        : null
    );
  } else if ((!pairp(wcons))) {
    return true;
  } else if (al_truthy((() => {
    const w = head(wcons);
    return (
      vecp(w) &&
      (
        al_eq(al_at(w, 0n), sym("trait")) &&
        (
          pairp(xaeT18bStripEffArgs(al_at(w, 2n))) &&
          al_bool((tail(xaeT18bStripEffArgs(al_at(w, 2n))) === null))
        )
      )
    );
  })())) {
    return (
      al_truthy(chk([al_at(head(wcons), 1n)], xaeT21nNorm(xaeT15SubstMany(head(xaeT18bStripEffArgs(al_at(head(wcons), 2n))), b))))
        ? xaeT21nGcsWalk(null, tail(wcons), b, chk)
        : null
    );
  } else {
    return xaeT21nGcsWalk(null, tail(wcons), b, chk);
  }
}

/**
 * Rewrites `(pack-dyn spec expr)`: an operand whose parameterized impl binds an erased head (`(Box UserId)`,
 * `(list UserId)`) or has one as its constructor (`(Id i64)`, `(? i64)`) gets the marker list `(key-marker spec ...)` of
 * the specializations its vtable methods call (xae-t21n-pack-specs), as the compiler's monomorphized vtable does;
 * any other newtype or erased-constructor operand with its own impl gets the unforgeable impl-key marker, so its vtable
 * is built from that impl instead of the base type's. An operand type that mentions an erased head is checked first as
 * the compiler checks the pack (xae-t21n-chk-open-pack, then xae-t21n-chk-pack), so a marker always names a statically
 * verified instantiation, and one inside a template must be entailed there (xae-t21n-chk-entailed).
 */
export function xaeT21nPack(e: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null)))) {
    return cons(head(e), xaeT21nExs(args, env, cx, null));
  } else {
    const sx = xaeT21nEx(head(tail(args)), env, cx);
    const sp = xaeT18bTryParseDynSpec(head(args));
    const d = ((sp === null) ? null : xaeT21nTy(head(tail(args)), env, cx));
    const _ab = (
      ((!(sp === null)) && al_truthy(xaeT21nAbsMentP(d, cx)))
        ? xaeT21nChkEntailed(al_at(sp, 0n), d, cx)
        : true
    );
    const _ck = (
      ((!(sp === null)) && al_truthy(xaeT21nChkP(d, al_at(sp, 0n), cx)))
        ? (al_truthy(xaeT21nChkOpenPack(sp, d, cx)) ? xaeT21nChkPack(al_at(sp, 0n), d, cx) : null)
        : true
    );
    const k = ((sp === null) ? "" : xaeT21nPackKey(al_at(sp, 0n), d, cx));
    const ss = (((!(sp === null)) && pairp(d)) ? xaeT21nPackSpecs(al_at(sp, 0n), d, cx) : null);
    if (pairp(ss)) {
      return [head(e), head(args), sx, cons(stringToSymbol((xaeT21nKeyPfx() + al_str(head(d)))), ss)];
    } else if ((!(al_equal(k, "")))) {
      return [head(e), head(args), sx, stringToSymbol((xaeT21nKeyPfx() + k))];
    } else {
      return [head(e), head(args), sx];
    }
  }
}

/** Impl key a `pack-dyn` of static type `d` must use for trait `tnm`, or "" to keep run-time resolution. */
export function xaeT21nPackKey(tnm: string, d: unknown, cx: unknown): string {
  if ((symbolp(d) &&
    (!(d === null)) &&
    (al_at(cx, 1n)).has(al_str(d)) &&
    al_truthy(xaeT21nConcImplP(tnm, al_str(d), al_map_get_or(al_at(al_at(cx, 0n), 2n), tnm, null))))) {
    return al_str(d);
  } else if ((pairp(d) &&
    symbolp(head(d)) &&
    (!(head(d) === null)) &&
    (al_at(cx, 1n)).has(al_str(head(d))) &&
    (al_at(cx, 3n)).has((tnm + "|" + al_str(head(d)))) &&
    (!(al_truthy(xaeT21nMentP(tail(d), al_at(cx, 1n))))))) {
    return al_str(head(d));
  } else {
    return "";
  }
}

/**
 * Specializations the vtable of a `pack-dyn` at static type `d` = `(ctor arg ...)` calls: for trait `tnm` and each of
 * its supertraits with a parameterized impl `trait|ctor` whose type binding at `d` mentions an erased head (or whose
 * constructor is one), one per method with a template (xae-t21n-bdef). Nil when there is none, so the operand keeps
 * its impl-key marker or run-time resolution.
 */
export function xaeT21nPackSpecs(tnm: string, d: unknown, cx: unknown): unknown {
  if ((!(symbolp(head(d)) && (!(head(d) === null))))) {
    return null;
  } else {
    return xaeT21nPackTrSpecs([tnm], d, cx, new Map(), null);
  }
}

/**
 * Walks the trait names `trs` (supertraits appended, `vis` the traits seen) collecting method specializations at `d`.
 * A trait's binding `bl` (xae-t21n-tg-bind, so a parameter at an `any` argument binds `any` as for a direct call)
 * emits them only when closed, mentioning no type variable of the enclosing unconstrained generic (slot 5) and none of
 * the enclosing template (slot 6) outside an erased head, or when its impl constrains no element:
 * `xae-t18b-build-thunks` skips the run-time element check of a specialized slot, so every one must name a statically
 * verified instantiation (xae-t21n-pack-cs-ok-p). A template's `(pack-dyn W x)` for an `x` of type `(? b)` therefore
 * keeps the impl-key marker, whose run-time check sees the element `b` stands for; an erased `(? (Id b))` element
 * cannot be seen and is resolved statically (entailed by the template's bounds, xae-t21n-chk-entailed). A binding that
 * mixes both, `((Id a) b)` for an `x` of type `(pair (Id a) b)`, specializes (the erased element must dispatch at
 * `(Id a)`) and adds a check marker naming the impl parameters bound to such bare template variables
 * (xae-t21n-bare-tps), whose elements the specialized slots still check at run time (xae-t21n-pack-slot-chk).
 */
export function xaeT21nPackTrSpecs(trs: unknown, d: unknown, cx: unknown, vis: unknown, acc: unknown): unknown {
  if ((!pairp(trs))) {
    return reverse(acc);
  } else if (vis.has(head(trs))) {
    return xaeT21nPackTrSpecs(tail(trs), d, cx, vis, acc);
  } else {
    const tn = head(trs);
    const tr = ((al_at(al_at(cx, 0n), 1n)).get(tn) ?? null);
    const hn = al_str(head(d));
    const bi = ((al_at(cx, 3n)).get((tn + "|" + hn)) ?? null);
    const bl = (
      (bi === null)
        ? null
        : (() => {
          const [ok, b] = xaeT21nTgBind(bi, d, cx);
          if (al_truthy(ok)) {
            return xaeT21nBindsList(al_at(bi, 0n), b, null);
          } else {
            return null;
          }
        })()
    );
    return xaeT21nPackTrSpecs(append(((tr === null) ? null : xaeT21nSupNames(al_at(tr, 3n), null)), tail(trs)), d, cx, mapPut(vis, tn, true), (
      ((!(tr === null)) &&
        (!(bl === null)) &&
        (al_truthy(xaeT21nMentP(bl, al_at(cx, 1n))) || (al_at(cx, 1n)).has(hn)) &&
        ((!(al_truthy(xaeT21nOpenP(bl, al_at(cx, 5n))) ||
            (al_truthy(xaeT21nAbsMentP(bl, cx)) && (!(al_truthy(xaeT21nMentP(bl, al_at(cx, 1n)))))))) ||
          al_truthy(xaeT21nCsFreeP(al_at(bi, 4n)))) &&
        al_truthy(xaeT21nPackCsOkP(al_at(bi, 4n), xaeT21nZip(al_at(bi, 0n), bl, new Map()), cx)))
        ? (() => {
          const ms = xaeT21nPackMSpecs(al_at(tr, 2n), bi, tn, hn, bl, cx, acc);
          const cps = (al_truthy(xaeT21nCsFreeP(al_at(bi, 4n))) ? null : xaeT21nBareTps(al_at(bi, 0n), bl, cx, null));
          if ((al_eq(ms, acc) || (!pairp(cps)))) {
            return ms;
          } else {
            return cons(stringToSymbol(xaeT21nSpecName("c", (tn + " " + hn), cps)), ms);
          }
        })()
        : acc
    ));
  }
}

/**
 * Names of the impl parameters `tps` whose binding in `bl` mentions a type variable of the enclosing template (slot 6)
 * and no erased head, so a run-time element check sees exactly the value it stands for.
 */
export function xaeT21nBareTps(tps: unknown, bl: unknown, cx: unknown, acc: unknown): unknown {
  if ((!(pairp(tps) && pairp(bl)))) {
    return reverse(acc);
  } else {
    return xaeT21nBareTps(tail(tps), tail(bl), cx, (
      (al_truthy(xaeT21nAbsMentP(head(bl), cx)) &&
        (!(al_truthy(xaeT21nMentP(head(bl), al_at(cx, 1n))))))
        ? cons(stringDowncase(al_str(head(tps))), acc)
        : acc
    ));
  }
}

/** Prefix of the check markers among a `pack-dyn` operand's specializations (kind "c", never generated as a definition). */
export function xaeT21nChkPfx(): string {
  return (xaeT21nSpecPfx() + "c:");
}

/**
 * Run-time element check of a specialized `pack-dyn` vtable slot (called by `xae-t18b-build-thunks`): when `specs`
 * holds the check marker of trait `otr`'s parameterized impl under key `key` (xae-t21n-pack-tr-specs), the impl's
 * element constraints at the parameters it names are checked at value `v` as xae-trait-par-chk checks them, every other
 * position (an erased element, verified statically) being skipped. True when there is no such marker.
 */
export function xaeT21nPackSlotChk(specs: unknown, otr: string, key: string, v: unknown, smap: unknown): boolean {
  if ((!pairp(specs))) {
    return true;
  } else if ((!(al_truthy(xaeStrPfxP(al_str(head(specs)), xaeT21nChkPfx()))))) {
    return xaeT21nPackSlotChk(tail(specs), otr, key, v, smap);
  } else {
    const pr = xaeT21nSpecParse(al_str(head(specs)));
    const par = (smap.get(xaeImplParKey(otr, key)) ?? null);
    if ((!(al_equal(al_at(pr, 1n), (otr + " " + key))))) {
      return xaeT21nPackSlotChk(tail(specs), otr, key, v, smap);
    } else if ((par === null)) {
      return true;
    } else {
      return xaeT21nParChkAt(al_at(par, 0n), v, al_at(par, 1n), xaeT21nTrsOnly(al_at(par, 1n), al_at(par, 2n), al_at(pr, 2n), null), otr, key, smap);
    }
  }
}

/**
 * The per-position trait lists `trss` of a parameterized impl's element constraints with every position not named in
 * `ps` emptied (no check there).
 */
export function xaeT21nTrsOnly(names: unknown, trss: unknown, ps: unknown, acc: unknown): unknown {
  if ((!(pairp(names) && pairp(trss)))) {
    return reverse(acc);
  } else {
    return xaeT21nTrsOnly(tail(names), tail(trss), ps, cons((al_truthy(xaeT21nStrMemP(head(names), ps)) ? head(trss) : null), acc));
  }
}

/** True when string `s` is an element of the list of strings `xs`. */
export function xaeT21nStrMemP(s: string, xs: unknown): boolean {
  return (pairp(xs) ? (al_equal(s, head(xs)) ? true : xaeT21nStrMemP(s, tail(xs))) : null);
}

/**
 * xae-trait-par-chk's descriptor walk of value `v` for an impl of constructor kind `kind` at positions `names` with
 * trait lists `trss`, without its supertrait pass (each supertrait's slot is checked on its own).
 */
export function xaeT21nParChkAt(kind: string, v: unknown, names: unknown, trss: unknown, tr: string, key: string, smap: unknown): boolean {
  if (al_equal(kind, "list")) {
    return xaeTraitDescChk(v, cons(sym("list"), 0n), names, trss, tr, key, smap);
  } else if ((al_equal(kind, "vec") || al_equal(kind, "pvec"))) {
    return xaeTraitDescChk(v, cons(sym("vec"), 0n), names, trss, tr, key, smap);
  } else if (al_equal(kind, "?")) {
    return xaeTraitDescChk(v, cons(sym("opt"), 0n), names, trss, tr, key, smap);
  } else if (al_equal(kind, "pair")) {
    return xaeTraitDescChk(v, cons(sym("pair"), cons(0n, 1n)), names, trss, tr, key, smap);
  } else {
    return xaeTraitUserParChk(v, key, names, trss, tr, smap);
  }
}

/**
 * True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm`: the inline
 * `(tp Trait ...)` entries and the `:where` constraints, each bound type checked to any depth (newtype or not,
 * structured ones through their own parameterized impls, xae-t21n-cs-ok-p); a failing one raises the compiler's
 * diagnostic (as the compiler rejects the instantiation).
 */
export function xaeT21nPackCsOkP(cs: unknown, bm: unknown, cx: unknown): boolean {
  return xaeT21nCsOkP(cs, bm, cx, 0n, true);
}

/** Lowercase trait names of raw `(Super a)` supertrait entries. */
export function xaeT21nSupNames(es: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else if ((pairp(head(es)) && symbolp(head(head(es))) && (!(head(head(es)) === null)))) {
    return xaeT21nSupNames(tail(es), cons(stringDowncase(al_str(head(head(es)))), acc));
  } else {
    return xaeT21nSupNames(tail(es), acc);
  }
}

/**
 * Specialization symbols, at binding `bl`, of the methods `ms` (T15 `#(name ptys ret)` descriptors) of trait `tn`
 * that parameterized impl `bi` over constructor `hn` defines or inherits.
 */
export function xaeT21nPackMSpecs(ms: unknown, bi: unknown, tn: string, hn: string, bl: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return acc;
  } else {
    return xaeT21nPackMSpecs(tail(ms), bi, tn, hn, bl, cx, (
      (xaeT21nBdef(bi, tn, al_at(head(ms), 0n), cx) === null)
        ? acc
        : cons(stringToSymbol(xaeT21nSpecName("b", (tn + " " + hn + " " + al_at(head(ms), 0n)), bl)), acc)
    ));
  }
}

/** Unforgeable local `xae-t21n-step-ty` binds the value a `->>` pipeline threads into a step. */
export function xaeT21nThrName(): string {
  return "__xae_b_t21n_thr";
}

/**
 * Rewrites the steps of a `->>` pipeline whose prior value has static type `ct`: a trait-method step receiving it
 * resolves like a direct call, a constrained-generic step instantiated at a newtype becomes its specialization
 * (xae-t21n-gspec), and the step's result type (a trait method's declared result, else xae-t21n-step-ty) feeds the
 * next step.
 */
export function xaeT21nSteps(steps: unknown, ct: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(steps))) {
    return reverse(acc);
  } else {
    const s = head(steps);
    const hd = ((symbolp(s) && (!(s === null))) ? s : ((pairp(s) && al_truthy(xaeProperListP(s)) && symbolp(head(s)) && (!(head(s) === null))) ? head(s) : null));
    const h = ((hd === null) ? "" : stringDowncase(al_str(hd)));
    const sargs0 = (pairp(s) ? tail(s) : null);
    const sargs = (pairp(s) ? xaeT21nExs(sargs0, env, cx, null) : null);
    const glob = (al_bool((!(al_equal(h, "")))) && al_bool((!env.has(h))));
    const tc = (
      (al_truthy(glob) && al_truthy(xaeT21nSpMethodP(h, cx)))
        ? xaeT21nStepCall(h, sargs0, ct, env, cx)
        : null
    );
    const gs = (
      (al_truthy(glob) && (tc === null) && (al_at(cx, 2n)).has(h))
        ? xaeT21nGspec(h, append(xaeT21nTys(sargs0, env, cx, null), [ct]), cx)
        : null
    );
    const callee = ((tc === null) ? gs : head(tc));
    return xaeT21nSteps(tail(steps), ((tc === null) ? xaeT21nStepTy(s, ct, env, cx) : tail(tc)), env, cx, cons(
      ((!(callee === null)) ? (pairp(s) ? cons(callee, sargs) : callee) : (pairp(s) ? ((hd === null) ? xaeT21nExs(s, env, cx, null) : cons(hd, sargs)) : s)),
      acc
    ));
  }
}

/**
 * Static type of the `->>` step `s` (a function symbol or a call form) applied to a threaded value of type `ct`: the
 * step call with that value appended as its last operand, typed with the value bound to an unforgeable local.
 */
export function xaeT21nStepTy(s: unknown, ct: unknown, env: unknown, cx: unknown): unknown {
  const v = stringToSymbol(xaeT21nThrName());
  const env2 = mapPut(env, xaeT21nThrName(), ct);
  if ((symbolp(s) && (!(s === null)))) {
    return xaeT21nTy([s, v], env2, cx);
  } else if ((pairp(s) && al_truthy(xaeProperListP(s)) && symbolp(head(s)) && (!(head(s) === null)))) {
    return xaeT21nTy(append(s, [v]), env2, cx);
  } else {
    return null;
  }
}

/** Resolution of one trait-method `->>` step `(m a ...)` threaded with a value of type `ct`: `(callee-or-nil . result-type)`. */
export function xaeT21nStepCall(h: string, sargs0: unknown, ct: unknown, env: unknown, cx: unknown): unknown {
  const t15 = al_at(cx, 0n);
  const msig = ((al_at(t15, 3n)).get(h) ?? null);
  const tnm = al_at(msig, 0n);
  const tp = stringDowncase(al_str(head(al_at(((al_at(t15, 1n)).get(tnm) ?? null), 1n))));
  const ptys = al_at(msig, 2n);
  const k = xaeProperListLenLoop(sargs0, 0n);
  const si = xaeT21nSelfIdx(ptys, tp, 0n);
  if (((si < 0n) || (!(al_wrap((k + 1n)) === xaeProperListLenLoop(ptys, 0n))))) {
    return cons(null, null);
  } else {
    const d = ((si === k) ? ct : xaeT21nTy(nth(si, sargs0), env, cx));
    return cons(
      xaeT21nDisp(tnm, al_at(msig, 1n), d, cx),
      (
        ((d === null) || (al_at(msig, 3n) === null))
          ? null
          : xaeT21nNorm(xaeT15SubstMany(al_at(msig, 3n), mapPut(new Map(), tp, d)))
      )
    );
  }
}

/**
 * Unforgeable name of the specialization of template `id` at type binding `bl` (kind "g": constrained generic `id`;
 * kind "b": the method `"<trait> <ctor> <method>"` of a parameterized impl). The template name is length-prefixed
 * and the binding printed last, so `xae-t21n-spec-parse` recovers all three.
 */
export function xaeT21nSpecName(kind: string, id: string, bl: unknown): string {
  return (xaeT21nSpecPfx() + kind + ":" + al_str(al_len(id)) + ":" + id + ":" + xaeFormatSexp(bl));
}

/** Parses a specialization name into `#(kind id binding)`. */
export function xaeT21nSpecParse(s: string): unknown {
  const p = al_len(xaeT21nSpecPfx());
  const c = stringFind(s, ":", al_wrap((p + 2n)));
  const n = al_int(al_sub(s, al_wrap((p + 2n)), c));
  const b = al_wrap((al_wrap((c + 1n)) + n));
  return [
    al_sub(s, p, al_wrap((p + 1n))),
    al_sub(s, al_wrap((c + 1n)), b),
    head(parseLisp(al_sub(s, al_wrap((b + 1n)), al_len(s))))
  ];
}

/**
 * Collects into set `acc` every specialization name referenced in the work list `stk` of form trees (check markers,
 * xae-t21n-chk-pfx, name no definition).
 */
export function xaeT21nScan(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      return xaeT21nScan(cons(head(x), cons(tail(x), rem)), acc);
    } else if ((symbolp(x) &&
      (!(x === null)) &&
      al_truthy(xaeStrPfxP(al_str(x), xaeT21nSpecPfx())) &&
      (!(al_truthy(xaeStrPfxP(al_str(x), xaeT21nChkPfx())))))) {
      return xaeT21nScan(rem, mapPut(acc, al_str(x), true));
    } else {
      return xaeT21nScan(rem, acc);
    }
  }
}

/** Names of `ks` not yet in `done`. */
export function xaeT21nNewKeys(ks: unknown, done: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return reverse(acc);
  } else if (done.has(head(ks))) {
    return xaeT21nNewKeys(tail(ks), done, acc);
  } else {
    return xaeT21nNewKeys(tail(ks), done, cons(head(ks), acc));
  }
}

/**
 * Generates, round by round, every specialization reachable from the names in set `todo`; a chain deeper than the
 * compiler's monomorphization cap (16) fails with its diagnostic.
 */
export function xaeT21nSpecs(todo: unknown, d: bigint, cx: unknown, done: unknown, acc: unknown): unknown {
  const ks = xaeT21nNewKeys(mapKeys(todo), done, null);
  if ((!pairp(ks))) {
    return reverse(acc);
  } else if ((d > 16n)) {
    return xaeRaise(("Type error: trait specialization depth exceeded while instantiating " + al_at(xaeT21nSpecParse(head(ks)), 1n)));
  } else {
    const defs = xaeT21nGenAll(ks, cx, null);
    return xaeT21nSpecs(xaeT21nScan(defs, new Map()), al_wrap((d + 1n)), cx, xaeT21nNameSet(ks, done), append(reverse(defs), acc));
  }
}

/** Generates the specialization definitions named by `ks`. */
export function xaeT21nGenAll(ks: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return reverse(acc);
  } else {
    return xaeT21nGenAll(tail(ks), cx, cons(xaeT21nGen(head(ks), cx), acc));
  }
}

/** Binding map of type-parameter names `tps` to the types of `bl`. */
export function xaeT21nZip(tps: unknown, bl: unknown, acc: unknown): unknown {
  if (((!pairp(tps)) || (!pairp(bl)))) {
    return acc;
  } else {
    return xaeT21nZip(tail(tps), tail(bl), mapPut(acc, stringDowncase(al_str(head(tps))), head(bl)));
  }
}

/**
 * Header parameters of a `"g"` specialization at binding `bm`: the generic's type and effect parameters `xs`, each
 * inline constraint `(tp Trait ...)` kept for a parameter bound to a type that mentions no erased head (its calls
 * still dispatch at run time, so the entry check and the definition audit need it) and dropped for one bound at an
 * erased head (the specialization resolves its trait calls statically); `:where` and what follows are dropped.
 */
export function xaeT21nGhdrTps(xs: unknown, bm: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if ((symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    al_equal(stringDowncase(al_str(head(xs))), ":where"))) {
    return reverse(acc);
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaeT21nGhdrTps(tail(xs), bm, cx, cons(head(xs), acc));
  } else if ((pairp(head(xs)) && symbolp(head(head(xs))) && (!(head(head(xs)) === null)))) {
    return xaeT21nGhdrTps(tail(xs), bm, cx, cons(
      (
        al_truthy(xaeT21nMentP(al_map_get_or(bm, stringDowncase(al_str(head(head(xs)))), null), al_at(cx, 1n)))
          ? head(head(xs))
          : head(xs)
      ),
      acc
    ));
  } else {
    return xaeT21nGhdrTps(tail(xs), bm, cx, acc);
  }
}

/** Splits `"<trait> <ctor> <method>"` at its spaces. */
export function xaeT21nSplit3(s: string): unknown {
  const i = stringFind(s, " ", 0n);
  const j = stringFind(s, " ", al_wrap((i + 1n)));
  return [al_sub(s, 0n, i), al_sub(s, al_wrap((i + 1n)), j), al_sub(s, al_wrap((j + 1n)), al_len(s))];
}

/**
 * Builds one specialization `(def (name tp ...) params ... body)` whose body is rewritten at its type binding (renamed
 * apart from the template's own type parameters, xae-t21n-uncap).
 */
export function xaeT21nGen(name: string, cx: unknown): unknown {
  const pr = xaeT21nSpecParse(name);
  const bl = al_at(pr, 2n);
  if (al_equal(al_at(pr, 0n), "g")) {
    const sig = ((al_at(cx, 2n)).get(al_at(pr, 1n)) ?? null);
    const f = al_at(sig, 5n);
    return xaeT21nSpecDef(stringToSymbol(name), xaeT21nGhdrTps(tail(head(tail(f))), xaeT21nZip(al_at(sig, 1n), bl, new Map()), cx, null), f, [
      al_at(cx, 0n),
      al_at(cx, 1n),
      al_at(cx, 2n),
      al_at(cx, 3n),
      xaeT21nZip(al_at(sig, 1n), xaeT21nUncap(bl, xaeT21nLowSet(al_at(sig, 1n), new Map())), new Map()),
      new Map(),
      null
    ]);
  } else {
    const ps = xaeT21nSplit3(al_at(pr, 1n));
    const bi = ((al_at(cx, 3n)).get((head(ps) + "|" + head(tail(ps)))) ?? null);
    return xaeT21nSpecDef(stringToSymbol(name), xaeT21nSyms(al_at(bi, 0n), null), xaeT21nBdef(bi, head(ps), nth(2n, ps), cx), [
      al_at(cx, 0n),
      al_at(cx, 1n),
      al_at(cx, 2n),
      al_at(cx, 3n),
      xaeT21nZip(al_at(bi, 0n), xaeT21nUncap(bl, xaeT21nLowSet(al_at(bi, 0n), new Map())), new Map()),
      new Map(),
      null
    ]);
  }
}

/**
 * Type binding `ty` with every symbol in set `ks` (the specialized template's own type parameters) renamed apart as
 * `__xae_b_tv:<name>`. Such a symbol is a type variable of the template whose body asked for the specialization (the
 * binding is open over it), and the body's environment holds its types already substituted (xae-t21n-decl-ty) while
 * xae-t21n-ty substitutes again: `a` bound to `(? a)` would grow `(? (? a))` without end. The renamed variable stays
 * an unknown type, left to run-time dispatch as before.
 */
export function xaeT21nUncap(ty: unknown, ks: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && ks.has(stringDowncase(al_str(ty))))) {
    return stringToSymbol(("__xae_b_tv:" + stringDowncase(al_str(ty))));
  } else if (pairp(ty)) {
    return cons(xaeT21nUncap(head(ty), ks), xaeT21nUncap(tail(ty), ks));
  } else {
    return ty;
  }
}

/** Set of the lowercase names of `xs` (symbols or strings). */
export function xaeT21nLowSet(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xaeT21nLowSet(tail(xs), mapPut(acc, stringDowncase(al_str(head(xs))), true));
  }
}

/** Symbols of a list of names. */
export function xaeT21nSyms(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT21nSyms(tail(xs), cons(stringToSymbol(head(xs)), acc));
  }
}

/** Renames template definition `f` to `nm` (generic over `tps`) after rewriting its body under `cx`. */
export function xaeT21nSpecDef(nm: unknown, tps: unknown, f: unknown, cx: unknown): unknown {
  const g = xaeT21nDef(f, cx);
  return cons(sym("def"), cons((pairp(tps) ? cons(nm, tps) : nm), tail(tail(g))));
}

/**
 * Pre-stamps, for each top-level concrete impl of a single-parameter trait at a newtype, the body of every default
 * method the impl inherits, keyed `trait|type|method` (the runtime builds that default with this body).
 */
export function xaeT21nDflts(forms: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    const args = (pairp(f) ? tail(f) : null);
    const hdr = (
      (al_equal(xaeTopHead(f), "impl") && pairp(args) && (!al_truthy(xaeT15ImplParFormP(args))))
        ? head(args)
        : null
    );
    const tnm = (
      (pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))
        ? stringDowncase(al_str(head(hdr)))
        : ""
    );
    const tg = ((pairp(hdr) && pairp(tail(hdr)) && (tail(tail(hdr)) === null)) ? head(tail(hdr)) : null);
    const tr = (al_equal(tnm, "") ? null : ((al_at(al_at(cx, 0n), 1n)).get(tnm) ?? null));
    return xaeT21nDflts(tail(forms), cx, (
      ((!(tr === null)) &&
        symbolp(tg) &&
        (!(tg === null)) &&
        (al_at(cx, 1n)).has(stringDowncase(al_str(tg))) &&
        pairp(al_at(tr, 1n)) &&
        (tail(al_at(tr, 1n)) === null))
        ? xaeT21nDfltMs(al_at(tr, 4n), tnm, stringDowncase(al_str(head(al_at(tr, 1n)))), xaeT21nNorm(tg), tail(args), cx, acc)
        : acc
    ));
  }
}

/** Pre-stamps the inherited defaults among `ds` (raw trait default forms) of one newtype impl with items `items`. */
export function xaeT21nDfltMs(ds: unknown, tnm: string, tp: string, tg: unknown, items: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(ds))) {
    return acc;
  } else {
    const d = head(ds);
    const m = (
      (pairp(tail(d)) && symbolp(head(tail(d))) && (!(head(tail(d)) === null)))
        ? stringDowncase(al_str(head(tail(d))))
        : ""
    );
    return xaeT21nDfltMs(tail(ds), tnm, tp, tg, items, cx, (
      (al_equal(m, "") || (!(xaeT21nItemDef(items, m) === null)) || (!pairp(tail(tail(d)))))
        ? acc
        : (() => {
          const cx2 = [
            al_at(cx, 0n),
            al_at(cx, 1n),
            al_at(cx, 2n),
            al_at(cx, 3n),
            mapPut(new Map(), tp, tg),
            new Map(),
            null
          ];
          const after = tail(tail(tail(d)));
          const tail_2 = ((pairp(after) && pairp(tail(after))) ? tail(tail(after)) : null);
          const rest = ((pairp(tail_2) && al_truthy(xaeTraitCapFormP(head(tail_2)))) ? tail(tail_2) : tail_2);
          const [_ctrs, body] = xaeTraitSplitCtrs(rest, null);
          return mapPut(acc, (tnm + "|" + al_str(tg) + "|" + m), xaeT21nExs(body, xaeT21nParamEnv(nth(2n, d), new Map(), cx2), cx2, null));
        })()
    ));
  }
}

/**
 * Default method clause an impl inherits: `xae-trait-default-form`, with the body pre-stamped by T21A.6 when the impl
 * target is a newtype, so trait calls inside the inherited body resolve at the newtype as compiled code does.
 */
export function xaeT21nDefaultForm(rec: unknown, tp: string, tysym: unknown, tname: string, ty: string, smap: unknown): unknown {
  const sb = al_map_get_or(al_map_get_or(smap, sym("__t21n_dflt"), new Map()), (tname + "|" + ty + "|" + al_at(rec, 0n)), null);
  if ((sb === null)) {
    return xaeTraitDefaultForm(rec, tp, tysym);
  } else {
    return append(
      [
        sym("def"),
        stringToSymbol(al_at(rec, 0n)),
        xaeSubstParamTypes(al_at(rec, 1n), tp, tysym, null),
        sym("->"),
        xaeSubstTparam(al_at(rec, 2n), tp, tysym)
      ],
      append(al_at(al_at(rec, 7n), 0n), sb)
    );
  }
}

/**
 * Impl key carried by a `pack-dyn` operand list's unforgeable third marker (a key-marker symbol, or the marker list
 * `(key-marker spec ...)` of xae-t21n-pack), or "" when it has none.
 */
export function xaeT21nPackOkey(args: unknown): string {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    (tail(tail(tail(args))) === null))) {
    const m = head(tail(tail(args)));
    if (al_truthy(xaeT21nKeySymP(m))) {
      const s = al_str(m);
      return al_sub(s, al_len(xaeT21nKeyPfx()), al_len(s));
    } else if ((pairp(m) && al_truthy(xaeT21nKeySymP(head(m))) && al_truthy(xaeT21nSpecSymsP(tail(m))))) {
      const s = al_str(head(m));
      return al_sub(s, al_len(xaeT21nKeyPfx()), al_len(s));
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/** True for an unforgeable `pack-dyn` impl-key marker symbol. */
export function xaeT21nKeySymP(x: unknown): boolean {
  return (symbolp(x) ? ((!(x === null)) ? xaeStrPfxP(al_str(x), xaeT21nKeyPfx()) : null) : null);
}

/** True when `xs` is a non-empty proper list of unforgeable specialization symbols. */
export function xaeT21nSpecSymsP(xs: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!(symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    al_truthy(xaeStrPfxP(al_str(head(xs)), xaeT21nSpecPfx()))))) {
    return null;
  } else if ((tail(xs) === null)) {
    return true;
  } else {
    return xaeT21nSpecSymsP(tail(xs));
  }
}

/** Specialization symbols of a `pack-dyn` operand list's marker list (xae-t21n-pack), or nil for any other operand list. */
export function xaeT21nPackOspecs(args: unknown): unknown {
  if (al_equal(xaeT21nPackOkey(args), "")) {
    return null;
  } else {
    const m = head(tail(tail(args)));
    if (pairp(m)) {
      return tail(m);
    } else {
      return null;
    }
  }
}

/**
 * The specialization among `specs` of method `mnm` of trait `otr`'s parameterized impl under impl key `key` (the
 * method a vtable slot calls), or nil.
 */
export function xaeT21nPackSlotFn(specs: unknown, otr: string, key: string, mnm: string): unknown {
  if ((!pairp(specs))) {
    return null;
  } else if (al_truthy((() => {
    const pr = xaeT21nSpecParse(al_str(head(specs)));
    return (al_equal(al_at(pr, 0n), "b") && al_equal(al_at(pr, 1n), (otr + " " + key + " " + mnm)));
  })())) {
    return head(specs);
  } else {
    return xaeT21nPackSlotFn(tail(specs), otr, key, mnm);
  }
}

